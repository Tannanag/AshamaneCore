-- Gilneas, Duskhaven square in phase 182: Liam and the watchmen against the Forsaken Invaders.
-- @touched: creature_template 34511,36211,36140; creature,creature_addon 34511 (13 kept, 28 gone, 300000209-300000210)
-- creature_addon and the template changes need a worldserver restart.

-- Invaders go for players who come near; the watchmen stand their posts.
UPDATE `creature_template` SET `flags_extra`=`flags_extra`&~2 WHERE `entry`=34511;
UPDATE `creature_template` SET `InhabitType`=`InhabitType`|8 WHERE `entry`=36211;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_duskhaven_prince_liam' WHERE `entry`=36140;

SET @gone := '801341,801342,801343,801344,801346,801347,801350,801352,801399,801402,801405,801409,801410,801412,801413,801414,801416,801420,801421,801423,801424,801426,801434,801407,801418,801419,801427,801428';
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`,@gone);
DELETE FROM `creature` WHERE `id`=34511 AND FIND_IN_SET(`guid`,@gone);

UPDATE `creature` SET `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `id`=34511;

-- Standing invaders, sword ready.
SET @standers := '801370,801373,801376,801377,801378,801380,801383,801385,801394,801408,300000209,300000210';
DELETE FROM `creature` WHERE `guid` IN (300000209,300000210);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000209,34511,654,4714,4786,'0',0,182,0,-1,0,0,-2019.17,2207.61,34.18,0.785,30,0,0,0,0,0,0,0,0,0,0,'',0),
(300000210,34511,654,4714,4786,'0',0,182,0,-1,0,0,-1981.17,2210.06,31.20,1.047,30,0,0,0,0,0,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` IN (300000209,300000210);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000209,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000210,0,0,0,0,0,1,0,0,0,0,0,0,'');
UPDATE `creature_addon` SET `emote`=333 WHERE FIND_IN_SET(`guid`,@standers);

-- Runners: each waits where it appears, then runs into the square.
UPDATE `creature` SET `ScriptName`='npc_forsaken_invader_runner', `orientation`=0.442 WHERE `guid`=801393;
UPDATE `creature` SET `ScriptName`='npc_forsaken_invader_runner', `position_x`=-2037.42, `position_y`=2414.78, `position_z`=14.12, `orientation`=5.742 WHERE `guid`=801398;
UPDATE `creature` SET `ScriptName`='npc_forsaken_invader_runner', `position_x`=-2032.93, `position_y`=2391.50, `position_z`=17.79, `orientation`=5.341 WHERE `guid`=801406;
UPDATE `creature_addon` SET `emote`=0 WHERE `guid` IN (801393,801398,801406);
