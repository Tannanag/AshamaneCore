-- Gilneas, the Hayward brothers (Washed Up 14412, Not Quite Shipshape 14404), phase 183: six
-- Forsaken Castaways fight Tim, Walt, Trent and Ron, one spawn each on the slope above the
-- beach that runs down to its brother whenever it appears (npc_gilneas_forsaken_castaway and
-- npc_gilneas_hayward_brother in Gilneas/chapter2.cpp); six more stand about the beach ready.
-- 33 castaways were 12 spawns stacked two to four deep. Sebastian works on his boat. The
-- Barrel of Coal Tar, Planks of Wood and Shipwright's Tools are there and back 5 s after they
-- are looted. Castaways drop what Wowhead lists. Washed Up comes after The Hayward Brothers
-- 14403. Needs a worldserver rebuild and restart.
-- @touched: creature,creature_addon 801882,801883,801907,801909,801910,801911,801912,801913,801914,801915,801916,801917,801919,801921,801922,801923,801924,801925,801926,801927,801928,801929,801930,801931,801932,801933,801934,801935,801936,801937,801938,801939,801940,801941,801942,801943,801944,801945; creature_template 36454,36455,36488,36491,36492; smart_scripts 36488; creature_loot_template 36488; gameobject 300000002,300000003,300000004; gameobject_template_addon 196808,196809,196810; quest_template_addon 14412

-- Castaways: one per lane spawn point, one per standing spot; the fighters' posts are reached from the lanes
DELETE FROM `creature` WHERE `guid` IN (801926,801932,801943,801930,801935,801944,801942,801937,801945,801936,801941) AND `id`=36488;
DELETE FROM `creature` WHERE `guid` IN (801909,801911,801912,801915,801916,801917) AND `id`=36488;
DELETE FROM `creature` WHERE `guid` IN (801940,801934,801939,801933) AND `id`=36488;
DELETE FROM `creature_addon` WHERE `guid` IN (801926,801932,801943,801930,801935,801944,801942,801937,801945,801936,801941,801909,801911,801912,801915,801916,801917,801940,801934,801939,801933);

UPDATE `creature` SET `position_x`=-2324.167, `position_y`=2246.646, `position_z`=8.907, `orientation`=1.078, `spawntimesecs`=1 WHERE `guid`=801923 AND `id`=36488;
UPDATE `creature` SET `position_x`=-2351.700, `position_y`=2303.554, `position_z`=8.474, `orientation`=5.431, `spawntimesecs`=1 WHERE `guid`=801922 AND `id`=36488;
UPDATE `creature` SET `position_x`=-2343.314, `position_y`=2312.708, `position_z`=8.626, `orientation`=5.530, `spawntimesecs`=1 WHERE `guid`=801931 AND `id`=36488;
UPDATE `creature` SET `position_x`=-2358.651, `position_y`=2251.280, `position_z`=10.976, `orientation`=0.595, `spawntimesecs`=1 WHERE `guid`=801925 AND `id`=36488;
UPDATE `creature` SET `position_x`=-2325.948, `position_y`=2333.441, `position_z`=8.005, `orientation`=4.542, `spawntimesecs`=1 WHERE `guid`=801938 AND `id`=36488;
UPDATE `creature` SET `position_x`=-2375.964, `position_y`=2284.384, `position_z`=8.675, `orientation`=0.015, `spawntimesecs`=1 WHERE `guid`=801929 AND `id`=36488;

UPDATE `creature` SET `spawntimesecs`=30 WHERE `guid` IN (801907,801919,801921,801924,801927,801928) AND `id`=36488;
UPDATE `creature_addon` SET `emote`=333 WHERE `guid` IN (801907,801919,801921,801924,801927,801928);

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gilneas_forsaken_castaway' WHERE `entry`=36488;
DELETE FROM `smart_scripts` WHERE `entryorguid`=36488 AND `source_type`=0;

DELETE FROM `creature_loot_template` WHERE `Entry`=36488 AND `Item` IN (2070,4536,4540,5363,6150);

-- The brothers
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_hayward_brother' WHERE `entry` IN (36454,36455,36491,36492);
UPDATE `creature` SET `orientation`=2.854 WHERE `guid`=801910 AND `id`=36454;
UPDATE `creature` SET `orientation`=2.814 WHERE `guid`=801914 AND `id`=36455;
UPDATE `creature` SET `orientation`=3.588 WHERE `guid`=801913 AND `id`=36491;
UPDATE `creature` SET `orientation`=3.595 WHERE `guid`=801882 AND `id`=36492;

UPDATE `creature_addon` SET `emote`=173 WHERE `guid`=801883;

-- Not Quite Shipshape
DELETE FROM `gameobject` WHERE `guid` IN (300000002,300000003,300000004);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000002,196808,654,4714,4808,'0',0,183,0,-1,-2337.033,2257.335,0.328,0,0,0,0,1,5,255,1,0,'',0),
(300000003,196809,654,4714,4808,'0',0,183,0,-1,-2347.024,2304.012,0.372,0,0,0,0,1,5,255,1,0,'',0),
(300000004,196810,654,4714,4808,'0',0,183,0,-1,-2361.653,2261.066,2.320,0.838,0,0,0.406736,0.913546,5,255,1,0,'',0);

UPDATE `gameobject_template_addon` SET `flags`=4 WHERE `entry` IN (196808,196809,196810);

UPDATE `quest_template_addon` SET `PrevQuestID`=14403 WHERE `ID`=14412;
