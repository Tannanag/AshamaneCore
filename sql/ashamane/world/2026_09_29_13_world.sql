-- Gilneas, Lorna Crowley 51409 on the roof of the manor and Exodus stagecoaches holds her gun
-- (15460, ranged slot) drawn. She is summoned by the coach scripts, so this is the template addon.
-- Needs a restart.
-- @touched: creature_template_addon 51409

DELETE FROM `creature_template_addon` WHERE `entry`=51409;
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(51409,0,0,0,0,0,2,0,0,0,0,0,0,NULL);
