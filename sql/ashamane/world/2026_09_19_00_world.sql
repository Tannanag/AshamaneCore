-- Gilneas City, Merchant Square: Prince Liam Greymane 34850 addresses his guards
-- in a fixed three-line loop, one line every 20.6 s: creature_text group 2
-- ("We protected Gilneas from the Scourge...", OneShotPoint), then group 0
-- ("Stand ready, guards!..."), then group 1 ("I want the perimeter secured...").
-- The loop runs on its own, from spawn; nothing triggers it. The texts, sounds
-- and emotes are already in creature_text. Timed action list 3485000 plays one
-- round, restarted by an out-of-combat update every 61.8 s so the three lines
-- stay in step. `.reload smart_scripts` + a respawn of 34850 to see it.

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=34850;

DELETE FROM `smart_scripts` WHERE `entryorguid`=34850 AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=3485000 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(34850,0,0,0,1,0,100,0,0,0,61800,61800,0,'',80,3485000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Prince Liam Greymane - Out of Combat - Start timed action list 3485000'),
(3485000,9,0,0,0,0,100,0,0,0,0,0,0,'',1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,'Prince Liam Greymane - Actionlist - Talk 2'),
(3485000,9,1,0,0,0,100,0,20600,20600,0,0,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Prince Liam Greymane - Actionlist - Talk 0'),
(3485000,9,2,0,0,0,100,0,20600,20600,0,0,0,'',1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Prince Liam Greymane - Actionlist - Talk 1');
