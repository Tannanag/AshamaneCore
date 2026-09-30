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
#include "Containers.h"
#include "CreatureTextMgr.h"
#include "GameObjectAI.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "PhaseShift.h"
#include "PhasingHandler.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellPackets.h"
#include "Spell.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "Transport.h"
#include "Vehicle.h"
#include "WaypointManager.h"
#include <array>
#include <unordered_set>

/*######
## Duskhaven Villager 36453 - the runner
######*/

// One spawn point by Fenegan Cobbler puts out a villager who runs six legs across the
// square at his run speed of 8 yd/s and vanishes where the route ends; the next one sets
// off 57-75 s after the last. It is one spawn for 181, 182 and 183, so one clock whatever
// the phase. The route is the waypoint_data path the spawn's creature_addon names, node 1
// on the spawn point, run as a single spline from UpdateAI (JustRespawned does not fire
// on the first grid load). On arrival the villager despawns with the rest of a freshly
// rolled period as the respawn timer. A runner never flinches at a quake.
uint32 const RunnerPeriodMin = 57;
uint32 const RunnerPeriodMax = 75;

struct npc_duskhaven_villager_runner : public NullCreatureAI
{
    npc_duskhaven_villager_runner(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        _alive = 0;
        _running = false;
    }

    void UpdateAI(uint32 diff) override
    {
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
            _alive = 0;
            return;
        }

        if (!me->movespline->Finalized())
            return;

        uint32 period = urand(RunnerPeriodMin, RunnerPeriodMax);
        uint32 ran = _alive / IN_MILLISECONDS;
        _running = false;
        me->DespawnOrUnsummon(0, Seconds(period > ran ? period - ran : 1));
    }

private:
    static constexpr uint32 POINT_ROUTE_END = 1;

    uint32 _alive = 0;
    bool _running = false;
};

/*######
## Quest 14313 - Among Humans Again, the turn-in
######*/

// Gwen welcomes the player back in the tick the quest is handed in to Krennan, and
// Krennan adds his warning 6.7 s later. Each turn-in runs its own pair of lines.
enum AmongHumansAgain
{
    QUEST_AMONG_HUMANS_AGAIN        = 14313,

    NPC_GWEN_ARMSTEAD               = 34571,

    SAY_GWEN_WELCOME_BACK           = 0,
    SAY_KRENNAN_EXERCISE_CAUTION    = 0
};

float const GwenSearchRange = 15.0f;

struct npc_duskhaven_krennan_aranas : public ScriptedAI
{
    npc_duskhaven_krennan_aranas(Creature* creature) : ScriptedAI(creature) { }

    void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() != QUEST_AMONG_HUMANS_AGAIN)
            return;

        if (Creature* gwen = me->FindNearestCreature(NPC_GWEN_ARMSTEAD, GwenSearchRange))
            gwen->AI()->Talk(SAY_GWEN_WELCOME_BACK, player);

        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.Schedule(Milliseconds(6700), [this, playerGuid](TaskContext /*context*/)
        {
            Talk(SAY_KRENNAN_EXERCISE_CAUTION, ObjectAccessor::GetPlayer(*me, playerGuid));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

/*######
## Duskhaven Villager 36453 - the crowd in Greymane Manor
######*/

// The villagers waiting in the manor hall talk among themselves, each every 6-25 s. They
// take no part in the quakes.
uint32 const ManorVillagerTalkMinMs = 6000;
uint32 const ManorVillagerTalkMaxMs = 25000;

struct npc_greymane_manor_villager : public NullCreatureAI
{
    npc_greymane_manor_villager(Creature* creature) : NullCreatureAI(creature),
        _talkTimer(urand(0, ManorVillagerTalkMaxMs)) { }

    void UpdateAI(uint32 diff) override
    {
        if (_talkTimer > diff)
        {
            _talkTimer -= diff;
            return;
        }

        _talkTimer = urand(ManorVillagerTalkMinMs, ManorVillagerTalkMaxMs);
        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
    }

private:
    uint32 _talkTimer;
};

/*######
## Duskhaven quakes - phases 181 to 183
######*/

// One clock for the whole map: every 60-120 s each player in 181, 182 or 183 casts that
// phase's Cataclysm, all in the same tick. Each Duskhaven Villager in sight of a quaking
// player flinches with even odds, once per tick however many players see it; now and then
// an exclamation or a cower comes with a line.
enum DuskhavenQuake
{
    MAP_GILNEAS                 = 654,

    PHASE_DUSKHAVEN_181         = 181,
    PHASE_DUSKHAVEN_182         = 182,
    PHASE_DUSKHAVEN_183         = 183,

    SPELL_CATACLYSM_181         = 80133,
    SPELL_CATACLYSM_182         = 68953,
    SPELL_CATACLYSM_183         = 80134,

    NPC_DUSKHAVEN_VILLAGER      = 36453,

    SAY_NOT_ANOTHER_ONE         = 0,
    SAY_END_IS_UPON_US          = 1
};

uint32 const QuakeIntervalMin   = 60 * IN_MILLISECONDS;
uint32 const QuakeIntervalMax   = 120 * IN_MILLISECONDS;
float const VillagerFlinchRange = 100.0f;

std::array<Emote, 5> const VillagerFlinches =
{
    EMOTE_ONESHOT_CRY, EMOTE_ONESHOT_COWER, EMOTE_ONESHOT_EXCLAMATION, EMOTE_ONESHOT_NO, EMOTE_ONESHOT_DODGE
};

static uint32 GetQuakeSpell(Player const* player)
{
    PhaseShift const& phaseShift = player->GetPhaseShift();
    if (phaseShift.HasPhase(PHASE_DUSKHAVEN_183))
        return SPELL_CATACLYSM_183;
    if (phaseShift.HasPhase(PHASE_DUSKHAVEN_182))
        return SPELL_CATACLYSM_182;
    if (phaseShift.HasPhase(PHASE_DUSKHAVEN_181))
        return SPELL_CATACLYSM_181;
    return 0;
}

static void VillagerFlinch(Creature* villager)
{
    Emote emote = Trinity::Containers::SelectRandomContainerElement(VillagerFlinches);
    villager->HandleEmoteCommand(emote);

    if (!roll_chance_i(10))
        return;

    if (emote == EMOTE_ONESHOT_EXCLAMATION)
        sCreatureTextMgr->SendChat(villager, SAY_NOT_ANOTHER_ONE);
    else if (emote == EMOTE_ONESHOT_COWER)
        sCreatureTextMgr->SendChat(villager, SAY_END_IS_UPON_US);
}

class map_gilneas_duskhaven_quakes : public WorldMapScript
{
public:
    map_gilneas_duskhaven_quakes() : WorldMapScript("map_gilneas_duskhaven_quakes", MAP_GILNEAS),
        _quakeTimer(urand(QuakeIntervalMin, QuakeIntervalMax)) { }

    void OnUpdate(Map* map, uint32 diff) override
    {
        if (_quakeTimer > diff)
        {
            _quakeTimer -= diff;
            return;
        }

        _quakeTimer = urand(QuakeIntervalMin, QuakeIntervalMax);

        std::unordered_set<Creature*> villagers;
        for (MapReference const& ref : map->GetPlayers())
        {
            Player* player = ref.GetSource();
            uint32 spellId = GetQuakeSpell(player);
            if (!spellId)
                continue;

            player->CastSpell(player, spellId, true);

            std::list<Creature*> nearby;
            player->GetCreatureListWithEntryInGrid(nearby, NPC_DUSKHAVEN_VILLAGER, VillagerFlinchRange);
            for (Creature* villager : nearby)
                if (villager->IsAlive() && player->IsInPhase(villager) && !dynamic_cast<npc_duskhaven_villager_runner*>(villager->AI())
                    && !dynamic_cast<npc_greymane_manor_villager*>(villager->AI()))
                    villagers.insert(villager);
        }

        for (Creature* villager : villagers)
            if (roll_chance_i(50))
                VillagerFlinch(villager);
    }

private:
    uint32 _quakeTimer;
};

/*######
## Quest 14348 - You Can't Take 'Em Alone
######*/

// A keg tossed onto an abomination (69094 → 68555) makes it grumble a line and stand still
// facing the thrower. 1.1-2.7 s later Liam fires 68559 at it from wherever he is; the bullet
// travels at 30 yd/s and the abomination blows up where it lands: 68560 turns it into an
// invisible man, bones and poison fly, the thrower gets the credit and the remains despawn
// 5.8 s later. Killing one by hand gives nothing. If Liam is not around the keg goes off
// on its own.
// In a fight it starts Restitching whenever it is below half health, again after each one.
enum YouCantTakeEmAlone
{
    NPC_PRINCE_LIAM_GREYMANE        = 36140,
    NPC_HORRID_ABOMINATION          = 36231,
    NPC_ABOMINATION_CREDIT          = 36233,

    SPELL_TOSS_KEG                  = 69094,
    SPELL_KEG_PLACED                = 68555,
    SPELL_LIAM_SHOOT_ABOMINATION    = 68559,
    SPELL_ABOMINATION_EXPLOSION     = 68560,
    SPELL_EXPLOSION_POISON          = 42266,
    SPELL_EXPLOSION_BONE            = 42267,
    SPELL_EXPLOSION_BONE_2          = 42274,
    SPELL_RESTITCHING               = 68864,

    SAY_ABOMINATION_KEG             = 0,
    EMOTE_RESTITCHING               = 1
};

uint32 const RestitchingHealthPct       = 50;
float const LiamShotRange               = 150.0f;
uint32 const ExplosionPoisonCount       = 11;
uint32 const ExplosionBoneCount         = 6;
uint32 const ExplosionBone2Count        = 4;
Milliseconds const LiamShotDelayMin     = Milliseconds(1100);
Milliseconds const LiamShotDelayMax     = Milliseconds(2700);
Milliseconds const NoLiamFuse           = Milliseconds(2500);
Milliseconds const MissedShotFuse       = Milliseconds(6000);
uint32 const ExplosionRemainsMs         = 5800;

struct npc_horrid_abomination : public ScriptedAI
{
    npc_horrid_abomination(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _thrower.Clear();
        _kegged = false;
        _exploded = false;
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_kegged)
            return;

        ScriptedAI::EnterEvadeMode(why);
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_KEG_PLACED:
                KegPlaced(caster);
                break;
            case SPELL_LIAM_SHOOT_ABOMINATION:
                Explode();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_kegged || !UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (HealthBelowPct(RestitchingHealthPct) && !me->HasAura(SPELL_RESTITCHING))
        {
            if (me->CastSpell(me, SPELL_RESTITCHING, false))
                Talk(EMOTE_RESTITCHING);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void KegPlaced(Unit* thrower)
    {
        if (_kegged)
            return;

        _kegged = true;
        _thrower = thrower->GetGUID();

        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetFacingToObject(thrower);
        Talk(SAY_ABOMINATION_KEG, thrower);

        _scheduler.Schedule(LiamShotDelayMin, LiamShotDelayMax, [this](TaskContext /*context*/)
        {
            Creature* liam = me->FindNearestCreature(NPC_PRINCE_LIAM_GREYMANE, LiamShotRange);
            if (!liam)
            {
                _scheduler.Schedule(NoLiamFuse, [this](TaskContext /*context*/) { Explode(); });
                return;
            }

            if (!liam->IsInCombat())
                liam->SetFacingToObject(me);
            liam->CastSpell(me, SPELL_LIAM_SHOOT_ABOMINATION, true);

            _scheduler.Schedule(MissedShotFuse, [this](TaskContext /*context*/) { Explode(); });
        });
    }

    void Explode()
    {
        if (!_kegged || _exploded)
            return;

        _exploded = true;
        _scheduler.CancelAll();

        me->RemoveAurasDueToSpell(SPELL_KEG_PLACED);
        DoCastSelf(SPELL_ABOMINATION_EXPLOSION, true);
        for (uint32 i = 0; i < ExplosionPoisonCount; ++i)
            DoCastSelf(SPELL_EXPLOSION_POISON, true);
        for (uint32 i = 0; i < ExplosionBoneCount; ++i)
            DoCastSelf(SPELL_EXPLOSION_BONE, true);
        for (uint32 i = 0; i < ExplosionBone2Count; ++i)
            DoCastSelf(SPELL_EXPLOSION_BONE_2, true);

        if (Player* thrower = ObjectAccessor::GetPlayer(*me, _thrower))
            thrower->KilledMonsterCredit(NPC_ABOMINATION_CREDIT);

        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(ExplosionRemainsMs);
    }

    TaskScheduler _scheduler;
    ObjectGuid _thrower;
    bool _kegged = false;
    bool _exploded = false;
};

// Black Gunpowder Keg 49202: only onto a Horrid Abomination that does not already carry one.
class spell_gilneas_toss_keg : public SpellScript
{
    PrepareSpellScript(spell_gilneas_toss_keg);

    SpellCastResult CheckTarget()
    {
        Unit* target = GetExplTargetUnit();
        if (!target || target->GetEntry() != NPC_HORRID_ABOMINATION || !target->IsAlive() || target->HasAura(SPELL_KEG_PLACED))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_gilneas_toss_keg::CheckTarget);
    }
};

/*######
## Duskhaven square - Liam and the watchmen against the Forsaken Invaders, phase 182
######*/

// Neither side can finish the other: the invaders, Liam and the watchmen all stop at 85 %
// against NPCs (creature_sparring_template), so the fighting in the square only ends when a
// player kills an invader. The watchmen are rooted by their template and answer whatever
// comes at them with Shoot and Cleave (SmartAI).
enum DuskhavenSquare
{
    NPC_FORSAKEN_INVADER            = 34511,
    NPC_DUSKHAVEN_WATCHMAN          = 36211,

    SPELL_LIAM_THROW_BOTTLE         = 68552,
    SPELL_LIAM_SHOOT                = 6660,

    EVENT_LIAM_SCAN                 = 1,
    EVENT_LIAM_READY_GUN,
    EVENT_LIAM_SHOOT,
    EVENT_LIAM_CHARGE,
    EVENT_LIAM_NEXT_TARGET
};

// Liam takes on every invader that comes within 25 yd of his post, one at a time and only the
// ones he picks: he throws a bottle at it (a 4 s stun), shoots it 2.5 s later and runs in
// 2.4 s after that. 8-20 s into a fight he picks the next one the same way; with nobody left
// in reach he goes back to his post. His react state is passive so that an invader on his
// threat list never pulls him off the one he chose.
// 1.2 s after the bottle he lets go of the fight he is in and holds his gun for the shot: while
// SMSG_ATTACK_START stands the client keeps him in melee posture and draws only hand slots 0
// and 1, and with his dagger sheathed as the drawn weapon (SheathState 1) the gun in slot 2 is
// not drawn for the shot either. He takes the dagger back when he runs in.
float const LiamReach               = 25.0f;
float const LiamBottleRange         = 50.0f;
float const LiamShootMinRange       = 5.0f;
float const LiamShootMaxRange       = 30.0f;

struct npc_duskhaven_prince_liam : public ScriptedAI
{
    npc_duskhaven_prince_liam(Creature* creature) : ScriptedAI(creature)
    {
        me->SetNoCallAssistance(true);
    }

    void Reset() override
    {
        _events.Reset();
        _next.Clear();
        // Unit::AttackStop clears it, and evading goes through AttackStop.
        me->SetNoCallAssistance(true);
        me->SetSheath(SHEATH_STATE_MELEE);
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_LIAM_SCAN, Seconds(1));
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LIAM_SCAN:
                    if (!me->GetVictim() && _next.IsEmpty() && !me->IsInEvadeMode())
                    {
                        if (Creature* invader = FindInvader())
                            TakeOn(invader);
                        else if (me->IsInCombat())
                            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    }
                    _events.Repeat(Seconds(1));
                    break;
                case EVENT_LIAM_READY_GUN:
                    if (GetNext())
                    {
                        if (me->AttackStop())
                            me->SetNoCallAssistance(true);
                        me->SetSheath(SHEATH_STATE_RANGED);
                        _events.ScheduleEvent(EVENT_LIAM_SHOOT, Milliseconds(1300));
                    }
                    else
                        _next.Clear();
                    break;
                case EVENT_LIAM_SHOOT:
                    if (Creature* invader = GetNext())
                    {
                        float dist = me->GetDistance(invader);
                        if (dist > LiamShootMinRange && dist < LiamShootMaxRange)
                            me->CastSpell(invader, SPELL_LIAM_SHOOT, false);
                        _events.ScheduleEvent(EVENT_LIAM_CHARGE, Milliseconds(2400));
                    }
                    else
                    {
                        _next.Clear();
                        me->SetSheath(SHEATH_STATE_MELEE);
                    }
                    break;
                case EVENT_LIAM_CHARGE:
                    me->SetSheath(SHEATH_STATE_MELEE);
                    if (Creature* invader = GetNext())
                    {
                        AttackStart(invader);
                        _events.ScheduleEvent(EVENT_LIAM_NEXT_TARGET, Seconds(8), Seconds(20));
                    }
                    _next.Clear();
                    break;
                case EVENT_LIAM_NEXT_TARGET:
                    if (Creature* invader = FindInvader())
                        TakeOn(invader);
                    else
                        _events.Repeat(Seconds(3));
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim() || !me->GetVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void TakeOn(Creature* invader)
    {
        _events.CancelEvent(EVENT_LIAM_NEXT_TARGET);
        _next = invader->GetGUID();
        if (me->IsWithinDistInMap(invader, LiamBottleRange))
            me->CastSpell(invader, SPELL_LIAM_THROW_BOTTLE, false);
        _events.ScheduleEvent(EVENT_LIAM_READY_GUN, Milliseconds(1200));
    }

    Creature* GetNext() const
    {
        Creature* invader = ObjectAccessor::GetCreature(*me, _next);
        if (!invader || !invader->IsAlive() || !InReach(invader))
            return nullptr;
        return invader;
    }

    bool InReach(Creature const* invader) const
    {
        return invader->GetExactDist2d(&me->GetHomePosition()) <= LiamReach;
    }

    // One that is already hitting him comes first, then the nearest.
    Creature* FindInvader() const
    {
        std::list<Creature*> invaders;
        me->GetCreatureListWithEntryInGrid(invaders, NPC_FORSAKEN_INVADER, LiamReach + me->GetExactDist2d(&me->GetHomePosition()));

        Creature* best = nullptr;
        bool bestOnMe = false;
        for (Creature* invader : invaders)
        {
            if (!invader->IsAlive() || invader == me->GetVictim() || !InReach(invader))
                continue;
            if (!me->IsValidAttackTarget(invader) || !me->IsWithinLOSInMap(invader))
                continue;

            bool onMe = invader->GetVictim() == me;
            if (!best || (onMe && !bestOnMe) || (onMe == bestOnMe && me->GetDistance(invader) < me->GetDistance(best)))
            {
                best = invader;
                bestOnMe = onMe;
            }
        }
        return best;
    }

    EventMap _events;
    ObjectGuid _next;
};

// A runner waits 3.6 s where it appears, runs its route into the square at 6 yd/s and goes for
// the nearest watchman or Liam, preferring one that nobody else is on yet. Once it has got
// there, the square is its home: it stays after a fight and takes on the next defender. One
// that is pulled away before it arrives goes back to where it appeared and sets off again.
// Until it arrives the defenders are 60-130 yd from its home, past the leash, so while it
// fights its combat distance is raised.
struct ForsakenInvaderRoute
{
    Position Spawn;
    Position Arrival;
};

std::array<ForsakenInvaderRoute, 3> const ForsakenInvaderRoutes =
{ {
    { { -2001.531f, 2276.880f, 31.169f }, { -1941.788f, 2288.373f, 38.950f } },
    { { -2037.419f, 2414.785f, 14.116f }, { -1934.698f, 2333.321f, 34.996f } },
    { { -2032.931f, 2391.498f, 17.787f }, { -1953.416f, 2318.434f, 34.502f } }
} };

uint32 const InvaderRunnerWaitMs        = 3600;
uint32 const InvaderRunnerScanMs        = 2000;
float const InvaderRunnerDefenderReach  = 30.0f;
float const InvaderRunnerLeashExtra     = 100.0f;

struct npc_forsaken_invader_runner : public ScriptedAI
{
    npc_forsaken_invader_runner(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->m_CombatDistance = 0.0f;
        _route = nullptr;

        float x, y, z;
        me->GetRespawnPosition(x, y, z);
        Position spawn(x, y, z);
        for (ForsakenInvaderRoute const& route : ForsakenInvaderRoutes)
            if (route.Spawn.GetExactDist2d(&spawn) < 1.0f)
                _route = &route;

        _posted = _route && me->GetHomePosition().GetExactDist2d(&_route->Arrival) < 1.0f;
        _running = false;
        _arrived = false;
        _timer = _posted ? InvaderRunnerScanMs : InvaderRunnerWaitMs;
    }

    void JustReachedHome() override
    {
        me->m_CombatDistance = 0.0f;
    }

    void AttackStart(Unit* who) override
    {
        if (!who)
            return;

        me->SetNoCallAssistance(true);
        if (!_posted)
            me->m_CombatDistance = InvaderRunnerLeashExtra;
        _running = false;

        ScriptedAI::AttackStart(who);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ARRIVAL)
            _arrived = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (!_route || me->IsInEvadeMode())
            return;

        if (_arrived)
        {
            _arrived = false;
            _running = false;
            _posted = true;
            me->SetHomePosition(me->GetPosition());
            _timer = 0;
        }

        if (_running)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        if (_posted)
        {
            _timer = InvaderRunnerScanMs;
            if (Unit* defender = FindDefender())
                AttackStart(defender);
            return;
        }

        _running = true;
        me->GetMotionMaster()->MovePoint(POINT_ARRIVAL, _route->Arrival);
    }

private:
    static constexpr uint32 POINT_ARRIVAL = 1;

    Unit* FindDefender() const
    {
        std::list<Creature*> defenders;
        me->GetCreatureListWithEntryInGrid(defenders, NPC_DUSKHAVEN_WATCHMAN, InvaderRunnerDefenderReach);
        me->GetCreatureListWithEntryInGrid(defenders, NPC_PRINCE_LIAM_GREYMANE, InvaderRunnerDefenderReach);

        Creature* best = nullptr;
        for (Creature* defender : defenders)
        {
            if (!defender->IsAlive() || !me->IsValidAttackTarget(defender) || !me->IsWithinLOSInMap(defender))
                continue;
            if (!best || defender->getAttackers().size() < best->getAttackers().size()
                || (defender->getAttackers().size() == best->getAttackers().size() && me->GetDistance(defender) < me->GetDistance(best)))
                best = defender;
        }
        return best;
    }

    ForsakenInvaderRoute const* _route = nullptr;
    uint32 _timer = 0;
    bool _posted = false;
    bool _running = false;
    bool _arrived = false;
};

/*######
## Forsaken Footsoldier 36236 - the shore in phase 182
######*/

// A footsoldier stands with its sword ready and goes for players who come near. The ones
// landed beside a watchman's post on the shore go for him 0.3-6 s after they appear, and the
// two keep at it until a player ends it: neither can kill the other. Back from a fight, a
// footsoldier takes the watchman on again. The watchman answers in the same moment.
uint32 const FootsoldierFirstScanMinMs  = 300;
uint32 const FootsoldierFirstScanMaxMs  = 6000;
uint32 const FootsoldierScanMs          = 2000;
float const FootsoldierWatchmanReach    = 20.0f;

struct npc_forsaken_footsoldier : public ScriptedAI
{
    npc_forsaken_footsoldier(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _timer = urand(FootsoldierFirstScanMinMs, FootsoldierFirstScanMaxMs);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (me->IsInEvadeMode())
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = FootsoldierScanMs;
        Creature* watchman = me->FindNearestCreature(NPC_DUSKHAVEN_WATCHMAN, FootsoldierWatchmanReach);
        if (!watchman || !me->IsValidAttackTarget(watchman) || !me->IsWithinLOSInMap(watchman))
            return;

        me->SetNoCallAssistance(true);
        AttackStart(watchman);
        if (!watchman->GetVictim() && watchman->IsAIEnabled)
        {
            watchman->SetNoCallAssistance(true);
            watchman->AI()->AttackStart(me);
        }
    }

private:
    uint32 _timer = 0;
};

/*######
## Quest 14368 - Save the Children!
######*/

// The player clicks a child and says the line the spell names. The child hands over to a
// copy of itself on the same spot, and the copy answers 2.4-3.3 s later, runs for the Allens'
// storm cellar 2.2-3.6 s after that and is gone when it gets there; the child is back on its
// spot a moment later. The one that runs is never shown again: a spawn re-created half a
// second after vanishing at the cellar slid back to its spot on the client.
// James counts at the click, his sisters when they answer. Cynthia cries until she is found.
enum SaveTheChildren
{
    NPC_CYNTHIA                     = 36287,
    NPC_ASHLEY                      = 36288,
    NPC_JAMES                       = 36289,

    SPELL_SAVE_JAMES                = 68596,
    SPELL_SAVE_CYNTHIA              = 68597,
    SPELL_SAVE_ASHLEY               = 68598,

    SAY_CHILD_RESCUED               = 1,

    GUID_CHILD_RESCUER              = 1
};

struct FrightenedChild
{
    uint32 Entry;
    uint32 SaveSpell;
    bool CreditOnClick;
    bool Cries;
    std::vector<Position> Route;
};

// James goes round the south-east corner of the house, not through it.
std::array<FrightenedChild, 3> const FrightenedChildren =
{ {
    { NPC_JAMES,   SPELL_SAVE_JAMES,   true,  false, { { -1917.50f, 2546.50f, 1.40f }, { -1912.78f, 2558.72f, 1.39f } } },
    { NPC_ASHLEY,  SPELL_SAVE_ASHLEY,  false, false, { { -1923.28f, 2552.31f, 12.73f }, { -1920.02f, 2558.05f, 7.06f } } },
    { NPC_CYNTHIA, SPELL_SAVE_CYNTHIA, false, true,  { { -1970.01f, 2516.75f, 1.46f }, { -1947.47f, 2515.52f, 2.23f }, { -1926.54f, 2519.31f, 2.13f } } }
} };

Milliseconds const ChildAnswerMin       = Milliseconds(2400);
Milliseconds const ChildAnswerMax       = Milliseconds(3300);
Milliseconds const ChildRunMin          = Milliseconds(2200);
Milliseconds const ChildRunMax          = Milliseconds(3600);
Milliseconds const ChildCryInterval     = Milliseconds(1200);
uint32 const ChildRunnerLifetimeMs      = 30 * IN_MILLISECONDS;
Seconds const ChildRespawnFallback      = Seconds(30);

struct npc_gilneas_frightened_child : public ScriptedAI
{
    npc_gilneas_frightened_child(Creature* creature) : ScriptedAI(creature), _runner(creature->IsSummon())
    {
        for (FrightenedChild const& child : FrightenedChildren)
            if (child.Entry == me->GetEntry())
                _child = &child;
    }

    void Reset() override
    {
        if (_runner)
            return;

        _scheduler.CancelAll();
        _runnerGuid.Clear();

        if (_child && _child->Cries)
            _scheduler.Schedule(ChildCryInterval, [this](TaskContext context)
            {
                me->HandleEmoteCommand(EMOTE_ONESHOT_CRY);
                context.Repeat();
            });
    }

    // The child on its spot: hand over to a runner and wait for it to reach the cellar.
    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (_runner || !_child || spell->Id != _child->SaveSpell)
            return;

        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (_child->CreditOnClick)
            player->KilledMonsterCredit(_child->Entry);

        if (Creature* runner = ObjectAccessor::GetCreature(*me, _runnerGuid))
        {
            runner->AI()->SetGUID(player->GetGUID(), GUID_CHILD_RESCUER);
            return;
        }

        Creature* runner = me->SummonCreature(me->GetEntry(), me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, ChildRunnerLifetimeMs);
        if (!runner)
            return;

        _runnerGuid = runner->GetGUID();
        runner->AI()->SetGUID(player->GetGUID(), GUID_CHILD_RESCUER);
        me->DespawnOrUnsummon(0, ChildRespawnFallback);
    }

    // The runner.
    void IsSummonedBy(Unit* /*summoner*/) override
    {
        if (!_runner || !_child)
            return;

        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

        _scheduler.Schedule(ChildAnswerMin, ChildAnswerMax, [this](TaskContext /*context*/)
        {
            Talk(SAY_CHILD_RESCUED, _rescuers.empty() ? nullptr : ObjectAccessor::GetPlayer(*me, _rescuers.front()));
            if (!_child->CreditOnClick)
                for (ObjectGuid const& rescuer : _rescuers)
                    if (Player* credited = ObjectAccessor::GetPlayer(*me, rescuer))
                        credited->KilledMonsterCredit(_child->Entry);

            _scheduler.Schedule(ChildRunMin, ChildRunMax, [this](TaskContext /*context*/)
            {
                // MoveSmoothPath overwrites the first point with the current position.
                std::vector<Position> route;
                route.reserve(_child->Route.size() + 1);
                route.push_back(me->GetPosition());
                route.insert(route.end(), _child->Route.begin(), _child->Route.end());
                me->GetMotionMaster()->MoveSmoothPath(POINT_CELLAR, route.data(), route.size(), false, false);
                _running = true;
            });
        });
    }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id == GUID_CHILD_RESCUER && std::find(_rescuers.begin(), _rescuers.end(), guid) == _rescuers.end())
            _rescuers.push_back(guid);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_running || !me->movespline->Finalized())
            return;

        _running = false;
        if (Creature* spot = ObjectAccessor::GetCreature(*me, me->ToTempSummon()->GetSummonerGUID()))
            if (!spot->IsAlive())
                spot->SetRespawnTime(1);
        me->DespawnOrUnsummon();
    }

private:
    static constexpr uint32 POINT_CELLAR = 1;

    FrightenedChild const* _child = nullptr;
    bool const _runner;
    TaskScheduler _scheduler;
    ObjectGuid _runnerGuid;
    std::vector<ObjectGuid> _rescuers;
    bool _running = false;
};

// 68596 / 68597 / 68598: the player says the broadcast text in the script effect.
class spell_gilneas_save_the_children : public SpellScript
{
    PrepareSpellScript(spell_gilneas_save_the_children);

    void HandleSay(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitUnit()->ToPlayer())
            player->Say(uint32(GetEffectValue()), player);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_save_the_children::HandleSay, EFFECT_ALL, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

/*######
## Forsaken Catapult 36283 and Forsaken Machinist 36292 - the shore in phase 182
######*/

// While its Machinist sits in seat 2 a catapult lobs a Fiery Boulder every 4.8-9.7 s at one
// of the triggers round the Allens' farmstead. With the Machinist dead a player can ride it
// (seat 0) and drive it about the Duskmist Shore. Launch, aimed at a ship's deck, moves the
// player to seat 1 and throws them onto the deck 1.5 s later; aimed anywhere else, the player
// says they have to aim for the ships and nothing happens. Driven off the shore, the catapult
// warns once and throws the player out and vanishes if still off it 7.8 s later. A catapult
// somebody has left vanishes 6.9 s later (8.3 s after a launch) and is back a minute later
// with a new Machinist. While its Machinist is aboard the catapult is Horde and cannot be
// clicked; once he is dead it turns friendly and clickable, and back again when its rider is out.
enum ForsakenCatapult
{
    NPC_GENERIC_TRIGGER_AOI         = 36286,
    NPC_GENERIC_TRIGGER_GIGANTIC    = 36449,

    AREA_DUSKMIST_SHORE             = 5720,

    FACTION_CATAPULT_UNMANNED       = 35,

    SPELL_FIERY_BOULDER             = 68591,
    SPELL_RIDE_FORSAKEN_CATAPULT    = 69434,
    SPELL_CATAPULT_LAUNCH_SAFE_FALL = 66251,

    SEAT_CATAPULT_DRIVER            = 0,
    SEAT_CATAPULT_LAUNCH            = 1,
    SEAT_CATAPULT_MACHINIST         = 2,

    SAY_RETURN_TO_THE_SHORE         = 0,
    BCT_AIM_FOR_THE_SHIPS           = 36408,

    DATA_CATAPULT_BOARDABLE         = 1
};

// The triggers standing on the two Forsaken ships' decks. Boulders never go there; a launch
// has to come down within its dummy radius of one.
std::array<Position, 9> const ForsakenShipDecks =
{ {
    { -2101.91f, 2688.91f, 19.32f },
    { -2114.29f, 2679.66f, 14.27f },
    { -2127.53f, 2664.09f,  8.34f },
    { -2137.02f, 2655.30f, 20.10f },
    { -2149.62f, 2644.01f, 26.59f },
    { -2202.28f, 2589.49f, 19.64f },
    { -2215.69f, 2580.56f, 14.62f },
    { -2229.24f, 2565.48f,  8.75f },
    { -2238.09f, 2557.53f, 20.49f }
} };

uint32 const BoulderIntervalMinMs       = 4800;
uint32 const BoulderIntervalMaxMs       = 9700;
uint32 const ShoreCheckMs               = 1000;
uint32 const OffShoreGraceMs            = 7800;
uint32 const CatapultLeftDespawnMs      = 6900;
uint32 const CatapultLaunchDespawnMs    = 8300;
Milliseconds const CatapultThrowDelay   = Milliseconds(1540);
Seconds const CatapultRespawn           = Seconds(60);
float const ShipDeckTriggerMatch        = 1.0f;
float const CatapultInstantSeatSpeed    = 200.0f;
// Used only when the cast carries no trajectory (a GM .cast): an ordinary throw.
float const LaunchDefaultSpeedXY        = 59.0f;
float const LaunchDefaultSpeedZ         = 11.0f;

// Where each seat really is on the catapult model: the driver and the Machinist behind the arm,
// the launch seat in its bucket. The seat table alone puts all three inside the base, and the
// client places the rider, and the seat camera, wherever the server says.
std::array<Position, 3> const CatapultSeatOffsets =
{ {
    { -1.5874949f, -1.5185733f, 2.1183f },
    { -1.1975887f, -0.0002432f, 5.928562f },
    { -1.5874949f, -1.5185733f, 2.1183f }
} };

static bool IsNearShipDeck(Position const& pos, float radius)
{
    for (Position const& deck : ForsakenShipDecks)
        if (deck.GetExactDist(&pos) <= radius)
            return true;
    return false;
}

struct npc_forsaken_catapult : public NullCreatureAI
{
    npc_forsaken_catapult(Creature* creature) : NullCreatureAI(creature)
    {
        Init();
    }

    void JustRespawned() override
    {
        Init();
    }

    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_CATAPULT_BOARDABLE)
            return 0;

        Vehicle* kit = me->GetVehicleKit();
        return !_spent && kit && !kit->IsVehicleInUse() ? 1 : 0;
    }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        if (apply && seatId >= 0 && size_t(seatId) < CatapultSeatOffsets.size())
            Reseat(passenger, CatapultSeatOffsets[seatId], seatId == SEAT_CATAPULT_LAUNCH);

        if (passenger->GetTypeId() != TYPEID_PLAYER)
        {
            // The Machinist is seated with the players' 60 s ride spell; he stays until he dies.
            if (apply)
            {
                if (Aura* ride = me->GetAura(SPELL_RIDE_FORSAKEN_CATAPULT, passenger->GetGUID()))
                {
                    ride->SetMaxDuration(-1);
                    ride->SetDuration(-1);
                }
            }
            else if (!_spent && me->IsAlive())
                SetManned(false);
            return;
        }

        if (apply)
            return;

        // Vehicle::RemovePassenger has just put back the faction from before the ride. During a
        // launch the rider only moves from the driver's seat to the launch seat.
        if (!_launching || seatId == SEAT_CATAPULT_LAUNCH)
            SetManned(true);

        // Leaving the driver's seat for the launch seat, the player moves themself again, and the
        // root the join sent went out while they were moving the catapult, so their client would
        // drop them into the base. Gravity off and the root again, now as their own.
        if (_launching && seatId == SEAT_CATAPULT_DRIVER)
        {
            passenger->SetDisableGravity(true);
            passenger->ClearUnitState(UNIT_STATE_ROOT);
            passenger->SetControlled(true, UNIT_STATE_ROOT);
        }
        // Out of the launch seat without being thrown: gravity back before the exit lifts the root.
        else if (seatId == SEAT_CATAPULT_LAUNCH)
            passenger->SetDisableGravity(false);

        // Vehicle::RemovePassenger puts the click flag back after every seat it frees.
        if (!_spent)
            Spend(CatapultLeftDespawnMs);
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
    }

    // The rider is put on the arm's release point and knocked towards the aim point at the
    // aimed speed and pitch, so the client flies the arc it showed while aiming.
    void StartLaunch(Player* player, Position const& release, Position const& dest, float speedXY, float speedZ)
    {
        _launching = true;
        Spend(CatapultLaunchDespawnMs);
        player->ChangeSeat(SEAT_CATAPULT_LAUNCH);

        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.Schedule(CatapultThrowDelay, [this, playerGuid, release, dest, speedXY, speedZ](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
            if (!player || player->GetVehicleBase() != me)
                return;

            DoCastSelf(SPELL_CATAPULT_LAUNCH_SAFE_FALL, true);
            float angle = release.GetAngle(&dest);
            // Before the exit: a passenger leaving with gravity off counts as flying and gets
            // the vehicle's Parachute, whose feather fall stretches the throw past the aim point.
            player->SetDisableGravity(false);
            player->ExitVehicle();
            player->NearTeleportTo(release.GetPositionX(), release.GetPositionY(), release.GetPositionZ(), angle);
            // The server still holds the pre-teleport position; an origin one yard behind it along
            // the aim gives the knockback the aimed direction regardless.
            player->KnockbackFrom(player->GetPositionX() - std::cos(angle), player->GetPositionY() - std::sin(angle), speedXY, speedZ);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        Vehicle* kit = me->GetVehicleKit();
        if (_spent || !kit)
            return;

        if (Unit* driver = kit->GetPassenger(SEAT_CATAPULT_DRIVER))
        {
            if (Player* player = driver->ToPlayer())
                CheckShore(player, diff);
            return;
        }

        Unit* machinist = kit->GetPassenger(SEAT_CATAPULT_MACHINIST);
        if (!machinist || !machinist->IsAlive())
            return;

        if (_boulderTimer > diff)
        {
            _boulderTimer -= diff;
            return;
        }

        _boulderTimer = urand(BoulderIntervalMinMs, BoulderIntervalMaxMs);
        DoCastSelf(SPELL_FIERY_BOULDER, true);
    }

private:
    void Init()
    {
        // The client offers the ride on a unit it cannot otherwise interact with only when the
        // unit names its click spell here; the core never fills the field.
        me->SetUInt32Value(UNIT_FIELD_INTERACT_SPELLID, SPELL_RIDE_FORSAKEN_CATAPULT);
        SetManned(true);

        _scheduler.CancelAll();
        _boulderTimer = urand(0, BoulderIntervalMinMs);
        _shoreTimer = ShoreCheckMs;
        _offShoreMs = 0;
        _warned = false;
        _spent = false;
        _launching = false;
    }

    // The join event has already launched the enter spline to the seat table's offset; this one
    // replaces it, and the stored offset is what the server relocates the passenger by. An
    // instant one puts the passenger there at once instead of sliding them up from the base.
    static void Reseat(Unit* passenger, Position const& offset, bool instant)
    {
        passenger->m_movementInfo.transport.pos.Relocate(offset.GetPositionX(), offset.GetPositionY(), offset.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(offset.GetPositionX(), offset.GetPositionY(), offset.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        if (instant)
            init.SetVelocity(CatapultInstantSeatSpeed);
        init.Launch();
    }

    void SetManned(bool manned)
    {
        CreatureTemplate const* info = me->GetCreatureTemplate();
        me->SetFaction(manned ? info->faction : uint32(FACTION_CATAPULT_UNMANNED));
        me->SetUInt32Value(UNIT_FIELD_FLAGS, manned ? info->unit_flags : 0);
    }

    void Spend(uint32 despawnMs)
    {
        _spent = true;
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(despawnMs, CatapultRespawn);
    }

    void CheckShore(Player* player, uint32 diff)
    {
        if (_warned)
            _offShoreMs += diff;

        if (_shoreTimer > diff)
        {
            _shoreTimer -= diff;
            return;
        }
        _shoreTimer = ShoreCheckMs;

        if (me->GetAreaIdFromPosition() == AREA_DUSKMIST_SHORE)
        {
            _warned = false;
            _offShoreMs = 0;
            return;
        }

        if (!_warned)
        {
            Talk(SAY_RETURN_TO_THE_SHORE, player);
            _warned = true;
            return;
        }

        if (_offShoreMs < OffShoreGraceMs)
            return;

        _spent = true;
        player->ExitVehicle();
        me->DespawnOrUnsummon(0, CatapultRespawn);
    }

    TaskScheduler _scheduler;
    uint32 _boulderTimer = 0;
    uint32 _shoreTimer = 0;
    uint32 _offShoreMs = 0;
    bool _warned = false;
    bool _spent = false;
    bool _launching = false;
};

// 69434 Ride Forsaken Catapult: a player only gets into a catapult nobody sits in, the Machinist
// included. The Machinist himself is seated with it too.
class spell_gilneas_ride_forsaken_catapult : public SpellScript
{
    PrepareSpellScript(spell_gilneas_ride_forsaken_catapult);

    SpellCastResult CheckCatapult()
    {
        if (GetCaster()->GetTypeId() != TYPEID_PLAYER)
            return SPELL_CAST_OK;

        Creature* catapult = GetExplTargetUnit() ? GetExplTargetUnit()->ToCreature() : nullptr;
        if (!catapult || !catapult->IsAIEnabled || !catapult->AI()->GetData(DATA_CATAPULT_BOARDABLE))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_gilneas_ride_forsaken_catapult::CheckCatapult);
    }
};

// 68591 Fiery Boulder: one of the farmstead triggers, never a ship's deck.
class spell_gilneas_fiery_boulder : public SpellScript
{
    PrepareSpellScript(spell_gilneas_fiery_boulder);

    void SelectTarget(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            if (target->GetEntry() != NPC_GENERIC_TRIGGER_AOI && target->GetEntry() != NPC_GENERIC_TRIGGER_GIGANTIC)
                return true;
            return IsNearShipDeck(*target, ShipDeckTriggerMatch);
        });
        Trinity::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gilneas_fiery_boulder::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 68659 Launch: refused unless it comes down on a ship's deck. The seat change its force cast
// 96114 asks for is done here: a second ride aura on the same catapult would trip the
// assertion in Unit::_EnterVehicle.
class spell_gilneas_catapult_launch : public SpellScript
{
    PrepareSpellScript(spell_gilneas_catapult_launch);

    SpellCastResult CheckShip()
    {
        WorldLocation const* dest = GetExplTargetDest();
        if (dest && IsNearShipDeck(*dest, GetSpellInfo()->GetEffect(EFFECT_0)->CalcRadius()))
            return SPELL_CAST_OK;

        if (Player* player = GetCaster()->GetCharmerOrOwnerPlayerOrPlayerItself())
            player->Say(BCT_AIM_FOR_THE_SHIPS, player);
        return SPELL_FAILED_DONT_REPORT;
    }

    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Player* player = GetHitPlayer();
        Creature* catapult = GetCaster()->ToCreature();
        SpellCastTargets const& targets = GetSpell()->m_targets;
        if (!player || !catapult || !targets.HasDst())
            return;

        npc_forsaken_catapult* ai = dynamic_cast<npc_forsaken_catapult*>(catapult->AI());
        if (!ai)
            return;

        float speedXY = targets.HasTraj() ? targets.GetSpeedXY() : LaunchDefaultSpeedXY;
        float speedZ = targets.HasTraj() ? targets.GetSpeedZ() : LaunchDefaultSpeedZ;
        Position release = targets.HasSrc() ? Position(*targets.GetSrcPos()) : player->GetPosition();
        ai->StartLaunch(player, release, *targets.GetDstPos(), speedXY, speedZ);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_gilneas_catapult_launch::CheckShip);
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_catapult_launch::HandleLaunch, EFFECT_1, SPELL_EFFECT_FORCE_CAST);
    }
};

/*######
## Quest 14382 - Two By Sea: Captain Anson 36397, Captain Morris 36399
######*/

// Each captain stands below decks on his ship. A slain captain lies 12 s and a new one stands
// on his spot 3 s later, so the next player is not kept waiting. Anson also turns Rusty Rapier
// on whoever he fights.
enum TwoBySea
{
    NPC_CAPTAIN_ANSON               = 36397,
    SPELL_RUSTY_RAPIER              = 75363,
};

uint32 const CaptainCorpseMs            = 12000;
Seconds const CaptainRespawn            = Seconds(3);
uint32 const RustyRapierFirstMinMs      = 4000;
uint32 const RustyRapierFirstMaxMs      = 7000;
uint32 const RustyRapierMinMs           = 30000;
uint32 const RustyRapierMaxMs           = 35000;

struct npc_forsaken_captain : public ScriptedAI
{
    npc_forsaken_captain(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _rapierTimer = urand(RustyRapierFirstMinMs, RustyRapierFirstMaxMs);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(CaptainCorpseMs, CaptainRespawn);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->GetEntry() == NPC_CAPTAIN_ANSON)
        {
            if (_rapierTimer <= diff)
            {
                DoCastVictim(SPELL_RUSTY_RAPIER);
                _rapierTimer = urand(RustyRapierMinMs, RustyRapierMaxMs);
            }
            else
                _rapierTimer -= diff;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _rapierTimer = 0;
};

/*######
## Quest 14386 - Leader of the Pack: Dark Ranger Thyala 36312, Attack Mastiffs 36405/36409
######*/

// The Mastiff Whistle (68682) calls nine Attack Mastiffs 36405 to fixed points on the shore
// (spell_q14386_call_attack_mastiffs) and one 36409 to the shore trigger nearest the player.
// Thyala knocks back whatever stands before her the moment she is called out and turns on the
// whistler, shoots the whistler whenever they stand off, and knocks back again every 10-13 s.
// The mastiffs go for her alone, without pulling the watchmen into it, and vanish a second
// after she falls. Mastiff damage does not take the kill from the player (flags_extra). A slain
// Thyala lies 26 s and stands on her spot again 3 s later.
enum LeaderOfThePack
{
    NPC_DARK_RANGER_THYALA              = 36312,
    NPC_ATTACK_MASTIFF_WHISTLED         = 36409,
    SPELL_CALL_ATTACK_MASTIFFS          = 68682,
    SPELL_THYALA_SHOOT                  = 6660,
    SPELL_THYALA_KNOCKBACK              = 68683,
    SPELL_MASTIFF_LEAP                  = 68687,
    SPELL_MASTIFF_TAUNT                 = 26281,
    SPELL_MASTIFF_DEMORALIZING_ROAR     = 15971,
};

uint32 const ThyalaCorpseMs             = 26000;
Seconds const ThyalaRespawn             = Seconds(3);
uint32 const ThyalaShootMinMs           = 3000;
uint32 const ThyalaShootMaxMs           = 5000;
uint32 const ThyalaKnockbackMinMs       = 10000;
uint32 const ThyalaKnockbackMaxMs       = 13000;
uint32 const ThyalaRetryMs              = 1000;
float const ThyalaShootMinRange         = 5.0f;
float const ThyalaShootMaxRange         = 30.0f;
float const ThyalaKnockbackReach        = 10.0f;

struct npc_dark_ranger_thyala : public ScriptedAI
{
    npc_dark_ranger_thyala(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _whistler.Clear();
        _shootTimer = ThyalaRetryMs;
        _knockbackTimer = urand(ThyalaKnockbackMinMs, ThyalaKnockbackMaxMs);
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_CALL_ATTACK_MASTIFFS || !caster->IsPlayer())
            return;

        _whistler = caster->GetGUID();
        DoCastSelf(SPELL_THYALA_KNOCKBACK, true);
        _knockbackTimer = urand(ThyalaKnockbackMinMs, ThyalaKnockbackMaxMs);
        AttackStart(caster);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(ThyalaCorpseMs, ThyalaRespawn);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_shootTimer <= diff)
        {
            if (Unit* target = SelectShootTarget())
            {
                DoCast(target, SPELL_THYALA_SHOOT);
                _shootTimer = urand(ThyalaShootMinMs, ThyalaShootMaxMs);
            }
            else
                _shootTimer = ThyalaRetryMs;
        }
        else
            _shootTimer -= diff;

        if (_knockbackTimer <= diff)
        {
            if (me->IsWithinDistInMap(me->GetVictim(), ThyalaKnockbackReach))
            {
                DoCastSelf(SPELL_THYALA_KNOCKBACK);
                _knockbackTimer = urand(ThyalaKnockbackMinMs, ThyalaKnockbackMaxMs);
            }
            else
                _knockbackTimer = ThyalaRetryMs;
        }
        else
            _knockbackTimer -= diff;

        DoMeleeAttackIfReady();
    }

private:
    bool CanShoot(Unit* target) const
    {
        if (!target || !target->IsAlive() || !me->IsValidAttackTarget(target))
            return false;

        float dist = me->GetDistance(target);
        return dist >= ThyalaShootMinRange && dist <= ThyalaShootMaxRange && me->IsWithinLOSInMap(target);
    }

    // the whistler first, whoever she is fighting otherwise
    Unit* SelectShootTarget() const
    {
        if (Player* whistler = ObjectAccessor::GetPlayer(*me, _whistler))
            if (CanShoot(whistler))
                return whistler;

        if (CanShoot(me->GetVictim()))
            return me->GetVictim();

        return nullptr;
    }

    ObjectGuid _whistler;
    uint32 _shootTimer = 0;
    uint32 _knockbackTimer = 0;
};

uint32 const MastiffSeekMs              = 200;
uint32 const MastiffVanishMs            = 1000;
uint32 const MastiffRetryMs             = 500;
float const MastiffSeekReach            = 100.0f;
float const MastiffLeashExtra           = 100.0f;
uint32 const MastiffLeapChance          = 50;
float const MastiffLeapMinRange         = 8.0f;
float const MastiffLeapMaxRange         = 25.0f;
float const MastiffCloseReach           = 5.0f;
uint32 const MastiffTauntFirstMinMs     = 5000;
uint32 const MastiffTauntFirstMaxMs     = 9000;
uint32 const MastiffTauntMinMs          = 10000;
uint32 const MastiffTauntMaxMs          = 12000;
uint32 const MastiffRoarFirstMinMs      = 3000;
uint32 const MastiffRoarFirstMaxMs      = 6000;
uint32 const MastiffRoarMs              = 15000;

// Both entries are summons that live only for Thyala: the whistled 36409 is the player's
// guardian and has no threat list, so the fight is held on her guid rather than on UpdateVictim.
struct npc_attack_mastiff : public ScriptedAI
{
    npc_attack_mastiff(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* who) override
    {
        if (!who)
            return;

        me->SetNoCallAssistance(true);
        me->m_CombatDistance = MastiffLeashExtra;
        ScriptedAI::AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_vanishing)
            return;

        if (_thyala.IsEmpty())
        {
            if (_seekTimer > diff)
            {
                _seekTimer -= diff;
                return;
            }

            Creature* thyala = me->FindNearestCreature(NPC_DARK_RANGER_THYALA, MastiffSeekReach);
            if (!thyala)
            {
                Vanish();
                return;
            }

            _thyala = thyala->GetGUID();
            _leap = roll_chance_i(MastiffLeapChance);
            _tauntTimer = urand(MastiffTauntFirstMinMs, MastiffTauntFirstMaxMs);
            _roarTimer = urand(MastiffRoarFirstMinMs, MastiffRoarFirstMaxMs);
            AttackStart(thyala);
        }

        Creature* thyala = ObjectAccessor::GetCreature(*me, _thyala);
        if (!thyala || !thyala->IsAlive() || thyala->IsInEvadeMode())
        {
            Vanish();
            return;
        }

        if (me->GetVictim() != thyala)
            AttackStart(thyala);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        float dist = me->GetDistance(thyala);
        if (_leap && dist >= MastiffLeapMinRange && dist <= MastiffLeapMaxRange)
        {
            _leap = false;
            DoCast(thyala, SPELL_MASTIFF_LEAP);
            return;
        }

        if (_tauntTimer <= diff)
        {
            if (dist <= MastiffCloseReach)
            {
                DoCast(thyala, SPELL_MASTIFF_TAUNT);
                _tauntTimer = urand(MastiffTauntMinMs, MastiffTauntMaxMs);
            }
            else
                _tauntTimer = MastiffRetryMs;
        }
        else
            _tauntTimer -= diff;

        if (me->GetEntry() == NPC_ATTACK_MASTIFF_WHISTLED)
        {
            if (_roarTimer <= diff)
            {
                if (dist <= MastiffCloseReach)
                {
                    DoCastSelf(SPELL_MASTIFF_DEMORALIZING_ROAR);
                    _roarTimer = MastiffRoarMs;
                }
                else
                    _roarTimer = MastiffRetryMs;
            }
            else
                _roarTimer -= diff;
        }

        DoMeleeAttackIfReady();
    }

private:
    void Vanish()
    {
        _vanishing = true;
        me->DespawnOrUnsummon(MastiffVanishMs);
    }

    ObjectGuid _thyala;
    uint32 _seekTimer = MastiffSeekMs;
    uint32 _tauntTimer = 0;
    uint32 _roarTimer = 0;
    bool _leap = false;
    bool _vanishing = false;
};

/*######
## Orc Gunship 204423 - parked off the Duskmist Shore
######*/

// The gunship rides at anchor for the whole chapter. Its path ends on a stop node with no
// departure, so asking it to stop keeps it there once it has drawn up.
struct go_gilneas_orc_gunship : public GameObjectAI
{
    go_gilneas_orc_gunship(GameObject* go) : GameObjectAI(go) { }

    void InitializeAI() override
    {
        if (Transport* transport = go->ToTransport())
            transport->EnableMovement(false);
    }
};

/*######
## Drowning Watchman 36440 - Gasping for Breath 14395 in phase 183
######*/

// A Drowning Watchman sinks in the flooded shore with Drowning on him and a sparkle over him.
// Rescue Drowning Watchman (the click) makes the player a one-seat vehicle and he climbs on
// half a second later; his sparkle goes. The first Duskmist Shore areatrigger the player
// enters with him on their back sets him down: Save Drowning Militia Effect casts the dummy
// on him (the credit, and he gets off) and the exit dummy, which ends the vehicle aura. Half
// a second after landing he stops drowning and can no longer be targeted, 3 s after it he
// thanks the player, at 9 s he vanishes and 30 s later he is back on his spot. One who comes
// off the player's back any other way vanishes at once and is back 30 s later.
enum GaspingForBreath
{
    NPC_DROWNING_WATCHMAN           = 36440,
    NPC_DROWNING_WATCHMAN_CREDIT    = 36450,

    GO_DROWNING_SPARKLES            = 197333,

    SPELL_DROWNING                  = 68730,
    SPELL_RESCUE_DROWNING_WATCHMAN  = 68735,
    SPELL_SAVE_DROWNING_MILITIA     = 68737,
    SPELL_DROWNING_MILITIA_DUMMY    = 68739,
    SPELL_DROWNING_VEHICLE_EXIT     = 68741,

    SEAT_RESCUED_WATCHMAN           = 0,

    SAY_WATCHMAN_RESCUED            = 0,

    DATA_WATCHMAN_LANDED            = 1
};

Milliseconds const WatchmanBoardDelay   = Milliseconds(500);
uint32 const WatchmanBoardTimeoutMs     = 3000;
Milliseconds const WatchmanRecoverDelay = Milliseconds(500);
Milliseconds const WatchmanThanksDelay  = Milliseconds(3000);
Milliseconds const WatchmanLandedDespawn = Milliseconds(9000);
Seconds const WatchmanRespawn           = Seconds(30);
float const WatchmanSeatSpeed           = 200.0f;

// Seat 5966 sits on the carrier model's attachment 16 (upper back), which the join event
// ignores: the 7.3.5 male and female worgen positions plus the seat's own offset
// (0.52, 0.25, -0.25). Players cannot take human form yet at this point.
Position const WatchmanOnMaleWorgen   = { 0.3007f, 0.2279f, 1.8911f };
Position const WatchmanOnFemaleWorgen = { 0.3157f, 0.2711f, 1.5410f };

static Creature* GetRescuedWatchman(Unit* carrier)
{
    Vehicle* back = carrier->GetVehicleKit();
    if (!back)
        return nullptr;

    Unit* passenger = back->GetPassenger(SEAT_RESCUED_WATCHMAN);
    if (!passenger || passenger->GetEntry() != NPC_DROWNING_WATCHMAN)
        return nullptr;

    return passenger->ToCreature();
}

struct npc_gilneas_drowning_watchman : public ScriptedAI
{
    npc_gilneas_drowning_watchman(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _rescuer.Clear();
        _state = STATE_DROWNING;
        _boardTimer = 0;
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_RESCUE_DROWNING_WATCHMAN)
            return;

        Player* player = caster->ToPlayer();
        if (!player)
            return;

        // Somebody else got to him first: don't leave this one a vehicle for three minutes.
        if (_state != STATE_DROWNING)
        {
            player->RemoveAurasDueToSpell(SPELL_RESCUE_DROWNING_WATCHMAN);
            return;
        }

        _state = STATE_BOARDING;
        _rescuer = player->GetGUID();
        _boardTimer = WatchmanBoardTimeoutMs;
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        RemoveSparkles();

        _scheduler.Schedule(WatchmanBoardDelay, [this](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _rescuer);
            if (!player || !player->GetVehicleKit() || !player->HasAura(SPELL_RESCUE_DROWNING_WATCHMAN))
            {
                Abandon();
                return;
            }

            me->CastCustomSpell(VEHICLE_SPELL_RIDE_HARDCODED, SPELLVALUE_BASE_POINT0, SEAT_RESCUED_WATCHMAN + 1, player, TRIGGERED_FULL_MASK);
        });
    }

    // Set by the dummy just before he gets off the player's back.
    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id != DATA_WATCHMAN_LANDED || _state != STATE_CARRIED)
            return;

        _state = STATE_LANDED;
        _scheduler.CancelAll();
        _scheduler.Schedule(WatchmanRecoverDelay, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_DROWNING);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        });
        _scheduler.Schedule(WatchmanThanksDelay, [this, guid](TaskContext /*context*/)
        {
            Talk(SAY_WATCHMAN_RESCUED, ObjectAccessor::GetPlayer(*me, guid));
        });
        me->DespawnOrUnsummon(WatchmanLandedDespawn, WatchmanRespawn);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        switch (_state)
        {
            case STATE_DROWNING:
                if (_sparkles.IsEmpty())
                    if (GameObject* sparkles = me->SummonGameObject(GO_DROWNING_SPARKLES, me->GetPosition(), QuaternionData::fromEulerAnglesZYX(0.0f, 0.0f, 0.0f), 0))
                        _sparkles = sparkles->GetGUID();
                break;
            case STATE_BOARDING:
                // Boarding is a join event a tick after the cast.
                if (me->GetVehicle())
                {
                    _state = STATE_CARRIED;
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _rescuer))
                    {
                        SeatOnBack(player);
                        player->UpdateForQuestWorldObjects();
                    }
                }
                else if (_boardTimer <= diff)
                    Abandon();
                else
                    _boardTimer -= diff;
                break;
            case STATE_CARRIED:
                if (!me->GetVehicle())
                    Abandon();
                break;
            default:
                break;
        }
    }

private:
    enum WatchmanState
    {
        STATE_DROWNING,
        STATE_BOARDING,
        STATE_CARRIED,
        STATE_LANDED,
        STATE_GONE
    };

    // Replaces the join event's spline to the bare seat offset. Other races keep it.
    void SeatOnBack(Player* carrier)
    {
        if (carrier->getRace() != RACE_WORGEN)
            return;

        Position const& seat = carrier->GetByteValue(PLAYER_BYTES_3, PLAYER_BYTES_3_OFFSET_GENDER) == GENDER_FEMALE
            ? WatchmanOnFemaleWorgen : WatchmanOnMaleWorgen;
        me->m_movementInfo.transport.pos.Relocate(seat.GetPositionX(), seat.GetPositionY(), seat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(me);
        init.DisableTransportPathTransformations();
        init.MoveTo(seat.GetPositionX(), seat.GetPositionY(), seat.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        init.SetVelocity(WatchmanSeatSpeed);
        init.Launch();
    }

    void RemoveSparkles()
    {
        if (GameObject* sparkles = ObjectAccessor::GetGameObject(*me, _sparkles))
            sparkles->Delete();
        _sparkles.Clear();
    }

    void Abandon()
    {
        _state = STATE_GONE;
        _scheduler.CancelAll();
        if (me->GetVehicle())
            me->ExitVehicle();
        if (Player* player = ObjectAccessor::GetPlayer(*me, _rescuer))
        {
            player->RemoveAurasDueToSpell(SPELL_RESCUE_DROWNING_WATCHMAN);
            player->UpdateForQuestWorldObjects();
        }
        me->DespawnOrUnsummon(0, WatchmanRespawn);
    }

    TaskScheduler _scheduler;
    ObjectGuid _rescuer;
    ObjectGuid _sparkles;
    WatchmanState _state = STATE_DROWNING;
    uint32 _boardTimer = 0;
};

// Duskmist Shore, 5542-5550 and 5574-5577: the carrier has reached dry land.
class at_gilneas_duskmist_shore_rescue : public AreaTriggerScript
{
public:
    at_gilneas_duskmist_shore_rescue() : AreaTriggerScript("at_gilneas_duskmist_shore_rescue") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/, bool entered) override
    {
        if (entered && player->HasAura(SPELL_RESCUE_DROWNING_WATCHMAN) && GetRescuedWatchman(player))
            player->CastSpell(player, SPELL_SAVE_DROWNING_MILITIA, true);
        return false;
    }
};

// 68737: the dummy on the watchman on the carrier's back, then the exit dummy.
class spell_gilneas_save_drowning_militia : public SpellScript
{
    PrepareSpellScript(spell_gilneas_save_drowning_militia);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* carrier = GetHitUnit();
        if (Creature* watchman = GetRescuedWatchman(carrier))
        {
            carrier->CastSpell(watchman, SPELL_DROWNING_MILITIA_DUMMY, true);
            carrier->CastSpell(watchman, SPELL_DROWNING_VEHICLE_EXIT, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_save_drowning_militia::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 68739: the rescue credit, and the watchman gets off.
class spell_gilneas_drowning_militia_dummy : public SpellScript
{
    PrepareSpellScript(spell_gilneas_drowning_militia_dummy);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster()->ToPlayer();
        Creature* watchman = GetHitCreature();
        if (!player || !watchman || watchman->GetVehicleBase() != player)
            return;

        player->KilledMonsterCredit(NPC_DROWNING_WATCHMAN_CREDIT);
        watchman->AI()->SetGUID(player->GetGUID(), DATA_WATCHMAN_LANDED);
        watchman->ExitVehicle();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_drowning_militia_dummy::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 68741: the script effect names the vehicle aura to end.
class spell_gilneas_drowning_vehicle_exit : public SpellScript
{
    PrepareSpellScript(spell_gilneas_drowning_vehicle_exit);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* carrier = GetHitUnit();
        carrier->RemoveAurasDueToSpell(uint32(GetEffectValue()));
        if (Player* player = carrier->ToPlayer())
            player->UpdateForQuestWorldObjects();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_drowning_vehicle_exit::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

/*######
## Quest 14416 - The Hungry Ettin
######*/

// The player rides a Mountain Horse (94654, the click) and from its bar ropes another one (68903
// → 68908): the roped horse is gone and a Mountain Horse of the player's own takes its place,
// on a rope to the player, and follows them at a gallop. Every 2.3-2.8 s the trigger by Lorna
// Crowley pulses Mountain Horse Dummy (68916, 15 yd); the ridden horse it reaches casts Mountain
// Horse Credit on the player for itself and has each of the rider's roped horses do the same,
// then the rider is put down and 5 s later the horses are gone. Getting off anywhere else drops
// the ropes: the roped horses stop and are gone 2 s later, the ridden one 5 s later.
// The wild horses come back 5 minutes later.
enum TheHungryEttin
{
    NPC_MOUNTAIN_HORSE              = 36540,
    NPC_ROPED_MOUNTAIN_HORSE        = 36555,

    SPELL_ROPE_IN_HORSE             = 68908,
    SPELL_MOUNTAIN_HORSE_DUMMY      = 68916,
    SPELL_MOUNTAIN_HORSE_CREDIT     = 68917,
    SPELL_ROPE_CHANNEL              = 68940,
    SPELL_EJECT_ALL_PASSENGERS      = 51254,
    SPELL_VEHICLE_EXIT_DUMMY        = 56252,

    ACTION_HORSE_BROUGHT_IN         = 1,
    ACTION_ROPE_DROPPED             = 2,

    DATA_ROPED_HORSE_OWNER          = 1
};

Milliseconds const MountainHorseRiderLeftDespawn = Milliseconds(5200);
Milliseconds const RopedHorseBroughtInDespawn    = Milliseconds(5500);
Milliseconds const RopedHorseDroppedDespawn      = Milliseconds(2000);
uint32 const MountainHorseTriggerMinMs           = 2330;
uint32 const MountainHorseTriggerMaxMs           = 2830;
float const RopedHorseFollowDist                 = 4.0f;
float const RopedHorseReach                      = 100.0f;

static Player* GetMountainHorseRider(Unit* horse)
{
    Vehicle* kit = horse->GetVehicleKit();
    if (!kit)
        return nullptr;

    Unit* rider = kit->GetPassenger(0);
    return rider ? rider->ToPlayer() : nullptr;
}

// Every roped horse still on this player's rope.
static void ForEachRopedHorse(Unit* source, Player* owner, int32 action)
{
    std::list<Creature*> horses;
    source->GetCreatureListWithEntryInGrid(horses, NPC_ROPED_MOUNTAIN_HORSE, RopedHorseReach);
    for (Creature* horse : horses)
        if (horse->IsAIEnabled && horse->AI()->GetGUID(DATA_ROPED_HORSE_OWNER) == owner->GetGUID())
            horse->AI()->DoAction(action);
}

struct npc_gilneas_mountain_horse : public NullCreatureAI
{
    npc_gilneas_mountain_horse(Creature* creature) : NullCreatureAI(creature) { }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply || passenger->GetTypeId() != TYPEID_PLAYER || _spent)
            return;

        // Off the horse without bringing it in: the ropes go with it.
        ForEachRopedHorse(me, passenger->ToPlayer(), ACTION_ROPE_DROPPED);

        // Vehicle::RemovePassenger puts the click flag back after every seat it frees.
        _spent = true;
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(MountainHorseRiderLeftDespawn);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_HORSE_BROUGHT_IN || _spent)
            return;

        Player* rider = GetMountainHorseRider(me);
        if (!rider)
            return;

        // The credit goes to the charmer, so it comes before the rider is put down, and the
        // roped horses count before getting off drops their ropes.
        DoCastSelf(SPELL_MOUNTAIN_HORSE_CREDIT, true);
        ForEachRopedHorse(me, rider, ACTION_HORSE_BROUGHT_IN);
        DoCast(rider, SPELL_VEHICLE_EXIT_DUMMY, true);
        DoCastSelf(SPELL_EJECT_ALL_PASSENGERS, true);
    }

private:
    bool _spent = false;
};

// The rope is drawn as a channel of Rope Channel (68940) on the owner, but set up by hand: a
// real channel of it holds the horse still, and moving would break it.
struct npc_gilneas_roped_mountain_horse : public ScriptedAI
{
    npc_gilneas_roped_mountain_horse(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _owner = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        StartRope(player);
        me->GetMotionMaster()->MoveFollow(player, RopedHorseFollowDist, frand(float(M_PI) * 0.75f, float(M_PI) * 1.25f));
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        return type == DATA_ROPED_HORSE_OWNER && !_done ? _owner : ObjectGuid::Empty;
    }

    void DoAction(int32 action) override
    {
        if (_done || (action != ACTION_HORSE_BROUGHT_IN && action != ACTION_ROPE_DROPPED))
            return;

        _done = true;
        if (action == ACTION_HORSE_BROUGHT_IN)
            DoCastSelf(SPELL_MOUNTAIN_HORSE_CREDIT, true);

        StopRope();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(action == ACTION_HORSE_BROUGHT_IN ? RopedHorseBroughtInDespawn : RopedHorseDroppedDespawn);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_done || _owner.IsEmpty())
            return;

        Player* player = ObjectAccessor::GetPlayer(*me, _owner);
        if (!player || !player->IsAlive())
            DoAction(ACTION_ROPE_DROPPED);
    }

private:
    void StartRope(Player* player)
    {
        SpellInfo const* rope = sSpellMgr->GetSpellInfo(SPELL_ROPE_CHANNEL);
        if (!rope)
            return;

        uint32 visual = rope->GetSpellXSpellVisualId(me);
        me->AddChannelObject(player->GetGUID());
        me->SetChannelSpellId(SPELL_ROPE_CHANNEL);
        me->SetChannelSpellXSpellVisualId(visual);

        WorldPackets::Spells::SpellChannelStart channelStart;
        channelStart.CasterGUID = me->GetGUID();
        channelStart.SpellID = SPELL_ROPE_CHANNEL;
        channelStart.SpellXSpellVisualID = visual;
        channelStart.ChannelDuration = uint32(-1);
        me->SendMessageToSet(channelStart.Write(), true);

        me->AddAura(SPELL_ROPE_CHANNEL, player);
    }

    void StopRope()
    {
        me->ClearDynamicValue(UNIT_DYNAMIC_FIELD_CHANNEL_OBJECTS);
        me->SetChannelSpellId(0);
        me->SetChannelSpellXSpellVisualId(0);

        WorldPackets::Spells::SpellChannelUpdate channelUpdate;
        channelUpdate.CasterGUID = me->GetGUID();
        channelUpdate.TimeRemaining = 0;
        me->SendMessageToSet(channelUpdate.Write(), true);

        if (Player* player = ObjectAccessor::GetPlayer(*me, _owner))
            player->RemoveAurasDueToSpell(SPELL_ROPE_CHANNEL, me->GetGUID());
    }

    ObjectGuid _owner;
    bool _done = false;
};

// The Generic Trigger by Lorna Crowley (one spawn, named in creature.ScriptName).
struct npc_gilneas_mountain_horse_trigger : public NullCreatureAI
{
    npc_gilneas_mountain_horse_trigger(Creature* creature) : NullCreatureAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        if (_pulseTimer > diff)
        {
            _pulseTimer -= diff;
            return;
        }

        _pulseTimer = urand(MountainHorseTriggerMinMs, MountainHorseTriggerMaxMs);
        DoCastSelf(SPELL_MOUNTAIN_HORSE_DUMMY, true);
    }

private:
    uint32 _pulseTimer = urand(0, MountainHorseTriggerMaxMs);
};

// 68903 Round Up Horse, from the ridden horse's bar: a wild Mountain Horse nobody sits on. The
// client casts it as the rider, whose triggered Rope in Horse makes them the new horse's owner;
// should the horse itself be the caster, the rider casts it instead.
class spell_gilneas_round_up_horse : public SpellScript
{
    PrepareSpellScript(spell_gilneas_round_up_horse);

    Player* GetRider() const
    {
        Unit* caster = GetCaster();
        if (Player* player = caster->ToPlayer())
            return player;
        return GetMountainHorseRider(caster);
    }

    SpellCastResult CheckTarget()
    {
        Creature* horse = GetExplTargetUnit() ? GetExplTargetUnit()->ToCreature() : nullptr;
        if (!horse || horse->GetEntry() != NPC_MOUNTAIN_HORSE || horse == GetCaster() || horse == GetCaster()->GetVehicleBase()
            || !horse->IsAlive() || !horse->HasFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK)
            || (horse->GetVehicleKit() && horse->GetVehicleKit()->IsVehicleInUse()))
            return SPELL_FAILED_BAD_TARGETS;

        if (!GetRider())
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void HandleTrigger(SpellEffIndex effIndex)
    {
        if (GetCaster()->GetTypeId() == TYPEID_PLAYER)
            return;

        PreventHitDefaultEffect(effIndex);
        if (Player* rider = GetRider())
            rider->CastSpell(GetHitUnit(), SPELL_ROPE_IN_HORSE, true);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_gilneas_round_up_horse::CheckTarget);
        OnEffectLaunchTarget += SpellEffectFn(spell_gilneas_round_up_horse::HandleTrigger, EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 68908 Rope in Horse: the wild horse goes (its own respawn timer); the summon takes its place.
class spell_gilneas_rope_in_horse : public SpellScript
{
    PrepareSpellScript(spell_gilneas_rope_in_horse);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* horse = GetHitCreature())
            if (horse->GetEntry() == NPC_MOUNTAIN_HORSE)
            {
                horse->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                horse->DespawnOrUnsummon(1);
            }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_rope_in_horse::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 68916 Mountain Horse Dummy: only a ridden Mountain Horse; it brings in its rider's roped ones.
class spell_gilneas_mountain_horse_dummy : public SpellScript
{
    PrepareSpellScript(spell_gilneas_mountain_horse_dummy);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Creature* horse = target->ToCreature();
            return !horse || !horse->IsAIEnabled || horse->GetEntry() != NPC_MOUNTAIN_HORSE || !GetMountainHorseRider(horse);
        });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* horse = GetHitCreature())
            horse->AI()->DoAction(ACTION_HORSE_BROUGHT_IN);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gilneas_mountain_horse_dummy::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_mountain_horse_dummy::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

/*######
## Grandma's Cat 14401 - Chance 36459, Lucius the Cruel 36461, Grandma Wahl 36458
######*/

// Clicking Chance (the player casts 68743) brings Lucius the Cruel in a few yards off the cat:
// he runs up, kneels and threatens the clicker, immune to players. 4.5 s after the click he turns
// on the clicker, rooted where he stands (he shoots at anyone out of melee reach), and a second
// Grandma Wahl with her rolling pin runs in from the west, takes her worgen form, attacks him
// and casts Make Lucius Vulnerable. 1.2 s after he dies she steps back; 3.6 s later she runs off
// south-west and vanishes on arrival. The cat goes 2.3 s after his death and is back 6 s later.
// Chance cannot be clicked meanwhile, so one scene runs at a time; the clock lives on Chance, and
// both summons are revealed only once they are set up, so their flags are in the create block.
enum GrandmasCat
{
    NPC_LUCIUS_THE_CRUEL            = 36461,
    NPC_GRANDMA_WAHL                = 36458,

    SPELL_CHANCE_INTERACT_DUMMY     = 68743,
    SPELL_MAKE_LUCIUS_VULNERABLE    = 69300,
    SPELL_LUCIUS_SHOOT              = 41440,

    SAY_LUCIUS_TAKING_THE_CAT       = 0,
    SAY_GRANDMA_MY_KITTY            = 0,

    DISPLAY_GRANDMA_WAHL_WORGEN     = 36852,

    ACTION_LUCIUS_TURNS             = 1,
    GUID_CAT_CLICKER                = 1,
    GUID_CAT_LUCIUS                 = 2
};

Position const LuciusSummonPos          = { -2111.53f, 2329.95f, 7.39f, 0.220f };
Position const LuciusCatPos             = { -2106.37f, 2331.11f, 7.28f };
Position const GrandmaWahlSummonPos     = { -2098.37f, 2352.07f, 7.16f, 4.926f };
Position const GrandmaWahlFightPos      = { -2106.13f, 2336.45f, 7.39f };
Position const GrandmaWahlGonePos       = { -2122.44f, 2354.94f, 4.99f };
float const GrandmaWahlBackFacing       = 4.3505f;

Milliseconds const LuciusSayDelay       = Milliseconds(900);
Milliseconds const LuciusTurnDelay      = Milliseconds(4500);
Milliseconds const LuciusFailsafe       = Milliseconds(90000);
uint32 const LuciusCorpseMs             = 39000;
uint32 const LuciusShootMs              = 2000;
Milliseconds const GrandmaYellDelay     = Milliseconds(200);
Milliseconds const GrandmaVulnerableDelay = Milliseconds(1260);
Milliseconds const GrandmaStepBackDelay = Milliseconds(1230);
Milliseconds const GrandmaLeaveDelay    = Milliseconds(3590);
Milliseconds const GrandmaFailsafe      = Milliseconds(90000);
uint32 const GrandmaHealthFactor        = 10;
int32 const GrandmaHitPct               = 12;
Milliseconds const ChanceGoneDelay      = Milliseconds(2290);
Seconds const ChanceRespawn             = Seconds(6);

struct npc_gilneas_chance : public NullCreatureAI
{
    npc_gilneas_chance(Creature* creature) : NullCreatureAI(creature) { }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_CHANCE_INTERACT_DUMMY || _busy || !caster->IsPlayer())
            return;

        TempSummon* lucius = me->SummonCreature(NPC_LUCIUS_THE_CRUEL, LuciusSummonPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, LuciusCorpseMs, 0, true);
        if (!lucius)
        {
            TC_LOG_ERROR("scripts", "npc_gilneas_chance: Lucius the Cruel %u could not be summoned", NPC_LUCIUS_THE_CRUEL);
            return;
        }

        _busy = true;
        _luciusGuid = lucius->GetGUID();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);

        ObjectGuid clicker = caster->GetGUID();
        lucius->AI()->SetGUID(clicker, GUID_CAT_CLICKER);
        lucius->SetVisibleBySummonerOnly(false);
        lucius->UpdateObjectVisibility();

        _scheduler.Schedule(LuciusTurnDelay, [this, clicker](TaskContext /*context*/)
        {
            Creature* lucius = ObjectAccessor::GetCreature(*me, _luciusGuid);
            if (!lucius || !lucius->IsAlive())
                return;

            lucius->AI()->DoAction(ACTION_LUCIUS_TURNS);

            TempSummon* grandma = me->SummonCreature(NPC_GRANDMA_WAHL, GrandmaWahlSummonPos, TEMPSUMMON_MANUAL_DESPAWN, 0, 0, true);
            if (!grandma)
            {
                TC_LOG_ERROR("scripts", "npc_gilneas_chance: Grandma Wahl %u could not be summoned", NPC_GRANDMA_WAHL);
                return;
            }

            grandma->AI()->SetGUID(_luciusGuid, GUID_CAT_LUCIUS);
            grandma->SetVisibleBySummonerOnly(false);
            grandma->UpdateObjectVisibility();
        });
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (!_busy || summon->GetGUID() != _luciusGuid)
            return;

        _luciusDead = true;
        _scheduler.Schedule(ChanceGoneDelay, [this](TaskContext /*context*/) { Leave(); });
    }

    // Lucius gone alive: nobody finished him, so the cat is simply back.
    void SummonedCreatureDespawn(Creature* summon) override
    {
        if (_busy && !_luciusDead && summon->GetGUID() == _luciusGuid)
            Leave();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void Leave()
    {
        _scheduler.CancelAll();
        _busy = false;
        _luciusDead = false;
        _luciusGuid.Clear();
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->DespawnOrUnsummon(0, ChanceRespawn);
    }

    TaskScheduler _scheduler;
    ObjectGuid _luciusGuid;
    bool _busy = false;
    bool _luciusDead = false;
};

// Only ever the scene's summon. Chance the Cat goes to the clicker even when Grandma does all the
// damage: the template needs no player damage, and her first blow makes the clicker the looter.
struct npc_gilneas_lucius_the_cruel : public ScriptedAI
{
    npc_gilneas_lucius_the_cruel(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNoCallAssistance(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        me->GetMotionMaster()->MovePoint(0, LuciusCatPos);

        _scheduler.Schedule(LuciusSayDelay, [this](TaskContext /*context*/)
        {
            Talk(SAY_LUCIUS_TAKING_THE_CAT, ObjectAccessor::GetPlayer(*me, _clicker));
        });
        _scheduler.Schedule(LuciusFailsafe, [this](TaskContext /*context*/) { me->DespawnOrUnsummon(); });
    }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id == GUID_CAT_CLICKER)
            _clicker = guid;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LUCIUS_TURNS || _turned)
            return;

        _turned = true;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = ObjectAccessor::GetPlayer(*me, _clicker))
            if (player->IsAlive() && me->IsValidAttackTarget(player))
                AttackStart(player);
    }

    void DamageTaken(Unit* attacker, uint32& /*damage*/) override
    {
        if (!attacker || attacker->IsPlayer() || me->hasLootRecipient())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, _clicker))
            me->SetLootRecipient(player);
    }

    // Rooted: with nobody to fight he stays where he is until Grandma comes for him.
    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        Unit* victim = me->GetVictim();
        if (me->IsWithinMeleeRange(victim))
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (_shootTimer > diff)
        {
            _shootTimer -= diff;
            return;
        }

        _shootTimer = LuciusShootMs;
        if (me->IsWithinLOSInMap(victim))
            DoCast(victim, SPELL_LUCIUS_SHOOT);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _clicker;
    bool _turned = false;
    uint32 _shootTimer = 0;
};

// The spawn at her house is the quest giver and never fights; the summon is the one who comes for
// the cat. Her blows take 12 % of Lucius's health each, and nothing he does can kill her.
struct npc_gilneas_grandma_wahl : public ScriptedAI
{
    npc_gilneas_grandma_wahl(Creature* creature) : ScriptedAI(creature), _scene(creature->IsSummon()) { }

    void Reset() override
    {
        if (!_scene)
            me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        if (!_scene)
            return;

        me->SetUInt64Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
        me->SetReactState(REACT_PASSIVE);
        me->SetNoCallAssistance(true);
        me->GetMotionMaster()->MovePoint(POINT_ARRIVED, GrandmaWahlFightPos);
        _scheduler.Schedule(GrandmaFailsafe, [this](TaskContext /*context*/) { me->DespawnOrUnsummon(); });
    }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id == GUID_CAT_LUCIUS)
            _lucius = guid;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (!_scene || type != POINT_MOTION_TYPE)
            return;

        _scheduler.Schedule(Milliseconds(0), [this, id](TaskContext /*context*/)
        {
            switch (id)
            {
                case POINT_ARRIVED:     Engage(); break;
                case POINT_STEPPED_BACK: me->SetFacingTo(GrandmaWahlBackFacing); break;
                case POINT_GONE:        me->DespawnOrUnsummon(); break;
                default: break;
            }
        });
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/) override
    {
        if (_scene && victim->GetGUID() == _lucius)
            damage = uint32(victim->CountPctFromMaxHealth(GrandmaHitPct));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_scene)
            ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_scene)
            return;

        _scheduler.Update(diff);

        if (!_fighting)
            return;

        Creature* lucius = ObjectAccessor::GetCreature(*me, _lucius);
        if (!lucius || !lucius->IsAlive())
        {
            _fighting = false;
            _scheduler.Schedule(GrandmaStepBackDelay, [this](TaskContext /*context*/) { StepBack(); });
            return;
        }

        if (me->GetVictim() != lucius)
            AttackStart(lucius);

        DoMeleeAttackIfReady();
    }

private:
    enum Points
    {
        POINT_ARRIVED       = 1,
        POINT_STEPPED_BACK  = 2,
        POINT_GONE          = 3
    };

    void Engage()
    {
        Creature* lucius = ObjectAccessor::GetCreature(*me, _lucius);
        if (!lucius || !lucius->IsAlive())
        {
            StepBack();
            return;
        }

        me->SetDisplayId(DISPLAY_GRANDMA_WAHL_WORGEN);
        me->SetNativeDisplayId(DISPLAY_GRANDMA_WAHL_WORGEN);
        me->SetMaxHealth(me->GetMaxHealth() * GrandmaHealthFactor);
        me->SetFullHealth();
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetReactState(REACT_AGGRESSIVE);
        _fighting = true;
        AttackStart(lucius);

        _scheduler.Schedule(GrandmaYellDelay, [this](TaskContext /*context*/)
        {
            Talk(SAY_GRANDMA_MY_KITTY, ObjectAccessor::GetCreature(*me, _lucius));
        });
        _scheduler.Schedule(GrandmaVulnerableDelay, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_MAKE_LUCIUS_VULNERABLE, true);
        });
    }

    void StepBack()
    {
        me->AttackStop();
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MovePoint(POINT_STEPPED_BACK, GrandmaWahlFightPos);

        _scheduler.Schedule(GrandmaLeaveDelay, [this](TaskContext /*context*/)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->GetMotionMaster()->MovePoint(POINT_GONE, GrandmaWahlGonePos);
        });
    }

    bool const _scene;
    TaskScheduler _scheduler;
    ObjectGuid _lucius;
    bool _fighting = false;
};

/*######
## Quest 14412 - Washed Up: the Hayward brothers and the Forsaken Castaways, phase 183
######*/

// Six castaways fight Tim, Walt, Trent and Ron Hayward on the beach, three of them on Tim.
// Neither side can finish the other (creature_sparring_template), so a fight only ends when a
// player kills the castaway. Each of the six is one spawn above the beach: the moment it
// appears, five of them leap down from the hill or the house and the one on the hill runs
// down it, then each runs its own lane at 8 yd/s to its post beside its brother and goes for
// him there. The post is its home from the start, so one pulled on the way comes
// back to the post. The other castaways stand about the beach with their swords ready until a
// player comes near. A castaway's corpse stays 39 s. Castaways go only for players on sight:
// Sebastian and the brothers are hostile to them too.
enum WashedUp
{
    NPC_TIM_HAYWARD                 = 36454,
    NPC_WALT_HAYWARD                = 36455,
    NPC_TRENT_HAYWARD               = 36491,
    NPC_RON_HAYWARD                 = 36492,

    SPELL_PLANKED                   = 75395
};

// Route.front() is the spawn point and Route.back() the post, with the facing it takes there.
// With JumpMs set, the castaway leaps from the spawn point to Route[1] in that time and runs
// the rest from there; without, it runs the whole route down the hill.
struct CastawayLane
{
    uint32 Brother;
    uint32 JumpMs;
    std::vector<Position> Route;
};

std::array<CastawayLane, 6> const CastawayLanes =
{ {
    { NPC_RON_HAYWARD, 0, {
        { -2324.167f, 2246.646f, 8.907f }, { -2323.221f, 2248.409f, 8.061f }, { -2322.748f, 2249.291f, 7.414f },
        { -2322.275f, 2250.173f, 6.856f }, { -2321.803f, 2251.055f, 5.953f }, { -2320.857f, 2252.818f, 5.186f },
        { -2320.385f, 2253.700f, 3.841f }, { -2319.912f, 2254.582f, 3.546f }, { -2319.440f, 2255.464f, 2.864f },
        { -2318.967f, 2256.346f, 1.974f }, { -2318.022f, 2258.109f, 0.902f }, { -2317.549f, 2258.991f, 0.365f },
        { -2313.894f, 2265.714f, 0.549f }, { -2308.644f, 2270.214f, 0.549f },
        { -2306.757f, 2271.391f, 0.188f, 5.346f } } },
    { NPC_TRENT_HAYWARD, 1670, {
        { -2351.700f, 2303.554f, 8.474f }, { -2344.650f, 2295.500f, 0.490f }, { -2328.942f, 2293.398f, 0.902f },
        { -2325.942f, 2292.898f, 0.652f }, { -2319.734f, 2291.795f, 0.314f }, { -2314.852f, 2285.272f, 0.784f },
        { -2311.102f, 2279.772f, 0.534f },
        { -2308.969f, 2276.748f, 0.254f, 5.334f } } },
    { NPC_TIM_HAYWARD, 1449, {
        { -2343.314f, 2312.708f, 8.626f }, { -2337.340f, 2307.110f, 0.423f }, { -2325.344f, 2299.993f, 0.694f },
        { -2320.344f, 2296.993f, 0.694f }, { -2316.347f, 2294.377f, 0.465f }, { -2309.255f, 2289.290f, 0.338f },
        { -2308.164f, 2288.204f, 0.211f, 5.634f } } },
    { NPC_WALT_HAYWARD, 2567, {
        { -2358.651f, 2251.280f, 10.976f }, { -2340.230f, 2263.750f, 0.391f }, { -2334.638f, 2266.781f, 0.667f },
        { -2331.138f, 2268.781f, 0.917f }, { -2326.888f, 2271.031f, 0.667f }, { -2324.388f, 2272.281f, 0.417f },
        { -2311.545f, 2279.313f, 0.443f },
        { -2309.847f, 2279.136f, 0.322f, 6.179f } } },
    { NPC_TIM_HAYWARD, 1102, {
        { -2325.948f, 2333.441f, 8.005f }, { -2328.670f, 2317.590f, 0.781f }, { -2326.418f, 2315.505f, 0.758f },
        { -2324.168f, 2313.255f, 0.758f }, { -2323.668f, 2312.505f, 1.258f }, { -2322.168f, 2311.005f, 2.258f },
        { -2321.418f, 2310.505f, 1.508f }, { -2320.168f, 2309.005f, 0.758f }, { -2316.168f, 2305.005f, 0.758f },
        { -2315.418f, 2304.255f, 0.758f }, { -2314.168f, 2302.755f, 0.508f }, { -2310.665f, 2298.920f, 0.235f },
        { -2306.661f, 2289.369f, 0.143f, 5.109f } } },
    { NPC_TIM_HAYWARD, 1097, {
        { -2375.964f, 2284.384f, 8.675f }, { -2360.340f, 2284.620f, 0.682f }, { -2358.124f, 2285.388f, 0.990f },
        { -2352.124f, 2285.388f, 0.740f }, { -2346.124f, 2285.388f, 0.490f }, { -2336.374f, 2285.638f, 0.740f },
        { -2329.374f, 2285.638f, 0.490f }, { -2318.908f, 2285.656f, 0.299f }, { -2315.657f, 2285.778f, 0.541f },
        { -2312.907f, 2285.778f, 0.791f }, { -2309.907f, 2285.778f, 0.541f },
        { -2308.906f, 2285.900f, 0.283f, 0.024f } } }
} };

uint32 const CastawayCorpseDelay        = 39;
uint32 const CastawayScanMs             = 2000;
float const CastawayBrotherReach        = 30.0f;
uint32 const PlankedFirstMinMs          = 5000;
uint32 const PlankedFirstMaxMs          = 13000;
uint32 const PlankedRepeatMinMs         = 11000;
uint32 const PlankedRepeatMaxMs         = 20000;

struct npc_gilneas_forsaken_castaway : public ScriptedAI
{
    npc_gilneas_forsaken_castaway(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetCorpseDelay(CastawayCorpseDelay);
        _plankedTimer = urand(PlankedFirstMinMs, PlankedFirstMaxMs);
        _scanTimer = CastawayScanMs;
        _jumping = false;
        _running = false;

        float x, y, z;
        me->GetRespawnPosition(x, y, z);
        Position spawn(x, y, z);
        _lane = nullptr;
        for (CastawayLane const& lane : CastawayLanes)
            if (lane.Route.front().GetExactDist2d(&spawn) < 1.0f)
                _lane = &lane;

        if (!_lane)
            return;

        // Reset also runs on the way home from a fight; only one standing on its spawn point
        // has just appeared.
        _setOff = me->GetExactDist2d(&_lane->Route.front()) < 1.0f;
        me->SetHomePosition(_lane->Route.back());
    }

    void JustReachedHome() override
    {
        _setOff = false;
        _scanTimer = 0;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_jumping || _running || !who->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        ScriptedAI::MoveInLineOfSight(who);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _jumping = false;
        _running = false;
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            if (_plankedTimer > diff)
                _plankedTimer -= diff;
            else if (me->IsWithinMeleeRange(me->GetVictim()))
            {
                DoCastVictim(SPELL_PLANKED);
                _plankedTimer = urand(PlankedRepeatMinMs, PlankedRepeatMaxMs);
            }

            DoMeleeAttackIfReady();
            return;
        }

        if (!_lane || me->IsInEvadeMode())
            return;

        if (_setOff)
        {
            _setOff = false;
            if (_lane->JumpMs)
            {
                // The core times the arc from its length at speedXY and makes it speedZ^2 / 2g
                // high, so these give the jump its duration under normal gravity.
                float seconds = _lane->JumpMs / float(IN_MILLISECONDS);
                Position const& landing = _lane->Route[1];
                _jumping = true;
                me->GetMotionMaster()->MoveJump(landing, me->GetExactDist(&landing) / seconds, Movement::gravity * seconds / 2.0f, POINT_LANDED);
            }
            else
                RunFrom(0);
            return;
        }

        // The run goes into the active slot only once the jump has left the controlled one.
        if (_jumping)
        {
            if (!me->movespline->Finalized() || me->GetMotionMaster()->GetMotionSlot(MOTION_SLOT_CONTROLLED))
                return;

            _jumping = false;
            RunFrom(1);
            return;
        }

        if (_running)
        {
            if (!me->movespline->Finalized())
                return;

            _running = false;
            _scanTimer = 0;
        }

        if (_scanTimer > diff)
        {
            _scanTimer -= diff;
            return;
        }

        _scanTimer = CastawayScanMs;
        Creature* brother = me->FindNearestCreature(_lane->Brother, CastawayBrotherReach);
        if (!brother || !me->IsValidAttackTarget(brother))
            return;

        me->SetNoCallAssistance(true);
        AttackStart(brother);
        if (!brother->GetVictim() && brother->IsAIEnabled)
            brother->AI()->AttackStart(me);
    }

private:
    static constexpr uint32 POINT_LANDED = 1;
    static constexpr uint32 POINT_POST = 2;

    // MoveSmoothPath overwrites the first point, the spawn or landing point, with the current position.
    void RunFrom(size_t node)
    {
        _running = true;
        me->GetMotionMaster()->MoveSmoothPath(POINT_POST, _lane->Route.data() + node, _lane->Route.size() - node, false, false);
    }

    CastawayLane const* _lane = nullptr;
    uint32 _plankedTimer = 0;
    uint32 _scanTimer = 0;
    bool _setOff = false;
    bool _jumping = false;
    bool _running = false;
};

// A brother keeps his spot: he fights whichever castaway comes at him from where he stands,
// turns to another one in reach if his own is pulled away, and with none left holds his sword
// ready facing the way he stood. He never goes looking for a castaway himself.
struct npc_gilneas_hayward_brother : public ScriptedAI
{
    npc_gilneas_hayward_brother(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        me->SetNoCallAssistance(true);
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
    }

    // LoadCreaturesAddon on the way home puts the addon's emote back.
    void JustReachedHome() override
    {
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    // Every AttackStop clears the flag, and a call would pull an idle brother onto a castaway
    // he cannot reach from his spot.
    void AttackStart(Unit* who) override
    {
        me->SetNoCallAssistance(true);
        ScriptedAI::AttackStart(who);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!UpdateVictim())
            return;

        if (!me->IsWithinMeleeRange(me->GetVictim()))
        {
            for (Unit* attacker : me->getAttackers())
            {
                if (attacker != me->GetVictim() && me->IsWithinMeleeRange(attacker) && me->IsValidAttackTarget(attacker))
                {
                    AttackStart(attacker);
                    break;
                }
            }
        }

        DoMeleeAttackIfReady();
    }
};

/*######
## Quest 14465 - To Greymane Manor, the ride
######*/

// Taking the quest from Gwen Armstead puts the player on a Swift Mountain Horse (69256 -> 69255,
// ridden with Carriage Ride 69254, which adds phase 184). 1.6 s later the horse runs at 13 yd/s
// out of Duskhaven, leaping its closed north gate, north up the hill road and over the bridge,
// leaps the manor gate, sets the rider down inside it and is gone 4.5 s later. 30 s in all. A
// rider who gets off on the way is left where they are.
enum ToGreymaneManorRide
{
    POINT_HORSE_RUN                     = 1,
    POINT_HORSE_LEAP                    = 2,

    SPELL_UPDATE_ZONE_AURAS_AND_PHASE   = 93862
};

Milliseconds const SwiftMountainHorseDepart = Milliseconds(1600);
uint32 const SwiftMountainHorseGoneMs       = 4500;
float const SwiftMountainHorseSpeed         = 13.0f;
float const GroundRouteStep                 = 6.0f;
// A floor lying on the ground (a road, a threshold) counts; anything higher is a roof or a tree.
float const GroundRouteFloorAbove           = 3.0f;
// A route whose node heights already lie on the road is probed from its own line instead, so a
// bridge over a ravine is found and the ravine floor is not.
float const RoadLineStep                    = 4.0f;
float const RoadLineProbeAbove              = 2.0f;
float const RoadLineProbeDepth              = 10.0f;

float GroundRouteZ(Unit const* mover, float x, float y, float fallback)
{
    Map const* map = mover->GetMap();
    float ground = map->GetStaticHeight(mover->GetPhaseShift(), x, y, MAX_HEIGHT, false);
    if (ground <= INVALID_HEIGHT)
        return fallback;

    float floor = map->GetStaticHeight(mover->GetPhaseShift(), x, y, ground + GroundRouteFloorAbove, true, GroundRouteFloorAbove + 1.0f);
    return floor > ground ? floor : ground;
}

float RoadLineZ(Unit const* mover, float x, float y, float lineZ)
{
    float z = mover->GetMap()->GetStaticHeight(mover->GetPhaseShift(), x, y, lineZ + RoadLineProbeAbove, true, RoadLineProbeDepth);
    return z > INVALID_HEIGHT ? z : lineZ;
}

// A road cut into short steps, each on the ground or on a floor: pathfinding is off, and a spline
// between the corners alone would cut through the hillside. nodes[0] stands for the mover's own
// position and is not used. Heights are only a fallback, unless onNodeLine says the nodes lie on
// the road.
std::vector<Position> BuildGroundRoute(Unit const* mover, Position const* nodes, size_t count, bool onNodeLine = false)
{
    std::vector<Position> route;
    route.push_back(mover->GetPosition());

    float const stepLength = onNodeLine ? RoadLineStep : GroundRouteStep;
    Position from = mover->GetPosition();
    for (size_t i = 1; i < count; ++i)
    {
        Position const& to = nodes[i];
        uint32 steps = std::max<uint32>(1, uint32(std::ceil(from.GetExactDist2d(&to) / stepLength)));
        for (uint32 step = 1; step <= steps; ++step)
        {
            float t = float(step) / float(steps);
            float x = from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * t;
            float y = from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * t;
            float z = from.GetPositionZ() + (to.GetPositionZ() - from.GetPositionZ()) * t;
            route.emplace_back(x, y, onNodeLine ? RoadLineZ(mover, x, y, z) : GroundRouteZ(mover, x, y, z));
        }
        from = to;
    }

    return route;
}

// Three runs; each of the first two ends where the horse takes off over a gate (196399, then
// 196401, ~5.2 and ~5.7 yd high) and the next begins where it lands. A run's node 0 is replaced by
// wherever the horse stands.
std::array<Position, 5> const SwiftMountainHorseToNorthGate =
{ {
    { -1904.04f, 2255.25f, 42.41f },
    { -1889.53f, 2261.99f, 42.46f },
    { -1856.53f, 2298.99f, 42.46f },
    { -1836.46f, 2318.37f, 38.64f },
    { -1825.73f, 2326.44f, 38.32f }
} };

std::array<Position, 8> const SwiftMountainHorseToManorGate =
{ {
    { -1808.95f, 2339.06f, 37.83f },
    { -1789.19f, 2353.92f, 37.24f },
    { -1782.69f, 2382.67f, 43.49f },
    { -1778.94f, 2422.92f, 55.74f },
    { -1758.44f, 2461.67f, 67.99f },
    { -1711.19f, 2466.42f, 82.99f },
    { -1692.50f, 2494.37f, 95.12f },
    { -1688.95f, 2498.47f, 95.81f }
} };

std::array<Position, 2> const SwiftMountainHorseIntoManor =
{ {
    { -1673.79f, 2515.77f, 97.96f },
    { -1669.87f, 2520.10f, 97.90f }
} };

struct SwiftMountainHorseRun
{
    Position const* Route;
    size_t Count;
    uint32 LeapMs; // over the gate onto the next run's node 0; 0 on the last run
};

// Each leap keeps 13 yd/s along the ground and clears its gate by ~1.2 yd.
std::array<SwiftMountainHorseRun, 3> const SwiftMountainHorseRuns =
{ {
    { SwiftMountainHorseToNorthGate.data(), SwiftMountainHorseToNorthGate.size(), 1618 },
    { SwiftMountainHorseToManorGate.data(), SwiftMountainHorseToManorGate.size(), 1772 },
    { SwiftMountainHorseIntoManor.data(),   SwiftMountainHorseIntoManor.size(),   0 }
} };

struct npc_gilneas_swift_mountain_horse : public NullCreatureAI
{
    npc_gilneas_swift_mountain_horse(Creature* creature) : NullCreatureAI(creature) { }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
            return;

        if (apply)
        {
            if (!_riderGuid.IsEmpty())
                return;

            // Held until it sets off, or the rider could walk it about.
            _riderGuid = passenger->GetGUID();
            me->SetControlled(true, UNIT_STATE_ROOT);
            _scheduler.Schedule(SwiftMountainHorseDepart, [this](TaskContext /*context*/)
            {
                me->SetControlled(false, UNIT_STATE_ROOT);
                me->SetSpeed(MOVE_RUN, SwiftMountainHorseSpeed);
                Run(0);
            });
            return;
        }

        if (_done)
            return;

        _done = true;
        _moving = false;
        _scheduler.CancelAll();
        me->StopMoving();
        me->DespawnOrUnsummon(SwiftMountainHorseGoneMs);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        // The next move goes out only once the last has left both slots.
        if (!_moving || _done || !me->movespline->Finalized() || me->GetMotionMaster()->GetMotionSlot(MOTION_SLOT_CONTROLLED))
            return;

        if (_leaping)
        {
            _leaping = false;
            Run(_run + 1);
            return;
        }

        SwiftMountainHorseRun const& run = SwiftMountainHorseRuns[_run];
        if (run.LeapMs)
        {
            // The core times the arc from its length at speedXY and makes it speedZ^2 / 2g high.
            Position const& node = SwiftMountainHorseRuns[_run + 1].Route[0];
            Position landing(node.GetPositionX(), node.GetPositionY(), RoadLineZ(me, node.GetPositionX(), node.GetPositionY(), node.GetPositionZ()));
            float seconds = run.LeapMs / float(IN_MILLISECONDS);
            _leaping = true;
            me->GetMotionMaster()->MoveJump(landing, me->GetExactDist(&landing) / seconds, Movement::gravity * seconds / 2.0f, POINT_HORSE_LEAP);
            return;
        }

        _done = true;
        _moving = false;
        Player* rider = ObjectAccessor::GetPlayer(*me, _riderGuid);
        DoCastSelf(SPELL_EJECT_ALL_PASSENGERS, true);
        if (rider)
            me->CastSpell(rider, SPELL_UPDATE_ZONE_AURAS_AND_PHASE, true);
        me->DespawnOrUnsummon(SwiftMountainHorseGoneMs);
    }

private:
    void Run(size_t index)
    {
        _run = index;
        _moving = true;
        SwiftMountainHorseRun const& run = SwiftMountainHorseRuns[index];
        std::vector<Position> route = BuildGroundRoute(me, run.Route, run.Count, true);
        me->GetMotionMaster()->MoveSmoothPath(POINT_HORSE_RUN, route.data(), route.size(), false, false);
    }

    TaskScheduler _scheduler;
    ObjectGuid _riderGuid;
    size_t _run = 0;
    bool _moving = false;
    bool _leaping = false;
    bool _done = false;
};

/*######
## The stagecoach parked at the Greymane Manor gate
######*/

// The Stagecoach Harness 38755 stands at the gate with its two Stagecoach Horses and the
// Stagecoach Carriage 44928 on it; in the carriage sit Marie Allen, Gwen Armstead, Krennan
// Aranas and a watchman, with Lorna Crowley and a second watchman up on the roof. The roof
// watchman is only there while the player rides up to the manor (phase 184). Each vehicle puts
// out and seats its own passengers; the seat table has the horses inside the harness and faces
// everyone forward, so each is placed again where it belongs. The Exodus coach below is put
// together the same way.
enum GreymaneManorStagecoach
{
    NPC_STAGECOACH_HORSE        = 43338,
    NPC_STAGECOACH_CARRIAGE     = 44928,
    NPC_COACH_MARIE_ALLEN       = 38853,
    NPC_COACH_GWEN_ARMSTEAD     = 44460,
    NPC_COACH_KRENNAN_ARANAS    = 36138,
    NPC_COACH_WATCHMAN          = 43907,
    NPC_COACH_ROOF_WATCHMAN     = 37946,
    NPC_COACH_LORNA_CROWLEY     = 51409,

    PHASE_CARRIAGE_RIDE         = 184
};

struct StagecoachSeat
{
    uint32 Entry;
    int8 Seat;
    Position Offset;
};

std::array<StagecoachSeat, 3> const StagecoachHarnessSeats =
{ {
    { NPC_STAGECOACH_HORSE,     0, { 3.4764757f, -0.7888257f, 0.0f, 0.0f } },
    { NPC_STAGECOACH_HORSE,     1, { 3.4764752f, 0.7888333f, 0.0f, 0.0f } },
    { NPC_STAGECOACH_CARRIAGE,  2, { 0.0f, 0.0f, -0.0138889f, 0.0f } }
} };

std::array<StagecoachSeat, 6> const StagecoachCarriageSeats =
{ {
    { NPC_COACH_MARIE_ALLEN,    1, { 0.25f, 0.0f, -0.4f, 0.0f } },
    { NPC_COACH_GWEN_ARMSTEAD,  2, { 0.0f, 0.0f, -0.4f, float(M_PI) } },
    { NPC_COACH_KRENNAN_ARANAS, 3, { 0.0f, 0.0f, -0.4f, float(M_PI) } },
    { NPC_COACH_WATCHMAN,       4, { 0.0f, -0.8f, -0.4f, float(M_PI) } },
    { NPC_COACH_ROOF_WATCHMAN,  5, { 1.0f, -1.8f, 3.1f, 0.0f } },
    { NPC_COACH_LORNA_CROWLEY,  6, { 1.0f, 0.4f, 3.0f, float(M_PI) / 6.0f } }
} };

template<size_t N>
struct npc_gilneas_stagecoach : public NullCreatureAI
{
    npc_gilneas_stagecoach(Creature* creature, std::array<StagecoachSeat, N> const& seats) : NullCreatureAI(creature), _seats(seats) { }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        if (!apply)
            return;

        for (StagecoachSeat const& seat : _seats)
            if (seat.Seat == seatId && seat.Entry == passenger->GetEntry())
                Reseat(passenger, seat.Offset);
    }

    // Seated on the first update rather than on creation: a passenger can only board a vehicle
    // that is in the world.
    void UpdateAI(uint32 /*diff*/) override
    {
        if (_boarded)
            return;

        _boarded = true;
        for (StagecoachSeat const& seat : _seats)
        {
            TempSummon* passenger = me->SummonCreature(seat.Entry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
            if (!passenger)
                continue;

            // Gone with the vehicle, as a vehicle_template_accessory would be.
            passenger->AddUnitTypeMask(UNIT_MASK_ACCESSORY);
            if (seat.Entry == NPC_COACH_ROOF_WATCHMAN && me->GetEntry() == NPC_STAGECOACH_CARRIAGE)
            {
                PhasingHandler::ResetPhaseShift(passenger);
                PhasingHandler::AddPhase(passenger, PHASE_CARRIAGE_RIDE, true);
            }
            passenger->CastCustomSpell(VEHICLE_SPELL_RIDE_HARDCODED, SPELLVALUE_BASE_POINT0, seat.Seat + 1, me, TRIGGERED_FULL_MASK);
        }
    }

private:
    // Replaces the join event's spline, which goes to the seat table's offset facing forward.
    static void Reseat(Unit* passenger, Position const& offset)
    {
        passenger->m_movementInfo.transport.pos.Relocate(offset);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(offset.GetPositionX(), offset.GetPositionY(), offset.GetPositionZ(), false, true);
        init.SetFacing(offset.GetOrientation());
        init.SetTransportEnter();
        init.Launch();
    }

    std::array<StagecoachSeat, N> const& _seats;
    bool _boarded = false;
};

struct npc_gilneas_parked_stagecoach_harness : public npc_gilneas_stagecoach<3>
{
    npc_gilneas_parked_stagecoach_harness(Creature* creature) : npc_gilneas_stagecoach<3>(creature, StagecoachHarnessSeats) { }
};

struct npc_gilneas_parked_stagecoach_carriage : public npc_gilneas_stagecoach<6>
{
    npc_gilneas_parked_stagecoach_carriage(Creature* creature) : npc_gilneas_stagecoach<6>(creature, StagecoachCarriageSeats) { }
};

/*######
## Quest 24438 - Exodus
######*/

// Clicking the parked stagecoach with Exodus in the log (Summon Carriage 72767) puts out a coach
// of the player's own beside them, facing their way: harness 43336 with its two horses, carriage
// 43337 and the same six riders. It is in phase 194 only, so it is put together out of the
// player's sight. Once the riders are in, the player takes seat 0 of the carriage (Ride Vehicle
// 72764, after Phase 74096 so the carriage can be reached), which counts as "Carriage boarded";
// the ride aura keeps 194 on the player and 186 off, whatever area they cross (spell_area), so
// the parked coach and the manor are gone and only this coach is left. 2.1 s later the coach runs
// at 14 yd/s down the hill road, through the King's Gate and west to the Stagecoach Crash Site;
// on the last stretch Lorna shouts a warning and the two Ogre Ambushers throw boulders onto the
// road. Beside Liam the player is set down and is back in 186; the coach, put in 186 as well so
// it can still be seen, drives on at 7 yd/s and is gone at the end of the road. A player who
// leaves early (logging out) loses the coach at once. Setting off, the harness updates the
// rider's zone auras (89180); at the crash site it pings the carriage (81368), the carriage puts
// its first-seat passenger off (77946) and updates the rider's auras and phases (93862).
enum Exodus
{
    NPC_EXODUS_HARNESS              = 43336,
    NPC_EXODUS_CARRIAGE             = 43337,
    NPC_OGRE_AMBUSHER               = 38762,

    SPELL_EXODUS_RIDE_CARRIAGE      = 72764,
    SPELL_EXODUS_PHASE              = 74096,
    SPELL_GILNEAS_PHASE_186         = 69484,
    SPELL_THROW_BOULDER             = 72768,
    SPELL_UPDATE_ZONE_AURAS_CREATOR = 89180,
    SPELL_PING_CARRIAGE             = 81368,
    SPELL_EJECT_PASSENGER_1         = 77946,

    SEAT_EXODUS_RIDER               = 0,
    SEAT_EXODUS_CARRIAGE            = 2,
    SEAT_EXODUS_LORNA               = 6,

    SAY_LORNA_UNDER_ATTACK          = 0,

    DATA_EXODUS_RIDER               = 1,
    ACTION_EXODUS_RIDER_BOARDED     = 1,
    ACTION_EXODUS_RIDER_LEFT        = 2,

    ROUTE_EXODUS_NONE               = 0,
    ROUTE_EXODUS_CRASH_SITE         = 1,
    ROUTE_EXODUS_ROAD_END           = 2,

    PHASE_GILNEAS_186               = 186,
    PHASE_EXODUS_RIDE               = 194
};

uint32 const ExodusCoachLifetimeMs          = 180000;
Milliseconds const ExodusSeatCheck          = Milliseconds(100);
uint32 const ExodusSeatChecks               = 30;
Milliseconds const ExodusBoardTimeout       = Milliseconds(1000);
Milliseconds const ExodusDepartDelay        = Milliseconds(2100);
float const ExodusCoachSpeed                = 14.0f;
float const ExodusLeaveSpeed                = 7.0f;
// Checked every update; at 14 yd/s the coach covers under 2 yd between two.
float const ExodusPassRadius                = 4.0f;
float const ExodusAmbusherSearch            = 100.0f;

Position const ExodusRiderLanding           = { -2216.0361f, 1816.3713f, 12.163871f, 3.4595966f };
Position const ExodusWarningPoint           = { -2046.99f, 1909.69f, 80.55f };
Position const ExodusAmbushPoint            = { -2085.9092f, 1891.0759f, 59.734818f };

std::array<StagecoachSeat, 3> const ExodusHarnessSeats =
{ {
    { NPC_STAGECOACH_HORSE,     0, { 3.4764757f, -0.7888257f, 0.0f, 0.0f } },
    { NPC_STAGECOACH_HORSE,     1, { 3.4764752f, 0.7888333f, 0.0f, 0.0f } },
    { NPC_EXODUS_CARRIAGE,      SEAT_EXODUS_CARRIAGE, { 0.0f, 0.0f, -0.0138889f, 0.0f } }
} };

// Node 0 is replaced by wherever the coach stands.
std::array<Position, 61> const ExodusRoute =
{ {
    { -1670.69f, 2530.55f, 97.85f },
    { -1673.8396f, 2518.727f, 97.94112f },
    { -1675.8396f, 2515.977f, 97.94112f },
    { -1678.8396f, 2511.727f, 97.94112f },
    { -1686.1624f, 2502.5347f, 97.59321f },
    { -1693.6624f, 2493.0347f, 94.84321f },
    { -1698.1624f, 2486.7847f, 92.59321f },
    { -1701.1624f, 2480.0347f, 89.84321f },
    { -1704.4124f, 2473.5347f, 87.09321f },
    { -1702.6624f, 2460.5347f, 83.59321f },
    { -1700.4124f, 2452.0347f, 82.09321f },
    { -1699.1624f, 2441.2847f, 79.34321f },
    { -1698.9124f, 2429.2847f, 75.84321f },
    { -1703.1624f, 2422.7847f, 72.84321f },
    { -1714.4124f, 2407.0347f, 65.34321f },
    { -1724.6624f, 2392.7847f, 61.59321f },
    { -1732.1624f, 2373.7847f, 61.34321f },
    { -1736.9124f, 2358.2847f, 64.59321f },
    { -1743.9124f, 2342.0347f, 68.09321f },
    { -1749.9124f, 2322.5347f, 71.34321f },
    { -1757.1624f, 2304.2847f, 75.59321f },
    { -1764.4124f, 2290.7847f, 78.59321f },
    { -1777.4124f, 2269.2847f, 83.09321f },
    { -1794.4124f, 2255.0347f, 87.09321f },
    { -1812.4124f, 2245.7847f, 89.59321f },
    { -1828.4124f, 2232.2847f, 89.84321f },
    { -1843.1624f, 2212.5347f, 89.84321f },
    { -1855.1624f, 2194.0347f, 89.84321f },
    { -1867.4124f, 2172.7847f, 89.84321f },
    { -1869.1624f, 2152.7847f, 89.84321f },
    { -1870.9124f, 2137.2847f, 89.84321f },
    { -1871.4124f, 2121.2847f, 89.84321f },
    { -1871.4124f, 2107.7847f, 89.84321f },
    { -1871.67f, 2094.11f, 89.3169f },
    { -1873.9751f, 2065.2651f, 89.5669f },
    { -1877.78f, 2055.42f, 89.3169f },
    { -1881.0569f, 1990.4431f, 89.4798f },
    { -1877.0569f, 1960.9431f, 89.2298f },
    { -1876.03f, 1953.82f, 89.14267f },
    { -1881.5122f, 1913.095f, 89.39891f },
    { -1888.66f, 1905.74f, 89.15094f },
    { -1901.2f, 1902.605f, 89.436874f },
    { -1911.45f, 1902.105f, 89.436874f },
    { -1923.95f, 1901.355f, 89.436874f },
    { -1936.45f, 1901.105f, 89.436874f },
    { -1947.7f, 1901.105f, 89.436874f },
    { -1960.45f, 1901.105f, 89.436874f },
    { -1972.45f, 1901.355f, 89.436874f },
    { -1988.7f, 1901.355f, 89.436874f },
    { -1997.2f, 1902.105f, 89.436874f },
    { -2010.45f, 1906.605f, 88.186874f },
    { -2024.95f, 1910.355f, 86.186874f },
    { -2037.45f, 1911.605f, 82.936874f },
    { -2054.95f, 1908.105f, 76.936874f },
    { -2070.7f, 1900.605f, 69.186874f },
    { -2085.9092f, 1891.0759f, 59.734818f },
    { -2099.0244f, 1874.7029f, 49.532658f },
    { -2110.0244f, 1849.7029f, 37.782658f },
    { -2135.7744f, 1821.9529f, 23.532658f },
    { -2180.7744f, 1807.2029f, 13.032658f },
    { -2213.64f, 1808.83f, 11.8305f }
} };

std::array<Position, 9> const ExodusRoadEnd =
{ {
    { -2213.64f, 1808.83f, 11.8305f },
    { -2222.135f, 1806.0798f, 11.763344f },
    { -2235.385f, 1801.5798f, 12.013344f },
    { -2269.385f, 1790.5798f, 11.763344f },
    { -2274.135f, 1789.0798f, 11.513344f },
    { -2279.885f, 1787.3298f, 11.513344f },
    { -2300.13f, 1780.33f, 11.19619f },
    { -2307.7808f, 1772.8125f, 11.141481f },
    { -2319.7986f, 1761.5295f, 11.060767f }
} };

struct ExodusBoulder
{
    Position Thrower;   // the Ogre Ambusher standing nearest this spot throws it, at Target
    Position Target;
    Milliseconds Delay;
};

std::array<ExodusBoulder, 3> const ExodusBoulders =
{ {
    { { -2132.67f, 1863.09f, 39.31f }, { -2100.3472f, 1852.4392f, 41.783604f }, Milliseconds(0) },
    { { -2129.46f, 1857.51f, 40.83f }, { -2103.842f, 1856.6146f, 42.041733f }, Milliseconds(0) },
    { { -2129.46f, 1857.51f, 40.83f }, { -2103.842f, 1856.6146f, 42.041733f }, Milliseconds(2050) }
} };

// 72767 - Summon Carriage
class spell_gilneas_exodus_summon_carriage : public SpellScript
{
    PrepareSpellScript(spell_gilneas_exodus_summon_carriage);

    SpellCastResult CheckRider()
    {
        Unit* caster = GetCaster();
        if (caster->GetTypeId() != TYPEID_PLAYER || caster->GetVehicle())
            return SPELL_FAILED_DONT_REPORT;

        // One coach at a time; a second click while the first is put out does nothing.
        if (caster->GetSummonedCreatureByEntry(NPC_EXODUS_HARNESS))
            return SPELL_FAILED_DONT_REPORT;

        return SPELL_CAST_OK;
    }

    // Instead of the summon's own vehicle handling, which would seat the player on the harness.
    void SummonCoach(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        // Beside the player and facing their way, where the spell puts it. No summoner, so the coach
        // starts in no phase and no client is sent it before it is in 194.
        WorldLocation const* dest = GetHitDest();
        Position const start = dest ? Position(*dest) : player->GetPosition();
        TempSummon* harness = player->GetMap()->SummonCreature(NPC_EXODUS_HARNESS, start, nullptr, ExodusCoachLifetimeMs, nullptr);
        if (!harness)
            return;

        harness->SetCreatorGUID(player->GetGUID());
        player->AddSummonedCreature(harness->GetGUID(), NPC_EXODUS_HARNESS);
        PhasingHandler::AddPhase(harness, PHASE_EXODUS_RIDE, true);
        if (harness->IsAIEnabled)
            harness->AI()->SetGUID(player->GetGUID(), DATA_EXODUS_RIDER);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_gilneas_exodus_summon_carriage::CheckRider);
        OnEffectHit += SpellEffectFn(spell_gilneas_exodus_summon_carriage::SummonCoach, EFFECT_0, SPELL_EFFECT_SUMMON);
    }
};

// 72768 - Throw Boulder
// The spell lands where its caster's channel is, and the Ogre Ambushers never channel anything,
// so the boulder would go nowhere: each ambusher throws at its own spot on the road instead.
class spell_gilneas_exodus_throw_boulder : public SpellScript
{
    PrepareSpellScript(spell_gilneas_exodus_throw_boulder);

    // After target selection, before the cast is sent.
    void AimAtRoad()
    {
        Unit* caster = GetCaster();
        ExodusBoulder const* nearest = nullptr;
        for (ExodusBoulder const& boulder : ExodusBoulders)
            if (!nearest || caster->GetExactDist2d(&boulder.Thrower) < caster->GetExactDist2d(&nearest->Thrower))
                nearest = &boulder;

        WorldLocation dest(caster->GetMapId(), nearest->Target);
        SetExplTargetDest(dest);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_gilneas_exodus_throw_boulder::AimAtRoad);
    }
};

// 89180 - Update Zone Auras DEMON CREATOR
// Cast at the rider as the coach sets off. It goes to the caster's summoner, and the coach is put
// out with none (see above), so it goes to the one who created it.
class spell_gilneas_exodus_update_zone_auras : public SpellScript
{
    PrepareSpellScript(spell_gilneas_exodus_update_zone_auras);

    void TargetCreator(WorldObject*& target)
    {
        if (!target)
            target = ObjectAccessor::GetUnit(*GetCaster(), GetCaster()->GetCreatorGUID());
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_gilneas_exodus_update_zone_auras::TargetCreator, EFFECT_0, TARGET_UNIT_SUMMONER);
    }
};

// 77946 - Eject Passenger 1
// Cast by the carriage on itself at the crash site: whoever sits in its first seat gets off.
class spell_gilneas_exodus_eject_passenger : public SpellScript
{
    PrepareSpellScript(spell_gilneas_exodus_eject_passenger);

    void Eject(SpellEffIndex /*effIndex*/)
    {
        if (Vehicle* vehicle = GetHitUnit()->GetVehicleKit())
            if (Unit* passenger = vehicle->GetPassenger(0))
                passenger->ExitVehicle();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_exodus_eject_passenger::Eject, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

struct npc_gilneas_exodus_stagecoach_harness : public npc_gilneas_stagecoach<3>
{
    npc_gilneas_exodus_stagecoach_harness(Creature* creature) : npc_gilneas_stagecoach<3>(creature, ExodusHarnessSeats) { }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id != DATA_EXODUS_RIDER || !_riderGuid.IsEmpty())
            return;

        _riderGuid = guid;
        // Horses, carriage and riders take a few updates to be summoned and seated.
        _scheduler.Schedule(ExodusSeatCheck, [this](TaskContext context)
        {
            if (!RidersSeated() && context.GetRepeatCounter() < ExodusSeatChecks)
            {
                context.Repeat();
                return;
            }

            BoardRider();
        });
    }

    void DoAction(int32 action) override
    {
        if (_dismissed)
            return;

        switch (action)
        {
            case ACTION_EXODUS_RIDER_BOARDED:
                if (_riderBoarded)
                    return;

                _riderBoarded = true;
                if (Player* rider = GetRider())
                    rider->KilledMonsterCredit(NPC_STAGECOACH_CARRIAGE);
                _scheduler.Schedule(ExodusDepartDelay, [this](TaskContext /*context*/)
                {
                    Depart();
                });
                break;
            case ACTION_EXODUS_RIDER_LEFT:
                if (_arrived)
                    return;

                // Off the ride aura: back to 186 at once rather than at the next area border.
                if (Player* rider = GetRider())
                    rider->CastSpell(rider, SPELL_UPDATE_ZONE_AURAS_AND_PHASE, true);
                Dismiss();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        npc_gilneas_stagecoach<3>::UpdateAI(diff);
        _scheduler.Update(diff);

        if (_dismissed || _route == ROUTE_EXODUS_NONE)
            return;

        if (me->movespline->Finalized())
        {
            uint8 route = _route;
            _route = ROUTE_EXODUS_NONE;
            if (route == ROUTE_EXODUS_CRASH_SITE)
                SetDownRider();
            else
                Dismiss();
            return;
        }

        if (_arrived)
            return;

        if (!_warned && me->GetExactDist2d(&ExodusWarningPoint) < ExodusPassRadius)
        {
            _warned = true;
            Warn();
        }

        if (!_ambushed && me->GetExactDist2d(&ExodusAmbushPoint) < ExodusPassRadius)
        {
            _ambushed = true;
            Ambush();
        }
    }

private:
    Player* GetRider() const
    {
        return ObjectAccessor::GetPlayer(*me, _riderGuid);
    }

    Creature* GetCarriage() const
    {
        Vehicle* kit = me->GetVehicleKit();
        Unit* carriage = kit ? kit->GetPassenger(SEAT_EXODUS_CARRIAGE) : nullptr;
        return carriage && carriage->GetEntry() == NPC_EXODUS_CARRIAGE ? carriage->ToCreature() : nullptr;
    }

    bool RidersSeated() const
    {
        Creature* carriage = GetCarriage();
        if (!carriage)
            return false;

        for (StagecoachSeat const& seat : StagecoachCarriageSeats)
            if (!carriage->GetVehicleKit()->GetPassenger(seat.Seat))
                return false;

        return true;
    }

    // The harness and every creature riding it or its carriage, harness first.
    std::vector<Creature*> CoachUnits() const
    {
        std::vector<Creature*> units = { me };
        for (size_t i = 0; i < units.size(); ++i)
            if (Vehicle* kit = units[i]->GetVehicleKit())
                for (auto const& seat : kit->Seats)
                    if (Creature* passenger = ObjectAccessor::GetCreature(*me, seat.second.Passenger.Guid))
                        units.push_back(passenger);

        return units;
    }

    void BoardRider()
    {
        Player* rider = GetRider();
        Creature* carriage = GetCarriage();
        if (!rider || !carriage || rider->GetVehicle())
        {
            TC_LOG_ERROR("scripts", "Exodus: coach %s could not take its rider %s (carriage %s)", me->GetGUID().ToString().c_str(),
                _riderGuid.ToString().c_str(), carriage ? carriage->GetGUID().ToString().c_str() : "missing");
            Dismiss();
            return;
        }

        // The carriage is in 194 only, and a spell cannot reach what its caster cannot see.
        rider->AddAura(SPELL_EXODUS_PHASE, rider);
        rider->CastCustomSpell(SPELL_EXODUS_RIDE_CARRIAGE, SPELLVALUE_BASE_POINT0, SEAT_EXODUS_RIDER + 1, carriage, TRIGGERED_FULL_MASK);

        _scheduler.Schedule(ExodusBoardTimeout, [this](TaskContext /*context*/)
        {
            if (_riderBoarded)
                return;

            TC_LOG_ERROR("scripts", "Exodus: %s did not board the carriage of coach %s", _riderGuid.ToString().c_str(), me->GetGUID().ToString().c_str());
            if (Player* rider = GetRider())
                rider->RemoveAurasDueToSpell(SPELL_EXODUS_PHASE);
            Dismiss();
        });
    }

    void Depart()
    {
        Drive(ROUTE_EXODUS_CRASH_SITE, ExodusRoute.data(), ExodusRoute.size(), ExodusCoachSpeed);
        me->CastSpell(nullptr, SPELL_UPDATE_ZONE_AURAS_CREATOR, true);
    }

    // The road spans far more than a packed spline can carry (every point within about 256 yd of
    // the spline's middle), and MoveSmoothPath packs ground paths, so the spline is sent
    // uncompressed, and smooth, the only layout the uncompressed packet is written for; arrival is
    // watched in UpdateAI. The node heights lie on the road, so the bridge over the ravine past the
    // King's Gate is driven across, not dived under.
    void Drive(uint8 route, Position const* nodes, size_t count, float speed)
    {
        std::vector<Position> path = BuildGroundRoute(me, nodes, count, true);
        me->SetSpeed(MOVE_RUN, speed);

        Movement::MoveSplineInit init(me);
        for (Position const& point : path)
            init.Path().emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        init.SetSmooth();
        init.SetUncompressed();
        init.SetVelocity(speed);
        init.Launch();
        _route = route;
    }

    void Warn()
    {
        Creature* carriage = GetCarriage();
        Unit* lorna = carriage ? carriage->GetVehicleKit()->GetPassenger(SEAT_EXODUS_LORNA) : nullptr;
        if (lorna && lorna->GetEntry() == NPC_COACH_LORNA_CROWLEY && lorna->ToCreature()->IsAIEnabled)
            lorna->ToCreature()->AI()->Talk(SAY_LORNA_UNDER_ATTACK, GetRider());
    }

    void Ambush()
    {
        std::list<Creature*> ogres;
        me->GetCreatureListWithEntryInGrid(ogres, NPC_OGRE_AMBUSHER, ExodusAmbusherSearch);

        for (ExodusBoulder const& boulder : ExodusBoulders)
        {
            Creature* thrower = nullptr;
            for (Creature* ogre : ogres)
                if (ogre->IsAlive() && (!thrower || ogre->GetExactDist2d(&boulder.Thrower) < thrower->GetExactDist2d(&boulder.Thrower)))
                    thrower = ogre;

            if (!thrower)
                return;

            ObjectGuid throwerGuid = thrower->GetGUID();
            _scheduler.Schedule(boulder.Delay, [this, throwerGuid](TaskContext /*context*/)
            {
                if (Creature* ogre = ObjectAccessor::GetCreature(*me, throwerGuid))
                    ogre->CastSpell(ogre, SPELL_THROW_BOULDER, true);
            });
        }
    }

    void SetDownRider()
    {
        _arrived = true;

        // The player is back in 186 once off the carriage.
        for (Creature* unit : CoachUnits())
            PhasingHandler::AddPhase(unit, PHASE_GILNEAS_186, true);

        Creature* carriage = GetCarriage();
        Player* rider = GetRider();
        if (carriage)
            me->CastSpell(nullptr, SPELL_PING_CARRIAGE, true);
        if (rider && carriage && rider->GetVehicleBase() == carriage)
        {
            // 186 before the ride aura goes, which takes 194 with it: with no phase in between
            // the coach would drop out of sight for an instant.
            rider->AddAura(SPELL_GILNEAS_PHASE_186, rider);
            carriage->CastSpell(carriage, SPELL_EJECT_PASSENGER_1, true);
            // The eject leaves the rider at the carriage (ExitVehicle ignores an exit point here).
            rider->NearTeleportTo(ExodusRiderLanding.GetPositionX(), ExodusRiderLanding.GetPositionY(), ExodusRiderLanding.GetPositionZ(), ExodusRiderLanding.GetOrientation());
            carriage->CastSpell(rider, SPELL_UPDATE_ZONE_AURAS_AND_PHASE, true);
        }

        Drive(ROUTE_EXODUS_ROAD_END, ExodusRoadEnd.data(), ExodusRoadEnd.size(), ExodusLeaveSpeed);
    }

    void Dismiss()
    {
        if (_dismissed)
            return;

        _dismissed = true;
        _scheduler.CancelAll();
        me->StopMoving();
        if (Player* rider = GetRider())
            rider->RemoveSummonedCreature(me->GetGUID());

        // Hidden first: a passenger unsummoned in its seat would be seen hopping off.
        std::vector<Creature*> units = CoachUnits();
        for (Creature* unit : units)
            unit->SetVisible(false);
        for (auto itr = units.rbegin(); itr != units.rend(); ++itr)
            (*itr)->DespawnOrUnsummon();
    }

    TaskScheduler _scheduler;
    ObjectGuid _riderGuid;
    bool _riderBoarded = false;
    uint8 _route = ROUTE_EXODUS_NONE;
    bool _warned = false;
    bool _ambushed = false;
    bool _arrived = false;
    bool _dismissed = false;
};

struct npc_gilneas_exodus_stagecoach_carriage : public npc_gilneas_stagecoach<6>
{
    npc_gilneas_exodus_stagecoach_carriage(Creature* creature) : npc_gilneas_stagecoach<6>(creature, StagecoachCarriageSeats) { }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
        {
            npc_gilneas_stagecoach<6>::PassengerBoarded(passenger, seatId, apply);
            return;
        }

        Unit* harness = me->GetVehicleBase();
        if (harness && harness->GetTypeId() == TYPEID_UNIT && harness->ToCreature()->IsAIEnabled)
            harness->ToCreature()->AI()->DoAction(apply ? ACTION_EXODUS_RIDER_BOARDED : ACTION_EXODUS_RIDER_LEFT);
    }
};

/*######
## Queen Mia Greymane 36606
######*/

// Mia talks to the crowd in the manor hall every 45-58 s, about one time in three with a line
// of reassurance. 2.8 s after To Greymane Manor is handed in to her she tells the player the
// carriages are waiting, and her next word to the crowd comes a full interval after that.
enum QueenMiaGreymane
{
    QUEST_TO_GREYMANE_MANOR         = 14465,

    SAY_MIA_CARRIAGES_READY         = 0,
    SAY_MIA_REASSURANCE             = 1
};

Milliseconds const MiaTalkIntervalMin       = Milliseconds(45000);
Milliseconds const MiaTalkIntervalMax       = Milliseconds(58000);
Milliseconds const MiaTurnInLineDelay       = Milliseconds(2800);
uint32 const MiaReassuranceChance           = 36;

struct npc_gilneas_queen_mia_greymane : public NullCreatureAI
{
    npc_gilneas_queen_mia_greymane(Creature* creature) : NullCreatureAI(creature)
    {
        ScheduleTalk(Milliseconds(urand(0, MiaTalkIntervalMax.count())));
    }

    void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() != QUEST_TO_GREYMANE_MANOR)
            return;

        _scheduler.CancelAll();
        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.Schedule(MiaTurnInLineDelay, [this, playerGuid](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
            Talk(SAY_MIA_CARRIAGES_READY, ObjectAccessor::GetPlayer(*me, playerGuid));
            ScheduleTalk(Milliseconds(urand(MiaTalkIntervalMin.count(), MiaTalkIntervalMax.count())));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void ScheduleTalk(Milliseconds delay)
    {
        _scheduler.Schedule(delay, [this](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
            if (roll_chance_i(MiaReassuranceChance))
                Talk(SAY_MIA_REASSURANCE);
            ScheduleTalk(Milliseconds(urand(MiaTalkIntervalMin.count(), MiaTalkIntervalMax.count())));
        });
    }

    TaskScheduler _scheduler;
};

void AddSC_gilneas_c2()
{
    RegisterCreatureAI(npc_duskhaven_villager_runner);
    RegisterCreatureAI(npc_duskhaven_krennan_aranas);
    new map_gilneas_duskhaven_quakes();
    RegisterCreatureAI(npc_horrid_abomination);
    RegisterSpellScript(spell_gilneas_toss_keg);
    RegisterCreatureAI(npc_duskhaven_prince_liam);
    RegisterCreatureAI(npc_forsaken_invader_runner);
    RegisterCreatureAI(npc_forsaken_footsoldier);
    RegisterCreatureAI(npc_gilneas_frightened_child);
    RegisterSpellScript(spell_gilneas_save_the_children);
    RegisterCreatureAI(npc_forsaken_catapult);
    RegisterSpellScript(spell_gilneas_ride_forsaken_catapult);
    RegisterSpellScript(spell_gilneas_fiery_boulder);
    RegisterSpellScript(spell_gilneas_catapult_launch);
    RegisterCreatureAI(npc_forsaken_captain);
    RegisterCreatureAI(npc_dark_ranger_thyala);
    RegisterCreatureAI(npc_attack_mastiff);
    RegisterGameObjectAI(go_gilneas_orc_gunship);
    RegisterCreatureAI(npc_gilneas_drowning_watchman);
    new at_gilneas_duskmist_shore_rescue();
    RegisterSpellScript(spell_gilneas_save_drowning_militia);
    RegisterSpellScript(spell_gilneas_drowning_militia_dummy);
    RegisterSpellScript(spell_gilneas_drowning_vehicle_exit);
    RegisterCreatureAI(npc_gilneas_mountain_horse);
    RegisterCreatureAI(npc_gilneas_roped_mountain_horse);
    RegisterCreatureAI(npc_gilneas_mountain_horse_trigger);
    RegisterSpellScript(spell_gilneas_round_up_horse);
    RegisterSpellScript(spell_gilneas_rope_in_horse);
    RegisterSpellScript(spell_gilneas_mountain_horse_dummy);
    RegisterCreatureAI(npc_gilneas_chance);
    RegisterCreatureAI(npc_gilneas_lucius_the_cruel);
    RegisterCreatureAI(npc_gilneas_grandma_wahl);
    RegisterCreatureAI(npc_gilneas_forsaken_castaway);
    RegisterCreatureAI(npc_gilneas_hayward_brother);
    RegisterCreatureAI(npc_greymane_manor_villager);
    RegisterCreatureAI(npc_gilneas_swift_mountain_horse);
    RegisterCreatureAI(npc_gilneas_parked_stagecoach_harness);
    RegisterCreatureAI(npc_gilneas_parked_stagecoach_carriage);
    RegisterSpellScript(spell_gilneas_exodus_summon_carriage);
    RegisterSpellScript(spell_gilneas_exodus_throw_boulder);
    RegisterSpellScript(spell_gilneas_exodus_update_zone_auras);
    RegisterSpellScript(spell_gilneas_exodus_eject_passenger);
    RegisterCreatureAI(npc_gilneas_exodus_stagecoach_harness);
    RegisterCreatureAI(npc_gilneas_exodus_stagecoach_carriage);
    RegisterCreatureAI(npc_gilneas_queen_mia_greymane);
}
