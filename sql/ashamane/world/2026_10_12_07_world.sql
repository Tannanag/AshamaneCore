-- Gilneas, They Have Allies, But So Do We 24681: the Towering Ancients
-- The DELETEs let the updater re-run this file. creature_addon and AIName need a worldserver restart.

-- The ancient missing from the northeast of the Headlands
DELETE FROM `creature` WHERE `guid`=300000685;
DELETE FROM `creature_addon` WHERE `guid`=300000685;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000685,37914,654,4714,4725,'0',0,189,0,-1,0,0,-1009.8983,2455.6997,56.14,1.049,7200,0,0,0,0,0,0,0,0,0,0,'',0);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000685,0,0,0,0,0,1,0,0,0,0,0,0,'');

-- The one that walks, out and back along the road above the harbor at walking pace.
-- unit_flags 512 (immune to NPCs): it never fights and the orcs leave it alone.
UPDATE `creature` SET `position_x`=-1268.62, `position_y`=2244.60, `position_z`=27.152, `orientation`=3.031, `MovementType`=2, `unit_flags`=512 WHERE `guid`=804193;
UPDATE `creature_addon` SET `path_id`=8041930 WHERE `guid`=804193;
DELETE FROM `waypoint_data` WHERE `id`=8041930;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8041930,1,-1290.393,2247.035,28.663,0,0,0,0,100,0),
(8041930,2,-1332.392,2247.281,31.145,0,0,0,0,100,0),
(8041930,3,-1354.413,2243.882,33.184,0,0,0,0,100,0),
(8041930,4,-1380.375,2234.438,31.181,0,0,0,0,100,0),
(8041930,5,-1354.413,2243.882,33.184,0,0,0,0,100,0),
(8041930,6,-1332.392,2247.281,31.145,0,0,0,0,100,0),
(8041930,7,-1290.393,2247.035,28.663,0,0,0,0,100,0),
(8041930,8,-1268.620,2244.601,27.152,0,0,0,0,100,0);

-- The posts stand their ground: no chasing. Every 1-2.5 s out of combat each one takes on the
-- nearest Orc Raider or Riding War Wolf within its reach, and Smashes its foe every 8.5-14 s.
-- The walker's guid rows replace the entry's, so it never picks a fight.
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=37914;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (37914,-804193);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37914,0,0,0,37,0,100,0,0,0,0,0,0,'',21,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Towering Ancient - On AI init - Disallow combat movement'),
(37914,0,1,0,1,0,100,0,1000,2500,1000,2500,0,'',49,0,0,0,0,0,0,19,37916,1,0,0,0,0,0,'Towering Ancient - OOC - Attack the nearest Orc Raider in reach'),
(37914,0,2,0,1,0,100,0,1500,3000,1000,2500,0,'',49,0,0,0,0,0,0,19,37939,1,0,0,0,0,0,'Towering Ancient - OOC - Attack the nearest Riding War Wolf in reach'),
(37914,0,3,0,0,0,100,0,2000,6000,8500,14000,0,'',11,70716,0,0,0,0,0,2,0,0,0,0,0,0,0,'Towering Ancient - In combat - Cast Smash on victim'),
(-804193,0,0,0,37,0,100,0,0,0,0,0,0,'',8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Towering Ancient (walker) - On AI init - Set passive'),
(-804193,0,1,0,11,0,100,0,0,0,0,0,0,'',8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Towering Ancient (walker) - On respawn - Set passive');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37914;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37914,5,20,0,0,0);
