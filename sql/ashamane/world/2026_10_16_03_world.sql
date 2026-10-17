-- Teleport to Rut'theran 78107: the hearthstone is bound at The Howling Oak (its area 5687), the teleport lands at the Rut'theran dock
UPDATE `spell_target_position` SET `MapID`=1, `PositionX`=10309.8, `PositionY`=2441.79, `PositionZ`=1329.84 WHERE `ID`=78107 AND `EffectIndex`=0;

-- Admiral Nightwind 36616: "I am ready." sets the hearthstone and sends the player to Rut'theran, as handing in Rut'theran Village does
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=36616;
DELETE FROM `smart_scripts` WHERE `entryorguid`=36616 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36616,0,0,1,62,0,100,0,12609,0,0,0,0,'',72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Admiral Nightwind - On gossip option 0 selected - Close gossip'),
(36616,0,1,0,61,0,100,0,0,0,0,0,0,'',85,78107,2,0,0,0,0,7,0,0,0,0,0,0,0,'Admiral Nightwind - On gossip option 0 selected - Invoker cast Teleport to Rut''theran');
