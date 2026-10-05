-- Gilneas chapter 3: Vilebrood Skitterer and Wary Mastiff abilities and scaling; Crash Survivor text.
-- @touched: smart_scripts 36813,41561; creature_template 41561; creature_template_scaling 36813,41561; creature_text 37067

-- Vilebrood Skitterer: Poison 13298 opens the fight
DELETE FROM `smart_scripts` WHERE `entryorguid`=36813 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36813,0,0,0,0,0,100,0,500,4000,15000,20000,0,'',11,13298,0,0,0,0,0,2,0,0,0,0,0,0,0,'Vilebrood Skitterer - In combat - Cast Poison on victim');

-- Wary Mastiff: Rend 13443
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=41561;
DELETE FROM `smart_scripts` WHERE `entryorguid`=41561 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(41561,0,0,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36813,41561);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36813,5,20,0,0,0),
(41561,5,20,0,0,0);

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=36910 WHERE `CreatureID`=37067 AND `GroupID`=0 AND `ID`=0;
