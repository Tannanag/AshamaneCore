-- Gilneas City, Greymane Court: the Time to Regroup 14294 turn-in conversation between
-- King Genn Greymane 35911, Lord Darius Crowley 35552 and Prince Liam Greymane 35551.
-- The lists were started on guids that no longer exist, so only Genn's first line played.
-- @touched: creature_text 35911,35552,35551; smart_scripts 35911,3555100,3555200,3591100

-- sounds and gestures per line
UPDATE `creature_text` SET `Sound`=19719, `Emote`=1   WHERE `CreatureID`=35911 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19720, `Emote`=1   WHERE `CreatureID`=35911 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19507, `Emote`=274 WHERE `CreatureID`=35552 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19508, `Emote`=274 WHERE `CreatureID`=35552 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19509, `Emote`=66  WHERE `CreatureID`=35552 AND `GroupID`=2 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19622, `Emote`=1   WHERE `CreatureID`=35551 AND `GroupID`=0 AND `ID`=0;

-- Genn starts the three lists on the reward
DELETE FROM `smart_scripts` WHERE `entryorguid`=35911 AND `source_type`=0 AND `id` IN (0,1,2,3);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35911,0,0,1,20,0,100,0,14294,0,0,0,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'King Genn Greymane - On quest 14294 rewarded - Say line 0'),
(35911,0,1,2,61,0,100,0,0,0,0,0,0,'',80,3555200,2,0,0,0,0,19,35552,30,0,0,0,0,0,'King Genn Greymane - Linked - Lord Darius Crowley runs action list 3555200'),
(35911,0,2,3,61,0,100,0,0,0,0,0,0,'',80,3555100,2,0,0,0,0,19,35551,30,0,0,0,0,0,'King Genn Greymane - Linked - Prince Liam Greymane runs action list 3555100'),
(35911,0,3,0,61,0,100,0,0,0,0,0,0,'',80,3591100,2,0,0,0,0,1,0,0,0,0,0,0,0,'King Genn Greymane - Linked - Run action list 3591100');

-- Crowley: +9.2 s line 0, +12.8 s talk gesture, +22.5 s line 1, +31.0 s line 2
DELETE FROM `smart_scripts` WHERE `entryorguid`=3555200 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(3555200,9,0,0,0,0,100,0,9200,9200,0,0,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Lord Darius Crowley - Say line 0'),
(3555200,9,1,0,0,0,100,0,3600,3600,0,0,0,'',5,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Lord Darius Crowley - Play emote talk'),
(3555200,9,2,0,0,0,100,0,9700,9700,0,0,0,'',1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Lord Darius Crowley - Say line 1'),
(3555200,9,3,0,0,0,100,0,8500,8500,0,0,0,'',1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,'Lord Darius Crowley - Say line 2');

-- Liam: +16.4 s line 0
DELETE FROM `smart_scripts` WHERE `entryorguid`=3555100 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(3555100,9,0,0,0,0,100,0,16400,16400,0,0,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Prince Liam Greymane - Say line 0');

-- Genn: +39.5 s line 1
DELETE FROM `smart_scripts` WHERE `entryorguid`=3591100 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(3591100,9,0,0,0,0,100,0,39500,39500,0,0,0,'',1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'King Genn Greymane - Say line 1');
