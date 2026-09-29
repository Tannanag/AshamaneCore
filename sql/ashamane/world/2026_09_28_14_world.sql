-- Gilneas, The Hungry Ettin 14416: one Mountain Horse 36540 per spot in phase 183, each roaming,
-- clickable with the quest taken and ridden by the clicker, Round Up Horse on its bar; the roped
-- horses and the trigger by Lorna Crowley in npc_gilneas_mountain_horse* (Gilneas/chapter2.cpp).
-- Two Mountain Horses 51589 in phase 182. Koroth the Hillbreaker 36528 walks his out-and-back
-- path instead of roaming, and drops what Wowhead lists.
-- Needs a worldserver rebuild and restart.
-- @touched: creature,creature_addon 801838,801840,801852,801853,801884,801858,801856,801859,801886,801862,801863,801864,801865,801867,801868,801866,801880,801869,801887,801854,801885,801888,801857,801889,801890,801918,801920,801881,801902,801904,300000213,300000214,801855,801395,801826; creature_template 36540,36555; npc_spellclick_spells 36540; conditions 18/36540/94654; spell_script_names 51254,68903,68908,68916; waypoint_data 8018550; creature_loot_template 36528

-- Mountain Horse 36540: second copies on a spot, and three where none stands
SET @gone := '801887,801854,801885,801888,801857,801889,801890,801918,801920,801881,801902,801904';
DELETE FROM `creature` WHERE `id`=36540 AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

UPDATE `creature` SET `position_x`=-2083.48, `position_y`=2170.74, `position_z`=31.37, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801838 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2113.57, `position_y`=2186.99, `position_z`=21.60, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801840 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2122.00, `position_y`=2172.83, `position_z`=27.59, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801852 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2151.28, `position_y`=2190.22, `position_z`=20.07, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801853 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2150.11, `position_y`=2173.72, `position_z`=22.83, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801884 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2169.95, `position_y`=2166.67, `position_z`=20.05, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801858 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2174.39, `position_y`=2191.23, `position_z`=18.12, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801856 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2180.23, `position_y`=2162.97, `position_z`=18.04, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801859 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2183.64, `position_y`=2188.93, `position_z`=16.69, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801886 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2204.18, `position_y`=2177.26, `position_z`=15.81, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801862 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2214.67, `position_y`=2181.05, `position_z`=15.95, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801863 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2223.48, `position_y`=2194.41, `position_z`=15.72, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801864 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2224.19, `position_y`=2223.42, `position_z`=9.18, `wander_distance`=5, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801865 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2243.96, `position_y`=2219.56, `position_z`=6.21, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801867 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2246.15, `position_y`=2191.44, `position_z`=9.05, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801868 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2249.88, `position_y`=2212.90, `position_z`=5.18, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801866 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2254.60, `position_y`=2238.70, `position_z`=3.26, `wander_distance`=6, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801880 AND `id`=36540;
UPDATE `creature` SET `position_x`=-2261.48, `position_y`=2178.61, `position_z`=7.22, `wander_distance`=4, `MovementType`=1, `spawntimesecs`=300 WHERE `guid`=801869 AND `id`=36540;

-- the ride, the bar, the scripts
UPDATE `creature_template` SET `npcflag`=16777216, `spell1`=68903, `ScriptName`='npc_gilneas_mountain_horse' WHERE `entry`=36540;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_roped_mountain_horse' WHERE `entry`=36555;
UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=36540 AND `spell_id`=94654;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=36540 AND `SourceEntry`=94654;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,36540,94654,0,0,9,0,14416,0,0,0,0,0,'','Mountain Horse - spellclick with The Hungry Ettin taken');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (51254,68903,68908,68916);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(51254,'spell_gen_eject_all_passengers'),
(68903,'spell_gilneas_round_up_horse'),
(68908,'spell_gilneas_rope_in_horse'),
(68916,'spell_gilneas_mountain_horse_dummy');

-- the trigger by Lorna Crowley, once
DELETE FROM `creature` WHERE `id`=35374 AND `guid`=801826;
DELETE FROM `creature_addon` WHERE `guid`=801826;
UPDATE `creature` SET `ScriptName`='npc_gilneas_mountain_horse_trigger' WHERE `guid`=801395 AND `id`=35374;

-- Mountain Horse 51589, phase 182
DELETE FROM `creature` WHERE `guid` IN (300000213,300000214);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000213,51589,654,4714,4807,'0',0,182,0,-1,0,0,-2109.02,2193.38,21.30,5.597,300,4,0,0,0,1,0,0,0,0,0,'',0),
(300000214,51589,654,4714,4807,'0',0,182,0,-1,0,0,-2097.24,2168.26,29.97,0.686,300,5,0,0,0,1,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` IN (300000213,300000214);

-- Koroth the Hillbreaker: out and back from the east end
UPDATE `creature` SET `position_x`=-2143.80, `position_y`=2179.52, `position_z`=21.81, `orientation`=2.969, `wander_distance`=0, `MovementType`=2 WHERE `guid`=801855 AND `id`=36528;
DELETE FROM `creature_addon` WHERE `guid`=801855;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(801855,8018550,0,0,0,0,1,0,0,0,0,0,0,'');

DELETE FROM `waypoint_data` WHERE `id`=8018550;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8018550,1,-2143.80,2179.52,21.81,0,1000,0,0,100,0),
(8018550,2,-2180.43,2185.91,17.09,0,0,0,0,100,0),
(8018550,3,-2191.43,2210.01,16.77,0,0,0,0,100,0),
(8018550,4,-2192.77,2240.55,10.29,0,500,0,0,100,0),
(8018550,5,-2191.43,2210.01,16.77,0,0,0,0,100,0),
(8018550,6,-2180.43,2185.91,17.09,0,0,0,0,100,0);

DELETE FROM `creature_loot_template` WHERE `Entry`=36528;
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(36528,2778,0,27.21,0,1,0,1,1,'Cheap Blunderbuss'),
(36528,2589,0,22.79,0,1,0,2,5,'Linen Cloth'),
(36528,774,0,9.56,0,1,0,1,1,'Malachite'),
(36528,117,0,7.35,0,1,0,1,1,'Tough Jerky'),
(36528,159,0,7.35,0,1,0,1,1,'Refreshing Spring Water'),
(36528,1179,0,6.62,0,1,0,1,1,'Ice Cold Milk'),
(36528,1504,0,2.21,0,1,0,1,1,'Warped Leather Bracers'),
(36528,1511,0,2.21,0,1,0,1,1,'Commoner''s Sword'),
(36528,3192,0,1.47,0,1,0,1,1,'Short Bastard Sword'),
(36528,4561,0,1.47,0,1,0,1,1,'Scalping Tomahawk'),
(36528,9757,0,1.47,0,1,0,1,1,'Nomad Tunic'),
(36528,2138,0,0.74,0,1,0,1,1,'Sharpened Letter Opener');
