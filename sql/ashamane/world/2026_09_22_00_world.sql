-- Gilneas City, the Military District: the closed Cellar Door 195621 down to Josiah
-- Avery stands in phase 170; the open 195430 takes its place from 171.
-- @touched: gameobject 20406565

DELETE FROM `gameobject` WHERE `guid`=20406565;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `isActive`, `VerifiedBuild`) VALUES
(20406565, 195621, 654, 4755, 4756, '0', 0, 170, 0, -1, -1790.0295, 1435.5295, 21.7358, 1.6681682, -0.01063776, 0.013834953, 0.7405329, 0.67179346, 120, 255, 1, 0, 25549);
