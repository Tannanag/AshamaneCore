-- Gilneas, foxes: one Fox 36512 per spot on the orchard road in phase 183, each roaming on its
-- centre; Fox 38881 in phase 181 on the two spots it is seen, roaming; back 5 min after a kill.
-- Three grey drops of 36512 at their Wowhead rates. Needs a restart.
-- @touched: creature,creature_addon 801829,801830,801831,801833,801835,801839,801851,801879,801908,801955,801957,801320,300000212; creature_loot_template 36512

-- second copies on a spot, and a fox where none stands
DELETE FROM `creature` WHERE `id`=36512 AND `guid` IN (801879,801955,801957);
DELETE FROM `creature_addon` WHERE `guid` IN (801879,801955,801957);

UPDATE `creature` SET `position_x`=-2226.44, `position_y`=2248.58, `position_z`=5.80, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801908 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2168.95, `position_y`=2244.85, `position_z`=9.49, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801851 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2147.53, `position_y`=2266.94, `position_z`=16.02, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801839 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2130.60, `position_y`=2291.67, `position_z`=15.96, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801835 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2122.86, `position_y`=2246.88, `position_z`=18.71, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801833 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2095.03, `position_y`=2273.11, `position_z`=20.53, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801829 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2094.07, `position_y`=2197.34, `position_z`=22.32, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801831 AND `id`=36512;
UPDATE `creature` SET `position_x`=-2090.13, `position_y`=2229.17, `position_z`=20.44, `wander_distance`=3, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801830 AND `id`=36512;

-- 38881, phase 181
UPDATE `creature` SET `position_x`=-2036.82, `position_y`=2534.91, `position_z`=-0.53, `orientation`=5.887, `wander_distance`=8, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801320 AND `id`=38881;

DELETE FROM `creature` WHERE `guid`=300000212;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000212,38881,654,4714,4786,'0',0,181,0,-1,0,0,-2028.00,2335.50,23.83,3.924,300,8,0,0,0,1,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid`=300000212;

-- loot
UPDATE `creature_loot_template` SET `Chance`=0.28 WHERE `Entry`=36512 AND `Item`=1415;
UPDATE `creature_loot_template` SET `Chance`=0.19 WHERE `Entry`=36512 AND `Item`=1433;
UPDATE `creature_loot_template` SET `Chance`=0.23 WHERE `Entry`=36512 AND `Item`=1425;
