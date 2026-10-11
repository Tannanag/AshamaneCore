-- Gilneas, Knee-Deep 24678: Swing Torch 70631 scares the sewer rats, spiders and maggots
-- The template ScriptName needs the rebuilt worldserver and a restart.

DELETE FROM `spell_script_names` WHERE `spell_id` = 70631;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(70631, 'spell_gilneas_swing_torch');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 70631;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 70631, 0, 0, 31, 0, 3, 37889, 0, 0, 0, 0, '', 'Swing Torch - Graveyard Rat'),
(13, 1, 70631, 0, 1, 31, 0, 3, 37891, 0, 0, 0, 0, '', 'Swing Torch - Underground Spider'),
(13, 1, 70631, 0, 2, 31, 0, 3, 37892, 0, 0, 0, 0, '', 'Swing Torch - Putrescent Maggot');

UPDATE `creature_template` SET `ScriptName` = 'npc_gilneas_sewer_critter' WHERE `entry` IN (37889, 37891, 37892);

DELETE FROM `creature_template_scaling` WHERE `Entry` = 38144;
INSERT INTO `creature_template_scaling` (`Entry`, `LevelScalingMin`, `LevelScalingMax`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `VerifiedBuild`) VALUES
(38144, 5, 20, 0, 0, 0);
