-- Gilneas, the Livery Outpost (phase 186): six Gilnean Militia stand with their rifles ready and two more sit; Marcus
-- 37803 walks up and down the outpost from (-1368, 1198) to (-1374, 1228) and back, and every 130 s says one of his
-- two lines. Lord Hewell's "I need a horse." shows only while Flank the Forsaken 24677 is in the log, Krennan
-- Aranas's two battle options only while The Battle for Gilneas City 24904 is. Scale Lorna Crowley, the militia,
-- Marcus, Magda Whitewall, Krennan Aranas and Karen Murray to 5-20. Needs a restart.
-- @touched: creature 802503; creature_addon 802498,802503,802504,802509,802511,802518,802519,802521,802522; waypoint_data 8025030; creature_template 37803; creature_text 37803; smart_scripts 37803; conditions 15/11061,15/11079; creature_template_scaling 37783,37784,37803,38143,38553,42853

-- Gilnean Militia 37784
UPDATE `creature_addon` SET `emote`=214 WHERE `guid` IN (802498,802509,802518,802519,802521,802522);
UPDATE `creature_addon` SET `StandState`=1 WHERE `guid` IN (802504,802511);

-- Marcus 37803
UPDATE `creature` SET `position_x`=-1367.9045, `position_y`=1198.3108, `position_z`=35.541878, `orientation`=1.951, `wander_distance`=0, `MovementType`=2 WHERE `id`=37803 AND `guid`=802503;
UPDATE `creature_addon` SET `path_id`=8025030 WHERE `guid`=802503;

DELETE FROM `waypoint_data` WHERE `id`=8025030;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8025030,1,-1367.9045,1198.3108,35.541878,0,0,0,0,100,0),
(8025030,2,-1371.5851,1207.5052,35.55965,0,0,0,0,100,0),
(8025030,3,-1375.6111,1217.5695,35.55962,0,0,0,0,100,0),
(8025030,4,-1373.533,1228.2188,35.544743,0,0,0,0,100,0),
(8025030,5,-1375.6111,1217.5695,35.55962,0,0,0,0,100,0),
(8025030,6,-1371.5851,1207.5052,35.55965,0,0,0,0,100,0);

DELETE FROM `creature_text` WHERE `CreatureID`=37803;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(37803,0,0,'Bloody Forsaken!  They''ll pay for what they''ve done!',12,0,100,1,0,0,37398,0,'Marcus'),
(37803,0,1,'This is our land -- they''re not going to take it away without a fight!',12,0,100,1,0,0,37399,0,'Marcus');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=37803;
DELETE FROM `smart_scripts` WHERE `entryorguid`=37803 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37803,0,0,0,1,0,100,0,30000,130000,130000,130000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Marcus - OOC every 130 s - say a line');

-- Lord Hewell 38764, Krennan Aranas 38553
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (11061,11079);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,11079,0,0,0,47,0,24677,10,0,0,0,0,'','Lord Hewell - I need a horse. - Flank the Forsaken in the log'),
(15,11061,0,0,0,9,0,24904,0,0,0,0,0,'','Krennan Aranas - Let us take back our city! - The Battle for Gilneas City taken'),
(15,11061,1,0,0,9,0,24904,0,0,0,0,0,'','Krennan Aranas - I wish to join the battle underway. - The Battle for Gilneas City taken');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37783,37784,37803,38143,38553,42853);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37783,5,20,0,0,0),
(37784,5,20,0,0,0),
(37803,5,20,0,0,0),
(38143,5,20,0,0,0),
(38553,5,20,0,0,0),
(42853,5,20,0,0,0);
