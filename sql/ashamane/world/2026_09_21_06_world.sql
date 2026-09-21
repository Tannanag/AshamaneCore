-- Gilneas City, Military District, phase 170: the Bloodfang Worgen 35118 of the
-- trainers' courtyard are 8, not 9. Three roam a 5 yd patch each, out of the
-- trainers' reach; five spawn at their own points around the courtyard and run to
-- their trainer on spawn (four to Sergeant Cleese 35839, one to Myriam Spellwaker
-- 35872) instead of standing where the fight happens to be, so the spar starts on
-- every load and after every kill.
-- Needs a restart (creature rows).
-- @touched: creature 20556454,20556619,20556446,20556458,20556460,20556445,20556444,20556457,20556462; creature_addon 20556462; smart_scripts -20556454,-20556619,-20556446,-20556458,-20556460

-- the five spar spawns
UPDATE `creature` SET `position_x`=-1679.98, `position_y`=1336.99, `position_z`=15.22, `orientation`=2.537, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556454;
UPDATE `creature` SET `position_x`=-1682.28, `position_y`=1349.59, `position_z`=15.22, `orientation`=3.115, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556619;
UPDATE `creature` SET `position_x`=-1653.65, `position_y`=1379.49, `position_z`=15.61, `orientation`=3.406, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556446;
UPDATE `creature` SET `position_x`=-1658.25, `position_y`=1382.95, `position_z`=15.22, `orientation`=4.450, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556458;
UPDATE `creature` SET `position_x`=-1659.56, `position_y`=1387.95, `position_z`=15.22, `orientation`=4.101, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556460;

-- the three roamers
UPDATE `creature` SET `position_x`=-1654.41, `position_y`=1385.87, `position_z`=16.27, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556445;
UPDATE `creature` SET `position_x`=-1662.59, `position_y`=1343.49, `position_z`=15.13, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556444;
UPDATE `creature` SET `position_x`=-1671.83, `position_y`=1373.83, `position_z`=15.34, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556457;

-- the ninth
DELETE FROM `creature_addon` WHERE `guid`=20556462;
DELETE FROM `creature` WHERE `guid`=20556462;

-- each spar spawn keeps the entry's script and adds the run to its trainer
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (-20556454,-20556619,-20556446,-20556458,-20556460);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT g.`guid`, 0, s.`id`, s.`link`, s.`event_type`, s.`event_phase_mask`, s.`event_chance`, s.`event_flags`, s.`event_param1`, s.`event_param2`, s.`event_param3`, s.`event_param4`, s.`action_type`, s.`action_param1`, s.`action_param2`, s.`action_param3`, s.`action_param4`, s.`action_param5`, s.`action_param6`, s.`target_type`, s.`target_param1`, s.`target_param2`, s.`target_param3`, s.`target_x`, s.`target_y`, s.`target_z`, s.`target_o`, s.`comment`
FROM `smart_scripts` s JOIN (SELECT -20556454 AS `guid` UNION ALL SELECT -20556619 UNION ALL SELECT -20556446 UNION ALL SELECT -20556458 UNION ALL SELECT -20556460) g
WHERE s.`entryorguid`=35118 AND s.`source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-20556454, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35839, 100, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack Sergeant Cleese'),
(-20556446, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35839, 100, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack Sergeant Cleese'),
(-20556458, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35839, 100, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack Sergeant Cleese'),
(-20556460, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35839, 100, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack Sergeant Cleese'),
(-20556619, 0, 7, 0, 1, 0, 100, 0, 1000, 2000, 3000, 3000, 49, 0, 0, 0, 0, 0, 0, 11, 35872, 100, 0, 0, 0, 0, 0, 'Bloodfang Worgen - Out of Combat - Attack Myriam Spellwaker');
