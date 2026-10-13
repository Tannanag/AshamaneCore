-- Gilneas, Endgame 26706: Korm Bonegrind and the Incendiary Explosives on the Orc Gunship 203428 (map 749 = offsets on the ship)
-- Lorna brings Korm aboard as she plants the explosives; the explosives ride the ship in phase 166 (nobody's) until then.
-- Needs the rebuilt worldserver and a restart.

-- Korm is summoned each run; his static row stood on map 0 with ship offsets
DELETE FROM `creature` WHERE `id`=43567 AND `guid`=804845;
DELETE FROM `creature_addon` WHERE `guid`=804845;

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_endgame_korm' WHERE `entry`=43567;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 300000137 AND 300000139;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000137,204458,749,0,0,'0',0,166,0,-1,53.68,-2.19,10.45,0,0,0,0,1,300,255,1,0,'',0),
(300000138,204458,749,0,0,'0',0,166,0,-1,53.64,-0.01,10.45,0,0,0,0,1,300,255,1,0,'',0),
(300000139,204458,749,0,0,'0',0,166,0,-1,53.11,2.13,10.44,0,0,0,0,1,300,255,1,0,'',0);

DELETE FROM `creature_template_scaling` WHERE `Entry`=43567;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(43567,5,20,0,0,0);
