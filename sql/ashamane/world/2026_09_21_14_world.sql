-- Gilneas City, the Military District: Josiah Avery 35369 yells one of his six
-- lines every 15.8 s while a player is within 20 yd; the Josiah Event Trigger
-- 50415 whispers 1.3 s after it is summoned.
-- Needs a restart or `.reload creature_text` + `.reload smart_scripts` +
-- `.reload creature_template`.
-- @touched: creature_template 35369; creature_text 35369; smart_scripts 35369,50415

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=35369;

DELETE FROM `creature_text` WHERE `CreatureID`=35369;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(35369,0,0,'What''s wrong with me??!',14,0,100,0,0,0,38736,0,'Josiah Avery'),
(35369,0,1,'My face!  What''s wrong with my face!',14,0,100,0,0,0,38737,0,'Josiah Avery'),
(35369,0,2,'My hands... don''t look at my hands!!',14,0,100,0,0,0,38738,0,'Josiah Avery'),
(35369,0,3,'The pain is unbearable!',14,0,100,0,0,0,38739,0,'Josiah Avery'),
(35369,0,4,'Make it stop!',14,0,100,0,0,0,38740,0,'Josiah Avery'),
(35369,0,5,'I can''t fight it!',14,0,100,0,0,0,38741,0,'Josiah Avery');

DELETE FROM `smart_scripts` WHERE `entryorguid`=35369 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35369,0,0,0,1,0,100,0,15800,15800,15800,15800,0,'',1,0,0,0,0,0,0,21,20,0,0,0,0,0,0,'Josiah Avery - Out of Combat - Talk 0 to the closest player within 20 yd');

UPDATE `smart_scripts` SET `event_param1`=1300, `event_param2`=1300 WHERE `entryorguid`=50415 AND `source_type`=0 AND `id`=1;
