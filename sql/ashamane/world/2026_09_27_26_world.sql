-- Gilneas, Forsaken Footsoldiers 36236 in phase 182: one per spot, sword ready; the ones beside a
-- shore watchman's post fight him.
-- @touched: creature_template 36236; creature,creature_addon 801468,801472,801474,801478,801479,801483,801489,801491,801497,801501,801512,801515,801516,801518,801520,801522,801524,801525,801527,801545,801555,801557,801558,801560,801561,801562,801568,801578,801586,801621,801629,801630,801631,801635,801639,801642,801646,801651,801653,801656,801663,801667,801697,801698
-- Needs a restart.

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_forsaken_footsoldier' WHERE `entry`=36236;

-- the second row on a spot, a fight position beside one, and one where nobody stands
SET @gone := '801562,801586,801621,801568,801489,801646,801629,801578,801642,801667,801663,801697,801653,801651';
DELETE FROM `creature` WHERE `id`=36236 AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

-- beside the watchmen
UPDATE `creature` SET `position_x`=-2106.23, `position_y`=2570.62, `position_z`=5.25, `orientation`=6.196 WHERE `guid`=801524 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2103.73, `position_y`=2558.13, `position_z`=5.16, `orientation`=6.196 WHERE `guid`=801527 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2098.19, `position_y`=2621.63, `position_z`=5.07, `orientation`=6.196 WHERE `guid`=801522 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2072.76, `position_y`=2675.65, `position_z`=0.68, `orientation`=6.196 WHERE `guid`=801515 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2074.00, `position_y`=2673.24, `position_z`=0.60, `orientation`=4.021 WHERE `guid`=801516 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2056.62, `position_y`=2468.63, `position_z`=3.28, `orientation`=5.464 WHERE `guid`=801560 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2046.48, `position_y`=2521.71, `position_z`=0.60, `orientation`=6.196 WHERE `guid`=801525 AND `id`=36236;
UPDATE `creature` SET `position_x`=-2010.18, `position_y`=2520.04, `position_z`=1.48, `orientation`=0.454 WHERE `guid`=801479 AND `id`=36236;
UPDATE `creature` SET `position_x`=-1982.69, `position_y`=2620.17, `position_z`=1.41, `orientation`=6.196 WHERE `guid`=801483 AND `id`=36236;

-- standing
UPDATE `creature` SET `position_x`=-2016.01, `position_y`=2566.11, `position_z`=1.75, `orientation`=6.196 WHERE `guid`=801478 AND `id`=36236;
UPDATE `creature` SET `position_x`=-1958.33, `position_y`=2710.69, `position_z`=1.20, `orientation`=4.136 WHERE `guid`=801698 AND `id`=36236;
UPDATE `creature` SET `position_x`=-1942.60, `position_y`=2693.90, `position_z`=1.60, `orientation`=3.857 WHERE `guid`=801656 AND `id`=36236;

UPDATE `creature` SET `spawntimesecs`=240, `MovementType`=0, `wander_distance`=0 WHERE `id`=36236;
UPDATE `creature_addon` SET `emote`=375 WHERE `guid` IN (801468,801472,801474,801478,801479,801483,801491,801501,801512,801515,801516,801518,801520,801522,801524,801525,801527,801545,801555,801557,801558,801560,801561,801630,801631,801635,801639,801656,801698);
