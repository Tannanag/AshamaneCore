-- Gilneas, the mines (phase 186): Brothogg the Slavemaster 37802 casts Abomination Hook 59395 on his target when it is
-- 8-40 yd away, every 14-17 s, but not on a target still carrying Hooked 59832 (60 s). He is back about 31 s
-- after the kill instead of two hours. Scale 37802 to 5-20. Needs a restart.
-- @touched: creature 802549; smart_scripts 37802; conditions 22/1/37802; creature_template_scaling 37802

UPDATE `creature` SET `spawntimesecs`=1 WHERE `id`=37802 AND `guid`=802549;

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=37802;
DELETE FROM `smart_scripts` WHERE `entryorguid`=37802 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37802,0,0,0,9,0,100,0,8,40,14000,17000,0,'',11,59395,0,0,0,0,0,2,0,0,0,0,0,0,0,'Brothogg the Slavemaster - On Victim In Range - Cast Abomination Hook'),
(37802,0,1,0,25,0,100,0,0,0,0,0,0,'',116,30,0,0,0,0,0,1,0,0,0,0,0,0,0,'Brothogg the Slavemaster - On Reset - Set Corpse Delay 30 s');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=1 AND `SourceEntry`=37802 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,1,37802,0,0,1,0,59832,0,0,1,0,0,'','Brothogg the Slavemaster - Abomination Hook only on a target without Hooked');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37802;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37802,5,20,0,0,0);
