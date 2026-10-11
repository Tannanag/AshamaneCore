-- Gilneas: The Hunt For Sylvanas 24902 - the Forsaken by the canal (phase 190).
-- Every Forsaken Infantry roams 3-8 yd round its post; 802910 stands where nobody is and goes.
-- The Forsaken General yells when HFS General Dummy 72474 hits him (the player casts it when
-- Tobias Mistmantle forces 72475 on his summoner).
-- creature rows need a restart.

DELETE FROM `creature` WHERE `guid`=802910 AND `id`=38616;
DELETE FROM `creature_addon` WHERE `guid`=802910;

UPDATE `creature` SET `MovementType`=1,`wander_distance`=3,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802900);
UPDATE `creature` SET `MovementType`=1,`wander_distance`=4,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802882,802887,802896,802903,802907,802908,802909);
UPDATE `creature` SET `MovementType`=1,`wander_distance`=5,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802884,802885,802888,802895,802902);
UPDATE `creature` SET `MovementType`=1,`wander_distance`=6,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802891,802894,802897,802901,802904,802906);
UPDATE `creature` SET `MovementType`=1,`wander_distance`=7,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802889,802899);
UPDATE `creature` SET `MovementType`=1,`wander_distance`=8,`spawntimesecs`=340 WHERE `id`=38616 AND `guid` IN (802886,802893,802905);
UPDATE `creature` SET `spawntimesecs`=340 WHERE `id`=38618 AND `guid`=802890;

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=38617;
DELETE FROM `smart_scripts` WHERE `entryorguid`=38617 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(38617,0,0,0,8,0,100,0,72474,0,0,0,0,'',1,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Forsaken General - On HFS General Dummy hit - Say 0');

UPDATE `creature_text` SET `Sound`=0,`BroadcastTextId`=38514 WHERE `CreatureID`=38617 AND `GroupID`=0 AND `ID`=0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=72474;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,72474,0,0,31,0,3,38617,0,0,0,0,'','HFS General Dummy - Forsaken General');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38616,38617,38618);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38616,5,20,0,0,0),
(38617,5,20,0,0,0),
(38618,5,20,0,0,0);
