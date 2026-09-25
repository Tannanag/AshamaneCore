-- Gilneas City, Greymane Court in phase 172: the 14 Northgate Rebels 36057.
-- They hold their posts (rooted), take no damage from the stalkers, and fight with Cleave,
-- Demoralizing Shout, and Shoot and Multi-Shot at range. Shoot 6660 belongs to 41015.
-- The two at the cathedral gate hold READY1H. Orientations per post.
-- Needs a restart (sparring, addons).
-- @touched: creature 20557283,20557282,20557268,20557265,20557264,20557258,20557256,20557243,20557237,20557234,20557226,20557222,20557212,20557206; creature_addon 20557283,20557282; creature_template 36057; creature_sparring_template 36057; smart_scripts 36057

UPDATE `creature_template` SET `InhabitType`=9 WHERE `entry`=36057;

DELETE FROM `creature_sparring_template` WHERE `CreatureID`=36057;
INSERT INTO `creature_sparring_template` (`CreatureID`,`HealthLimitPct`) VALUES
(36057,100);

DELETE FROM `smart_scripts` WHERE `entryorguid`=36057 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36057,0,0,0,9,0,100,0,0,5,2000,10000,0,'',11,15496,0,0,0,0,0,2,0,0,0,0,0,0,0,'Northgate Rebel - In melee range - Cast Cleave'),
(36057,0,1,0,0,0,100,0,3000,10000,15000,30000,0,'',11,61044,0,0,0,0,0,1,0,0,0,0,0,0,0,'Northgate Rebel - In combat - Cast Demoralizing Shout'),
(36057,0,2,0,9,0,100,0,5,30,6000,15000,0,'',11,59146,0,0,0,0,0,2,0,0,0,0,0,0,0,'Northgate Rebel - In range - Cast Shoot'),
(36057,0,3,0,9,0,100,0,5,30,6000,15000,0,'',11,21390,0,0,0,0,0,2,0,0,0,0,0,0,0,'Northgate Rebel - In range - Cast Multi-Shot');

UPDATE `creature` SET `orientation`=0.733 WHERE `guid`=20557283;
UPDATE `creature` SET `orientation`=0.827 WHERE `guid`=20557282;
UPDATE `creature` SET `orientation`=1.099 WHERE `guid`=20557268;
UPDATE `creature` SET `orientation`=0.841 WHERE `guid`=20557265;
UPDATE `creature` SET `orientation`=0.363 WHERE `guid`=20557264;
UPDATE `creature` SET `orientation`=1.896 WHERE `guid`=20557258;
UPDATE `creature` SET `orientation`=4.737 WHERE `guid`=20557256;
UPDATE `creature` SET `orientation`=2.446 WHERE `guid`=20557243;
UPDATE `creature` SET `orientation`=1.785 WHERE `guid`=20557237;
UPDATE `creature` SET `orientation`=0.394 WHERE `guid`=20557234;
UPDATE `creature` SET `orientation`=5.106 WHERE `guid`=20557226;
UPDATE `creature` SET `orientation`=1.918 WHERE `guid`=20557222;
UPDATE `creature` SET `orientation`=5.085 WHERE `guid`=20557212;
UPDATE `creature` SET `orientation`=2.712 WHERE `guid`=20557206;

DELETE FROM `creature_addon` WHERE `guid` IN (20557283,20557282);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20557283,0,0,0,0,0,1,0,333,0,0,0,0,''),
(20557282,0,0,0,0,0,1,0,333,0,0,0,0,'');
