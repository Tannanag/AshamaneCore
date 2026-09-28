-- Duskhaven watchmen in phase 182: one Duskhaven Watchman 36211 per post; the four 36690 in the
-- Allens' storm cellar also stand in 183, as Godfrey and Melinda do.
-- Needs a restart.
-- @touched: creature,creature_addon 801564,801565,801569,801573,801580,801612,801619,801628,801647,801659,801661,801657,801660,801662,801671,801488,801348

-- the second 36211 on each post
SET @gone := '801564,801565,801569,801573,801580,801612,801619,801628,801647,801659,801661';
DELETE FROM `creature` WHERE `id`=36211 AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

-- the cellar guards' second copies go to 183
UPDATE `creature` SET `PhaseId`=183 WHERE `id`=36690 AND `guid` IN (801657,801660,801662,801671);

UPDATE `creature` SET `orientation`=2.005 WHERE `guid`=801488 AND `id`=36211;
UPDATE `creature_addon` SET `SheathState`=1 WHERE `guid`=801348;
