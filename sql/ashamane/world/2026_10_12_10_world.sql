-- Gilneas, Endgame 26706: the Orc Gunship and its crew
-- 203428 sails its loop in phase 191; 204423 rides at anchor in every other Gilneas phase.
-- The crew are passengers of 203428 (map 749, positions are offsets on the ship).
-- Needs a worldserver restart.

UPDATE `transports` SET `phaseUseFlags`=0, `phaseid`=191, `phasegroup`=0 WHERE `guid`=28 AND `entry`=203428;
UPDATE `transports` SET `phaseUseFlags`=0, `phaseid`=0, `phasegroup`=412 WHERE `guid`=31 AND `entry`=204423;

-- Doubled Admiral and Navigator
DELETE FROM `creature_addon` WHERE `guid` IN (804848,804849);
DELETE FROM `creature` WHERE `guid` IN (804848,804849) AND `id` IN (43764,43767);

-- Grunts, Admiral, Navigator: back each run
UPDATE `creature` SET `map`=749, `zoneId`=0, `areaId`=0, `PhaseId`=191, `PhaseGroup`=0, `spawntimesecs`=300, `wander_distance`=0, `MovementType`=0
WHERE `id`=42141 AND `guid` IN (804789,804790,804793,804796,804799,804801,804802,804806,804807,804810,804811,804813,804817,804820,804824,804825,804826,804827,804828,804832,804835,804836);
UPDATE `creature` SET `map`=749, `zoneId`=0, `areaId`=0, `PhaseId`=191, `PhaseGroup`=0, `spawntimesecs`=300, `wander_distance`=0, `MovementType`=0
WHERE (`id`=43764 AND `guid`=804831) OR (`id`=43767 AND `guid`=804833);

-- Parked wyverns and the explosion triggers
UPDATE `creature` SET `map`=749, `zoneId`=0, `areaId`=0, `PhaseId`=191, `PhaseGroup`=0, `wander_distance`=0, `MovementType`=0
WHERE (`id`=43791 AND `guid` IN (804818,804830,804834)) OR (`id`=40350 AND `guid`=804816) OR (`id`=43718 AND `guid` BETWEEN 804745 AND 804787);

UPDATE `creature` SET `position_x`=-31.08, `position_y`=-20.55, `position_z`=34.17, `orientation`=5.270 WHERE `guid`=804789 AND `id`=42141;
UPDATE `creature` SET `position_x`=-44.39, `position_y`=7.49, `position_z`=12.48, `orientation`=0.747 WHERE `guid`=804790 AND `id`=42141;
UPDATE `creature` SET `position_x`=-1.25, `position_y`=24.64, `position_z`=34.60, `orientation`=1.262 WHERE `guid`=804793 AND `id`=42141;
UPDATE `creature` SET `position_x`=-17.73, `position_y`=1.13, `position_z`=6.91, `orientation`=1.686 WHERE `guid`=804796 AND `id`=42141;
UPDATE `creature` SET `position_x`=4.30, `position_y`=7.83, `position_z`=84.85, `orientation`=5.798 WHERE `guid`=804799 AND `id`=42141;
UPDATE `creature` SET `position_x`=-8.84, `position_y`=11.86, `position_z`=34.42, `orientation`=4.740 WHERE `guid`=804801 AND `id`=42141;
UPDATE `creature` SET `position_x`=9.19, `position_y`=-26.36, `position_z`=89.94, `orientation`=5.722 WHERE `guid`=804802 AND `id`=42141;
UPDATE `creature` SET `position_x`=3.51, `position_y`=-10.12, `position_z`=85.57, `orientation`=1.589 WHERE `guid`=804806 AND `id`=42141;
UPDATE `creature` SET `position_x`=-10.51, `position_y`=-27.93, `position_z`=89.94, `orientation`=3.529 WHERE `guid`=804807 AND `id`=42141;
UPDATE `creature` SET `position_x`=-12.29, `position_y`=-14.87, `position_z`=33.93, `orientation`=0.000 WHERE `guid`=804810 AND `id`=42141;
UPDATE `creature` SET `position_x`=14.16, `position_y`=26.27, `position_z`=90.02, `orientation`=1.074 WHERE `guid`=804811 AND `id`=42141;
UPDATE `creature` SET `position_x`=2.00, `position_y`=25.95, `position_z`=89.94, `orientation`=0.358 WHERE `guid`=804813 AND `id`=42141;
UPDATE `creature` SET `position_x`=-1.81, `position_y`=25.84, `position_z`=89.94, `orientation`=4.966 WHERE `guid`=804817 AND `id`=42141;
UPDATE `creature` SET `position_x`=28.63, `position_y`=-30.56, `position_z`=90.02, `orientation`=3.063 WHERE `guid`=804820 AND `id`=42141;
UPDATE `creature` SET `position_x`=-13.27, `position_y`=-18.54, `position_z`=9.68, `orientation`=0.110 WHERE `guid`=804824 AND `id`=42141;
UPDATE `creature` SET `position_x`=22.60, `position_y`=24.72, `position_z`=35.83, `orientation`=4.645 WHERE `guid`=804825 AND `id`=42141;
UPDATE `creature` SET `position_x`=-13.82, `position_y`=16.83, `position_z`=9.72, `orientation`=2.642 WHERE `guid`=804826 AND `id`=42141;
UPDATE `creature` SET `position_x`=23.86, `position_y`=-21.93, `position_z`=35.84, `orientation`=2.808 WHERE `guid`=804827 AND `id`=42141;
UPDATE `creature` SET `position_x`=4.53, `position_y`=18.59, `position_z`=9.21, `orientation`=2.934 WHERE `guid`=804828 AND `id`=42141;
UPDATE `creature` SET `position_x`=13.15, `position_y`=-16.92, `position_z`=9.49, `orientation`=2.606 WHERE `guid`=804832 AND `id`=42141;
UPDATE `creature` SET `position_x`=33.70, `position_y`=-5.17, `position_z`=10.39, `orientation`=1.697 WHERE `guid`=804835 AND `id`=42141;
UPDATE `creature` SET `position_x`=34.51, `position_y`=6.97, `position_z`=10.44, `orientation`=2.505 WHERE `guid`=804836 AND `id`=42141;

-- The two ropes on the rafters, not selectable until the rope order
UPDATE `gameobject_template_addon` SET `flags`=16 WHERE `entry`=204428;
DELETE FROM `gameobject` WHERE `guid` IN (300000135,300000136);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000135,204428,749,0,0,'0',0,191,0,-1,8.44,-3.82,84.71,0,0,0,0,1,300,255,1,0,'',0),
(300000136,204428,749,0,0,'0',0,191,0,-1,8.13,5.36,84.71,0,0,0,0,1,300,255,1,0,'',0);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (42141,43764,43767,43791);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(42141,5,20,0,0,0),
(43764,5,20,0,0,0),
(43767,5,20,0,0,0),
(43791,5,20,0,0,0);
