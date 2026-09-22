-- Gilneas City, Military District, the prison roof (phase 170): the three permanent
-- worgen of the roofs (a Bloodfang Bloodletter 35457 and a Worgen Runt 35456 on the
-- house and cathedral roofs that leap onto the prison and go for Crowley, and a runt
-- on the roof south of the prison that leaps up and wanders there); Crowley 35077
-- and Tobias Mistmantle 35124 hold their rest poses (emotes 27 and 375); Crowley
-- opens every fight with Snap Kick 67827 and Demoralizing Shout 61044 as well as
-- Left Hook 67825; the runts of By the Skin of His Teeth 14154 go into a frenzy at
-- 10% health. The wave driver moves from spell 66853 to the timer aura 66894 and the
-- five roof entries share one script; the SmartAI rows a script name made inert go.
-- Needs a restart (creature, creature_addon, creature_template rows).
-- @touched: creature 300000197,300000198,300000199; creature_addon 20556540,20556537; creature_template 35456,35188,35167,35170,35457; smart_scripts 35077,35456,35167; creature_text 35456,35188,35167; spell_script_names 66853,66894

-- the three permanent roof spawns; their routes are in the script, keyed on the spawn point
DELETE FROM `creature` WHERE `guid` IN (300000197,300000198,300000199);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000197,35457,654,4755,4757,'0',0,170,0,-1,0,0,-1718.165,1521.936,55.717,4.732,300,0,0,1,0,0,0,0,0,0,0,'',0),
(300000198,35456,654,4755,4757,'0',0,170,0,-1,0,0,-1611.757,1493.896,67.437,4.677,300,0,0,1,0,0,0,0,0,0,0,'',0),
(300000199,35456,654,4755,4757,'0',0,170,0,-1,0,0,-1647.200,1357.110,51.180,1.568,300,0,0,1,0,0,0,0,0,0,0,'',0);

-- rest poses
UPDATE `creature_addon` SET `emote`=27 WHERE `guid`=20556540;
DELETE FROM `creature_addon` WHERE `guid`=20556537;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556537,0,0,0,0,0,1,0,375,0,0,0,0,NULL);

-- Crowley's three abilities
DELETE FROM `smart_scripts` WHERE `entryorguid`=35077 AND `source_type`=0 AND `id` IN (2,3,4);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35077,0,2,0,0,0,100,0,1000,5000,15000,17000,0,'',11,67825,0,0,0,0,0,2,0,0,0,0,0,0,0,'Lord Darius Crowley - In Combat - Cast Left Hook'),
(35077,0,3,0,0,0,100,0,1000,5000,11000,13000,0,'',11,67827,0,0,0,0,0,2,0,0,0,0,0,0,0,'Lord Darius Crowley - In Combat - Cast Snap Kick'),
(35077,0,4,0,0,0,100,0,2000,8000,20000,30000,0,'',11,61044,0,0,0,0,0,1,0,0,0,0,0,0,0,'Lord Darius Crowley - In Combat - Cast Demoralizing Shout');

-- one script for the five roof entries; the SmartAI rows it shadowed go
UPDATE `creature_template` SET `ScriptName`='npc_prison_roof_worgen', `AIName`='' WHERE `entry` IN (35456,35188,35167,35170,35457);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (35456,35167) AND `source_type`=0;

-- the frenzy line of the runts; the Alpha's line has no caller left
DELETE FROM `creature_text` WHERE `CreatureID` IN (35456,35188,35167);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(35456,0,0,'%s goes into a frenzy!',16,0,100,0,0,0,38630,0,'Worgen Runt - Enrage'),
(35188,0,0,'%s goes into a frenzy!',16,0,100,0,0,0,38630,0,'Worgen Runt - Enrage');

-- the wave driver
DELETE FROM `spell_script_names` WHERE `spell_id` IN (66853,66894);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(66894,'spell_gilneas_prison_periodic');
