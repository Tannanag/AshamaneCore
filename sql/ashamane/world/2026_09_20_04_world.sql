-- Gilneas City, Merchant Square: the 58 Rampaging Worgen 34884 of phase 170 get
-- npc_rampaging_worgen (Gilneas/chapter1.cpp) on the template, which keys what each
-- does on its spawn point: 21 come in from the roofs along a fixed route and leap to
-- a fixed landing, 4 work the market stalls, 1 prowls a roof, 32 stand on the ground.
-- The script carries the enrage and the guard-attack the SmartAI rows did, so those
-- go. The roof rows are MovementType 0: the script moves them. 20556355 loses an
-- addon row that kept Enrage on it permanently.
-- Needs a worldserver rebuild (new script) and restart.
-- @touched: creature_template 34884; smart_scripts 34884; creature_addon 20556355,20556342,20556344,20556352,20556414; creature 20556336,20556337,20556338,20556339,20556340,20556342,20556343,20556344,20556346,20556348,20556349,20556350,20556351,20556352,20556353,20556354,20556355,20556356,20556357,20556358,20556359,20556361,20556365,20556366,20556367,20556368,20556370,20556371,20556372,20556376,20556377,20556379,20556380,20556381,20556399,20556414,20556415,20556416,20556417,20556418,20556419,20556420,20556421,20556422,20556423,20556554,20556555,20556556,20556557,20556558,20556560,20556566,20556567,20556568,20556569,20556570,20556571,20556605

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_rampaging_worgen' WHERE `entry`=34884;
DELETE FROM `smart_scripts` WHERE `entryorguid`=34884 AND `source_type`=0;

UPDATE `creature` SET `position_x`=-1594.6685, `position_y`=1336.2969, `position_z`=60.9897, `orientation`=6.2371, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556336;
UPDATE `creature` SET `position_x`=-1583.0573, `position_y`=1333.0573, `position_z`=63.3468, `orientation`=1.4941, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556337;
UPDATE `creature` SET `position_x`=-1582.4844, `position_y`=1344.2916, `position_z`=71.5470, `orientation`=4.6920, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556338;
UPDATE `creature` SET `position_x`=-1576.0192, `position_y`=1377.8541, `position_z`=71.7874, `orientation`=6.2590, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556420;
UPDATE `creature` SET `position_x`=-1572.3298, `position_y`=1441.4601, `position_z`=71.8957, `orientation`=4.8581, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556415;
UPDATE `creature` SET `position_x`=-1571.5312, `position_y`=1409.3021, `position_z`=71.5496, `orientation`=0.0610, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556399;
UPDATE `creature` SET `position_x`=-1558.8403, `position_y`=1306.8611, `position_z`=73.1620, `orientation`=0.3448, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556340;
UPDATE `creature` SET `position_x`=-1539.3942, `position_y`=1370.7500, `position_z`=63.3363, `orientation`=3.1680, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556422;
UPDATE `creature` SET `position_x`=-1522.7466, `position_y`=1458.5938, `position_z`=63.9826, `orientation`=4.8676, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556417;
UPDATE `creature` SET `position_x`=-1490.0052, `position_y`=1370.4166, `position_z`=71.9863, `orientation`=3.1629, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556419;
UPDATE `creature` SET `position_x`=-1477.2986, `position_y`=1322.5035, `position_z`=65.5778, `orientation`=2.0293, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556343;
UPDATE `creature` SET `position_x`=-1476.2223, `position_y`=1330.2865, `position_z`=71.1144, `orientation`=0.3520, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556346;
UPDATE `creature` SET `position_x`=-1441.8993, `position_y`=1450.7969, `position_z`=71.4157, `orientation`=3.1411, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556418;
UPDATE `creature` SET `position_x`=-1421.8298, `position_y`=1399.1320, `position_z`=71.7027, `orientation`=4.7342, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556348;
UPDATE `creature` SET `position_x`=-1420.2848, `position_y`=1438.8541, `position_z`=71.3799, `orientation`=4.7106, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556349;
UPDATE `creature` SET `position_x`=-1396.4601, `position_y`=1351.9966, `position_z`=71.0824, `orientation`=3.3661, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556350;
UPDATE `creature` SET `position_x`=-1387.1372, `position_y`=1385.4861, `position_z`=64.5087, `orientation`=4.6569, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556421;
UPDATE `creature` SET `position_x`=-1386.6945, `position_y`=1436.6267, `position_z`=71.8797, `orientation`=4.6545, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556353;
UPDATE `creature` SET `position_x`=-1375.9132, `position_y`=1426.9427, `position_z`=65.6417, `orientation`=3.1766, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556354;
UPDATE `creature` SET `position_x`=-1374.1528, `position_y`=1389.0382, `position_z`=36.2372, `orientation`=5.1026, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556356;
UPDATE `creature` SET `position_x`=-1371.4548, `position_y`=1346.7500, `position_z`=36.2365, `orientation`=1.5938, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556423;
UPDATE `creature` SET `position_x`=-1520.8837, `position_y`=1382.7291, `position_z`=36.0852, `orientation`=4.4680, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556342;
UPDATE `creature` SET `position_x`=-1497.3055, `position_y`=1439.8108, `position_z`=36.0554, `orientation`=0.8203, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556414;
UPDATE `creature` SET `position_x`=-1470.9323, `position_y`=1383.0851, `position_z`=36.0872, `orientation`=4.1190, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556352;
UPDATE `creature` SET `position_x`=-1470.7778, `position_y`=1441.0591, `position_z`=36.3436, `orientation`=2.6005, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556344;
UPDATE `creature` SET `position_x`=-1497.4500, `position_y`=1450.8300, `position_z`=71.3800, `orientation`=0.0270, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556371;
UPDATE `creature` SET `position_x`=-1569.4121, `position_y`=1364.6965, `position_z`=35.7380, `orientation`=2.6913, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556376;
UPDATE `creature` SET `position_x`=-1567.5605, `position_y`=1343.7246, `position_z`=35.7692, `orientation`=2.4328, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556357;
UPDATE `creature` SET `position_x`=-1566.8150, `position_y`=1363.9202, `position_z`=35.7008, `orientation`=1.3498, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556358;
UPDATE `creature` SET `position_x`=-1556.9656, `position_y`=1396.4257, `position_z`=35.6403, `orientation`=0.5199, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556359;
UPDATE `creature` SET `position_x`=-1556.1540, `position_y`=1411.9213, `position_z`=35.5559, `orientation`=3.6552, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556361;
UPDATE `creature` SET `position_x`=-1555.9847, `position_y`=1326.0894, `position_z`=35.5559, `orientation`=3.6637, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556365;
UPDATE `creature` SET `position_x`=-1554.5416, `position_y`=1351.4185, `position_z`=35.6392, `orientation`=2.3213, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556379;
UPDATE `creature` SET `position_x`=-1554.5374, `position_y`=1394.5692, `position_z`=35.5794, `orientation`=3.9010, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556366;
UPDATE `creature` SET `position_x`=-1553.1774, `position_y`=1322.0063, `position_z`=35.5559, `orientation`=1.1172, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556367;
UPDATE `creature` SET `position_x`=-1541.2100, `position_y`=1429.0390, `position_z`=35.5559, `orientation`=0.4677, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556368;
UPDATE `creature` SET `position_x`=-1538.2458, `position_y`=1426.9469, `position_z`=35.5559, `orientation`=1.1781, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556370;
UPDATE `creature` SET `position_x`=-1535.9652, `position_y`=1331.3049, `position_z`=35.5559, `orientation`=3.9304, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556372;
UPDATE `creature` SET `position_x`=-1532.2771, `position_y`=1348.0023, `position_z`=35.8692, `orientation`=2.1149, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556377;
UPDATE `creature` SET `position_x`=-1530.0881, `position_y`=1357.4395, `position_z`=35.7735, `orientation`=2.1926, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556380;
UPDATE `creature` SET `position_x`=-1529.1250, `position_y`=1398.5248, `position_z`=35.5559, `orientation`=5.3291, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556381;
UPDATE `creature` SET `position_x`=-1526.5741, `position_y`=1388.4572, `position_z`=35.7583, `orientation`=2.4533, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556416;
UPDATE `creature` SET `position_x`=-1524.7151, `position_y`=1395.0024, `position_z`=35.5559, `orientation`=2.4061, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556554;
UPDATE `creature` SET `position_x`=-1516.2268, `position_y`=1428.8798, `position_z`=35.5559, `orientation`=0.5381, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556555;
UPDATE `creature` SET `position_x`=-1511.6029, `position_y`=1339.6190, `position_z`=35.5559, `orientation`=3.6357, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556339;
UPDATE `creature` SET `position_x`=-1509.6420, `position_y`=1392.5144, `position_z`=35.5559, `orientation`=3.5780, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556556;
UPDATE `creature` SET `position_x`=-1500.2733, `position_y`=1346.4664, `position_z`=35.5559, `orientation`=5.9161, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556557;
UPDATE `creature` SET `position_x`=-1495.5225, `position_y`=1435.0927, `position_z`=35.7297, `orientation`=3.3732, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556558;
UPDATE `creature` SET `position_x`=-1488.7324, `position_y`=1407.7423, `position_z`=35.5559, `orientation`=5.2091, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556351;
UPDATE `creature` SET `position_x`=-1478.2878, `position_y`=1347.5978, `position_z`=35.5559, `orientation`=4.9926, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556560;
UPDATE `creature` SET `position_x`=-1461.2325, `position_y`=1386.7795, `position_z`=35.9968, `orientation`=1.4524, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556566;
UPDATE `creature` SET `position_x`=-1447.1543, `position_y`=1420.9700, `position_z`=35.5559, `orientation`=0.0573, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556567;
UPDATE `creature` SET `position_x`=-1441.8318, `position_y`=1392.7484, `position_z`=35.5559, `orientation`=3.2906, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556568;
UPDATE `creature` SET `position_x`=-1440.8988, `position_y`=1398.9635, `position_z`=35.5559, `orientation`=0.6383, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556569;
UPDATE `creature` SET `position_x`=-1439.6340, `position_y`=1397.8890, `position_z`=35.5559, `orientation`=1.0950, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556570;
UPDATE `creature` SET `position_x`=-1439.1735, `position_y`=1397.6903, `position_z`=35.5559, `orientation`=1.2319, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556355;
UPDATE `creature` SET `position_x`=-1436.7239, `position_y`=1362.9124, `position_z`=35.5559, `orientation`=5.1826, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556605;
UPDATE `creature` SET `position_x`=-1406.4784, `position_y`=1376.8547, `position_z`=35.5559, `orientation`=0.9377, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556571;

DELETE FROM `creature_addon` WHERE `guid` IN (20556355,20556342,20556344,20556352,20556414);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(20556342, 0, 0, 0, 0, 0, 1, 0, 173, 0, 0, 0, 0, ''),
(20556344, 0, 0, 0, 0, 0, 1, 0, 173, 0, 0, 0, 0, ''),
(20556352, 0, 0, 0, 0, 0, 1, 0, 173, 0, 0, 0, 0, ''),
(20556414, 0, 0, 0, 0, 0, 1, 0, 173, 0, 0, 0, 0, '');
