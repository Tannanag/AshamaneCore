-- Gilneas, Leader of the Pack 14386 turn-in: the cellar shakes, dust falls, the 183 Godfrey and
-- Melinda speak (the player has left 182 by the time the reward hook runs), both cellar doors.
-- The quest's reward spell 69027 already stuns the player and spell_area already moves 182 to 183.
-- @touched: smart_scripts 36290,3629000; creature_text 36291; gameobject 51003263-51003285,51003396,51003397; gameobject_addon 51003267,51003274,51003285,51003396,51003397; gameobject_template_addon 196404,196411; gameobject_template 196399,196401,196412

DELETE FROM `smart_scripts` WHERE `entryorguid`=3629000 AND `source_type`=9;
DELETE FROM `smart_scripts` WHERE `entryorguid`=36290 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36290,0,0,0,20,0,100,0,14386,0,0,0,0,'',1,0,0,0,0,0,0,10,801668,36290,0,0,0,0,0,'Lord Godfrey - On quest 14386 rewarded - Lord Godfrey (phase 183) Say 0'),
(36290,0,1,0,20,0,100,0,14386,0,0,0,0,'',1,0,0,0,0,0,0,10,801664,36291,0,0,0,0,0,'Lord Godfrey - On quest 14386 rewarded - Melinda Hammond (phase 183) Say 0');

UPDATE `creature_text` SET `Emote`=430 WHERE `CreatureID`=36291 AND `GroupID`=0 AND `ID`=0;

-- Dustfall only after the quake; the three 196466 show only while 69027's detection lasts.
UPDATE `gameobject` SET `PhaseId`=183, `PhaseGroup`=0 WHERE `guid` BETWEEN 51003263 AND 51003285 AND `id` IN (196465,196466);
DELETE FROM `gameobject_addon` WHERE `guid` IN (51003267,51003274,51003285);
INSERT INTO `gameobject_addon` (`guid`,`parent_rotation0`,`parent_rotation1`,`parent_rotation2`,`parent_rotation3`,`invisibilityType`,`invisibilityValue`,`WorldEffectID`) VALUES
(51003267,0,0,0,1,7,100,0),
(51003274,0,0,0,1,7,100,0),
(51003285,0,0,0,1,7,100,0);

-- The storm cellar door: 196404 in 181-182, 196411 from 183, open.
DELETE FROM `gameobject` WHERE `guid` IN (51003396,51003397);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`VerifiedBuild`) VALUES
(51003396,196404,654,4714,4792,'0',0,0,429,-1,-1880.4741,2545.8298,3.087044,3.8222723,0.01975298,0.0069942474,-0.9424343,0.33373415,120,255,0,0,0),
(51003397,196411,654,4714,4792,'0',0,183,0,-1,-1880.4741,2545.8298,3.087044,3.8222723,0.01975298,0.0069942474,-0.9424343,0.33373415,120,255,0,0,0);
DELETE FROM `gameobject_addon` WHERE `guid` IN (51003396,51003397);
INSERT INTO `gameobject_addon` (`guid`,`parent_rotation0`,`parent_rotation1`,`parent_rotation2`,`parent_rotation3`,`invisibilityType`,`invisibilityValue`,`WorldEffectID`) VALUES
(51003396,0,0,0.94264144,-0.3338069,0,0,0),
(51003397,0,0,0.94264144,-0.3338069,0,0,0);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (196404,196411);
INSERT INTO `gameobject_template_addon` (`entry`,`faction`,`flags`,`mingold`,`maxgold`,`WorldEffectID`) VALUES
(196404,114,32,0,0,0),
(196411,114,32,0,0,0);

-- No script behind these; the Duskhaven gates stay shut.
UPDATE `gameobject_template` SET `ScriptName`='' WHERE `entry` IN (196399,196401,196412);
