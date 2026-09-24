-- Gilneas City, Military District: the cannon fire at the Save Krennan Aranas turn-in.
-- Lord Godfrey puts the player in the Cannon Camera and starts the Commandeered Cannon by
-- the old barricade; the cannon summons the Bloodfang Rippers it shoots, so the standing
-- ones go.
-- @touched: creature 20556890,20556891,20556892,20556893,20556894,20556895,20556896,20556897,20556898,20556899,20556900,20556901,20556902,20556860

DELETE FROM `creature` WHERE `guid` BETWEEN 20556890 AND 20556902 AND `id`=35916;

UPDATE `creature` SET `ScriptName`='npc_gilneas_commandeered_cannon' WHERE `guid`=20556860;
UPDATE `creature_template` SET `ScriptName`='npc_bloodfang_ripper_cannon_fodder' WHERE `entry`=35916;

DELETE FROM `smart_scripts` WHERE `entryorguid`=3591400 AND `source_type`=9;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35906 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35906,0,0,1,20,0,100,0,14293,0,0,0,0,'',11,93555,0,0,0,0,0,7,0,0,0,0,0,0,0,'Lord Godfrey - On Quest 14293 Rewarded - Cast Forcecast Cannon Camera on Invoker'),
(35906,0,1,2,61,0,100,0,0,0,0,0,0,'',1,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Lord Godfrey - Linked - Say Line 0'),
(35906,0,2,0,61,0,100,0,0,0,0,0,0,'',45,1,1,0,0,0,0,10,20556860,35914,0,0,0,0,0,'Lord Godfrey - Linked - Set Data 1 1 on Commandeered Cannon');
