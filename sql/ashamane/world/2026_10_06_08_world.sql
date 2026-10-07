-- Gilneas, the fields east of Tempest's Reach (phase 186): the Brown Stags and Deer roam about 4 yd round their
-- spots; before, most stags wandered 10 yd and five stood still, and every deer stood still. A slain stag is back
-- about 6 minutes after the kill instead of two hours. The second stag stacked on (-1516, 1013) is removed. Scale
-- 37786 to 5-20; Deer stays level 1. The phase 189 and 181 rows further north are left alone. Needs a restart.
-- @touched: creature 802473,802474,802476,802477,802478,802479,802480,802482,802487,802491,802493,802495,802527,802528,802533,802535,802536,802537,802538,802539,802540,802543,802526,802475,802481,802483,802484,802485,802486,802488,802489,802490,802492,802494,802496,802497,802529,802530,802531,802534,802542; creature_addon 802526; creature_template_scaling 37786

-- Brown Stag 37786
UPDATE `creature` SET `MovementType`=1, `wander_distance`=4, `spawntimesecs`=300 WHERE `id`=37786 AND `guid` IN (
    802473, 802474, 802476, 802477, 802478, 802479, 802480, 802482, 802487, 802491,
    802493, 802495, 802527, 802528, 802533, 802535, 802536, 802537, 802538, 802539,
    802540, 802543);
DELETE FROM `creature` WHERE `id`=37786 AND `guid`=802526;
DELETE FROM `creature_addon` WHERE `guid`=802526;

DELETE FROM `creature_template_scaling` WHERE `Entry`=37786;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37786,5,20,0,0,0);

-- Deer 883
UPDATE `creature` SET `MovementType`=1, `wander_distance`=4 WHERE `id`=883 AND `guid` IN (
    802475, 802481, 802483, 802484, 802485, 802486, 802488, 802489, 802490, 802492,
    802494, 802496, 802497, 802529, 802530, 802531, 802534, 802542);
