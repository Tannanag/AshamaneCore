-- Gilneas, Keel Harbor 24680: the camp's survivors and critters
-- The DELETEs let the updater re-run this file. creature_addon and AIName need a worldserver restart.

-- Two survivors on the hill above the harbor, with the camp (PhaseGroup 504), empty-handed
DELETE FROM `creature` WHERE `guid` BETWEEN 300000682 AND 300000684;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000682 AND 300000684;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000682,38781,654,4714,4726,'0',0,0,504,-1,0,0,-1511.6302,2148.2969,31.685562,1.378810,7200,0,0,0,0,0,0,0,0,0,0,'',0),
(300000683,38781,654,4714,4726,'0',0,0,504,-1,0,0,-1512.0521,2150.0574,31.685568,4.712389,7200,0,0,0,0,0,0,0,0,0,0,'',0),
-- the third Wary Mastiff of the Endgame phase, by the chicken pen
(300000684,41561,654,4714,4726,'0',0,191,0,-1,0,0,-1465.2709,2128.0557,26.91478,5.427974,7200,0,0,0,0,0,0,0,0,0,0,'',0);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000682,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000683,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000684,0,0,0,0,0,1,0,0,0,0,0,0,'');

-- The 27 camp survivors talk among themselves, each every 16-45 s.
-- Rows per guid: the graveyard walkers and the boarding survivors stay silent.
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=38781;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (-804156,-804158,-804159,-804160,-804168,-804173,-804177,-804179,-804182,-804185,-804187,-804188,-804190,-804191,-804194,-804195,-804196,-804198,-804199,-804200,-804212,-804213,-804214,-804215,-804216,-300000682,-300000683);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(-804156,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804158,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804159,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804160,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804168,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804173,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804177,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804179,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804182,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804185,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804187,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804188,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804190,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804191,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804194,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804195,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804196,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804198,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804199,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804200,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804212,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804213,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804214,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804215,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-804216,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-300000682,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk'),
(-300000683,0,0,0,1,0,100,0,5000,45000,16000,45000,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Gilnean Survivor - OOC - Play emote talk');

-- The six Keel Harbor mastiffs bark every 11-30 s. Guid rows replace the entry's,
-- so each carries the Rend row too; the mastiffs elsewhere in Gilneas keep the entry's.
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (-804152,-804161,-804180,-804753,-804850,-300000684);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(-804152,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-804152,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-804152,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim'),
(-804161,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-804161,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-804161,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim'),
(-804180,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-804180,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-804180,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim'),
(-804753,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-804753,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-804753,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim'),
(-804850,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-804850,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-804850,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim'),
(-300000684,0,0,1,1,0,100,0,3000,30000,11000,30000,0,'',5,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - OOC - Play emote attack unarmed'),
(-300000684,0,1,0,61,0,100,0,0,0,0,0,0,'',4,16419,0,2,0,0,0,1,0,0,0,0,0,0,0,'Wary Mastiff - Linked - Play bark sound'),
(-300000684,0,2,0,0,0,100,0,3000,6000,15000,20000,0,'',11,13443,0,0,0,0,0,2,0,0,0,0,0,0,0,'Wary Mastiff - In combat - Cast Rend on victim');

-- Critters roam round their spots (the horse and the mastiffs stand)
UPDATE `creature` SET `position_x`=-1491.9269,`position_y`=2098.9084,`position_z`=28.933407,`orientation`=4.596745 WHERE `guid`=804166 AND `id`=1933;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=8 WHERE `guid`=804153 AND `id`=1933;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=6 WHERE `guid`=804150 AND `id`=1933;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=10 WHERE `guid`=804154 AND `id`=1933;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=9 WHERE `guid` IN (804165,804166) AND `id`=1933;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=3 WHERE `guid`=804163 AND `id`=620;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=2 WHERE `guid` IN (804155,804162,804164) AND `id`=620;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=7 WHERE `guid`=804140 AND `id`=4075;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=11 WHERE `guid` IN (804149,804157) AND `id`=4075;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=12 WHERE `guid`=804205 AND `id`=4075;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=13 WHERE `guid`=804142 AND `id`=37786;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=8 WHERE `guid`=804144 AND `id`=37786;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=6 WHERE `guid`=804147 AND `id`=37786;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=11 WHERE `guid`=804148 AND `id`=37786;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=12 WHERE `guid`=804143 AND `id`=883;
UPDATE `creature` SET `MovementType`=1,`wander_distance`=15 WHERE `guid`=804151 AND `id`=883;
