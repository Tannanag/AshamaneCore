-- Gilneas: three Earthroot herb nodes round the Forsaken camp and the Livery Outpost, phase 186
DELETE FROM `gameobject` WHERE `guid` BETWEEN 300000111 AND 300000113;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000111,1619,654,4714,4842,'0',0,186,0,-1,-1351.27,1143.43,37.0834,0,0,0,0,1,600,100,1,0,'',0),
(300000112,1619,654,4714,4734,'0',0,186,0,-1,-1239.73,1213.75,32.7868,0,0,0,0,1,600,100,1,0,'',0),
(300000113,1619,654,4714,4732,'0',0,186,0,-1,-1178.92,960.226,48.2908,0,0,0,0,1,600,100,1,0,'',0);
