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
#include "DB2Stores.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"

/*######
## Quest 24904 - The Battle for Gilneas City: Prince Liam's speech at the Livery Outpost gate, phase 187
######*/

// From handing in Push Them Out until the battle is accepted a mounted Prince Liam stands at the
// outpost gate (spawn 802761, phase 197, which phase_area grants only from 24676 rewarded until
// 24904 is taken). Accepting the quest takes 197 away, so he is gone for that player, and in the
// same tick a Liam of the player's own is summoned on the same spot. He gives the speech, raises
// Soldier of the Battle for Gilneas City 3.6 s in, and on "FOR GILNEAS!!!" charges north up the
// street into the city at 8.7 yd/s; he is gone where the street opens out, 107 yd on.
// The 19 Gilnean Militia standing with him (spawns in phase 197 too) are replaced the same way by
// militia of his own, who charge behind him at 7.2 yd/s, one of them cheering, and go where he goes.
// The template carries this script so the summon gets it; the standing Liam does nothing with it.
enum TheBattleForGilneasCity
{
    QUEST_THE_BATTLE_FOR_GILNEAS_CITY   = 24904,
    NPC_PRINCE_LIAM_BATTLE              = 38218,
    NPC_GILNEAN_MILITIA_BATTLE          = 38221,

    SPELL_SOLDIER_OF_THE_BATTLE         = 72069,

    MUSIC_BATTLE_ACCEPT                 = 23509,
    MUSIC_BATTLE_CHARGE                 = 23510,
    SOUND_MILITIA_CHEER                 = 22584,

    // Groups 0-5 are the speech, one line each; group 4 carries the point.
    SAY_LIAM_SPEECH_FIRST               = 0,
    SAY_LIAM_FOR_GILNEAS                = 6,

    POINT_LIAM_CHARGE_END               = 1,
    POINT_MILITIA_CHARGE_END            = 2
};

Position const LiamGatePos              = { -1408.66f, 1260.02f, 36.59f, 1.798f };
std::array<Position, 4> const LiamChargePath = { {
    { -1416.94f, 1288.90f, 36.42f },
    { -1422.60f, 1314.04f, 36.42f },
    { -1430.21f, 1341.67f, 35.32f },
    { -1435.96f, 1363.55f, 35.56f }
} };
float const LiamChargeSpeed             = 8.7f;

// The militia's spots at the gate, the same as their phase 197 spawns; the sixth one cheers.
std::array<Position, 19> const LiamMilitiaPos = { {
    { -1410.04f, 1254.17f, 36.51f, 1.833f },
    { -1402.53f, 1238.53f, 35.64f, 1.833f },
    { -1413.24f, 1251.31f, 36.51f, 1.833f },
    { -1402.50f, 1254.84f, 36.51f, 1.833f },
    { -1407.16f, 1253.53f, 36.51f, 1.798f },
    { -1405.36f, 1246.28f, 36.51f, 1.798f },
    { -1409.05f, 1246.82f, 36.51f, 1.833f },
    { -1404.03f, 1248.17f, 36.51f, 1.868f },
    { -1408.26f, 1247.68f, 36.51f, 1.833f },
    { -1404.93f, 1252.91f, 36.51f, 1.902f },
    { -1400.60f, 1246.62f, 36.51f, 1.833f },
    { -1406.44f, 1243.52f, 36.51f, 1.833f },
    { -1409.90f, 1243.75f, 36.51f, 1.833f },
    { -1402.42f, 1250.51f, 36.51f, 1.833f },
    { -1406.45f, 1249.19f, 36.51f, 1.780f },
    { -1409.25f, 1240.34f, 35.95f, 1.833f },
    { -1398.25f, 1243.69f, 36.12f, 1.833f },
    { -1402.94f, 1242.49f, 36.11f, 1.850f },
    { -1406.07f, 1241.32f, 36.00f, 1.833f }
} };
uint8 const LiamMilitiaCheerIndex       = 5;
float const LiamMilitiaChargeSpeed      = 7.2f;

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

        for (Position const& pos : LiamMilitiaPos)
        {
            Creature* militia = me->SummonCreature(NPC_GILNEAN_MILITIA_BATTLE, pos, TEMPSUMMON_TIMED_DESPAWN, LiamWatchdogMs);
            if (militia)
            {
                militia->SetReactState(REACT_PASSIVE);
                militia->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            }
            _militiaGuids.push_back(militia ? militia->GetGUID() : ObjectGuid::Empty);
        }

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

            for (uint8 i = 0; i < _militiaGuids.size(); ++i)
            {
                Creature* militia = ObjectAccessor::GetCreature(*me, _militiaGuids[i]);
                if (!militia)
                    continue;

                if (i == LiamMilitiaCheerIndex)
                    militia->PlayObjectSound(SOUND_MILITIA_CHEER, militia->GetGUID());

                std::vector<Position> militiaPath;
                militiaPath.push_back(militia->GetPosition());
                militiaPath.insert(militiaPath.end(), LiamChargePath.begin(), LiamChargePath.end());

                militia->SetSpeed(MOVE_RUN, LiamMilitiaChargeSpeed);
                militia->SetWalk(false);
                militia->GetMotionMaster()->MoveSmoothPath(POINT_MILITIA_CHARGE_END, militiaPath.data(), militiaPath.size(), false);
            }
        });

        // Abandoning the quest gives the player the standing Liam and militia back; these go.
        _scheduler.Schedule(LiamQuestCheckMs, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (player && player->GetQuestStatus(QUEST_THE_BATTLE_FOR_GILNEAS_CITY) == QUEST_STATUS_NONE)
            {
                for (ObjectGuid const& guid : _militiaGuids)
                    if (Creature* militia = ObjectAccessor::GetCreature(*me, guid))
                        militia->DespawnOrUnsummon();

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
    std::vector<ObjectGuid> _militiaGuids;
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

/*######
## Quest 24904 - The Battle for Gilneas City: the soldiers fighting in the streets, phase 187
######*/

// The militia and the Worgen Warriors stand on posts a few yards from the Forsaken infantry, crossbowmen
// and Dark Rangers. Creatures only notice each other when one of them moves, and none of the posts do,
// so out of combat every soldier looks for the nearest enemy soldier in reach every 1.5 s and attacks
// it, preferring one that is not fighting yet. Nobody calls for help: the fights stay one against one
// and the soldiers further along the street keep to their own.
// Every soldier carries No NPC Damage Below 45-90% (151597): no creature but one a player controls can
// take it below a floor rolled when the aura goes on, so the Forsaken hold until a player, a cannon or
// the player's own militia finish them. The Gilnean side gives way more often: about a third of the
// militia and one Worgen Warrior in eight fight this life without it, fall, and are back on the post
// a few seconds later. The aura goes again with every evade and is rolled afresh for the next fight.
enum BattleSoldiers
{
    NPC_FORSAKEN_INFANTRY_BATTLE        = 38192,
    NPC_FORSAKEN_CROSSBOWMAN_BATTLE     = 38210,
    NPC_WORGEN_WARRIOR_BATTLE           = 38348,
    NPC_DARK_RANGER_ELITE_BATTLE        = 38464,

    SPELL_NO_NPC_DAMAGE_BELOW           = 151597
};

std::array<uint32, 2> const BattleGilneanSoldiers = { { NPC_GILNEAN_MILITIA_BATTLE, NPC_WORGEN_WARRIOR_BATTLE } };
std::array<uint32, 3> const BattleForsakenSoldiers = { {
    NPC_FORSAKEN_INFANTRY_BATTLE, NPC_FORSAKEN_CROSSBOWMAN_BATTLE, NPC_DARK_RANGER_ELITE_BATTLE
} };

uint32 const BattleEnemyScanMs          = 1500;
float const BattleNpcDamageFloorMinPct  = 45.0f;
float const BattleNpcDamageFloorMaxPct  = 90.0f;

// 151597 - No NPC Damage Below 45-90%
// The aura's absorb has no amount of its own: damage from a creature no player controls is absorbed
// once the holder is at the floor, and a hit that would cross it stops on it.
class spell_gilneas_no_npc_damage_below : public AuraScript
{
    PrepareAuraScript(spell_gilneas_no_npc_damage_below);

    // Never used up.
    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        absorbAmount = 0;

        Unit* attacker = dmgInfo.GetAttacker();
        if (!attacker || attacker->GetTypeId() != TYPEID_UNIT || attacker->IsCharmedOwnedByPlayerOrPlayer())
            return;

        Unit* target = GetTarget();
        uint64 floorHealth = uint64(target->GetMaxHealth() * _floorPct / 100.0f);
        uint64 health = target->GetHealth();
        uint32 damage = dmgInfo.GetDamage();

        if (health <= floorHealth)
            absorbAmount = damage;
        else if (health - floorHealth < damage)
            absorbAmount = damage - uint32(health - floorHealth);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_gilneas_no_npc_damage_below::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_gilneas_no_npc_damage_below::Absorb, EFFECT_0);
    }

    float _floorPct = frand(BattleNpcDamageFloorMinPct, BattleNpcDamageFloorMaxPct);
};

// The part every soldier shares: the floor, the scan for an enemy and the fight without calling for help.
// A summon (the player's militia, the militia at Liam's speech) does not scan: its fights are its owner's.
struct gilneas_battle_soldierAI : public ScriptedAI
{
    template <std::size_t N>
    gilneas_battle_soldierAI(Creature* creature, uint32 floorChancePct, std::array<uint32, N> const& enemies, float scanRange)
        : ScriptedAI(creature), _floorChancePct(floorChancePct), _enemies(enemies.begin(), enemies.end()), _scanRange(scanRange) { }

    void Reset() override
    {
        _events.Reset();
        _carriesFloor = roll_chance_i(_floorChancePct);
        _scanTimer = BattleEnemyScanMs;
    }

    void AttackStart(Unit* who) override
    {
        me->SetNoCallAssistance(true);
        ScriptedAI::AttackStart(who);
    }

    void EnterCombat(Unit* /*victim*/) override
    {
        ApplyFloor();
    }

protected:
    // Out of combat: keep the floor on and look for an enemy. Returns true while there is a fight.
    bool UpdateSoldier(uint32 diff)
    {
        if (!me->IsInCombat() && !me->IsInEvadeMode())
        {
            if (_scanTimer > diff)
            {
                _scanTimer -= diff;
                return false;
            }
            _scanTimer = BattleEnemyScanMs;

            ApplyFloor();
            if (!me->IsSummon() && !me->HasReactState(REACT_PASSIVE))
                if (Unit* enemy = FindEnemy())
                    AttackStart(enemy);
        }

        return UpdateVictim();
    }

    EventMap _events;

private:
    void ApplyFloor()
    {
        if (_carriesFloor && me->IsAlive() && !me->HasAura(SPELL_NO_NPC_DAMAGE_BELOW))
            DoCastSelf(SPELL_NO_NPC_DAMAGE_BELOW, true);
    }

    Unit* FindEnemy() const
    {
        std::list<Creature*> soldiers;
        for (uint32 entry : _enemies)
            me->GetCreatureListWithEntryInGridAppend(soldiers, entry, _scanRange);

        Creature* best = nullptr;
        bool bestBusy = true;
        float bestDist = 0.0f;
        for (Creature* soldier : soldiers)
        {
            if (!soldier->IsAlive() || soldier->IsControlledByPlayer() || soldier->IsInEvadeMode()
                || !me->IsValidAttackTarget(soldier) || !me->IsWithinLOSInMap(soldier))
                continue;

            bool busy = soldier->IsInCombat();
            float dist = me->GetExactDist2d(soldier);
            if (!best || (bestBusy && !busy) || (busy == bestBusy && dist < bestDist))
            {
                best = soldier;
                bestBusy = busy;
                bestDist = dist;
            }
        }

        return best;
    }

    uint32 _floorChancePct;
    std::vector<uint32> _enemies;
    float _scanRange;
    bool _carriesFloor = false;
    uint32 _scanTimer = 0;
};

/*######
## Quest 24904 - The Battle for Gilneas City: the Gilnean Militia that march with the player, phase 187
######*/

// Past the outpost gate, while the battle is in the player's log and not yet won, four Gilnean
// Militia go with the player as guardians. They take the player's faction, keep about 3 yd off the
// player's left, right and back quarters, and fight whatever the player fights or is attacked by.
// Stepping back through the gate, dying, abandoning the quest or finishing it sends them away.
// One left 60 yd behind for 5 s goes, and the gap is filled at the player's side; a fallen one is
// replaced once its corpse is gone. The militia posted in the city share the template; one of them is
// back on its post about 5 s after falling. The militia at Liam's speech use it as well.
// Both kinds fight alike: melee with Sunder Armor, and Shoot from range. Shoot needs 5 yd, so against
// an enemy that cannot follow (rooted by their Improved Wing Clip, or a crossbowman, who never leaves
// his post) a militiaman steps back to 9 yd, shoots once and closes again: 1.2 s after the wing clip,
// and against a crossbowman about every 6 s.
enum BattleMilitia
{
    ZONE_GILNEAS                        = 4714,
    SUMMON_PROPERTIES_GUARDIAN          = 61,

    SPELL_MILITIA_SHOOT                 = 6660,
    SPELL_MILITIA_SUNDER_ARMOR          = 15572,
    SPELL_MILITIA_WING_CLIP             = 47168,

    EVENT_MILITIA_SHOOT                 = 1,
    EVENT_MILITIA_SUNDER_ARMOR,
    EVENT_MILITIA_WING_CLIP,
    EVENT_MILITIA_STEP_OUT,
    EVENT_MILITIA_STEP_IN,

    POINT_MILITIA_STEP_OUT              = 3
};

// Left, right, back left, back right of the player.
std::array<float, 4> const MilitiaFollowAngles = { { 1.571f, 4.712f, 2.670f, 3.610f } };
float const MilitiaFollowDist           = 3.0f;
float const MilitiaLostDist             = 60.0f;
Milliseconds const MilitiaLostMs(5000);
Milliseconds const MilitiaOwnerCheckMs(1000);
// With spawntimesecs 1 on their spawns.
uint32 const MilitiaPostCorpseDelay     = 4;
uint32 const MilitiaFloorChancePct      = 70;
float const MilitiaScanRange            = 10.0f;
float const MilitiaShootMinRange        = 5.0f;
float const MilitiaShootMaxRange        = 30.0f;
float const MilitiaStepOutDist          = 9.0f;
Milliseconds const MilitiaStepAfterClipMs(1200);
Milliseconds const MilitiaStepInMs(1200);
Milliseconds const MilitiaStepAgainMs(3700);

// The way out of the gate runs along o 1.89 from this point; 3 yd back inside sends them away.
Position const BattleGatePos            = { -1400.0f, 1236.5f, 35.56f };
float const BattleGateOutwardAngle      = 1.89f;
float const BattleGateDismissDist       = 3.0f;

float GetDistancePastBattleGate(WorldObject const* object)
{
    return (object->GetPositionX() - BattleGatePos.GetPositionX()) * std::cos(BattleGateOutwardAngle)
        + (object->GetPositionY() - BattleGatePos.GetPositionY()) * std::sin(BattleGateOutwardAngle);
}

struct npc_gilneas_battle_militia : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_militia(Creature* creature)
        : gilneas_battle_soldierAI(creature, MilitiaFloorChancePct, BattleForsakenSoldiers, MilitiaScanRange) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (summoner->GetTypeId() != TYPEID_PLAYER || !me->HasUnitTypeMask(UNIT_MASK_GUARDIAN))
            return;

        _ownerGuid = summoner->GetGUID();

        _scheduler.Schedule(MilitiaOwnerCheckMs, [this](TaskContext context)
        {
            Player* owner = ObjectAccessor::GetPlayer(*me, _ownerGuid);
            if (!owner)
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (!me->IsWithinDistInMap(owner, MilitiaLostDist))
            {
                _lostTime += MilitiaOwnerCheckMs;
                if (_lostTime >= MilitiaLostMs)
                {
                    me->DespawnOrUnsummon();
                    return;
                }
            }
            else
                _lostTime = Milliseconds(0);

            if (me->IsAlive() && !me->IsInCombat())
                if (Unit* target = SelectOwnerTarget(owner))
                    AttackStart(target);

            context.Repeat();
        });
    }

    void Reset() override
    {
        gilneas_battle_soldierAI::Reset();
        _steppedOut = false;

        if (!me->IsSummon())
            me->SetCorpseDelay(MilitiaPostCorpseDelay);
    }

    // The end of Liam's charge, or of a step back to shoot: act on it a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_MILITIA_CHARGE_END)
        {
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                me->DespawnOrUnsummon();
            });
        }
        else if (type == POINT_MOTION_TYPE && id == POINT_MILITIA_STEP_OUT)
        {
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                Unit* victim = me->GetVictim();
                if (!_steppedOut || !victim)
                    return;

                me->SetFacingToObject(victim);
                if (me->IsWithinLOSInMap(victim))
                    DoCastVictim(SPELL_MILITIA_SHOOT);
                _events.RescheduleEvent(EVENT_MILITIA_STEP_IN, MilitiaStepInMs);
            });
        }
    }

    void EnterCombat(Unit* victim) override
    {
        gilneas_battle_soldierAI::EnterCombat(victim);

        _events.ScheduleEvent(EVENT_MILITIA_SHOOT, Milliseconds(500));
        _events.ScheduleEvent(EVENT_MILITIA_SUNDER_ARMOR, Seconds(2), Seconds(5));
        _events.ScheduleEvent(EVENT_MILITIA_WING_CLIP, Seconds(3), Seconds(10));
        _events.ScheduleEvent(EVENT_MILITIA_STEP_OUT, MilitiaStepAgainMs);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _steppedOut = false;

        Player* owner = ObjectAccessor::GetPlayer(*me, _ownerGuid);
        if (!owner)
        {
            gilneas_battle_soldierAI::EnterEvadeMode(why);
            return;
        }

        // As the base evade does for an owned creature, but back on the 3 yd post rather than 1 yd.
        if (!_EnterEvadeMode(why))
            return;

        me->GetMotionMaster()->Clear(false);
        me->GetMotionMaster()->MoveFollow(owner, MilitiaFollowDist, me->GetFollowAngle());
        Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateSoldier(diff))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            Unit* victim = me->GetVictim();
            if (!victim)
                return;

            bool inMelee = me->IsWithinMeleeRange(victim);

            switch (eventId)
            {
                case EVENT_MILITIA_SHOOT:
                {
                    float dist = me->GetExactDist(victim);
                    if (!_steppedOut && !inMelee && dist >= MilitiaShootMinRange && dist <= MilitiaShootMaxRange
                        && me->IsWithinLOSInMap(victim))
                    {
                        DoCastVictim(SPELL_MILITIA_SHOOT);
                        _events.Repeat(Seconds(3), Seconds(6));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                }
                case EVENT_MILITIA_SUNDER_ARMOR:
                    if (inMelee)
                    {
                        DoCastVictim(SPELL_MILITIA_SUNDER_ARMOR);
                        _events.Repeat(Seconds(4), Seconds(12));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_MILITIA_WING_CLIP:
                    if (inMelee && !_steppedOut)
                    {
                        DoCastVictim(SPELL_MILITIA_WING_CLIP);
                        _events.Repeat(Seconds(35), Seconds(55));
                        _events.RescheduleEvent(EVENT_MILITIA_STEP_OUT, MilitiaStepAfterClipMs);
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_MILITIA_STEP_OUT:
                    if (inMelee && !_steppedOut && CannotFollow(victim))
                        StepOut(victim);
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_MILITIA_STEP_IN:
                    _steppedOut = false;
                    me->GetMotionMaster()->MoveChase(victim);
                    _events.RescheduleEvent(EVENT_MILITIA_STEP_OUT, MilitiaStepAgainMs);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    static bool CannotFollow(Unit const* victim)
    {
        return victim->GetEntry() == NPC_FORSAKEN_CROSSBOWMAN_BATTLE || victim->HasAuraType(SPELL_AURA_MOD_ROOT);
    }

    // Straight back from the enemy, to 9 yd from it.
    void StepOut(Unit* victim)
    {
        float dist = MilitiaStepOutDist - me->GetExactDist2d(victim);
        if (dist < 1.0f)
        {
            _events.Repeat(Seconds(1));
            return;
        }

        Position pos = me->GetPosition();
        victim->MovePositionToFirstCollision(pos, dist, victim->GetRelativeAngle(me));

        _steppedOut = true;
        me->GetMotionMaster()->MovePoint(POINT_MILITIA_STEP_OUT, pos);
        // Fallback, should the step never arrive.
        _events.RescheduleEvent(EVENT_MILITIA_STEP_IN, Seconds(4));
    }

    // The player's own target first, then whatever is attacking the player.
    Unit* SelectOwnerTarget(Player* owner) const
    {
        if (Unit* victim = owner->GetVictim())
            if (me->IsValidAttackTarget(victim))
                return victim;

        for (Unit* attacker : owner->getAttackers())
            if (me->IsValidAttackTarget(attacker))
                return attacker;

        return nullptr;
    }

    TaskScheduler _scheduler;
    ObjectGuid _ownerGuid;
    Milliseconds _lostTime = Milliseconds(0);
    bool _steppedOut = false;
};

// Keeps no state of its own: the player's guardians are the militia, and each one's follow angle is
// its post, so an empty post is one no militia holds.
class player_gilneas_battle_militia : public PlayerScript
{
public:
    player_gilneas_battle_militia() : PlayerScript("player_gilneas_battle_militia") { }

    void OnUpdate(Player* player, uint32 /*diff*/) override
    {
        if (player->GetZoneId() != ZONE_GILNEAS)
            return;

        std::vector<TempSummon*> militia;
        for (Unit* controlled : player->m_Controlled)
            if (controlled->GetEntry() == NPC_GILNEAN_MILITIA_BATTLE && controlled->IsSummon()
                && controlled->HasUnitTypeMask(UNIT_MASK_GUARDIAN))
                militia.push_back(controlled->ToTempSummon());

        float pastGate = GetDistancePastBattleGate(player);
        if (player->GetQuestStatus(QUEST_THE_BATTLE_FOR_GILNEAS_CITY) != QUEST_STATUS_INCOMPLETE
            || pastGate < -BattleGateDismissDist)
        {
            for (TempSummon* summon : militia)
                summon->UnSummon();
            return;
        }

        if (militia.size() >= MilitiaFollowAngles.size() || pastGate < 0.0f || !player->IsAlive()
            || player->GetVehicle() || player->IsInFlight())
            return;

        SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(SUMMON_PROPERTIES_GUARDIAN);
        if (!properties)
            return;

        for (float angle : MilitiaFollowAngles)
        {
            bool held = std::any_of(militia.begin(), militia.end(), [angle](TempSummon const* summon)
            {
                return std::fabs(summon->GetFollowAngle() - angle) < 0.01f;
            });
            if (held)
                continue;

            Position pos = player->GetPosition();
            player->MovePositionToFirstCollision(pos, MilitiaFollowDist, angle);

            TempSummon* summon = player->GetMap()->SummonCreature(NPC_GILNEAN_MILITIA_BATTLE, pos, properties, 0, player);
            if (!summon || !summon->HasUnitTypeMask(UNIT_MASK_MINION))
            {
                TC_LOG_ERROR("scripts", "player_gilneas_battle_militia: could not summon Gilnean Militia %u as a guardian",
                    uint32(NPC_GILNEAN_MILITIA_BATTLE));
                if (summon)
                    summon->UnSummon();
                return;
            }

            static_cast<Minion*>(summon)->SetFollowAngle(angle);
            summon->GetMotionMaster()->MoveFollow(player, MilitiaFollowDist, angle);
        }
    }
};

/*######
## Quest 24904 - The Battle for Gilneas City: Lorna Crowley at Emberstone, phase 187
######*/

// Lorna stands on the Emberstone steps holding her rifle, beside the freed villagers and the three
// Emberstone Cannons they brought. Each time a player comes within 20 yd of her and in her line of
// sight she tells them about the cannons; she says it again only once that player has been out of
// range. Players arriving together hear it once. In a fight she shoots her target every 3.5-3.7 s
// from up to 40 yd and never melees; the evade home puts the rifle pose back (creature_addon).
enum EmberstoneLorna
{
    SPELL_LORNA_SHOOT                   = 50092,
    SAY_LORNA_EMBERSTONE                = 0,
    EVENT_LORNA_SHOOT                   = 1
};

float const LornaBarkDist               = 20.0f;
float const LornaShootRange             = 40.0f;
float const LornaChaseDist              = 5.0f;
uint32 const LornaBarkScanMs            = 500;
uint32 const LornaBarkGapMs             = 10000;

struct npc_gilneas_battle_lorna : public ScriptedAI
{
    npc_gilneas_battle_lorna(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    // Unit::Attack with meleeAttack false: a melee claim would take the rifle out of her hands.
    void AttackStart(Unit* who) override
    {
        if (!who)
            return;

        if (me->Attack(who, false))
            me->GetMotionMaster()->MoveChase(who, LornaChaseDist);
    }

    void EnterCombat(Unit* /*victim*/) override
    {
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        _events.ScheduleEvent(EVENT_LORNA_SHOOT, Milliseconds(500));
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateBark(diff);

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_LORNA_SHOOT)
        {
            Unit* victim = me->GetVictim();
            if (me->IsWithinDistInMap(victim, LornaShootRange) && me->IsWithinLOSInMap(victim))
            {
                DoCastVictim(SPELL_LORNA_SHOOT);
                _events.Repeat(Milliseconds(3500), Milliseconds(3700));
            }
            else
                _events.Repeat(Milliseconds(500));
        }
    }

private:
    void UpdateBark(uint32 diff)
    {
        _barkGapTimer = _barkGapTimer > diff ? _barkGapTimer - diff : 0;

        if (_barkScanTimer > diff)
        {
            _barkScanTimer -= diff;
            return;
        }
        _barkScanTimer = LornaBarkScanMs;

        std::list<Player*> players;
        if (me->IsAlive())
            me->GetPlayerListInGrid(players, LornaBarkDist);

        GuidUnorderedSet inRange;
        Player* newcomer = nullptr;
        for (Player* player : players)
        {
            if (!player->IsAlive() || !me->IsWithinLOSInMap(player))
                continue;

            inRange.insert(player->GetGUID());
            if (!newcomer && !_playersInRange.count(player->GetGUID()))
                newcomer = player;
        }
        _playersInRange = std::move(inRange);

        if (newcomer && !_barkGapTimer)
        {
            Talk(SAY_LORNA_EMBERSTONE, newcomer);
            _barkGapTimer = LornaBarkGapMs;
        }
    }

    EventMap _events;
    GuidUnorderedSet _playersInRange;
    uint32 _barkScanTimer = 0;
    uint32 _barkGapTimer = 0;
};

/*######
## Quest 24904 - The Battle for Gilneas City: the Forsaken and the Worgen Warriors in the streets, phase 187
######*/

// The other soldiers of the battle, on gilneas_battle_soldierAI like the militia.
// Forsaken Infantry: melee, with Heroic Strike every 10-16 s.
// Forsaken Crossbowman: never leaves his post. He melees a militiaman who comes up to him and shoots
// one further off every 3.6-3.8 s; out of combat he picks his own targets out to 20 yd.
// Dark Ranger Elite: mounted; melee, a shot every 2.5-3.5 s at range, and every 7-16 s a Knockback
// of whoever stands within 8 yd in front of him (a 10 yd cone).
// Worgen Warrior: melee only.
enum BattleForsaken
{
    SPELL_INFANTRY_HEROIC_STRIKE        = 57846,
    SPELL_FORSAKEN_SHOOT                = 6660,
    SPELL_RANGER_KNOCKBACK              = 68683,

    EVENT_INFANTRY_HEROIC_STRIKE        = 1,
    EVENT_CROSSBOWMAN_SHOOT             = 1,
    EVENT_RANGER_SHOOT                  = 1,
    EVENT_RANGER_KNOCKBACK              = 2
};

uint32 const ForsakenFloorChancePct     = 100;
uint32 const WorgenFloorChancePct       = 87;
float const InfantryScanRange           = 10.0f;
float const CrossbowmanScanRange        = 20.0f;
float const RangerScanRange             = 20.0f;
float const WorgenScanRange             = 10.0f;
float const ForsakenShootMinRange       = 5.0f;
float const ForsakenShootMaxRange       = 30.0f;
float const RangerKnockbackReach        = 8.0f;

bool CanShootAt(Creature const* me, Unit const* victim)
{
    float dist = me->GetExactDist(victim);
    return !me->IsWithinMeleeRange(victim) && dist >= ForsakenShootMinRange && dist <= ForsakenShootMaxRange
        && me->IsWithinLOSInMap(victim);
}

struct npc_gilneas_battle_infantry : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_infantry(Creature* creature)
        : gilneas_battle_soldierAI(creature, ForsakenFloorChancePct, BattleGilneanSoldiers, InfantryScanRange) { }

    void EnterCombat(Unit* victim) override
    {
        gilneas_battle_soldierAI::EnterCombat(victim);
        _events.ScheduleEvent(EVENT_INFANTRY_HEROIC_STRIKE, Milliseconds(2500), Milliseconds(4500));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateSoldier(diff))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_INFANTRY_HEROIC_STRIKE)
        {
            if (me->IsWithinMeleeRange(me->GetVictim()))
            {
                DoCastVictim(SPELL_INFANTRY_HEROIC_STRIKE);
                _events.Repeat(Seconds(10), Seconds(16));
            }
            else
                _events.Repeat(Seconds(1));
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_gilneas_battle_crossbowman : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_crossbowman(Creature* creature)
        : gilneas_battle_soldierAI(creature, ForsakenFloorChancePct, BattleGilneanSoldiers, CrossbowmanScanRange)
    {
        SetCombatMovement(false);
    }

    void EnterCombat(Unit* victim) override
    {
        gilneas_battle_soldierAI::EnterCombat(victim);
        _events.ScheduleEvent(EVENT_CROSSBOWMAN_SHOOT, Milliseconds(500));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateSoldier(diff))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_CROSSBOWMAN_SHOOT)
        {
            if (CanShootAt(me, me->GetVictim()))
            {
                DoCastVictim(SPELL_FORSAKEN_SHOOT);
                _events.Repeat(Milliseconds(3600), Milliseconds(3800));
            }
            else
                _events.Repeat(Milliseconds(500));
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_gilneas_battle_dark_ranger : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_dark_ranger(Creature* creature)
        : gilneas_battle_soldierAI(creature, ForsakenFloorChancePct, BattleGilneanSoldiers, RangerScanRange) { }

    void EnterCombat(Unit* victim) override
    {
        gilneas_battle_soldierAI::EnterCombat(victim);
        _events.ScheduleEvent(EVENT_RANGER_SHOOT, Milliseconds(500));
        _events.ScheduleEvent(EVENT_RANGER_KNOCKBACK, Seconds(4), Seconds(8));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateSoldier(diff))
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            Unit* victim = me->GetVictim();
            if (!victim)
                return;

            switch (eventId)
            {
                case EVENT_RANGER_SHOOT:
                    if (CanShootAt(me, victim))
                    {
                        DoCastVictim(SPELL_FORSAKEN_SHOOT);
                        _events.Repeat(Milliseconds(2500), Milliseconds(3500));
                    }
                    else
                        _events.Repeat(Milliseconds(500));
                    break;
                case EVENT_RANGER_KNOCKBACK:
                    if (me->IsWithinDistInMap(victim, RangerKnockbackReach) && me->isInFront(victim))
                    {
                        DoCastSelf(SPELL_RANGER_KNOCKBACK);
                        _events.Repeat(Seconds(7), Seconds(16));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_gilneas_battle_worgen : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_worgen(Creature* creature)
        : gilneas_battle_soldierAI(creature, WorgenFloorChancePct, BattleForsakenSoldiers, WorgenScanRange) { }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateSoldier(diff))
            return;

        DoMeleeAttackIfReady();
    }
};

void AddSC_gilneas_c4()
{
    RegisterCreatureAI(npc_gilneas_battle_liam);
    new player_gilneas_battle_liam();
    RegisterCreatureAI(npc_gilneas_battle_militia);
    new player_gilneas_battle_militia();
    RegisterCreatureAI(npc_gilneas_battle_lorna);
    RegisterAuraScript(spell_gilneas_no_npc_damage_below);
    RegisterCreatureAI(npc_gilneas_battle_infantry);
    RegisterCreatureAI(npc_gilneas_battle_crossbowman);
    RegisterCreatureAI(npc_gilneas_battle_dark_ranger);
    RegisterCreatureAI(npc_gilneas_battle_worgen);
}
