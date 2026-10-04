-- Gilneas, chapter 3 critters (phase 186, crash site to Tal'doren): every one roams round its spot;
-- five Stormglen spiders scurry set routes at run speed instead. Swamp Crocolisk 802046 stays still.
-- Needs a restart.
-- @touched: creature 802034,802037,802039,802040,802041,802042,802043,802044,802045,802048,802049,802050,802054,802055,802056,802059,802060,802061,802062,802065,802066,802067,802079,802113,802114,802116,802118,802120,802124,802172,802176,802182,802184,802188,802198,802204,802209,802217,802219,802220,802222,802225,802278,802280,802283,802284,802285,802287,802290,802291,802304,802317,802319,802322,802329,802336,802345,300000225,300000226,300000227,300000228; creature_addon 802182,802184,802188,802198,802209,300000225,300000226,300000227,300000228; waypoint_data 8021820,8021840,8021880,8021980,8022090; creature_template_scaling 36882,37492

-- Squirrel 1412
UPDATE `creature` SET `MovementType`=1, `wander_distance`=11 WHERE `id`=1412 AND `guid` IN (802113,802118,802219,802284,802285,802291,802322);
-- Toad 1420
UPDATE `creature` SET `MovementType`=1, `wander_distance`=15 WHERE `id`=1420 AND `guid` IN (802037,802043,802044,802045,802055,802060);
-- Snake 2914
UPDATE `creature` SET `MovementType`=1, `wander_distance`=5 WHERE `id`=2914 AND `guid` IN (802039,802041,802042,802049,802050,802054,802056,802059,802061,802062,802065);
-- Rat 4075
UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=4075 AND `guid` IN (802034,802079);
-- Skunk 17467
UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=17467 AND `guid` IN (802116,802278,802287,802290,802304,802319);
-- Strand Crab 6827
UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=6827 AND `guid`=802120;
-- Blackwald Fox 37492
UPDATE `creature` SET `MovementType`=1, `wander_distance`=5 WHERE `id`=37492 AND `guid` IN (802114,802217,802220,802222,802225,802280,802283,802317,802329,802336,802345);
-- Swamp Crocolisk 36882
UPDATE `creature` SET `MovementType`=1, `wander_distance`=5 WHERE `id`=36882 AND `guid` IN (802040,802048,802066,802067);

-- Spider 14881: the three in the village street keep close; 802193 and 802202 keep their 10 yd
UPDATE `creature` SET `MovementType`=1, `wander_distance`=5 WHERE `id`=14881 AND `guid` IN (802124,802172,802176);
UPDATE `creature` SET `position_x`=-2345.25, `position_y`=1345.32, `position_z`=4.85, `orientation`=5.832 WHERE `id`=14881 AND `guid`=802204;

-- new spots
DELETE FROM `creature` WHERE `guid` BETWEEN 300000225 AND 300000228;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000225,1412,654,4714,4730,'0',0,186,0,-1,0,0,-2190.14,1558.61,-46.92,3.239,7200,11,0,0,0,1,0,0,0,0,0,'',0),
(300000226,1412,654,4714,4841,'0',0,186,0,-1,0,0,-2087.45,1418.50,-69.29,5.952,7200,11,0,0,0,1,0,0,0,0,0,'',0),
(300000227,6827,654,4714,4714,'0',0,186,0,-1,0,0,-2437.43,1833.74,-0.36,2.738,7200,10,0,0,0,1,0,0,0,0,0,'',0),
(300000228,36882,654,4714,4714,'0',0,186,0,-1,0,0,-2012.50,1780.21,3.96,5.882,7200,5,0,0,0,1,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000225 AND 300000228;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000225,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000226,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000227,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000228,0,0,0,0,0,1,0,0,0,0,0,0,'');

-- the spider routes (move_type 1: they run)
UPDATE `creature` SET `MovementType`=2, `wander_distance`=0 WHERE `id`=14881 AND `guid` IN (802182,802184,802188,802198,802209);
UPDATE `creature_addon` SET `path_id`=`guid`*10 WHERE `guid` IN (802182,802184,802188,802198,802209);

DELETE FROM `waypoint_data` WHERE `id` IN (8021820,8021840,8021880,8021980,8022090);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8021820,1,-2471.89,1469.68,16.38,0,0,1,0,100,0),
(8021820,2,-2469.92,1457.31,16.28,0,0,1,0,100,0),
(8021820,3,-2468.47,1443.30,16.32,0,0,1,0,100,0),
(8021820,4,-2468.84,1426.04,16.27,0,0,1,0,100,0),
(8021820,5,-2466.41,1409.46,16.57,0,0,1,0,100,0),
(8021820,6,-2468.84,1426.04,16.27,0,0,1,0,100,0),
(8021820,7,-2468.47,1443.30,16.32,0,0,1,0,100,0),
(8021820,8,-2469.92,1457.31,16.28,0,0,1,0,100,0),
(8021840,1,-2438.20,1432.53,16.79,0,0,1,0,100,0),
(8021840,2,-2425.52,1421.38,16.79,0,0,1,0,100,0),
(8021840,3,-2404.85,1422.14,16.80,0,0,1,0,100,0),
(8021840,4,-2417.76,1420.62,16.79,0,0,1,0,100,0),
(8021840,5,-2438.20,1432.53,16.79,0,0,1,0,100,0),
(8021840,6,-2449.37,1442.73,16.79,0,0,1,0,100,0),
(8021840,7,-2457.76,1443.82,16.79,0,0,1,0,100,0),
(8021880,1,-2447.36,1406.18,16.79,0,0,1,0,100,0),
(8021880,2,-2457.49,1393.11,16.79,0,0,1,0,100,0),
(8021880,3,-2460.35,1381.13,16.79,0,0,1,0,100,0),
(8021880,4,-2464.49,1350.54,16.64,0,0,1,0,100,0),
(8021880,5,-2462.14,1372.21,16.49,0,0,1,0,100,0),
(8021880,6,-2460.35,1381.13,16.79,0,0,1,0,100,0),
(8021880,7,-2457.49,1393.11,16.79,0,0,1,0,100,0),
(8021980,1,-2442.76,1357.08,16.79,0,0,1,0,100,0),
(8021980,2,-2451.49,1364.69,16.79,0,0,1,0,100,0),
(8021980,3,-2442.76,1357.08,16.79,0,0,1,0,100,0),
(8021980,4,-2442.99,1344.43,16.79,0,0,1,0,100,0),
(8021980,5,-2449.77,1328.67,16.79,0,0,1,0,100,0),
(8021980,6,-2463.15,1319.57,16.34,0,0,1,0,100,0),
(8021980,7,-2449.77,1328.67,16.79,0,0,1,0,100,0),
(8021980,8,-2442.99,1344.43,16.79,0,0,1,0,100,0),
(8021980,9,-2441.04,1350.17,16.79,0,0,1,0,100,0),
(8022090,1,-2293.89,1334.15,3.55,0,0,1,0,100,0),
(8022090,2,-2268.05,1314.02,3.51,0,0,1,0,100,0),
(8022090,3,-2250.46,1303.10,2.29,0,0,1,0,100,0),
(8022090,4,-2231.11,1305.04,-1.04,0,0,1,0,100,0),
(8022090,5,-2250.46,1303.10,2.29,0,0,1,0,100,0),
(8022090,6,-2268.05,1314.02,3.51,0,0,1,0,100,0);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36882,37492);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36882,5,20,0,0,0),
(37492,5,20,0,0,0);
