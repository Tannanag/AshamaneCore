-- Gilneas, Stormglen (phase 186): six Duskhaven Survivors talk, two walk their routes out and back,
-- Myriam Spellwaker opens her gossip and keeps Arcane Intellect up, the Forge and Anvil stand by the
-- smithy, and the townsfolk scale within 5-20. Needs a restart.
-- @touched: creature,creature_addon 802136,802145,802147,802149,802153,802158,802167,802173; waypoint_data 8021670,8021730; creature_template 37815,38792,38793,38794,38795,38797,38798,38799,43558,68993; smart_scripts 38794; gameobject 300000006,300000007; creature_template_scaling 37102,37499,37815,38792,38793,38794,38795,38796,38797,38798,38799,43558,50570,68993

UPDATE `creature_addon` SET `emote`=378 WHERE `guid` IN (802136,802145,802147,802149,802153,802158);

UPDATE `creature` SET `position_x`=-2474.69, `position_y`=1504.38, `position_z`=16.60, `orientation`=1.5725, `MovementType`=2, `wander_distance`=0 WHERE `guid`=802167 AND `id`=37499;
UPDATE `creature` SET `position_x`=-2441.92, `position_y`=1518.69, `position_z`=16.79, `orientation`=0.0953, `MovementType`=2, `wander_distance`=0 WHERE `guid`=802173 AND `id`=37499;
DELETE FROM `creature_addon` WHERE `guid` IN (802167,802173);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(802167,8021670,0,0,0,0,1,0,0,0,0,0,0,''),
(802173,8021730,0,0,0,0,1,0,0,0,0,0,0,'');

DELETE FROM `waypoint_data` WHERE `id` IN (8021670,8021730);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8021670,1,-2474.69,1504.38,16.60,0,0,0,0,100,0),
(8021670,2,-2474.72,1522.80,16.59,0,0,0,0,100,0),
(8021670,3,-2475.07,1549.61,16.53,0,0,0,0,100,0),
(8021670,4,-2475.03,1569.53,16.47,0,0,0,0,100,0),
(8021670,5,-2475.07,1549.61,16.53,0,0,0,0,100,0),
(8021670,6,-2474.72,1522.80,16.59,0,0,0,0,100,0),
(8021730,1,-2441.92,1518.69,16.79,0,0,0,0,100,0),
(8021730,2,-2429.56,1519.87,16.46,0,0,0,0,100,0),
(8021730,3,-2402.61,1519.83,9.71,0,0,0,0,100,0),
(8021730,4,-2372.52,1512.45,3.86,0,0,0,0,100,0),
(8021730,5,-2402.61,1519.83,9.71,0,0,0,0,100,0),
(8021730,6,-2429.56,1519.87,16.46,0,0,0,0,100,0);

-- Myriam: Arcane Intellect lasts 30 minutes, so she recasts it on herself
UPDATE `creature_template` SET `gossip_menu_id`=10837, `AIName`='SmartAI' WHERE `entry`=38794;
DELETE FROM `smart_scripts` WHERE `entryorguid`=38794 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(38794,0,0,0,1,0,100,0,1000,1000,1800000,1800000,0,'',11,13326,2,0,0,0,0,1,0,0,0,0,0,0,0,'Myriam Spellwaker - OOC - Cast Arcane Intellect on self');

DELETE FROM `gameobject` WHERE `guid` IN (300000006,300000007);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000006,205009,654,4714,4731,'0',0,186,0,-1,-2437.6008,1563.3906,16.8029,3.57756,0,0,-0.9763355,0.21626133,120,255,1,0,'',0),
(300000007,205005,654,4714,4731,'0',0,186,0,-1,-2435.3298,1548.5608,16.7948,3.014213,0,0,0.9979725,0.06364676,120,255,1,0,'',0);

UPDATE `creature_template` SET `minlevel`=5, `maxlevel`=20 WHERE `entry` IN (37815,38792,38793,38794,38795,38797,38798,38799,43558,68993);
DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37102,37499,37815,38792,38793,38794,38795,38796,38797,38798,38799,43558,50570,68993);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37102,5,20,0,0,0),
(37499,5,20,0,0,0),
(37815,5,20,0,0,0),
(38792,5,20,0,0,0),
(38793,5,20,0,0,0),
(38794,5,20,0,0,0),
(38795,5,20,0,0,0),
(38796,5,20,0,0,0),
(38797,5,20,0,0,0),
(38798,5,20,0,0,0),
(38799,5,20,0,0,0),
(43558,5,20,0,0,0),
(50570,5,20,0,0,0),
(68993,5,20,0,0,0);
