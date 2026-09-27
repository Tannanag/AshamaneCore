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
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "PhaseShift.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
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
                if (villager->IsAlive() && player->IsInPhase(villager) && !dynamic_cast<npc_duskhaven_villager_runner*>(villager->AI()))
                    villagers.insert(villager);
        }

        for (Creature* villager : villagers)
            if (roll_chance_i(50))
                VillagerFlinch(villager);
    }

private:
    uint32 _quakeTimer;
};

void AddSC_gilneas_c2()
{
    RegisterCreatureAI(npc_duskhaven_villager_runner);
    RegisterCreatureAI(npc_duskhaven_krennan_aranas);
    new map_gilneas_duskhaven_quakes();
}
