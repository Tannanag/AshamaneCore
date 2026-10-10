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
#include "Log.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"

/*######
## Quest 24904 - The Battle for Gilneas City: Prince Liam's speech at the Livery Outpost gate, phase 187
######*/

// From handing in Push Them Out until the battle is accepted a mounted Prince Liam stands at the
// outpost gate (spawn 802761, phase 197, which phase_area grants only from 24676 rewarded until
// 24904 is taken). Accepting the quest takes 197 away, so he is gone for that player, and in the
// same tick a Liam of the player's own is summoned on the same spot. He gives the speech, raises
// Soldier of the Battle for Gilneas City 3.6 s in, and on "FOR GILNEAS!!!" charges north up the
// street into the city at 8.7 yd/s; he is gone where the street opens out, 107 yd on.
// The template carries this script so the summon gets it; the standing Liam does nothing with it.
enum TheBattleForGilneasCity
{
    QUEST_THE_BATTLE_FOR_GILNEAS_CITY   = 24904,
    NPC_PRINCE_LIAM_BATTLE              = 38218,

    SPELL_SOLDIER_OF_THE_BATTLE         = 72069,

    MUSIC_BATTLE_ACCEPT                 = 23509,
    MUSIC_BATTLE_CHARGE                 = 23510,

    // Groups 0-5 are the speech, one line each; group 4 carries the point.
    SAY_LIAM_SPEECH_FIRST               = 0,
    SAY_LIAM_FOR_GILNEAS                = 6,

    POINT_LIAM_CHARGE_END               = 1
};

Position const LiamGatePos              = { -1408.66f, 1260.02f, 36.59f, 1.798f };
std::array<Position, 4> const LiamChargePath = { {
    { -1416.94f, 1288.90f, 36.42f },
    { -1422.60f, 1314.04f, 36.42f },
    { -1430.21f, 1341.67f, 35.32f },
    { -1435.96f, 1363.55f, 35.56f }
} };
float const LiamChargeSpeed             = 8.7f;

// From the summon: the speech lines 0-5, then "FOR GILNEAS!!!" and the charge on the same instant.
std::array<Milliseconds, 6> const LiamSpeechMs = { {
    Milliseconds(1200), Milliseconds(9600), Milliseconds(20600),
    Milliseconds(31500), Milliseconds(42400), Milliseconds(53300)
} };
Milliseconds const LiamSoldierAuraMs(3600);
Milliseconds const LiamChargeMs(57000);
Milliseconds const LiamQuestCheckMs(1000);
// Only a fallback: he is gone about 70 s in, at the end of the charge.
uint32 const LiamWatchdogMs             = 90000;

struct npc_gilneas_battle_liam : public ScriptedAI
{
    npc_gilneas_battle_liam(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _playerGuid = summoner->GetGUID();

        // The charge runs through Merchant Square, where the battle's Forsaken stand.
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);

        for (uint8 i = 0; i < LiamSpeechMs.size(); ++i)
            _scheduler.Schedule(LiamSpeechMs[i], [this, i](TaskContext /*context*/)
            {
                Talk(SAY_LIAM_SPEECH_FIRST + i);
            });

        _scheduler.Schedule(LiamSoldierAuraMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_SOLDIER_OF_THE_BATTLE, true);
        });

        _scheduler.Schedule(LiamChargeMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_LIAM_FOR_GILNEAS);
            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                me->PlayDirectMusic(MUSIC_BATTLE_CHARGE, player);

            // MoveSmoothPath overwrites the first point with the mover's own position.
            std::vector<Position> path;
            path.push_back(me->GetPosition());
            path.insert(path.end(), LiamChargePath.begin(), LiamChargePath.end());

            me->SetSpeed(MOVE_RUN, LiamChargeSpeed);
            me->SetWalk(false);
            me->GetMotionMaster()->MoveSmoothPath(POINT_LIAM_CHARGE_END, path.data(), path.size(), false);
        });

        // Abandoning the quest gives the player the standing Liam back; this one goes.
        _scheduler.Schedule(LiamQuestCheckMs, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (player && player->GetQuestStatus(QUEST_THE_BATTLE_FOR_GILNEAS_CITY) == QUEST_STATUS_NONE)
            {
                me->DespawnOrUnsummon();
                return;
            }
            context.Repeat();
        });
    }

    // Arrival informs from inside MotionMaster: act on it a tick later.
    // TODO: he should fade out over the last second of the charge rather than vanish on arrival.
    // Needs MoveSplineInit::SetFadeObject(Milliseconds), which this core lacks (TrinityCore master
    // 9a4ca01f6e); add it when the movement code is brought up to date, then launch the charge
    // with SetFadeObject(1s) and keep this despawn.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_LIAM_CHARGE_END || !me->IsSummon())
            return;

        _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

class player_gilneas_battle_liam : public PlayerScript
{
public:
    player_gilneas_battle_liam() : PlayerScript("player_gilneas_battle_liam") { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_BATTLE_FOR_GILNEAS_CITY)
            return;

        player->PlayDirectMusic(MUSIC_BATTLE_ACCEPT, player);
        if (!player->SummonCreature(NPC_PRINCE_LIAM_BATTLE, LiamGatePos, TEMPSUMMON_TIMED_DESPAWN, LiamWatchdogMs))
            TC_LOG_ERROR("scripts", "player_gilneas_battle_liam: could not summon Prince Liam Greymane %u",
                uint32(NPC_PRINCE_LIAM_BATTLE));
    }
};

void AddSC_gilneas_c4()
{
    RegisterCreatureAI(npc_gilneas_battle_liam);
    new player_gilneas_battle_liam();
}
