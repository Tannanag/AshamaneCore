-- Duskhaven and the shore, phase 181: the six rats 4075 roam round their spots (2-10 yd)
-- instead of standing, and the two Deer 883 on the west edge of the village are added.
-- Needs a restart.
-- @touched: creature 801278,801269,801272,801306,801317,801319,300000206,300000207

UPDATE `creature` SET `position_x`=-1943.58, `position_y`=2244.44, `position_z`=35.76, `wander_distance`=10, `MovementType`=1 WHERE `guid`=801278;
UPDATE `creature` SET `position_x`=-1907.83, `position_y`=2295.08, `position_z`=42.32, `wander_distance`=2, `MovementType`=1 WHERE `guid`=801269;
UPDATE `creature` SET `position_x`=-1828.1, `position_y`=2291.67, `position_z`=42.09, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801272;
UPDATE `creature` SET `position_x`=-1942.19, `position_y`=2401.97, `position_z`=30.03, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801306;
UPDATE `creature` SET `position_x`=-1987.83, `position_y`=2530.95, `position_z`=1.39, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801317;
UPDATE `creature` SET `position_x`=-1967.47, `position_y`=2567.7, `position_z`=1.39, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801319;

DELETE FROM `creature` WHERE `guid` IN (300000206,300000207);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000206,883,654,4714,4786,'0',0,181,0,-1,0,0,-2020.85,2213.62,32.86,4.942,7200,7,0,1,0,1,0,0,0,0,0,'',0),
(300000207,883,654,4714,4786,'0',0,181,0,-1,0,0,-2027.03,2315.44,24.58,5.554,7200,6,0,1,0,1,0,0,0,0,0,'',0);
