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
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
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

void AddSC_gilneas_c3()
{
    RegisterCreatureAI(npc_gilneas_crash_survivor);
    RegisterCreatureAI(npc_gilneas_marsh_crocolisk);
    RegisterCreatureAI(npc_gilneas_koroth_the_hillbreaker);
    RegisterSpellScript(spell_gilneas_koroths_banner_swiped);
}
