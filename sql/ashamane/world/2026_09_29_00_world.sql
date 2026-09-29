-- Gilneas, The Hungry Ettin 14416: the trigger by Lorna Crowley that brings the horses in stands
-- in phases 181-183 (PhaseGroup 431); the one in PhaseGroup 372 (169-178) is left plain.
-- Needs a restart.
-- @touched: creature,creature_addon 801395,801826

UPDATE `creature` SET `ScriptName`='' WHERE `guid`=801395 AND `id`=35374;

DELETE FROM `creature` WHERE `guid`=801826;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(801826,35374,654,4714,4714,'0',0,0,431,-1,0,0,-2055.58,2257.02,22.6585,0,7200,0,0,0,0,0,0,0,0,0,0,'npc_gilneas_mountain_horse_trigger',0);
DELETE FROM `creature_addon` WHERE `guid`=801826;
