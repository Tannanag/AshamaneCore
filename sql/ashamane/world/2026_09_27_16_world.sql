-- Duskhaven, phase 182: one Prince Liam Greymane 36140, at his post above the square where Kill or
-- Be Killed is handed in; the second Lord Godfrey 36290 and Melinda Hammond 36291 stand at the
-- farmstead in 183; one Rat 4075 and one Roach 4076 per spot, roaming.
-- Needs a restart.
-- @touched: creature,creature_addon 801338,801588,801664,801668,804865,804864,804863,804866,801643,801645,801648,801626,801636,801611,801600,801652,801613,801644,801633,801334,801336,801339,801381,801476,801465,801473,801531,801549,801556,801366,801379,801382,801388,801390,801554,801484,801458,801526,801503,801551,300000208

-- Liam
DELETE FROM `creature` WHERE `guid`=801588 AND `id`=36140;
DELETE FROM `creature_addon` WHERE `guid`=801588;
UPDATE `creature` SET `position_x`=-1921.357, `position_y`=2308.946, `position_z`=40.137, `orientation`=2.1293 WHERE `guid`=801338 AND `id`=36140;

-- Godfrey and Melinda
UPDATE `creature` SET `PhaseId`=183, `PhaseGroup`=0 WHERE `guid`=801668 AND `id`=36290;
UPDATE `creature` SET `PhaseId`=183, `PhaseGroup`=0 WHERE `guid`=801664 AND `id`=36291;

-- rats and roaches: the second copy on each spot
SET @gone := '804865,804864,804863,804866,801643,801645,801648,801626,801636,801611,801600,801652,801613,801644,801633';
DELETE FROM `creature` WHERE `id` IN (4075,4076) AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

DELETE FROM `creature` WHERE `guid`=300000208;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000208,4075,654,4714,4806,'0',0,182,0,-1,0,0,-2146.29,2387.05,11.19,0.611,7200,8,0,0,0,1,0,0,0,0,0,'',0);

UPDATE `creature` SET `position_x`=-1944.43, `position_y`=2245.98, `position_z`=35.74, `wander_distance`=8, `MovementType`=1 WHERE `guid`=801334 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1829.81, `position_y`=2291.46, `position_z`=42.03, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801336 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1907.34, `position_y`=2294.35, `position_z`=42.32, `wander_distance`=2, `MovementType`=1 WHERE `guid`=801339 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1936.16, `position_y`=2400.64, `position_z`=29.85, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801381 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1986.87, `position_y`=2527.97, `position_z`=1.39, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801476 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1966.98, `position_y`=2565.94, `position_z`=1.39, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801465 AND `id`=4075;
UPDATE `creature` SET `position_x`=-1949.00, `position_y`=2596.94, `position_z`=1.39, `wander_distance`=7, `MovementType`=1 WHERE `guid`=801473 AND `id`=4075;
UPDATE `creature` SET `position_x`=-2113.31, `position_y`=2676.55, `position_z`=0.92, `wander_distance`=7, `MovementType`=1 WHERE `guid`=801531 AND `id`=4075;
UPDATE `creature` SET `position_x`=-2214.14, `position_y`=2583.36, `position_z`=1.33, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801549 AND `id`=4075;
UPDATE `creature` SET `position_x`=-2217.63, `position_y`=2518.54, `position_z`=0.60, `wander_distance`=2, `MovementType`=1 WHERE `guid`=801556 AND `id`=4075;

UPDATE `creature` SET `position_x`=-1934.47, `position_y`=2315.62, `position_z`=37.00, `wander_distance`=2, `MovementType`=1 WHERE `guid`=801366 AND `id`=4076;
UPDATE `creature` SET `position_x`=-1974.33, `position_y`=2342.16, `position_z`=30.07, `wander_distance`=9, `MovementType`=1 WHERE `guid`=801379 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2011.96, `position_y`=2252.56, `position_z`=29.27, `wander_distance`=7, `MovementType`=1 WHERE `guid`=801382 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2046.18, `position_y`=2370.25, `position_z`=14.83, `wander_distance`=7, `MovementType`=1 WHERE `guid`=801388 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2060.78, `position_y`=2331.21, `position_z`=15.05, `wander_distance`=9, `MovementType`=1 WHERE `guid`=801390 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2139.58, `position_y`=2518.21, `position_z`=4.95, `wander_distance`=11, `MovementType`=1 WHERE `guid`=801554 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2030.04, `position_y`=2523.35, `position_z`=0.87, `wander_distance`=12, `MovementType`=1 WHERE `guid`=801484 AND `id`=4076;
UPDATE `creature` SET `position_x`=-1924.47, `position_y`=2540.86, `position_z`=1.39, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801458 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2089.57, `position_y`=2582.04, `position_z`=4.55, `wander_distance`=11, `MovementType`=1 WHERE `guid`=801526 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2016.24, `position_y`=2646.95, `position_z`=-1.33, `wander_distance`=14, `MovementType`=1 WHERE `guid`=801503 AND `id`=4076;
UPDATE `creature` SET `position_x`=-2193.00, `position_y`=2557.86, `position_z`=0.60, `wander_distance`=9, `MovementType`=1 WHERE `guid`=801551 AND `id`=4076;
