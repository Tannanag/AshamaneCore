-- Gilneas: Vengeance or Survival 24903 - King Genn Greymane kneeling over Liam's body.
-- Liam and the fallen militia and worgen round him lie dead; one worgen burns.
-- npc_Prince is a Lost Isles script, not Liam's. Needs a worldserver restart.

UPDATE `creature_template` SET `minlevel`=5,`maxlevel`=20 WHERE `entry`=38539;
UPDATE `creature_template` SET `ScriptName`='' WHERE `entry`=38614;

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38539,38614,39016,39017);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38539,5,20,0,0,0),
(38614,5,20,0,0,0),
(39016,5,20,0,0,0),
(39017,5,20,0,0,0);

-- 29266 Permanent Feign Death, 31261 Permanent Feign Death (Root), 72660 Burning Pirates
UPDATE `creature_addon` SET `auras`='29266' WHERE `guid`=802857;
UPDATE `creature_addon` SET `auras`='31261' WHERE `guid` IN
(802856,802862,802867,802876,802917,802929,802964,802976,
 802865,802869,802873,802914,802916,802927,803097,803130);
DELETE FROM `creature_addon` WHERE `guid` IN (300000239,300000240);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000239,0,0,0,0,0,1,0,0,0,0,0,0,'31261'),
(300000240,0,0,0,0,0,1,0,0,0,0,0,0,'31261');
UPDATE `creature_addon` SET `auras`='31261 72660' WHERE `guid` IN (802866,802982);
