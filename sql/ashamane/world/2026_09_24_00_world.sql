-- Gilneas City, Greymane Court, phase 172: Loren the Fence 44464 and Sergeant Cleese 44455
-- hold their weapons ready one-handed, Myriam Spellwaker 44465 two-handed.
-- Needs a restart (creature_addon).
-- @touched: creature_addon 20556968,20556983,20556971

DELETE FROM `creature_addon` WHERE `guid` IN (20556968,20556983,20556971);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556968,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556983,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556971,0,0,0,0,0,1,0,425,0,0,0,0,NULL);
