-- Gilneas, Tempest's Reach, the mines, the coast and the Blackwald (phase 186): the rats and strand crabs
-- roam round their spots; the mine spiders keep closer. A strand crab moves to the middle of its stretch of
-- beach, and a squirrel and three skunks are added in the Blackwald. Needs a restart.
-- @touched: creature 802366,802418,802546,802556,802560,802584,802597,802604,802611,802617,802648,802550,802562,802567,802572,802579,802626,802532,802541,802544,300000229,300000230,300000231,300000232; creature_addon 300000229,300000230,300000231,300000232

-- Rat 4075
UPDATE `creature` SET `MovementType`=1, `wander_distance`=4 WHERE `id`=4075 AND `guid` IN (802366,802418,802546,802556,802560,802584,802597,802604,802611,802617,802648);
-- Spider 14881, the mines
UPDATE `creature` SET `MovementType`=1, `wander_distance`=4 WHERE `id`=14881 AND `guid` IN (802550,802562,802567,802572,802579,802626);
-- Strand Crab 6827
UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=6827 AND `guid` IN (802532,802541,802544);
UPDATE `creature` SET `position_x`=-1487.797, `position_y`=893.3847, `position_z`=1.1705 WHERE `id`=6827 AND `guid`=802532;

-- new spots: Squirrel 1412, Skunk 17467
DELETE FROM `creature` WHERE `guid` BETWEEN 300000229 AND 300000232;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000229,1412,654,4714,4730,'0',0,186,0,-1,0,0,-2085.4468,1550.0635,-51.1263,4.69,7200,13,0,0,0,1,0,0,0,0,0,'',0),
(300000230,17467,654,4714,4730,'0',0,186,0,-1,0,0,-2210.6787,1633.1456,-39.1025,0.636,7200,13,0,0,0,1,0,0,0,0,0,'',0),
(300000231,17467,654,4714,4730,'0',0,186,0,-1,0,0,-2083.5166,1482.8627,-60.3743,5.628,7200,13,0,0,0,1,0,0,0,0,0,'',0),
(300000232,17467,654,4714,4730,'0',0,186,0,-1,0,0,-2011.3457,1443.3291,-52.8353,1.66,7200,13,0,0,0,1,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000229 AND 300000232;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000229,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000230,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000231,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000232,0,0,0,0,0,1,0,0,0,0,0,0,'');
