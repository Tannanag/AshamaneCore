/*
* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "gilneas.h"
#include "ScriptMgr.h"
#include "CombatAI.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WaypointManager.h"

/*######
## Panicked Citizen 34851 - the runners of Merchant Square
######*/

// Nine spawn points around Merchant Square each put out a Panicked Citizen that runs
// one fixed route at its run speed of 8 yd/s and vanishes where the route ends; the
// spawn point then puts out the next one, 51-77 s from one spawn to the next (187 s
// for the one at the south-east gate). The route is the waypoint_data path the
// spawn's creature_addon names, node 1 on the spawn point, and it goes out as a single
// linear spline: the waypoint generator would stop and re-aim at every node. The
// spawn's spawntimesecs is the spawn-to-spawn period, so on arrival the citizen
// despawns with whatever is left of it as the respawn timer -- DespawnOrUnsummon with
// a forced timer zeroes the corpse delay, so that is exactly when the next one
// appears. JustRespawned only fires from Creature::Respawn, not on the first grid
// load, which is why the leg starts from UpdateAI. A spawn without a path row does
// nothing. The spawns are MovementType 0 so no generator moves them under the spline.
//
// The nine clocks run independently of each other: a grid load would start them all
// at once and, with periods this close, keep the runners bunched for many cycles. So
// on its first tick after the load each runner despawns at once and comes back at a
// random point in its own cycle; from then on the period holds.
//
// The runner by the south-east gate is not alone: a Shadowy Figure appears beside it
// in the same instant, every time, and runs after it. The two are one clock, so the
// runner summons the worgen as it sets off; npc_shadowy_figure takes it from there.
enum PanickedCitizenRunner
{
    NPC_SHADOWY_FIGURE          = 34867
};

Position const panickedCitizenGateSpawn = { -1393.288f, 1339.969f, 35.583f };
Position const shadowyFigureChaseSpawn  = { -1397.469f, 1340.787f, 35.706f, 3.606f };

struct npc_panicked_citizen_runner : public NullCreatureAI
{
    npc_panicked_citizen_runner(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        _alive = 0;
        _running = false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_fresh)
        {
            _fresh = false;
            me->DespawnOrUnsummon(0, Seconds(urand(1, std::max<uint32>(me->GetRespawnDelay(), 1))));
            return;
        }

        _alive += diff;

        if (!_running)
        {
            WaypointPath const* path = sWaypointMgr->GetPath(me->GetWaypointPath());
            if (!path || path->size() < 2)
                return;

            std::vector<Position> route;
            route.reserve(path->size());
            for (WaypointData const* node : *path)
                route.emplace_back(node->x, node->y, node->z);

            // MoveSplineInit::Launch overwrites the first point with the current
            // position, which is node 1: the spawn point.
            me->GetMotionMaster()->MoveSmoothPath(POINT_ROUTE_END, route.data(), route.size(), false, false);
            _running = true;

            if (me->GetHomePosition().GetExactDist2d(&panickedCitizenGateSpawn) < 2.0f)
                me->SummonCreature(NPC_SHADOWY_FIGURE, shadowyFigureChaseSpawn, TEMPSUMMON_TIMED_DESPAWN, 25 * IN_MILLISECONDS);
            return;
        }

        if (!me->movespline->Finalized())
            return;

        uint32 period = me->GetRespawnDelay();
        uint32 ran = _alive / IN_MILLISECONDS;
        me->DespawnOrUnsummon(0, Seconds(period > ran ? period - ran : 1));
    }

private:
    static constexpr uint32 POINT_ROUTE_END = 1;

    uint32 _alive = 0;
    bool _running = false;
    bool _fresh = true;
};

/*######
## Shadowy Figure 34867 - the worgen on the roofs of Merchant Square
######*/

// Ten Shadowy Figures sit on the roofs around Merchant Square in the default phase and
// what each does is fixed to where it stands. One roars every 2.4 s. One kneels and
// every 7.3 s stands up, walks 4.8 yd along its ridge and kneels again where it stops;
// one kneels and every 6.1 s stands up, shuffles 3.5 yd out and back and kneels again.
// Three jump back and forth between two roof points at 16 yd/s on a parabola every
// 7.3-8.5 s, each pair with its own apex. The other four never move. The kneelers'
// stand state comes from their creature_addon rows; the script only breaks it for the
// move. Moves go out as raw splines: there is no ground path between two roofs.
//
// The eleventh is the one on the ground: the gate runner summons it (see above) and it
// runs the fixed route in gilneas.h at its run speed of 8 yd/s, vanishing at the end.
// It has no spawn row, so it is told apart by being a summon.
//
// Each roof mover starts its cycle at a random point after a grid load so the three
// jumpers do not take off together.
enum ShadowyFigureKind
{
    KIND_ROAR,
    KIND_PACE,
    KIND_SHUFFLE,
    KIND_JUMP
};

struct ShadowyFigurePost
{
    Position spawn;
    ShadowyFigureKind kind;
    Position target;
    float apex;
    uint32 period;
};

ShadowyFigurePost const shadowyFigurePosts[] =
{
    { { -1531.320f, 1370.038f, 71.835f }, KIND_ROAR,    { },                                  0.0f, 2400 },
    { { -1421.560f, 1386.360f, 71.876f }, KIND_PACE,    { -1421.680f, 1391.150f, 71.270f },   0.0f, 7300 },
    { { -1446.231f, 1340.991f, 71.157f }, KIND_SHUFFLE, { -1445.241f, 1337.629f, 71.136f },   0.0f, 6100 },
    { { -1421.311f, 1409.007f, 63.297f }, KIND_JUMP,    { -1420.115f, 1433.424f, 71.269f },   6.4f, 7300 },
    { { -1464.899f, 1450.804f, 71.770f }, KIND_JUMP,    { -1506.570f, 1451.028f, 71.198f },   9.0f, 8500 },
    { { -1513.757f, 1319.587f, 72.690f }, KIND_JUMP,    { -1488.443f, 1327.366f, 71.063f },   4.0f, 7300 }
};

struct npc_shadowy_figure : public NullCreatureAI
{
    npc_shadowy_figure(Creature* creature) : NullCreatureAI(creature)
    {
        if (me->IsSummon())
            return;

        for (ShadowyFigurePost const& post : shadowyFigurePosts)
            if (me->GetHomePosition().GetExactDist2d(&post.spawn) < 2.0f)
                _post = &post;
    }

    void Reset() override
    {
        _events.Reset();
        _moving = false;
        _toTarget = true;
        if (_post)
            _events.ScheduleEvent(EVENT_ACT, Milliseconds(urand(1000, _post->period)));
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->GetMotionMaster()->MoveSmoothPath(POINT_CHASE_END, shadowyFigureChasePath, shadowyFigureChasePathSize, false, false);
        _moving = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_moving && me->movespline->Finalized())
        {
            _moving = false;
            if (me->IsSummon())
            {
                me->DespawnOrUnsummon();
                return;
            }
            if (_post->kind == KIND_PACE || _post->kind == KIND_SHUFFLE)
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
        }

        if (!_post)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_ACT)
                continue;

            _events.ScheduleEvent(EVENT_ACT, Milliseconds(_post->period));
            if (_moving)
                continue;

            switch (_post->kind)
            {
                case KIND_ROAR:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                    break;
                case KIND_PACE:
                {
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    Movement::MoveSplineInit init(me);
                    Position const& to = _toTarget ? _post->target : _post->spawn;
                    init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
                    init.SetWalk(true);
                    init.Launch();
                    _toTarget = !_toTarget;
                    _moving = true;
                    break;
                }
                case KIND_SHUFFLE:
                {
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    Movement::MoveSplineInit init(me);
                    init.MovebyPath({ AsVector3(_post->spawn), AsVector3(_post->target), AsVector3(_post->spawn) });
                    init.SetWalk(true);
                    init.Launch();
                    _moving = true;
                    break;
                }
                case KIND_JUMP:
                {
                    Movement::MoveSplineInit init(me);
                    Position const& to = _toTarget ? _post->target : _post->spawn;
                    init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
                    init.SetParabolic(_post->apex, 0.0f);
                    init.SetVelocity(JUMP_SPEED);
                    init.Launch();
                    _toTarget = !_toTarget;
                    _moving = true;
                    break;
                }
            }
        }
    }

private:
    static G3D::Vector3 AsVector3(Position const& pos) { return { pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() }; }

    static constexpr uint32 EVENT_ACT = 1;
    static constexpr uint32 POINT_CHASE_END = 1;
    static constexpr float JUMP_SPEED = 16.0f;

    EventMap _events;
    ShadowyFigurePost const* _post = nullptr;
    bool _moving = false;
    bool _toTarget = true;
};

/*######
## Quest 14098 - Evacuate the Merchant Square
######*/

enum FrightenedCitizen
{
    SAY_FRIGHTENED_CITIZEN_RESCUE   = 0,

    NPC_EVACUATION_STALKER_FIRST    = 35830,
    NPC_EVACUATION_STALKER_NEAR     = 35010,
    NPC_EVACUATION_STALKER_FAR      = 35011,
    NPC_RAMPAGING_WORGEN            = 35660,

    CREDIT_35830                    = 35830,

    POINT_STALKER_FIRST             = 1,
    POINT_STALKER_NEAR              = 2,
    POINT_STALKER_FAR               = 3,

    EVENT_TALK_FRIGHTENED           = 1,
    EVENT_MOVE_TO_NEAR_STALKER      = 2,
    EVENT_MOVE_TO_FAR_STALKER       = 3,
    EVENT_DESPAWN                   = 4
};

class npc_frightened_citizen : public CreatureScript
{
    public:
        npc_frightened_citizen() : CreatureScript("npc_frightened_citizen") { }

        struct npc_frightened_citizenAI : public PassiveAI
        {
            npc_frightened_citizenAI(Creature* creature) : PassiveAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/) override
        {
            if (Creature* stalkerNear = me->FindNearestCreature(NPC_EVACUATION_STALKER_FIRST, 20.0f))
                me->GetMotionMaster()->MovePoint(POINT_STALKER_FIRST, stalkerNear->GetPosition(), true);
        }

            void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            switch (id)
            {
                case POINT_STALKER_FIRST:
                    _events.ScheduleEvent(EVENT_TALK_FRIGHTENED, Seconds(1));
                    break;
                case POINT_STALKER_NEAR:
                    _events.ScheduleEvent(EVENT_MOVE_TO_FAR_STALKER, Milliseconds(1));
                    break;
                case POINT_STALKER_FAR:
                    _events.ScheduleEvent(EVENT_DESPAWN, Milliseconds(1));
                    break;
                default:
                    break;
            }
        }

            void UpdateAI(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_TALK_FRIGHTENED:
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            if (Player* player = summoner->ToPlayer())
                            {
                                player->KilledMonsterCredit(CREDIT_35830);
                                Talk(SAY_FRIGHTENED_CITIZEN_RESCUE, summoner);
                            }
                        }
                        _events.ScheduleEvent(EVENT_MOVE_TO_NEAR_STALKER, Seconds(2));
                        break;
                    case EVENT_MOVE_TO_NEAR_STALKER:
                        if (Creature* stalker = me->FindNearestCreature(NPC_EVACUATION_STALKER_FAR, 50.0f))
                            me->GetMotionMaster()->MovePoint(POINT_STALKER_FAR, stalker->GetPosition(), true);
                        else if (Creature* stalker = me->FindNearestCreature(NPC_EVACUATION_STALKER_NEAR, 100.0f))
                            me->GetMotionMaster()->MovePoint(POINT_STALKER_NEAR, stalker->GetPosition(), true);
                        break;
                    case EVENT_MOVE_TO_FAR_STALKER:
                        if (Creature* stalker = me->FindNearestCreature(NPC_EVACUATION_STALKER_FAR, 500.0f))
                            me->GetMotionMaster()->MovePoint(POINT_STALKER_FAR, stalker->GetPosition(), true);
                        break;
                    case EVENT_DESPAWN:
                        me->DespawnOrUnsummon();
                        break;
                    default:
                        break;
                }
            }
        }
        private:
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_frightened_citizenAI(creature);
        }
};

/*######
## Quest 14154 - By the Skin of his Teeth
######*/

enum WorgenRunt
{
    EVENT_JUMP_TO_PRISON            = 1,
    EVENT_AGGRO_PLAYER              = 2,
    EVENT_FORCE_DESPAWN             = 3,

    PHASE_ROOF                      = 0,
    PHASE_COMBAT                    = 1,

    WORGEN_ID_ROOF_1                = 0,
    WORGEN_ID_ROOF_2                = 1,
    WORGEN_ID_ROOF_3                = 2,
    WORGEN_ID_ROOF_4                = 3,
    WORGEN_ID_ROOF_5                = 4,
    WORGEN_ID_ROOF_6                = 5,
    WORGEN_ID_ROOF_7                = 6,

    WORGEN_ID_CATHEDRAL_1           = 7,
    WORGEN_ID_CATHEDRAL_2           = 8,
    WORGEN_ID_CATHEDRAL_3           = 9,
    WORGEN_ID_CATHEDRAL_4           = 10,
    WORGEN_ID_CATHEDRAL_5           = 11,
    WORGEN_ID_CATHEDRAL_6           = 12,
    WORGEN_ID_CATHEDRAL_7           = 13,
    WORGEN_ID_CATHEDRAL_8           = 14,
    WORGEN_ID_CATHEDRAL_9           = 15,

    NPC_WORGEN_RUNT_SPELL           = 35188,
};

Position const runtSpellSummonJumpPos = { -1671.915f, 1446.734f, 52.28712f };

class npc_worgen_runt : public CreatureScript
{
    public:
        npc_worgen_runt() :  CreatureScript("npc_worgen_runt") { }

        struct npc_worgen_runtAI : public ScriptedAI
        {
            npc_worgen_runtAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _worgenID = 0;
                _wayPointCounter = 0;
                _jumped = false;
                _playerGuid = ObjectGuid::Empty;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _events.SetPhase(PHASE_COMBAT);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->setActive(true); // we are in a phased and cut off map so we're fine to use that here
                _events.SetPhase(PHASE_ROOF);
                _events.ScheduleEvent(EVENT_FORCE_DESPAWN, Seconds(70), 0, PHASE_ROOF);
                _playerGuid = summoner->GetGUID();
                if (me->GetEntry() == NPC_WORGEN_RUNT_SPELL)
                    me->GetMotionMaster()->MoveJump(runtSpellSummonJumpPos, 16.0f, 4.371286f);
            }

            void DoAction(int32 action) override
            {
                _worgenID = action;
                switch (_worgenID) // ugly as fuck but needed for individual controls
                {
                    // House roof cases
                    case WORGEN_ID_ROOF_1:
                        _wayPointCounter = runtHousePathSize1;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize1, worgenRuntHousePath1, runtHousePathSize1);
                        break;
                    case WORGEN_ID_ROOF_2:
                        _wayPointCounter = runtHousePathSize2;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize2, worgenRuntHousePath2, runtHousePathSize2);
                        break;
                    case WORGEN_ID_ROOF_3:
                        _wayPointCounter = runtHousePathSize3;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize3, worgenRuntHousePath3, runtHousePathSize3);
                        break;
                    case WORGEN_ID_ROOF_4:
                        _wayPointCounter = runtHousePathSize4;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize4, worgenRuntHousePath4, runtHousePathSize4);
                        break;
                    case WORGEN_ID_ROOF_5:
                        _wayPointCounter = runtHousePathSize5;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize5, worgenRuntHousePath5, runtHousePathSize5);
                        break;
                    case WORGEN_ID_ROOF_6:
                        _wayPointCounter = runtHousePathSize6;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize6, worgenRuntHousePath6, runtHousePathSize6);
                        break;
                    case WORGEN_ID_ROOF_7:
                        _wayPointCounter = runtHousePathSize7;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize7, worgenRuntHousePath7, runtHousePathSize7);
                        break;
                    // Cathedral cases
                    case WORGEN_ID_CATHEDRAL_1:
                        _wayPointCounter = runtCathedralPathSize1;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize1, worgenRuntCathedralPath1, runtCathedralPathSize1);
                        break;
                    case WORGEN_ID_CATHEDRAL_2:
                        _wayPointCounter = runtCathedralPathSize2;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize2, worgenRuntCathedralPath1, runtCathedralPathSize2);
                        break;
                    case WORGEN_ID_CATHEDRAL_3:
                        _wayPointCounter = runtCathedralPathSize3;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize3, worgenRuntCathedralPath1, runtCathedralPathSize3);
                        break;
                    case WORGEN_ID_CATHEDRAL_4:
                        _wayPointCounter = runtCathedralPathSize4;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize4, worgenRuntCathedralPath1, runtCathedralPathSize4);
                        break;
                    case WORGEN_ID_CATHEDRAL_5:
                        _wayPointCounter = runtCathedralPathSize5;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize5, worgenRuntCathedralPath1, runtCathedralPathSize5);
                        break;
                    case WORGEN_ID_CATHEDRAL_6:
                        _wayPointCounter = runtCathedralPathSize6;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize6, worgenRuntCathedralPath1, runtCathedralPathSize6);
                        break;
                    case WORGEN_ID_CATHEDRAL_7:
                        _wayPointCounter = runtCathedralPathSize7;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize7, worgenRuntCathedralPath1, runtCathedralPathSize7);
                        break;
                    case WORGEN_ID_CATHEDRAL_8:
                        _wayPointCounter = runtCathedralPathSize8;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize8, worgenRuntCathedralPath1, runtCathedralPathSize8);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(Seconds(5));
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == _wayPointCounter && !_jumped)
                {
                    _jumped = true;
                    _events.ScheduleEvent(EVENT_JUMP_TO_PRISON, Milliseconds(1));
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() && !_events.IsInPhase(PHASE_ROOF))
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_FORCE_DESPAWN:
                            me->DespawnOrUnsummon();
                            break;
                        case EVENT_JUMP_TO_PRISON:
                            me->GetMotionMaster()->MoveJump(worgenRuntJumpPos[_worgenID], 16.0f, _worgenID < WORGEN_ID_CATHEDRAL_1 ? 19.2911f : frand(3.945607f, 4.852813f));
                            me->SetHomePosition(worgenRuntJumpPos[_worgenID]);
                            _events.ScheduleEvent(EVENT_AGGRO_PLAYER, Seconds(2));
                            break;
                        case EVENT_AGGRO_PLAYER:
                            if (Unit* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                                if (me->IsAIEnabled && me->GetHomePosition().IsInDist(player, 100.0f))
                                    me->AI()->AttackStart(player);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        private:
            uint32 _worgenID;
            uint32 _wayPointCounter;
            bool _jumped;
            ObjectGuid _playerGuid;
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_worgen_runtAI(creature);
        }
};

/*######
## Quest 14159 - The Rebel Lord's Arsenal
######*/

enum TheRebelLordsArsena
{
    PHASE_ID_SUMMON         = 170,
    PHASE_ID_WOUND          = 171,
    NPC_LORNA_CROWLEY       = 35378,
    NPC_GENERIC_TRIGGER_LAB = 35374,

    SPELL_SHOOT_INSTAKILL   = 67593,
    SPELL_COSMETIC_ATTACK   = 42880,
    SPELL_PULL_TO           = 67357,

    EVENT_COSMETIC_ATTACK   = 1,
    EVENT_JUMP_TO_PLAYER,
    EVENT_SHOOT_JOSIAH
};

Position const josiahJumpPos = { -1796.63f, 1427.73f, 12.4624f };

class npc_josiah_avery : public CreatureScript
{
    public:
        npc_josiah_avery() :  CreatureScript("npc_josiah_avery") { }

        struct npc_josiah_averyAI : public PassiveAI
        {
            npc_josiah_averyAI(Creature* creature) : PassiveAI(creature) { }

            void IsSummonedBy(Unit* summoner) override
            {
                PhasingHandler::AddPhase(me, PHASE_ID_SUMMON, true);
                PhasingHandler::AddPhase(me, PHASE_ID_WOUND, true);
                _playerGuid = summoner->GetGUID();
                _events.ScheduleEvent(EVENT_COSMETIC_ATTACK, Milliseconds(500));
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(Seconds(5));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_COSMETIC_ATTACK:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                            {
                                DoCast(player, SPELL_COSMETIC_ATTACK);
                                if (Creature* lorna = me->FindNearestCreature(NPC_LORNA_CROWLEY, 30.0f, true))
                                    if (Creature* labTrigger = lorna->FindNearestCreature(NPC_GENERIC_TRIGGER_LAB, 5.0f, true))
                                        labTrigger->CastSpell(player, SPELL_PULL_TO);

                                _events.ScheduleEvent(EVENT_JUMP_TO_PLAYER, Seconds(1));
                            }
                            break;
                        case EVENT_JUMP_TO_PLAYER:
                            me->GetMotionMaster()->MoveJump(josiahJumpPos, 10.0f, 14.18636f);
                            _events.ScheduleEvent(EVENT_SHOOT_JOSIAH, Milliseconds(500));
                            break;
                        case EVENT_SHOOT_JOSIAH:
                            if (Creature* lorna = me->FindNearestCreature(NPC_LORNA_CROWLEY, 30.0f, true))
                                lorna->CastSpell(me, SPELL_SHOOT_INSTAKILL, true);
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            ObjectGuid _playerGuid;
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_josiah_averyAI(creature);
        }
};

/*######
## Quest 14293 - Save Krennan Aranas
######*/

Position const greymanesHorseJumpPos = { -1676.16f, 1346.19f, 15.1349f };

enum GreymanesHorse
{
    SAY_ANNOUNCE_RESCUE     = 0,
    SAY_RESCUED             = 0,
    SAY_TRAPPED             = 0,

    PATH_KRENNAN_TREE       = 0,
    PATH_KRENNAN_BACK       = 1,

    EVENT_START_PATH_1      = 1,
    EVENT_START_PATH_2,
    EVENT_JUMP_TO_KRENNAN,
    EVENT_ANNOUNCE_RESCUE,
    EVENT_DISMOUNT_PLAYER,

    NPC_RESCUED_KRENNAN     = 35907,
    NPC_TRAPPED_KRENNAN     = 35753,
};

class npc_greymanes_horse : public CreatureScript
{
    public:
        npc_greymanes_horse() : CreatureScript("npc_greymanes_horse") { }

        struct npc_greymanes_horseAI : public VehicleAI
        {
            npc_greymanes_horseAI(Creature* creature) : VehicleAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _currentPath = PATH_KRENNAN_TREE;
            }

            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_START_PATH_1, Seconds(1));
                }
                else if (apply && passenger->GetEntry() == NPC_RESCUED_KRENNAN)
                    _events.ScheduleEvent(EVENT_START_PATH_2, Seconds(1));
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == pathSize1 && _currentPath == PATH_KRENNAN_TREE)
                    _events.ScheduleEvent(EVENT_JUMP_TO_KRENNAN, Milliseconds(1));
                else if (type == EFFECT_MOTION_TYPE && pointId == pathSize2 && _currentPath == PATH_KRENNAN_BACK)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START_PATH_1:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            _currentPath = PATH_KRENNAN_TREE;
                            me->GetMotionMaster()->MoveSmoothPath(pathSize1, greymanesHorsePath1, pathSize1);
                            break;
                        case EVENT_JUMP_TO_KRENNAN:
                            me->GetMotionMaster()->MoveJump(greymanesHorseJumpPos, 16.0f, 14.00968f);
                            _events.ScheduleEvent(EVENT_ANNOUNCE_RESCUE, Seconds(2));
                            break;
                        case EVENT_ANNOUNCE_RESCUE:
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                            {
                                Talk(SAY_ANNOUNCE_RESCUE, passenger);
                                if (Creature* krennan = me->FindNearestCreature(NPC_TRAPPED_KRENNAN, 30.0f, true))
                                    krennan->AI()->Talk(SAY_TRAPPED, passenger);
                            }
                            break;
                        case EVENT_START_PATH_2:
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            _currentPath = PATH_KRENNAN_BACK;
                            me->GetMotionMaster()->MoveSmoothPath(pathSize2, greymanesHorsePath2, pathSize2);
                            break;
                        case EVENT_DISMOUNT_PLAYER:
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(1))
                            {
                                if (Unit* player = me->GetVehicleKit()->GetPassenger(0))
                                {
                                    if (Creature* krennan = passenger->ToCreature())
                                    {
                                        std::vector<Unit*> storedAttackers;

                                        for (Unit* attacker : me->getAttackers())
                                            storedAttackers.push_back(attacker);

                                        for (Unit* attacker : storedAttackers)
                                        {
                                            if (Creature* creature = attacker->ToCreature())
                                                if (creature->IsAIEnabled)
                                                    creature->AI()->EnterEvadeMode();
                                        }

                                        player->ExitVehicle();
                                        krennan->AddUnitState(UNIT_STATE_ROOT);
                                        krennan->ExitVehicle();
                                        krennan->AI()->Talk(SAY_RESCUED, me);
                                        krennan->DespawnOrUnsummon(Seconds(7));
                                    }
                                }
                            }
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            EventMap _events;
            uint32 _currentPath;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_greymanes_horseAI(creature);
        }
};

/*######
## Quest 14212 - Sacrifices
######*/

enum CrowleysHorse
{
    EVENT_JUMP_OVER_BARRICADES_1 = 1,
    EVENT_JUMP_OVER_BARRICADES_2,
    EVENT_MOVE_PATH_MAIN_1,
    EVENT_MOVE_PATH_MAIN_2,
    EVENT_MOVE_OFF_PATH = 6,

    PATH_ID_CROWLEYS_HORSE_1    = 352310,
    PATH_ID_CROWLEYS_HORSE_2    = 352311,
    PATH_ID_CROWLEYS_HORSE_3    = 444280,

    SPELL_THROW_TORCH           = 67063,
    NPC_CROWLEYS_HORSE_2        = 44428,
};

Position const crowleysHorseJumpPos = { -1714.762f, 1673.16f, 20.49182f };
Position const crowleysHorseJumpPos2 = { -1566.71f, 1708.04f, 20.4849f };

class npc_crowleys_horse : public CreatureScript
{
    public:
        npc_crowleys_horse() : CreatureScript("npc_crowleys_horse") { }

        struct npc_crowleys_horseAI : public VehicleAI
        {
            npc_crowleys_horseAI(Creature* creature) : VehicleAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _currentPath = 0;
            }

            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply && passenger->GetTypeId() == TYPEID_PLAYER && me->GetEntry() != NPC_CROWLEYS_HORSE_2)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_JUMP_OVER_BARRICADES_1, Seconds(2));
                }
                else if (apply && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_MOVE_OFF_PATH, Seconds(2));
                }
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == WAYPOINT_MOTION_TYPE && pointId == 14 && _currentPath == PATH_ID_CROWLEYS_HORSE_1)
                    _events.ScheduleEvent(EVENT_JUMP_OVER_BARRICADES_2, Seconds(1));
                else if (type == WAYPOINT_MOTION_TYPE && pointId ==  15 && _currentPath == PATH_ID_CROWLEYS_HORSE_2)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
                else if (type == WAYPOINT_MOTION_TYPE && pointId == 16 && _currentPath == PATH_ID_CROWLEYS_HORSE_3)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JUMP_OVER_BARRICADES_1:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            me->GetMotionMaster()->MoveJump(crowleysHorseJumpPos, 16.0f, 18.56182f);
                            _events.ScheduleEvent(EVENT_MOVE_PATH_MAIN_1, Seconds(2));
                            break;
                        case EVENT_MOVE_PATH_MAIN_1:
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_1, false);
                            _currentPath = PATH_ID_CROWLEYS_HORSE_1;
                            break;
                        case EVENT_JUMP_OVER_BARRICADES_2:
                            me->GetMotionMaster()->MoveJump(crowleysHorseJumpPos2, 16.0f, 18.56182f);
                            _events.ScheduleEvent(EVENT_MOVE_PATH_MAIN_2, Seconds(2));
                            break;
                        case EVENT_MOVE_PATH_MAIN_2:
                            _currentPath = PATH_ID_CROWLEYS_HORSE_2;
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_2, false);
                            break;
                        case EVENT_DISMOUNT_PLAYER:
                        {
                            std::vector<Unit*> storedAttackers;

                            for (Unit* attacker : me->getAttackers())
                                storedAttackers.push_back(attacker);

                            for (Unit* attacker : storedAttackers)
                            {
                                if (Creature* creature = attacker->ToCreature())
                                    if (creature->IsAIEnabled)
                                        creature->AI()->EnterEvadeMode();
                            }

                            me->RemoveAurasDueToSpell(VEHICLE_SPELL_RIDE_HARDCODED);
                            me->DespawnOrUnsummon(Seconds(5));
                            break;
                        }
                        case EVENT_MOVE_OFF_PATH:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            _currentPath = PATH_ID_CROWLEYS_HORSE_3;
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_3, false);
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            EventMap _events;
            uint32 _currentPath;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_crowleys_horseAI(creature);
        }
};

/*######
## Gilnean Crow 50260
######*/

// Crows sit on the ground in clusters, in the fly animation tier with gravity off,
// and scatter when a Crow Scatter Trap 207417 pings them with 93275. A pinged crow
// stands up and 0.4 s later flies three straight legs at 8 yd/s: 7 yd out and 7 yd up
// in a random direction, the same again turned 160 degrees, then 10-29 yd nearly level
// in a new random direction. It is gone 4 s after the ping, mid-leg, and its spawn
// point puts the next one out on the spawn's respawn timer. The legs go out as raw
// splines: a point generator would path-find toward a spot in the air.
//
// The template carries CREATURE_FLAG_EXTRA_NO_MOVE_FLAGS_UPDATE so the script owns the
// movement flags: gravity stays off while the crow sits, which is what makes the first
// leg a flying spline rather than a run up an invisible ramp. Reset also clears the
// fall the core's death-fall leaves on a despawned flyer, and the crow is taken off the
// clients before the despawn so that fall is never shown.
enum GilneanCrow
{
    SPELL_PING_GILNEAN_CROW = 93275,

    EVENT_CROW_LEG_1        = 1,
    EVENT_CROW_LEG_2        = 2,
    EVENT_CROW_LEG_3        = 3,
    EVENT_CROW_DESPAWN      = 4,

    ANIM_TIER_FLY           = 3
};

struct npc_gilnean_crow : public PassiveAI
{
    npc_gilnean_crow(Creature* creature) : PassiveAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _scattered = false;
        me->SetFall(false);
        me->SetDisableGravity(true);
        me->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, ANIM_TIER_FLY);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_PING_GILNEAN_CROW || _scattered)
            return;

        _scattered = true;
        _heading = frand(0.0f, float(M_PI * 2));
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _events.ScheduleEvent(EVENT_CROW_LEG_1, 400ms);
        _events.ScheduleEvent(EVENT_CROW_LEG_2, 1600ms);
        _events.ScheduleEvent(EVENT_CROW_LEG_3, 2800ms);
        _events.ScheduleEvent(EVENT_CROW_DESPAWN, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CROW_LEG_1:
                    Fly(_heading, 7.1f, 7.1f);
                    break;
                case EVENT_CROW_LEG_2:
                    _heading += float(M_PI * 160.0 / 180.0);
                    Fly(_heading, 7.1f, 7.1f);
                    break;
                case EVENT_CROW_LEG_3:
                    Fly(frand(0.0f, float(M_PI * 2)), frand(10.0f, 29.0f), frand(1.0f, 6.0f));
                    break;
                case EVENT_CROW_DESPAWN:
                    me->DestroyForNearbyPlayers();
                    me->DespawnOrUnsummon(0, Seconds(me->GetRespawnDelay()));
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Fly(float heading, float distance, float climb)
    {
        Movement::MoveSplineInit init(me);
        init.MoveTo(me->GetPositionX() + std::cos(heading) * distance, me->GetPositionY() + std::sin(heading) * distance, me->GetPositionZ() + climb, false);
        init.SetFly();
        init.SetVelocity(8.0f);
        init.Launch();
    }

    EventMap _events;
    float _heading = 0.0f;
    bool _scattered = false;
};

const uint32 WorgenOrCitizen[] =
{
    34981, 35660, 35836
};

/// 195327
class go_merchant_square_door : public GameObjectScript
{
public:
    go_merchant_square_door() : GameObjectScript("go_merchant_square_door") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        int Random = rand32() % (sizeof(WorgenOrCitizen) / sizeof(uint32));

        if (go->GetGoType() == GAMEOBJECT_TYPE_GOOBER)
        {
            player->SummonCreature(WorgenOrCitizen[Random], go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), go->GetAngle(player), TEMPSUMMON_TIMED_DESPAWN, 30000);
        }

        return true;
    }
};

void AddSC_gilneas_c1()
{
    RegisterCreatureAI(npc_panicked_citizen_runner);
    RegisterCreatureAI(npc_shadowy_figure);
    new npc_frightened_citizen();
    new npc_worgen_runt();
    new npc_josiah_avery();
    new npc_greymanes_horse();
    new npc_crowleys_horse();
    RegisterCreatureAI(npc_gilnean_crow);
    new go_merchant_square_door();
}
