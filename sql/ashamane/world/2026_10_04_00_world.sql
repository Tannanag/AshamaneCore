-- Gilneas, Ogre Minion 36293 on the hillside and in Koroth's Den (phase 186): eleven roam round
-- their spots, one walks out and back from the road up to the den; back ~100 s after a kill
-- (60 s corpse + 40). Clubbed in combat; drops at their Wowhead rates. Needs a restart.
-- The path's far end stops at (-2339.35, 1922.60); the route goes about 24 yd further, direction unknown.
-- @touched: creature,creature_addon 802036,802070,802071,802072,802073,802074,802075,802076,802078,802080,802081,802082,802083,802119; waypoint_data 8020830; smart_scripts 36293; creature_loot_template 36293

-- on no spot, and a second ogre on the patrol route
DELETE FROM `creature` WHERE `id`=36293 AND `guid` IN (802071,802073);
DELETE FROM `creature_addon` WHERE `guid` IN (802071,802073);

UPDATE `creature` SET `position_x`=-2328.41, `position_y`=1848.60, `position_z`=38.20, `orientation`=4.298 WHERE `guid`=802070 AND `id`=36293;

UPDATE `creature` SET `MovementType`=1, `wander_distance`=8,  `spawntimesecs`=40 WHERE `guid`=802036 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=9,  `spawntimesecs`=40 WHERE `guid`=802070 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=9,  `spawntimesecs`=40 WHERE `guid`=802072 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=14, `spawntimesecs`=40 WHERE `guid`=802074 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=14, `spawntimesecs`=40 WHERE `guid`=802075 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=13, `spawntimesecs`=40 WHERE `guid`=802076 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=13, `spawntimesecs`=40 WHERE `guid`=802078 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=11, `spawntimesecs`=40 WHERE `guid`=802080 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=13, `spawntimesecs`=40 WHERE `guid`=802081 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=12, `spawntimesecs`=40 WHERE `guid`=802082 AND `id`=36293;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=15, `spawntimesecs`=40 WHERE `guid`=802119 AND `id`=36293;

-- the patroller
UPDATE `creature` SET `position_x`=-2266.58, `position_y`=1830.01, `position_z`=14.13, `orientation`=2.361, `MovementType`=2, `wander_distance`=0, `spawntimesecs`=40 WHERE `guid`=802083 AND `id`=36293;
DELETE FROM `creature_addon` WHERE `guid`=802083;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(802083,8020830,0,0,0,0,1,0,0,0,0,0,0,'');

DELETE FROM `waypoint_data` WHERE `id`=8020830;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8020830,1,-2268.58,1831.88,15.12,0,0,0,0,100,0),
(8020830,2,-2274.14,1837.51,16.59,0,0,0,0,100,0),
(8020830,3,-2299.28,1845.42,28.34,0,0,0,0,100,0),
(8020830,4,-2309.63,1846.85,33.22,0,0,0,0,100,0),
(8020830,5,-2319.16,1856.32,38.19,0,0,0,0,100,0),
(8020830,6,-2313.83,1873.85,45.60,0,0,0,0,100,0),
(8020830,7,-2301.11,1890.74,56.30,0,0,0,0,100,0),
(8020830,8,-2306.63,1906.69,64.06,0,0,0,0,100,0),
(8020830,9,-2322.30,1914.05,70.78,0,0,0,0,100,0),
(8020830,10,-2339.35,1922.60,72.86,0,0,0,0,100,0),
(8020830,11,-2322.30,1914.05,70.78,0,0,0,0,100,0),
(8020830,12,-2306.63,1906.69,64.06,0,0,0,0,100,0),
(8020830,13,-2301.11,1890.74,56.30,0,0,0,0,100,0),
(8020830,14,-2313.83,1873.85,45.60,0,0,0,0,100,0),
(8020830,15,-2319.16,1856.32,38.19,0,0,0,0,100,0),
(8020830,16,-2309.63,1846.85,33.22,0,0,0,0,100,0),
(8020830,17,-2299.28,1845.42,28.34,0,0,0,0,100,0),
(8020830,18,-2274.14,1837.51,16.59,0,0,0,0,100,0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=36293 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36293,0,0,0,0,0,100,0,3000,6000,12000,18000,0,'',11,75436,0,0,0,0,0,2,0,0,0,0,0,0,0,'Ogre Minion - In combat - Cast Clubbed on victim');

-- loot
DELETE FROM `creature_loot_template` WHERE `Entry`=36293 AND `Item` IN (5367,4540,2408,2287,1179,2455);
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(36293,2287,0,0.47,0,1,0,1,1,'Haunch of Meat'),
(36293,1179,0,0.25,0,1,0,1,1,'Ice Cold Milk'),
(36293,2455,0,0.23,0,1,0,1,1,'Minor Mana Potion');
UPDATE `creature_loot_template` SET `Chance`=0.09 WHERE `Entry`=36293 AND `Item`=5571;
UPDATE `creature_loot_template` SET `Chance`=0.10 WHERE `Entry`=36293 AND `Item`=727;
