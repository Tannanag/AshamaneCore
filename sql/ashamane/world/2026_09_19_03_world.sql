-- Gilneas City: the 22 Rats 4075 that run fixed routes through Merchant Square,
-- the Military District and Greymane Court do so, one path per spawn, in the
-- phase each spawn belongs to (169-172). They run (move_type 1; the template's
-- speed_run 0.857 is 6 yd/s) and never stop at a point. Each path starts at the
-- stop nearest its spawn point; spawn positions are unchanged, 0.3-9.7 yd off
-- the route. Rats in phases 181-190 are untouched. Needs a worldserver restart
-- (creature_addon path_id and MovementType are only read at startup).
-- @touched: creature,creature_addon,waypoint_data 20556212,20556283,20556304,20556322,20556363,20556386,20556378,20556437,20556443,20556514,20556548,20556552,20556749,20556719,20556751,20556728,20556876,20556828,20556826,20556930,20556929,20557051

-- guid 20556212, phase 169: closed loop of 13 stops, 312 yd a lap, spawn 2.4 yd off stop 1
SET @NPC := 20556212;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1489.217,1426.361,35.556,0,0,1,0,100,0),
(@PATH,2,-1495.269,1408.132,35.556,0,0,1,0,100,0),
(@PATH,3,-1502.300,1380.554,35.556,0,0,1,0,100,0),
(@PATH,4,-1500.208,1350.625,35.556,0,0,1,0,100,0),
(@PATH,5,-1461.733,1354.517,35.556,0,0,1,0,100,0),
(@PATH,6,-1433.222,1362.076,35.556,0,0,1,0,100,0),
(@PATH,7,-1401.542,1368.288,35.556,0,0,1,0,100,0),
(@PATH,8,-1402.983,1385.648,35.556,0,0,1,0,100,0),
(@PATH,9,-1402.665,1413.415,35.556,0,0,1,0,100,0),
(@PATH,10,-1416.502,1420.439,35.556,0,0,1,0,100,0),
(@PATH,11,-1435.352,1423.688,35.556,0,0,1,0,100,0),
(@PATH,12,-1448.543,1425.035,35.556,0,0,1,0,100,0),
(@PATH,13,-1465.648,1425.059,35.556,0,0,1,0,100,0);

-- guid 20556283, phase 169: 11 points over 8 stops, part of it retraced, 190 yd a lap, spawn 2.4 yd off stop 1
SET @NPC := 20556283;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1542.089,1408.861,35.556,0,0,1,0,100,0),
(@PATH,2,-1533.207,1420.983,35.556,0,0,1,0,100,0),
(@PATH,3,-1528.009,1414.783,35.553,0,0,1,0,100,0),
(@PATH,4,-1539.750,1416.844,35.556,0,0,1,0,100,0),
(@PATH,5,-1542.465,1384.807,35.995,0,0,1,0,100,0),
(@PATH,6,-1555.754,1370.865,35.770,0,0,1,0,100,0),
(@PATH,7,-1566.352,1366.950,35.890,0,0,1,0,100,0),
(@PATH,8,-1585.214,1365.340,35.710,0,0,1,0,100,0),
(@PATH,9,-1566.352,1366.950,35.890,0,0,1,0,100,0),
(@PATH,10,-1555.754,1370.865,35.770,0,0,1,0,100,0),
(@PATH,11,-1542.465,1384.807,35.995,0,0,1,0,100,0);

-- guid 20556304, phase 169: 24 points over 15 stops, part of it retraced, 343 yd a lap, spawn 2.8 yd off stop 1
SET @NPC := 20556304;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1529.497,1441.524,35.980,0,0,1,0,100,0),
(@PATH,2,-1547.986,1438.767,35.902,0,0,1,0,100,0),
(@PATH,3,-1555.533,1433.922,35.810,0,0,1,0,100,0),
(@PATH,4,-1559.858,1411.417,35.922,0,0,1,0,100,0),
(@PATH,5,-1565.655,1400.969,36.158,0,0,1,0,100,0),
(@PATH,6,-1573.142,1401.139,36.619,0,0,1,0,100,0),
(@PATH,7,-1565.655,1400.969,36.158,0,0,1,0,100,0),
(@PATH,8,-1559.969,1422.285,35.719,0,0,1,0,100,0),
(@PATH,9,-1555.533,1433.922,35.810,0,0,1,0,100,0),
(@PATH,10,-1547.986,1438.767,35.902,0,0,1,0,100,0),
(@PATH,11,-1529.497,1441.524,35.980,0,0,1,0,100,0),
(@PATH,12,-1524.859,1436.375,35.767,0,0,1,0,100,0),
(@PATH,13,-1507.276,1435.762,35.749,0,0,1,0,100,0),
(@PATH,14,-1492.830,1437.661,35.844,0,0,1,0,100,0),
(@PATH,15,-1480.974,1437.476,35.852,0,0,1,0,100,0),
(@PATH,16,-1468.632,1440.254,35.968,0,0,1,0,100,0),
(@PATH,17,-1454.483,1437.776,35.877,0,0,1,0,100,0),
(@PATH,18,-1430.311,1439.118,35.935,0,0,1,0,100,0),
(@PATH,19,-1454.483,1437.776,35.877,0,0,1,0,100,0),
(@PATH,20,-1468.632,1440.254,35.968,0,0,1,0,100,0),
(@PATH,21,-1480.974,1437.476,35.852,0,0,1,0,100,0),
(@PATH,22,-1492.830,1437.661,35.844,0,0,1,0,100,0),
(@PATH,23,-1507.276,1435.762,35.749,0,0,1,0,100,0),
(@PATH,24,-1518.118,1436.016,35.748,0,0,1,0,100,0);

-- guid 20556322, phase 169: 13 points over 8 stops, part of it retraced, 370 yd a lap, spawn 2.1 yd off stop 1
--   the west end is a turnaround at stop 7; the route actually goes ~25 yd further west
SET @NPC := 20556322;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1561.410,1319.868,35.556,0,0,1,0,100,0),
(@PATH,2,-1598.561,1310.097,20.930,0,0,1,0,100,0),
(@PATH,3,-1633.078,1304.030,19.663,0,0,1,0,100,0),
(@PATH,4,-1666.255,1304.873,19.782,0,0,1,0,100,0),
(@PATH,5,-1686.536,1307.882,19.782,0,0,1,0,100,0),
(@PATH,6,-1666.255,1304.873,19.782,0,0,1,0,100,0),
(@PATH,7,-1633.078,1304.030,19.663,0,0,1,0,100,0),
(@PATH,8,-1598.561,1310.097,20.930,0,0,1,0,100,0),
(@PATH,9,-1561.410,1319.868,35.556,0,0,1,0,100,0),
(@PATH,10,-1544.602,1334.227,35.556,0,0,1,0,100,0),
(@PATH,11,-1534.335,1354.188,35.992,0,0,1,0,100,0),
(@PATH,12,-1527.672,1362.661,35.995,0,0,1,0,100,0),
(@PATH,13,-1544.602,1334.227,35.556,0,0,1,0,100,0);

-- guid 20556363, phase 170: 6 stops out and back, 236 yd a lap, spawn 0.9 yd off stop 1
SET @NPC := 20556363;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1488.264,1435.082,35.736,0,0,1,0,100,0),
(@PATH,2,-1516.375,1435.576,35.732,0,0,1,0,100,0),
(@PATH,3,-1535.196,1434.976,35.675,0,0,1,0,100,0),
(@PATH,4,-1553.007,1435.773,35.804,0,0,1,0,100,0),
(@PATH,5,-1535.196,1434.976,35.675,0,0,1,0,100,0),
(@PATH,6,-1516.375,1435.576,35.732,0,0,1,0,100,0),
(@PATH,7,-1488.264,1435.082,35.736,0,0,1,0,100,0),
(@PATH,8,-1460.547,1434.627,35.747,0,0,1,0,100,0),
(@PATH,9,-1434.856,1435.609,35.769,0,0,1,0,100,0),
(@PATH,10,-1460.547,1434.627,35.747,0,0,1,0,100,0);

-- guid 20556386, phase 170: 12 points over 8 stops, part of it retraced, 306 yd a lap, spawn 8.4 yd off stop 1
SET @NPC := 20556386;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1473.830,1350.245,35.556,0,0,1,0,100,0),
(@PATH,2,-1510.802,1340.266,35.556,0,0,1,0,100,0),
(@PATH,3,-1545.175,1330.688,35.556,0,0,1,0,100,0),
(@PATH,4,-1567.934,1318.167,35.556,0,0,1,0,100,0),
(@PATH,5,-1568.061,1311.120,35.870,0,0,1,0,100,0),
(@PATH,6,-1545.175,1330.688,35.556,0,0,1,0,100,0),
(@PATH,7,-1510.802,1340.266,35.556,0,0,1,0,100,0),
(@PATH,8,-1473.830,1350.245,35.556,0,0,1,0,100,0),
(@PATH,9,-1452.729,1357.248,35.556,0,0,1,0,100,0),
(@PATH,10,-1435.458,1357.172,35.556,0,0,1,0,100,0),
(@PATH,11,-1431.604,1348.097,35.555,0,0,1,0,100,0),
(@PATH,12,-1452.729,1357.248,35.556,0,0,1,0,100,0);

-- guid 20556378, phase 170: 11 stops out and back, 379 yd a lap, spawn 0.4 yd off stop 1
--   this one also makes short random hops around each stop; those are not reproducible here
SET @NPC := 20556378;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1409.696,1431.698,35.810,0,0,1,0,100,0),
(@PATH,2,-1418.102,1419.955,35.556,0,0,1,0,100,0),
(@PATH,3,-1427.995,1419.793,35.556,0,0,1,0,100,0),
(@PATH,4,-1438.812,1420.682,35.556,0,0,1,0,100,0),
(@PATH,5,-1444.450,1404.156,35.556,0,0,1,0,100,0),
(@PATH,6,-1451.701,1393.826,35.556,0,0,1,0,100,0),
(@PATH,7,-1466.627,1393.286,35.556,0,0,1,0,100,0),
(@PATH,8,-1494.000,1393.293,35.556,0,0,1,0,100,0),
(@PATH,9,-1525.590,1391.945,35.556,0,0,1,0,100,0),
(@PATH,10,-1563.576,1394.635,35.903,0,0,1,0,100,0),
(@PATH,11,-1575.601,1393.668,36.634,0,0,1,0,100,0),
(@PATH,12,-1563.576,1394.635,35.903,0,0,1,0,100,0),
(@PATH,13,-1525.590,1391.945,35.556,0,0,1,0,100,0),
(@PATH,14,-1494.000,1393.293,35.556,0,0,1,0,100,0),
(@PATH,15,-1466.627,1393.286,35.556,0,0,1,0,100,0),
(@PATH,16,-1451.701,1393.826,35.556,0,0,1,0,100,0),
(@PATH,17,-1444.450,1404.156,35.556,0,0,1,0,100,0),
(@PATH,18,-1438.812,1420.682,35.556,0,0,1,0,100,0),
(@PATH,19,-1427.995,1419.793,35.556,0,0,1,0,100,0),
(@PATH,20,-1418.102,1419.955,35.556,0,0,1,0,100,0);

-- guid 20556437, phase 170: 19 points over 11 stops, part of it retraced, 327 yd a lap, spawn 8.9 yd off stop 1
SET @NPC := 20556437;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1636.866,1337.771,19.738,0,0,1,0,100,0),
(@PATH,2,-1635.017,1317.004,19.728,0,0,1,0,100,0),
(@PATH,3,-1636.866,1337.771,19.738,0,0,1,0,100,0),
(@PATH,4,-1653.339,1337.465,15.135,0,0,1,0,100,0),
(@PATH,5,-1660.661,1347.505,15.135,0,0,1,0,100,0),
(@PATH,6,-1664.068,1363.939,15.135,0,0,1,0,100,0),
(@PATH,7,-1662.373,1381.920,15.135,0,0,1,0,100,0),
(@PATH,8,-1647.858,1395.302,19.663,0,0,1,0,100,0),
(@PATH,9,-1636.162,1398.009,20.211,0,0,1,0,100,0),
(@PATH,10,-1632.951,1370.448,20.068,0,0,1,0,100,0),
(@PATH,11,-1633.122,1352.337,20.124,0,0,1,0,100,0),
(@PATH,12,-1632.951,1370.448,20.068,0,0,1,0,100,0),
(@PATH,13,-1633.247,1389.969,20.197,0,0,1,0,100,0),
(@PATH,14,-1636.162,1398.009,20.211,0,0,1,0,100,0),
(@PATH,15,-1647.858,1395.302,19.663,0,0,1,0,100,0),
(@PATH,16,-1662.373,1381.920,15.135,0,0,1,0,100,0),
(@PATH,17,-1664.068,1363.939,15.135,0,0,1,0,100,0),
(@PATH,18,-1660.661,1347.505,15.135,0,0,1,0,100,0),
(@PATH,19,-1653.339,1337.465,15.135,0,0,1,0,100,0);

-- guid 20556443, phase 170: 8 stops out and back, 214 yd a lap, spawn 2.0 yd off stop 1
SET @NPC := 20556443;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1652.670,1305.075,19.782,0,0,1,0,100,0),
(@PATH,2,-1641.677,1305.004,19.663,0,0,1,0,100,0),
(@PATH,3,-1652.670,1305.075,19.782,0,0,1,0,100,0),
(@PATH,4,-1666.644,1304.929,19.782,0,0,1,0,100,0),
(@PATH,5,-1680.301,1301.131,20.282,0,0,1,0,100,0),
(@PATH,6,-1697.541,1303.274,20.282,0,0,1,0,100,0),
(@PATH,7,-1715.347,1310.007,19.782,0,0,1,0,100,0),
(@PATH,8,-1730.007,1319.620,19.782,0,0,1,0,100,0),
(@PATH,9,-1728.979,1333.680,20.282,0,0,1,0,100,0),
(@PATH,10,-1730.007,1319.620,19.782,0,0,1,0,100,0),
(@PATH,11,-1715.347,1310.007,19.782,0,0,1,0,100,0),
(@PATH,12,-1697.541,1303.274,20.282,0,0,1,0,100,0),
(@PATH,13,-1680.301,1301.131,20.282,0,0,1,0,100,0),
(@PATH,14,-1666.644,1304.929,19.782,0,0,1,0,100,0);

-- guid 20556514, phase 170: 13 points over 8 stops, part of it retraced, 240 yd a lap, spawn 2.5 yd off stop 1
SET @NPC := 20556514;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1774.872,1358.248,19.747,0,0,1,0,100,0),
(@PATH,2,-1785.672,1372.094,19.826,0,0,1,0,100,0),
(@PATH,3,-1796.901,1389.932,19.896,0,0,1,0,100,0),
(@PATH,4,-1802.403,1406.177,19.836,0,0,1,0,100,0),
(@PATH,5,-1805.760,1429.405,19.667,0,0,1,0,100,0),
(@PATH,6,-1806.345,1446.811,19.048,0,0,1,0,100,0),
(@PATH,7,-1805.760,1429.405,19.667,0,0,1,0,100,0),
(@PATH,8,-1802.403,1406.177,19.836,0,0,1,0,100,0),
(@PATH,9,-1796.901,1389.932,19.896,0,0,1,0,100,0),
(@PATH,10,-1785.672,1372.094,19.826,0,0,1,0,100,0),
(@PATH,11,-1774.872,1358.248,19.747,0,0,1,0,100,0),
(@PATH,12,-1770.021,1344.467,19.853,0,0,1,0,100,0),
(@PATH,13,-1776.594,1336.359,19.932,0,0,1,0,100,0);

-- guid 20556548, phase 170: 14 points over 9 stops, part of it retraced, 239 yd a lap, spawn 3.6 yd off stop 1
SET @NPC := 20556548;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1804.613,1453.677,18.921,0,0,1,0,100,0),
(@PATH,2,-1807.333,1480.750,19.374,0,0,1,0,100,0),
(@PATH,3,-1796.927,1485.245,19.852,0,0,1,0,100,0),
(@PATH,4,-1782.120,1482.160,20.761,0,0,1,0,100,0),
(@PATH,5,-1796.927,1485.245,19.852,0,0,1,0,100,0),
(@PATH,6,-1807.333,1480.750,19.374,0,0,1,0,100,0),
(@PATH,7,-1806.361,1464.285,18.921,0,0,1,0,100,0),
(@PATH,8,-1780.550,1453.432,19.359,0,0,1,0,100,0),
(@PATH,9,-1770.599,1443.021,19.809,0,0,1,0,100,0),
(@PATH,10,-1771.082,1427.149,19.805,0,0,1,0,100,0),
(@PATH,11,-1769.361,1412.649,19.782,0,0,1,0,100,0),
(@PATH,12,-1771.082,1427.149,19.805,0,0,1,0,100,0),
(@PATH,13,-1770.599,1443.021,19.809,0,0,1,0,100,0),
(@PATH,14,-1780.550,1453.432,19.359,0,0,1,0,100,0);

-- guid 20556552, phase 170: 7 stops out and back, 268 yd a lap, spawn 2.9 yd off stop 1
SET @NPC := 20556552;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1731.075,1477.163,24.336,0,0,1,0,100,0),
(@PATH,2,-1731.474,1501.769,26.049,0,0,1,0,100,0),
(@PATH,3,-1739.180,1511.401,26.223,0,0,1,0,100,0),
(@PATH,4,-1768.821,1509.899,26.253,0,0,1,0,100,0),
(@PATH,5,-1800.835,1513.023,19.782,0,0,1,0,100,0),
(@PATH,6,-1791.670,1534.012,21.064,0,0,1,0,100,0),
(@PATH,7,-1800.835,1513.023,19.782,0,0,1,0,100,0),
(@PATH,8,-1768.821,1509.899,26.253,0,0,1,0,100,0),
(@PATH,9,-1739.180,1511.401,26.223,0,0,1,0,100,0),
(@PATH,10,-1731.474,1501.769,26.049,0,0,1,0,100,0),
(@PATH,11,-1731.075,1477.163,24.336,0,0,1,0,100,0),
(@PATH,12,-1728.125,1465.957,23.649,0,0,1,0,100,0);

-- guid 20556749, phase 171: 8 stops out and back, 245 yd a lap, spawn 0.3 yd off stop 1
SET @NPC := 20556749;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1805.788,1448.085,19.012,0,0,1,0,100,0),
(@PATH,2,-1805.833,1431.634,19.601,0,0,1,0,100,0),
(@PATH,3,-1801.632,1406.686,19.847,0,0,1,0,100,0),
(@PATH,4,-1796.825,1393.247,19.912,0,0,1,0,100,0),
(@PATH,5,-1791.345,1379.814,19.794,0,0,1,0,100,0),
(@PATH,6,-1776.524,1359.366,19.703,0,0,1,0,100,0),
(@PATH,7,-1769.930,1346.884,19.834,0,0,1,0,100,0),
(@PATH,8,-1776.781,1336.460,19.921,0,0,1,0,100,0),
(@PATH,9,-1769.930,1346.884,19.834,0,0,1,0,100,0),
(@PATH,10,-1776.524,1359.366,19.703,0,0,1,0,100,0),
(@PATH,11,-1791.345,1379.814,19.794,0,0,1,0,100,0),
(@PATH,12,-1796.825,1393.247,19.912,0,0,1,0,100,0),
(@PATH,13,-1801.632,1406.686,19.847,0,0,1,0,100,0),
(@PATH,14,-1805.833,1431.634,19.601,0,0,1,0,100,0);

-- guid 20556719, phase 171: 14 points over 9 stops, part of it retraced, 226 yd a lap, spawn 7.1 yd off stop 1
SET @NPC := 20556719;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1805.557,1453.422,18.934,0,0,1,0,100,0),
(@PATH,2,-1807.859,1469.906,19.133,0,0,1,0,100,0),
(@PATH,3,-1805.870,1485.004,19.434,0,0,1,0,100,0),
(@PATH,4,-1782.495,1481.913,20.762,0,0,1,0,100,0),
(@PATH,5,-1796.220,1485.906,19.891,0,0,1,0,100,0),
(@PATH,6,-1807.859,1469.906,19.133,0,0,1,0,100,0),
(@PATH,7,-1805.557,1453.422,18.934,0,0,1,0,100,0),
(@PATH,8,-1784.695,1453.460,19.359,0,0,1,0,100,0),
(@PATH,9,-1768.986,1450.738,19.983,0,0,1,0,100,0),
(@PATH,10,-1762.635,1441.129,20.340,0,0,1,0,100,0),
(@PATH,11,-1752.064,1436.736,21.205,0,0,1,0,100,0),
(@PATH,12,-1762.635,1441.129,20.340,0,0,1,0,100,0),
(@PATH,13,-1768.986,1450.738,19.983,0,0,1,0,100,0),
(@PATH,14,-1784.695,1453.460,19.359,0,0,1,0,100,0);

-- guid 20556751, phase 171: 14 points over 9 stops, part of it retraced, 231 yd a lap, spawn 1.9 yd off stop 1
SET @NPC := 20556751;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1742.281,1513.167,26.223,0,0,1,0,100,0),
(@PATH,2,-1756.868,1511.811,26.223,0,0,1,0,100,0),
(@PATH,3,-1783.905,1511.462,20.344,0,0,1,0,100,0),
(@PATH,4,-1791.332,1521.172,20.224,0,0,1,0,100,0),
(@PATH,5,-1790.516,1529.174,20.941,0,0,1,0,100,0),
(@PATH,6,-1783.905,1511.462,20.344,0,0,1,0,100,0),
(@PATH,7,-1756.868,1511.811,26.223,0,0,1,0,100,0),
(@PATH,8,-1742.281,1513.167,26.223,0,0,1,0,100,0),
(@PATH,9,-1731.698,1491.403,24.523,0,0,1,0,100,0),
(@PATH,10,-1729.241,1476.517,24.201,0,0,1,0,100,0),
(@PATH,11,-1727.991,1464.443,24.491,0,0,1,0,100,0),
(@PATH,12,-1729.241,1476.517,24.201,0,0,1,0,100,0),
(@PATH,13,-1731.698,1491.403,24.523,0,0,1,0,100,0),
(@PATH,14,-1732.675,1509.646,26.223,0,0,1,0,100,0);

-- guid 20556728, phase 171: 9 points over 6 stops, part of it retraced, 226 yd a lap, spawn 3.5 yd off stop 1
SET @NPC := 20556728;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1743.184,1370.399,19.969,0,0,1,0,100,0),
(@PATH,2,-1720.429,1352.783,19.782,0,0,1,0,100,0),
(@PATH,3,-1687.118,1343.177,15.135,0,0,1,0,100,0),
(@PATH,4,-1720.429,1352.783,19.782,0,0,1,0,100,0),
(@PATH,5,-1743.184,1370.399,19.969,0,0,1,0,100,0),
(@PATH,6,-1757.602,1389.135,19.897,0,0,1,0,100,0),
(@PATH,7,-1768.528,1404.297,19.800,0,0,1,0,100,0),
(@PATH,8,-1769.701,1411.175,19.782,0,0,1,0,100,0),
(@PATH,9,-1757.602,1389.135,19.897,0,0,1,0,100,0);

-- guid 20556876, phase 172: 13 points over 9 stops, part of it retraced, 221 yd a lap, spawn 3.9 yd off stop 1
SET @NPC := 20556876;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1806.795,1483.644,19.414,0,0,1,0,100,0),
(@PATH,2,-1783.182,1482.224,20.761,0,0,1,0,100,0),
(@PATH,3,-1796.531,1485.988,19.893,0,0,1,0,100,0),
(@PATH,4,-1807.766,1468.695,19.091,0,0,1,0,100,0),
(@PATH,5,-1805.278,1453.372,18.928,0,0,1,0,100,0),
(@PATH,6,-1784.844,1453.620,19.359,0,0,1,0,100,0),
(@PATH,7,-1769.745,1450.965,19.868,0,0,1,0,100,0),
(@PATH,8,-1762.566,1440.714,20.342,0,0,1,0,100,0),
(@PATH,9,-1752.705,1436.812,21.205,0,0,1,0,100,0),
(@PATH,10,-1769.745,1450.965,19.868,0,0,1,0,100,0),
(@PATH,11,-1784.844,1453.620,19.359,0,0,1,0,100,0),
(@PATH,12,-1805.278,1453.372,18.928,0,0,1,0,100,0),
(@PATH,13,-1807.766,1468.695,19.091,0,0,1,0,100,0);

-- guid 20556828, phase 172: 8 stops out and back, 242 yd a lap, spawn 7.6 yd off stop 1
SET @NPC := 20556828;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1805.958,1429.969,19.642,0,0,1,0,100,0),
(@PATH,2,-1801.983,1406.764,19.846,0,0,1,0,100,0),
(@PATH,3,-1797.465,1392.102,19.895,0,0,1,0,100,0),
(@PATH,4,-1789.177,1376.415,19.861,0,0,1,0,100,0),
(@PATH,5,-1776.201,1359.507,19.720,0,0,1,0,100,0),
(@PATH,6,-1770.132,1346.964,19.824,0,0,1,0,100,0),
(@PATH,7,-1776.538,1336.762,19.927,0,0,1,0,100,0),
(@PATH,8,-1770.132,1346.964,19.824,0,0,1,0,100,0),
(@PATH,9,-1776.201,1359.507,19.720,0,0,1,0,100,0),
(@PATH,10,-1789.177,1376.415,19.861,0,0,1,0,100,0),
(@PATH,11,-1797.465,1392.102,19.895,0,0,1,0,100,0),
(@PATH,12,-1801.983,1406.764,19.846,0,0,1,0,100,0),
(@PATH,13,-1805.958,1429.969,19.642,0,0,1,0,100,0),
(@PATH,14,-1806.172,1447.116,19.040,0,0,1,0,100,0);

-- guid 20556826, phase 172: 7 stops out and back, 235 yd a lap, spawn 9.7 yd off stop 1
SET @NPC := 20556826;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1741.955,1512.790,26.223,0,0,1,0,100,0),
(@PATH,2,-1731.557,1500.736,25.972,0,0,1,0,100,0),
(@PATH,3,-1730.167,1480.012,24.341,0,0,1,0,100,0),
(@PATH,4,-1727.214,1465.880,23.502,0,0,1,0,100,0),
(@PATH,5,-1730.167,1480.012,24.341,0,0,1,0,100,0),
(@PATH,6,-1731.557,1500.736,25.972,0,0,1,0,100,0),
(@PATH,7,-1741.955,1512.790,26.223,0,0,1,0,100,0),
(@PATH,8,-1761.536,1510.656,26.223,0,0,1,0,100,0),
(@PATH,9,-1786.804,1511.677,19.782,0,0,1,0,100,0),
(@PATH,10,-1792.623,1531.497,21.064,0,0,1,0,100,0),
(@PATH,11,-1786.804,1511.677,19.782,0,0,1,0,100,0),
(@PATH,12,-1761.536,1510.656,26.223,0,0,1,0,100,0);

-- guid 20556930, phase 172: 6 stops out and back, 173 yd a lap, spawn 1.3 yd off stop 1
SET @NPC := 20556930;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1779.170,1584.299,20.718,0,0,1,0,100,0),
(@PATH,2,-1769.533,1608.811,20.482,0,0,1,0,100,0),
(@PATH,3,-1762.969,1620.816,20.482,0,0,1,0,100,0),
(@PATH,4,-1758.198,1632.543,20.452,0,0,1,0,100,0),
(@PATH,5,-1762.969,1620.816,20.482,0,0,1,0,100,0),
(@PATH,6,-1769.533,1608.811,20.482,0,0,1,0,100,0),
(@PATH,7,-1779.170,1584.299,20.718,0,0,1,0,100,0),
(@PATH,8,-1782.984,1571.293,20.713,0,0,1,0,100,0),
(@PATH,9,-1763.260,1566.945,20.704,0,0,1,0,100,0),
(@PATH,10,-1782.984,1571.293,20.713,0,0,1,0,100,0);

-- guid 20556929, phase 172: 11 stops out and back, 335 yd a lap, spawn 1.7 yd off stop 1
SET @NPC := 20556929;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1746.629,1568.379,20.486,0,0,1,0,100,0),
(@PATH,2,-1741.062,1583.623,20.485,0,0,1,0,100,0),
(@PATH,3,-1726.300,1592.490,20.486,0,0,1,0,100,0),
(@PATH,4,-1693.936,1592.410,20.486,0,0,1,0,100,0),
(@PATH,5,-1686.005,1582.066,20.486,0,0,1,0,100,0),
(@PATH,6,-1677.420,1574.189,20.486,0,0,1,0,100,0),
(@PATH,7,-1666.663,1570.392,21.596,0,0,1,0,100,0),
(@PATH,8,-1653.135,1578.052,21.672,0,0,1,0,100,0),
(@PATH,9,-1641.554,1590.908,21.650,0,0,1,0,100,0),
(@PATH,10,-1633.469,1601.528,21.655,0,0,1,0,100,0),
(@PATH,11,-1642.217,1618.950,20.408,0,0,1,0,100,0),
(@PATH,12,-1633.469,1601.528,21.655,0,0,1,0,100,0),
(@PATH,13,-1641.554,1590.908,21.650,0,0,1,0,100,0),
(@PATH,14,-1653.135,1578.052,21.672,0,0,1,0,100,0),
(@PATH,15,-1666.663,1570.392,21.596,0,0,1,0,100,0),
(@PATH,16,-1677.420,1574.189,20.486,0,0,1,0,100,0),
(@PATH,17,-1686.005,1582.066,20.486,0,0,1,0,100,0),
(@PATH,18,-1693.936,1592.410,20.486,0,0,1,0,100,0),
(@PATH,19,-1726.300,1592.490,20.486,0,0,1,0,100,0),
(@PATH,20,-1741.062,1583.623,20.485,0,0,1,0,100,0);

-- guid 20557051, phase 172: 11 stops out and back, 354 yd a lap, spawn 9.2 yd off stop 1
SET @NPC := 20557051;  SET @PATH := @NPC * 10;
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `guid`=@NPC;
DELETE FROM `creature_addon` WHERE `guid`=@NPC;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(@NPC,@PATH,0,0,0,0,1,0,0,0,0,0,0,NULL);
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(@PATH,1,-1654.960,1672.161,20.489,0,0,1,0,100,0),
(@PATH,2,-1636.295,1674.845,20.428,0,0,1,0,100,0),
(@PATH,3,-1630.797,1657.507,20.488,0,0,1,0,100,0),
(@PATH,4,-1631.769,1634.970,20.488,0,0,1,0,100,0),
(@PATH,5,-1630.797,1657.507,20.488,0,0,1,0,100,0),
(@PATH,6,-1636.295,1674.845,20.428,0,0,1,0,100,0),
(@PATH,7,-1654.960,1672.161,20.489,0,0,1,0,100,0),
(@PATH,8,-1667.462,1673.460,20.486,0,0,1,0,100,0),
(@PATH,9,-1672.214,1686.769,20.501,0,0,1,0,100,0),
(@PATH,10,-1663.714,1698.059,20.693,0,0,1,0,100,0),
(@PATH,11,-1650.707,1703.950,20.487,0,0,1,0,100,0),
(@PATH,12,-1626.844,1711.224,21.472,0,0,1,0,100,0),
(@PATH,13,-1604.073,1711.686,22.012,0,0,1,0,100,0),
(@PATH,14,-1589.385,1712.123,20.485,0,0,1,0,100,0),
(@PATH,15,-1604.073,1711.686,22.012,0,0,1,0,100,0),
(@PATH,16,-1626.844,1711.224,21.472,0,0,1,0,100,0),
(@PATH,17,-1650.707,1703.950,20.487,0,0,1,0,100,0),
(@PATH,18,-1663.714,1698.059,20.693,0,0,1,0,100,0),
(@PATH,19,-1672.214,1686.769,20.501,0,0,1,0,100,0),
(@PATH,20,-1667.462,1673.460,20.486,0,0,1,0,100,0);
