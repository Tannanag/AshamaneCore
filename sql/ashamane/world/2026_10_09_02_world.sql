-- Gilneas, Push Them Out 24676: offered only once both Liberation Day 24575 and Slaves to No One 24674 are
-- handed in (Last Meal 24675 stays optional). The Forsaken camp infantry: one row per post, two patrols, two
-- roamers, three working and two sitting, back 2 min after a kill (60 s corpse + 60). Executor Cornell and
-- Valnov the Mad are back 30 s after a kill (corpse delay 29 + spawntimesecs 1). Needs a restart.
-- @touched: quest_template_addon 24575,24674,24675; creature 802607,802608,802609,802613,802662,802663,802610,802616,802647,802650,802660,802661,802614,802615; creature_addon 802607,802608,802609,802613,802662,802663,802610,802616,802650,802660; waypoint_data 8026070,8026600; creature_template 37685,37686; smart_scripts 37685,37686

-- ExclusiveGroup < 0: 24676 needs every member of the group rewarded. Last Meal's NextQuestID would unlock it on its own.
UPDATE `quest_template_addon` SET `ExclusiveGroup`=-24575 WHERE `ID` IN (24575,24674);
UPDATE `quest_template_addon` SET `NextQuestID`=0 WHERE `ID`=24675;

-- Forsaken Infantry 37692: stacked rows and rows with no post
DELETE FROM `creature` WHERE `id`=37692 AND `guid` IN (802608,802609,802613,802662,802663);
DELETE FROM `creature_addon` WHERE `guid` IN (802608,802609,802613,802662,802663);

UPDATE `creature` SET `spawntimesecs`=60 WHERE `id`=37692 AND `guid` IN (802607,802610,802612,802616,802619,802620,802647,802649,802650,802651,802652,802653,802658,802660,802661);

UPDATE `creature` SET `position_x`=-1162.50, `position_y`=1146.90, `position_z`=24.37, `orientation`=0.036 WHERE `id`=37692 AND `guid`=802610;
UPDATE `creature_addon` SET `emote`=69 WHERE `guid` IN (802610,802616,802650);

UPDATE `creature` SET `wander_distance`=6, `MovementType`=1 WHERE `id`=37692 AND `guid`=802661;
UPDATE `creature` SET `wander_distance`=4, `MovementType`=1 WHERE `id`=37692 AND `guid`=802647;

-- patrol from the north-east post to the slope west of the camp and back
UPDATE `creature` SET `wander_distance`=0, `MovementType`=2 WHERE `id`=37692 AND `guid`=802660;
UPDATE `creature_addon` SET `path_id`=8026600 WHERE `guid`=802660;
DELETE FROM `waypoint_data` WHERE `id`=8026600;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8026600,1,-1161.300,1159.146,24.283,0,0,0,0,100,0),
(8026600,2,-1168.967,1147.288,24.283,0,0,0,0,100,0),
(8026600,3,-1174.701,1136.983,24.283,0,0,0,0,100,0),
(8026600,4,-1188.795,1129.389,26.435,0,0,0,0,100,0),
(8026600,5,-1202.285,1125.055,30.919,0,0,0,0,100,0),
(8026600,6,-1188.795,1129.389,26.435,0,0,0,0,100,0),
(8026600,7,-1174.701,1136.983,24.283,0,0,0,0,100,0),
(8026600,8,-1168.967,1147.288,24.283,0,0,0,0,100,0),
(8026600,9,-1161.300,1159.146,24.283,0,0,0,0,100,0),
(8026600,10,-1147.311,1167.064,24.283,0,0,0,0,100,0);

-- patrol from the south-east post to the middle of the camp and back
UPDATE `creature` SET `position_x`=-1104.722, `position_y`=1077.483, `position_z`=25.589, `orientation`=2.781, `wander_distance`=0, `MovementType`=2 WHERE `id`=37692 AND `guid`=802607;
UPDATE `creature_addon` SET `path_id`=8026070 WHERE `guid`=802607;
DELETE FROM `waypoint_data` WHERE `id`=8026070;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8026070,1,-1113.825,1080.910,25.496,0,0,0,0,100,0),
(8026070,2,-1121.596,1087.806,24.185,0,0,0,0,100,0),
(8026070,3,-1139.198,1106.674,24.283,0,0,0,0,100,0),
(8026070,4,-1149.453,1123.134,24.283,0,0,0,0,100,0),
(8026070,5,-1139.198,1106.674,24.283,0,0,0,0,100,0),
(8026070,6,-1121.596,1087.806,24.185,0,0,0,0,100,0),
(8026070,7,-1113.825,1080.910,25.496,0,0,0,0,100,0),
(8026070,8,-1106.036,1077.946,25.499,0,0,0,0,100,0);

-- Executor Cornell 37686, Valnov the Mad 37685
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (37685,37686);
UPDATE `creature` SET `spawntimesecs`=1 WHERE `id` IN (37685,37686) AND `guid` IN (802614,802615);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (37685,37686) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37685,0,0,0,25,0,100,0,0,0,0,0,0,'',116,29,0,0,0,0,0,1,0,0,0,0,0,0,0,'On reset - set corpse delay 29 s'),
(37686,0,0,0,25,0,100,0,0,0,0,0,0,'',116,29,0,0,0,0,0,1,0,0,0,0,0,0,0,'On reset - set corpse delay 29 s');
