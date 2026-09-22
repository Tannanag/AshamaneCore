-- Gilneas City, Military District, phase 170: the eleven Gilnean Royal Guards 35232
-- of the plaza stand on their exact posts, sword ready (emote 333) until a Bloodfang
-- engages them; one that guarded the fight spot instead of its post moves 12 yd, and
-- one that roamed stands still. Genn's nine escorts already match.
-- Needs a restart (creature_addon has no reload).
-- @touched: creature 20556470,20556474,20556478,20556482,20556487,20556497,20556516,20556524,20556525; creature_addon 20556470,20556474,20556478,20556480,20556482,20556487,20556497,20556516,20556524,20556525,20556529

UPDATE `creature` SET `position_x`=-1715.44, `position_y`=1359.48, `position_z`=19.75, `orientation`=5.219 WHERE `guid`=20556470;
UPDATE `creature` SET `position_x`=-1703.11, `position_y`=1386.45, `position_z`=21.67, `orientation`=4.869 WHERE `guid`=20556474;
UPDATE `creature` SET `position_x`=-1685.68, `position_y`=1409.21, `position_z`=21.67, `orientation`=4.643 WHERE `guid`=20556478;
UPDATE `creature` SET `position_x`=-1729.36, `position_y`=1385.13, `position_z`=20.04, `orientation`=0.611 WHERE `guid`=20556482;
UPDATE `creature` SET `position_x`=-1737.24, `position_y`=1392.14, `position_z`=19.89, `orientation`=0.923 WHERE `guid`=20556487;
UPDATE `creature` SET `position_x`=-1719.90, `position_y`=1403.85, `position_z`=21.67, `orientation`=1.466 WHERE `guid`=20556497;
UPDATE `creature` SET `position_x`=-1758.22, `position_y`=1394.63, `position_z`=19.79, `orientation`=5.114 WHERE `guid`=20556516;
UPDATE `creature` SET `position_x`=-1737.06, `position_y`=1417.88, `position_z`=22.08, `orientation`=2.587 WHERE `guid`=20556524;
UPDATE `creature` SET `position_x`=-1699.23, `position_y`=1425.92, `position_z`=21.67, `orientation`=3.169, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556525;

DELETE FROM `creature_addon` WHERE `guid` IN (20556470,20556474,20556478,20556480,20556482,20556487,20556497,20556516,20556524,20556525,20556529);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556470,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556474,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556478,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556480,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556482,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556487,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556497,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556516,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556524,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556525,0,0,0,0,0,1,0,333,0,0,0,0,NULL),
(20556529,0,0,0,0,0,1,0,333,0,0,0,0,NULL);
