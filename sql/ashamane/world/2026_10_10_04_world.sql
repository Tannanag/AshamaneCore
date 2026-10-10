-- Gilneas, The Battle for Gilneas City 24904: the soldiers fighting in the streets (phase 187).
-- AI and the NPC damage floor (151597) are in chapter4.cpp. Needs the rebuilt worldserver and a restart.

-- C++ AI replaces the SmartAI on the infantry and crossbowmen.
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (38192, 38210) AND `source_type` = 0;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_gilneas_battle_infantry' WHERE `entry` = 38192;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_gilneas_battle_crossbowman' WHERE `entry` = 38210;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_gilneas_battle_dark_ranger' WHERE `entry` = 38464;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_gilneas_battle_worgen' WHERE `entry` = 38348;

DELETE FROM `spell_script_names` WHERE `spell_id` = 151597;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(151597, 'spell_gilneas_no_npc_damage_below');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38192, 38210, 38221, 38348, 38464);
INSERT INTO `creature_template_scaling` (`Entry`, `LevelScalingMin`, `LevelScalingMax`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `VerifiedBuild`) VALUES
(38192, 5, 20, 0, 0, 0),
(38210, 5, 20, 0, 0, 0),
(38221, 5, 20, 0, 0, 0),
(38348, 5, 20, 0, 0, 0),
(38464, 5, 20, 0, 0, 0);
