-- Gilneas City, From the Shadows 14204: a Bloodfang Lurker attacks a player or a
-- Gilnean Mastiff that comes within 5 yd; the item toggles the mastiff, which comes
-- out defensive; the quest reward dismisses it.
-- @touched: smart_scripts 35463; conditions 22/35463; spell_script_names 67807,43687

DELETE FROM `smart_scripts` WHERE `entryorguid`=35463 AND `source_type`=0 AND `id`=8;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35463,0,8,0,10,0,100,0,0,5,1000,1000,0,'',49,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Bloodfang Lurker - Out of Combat - Attack a player or Gilnean Mastiff within 5 yd');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=9 AND `SourceEntry`=35463 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,9,35463,0,0,31,0,4,0,0,0,0,0,'','Bloodfang Lurker - attack on sight - invoker is a player'),
(22,9,35463,0,1,31,0,3,35631,0,0,0,0,'','Bloodfang Lurker - attack on sight - invoker is a Gilnean Mastiff');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (67807,43687);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(67807,'spell_gilneas_summon_gilnean_mastiff'),
(43687,'spell_quest_dismiss_plaguehound');
