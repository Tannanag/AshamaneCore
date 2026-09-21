-- Gilneas City, Merchant Square: the Rampaging Worgen 35660 that comes out of a
-- knocked door runs npc_rampaging_worgen_evacuation instead of SmartAI: it waits
-- inside untouchable, leaves through the door frame the way the citizen did, then
-- can be fought and goes for the player; the enrage stays at low health. The
-- Frightened Citizen 35836 cowers with its line instead of talking, and 34981
-- gets its missing "Thank you!" line.
-- Needs a worldserver rebuild (script change) and restart.
-- @touched: creature_template 35660; smart_scripts 35660; creature_text 34981,35836

UPDATE `creature_template` SET `ScriptName`='npc_rampaging_worgen_evacuation', `AIName`='' WHERE `entry`=35660;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35660 AND `source_type`=0;

UPDATE `creature_text` SET `Emote`=430 WHERE `CreatureID`=35836 AND `GroupID`=0;

DELETE FROM `creature_text` WHERE `CreatureID`=34981 AND `GroupID`=0 AND `ID`=7;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(34981, 0, 7, 'Thank you!', 12, 0, 100, 1, 0, 0, 35230, 0, 'Frightened Citizen to Player');
