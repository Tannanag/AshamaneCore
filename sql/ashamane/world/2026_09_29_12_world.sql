-- Gilneas, Exodus 24438. Clicking the parked stagecoach puts out the player's own coach
-- (spell_gilneas_exodus_summon_carriage, npc_gilneas_exodus_stagecoach_harness/_carriage), which
-- seats its horses and riders itself, so the accessory rows go. While the player rides (72764)
-- they have phase 194 (74096) and not 186 (69484). The Ogre Ambushers are passive and immune to
-- NPCs so they and the coach's riders leave each other alone.
-- Needs the rebuilt worldserver and a restart.
-- @touched: npc_spellclick_spells 38755,44928,43336,43337; vehicle_template_accessory 43336,43337; creature_template 43336,43337,38762; spell_script_names 72767; spell_area 69484,74096; quest_objectives 389199; creature_text 51409

UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry` IN (38755,44928) AND `spell_id`=72767;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (43336,43337);
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (43336,43337);

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_exodus_stagecoach_harness' WHERE `entry`=43336;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_exodus_stagecoach_carriage' WHERE `entry`=43337;
UPDATE `creature_template` SET `AIName`='NullCreatureAI', `unit_flags`=768 WHERE `entry`=38762;

DELETE FROM `spell_script_names` WHERE `spell_id`=72767 AND `ScriptName`='spell_gilneas_exodus_summon_carriage';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72767,'spell_gilneas_exodus_summon_carriage');

-- One row on the zone only: every spell_area row keyed on 72764 is re-checked when the ride aura
-- comes or goes, and a row for an area the player is not in would take 74096 off again.
UPDATE `spell_area` SET `aura_spell`=-72764 WHERE `spell`=69484 AND `quest_start`=14466;
DELETE FROM `spell_area` WHERE `spell`=74096;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`teamId`,`racemask`,`gender`,`flags`,`quest_start_status`,`quest_end_status`) VALUES
(74096,4714,24438,0,72764,-1,0,2,7,10,0);

DELETE FROM `quest_objectives` WHERE `ID`=389199;
INSERT INTO `quest_objectives` (`ID`,`QuestID`,`Type`,`Order`,`StorageIndex`,`ObjectID`,`Amount`,`Flags`,`Flags2`,`ProgressBarWeight`,`Description`,`VerifiedBuild`) VALUES
(389199,24438,0,0,0,44928,1,0,0,0,'Carriage boarded',0);

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=8328 WHERE `CreatureID`=51409 AND `GroupID`=0;
