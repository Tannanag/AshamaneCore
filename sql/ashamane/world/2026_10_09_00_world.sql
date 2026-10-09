-- Gilneas City after the battle (phases 187, 190, 188): the rats roam 5-10 yd round their spots instead of
-- standing still, and four rats run the streets in 187 on the same routes as the phase 169 rats
-- 20556322, 20556283, 20556304 and 20556212 (their paths are shared, not copied). The spider in the Military
-- District is gone. Needs a restart.
-- @touched: creature 802853,802860,802868,802874,802879,802892,802898,802933,802983,803971,802724,300000235,300000236,300000237,300000238; creature_addon 802724,300000235,300000236,300000237,300000238

UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=4075 AND `guid` IN (802853,802868,802879);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=9 WHERE `id`=4075 AND `guid` IN (802874,802898);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=8 WHERE `id`=4075 AND `guid`=802933;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=7 WHERE `id`=4075 AND `guid` IN (802860,802983);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=5 WHERE `id`=4075 AND `guid` IN (802892,803971);

DELETE FROM `creature` WHERE `guid` BETWEEN 300000235 AND 300000238;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000235,4075,654,4755,4756,'0',0,187,0,-1,0,0,-1563.41,1319.13,35.6196,0.353289,120,0,0,0,0,2,0,0,0,0,0,'',0),
(300000236,4075,654,4755,4756,'0',0,187,0,-1,0,0,-1541.41,1411.17,35.6711,1.28582,120,0,0,0,0,2,0,0,0,0,0,'',0),
(300000237,4075,654,4755,4756,'0',0,187,0,-1,0,0,-1527.6,1439.42,35.952,5.4455,120,0,0,0,0,2,0,0,0,0,0,'',0),
(300000238,4075,654,4755,4756,'0',0,187,0,-1,0,0,-1490.3,1424.21,35.6809,4.24701,120,0,0,0,0,2,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000235 AND 300000238;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000235,205563220,0,0,0,0,1,0,0,0,0,0,0,NULL),
(300000236,205562830,0,0,0,0,1,0,0,0,0,0,0,NULL),
(300000237,205563040,0,0,0,0,1,0,0,0,0,0,0,NULL),
(300000238,205562120,0,0,0,0,1,0,0,0,0,0,0,NULL);

DELETE FROM `creature` WHERE `guid`=802724 AND `id`=14881;
DELETE FROM `creature_addon` WHERE `guid`=802724;
