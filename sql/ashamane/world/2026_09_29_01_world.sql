-- Gilneas, Grandma's Lost It Alright 14399: the Linen-Wrapped Book 196473 among the Forsaken
-- Scouts in phase 183, usable only with the quest and back 1 s after it is looted. A slain
-- scout is back after 5 min; five food and junk rows Wowhead does not list are gone.
-- Needs a restart.
-- @touched: gameobject 300000001; gameobject_template_addon 196473; creature 801892,801894,801895,801900,801905; creature_loot_template 36671

DELETE FROM `gameobject` WHERE `guid`=300000001;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000001,196473,654,4714,4806,'0',0,183,0,-1,-2156.56,2371.47,10.88,1.658,0,0,0.737277,0.675591,1,255,1,0,'',0);

UPDATE `gameobject_template_addon` SET `flags`=2097156 WHERE `entry`=196473;

UPDATE `creature` SET `spawntimesecs`=300 WHERE `id`=36671 AND `guid` IN (801892,801894,801895,801900,801905);

DELETE FROM `creature_loot_template` WHERE `Entry`=36671 AND `Item` IN (2070,4536,4540,5363,6150);
