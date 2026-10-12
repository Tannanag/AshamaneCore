-- Gilneas: phases from Patriarch's Blessing to Endgame.
-- 188 (69486) ends at Patriarch's Blessing 24679; 189 (70695) until They Have Allies, But So Do We 24681;
-- 191 (74093) from then on. The 4714 rows carry no AUTOREMOVE (in Gilneas City they never fit, see the
-- 4755 rows), so the phase that ends at a hand-in is removed by a row on the hand-in's own area:
-- Aderic's Repose 4727 for Krennan (24679), Keel Harbor 4726 for Crowley (24681).
-- Rows are applied in table file order, each phase's row before the one it replaces (OPTIMIZE leaves no gaps).
-- Needs the hotfixes file of the same date (PhaseGroup 10001) and a worldserver restart.
DELETE FROM `spell_area` WHERE `area` IN (4714,4755) AND `spell` IN (74093,70695,69486,70696,69485,69484,61899);
DELETE FROM `spell_area` WHERE `area`=4727 AND `spell`=69486;
DELETE FROM `spell_area` WHERE `area`=4726 AND `spell`=70695;
OPTIMIZE TABLE `spell_area`;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`teamId`,`racemask`,`gender`,`flags`,`quest_start_status`,`quest_end_status`) VALUES
(74093,4714,24681,0,0,-1,0,2,5,64,0),
(70695,4714,24679,24681,0,-1,0,2,5,64,43),
(69486,4714,24902,24679,0,-1,0,2,5,64,43),
(70696,4714,24904,24902,0,-1,0,2,5,64,43),
(69485,4714,24676,24904,0,-1,0,2,5,64,43),
(69484,4714,14466,24676,-72764,-1,0,2,7,64,43),
(61899,4714,24592,0,0,-1,0,2,5,64,0),
(74093,4755,24681,0,0,-1,0,2,7,64,0),
(70695,4755,24679,24681,0,-1,0,2,7,64,43),
(69486,4755,24902,24679,0,-1,0,2,7,64,43),
(70696,4755,24904,24902,0,-1,0,2,7,64,43),
(69485,4755,24676,24904,0,-1,0,2,7,64,43),
(61899,4755,24592,0,0,-1,0,2,7,64,0),
(69486,4727,24902,24679,0,-1,0,2,7,64,43),
(70695,4726,24679,24681,0,-1,0,2,7,64,43);

-- Lorna Crowley and her two worgen at the cathedral while The Battle for Gilneas City is complete: phase 167
-- (191 is the Endgame phase). PhaseGroup 10001 = {167,188,190} is server-side, in the hotfixes database.
DELETE FROM `phase_area` WHERE `AreaId`=4755 AND `PhaseId` IN (167,191);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4755,167,'Gilneas City - Lorna Crowley at the cathedral while The Battle for Gilneas City is complete');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (167,191) AND `SourceEntry`=4755;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,167,4755,0,0,47,0,24904,2,0,0,0,0,'','Phase 167 in Gilneas City while The Battle for Gilneas City is complete');
UPDATE `creature` SET `PhaseId`=0,`PhaseGroup`=10001 WHERE `guid` IN (802814,802816,802818) AND `id` IN (38611,38613);

-- Krennan Aranas stays through the 24679 hand-in (467 = 188, 189)
UPDATE `creature` SET `PhaseId`=0,`PhaseGroup`=467 WHERE `guid`=803966 AND `id`=38144;

-- Keel Harbor camp in 189 and 191 (504 = 189, 191, 192); the critters stay 189 only
UPDATE `creature` SET `PhaseId`=0,`PhaseGroup`=504 WHERE `guid` IN (
804137,804189,804202,804207,804197,804192,804201,804203,804211,804204,804184,
804169,804170,804171,804172,804174,804175,804178,804183,804186,
804206,804209,804210,804176,804181,
804168,804173,804177,804179,804182,804185,804187,804188,804190,804191,804194,804195,804196,804198,804199,804200,
804212,804213,804214,804215,804216,804156,804158,804159,804160)
AND `id` IN (36616,38149,43727,43749,38783,50247,50271,50273,50274,50275,68993,38780,43747,51947,38781);

-- Glaive Throwers in 188, 189 and 191 (503 = 188, 189, 191, 192)
UPDATE `creature` SET `PhaseId`=0,`PhaseGroup`=503 WHERE `guid` IN (802923,802957) AND `id`=38150;

-- The north gate and King's Gate in 189 and 191 as well; the 385 rows stay for 169-188
DELETE FROM `gameobject` WHERE `guid` IN (300000114,300000115);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000114,196401,654,4755,4756,0,0,0,504,-1,-1681.84,2507.57,97.7786,3.93862,0,0,-0.921639,0.388047,120,255,1,0,'',0),
(300000115,196412,654,4755,4756,0,0,0,504,-1,-1872.92,2073.58,89.1548,1.54751,0,0,0.698826,0.715292,120,255,1,0,'',0);

UPDATE `creature_template` SET `minlevel`=5,`maxlevel`=20 WHERE `entry` IN (38780,38783,50271);
DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36616,38149,38150,38780,38781,38783,43727,43747,43749,50271);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36616,5,20,0,0,0),
(38149,5,20,0,0,0),
(38150,5,20,0,0,0),
(38780,5,20,0,0,0),
(38781,5,20,0,0,0),
(38783,5,20,0,0,0),
(43727,5,20,0,0,0),
(43747,5,20,0,0,0),
(43749,5,20,0,0,0),
(50271,5,20,0,0,0);
