-- Gilneas, Tal'doren to the mines (phase 186): loose ends. Baron Ashbury's enrage emote gets its broadcast text.
-- Blackwald Fox 37492 casts Wily Wits 75533 on itself 7-10 s into a fight, then every 20-25 s. Valnov the Mad,
-- Executor Cornell, the Forsaken Infantry, Krennan Aranas 37874, Lord Hewell and Belysra Starbreeze scale to 5-20.
-- Take Back What's Ours 24646 leads on to 24593, not back to 24627. Slaves to No One loses its stray Azshara ender,
-- and the second Valnov and Cornell stacked on the first are gone. Needs a restart.
-- @touched: creature 802618,802659; creature_addon 802618,802659; creature_questender 43776/24674; quest_template_addon 24646; creature_text 37735; smart_scripts 37492; creature_template_scaling 37685,37686,37692,37874,38764,37822

UPDATE `creature_text` SET `BroadcastTextId`=24144 WHERE `CreatureID`=37735 AND `GroupID`=0 AND `ID`=0;

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=37492;
DELETE FROM `smart_scripts` WHERE `entryorguid`=37492 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37492,0,0,0,0,0,100,0,7000,10000,20000,25000,0,'',11,75533,0,0,0,0,0,1,0,0,0,0,0,0,0,'Blackwald Fox - In Combat - Cast Wily Wits');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37685,37686,37692,37874,38764,37822);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37685,5,20,0,0,0),
(37686,5,20,0,0,0),
(37692,5,20,0,0,0),
(37874,5,20,0,0,0),
(38764,5,20,0,0,0),
(37822,5,20,0,0,0);

UPDATE `quest_template_addon` SET `NextQuestID`=24593 WHERE `ID`=24646;

DELETE FROM `creature_questender` WHERE `id`=43776 AND `quest`=24674;

DELETE FROM `creature_addon` WHERE `guid` IN (802618,802659);
DELETE FROM `creature` WHERE `guid` IN (802618,802659) AND `id` IN (37685,37686);
