-- Gilneas: phases from Push Them Out to Knee-Deep.
-- 186 ends at Push Them Out 24676; 187 (69485) until The Battle for Gilneas City 24904,
-- 190 (70696) until The Hunt for Sylvanas 24902, 188 (69486) from then on.
-- spell_area rows are read in table file order, and at a reward each row is applied or removed
-- in that order: a phase's row must come before the row of the phase it replaces, or the player
-- holds no phase for a moment and everything shared between the two blinks out and back.
-- The OPTIMIZE leaves no gaps, so the INSERT below appends in the order written.
DELETE FROM `spell_area` WHERE `area`=4714 AND `spell` IN (69484,69485,69486,70696);
OPTIMIZE TABLE `spell_area`;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`teamId`,`racemask`,`gender`,`flags`,`quest_start_status`,`quest_end_status`) VALUES
(69486,4714,24902,0,0,-1,0,2,7,64,0),
(70696,4714,24904,24902,0,-1,0,2,7,64,43),
(69485,4714,24676,24904,0,-1,0,2,7,64,43),
(69484,4714,14466,24676,-72764,-1,0,2,7,64,43);

-- Livery Outpost: Lorna Crowley, Marcus and the militia stay through the battle (PhaseGroup 440 = 186, 187)
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=440 WHERE `guid` IN (802508,802503,802498,802499,802502,802504,802509,802511,802513,802517,802518,802519,802521,802522);
-- Lorna Crowley and her two worgen at the cathedral (479 = 187, 188, 190)
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=479 WHERE `guid` IN (802818,802814,802816);
-- Genn over Liam's body (480 = 188, 190)
UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=480 WHERE `guid` IN (802870,802857);

-- The two fallen militia west of the body had a 188 row only
DELETE FROM `creature` WHERE `guid` BETWEEN 300000239 AND 300000240;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000239,39017,654,4755,4758,'0',0,190,0,-1,0,0,-1758.76,1625.46,20.548,3.595,7200,0,0,0,0,0,0,0,0,0,0,'',0),
(300000240,39017,654,4755,4758,'0',0,190,0,-1,0,0,-1757.67,1637.94,20.5187,1.152,7200,0,0,0,0,0,0,0,0,0,0,'',0);

-- City gates and the Military District cellar door in 186 and 188 (494); the phase 0 rows stay for unphased players
DELETE FROM `gameobject` WHERE `guid` BETWEEN 300000106 AND 300000110;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000106,195579,654,4714,4714,'0',0,0,494,-1,-1432.54,1682.67,20.4855,3.89499,0,0,-0.929885,0.367851,7200,255,1,0,'',0),
(300000107,195580,654,4755,4758,'0',0,0,494,-1,-1765.74,1682.84,21.8777,5.57922,0,0,-0.344759,0.938691,7200,255,1,0,'',0),
(300000108,195581,654,4755,4756,'0',0,0,494,-1,-1403.05,1450.02,35.9464,4.70656,0,0,-0.709165,0.705043,7200,255,1,0,'',0),
(300000109,196400,654,4714,4727,'0',0,0,494,-1,-1542.02,1978.71,5.61611,3.70883,0,0,-0.96005,0.27983,7200,255,1,0,'',0),
(300000110,195430,654,4755,4756,'0',0,0,494,-1,-1790.04,1435.53,21.7363,1.66817,-0.0106378,0.0138349,0.740533,0.671794,120,255,0,0,'',0);
