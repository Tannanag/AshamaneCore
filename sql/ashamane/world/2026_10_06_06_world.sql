-- Gilneas, Tempest's Reach (phase 186): Betrayal at Tempest's Reach 24592, the Tempest's Reach Watchmen 37716 and their
-- Mountain Mastiffs 37718. Three watchmen walk beats with a mastiff at heel; the rest stand their posts. A watchman and
-- his mastiff come back together about 6.5 min after a kill (npc_gilneas_tempests_reach_watch). Mastiffs see through
-- stealth (70465). Scale 37716, 37718 to 5-20. Needs a worldserver rebuild and restart.
-- @touched: creature 802357,802358,802359,802360,802363,802365,802367,802368,802369,802370,802373,802376,802377,802379,802380,802381,802382,802383,802384,802415,802417,802420,802421,802422,802427,802428; creature_addon 802369,802370,802376,802377,802380,802384,802421,802427,802428; creature_template_addon 37718; waypoint_data 8023700,8023760,8024270; creature_formations 802369,802370,802376,802377,802383,802384,802420,802421,802427,802428; creature_template 37716,37718; creature_template_scaling 37716,37718

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gilneas_tempests_reach_watch' WHERE `entry` IN (37716,37718);

-- Posts
UPDATE `creature` SET `spawntimesecs`=340, `wander_distance`=0, `MovementType`=0 WHERE `id`=37716 AND `guid` IN (802357,802358,802359,802360,802363,802365,802367,802368,802373,802379,802381,802382,802383,802415,802417,802420,802422);
UPDATE `creature` SET `spawntimesecs`=340, `wander_distance`=0, `MovementType`=0 WHERE `id`=37718 AND `guid` IN (802380,802384,802421);
UPDATE `creature` SET `position_x`=-1909.7396, `position_y`=977.1458, `position_z`=76.120636, `orientation`=5.271 WHERE `id`=37716 AND `guid`=802422;

-- Beats: the watchman leads, his mastiff follows.
UPDATE `creature` SET `position_x`=-2009.1459, `position_y`=933.618, `position_z`=61.9418, `orientation`=2.589, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=2 WHERE `id`=37716 AND `guid`=802370;
UPDATE `creature` SET `position_x`=-2010.196, `position_y`=931.916, `position_z`=61.9418, `orientation`=2.589, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=0 WHERE `id`=37718 AND `guid`=802369;
UPDATE `creature` SET `position_x`=-1997.8533, `position_y`=907.2731, `position_z`=57.42373, `orientation`=5.148, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=2 WHERE `id`=37716 AND `guid`=802376;
UPDATE `creature` SET `position_x`=-1997.5972, `position_y`=908.55035, `position_z`=57.33654, `orientation`=5.056, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=0 WHERE `id`=37718 AND `guid`=802377;
UPDATE `creature` SET `position_x`=-1941.2466, `position_y`=921.5278, `position_z`=76.65105, `orientation`=5.971, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=2 WHERE `id`=37716 AND `guid`=802427;
UPDATE `creature` SET `position_x`=-1942.125, `position_y`=920.9774, `position_z`=76.548615, `orientation`=0.237, `spawntimesecs`=340, `wander_distance`=0, `MovementType`=0 WHERE `id`=37718 AND `guid`=802428;

UPDATE `creature_addon` SET `path_id`=8023700 WHERE `guid`=802370;
UPDATE `creature_addon` SET `path_id`=8023760 WHERE `guid`=802376;
UPDATE `creature_addon` SET `path_id`=8024270 WHERE `guid`=802427;

DELETE FROM `waypoint_data` WHERE `id` IN (8023700,8023760,8024270);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8023700,1,-2009.1459,933.618,61.9418,0,0,0,0,100,0),
(8023700,2,-2019.125,939.7743,64.7798,0,0,0,0,100,0),
(8023700,3,-2038.592,942.6163,68.9773,0,0,0,0,100,0),
(8023700,4,-2056.2031,951.6406,70.0183,0,0,0,0,100,0),
(8023700,5,-2067.8105,969.1338,68.6727,0,0,0,0,100,0),
(8023700,6,-2078.3315,985.2656,65.5673,0,0,0,0,100,0),
(8023700,7,-2088.236,996.8247,63.21,0,0,0,0,100,0),
(8023700,8,-2078.3315,985.2656,65.5673,0,0,0,0,100,0),
(8023700,9,-2067.856,969.2118,68.7161,0,0,0,0,100,0),
(8023700,10,-2056.2031,951.6406,70.0183,0,0,0,0,100,0),
(8023700,11,-2038.592,942.6163,68.9773,0,0,0,0,100,0),
(8023700,12,-2019.125,939.7743,64.7798,0,0,0,0,100,0),
(8023760,1,-1994.3334,901.1597,57.178,0,0,0,0,100,0),
(8023760,2,-1987.0868,884.1893,59.9495,0,0,0,0,100,0),
(8023760,3,-1977.618,866.3299,64.2819,0,0,0,0,100,0),
(8023760,4,-1977.6632,850.1233,64.3159,0,0,0,0,100,0),
(8023760,5,-1993.066,835.0243,66.025,0,0,0,0,100,0),
(8023760,6,-2004.243,827.3108,66.025,0,0,0,0,100,0),
(8023760,7,-1993.066,835.0243,66.025,0,0,0,0,100,0),
(8023760,8,-1977.6632,850.1233,64.3159,0,0,0,0,100,0),
(8023760,9,-1977.618,866.3299,64.2819,0,0,0,0,100,0),
(8023760,10,-1987.0868,884.1893,59.9495,0,0,0,0,100,0),
(8024270,1,-1940.8507,919.7361,77.1797,0,0,0,0,100,0),
(8024270,2,-1920.9879,915.0052,80.6536,0,0,0,0,100,0),
(8024270,3,-1904.3142,919.3108,81.0378,0,0,0,0,100,0),
(8024270,4,-1877.5608,940.7153,78.3424,0,0,0,0,100,0),
(8024270,5,-1883.2726,971.4636,76.6108,0,0,0,0,100,0),
(8024270,6,-1886.7604,988.5417,75.0761,0,0,0,0,100,0),
(8024270,7,-1880.5382,1013.7639,69.107,0,0,0,0,100,0),
(8024270,8,-1879.9601,1030.5156,65.1182,0,0,0,0,100,0),
(8024270,9,-1880.5382,1013.7639,69.107,0,0,0,0,100,0),
(8024270,10,-1886.7604,988.5417,75.0761,0,0,0,0,100,0),
(8024270,11,-1883.2726,971.4636,76.6108,0,0,0,0,100,0),
(8024270,12,-1877.5608,940.7153,78.3424,0,0,0,0,100,0),
(8024270,13,-1904.3142,919.3108,81.0378,0,0,0,0,100,0),
(8024270,14,-1920.9879,915.0052,80.6536,0,0,0,0,100,0);

-- groupAI 515 on the beats (512: the mastiff follows; without it he stands). 270 = the watchman's left; point_1/point_2
-- are the two ends of the beat, where the mastiff changes sides so that he keeps to one side of the path.
-- The two posted pairs are groups too (3, no following), so that they come back together.
DELETE FROM `creature_formations` WHERE `memberGUID` IN (802369,802370,802376,802377,802383,802384,802420,802421,802427,802428);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(802370,802370,0,0,515,0,0),
(802370,802369,2,270,515,1,7),
(802376,802376,0,0,515,0,0),
(802376,802377,3,0,515,0,0),
(802427,802427,0,0,515,0,0),
(802427,802428,1.8,270,515,1,8),
(802383,802383,0,0,3,0,0),
(802383,802384,0,0,3,0,0),
(802420,802420,0,0,3,0,0),
(802420,802421,0,0,3,0,0);

-- A guid row replaces the template addon outright, so the aura goes on both.
DELETE FROM `creature_template_addon` WHERE `entry`=37718;
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(37718,0,0,0,0,0,1,0,0,0,0,0,0,'70465');
UPDATE `creature_addon` SET `auras`='70465' WHERE `guid` IN (802369,802377,802380,802384,802421,802428);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37716,37718);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37716,5,20,0,0,0),
(37718,5,20,0,0,0);
