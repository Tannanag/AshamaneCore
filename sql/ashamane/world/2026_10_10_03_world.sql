-- Gilneas: The Battle for Gilneas City 24904 - Emberstone (phase 187). Lorna Crowley on the steps with her
-- rifle (npc_gilneas_battle_lorna: the line to players who come near, Shoot in a fight), six Freed Emberstone
-- Villagers and three Emberstone Cannons the player can ride while the quest is in the log.
-- Needs the rebuilt worldserver and a restart (creature_addon, ScriptName).

-- Lorna Crowley
UPDATE `creature` SET `position_x`=-1590.55,`position_y`=1316.13,`position_z`=26.39,`orientation`=3.227,`spawntimesecs`=300,`wander_distance`=0,`MovementType`=0 WHERE `guid`=802754 AND `id`=38426;
DELETE FROM `creature_addon` WHERE `guid`=802754;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(802754,0,0,0,0,0,2,0,385,0,0,0,0,'');
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_battle_lorna' WHERE `entry`=38426;

DELETE FROM `creature_text` WHERE `CreatureID`=38426;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(38426,0,0,'The villagers were thankful to have Emberstone back.  They brought us a little something to help against the Forsaken!',12,0,100,0,0,19684,38322,0,'Lorna Crowley - Emberstone');

-- Villagers and cannons
DELETE FROM `creature` WHERE `guid` BETWEEN 300000608 AND 300000616;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000608 AND 300000616;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000608,38425,654,0,0,'0',0,187,0,-1,0,0,-1580.93,1314.02,32.45,3.162,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000609,38425,654,0,0,'0',0,187,0,-1,0,0,-1580.03,1316.75,33.11,3.493,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000610,38425,654,0,0,'0',0,187,0,-1,0,0,-1581.16,1320.52,32.61,3.214,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000611,38425,654,0,0,'0',0,187,0,-1,0,0,-1620.35,1313.98,19.75,3.298,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000612,38425,654,0,0,'0',0,187,0,-1,0,0,-1635.49,1313.47,19.68,3.674,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000613,38425,654,0,0,'0',0,187,0,-1,0,0,-1634.85,1304.13,19.66,3.035,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000614,38424,654,0,0,'0',0,187,0,-1,0,0,-1623.03,1315.43,20.09,3.284,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000615,38424,654,0,0,'0',0,187,0,-1,0,0,-1636.74,1301.91,19.75,3.020,300,0,0,0,0,0,0,0,0,0,0,'',0),
(300000616,38424,654,0,0,'0',0,187,0,-1,0,0,-1638.95,1313.54,20.38,3.385,300,0,0,0,0,0,0,0,0,0,0,'',0);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000608,0,0,0,0,0,1,0,27,0,0,0,0,''),
(300000609,0,0,0,0,0,1,0,27,0,0,0,0,''),
(300000610,0,0,0,0,0,1,0,27,0,0,0,0,''),
(300000611,0,0,0,0,0,1,0,27,0,0,0,0,''),
(300000612,0,0,0,0,0,1,0,27,0,0,0,0,''),
(300000613,0,0,0,0,0,1,0,27,0,0,0,0,'');

-- Cannon: ride on click (was the impact spell), clickable (Not Selectable blocks the click), only with 24904 in the log.
-- spell1 72013 Emberstone Cannon is already on the vehicle bar.
UPDATE `creature_template` SET `unit_flags`=0 WHERE `entry`=38424;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=38424;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(38424,43671,1,0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=38424;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,38424,43671,0,0,9,0,24904,0,0,0,0,0,'','Emberstone Cannon - ride with The Battle for Gilneas City taken');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38424,38425,38426);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38424,5,20,0,0,0),
(38425,5,20,0,0,0),
(38426,5,20,0,0,0);
