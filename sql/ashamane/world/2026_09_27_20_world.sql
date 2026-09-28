-- Allens' farmstead: one Docile Sheep 36714, Horse 385 and Gilnean Mastiff 36713 per spot, in
-- phases 181-184 (PhaseGroup 433); the sheep, the horses and one mastiff roam.
-- Needs a restart.
-- @touched: creature,creature_addon 801673,801674,801679,801315,801452,801686,801691,801690,801694,801695,801696,801316,801318,801443,801457,801464,801467,801469,801470,801471,801683,801684,801682,801442,801444,801693,801455,801454,801463,801672,801459,801461,801658,801665,801669,801675

-- the second copy on each spot
SET @gone := '801316,801318,801443,801457,801464,801467,801469,801470,801471,801683,801684,801444,801693,801461,801658,801665,801669,801675';
DELETE FROM `creature` WHERE `id` IN (36714,385,36713) AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

SET @kept := '801673,801674,801679,801315,801452,801686,801691,801690,801694,801695,801696,801682,801442,801455,801454,801463,801672,801459';
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=433 WHERE `id` IN (36714,385,36713) AND FIND_IN_SET(`guid`, @kept);

-- sheep
UPDATE `creature` SET `position_x`=-1869.44, `position_y`=2497.16, `position_z`=1.39, `orientation`=5.166, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801679 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1860.31, `position_y`=2499.69, `position_z`=1.39, `orientation`=2.820, `wander_distance`=6, `MovementType`=1 WHERE `guid`=801315 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1871.10, `position_y`=2507.36, `position_z`=1.39, `orientation`=1.020, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801673 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1871.16, `position_y`=2507.40, `position_z`=1.39, `orientation`=5.527, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801674 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1812.30, `position_y`=2533.78, `position_z`=1.39, `orientation`=1.941, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801452 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1809.33, `position_y`=2548.12, `position_z`=1.39, `orientation`=4.125, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801686 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1803.73, `position_y`=2573.49, `position_z`=1.39, `orientation`=0.041, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801691 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1799.31, `position_y`=2562.09, `position_z`=1.39, `orientation`=3.264, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801690 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1793.48, `position_y`=2551.57, `position_z`=1.39, `orientation`=4.249, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801694 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1789.99, `position_y`=2556.65, `position_z`=1.39, `orientation`=1.746, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801695 AND `id`=36714;
UPDATE `creature` SET `position_x`=-1783.59, `position_y`=2564.83, `position_z`=1.39, `orientation`=2.517, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801696 AND `id`=36714;

-- horses
UPDATE `creature` SET `position_x`=-1835.76, `position_y`=2497.49, `position_z`=1.39, `orientation`=0.748, `wander_distance`=4, `MovementType`=1 WHERE `guid`=801442 AND `id`=385;
UPDATE `creature` SET `position_x`=-1837.08, `position_y`=2515.54, `position_z`=1.39, `orientation`=5.329, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801682 AND `id`=385;

-- one mastiff roams, the other four stand
UPDATE `creature` SET `position_x`=-1843.45, `position_y`=2564.65, `position_z`=1.39, `orientation`=0.373, `wander_distance`=5, `MovementType`=1 WHERE `guid`=801672 AND `id`=36713;
