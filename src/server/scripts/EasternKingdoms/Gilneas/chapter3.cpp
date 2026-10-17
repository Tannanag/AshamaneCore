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
#include "CreatureGroups.h"
#include "CreatureTextMgr.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellScript.h"

/*######
## Quest 24468 - Stranded at the Marsh: the Crash Survivors and their crocolisks, phase 186
######*/

// Each Crash Survivor in the marsh has its own Swamp Crocolisk spawned about 2 yd away, and the
// two fight non-stop. Neither can finish the other (creature_sparring_template), so the fight
// only ends when a player kills the crocolisk. A player who hits the crocolisk takes it off the
// survivor at once; the survivor runs after it. When the crocolisk dies its survivor stands
// 1.2 s, runs back to its post and is gone the moment it gets there. The crocolisk brings its
// survivor back when it respawns itself.
// A pair is told apart by spawn point alone: the two stand within 2 yd of each other, and the
// nearest other survivor is 20 yd away. Both sides go only for players on sight; a survivor
// would otherwise take on every free-roaming crocolisk that comes near.
enum StrandedAtTheMarsh
{
    NPC_CRASH_SURVIVOR              = 37067,

    ACTION_CROCOLISK_DIED           = 1
};

float const MarshPairReach          = 5.0f;
float const MarshPartnerSearch      = 40.0f;
uint32 const MarshScanMs            = 1000;
uint32 const SurvivorLeaveDelayMs   = 1200;
// Only a fallback: the crocolisk respawns the survivor long before this runs out.
uint32 const SurvivorRespawnSecs    = 600;

struct npc_gilneas_crash_survivor : public ScriptedAI
{
    npc_gilneas_crash_survivor(Creature* creature) : ScriptedAI(creature) { }

    // EnterEvadeMode calls it as the survivor sets off home, so _leaving outlives it.
    void Reset() override
    {
        me->SetNoCallAssistance(true);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    // Every AttackStop clears the flag.
    void AttackStart(Unit* who) override
    {
        if (_leaving)
            return;

        me->SetNoCallAssistance(true);
        ScriptedAI::AttackStart(who);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CROCOLISK_DIED || _leaving)
            return;

        _leaving = true;
        _leaveTimer = SurvivorLeaveDelayMs;
        me->AttackStop();
    }

    void JustReachedHome() override
    {
        if (!_leaving)
            return;

        _leaving = false;
        me->DespawnOrUnsummon(0, Seconds(SurvivorRespawnSecs));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_leaving)
        {
            if (!_leaveTimer)
                return;

            if (_leaveTimer > diff)
            {
                _leaveTimer -= diff;
                return;
            }

            _leaveTimer = 0;
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    bool _leaving = false;
    uint32 _leaveTimer = 0;
};

struct npc_gilneas_marsh_crocolisk : public ScriptedAI
{
    npc_gilneas_marsh_crocolisk(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetNoCallAssistance(true);
        _scanTimer = 0;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        ScriptedAI::MoveInLineOfSight(who);
    }

    // Every AttackStop clears the flag, and a call would pull the free crocolisks in the marsh
    // into the fight.
    void AttackStart(Unit* who) override
    {
        me->SetNoCallAssistance(true);
        ScriptedAI::AttackStart(who);
    }

    // The survivor's threat goes to nothing but it stays on the list, so a crocolisk the player
    // runs from or kills nothing of turns back to its survivor.
    void DamageTaken(Unit* attacker, uint32& /*damage*/) override
    {
        if (!attacker || !attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        Unit* victim = me->GetVictim();
        if (victim && !victim->GetCharmerOrOwnerPlayerOrPlayerItself())
            me->getThreatManager().modifyThreatPercent(victim, -100);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Creature* survivor = ObjectAccessor::GetCreature(*me, _survivorGuid);
        if (!survivor)
            survivor = FindSurvivor(true);

        if (survivor && survivor->IsAlive() && survivor->IsAIEnabled)
            survivor->AI()->DoAction(ACTION_CROCOLISK_DIED);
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

        if (_scanTimer > diff)
        {
            _scanTimer -= diff;
            return;
        }

        _scanTimer = MarshScanMs;

        if (Creature* survivor = FindSurvivor(true))
        {
            if (survivor->IsInEvadeMode() || survivor->IsInCombat())
                return;

            _survivorGuid = survivor->GetGUID();
            AttackStart(survivor);
            if (survivor->IsAIEnabled)
                survivor->AI()->AttackStart(me);
        }
        else if (Creature* survivor = FindSurvivor(false))
            survivor->Respawn();
    }

private:
    // The survivor whose spawn point is next to this crocolisk's, alive or waiting to respawn.
    Creature* FindSurvivor(bool alive) const
    {
        float x, y, z;
        me->GetRespawnPosition(x, y, z);
        Position const post(x, y, z);

        std::list<Creature*> survivors;
        me->GetCreatureListWithEntryInGrid(survivors, NPC_CRASH_SURVIVOR, MarshPartnerSearch);
        for (Creature* survivor : survivors)
        {
            if (survivor->IsAlive() != alive)
                continue;

            survivor->GetRespawnPosition(x, y, z);
            if (post.GetExactDist2d(x, y) <= MarshPairReach)
                return survivor;
        }

        return nullptr;
    }

    ObjectGuid _survivorGuid;
    uint32 _scanTimer = 0;
};

/*######
## Quest 24472 - Introductions Are in Order: Koroth's Banner in Koroth's Den, phase 186
######*/

// Koroth's Banner 49742 casts Koroth's Banner Swiped 69858 on the player the moment it lands in
// their bags (ItemEffect trigger "on obtain", Player::ApplyItemObtainSpells). Koroth then walks
// the 18.7 yd over to the empty pole, yells at the thief straight away and again 7.9 s later,
// just after he gets there, and walks back to his post 13.8 s after the theft, turning to his
// spawn facing. He stays hostile: a thief in reach is attacked, which ends the scene, and he
// goes home the usual way. The banner itself is gone for its 15 s spawn timer.
enum KorothsBanner
{
    NPC_KOROTH_THE_HILLBREAKER      = 36294,

    SAY_KOROTH_WHO_DARES            = 0,
    SAY_KOROTH_PUNY_THIEF           = 1,

    POINT_KOROTH_BANNER             = 1,
    POINT_KOROTH_HOME               = 2
};

Position const KorothBannerPos      = { -2272.3352f, 1966.3976f, 99.23953f };
// Resurrection casts every on-obtain spell again, so a player raised far off with the banner
// in their bags must not bring him running.
float const KorothHearingRange      = 50.0f;
Milliseconds const KorothWhoDaresMs(190);
Milliseconds const KorothPunyThiefMs(7860);
Milliseconds const KorothWalkBackMs(13820);

struct npc_gilneas_koroth_the_hillbreaker : public ScriptedAI
{
    npc_gilneas_koroth_the_hillbreaker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        EndScene();
    }

    void EnterCombat(Unit* /*who*/) override
    {
        EndScene();
    }

    // The thief's guid, from Koroth's Banner Swiped.
    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        if (_scene || !me->IsAlive() || me->IsInCombat() || me->IsInEvadeMode())
            return;

        _scene = true;
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_KOROTH_BANNER, KorothBannerPos, false);

        _scheduler.Schedule(KorothWhoDaresMs, [this, guid](TaskContext /*context*/)
        {
            Talk(SAY_KOROTH_WHO_DARES, ObjectAccessor::GetPlayer(*me, guid));
        });
        _scheduler.Schedule(KorothPunyThiefMs, [this, guid](TaskContext /*context*/)
        {
            Talk(SAY_KOROTH_PUNY_THIEF, ObjectAccessor::GetPlayer(*me, guid));
        });
        _scheduler.Schedule(KorothWalkBackMs, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_KOROTH_HOME, me->GetHomePosition(), false);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (!_scene || type != POINT_MOTION_TYPE || id != POINT_KOROTH_HOME)
            return;

        _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
        {
            EndScene();
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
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
    void EndScene()
    {
        _scheduler.CancelAll();
        if (_scene)
            me->SetWalk(false);
        _scene = false;
    }

    TaskScheduler _scheduler;
    bool _scene = false;
};

// 69858 - Koroth's Banner Swiped
class spell_gilneas_koroths_banner_swiped : public SpellScript
{
    PrepareSpellScript(spell_gilneas_koroths_banner_swiped);

    void HandleSendEvent(SpellEffIndex /*effIndex*/)
    {
        Unit* thief = GetHitUnit();
        if (!thief)
            return;

        if (Creature* koroth = thief->FindNearestCreature(NPC_KOROTH_THE_HILLBREAKER, KorothHearingRange))
            if (koroth->IsAIEnabled)
                koroth->AI()->SetGUID(thief->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_koroths_banner_swiped::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }
};

/*######
## Quest 24472 - Introductions Are in Order: the turn-in at Prince Liam Greymane, phase 186
######*/

// Liam greets the player and walks 8 yd east (3.2 s); the moment he gets there he plants Koroth's
// stolen banner on the road. Everything after is timed from the plant: his challenge 2.2 s
// later, then a roar and the walk back to his post at 10.2 s. The banner brings a Forsaken
// squadron (15 soldiers, Captain Asther and a catapult) running down the hill north-east of the
// road. They come into sight about 10 s after the plant and halt short of the banner; Asther
// mocks it at 13.9 s. At 26.1 s Koroth the Hillbreaker turns up beside his banner, yells, and
// the squadron charges him. He cleaves through them in waves on a fixed beat (the Koroth fight
// table below), then runs a few yards off, recovers and is gone 13 s later. Each corpse fades
// 18 s after it falls.
// A player who hands the quest in reopens Liam's gossip for the next quest, and the core stops a
// quest giver who is walking (and reports the stopped walk as arrived), so Liam picks his walk
// up again until he really is there.
// Everyone in the fight carries Generic Quest Invisibility 10 and its detection
// (creature_template_addon), so only a player under the turn-in's 10 minute detection 95840
// sees it. One scene runs at a time: a turn-in while it plays just reveals the one under way.
// Nobody dies from damage: hits stop at 1 HP (Koroth at 60 %) and every death is dealt by the
// beat.
enum IntroductionsAreInOrder
{
    QUEST_INTRODUCTIONS_ARE_IN_ORDER    = 24472,

    NPC_FORSAKEN_SOLDIER                = 37805,
    NPC_CAPTAIN_ASTHER                  = 37806,
    NPC_FORSAKEN_CATAPULT               = 37807,
    NPC_KOROTH_BANNER_FIGHT             = 37808,

    SPELL_PLACE_BANNER                  = 70511,
    SPELL_KOROTH_CLEAVE                 = 16044,
    SPELL_KOROTH_DEMORALIZING_SHOUT     = 16244,
    SPELL_KOROTH_HILLBREAKER_AOE        = 86112,

    SAY_LIAM_HERE_COME_THE_FORSAKEN     = 0,
    SAY_LIAM_COME_NO_FURTHER            = 1,
    SAY_ASTHER_WORTHLESS_MONGREL        = 0,
    SAY_KOROTH_CORPSE_MEN               = 0,

    POINT_LIAM_PLANT_BANNER             = 1,
    POINT_LIAM_POST                     = 2,
    POINT_SQUAD_HALT                    = 1,
    POINT_SQUAD_FIGHT                   = 2,
    POINT_KOROTH_FALL_BACK              = 1,

    ACTION_KOROTH_ENGAGE                = 1
};

Position const LiamBannerWalkPos        = { -2214.1077f, 1809.1962f, 11.828931f };
Position const KorothFightPos           = { -2187.9722f, 1813.4401f, 12.501884f, 5.314376f };
Position const KorothFallBackPos        = { -2183.7986f, 1807.3577f, 12.502979f };

// The squadron's route, from over the crest down to the road; each member runs it shifted by
// its own offset and then on to its own halt. Heights come from the map as the path is built.
std::array<Position, 7> const SquadRoute =
{ {
    { -2079.33f, 1875.53f },
    { -2124.54f, 1833.10f },
    { -2131.00f, 1827.04f },
    { -2137.90f, 1821.10f },
    { -2145.26f, 1817.44f },
    { -2153.91f, 1814.56f },
    { -2162.92f, 1811.90f }
} };
float const SquadFacing                 = 3.895f;
float const SquadPathStep               = 5.0f;
// 7 yd/s; the template run speeds are 8 for the soldiers and 14 for the catapult.
float const SquadRunRate                = 1.0f;
float const KorothFallBackRunRate       = 7.5f / 7.0f;

struct ForsakenSquadMember
{
    uint32 Entry;
    Position RouteOffset;
    Position Halt;
    Position FightPos;
    // The beat of the Koroth fight table that kills this member. Koroth's target for a beat is
    // the first living member of that wave, so the order within a wave matters.
    uint8 Wave;
};

size_t const ForsakenSquadSize         = 17;
size_t const ForsakenSquadAsther       = 0;

// Asther and the catapult run at the back.
std::array<ForsakenSquadMember, ForsakenSquadSize> const ForsakenSquad =
{ {
    { NPC_CAPTAIN_ASTHER,    {  5.00f,   5.00f }, { -2157.50f, 1816.50f }, { -2182.8801f, 1806.0192f, 12.4977f, 3.2916f }, 5 },
    { NPC_FORSAKEN_CATAPULT, {  9.00f,   7.00f }, { -2151.50f, 1812.50f }, { -2176.9763f, 1813.3310f, 12.7876f, 3.1317f }, 3 },
    { NPC_FORSAKEN_SOLDIER,  { -2.33f,  -6.85f }, { -2160.93f, 1809.03f }, { -2183.0586f, 1807.0778f, 12.5013f, 4.1594f }, 7 },
    { NPC_FORSAKEN_SOLDIER,  { -1.06f,  -8.39f }, { -2160.19f, 1807.17f }, { -2183.8970f, 1806.5845f, 12.4994f, 4.0472f }, 7 },
    { NPC_FORSAKEN_SOLDIER,  { -1.40f,   1.43f }, { -2165.99f, 1813.09f }, { -2178.9840f, 1814.7424f, 12.5649f, 3.1143f }, 1 },
    { NPC_FORSAKEN_SOLDIER,  { -3.27f,   0.33f }, { -2170.16f, 1812.51f }, { -2179.0740f, 1812.3861f, 12.6261f, 2.8839f }, 1 },
    { NPC_FORSAKEN_SOLDIER,  {  0.51f,  -4.34f }, { -2168.40f, 1806.77f }, { -2179.8910f, 1812.5171f, 12.6070f, 3.0279f }, 1 },
    { NPC_FORSAKEN_SOLDIER,  {  0.00f,   0.00f }, { -2165.44f, 1811.17f }, { -2179.5984f, 1814.1101f, 12.5326f, 3.2214f }, 1 },
    { NPC_FORSAKEN_SOLDIER,  { -0.22f,   3.66f }, { -2163.21f, 1814.58f }, { -2180.5322f, 1816.2053f, 12.3930f, 1.6049f }, 1 },
    { NPC_FORSAKEN_SOLDIER,  {  1.87f,  -5.76f }, { -2167.84f, 1804.85f }, { -2181.2417f, 1809.6144f, 12.5557f, 2.6247f }, 2 },
    { NPC_FORSAKEN_SOLDIER,  {  2.78f,  -2.85f }, { -2164.37f, 1807.31f }, { -2182.2427f, 1808.3961f, 12.5289f, 2.5593f }, 2 },
    { NPC_FORSAKEN_SOLDIER,  {  1.72f,  -1.98f }, { -2164.81f, 1809.43f }, { -2181.6548f, 1809.0610f, 12.5527f, 2.8012f }, 2 },
    { NPC_FORSAKEN_SOLDIER,  { -3.72f,  -5.67f }, { -2169.16f, 1805.50f }, { -2180.3730f, 1811.2750f, 12.5677f, 3.3856f }, 2 },
    { NPC_FORSAKEN_SOLDIER,  { -2.05f,  -1.29f }, { -2169.55f, 1810.60f }, { -2179.6720f, 1811.0995f, 12.5887f, 2.7462f }, 4 },
    { NPC_FORSAKEN_SOLDIER,  { -0.90f,  -3.15f }, { -2168.73f, 1808.93f }, { -2179.9287f, 1809.3251f, 12.5804f, 3.3855f }, 5 },
    { NPC_FORSAKEN_SOLDIER,  {  1.24f,   2.29f }, { -2163.03f, 1812.49f }, { -2181.9800f, 1819.2906f, 12.7505f, 1.9888f }, 6 },
    { NPC_FORSAKEN_SOLDIER,  { -2.49f, -10.52f }, { -2163.83f, 1805.39f }, { -2182.6777f, 1807.4010f, 12.5083f, 4.1870f }, 8 }
} };

// Times from the plant.
Milliseconds const LiamComeNoFurtherMs(2180);
Milliseconds const LiamWalkBackMs(10220);
Milliseconds const SquadSetsOffMs(1500);
Milliseconds const AstherMocksMs(13930);
Milliseconds const KorothArrivesMs(26090);
float const LiamArrivedDist            = 0.5f;
// A walk cut short more often than this is given up and the scene goes on from where he is.
uint8 const LiamWalkResumeLimit        = 10;
// Only a fallback: Koroth ends the scene himself about 90 s in.
Milliseconds const IntroductionsWatchdogMs(150000);
float const LiamPostFacing              = 6.2657318f;
uint32 const SquadCorpseDecayMs         = 18000;

enum KorothFightStep : uint8
{
    KOROTH_STEP_TARGET,         // attack the first living member of wave Arg
    KOROTH_STEP_CLEAVE,         // Cleave the victim, then wave Arg (if any) falls
    KOROTH_STEP_KILL,           // wave Arg falls to his swings
    KOROTH_STEP_SHOUT,
    KOROTH_STEP_HILLBREAKER,
    KOROTH_STEP_DISENGAGE,
    KOROTH_STEP_FALL_BACK
};

struct KorothFightBeat
{
    uint32 AtMs;
    KorothFightStep Step;
    uint8 Arg;
};

// From his arrival; Asther and the catapult, the farthest back, need under 4 s to reach their places.
uint32 const KorothEngageDelayMs        = 4000;
std::array<KorothFightBeat, 23> const KorothFight =
{ {
    {     0, KOROTH_STEP_TARGET,      3 },
    {     0, KOROTH_STEP_CLEAVE,      0 },
    {  4510, KOROTH_STEP_SHOUT,       0 },
    {  9360, KOROTH_STEP_HILLBREAKER, 0 },
    { 12060, KOROTH_STEP_CLEAVE,      1 },
    { 16000, KOROTH_STEP_CLEAVE,      0 },
    { 18070, KOROTH_STEP_CLEAVE,      2 },
    { 27520, KOROTH_STEP_HILLBREAKER, 0 },
    { 32090, KOROTH_STEP_KILL,        3 },
    { 32330, KOROTH_STEP_TARGET,      6 },
    { 34090, KOROTH_STEP_CLEAVE,      4 },
    { 34090, KOROTH_STEP_TARGET,      5 },
    { 36020, KOROTH_STEP_CLEAVE,      5 },
    { 36740, KOROTH_STEP_HILLBREAKER, 0 },
    { 36740, KOROTH_STEP_TARGET,      6 },
    { 38100, KOROTH_STEP_KILL,        6 },
    { 38100, KOROTH_STEP_TARGET,      7 },
    { 40110, KOROTH_STEP_CLEAVE,      7 },
    { 40840, KOROTH_STEP_TARGET,      8 },
    { 42050, KOROTH_STEP_SHOUT,       0 },
    { 42150, KOROTH_STEP_KILL,        8 },
    { 43260, KOROTH_STEP_DISENGAGE,   0 },
    { 43630, KOROTH_STEP_FALL_BACK,   0 }
} };
Milliseconds const KorothDespawnMs(KorothEngageDelayMs + 56160);
int32 const KorothHealthFloorPct        = 60;

struct npc_gilneas_crash_site_liam : public ScriptedAI
{
    npc_gilneas_crash_site_liam(Creature* creature) : ScriptedAI(creature), _summons(me) { }

    void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() != QUEST_INTRODUCTIONS_ARE_IN_ORDER || _scene)
            return;

        _scene = true;
        _squad.fill(ObjectGuid::Empty);
        _koroth.Clear();

        _player = player->GetGUID();
        _walkResumes = 0;
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_LIAM_PLANT_BANNER, LiamBannerWalkPos, false);
        Talk(SAY_LIAM_HERE_COME_THE_FORSAKEN, player);

        _scheduler.Schedule(IntroductionsWatchdogMs, [this](TaskContext /*context*/)
        {
            EndScene(true);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
        // The last corpses still have a few seconds to fade on their own.
        if (summon->GetGUID() == _koroth)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                EndScene(false);
            });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || !_scene || (id != POINT_LIAM_PLANT_BANNER && id != POINT_LIAM_POST))
            return;

        _scheduler.Schedule(Milliseconds(0), [this, id](TaskContext /*context*/)
        {
            Position const& target = id == POINT_LIAM_POST ? me->GetHomePosition() : LiamBannerWalkPos;
            if (me->GetExactDist2d(&target) > LiamArrivedDist && _walkResumes < LiamWalkResumeLimit)
            {
                ++_walkResumes;
                me->GetMotionMaster()->MovePoint(id, target, false);
                return;
            }

            _walkResumes = 0;
            if (id == POINT_LIAM_PLANT_BANNER)
                PlantBanner();
            else
            {
                me->SetWalk(false);
                me->SetFacingTo(LiamPostFacing);
            }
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
    void PlantBanner()
    {
        DoCast(me, SPELL_PLACE_BANNER, true);
        SummonSquad();

        _scheduler.Schedule(LiamComeNoFurtherMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_LIAM_COME_NO_FURTHER, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(LiamWalkBackMs, [this](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
            me->GetMotionMaster()->MovePoint(POINT_LIAM_POST, me->GetHomePosition(), false);
        });
        _scheduler.Schedule(SquadSetsOffMs, [this](TaskContext /*context*/)
        {
            for (size_t i = 0; i < ForsakenSquad.size(); ++i)
                if (Creature* member = ObjectAccessor::GetCreature(*me, _squad[i]))
                    MarchToHalt(member, ForsakenSquad[i]);
        });
        _scheduler.Schedule(AstherMocksMs, [this](TaskContext /*context*/)
        {
            if (Creature* asther = ObjectAccessor::GetCreature(*me, _squad[ForsakenSquadAsther]))
                if (asther->IsAlive() && asther->IsAIEnabled)
                    asther->AI()->Talk(SAY_ASTHER_WORTHLESS_MONGREL);
        });
        _scheduler.Schedule(KorothArrivesMs, [this](TaskContext /*context*/)
        {
            BringKoroth();
        });
    }

    void SummonSquad()
    {
        Position const& start = SquadRoute.front();
        for (size_t i = 0; i < ForsakenSquad.size(); ++i)
        {
            ForsakenSquadMember const& data = ForsakenSquad[i];
            float x = start.GetPositionX() + data.RouteOffset.GetPositionX();
            float y = start.GetPositionY() + data.RouteOffset.GetPositionY();
            float z = me->GetMap()->GetHeight(me->GetPhaseShift(), x, y, MAX_HEIGHT, false);
            Position const pos(x, y, z, SquadFacing);

            if (TempSummon* member = me->SummonCreature(data.Entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, SquadCorpseDecayMs))
            {
                // They start out of sight, often in cells no player keeps updated.
                member->setActive(true);
                member->SetSpeedRate(MOVE_RUN, SquadRunRate);
                member->SetHomePosition(data.FightPos);
                _squad[i] = member->GetGUID();
            }
            else
                TC_LOG_ERROR("scripts", "npc_gilneas_crash_site_liam: could not summon squad member %u (entry %u)", uint32(i), data.Entry);
        }
    }

    // MoveSmoothPath overwrites the first point with the mover's own position.
    void MarchToHalt(Creature* member, ForsakenSquadMember const& data)
    {
        std::vector<Position> nodes;
        nodes.reserve(SquadRoute.size() + 1);
        for (Position const& node : SquadRoute)
            nodes.emplace_back(node.GetPositionX() + data.RouteOffset.GetPositionX(), node.GetPositionY() + data.RouteOffset.GetPositionY());
        nodes.push_back(data.Halt);

        std::vector<Position> path;
        path.push_back(member->GetPosition());
        for (size_t i = 1; i < nodes.size(); ++i)
        {
            Position const& from = nodes[i - 1];
            Position const& to = nodes[i];
            uint32 steps = std::max(1u, uint32(std::ceil(from.GetExactDist2d(&to) / SquadPathStep)));
            for (uint32 step = 1; step <= steps; ++step)
            {
                float x = from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * step / steps;
                float y = from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * step / steps;
                // Searched from just above the last point, so a canopy overhead is not taken for ground.
                float z = member->GetMap()->GetHeight(member->GetPhaseShift(), x, y, path.back().GetPositionZ() + 5.0f, true, 50.0f);
                if (z <= INVALID_HEIGHT)
                    z = path.back().GetPositionZ();
                path.emplace_back(x, y, z);
            }
        }

        member->GetMotionMaster()->MoveSmoothPath(POINT_SQUAD_HALT, path.data(), path.size(), false);
    }

    void BringKoroth()
    {
        TempSummon* koroth = me->SummonCreature(NPC_KOROTH_BANNER_FIGHT, KorothFightPos, TEMPSUMMON_MANUAL_DESPAWN);
        if (!koroth || !koroth->IsAIEnabled)
        {
            TC_LOG_ERROR("scripts", "npc_gilneas_crash_site_liam: could not summon Koroth the Hillbreaker %u", uint32(NPC_KOROTH_BANNER_FIGHT));
            return;
        }

        _koroth = koroth->GetGUID();
        for (size_t i = 0; i < ForsakenSquad.size(); ++i)
        {
            koroth->AI()->SetGUID(_squad[i], int32(i));

            if (Creature* member = ObjectAccessor::GetCreature(*me, _squad[i]))
                if (member->IsAlive())
                    member->GetMotionMaster()->MovePoint(POINT_SQUAD_FIGHT, ForsakenSquad[i].FightPos, false);
        }

        koroth->AI()->DoAction(ACTION_KOROTH_ENGAGE);
    }

    void EndScene(bool despawnSquad)
    {
        if (!_scene)
            return;

        _scheduler.CancelAll();
        if (despawnSquad)
            _summons.DespawnAll();
        _scene = false;
        _koroth.Clear();
        _squad.fill(ObjectGuid::Empty);

        me->SetWalk(false);
        if (me->IsAlive() && !me->IsInCombat() && me->GetExactDist2d(&me->GetHomePosition()) > LiamArrivedDist)
            me->GetMotionMaster()->MoveTargetedHome();
    }

    TaskScheduler _scheduler;
    SummonList _summons;
    std::array<ObjectGuid, ForsakenSquadSize> _squad;
    ObjectGuid _koroth;
    ObjectGuid _player;
    uint8 _walkResumes = 0;
    bool _scene = false;
};

struct npc_gilneas_forsaken_squadron : public ScriptedAI
{
    npc_gilneas_forsaken_squadron(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetNoCallAssistance(true);
        SetCombatMovement(false);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    // Only Koroth, and from where the charge left them; an evade would send them home.
    void AttackStart(Unit* who) override
    {
        if (!who || who->GetEntry() != NPC_KOROTH_BANNER_FIGHT)
            return;

        me->SetNoCallAssistance(true);
        me->Attack(who, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // Koroth's beat deals every death.
    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        uint64 health = me->GetHealth();
        if (damage >= health)
            damage = health > 1 ? uint32(health - 1) : 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_SQUAD_FIGHT)
            return;

        _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
        {
            if (Creature* koroth = me->FindNearestCreature(NPC_KOROTH_BANNER_FIGHT, 40.0f))
                AttackStart(koroth);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        Unit* victim = me->GetVictim();
        if (victim && victim->IsAlive())
            DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

struct npc_gilneas_koroth_banner_fight : public ScriptedAI
{
    npc_gilneas_koroth_banner_fight(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetNoCallAssistance(true);
        SetCombatMovement(false);
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        Talk(SAY_KOROTH_CORPSE_MEN);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    // His victims are set by the beat alone.
    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        uint64 floor = me->CountPctFromMaxHealth(KorothHealthFloorPct);
        uint64 health = me->GetHealth();
        damage = health > floor ? uint32(std::min<uint64>(damage, health - floor)) : 0;
    }

    // The squadron's guids by their index in ForsakenSquad.
    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id >= 0 && size_t(id) < _squad.size())
            _squad[id] = guid;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KOROTH_ENGAGE || _engaged)
            return;

        _engaged = true;
        for (KorothFightBeat const& beat : KorothFight)
        {
            _scheduler.Schedule(Milliseconds(KorothEngageDelayMs + beat.AtMs), [this, beat](TaskContext /*context*/)
            {
                PlayBeat(beat);
            });
        }

        _scheduler.Schedule(KorothDespawnMs, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_KOROTH_FALL_BACK)
            return;

        _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
        {
            me->SetFullHealth();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        Unit* victim = me->GetVictim();
        if (victim && victim->IsAlive())
            DoMeleeAttackIfReady();
    }

private:
    void PlayBeat(KorothFightBeat const& beat)
    {
        switch (beat.Step)
        {
            case KOROTH_STEP_TARGET:
                if (Creature* target = FindWaveMember(beat.Arg))
                    me->Attack(target, true);
                break;
            case KOROTH_STEP_CLEAVE:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_KOROTH_CLEAVE, true);
                if (beat.Arg)
                    KillWave(beat.Arg);
                break;
            case KOROTH_STEP_KILL:
                KillWave(beat.Arg);
                break;
            case KOROTH_STEP_SHOUT:
                DoCast(me, SPELL_KOROTH_DEMORALIZING_SHOUT, true);
                break;
            case KOROTH_STEP_HILLBREAKER:
                DoCast(me, SPELL_KOROTH_HILLBREAKER_AOE, true);
                break;
            case KOROTH_STEP_DISENGAGE:
                me->AttackStop();
                me->CombatStop(true);
                break;
            case KOROTH_STEP_FALL_BACK:
                me->SetWalk(false);
                me->SetSpeedRate(MOVE_RUN, KorothFallBackRunRate);
                me->GetMotionMaster()->MovePoint(POINT_KOROTH_FALL_BACK, KorothFallBackPos, false);
                break;
            default:
                break;
        }
    }

    Creature* FindWaveMember(uint8 wave) const
    {
        for (size_t i = 0; i < _squad.size(); ++i)
        {
            if (ForsakenSquad[i].Wave != wave)
                continue;

            if (Creature* member = ObjectAccessor::GetCreature(*me, _squad[i]))
                if (member->IsAlive())
                    return member;
        }

        return nullptr;
    }

    void KillWave(uint8 wave)
    {
        for (size_t i = 0; i < _squad.size(); ++i)
        {
            if (ForsakenSquad[i].Wave != wave)
                continue;

            if (Creature* member = ObjectAccessor::GetCreature(*me, _squad[i]))
                if (member->IsAlive())
                    me->Kill(member);
        }
    }

    TaskScheduler _scheduler;
    std::array<ObjectGuid, ForsakenSquadSize> _squad;
    bool _engaged = false;
};

/*######
## Quest 24616 - Losing Your Tail: the Dark Scout's trap on the road north of Belysra, phase 186
######*/

// Two Generic Triggers on the road (spawns 802215 and 802216) are the trap. A player on the
// quest who comes within 7 yd of one is frozen by Freezing Trap Effect 70794 (20 s), which
// makes the player cast Dark Scout Tracker 95845 (60 s, so the same player is not trapped again
// before it runs out) and Summon Dark Scout 70795 (20 yd in front of the player).
// The scout keeps the player's facing, her back to them. She speaks at 2.4 s, at 4.85 s she
// talks and whispers the talisman hint to the player, and at 7.1 s she runs in and fights.
// Belysra's Talisman 70797 breaks the freeze (its mechanic immunity, hotfixed to Freeze, dispels
// it) and its dummy reaches her: she answers at once and runs in 0.45 s later if she has not
// yet. Without the talisman she fights the frozen player; her hits do not break the trap.
enum LosingYourTail
{
    QUEST_LOSING_YOUR_TAIL          = 24616,

    NPC_DARK_SCOUT                  = 37953,

    SPELL_FREEZING_TRAP_EFFECT      = 70794,
    SPELL_DARK_SCOUT_TRACKER        = 95845,
    SPELL_BELYSRAS_TALISMAN         = 70797,

    SAY_DARK_SCOUT_EASY_PREY        = 0,
    SAY_DARK_SCOUT_HOW_DID_YOU      = 1,
    SAY_DARK_SCOUT_TALISMAN_HINT    = 2
};

float const DarkScoutTrapRange          = 7.0f;
float const DarkScoutSearchRange        = 100.0f;
Milliseconds const DarkScoutTrapScanMs(250);
Milliseconds const DarkScoutEasyPreyMs(2400);
Milliseconds const DarkScoutHintMs(4850);
Milliseconds const DarkScoutRunMs(7100);
Milliseconds const DarkScoutAnswerRunMs(450);

struct npc_gilneas_dark_scout_trap : public ScriptedAI
{
    npc_gilneas_dark_scout_trap(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_scanTimer > diff)
        {
            _scanTimer -= diff;
            return;
        }
        _scanTimer = DarkScoutTrapScanMs.count();

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, DarkScoutTrapRange);
        for (Player* player : players)
        {
            if (!player->IsAlive() || player->GetQuestStatus(QUEST_LOSING_YOUR_TAIL) != QUEST_STATUS_INCOMPLETE)
                continue;

            if (player->HasAura(SPELL_DARK_SCOUT_TRACKER) || player->HasAura(SPELL_FREEZING_TRAP_EFFECT))
                continue;

            me->CastSpell(player, SPELL_FREEZING_TRAP_EFFECT, true);
            if (!player->HasAura(SPELL_FREEZING_TRAP_EFFECT))
                TC_LOG_ERROR("scripts", "npc_gilneas_dark_scout_trap: Freezing Trap Effect %u from trigger " UI64FMTD " did not land on %s",
                    SPELL_FREEZING_TRAP_EFFECT, me->GetSpawnId(), player->GetGUID().ToString().c_str());
        }
    }

private:
    uint32 _scanTimer = 0;
};

struct npc_gilneas_dark_scout : public ScriptedAI
{
    npc_gilneas_dark_scout(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCanDualWield(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _player = player->GetGUID();

        _scheduler.Schedule(DarkScoutEasyPreyMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_DARK_SCOUT_EASY_PREY, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(DarkScoutHintMs, [this](TaskContext /*context*/)
        {
            if (!_answered)
                Talk(SAY_DARK_SCOUT_TALISMAN_HINT, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(DarkScoutRunMs, [this](TaskContext /*context*/)
        {
            RunIn();
        });
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_BELYSRAS_TALISMAN || _answered || !caster || caster->GetGUID() != _player)
            return;

        _answered = true;
        Talk(SAY_DARK_SCOUT_HOW_DID_YOU, caster);
        if (!_running)
            _scheduler.Schedule(DarkScoutAnswerRunMs, [this](TaskContext /*context*/)
            {
                RunIn();
            });
    }

    // Struck before she runs in (a pet, say): she goes for the player at once.
    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/) override
    {
        if (!_running && !_player.IsEmpty())
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                RunIn();
            });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void RunIn()
    {
        if (_running)
            return;

        _running = true;
        me->SetReactState(REACT_AGGRESSIVE);
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || !player->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        AttackStart(player);
    }

    TaskScheduler _scheduler;
    ObjectGuid _player;
    bool _running = false;
    bool _answered = false;
};

// 70797 - Belysra's Talisman
// The dummy goes to the nearest Dark Scout (conditions); a player's own scout is preferred over
// someone else's standing nearer.
class spell_gilneas_belysras_talisman : public SpellScript
{
    PrepareSpellScript(spell_gilneas_belysras_talisman);

    void SelectOwnScout(WorldObject*& target)
    {
        Unit* caster = GetCaster();
        std::list<Creature*> scouts;
        caster->GetCreatureListWithEntryInGrid(scouts, NPC_DARK_SCOUT, DarkScoutSearchRange);
        for (Creature* scout : scouts)
        {
            if (scout->IsAlive() && scout->IsSummon() && scout->ToTempSummon()->GetSummonerGUID() == caster->GetGUID())
            {
                target = scout;
                return;
            }
        }
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_gilneas_belysras_talisman::SelectOwnScout, EFFECT_1, TARGET_UNIT_NEARBY_ENTRY);
    }
};

/*######
## Quest 24627 - At Our Doorstep: Tobias brings word of the Scythe, phase 186
######*/

// The reward spell 71042 makes the player cast Summon Tobias 71036. Tobias runs up to Lord
// Darius Crowley, reports, Crowley roars and gives the order, Tobias answers and runs off north
// out of Tal'doren, and is gone the moment he gets there.
enum AtOurDoorstep
{
    NPC_LORD_DARIUS_CROWLEY         = 37195,

    SAY_TOBIAS_DARK_RANGERS         = 0,
    SAY_TOBIAS_IT_WILL_BE_DONE      = 1,
    SAY_CROWLEY_GET_OUR_MEN         = 0,

    POINT_TOBIAS_REPORT             = 1,
    POINT_TOBIAS_LEAVE              = 2
};

// The spell's own destination is 50 yd behind the player, out of the clearing.
Position const TobiasDoorstepSummonPos      = { -2066.557f, 1290.323f, -84.751f, 4.4636f };
Position const TobiasDoorstepReportPos      = { -2068.977f, 1280.795f, -85.588f };
std::array<Position, 17> const TobiasDoorstepLeavePath =
{ {
    { -2070.357f, 1286.969f, -85.078f },
    { -2070.607f, 1288.969f, -84.828f },
    { -2071.357f, 1291.719f, -84.578f },
    { -2071.857f, 1293.719f, -84.328f },
    { -2072.107f, 1294.719f, -84.078f },
    { -2072.357f, 1295.719f, -84.078f },
    { -2072.607f, 1297.719f, -83.828f },
    { -2073.107f, 1299.469f, -83.578f },
    { -2073.607f, 1301.469f, -83.328f },
    { -2074.107f, 1304.469f, -83.078f },
    { -2075.857f, 1312.969f, -83.328f },
    { -2076.857f, 1316.969f, -83.578f },
    { -2078.357f, 1323.719f, -83.328f },
    { -2079.107f, 1326.719f, -83.078f },
    { -2079.357f, 1328.719f, -82.828f },
    { -2079.857f, 1330.469f, -82.578f },
    { -2080.236f, 1331.142f, -82.569f }
} };
float const TobiasCrowleySearchRange        = 30.0f;
Milliseconds const TobiasDarkRangersMs(3050);
Milliseconds const TobiasCrowleyOrderMs(10600);
Milliseconds const TobiasItWillBeDoneMs(15550);
Milliseconds const TobiasLeaveMs(17500);
Milliseconds const TobiasDespawnDelayMs(350);

struct npc_gilneas_tobias_doorstep : public ScriptedAI
{
    npc_gilneas_tobias_doorstep(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _player = player->GetGUID();

        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_TOBIAS_REPORT, TobiasDoorstepReportPos, false);

        _scheduler.Schedule(TobiasDarkRangersMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_DARK_RANGERS, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(TobiasCrowleyOrderMs, [this](TaskContext /*context*/)
        {
            if (Creature* crowley = me->FindNearestCreature(NPC_LORD_DARIUS_CROWLEY, TobiasCrowleySearchRange))
                sCreatureTextMgr->SendChat(crowley, SAY_CROWLEY_GET_OUR_MEN, ObjectAccessor::GetPlayer(*me, _player));
            else
                TC_LOG_ERROR("scripts", "npc_gilneas_tobias_doorstep: no Lord Darius Crowley %u within %.0f yd of Tobias",
                    uint32(NPC_LORD_DARIUS_CROWLEY), TobiasCrowleySearchRange);
        });
        _scheduler.Schedule(TobiasItWillBeDoneMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_IT_WILL_BE_DONE, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(TobiasLeaveMs, [this](TaskContext /*context*/)
        {
            // MoveSmoothPath overwrites the first point with the mover's own position.
            std::vector<Position> path;
            path.reserve(TobiasDoorstepLeavePath.size() + 1);
            path.push_back(me->GetPosition());
            path.insert(path.end(), TobiasDoorstepLeavePath.begin(), TobiasDoorstepLeavePath.end());

            me->SetWalk(false);
            me->GetMotionMaster()->MoveSmoothPath(POINT_TOBIAS_LEAVE, path.data(), path.size(), false);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_TOBIAS_LEAVE)
            me->DespawnOrUnsummon(TobiasDespawnDelayMs);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _player;
};

// 71036 - Summon Tobias
class spell_gilneas_summon_tobias : public SpellScript
{
    PrepareSpellScript(spell_gilneas_summon_tobias);

    void SetDest(SpellDestination& dest)
    {
        dest.Relocate(TobiasDoorstepSummonPos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_gilneas_summon_tobias::SetDest, EFFECT_0, TARGET_DEST_DEST_BACK);
    }
};

/*######
## Quest 24646 - Take Back What's Ours: the Horn of Tal'doren at Wood's End Cabin, phase 186
######*/

// The Horn of Tal'doren 71061 sends event 23338. Tobias Mistmantle then stands on one fixed spot
// south of the cabin, wherever the player blew the horn, and calls up his worgen: Forcecast Summon
// Tal'doren Tracker 71011 makes every Veteran Dark Ranger within 100 yd cast Summon Tal'doren
// Tracker 71008, so each living ranger gets a tracker of its own somewhere within 50 yd, which runs
// in and takes it on. The rangers turn from the player to the trackers. 25.5 s later Tobias casts
// Retreat Trackers 71018: every tracker War Stomps 71019 (the rangers beside it are stunned 5 s),
// runs to one of four spots below the cabin and leaps off into the woods from there, gone on
// landing. Tobias is gone 43.8 s after he appears. One Tobias at a time: a horn blown while he is
// out does nothing.
// Neither side can kill the other (creature_sparring_template, 85 % for both entries).
enum TakeBackWhatsOurs
{
    NPC_VETERAN_DARK_RANGER             = 38022,
    NPC_TALDOREN_TRACKER                = 38027,
    NPC_TOBIAS_MISTMANTLE_HORN          = 38029,

    SPELL_FORCECAST_SUMMON_TRACKER      = 71011,
    SPELL_RETREAT_TRACKERS              = 71018,
    SPELL_WAR_STOMP                     = 71019,

    SAY_TOBIAS_KEEP_THEM_OCCUPIED       = 0,
    SAY_TOBIAS_FALL_BACK                = 1,

    POINT_TRACKER_REGROUP               = 1,
    POINT_TRACKER_LAND                  = 2
};

Position const TobiasHornPos            = { -2146.12f, 1583.35f, -48.8068f, 1.23918f };
float const TobiasHornSearchRadius      = 5.0f;
uint32 const TobiasHornDespawnMs        = 43800;
Milliseconds const TobiasCallTrackersMs(2085);
Milliseconds const TobiasKeepThemOccupiedMs(2210);
Milliseconds const TobiasRetreatMs(27605);
Milliseconds const TobiasFallBackMs(27730);

// Each tracker picks one pair at random: where it regroups, and where it lands.
std::array<std::pair<Position, Position>, 4> const TrackerRetreatRoutes =
{ {
    { { -2121.42f, 1583.71f, -48.57f }, { -2036.51f, 1538.77f, -49.31f } },
    { { -2120.76f, 1580.08f, -49.05f }, { -2164.89f, 1506.46f, -52.60f } },
    { { -2111.50f, 1584.73f, -48.00f }, { -2047.72f, 1530.62f, -50.58f } },
    { { -2140.88f, 1578.15f, -49.55f }, { -2135.28f, 1511.42f, -55.85f } }
} };
float const TrackerSummonRadius         = 50.0f;
float const TrackerRangerSearch         = 40.0f;
// Enough to take a ranger off a player it has been fighting for a while.
float const TrackerRangerThreat         = 10000.0f;
float const TrackerRetreatSpeed         = 9.6f;
float const TrackerLeapSpeed            = 24.0f;
float const TrackerLeapApex             = 25.0f;
Milliseconds const TrackerEngageMs(330);
Milliseconds const TrackerRetreatRunMs(410);
Milliseconds const TrackerLeapDelayMs(1000);
// Only a fallback: Tobias calls the retreat 25.5 s after the trackers appear.
Milliseconds const TrackerSelfRetreatMs(30000);

struct npc_gilneas_tobias_horn : public ScriptedAI
{
    npc_gilneas_tobias_horn(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        _player = summoner->GetGUID();

        // The horn works from anywhere; with no player near, his cell would not be updated.
        me->setActive(true);

        _scheduler.Schedule(TobiasCallTrackersMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_FORCECAST_SUMMON_TRACKER, true);
        });
        _scheduler.Schedule(TobiasKeepThemOccupiedMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_KEEP_THEM_OCCUPIED, ObjectAccessor::GetPlayer(*me, _player));
        });
        _scheduler.Schedule(TobiasRetreatMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_RETREAT_TRACKERS, true);
        });
        _scheduler.Schedule(TobiasFallBackMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_TOBIAS_FALL_BACK, ObjectAccessor::GetPlayer(*me, _player));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _player;
};

struct npc_gilneas_taldoren_tracker : public ScriptedAI
{
    npc_gilneas_taldoren_tracker(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void IsSummonedBy(Unit* summoner) override
    {
        me->setActive(true);

        ObjectGuid rangerGuid = summoner->GetGUID();
        _scheduler.Schedule(TrackerEngageMs, [this, rangerGuid](TaskContext /*context*/)
        {
            Creature* ranger = ObjectAccessor::GetCreature(*me, rangerGuid);
            if (!ranger || !ranger->IsAlive())
                ranger = FindRanger();
            if (ranger)
                Engage(ranger);
        });
        _scheduler.Schedule(TrackerSelfRetreatMs, [this](TaskContext /*context*/)
        {
            Retreat();
        });
    }

    void AttackStart(Unit* who) override
    {
        if (_retreating)
            return;

        ScriptedAI::AttackStart(who);
    }

    // Its ranger killed and nobody else on it: on to the next ranger, not back to where it appeared.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_retreating)
            return;

        if (Creature* ranger = FindRanger())
        {
            Engage(ranger);
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_RETREAT_TRACKERS)
            Retreat();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (!_retreating)
            return;

        if (type == POINT_MOTION_TYPE && id == POINT_TRACKER_REGROUP)
        {
            _scheduler.Schedule(TrackerLeapDelayMs, [this](TaskContext /*context*/)
            {
                // MoveJump takes the launch speed; the apex is speedZ^2 / 2g
                me->GetMotionMaster()->MoveJump(_landing, TrackerLeapSpeed,
                    std::sqrt(2.0f * Movement::gravity * TrackerLeapApex), POINT_TRACKER_LAND);
            });
        }
        else if (type == EFFECT_MOTION_TYPE && id == POINT_TRACKER_LAND)
        {
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                me->DespawnOrUnsummon();
            });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_retreating || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    Creature* FindRanger() const
    {
        std::list<Creature*> rangers;
        me->GetCreatureListWithEntryInGrid(rangers, NPC_VETERAN_DARK_RANGER, TrackerRangerSearch);
        rangers.remove_if([](Creature* ranger) { return !ranger->IsAlive() || ranger->IsInEvadeMode(); });
        if (rangers.empty())
            return nullptr;

        rangers.sort(Trinity::ObjectDistanceOrderPred(me));
        return rangers.front();
    }

    void Engage(Creature* ranger)
    {
        AttackStart(ranger);
        me->AddThreat(ranger, TrackerRangerThreat);

        if (!ranger->IsInCombat() && ranger->IsAIEnabled)
            ranger->AI()->AttackStart(me);
        ranger->AddThreat(me, TrackerRangerThreat);
    }

    void Retreat()
    {
        if (_retreating)
            return;

        _retreating = true;
        _scheduler.CancelAll();

        DoCastSelf(SPELL_WAR_STOMP, true);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);

        auto const& route = Trinity::Containers::SelectRandomContainerElement(TrackerRetreatRoutes);
        _landing = route.second;
        Position const regroup = route.first;
        _scheduler.Schedule(TrackerRetreatRunMs, [this, regroup](TaskContext /*context*/)
        {
            me->SetWalk(false);
            me->SetSpeed(MOVE_RUN, TrackerRetreatSpeed);
            me->GetMotionMaster()->MovePoint(POINT_TRACKER_REGROUP, regroup, false);
        });
    }

    TaskScheduler _scheduler;
    Position _landing;
    bool _retreating = false;
};

// 71061 - Horn of Tal'doren
class spell_gilneas_horn_of_taldoren : public SpellScript
{
    PrepareSpellScript(spell_gilneas_horn_of_taldoren);

    void HandleSendEvent(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        if (!caster || FindTobias(caster))
            return;

        if (!caster->SummonCreature(NPC_TOBIAS_MISTMANTLE_HORN, TobiasHornPos, TEMPSUMMON_TIMED_DESPAWN, TobiasHornDespawnMs))
            TC_LOG_ERROR("scripts", "spell_gilneas_horn_of_taldoren: could not summon Tobias Mistmantle %u",
                uint32(NPC_TOBIAS_MISTMANTLE_HORN));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_horn_of_taldoren::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }

private:
    struct TobiasOutCheck
    {
        bool operator()(Creature* creature) const
        {
            return creature->GetEntry() == NPC_TOBIAS_MISTMANTLE_HORN && creature->IsAlive()
                && creature->GetExactDist2d(&TobiasHornPos) <= TobiasHornSearchRadius;
        }
    };

    // Searched round his spot, not round the player, who may be far off.
    static Creature* FindTobias(Unit* caster)
    {
        Creature* tobias = nullptr;
        TobiasOutCheck check;
        Trinity::CreatureSearcher<TobiasOutCheck> searcher(caster, tobias, check);
        Cell::VisitGridObjects(TobiasHornPos.GetPositionX(), TobiasHornPos.GetPositionY(), caster->GetMap(), searcher, TobiasHornSearchRadius);
        return tobias;
    }
};

// 71008 - Summon Tal'doren Tracker
// The target type alone puts the tracker 1 yd beside its ranger; it belongs anywhere in the
// spell's 50 yd radius, facing its ranger.
class spell_gilneas_summon_taldoren_tracker : public SpellScript
{
    PrepareSpellScript(spell_gilneas_summon_taldoren_tracker);

    void SetDest(SpellDestination& dest)
    {
        Unit* caster = GetCaster();
        Position pos = caster->GetRandomPoint(*caster, TrackerSummonRadius);
        pos.SetOrientation(pos.GetAngle(caster));
        dest.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_gilneas_summon_taldoren_tracker::SetDest, EFFECT_0, TARGET_DEST_CASTER_SUMMON);
    }
};

/*######
## Quest 24593 - Neither Human Nor Beast: the Wells of Tal'doren, phase 186
######*/

// Each well has a Generic Trigger standing on it and a druid 3 yd away. Opening a well for the
// quest puts Tal'doren Well 71200 (the 12 s glow) on its trigger, and the druid blesses the
// player. The wells carry no spell of their own (Data10 is 0), so the player never gets the
// aura. A well whose objective is already done does nothing.
// GossipHello runs at the top of GameObject::Use, before the core credits the objective; the
// client's report-use packet calls it a second time with reportUse set, which is ignored.
enum NeitherHumanNorBeast
{
    QUEST_NEITHER_HUMAN_NOR_BEAST   = 24593,

    NPC_GENERIC_TRIGGER_MULTIPHASE  = 35374,
    NPC_LYROS_SWIFTWIND             = 37870,
    NPC_VASSANDRA_STORMCLAW         = 37873,
    NPC_TALRAN_OF_THE_WILD          = 36814,

    GO_WELL_OF_FURY                 = 201950,
    GO_WELL_OF_TRANQUILITY          = 201951,
    GO_WELL_OF_BALANCE              = 201952,

    SPELL_TALDOREN_WELL             = 71200,

    SAY_DRUID_WELL_BLESSING         = 0
};

float const WellTriggerSearchRange  = 2.0f;
float const WellDruidSearchRange    = 10.0f;

struct go_gilneas_taldoren_well : public GameObjectAI
{
    go_gilneas_taldoren_well(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse || !IsObjectiveOpen(player))
            return false;

        if (Creature* trigger = go->FindNearestCreature(NPC_GENERIC_TRIGGER_MULTIPHASE, WellTriggerSearchRange))
            trigger->CastSpell(trigger, SPELL_TALDOREN_WELL, true);

        if (uint32 druidEntry = GetDruidEntry())
            if (Creature* druid = go->FindNearestCreature(druidEntry, WellDruidSearchRange))
                druid->AI()->Talk(SAY_DRUID_WELL_BLESSING, player);

        return false;
    }

private:
    bool IsObjectiveOpen(Player* player) const
    {
        if (player->GetQuestStatus(QUEST_NEITHER_HUMAN_NOR_BEAST) != QUEST_STATUS_INCOMPLETE)
            return false;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_NEITHER_HUMAN_NOR_BEAST);
        for (QuestObjective const& objective : quest->GetObjectives())
            if (objective.Type == QUEST_OBJECTIVE_GAMEOBJECT && objective.ObjectID == int32(go->GetEntry()))
                return !player->IsQuestObjectiveComplete(objective);

        return false;
    }

    uint32 GetDruidEntry() const
    {
        switch (go->GetEntry())
        {
            case GO_WELL_OF_FURY:           return NPC_LYROS_SWIFTWIND;
            case GO_WELL_OF_TRANQUILITY:    return NPC_VASSANDRA_STORMCLAW;
            case GO_WELL_OF_BALANCE:        return NPC_TALRAN_OF_THE_WILD;
            default:                        return 0;
        }
    }
};

/*######
## Quest 24593 - Neither Human Nor Beast: the turn-in, phase 186
######*/

// Lord Darius Crowley's reward spell 72829 makes the player cast Tal'doren Master 72777, which
// summons Lorna Crowley, Lord Godfrey and King Genn Greymane on the three triggers at the west
// entrance (a condition pins each summon to its own trigger) and teaches Two Forms. Lorna runs in
// to her father, Godfrey and Genn walk in behind her; Godfrey orders Crowley into the king's army,
// Genn takes his worgen form and comes as an equal, and Crowley pledges his men. Each of the three
// plays its part on its own clock from the summon and has Crowley answer it; all three are gone
// 69-75 s in, where they stand.
enum NeitherHumanNorBeastTurnIn
{
    SPELL_WORGEN_COMBAT_TRANSFORM_FX    = 81768,
    SPELL_WORGEN_TRANSFORM              = 81908,

    DISPLAY_GENN_WORGEN                 = 31177,

    SAY_LORNA_FATHER                    = 0,
    SAY_GODFREY_BOUND_BY_LAW            = 0,
    SAY_GODFREY_IMPOSSIBLE              = 1,
    SAY_GENN_AS_AN_EQUAL                = 0,
    SAY_GENN_IT_IS_DECIDED              = 1,
    SAY_CROWLEY_LORNA                   = 1,
    SAY_CROWLEY_THIS_TOAD               = 2,
    SAY_CROWLEY_AYE_GENN                = 3,

    POINT_TALDOREN_ARRIVE               = 1,
    POINT_TALDOREN_TO_CROWLEY           = 2
};

std::array<Position, 4> const LornaArrivePath =
{ {
    { -2102.981f, 1281.426f, -83.874f },
    { -2096.678f, 1278.391f, -84.082f },
    { -2091.275f, 1275.789f, -84.336f },
    { -2089.681f, 1275.028f, -84.591f }
} };
std::array<Position, 7> const LornaToCrowleyPath =
{ {
    { -2087.435f, 1275.572f, -84.503f },
    { -2085.435f, 1275.822f, -85.003f },
    { -2083.435f, 1276.072f, -85.003f },
    { -2081.435f, 1276.322f, -85.253f },
    { -2079.685f, 1276.572f, -85.253f },
    { -2075.935f, 1277.072f, -85.003f },
    { -2071.688f, 1277.616f, -85.414f }
} };
std::array<Position, 25> const GodfreyArrivePath =
{ {
    { -2116.842f, 1290.467f, -81.457f },
    { -2115.854f, 1290.621f, -81.890f },
    { -2114.877f, 1290.772f, -82.470f },
    { -2113.982f, 1290.324f, -82.660f },
    { -2113.088f, 1289.877f, -83.028f },
    { -2112.193f, 1289.430f, -83.200f },
    { -2111.299f, 1288.982f, -83.477f },
    { -2108.615f, 1287.641f, -83.848f },
    { -2100.000f, 1283.333f, -83.920f },
    { -2095.834f, 1282.813f, -83.918f },
    { -2094.791f, 1282.292f, -83.932f },
    { -2094.084f, 1281.585f, -83.763f },
    { -2093.750f, 1281.250f, -83.831f },
    { -2092.188f, 1281.250f, -83.798f },
    { -2091.666f, 1281.250f, -83.798f },
    { -2089.584f, 1281.250f, -83.646f },
    { -2088.690f, 1281.697f, -83.412f },
    { -2087.500f, 1282.292f, -83.473f },
    { -2085.559f, 1281.808f, -83.690f },
    { -2083.617f, 1281.323f, -84.063f },
    { -2083.334f, 1281.250f, -84.371f },
    { -2082.522f, 1280.666f, -84.614f },
    { -2081.709f, 1280.082f, -85.163f },
    { -2080.897f, 1279.498f, -85.405f },
    { -2080.084f, 1278.914f, -85.828f }
} };
std::array<Position, 22> const GennArrivePath =
{ {
    { -2116.418f, 1291.036f, -82.115f },
    { -2115.645f, 1290.402f, -81.890f },
    { -2114.871f, 1289.769f, -82.305f },
    { -2114.098f, 1289.135f, -82.508f },
    { -2113.324f, 1288.501f, -82.725f },
    { -2111.777f, 1287.233f, -82.961f },
    { -2110.231f, 1285.966f, -83.483f },
    { -2107.137f, 1283.431f, -83.701f },
    { -2105.590f, 1282.163f, -83.479f },
    { -2101.723f, 1278.994f, -83.655f },
    { -2097.508f, 1275.541f, -83.500f },
    { -2095.167f, 1274.059f, -83.402f },
    { -2094.167f, 1274.059f, -83.402f },
    { -2092.167f, 1273.809f, -83.652f },
    { -2091.167f, 1273.809f, -83.902f },
    { -2090.167f, 1273.809f, -84.152f },
    { -2088.167f, 1273.559f, -84.402f },
    { -2087.417f, 1273.559f, -84.402f },
    { -2086.417f, 1273.559f, -84.652f },
    { -2083.417f, 1273.309f, -84.902f },
    { -2081.417f, 1273.059f, -85.152f },
    { -2077.325f, 1272.576f, -85.305f }
} };
// Godfrey covers his longer way in as long as Genn takes over his.
float const GodfreyArriveSpeed          = 2.91f;
float const TaldorenCrowleySearchRange  = 40.0f;
Milliseconds const LornaFatherMs(2840);
Milliseconds const CrowleyLornaMs(4080);
Milliseconds const LornaToCrowleyMs(7320);
Milliseconds const GodfreyBoundByLawMs(15000);
Milliseconds const CrowleyThisToadMs(28380);
Milliseconds const GennTransformMs(34840);
Milliseconds const GodfreyImpossibleMs(42540);
Milliseconds const CrowleyAyeGennMs(44150);
Milliseconds const GennItIsDecidedMs(55500);
Milliseconds const GennDespawnMs(68620);
Milliseconds const GodfreyDespawnMs(72890);
Milliseconds const LornaDespawnMs(75320);

struct npc_gilneas_taldoren_reunion : public ScriptedAI
{
    npc_gilneas_taldoren_reunion(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

protected:
    Player* GetPlayer() const
    {
        return ObjectAccessor::GetPlayer(*me, _player);
    }

    Creature* GetCrowley() const
    {
        Creature* crowley = me->FindNearestCreature(NPC_LORD_DARIUS_CROWLEY, TaldorenCrowleySearchRange);
        if (!crowley)
            TC_LOG_ERROR("scripts", "npc_gilneas_taldoren_reunion: no Lord Darius Crowley %u within %.0f yd of %u",
                uint32(NPC_LORD_DARIUS_CROWLEY), TaldorenCrowleySearchRange, me->GetEntry());
        return crowley;
    }

    void CrowleySay(uint8 group) const
    {
        if (Creature* crowley = GetCrowley())
            sCreatureTextMgr->SendChat(crowley, group, GetPlayer());
    }

    void FaceCrowley()
    {
        if (Creature* crowley = GetCrowley())
            me->SetFacingToObject(crowley);
    }

    template<size_t N>
    void MoveAlong(uint32 pointId, std::array<Position, N> const& route, bool walk)
    {
        // MoveSmoothPath overwrites the first point with the mover's own position.
        std::vector<Position> path;
        path.reserve(N + 1);
        path.push_back(me->GetPosition());
        path.insert(path.end(), route.begin(), route.end());

        me->SetWalk(walk);
        me->GetMotionMaster()->MoveSmoothPath(pointId, path.data(), path.size(), walk);
    }

    void ScheduleDespawn(Milliseconds delay)
    {
        _scheduler.Schedule(delay, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    TaskScheduler _scheduler;
    ObjectGuid _player;
};

struct npc_gilneas_taldoren_lorna : public npc_gilneas_taldoren_reunion
{
    npc_gilneas_taldoren_lorna(Creature* creature) : npc_gilneas_taldoren_reunion(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (!summoner->IsPlayer())
            return;

        _player = summoner->GetGUID();
        MoveAlong(POINT_TALDOREN_ARRIVE, LornaArrivePath, false);

        _scheduler.Schedule(LornaFatherMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_LORNA_FATHER, GetPlayer());
        });
        _scheduler.Schedule(CrowleyLornaMs, [this](TaskContext /*context*/)
        {
            CrowleySay(SAY_CROWLEY_LORNA);
        });
        _scheduler.Schedule(LornaToCrowleyMs, [this](TaskContext /*context*/)
        {
            MoveAlong(POINT_TALDOREN_TO_CROWLEY, LornaToCrowleyPath, false);
        });
        ScheduleDespawn(LornaDespawnMs);
    }
};

struct npc_gilneas_taldoren_godfrey : public npc_gilneas_taldoren_reunion
{
    npc_gilneas_taldoren_godfrey(Creature* creature) : npc_gilneas_taldoren_reunion(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (!summoner->IsPlayer())
            return;

        _player = summoner->GetGUID();
        me->SetSpeed(MOVE_WALK, GodfreyArriveSpeed);
        MoveAlong(POINT_TALDOREN_ARRIVE, GodfreyArrivePath, true);

        _scheduler.Schedule(GodfreyBoundByLawMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_GODFREY_BOUND_BY_LAW, GetPlayer());
        });
        _scheduler.Schedule(CrowleyThisToadMs, [this](TaskContext /*context*/)
        {
            CrowleySay(SAY_CROWLEY_THIS_TOAD);
        });
        _scheduler.Schedule(GodfreyImpossibleMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_GODFREY_IMPOSSIBLE, GetPlayer());
        });
        ScheduleDespawn(GodfreyDespawnMs);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_TALDOREN_ARRIVE)
            FaceCrowley();
    }
};

struct npc_gilneas_taldoren_genn : public npc_gilneas_taldoren_reunion
{
    npc_gilneas_taldoren_genn(Creature* creature) : npc_gilneas_taldoren_reunion(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        if (!summoner->IsPlayer())
            return;

        _player = summoner->GetGUID();
        MoveAlong(POINT_TALDOREN_ARRIVE, GennArrivePath, true);

        _scheduler.Schedule(GennTransformMs, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_WORGEN_COMBAT_TRANSFORM_FX);
            DoCastSelf(SPELL_WORGEN_TRANSFORM);
            me->SetDisplayId(DISPLAY_GENN_WORGEN);
            me->SetNativeDisplayId(DISPLAY_GENN_WORGEN);
            Talk(SAY_GENN_AS_AN_EQUAL, GetPlayer());
        });
        _scheduler.Schedule(CrowleyAyeGennMs, [this](TaskContext /*context*/)
        {
            CrowleySay(SAY_CROWLEY_AYE_GENN);
        });
        _scheduler.Schedule(GennItIsDecidedMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_GENN_IT_IS_DECIDED, GetPlayer());
        });
        ScheduleDespawn(GennDespawnMs);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_TALDOREN_ARRIVE)
            FaceCrowley();
    }
};

enum LearnTwoForms
{
    SPELL_FORCE_WORGEN_ALTERED_FORM     = 98274
};

// 72857 - Learn Two Forms
// From the Last Stand turn-in the player is held in worgen form by Force Worgen Altered Form. Two
// Forms frees them: they stay a worgen on Altered Form 97709, which Two Forms toggles, and the
// forced form goes. Two Forms refuses to turn back while more than one altered form is on.
class spell_gilneas_learn_two_forms : public SpellScript
{
    PrepareSpellScript(spell_gilneas_learn_two_forms);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ALTERED_FORM_RACIAL, SPELL_FORCE_WORGEN_ALTERED_FORM });
    }

    void HandleAfterHit()
    {
        Unit* target = GetHitUnit();
        if (!target || !target->HasAura(SPELL_FORCE_WORGEN_ALTERED_FORM))
            return;

        // The altered form goes on first, or the player turns human for a moment.
        if (!target->HasAura(SPELL_ALTERED_FORM_RACIAL))
            target->CastSpell(target, SPELL_ALTERED_FORM_RACIAL, true);
        target->RemoveAurasDueToSpell(SPELL_FORCE_WORGEN_ALTERED_FORM);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_gilneas_learn_two_forms::HandleAfterHit);
    }
};

/*######
## Quest 24592 - Betrayal at Tempest's Reach: the watchmen and their mastiffs, phase 186
######*/

// A watchman and the Mountain Mastiff beside him are one pair: a creature_formations group with
// the watchman leading, walking his beat or standing his post. A pair comes back as a pair.
// Neither half respawns while the other is still alive (the dog does not turn up alone beside a
// watchman halfway along his beat), and whichever half respawns first brings its dead partner
// back with it, each on its own spawn point. A watchman or mastiff with no formation row is a
// lone creature and respawns on its own timer.
enum TempestsReachWatch
{
    NPC_TEMPESTS_REACH_WATCHMAN     = 37716,
    SPELL_FISTICUFFS                = 75356
};

struct npc_gilneas_tempests_reach_watch : public ScriptedAI
{
    npc_gilneas_tempests_reach_watch(Creature* creature) : ScriptedAI(creature)
    {
        // The formation table is loaded once at startup; the partners never change.
        CreatureGroupInfoType const& groups = sFormationMgr->CreatureGroupMap;
        auto own = groups.find(me->GetSpawnId());
        if (!me->GetSpawnId() || own == groups.end())
            return;

        for (auto const& member : groups)
            if (member.first != me->GetSpawnId() && member.second->leaderGUID == own->second->leaderGUID)
                _partners.push_back(member.first);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    // Players and their pets only. Genn, Godfrey and Lord Hewell stand among the posts in a
    // faction the watch is hostile to; anything of theirs that moves (the Godfrey of the
    // turn-in scene) would otherwise start a fight on sight.
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetCharmerOrOwnerPlayerOrPlayerItself())
            ScriptedAI::MoveInLineOfSight(who);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        if (me->GetEntry() != NPC_TEMPESTS_REACH_WATCHMAN)
            return;

        _scheduler.Schedule(Seconds(2), Seconds(10), [this](TaskContext context)
        {
            DoCastVictim(SPELL_FISTICUFFS);
            context.Repeat(Seconds(8), Seconds(12));
        });
    }

    bool CanRespawn() override
    {
        for (Creature* partner : Partners())
            if (partner->IsAlive())
                return false;
        return true;
    }

    void JustRespawned() override
    {
        for (Creature* partner : Partners())
            if (!partner->IsAlive())
                partner->Respawn(true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            _scheduler.Update(diff);

        DoMeleeAttackIfReady();
    }

private:
    // A partner in a grid nobody has loaded is not found, and does not hold this one back.
    std::vector<Creature*> Partners() const
    {
        std::vector<Creature*> found;
        for (ObjectGuid::LowType spawnId : _partners)
        {
            auto bounds = me->GetMap()->GetCreatureBySpawnIdStore().equal_range(spawnId);
            for (auto itr = bounds.first; itr != bounds.second; ++itr)
                found.push_back(itr->second);
        }
        return found;
    }

    std::vector<ObjectGuid::LowType> _partners;
    TaskScheduler _scheduler;
};

/*######
## Quest 24592 - Betrayal at Tempest's Reach: the turn-in, phase 186
######*/

// Handing the quest in to King Genn Greymane: Genn tells Godfrey it is over, Godfrey answers that
// he would sooner die, runs to the cliff edge south of them and leaps off it, out of sight below.
// The standing Godfrey is in phase 196, which the player holds only until the quest is rewarded
// (phase_area + conditions), so he is gone for this player the moment the quest is handed in; the
// Godfrey who runs is a summon of Genn's on the same spot, in 186, and despawns on landing.
// The Watchmen turn friendly through 61899 Force Reaction 1 (spell_area), not through this script.
enum BetrayalAtTempestsReach
{
    QUEST_BETRAYAL_AT_TEMPESTS_REACH    = 24592,
    NPC_LORD_GODFREY_TEMPESTS_REACH     = 37875,

    SAY_GENN_ITS_OVER                   = 0,
    SAY_GODFREY_SOONER_DIE              = 0,

    POINT_GODFREY_CLIFF_EDGE            = 1,
    POINT_GODFREY_LEAP                  = 2
};

Position const GodfreyStandPos          = { -2041.35f, 979.016f, 70.1487f, 4.328f };
std::array<Position, 2> const GodfreyCliffPath = { {
    { -2050.9949f, 953.2934f, 70.03726f },
    { -2053.5886f, 941.73956f, 69.98788f }
} };
Position const GodfreyLeapPos           = { -2054.75f, 893.833f, 19.1086f };
// 69.9 yd in 2913 ms with a 15 yd arc: speedZ = sqrt(2 * gravity * 15).
float const GodfreyLeapSpeedXY          = 23.99f;
float const GodfreyLeapSpeedZ           = 24.06f;

Milliseconds const GennSecondTalkMs(9330);
Milliseconds const GodfreySoonerDieMs(4500);
Milliseconds const GodfreyRunMs(8600);
Milliseconds const GodfreyLandedDespawnMs(250);
// Only a fallback: he is gone 17 s in when the leap lands.
Milliseconds const GodfreyWatchdogMs(25000);

struct npc_gilneas_tempests_reach_genn : public ScriptedAI
{
    npc_gilneas_tempests_reach_genn(Creature* creature) : ScriptedAI(creature) { }

    // The watch is hostile to his faction; he does not go for them on sight.
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() != QUEST_BETRAYAL_AT_TEMPESTS_REACH)
            return;

        Talk(SAY_GENN_ITS_OVER, player);
        if (!me->SummonCreature(NPC_LORD_GODFREY_TEMPESTS_REACH, GodfreyStandPos, TEMPSUMMON_MANUAL_DESPAWN))
            TC_LOG_ERROR("scripts", "npc_gilneas_tempests_reach_genn: could not summon Lord Godfrey %u",
                uint32(NPC_LORD_GODFREY_TEMPESTS_REACH));

        _scheduler.Schedule(GennSecondTalkMs, [this](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// The template is shared with the standing Godfrey, who does nothing.
struct npc_gilneas_tempests_reach_godfrey : public ScriptedAI
{
    npc_gilneas_tempests_reach_godfrey(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        // He runs through the watch's posts, and they are hostile to his faction.
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);

        _scheduler.Schedule(GodfreySoonerDieMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_GODFREY_SOONER_DIE);
        });
        _scheduler.Schedule(GodfreyRunMs, [this](TaskContext /*context*/)
        {
            // MoveSmoothPath overwrites the first point with the mover's own position.
            std::vector<Position> path;
            path.push_back(me->GetPosition());
            path.insert(path.end(), GodfreyCliffPath.begin(), GodfreyCliffPath.end());

            me->SetWalk(false);
            me->GetMotionMaster()->MoveSmoothPath(POINT_GODFREY_CLIFF_EDGE, path.data(), path.size(), false);
        });
        _scheduler.Schedule(GodfreyWatchdogMs, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    // A jump informs even when cut short, and from inside MotionMaster: act on it a tick later.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || !me->IsSummon())
            return;

        if (id == POINT_GODFREY_CLIFF_EDGE)
            _scheduler.Schedule(Milliseconds(0), [this](TaskContext /*context*/)
            {
                me->GetMotionMaster()->MoveJump(GodfreyLeapPos, GodfreyLeapSpeedXY, GodfreyLeapSpeedZ, POINT_GODFREY_LEAP);
            });
        else if (id == POINT_GODFREY_LEAP)
            _scheduler.Schedule(GodfreyLandedDespawnMs, [this](TaskContext /*context*/)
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
};

/*######
## Quest 24575 - Liberation Day: the slavedrivers, the slaves and their Ball and Chains, phase 186
######*/

// Each Enslaved Villager in the mine works beside its own Ball and Chain, about a yard away; the
// nearest other villager is more than 15 yd off. A Slaver's Key opens the chain (lock 1851): the
// core credits the objective and casts Rescue Enslaved Villager 70354 from the chain, which finds
// the villager through its conditions row. From that hit the villager stops working, says its
// line after 2 s, runs about 8 yd off in a random direction 6.6 s after it was freed, and is gone
// the moment it gets there, back 31 s later. The chain fades 1.05 s after it opens and is gone
// 0.15 s later, back 36 s after that, about a second before its villager.
// The chain's template carries GO_FLAG_NODESPAWN in its addon, so the core's own deactivation
// sends no despawn and leaves the timing to the script. The object loads as NODESPAWN anyway
// (neither consumable nor noDamageImmune), so SetLootState cannot hide it: SetRespawnTime does.
// The addon also carries GO_FLAG_LOCKED: the client casts the key's Opening 3366 only at a locked
// object, and without the flag a click does nothing. The lock comes off when the chain opens and
// goes back on once it is hidden, so it returns locked.
enum LiberationDay
{
    SPELL_RESCUE_ENSLAVED_VILLAGER  = 70354,
    SPELL_SKULL_CRACK               = 3551,

    SAY_VILLAGER_FREED              = 0,
    SAY_SLAVEDRIVER_DRIVE           = 0,

    POINT_VILLAGER_RUN              = 1,

    TASK_GROUP_SLAVEDRIVER_IDLE     = 1
};

Milliseconds const VillagerStopWorkMs   = Milliseconds(300);
Milliseconds const VillagerSayMs        = Milliseconds(2000);
Milliseconds const VillagerRunMs        = Milliseconds(6600);
Milliseconds const VillagerArriveMs     = Milliseconds(100);
// Only a fallback: the run is 2 s at most.
Milliseconds const VillagerWatchdogMs   = Milliseconds(3000);
Seconds const VillagerRespawn           = Seconds(31);
float const VillagerRunDist             = 8.0f;
// A run cut shorter than this by a wall is tried in another direction.
float const VillagerRunMinDist          = 4.0f;
uint8 const VillagerRunTries            = 8;

Milliseconds const ChainFadeMs          = Milliseconds(1050);
Milliseconds const ChainGoneMs          = Milliseconds(1200);
int32 const ChainRespawnSecs            = 36;

// A slavedriver on a post points at the workers every 60-90 s, and about one time in fifteen
// yells at them as he does; one walking a route does neither.
uint32 const SlavedriverYellChance      = 15;

struct npc_gilneas_enslaved_villager : public ScriptedAI
{
    npc_gilneas_enslaved_villager(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _freed = false;
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_RESCUE_ENSLAVED_VILLAGER || _freed)
            return;

        _freed = true;
        _scheduler.Schedule(VillagerStopWorkMs, [this](TaskContext /*context*/)
        {
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
        });
        _scheduler.Schedule(VillagerSayMs, [this](TaskContext /*context*/)
        {
            Talk(SAY_VILLAGER_FREED);
        });
        _scheduler.Schedule(VillagerRunMs, [this](TaskContext /*context*/)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_VILLAGER_RUN, RunDestination(), false);
            _scheduler.Schedule(VillagerWatchdogMs, [this](TaskContext /*context*/)
            {
                me->DespawnOrUnsummon(0, VillagerRespawn);
            });
        });
    }

    // Despawning from inside MotionMaster is not safe: leave it to the next update.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_VILLAGER_RUN || !_freed)
            return;

        _scheduler.CancelAll();
        _scheduler.Schedule(VillagerArriveMs, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon(0, VillagerRespawn);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    // Pathfinding is off here, so the point is stopped short of the mine walls by line of sight.
    Position RunDestination()
    {
        Position best = me->GetPosition();
        for (uint8 i = 0; i < VillagerRunTries; ++i)
        {
            Position dest = me->GetFirstCollisionPosition(VillagerRunDist, frand(0.0f, 2.0f * float(M_PI)));
            if (me->GetExactDist2d(&dest) > me->GetExactDist2d(&best))
                best = dest;
            if (me->GetExactDist2d(&best) >= VillagerRunMinDist)
                break;
        }
        return best;
    }

    TaskScheduler _scheduler;
    bool _freed = false;
};

struct go_gilneas_ball_and_chain : public GameObjectAI
{
    go_gilneas_ball_and_chain(GameObject* go) : GameObjectAI(go) { }

    // A second key on a chain already opened would only be wasted.
    bool GossipHello(Player* /*player*/, bool /*reportUse*/) override
    {
        return _opened;
    }

    void OnStateChanged(uint32 state, Unit* /*unit*/) override
    {
        if (state != GO_ACTIVATED || _opened)
            return;

        _opened = true;
        go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
        _scheduler.Schedule(ChainFadeMs, [this](TaskContext /*context*/)
        {
            go->SendGameObjectDespawn();
        });
        _scheduler.Schedule(ChainGoneMs, [this](TaskContext /*context*/)
        {
            // The NODESPAWN return leaves the chain in GO_JUST_DEACTIVATED, and only GO_READY
            // counts a respawn timer down.
            go->SetLootState(GO_READY);
            go->SetRespawnTime(ChainRespawnSecs);
            go->UpdateObjectVisibility();
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
            _opened = false;
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _opened = false;
};

struct npc_gilneas_forsaken_slavedriver : public ScriptedAI
{
    npc_gilneas_forsaken_slavedriver(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();

        if (me->GetDefaultMovementType() == WAYPOINT_MOTION_TYPE)
            return;

        _scheduler.Schedule(Seconds(0), Seconds(90), TASK_GROUP_SLAVEDRIVER_IDLE, [this](TaskContext context)
        {
            if (!me->isMoving())
            {
                if (urand(1, SlavedriverYellChance) == 1)
                    Talk(SAY_SLAVEDRIVER_DRIVE);
                else
                    me->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
            }
            context.Repeat(Seconds(60), Seconds(90));
        });
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _scheduler.CancelGroup(TASK_GROUP_SLAVEDRIVER_IDLE);
        _scheduler.Schedule(Seconds(5), Seconds(8), [this](TaskContext context)
        {
            DoCastVictim(SPELL_SKULL_CRACK);
            context.Repeat(Seconds(12), Seconds(15));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            _scheduler.Update(diff);
            return;
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            _scheduler.Update(diff);

        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

void AddSC_gilneas_c3()
{
    RegisterCreatureAI(npc_gilneas_crash_survivor);
    RegisterCreatureAI(npc_gilneas_marsh_crocolisk);
    RegisterCreatureAI(npc_gilneas_koroth_the_hillbreaker);
    RegisterSpellScript(spell_gilneas_koroths_banner_swiped);
    RegisterCreatureAI(npc_gilneas_crash_site_liam);
    RegisterCreatureAI(npc_gilneas_forsaken_squadron);
    RegisterCreatureAI(npc_gilneas_koroth_banner_fight);
    RegisterCreatureAI(npc_gilneas_dark_scout_trap);
    RegisterCreatureAI(npc_gilneas_dark_scout);
    RegisterSpellScript(spell_gilneas_belysras_talisman);
    RegisterCreatureAI(npc_gilneas_tobias_doorstep);
    RegisterSpellScript(spell_gilneas_summon_tobias);
    RegisterCreatureAI(npc_gilneas_tobias_horn);
    RegisterCreatureAI(npc_gilneas_taldoren_tracker);
    RegisterSpellScript(spell_gilneas_horn_of_taldoren);
    RegisterSpellScript(spell_gilneas_summon_taldoren_tracker);
    RegisterGameObjectAI(go_gilneas_taldoren_well);
    RegisterCreatureAI(npc_gilneas_taldoren_lorna);
    RegisterCreatureAI(npc_gilneas_taldoren_godfrey);
    RegisterCreatureAI(npc_gilneas_taldoren_genn);
    RegisterSpellScript(spell_gilneas_learn_two_forms);
    RegisterCreatureAI(npc_gilneas_tempests_reach_watch);
    RegisterCreatureAI(npc_gilneas_tempests_reach_genn);
    RegisterCreatureAI(npc_gilneas_tempests_reach_godfrey);
    RegisterCreatureAI(npc_gilneas_enslaved_villager);
    RegisterGameObjectAI(go_gilneas_ball_and_chain);
    RegisterCreatureAI(npc_gilneas_forsaken_slavedriver);
}
