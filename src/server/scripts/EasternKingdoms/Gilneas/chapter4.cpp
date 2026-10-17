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
#include "CellImpl.h"
#include "ChatPackets.h"
#include "ConditionMgr.h"
#include "Containers.h"
#include "CreatureTextMgr.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GridNotifiersImpl.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SmartAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "Vehicle.h"
#include "World.h"
#include "WorldSession.h"
#include <cmath>
#include <limits>
#include <unordered_map>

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
    // Leads the militia into the cathedral square (the Sylvanas scene below).
    NPC_KING_GENN_BATTLE                = 38470,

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
// Genn's militia do, as the posts do, while they follow him into the cathedral square.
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
            if ((!me->IsSummon() || _scansWhenSummoned) && !me->HasReactState(REACT_PASSIVE))
                if (Unit* enemy = FindEnemy())
                    AttackStart(enemy);
        }

        return UpdateVictim();
    }

    EventMap _events;
    bool _scansWhenSummoned = false;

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
// back on its post about 5 s after falling. The militia at Liam's speech use it as well, and so do the
// militia King Genn Greymane brings into the cathedral square (the Sylvanas scene).
// Both kinds fight alike: melee with Sunder Armor, and Shoot from range. Shoot needs 5 yd, so against
// an enemy that cannot follow (rooted by their Improved Wing Clip, or a crossbowman, who never leaves
// his post) a militiaman steps back to 9 yd, shoots once and closes again: 1.2 s after the wing clip,
// and against a crossbowman about every 6 s.
enum BattleMilitia
{
    ZONE_GILNEAS                        = 4714,
    ZONE_GILNEAS_CITY                   = 4755, // its subareas' zone, as it has no subzone flag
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
// Genn's militia keep 2-7 yd behind him on the way in.
float const GennMilitiaFollowMinDist    = 2.0f;
float const GennMilitiaFollowMaxDist    = 7.0f;
float const GennMilitiaFollowSpread     = 1.0f;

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
        if (summoner->GetEntry() == NPC_KING_GENN_BATTLE)
        {
            FollowGenn(summoner);
            return;
        }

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

    void AttackStart(Unit* who) override
    {
        // Genn's militia fight wherever they meet the Forsaken, far past the leash from where they came in.
        if (!_gennGuid.IsEmpty() && who && !me->IsInCombat())
            me->SetHomePosition(me->GetPosition());

        gilneas_battle_soldierAI::AttackStart(who);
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

        if (!_gennGuid.IsEmpty())
        {
            if (!_EnterEvadeMode(why))
                return;

            Creature* genn = ObjectAccessor::GetCreature(*me, _gennGuid);
            if (!genn)
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->GetMotionMaster()->Clear(false);
            me->GetMotionMaster()->MoveFollow(genn, _followDist, _followAngle);
            Reset();
            return;
        }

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

    // One of King Genn Greymane's militia: behind him into the cathedral square, fighting the Forsaken
    // they meet and whatever he fights; gone when he is.
    void FollowGenn(Unit* genn)
    {
        _gennGuid = genn->GetGUID();
        _scansWhenSummoned = true;
        _followDist = frand(GennMilitiaFollowMinDist, GennMilitiaFollowMaxDist);
        _followAngle = frand(float(M_PI) - GennMilitiaFollowSpread, float(M_PI) + GennMilitiaFollowSpread);
        me->setActive(true);
        me->GetMotionMaster()->MoveFollow(genn, _followDist, _followAngle);

        _scheduler.Schedule(MilitiaOwnerCheckMs, [this](TaskContext context)
        {
            Creature* leader = ObjectAccessor::GetCreature(*me, _gennGuid);
            if (!leader)
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (me->IsAlive() && !me->IsInCombat() && !me->IsInEvadeMode())
                if (Unit* victim = leader->GetVictim())
                    if (me->IsValidAttackTarget(victim))
                        AttackStart(victim);

            context.Repeat();
        });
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
    ObjectGuid _gennGuid;
    Milliseconds _lostTime = Milliseconds(0);
    float _followDist = 0.0f;
    float _followAngle = 0.0f;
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
        if (player->GetZoneId() != ZONE_GILNEAS && player->GetZoneId() != ZONE_GILNEAS_CITY)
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
## Quest 24904 - The Battle for Gilneas City: Gorerot in the Military District, phase 187 (ids shared with the worgen)
######*/

enum BattleGorerot
{
    NPC_GOREROT                         = 38331,
    NPC_CROWLEY_GOREROT                 = 38415,

    SPELL_GOREROT_SMASH                 = 71774,
    SPELL_GOREROT_THUNDERCLAP           = 8078,
    SPELL_CROWLEY_TAUNT                 = 37548,
    SPELL_CROWLEY_SLICE_AND_DICE        = 6434,
    SPELL_CROWLEY_INTERCEPT             = 58769,
    SPELL_CROWLEY_FERAL_LEAP            = 71921,

    SAY_CROWLEY_TOO_STRONG              = 0,
    SAY_CROWLEY_JOIN_LIAM               = 1,

    ACTION_GOREROT_DIED                 = 1,
    ACTION_GOREROT_RESET                = 2,
    ACTION_SQUAD_LEAVE                  = 3,
    DATA_GOREROT                        = 1,

    POINT_GOREROT_HELPER_ARRIVED        = 10,
    POINT_CROWLEY_LEDGE                 = 11,
    POINT_CROWLEY_FERAL_LEAP            = 12,
    POINT_CROWLEY_GONE                  = 13
};

// Crowley and his squad come in from the West end of the Military District and run the street up to
// where Gorerot stands; after the kill Crowley goes back the same way.
Position const CrowleySpawnPos          = { -1794.38f, 1321.13f, 19.82f, 0.720f };
std::array<Position, 6> const GorerotHelperPath = { {
    { -1772.70f, 1334.20f, 19.90f },
    { -1750.48f, 1358.96f, 19.88f },
    { -1742.46f, 1369.84f, 19.95f },
    { -1741.34f, 1377.29f, 20.04f },
    { -1728.88f, 1391.37f, 21.02f },
    { -1708.81f, 1412.37f, 21.67f }
} };
float const GorerotHelperRunSpeed       = 7.2f;
uint32 const GorerotHelperCheckMs       = 1000;

// From the summoner's position along GorerotHelperPath (or back along it), at a run.
void RunGorerotHelperPath(Creature* mover, float speed, uint32 pointId, bool back)
{
    // MoveSmoothPath overwrites the first point with the mover's own position.
    std::vector<Position> path;
    path.push_back(mover->GetPosition());
    if (back)
    {
        path.insert(path.end(), GorerotHelperPath.rbegin(), GorerotHelperPath.rend());
        path.push_back(CrowleySpawnPos);
    }
    else
        path.insert(path.end(), GorerotHelperPath.begin(), GorerotHelperPath.end());

    mover->SetSpeed(MOVE_RUN, speed);
    mover->SetWalk(false);
    mover->GetMotionMaster()->MoveSmoothPath(pointId, path.data(), path.size(), false);
}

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

// Crowley's squad uses the same script: summoned by him at the West end, they run in beside him
// untouchable by the Forsaken on the way, fight Gorerot (who seats them on his shoulders and back and
// throws them off again), and when Crowley goes they follow him and go with him.
struct npc_gilneas_battle_worgen : public gilneas_battle_soldierAI
{
    npc_gilneas_battle_worgen(Creature* creature)
        : gilneas_battle_soldierAI(creature, WorgenFloorChancePct, BattleForsakenSoldiers, WorgenScanRange) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (summoner->GetEntry() != NPC_CROWLEY_GOREROT)
            return;

        _crowleyGuid = summoner->GetGUID();
        me->setActive(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

        _scheduler.Schedule(Milliseconds(GorerotHelperCheckMs), [this](TaskContext context)
        {
            if (!ObjectAccessor::GetCreature(*me, _crowleyGuid))
            {
                me->DespawnOrUnsummon();
                return;
            }
            context.Repeat();
        });
    }

    // Crowley names Gorerot once the worgen is summoned: off up the street.
    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id != DATA_GOREROT || _crowleyGuid.IsEmpty())
            return;

        _gorerotGuid = guid;
        RunGorerotHelperPath(me, GorerotHelperRunSpeed, POINT_GOREROT_HELPER_ARRIVED, false);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SQUAD_LEAVE || _crowleyGuid.IsEmpty())
            return;

        _leaving = true;
        FollowCrowley();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_GOREROT_HELPER_ARRIVED)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                if (!_leaving && !EngageGorerot())
                    FollowCrowley();
            });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_crowleyGuid.IsEmpty())
        {
            gilneas_battle_soldierAI::EnterEvadeMode(why);
            return;
        }

        // A fight with a Forsaken is over, or Gorerot is: back to Gorerot, or after Crowley.
        if (_leaving || !EngageGorerot())
        {
            _leaving = true;
            FollowCrowley();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateSoldier(diff))
            return;

        DoMeleeAttackIfReady();
    }

private:
    bool EngageGorerot()
    {
        Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
        if (!gorerot || !gorerot->IsAlive() || gorerot->IsInEvadeMode())
            return false;

        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        // Home stays at the summon spot otherwise, 115 yd off, past the attack leash.
        me->SetHomePosition(gorerot->GetHomePosition());
        me->SetSpeedRate(MOVE_RUN, me->GetCreatureTemplate()->speed_run);
        AttackStart(gorerot);
        return true;
    }

    void FollowCrowley()
    {
        if (me->GetVehicle())
            me->ExitVehicle();

        me->CombatStop(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

        Creature* crowley = ObjectAccessor::GetCreature(*me, _crowleyGuid);
        if (!crowley)
        {
            me->DespawnOrUnsummon();
            return;
        }

        me->GetMotionMaster()->Clear(false);
        me->GetMotionMaster()->MoveFollow(crowley, frand(2.0f, 5.0f), frand(float(M_PI) * 0.5f, float(M_PI) * 1.5f));
    }

    TaskScheduler _scheduler;
    ObjectGuid _crowleyGuid;
    ObjectGuid _gorerotGuid;
    bool _leaving = false;
};

/*######
## Quest 24904 - The Battle for Gilneas City: Gorerot, Lord Darius Crowley and the Damaged Catapults, phase 187
######*/

// Gorerot stands in the Military District. A player he sees draws him; he runs at 8 yd/s.
// Five seconds into the fight Lord Darius Crowley and eight Worgen Warriors are summoned at the West
// end and run up the street to him. Crowley taunts him every 11-17 s and keeps him busy, Slice and
// Dice every 25-33 s, and closes with Intercept when Gorerot's Smash has thrown him 8-25 yd off.
// Gorerot smashes whoever he fights unless it is a player (every 6-16 s), seats the worgen who get
// near him on his head, back and shoulders (every 1.5-4 s one more, while a seat is free), throws one
// off every 1.2-3.6 s and, every 15-30 s, all of them at once with a Thunderclap.
// Once Gorerot is under a quarter of his health Crowley yells that he is too strong and the players
// should use the catapults; if he is near the roof edge east of Gorerot's post he leaps up onto it and
// 2.4 s later Feral Leaps back down onto Gorerot. When Gorerot dies Crowley yells to join Liam's
// force 2.5 s later and runs back down the street with the worgen, gone at the West end. When Gorerot
// leaves the fight (no player within 80 yd for 5 s, or the leash) Crowley and the squad go at once.
// Slaying him is the quest's first step: every player within 100 yd with the quest under way gets the
// kill when he dies, whoever struck the last blow. "Battle for Gilneas City Complete" comes after it.
//
// Damaged Catapult: on boarding it catches fire (Burning, 5 % of its health a second) and fires
// Fiery Boulders from its bar. When the rider gets off, or it burns out under them, it can no longer
// be ridden and is gone 2.5 s later; a new one stands on the spot 10 s after that.
enum GorerotFight
{
    SPELL_RIDE_VEHICLE_HARDCODED        = 46598,
    SPELL_DAMAGED_CATAPULT_FIRE         = 51195,
    SPELL_DAMAGED_CATAPULT_BURNING      = 72839,

    // spell_gilneas_ride_forsaken_catapult (69434, shared with the Forsaken Catapults) asks this.
    DATA_DAMAGED_CATAPULT_BOARDABLE     = 1,

    EVENT_GOREROT_THUNDERCLAP           = 1,
    EVENT_GOREROT_EJECT,
    EVENT_GOREROT_BOARD,
    EVENT_GOREROT_SMASH,
    EVENT_GOREROT_PLAYER_CHECK,
    EVENT_GOREROT_SUMMON_CROWLEY,

    EVENT_CROWLEY_TAUNT                 = 1,
    EVENT_CROWLEY_SLICE_AND_DICE,
    EVENT_CROWLEY_INTERCEPT,
    EVENT_CROWLEY_TOO_STRONG
};

uint8 const GorerotSeatCount            = 4;
// Where each seat really is on Gorerot's model (head, left and right shoulder, back of the head);
// the seat table alone puts all four inside his body.
std::array<Position, GorerotSeatCount> const GorerotSeatOffsets = { {
    {  1.76f,  0.00f, 13.87f },
    { -0.72f,  5.72f,  7.25f },
    { -1.22f, -5.72f,  7.25f },
    {  1.16f,  0.00f, 13.87f }
} };
float const GorerotInstantSeatSpeed     = 200.0f;
float const GorerotBoardReach           = 10.0f;
uint32 const GorerotSeatPendingMs       = 1000;
float const GorerotPlayerRange          = 80.0f;
uint32 const GorerotCorpseDelay         = 10;
uint8 const GorerotSquadSize            = 8;
float const GorerotCreditRange          = 100.0f;
float const GorerotSquadSpread          = 3.0f;

Position const CrowleyLedgePos          = { -1689.16f, 1431.04f, 40.95f };
float const CrowleyLedgeReach           = 20.0f;
uint32 const CrowleyLedgeJumpMs         = 1500;
float const CrowleyLedgeJumpSpeedZ      = 10.0f;
Milliseconds const CrowleyLedgeWaitMs(2400);
float const CrowleyFeralLeapSpeedXY     = 50.0f;
float const CrowleyFeralLeapSpeedZ      = 10.0f;
uint32 const CrowleyTooStrongPct        = 25;
float const CrowleyFightSpeed           = 8.0f;
float const CrowleyLeaveSpeed           = 8.0f;
Milliseconds const CrowleyBarkDelayMs(2500);
float const CrowleyInterceptMinRange    = 8.0f;
float const CrowleyInterceptMaxRange    = 25.0f;
Seconds const CrowleyInterceptCooldown(30);
float const CrowleyThreat               = 100000.0f;

Milliseconds const DamagedCatapultSpentDespawnMs(2500);
Seconds const DamagedCatapultRespawn(10);
Position const DamagedCatapultDriverSeat = { -1.5874949f, -1.5185733f, 2.1183f };

struct npc_gilneas_gorerot : public ScriptedAI
{
    npc_gilneas_gorerot(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _seatPendingMs.fill(0);
        me->SetCorpseDelay(GorerotCorpseDelay);
        // The vehicle kit hands him the click flag for every free seat; nobody clicks onto Gorerot.
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
    }

    // Only players and what they control draw him; the soldiers around him do not.
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->IsControlledByPlayer())
            ScriptedAI::MoveInLineOfSight(who);
    }

    void EnterCombat(Unit* /*victim*/) override
    {
        _events.ScheduleEvent(EVENT_GOREROT_THUNDERCLAP, Seconds(2), Seconds(10));
        _events.ScheduleEvent(EVENT_GOREROT_EJECT, Milliseconds(1200), Milliseconds(3600));
        _events.ScheduleEvent(EVENT_GOREROT_BOARD, Milliseconds(1500), Milliseconds(4000));
        _events.ScheduleEvent(EVENT_GOREROT_SMASH, Seconds(6), Seconds(16));
        _events.ScheduleEvent(EVENT_GOREROT_PLAYER_CHECK, Seconds(5));

        Creature* crowley = ObjectAccessor::GetCreature(*me, _crowleyGuid);
        if (!crowley || !crowley->IsAlive())
            _events.ScheduleEvent(EVENT_GOREROT_SUMMON_CROWLEY, Seconds(5));
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EjectAll();
        TellCrowley(ACTION_GOREROT_RESET);
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        TellCrowley(ACTION_GOREROT_DIED);

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, GorerotCreditRange);
        for (Player* player : players)
            if (player->GetQuestStatus(QUEST_THE_BATTLE_FOR_GILNEAS_CITY) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_GOREROT);
    }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);

        if (!apply || seatId < 0 || seatId >= GorerotSeatCount)
            return;

        // Replaces the join event's spline to the seat table's offset.
        Position const& offset = GorerotSeatOffsets[seatId];
        passenger->m_movementInfo.transport.pos.Relocate(offset.GetPositionX(), offset.GetPositionY(), offset.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(offset.GetPositionX(), offset.GetPositionY(), offset.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        init.SetVelocity(GorerotInstantSeatSpeed);
        init.Launch();
    }

    void UpdateAI(uint32 diff) override
    {
        for (uint32& pending : _seatPendingMs)
            pending = pending > diff ? pending - diff : 0;

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GOREROT_THUNDERCLAP:
                    DoCastSelf(SPELL_GOREROT_THUNDERCLAP);
                    EjectAll();
                    _events.Repeat(Seconds(15), Seconds(30));
                    break;
                case EVENT_GOREROT_EJECT:
                    Eject(urand(0, GorerotSeatCount - 1));
                    _events.Repeat(Milliseconds(1200), Milliseconds(3600));
                    break;
                case EVENT_GOREROT_BOARD:
                    BoardOne();
                    _events.Repeat(Milliseconds(1500), Milliseconds(4000));
                    break;
                case EVENT_GOREROT_SMASH:
                {
                    Unit* victim = me->GetVictim();
                    if (victim && !victim->IsControlledByPlayer() && me->IsWithinMeleeRange(victim))
                    {
                        DoCastVictim(SPELL_GOREROT_SMASH);
                        _events.Repeat(Seconds(6), Seconds(16));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                }
                case EVENT_GOREROT_PLAYER_CHECK:
                {
                    std::list<Player*> players;
                    me->GetPlayerListInGrid(players, GorerotPlayerRange);
                    bool anyone = std::any_of(players.begin(), players.end(), [](Player const* player)
                    {
                        return player->IsAlive() && !player->IsGameMaster();
                    });
                    if (!anyone)
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    _events.Repeat(Seconds(5));
                    break;
                }
                case EVENT_GOREROT_SUMMON_CROWLEY:
                    if (Creature* crowley = me->SummonCreature(NPC_CROWLEY_GOREROT, CrowleySpawnPos, TEMPSUMMON_MANUAL_DESPAWN))
                        _crowleyGuid = crowley->GetGUID();
                    else
                        TC_LOG_ERROR("scripts", "npc_gilneas_gorerot: could not summon Lord Darius Crowley %u", uint32(NPC_CROWLEY_GOREROT));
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
    void TellCrowley(int32 action)
    {
        if (Creature* crowley = ObjectAccessor::GetCreature(*me, _crowleyGuid))
            if (crowley->IsAIEnabled)
                crowley->AI()->DoAction(action);
        _crowleyGuid.Clear();
    }

    // The passenger drops straight down from the seat rather than sliding into his middle.
    void Eject(uint8 seat)
    {
        Vehicle* kit = me->GetVehicleKit();
        Unit* passenger = kit ? kit->GetPassenger(seat) : nullptr;
        if (!passenger || passenger->GetTypeId() != TYPEID_UNIT)
            return;

        passenger->ExitVehicle();
        if (passenger->IsAlive())
            passenger->GetMotionMaster()->MoveFall();
    }

    void EjectAll()
    {
        for (uint8 seat = 0; seat < GorerotSeatCount; ++seat)
            Eject(seat);
    }

    // One of Crowley's worgen within reach takes a free seat.
    void BoardOne()
    {
        Vehicle* kit = me->GetVehicleKit();
        if (!kit || _crowleyGuid.IsEmpty())
            return;

        std::vector<uint8> freeSeats;
        for (uint8 seat = 0; seat < GorerotSeatCount; ++seat)
            if (!kit->GetPassenger(seat) && !_seatPendingMs[seat])
                freeSeats.push_back(seat);
        if (freeSeats.empty())
            return;

        std::list<Creature*> worgen;
        me->GetCreatureListWithEntryInGrid(worgen, NPC_WORGEN_WARRIOR_BATTLE, GorerotBoardReach);
        worgen.remove_if([this](Creature const* warrior)
        {
            return !warrior->IsSummon() || warrior->ToTempSummon()->GetSummonerGUID() != _crowleyGuid
                || !warrior->IsAlive() || !warrior->IsInCombat() || warrior->GetVehicle() || warrior->IsFalling()
                || me->HasAuraTypeWithCaster(SPELL_AURA_CONTROL_VEHICLE, warrior->GetGUID());
        });
        if (worgen.empty())
            return;

        uint8 seat = Trinity::Containers::SelectRandomContainerElement(freeSeats);
        Creature* warrior = Trinity::Containers::SelectRandomContainerElement(worgen);
        _seatPendingMs[seat] = GorerotSeatPendingMs;
        // Unit::EnterVehicle is not a triggered cast and fails silently here.
        warrior->CastCustomSpell(SPELL_RIDE_VEHICLE_HARDCODED, SPELLVALUE_BASE_POINT0, seat + 1, me, TRIGGERED_FULL_MASK);
    }

    EventMap _events;
    ObjectGuid _crowleyGuid;
    std::array<uint32, GorerotSeatCount> _seatPendingMs = { };
};

struct npc_gilneas_battle_crowley : public ScriptedAI
{
    npc_gilneas_battle_crowley(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _gorerotGuid = summoner->GetGUID();
        me->setActive(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        RunGorerotHelperPath(me, GorerotHelperRunSpeed, POINT_GOREROT_HELPER_ARRIVED, false);

        // The squad comes out behind him over the next few seconds.
        for (uint8 i = 0; i < GorerotSquadSize; ++i)
            _scheduler.Schedule(Milliseconds(urand(600, 3600)), [this](TaskContext /*context*/)
            {
                if (_leaving)
                    return;

                Position pos = CrowleySpawnPos;
                me->MovePositionToFirstCollision(pos, frand(1.0f, GorerotSquadSpread), frand(0.0f, float(2 * M_PI)));
                pos.SetOrientation(CrowleySpawnPos.GetOrientation());
                if (TempSummon* warrior = me->SummonCreature(NPC_WORGEN_WARRIOR_BATTLE, pos, TEMPSUMMON_MANUAL_DESPAWN))
                {
                    _squad.push_back(warrior->GetGUID());
                    if (warrior->IsAIEnabled)
                        warrior->AI()->SetGUID(_gorerotGuid, DATA_GOREROT);
                }
            });

        _scheduler.Schedule(Milliseconds(GorerotHelperCheckMs), [this](TaskContext context)
        {
            Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
            if (!_leaving && (!gorerot || !gorerot->IsInWorld()))
            {
                Leave();
                return;
            }
            context.Repeat();
        });
    }

    // He fights Gorerot and nobody else.
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void DoAction(int32 action) override
    {
        if (_leaving)
            return;

        if (action == ACTION_GOREROT_RESET)
            Leave();
        else if (action == ACTION_GOREROT_DIED)
        {
            StopFighting();
            _scheduler.Schedule(CrowleyBarkDelayMs, [this](TaskContext /*context*/)
            {
                Talk(SAY_CROWLEY_JOIN_LIAM);
                RunGorerotHelperPath(me, CrowleyLeaveSpeed, POINT_CROWLEY_GONE, true);
            });
        }
    }

    // Arrivals inform from inside MotionMaster: act on them a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_GOREROT_HELPER_ARRIVED:
                _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
                {
                    if (!_leaving)
                        Engage();
                });
                break;
            case POINT_CROWLEY_LEDGE:
                _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
                {
                    if (_leaving)
                        return;

                    // Hold on the roof edge; the chase would walk him off it through the air.
                    me->GetMotionMaster()->Clear(false);
                    me->StopMoving();
                    if (Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid))
                        me->SetFacingToObject(gorerot);
                    _scheduler.Schedule(CrowleyLedgeWaitMs, [this](TaskContext /*context*/)
                    {
                        if (_leaving)
                            return;

                        DoCastSelf(SPELL_CROWLEY_FERAL_LEAP, true);
                        // Should the leap find no Gorerot to land on, he still comes down to him.
                        _scheduler.Schedule(Seconds(2), [this](TaskContext /*context*/)
                        {
                            Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
                            if (_onLedge && !_leaving && gorerot && !me->HasUnitState(UNIT_STATE_JUMPING))
                                me->GetMotionMaster()->MoveJump(gorerot->GetPosition(), CrowleyFeralLeapSpeedXY,
                                    CrowleyFeralLeapSpeedZ, POINT_CROWLEY_FERAL_LEAP);
                        });
                    });
                });
                break;
            case POINT_CROWLEY_FERAL_LEAP:
                _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
                {
                    _onLedge = false;
                    if (!_leaving && me->GetVictim())
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                });
                break;
            case POINT_CROWLEY_GONE:
                _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
                {
                    DespawnSquad();
                    me->DespawnOrUnsummon();
                });
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_leaving || !_engaged)
            return;

        Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
        if (gorerot && gorerot->IsAlive() && !gorerot->IsInEvadeMode())
            Engage();
        else
            Leave();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_leaving || !_engaged || !UpdateVictim())
            return;

        Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
        if (!gorerot || !gorerot->IsAlive() || _onLedge)
            return;

        if (me->GetVictim() != gorerot)
            AttackStart(gorerot);

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CROWLEY_TAUNT:
                    if (me->IsWithinMeleeRange(gorerot))
                    {
                        DoCast(gorerot, SPELL_CROWLEY_TAUNT);
                        _events.Repeat(Seconds(11), Seconds(17));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_CROWLEY_SLICE_AND_DICE:
                    DoCastSelf(SPELL_CROWLEY_SLICE_AND_DICE);
                    _events.Repeat(Seconds(25), Seconds(33));
                    break;
                case EVENT_CROWLEY_INTERCEPT:
                {
                    float dist = me->GetExactDist2d(gorerot);
                    if (dist >= CrowleyInterceptMinRange && dist <= CrowleyInterceptMaxRange
                        && std::fabs(me->GetPositionZ() - gorerot->GetPositionZ()) < 4.0f && me->IsWithinLOSInMap(gorerot))
                    {
                        DoCast(gorerot, SPELL_CROWLEY_INTERCEPT);
                        _events.Repeat(CrowleyInterceptCooldown);
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                }
                case EVENT_CROWLEY_TOO_STRONG:
                    if (gorerot->HealthBelowPct(CrowleyTooStrongPct))
                        TooStrong();
                    else
                        _events.Repeat(Seconds(1));
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING) || _onLedge)
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void Engage()
    {
        Creature* gorerot = ObjectAccessor::GetCreature(*me, _gorerotGuid);
        if (!gorerot || !gorerot->IsAlive())
        {
            Leave();
            return;
        }

        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        // Home stays at the summon spot otherwise, 115 yd off, past the attack leash.
        me->SetHomePosition(gorerot->GetHomePosition());
        me->SetSpeed(MOVE_RUN, CrowleyFightSpeed);
        AttackStart(gorerot);
        me->AddThreat(gorerot, CrowleyThreat);

        if (!_engaged)
        {
            _engaged = true;
            _events.ScheduleEvent(EVENT_CROWLEY_SLICE_AND_DICE, Milliseconds(800));
            _events.ScheduleEvent(EVENT_CROWLEY_TAUNT, Seconds(8), Seconds(10));
            _events.ScheduleEvent(EVENT_CROWLEY_INTERCEPT, Seconds(1));
            _events.ScheduleEvent(EVENT_CROWLEY_TOO_STRONG, Seconds(1));
        }
    }

    // Once a fight: the yell, and up onto the roof edge when he is near it.
    void TooStrong()
    {
        Talk(SAY_CROWLEY_TOO_STRONG);

        float dist = me->GetExactDist2d(CrowleyLedgePos.GetPositionX(), CrowleyLedgePos.GetPositionY());
        if (dist > CrowleyLedgeReach)
            return;

        _onLedge = true;
        float speedXY = std::max(dist * 1000.0f / CrowleyLedgeJumpMs, 1.0f);
        me->GetMotionMaster()->MoveJump(CrowleyLedgePos, speedXY, CrowleyLedgeJumpSpeedZ, POINT_CROWLEY_LEDGE);
    }

    void StopFighting()
    {
        _leaving = true;
        _events.Reset();
        me->CombatStop(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        me->GetMotionMaster()->Clear(false);
        me->StopMoving();

        for (ObjectGuid const& guid : _squad)
            if (Creature* warrior = ObjectAccessor::GetCreature(*me, guid))
                if (warrior->IsAIEnabled)
                    warrior->AI()->DoAction(ACTION_SQUAD_LEAVE);
    }

    void Leave()
    {
        _leaving = true;
        _scheduler.CancelAll();
        DespawnSquad();
        me->DespawnOrUnsummon();
    }

    void DespawnSquad()
    {
        for (ObjectGuid const& guid : _squad)
            if (Creature* warrior = ObjectAccessor::GetCreature(*me, guid))
                warrior->DespawnOrUnsummon();
        _squad.clear();
    }

    TaskScheduler _scheduler;
    EventMap _events;
    ObjectGuid _gorerotGuid;
    std::vector<ObjectGuid> _squad;
    bool _engaged = false;
    bool _leaving = false;
    bool _onLedge = false;
};

// 71921 - Feral Leap: Crowley from the roof edge onto Gorerot. The core's jump speed for this
// effect (from its MiscValue 6) would make it a 0.06 s hop; it is a short leap of about half a second.
class spell_gilneas_crowley_feral_leap : public SpellScript
{
    PrepareSpellScript(spell_gilneas_crowley_feral_leap);

    void Leap(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        WorldLocation const* dest = GetHitDest();
        if (!dest)
            return;

        GetCaster()->GetMotionMaster()->MoveJump(*dest, CrowleyFeralLeapSpeedXY, CrowleyFeralLeapSpeedZ, POINT_CROWLEY_FERAL_LEAP);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_gilneas_crowley_feral_leap::Leap, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
    }
};

struct npc_gilneas_damaged_catapult : public NullCreatureAI
{
    npc_gilneas_damaged_catapult(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        Init();
    }

    void JustRespawned() override
    {
        Init();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!_spent && me->IsAlive() && !me->HasAura(SPELL_DAMAGED_CATAPULT_FIRE))
            DoCastSelf(SPELL_DAMAGED_CATAPULT_FIRE, true);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_DAMAGED_CATAPULT_BOARDABLE)
            return 0;

        Vehicle* kit = me->GetVehicleKit();
        return !_spent && me->IsAlive() && kit && !kit->IsVehicleInUse() ? 1 : 0;
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
            return;

        if (!apply)
        {
            Spend();
            return;
        }

        // The seat table puts the rider inside the base; the seat is behind the arm.
        passenger->m_movementInfo.transport.pos.Relocate(DamagedCatapultDriverSeat.GetPositionX(),
            DamagedCatapultDriverSeat.GetPositionY(), DamagedCatapultDriverSeat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(DamagedCatapultDriverSeat.GetPositionX(), DamagedCatapultDriverSeat.GetPositionY(),
            DamagedCatapultDriverSeat.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        init.Launch();

        DoCastSelf(SPELL_DAMAGED_CATAPULT_BURNING, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Spend();
    }

private:
    void Init()
    {
        _spent = false;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
    }

    // It burns on with nobody in it and is gone shortly; the next one stands there 10 s later.
    void Spend()
    {
        if (_spent)
            return;

        _spent = true;
        // Vehicle::RemovePassenger puts the click flag back after the seat it frees.
        me->RemoveFlag64(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(DamagedCatapultSpentDespawnMs, DamagedCatapultRespawn);
    }

    bool _spent = false;
};

/*######
## Quest 24904 - The Battle for Gilneas City: Sylvanas in the cathedral square, phase 187
######*/

// Lady Sylvanas Windrunner stands mounted on her post in the cathedral square and never leaves it in a
// fight: she shoots whoever she fights every 3.6-4.9 s from 5-30 yd and melees what comes up to her.
// Three Soultethered Banshees stand round her; while any of them lives she has Banshee's Shield (-99 %
// damage taken). 4.4 s into a fight King Genn Greymane and nine Gilnean Militia are summoned west of the
// square: he yells to Liam to block their retreat and runs in at 8 yd/s, untouchable by the Forsaken on
// the way, while the militia behind him take on the Forsaken they meet and whatever he fights. Where the
// street opens onto the square he yells "SYLVANAS!!", leaps at her, takes his worgen form and fights her.
// No creature but one a player controls takes her below 45 %; the first hit that takes her under 40 %
// starts the end:
//   +0      "Enough!"
//   +1.2 s  Banshee Queen's Wail (stuns every enemy within 150 yd and throws back those within 15 yd) and
//           Despawn Forsaken (the banshees and the Forsaken Infantry within 100 yd go). Prince Liam
//           Greymane appears east of the square, gives every player within 200 yd the quest credit and
//           runs in.
//   +2.5 s  "Let's see how brave Gilneas gets on without its stubborn leader!"
//   About 4 s after he appears Liam yells "FATHER!!!", runs to Genn and walks up to 3 yd from her.
//   0.3 s after he stops she shoots him (Shoot Liam), gives the credit again and says "Such a waste...";
//   Genn, freed from the wail, yells "LIAM!! NO!!!" and kneels.
//   2.45 s after the shot she rides off east at 12.1 yd/s; 1.5 s after the last turn she is gone and the
//   wail's stun with her. She is back on her post 30 s later, the banshees 2.4 s after her. Genn, his
//   militia and Liam's body go 16 s after the shot.
// The banshees come back only with her: after the scene, or 2.4 s after she leaves a fight.
enum SylvanasScene
{
    NPC_LADY_SYLVANAS_BATTLE            = 38469,
    NPC_SOULTETHERED_BANSHEE            = 38473,
    NPC_LIAM_SYLVANAS_SCENE             = 38474,

    SPELL_SYLVANAS_SHOOT                = 20463,
    SPELL_BANSHEES_SHIELD               = 72112,
    SPELL_BANSHEE_QUEENS_WAIL           = 72113,
    SPELL_DESPAWN_FORSAKEN              = 72384,
    SPELL_BFGC_COMPLETE                 = 72349,
    SPELL_SHOOT_LIAM                    = 72116,
    SPELL_GENN_VS_SYLVANAS              = 72107,
    SPELL_GREYMANE_COMBAT_TRANSFORM     = 86141,

    SAY_SYLVANAS_ENOUGH                 = 0,
    SAY_SYLVANAS_HOW_BRAVE              = 1,
    SAY_SYLVANAS_SUCH_A_WASTE           = 2,
    SAY_GENN_BLOCK_THEIR_RETREAT        = 0,
    SAY_GENN_SYLVANAS                   = 1,
    SAY_GENN_LIAM_NO                    = 2,
    SAY_LIAM_FATHER                     = 0,

    ACTION_SYLVANAS_SCENE_STARTED       = 1,
    ACTION_SYLVANAS_LIAM_SHOT           = 2,
    ACTION_LIAM_BEFORE_SYLVANAS         = 3,
    DATA_GENN_SYLVANAS_SCENE            = 1,

    EVENT_SYLVANAS_SHOOT                = 1,
    EVENT_SYLVANAS_SUMMON_GENN,

    POINT_GENN_SQUARE                   = 20,
    POINT_LIAM_SQUARE                   = 21,
    POINT_LIAM_BESIDE_GENN              = 22,
    POINT_LIAM_BEFORE_SYLVANAS          = 23,
    POINT_SYLVANAS_GONE                 = 24
};

Position const GennSummonPos            = { -1758.46f, 1677.28f, 21.72f, 5.6245f };
std::array<Position, 5> const GennSquarePath = { {
    { -1741.61f, 1664.24f, 20.48f },
    { -1733.12f, 1653.27f, 20.50f },
    { -1715.93f, 1639.40f, 20.49f },
    { -1698.70f, 1621.16f, 20.49f },
    { -1687.75f, 1614.61f, 20.49f }
} };
std::array<Position, 9> const GennMilitiaPos = { {
    { -1761.18f, 1677.57f, 22.16f, 5.369f },
    { -1763.34f, 1678.00f, 21.72f, 5.481f },
    { -1765.01f, 1680.44f, 21.72f, 5.470f },
    { -1766.10f, 1678.76f, 21.72f, 5.519f },
    { -1767.76f, 1677.00f, 21.72f, 5.500f },
    { -1768.52f, 1677.68f, 21.72f, 5.457f },
    { -1765.16f, 1674.96f, 21.72f, 5.464f },
    { -1765.93f, 1677.41f, 21.72f, 5.491f },
    { -1767.04f, 1679.95f, 21.72f, 5.445f }
} };
float const GennRunSpeed                = 8.0f;
Milliseconds const GennEngageMs(1200);
Milliseconds const GennLeaveMs(16000);

Position const LiamSylvanasScenePos     = { -1634.63f, 1631.86f, 21.21f, 4.695f };
std::array<Position, 9> const LiamSquarePath = { {
    { -1635.89f, 1627.77f, 20.69f },
    { -1636.19f, 1626.78f, 20.69f },
    { -1639.70f, 1626.39f, 20.69f },
    { -1650.55f, 1625.20f, 20.71f },
    { -1651.87f, 1625.88f, 20.71f },
    { -1653.96f, 1624.70f, 20.71f },
    { -1654.40f, 1624.38f, 20.71f },
    { -1655.73f, 1623.44f, 20.49f },
    { -1660.79f, 1620.83f, 20.49f }
} };
float const LiamBesideGennDist          = 1.0f;
float const LiamBeforeSylvanasDist      = 3.0f;
// Genn further than this from her is still on his way in: Liam goes straight to her.
float const LiamGennNearSylvanasDist    = 25.0f;

std::array<Position, 3> const SylvanasLeavePath = { {
    { -1658.06f, 1620.19f, 20.49f },
    { -1636.61f, 1620.66f, 20.42f },
    { -1631.11f, 1645.55f, 20.49f }
} };
float const SylvanasLeaveSpeed          = 12.1f;
uint32 const SylvanasScenePct           = 40;
uint32 const SylvanasNpcFloorPct        = 45;
float const SylvanasBansheeReach        = 30.0f;
float const SylvanasWailRadius          = 150.0f;
Milliseconds const SylvanasSummonGennMs(4400);
Milliseconds const SylvanasWailMs(1200);
Milliseconds const SylvanasHowBraveMs(2500);
Milliseconds const SylvanasShotDelayMs(300);
// Only a fallback, should Liam never get to her.
Milliseconds const SylvanasShotFallbackMs(12000);
Milliseconds const SylvanasLiamKillCheckMs(500);
Milliseconds const SylvanasLeaveMs(2450);
Milliseconds const SylvanasGoneMs(1500);
Seconds const SylvanasRespawn(30);
Milliseconds const BansheeReturnMs(2400);
uint32 const BansheeShieldCheckMs       = 1000;

struct npc_gilneas_battle_sylvanas : public ScriptedAI
{
    npc_gilneas_battle_sylvanas(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    // On her post again after a fight or the scene: the banshees stand again a moment later.
    void Reset() override
    {
        _events.Reset();
        _scheduler.CancelAll();
        _sceneDue = false;
        _scene = false;
        _shot = false;
        _shieldCheckMs = BansheeShieldCheckMs;

        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetSpeedRate(MOVE_RUN, me->GetCreatureTemplate()->speed_run);

        if (Creature* genn = ObjectAccessor::GetCreature(*me, _gennGuid))
            genn->DespawnOrUnsummon();
        _gennGuid.Clear();
        _liamGuid.Clear();

        _scheduler.Schedule(BansheeReturnMs, [this](TaskContext /*context*/)
        {
            std::list<Creature*> banshees;
            me->GetCreatureListWithEntryInGrid(banshees, NPC_SOULTETHERED_BANSHEE, SylvanasBansheeReach);
            for (Creature* banshee : banshees)
                if (!banshee->IsAlive())
                    banshee->Respawn(true);
        });
    }

    void EnterCombat(Unit* /*victim*/) override
    {
        _events.ScheduleEvent(EVENT_SYLVANAS_SHOOT, Milliseconds(500));
        if (!ObjectAccessor::GetCreature(*me, _gennGuid))
            _events.ScheduleEvent(EVENT_SYLVANAS_SUMMON_GENN, SylvanasSummonGennMs);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_scene || _sceneDue)
            return;

        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        uint64 health = me->GetHealth();
        if (!_scene && !_sceneDue)
        {
            // Genn and the militia wear her down, but only a player brings on the end.
            if (!attacker || !attacker->IsCharmedOwnedByPlayerOrPlayer())
            {
                uint64 floorHealth = me->CountPctFromMaxHealth(SylvanasNpcFloorPct);
                if (health <= floorHealth)
                    damage = 0;
                else if (health - floorHealth < damage)
                    damage = uint32(health - floorHealth);
            }

            if (me->HealthBelowPctDamaged(SylvanasScenePct, damage))
                _sceneDue = true;
        }

        if (damage >= health)
            damage = uint32(health - 1);
    }

    // Liam has walked up to her.
    void DoAction(int32 action) override
    {
        if (action != ACTION_LIAM_BEFORE_SYLVANAS || !_scene || _shot)
            return;

        _scheduler.Schedule(SylvanasShotDelayMs, [this](TaskContext /*context*/)
        {
            ShootLiam();
        });
    }

    // The end of her ride out of the square: act on it a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_SYLVANAS_GONE)
            return;

        _scheduler.Schedule(SylvanasGoneMs, [this](TaskContext /*context*/)
        {
            std::list<Unit*> units;
            Trinity::AnyUnitInObjectRangeCheck check(me, SylvanasWailRadius);
            Trinity::UnitListSearcher<Trinity::AnyUnitInObjectRangeCheck> searcher(me, units, check);
            Cell::VisitAllObjects(me, searcher, SylvanasWailRadius);
            for (Unit* unit : units)
                unit->RemoveAurasDueToSpell(SPELL_BANSHEE_QUEENS_WAIL, me->GetGUID());

            me->DespawnOrUnsummon(0, SylvanasRespawn);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateShield(diff);

        if (_scene)
            return;

        if (_sceneDue)
        {
            StartScene();
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SYLVANAS_SHOOT:
                    if (CanShootAt(me, me->GetVictim()))
                    {
                        DoCastVictim(SPELL_SYLVANAS_SHOOT);
                        _events.Repeat(Milliseconds(3600), Milliseconds(4900));
                    }
                    else
                        _events.Repeat(Milliseconds(500));
                    break;
                case EVENT_SYLVANAS_SUMMON_GENN:
                    if (Creature* genn = me->SummonCreature(NPC_KING_GENN_BATTLE, GennSummonPos, TEMPSUMMON_MANUAL_DESPAWN))
                        _gennGuid = genn->GetGUID();
                    else
                        TC_LOG_ERROR("scripts", "npc_gilneas_battle_sylvanas: could not summon King Genn Greymane %u",
                            uint32(NPC_KING_GENN_BATTLE));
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
    // The banshees put the shield on her; it goes with the last of them.
    void UpdateShield(uint32 diff)
    {
        if (_shieldCheckMs > diff)
        {
            _shieldCheckMs -= diff;
            return;
        }
        _shieldCheckMs = BansheeShieldCheckMs;

        if (!me->HasAura(SPELL_BANSHEES_SHIELD))
            return;

        std::list<Creature*> banshees;
        me->GetCreatureListWithEntryInGrid(banshees, NPC_SOULTETHERED_BANSHEE, SylvanasBansheeReach);
        if (std::none_of(banshees.begin(), banshees.end(), [](Creature const* banshee) { return banshee->IsAlive(); }))
            me->RemoveAurasDueToSpell(SPELL_BANSHEES_SHIELD);
    }

    void TellGenn(int32 action)
    {
        if (Creature* genn = ObjectAccessor::GetCreature(*me, _gennGuid))
            if (genn->IsAIEnabled)
                genn->AI()->DoAction(action);
    }

    void StartScene()
    {
        _sceneDue = false;
        _scene = true;
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->InterruptNonMeleeSpells(false);

        Talk(SAY_SYLVANAS_ENOUGH);
        TellGenn(ACTION_SYLVANAS_SCENE_STARTED);

        _scheduler.Schedule(SylvanasWailMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BANSHEE_QUEENS_WAIL, true);
            DoCastSelf(SPELL_DESPAWN_FORSAKEN, true);

            Creature* liam = me->SummonCreature(NPC_LIAM_SYLVANAS_SCENE, LiamSylvanasScenePos, TEMPSUMMON_MANUAL_DESPAWN);
            if (!liam)
            {
                TC_LOG_ERROR("scripts", "npc_gilneas_battle_sylvanas: could not summon Prince Liam Greymane %u",
                    uint32(NPC_LIAM_SYLVANAS_SCENE));
                return;
            }

            _liamGuid = liam->GetGUID();
            if (liam->IsAIEnabled)
                liam->AI()->SetGUID(_gennGuid, DATA_GENN_SYLVANAS_SCENE);
        });

        _scheduler.Schedule(SylvanasHowBraveMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_SYLVANAS_HOW_BRAVE);
        });

        _scheduler.Schedule(SylvanasShotFallbackMs, [this](TaskContext /*context*/)
        {
            ShootLiam();
        });
    }

    void ShootLiam()
    {
        if (_shot)
            return;
        _shot = true;

        Creature* liam = ObjectAccessor::GetCreature(*me, _liamGuid);
        if (liam)
        {
            me->SetFacingToObject(liam);
            DoCast(liam, SPELL_SHOOT_LIAM, true);
            liam->DespawnOrUnsummon(GennLeaveMs);
        }

        DoCastSelf(SPELL_BFGC_COMPLETE, true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        Talk(SAY_SYLVANAS_SUCH_A_WASTE);
        TellGenn(ACTION_SYLVANAS_LIAM_SHOT);

        // Shoot Liam's 8,000,000 damage should already have done it.
        _scheduler.Schedule(SylvanasLiamKillCheckMs, [this](TaskContext /*context*/)
        {
            Creature* target = ObjectAccessor::GetCreature(*me, _liamGuid);
            if (target && target->IsAlive())
                me->Kill(target);
        });

        _scheduler.Schedule(SylvanasLeaveMs, [this](TaskContext /*context*/)
        {
            me->CombatStop(true);
            me->GetMotionMaster()->Clear(false);

            // MoveSmoothPath overwrites the first point with the mover's own position.
            std::vector<Position> path;
            path.push_back(me->GetPosition());
            path.insert(path.end(), SylvanasLeavePath.begin(), SylvanasLeavePath.end());

            me->SetSpeed(MOVE_RUN, SylvanasLeaveSpeed);
            me->SetWalk(false);
            me->GetMotionMaster()->MoveSmoothPath(POINT_SYLVANAS_GONE, path.data(), path.size(), false);
        });
    }

    TaskScheduler _scheduler;
    EventMap _events;
    ObjectGuid _gennGuid;
    ObjectGuid _liamGuid;
    uint32 _shieldCheckMs = 0;
    bool _sceneDue = false;
    bool _scene = false;
    bool _shot = false;
};

// Each banshee keeps Banshee's Shield on Sylvanas while it lives, and fights whoever comes at it.
struct npc_gilneas_soultethered_banshee : public ScriptedAI
{
    npc_gilneas_soultethered_banshee(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _shieldCheckMs = 0;
    }

    // Sylvanas brings them back.
    bool CanRespawn() override
    {
        return false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_shieldCheckMs > diff)
            _shieldCheckMs -= diff;
        else
        {
            _shieldCheckMs = BansheeShieldCheckMs;

            Creature* sylvanas = me->FindNearestCreature(NPC_LADY_SYLVANAS_BATTLE, SylvanasBansheeReach);
            if (sylvanas && !sylvanas->HasAura(SPELL_BANSHEES_SHIELD)
                && !sylvanas->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC) && !me->HasUnitState(UNIT_STATE_CASTING))
                // Banshee's Shield finds her through its conditions.
                me->CastSpell((Unit*)nullptr, SPELL_BANSHEES_SHIELD, true);
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    uint32 _shieldCheckMs = 0;
};

struct npc_gilneas_battle_genn : public ScriptedAI
{
    npc_gilneas_battle_genn(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _sylvanasGuid = summoner->GetGUID();
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

        Talk(SAY_GENN_BLOCK_THEIR_RETREAT);

        for (Position const& pos : GennMilitiaPos)
            if (Creature* militia = me->SummonCreature(NPC_GILNEAN_MILITIA_BATTLE, pos, TEMPSUMMON_MANUAL_DESPAWN))
                _militia.push_back(militia->GetGUID());

        // MoveSmoothPath overwrites the first point with the mover's own position.
        std::vector<Position> path;
        path.push_back(me->GetPosition());
        path.insert(path.end(), GennSquarePath.begin(), GennSquarePath.end());

        me->SetSpeed(MOVE_RUN, GennRunSpeed);
        me->SetWalk(false);
        me->GetMotionMaster()->MoveSmoothPath(POINT_GENN_SQUARE, path.data(), path.size(), false);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (damage >= me->GetHealth())
            damage = uint32(me->GetHealth() - 1);
    }

    // He stays where the fight leaves him; Sylvanas is the only one he goes for.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->CombatStop(true);
        if (!_kneeling)
        {
            me->GetMotionMaster()->Clear(false);
            me->StopMoving();
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SYLVANAS_SCENE_STARTED:
                _scene = true;
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                break;
            case ACTION_SYLVANAS_LIAM_SHOT:
                _kneeling = true;
                me->RemoveAurasDueToSpell(SPELL_BANSHEE_QUEENS_WAIL);
                me->CombatStop(true);
                me->GetMotionMaster()->Clear(false);
                me->StopMoving();
                Talk(SAY_GENN_LIAM_NO);
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                _scheduler.Schedule(GennLeaveMs, [this](TaskContext /*context*/)
                {
                    for (ObjectGuid const& guid : _militia)
                        if (Creature* militia = ObjectAccessor::GetCreature(*me, guid))
                            militia->DespawnOrUnsummon();
                    me->DespawnOrUnsummon();
                });
                break;
            default:
                break;
        }
    }

    // At the square: act on it a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_GENN_SQUARE)
            return;

        _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
        {
            if (_kneeling)
                return;

            Talk(SAY_GENN_SYLVANAS);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            // Home stays at the summon spot otherwise, 95 yd off, past the attack leash.
            me->SetHomePosition(me->GetPosition());
            DoCastSelf(SPELL_GREYMANE_COMBAT_TRANSFORM, true);
            // Genn Vs Sylvanas finds her through its conditions.
            me->CastSpell((Unit*)nullptr, SPELL_GENN_VS_SYLVANAS, true);

            _scheduler.Schedule(GennEngageMs, [this](TaskContext /*context*/)
            {
                Creature* sylvanas = ObjectAccessor::GetCreature(*me, _sylvanasGuid);
                if (_scene || !sylvanas || !sylvanas->IsAlive())
                    return;

                me->SetHomePosition(me->GetPosition());
                me->SetReactState(REACT_AGGRESSIVE);
                AttackStart(sylvanas);
            });
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_scene || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _sylvanasGuid;
    std::vector<ObjectGuid> _militia;
    bool _scene = false;
    bool _kneeling = false;
};

struct npc_gilneas_battle_liam_sylvanas : public ScriptedAI
{
    npc_gilneas_battle_liam_sylvanas(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _sylvanasGuid = summoner->GetGUID();
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

        DoCastSelf(SPELL_BFGC_COMPLETE, true);

        // MoveSmoothPath overwrites the first point with the mover's own position.
        std::vector<Position> path;
        path.push_back(me->GetPosition());
        path.insert(path.end(), LiamSquarePath.begin(), LiamSquarePath.end());

        me->SetWalk(false);
        me->GetMotionMaster()->MoveSmoothPath(POINT_LIAM_SQUARE, path.data(), path.size(), false);
    }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id == DATA_GENN_SYLVANAS_SCENE)
            _gennGuid = guid;
    }

    // Each arrival informs from inside MotionMaster: act on it a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LIAM_SQUARE)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                Talk(SAY_LIAM_FATHER);
                RunToGenn();
            });
        else if (type == POINT_MOTION_TYPE && id == POINT_LIAM_BESIDE_GENN)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                WalkToSylvanas();
            });
        else if (type == POINT_MOTION_TYPE && id == POINT_LIAM_BEFORE_SYLVANAS)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                TellSylvanas();
            });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    // Just short of Genn, on the side Liam comes from.
    void RunToGenn()
    {
        Creature* sylvanas = ObjectAccessor::GetCreature(*me, _sylvanasGuid);
        Creature* genn = ObjectAccessor::GetCreature(*me, _gennGuid);
        if (!sylvanas || !genn || !genn->IsWithinDist2d(sylvanas, LiamGennNearSylvanasDist))
        {
            WalkToSylvanas();
            return;
        }

        float angle = genn->GetAngle(me);
        Position pos(genn->GetPositionX() + std::cos(angle) * LiamBesideGennDist,
            genn->GetPositionY() + std::sin(angle) * LiamBesideGennDist, genn->GetPositionZ());
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_LIAM_BESIDE_GENN, pos);
    }

    // Up to 3 yd from her, at a walk.
    void WalkToSylvanas()
    {
        Creature* sylvanas = ObjectAccessor::GetCreature(*me, _sylvanasGuid);
        if (!sylvanas)
            return;

        if (me->GetExactDist2d(sylvanas) <= LiamBeforeSylvanasDist + 1.0f)
        {
            TellSylvanas();
            return;
        }

        float angle = sylvanas->GetAngle(me);
        Position pos(sylvanas->GetPositionX() + std::cos(angle) * LiamBeforeSylvanasDist,
            sylvanas->GetPositionY() + std::sin(angle) * LiamBeforeSylvanasDist, sylvanas->GetPositionZ());
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_LIAM_BEFORE_SYLVANAS, pos);
    }

    void TellSylvanas()
    {
        if (Creature* sylvanas = ObjectAccessor::GetCreature(*me, _sylvanasGuid))
        {
            me->SetFacingToObject(sylvanas);
            if (sylvanas->IsAIEnabled)
                sylvanas->AI()->DoAction(ACTION_LIAM_BEFORE_SYLVANAS);
        }
    }

    TaskScheduler _scheduler;
    ObjectGuid _sylvanasGuid;
    ObjectGuid _gennGuid;
};

// 72384 - Despawn Forsaken: the banshees and the Forsaken Infantry round Sylvanas (its conditions) go;
// the infantry come back on their own timers.
class spell_gilneas_despawn_forsaken : public SpellScript
{
    PrepareSpellScript(spell_gilneas_despawn_forsaken);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Creature* target = GetHitCreature())
            target->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_despawn_forsaken::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 72349 - BFGC Complete: "Battle for Gilneas City Complete" follows the Gorerot step and the core does
// not hold a sequenced objective back, so a player who has not slain him is left out.
class spell_gilneas_bfgc_complete : public SpellScript
{
    PrepareSpellScript(spell_gilneas_bfgc_complete);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return player && !HasSlainGorerot(player);
        });
    }

    static bool HasSlainGorerot(Player const* player)
    {
        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_THE_BATTLE_FOR_GILNEAS_CITY);
        if (!quest)
            return true;

        for (QuestObjective const& objective : quest->GetObjectives())
            if (objective.Type == QUEST_OBJECTIVE_MONSTER && objective.ObjectID == NPC_GOREROT)
                return player->IsQuestObjectiveComplete(objective);
        return true;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gilneas_bfgc_complete::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

/*######
## Quest 24902 - The Hunt For Sylvanas: Tobias Mistmantle leads the player to the canal, phase 190
######*/

// Accepting the quest from Lorna Crowley 38611 makes her cast Forcecast Summon Tobias 72471 on the
// player, who casts Summon Tobias 72470 (180 s). Tobias appears on the cathedral steps beside her
// with a roar and "Let us go at once...", whispers the player to follow him and 12.5 s in leads the
// way east at 6 yd/s: down the steps and round to the canal, a leap over it, Tobias Jump 76678
// across the next one, a third leap, then along the court to the foot of the east stairs. There he
// casts HFS General Dummy Forcecast 72475, which has the player cast HFS General Dummy 72474 at the
// Forsaken General (its own SmartAI yells), answers it, climbs the stairs, walks the top of the
// wall west and leaps down into the water with "Quick! Hide in the water!". The Sylvanas scene
// starts from that landing.
// He stops whenever the player is more than 32 yd away and walks on once the player is within
// 30 yd; a leg that is due while the player is that far waits the same way.
enum TheHuntForSylvanas
{
    QUEST_THE_HUNT_FOR_SYLVANAS             = 24902,
    NPC_LORNA_CROWLEY_HUNT                  = 38611,
    NPC_TOBIAS_MISTMANTLE_HUNT              = 38507,

    SPELL_FORCECAST_SUMMON_TOBIAS           = 72471,
    SPELL_SUMMON_TOBIAS_HUNT                = 72470,
    SPELL_HFS_GENERAL_DUMMY_FORCECAST       = 72475,
    SPELL_TOBIAS_JUMP                       = 76678,

    SAY_TOBIAS_LET_US_GO                    = 0,
    SAY_TOBIAS_FOLLOW                       = 1,
    SAY_TOBIAS_NOT_BE_SEEN                  = 2,
    SAY_TOBIAS_DID_YOU_HEAR                 = 3,
    SAY_TOBIAS_HIDE_IN_THE_WATER            = 4,

    POINT_TOBIAS_HUNT_WALK                  = 1,
    POINT_TOBIAS_HUNT_LEAP                  = 2
};

enum TobiasHuntStage : uint8
{
    TOBIAS_STAGE_DOWN_THE_STEPS,    // walk to the canal
    TOBIAS_STAGE_FIRST_LEAP,
    TOBIAS_STAGE_TOBIAS_JUMP,       // 76678, destination from spell_target_position
    TOBIAS_STAGE_TO_SECOND_LEAP,
    TOBIAS_STAGE_SECOND_LEAP,
    TOBIAS_STAGE_TO_THE_STAIRS,
    TOBIAS_STAGE_UP_THE_STAIRS,
    TOBIAS_STAGE_INTO_THE_WATER,
    TOBIAS_STAGE_NONE
};

// The spell's own destination is 50 yd behind the player.
Position const TobiasHuntSummonPos          = { -1654.909f, 1603.089f, 23.214f, 4.0526f };

std::vector<Position> const TobiasDownTheStepsPath =
{
    { -1655.791f, 1604.160f, 23.128f },
    { -1657.541f, 1607.410f, 23.120f },
    { -1661.291f, 1610.160f, 21.128f },
    { -1663.291f, 1615.160f, 20.490f },
    { -1659.041f, 1620.910f, 20.490f },
    { -1650.291f, 1620.660f, 20.490f },
    { -1641.541f, 1617.910f, 20.409f },
    { -1629.172f, 1613.231f, 20.488f }
};
std::vector<Position> const TobiasToSecondLeapPath =
{
    { -1568.589f, 1623.524f, 20.496f },
    { -1562.839f, 1623.024f, 20.639f },
    { -1557.688f, 1622.509f, 20.729f }
};
std::vector<Position> const TobiasToTheStairsPath =
{
    { -1532.051f, 1612.030f, 20.486f },
    { -1523.491f, 1608.820f, 20.486f },
    { -1521.741f, 1608.320f, 20.486f },
    { -1501.179f, 1584.014f, 20.485f },
    { -1497.184f, 1579.778f, 20.485f },
    { -1490.689f, 1576.042f, 20.486f }
};
std::vector<Position> const TobiasUpTheStairsPath =
{
    { -1500.058f, 1577.252f, 20.485f },
    { -1503.558f, 1576.752f, 20.485f },
    { -1509.808f, 1578.752f, 23.108f },
    { -1511.808f, 1579.252f, 24.084f },
    { -1517.308f, 1580.752f, 25.950f },
    { -1521.643f, 1581.848f, 26.535f },
    { -1525.393f, 1582.848f, 26.538f },
    { -1529.393f, 1580.348f, 26.542f },
    { -1531.143f, 1579.348f, 26.543f },
    { -1538.393f, 1574.848f, 29.129f },
    { -1540.491f, 1573.471f, 29.206f },
    { -1545.516f, 1570.324f, 29.201f },
    { -1547.387f, 1569.220f, 29.201f },
    { -1553.137f, 1567.470f, 29.221f },
    { -1555.205f, 1566.943f, 29.201f },
    { -1556.910f, 1566.703f, 29.201f },
    { -1558.410f, 1566.703f, 29.201f },
    { -1560.910f, 1566.203f, 29.201f },
    { -1564.660f, 1562.203f, 29.201f },
    { -1565.215f, 1559.647f, 29.201f },
    { -1565.465f, 1557.147f, 29.201f },
    { -1565.715f, 1555.647f, 29.220f },
    { -1566.215f, 1552.647f, 29.222f },
    { -1567.323f, 1550.990f, 29.211f },
    { -1569.573f, 1548.490f, 29.201f },
    { -1571.573f, 1545.990f, 29.201f },
    { -1573.573f, 1543.990f, 29.208f },
    { -1578.323f, 1539.240f, 29.283f },
    { -1585.422f, 1532.222f, 29.283f },
    { -1586.651f, 1531.046f, 29.283f },
    { -1591.151f, 1529.046f, 29.283f },
    { -1594.290f, 1529.721f, 29.242f },
    { -1598.770f, 1531.303f, 29.233f },
    { -1603.020f, 1532.803f, 29.229f },
    { -1609.750f, 1535.884f, 29.219f }
};

// Leaps: landing spot (with the facing he turns to on landing, where he stops there), speed along
// the arc and the upward speed that gives its height (3.0, 2.9 and 0.5 yd).
Position const TobiasFirstLeapPos           = { -1589.100f, 1606.640f, 21.599f, 1.1345f };
float const TobiasFirstLeapSpeedXY          = 16.0f;
float const TobiasFirstLeapSpeedZ           = 10.76f;
Position const TobiasJumpLandingPos         = { -1578.490f, 1628.040f, 20.610f };
Position const TobiasSecondLeapPos          = { -1541.380f, 1615.750f, 20.486f };
float const TobiasSecondLeapSpeedXY         = 16.0f;
float const TobiasSecondLeapSpeedZ          = 10.65f;
Position const TobiasWaterPos               = { -1617.578f, 1531.641f, 26.234f, float(M_PI / 2) };
float const TobiasWaterLeapSpeedXY          = 24.0f;
float const TobiasWaterLeapSpeedZ           = 4.39f;

float const TobiasCanalFacing               = 6.0737f;
float const TobiasStairsFacing              = 1.4137f;
float const TobiasRunSpeed                  = 6.0f;
float const TobiasWaitDistance              = 32.0f;
float const TobiasResumeDistance            = 30.0f;
float const TobiasArrivalTolerance          = 2.0f;

Milliseconds const TobiasFirstLineMs(0);
Milliseconds const TobiasFollowWhisperMs(7000);
Milliseconds const TobiasSetOffMs(12500);
Milliseconds const TobiasArrivalLineMs(100);
Milliseconds const TobiasCanalWaitMs(6700);
Milliseconds const TobiasFirstLeapWaitMs(11000);
Milliseconds const TobiasGeneralForcecastMs(2100);
Milliseconds const TobiasDidYouHearMs(13000);
Milliseconds const TobiasStairsWaitMs(19000);
Milliseconds const TobiasPlayerCheckMs(500);
float const TobiasOldSummonSearchRange      = 100.0f;

// Sylvanas's meeting on the wall, below.
static void SummonCathedralMeeting(Player* player);

struct npc_gilneas_tobias_hunt : public ScriptedAI
{
    npc_gilneas_tobias_hunt(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();

        // One Tobias per player: one left over from an abandoned try goes.
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, NPC_TOBIAS_MISTMANTLE_HUNT, TobiasOldSummonSearchRange);
        for (Creature* other : others)
            if (other != me && other->GetOwnerGUID() == _playerGuid)
                other->DespawnOrUnsummon();

        // His route passes the Forsaken by the canal.
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetSpeed(MOVE_RUN, TobiasRunSpeed);
        me->SetWalk(false);

        _scheduler.Schedule(TobiasFirstLineMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_LET_US_GO, GetPlayer());
        });
        _scheduler.Schedule(TobiasFollowWhisperMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_FOLLOW, GetPlayer());
        });
        _scheduler.Schedule(TobiasSetOffMs, [this](TaskContext /*context*/)
        {
            StartStage(TOBIAS_STAGE_DOWN_THE_STEPS);
        });
        _scheduler.Schedule(TobiasPlayerCheckMs, [this](TaskContext context)
        {
            CheckPlayer();
            context.Repeat();
        });
    }

    // Arrival informs from inside MotionMaster, and a stopped or replaced leg informs too: only
    // note it here and check it in UpdateAI.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || !_moving || _paused)
            return;

        if (id == POINT_TOBIAS_HUNT_WALK || id == POINT_TOBIAS_HUNT_LEAP || id == EVENT_JUMP)
            _moveEnded = true;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_moveEnded)
            return;

        _moveEnded = false;
        if (!_moving || _paused)
            return;

        if (me->GetExactDist2d(_legEnd) > TobiasArrivalTolerance)
        {
            // Cut short without reaching the end: carry on from where he stands.
            if (_walking)
                ResumeWalk();
            else
                me->GetMotionMaster()->MoveJump(_legEnd.GetPositionX(), _legEnd.GetPositionY(), _legEnd.GetPositionZ(), 0.0f,
                    TobiasFirstLeapSpeedXY, TobiasFirstLeapSpeedZ, POINT_TOBIAS_HUNT_LEAP);
            return;
        }

        _moving = false;
        _walking = false;
        Arrived();
    }

private:
    Player* GetPlayer() const
    {
        return ObjectAccessor::GetPlayer(*me, _playerGuid);
    }

    void CheckPlayer()
    {
        Player* player = GetPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_HUNT_FOR_SYLVANAS) == QUEST_STATUS_NONE)
        {
            me->DespawnOrUnsummon();
            return;
        }

        float const dist = me->GetExactDist(player);
        if (_walking && !_paused && dist > TobiasWaitDistance)
        {
            _paused = true;
            me->StopMoving();
        }
        else if (_paused && dist <= TobiasResumeDistance)
        {
            _paused = false;
            ResumeWalk();
        }
        else if (_heldStage != TOBIAS_STAGE_NONE && dist <= TobiasResumeDistance)
        {
            TobiasHuntStage const stage = _heldStage;
            _heldStage = TOBIAS_STAGE_NONE;
            StartStage(stage);
        }
    }

    void StartStage(TobiasHuntStage stage)
    {
        _stage = stage;

        Player* player = GetPlayer();
        if (player && me->GetExactDist(player) > TobiasWaitDistance)
        {
            _heldStage = stage;
            return;
        }

        switch (stage)
        {
            case TOBIAS_STAGE_DOWN_THE_STEPS:
                StartWalk(TobiasDownTheStepsPath);
                break;
            case TOBIAS_STAGE_FIRST_LEAP:
                StartLeap(TobiasFirstLeapPos, TobiasFirstLeapSpeedXY, TobiasFirstLeapSpeedZ);
                break;
            case TOBIAS_STAGE_TOBIAS_JUMP:
                _legEnd = TobiasJumpLandingPos;
                _moving = true;
                me->CastSpell(nullptr, SPELL_TOBIAS_JUMP, true);
                break;
            case TOBIAS_STAGE_TO_SECOND_LEAP:
                StartWalk(TobiasToSecondLeapPath);
                break;
            case TOBIAS_STAGE_SECOND_LEAP:
                StartLeap(TobiasSecondLeapPos, TobiasSecondLeapSpeedXY, TobiasSecondLeapSpeedZ);
                break;
            case TOBIAS_STAGE_TO_THE_STAIRS:
                StartWalk(TobiasToTheStairsPath);
                break;
            case TOBIAS_STAGE_UP_THE_STAIRS:
                StartWalk(TobiasUpTheStairsPath);
                break;
            case TOBIAS_STAGE_INTO_THE_WATER:
                StartLeap(TobiasWaterPos, TobiasWaterLeapSpeedXY, TobiasWaterLeapSpeedZ);
                _scheduler.Schedule(TobiasArrivalLineMs, [this](TaskContext /*context*/)
                {
                    Talk(SAY_TOBIAS_HIDE_IN_THE_WATER, GetPlayer());
                });
                if (!_meetingSummoned)
                {
                    _meetingSummoned = true;
                    if (Player* player = GetPlayer())
                        SummonCathedralMeeting(player);
                }
                break;
            default:
                break;
        }
    }

    void Arrived()
    {
        switch (_stage)
        {
            case TOBIAS_STAGE_DOWN_THE_STEPS:
                me->SetFacingTo(TobiasCanalFacing);
                _scheduler.Schedule(TobiasArrivalLineMs, [this](TaskContext /*context*/)
                {
                    Talk(SAY_TOBIAS_NOT_BE_SEEN, GetPlayer());
                });
                _scheduler.Schedule(TobiasCanalWaitMs, [this](TaskContext /*context*/)
                {
                    StartStage(TOBIAS_STAGE_FIRST_LEAP);
                });
                break;
            case TOBIAS_STAGE_FIRST_LEAP:
                me->SetFacingTo(TobiasFirstLeapPos.GetOrientation());
                _scheduler.Schedule(TobiasFirstLeapWaitMs, [this](TaskContext /*context*/)
                {
                    StartStage(TOBIAS_STAGE_TOBIAS_JUMP);
                });
                break;
            case TOBIAS_STAGE_TOBIAS_JUMP:
                StartStage(TOBIAS_STAGE_TO_SECOND_LEAP);
                break;
            case TOBIAS_STAGE_TO_SECOND_LEAP:
                StartStage(TOBIAS_STAGE_SECOND_LEAP);
                break;
            case TOBIAS_STAGE_SECOND_LEAP:
                StartStage(TOBIAS_STAGE_TO_THE_STAIRS);
                break;
            case TOBIAS_STAGE_TO_THE_STAIRS:
                me->SetFacingTo(TobiasStairsFacing);
                _scheduler.Schedule(TobiasGeneralForcecastMs, [this](TaskContext /*context*/)
                {
                    // Its target is his master, the player.
                    me->CastSpell(nullptr, SPELL_HFS_GENERAL_DUMMY_FORCECAST, true);
                });
                _scheduler.Schedule(TobiasDidYouHearMs, [this](TaskContext /*context*/)
                {
                    Talk(SAY_TOBIAS_DID_YOU_HEAR, GetPlayer());
                });
                _scheduler.Schedule(TobiasStairsWaitMs, [this](TaskContext /*context*/)
                {
                    StartStage(TOBIAS_STAGE_UP_THE_STAIRS);
                });
                break;
            case TOBIAS_STAGE_UP_THE_STAIRS:
                StartStage(TOBIAS_STAGE_INTO_THE_WATER);
                break;
            case TOBIAS_STAGE_INTO_THE_WATER:
                me->SetFacingTo(TobiasWaterPos.GetOrientation());
                _stage = TOBIAS_STAGE_NONE;
                break;
            default:
                break;
        }
    }

    void StartWalk(std::vector<Position> const& nodes)
    {
        _leg.clear();
        _leg.push_back(me->GetPosition());
        _leg.insert(_leg.end(), nodes.begin(), nodes.end());
        _legEnd = nodes.back();
        _moving = true;
        _walking = true;
        LaunchWalk(nodes.begin(), nodes.end());
    }

    void StartLeap(Position const& dest, float speedXY, float speedZ)
    {
        _legEnd = dest;
        _moving = true;
        me->GetMotionMaster()->MoveJump(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), 0.0f,
            speedXY, speedZ, POINT_TOBIAS_HUNT_LEAP);
    }

    // Walk on from the far end of the stretch of the leg he stands on.
    void ResumeWalk()
    {
        size_t next = _leg.size() - 1;
        float best = std::numeric_limits<float>::max();
        for (size_t i = 0; i + 1 < _leg.size(); ++i)
        {
            float const dist = DistToSegment2d(_leg[i], _leg[i + 1]);
            if (dist < best)
            {
                best = dist;
                next = i + 1;
            }
        }

        // A zero-length first step makes a broken spline.
        while (next < _leg.size() && me->GetExactDist2d(_leg[next]) < 0.5f)
            ++next;

        if (next >= _leg.size())
        {
            _moveEnded = true;
            return;
        }

        LaunchWalk(_leg.begin() + next, _leg.end());
    }

    void LaunchWalk(std::vector<Position>::const_iterator first, std::vector<Position>::const_iterator last)
    {
        // MoveSmoothPath overwrites the first point with the mover's own position.
        std::vector<Position> path;
        path.push_back(me->GetPosition());
        path.insert(path.end(), first, last);

        me->SetWalk(false);
        me->GetMotionMaster()->MoveSmoothPath(POINT_TOBIAS_HUNT_WALK, path.data(), path.size(), false);
    }

    float DistToSegment2d(Position const& a, Position const& b) const
    {
        float const dx = b.GetPositionX() - a.GetPositionX();
        float const dy = b.GetPositionY() - a.GetPositionY();
        float const len2 = dx * dx + dy * dy;
        float t = 0.0f;
        if (len2 > 0.0f)
            t = std::min(1.0f, std::max(0.0f, ((me->GetPositionX() - a.GetPositionX()) * dx + (me->GetPositionY() - a.GetPositionY()) * dy) / len2));

        return std::hypot(a.GetPositionX() + dx * t - me->GetPositionX(), a.GetPositionY() + dy * t - me->GetPositionY());
    }

    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
    std::vector<Position> _leg;
    Position _legEnd;
    TobiasHuntStage _stage = TOBIAS_STAGE_NONE;
    TobiasHuntStage _heldStage = TOBIAS_STAGE_NONE;
    bool _moving = false;
    bool _walking = false;
    bool _paused = false;
    bool _moveEnded = false;
    bool _meetingSummoned = false;
};

// 72470 - Summon Tobias
class spell_gilneas_summon_tobias_hunt : public SpellScript
{
    PrepareSpellScript(spell_gilneas_summon_tobias_hunt);

    void SetDest(SpellDestination& dest)
    {
        dest.Relocate(TobiasHuntSummonPos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_gilneas_summon_tobias_hunt::SetDest, EFFECT_0, TARGET_DEST_DEST_BACK);
    }
};

class player_gilneas_hunt_tobias : public PlayerScript
{
public:
    player_gilneas_hunt_tobias() : PlayerScript("player_gilneas_hunt_tobias") { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_HUNT_FOR_SYLVANAS)
            return;

        // Lorna's forcecast has the player cast the summon; without her in reach, cast it directly.
        if (Creature* lorna = player->FindNearestCreature(NPC_LORNA_CROWLEY_HUNT, 40.0f))
            lorna->CastSpell(player, SPELL_FORCECAST_SUMMON_TOBIAS, true);
        else
            player->CastSpell(player, SPELL_SUMMON_TOBIAS_HUNT, true);
    }
};

/*######
## Quest 24902 - The Hunt For Sylvanas: Sylvanas meets General Warhowl on the cathedral wall
######*/

// As Tobias leaps into the water, Lady Sylvanas Windrunner 38530, General Warhowl 38533 and High
// Executor Crenshaw 38537 appear at the top of the east stairs as the player's own summons: nobody
// else sees or hears them. They walk south-west along the wall at 2.5 yd/s, Crenshaw setting off
// 2.4 s after the other two, and stop near the west end: Sylvanas at its end facing 46 degrees,
// Warhowl and Crenshaw before her.
// +21.7 s Warhowl: Garrosh fears he will have to carry out the invasion himself (talk emote)
// +30.6 s Sylvanas: a minor setback (talk emote)
// +40.8 s Warhowl: Garrosh has forbidden the Plague (no emote)
// +51.2 s Sylvanas: production has ceased
// +69.3 s Warhowl: he will deliver his report (salute); +72.9 s he walks back to the stairs
// +73.5 s Sylvanas: "Go with honor, General."
// +78.1 s Crenshaw steps up to her; +79.7 s asks whether to stop the Plague (salute)
// +89.7 s Sylvanas: of course they are deploying it. This completes the quest for the player,
//         wherever the player is, and she walks back to the stairs.
// +104.1 s Crenshaw: "As you wish!" (salute); +105.7 s he walks back along the wall.
// Each is gone on reaching the end of the walk back.
enum CathedralMeeting
{
    NPC_SYLVANAS_HUNT                       = 38530,
    NPC_GENERAL_WARHOWL                     = 38533,
    NPC_HIGH_EXECUTOR_CRENSHAW              = 38537,

    SAY_WARHOWL_LOSING_CONTROL              = 0,
    SAY_WARHOWL_THE_PLAGUE                  = 1,
    SAY_WARHOWL_BY_YOUR_LEAVE               = 2,
    SAY_SYLVANAS_MINOR_SETBACK              = 0,
    SAY_SYLVANAS_WATCH_YOUR_TONE            = 1,
    SAY_SYLVANAS_GO_WITH_HONOR              = 2,
    SAY_SYLVANAS_DEPLOYING_THE_PLAGUE       = 3,
    SAY_CRENSHAW_MY_LADY                    = 0,
    SAY_CRENSHAW_AS_YOU_WISH                = 1,

    POINT_MEETING_POST                      = 1,
    POINT_MEETING_LEAVE                     = 2
};

Position const WarhowlMeetingSummonPos      = { -1565.299f, 1556.535f, 29.368f, 5.5029f };
Position const SylvanasMeetingSummonPos     = { -1566.795f, 1555.300f, 29.368f, 0.8203f };
Position const CrenshawMeetingSummonPos     = { -1566.795f, 1555.300f, 29.368f, 0.8203f };

// From the stairs round the east side of the landing and along the wall.
std::vector<Position> const WarhowlMeetingPostPath =
{
    { -1562.740f, 1554.002f, 29.219f },
    { -1560.335f, 1551.638f, 29.208f },
    { -1561.585f, 1550.888f, 29.208f },
    { -1563.517f, 1549.988f, 29.222f },
    { -1565.322f, 1549.400f, 29.217f },
    { -1568.322f, 1547.150f, 29.217f },
    { -1570.322f, 1544.900f, 29.217f },
    { -1573.450f, 1541.920f, 29.204f },
    { -1575.043f, 1540.403f, 29.215f },
    { -1577.793f, 1537.653f, 29.215f },
    { -1583.543f, 1531.903f, 29.215f },
    { -1584.293f, 1531.153f, 29.215f },
    { -1587.758f, 1527.746f, 29.220f },
    { -1590.526f, 1525.013f, 29.225f },
    { -1594.276f, 1526.513f, 29.225f },
    { -1594.793f, 1526.280f, 29.231f }
};
std::vector<Position> const WarhowlMeetingLeavePath =
{
    { -1586.271f, 1533.021f, 29.218f },
    { -1585.271f, 1533.771f, 29.218f },
    { -1578.521f, 1538.771f, 29.218f },
    { -1576.515f, 1540.499f, 29.207f },
    { -1574.081f, 1542.622f, 29.215f },
    { -1570.831f, 1545.622f, 29.215f },
    { -1568.831f, 1547.872f, 29.215f },
    { -1566.831f, 1550.122f, 29.215f },
    { -1564.699f, 1552.397f, 29.198f },
    { -1565.699f, 1555.647f, 29.198f },
    { -1565.949f, 1556.647f, 29.198f },
    { -1566.699f, 1558.647f, 29.198f },
    { -1566.941f, 1559.930f, 29.179f }
};
std::vector<Position> const SylvanasMeetingPostPath =
{
    { -1567.298f, 1554.074f, 29.213f },
    { -1567.474f, 1551.726f, 29.229f },
    { -1569.486f, 1548.456f, 29.207f },
    { -1571.736f, 1546.456f, 29.207f },
    { -1572.736f, 1545.206f, 29.207f },
    { -1575.168f, 1543.091f, 29.205f },
    { -1576.253f, 1542.065f, 29.208f },
    { -1579.129f, 1540.088f, 29.209f },
    { -1581.370f, 1538.608f, 29.216f },
    { -1584.370f, 1536.858f, 29.216f },
    { -1586.700f, 1535.151f, 29.218f },
    { -1589.183f, 1533.621f, 29.221f },
    { -1592.366f, 1531.028f, 29.223f },
    { -1594.117f, 1529.595f, 29.229f },
    { -1599.867f, 1525.345f, 29.229f },
    { -1603.868f, 1522.163f, 29.234f }
};
std::vector<Position> const SylvanasMeetingLeavePath =
{
    { -1599.771f, 1524.930f, 29.227f },
    { -1592.271f, 1529.930f, 29.227f },
    { -1589.037f, 1532.347f, 29.215f },
    { -1586.287f, 1534.597f, 29.215f },
    { -1579.287f, 1539.847f, 29.215f },
    { -1575.520f, 1542.881f, 29.203f },
    { -1573.020f, 1544.881f, 29.203f },
    { -1570.782f, 1546.851f, 29.198f },
    { -1569.039f, 1548.410f, 29.201f },
    { -1568.289f, 1549.160f, 29.201f },
    { -1567.539f, 1551.160f, 29.201f },
    { -1565.797f, 1555.969f, 29.204f }
};
std::vector<Position> const CrenshawMeetingPostPath =
{
    { -1567.511f, 1553.954f, 29.213f },
    { -1567.511f, 1551.704f, 29.213f },
    { -1567.261f, 1550.704f, 29.210f },
    { -1569.261f, 1548.454f, 29.205f },
    { -1571.307f, 1545.744f, 29.205f },
    { -1572.307f, 1544.494f, 29.205f },
    { -1574.057f, 1542.744f, 29.205f },
    { -1577.939f, 1538.834f, 29.213f },
    { -1580.363f, 1536.336f, 29.221f },
    { -1583.863f, 1531.586f, 29.221f },
    { -1589.170f, 1524.659f, 29.224f },
    { -1591.024f, 1522.166f, 29.228f },
    { -1592.879f, 1521.672f, 29.231f }
};
// The step up to Sylvanas before he speaks.
std::vector<Position> const CrenshawMeetingStepPath =
{
    { -1595.350f, 1521.691f, 29.233f },
    { -1596.321f, 1521.710f, 29.236f }
};
std::vector<Position> const CrenshawMeetingLeavePath =
{
    { -1595.207f, 1522.927f, 29.224f },
    { -1585.457f, 1531.677f, 29.224f },
    { -1583.768f, 1533.231f, 29.216f },
    { -1580.433f, 1536.351f, 29.207f },
    { -1578.183f, 1538.601f, 29.207f },
    { -1573.933f, 1543.101f, 29.207f },
    { -1572.097f, 1544.972f, 29.199f }
};

float const MeetingWalkSpeed                = 2.5f;
float const SylvanasMeetingFacing           = 0.8029f;
float const MeetingArrivalTolerance         = 2.0f;

Milliseconds const MeetingPlayerCheckMs(1000);
// Gone this long after setting off back if the walk never reports its end.
Milliseconds const MeetingLeaveBackstopMs(30000);

Milliseconds const WarhowlLosingControlMs(21700);
Milliseconds const WarhowlThePlagueMs(40800);
Milliseconds const WarhowlByYourLeaveMs(69300);
Milliseconds const WarhowlLeaveMs(72900);
Milliseconds const SylvanasMinorSetbackMs(30600);
Milliseconds const SylvanasWatchYourToneMs(51200);
Milliseconds const SylvanasGoWithHonorMs(73500);
Milliseconds const SylvanasDeployingThePlagueMs(89700);
Milliseconds const CrenshawSetOffMs(2400);
Milliseconds const CrenshawStepMs(78100);
Milliseconds const CrenshawMyLadyMs(79700);
Milliseconds const CrenshawAsYouWishMs(104100);
Milliseconds const CrenshawLeaveMs(105700);

// What the three share: private to the player who summoned them, out of every fight, and gone with
// that player or once the quest is dropped.
struct npc_gilneas_hunt_meeting : public ScriptedAI
{
    npc_gilneas_hunt_meeting(Creature* creature) : ScriptedAI(creature)
    {
        // Through the Creature*: TempSummon's copy of the flag is never read. The AI is built
        // inside AddToWorld, before the first create goes out.
        if (me->IsSummon())
            me->SetVisibleBySummonerOnly(true);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();

        // The scene runs on even when the player is too far off to keep its cells updated.
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetSpeed(MOVE_WALK, MeetingWalkSpeed);
        me->SetWalk(true);

        _scheduler.Schedule(MeetingPlayerCheckMs, [this](TaskContext context)
        {
            Player* player = GetPlayer();
            if (!player || player->GetQuestStatus(QUEST_THE_HUNT_FOR_SYLVANAS) == QUEST_STATUS_NONE)
            {
                me->DespawnOrUnsummon();
                return;
            }
            context.Repeat();
        });

        ScheduleScene();
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }

    // Arrival informs from inside MotionMaster: only note it here.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == _walkPoint)
            _walkEnded = true;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_walkEnded)
            return;

        _walkEnded = false;
        if (me->GetExactDist2d(_walkEnd) > MeetingArrivalTolerance)
            return;

        uint32 const pointId = _walkPoint;
        _walkPoint = 0;
        if (pointId == POINT_MEETING_LEAVE)
            me->DespawnOrUnsummon();
        else
            ArrivedAtPost();
    }

protected:
    virtual void ScheduleScene() = 0;
    virtual void ArrivedAtPost() { }

    Player* GetPlayer() const
    {
        return ObjectAccessor::GetPlayer(*me, _playerGuid);
    }

    void Say(uint8 group)
    {
        Talk(group, GetPlayer());
    }

    void Walk(uint32 pointId, std::vector<Position> const& nodes)
    {
        // MoveSmoothPath overwrites the first point with the mover's own position.
        std::vector<Position> path;
        path.push_back(me->GetPosition());
        path.insert(path.end(), nodes.begin(), nodes.end());

        _walkPoint = pointId;
        _walkEnd = nodes.back();
        _walkEnded = false;
        me->SetWalk(true);
        me->GetMotionMaster()->MoveSmoothPath(pointId, path.data(), path.size(), true);

        if (pointId == POINT_MEETING_LEAVE)
            _scheduler.Schedule(MeetingLeaveBackstopMs, [this](TaskContext /*context*/)
            {
                me->DespawnOrUnsummon();
            });
    }

    TaskScheduler _scheduler;

private:
    ObjectGuid _playerGuid;
    Position _walkEnd;
    uint32 _walkPoint = 0;
    bool _walkEnded = false;
};

struct npc_gilneas_hunt_general_warhowl : public npc_gilneas_hunt_meeting
{
    npc_gilneas_hunt_general_warhowl(Creature* creature) : npc_gilneas_hunt_meeting(creature) { }

    void ScheduleScene() override
    {
        Walk(POINT_MEETING_POST, WarhowlMeetingPostPath);

        _scheduler.Schedule(WarhowlLosingControlMs, [this](TaskContext /*context*/)
        {
            Say(SAY_WARHOWL_LOSING_CONTROL);
        });
        _scheduler.Schedule(WarhowlThePlagueMs, [this](TaskContext /*context*/)
        {
            Say(SAY_WARHOWL_THE_PLAGUE);
        });
        _scheduler.Schedule(WarhowlByYourLeaveMs, [this](TaskContext /*context*/)
        {
            Say(SAY_WARHOWL_BY_YOUR_LEAVE);
        });
        _scheduler.Schedule(WarhowlLeaveMs, [this](TaskContext /*context*/)
        {
            Walk(POINT_MEETING_LEAVE, WarhowlMeetingLeavePath);
        });
    }
};

struct npc_gilneas_hunt_sylvanas : public npc_gilneas_hunt_meeting
{
    npc_gilneas_hunt_sylvanas(Creature* creature) : npc_gilneas_hunt_meeting(creature) { }

    void ScheduleScene() override
    {
        Walk(POINT_MEETING_POST, SylvanasMeetingPostPath);

        _scheduler.Schedule(SylvanasMinorSetbackMs, [this](TaskContext /*context*/)
        {
            Say(SAY_SYLVANAS_MINOR_SETBACK);
        });
        _scheduler.Schedule(SylvanasWatchYourToneMs, [this](TaskContext /*context*/)
        {
            Say(SAY_SYLVANAS_WATCH_YOUR_TONE);
        });
        _scheduler.Schedule(SylvanasGoWithHonorMs, [this](TaskContext /*context*/)
        {
            Say(SAY_SYLVANAS_GO_WITH_HONOR);
        });
        _scheduler.Schedule(SylvanasDeployingThePlagueMs, [this](TaskContext /*context*/)
        {
            Say(SAY_SYLVANAS_DEPLOYING_THE_PLAGUE);
            if (Player* player = GetPlayer())
                player->AreaExploredOrEventHappens(QUEST_THE_HUNT_FOR_SYLVANAS);
            Walk(POINT_MEETING_LEAVE, SylvanasMeetingLeavePath);
        });
    }

    void ArrivedAtPost() override
    {
        me->SetFacingTo(SylvanasMeetingFacing);
    }
};

struct npc_gilneas_hunt_high_executor_crenshaw : public npc_gilneas_hunt_meeting
{
    npc_gilneas_hunt_high_executor_crenshaw(Creature* creature) : npc_gilneas_hunt_meeting(creature) { }

    void ScheduleScene() override
    {
        _scheduler.Schedule(CrenshawSetOffMs, [this](TaskContext /*context*/)
        {
            Walk(POINT_MEETING_POST, CrenshawMeetingPostPath);
        });
        _scheduler.Schedule(CrenshawStepMs, [this](TaskContext /*context*/)
        {
            Walk(POINT_MEETING_POST, CrenshawMeetingStepPath);
        });
        _scheduler.Schedule(CrenshawMyLadyMs, [this](TaskContext /*context*/)
        {
            Say(SAY_CRENSHAW_MY_LADY);
        });
        _scheduler.Schedule(CrenshawAsYouWishMs, [this](TaskContext /*context*/)
        {
            Say(SAY_CRENSHAW_AS_YOU_WISH);
        });
        _scheduler.Schedule(CrenshawLeaveMs, [this](TaskContext /*context*/)
        {
            Walk(POINT_MEETING_LEAVE, CrenshawMeetingLeavePath);
        });
    }
};

static void SummonCathedralMeeting(Player* player)
{
    player->SummonCreature(NPC_SYLVANAS_HUNT, SylvanasMeetingSummonPos, TEMPSUMMON_TIMED_DESPAWN, 600000);
    player->SummonCreature(NPC_GENERAL_WARHOWL, WarhowlMeetingSummonPos, TEMPSUMMON_TIMED_DESPAWN, 600000);
    player->SummonCreature(NPC_HIGH_EXECUTOR_CRENSHAW, CrenshawMeetingSummonPos, TEMPSUMMON_TIMED_DESPAWN, 600000);
}

/*######
## Quest 24920 - Slowing the Inevitable: the Captured Riding Bat, phase 188
######*/

// Clicking the Captured Riding Bat 38615 by Liam's body has the player cast Captured Riding Bat 72472,
// which summons a bat of their own (38540) and seats them on it. 2.6 s later it flies east out of the
// city at 19.5 yd/s, out over the plague fields and once round them, then circles them on a closed lap
// of 78.6 s until the rider casts Fly Back. From the bar the rider drops Iron Bombs 72246 (72247 hits
// the Forsaken in 12 yd through its conditions) and casts Fly Back 72849: the bat climbs 80 yd straight
// up at 30 yd/s, a second later flies back to the cathedral square at 24 yd/s, sets the rider down
// there and is gone. The seat cannot be left at will; Fly Back is the way off.
enum SlowingTheInevitable
{
    SPELL_RIDING_BAT_FLY_BACK           = 72849,
    SPELL_RIDING_BAT_EJECT_ALL          = 68576,

    ACTION_RIDING_BAT_FLY_BACK          = 1
};

enum RidingBatStage : uint8
{
    RIDING_BAT_WAITING,
    RIDING_BAT_OUTBOUND,
    RIDING_BAT_FIRST_LAP,
    RIDING_BAT_CIRCLING,
    RIDING_BAT_CLIMBING,
    RIDING_BAT_AT_TOP,
    RIDING_BAT_RETURNING,
    RIDING_BAT_LANDED
};

// Where the rider sits on the bat's back; the seat table alone puts them inside it.
Position const RidingBatSeat = { 0.2353f, 0.0f, 1.55207f };
Milliseconds const RidingBatDepartMs(2600);
float const RidingBatSpeed = 19.5f;
float const RidingBatClimbHeight = 80.0f;
float const RidingBatClimbSpeed = 30.0f;
Milliseconds const RidingBatTopPauseMs(1000);
float const RidingBatReturnSpeed = 24.0f;
uint32 const RidingBatGoneMs = 1600;

// From the cathedral square east to the plague fields.
std::array<Position, 7> const RidingBatOutboundPath = { {
    { -1663.2500f, 1621.8785f, 25.961681f },
    { -1637.6250f, 1617.2413f, 33.156124f },
    { -1595.7709f, 1606.1719f, 44.072815f },
    { -1545.9305f, 1598.3073f, 44.072815f },
    { -1448.4827f, 1587.6598f, 44.072815f },
    { -1395.7257f, 1615.5435f, 44.072815f },
    { -1319.3108f, 1680.9584f, 44.072815f }
} };

// The lap over the plague fields. The first time round it is flown from the end of the way out; after
// that the last node closes back onto the first.
std::array<Position, 20> const RidingBatLap = { {
    { -1241.3247f, 1747.7673f, 53.762516f },
    { -1186.8142f, 1708.9358f, 53.762516f },
    { -1107.8716f, 1646.1771f, 53.762516f },
    { -1056.3351f, 1608.7830f, 53.762516f },
    {  -984.1858f, 1623.4115f, 64.901405f },
    {  -960.5712f, 1668.0521f, 69.845880f },
    {  -919.2639f, 1708.5435f, 90.706980f },
    {  -859.6215f, 1700.1927f, 90.706980f },
    {  -864.6215f, 1626.0486f, 90.706980f },
    {  -887.0070f, 1510.6216f, 90.706980f },
    {  -950.3247f, 1506.3091f, 82.345860f },
    { -1025.2448f, 1428.9288f, 74.512460f },
    { -1077.8195f, 1401.0052f, 58.456898f },
    { -1143.0608f, 1407.3785f, 51.040220f },
    { -1197.0416f, 1471.4827f, 47.345768f },
    { -1269.9913f, 1510.7257f, 47.345768f },
    { -1352.6180f, 1566.7344f, 47.345768f },
    { -1379.9115f, 1681.1302f, 47.345768f },
    { -1304.0209f, 1763.3455f, 54.040237f },
    { -1277.7882f, 1762.7223f, 55.956924f }
} };

// From wherever the climb ends, back to the cathedral square; it ends 2 yd above the ground.
std::array<Position, 9> const RidingBatReturnPath = { {
    { -1304.2361f, 1650.3646f, 64.760840f },
    { -1410.2935f, 1638.5798f, 37.385273f },
    { -1491.4410f, 1632.9705f, 32.079704f },
    { -1578.6077f, 1633.1077f, 32.079704f },
    { -1621.2517f, 1625.7865f, 29.663027f },
    { -1637.1146f, 1616.4635f, 28.718570f },
    { -1657.5747f, 1619.9254f, 25.357492f },
    { -1665.6702f, 1630.5209f, 25.357492f },
    { -1667.7274f, 1662.4740f, 22.607485f }
} };

// NullCreatureAI keeps this AI while the rider charms the bat (CreatureAI::OnCharmed would hand it
// to PossessedAI). Every leg is a flying spline sent uncompressed (the lap spans ~500 yd), and each
// arrival is watched in UpdateAI.
struct npc_gilneas_captured_riding_bat : public NullCreatureAI
{
    npc_gilneas_captured_riding_bat(Creature* creature) : NullCreatureAI(creature)
    {
        SetFlying();
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
            return;

        if (!apply)
        {
            // Set down, or gone some other way (logout, teleport): the bat goes with the rider.
            _scheduler.CancelAll();
            _stage = RIDING_BAT_LANDED;
            me->DespawnOrUnsummon(RidingBatGoneMs);
            return;
        }

        if (!_riderGuid.IsEmpty())
            return;

        _riderGuid = passenger->GetGUID();
        SetFlying();

        // Replaces the join event's spline to the seat table's offset.
        passenger->m_movementInfo.transport.pos.Relocate(RidingBatSeat.GetPositionX(), RidingBatSeat.GetPositionY(),
            RidingBatSeat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(RidingBatSeat.GetPositionX(), RidingBatSeat.GetPositionY(), RidingBatSeat.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        init.Launch();

        // Held until it sets off, or the rider could walk it about.
        me->SetControlled(true, UNIT_STATE_ROOT);
        _scheduler.Schedule(RidingBatDepartMs, [this](TaskContext /*context*/)
        {
            me->SetControlled(false, UNIT_STATE_ROOT);
            _stage = RIDING_BAT_OUTBOUND;
            Fly(RidingBatOutboundPath.data(), RidingBatOutboundPath.size(), RidingBatSpeed, false);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_RIDING_BAT_FLY_BACK || _stage > RIDING_BAT_CIRCLING || _riderGuid.IsEmpty())
            return;

        if (_stage == RIDING_BAT_WAITING)
        {
            _scheduler.CancelAll();
            me->SetControlled(false, UNIT_STATE_ROOT);
        }

        // Straight up from where it is, then a short pause before the way back.
        _stage = RIDING_BAT_CLIMBING;
        Movement::MoveSplineInit init(me);
        init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + RidingBatClimbHeight, false, true);
        init.SetFly();
        init.SetVelocity(RidingBatClimbSpeed);
        init.Launch();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!me->movespline->Finalized())
            return;

        switch (_stage)
        {
            case RIDING_BAT_OUTBOUND:
                _stage = RIDING_BAT_FIRST_LAP;
                Fly(RidingBatLap.data(), RidingBatLap.size(), RidingBatSpeed, false);
                break;
            case RIDING_BAT_FIRST_LAP:
                // Launch puts the bat's own position, the last node, ahead of the rest as the start,
                // so the cycle closes from the last node onto the first.
                _stage = RIDING_BAT_CIRCLING;
                Fly(RidingBatLap.data(), RidingBatLap.size() - 1, RidingBatSpeed, true);
                break;
            case RIDING_BAT_CLIMBING:
                _stage = RIDING_BAT_AT_TOP;
                _scheduler.Schedule(RidingBatTopPauseMs, [this](TaskContext /*context*/)
                {
                    _stage = RIDING_BAT_RETURNING;
                    Fly(RidingBatReturnPath.data(), RidingBatReturnPath.size(), RidingBatReturnSpeed, false);
                });
                break;
            case RIDING_BAT_RETURNING:
                // PassengerBoarded takes it from here as the rider gets off.
                _stage = RIDING_BAT_LANDED;
                DoCastSelf(SPELL_RIDING_BAT_EJECT_ALL, true);
                break;
            default:
                break;
        }
    }

private:
    // Flying from the start: the create shows it airborne, and it stays up the moment it is set down.
    void SetFlying()
    {
        me->SetDisableGravity(true);
        me->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
    }

    void Fly(Position const* nodes, size_t count, float speed, bool cyclic)
    {
        Movement::MoveSplineInit init(me);
        // Launch overwrites the first point with the bat's own position.
        init.Path().emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (size_t i = 0; i < count; ++i)
            init.Path().emplace_back(nodes[i].GetPositionX(), nodes[i].GetPositionY(), nodes[i].GetPositionZ());
        init.SetFly();
        init.SetSmooth();
        init.SetUncompressed();
        if (cyclic)
            init.SetCyclic();
        init.SetVelocity(speed);
        init.Launch();
    }

    TaskScheduler _scheduler;
    ObjectGuid _riderGuid;
    RidingBatStage _stage = RIDING_BAT_WAITING;
};

// 72849 - Fly Back
class spell_gilneas_riding_bat_fly_back : public SpellScript
{
    PrepareSpellScript(spell_gilneas_riding_bat_fly_back);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* bat = GetHitCreature();
        if (bat && bat->IsAIEnabled)
            bat->AI()->DoAction(ACTION_RIDING_BAT_FLY_BACK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_riding_bat_fly_back::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

/*######
## Quest 24920 - Slowing the Inevitable: the Forsaken Catapults hurling plague at the city, phase 188
######*/

// Fifteen of the Forsaken Catapults 38287 on the west edge of the plague fields hurl plague barrels
// at Gilneas City: a 2 s Plague Barrel Launch (71526 on six of them, 71804 on the rest; the two
// differ only in id) every 3.6-8.5 s, without turning, onto one of 40 fixed points in the city.
// Each throws only at the points 60-150 yd away within 35 degrees of the way it faces. The other
// catapults, the eight that patrol among them, never throw.
// The AI is passive: a bombed catapult does not turn on anyone, it keeps throwing (or walking).
enum ForsakenCatapults
{
    SPELL_PLAGUE_BARREL_LAUNCH_A        = 71526,
    SPELL_PLAGUE_BARREL_LAUNCH_B        = 71804
};

std::unordered_map<ObjectGuid::LowType, uint32> const PlagueCatapultSpells =
{
    { 803352, SPELL_PLAGUE_BARREL_LAUNCH_A }, { 803361, SPELL_PLAGUE_BARREL_LAUNCH_A },
    { 803384, SPELL_PLAGUE_BARREL_LAUNCH_A }, { 803812, SPELL_PLAGUE_BARREL_LAUNCH_A },
    { 803845, SPELL_PLAGUE_BARREL_LAUNCH_A }, { 803848, SPELL_PLAGUE_BARREL_LAUNCH_A },
    { 803304, SPELL_PLAGUE_BARREL_LAUNCH_B }, { 803320, SPELL_PLAGUE_BARREL_LAUNCH_B },
    { 803337, SPELL_PLAGUE_BARREL_LAUNCH_B }, { 803343, SPELL_PLAGUE_BARREL_LAUNCH_B },
    { 803354, SPELL_PLAGUE_BARREL_LAUNCH_B }, { 803363, SPELL_PLAGUE_BARREL_LAUNCH_B },
    { 803801, SPELL_PLAGUE_BARREL_LAUNCH_B }, { 803802, SPELL_PLAGUE_BARREL_LAUNCH_B },
    { 803807, SPELL_PLAGUE_BARREL_LAUNCH_B }
};

uint32 const PlagueCatapultFirstMaxMs   = 8500;
uint32 const PlagueCatapultMinMs        = 3600;
uint32 const PlagueCatapultMaxMs        = 8500;
float const PlagueBarrelMinDist         = 60.0f;
float const PlagueBarrelMaxDist         = 150.0f;
float const PlagueBarrelHalfArc         = float(M_PI) * 35.0f / 180.0f;

std::array<Position, 40> const PlagueBarrelTargets = { {
    { -1416.9479f, 1630.8091f, 20.750320f },
    { -1410.1320f, 1612.7535f, 20.748743f },
    { -1403.9271f, 1648.6580f, 20.751266f },
    { -1400.8438f, 1564.9166f, 20.674310f },
    { -1399.1823f, 1588.7916f, 20.751139f },
    { -1398.1024f, 1637.9010f, 19.374134f },
    { -1397.9098f, 1485.2170f, 31.834724f },
    { -1397.5851f, 1737.5990f, 33.061380f },
    { -1395.7048f, 1539.2952f, 20.751703f },
    { -1393.0817f, 1609.8820f, 20.744328f },
    { -1392.2048f, 1619.3264f, -0.944207f },
    { -1389.8959f, 1723.8473f, 14.735435f },
    { -1389.4062f, 1698.8091f, 15.998345f },
    { -1388.0625f, 1704.8785f, 33.085420f },
    { -1387.5192f, 1578.8351f, 20.749111f },
    { -1386.7952f, 1648.4670f, 11.290732f },
    { -1385.4827f, 1552.6163f, 20.731640f },
    { -1384.7639f, 1599.4740f, 7.565192f },
    { -1384.1024f, 1510.8281f, 20.757770f },
    { -1382.4791f, 1472.0452f, 36.649178f },
    { -1380.0000f, 1582.0834f, 5.201348f },
    { -1379.5382f, 1530.6598f, 20.747690f },
    { -1378.6041f, 1683.5469f, 0.014713f },
    { -1377.6285f, 1457.1198f, 59.486010f },
    { -1376.3733f, 1564.7587f, 8.171156f },
    { -1373.9080f, 1712.5677f, 27.159407f },
    { -1370.9791f, 1641.1598f, 0.161117f },
    { -1370.0122f, 1541.3177f, 4.489571f },
    { -1370.0035f, 1431.5173f, 35.555916f },
    { -1365.6719f, 1517.9445f, 0.283070f },
    { -1365.0087f, 1598.7014f, 0.015951f },
    { -1364.3229f, 1475.7361f, 18.356280f },
    { -1364.2622f, 1457.3733f, 33.002834f },
    { -1364.2483f, 1466.3004f, 27.535723f },
    { -1362.0851f, 1727.4219f, 29.469852f },
    { -1359.3438f, 1720.3560f, 13.312428f },
    { -1357.3872f, 1557.8750f, 0.051434f },
    { -1345.3281f, 1443.0416f, 16.499422f },
    { -1345.0104f, 1735.1945f, 39.244990f },
    { -1337.4132f, 1495.1146f, 21.277248f }
} };

struct npc_gilneas_plague_field_catapult : public NullCreatureAI
{
    npc_gilneas_plague_field_catapult(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        Init();
    }

    void JustRespawned() override
    {
        Init();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_spellId || !me->IsAlive())
            return;

        if (_castTimer > diff)
        {
            _castTimer -= diff;
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // Not CAST_DIRECTLY, so the 2 s cast is kept; the rest lets a bombed catapult go on throwing.
        me->CastSpell(me, _spellId, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY));
        _castTimer = urand(PlagueCatapultMinMs, PlagueCatapultMaxMs);
    }

private:
    void Init()
    {
        auto itr = PlagueCatapultSpells.find(me->GetSpawnId());
        _spellId = itr != PlagueCatapultSpells.end() && !me->GetWaypointPath() ? itr->second : 0;
        _castTimer = urand(0, PlagueCatapultFirstMaxMs);
    }

    uint32 _spellId = 0;
    uint32 _castTimer = 0;
};

// 71526, 71804 - Plague Barrel Launch
// The barrel lands where its caster's channel is, and the catapults never channel anything, so it
// would go nowhere: each throw goes to one of the city points in front of the catapult instead.
class spell_gilneas_plague_barrel_launch : public SpellScript
{
    PrepareSpellScript(spell_gilneas_plague_barrel_launch);

    // After target selection, before the cast is sent.
    void AimAtCity()
    {
        Creature* catapult = GetCaster()->ToCreature();
        if (!catapult)
            return;

        Position const& home = catapult->GetHomePosition();
        std::vector<Position const*> targets;
        for (Position const& target : PlagueBarrelTargets)
        {
            float dist = home.GetExactDist2d(&target);
            if (dist < PlagueBarrelMinDist || dist > PlagueBarrelMaxDist)
                continue;

            float offset = Position::NormalizeOrientation(home.GetAngle(&target) - home.GetOrientation());
            if (offset > float(M_PI))
                offset -= 2.0f * float(M_PI);

            if (std::fabs(offset) <= PlagueBarrelHalfArc)
                targets.push_back(&target);
        }

        if (targets.empty())
            return;

        WorldLocation dest(catapult->GetMapId(), *Trinity::Containers::SelectRandomContainerElement(targets));
        SetExplTargetDest(dest);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_gilneas_plague_barrel_launch::AimAtCity);
    }
};

/*######
## Quest 24920 - Slowing the Inevitable: the Forsaken Invaders running plague barrels and shooting plague, phase 188
######*/

// 56 Forsaken Invaders 38363 run plague barrels between the slime spigots and the catapults at 8 yd/s,
// without end, over three networks of fixed points: from the spigots at (-1029, 1678) and (-1012, 1669)
// down to the catapults west of them, from the spigot at (-912, 1645) (and the second one above) to the
// ground south-west of it, and from the spigots at (-944, 1499) and (-927, 1509) to the ground east.
// At a pickup point it holds EMOTE_STATE_LOOT, casts Summon Barrel 70349 1.2 s before leaving (the Empty
// Plague Barrel 38366 casts Barrel Carry 70350 on it and rides in its hand), runs to its spigot, casts
// Plague Barrel Transform 71830 on the barrel (which shows 71895) 1.3 s before leaving, and runs one of
// the routes from there to a drop point, where it sets the barrel down. The barrel falls over 3 s later
// and is gone when its minute is up. The invader then goes back, sometimes by a rest point, along one of
// the routes to a pickup point, and every so often it lingers 10-27 s at a drop or rest point.
// Each route is a choice among those that leave the point it stands on, all equally likely.
enum ForsakenInvaders
{
    NPC_EMPTY_PLAGUE_BARREL                 = 38366,
    SPELL_SUMMON_BARREL                     = 70349,
    SPELL_BARREL_CARRY                      = 70350,
    SPELL_PLAGUE_BARREL_TRANSFORM           = 71830,
    SPELL_PLAGUE_BARREL_TRANSFORM_VISUAL    = 71895,
    SPELL_SHOOT_PLAGUE                      = 72205,
    ACTION_PLAGUE_BARREL_DROPPED            = 1,
    POINT_PLAGUE_RUNNER_STOP                = 1
};

enum PlagueRunnerStopType : uint8
{
    PLAGUE_RUNNER_PICKUP,
    PLAGUE_RUNNER_SPIGOT,
    PLAGUE_RUNNER_DROP,
    PLAGUE_RUNNER_REST
};

struct PlagueRunnerStop
{
    Position Pos;
    PlagueRunnerStopType Type;
    uint32 WaitMs;
};

// A route runs from any of From to the stop To through Path (neither end included).
struct PlagueRunnerRoute
{
    std::vector<uint8> From;
    uint8 To;
    std::vector<Position> Path;
};

std::array<PlagueRunnerStop, 50> const PlagueRunnerStops = { {
    { { -1025.6545f, 1684.0938f, 52.8064f }, PLAGUE_RUNNER_PICKUP, 3100 }, // 0
    { { -1029.1666f, 1683.9445f, 52.8076f }, PLAGUE_RUNNER_PICKUP, 2600 }, // 1
    { { -1029.4427f, 1685.3420f, 52.8069f }, PLAGUE_RUNNER_PICKUP, 3000 }, // 2
    { { -1040.9567f, 1646.5885f, 52.6524f }, PLAGUE_RUNNER_PICKUP, 3200 }, // 3
    { { -1026.5747f, 1643.2952f, 52.7717f }, PLAGUE_RUNNER_PICKUP, 3000 }, // 4
    { { -1042.6685f, 1648.3368f, 52.6407f }, PLAGUE_RUNNER_PICKUP, 2500 }, // 5
    { { -1042.0798f, 1646.8889f, 52.6409f }, PLAGUE_RUNNER_PICKUP, 3300 }, // 6
    { { -926.0416f, 1626.5504f, 68.3555f }, PLAGUE_RUNNER_PICKUP, 3100 }, // 7
    { { -928.0643f, 1626.4879f, 68.3561f }, PLAGUE_RUNNER_PICKUP, 3000 }, // 8
    { { -939.1562f, 1626.5625f, 68.3542f }, PLAGUE_RUNNER_PICKUP, 3100 }, // 9
    { { -938.5416f, 1626.8906f, 68.3561f }, PLAGUE_RUNNER_PICKUP, 3300 }, // 10
    { { -938.1945f, 1627.4271f, 68.3586f }, PLAGUE_RUNNER_PICKUP, 2600 }, // 11
    { { -1024.9913f, 1642.5521f, 52.7797f }, PLAGUE_RUNNER_PICKUP, 3000 }, // 12
    { { -1024.0955f, 1639.8854f, 52.7811f }, PLAGUE_RUNNER_PICKUP, 2900 }, // 13
    { { -964.7205f, 1530.2083f, 46.8587f }, PLAGUE_RUNNER_PICKUP, 3400 }, // 14
    { { -964.3906f, 1530.2083f, 46.8696f }, PLAGUE_RUNNER_PICKUP, 2600 }, // 15
    { { -965.8351f, 1529.1666f, 46.9169f }, PLAGUE_RUNNER_PICKUP, 2900 }, // 16
    { { -1028.8900f, 1678.6500f, 52.8098f }, PLAGUE_RUNNER_SPIGOT, 4100 }, // 17
    { { -1029.2100f, 1679.1700f, 52.8099f }, PLAGUE_RUNNER_SPIGOT, 4200 }, // 18
    { { -1012.4774f, 1668.4531f, 52.8054f }, PLAGUE_RUNNER_SPIGOT, 3900 }, // 19
    { { -1012.3400f, 1667.8600f, 52.8194f }, PLAGUE_RUNNER_SPIGOT, 3700 }, // 20
    { { -1029.5538f, 1677.2310f, 52.8100f }, PLAGUE_RUNNER_SPIGOT, 4400 }, // 21
    { { -911.6893f, 1644.6094f, 68.3920f }, PLAGUE_RUNNER_SPIGOT, 4300 }, // 22
    { { -911.9827f, 1645.7552f, 68.3834f }, PLAGUE_RUNNER_SPIGOT, 3300 }, // 23
    { { -912.1511f, 1644.7466f, 68.3979f }, PLAGUE_RUNNER_SPIGOT, 4400 }, // 24
    { { -1011.5781f, 1667.7986f, 52.8959f }, PLAGUE_RUNNER_SPIGOT, 3500 }, // 25
    { { -943.9393f, 1498.8438f, 45.3640f }, PLAGUE_RUNNER_SPIGOT, 4200 }, // 26
    { { -927.2257f, 1509.4185f, 44.4279f }, PLAGUE_RUNNER_SPIGOT, 4300 }, // 27
    { { -944.7830f, 1499.1200f, 45.2948f }, PLAGUE_RUNNER_SPIGOT, 3800 }, // 28
    { { -1108.4844f, 1626.3195f, 32.5822f }, PLAGUE_RUNNER_DROP, 4500 }, // 29
    { { -1125.5920f, 1658.9653f, 32.6174f }, PLAGUE_RUNNER_DROP, 1600 }, // 30
    { { -1111.1060f, 1628.4028f, 32.4307f }, PLAGUE_RUNNER_DROP, 4500 }, // 31
    { { -1119.9427f, 1641.2916f, 32.3133f }, PLAGUE_RUNNER_DROP, 4500 }, // 32
    { { -1111.9185f, 1629.1024f, 32.3662f }, PLAGUE_RUNNER_DROP, 4400 }, // 33
    { { -1122.3145f, 1643.4365f, 32.4370f }, PLAGUE_RUNNER_DROP, 4700 }, // 34
    { { -1126.8837f, 1655.6562f, 32.4676f }, PLAGUE_RUNNER_DROP, 1500 }, // 35
    { { -1000.2934f, 1598.0243f, 35.8852f }, PLAGUE_RUNNER_DROP, 3700 }, // 36
    { { -995.5261f, 1600.6823f, 37.3319f }, PLAGUE_RUNNER_DROP, 4400 }, // 37
    { { -984.2448f, 1565.6459f, 35.3229f }, PLAGUE_RUNNER_DROP, 3000 }, // 38
    { { -985.8663f, 1567.6788f, 35.2216f }, PLAGUE_RUNNER_DROP, 3000 }, // 39
    { { -989.4114f, 1566.6666f, 35.0513f }, PLAGUE_RUNNER_DROP, 3000 }, // 40
    { { -991.0799f, 1596.5955f, 37.0826f }, PLAGUE_RUNNER_DROP, 2800 }, // 41
    { { -996.0399f, 1600.2135f, 37.1198f }, PLAGUE_RUNNER_DROP, 2200 }, // 42
    { { -890.5226f, 1536.2795f, 33.6050f }, PLAGUE_RUNNER_DROP, 2700 }, // 43
    { { -880.2083f, 1568.9844f, 30.4659f }, PLAGUE_RUNNER_DROP, 2000 }, // 44
    { { -911.1788f, 1569.4149f, 32.8563f }, PLAGUE_RUNNER_DROP, 2200 }, // 45
    { { -1099.5600f, 1643.5800f, 33.3201f }, PLAGUE_RUNNER_REST, 2100 }, // 46
    { { -1104.3300f, 1648.0000f, 31.0042f }, PLAGUE_RUNNER_REST, 3000 }, // 47
    { { -872.0729f, 1529.5695f, 34.1548f }, PLAGUE_RUNNER_REST, 2000 }, // 48
    { { -894.9609f, 1532.8896f, 35.4033f }, PLAGUE_RUNNER_REST, 3200 } // 49
} };

std::vector<PlagueRunnerRoute> const PlagueRunnerRoutes =
{
    { { 0 }, 17, { } },
    { { 1 }, 18, { } },
    { { 2 }, 18, { } },
    { { 3 }, 19, { { -1031.7986f, 1658.2101f, 52.7721f }, { -1023.7708f, 1664.1719f, 52.8061f } } },
    { { 4 }, 20, { } },
    { { 13 }, 20, { } },
    { { 5 }, 21, { } },
    { { 6 }, 21, { } },
    { { 12 }, 25, { { -1010.9618f, 1660.1285f, 53.0017f } } },
    { { 7 }, 22, { } },
    { { 8 }, 22, { } },
    { { 9 }, 24, { } },
    { { 10 }, 24, { { -918.8941f, 1637.2830f, 68.3983f } } },
    { { 11 }, 23, { { -927.4705f, 1649.9601f, 68.4595f } } },
    { { 14 }, 27, { } },
    { { 15 }, 26, { { -939.6736f, 1507.6372f, 44.8932f } } },
    { { 16 }, 28, { } },
    { { 17 }, 29, { { -1053.6094f, 1691.8027f, 48.4381f }, { -1083.1598f, 1655.7709f, 36.2251f } } },
    { { 18 }, 30, { { -1067.4827f, 1693.6875f, 44.4239f }, { -1085.3298f, 1679.8368f, 40.4594f }, { -1115.2882f, 1650.7361f, 31.0042f } } },
    { { 18 }, 31, { { -1050.4462f, 1693.1041f, 49.6759f }, { -1067.4236f, 1689.3264f, 43.9965f }, { -1093.5695f, 1658.4115f, 36.3257f } } },
    { { 19 }, 32, { { -1037.9810f, 1682.5278f, 52.8130f }, { -1045.0435f, 1690.0017f, 51.4216f }, { -1066.5087f, 1688.0330f, 44.0941f }, { -1081.9844f, 1672.4115f, 39.7218f } } },
    { { 20 }, 33, { { -1042.0226f, 1686.5955f, 52.4746f }, { -1075.7413f, 1682.9688f, 41.8865f }, { -1084.8403f, 1667.2031f, 38.6267f }, { -1088.9323f, 1655.4062f, 36.0270f }, { -1104.6736f, 1638.1892f, 32.8580f } } },
    { { 20 }, 36, { { -998.7949f, 1641.1924f, 52.1009f }, { -998.7257f, 1612.8334f, 40.9908f } } },
    { { 21 }, 35, { { -1066.4323f, 1692.6702f, 44.6308f }, { -1088.5243f, 1672.6060f, 39.1815f }, { -1107.9584f, 1650.1910f, 31.0042f } } },
    { { 21 }, 34, { { -1041.9062f, 1692.7500f, 52.2882f }, { -1065.6423f, 1698.9219f, 45.2467f }, { -1084.0156f, 1685.0635f, 41.1813f }, { -1106.1528f, 1662.5035f, 35.7069f } } },
    { { 25 }, 37, { { -992.7622f, 1652.0938f, 54.2970f }, { -990.7570f, 1642.8923f, 52.3524f }, { -993.4792f, 1614.8091f, 42.1890f } } },
    { { 22 }, 41, { { -938.0781f, 1656.6841f, 67.5224f }, { -964.1389f, 1658.5399f, 59.8200f }, { -977.5226f, 1636.7778f, 51.6842f }, { -981.0000f, 1619.5416f, 44.9981f }, { -982.1562f, 1601.7622f, 39.5100f } } },
    { { 22 }, 38, { { -942.6649f, 1660.6094f, 66.1549f }, { -969.4358f, 1649.8594f, 58.0415f }, { -980.6927f, 1634.6180f, 49.9418f }, { -985.1367f, 1610.0088f, 41.5552f }, { -981.5364f, 1574.8264f, 33.5596f } } },
    { { 23 }, 42, { { -927.7274f, 1652.3281f, 68.4398f }, { -951.6788f, 1661.5243f, 63.4469f }, { -975.7430f, 1645.8594f, 55.8148f }, { -972.6269f, 1647.8770f, 57.0436f } } },
    { { 24 }, 40, { { -946.4236f, 1653.5695f, 66.3339f }, { -954.2101f, 1653.9445f, 61.3123f }, { -971.6406f, 1643.8507f, 56.5111f }, { -966.3242f, 1646.9307f, 58.8334f }, { -979.9305f, 1611.7327f, 42.7633f } } },
    { { 24 }, 39, { { -938.3195f, 1658.5764f, 67.2576f }, { -952.5555f, 1661.8716f, 63.1526f }, { -972.6424f, 1651.7916f, 57.8552f }, { -976.8906f, 1641.0192f, 53.8520f }, { -977.0139f, 1621.5000f, 45.9352f }, { -980.3698f, 1588.8611f, 34.9359f } } },
    { { 26 }, 43, { { -933.6059f, 1522.2882f, 45.8876f }, { -921.8038f, 1526.2483f, 41.7261f }, { -898.3577f, 1528.1406f, 37.0774f } } },
    { { 27 }, 44, { } },
    { { 27 }, 44, { { -893.3281f, 1523.6007f, 36.1018f }, { -879.3924f, 1537.8594f, 32.1166f } } },
    { { 28 }, 45, { { -924.8143f, 1516.1406f, 44.9434f }, { -915.9827f, 1520.0625f, 40.8131f }, { -905.3247f, 1531.5209f, 37.5515f }, { -900.5503f, 1542.6771f, 33.1728f }, { -900.5312f, 1549.0122f, 31.8791f }, { -905.5747f, 1558.7344f, 32.5130f } } },
    { { 28 }, 45, { { -900.5503f, 1542.6771f, 33.1728f }, { -900.5312f, 1549.0122f, 31.8791f }, { -905.5747f, 1558.7344f, 32.5130f } } },
    { { 30 }, 46, { } },
    { { 35 }, 47, { } },
    { { 44 }, 48, { } },
    { { 45 }, 49, { { -899.8229f, 1551.4930f, 32.0158f }, { -896.6805f, 1543.7500f, 31.9108f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 0, { { -1068.3820f, 1693.0399f, 44.1333f }, { -1042.2517f, 1690.5070f, 52.1751f }, { -1024.7500f, 1680.5955f, 52.8084f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 4, { { -1062.7396f, 1687.4392f, 44.9653f }, { -1042.5192f, 1689.1510f, 52.1659f }, { -1023.6337f, 1652.3091f, 52.7955f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 2, { { -1060.0586f, 1685.2578f, 45.3236f }, { -1046.6702f, 1690.3351f, 50.8608f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 5, { { -1058.1233f, 1682.3663f, 45.3107f }, { -1066.6016f, 1676.0440f, 41.9168f }, { -1042.9479f, 1685.5226f, 52.3366f }, { -1040.2188f, 1677.6024f, 52.8002f }, { -1038.6528f, 1653.8750f, 52.7082f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 5, { { -1058.1233f, 1682.3663f, 45.3107f }, { -1049.2014f, 1686.5104f, 49.6581f }, { -1042.9479f, 1685.5226f, 52.3366f }, { -1040.2188f, 1677.6024f, 52.8002f }, { -1038.6528f, 1653.8750f, 52.7082f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 1, { { -1072.4723f, 1685.0382f, 42.5701f }, { -1057.4913f, 1694.3872f, 47.3354f }, { -1044.5139f, 1688.4705f, 51.5836f }, { -1035.9358f, 1678.8594f, 52.8097f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 3, { { -1064.6459f, 1689.9810f, 44.7988f }, { -1043.5104f, 1691.2778f, 51.8121f }, { -1036.9618f, 1682.0903f, 52.8122f }, { -1036.4392f, 1660.5209f, 52.7525f } } },
    { { 46, 47, 33, 34, 29, 31, 32 }, 6, { { -1070.3455f, 1698.3906f, 44.1886f }, { -1042.2207f, 1687.9902f, 52.3151f }, { -1036.4479f, 1658.3125f, 52.7432f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 7, { { -979.4305f, 1640.0573f, 52.7765f }, { -966.6215f, 1655.1510f, 59.0987f }, { -949.6007f, 1662.3247f, 64.0727f }, { -932.8559f, 1650.3663f, 68.3838f }, { -923.0660f, 1642.8767f, 68.4323f }, { -921.3021f, 1633.9392f, 68.3852f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 7, { { -979.4305f, 1640.0573f, 52.7765f }, { -923.0660f, 1642.8767f, 68.4323f }, { -921.3021f, 1633.9392f, 68.3852f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 9, { { -981.9202f, 1638.3750f, 51.6090f }, { -961.8802f, 1655.4861f, 59.7421f }, { -949.6545f, 1659.0104f, 64.3579f }, { -944.8733f, 1650.8212f, 67.3091f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 10, { { -979.7465f, 1641.2466f, 53.2428f }, { -956.4636f, 1663.6719f, 62.0102f }, { -948.3802f, 1661.8716f, 64.4772f }, { -942.0938f, 1640.1250f, 68.4185f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 8, { { -979.5364f, 1632.5052f, 49.2985f }, { -973.1753f, 1650.6615f, 57.5185f }, { -947.4896f, 1660.9861f, 64.8366f }, { -937.8212f, 1649.8872f, 68.1904f }, { -935.6753f, 1635.9305f, 68.4047f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 12, { { -992.7726f, 1630.5938f, 47.0603f }, { -991.8733f, 1641.6545f, 51.8983f }, { -996.5035f, 1647.5416f, 53.1688f }, { -1013.2639f, 1647.9462f, 52.8764f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 11, { { -984.2413f, 1649.2014f, 55.0752f }, { -970.0573f, 1663.7135f, 60.2974f }, { -946.1493f, 1667.6719f, 64.5529f } } },
    { { 36, 37, 38, 39, 40, 41, 42 }, 13, { { -994.1823f, 1634.3854f, 48.4385f }, { -993.4670f, 1642.0312f, 52.0501f }, { -1016.3924f, 1638.7135f, 52.8085f } } },
    { { 43, 48, 49 }, 14, { { -919.4028f, 1478.2188f, 43.1366f }, { -933.2066f, 1482.3716f, 45.5954f }, { -948.2969f, 1497.5173f, 45.2334f } } },
    { { 43, 48, 49 }, 15, { { -904.2239f, 1498.1580f, 40.5286f }, { -916.8628f, 1513.6163f, 43.0763f }, { -933.2899f, 1515.6685f, 45.0566f }, { -956.7205f, 1522.2830f, 47.6756f } } },
    { { 43, 48, 49 }, 16, { { -923.1094f, 1471.3403f, 42.5466f }, { -945.8125f, 1483.2812f, 46.6409f }, { -953.4618f, 1492.4810f, 45.3195f }, { -952.7500f, 1513.4410f, 47.9941f } } }
};

uint32 const PlagueRunnerStartMaxMs     = 8000;
uint32 const PlagueRunnerSummonLeadMs   = 1200;  // Summon Barrel before leaving a pickup point
uint32 const PlagueRunnerTransformLeadMs = 1300; // Plague Barrel Transform before leaving a spigot
uint32 const PlagueRunnerLingerChance   = 20;    // percent, at a drop or rest point
uint32 const PlagueRunnerLingerMinMs    = 10000;
uint32 const PlagueRunnerLingerMaxMs    = 27000;
uint32 const PlagueBarrelFallMs         = 3000;
// Where the barrel sits in the invader's hand; the seat table would put it a yard under its feet.
Position const PlagueBarrelSeat         = { 0.34645686f, 0.0f, 0.537747f };

struct npc_gilneas_plague_barrel_runner : public ScriptedAI
{
    npc_gilneas_plague_barrel_runner(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        Start();
    }

    void JustRespawned() override
    {
        Start();
    }

    void EnterCombat(Unit* /*victim*/) override
    {
        _scheduler.CancelAll();
        _arrivalPending = false;
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
    }

    // Home is the last stop reached, so after a fight the run picks up where it was left.
    void JustReachedHome() override
    {
        _scheduler.CancelAll();
        Arrive();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _scheduler.CancelAll();
        if (Creature* barrel = ObjectAccessor::GetCreature(*me, _barrelGuid))
            barrel->DespawnOrUnsummon();
        _barrelGuid.Clear();
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
        {
            if (passenger->GetGUID() == _barrelGuid)
                _barrelGuid.Clear();
            return;
        }

        if (passenger->GetEntry() != NPC_EMPTY_PLAGUE_BARREL)
            return;

        _barrelGuid = passenger->GetGUID();

        // Replaces the join event's spline to the seat table's offset.
        passenger->m_movementInfo.transport.pos.Relocate(PlagueBarrelSeat.GetPositionX(), PlagueBarrelSeat.GetPositionY(),
            PlagueBarrelSeat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(PlagueBarrelSeat.GetPositionX(), PlagueBarrelSeat.GetPositionY(), PlagueBarrelSeat.GetPositionZ(), false, true);
        init.SetFacing(0.0f);
        init.SetTransportEnter();
        init.Launch();
    }

    // Called from inside the movement generator, so the next leg is started from UpdateAI.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_PLAGUE_RUNNER_STOP)
            _arrivalPending = true;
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

        if (_arrivalPending)
        {
            _arrivalPending = false;
            _stop = _nextStop;
            Arrive();
        }

        _scheduler.Update(diff);
    }

private:
    void Start()
    {
        _scheduler.CancelAll();
        _arrivalPending = false;
        _barrelGuid.Clear();

        Position const& home = me->GetHomePosition();
        _stop = 0;
        for (uint8 i = 1; i < PlagueRunnerStops.size(); ++i)
            if (home.GetExactDist2dSq(&PlagueRunnerStops[i].Pos) < home.GetExactDist2dSq(&PlagueRunnerStops[_stop].Pos))
                _stop = i;

        _scheduler.Schedule(Milliseconds(urand(0, PlagueRunnerStartMaxMs)), [this](TaskContext /*context*/)
        {
            Arrive();
        });
    }

    Creature* GetBarrel() const
    {
        Creature* barrel = ObjectAccessor::GetCreature(*me, _barrelGuid);
        return barrel && barrel->GetVehicleBase() == me ? barrel : nullptr;
    }

    void Arrive()
    {
        PlagueRunnerStop const& stop = PlagueRunnerStops[_stop];
        me->SetHomePosition(stop.Pos.GetPositionX(), stop.Pos.GetPositionY(), stop.Pos.GetPositionZ(), me->GetOrientation());

        switch (stop.Type)
        {
            case PLAGUE_RUNNER_PICKUP:
                if (_barrelGuid.IsEmpty())
                {
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_LOOT);
                    _scheduler.Schedule(Milliseconds(stop.WaitMs - PlagueRunnerSummonLeadMs), [this](TaskContext /*context*/)
                    {
                        me->CastSpell(me, SPELL_SUMMON_BARREL, true);
                    });
                }
                _scheduler.Schedule(Milliseconds(stop.WaitMs), [this](TaskContext /*context*/)
                {
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                    Depart();
                });
                return;
            case PLAGUE_RUNNER_SPIGOT:
                _scheduler.Schedule(Milliseconds(stop.WaitMs - PlagueRunnerTransformLeadMs), [this](TaskContext /*context*/)
                {
                    if (Creature* barrel = GetBarrel())
                    {
                        me->CastSpell(me, SPELL_PLAGUE_BARREL_TRANSFORM, true);
                        barrel->CastSpell(barrel, SPELL_PLAGUE_BARREL_TRANSFORM_VISUAL, true);
                    }
                });
                break;
            case PLAGUE_RUNNER_DROP:
                if (Creature* barrel = GetBarrel())
                {
                    _barrelGuid.Clear();
                    barrel->ExitVehicle();
                    if (barrel->IsAIEnabled)
                        barrel->AI()->DoAction(ACTION_PLAGUE_BARREL_DROPPED);
                }
                break;
            default:
                break;
        }

        uint32 waitMs = stop.WaitMs;
        if ((stop.Type == PLAGUE_RUNNER_DROP || stop.Type == PLAGUE_RUNNER_REST) && roll_chance_i(PlagueRunnerLingerChance))
            waitMs = urand(PlagueRunnerLingerMinMs, PlagueRunnerLingerMaxMs);

        _scheduler.Schedule(Milliseconds(waitMs), [this](TaskContext /*context*/)
        {
            Depart();
        });
    }

    void Depart()
    {
        std::vector<PlagueRunnerRoute const*> routes;
        for (PlagueRunnerRoute const& route : PlagueRunnerRoutes)
            if (std::find(route.From.begin(), route.From.end(), _stop) != route.From.end())
                routes.push_back(&route);

        if (routes.empty())
            return;

        PlagueRunnerRoute const* route = Trinity::Containers::SelectRandomContainerElement(routes);
        _nextStop = route->To;

        // MoveSmoothPath replaces the first point with the invader's own position.
        std::vector<Position> path;
        path.reserve(route->Path.size() + 2);
        path.push_back(me->GetPosition());
        path.insert(path.end(), route->Path.begin(), route->Path.end());
        path.push_back(PlagueRunnerStops[_nextStop].Pos);
        me->GetMotionMaster()->MoveSmoothPath(POINT_PLAGUE_RUNNER_STOP, path.data(), path.size(), false);
    }

    TaskScheduler _scheduler;
    ObjectGuid _barrelGuid;
    uint8 _stop = 0;
    uint8 _nextStop = 0;
    bool _arrivalPending = false;
};

// 38366 - Empty Plague Barrel: climbs into the hand of the invader that summoned it, and falls over
// a few seconds after it is set down.
struct npc_gilneas_empty_plague_barrel : public NullCreatureAI
{
    npc_gilneas_empty_plague_barrel(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (summoner->GetTypeId() == TYPEID_UNIT && summoner->IsVehicle())
            me->CastSpell(summoner, SPELL_BARREL_CARRY, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PLAGUE_BARREL_DROPPED)
            return;

        _scheduler.Schedule(Milliseconds(PlagueBarrelFallMs), [this](TaskContext /*context*/)
        {
            if (me->IsAlive())
                me->KillSelf();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 23 Forsaken Invaders on the west edge of the plague fields, holding plague guns, cast Shoot Plague
// 72205 (2 s) at the ground 30 yd in front of them every 6.0-13.3 s, without turning.
uint32 const ShootPlagueFirstMaxMs  = 13300;
uint32 const ShootPlagueMinMs       = 6000;
uint32 const ShootPlagueMaxMs       = 13300;

struct npc_gilneas_plague_shooter : public ScriptedAI
{
    npc_gilneas_plague_shooter(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _castTimer = urand(0, ShootPlagueFirstMaxMs);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (_castTimer > diff)
        {
            _castTimer -= diff;
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // Not CAST_DIRECTLY, so the 2 s cast is kept.
        me->CastSpell(me, SPELL_SHOOT_PLAGUE, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY));
        _castTimer = urand(ShootPlagueMinMs, ShootPlagueMaxMs);
    }

private:
    uint32 _castTimer = 0;
};

/*######
## Quest 24678 - Knee-Deep: the Half-Burnt Torch in the sewer tunnel, phase 188
######*/

// The quest provides the Half-Burnt Torch 50220, whose Swing Torch 70631 (1 s cooldown) strikes every
// Graveyard Rat 37889, Underground Spider 37891 and Putrescent Maggot 37892 within 15 yd (its
// conditions). Each one struck runs straight away from the player at 14.5 yd/s and stops 20-28 yd from
// where the torch was swung, then 5-6 s after the swing runs back at the same speed to a point within
// its wander distance of its spawn point and roams there again. A swing that catches one on its way
// back sends it off again.
// The run is a point move with its own speed, not a fear: the template run speed (8 yd/s) is left
// alone. Going back to the spawn point keeps the swarms where they belong; without it a player
// walking the tunnel would push every rat in front of them to its far end, since the roaming
// generator restarts round wherever the critter stands when the run ends.
enum KneeDeep
{
    DATA_SWING_TORCH                = 1,
    POINT_SWING_TORCH_FLEE          = 1,
    POINT_SWING_TORCH_RETURN        = 2,
};

float const SwingTorchRunSpeed      = 14.5f;
float const SwingTorchFleeMinDist   = 20.0f;
float const SwingTorchFleeMaxDist   = 28.0f;
float const SwingTorchFleeMinLeg    = 4.0f;
float const SwingTorchFleeSpread    = float(M_PI) / 8.0f;
uint32 const SwingTorchReturnMinMs  = 5000;
uint32 const SwingTorchReturnMaxMs  = 6000;
uint32 const SwingTorchRetryMs      = 500;

struct npc_gilneas_sewer_critter : public CritterAI
{
    npc_gilneas_sewer_critter(Creature* creature) : CritterAI(creature) { }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id != DATA_SWING_TORCH || !me->IsAlive())
            return;

        Unit* torch = ObjectAccessor::GetUnit(*me, guid);
        if (!torch)
            return;

        // A critter hit by something runs from it on its own (CritterAI); leave that alone, but
        // a run of ours is replaced.
        MotionMaster* motion = me->GetMotionMaster();
        switch (motion->GetMotionSlotType(MOTION_SLOT_CONTROLLED))
        {
            case MAX_MOTION_TYPE:
                break;
            case POINT_MOTION_TYPE:
                motion->MovementExpired(false);
                break;
            default:
                return;
        }

        float dist = torch->GetExactDist2d(me);
        float leg = std::max(frand(SwingTorchFleeMinDist, SwingTorchFleeMaxDist) - dist, SwingTorchFleeMinLeg);
        float angle = (dist > 0.2f ? torch->GetAngle(me) : frand(0.0f, float(2 * M_PI)))
            + frand(-SwingTorchFleeSpread, SwingTorchFleeSpread);

        _fleeFrom = me->GetPosition();
        Position dest = me->GetPosition();
        me->MovePositionToFirstCollision(dest, leg, angle - me->GetOrientation());
        motion->MoveCharge(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), SwingTorchRunSpeed, POINT_SWING_TORCH_FLEE);

        _returnTimer = urand(SwingTorchReturnMinMs, SwingTorchReturnMaxMs);
    }

    void UpdateAI(uint32 diff) override
    {
        CritterAI::UpdateAI(diff);

        if (!_returnTimer)
            return;

        if (_returnTimer > diff)
        {
            _returnTimer -= diff;
            return;
        }

        if (!me->IsAlive() || me->IsInCombat())
        {
            _returnTimer = 0;
            return;
        }

        MotionMaster* motion = me->GetMotionMaster();
        if (motion->GetMotionSlotType(MOTION_SLOT_CONTROLLED) != MAX_MOTION_TYPE)
        {
            _returnTimer = SwingTorchRetryMs;
            return;
        }

        _returnTimer = 0;

        // The way back is a straight line (no path finding here); where the spawn point is out of
        // sight round a bend, go back to where the run started instead.
        Position dest = me->GetHomePosition();
        if (float wander = me->GetWanderDistance())
            me->MovePositionToFirstCollision(dest, frand(0.0f, wander), frand(0.0f, float(2 * M_PI)));

        if (!me->IsWithinLOS(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ()))
            dest = _fleeFrom;

        motion->MoveCharge(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), SwingTorchRunSpeed, POINT_SWING_TORCH_RETURN);
    }

private:
    Position _fleeFrom;
    uint32 _returnTimer = 0;
};

// 70631 - Swing Torch
class spell_gilneas_swing_torch : public SpellScript
{
    PrepareSpellScript(spell_gilneas_swing_torch);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Creature* target = GetHitCreature();
        if (!caster || !target || !target->AI())
            return;

        target->AI()->SetGUID(caster->GetGUID(), DATA_SWING_TORCH);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_swing_torch::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

/*######
## Quest 24679 - Patriarch's Blessing: Liam's funeral at Aderic's Tomb, private to the player
######*/

enum PatriarchsBlessing
{
    QUEST_PATRIARCHS_BLESSING           = 24679,

    NPC_GILNEAS_FUNERAL_CAMERA          = 51083,
    NPC_LORNA_CROWLEY_FUNERAL           = 50881,
    NPC_KING_GENN_FUNERAL               = 50893,
    NPC_LORD_CROWLEY_FUNERAL            = 50902,
    NPC_FUNERAL_CLONE                   = 51146,

    GO_LIAMS_COFFIN                     = 207626,
    GO_LIAMS_COFFIN_LID                 = 207999,

    SPELL_FUNERAL_FADE_TO_BLACK         = 89404,
    SPELL_SUMMON_FUNERAL_CAMERA         = 94244,
    SPELL_FUNERAL_CUSTOM_RIDE           = 94245,
    SPELL_SUMMON_GENN_FUNERAL           = 94246,
    SPELL_SUMMON_CROWLEY_FUNERAL        = 94252,
    SPELL_SUMMON_LORNA_FUNERAL          = 94254,
    SPELL_SUMMON_CLONE_FUNERAL          = 94256,
    SPELL_FUNERAL_MIRROR_IMAGE          = 93996,
    SPELL_FUNERAL_EJECT_ALL             = 51254,
    SPELL_FUNERAL_EXIT                  = 94260,

    SAY_GENN_FUNERAL_BLESS              = 0,
    SAY_GENN_FUNERAL_BELONGS            = 1,
    SAY_GENN_FUNERAL_RETURN             = 2,
    SAY_LORNA_FUNERAL                   = 0,
    SAY_CROWLEY_FUNERAL                 = 0,
};

struct FuneralPlace
{
    uint32 Entry;
    uint32 SpellId;
    Position Pos;
};

// East of Liam's coffin, facing it: the clone stands in for the player, hidden in the camera.
FuneralPlace const FuneralPlaces[] =
{
    { NPC_KING_GENN_FUNERAL,        SPELL_SUMMON_GENN_FUNERAL,    { -1644.2379f, 1904.0660f, 30.041637f, 3.5604715f } },
    { NPC_LORD_CROWLEY_FUNERAL,     SPELL_SUMMON_CROWLEY_FUNERAL, { -1642.3507f, 1907.4670f, 30.034971f, 3.5779250f } },
    { NPC_LORNA_CROWLEY_FUNERAL,    SPELL_SUMMON_LORNA_FUNERAL,   { -1640.8837f, 1903.5955f, 30.034971f, 3.3510323f } },
    { NPC_FUNERAL_CLONE,            SPELL_SUMMON_CLONE_FUNERAL,   { -1640.6805f, 1905.8541f, 30.034971f, 3.6826446f } },
};

Position const FuneralCameraPos = { -1644.0538f, 1904.0173f, 30.961607f, 3.0543261f };
Position const FuneralCoffinPos = { -1645.5660f, 1902.8091f, 29.996342f, 5.0963620f };
Position const FuneralCrowleyStepPos = { -1645.0100f, 1906.0300f, 29.951637f };

// The camera's pan round the mourners, from where it is summoned; at this speed it takes 46.4 s.
std::array<Position, 5> const FuneralCameraPath = { {
    { -1634.3403f, 1906.0747f, 31.936602f },
    { -1633.3108f, 1902.1945f, 33.546100f },
    { -1637.3646f, 1900.1580f, 33.097385f },
    { -1641.7709f, 1898.9166f, 33.097385f },
    { -1646.7135f, 1899.0348f, 30.598402f }
} };
float const FuneralCameraSpeed = 0.637855f;

// From the moment the player is seated in the camera.
Milliseconds const FuneralCastMs(1200);
Milliseconds const FuneralGennBlessMs(8000);
Milliseconds const FuneralGennBelongsMs(17750);
Milliseconds const FuneralLornaMs(25900);
Milliseconds const FuneralCrowleyStepMs(33050);
Milliseconds const FuneralCrowleyMs(35200);
Milliseconds const FuneralGennReturnMs(42900);
Milliseconds const FuneralEndMs(49900);
Milliseconds const FuneralPlayerCheckMs(1000);
uint32 const FuneralDespawnBackstopMs = 70000;
float const FuneralSceneRange = 50.0f;

// Genn, Crowley, Lorna and the player's clone: private to that player and out of every fight. The camera
// runs their lines; each goes on its own if the player is gone.
struct npc_gilneas_funeral_mourner : public ScriptedAI
{
    npc_gilneas_funeral_mourner(Creature* creature) : ScriptedAI(creature)
    {
        // Through the Creature*: TempSummon's copy of the flag is never read.
        if (me->IsSummon())
            me->SetVisibleBySummonerOnly(true);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);

        _scheduler.Schedule(FuneralPlayerCheckMs, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || !me->IsWithinDist(player, FuneralSceneRange))
            {
                me->DespawnOrUnsummon();
                return;
            }
            context.Repeat();
        });
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

// A creature_text line, its voice and its emote, for this player alone.
static void SayWithVoiceToPlayer(Creature* speaker, uint8 group, Player* player)
{
    CreatureTextMap const& texts = sCreatureTextMgr->GetTextMap();
    auto holder = texts.find(speaker->GetEntry());
    if (holder == texts.end())
        return;

    auto lines = holder->second.find(group);
    if (lines == holder->second.end() || lines->second.empty())
        return;

    CreatureTextEntry const& line = lines->second.front();
    LocaleConstant const locale = player->GetSession()->GetSessionDbLocaleIndex();
    std::string const text = sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), speaker->getGender(), group, line.id, locale);
    if (text.empty())
        return;

    if (line.emote)
        speaker->HandleEmoteCommand(line.emote);
    if (line.sound)
        speaker->PlayDirectSound(line.sound, player);

    WorldPackets::Chat::Chat packet;
    packet.Initialize(line.type, line.lang, speaker, player, text, 0, "", locale);
    player->SendDirectMessage(packet.Write());
}

// 51083 - Gilneas Funeral Camera. The player rides it, hidden, while it pans round the funeral: Genn
// blesses Liam, Lorna and Crowley say farewell, and Genn swears to return. Then it puts them down by
// Krennan, as it does if the player leaves early. Only that player hears the lines.
struct npc_gilneas_funeral_camera : public NullCreatureAI
{
    npc_gilneas_funeral_camera(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        QuaternionData const rotation = QuaternionData::fromEulerAnglesZYX(FuneralCoffinPos.GetOrientation(), 0.0f, 0.0f);
        for (uint32 entry : { GO_LIAMS_COFFIN, GO_LIAMS_COFFIN_LID })
            if (GameObject* go = player->SummonGameObject(entry, FuneralCoffinPos, rotation, 0, true))
                _coffinGuids.push_back(go->GetGUID());
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetGUID() != _playerGuid)
            return;

        if (!apply)
        {
            if (!_ending)
                EndFuneral();
            return;
        }

        if (_started)
            return;

        _started = true;
        // Held until the pan starts, or the player could fly it about.
        me->SetControlled(true, UNIT_STATE_ROOT);

        _scheduler.Schedule(FuneralCastMs, [this](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player)
                return;

            for (FuneralPlace const& place : FuneralPlaces)
            {
                TempSummon* mourner = player->SummonCreature(place.Entry, place.Pos, TEMPSUMMON_TIMED_DESPAWN, FuneralDespawnBackstopMs);
                if (!mourner)
                    continue;

                mourner->SetUInt32Value(UNIT_CREATED_BY_SPELL, place.SpellId);
                _mournerGuids.push_back(mourner->GetGUID());
                if (place.Entry == NPC_FUNERAL_CLONE)
                    player->CastSpell(mourner, SPELL_FUNERAL_MIRROR_IMAGE, true);
            }

            me->SetControlled(false, UNIT_STATE_ROOT);

            Movement::MoveSplineInit init(me);
            // Launch overwrites the first point with the camera's own position.
            init.Path().emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& node : FuneralCameraPath)
                init.Path().emplace_back(node.GetPositionX(), node.GetPositionY(), node.GetPositionZ());
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(FuneralCameraSpeed);
            init.Launch();
            _panning = true;
        });

        ScheduleSay(FuneralGennBlessMs, NPC_KING_GENN_FUNERAL, SAY_GENN_FUNERAL_BLESS);
        ScheduleSay(FuneralGennBelongsMs, NPC_KING_GENN_FUNERAL, SAY_GENN_FUNERAL_BELONGS);
        ScheduleSay(FuneralLornaMs, NPC_LORNA_CROWLEY_FUNERAL, SAY_LORNA_FUNERAL);

        _scheduler.Schedule(FuneralCrowleyStepMs, [this](TaskContext /*context*/)
        {
            if (Creature* crowley = GetMourner(NPC_LORD_CROWLEY_FUNERAL))
            {
                crowley->SetWalk(true);
                crowley->GetMotionMaster()->MovePoint(0, FuneralCrowleyStepPos, false);
            }
        });

        // The clone salutes with Crowley; Crowley's and Genn's last lines carry their own salutes.
        ScheduleSay(FuneralCrowleyMs, NPC_LORD_CROWLEY_FUNERAL, SAY_CROWLEY_FUNERAL);
        _scheduler.Schedule(FuneralCrowleyMs, [this](TaskContext /*context*/)
        {
            if (Creature* clone = GetMourner(NPC_FUNERAL_CLONE))
                clone->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
        });

        ScheduleSay(FuneralGennReturnMs, NPC_KING_GENN_FUNERAL, SAY_GENN_FUNERAL_RETURN);

        _scheduler.Schedule(FuneralEndMs, [this](TaskContext /*context*/)
        {
            EndFuneral();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_panning || !me->movespline->Finalized())
            return;

        // Holds on Genn until the end.
        _panning = false;
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

private:
    void ScheduleSay(Milliseconds when, uint32 entry, uint8 group)
    {
        _scheduler.Schedule(when, [this, entry, group](TaskContext /*context*/)
        {
            Creature* speaker = GetMourner(entry);
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (speaker && player)
                SayWithVoiceToPlayer(speaker, group, player);
        });
    }

    Creature* GetMourner(uint32 entry) const
    {
        for (ObjectGuid const& guid : _mournerGuids)
            if (guid.GetEntry() == entry)
                return ObjectAccessor::GetCreature(*me, guid);
        return nullptr;
    }

    // Ends it on time or when the player leaves the camera early: either way they are set down by Krennan.
    void EndFuneral()
    {
        _ending = true;
        _panning = false;
        _scheduler.CancelAll();

        for (ObjectGuid const& guid : _mournerGuids)
            if (Creature* mourner = ObjectAccessor::GetCreature(*me, guid))
                mourner->DespawnOrUnsummon();

        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        for (ObjectGuid const& guid : _coffinGuids)
        {
            if (GameObject* go = ObjectAccessor::GetGameObject(*me, guid))
            {
                if (player)
                    player->RemoveGameObject(go, true);
                else if (!go->GetOwnerGUID().IsEmpty()) // a player logging out has already deleted it
                    go->Delete();
            }
        }

        me->SetControlled(false, UNIT_STATE_ROOT);
        DoCastSelf(SPELL_FUNERAL_EJECT_ALL, true);
        if (player && player->IsInWorld() && !player->GetSession()->PlayerLogout())
            DoCast(player, SPELL_FUNERAL_EXIT, true);

        me->DespawnOrUnsummon(Milliseconds(500));
    }

    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
    std::vector<ObjectGuid> _mournerGuids;
    std::vector<ObjectGuid> _coffinGuids;
    bool _started = false;
    bool _panning = false;
    bool _ending = false;
};

// 94245 - Gilneas Funeral Custom Ride [INTERNAL]
class spell_gilneas_funeral_custom_ride : public SpellScript
{
    PrepareSpellScript(spell_gilneas_funeral_custom_ride);

    // Its second effect would leave the player's pet behind in another phase for good; the seat stows the pet anyway.
    void DropPet(WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_gilneas_funeral_custom_ride::DropPet, EFFECT_1, TARGET_UNIT_CASTER_PET);
    }
};

// 72853 - Place Blessed Offerings
class spell_gilneas_place_blessed_offerings : public SpellScript
{
    PrepareSpellScript(spell_gilneas_place_blessed_offerings);

    void HandleAfterCast()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        QuestStatus const status = player->GetQuestStatus(QUEST_PATRIARCHS_BLESSING);
        if (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE)
            return;

        // One funeral at a time: offerings placed again from the camera add nothing.
        if (player->GetVehicle())
            return;

        player->CastSpell(player, SPELL_FUNERAL_FADE_TO_BLACK, true);

        TempSummon* camera = player->SummonCreature(NPC_GILNEAS_FUNERAL_CAMERA, FuneralCameraPos, TEMPSUMMON_TIMED_DESPAWN, FuneralDespawnBackstopMs);
        if (!camera)
            return;

        camera->SetUInt32Value(UNIT_CREATED_BY_SPELL, SPELL_SUMMON_FUNERAL_CAMERA);
        player->CastSpell(camera, SPELL_FUNERAL_CUSTOM_RIDE, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_gilneas_place_blessed_offerings::HandleAfterCast);
    }
};

/*######
## Quest 26706 - Endgame: Tobias Mistmantle's signal and the hippogryphs to the Orc Gunship, phase 191
######*/

// The Orc Gunship 203428 sails one loop for everyone in phase 191. Boarding opens as it draws up at
// anchor (node 2 of its path, 5 s into the loop) and shuts a minute before it sails, so the last
// hippogryph out lands on the rafters with the ship still at anchor. While boarding is open, players
// on Endgame can click the Hippogryphs 43747 by Tobias: the clicker casts Summon Hippogryph 81877,
// whose summon 43751 seats them; 2.4 s later it flies them to the rafters at 24 yd/s (~52 s) and sets
// them down there. While it is shut the hippogryphs offer no click. Every 20.6 s Tobias tells the
// players on Endgame near him to wait or to go.
enum Endgame
{
    QUEST_ENDGAME                       = 26706,
    PHASE_ENDGAME                       = 191,

    NPC_HIPPOGRYPH_ENDGAME_PARKED       = 43747,
    NPC_TOBIAS_ENDGAME                  = 43749,

    SPELL_HIPPOGRYPH_EJECT_ALL          = 51254,

    ACTION_TOBIAS_REFUSED_CLICK         = 1,

    // One line per group, so everyone near him hears the same one. 0-5 while boarding is shut,
    // 6-7 while it is open; 0 is also the answer to a click while it is shut.
    SAY_TOBIAS_HOLD_YOUR_HORSES         = 0,
    SAY_TOBIAS_LAST_SHUT                = 5,
    SAY_TOBIAS_FIRST_OPEN               = 6,
    SAY_TOBIAS_LAST_OPEN                = 7
};

// `transports`.guid of 203428, and the node it waits at.
ObjectGuid::LowType const EndgameGunshipTransportGuid = 28;
uint32 const EndgameGunshipAnchorNode = 2;
uint32 const EndgameBoardingShutsBeforeSailMs = 60000;

Milliseconds const TobiasBarkMs(20600);
Milliseconds const TobiasBoardingWatchMs(500);
float const TobiasHippogryphReach = 30.0f;

// Where the rider sits on the hippogryph's back; the seat table alone puts them inside it.
Position const EndgameHippogryphSeat = { -0.0483666f, -0.0024074f, 1.8812871f };
Milliseconds const EndgameHippogryphDepartMs(2400);
float const EndgameHippogryphSpeed = 24.0f;

// From Keel Harbor over the Headlands to the gunship's rafters at anchor.
std::array<Position, 5> const EndgameHippogryphPath = { {
    { -1303.3200f, 2140.3400f,  14.03350f },
    { -1267.0700f, 2178.1300f,  31.50580f },
    { -1227.1000f, 2252.0500f,  47.81080f },
    { -1150.9700f, 2561.8800f, 112.31200f },
    { -1465.1805f, 3256.9202f, 189.79457f }
} };

// Read off the ship's own clock, so it holds whatever the path's timings are.
static bool IsEndgameBoardingOpen(WorldObject const* seeker)
{
    Transport* ship = seeker->GetMap()->GetTransport(ObjectGuid::Create<HighGuid::Transport>(EndgameGunshipTransportGuid));
    if (!ship || !ship->GetTransportPeriod())
        return false;

    uint32 const timer = ship->GetTimer() % ship->GetTransportPeriod();
    for (KeyFrame const& frame : ship->GetKeyFrames())
        if (frame.Node->NodeIndex == EndgameGunshipAnchorNode)
            return timer >= frame.ArriveTime && timer + EndgameBoardingShutsBeforeSailMs < frame.DepartureTime;

    return false;
}

static bool IsOnEndgame(Player const* player)
{
    return player->GetPhaseShift().HasPhase(PHASE_ENDGAME) && player->GetQuestStatus(QUEST_ENDGAME) == QUEST_STATUS_INCOMPLETE;
}

// A say heard by this player alone: Tobias stands in the Keel Harbor phase too, where nobody is on Endgame.
static void SayToPlayer(Creature* speaker, uint8 group, Player* player)
{
    LocaleConstant const locale = player->GetSession()->GetSessionDbLocaleIndex();
    std::string const text = sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), speaker->getGender(), group, 0, locale);
    if (text.empty())
        return;

    WorldPackets::Chat::Chat packet;
    packet.Initialize(CHAT_MSG_MONSTER_SAY, LANG_UNIVERSAL, speaker, player, text, 0, "", locale);
    player->SendDirectMessage(packet.Write());
}

// The spell-click condition on the Hippogryphs 43747 (with 26706 taken).
class condition_gilneas_endgame_boarding_open : public ConditionScript
{
public:
    condition_gilneas_endgame_boarding_open() : ConditionScript("condition_gilneas_endgame_boarding_open") { }

    bool OnConditionCheck(Condition const* /*condition*/, ConditionSourceInfo& sourceInfo) override
    {
        WorldObject const* clicker = sourceInfo.mConditionTargets[0];
        return clicker && clicker->IsInWorld() && IsEndgameBoardingOpen(clicker);
    }
};

// The click flag each player sees is filtered through the condition when it is sent, so as boarding
// opens or shuts the hippogryphs send it again.
struct npc_gilneas_endgame_tobias : public ScriptedAI
{
    npc_gilneas_endgame_tobias(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();

        _scheduler.CancelAll();
        _open = IsEndgameBoardingOpen(me);

        _scheduler.Schedule(TobiasBoardingWatchMs, [this](TaskContext context)
        {
            bool const open = IsEndgameBoardingOpen(me);
            if (open != _open)
            {
                _open = open;
                std::list<Creature*> hippogryphs;
                me->GetCreatureListWithEntryInGrid(hippogryphs, NPC_HIPPOGRYPH_ENDGAME_PARKED, TobiasHippogryphReach);
                for (Creature* hippogryph : hippogryphs)
                    hippogryph->ForceValuesUpdateAtIndex(UNIT_NPC_FLAGS);
            }
            context.Repeat();
        });

        _scheduler.Schedule(TobiasBarkMs, [this](TaskContext context)
        {
            Bark();
            context.Repeat();
        });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TOBIAS_REFUSED_CLICK && !_refused.IsEmpty())
            if (Player* player = ObjectAccessor::GetPlayer(*me, _refused))
                SayToPlayer(me, SAY_TOBIAS_HOLD_YOUR_HORSES, player);
    }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        _refused = guid;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void Bark()
    {
        std::list<Player*> players;
        me->GetPlayerListInGrid(players, sWorld->getFloatConfig(CONFIG_LISTEN_RANGE_SAY));
        players.remove_if([](Player const* player) { return !IsOnEndgame(player); });
        if (players.empty())
            return;

        uint8 const group = _open ? urand(SAY_TOBIAS_FIRST_OPEN, SAY_TOBIAS_LAST_OPEN) : urand(SAY_TOBIAS_HOLD_YOUR_HORSES, SAY_TOBIAS_LAST_SHUT);
        for (Player* player : players)
            SayToPlayer(me, group, player);
    }

    TaskScheduler _scheduler;
    ObjectGuid _refused;
    bool _open = false;
};

// A click that arrives after boarding has shut (the flag was already on the player's screen) gets
// Tobias's answer instead of a hippogryph.
struct npc_gilneas_endgame_parked_hippogryph : public NullCreatureAI
{
    npc_gilneas_endgame_parked_hippogryph(Creature* creature) : NullCreatureAI(creature) { }

    void OnSpellClick(Unit* clicker, bool& result) override
    {
        Player* player = clicker->ToPlayer();
        if (result || !player || !IsOnEndgame(player) || IsEndgameBoardingOpen(me))
            return;

        if (Creature* tobias = me->FindNearestCreature(NPC_TOBIAS_ENDGAME, TobiasHippogryphReach))
        {
            if (!tobias->IsAIEnabled)
                return;

            tobias->AI()->SetGUID(player->GetGUID());
            tobias->AI()->DoAction(ACTION_TOBIAS_REFUSED_CLICK);
        }
    }
};

// NullCreatureAI keeps this AI while the rider charms the hippogryph. It is the rider's minion, so the
// core unsummons it as soon as they are set down.
struct npc_gilneas_endgame_hippogryph : public NullCreatureAI
{
    npc_gilneas_endgame_hippogryph(Creature* creature) : NullCreatureAI(creature)
    {
        SetFlying();
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
            return;

        if (!apply)
        {
            _scheduler.CancelAll();
            _flying = false;
            me->DespawnOrUnsummon();
            return;
        }

        if (!_riderGuid.IsEmpty())
            return;

        _riderGuid = passenger->GetGUID();
        SetFlying();

        // Replaces the join event's spline to the seat table's offset.
        passenger->m_movementInfo.transport.pos.Relocate(EndgameHippogryphSeat.GetPositionX(), EndgameHippogryphSeat.GetPositionY(),
            EndgameHippogryphSeat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit seat(passenger);
        seat.DisableTransportPathTransformations();
        seat.MoveTo(EndgameHippogryphSeat.GetPositionX(), EndgameHippogryphSeat.GetPositionY(), EndgameHippogryphSeat.GetPositionZ(), false, true);
        seat.SetFacing(0.0f);
        seat.SetTransportEnter();
        seat.Launch();

        // Held until it sets off, or the rider could walk it about.
        me->SetControlled(true, UNIT_STATE_ROOT);
        _scheduler.Schedule(EndgameHippogryphDepartMs, [this](TaskContext /*context*/)
        {
            me->SetControlled(false, UNIT_STATE_ROOT);

            // One spline, sent uncompressed: the route spans ~1,250 yd.
            Movement::MoveSplineInit init(me);
            // Launch overwrites the first point with the hippogryph's own position.
            init.Path().emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& node : EndgameHippogryphPath)
                init.Path().emplace_back(node.GetPositionX(), node.GetPositionY(), node.GetPositionZ());
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(EndgameHippogryphSpeed);
            init.Launch();
            _flying = true;
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_flying || !me->movespline->Finalized())
            return;

        // On the rafters: PassengerBoarded takes it from here as the rider gets off.
        _flying = false;
        DoCastSelf(SPELL_HIPPOGRYPH_EJECT_ALL, true);
    }

private:
    void SetFlying()
    {
        me->SetDisableGravity(true);
        me->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
    }

    TaskScheduler _scheduler;
    ObjectGuid _riderGuid;
    bool _flying = false;
};

/*######
## Quest 26706 - Endgame: Lorna Crowley's assault on the Orc Gunship, phase 191
######*/

// Lorna Crowley, two Gilnean Sharpshooters and a Worgen Warrior wait on the gunship's rafters, with
// two more sharpshooters on the upper deck. The ship's own clock runs the assault, so every player
// aboard sees the same one, timed back from the moment the ship sails (D, its departure from the
// anchor node): "Attack!" at D - 120.4 s, "Secure the rafters!" at D - 59.5 s, the rope order at
// D - 43.3 s, and 12 s later Lorna rappels to the deck (Jump 1 into a Gilneas Vehicle Rope), followed
// by her party, while four more worgen join the fight. The two Rope GOs on the rafters can be clicked
// from then on (Jump 2 for the player). On the deck she runs to the bow and at D - 12 s orders the
// Admiral and his Navigator to surrender; 10.9 s later she leads her worgen down through the ship,
// shooting the grunts in her way, to the furnace room. At the ship's node 6 departure she warns that
// it is about to blow. As the ship next draws up at anchor its passengers are reloaded, which brings
// back Lorna's party on the rafters and the crew for the next run.
enum EndgameAssault
{
    NPC_LORNA_CROWLEY_GUNSHIP       = 43566,
    NPC_GUNSHIP_WORGEN_WARRIOR      = 43651,
    NPC_GUNSHIP_SHARPSHOOTER        = 43703,
    NPC_GUNSHIP_GRUNT               = 42141,
    NPC_ADMIRAL_STORMBLOOD          = 43764,
    NPC_GUNSHIP_NAVIGATOR           = 43767,
    NPC_GILNEAS_VEHICLE_ROPE        = 43793,
    NPC_KORM_BONEGRIND              = 43567,

    GO_GUNSHIP_ROPE                 = 204428,
    GO_INCENDIARY_EXPLOSIVES        = 204458,

    // The explosives ride the ship in this phase, which no player has, until Lorna plants them.
    PHASE_EXPLOSIVES_STORED         = 166,

    SPELL_FOR_GILNEAS               = 81790,
    SPELL_ROPE_JUMP_1               = 81421,
    SPELL_ROPE_JUMP_2               = 81422,
    SPELL_ROPE_ANCHOR_1             = 81974,
    SPELL_ROPE_ANCHOR_2             = 81992,
    SPELL_SURRENDER                 = 81875,
    SPELL_SHARPSHOOTER_SHOOT        = 6660,
    SPELL_SHARPSHOOTER_CLEAVE       = 15496,
    SPELL_PLAY_GILNEAS_FINALE_C     = 94504,
    SPELL_PLAY_GILNEAS_FINALE_D     = 94505,
    SPELL_PLAY_GILNEAS_FINALE_E     = 94506,

    SAY_LORNA_ATTACK                = 0,
    SAY_LORNA_SECURE_THE_RAFTERS    = 1,
    SAY_LORNA_ROPES                 = 2,
    SAY_LORNA_HANDS_UP              = 3,
    SAY_LORNA_DOWNSTAIRS            = 4,
    SAY_LORNA_EXPLOSIVES            = 5,
    SAY_LORNA_ONE_BIG_ORC           = 6,
    SAY_LORNA_ABOUT_TO_BLOW         = 7,
    SAY_NAVIGATOR_DABU              = 0,

    // Sent by the rope's ride aura as it lets a creature go on the deck.
    ACTION_ENDGAME_ROPE_LANDED      = 4370301,
    // Sent by the rope's ride aura when the ride never started: two jumpers given the same seat in one
    // update, and the second is turned away still on the rafters.
    ACTION_ENDGAME_ROPE_MISSED      = 4370302,

    // The party's spawns on the rafters and the upper deck (map 749).
    SPAWN_LORNA_GUNSHIP             = 804788,
    SPAWN_SHARPSHOOTER_RAFTERS_PORT = 804812,
    SPAWN_SHARPSHOOTER_RAFTERS_STBD = 804791,
    SPAWN_WORGEN_RAFTERS            = 804795,

    GUNSHIP_EXPLOSION_WARNING_NODE  = 6
};

enum EndgameAssaultBeat
{
    BEAT_RELOAD_PASSENGERS,
    BEAT_ATTACK,
    BEAT_SECURE_THE_RAFTERS,
    BEAT_ROPES,
    BEAT_RAPPEL,
    BEAT_AIM,
    BEAT_HANDS_UP,
    BEAT_DABU,
    BEAT_DOWNSTAIRS,
    BEAT_ABOUT_TO_BLOW,
    BEAT_EXPLOSION
};

// After the anchor arrival; before the ship's departure (the surrender line is the anchor).
uint32 const GunshipReloadAfterArrivalMs    = 1000;
uint32 const GunshipHandsUpBeforeSailMs     = 12000;
int32 const GunshipAttackFromHandsUpMs      = -108400;
int32 const GunshipSecureFromHandsUpMs      = -47500;
int32 const GunshipRopesFromHandsUpMs       = -31300;
int32 const GunshipRappelFromHandsUpMs      = -19300;
int32 const GunshipAimFromHandsUpMs         = -12200;
int32 const GunshipDabuFromHandsUpMs        = 3600;
int32 const GunshipDownstairsFromHandsUpMs  = 10900;

// Offsets on the ship. Rope vehicles on the deck sit below z 60, the two on the rafters near z 85;
// the port ropes (Jump/Rope 1) have y < 0, the starboard ones (2) y > 0, and the one amidships is not a rappel rope.
float const GunshipRopeDeckMaxZ             = 60.0f;
float const GunshipRopeSideMinY             = 5.0f;
float const GunshipRopeSearchRange          = 120.0f;
Milliseconds const GunshipRopeRetryMs(300);
uint8 const GunshipRopeMaxTries             = 5;

float const GunshipRunSpeed                 = 8.0f;
float const GunshipWalkSpeed                = 2.5f;
float const LornaRouteSpeed                 = 6.4f;

Position const LornaRopeSpot            = { 8.03f, 4.48f, 84.83f };
// The deck rope she always comes down; the way to the bow starts at its foot, round the deck's fittings.
Position const LornaDeckRope            = { 8.26f, -12.91f, 34.65f };
Position const LornaBowPath[]           = {
    { 11.70f, -14.46f, 35.02f }, { 12.45f, -13.96f, 35.02f }, { 11.20f, -9.71f, 34.77f }, { 11.20f, -8.21f, 36.02f },
    { 11.70f, -6.71f, 36.02f }, { 14.20f, -6.46f, 36.52f }, { 15.95f, -5.71f, 35.02f }, { 19.95f, -3.96f, 35.27f },
    { 25.20f, -1.71f, 33.52f }, { 25.95f, -1.96f, 32.77f }, { 27.21f, -2.83f, 32.64f }, { 28.20f, -2.93f, 32.24f },
    { 32.64f, 0.0f, 30.89f }, { 32.95f, 0.07f, 31.24f }, { 35.95f, 0.07f, 30.49f }, { 44.22f, -0.07f, 30.14f } };
float const LornaBowFacing              = 0.078f;
Milliseconds const LornaRunToBowMs(9700);
Milliseconds const LornaSecondFinaleMs(6000);
Milliseconds const LornaShotMs(1300);
Milliseconds const LornaOneBigOrcMs(10500);

struct EndgameRouteLeg
{
    std::vector<Position> Points;
    uint32 PauseMs;     // stops on the last point and shoots the grunts round her; 0 = the furnace room
};

// From the bow down through the ship to the furnace room.
std::array<EndgameRouteLeg, 4> const LornaDownstairsRoute = { {
    { { { 35.70f, 3.83f, 30.53f }, { 27.20f, 4.33f, 32.28f }, { 19.95f, 4.83f, 35.28f }, { 12.20f, 5.08f, 34.78f },
        { 7.67f, 6.56f, 34.74f } }, 2500 },
    { { { 5.68f, 8.39f, 34.83f }, { 1.93f, 14.64f, 34.58f }, { -0.81f, 18.73f, 34.41f }, { -4.57f, 20.11f, 34.50f },
        { -8.82f, 21.86f, 33.75f }, { -11.79f, 22.81f, 32.01f }, { -30.10f, 20.40f, 20.99f }, { -31.37f, 19.14f, 20.52f },
        { -37.98f, 16.07f, 16.22f }, { -39.64f, 14.85f, 14.96f }, { -43.98f, 11.69f, 13.17f } }, 4000 },
    { { { -45.60f, 1.86f, 12.27f }, { -31.33f, 0.04f, 10.35f }, { -21.39f, 0.16f, 8.49f }, { -16.14f, 0.16f, 6.74f },
        { -9.16f, -0.14f, 6.07f }, { 14.90f, 0.24f, 6.14f } }, 5000 },
    { { { 18.91f, 0.24f, 7.21f }, { 25.16f, 0.24f, 9.71f }, { 27.92f, 0.23f, 9.78f }, { 51.53f, 0.04f, 10.64f } }, 0 }
} };
Position const LornaFurnaceRoomPath[]   = { { 38.37f, 0.39f, 10.22f }, { 26.43f, 0.49f, 9.74f } };
float const LornaFurnaceRoomFacing      = float(M_PI);
float const LornaEscortTrail            = 1.8f;
Position const LornaEscortFurnacePost   = { 27.59f, 1.87f, 9.74f };

// Korm Bonegrind comes in from the stern of the furnace deck as the explosives are planted, walks
// up the deck untouchable (21.8 s) and turns on Lorna where the deck rises to the furnace room.
Position const KormSpawn                = { -34.26f, -12.94f, 11.59f, 1.187f };
std::vector<Position> const KormWalkPath = {
    { -31.72f, -8.55f, 10.64f }, { -29.28f, -4.37f, 10.03f }, { -25.52f, -0.83f, 9.41f }, { -11.50f, 0.17f, 6.01f },
    { -6.03f, 0.14f, 5.94f }, { 13.33f, 0.14f, 6.16f }
};
uint32 const KormCorpseMs               = 30000;
float const KormDeckMaxDz               = 6.0f;
float const KormFoeRange                = 40.0f;
Milliseconds const KormRetargetMs(1000);

// The decks are 18 yd or more apart (lower 6-13, main 30-36, rafters 85-90 on the ship).
float const GruntDeckMaxDz              = 10.0f;
Milliseconds const GruntRetargetMs(1000);

// The worgen who join at the rappel; the first rides the starboard rope down and follows Lorna.
std::array<Position, 4> const GunshipJoiningWorgen = { {
    { 4.25f, 4.02f, 84.80f, 0.052f },
    { -12.87f, -26.70f, 90.03f, 0.052f },
    { -2.61f, 26.42f, 90.00f, 0.052f },
    { 29.70f, -32.70f, 89.85f, 2.601f }
} };
Position const EscortRopeSpot           = { 7.38f, 5.11f, 84.83f };
Position const SharpshooterPortRopeSpot = { 7.80f, 4.92f, 84.82f };
Position const SharpshooterStbdRopeSpot = { 7.49f, -4.56f, 84.75f };
Position const WorgenRaftersRopeSpot    = { 7.58f, -4.60f, 84.75f };
// Facing the Admiral and the Navigator at the bow.
std::vector<Position> const SharpshooterPortBowPath = { { 29.27f, 3.55f, 31.62f }, { 38.46f, 3.70f, 30.14f } };
float const SharpshooterPortBowFacing   = 6.09f;
std::vector<Position> const SharpshooterStbdBowPath = { { 36.57f, -3.51f, 30.14f } };
float const SharpshooterStbdBowFacing   = 0.047f;
std::vector<Position> const WorgenRaftersDeckPath   = { { 20.45f, -20.71f, 35.59f } };
uint32 const EscortJumpDelayMs          = 1200;
uint32 const SharpshooterJumpDelayMs    = 1700;
uint32 const WorgenRaftersJumpDelayMs   = 2100;
uint32 const RopeLandingTimeoutMs       = 4000;

// Grunts are fought only on the soldier's own deck: on the ship nothing finds a path between decks.
float const GunshipSameDeckMaxDz        = 3.0f;
float const LornaShotMaxDz              = 6.0f;
float const LornaShotRange              = 30.0f;
float const SharpshooterScanRange       = 30.0f;
float const GunshipWorgenScanRange      = 12.0f;
Milliseconds const AssaultScanMs(1500);

static bool IsOnGunshipRafters(Unit const* unit)
{
    return unit->GetTransport() && !unit->GetVehicle() && unit->GetTransOffsetZ() >= GunshipRopeDeckMaxZ;
}

// A spline in the ship's own coordinates, from wherever the mover stands on it.
// The landing spline is left to run out before the next move. Called as the rope lets go, so the whole
// spline is still to run.
static Milliseconds GunshipRopeExitLeft(Unit const* rider)
{
    return Milliseconds((rider->movespline->Finalized() ? 0 : rider->movespline->Duration()) + 200);
}

static void MoveOnGunship(Creature* mover, std::vector<Position> const& points, float speed, bool walk, float facing = -1.0f)
{
    if (!mover->GetTransport() || mover->GetVehicle() || points.empty())
        return;

    Movement::MoveSplineInit init(mover);
    init.DisableTransportPathTransformations();
    // Launch overwrites the first point with the mover's own offset.
    Position const& here = mover->m_movementInfo.transport.pos;
    init.Path().emplace_back(here.GetPositionX(), here.GetPositionY(), here.GetPositionZ());
    for (Position const& point : points)
        init.Path().emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
    init.SetWalk(walk);
    init.SetVelocity(speed);
    if (facing >= 0.0f)
        init.SetFacing(facing);
    init.Launch();
}

// The nearest grunt, or Korm Bonegrind once he fights, on the seeker's deck.
static Creature* FindHordeOnDeck(Creature* seeker, float range, float maxDz)
{
    std::list<Creature*> grunts;
    seeker->GetCreatureListWithEntryInGrid(grunts, NPC_GUNSHIP_GRUNT, range);
    seeker->GetCreatureListWithEntryInGridAppend(grunts, NPC_KORM_BONEGRIND, range);

    Creature* nearest = nullptr;
    float nearestDist = std::numeric_limits<float>::max();
    for (Creature* grunt : grunts)
    {
        if (!grunt->IsAlive() || std::fabs(grunt->GetPositionZ() - seeker->GetPositionZ()) > maxDz || !seeker->IsValidAttackTarget(grunt))
            continue;

        float const dist = seeker->GetExactDist(grunt);
        if (dist < nearestDist)
        {
            nearestDist = dist;
            nearest = grunt;
        }
    }
    return nearest;
}

// A rappel rope: on the deck, a free one on the spell's side at random; on the rafters, the nearest on its side.
static Creature* SelectGunshipRope(Unit* caster, bool deck, bool starboard)
{
    std::list<Creature*> ropes;
    caster->GetCreatureListWithEntryInGrid(ropes, NPC_GILNEAS_VEHICLE_ROPE, GunshipRopeSearchRange);

    std::vector<Creature*> freeRopes;
    Creature* nearest = nullptr;
    float nearestDist = std::numeric_limits<float>::max();
    for (Creature* rope : ropes)
    {
        if (!rope->GetTransport() || !rope->IsAlive())
            continue;

        if ((rope->GetTransOffsetZ() < GunshipRopeDeckMaxZ) != deck)
            continue;

        if (starboard ? rope->GetTransOffsetY() < GunshipRopeSideMinY : rope->GetTransOffsetY() > -GunshipRopeSideMinY)
            continue;

        if (deck)
        {
            Vehicle* kit = rope->GetVehicleKit();
            if (!kit)
                continue;

            for (auto const& seat : kit->Seats)
            {
                if (seat.second.IsEmpty())
                {
                    freeRopes.push_back(rope);
                    break;
                }
            }
        }
        else
        {
            float const dist = caster->GetExactDist2d(rope);
            if (dist < nearestDist)
            {
                nearestDist = dist;
                nearest = rope;
            }
        }
    }

    if (!deck)
        return nearest;

    // Lorna's way to the bow starts at the foot of her own rope.
    if (caster->GetEntry() == NPC_LORNA_CROWLEY_GUNSHIP)
        for (Creature* rope : freeRopes)
            if (rope->m_movementInfo.transport.pos.GetExactDist(&LornaDeckRope) < 1.0f)
                return rope;

    return freeRopes.empty() ? nullptr : Trinity::Containers::SelectRandomContainerElement(freeRopes);
}

// 43703 Gilnean Sharpshooter and 43651 Worgen Warrior on the gunship: they fight the grunts on their
// own deck (a sharpshooter from where it stands, a worgen at close quarters), and the director can
// send them down a rope to a post of their own.
struct npc_gilneas_endgame_assault_soldier : public ScriptedAI
{
    npc_gilneas_endgame_assault_soldier(Creature* creature) : ScriptedAI(creature)
    {
        _ranged = creature->GetEntry() == NPC_GUNSHIP_SHARPSHOOTER;
        if (_ranged)
            SetCombatMovement(false);
    }

    void Reset() override
    {
        _shootTimer = 0;
        _cleaveTimer = urand(3000, 6000);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        _scheduler.CancelAll();
        _scheduler.Schedule(AssaultScanMs, [this](TaskContext context)
        {
            if (_fighting && !me->IsInCombat() && !me->IsInEvadeMode() && !me->GetVehicle() && me->movespline->Finalized())
                if (Creature* grunt = FindHordeOnDeck(me, _ranged ? SharpshooterScanRange : GunshipWorgenScanRange, GunshipSameDeckMaxDz))
                    AttackStart(grunt);
            context.Repeat();
        });
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void AttackStart(Unit* who) override
    {
        if (!_fighting || me->GetVehicle())
            return;

        if (_ranged)
            AttackStartNoMove(who);
        else
            ScriptedAI::AttackStart(who);
    }

    // Back to its post on the ship, not to where it was loaded.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_EnterEvadeMode(why))
            return;

        me->GetMotionMaster()->Clear();
        Reset();
        if (me->GetEntry() == NPC_GUNSHIP_WORGEN_WARRIOR)
            DoCastSelf(SPELL_NO_NPC_DAMAGE_BELOW, true);

        if (_hasPost && me->GetTransport() && me->m_movementInfo.transport.pos.GetExactDist(&_post) > 0.5f)
            MoveOnGunship(me, { _post }, GunshipRunSpeed, false);
    }

    void DoAction(int32 action) override
    {
        if (!_awaitingLanding)
            return;

        if (action == ACTION_ENDGAME_ROPE_LANDED)
            Landed();
        else if (action == ACTION_ENDGAME_ROPE_MISSED)
            RetryJump();
    }

    // Off the rafters: to the rope, then down it after delayMs, then along route to a post. A soldier
    // that does not fight once there holds it whatever comes at it.
    void Rappel(Position const& ropeSpot, float speed, uint32 spellId, uint32 delayMs, std::vector<Position> const& route, float facing, bool fightOnLanding)
    {
        if (_rappelled || me->GetVehicle())
            return;

        _rappelled = true;
        _fighting = false;
        me->AttackStop();
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        MoveOnGunship(me, { ropeSpot }, speed, speed <= GunshipWalkSpeed);

        _route = route;
        _routeFacing = facing;
        _fightOnLanding = fightOnLanding;
        _jumpSpell = spellId;
        _jumpTries = 0;

        _scheduler.Schedule(Milliseconds(delayMs), [this](TaskContext /*context*/)
        {
            Jump();
        });
    }

    // Lorna's escort: kept out of the fight while it follows her.
    void Escort(std::vector<Position> const& points, float speed)
    {
        _fighting = false;
        me->AttackStop();
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        MoveOnGunship(me, points, speed, false);
    }

    // Home moves to the post too: a fight 60 yd from home (the rafters) is dropped at once.
    void HoldAndFight(Position const& post)
    {
        me->SetTransportHomePosition(post);
        _post = post;
        _hasPost = true;
        _movingToPost = true;
        _fightOnArrival = true;
        MoveOnGunship(me, { post }, GunshipRunSpeed, false);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_hasPost && me->GetTransport())
        {
            _post = me->m_movementInfo.transport.pos;
            _hasPost = true;
        }

        if (_movingToPost && me->movespline->Finalized())
        {
            _movingToPost = false;
            if (_fightOnArrival)
                _fighting = true;
        }

        if (!_fighting || !UpdateVictim())
            return;

        Unit* victim = me->GetVictim();
        if (_ranged && !me->IsWithinMeleeRange(victim))
        {
            if (_shootTimer <= diff)
            {
                DoCastVictim(SPELL_SHARPSHOOTER_SHOOT);
                _shootTimer = urand(2500, 3000);
            }
            else
                _shootTimer -= diff;
            return;
        }

        if (_ranged)
        {
            if (_cleaveTimer <= diff)
            {
                DoCastVictim(SPELL_SHARPSHOOTER_CLEAVE);
                _cleaveTimer = urand(4000, 6000);
            }
            else
                _cleaveTimer -= diff;
        }

        DoMeleeAttackIfReady();
    }

private:
    void Jump()
    {
        _awaitingLanding = true;
        ++_jumpTries;
        me->CastSpell(me, _jumpSpell, true);
        _scheduler.Schedule(Milliseconds(RopeLandingTimeoutMs), GROUP_ROPE_LANDING, [this](TaskContext /*context*/)
        {
            if (!_awaitingLanding)
                return;

            if (me->GetVehicle())
                TC_LOG_ERROR("scripts", "npc_gilneas_endgame_assault_soldier: %s is still on its rope after %u ms", me->GetGUID().ToString().c_str(), RopeLandingTimeoutMs);
            else if (IsOnGunshipRafters(me))
                RetryJump();
            else
                Landed();
        });
    }

    // Still on the rafters: the deck route from here would run straight through the ship, so it
    // jumps again, and after too many misses stays up there and fights.
    void RetryJump()
    {
        _scheduler.CancelGroup(GROUP_ROPE_LANDING);
        if (_jumpTries >= GunshipRopeMaxTries)
        {
            TC_LOG_ERROR("scripts", "npc_gilneas_endgame_assault_soldier: %s found no rope after %u tries, staying on the rafters", me->GetGUID().ToString().c_str(), uint32(_jumpTries));
            _awaitingLanding = false;
            _post = me->m_movementInfo.transport.pos;
            _hasPost = true;
            _fighting = true;
            return;
        }

        _scheduler.Schedule(GunshipRopeRetryMs, GROUP_ROPE_LANDING, [this](TaskContext /*context*/)
        {
            Jump();
        });
    }

    void Landed()
    {
        _scheduler.CancelGroup(GROUP_ROPE_LANDING);
        _awaitingLanding = false;
        _scheduler.Schedule(GunshipRopeExitLeft(me), [this](TaskContext /*context*/) { TakePost(); });
    }

    void TakePost()
    {
        if (_route.empty())
        {
            _post = me->m_movementInfo.transport.pos;
            _hasPost = true;
            _fighting = _fightOnLanding;
            return;
        }

        _post = _route.back();
        _hasPost = true;
        _movingToPost = true;
        _fightOnArrival = _fightOnLanding;
        MoveOnGunship(me, _route, GunshipRunSpeed, false, _routeFacing);
    }

    enum { GROUP_ROPE_LANDING = 1 };

    TaskScheduler _scheduler;
    std::vector<Position> _route;
    Position _post;
    float _routeFacing = -1.0f;
    uint32 _jumpSpell = 0;
    uint8 _jumpTries = 0;
    uint32 _shootTimer = 0;
    uint32 _cleaveTimer = 0;
    bool _ranged = false;
    bool _fighting = true;
    bool _rappelled = false;
    bool _awaitingLanding = false;
    bool _fightOnLanding = false;
    bool _fightOnArrival = false;
    bool _movingToPost = false;
    bool _hasPost = false;
};

// 43566 Lorna Crowley on the gunship. She takes no part in the grunts' fights except by shooting
// them where she stops on her way down; the director (the gunship's AI) gives her each beat.
struct npc_gilneas_endgame_lorna : public ScriptedAI
{
    npc_gilneas_endgame_lorna(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        _scheduler.CancelAll();
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->AttackStop();
        me->CombatStop(true);
    }

    void DoAction(int32 action) override
    {
        if (!_onRope)
            return;

        if (action == ACTION_ENDGAME_ROPE_MISSED)
        {
            if (++_jumpTries > GunshipRopeMaxTries)
                return;

            _scheduler.Schedule(GunshipRopeRetryMs, [this](TaskContext /*context*/)
            {
                if (_onRope && IsOnGunshipRafters(me))
                    me->CastSpell(me, SPELL_ROPE_JUMP_1, true);
            });
            return;
        }

        if (action != ACTION_ENDGAME_ROPE_LANDED)
            return;

        _onRope = false;
        _onDeck = true;
    }

    void Say(uint8 group)
    {
        Talk(group);
    }

    bool HasRappelled() const { return _rappelled; }

    void Ropes()
    {
        if (_rappelled)
            return;

        Talk(SAY_LORNA_ROPES);
        DoCastSelf(SPELL_PLAY_GILNEAS_FINALE_C, true);
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        MoveOnGunship(me, { LornaRopeSpot }, GunshipWalkSpeed, true);
    }

    void Rappel(ObjectGuid escort)
    {
        if (_rappelled || me->GetVehicle())
            return;

        _rappelled = true;
        _onRope = true;
        _jumpTries = 0;
        _escort = escort;
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        me->CastSpell(me, SPELL_ROPE_JUMP_1, true);

        _scheduler.Schedule(LornaRunToBowMs, [this](TaskContext context)
        {
            if (me->GetVehicle() || (IsOnGunshipRafters(me) && _jumpTries <= GunshipRopeMaxTries))
            {
                context.Repeat(Milliseconds(500));
                return;
            }

            _onRope = false;
            _onDeck = true;
            MoveOnGunship(me, std::vector<Position>(std::begin(LornaBowPath), std::end(LornaBowPath)), LornaRouteSpeed, false, LornaBowFacing);
        });
    }

    void Downstairs()
    {
        Talk(SAY_LORNA_DOWNSTAIRS);
        DoCastSelf(SPELL_PLAY_GILNEAS_FINALE_D, true);

        // Only from the bow: a Lorna loaded on the rafters mid-run stays there.
        if (!_onDeck || _downstairs)
            return;

        _downstairs = true;
        _scheduler.Schedule(LornaSecondFinaleMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_PLAY_GILNEAS_FINALE_E, true);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            StartLeg(0);
        });
    }

    // Korm Bonegrind turns on her in the furnace room: she fights him where she stands, in melee once
    // he is on her and shooting him until then, whoever he is fighting.
    void FightKorm(Creature* korm)
    {
        _korm = korm->GetGUID();
        _kormShotTimer = 0;
        if (!me->HasAura(SPELL_NO_NPC_DAMAGE_BELOW))
            DoCastSelf(SPELL_NO_NPC_DAMAGE_BELOW, true);
    }

    void KormDown()
    {
        if (_korm.IsEmpty())
            return;

        _korm.Clear();
        me->AttackStop();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_korm.IsEmpty())
            UpdateKormFight(diff);

        if (!_walkingLeg || !me->movespline->Finalized())
            return;

        _walkingLeg = false;
        LegDone();
    }

private:
    void UpdateKormFight(uint32 diff)
    {
        Creature* korm = ObjectAccessor::GetCreature(*me, _korm);
        if (!korm || !korm->IsAlive() || !me->IsValidAttackTarget(korm))
        {
            KormDown();
            return;
        }

        if (me->GetVictim() != korm)
            me->Attack(korm, true);

        if (me->IsWithinMeleeRange(korm))
        {
            if (me->isAttackReady())
                me->SetFacingToObject(korm);
            DoMeleeAttackIfReady();
            return;
        }

        if (_kormShotTimer > diff)
        {
            _kormShotTimer -= diff;
            return;
        }

        _kormShotTimer = uint32(LornaShotMs.count());
        if (me->IsWithinDistInMap(korm, LornaShotRange) && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            me->SetFacingToObject(korm);
            DoCast(korm, SPELL_LORNA_SHOOT);
        }
    }

    void StartLeg(uint8 leg)
    {
        _leg = leg;
        _walkingLeg = true;
        EndgameRouteLeg const& route = LornaDownstairsRoute[leg];
        MoveOnGunship(me, route.Points, LornaRouteSpeed, false);

        // The escort stops short behind her on each leg.
        if (Creature* escort = GetEscort())
        {
            std::vector<Position> points = route.Points;
            Position const& last = points.back();
            Position const& prev = points.size() > 1 ? points[points.size() - 2] : me->m_movementInfo.transport.pos;
            float const dx = last.GetPositionX() - prev.GetPositionX();
            float const dy = last.GetPositionY() - prev.GetPositionY();
            float const length = std::sqrt(dx * dx + dy * dy);
            if (length > LornaEscortTrail)
                points.back().Relocate(last.GetPositionX() - dx / length * LornaEscortTrail, last.GetPositionY() - dy / length * LornaEscortTrail, last.GetPositionZ());

            if (npc_gilneas_endgame_assault_soldier* ai = CAST_AI(npc_gilneas_endgame_assault_soldier, escort->AI()))
                ai->Escort(points, LornaRouteSpeed);
        }
    }

    void LegDone()
    {
        EndgameRouteLeg const& route = LornaDownstairsRoute[_leg];
        if (!route.PauseMs)
        {
            ReachFurnaceRoom();
            return;
        }

        Shoot();
        uint32 const shots = route.PauseMs / uint32(LornaShotMs.count());
        for (uint32 shot = 1; shot < shots; ++shot)
            _scheduler.Schedule(LornaShotMs * shot, [this](TaskContext /*context*/) { Shoot(); });

        uint8 const next = _leg + 1;
        _scheduler.Schedule(Milliseconds(route.PauseMs), [this, next](TaskContext /*context*/) { StartLeg(next); });
    }

    void Shoot()
    {
        if (Creature* grunt = FindHordeOnDeck(me, LornaShotRange, LornaShotMaxDz))
        {
            me->SetFacingToObject(grunt);
            DoCast(grunt, SPELL_LORNA_SHOOT);
        }
    }

    // She plants the explosives at the furnace, and Korm Bonegrind comes up the deck for her. The
    // explosives and Korm go with the ship's other passengers as it draws up at anchor.
    void ReachFurnaceRoom()
    {
        if (Transport* ship = me->GetTransport())
        {
            for (WorldObject* passenger : ship->GetStaticPassengers())
            {
                GameObject* explosives = passenger->ToGameObject();
                if (!explosives || explosives->GetEntry() != GO_INCENDIARY_EXPLOSIVES)
                    continue;

                PhasingHandler::AddPhase(explosives, PHASE_ENDGAME, false);
                PhasingHandler::RemovePhase(explosives, PHASE_EXPLOSIVES_STORED, true);
            }

            if (!ship->SummonPassenger(NPC_KORM_BONEGRIND, KormSpawn, TEMPSUMMON_CORPSE_TIMED_DESPAWN, nullptr, KormCorpseMs, me))
                TC_LOG_ERROR("scripts", "npc_gilneas_endgame_lorna: %s could not bring Korm Bonegrind aboard", me->GetGUID().ToString().c_str());
        }

        Talk(SAY_LORNA_EXPLOSIVES);
        MoveOnGunship(me, std::vector<Position>(std::begin(LornaFurnaceRoomPath), std::end(LornaFurnaceRoomPath)), GunshipWalkSpeed, true, LornaFurnaceRoomFacing);

        if (Creature* escort = GetEscort())
            if (npc_gilneas_endgame_assault_soldier* ai = CAST_AI(npc_gilneas_endgame_assault_soldier, escort->AI()))
                ai->HoldAndFight(LornaEscortFurnacePost);

        _scheduler.Schedule(LornaOneBigOrcMs, [this](TaskContext /*context*/) { Talk(SAY_LORNA_ONE_BIG_ORC); });
    }

    Creature* GetEscort() const
    {
        if (_escort.IsEmpty())
            return nullptr;

        Creature* escort = ObjectAccessor::GetCreature(*me, _escort);
        return escort && escort->IsAlive() && escort->IsAIEnabled ? escort : nullptr;
    }

    TaskScheduler _scheduler;
    ObjectGuid _escort;
    ObjectGuid _korm;
    uint32 _kormShotTimer = 0;
    uint8 _leg = 0;
    uint8 _jumpTries = 0;
    bool _rappelled = false;
    bool _onRope = false;
    bool _onDeck = false;
    bool _downstairs = false;
    bool _walkingLeg = false;
};

// 43567 Korm Bonegrind, brought aboard by Lorna as she plants the explosives. He walks up the furnace
// deck untouchable, then fights whoever has hurt him most on that deck, Lorna when nobody has. He
// picks his foes himself (passive): nothing finds a path between decks on the ship, so a foe on
// another deck is ignored, and he never leaves the furnace room until the ship goes down.
struct npc_gilneas_endgame_korm : public ScriptedAI
{
    npc_gilneas_endgame_korm(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _lorna = summoner->GetGUID();
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void AttackStart(Unit* who) override
    {
        if (_engaged && IsFoeOnDeck(who))
            ScriptedAI::AttackStart(who);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_engaged)
            HoldGround();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* lorna = GetLorna())
            if (npc_gilneas_endgame_lorna* ai = CAST_AI(npc_gilneas_endgame_lorna, lorna->AI()))
                ai->KormDown();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_walkStarted)
        {
            _walkStarted = true;
            MoveOnGunship(me, KormWalkPath, GunshipWalkSpeed, true);
            return;
        }

        if (!_engaged)
        {
            if (me->movespline->Finalized())
                Engage();
            return;
        }

        if (_retargetTimer <= diff)
        {
            _retargetTimer = uint32(KormRetargetMs.count());
            Retarget();
        }
        else
            _retargetTimer -= diff;

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    void Engage()
    {
        _engaged = true;
        me->SetReactState(REACT_PASSIVE);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetTransportHomePosition(me->m_movementInfo.transport.pos);

        if (Creature* lorna = GetLorna())
            if (npc_gilneas_endgame_lorna* ai = CAST_AI(npc_gilneas_endgame_lorna, lorna->AI()))
                ai->FightKorm(me);

        Retarget();
    }

    // The foe on his deck with the most threat; he keeps his victim until another has 10 % more.
    void Retarget()
    {
        Unit* victim = me->GetVictim();
        Unit* best = nullptr;
        float bestThreat = 0.0f;
        float victimThreat = -1.0f;
        for (HostileReference* ref : me->getThreatManager().getThreatList())
        {
            Unit* foe = ref->getTarget();
            if (!IsFoeOnDeck(foe))
                continue;

            if (foe == victim)
                victimThreat = ref->getThreat();

            if (!best || ref->getThreat() > bestThreat)
            {
                best = foe;
                bestThreat = ref->getThreat();
            }
        }

        if (victimThreat >= 0.0f && bestThreat <= victimThreat * 1.1f)
            return;

        if (!best)
        {
            if (IsFoeOnDeck(victim))
                return;

            Creature* lorna = GetLorna();
            if (IsFoeOnDeck(lorna))
                best = lorna;
        }

        if (best == victim)
            return;

        if (!best)
        {
            HoldGround();
            return;
        }

        ScriptedAI::AttackStart(best);
    }

    void HoldGround()
    {
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
    }

    bool IsFoeOnDeck(Unit* who) const
    {
        return who && who->IsAlive() && who->IsInMap(me) && me->IsValidAttackTarget(who)
            && std::fabs(who->GetPositionZ() - me->GetPositionZ()) <= KormDeckMaxDz && me->GetExactDist2d(who) <= KormFoeRange;
    }

    Creature* GetLorna() const
    {
        Creature* lorna = _lorna.IsEmpty() ? nullptr : ObjectAccessor::GetCreature(*me, _lorna);
        return lorna && lorna->IsAlive() && lorna->IsAIEnabled ? lorna : nullptr;
    }

    ObjectGuid _lorna;
    uint32 _retargetTimer = 0;
    bool _walkStarted = false;
    bool _engaged = false;
};

// 42141 Gunship Grunt: fights only foes aboard the ship and on its own deck. Nothing finds a path
// between decks, and a chase after someone the server does not have on the ship takes its height from
// the sea below, so either would walk the grunt through the hull. Anyone else is left alone: the grunt
// holds its ground until a foe comes to its deck, and goes home when none is left.
struct npc_gilneas_endgame_grunt : public ScriptedAI
{
    npc_gilneas_endgame_grunt(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _retargetTimer = 0;
    }

    void AttackStart(Unit* who) override
    {
        if (IsFoeOnDeck(who))
            ScriptedAI::AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
            return;

        if (_retargetTimer <= diff)
        {
            _retargetTimer = uint32(GruntRetargetMs.count());
            Retarget();
        }
        else
            _retargetTimer -= diff;

        if (IsFoeOnDeck(me->GetVictim()))
            DoMeleeAttackIfReady();
    }

private:
    // The foe on its deck with the most threat; it keeps its victim until another has 10 % more.
    void Retarget()
    {
        if (me->getThreatManager().isThreatListEmpty())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        Unit* victim = me->GetVictim();
        Unit* best = nullptr;
        float bestThreat = 0.0f;
        float victimThreat = -1.0f;
        for (HostileReference* ref : me->getThreatManager().getThreatList())
        {
            Unit* foe = ref->getTarget();
            if (!IsFoeOnDeck(foe))
                continue;

            if (foe == victim)
                victimThreat = ref->getThreat();

            if (!best || ref->getThreat() > bestThreat)
            {
                best = foe;
                bestThreat = ref->getThreat();
            }
        }

        if (!best)
        {
            if (victim || !me->movespline->Finalized())
            {
                me->AttackStop();
                me->GetMotionMaster()->Clear();
                me->StopMoving();
            }
            return;
        }

        if (best == victim || (victimThreat >= 0.0f && bestThreat <= victimThreat * 1.1f))
            return;

        ScriptedAI::AttackStart(best);
    }

    bool IsFoeOnDeck(Unit* who) const
    {
        return who && who->IsAlive() && who->IsInMap(me) && !who->GetVehicle() && who->GetTransport()
            && who->GetTransport() == me->GetTransport() && me->IsValidAttackTarget(who)
            && std::fabs(who->GetTransOffsetZ() - me->GetTransOffsetZ()) <= GruntDeckMaxDz;
    }

    uint32 _retargetTimer = 0;
};

/*######
## Quest 26706 - Endgame: the explosion and the Wyverns home, phase 191
######*/

// As the ship leaves node 7 of its path it blows: the 42 Generic Triggers (Gigantic AOI) round the
// ship go off over ~10 s, and the Generic Trigger on the deck force-casts Summon Wyvern on every
// living player aboard. That gives the kill credit and a Wyvern the player is seated on (the
// summon's own ride spell 95869 does not exist here, so the core seats them with 46598). The wyvern
// hangs where the ship was for 2.8 s while it goes down, circles once or twice at 16 yd/s, moves its
// rider to its second seat and flies them home at 24 yd/s to Keel Harbor, where it sets them down.
enum EndgameExplosion
{
    NPC_GUNSHIP_EXPLOSION_TRIGGER   = 43718,
    NPC_GUNSHIP_WYVERN_TRIGGER      = 40350,

    SPELL_COSMETIC_HUGE_EXPLOSION   = 46225,
    SPELL_GUNSHIP_EXPLOSION         = 69111,
    SPELL_GUNSHIP_EXPLOSION_WATER   = 78293,
    SPELL_FINALE_EXPLOSION          = 81774,
    SPELL_FORCE_CAST_SUMMON_WYVERN  = 81780,

    // The one trigger that also sets off the Finale Explosion, amidships on the deck.
    SPAWN_FINALE_EXPLOSION_TRIGGER  = 804779,

    GUNSHIP_EXPLOSION_NODE          = 7,

    SEAT_WYVERN_CIRCLE              = 0,
    SEAT_WYVERN_HOME                = 1
};

// Each trigger goes off four times, the first 1-3.3 s after the explosion and then every 1.2-2.5 s.
uint32 const ExplosionStartMinMs        = 1000;
uint32 const ExplosionStartMaxMs        = 3300;
uint32 const ExplosionStepMinMs         = 1200;
uint32 const ExplosionStepMaxMs         = 2500;
uint8 const ExplosionSteps              = 4;

// Where the rider sits on the wyvern's back, in both seats; the seat table alone puts them inside it.
Position const EndgameWyvernSeat        = { 0.031981125f, 0.0f, 1.3445607f };
Milliseconds const WyvernHoldMs(2800);
Milliseconds const WyvernSeatChangeMs(1200);
Milliseconds const WyvernBoardTimeoutMs(5000);
float const WyvernCircleSpeed           = 16.0f;
float const WyvernHomeSpeed             = 24.0f;

std::array<Position, 4> const WyvernCirclePath = { {
    {  -956.247f, 1610.58f, 117.408f },
    {  -979.135f, 1611.31f, 125.992f },
    {  -985.590f, 1631.31f, 126.492f },
    {  -991.998f, 1698.18f, 144.714f }
} };

// Over Gilneas to Keel Harbor.
std::array<Position, 4> const WyvernHomePath = { {
    { -1053.78f, 1766.91f, 81.0126f },
    { -1171.05f, 1877.87f, 81.0126f },
    { -1315.28f, 2030.00f, 63.7347f },
    { -1336.09f, 2097.85f, 14.5958f }
} };

// A player seated on a wyvern stays in the ship's passenger list, which would carry them along when the
// ship moves once they are off the wyvern. Taken off it here, keeping the seat the vehicle has set.
static void LeaveGunship(Unit* passenger)
{
    Transport* ship = passenger->GetTransport();
    if (!ship)
        return;

    MovementInfo::TransportInfo const seat = passenger->m_movementInfo.transport;
    ship->RemovePassenger(passenger);
    passenger->m_movementInfo.transport = seat;
}

// 81780 Force Cast Summon Wyvern: the players aboard, not everything within 200 yd of the trigger.
class spell_gilneas_endgame_summon_wyvern : public SpellScript
{
    PrepareSpellScript(spell_gilneas_endgame_summon_wyvern);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Transport* ship = GetCaster()->GetTransport();
        targets.remove_if([ship](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !ship || !player || !player->IsAlive() || player->GetTransport() != ship;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gilneas_endgame_summon_wyvern::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 43713 Wyvern, summoned under its rider. NullCreatureAI keeps this AI while the rider charms it. It is
// the rider's minion, so the core unsummons it as soon as they are set down.
struct npc_gilneas_endgame_wyvern : public NullCreatureAI
{
    npc_gilneas_endgame_wyvern(Creature* creature) : NullCreatureAI(creature)
    {
        SetFlying();

        _scheduler.Schedule(WyvernBoardTimeoutMs, [this](TaskContext /*context*/)
        {
            if (_riderGuid.IsEmpty())
                me->DespawnOrUnsummon();
        });
    }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        if (passenger->GetTypeId() != TYPEID_PLAYER)
            return;

        if (!apply)
        {
            // Moving to the second seat the rider moves themself again, and the root the first join
            // sent went out while they were moving the wyvern: gravity off and the root again, as their own.
            if (_changingSeat && seatId == SEAT_WYVERN_CIRCLE)
            {
                passenger->SetDisableGravity(true);
                passenger->ClearUnitState(UNIT_STATE_ROOT);
                passenger->SetControlled(true, UNIT_STATE_ROOT);
                return;
            }

            _scheduler.CancelAll();
            _state = STATE_NONE;
            me->DespawnOrUnsummon();
            return;
        }

        Reseat(passenger);

        if (seatId == SEAT_WYVERN_HOME && _changingSeat)
        {
            _changingSeat = false;
            FlyHome();
            return;
        }

        if (!_riderGuid.IsEmpty())
            return;

        _riderGuid = passenger->GetGUID();
        LeaveGunship(passenger);
        passenger->CombatStop();
        SetFlying();

        // Held while the ship goes down beneath it.
        me->SetControlled(true, UNIT_STATE_ROOT);
        _scheduler.Schedule(WyvernHoldMs, [this](TaskContext /*context*/)
        {
            me->SetControlled(false, UNIT_STATE_ROOT);
            _passesLeft = urand(1, 2);
            Fly(WyvernCirclePath, WyvernCircleSpeed);
            _state = STATE_CIRCLING;
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_state == STATE_NONE || !me->movespline->Finalized())
            return;

        if (_state == STATE_CIRCLING)
        {
            _state = STATE_NONE;
            if (--_passesLeft > 0)
            {
                Fly(WyvernCirclePath, WyvernCircleSpeed);
                _state = STATE_CIRCLING;
                return;
            }

            _scheduler.Schedule(WyvernSeatChangeMs, [this](TaskContext /*context*/)
            {
                ChangeToHomeSeat();
            });
            return;
        }

        // Over Keel Harbor: PassengerBoarded takes it from here as the rider gets off.
        _state = STATE_NONE;
        if (Player* rider = GetRider())
        {
            // Before the exit, or a rider without gravity counts as flying and gets the vehicle's Parachute.
            rider->SetDisableGravity(false);
            LeaveGunship(rider);
        }
        DoCastSelf(SPELL_HIPPOGRYPH_EJECT_ALL, true);
    }

private:
    enum WyvernState
    {
        STATE_NONE,
        STATE_CIRCLING,
        STATE_HOMING
    };

    void SetFlying()
    {
        me->SetDisableGravity(true);
        me->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
    }

    Player* GetRider() const
    {
        Player* rider = _riderGuid.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*me, _riderGuid);
        return rider && rider->GetVehicleBase() == me ? rider : nullptr;
    }

    // Replaces the join event's spline to the seat table's offset.
    static void Reseat(Unit* passenger)
    {
        passenger->m_movementInfo.transport.pos.Relocate(EndgameWyvernSeat.GetPositionX(), EndgameWyvernSeat.GetPositionY(),
            EndgameWyvernSeat.GetPositionZ(), 0.0f);

        Movement::MoveSplineInit seat(passenger);
        seat.DisableTransportPathTransformations();
        seat.MoveTo(EndgameWyvernSeat.GetPositionX(), EndgameWyvernSeat.GetPositionY(), EndgameWyvernSeat.GetPositionZ(), false, true);
        seat.SetFacing(0.0f);
        seat.SetTransportEnter();
        seat.Launch();
    }

    // One smooth spline, sent uncompressed: the way home spans ~570 yd.
    void Fly(std::array<Position, 4> const& path, float speed)
    {
        Movement::MoveSplineInit init(me);
        // Launch overwrites the first point with the wyvern's own position.
        init.Path().emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (Position const& node : path)
            init.Path().emplace_back(node.GetPositionX(), node.GetPositionY(), node.GetPositionZ());
        init.SetFly();
        init.SetSmooth();
        init.SetUncompressed();
        init.SetVelocity(speed);
        init.Launch();
    }

    void ChangeToHomeSeat()
    {
        Player* rider = GetRider();
        if (!rider)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // The seat change re-amounts the ride aura (a second ride aura from the same rider would
        // fail the core's one-vehicle assert); the new seat's join sends it home.
        _changingSeat = true;
        rider->ChangeSeat(SEAT_WYVERN_HOME);

        // A seat change the core refused leaves the rider where they are: home all the same.
        _scheduler.Schedule(WyvernSeatChangeMs, [this](TaskContext /*context*/)
        {
            if (!_changingSeat)
                return;

            _changingSeat = false;
            FlyHome();
        });
    }

    void FlyHome()
    {
        Fly(WyvernHomePath, WyvernHomeSpeed);
        _state = STATE_HOMING;
    }

    TaskScheduler _scheduler;
    ObjectGuid _riderGuid;
    WyvernState _state = STATE_NONE;
    uint8 _passesLeft = 0;
    bool _changingSeat = false;
};

// 203428 Orc Gunship: the director. Each beat fires once per loop as the ship's timer passes it, on
// whichever of Lorna's party is loaded (passengers exist only while a player is near the ship).
struct go_gilneas_endgame_gunship : public GameObjectAI
{
    go_gilneas_endgame_gunship(GameObject* go) : GameObjectAI(go) { }

    void InitializeAI() override
    {
        _beats.clear();
        _period = 0;

        Transport* ship = go->ToTransport();
        if (!ship || !ship->GetTransportPeriod())
            return;

        KeyFrame const* anchor = nullptr;
        KeyFrame const* warning = nullptr;
        KeyFrame const* explosion = nullptr;
        for (KeyFrame const& frame : ship->GetKeyFrames())
        {
            if (frame.Node->NodeIndex == EndgameGunshipAnchorNode)
                anchor = &frame;
            else if (frame.Node->NodeIndex == GUNSHIP_EXPLOSION_WARNING_NODE)
                warning = &frame;
            else if (frame.Node->NodeIndex == GUNSHIP_EXPLOSION_NODE)
                explosion = &frame;
        }

        if (!anchor || !warning || !explosion || anchor->DepartureTime < anchor->ArriveTime + GunshipHandsUpBeforeSailMs - GunshipAttackFromHandsUpMs)
        {
            TC_LOG_ERROR("scripts", "go_gilneas_endgame_gunship: the path of %u has no usable anchor (node %u) or node %u or %u", go->GetEntry(), EndgameGunshipAnchorNode, GUNSHIP_EXPLOSION_WARNING_NODE, GUNSHIP_EXPLOSION_NODE);
            return;
        }

        _period = ship->GetTransportPeriod();
        uint32 const handsUp = anchor->DepartureTime - GunshipHandsUpBeforeSailMs;
        _beats =
        {
            { anchor->ArriveTime + GunshipReloadAfterArrivalMs, BEAT_RELOAD_PASSENGERS },
            { handsUp + GunshipAttackFromHandsUpMs, BEAT_ATTACK },
            { handsUp + GunshipSecureFromHandsUpMs, BEAT_SECURE_THE_RAFTERS },
            { handsUp + GunshipRopesFromHandsUpMs, BEAT_ROPES },
            { handsUp + GunshipRappelFromHandsUpMs, BEAT_RAPPEL },
            { handsUp + GunshipAimFromHandsUpMs, BEAT_AIM },
            { handsUp, BEAT_HANDS_UP },
            { handsUp + GunshipDabuFromHandsUpMs, BEAT_DABU },
            { handsUp + GunshipDownstairsFromHandsUpMs, BEAT_DOWNSTAIRS },
            { warning->DepartureTime, BEAT_ABOUT_TO_BLOW },
            { explosion->DepartureTime, BEAT_EXPLOSION }
        };
        _last = ship->GetTimer() % _period;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!_period)
            return;

        Transport* ship = go->ToTransport();
        uint32 const now = ship->GetTimer() % _period;
        if (now == _last)
            return;

        for (std::pair<uint32, EndgameAssaultBeat> const& beat : _beats)
        {
            bool const passed = _last < now ? (beat.first > _last && beat.first <= now) : (beat.first > _last || beat.first <= now);
            if (passed)
                Fire(ship, beat.second);
        }
        _last = now;
    }

private:
    void Fire(Transport* ship, EndgameAssaultBeat beat)
    {
        if (beat == BEAT_RELOAD_PASSENGERS)
        {
            // Unloaded now, loaded again by the ship itself while it waits here with a player near.
            if (!ship->GetStaticPassengers().empty())
                ship->UnloadStaticPassengers();
            return;
        }

        Creature* lorna = nullptr;
        Creature* admiral = nullptr;
        Creature* navigator = nullptr;
        Creature* wyvernTrigger = nullptr;
        std::vector<Creature*> soldiers;
        std::vector<Creature*> explosionTriggers;
        std::vector<GameObject*> ropes;
        for (WorldObject* passenger : ship->GetStaticPassengers())
        {
            if (GameObject* rope = passenger->ToGameObject())
            {
                if (rope->GetEntry() == GO_GUNSHIP_ROPE)
                    ropes.push_back(rope);
                continue;
            }

            Creature* creature = passenger->ToCreature();
            if (!creature || !creature->IsAlive() || !creature->IsAIEnabled)
                continue;

            switch (creature->GetEntry())
            {
                case NPC_LORNA_CROWLEY_GUNSHIP: lorna = creature; break;
                case NPC_ADMIRAL_STORMBLOOD: admiral = creature; break;
                case NPC_GUNSHIP_NAVIGATOR: navigator = creature; break;
                case NPC_GUNSHIP_WYVERN_TRIGGER: wyvernTrigger = creature; break;
                case NPC_GUNSHIP_EXPLOSION_TRIGGER: explosionTriggers.push_back(creature); break;
                case NPC_GUNSHIP_SHARPSHOOTER:
                case NPC_GUNSHIP_WORGEN_WARRIOR: soldiers.push_back(creature); break;
                default: break;
            }
        }

        npc_gilneas_endgame_lorna* lornaAI = lorna ? CAST_AI(npc_gilneas_endgame_lorna, lorna->AI()) : nullptr;
        if (lorna && !lornaAI)
            TC_LOG_ERROR("scripts", "go_gilneas_endgame_gunship: %s does not run npc_gilneas_endgame_lorna", lorna->GetGUID().ToString().c_str());

        switch (beat)
        {
            case BEAT_ATTACK:
                if (lornaAI)
                    lornaAI->Say(SAY_LORNA_ATTACK);
                break;
            case BEAT_SECURE_THE_RAFTERS:
                if (lornaAI)
                    lornaAI->Say(SAY_LORNA_SECURE_THE_RAFTERS);
                break;
            case BEAT_ROPES:
                if (lornaAI)
                    lornaAI->Ropes();
                break;
            case BEAT_RAPPEL:
            {
                // Without Lorna the passengers are not loaded, and a summon now would stop them loading.
                if (!lornaAI || lornaAI->HasRappelled())
                    break;

                for (GameObject* rope : ropes)
                    rope->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                ObjectGuid escortGuid;
                for (Position const& spot : GunshipJoiningWorgen)
                {
                    TempSummon* worgen = ship->SummonPassenger(NPC_GUNSHIP_WORGEN_WARRIOR, spot, TEMPSUMMON_MANUAL_DESPAWN);
                    if (!worgen)
                        continue;

                    worgen->CastSpell(worgen, SPELL_NO_NPC_DAMAGE_BELOW, true);
                    if (!escortGuid.IsEmpty())
                        continue;

                    escortGuid = worgen->GetGUID();
                    if (npc_gilneas_endgame_assault_soldier* ai = CAST_AI(npc_gilneas_endgame_assault_soldier, worgen->AI()))
                        ai->Rappel(EscortRopeSpot, GunshipRunSpeed, SPELL_ROPE_JUMP_2, EscortJumpDelayMs, {}, -1.0f, false);
                }

                lornaAI->Rappel(escortGuid);

                for (Creature* soldier : soldiers)
                {
                    npc_gilneas_endgame_assault_soldier* ai = CAST_AI(npc_gilneas_endgame_assault_soldier, soldier->AI());
                    if (!ai)
                        continue;

                    switch (soldier->GetSpawnId())
                    {
                        case SPAWN_SHARPSHOOTER_RAFTERS_PORT:
                            ai->Rappel(SharpshooterPortRopeSpot, GunshipRunSpeed, SPELL_ROPE_JUMP_1, SharpshooterJumpDelayMs, SharpshooterPortBowPath, SharpshooterPortBowFacing, false);
                            break;
                        case SPAWN_SHARPSHOOTER_RAFTERS_STBD:
                            ai->Rappel(SharpshooterStbdRopeSpot, GunshipRunSpeed, SPELL_ROPE_JUMP_1, SharpshooterJumpDelayMs, SharpshooterStbdBowPath, SharpshooterStbdBowFacing, false);
                            break;
                        case SPAWN_WORGEN_RAFTERS:
                            ai->Rappel(WorgenRaftersRopeSpot, GunshipWalkSpeed, SPELL_ROPE_JUMP_1, WorgenRaftersJumpDelayMs, WorgenRaftersDeckPath, -1.0f, true);
                            break;
                        default:
                            break;
                    }
                }
                break;
            }
            case BEAT_AIM:
                for (Creature* soldier : soldiers)
                    if (soldier->GetSpawnId() == SPAWN_SHARPSHOOTER_RAFTERS_PORT || soldier->GetSpawnId() == SPAWN_SHARPSHOOTER_RAFTERS_STBD)
                        soldier->HandleEmoteCommand(EMOTE_ONESHOT_READY_RIFLE);
                break;
            case BEAT_HANDS_UP:
                if (lornaAI)
                    lornaAI->Say(SAY_LORNA_HANDS_UP);
                if (admiral)
                    admiral->CastSpell(admiral, SPELL_SURRENDER, true);
                if (navigator)
                    navigator->CastSpell(navigator, SPELL_SURRENDER, true);
                break;
            case BEAT_DABU:
                if (navigator)
                    sCreatureTextMgr->SendChat(navigator, SAY_NAVIGATOR_DABU);
                break;
            case BEAT_DOWNSTAIRS:
                if (lornaAI)
                    lornaAI->Downstairs();
                break;
            case BEAT_ABOUT_TO_BLOW:
                if (lornaAI)
                    lornaAI->Say(SAY_LORNA_ABOUT_TO_BLOW);
                break;
            case BEAT_EXPLOSION:
                Explode(wyvernTrigger, explosionTriggers);
                break;
            default:
                break;
        }
    }

    // Everyone aboard gets a wyvern at once; the triggers then go off round the ship.
    void Explode(Creature* wyvernTrigger, std::vector<Creature*> const& explosionTriggers)
    {
        if (wyvernTrigger)
            wyvernTrigger->CastSpell(wyvernTrigger, SPELL_FORCE_CAST_SUMMON_WYVERN, true);

        for (Creature* trigger : explosionTriggers)
        {
            ObjectGuid const guid = trigger->GetGUID();
            bool const finale = trigger->GetSpawnId() == SPAWN_FINALE_EXPLOSION_TRIGGER;
            uint32 at = urand(ExplosionStartMinMs, ExplosionStartMaxMs);
            for (uint8 step = 0; step < ExplosionSteps; ++step)
            {
                _scheduler.Schedule(Milliseconds(at), [this, guid, step, finale](TaskContext /*context*/)
                {
                    Creature* trigger = ObjectAccessor::GetCreature(*go, guid);
                    if (!trigger || !trigger->IsAlive())
                        return;

                    switch (step)
                    {
                        case 0:
                        case 3:
                            trigger->CastSpell(trigger, SPELL_COSMETIC_HUGE_EXPLOSION, true);
                            break;
                        case 1:
                            trigger->CastSpell(trigger, SPELL_GUNSHIP_EXPLOSION_WATER, true);
                            break;
                        case 2:
                            if (finale)
                                trigger->CastSpell(trigger, SPELL_FINALE_EXPLOSION, true);
                            break;
                        default:
                            break;
                    }
                    trigger->CastSpell(trigger, SPELL_GUNSHIP_EXPLOSION, true);
                });
                at += urand(ExplosionStepMinMs, ExplosionStepMaxMs);
            }
        }
    }

    TaskScheduler _scheduler;
    std::vector<std::pair<uint32, EndgameAssaultBeat>> _beats;
    uint32 _period = 0;
    uint32 _last = 0;
};

// 204428 Rope on the rafters: while it can be clicked, the player rappels down a starboard rope.
struct go_gilneas_endgame_rope : public GameObjectAI
{
    go_gilneas_endgame_rope(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE) || !player->IsAlive() || player->GetVehicle())
            return true;

        go->UseDoorOrButton();
        player->CastSpell(player, SPELL_ROPE_JUMP_2, true);
        return true;
    }
};

// 81421 Jump 1 / 81422 Jump 2: down a port / starboard rope to the deck. A creature set down by the
// rope is left to the exit's own short fall to the deck where the rope stands.
// The line (Rope 1/2, a 2 s channel) is not triggered here: seating the rider a tick later interrupts
// every channel it has, so the rope cast it once the rider is aboard (npc_gilneas_endgame_rope).
class spell_gilneas_endgame_rope_jump : public SpellScript
{
    PrepareSpellScript(spell_gilneas_endgame_rope_jump);

    void SelectRope(WorldObject*& target)
    {
        if (Creature* rope = SelectGunshipRope(GetCaster(), true, GetSpellInfo()->Id == SPELL_ROPE_JUMP_2))
            target = rope;
    }

    void SkipLine(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_gilneas_endgame_rope_jump::SelectRope, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
        OnEffectLaunch += SpellEffectFn(spell_gilneas_endgame_rope_jump::SkipLine, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_gilneas_endgame_rope_jump::SkipLine, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// Riders go down the rope with gravity off, as the seat does not do it: with gravity a player's client
// drops out of the seat at once while the server holds them on the rope (creature templates skip the
// per-tick movement flag update, or that would turn gravity back on). Gravity comes back just before the
// exit, or the exit would take the rider for flying and open a parachute.
// A creature is not given the core's exit spline: it names the ship, not the rope, so the client never
// takes the model off the seat, and it runs on the spot there while the creature moves on. It is set
// down onto the ship instead, where the rope stands.
class spell_gilneas_endgame_rope_jump_aura : public AuraScript
{
    PrepareAuraScript(spell_gilneas_endgame_rope_jump_aura);

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->SetDisableGravity(true);
    }

    void BeforeRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        caster->SetDisableGravity(false);

        Unit* rope = GetTarget();
        if (caster->GetTypeId() != TYPEID_UNIT || caster->GetVehicleBase() != rope || !rope->GetTransport())
            return;

        // The default handler's work, without its exit spline; AfterRemove does not run once prevented.
        PreventDefaultAction();
        rope->GetVehicleKit()->RemovePendingEventsForPassenger(caster);
        rope->GetVehicleKit()->RemovePassenger(caster);
        caster->SetControlled(false, UNIT_STATE_ROOT);

        Position const spot = caster->m_movementInfo.transport.pos;
        Movement::MoveSplineInit init(caster);
        init.DisableTransportPathTransformations();
        init.MoveTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, true);
        init.SetFacing(spot.GetOrientation());
        init.SetTransportEnter();
        init.Launch();

        if (caster->IsAIEnabled)
            caster->ToCreature()->AI()->DoAction(ACTION_ENDGAME_ROPE_LANDED);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || caster->GetTypeId() != TYPEID_UNIT || caster->GetVehicle() || !caster->GetTransport())
            return;

        if (IsOnGunshipRafters(caster))
        {
            if (caster->IsAIEnabled)
                caster->ToCreature()->AI()->DoAction(ACTION_ENDGAME_ROPE_MISSED);
            return;
        }

        if (caster->IsAIEnabled)
            caster->ToCreature()->AI()->DoAction(ACTION_ENDGAME_ROPE_LANDED);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_gilneas_endgame_rope_jump_aura::AfterApply, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_gilneas_endgame_rope_jump_aura::BeforeRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_gilneas_endgame_rope_jump_aura::AfterRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 43793 Gilneas Vehicle Rope on the deck: as a rider is seated it casts the line from the rafter rope on
// its side (Rope 1 port, Rope 2 starboard), which runs the 2 s of the ride.
struct npc_gilneas_endgame_rope : public NullCreatureAI
{
    npc_gilneas_endgame_rope(Creature* creature) : NullCreatureAI(creature) { }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply || !me->GetTransport() || me->GetTransOffsetZ() >= GunshipRopeDeckMaxZ)
            return;

        passenger->CastSpell(passenger, me->GetTransOffsetY() < 0.0f ? SPELL_ROPE_ANCHOR_1 : SPELL_ROPE_ANCHOR_2, true);
    }
};

// 81974 Rope 1 / 81992 Rope 2: the line from the rafters, on the rope there on the same side.
class spell_gilneas_endgame_rope_anchor : public SpellScript
{
    PrepareSpellScript(spell_gilneas_endgame_rope_anchor);

    void SelectAnchor(WorldObject*& target)
    {
        if (Creature* rope = SelectGunshipRope(GetCaster(), false, GetSpellInfo()->Id == SPELL_ROPE_ANCHOR_2))
            target = rope;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_gilneas_endgame_rope_anchor::SelectAnchor, EFFECT_1, TARGET_UNIT_NEARBY_ENTRY);
    }
};

/*######
## Quest 26706 - Endgame: the hand-in at Keel Harbor, phase 191
######*/

// Handing Endgame in to Lorna Crowley 43727 at Keel Harbor: she yells for everyone to board, and the
// player sees six Gilnean Survivors run from round the camp to the waterfront and up the gangplank of
// the night elf ship, where each is gone; 12 s later two more follow from two of the same spots. The
// survivors are the player's own summons, seen by nobody else. One in each wave yells as it reaches
// the waterfront.
enum EndgameHandIn
{
    NPC_KEEL_HARBOR_SURVIVOR            = 38781,

    SAY_LORNA_EVERYBODY_ONBOARD         = 0,
    SAY_SURVIVOR_WE_ARE_SAVED           = 0,

    POINT_SURVIVOR_ABOARD               = 1,

    EVENT_SURVIVOR_SAVED                = 1,
    EVENT_SURVIVOR_ABOARD               = 2
};

struct KeelHarborRunner
{
    Position Spot;
    // Only the run from spot 2 down its slope needs a corner, or it floats above the ground.
    Optional<Position> Corner;
    Position Waterfront;
    Position Quay;
    bool Yells;
};

std::array<KeelHarborRunner, 6> const KeelHarborRunners = { {
    { { -1354.28f, 2119.52f, 6.23f, 0.052f }, {},                                { -1299.90f, 2104.48f, 5.54f }, { -1280.22f, 2097.56f, 4.98f }, false },
    { { -1366.75f, 2122.92f, 9.09f, 6.266f }, Position(-1353.19f, 2119.64f, 6.04f), { -1298.95f, 2106.50f, 5.54f }, { -1280.22f, 2097.56f, 4.98f }, false },
    { { -1350.25f, 2130.69f, 5.82f, 5.393f }, {},                                { -1298.95f, 2106.50f, 5.54f }, { -1282.93f, 2098.85f, 5.04f }, false },
    { { -1301.44f, 2133.85f, 5.55f, 4.049f }, {},                                { -1297.34f, 2107.28f, 5.54f }, { -1280.22f, 2097.56f, 4.98f }, false },
    { { -1324.75f, 2096.59f, 5.71f, 0.768f }, {},                                { -1299.90f, 2104.30f, 5.54f }, { -1283.06f, 2098.53f, 5.05f }, true  },
    { { -1332.80f, 2145.76f, 5.81f, 5.725f }, {},                                { -1298.87f, 2106.58f, 5.54f }, { -1280.22f, 2097.56f, 4.98f }, false }
} };

// The second wave runs from spots 4 and 5.
std::array<uint8, 2> const KeelHarborSecondWave = { { 3, 4 } };

// Up the gangplank: along its flat foot, up the steep part and onto the deck, where they are gone.
std::array<Position, 4> const KeelHarborGangplank = { {
    { -1281.23f, 2092.81f,  6.47f },
    { -1281.84f, 2089.96f,  6.49f },
    { -1283.06f, 2084.26f, 10.84f },
    { -1284.27f, 2078.56f, 10.65f }
} };

Milliseconds const KeelHarborFirstWaveMs(300);
Milliseconds const KeelHarborSecondWaveMs(12100);
uint32 const KeelHarborSurvivorBackstopMs = 30000;
float const KeelHarborSceneRange = 150.0f;

class KeelHarborWaveEvent : public BasicEvent
{
public:
    KeelHarborWaveEvent(Player* player, bool secondWave) : _player(player), _secondWave(secondWave) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_player->IsInWorld() || _player->GetDistance2d(KeelHarborRunners[0].Spot.GetPositionX(), KeelHarborRunners[0].Spot.GetPositionY()) > KeelHarborSceneRange)
            return true;

        if (_secondWave)
        {
            for (uint8 runner : KeelHarborSecondWave)
                Summon(KeelHarborRunners[runner].Spot);
        }
        else
        {
            for (KeelHarborRunner const& runner : KeelHarborRunners)
                Summon(runner.Spot);
        }
        return true;
    }

private:
    void Summon(Position const& spot)
    {
        if (!_player->SummonCreature(NPC_KEEL_HARBOR_SURVIVOR, spot, TEMPSUMMON_TIMED_DESPAWN, KeelHarborSurvivorBackstopMs))
            TC_LOG_ERROR("scripts", "Keel Harbor hand-in: could not summon a Gilnean Survivor for %s", _player->GetGUID().ToString().c_str());
    }

    Player* _player;
    bool _secondWave;
};

// Lorna Crowley 43727 at Keel Harbor, who takes Endgame in.
struct npc_gilneas_keel_harbor_lorna : public ScriptedAI
{
    npc_gilneas_keel_harbor_lorna(Creature* creature) : ScriptedAI(creature) { }

    void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() != QUEST_ENDGAME)
            return;

        Talk(SAY_LORNA_EVERYBODY_ONBOARD, player);
        player->m_Events.AddEvent(new KeelHarborWaveEvent(player, false), player->m_Events.CalculateTime(KeelHarborFirstWaveMs.count()));
        player->m_Events.AddEvent(new KeelHarborWaveEvent(player, true), player->m_Events.CalculateTime(KeelHarborSecondWaveMs.count()));
    }
};

// Gilnean Survivor 38781. The camp's own spawns keep their SmartAI; a survivor the player summons at the
// Endgame hand-in is private to that player from its first create and runs from its spot up the gangplank.
struct npc_gilneas_keel_harbor_survivor : public SmartAI
{
    npc_gilneas_keel_harbor_survivor(Creature* creature) : SmartAI(creature)
    {
        // Through the Creature*: TempSummon's copy of the flag is never read. The AI is built inside
        // AddToWorld, before the first create goes out.
        if (me->IsSummon())
            me->SetVisibleBySummonerOnly(true);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
        {
            SmartAI::IsSummonedBy(summoner);
            return;
        }

        KeelHarborRunner const* runner = nullptr;
        for (KeelHarborRunner const& candidate : KeelHarborRunners)
            if (me->GetHomePosition().GetExactDist2d(&candidate.Spot) < 0.5f)
                runner = &candidate;

        if (!runner)
        {
            TC_LOG_ERROR("scripts", "Keel Harbor hand-in: Gilnean Survivor summoned at %s is on no run", me->GetHomePosition().ToString().c_str());
            me->DespawnOrUnsummon();
            return;
        }

        _boarding = true;
        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);

        std::vector<Position> path = { me->GetPosition() };
        float toWaterfront = 0.0f;
        if (runner->Corner)
        {
            toWaterfront += me->GetExactDist(&*runner->Corner) + runner->Corner->GetExactDist(&runner->Waterfront);
            path.push_back(*runner->Corner);
        }
        else
            toWaterfront += me->GetExactDist(&runner->Waterfront);

        path.push_back(runner->Waterfront);
        path.push_back(runner->Quay);
        path.insert(path.end(), KeelHarborGangplank.begin(), KeelHarborGangplank.end());
        me->GetMotionMaster()->MoveSmoothPath(POINT_SURVIVOR_ABOARD, path.data(), path.size(), false);

        if (runner->Yells)
            _events.ScheduleEvent(EVENT_SURVIVOR_SAVED, Milliseconds(uint32(toWaterfront / me->GetSpeed(MOVE_RUN) * 1000.0f)));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (!_boarding)
        {
            SmartAI::MovementInform(type, id);
            return;
        }

        if (type == EFFECT_MOTION_TYPE && id == POINT_SURVIVOR_ABOARD)
            _events.ScheduleEvent(EVENT_SURVIVOR_ABOARD, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_boarding)
        {
            SmartAI::UpdateAI(diff);
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SURVIVOR_SAVED:
                    Talk(SAY_SURVIVOR_WE_ARE_SAVED, ObjectAccessor::GetPlayer(*me, _playerGuid));
                    break;
                case EVENT_SURVIVOR_ABOARD:
                    me->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _playerGuid;
    bool _boarding = false;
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
    RegisterCreatureAI(npc_gilneas_gorerot);
    RegisterCreatureAI(npc_gilneas_battle_crowley);
    RegisterSpellScript(spell_gilneas_crowley_feral_leap);
    RegisterCreatureAI(npc_gilneas_damaged_catapult);
    RegisterCreatureAI(npc_gilneas_battle_sylvanas);
    RegisterCreatureAI(npc_gilneas_soultethered_banshee);
    RegisterCreatureAI(npc_gilneas_battle_genn);
    RegisterCreatureAI(npc_gilneas_battle_liam_sylvanas);
    RegisterSpellScript(spell_gilneas_despawn_forsaken);
    RegisterSpellScript(spell_gilneas_bfgc_complete);
    RegisterCreatureAI(npc_gilneas_tobias_hunt);
    RegisterSpellScript(spell_gilneas_summon_tobias_hunt);
    new player_gilneas_hunt_tobias();
    RegisterCreatureAI(npc_gilneas_hunt_sylvanas);
    RegisterCreatureAI(npc_gilneas_hunt_general_warhowl);
    RegisterCreatureAI(npc_gilneas_hunt_high_executor_crenshaw);
    RegisterCreatureAI(npc_gilneas_captured_riding_bat);
    RegisterSpellScript(spell_gilneas_riding_bat_fly_back);
    RegisterCreatureAI(npc_gilneas_plague_field_catapult);
    RegisterSpellScript(spell_gilneas_plague_barrel_launch);
    RegisterCreatureAI(npc_gilneas_plague_barrel_runner);
    RegisterCreatureAI(npc_gilneas_empty_plague_barrel);
    RegisterCreatureAI(npc_gilneas_plague_shooter);
    RegisterCreatureAI(npc_gilneas_sewer_critter);
    RegisterSpellScript(spell_gilneas_swing_torch);
    RegisterCreatureAI(npc_gilneas_funeral_mourner);
    RegisterCreatureAI(npc_gilneas_funeral_camera);
    RegisterSpellScript(spell_gilneas_funeral_custom_ride);
    RegisterSpellScript(spell_gilneas_place_blessed_offerings);
    new condition_gilneas_endgame_boarding_open();
    RegisterCreatureAI(npc_gilneas_endgame_tobias);
    RegisterCreatureAI(npc_gilneas_endgame_parked_hippogryph);
    RegisterCreatureAI(npc_gilneas_endgame_hippogryph);
    RegisterCreatureAI(npc_gilneas_endgame_assault_soldier);
    RegisterCreatureAI(npc_gilneas_endgame_lorna);
    RegisterCreatureAI(npc_gilneas_endgame_korm);
    RegisterCreatureAI(npc_gilneas_endgame_grunt);
    RegisterGameObjectAI(go_gilneas_endgame_gunship);
    RegisterGameObjectAI(go_gilneas_endgame_rope);
    RegisterSpellAndAuraScriptPair(spell_gilneas_endgame_rope_jump, spell_gilneas_endgame_rope_jump_aura);
    RegisterCreatureAI(npc_gilneas_endgame_rope);
    RegisterSpellScript(spell_gilneas_endgame_rope_anchor);
    RegisterSpellScript(spell_gilneas_endgame_summon_wyvern);
    RegisterCreatureAI(npc_gilneas_endgame_wyvern);
    RegisterCreatureAI(npc_gilneas_keel_harbor_lorna);
    RegisterCreatureAI(npc_gilneas_keel_harbor_survivor);
}
