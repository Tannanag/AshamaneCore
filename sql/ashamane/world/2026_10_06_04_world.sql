-- Gilneas, Tempest's Reach (phase 186): Baron Ashbury 37735 walks up and down the path by his house, and is back
-- 30 s after a kill (corpse delay 29 + spawntimesecs 1). Scale 37735 to 5-20. Needs a restart.
-- @touched: creature 802416,802419; creature_addon 802416,802419; waypoint_data 8024190; smart_scripts 37735; creature_template_scaling 37735

-- a second Ashbury on his path
DELETE FROM `creature` WHERE `id`=37735 AND `guid`=802416;
DELETE FROM `creature_addon` WHERE `guid`=802416;

UPDATE `creature` SET `spawntimesecs`=1, `wander_distance`=0, `MovementType`=2 WHERE `id`=37735 AND `guid`=802419;
UPDATE `creature_addon` SET `path_id`=8024190 WHERE `guid`=802419;

DELETE FROM `waypoint_data` WHERE `id`=8024190;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8024190,1,-2102.316,790.481,89.796,0,0,0,0,100,0),
(8024190,2,-2100.215,785.781,90.028,0,0,0,0,100,0),
(8024190,3,-2098.088,774.985,94.026,0,0,0,0,100,0),
(8024190,4,-2092.382,765.094,94.476,0,0,0,0,100,0),
(8024190,5,-2090.931,753.410,94.271,0,0,0,0,100,0),
(8024190,6,-2092.382,765.094,94.476,0,0,0,0,100,0),
(8024190,7,-2098.059,774.861,94.020,0,0,0,0,100,0),
(8024190,8,-2100.186,785.657,89.978,0,0,0,0,100,0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=37735 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37735,0,2,0,25,0,100,0,0,0,0,0,0,'',116,29,0,0,0,0,0,1,0,0,0,0,0,0,0,'On reset - set corpse delay 29 s');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37735;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37735,5,20,0,0,0);
