-- Gilneas City, Military District, phase 170: the Bloodfang Worgen 35118 outside the
-- trainers' courtyard are 22, not 34 — 18 on the plaza and its ramps, 4 on the roofs.
-- Sixteen plaza spawns stand on their own points and run to the nearest Gilnean Royal
-- Guard 35232 on spawn; two by the north end roam, as do the two on the prison roof
-- and the roof above the courtyard; the two far-roof spawns that run and jump onto
-- the prison stand on their points for now.
-- Needs a restart (creature rows).
-- @touched: creature 20556473,20556545,20556603,20556543,20556542,20556614,20556616,20556551,20556615,20556476,20556519,20556618,20556550,20556549,20556617,20556535,20556532,20556538,20556533,20556468,20556613,20556612,20556472,20556475,20556477,20556479,20556484,20556486,20556490,20556518,20556521,20556522,20556604,20556611; creature_addon 20556472,20556475,20556477,20556479,20556484,20556486,20556490,20556518,20556521,20556522,20556604,20556611; smart_scripts -20556473,-20556545,-20556603,-20556543,-20556542,-20556614,-20556616,-20556551,-20556615,-20556476,-20556519,-20556618,-20556550,-20556549,-20556617,-20556535

UPDATE `creature` SET `position_x`=-1700.72, `position_y`=1377.52, `position_z`=23.08, `orientation`=4.626, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556473;
UPDATE `creature` SET `position_x`=-1715.03, `position_y`=1413.74, `position_z`=21.75, `orientation`=5.414, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556545;
UPDATE `creature` SET `position_x`=-1729.31, `position_y`=1399.48, `position_z`=21.75, `orientation`=0.000, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556603;
UPDATE `creature` SET `position_x`=-1723.53, `position_y`=1395.21, `position_z`=21.75, `orientation`=3.012, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556543;
UPDATE `creature` SET `position_x`=-1711.14, `position_y`=1439.43, `position_z`=21.75, `orientation`=2.393, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556542;
UPDATE `creature` SET `position_x`=-1767.92, `position_y`=1431.73, `position_z`=20.06, `orientation`=1.520, `wander_distance`=7, `MovementType`=1 WHERE `guid`=20556532;
UPDATE `creature` SET `position_x`=-1769.38, `position_y`=1443.50, `position_z`=20.01, `orientation`=1.504, `wander_distance`=10, `MovementType`=1 WHERE `guid`=20556538;
UPDATE `creature` SET `position_x`=-1696.25, `position_y`=1370.39, `position_z`=23.10, `orientation`=3.663, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556614;
UPDATE `creature` SET `position_x`=-1739.83, `position_y`=1378.42, `position_z`=20.05, `orientation`=0.746, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556616;
UPDATE `creature` SET `position_x`=-1721.27, `position_y`=1391.68, `position_z`=21.75, `orientation`=1.124, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556551;
UPDATE `creature` SET `position_x`=-1723.08, `position_y`=1354.24, `position_z`=19.91, `orientation`=3.135, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556615;
UPDATE `creature` SET `position_x`=-1683.65, `position_y`=1401.74, `position_z`=21.75, `orientation`=0.423, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556476;
UPDATE `creature` SET `position_x`=-1742.91, `position_y`=1420.76, `position_z`=23.07, `orientation`=4.955, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556519;
UPDATE `creature` SET `position_x`=-1733.30, `position_y`=1417.55, `position_z`=21.75, `orientation`=4.676, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556618;
UPDATE `creature` SET `position_x`=-1682.04, `position_y`=1414.96, `position_z`=21.75, `orientation`=5.599, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556550;
UPDATE `creature` SET `position_x`=-1705.10, `position_y`=1426.18, `position_z`=21.67, `orientation`=1.894, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556549;
UPDATE `creature` SET `position_x`=-1693.44, `position_y`=1387.39, `position_z`=21.75, `orientation`=0.061, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556617;
UPDATE `creature` SET `position_x`=-1763.91, `position_y`=1398.49, `position_z`=20.05, `orientation`=3.629, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556535;
UPDATE `creature` SET `position_x`=-1748.64, `position_y`=1428.14, `position_z`=52.74, `orientation`=4.339, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556533;
UPDATE `creature` SET `position_x`=-1747.24, `position_y`=1489.73, `position_z`=56.73, `orientation`=4.713, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556613;
UPDATE `creature` SET `position_x`=-1795.49, `position_y`=1465.70, `position_z`=56.33, `orientation`=0.044, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556612;
UPDATE `creature` SET `position_x`=-1677.95, `position_y`=1388.84, `position_z`=52.29, `orientation`=5.923, `wander_distance`=15, `MovementType`=1 WHERE `guid`=20556468;

DELETE FROM `creature_addon` WHERE `guid` IN (20556472,20556475,20556477,20556479,20556484,20556486,20556490,20556518,20556521,20556522,20556604,20556611);
DELETE FROM `creature` WHERE `guid` IN (20556472,20556475,20556477,20556479,20556484,20556486,20556490,20556518,20556521,20556522,20556604,20556611);

-- each plaza spawn keeps the entry's script and adds the run to the nearest guard
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (-20556473,-20556545,-20556603,-20556543,-20556542,-20556614,-20556616,-20556551,-20556615,-20556476,-20556519,-20556618,-20556550,-20556549,-20556617,-20556535);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT g.`guid`, 0, s.`id`, s.`link`, s.`event_type`, s.`event_phase_mask`, s.`event_chance`, s.`event_flags`, s.`event_param1`, s.`event_param2`, s.`event_param3`, s.`event_param4`, s.`action_type`, s.`action_param1`, s.`action_param2`, s.`action_param3`, s.`action_param4`, s.`action_param5`, s.`action_param6`, s.`target_type`, s.`target_param1`, s.`target_param2`, s.`target_param3`, s.`target_x`, s.`target_y`, s.`target_z`, s.`target_o`, s.`comment`
FROM `smart_scripts` s JOIN (SELECT -20556473 AS `guid` UNION ALL SELECT -20556545 UNION ALL SELECT -20556603 UNION ALL SELECT -20556543 UNION ALL SELECT -20556542 UNION ALL SELECT -20556614 UNION ALL SELECT -20556616 UNION ALL SELECT -20556551 UNION ALL SELECT -20556615 UNION ALL SELECT -20556476 UNION ALL SELECT -20556519 UNION ALL SELECT -20556618 UNION ALL SELECT -20556550 UNION ALL SELECT -20556549 UNION ALL SELECT -20556617 UNION ALL SELECT -20556535) g
WHERE s.`entryorguid`=35118 AND s.`source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT g.`guid`, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35232, 40, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack the closest Gilnean Royal Guard'
FROM (SELECT -20556473 AS `guid` UNION ALL SELECT -20556545 UNION ALL SELECT -20556603 UNION ALL SELECT -20556543 UNION ALL SELECT -20556542 UNION ALL SELECT -20556614 UNION ALL SELECT -20556616 UNION ALL SELECT -20556551 UNION ALL SELECT -20556615 UNION ALL SELECT -20556476 UNION ALL SELECT -20556519 UNION ALL SELECT -20556618 UNION ALL SELECT -20556550 UNION ALL SELECT -20556549 UNION ALL SELECT -20556617 UNION ALL SELECT -20556535) g;
