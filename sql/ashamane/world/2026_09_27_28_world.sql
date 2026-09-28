-- Gilneas, Two By Sea 14382 in phase 182: one Forsaken Sailor per spot on the two ships, one
-- captain each, back 15 s after he falls.
-- @touched: creature_template 36397,36399; smart_scripts 36397; creature,creature_addon 801529,801533,801539,801543,801547,801625,801627,801632,801634,801637,801638,300000211,804873,804874,804875,804876,804877,804878,804879,804880; creature spawntimesecs 36396,36397,36399
-- Needs a restart.

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_forsaken_captain' WHERE `entry` IN (36397,36399);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=36397;

-- the captains stood four to a spot, one Morris where nobody stands, and the ship-deck triggers twice
SET @gone := '801539,801543,801547,801625,801627,801638,804873,804874,804875,804876,804877,804878,804879,804880';
DELETE FROM `creature` WHERE `id` IN (36397,36399,36286) AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

-- sailors
UPDATE `creature` SET `position_x`=-2140.34, `position_y`=2653.45, `position_z`=5.08, `orientation`=5.391, `MovementType`=1, `wander_distance`=4 WHERE `guid`=801637 AND `id`=36396;
UPDATE `creature` SET `position_x`=-2129.59, `position_y`=2668.21, `position_z`=1.01, `orientation`=0 WHERE `guid`=801533 AND `id`=36396;
UPDATE `creature` SET `position_x`=-2206.89, `position_y`=2593.92, `position_z`=13.80, `orientation`=0 WHERE `guid`=801529 AND `id`=36396;
UPDATE `creature` SET `position_x`=-2231.34, `position_y`=2564.76, `position_z`=8.66, `orientation`=3.646 WHERE `guid`=801632 AND `id`=36396;
UPDATE `creature` SET `position_x`=-2236.19, `position_y`=2557.20, `position_z`=20.22, `orientation`=0 WHERE `guid`=801634 AND `id`=36396;

DELETE FROM `creature` WHERE `guid`=300000211;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000211,36396,654,4714,5720,'0',0,182,0,-1,0,0,-2242.76,2554.41,5.49,0,60,0,0,0,0,0,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid`=300000211;

UPDATE `creature` SET `spawntimesecs`=60 WHERE `id`=36396;
UPDATE `creature` SET `spawntimesecs`=15 WHERE `id` IN (36397,36399);
