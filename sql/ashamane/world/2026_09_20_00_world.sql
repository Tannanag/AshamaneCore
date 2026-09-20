-- Gilneas City, Merchant Square: the ten Panicked Citizen 44086 crowding the
-- gate guard 34864 each throw a random one-shot emote (Talk, Cry, Cower,
-- Exclamation, Beg) every 6-9 s, and the one at (-1430.37, 1353.85) argues with
-- the guard on a fixed 161 s loop: citizen at 0 s, guard +40, citizen +56,
-- guard +89, citizen +114, guard +142. creature_text 44086 is rewritten from
-- broadcast_text (the old three rows were not its lines); 34864's two lines get
-- their broadcast ids and the guard's Talk gesture stays. The loop is timed
-- action list 4408600 on the speaking spawn, restarted by an out-of-combat
-- update every 161 s. `.reload smart_scripts`, `.reload creature_text` and a
-- respawn of 44086 to see it.
-- @touched: creature_text 44086,34864; creature_template 44086; smart_scripts 44086,-20556243,4408600

DELETE FROM `creature_text` WHERE `CreatureID`=44086;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(44086,0,0,'What\'s going on? I thought I saw something on the rooftops.',12,0,100,0,0,0,44379,0,'Panicked Citizen'),
(44086,1,0,'You can\'t do this to us!',12,0,100,0,0,0,44377,0,'Panicked Citizen'),
(44086,2,0,'My children are in Stormglen alone! I have to get to them!',12,0,100,0,0,0,44378,0,'Panicked Citizen');

UPDATE `creature_text` SET `BroadcastTextId`=44375 WHERE `CreatureID`=34864 AND `GroupID`=1;
UPDATE `creature_text` SET `BroadcastTextId`=44374 WHERE `CreatureID`=34864 AND `GroupID`=2;

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=44086;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (44086,-20556243) AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4408600 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(44086,0,0,0,1,0,100,0,6000,9000,6000,9000,0,'',10,1,18,430,5,20,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Random Emote'),
(-20556243,0,0,0,1,0,100,0,6000,9000,6000,9000,0,'',10,1,18,430,5,20,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Random Emote'),
(-20556243,0,1,0,1,0,100,0,0,0,161000,161000,0,'',80,4408600,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Start timed action list 4408600'),
(4408600,9,0,0,0,0,100,0,0,0,0,0,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Actionlist - Talk 0'),
(4408600,9,1,0,0,0,100,0,40000,40000,0,0,0,'',1,2,0,0,0,0,0,10,20556268,34864,0,0,0,0,0,'Panicked Citizen - Actionlist - Gilneas City Guard Talk 2'),
(4408600,9,2,0,0,0,100,0,16000,16000,0,0,0,'',1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Actionlist - Talk 1'),
(4408600,9,3,0,0,0,100,0,33000,33000,0,0,0,'',1,1,0,0,0,0,0,10,20556268,34864,0,0,0,0,0,'Panicked Citizen - Actionlist - Gilneas City Guard Talk 1'),
(4408600,9,4,0,0,0,100,0,25000,25000,0,0,0,'',1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Actionlist - Talk 2'),
(4408600,9,5,0,0,0,100,0,28000,28000,0,0,0,'',1,2,0,0,0,0,0,10,20556268,34864,0,0,0,0,0,'Panicked Citizen - Actionlist - Gilneas City Guard Talk 2');
