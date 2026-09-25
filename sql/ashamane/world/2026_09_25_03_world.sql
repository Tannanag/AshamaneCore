-- Greymane Court and the cathedral: Tobias Mistmantle on the steps holds his rifle, Lord
-- Darius Crowley in the cathedral holds his at the ready, and the second Crowley on the
-- same spot is removed. Needs a restart.
-- @touched: creature 210115275; creature_addon 20557254, 20557372

UPDATE `creature_addon` SET `emote`=385, `SheathState`=2 WHERE `guid`=20557254;
UPDATE `creature_addon` SET `emote`=214, `SheathState`=2 WHERE `guid`=20557372;

DELETE FROM `creature` WHERE `guid`=210115275;
DELETE FROM `creature_addon` WHERE `guid`=210115275;
