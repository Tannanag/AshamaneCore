-- Gilneas: Laid to Rest 24602 - Disturbed Spirits 37884 and Restless Ancestors 37885 in Aderic's Repose (phase 188).
-- Spirits roam 15 yd round their spawn points and cast Tortured Soul; four ancestors walk out-and-back
-- routes, the fifth roams 6 yd by the east graves, all under Shroud of Death, with Haunted Touch in combat.
-- creature_addon changes need a worldserver restart.

-- Disturbed Spirits
UPDATE `creature` SET `position_x`=-1678.9913, `position_y`=1838.4548, `position_z`=8.3215, `orientation`=0.2688 WHERE `id`=37884 AND `guid`=803954;
UPDATE `creature` SET `position_x`=-1646.8594, `position_y`=1830.2274, `position_z`=4.8329, `orientation`=2.0955 WHERE `id`=37884 AND `guid`=803963;
UPDATE `creature` SET `position_x`=-1615.9791, `position_y`=1836.2048, `position_z`=5.8082, `orientation`=4.1982 WHERE `id`=37884 AND `guid`=803967;
UPDATE `creature` SET `position_x`=-1695.3385, `position_y`=1891.1615, `position_z`=20.3820, `orientation`=5.8667 WHERE `id`=37884 AND `guid`=803968;
UPDATE `creature` SET `position_x`=-1635.6945, `position_y`=1891.2935, `position_z`=24.4732, `orientation`=3.5661 WHERE `id`=37884 AND `guid`=803973;
UPDATE `creature` SET `position_x`=-1668.9548, `position_y`=1914.2153, `position_z`=31.3502, `orientation`=4.0936 WHERE `id`=37884 AND `guid`=803974;
UPDATE `creature` SET `position_x`=-1711.9185, `position_y`=1947.2014, `position_z`=25.3652, `orientation`=5.5235 WHERE `id`=37884 AND `guid`=803977;
UPDATE `creature` SET `position_x`=-1680.3368, `position_y`=1958.5591, `position_z`=24.3131, `orientation`=0.1104 WHERE `id`=37884 AND `guid`=803978;
UPDATE `creature` SET `position_x`=-1695.6302, `position_y`=1985.8560, `position_z`=32.0401, `orientation`=6.1694 WHERE `id`=37884 AND `guid`=804043;
UPDATE `creature` SET `position_x`=-1637.8959, `position_y`=1949.0330, `position_z`=24.4869, `orientation`=4.0370 WHERE `id`=37884 AND `guid`=804044;
UPDATE `creature` SET `position_x`=-1609.9323, `position_y`=1916.5660, `position_z`=17.4478, `orientation`=4.1570 WHERE `id`=37884 AND `guid`=804051;
UPDATE `creature` SET `position_x`=-1626.9375, `position_y`=2001.6528, `position_z`=23.2494, `orientation`=5.5405 WHERE `id`=37884 AND `guid`=804052;
UPDATE `creature` SET `position_x`=-1624.4497, `position_y`=1868.7656, `position_z`=16.0289, `orientation`=2.2917 WHERE `id`=37884 AND `guid`=804057;
UPDATE `creature` SET `position_x`=-1582.0382, `position_y`=1893.3281, `position_z`=9.5103, `orientation`=4.8586 WHERE `id`=37884 AND `guid`=804061;
UPDATE `creature` SET `position_x`=-1560.7622, `position_y`=1880.6389, `position_z`=4.5827, `orientation`=6.1320 WHERE `id`=37884 AND `guid`=804062;
UPDATE `creature` SET `position_x`=-1573.5538, `position_y`=1857.8317, `position_z`=4.1899, `orientation`=3.0525 WHERE `id`=37884 AND `guid`=804063;
UPDATE `creature` SET `position_x`=-1552.9800, `position_y`=1947.0200, `position_z`=5.5800 WHERE `id`=37884 AND `guid`=804065;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=15, `spawntimesecs`=350 WHERE `id`=37884 AND `guid` IN (803954,803963,803967,803968,803973,803974,803977,803978,804043,804044,804045,804051,804052,804055,804057,804061,804062,804063,804064,804065);

DELETE FROM `smart_scripts` WHERE `entryorguid`=37884 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37884,0,0,0,0,0,100,0,2000,4000,15000,18000,0,'',11,75528,0,0,0,0,0,2,0,0,0,0,0,0,0,'Disturbed Spirit - In Combat - Cast Tortured Soul');

-- Restless Ancestors
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=37885;
DELETE FROM `smart_scripts` WHERE `entryorguid`=37885 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37885,0,0,0,0,0,100,0,4000,7000,20000,25000,0,'',11,75527,0,0,0,0,0,2,0,0,0,0,0,0,0,'Restless Ancestor - In Combat - Cast Haunted Touch');

DELETE FROM `creature_template_addon` WHERE `entry`=37885;
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(37885,0,0,0,0,0,1,0,0,0,0,0,0,'10848');

-- each route is walked out and back; point 1 is the end the ancestor spawns at (804046 stands on the route)
UPDATE `creature` SET `position_x`=-1610.5278, `position_y`=1846.1702, `position_z`=5.6688, `orientation`=3.2552 WHERE `id`=37885 AND `guid`=803969;
UPDATE `creature` SET `position_x`=-1682.4810, `position_y`=1913.5486, `position_z`=29.0136, `orientation`=4.9032 WHERE `id`=37885 AND `guid`=803970;
UPDATE `creature` SET `position_x`=-1611.6598, `position_y`=1898.0173, `position_z`=17.5873, `orientation`=1.5947 WHERE `id`=37885 AND `guid`=804056;
UPDATE `creature` SET `MovementType`=2, `wander_distance`=0, `spawntimesecs`=280 WHERE `id`=37885 AND `guid` IN (803969,803970,804046,804056);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=6, `spawntimesecs`=280 WHERE `id`=37885 AND `guid`=804066;

DELETE FROM `creature_addon` WHERE `guid` IN (803969,803970,804046,804056,804066);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(803969,8039690,0,0,0,0,1,0,0,0,0,0,0,'10848'),
(803970,8039700,0,0,0,0,1,0,0,0,0,0,0,'10848'),
(804046,8040460,0,0,0,0,1,0,0,0,0,0,0,'10848'),
(804056,8040560,0,0,0,0,1,0,0,0,0,0,0,'10848'),
(804066,0,0,0,0,0,1,0,0,0,0,0,0,'10848');

DELETE FROM `waypoint_data` WHERE `id` IN (8039690,8039700,8040460,8040560);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8039690,1,-1611.6111,1845.9271,5.5865,0,0,0,0,100,0),
(8039690,2,-1630.6493,1843.8750,5.4783,0,0,0,0,100,0),
(8039690,3,-1667.2379,1844.7969,6.9688,0,0,0,0,100,0),
(8039690,4,-1683.1543,1854.5537,9.4220,0,0,0,0,100,0),
(8039690,5,-1704.2070,1877.1338,14.7673,0,0,0,0,100,0),
(8039690,6,-1683.1543,1854.5537,9.4220,0,0,0,0,100,0),
(8039690,7,-1667.2379,1844.7969,6.9688,0,0,0,0,100,0),
(8039690,8,-1630.6493,1843.8750,5.4783,0,0,0,0,100,0),
(8039700,1,-1682.8108,1910.9375,28.7602,0,0,0,0,100,0),
(8039700,2,-1678.7153,1894.0834,26.1761,0,0,0,0,100,0),
(8039700,3,-1662.8524,1876.9288,21.6427,0,0,0,0,100,0),
(8039700,4,-1646.5885,1873.5435,18.6439,0,0,0,0,100,0),
(8039700,5,-1624.1962,1875.4479,16.7618,0,0,0,0,100,0),
(8039700,6,-1646.5885,1873.5435,18.6439,0,0,0,0,100,0),
(8039700,7,-1662.8524,1876.9288,21.6427,0,0,0,0,100,0),
(8039700,8,-1678.7153,1894.0834,26.1761,0,0,0,0,100,0),
(8040460,1,-1655.5416,1982.1476,22.8611,0,0,0,0,100,0),
(8040460,2,-1617.8906,1983.9757,16.2439,0,0,0,0,100,0),
(8040460,3,-1593.9727,1973.7940,9.8885,0,0,0,0,100,0),
(8040460,4,-1617.8906,1983.9757,16.2439,0,0,0,0,100,0),
(8040460,5,-1655.5416,1982.1476,22.8611,0,0,0,0,100,0),
(8040460,6,-1687.1910,1965.1562,24.3780,0,0,0,0,100,0),
(8040460,7,-1700.8281,1947.2812,23.4641,0,0,0,0,100,0),
(8040460,8,-1687.1910,1965.1562,24.3780,0,0,0,0,100,0),
(8040560,1,-1611.1423,1900.0555,17.4950,0,0,0,0,100,0),
(8040560,2,-1612.1892,1920.1389,17.4444,0,0,0,0,100,0),
(8040560,3,-1601.8438,1925.8229,15.8797,0,0,0,0,100,0),
(8040560,4,-1580.6354,1916.3091,8.7908,0,0,0,0,100,0),
(8040560,5,-1566.0017,1913.3317,4.8686,0,0,0,0,100,0),
(8040560,6,-1565.8959,1893.7310,4.4492,0,0,0,0,100,0),
(8040560,7,-1575.0226,1872.9896,4.0135,0,0,0,0,100,0),
(8040560,8,-1565.8959,1893.7310,4.4492,0,0,0,0,100,0),
(8040560,9,-1566.0017,1913.3317,4.8686,0,0,0,0,100,0),
(8040560,10,-1580.6354,1916.3091,8.7908,0,0,0,0,100,0),
(8040560,11,-1601.8438,1925.8229,15.8797,0,0,0,0,100,0),
(8040560,12,-1612.1892,1920.1389,17.4444,0,0,0,0,100,0);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37884,37885);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37884,5,20,0,0,0),
(37885,5,20,0,0,0);
