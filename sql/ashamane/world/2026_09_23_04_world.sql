-- Gilneas City, Military District in phase 172: the guards at the bridge hold their swords ready.
-- Needs the rebuilt worldserver (the guards no longer shoot) and a restart (creature_addon).
-- @touched: creature_addon 20556822,20556830,20556839,20556844,20556851,20556859,20556864,20556887

DELETE FROM `creature_addon` WHERE `guid` IN (20556822,20556830,20556839,20556844,20556851,20556859,20556864,20556887);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556822,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556830,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556839,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556844,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556851,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556859,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556864,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20556887,0,0,0,0,0,1,0,333,0,0,0,0,'');
