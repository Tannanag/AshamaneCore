-- Gilneas, To Greymane Manor 14465: taking the quest from Gwen Armstead puts the player on a Swift
-- Mountain Horse that runs them up to the manor gate (npc_gilneas_swift_mountain_horse). The manor
-- crowd, Queen Mia, Princess Tess, the Injured Villagers, the parked stagecoach and the hall's
-- benches and rocking chairs are there in phases 183, 184 and 186 (group 432; 185 is never given on
-- this map); before, they were in 184 only and vanished as the player got off the horse. The
-- stagecoach puts out and seats its own horses, carriage and passengers; its accessory rows could
-- never do it. Mia talks to the crowd and has three lines; the villagers talk among themselves.
-- The stagecoach cannot be boarded before Exodus 24438 is taken. Needs a worldserver rebuild and restart.
-- @touched: smart_scripts 36452; creature_template 36452,36606,36741,38755,44928; creature 801976,801985-802016,802018,802019; vehicle_template_accessory 38755,44928; conditions 18/38755,44928/72767; creature_text 36606; gameobject,gameobject_addon 51003426-51003448

-- Gwen: the horse on accepting the quest
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=36452;
DELETE FROM `smart_scripts` WHERE `entryorguid`=36452 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36452,0,0,0,19,0,100,0,14465,0,0,0,0,'',11,69256,2,0,0,0,0,7,0,0,0,0,0,0,0,'Gwen Armstead - On To Greymane Manor accepted - Cast Forcecast Summon Swift Mountain Horse on invoker');

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_swift_mountain_horse' WHERE `entry`=36741;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_parked_stagecoach_harness' WHERE `entry`=38755;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_parked_stagecoach_carriage' WHERE `entry`=44928;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_queen_mia_greymane' WHERE `entry`=36606;

-- The manor hall: villagers, Mia, Tess, the Injured Villagers and the stagecoach
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid` IN (801985,801986,801987,801988,801989,801990,801991,801992,801993,801994,801995,801996,801997,801998,801999,802000,802001,802002,802003,802004,802006,802007,802009,802010,802012,802013,802014,802016) AND `id`=36453;
UPDATE `creature` SET `ScriptName`='npc_greymane_manor_villager' WHERE `guid` IN (801985,801986,801987,801988,801989,801990,801991,801992,801993,801994,801995,801996,801997,801998,801999,802000,802001,802002,802003,802004,802006,802007,802009,802010,802012,802013,802014,802016) AND `id`=36453;
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid`=802015 AND `id`=36606;
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid`=802011 AND `id`=36742;
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid` IN (802005,802008,802018,802019) AND `id`=36962;
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid`=801976 AND `id`=38755;

-- The stagecoach seats its passengers from its script
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (38755,44928);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup` IN (38755,44928) AND `SourceEntry`=72767;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,38755,72767,0,0,9,0,24438,0,0,0,0,0,'','Stagecoach Harness - Summon Carriage - Exodus taken'),
(18,44928,72767,0,0,9,0,24438,0,0,0,0,0,'','Stagecoach Carriage - Summon Carriage - Exodus taken');

DELETE FROM `creature_text` WHERE `CreatureID`=36606;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36606,0,0,'We have carriages at the ready, we''re just waiting for King Greymane''s word.',12,0,100,0,0,0,38626,0,'Queen Mia Greymane - To Greymane Manor handed in'),
(36606,1,0,'Remain calm!  We will take care of everybody.',12,0,100,0,0,0,38625,0,'Queen Mia Greymane - to the crowd'),
(36606,1,1,'We have carriages at the ready, we''re just waiting for King Greymane''s word.',12,0,100,0,0,0,38626,0,'Queen Mia Greymane - to the crowd'),
(36606,1,2,'We will overcome this.  Do not give into panic.',12,0,100,0,0,0,38628,0,'Queen Mia Greymane - to the crowd');

-- Benches and rocking chairs in the hall
DELETE FROM `gameobject` WHERE `guid` BETWEEN 51003426 AND 51003448;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`VerifiedBuild`) VALUES
(51003426,202624,654,0,0,'0',0,0,432,-1,-1559.3606,2551.8933,130.22125,3.8267,0,0,-0.9418974,0.33590078,120,255,1,0,0),
(51003427,202625,654,0,0,'0',0,0,432,-1,-1557.0227,2551.584,130.21928,2.2297,0,0,0.89785194,0.4402975,120,255,1,0,0),
(51003428,202626,654,0,0,'0',0,0,432,-1,-1631.5142,2589.0842,130.06621,2.2123,0,0,0.8939762,0.44811445,120,255,1,0,0),
(51003429,202627,654,0,0,'0',0,0,432,-1,-1633.2478,2587.802,130.0419,2.5963,0,0,0.9630556,0.2693026,120,255,1,0,0),
(51003430,202628,654,0,0,'0',0,0,432,-1,-1626.7192,2593.8386,130.09836,2.0814,0,0,0.86275387,0.5056241,120,255,1,0,0),
(51003431,202629,654,0,0,'0',0,0,432,-1,-1641.4059,2581.2588,129.8388,2.2995,0,0,0.9126711,0.40869483,120,255,1,0,0),
(51003432,202630,654,0,0,'0',0,0,432,-1,-1642.8607,2580.411,129.73653,2.0290,0,0,0.84922314,0.52803415,120,255,1,0,0),
(51003433,202631,654,0,0,'0',0,0,432,-1,-1644.3789,2579.1477,129.82295,2.5003,0,0,0.94902515,0.3152003,120,255,1,0,0),
(51003434,202632,654,0,0,'0',0,0,432,-1,-1623.5284,2575.882,130.2797,3.3031,0,0,-0.99674034,0.08067656,120,255,1,0,0),
(51003435,202633,654,0,0,'0',0,0,432,-1,-1625.6627,2567.9993,130.26802,2.2559,0,0,0.9035387,0.42850652,120,255,1,0,0),
(51003436,202634,654,0,0,'0',0,0,432,-1,-1607.9491,2593.411,130.28255,2.2908,0,0,0.9108801,0.41267112,120,255,1,0,0),
(51003437,202635,654,0,0,'0',0,0,432,-1,-1616.4122,2535.1973,145.6263,3.2944,0,0,-0.9970827,0.076328605,120,255,1,0,0),
(51003438,202636,654,0,0,'0',0,0,432,-1,-1615.548,2533.462,145.62822,3.9663,0,0,-0.916172,0.40078524,120,255,1,0,0),
(51003439,202637,654,0,0,'0',0,0,432,-1,-1612.8556,2530.1646,145.62823,3.8180,0,0,-0.94335365,0.3317889,120,255,1,0,0),
(51003440,202638,654,0,0,'0',0,0,432,-1,-1611.8208,2528.9407,145.62825,3.5911,0,0,-0.9748497,0.22286335,120,255,1,0,0),
(51003441,202639,654,0,0,'0',0,0,432,-1,-1610.7039,2527.8289,145.62825,3.9227,0,0,-0.9246969,0.3807041,120,255,1,0,0),
(51003442,202640,654,0,0,'0',0,0,432,-1,-1606.6526,2524.8728,145.62271,4.5510,0,0,-0.76179504,0.64781815,120,255,1,0,0),
(51003443,202641,654,0,0,'0',0,0,432,-1,-1605.1659,2524.6462,145.61964,4.1932,0,0,-0.86491203,0.5019235,120,255,1,0,0),
(51003444,202642,654,0,0,'0',0,0,432,-1,-1615.7954,2540.9656,145.61449,3.2595,0,0,-0.99826336,0.05890876,120,255,1,0,0),
(51003445,202643,654,0,0,'0',0,0,432,-1,-1622.4521,2557.4375,145.60641,5.3975,0,0,-0.4285059,0.903539,120,255,1,0,0),
(51003446,202644,654,0,0,'0',0,0,432,-1,-1618.7351,2560.486,145.60634,5.3975,0,0,-0.4285059,0.903539,120,255,1,0,0),
(51003447,202645,654,0,0,'0',0,0,432,-1,-1582.8735,2519.1934,145.60782,2.2472,0,0,0.9016609,0.43244377,120,255,1,0,0),
(51003448,202646,654,0,0,'0',0,0,432,-1,-1586.6162,2516.1777,145.60782,2.2472,0,0,0.9016609,0.43244377,120,255,1,0,0);

DELETE FROM `gameobject_addon` WHERE `guid` BETWEEN 51003426 AND 51003448;
INSERT INTO `gameobject_addon` (`guid`,`parent_rotation0`,`parent_rotation1`,`parent_rotation2`,`parent_rotation3`,`invisibilityType`,`invisibilityValue`,`WorldEffectID`) VALUES
(51003426,0,0,0.941898,-0.3358992,0,0,0),
(51003427,0,0,0.941898,-0.3358992,0,0,0),
(51003428,0,0,0.941898,-0.3358992,0,0,0),
(51003429,0,0,0.941898,-0.3358992,0,0,0),
(51003430,0,0,0.941898,-0.3358992,0,0,0),
(51003431,0,0,0.941898,-0.3358992,0,0,0),
(51003432,0,0,0.941898,-0.3358992,0,0,0),
(51003433,0,0,0.941898,-0.3358992,0,0,0),
(51003434,0,0,0.941898,-0.3358992,0,0,0),
(51003435,0,0,0.941898,-0.3358992,0,0,0),
(51003436,0,0,0.941898,-0.3358992,0,0,0),
(51003437,0,0,0.941898,-0.3358992,0,0,0),
(51003438,0,0,0.941898,-0.3358992,0,0,0),
(51003439,0,0,0.941898,-0.3358992,0,0,0),
(51003440,0,0,0.941898,-0.3358992,0,0,0),
(51003441,0,0,0.941898,-0.3358992,0,0,0),
(51003442,0,0,0.941898,-0.3358992,0,0,0),
(51003443,0,0,0.941898,-0.3358992,0,0,0),
(51003444,0,0,0.941898,-0.3358992,0,0,0),
(51003445,0,0,0.941898,-0.3358992,0,0,0),
(51003446,0,0,0.941898,-0.3358992,0,0,0),
(51003447,0,0,0.941898,-0.3358992,0,0,0),
(51003448,0,0,0.941898,-0.3358992,0,0,0);
