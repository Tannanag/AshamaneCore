-- Gilneas, Alas, Gilneas! 14467. The reward spell 69257 plays the music and activates the telescope
-- beside King Genn Greymane, whose camera plays cinematic 167. The telescope was not spawned, its
-- camera pointed at 247 (a camera id, not a cinematic), and without a conditions row the spell used
-- whatever GO stood nearest the player. Needs a worldserver restart (template, spawn, cache_id).
-- @touched: gameobject_template 197338; gameobject 51003449; conditions 13/2/69257

UPDATE `gameobject_template` SET `name`='Telescope', `Data1`=167 WHERE `entry`=197338;

DELETE FROM `gameobject` WHERE `guid`=51003449;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`VerifiedBuild`) VALUES
(51003449,197338,654,0,0,'0',0,0,432,-1,-1513.4045,2606.644,203.49522,0.18344651,0,0,0.091594696,0.9957964,120,255,1,0,0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=69257;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,2,69257,0,0,31,0,5,197338,0,0,0,0,'','Gilneas Test Telescope targets Telescope');

UPDATE `version` SET `cache_id`=`cache_id`+1;
