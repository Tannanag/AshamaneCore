-- Duskhaven crow clusters: one Gilnean Crow 50260 per spot and one Crow Scatter Trap 207417 per
-- cluster. The clusters at (-1968, 2325), (-1921, 2403) and (-1835, 2288) are 181 only, the ones
-- at (-1847, 2323) and (-1842, 2491) 182 only; the nine crows at (-2154, 2227) in 183 get their
-- trap and come back 35 s after scattering like the rest.
-- Needs a restart.
-- @touched: gameobject 51003236,51003237,51003242,51003391; creature 50260 (Duskhaven clusters); creature_addon (deleted crows)

-- traps
DELETE FROM `gameobject` WHERE `guid` IN (51003236,51003242) AND `id`=207417;
UPDATE `gameobject` SET `PhaseId`=181, `PhaseGroup`=0 WHERE `guid`=51003237 AND `id`=207417;
DELETE FROM `gameobject` WHERE `guid`=51003391;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `isActive`, `VerifiedBuild`) VALUES
(51003391, 207417, 654, 4714, 4807, '0', 0, 183, 0, -1, -2154.03, 2226.64, 19.11, 0, 0, 0, 0, 1, 30, 255, 1, 0, 0);

-- crows: the extra copies stacked on each spot, and the 182 copies of the 181 clusters
SET @gone := '801326,801327,801328,801329,801330,804935,804936,804937,804938,804939,804930,804931,804932,804933,804934,801285,801286,801287,801288,801289,801321,801322,801323,801324,801325,804920,804921,804922,804923,804924,804925,804926,804927,804928,804929,801429,801430,801431,801432,801433,801685,801687,801688,801689,801692,801870,801871,801872,801873,801874,801875,801876,801877,801878,801946,801947,801948,801949,801950,801951,801952,801953,801954';
DELETE FROM `creature` WHERE `id`=50260 AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

UPDATE `creature` SET `spawntimesecs`=35 WHERE `id`=50260 AND `guid` IN (801841,801842,801843,801844,801845,801846,801847,801848,801850);
