-- Gilneas City, Merchant Square: the eight Panicked Citizen 34851 that stand in
-- the square cower (emote state 431 with the Cosmetic - Periodic Cower aura 52385
-- on their own creature_addon rows) and now and then one of them says its line
-- about the rooftops (creature_text 34851/0): a 10 % roll every 60 s, per spawn.
-- The aura comes off the template addon so the runners never pick it up.
-- `.reload smart_scripts` + a restart (creature_addon) to see it.
-- @touched: creature_template_addon 34851; creature_addon,smart_scripts 20556205,20556207,20556210,20556271,20556291,20556299,20556312,20556313

UPDATE `creature_template_addon` SET `auras`=NULL WHERE `entry`=34851;

UPDATE `creature_addon` SET `emote`=431, `auras`='52385' WHERE `guid` IN (20556205,20556207,20556210,20556271,20556291,20556299,20556312,20556313);

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=34851;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-20556205,-20556207,-20556210,-20556271,-20556291,-20556299,-20556312,-20556313) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(-20556205,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556207,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556210,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556271,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556291,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556299,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556312,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0'),
(-20556313,0,0,0,1,0,10,0,60000,60000,60000,60000,0,'',1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Panicked Citizen - Out of Combat - Say Line 0');
