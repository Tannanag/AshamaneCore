-- Gilneas, the fields east of Tempest's Reach (phase 186): the wild horses roam about 4 yd round their spots, and two
-- horses walk a 36 yd line together on the slope at (-1703, 1011), one 6 yd behind the other, pausing 24 s at
-- each end. Scale 37785 to 5-20. Needs a restart.
-- @touched: creature 802423,802424,802448,802451,802452,802453,802454,802455,802456,802457,802458,802459,300000233,300000234; creature_addon 300000233,300000234; waypoint_data 3000002330; creature_formations 300000233,300000234; creature_template_scaling 37785

UPDATE `creature` SET `MovementType`=1, `wander_distance`=4 WHERE `id`=37785 AND `guid` IN (802423,802424,802448,802451,802452,802453,802454,802455,802456,802457,802458,802459);

DELETE FROM `creature` WHERE `guid` IN (300000233,300000234);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000233,37785,654,4714,4788,'0',0,186,0,-1,0,0,-1702.8837,1010.875,57.888416,0.699,7200,0,0,0,0,2,0,0,0,0,0,'',0),
(300000234,37785,654,4714,4788,'0',0,186,0,-1,0,0,-1707.5345,1006.96576,59.524117,0.699,7200,0,0,0,0,0,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` IN (300000233,300000234);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000233,3000002330,0,0,0,0,1,0,0,0,0,0,0,''),
(300000234,0,0,0,0,0,1,0,0,0,0,0,0,'');

DELETE FROM `waypoint_data` WHERE `id`=3000002330;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(3000002330,1,-1702.8837,1010.875,57.888416,0,24000,0,0,100,0),
(3000002330,2,-1730.5817,987.59204,66.575905,0,24000,0,0,100,0);

-- groupAI 515: without 512 the follower never moves. Angle 0 = straight behind the leader.
DELETE FROM `creature_formations` WHERE `memberGUID` IN (300000233,300000234);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(300000233,300000233,0,0,515,0,0),
(300000233,300000234,6,0,515,0,0);

DELETE FROM `creature_template_scaling` WHERE `Entry`=37785;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37785,5,20,0,0,0);
