-- Gilneas, You Can't Take 'Em Alone 14348: kegs on the abominations, Liam's shot, the explosion.
-- @touched: creature_template 36231; creature_text 36231; spell_script_names 69094; creature 36231 (9 kept, 21 gone); gameobject 196403 (10 + 51003392-51003395); pool 113811

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_horrid_abomination', `KillCredit1`=0 WHERE `entry`=36231;

DELETE FROM `creature_text` WHERE `CreatureID`=36231;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36231,0,0,'GAH!!!!  I CAN''T SEE IN HERE!!!!',12,0,100,0,0,0,36310,0,'Horrid Abomination - keg'),
(36231,0,1,'Barrel smell like gunpowder...',12,0,100,0,0,0,36311,0,'Horrid Abomination - keg'),
(36231,0,2,'This not be good...',12,0,100,0,0,0,36312,0,'Horrid Abomination - keg'),
(36231,0,3,'Uh-oh... this gonna hurts me...',12,0,100,0,0,0,36313,0,'Horrid Abomination - keg'),
(36231,0,4,'I gots bad feeling...',12,0,100,0,0,0,36314,0,'Horrid Abomination - keg'),
(36231,0,5,'Get back here!  I smashes you!',12,0,100,0,0,0,36315,0,'Horrid Abomination - keg');

DELETE FROM `spell_script_names` WHERE `spell_id`=69094;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(69094,'spell_gilneas_toss_keg');

-- Abominations: one per spawn point, roaming 5 yd, back 30 s after the remains despawn.
SET @gone := '801356,801357,801359,801360,801361,801362,801368,801396,801397,801460,801475,801548,801596,801601,801603,801604,801606,801608,801609,801610,801620';
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`,@gone);
DELETE FROM `creature` WHERE FIND_IN_SET(`guid`,@gone);
UPDATE `creature` SET `spawntimesecs`=30, `wander_distance`=5, `MovementType`=1 WHERE `id`=36231;
UPDATE `creature` SET `position_x`=-2038.61, `position_y`=2388.96, `position_z`=16.51 WHERE `guid`=801403;
UPDATE `creature` SET `position_x`=-2031.12, `position_y`=2230.35, `position_z`=30.75 WHERE `guid`=801528;

-- Kegs: 14 points in phase 182, ten out at a time; a looted keg comes back at another point.
UPDATE `gameobject` SET `PhaseId`=182, `spawntimesecs`=1 WHERE `id`=196403;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 51003392 AND 51003395;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`VerifiedBuild`) VALUES
(51003392,196403,654,4714,4786,'0',0,182,0,-1,-2001.682,2318.738,28.059,0,0,0,0,1,1,255,1,0,0),
(51003393,196403,654,4714,4786,'0',0,182,0,-1,-1993.104,2322.742,28.367,0,0,0,0,1,1,255,1,0,0),
(51003394,196403,654,4714,4786,'0',0,182,0,-1,-1959.009,2290.488,36.246,0,0,0,0,1,1,255,1,0,0),
(51003395,196403,654,4714,4786,'0',0,182,0,-1,-1948.382,2329.196,34.095,0,0,0,0,1,1,255,1,0,0);

DELETE FROM `pool_gameobject` WHERE `pool_entry`=113811;
DELETE FROM `pool_template` WHERE `entry`=113811;
INSERT INTO `pool_template` (`entry`,`max_limit`,`description`) VALUES
(113811,10,'Duskhaven - Black Gunpowder Keg');
INSERT INTO `pool_gameobject` (`guid`,`pool_entry`,`chance`,`description`)
SELECT `guid`,113811,0,'Duskhaven - Black Gunpowder Keg' FROM `gameobject` WHERE `id`=196403;
