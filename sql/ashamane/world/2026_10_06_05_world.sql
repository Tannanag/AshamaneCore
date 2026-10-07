-- Gilneas, Tempest's Reach (phase 186): Lord Walden 37733 walks from his yard into his house, up the stairs, round
-- the upper floor and back out, and is back 31 s after a kill (corpse delay 30 + spawntimesecs 1). Scale 37733 to
-- 5-20. Needs a restart.
-- @touched: creature 802425,802426,802443,802450; creature_addon 802425,802426,802443,802450; waypoint_data 8024430; smart_scripts 37733; creature_template_scaling 37733

-- three more Waldens stacked in his house
DELETE FROM `creature` WHERE `id`=37733 AND `guid` IN (802425,802426,802450);
DELETE FROM `creature_addon` WHERE `guid` IN (802425,802426,802450);

UPDATE `creature` SET `orientation`=4.411, `spawntimesecs`=1, `wander_distance`=0, `MovementType`=2 WHERE `id`=37733 AND `guid`=802443;
UPDATE `creature_addon` SET `path_id`=8024430 WHERE `guid`=802443;

DELETE FROM `waypoint_data` WHERE `id`=8024430;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8024430,1,-1919.5973,983.7222,77.73195,0,0,0,0,100,0),
(8024430,2,-1924.3195,979.8802,77.72815,0,0,0,0,100,0),
(8024430,3,-1929.3854,984.13367,77.72815,0,0,0,0,100,0),
(8024430,4,-1921.1685,992.6024,86.88468,0,0,0,0,100,0),
(8024430,5,-1917.1442,988.3177,86.88372,0,0,0,0,100,0),
(8024430,6,-1921.2535,982.8958,86.88464,0,0,0,0,100,0),
(8024430,7,-1917.2338,988.1995,86.88374,0,0,0,0,100,0),
(8024430,8,-1921.1685,992.6024,86.88468,0,0,0,0,100,0),
(8024430,9,-1929.3854,984.13367,77.72815,0,0,0,0,100,0),
(8024430,10,-1924.3195,979.8802,77.72815,0,0,0,0,100,0),
(8024430,11,-1919.5973,983.7222,77.73195,0,0,0,0,100,0),
(8024430,12,-1908.8229,970.6042,76.149414,0,0,0,0,100,0),
(8024430,13,-1903.3212,956.8455,76.547035,0,0,0,0,100,0),
(8024430,14,-1893.9045,945.5469,77.53988,0,0,0,0,100,0),
(8024430,15,-1903.3212,956.8455,76.547035,0,0,0,0,100,0),
(8024430,16,-1908.8229,970.6042,76.149414,0,0,0,0,100,0);

DELETE FROM `smart_scripts` WHERE `entryorguid`=37733 AND `source_type`=0 AND `id`=1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37733,0,1,0,25,0,100,0,0,0,0,0,0,'',116,30,0,0,0,0,0,1,0,0,0,0,0,0,0,'On reset - set corpse delay 30 s');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37733;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37733,5,20,0,0,0);
