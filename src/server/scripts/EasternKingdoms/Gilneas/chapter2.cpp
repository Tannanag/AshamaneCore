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
#include "Player.h"
#include "PhaseShift.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include <array>
#include <unordered_set>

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
                if (villager->IsAlive() && player->IsInPhase(villager))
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
    new map_gilneas_duskhaven_quakes();
}
