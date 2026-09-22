-- Gilneas City, Military District: Captain Broderick 50371 exists only in phase 170 and
-- holds his sword ready (emote 333); the default-phase copy at the same spot goes.
-- Needs a restart (creature_addon has no reload).
-- @touched: creature 210115267; creature_addon 20556528

DELETE FROM `creature` WHERE `guid`=210115267;

DELETE FROM `creature_addon` WHERE `guid`=20556528;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556528,0,0,0,0,0,1,0,333,0,0,0,0,NULL);
