-- Gilneas City, the Military District in phase 171: the barricade and the plaza south of it.
-- 74 Bloodfang Rippers 35505 roam the plaza; one that respawns runs at the barricade
-- (npc_bloodfang_ripper) and is shot there. The swordsmen 35509 hold READY1H and the
-- riflemen 35504 READY_RIFLE; both kill with Shoot 67595. 20 Bloodfang Lurkers 35463 roam
-- the west side in stealth. One Lord Godfrey 35906, not two.
-- Needs the rebuilt worldserver and a restart (creature rows and addons).
-- The riflemen keep SheathState 2 so the rifle is in hand under READY_RIFLE.
-- @touched: creature 20556652,20556656,20556660,20556662,20556671,20556684,20556695,20556704,20556714,20556737,20556746,20556653,20556661,20556669,20556674,20556694,20556705,20556712,20556715,20556726,20556748,20556650,20556651,20556654,20556655,20556657,20556659,20556663,20556664,20556665,20556667,20556668,20556670,20556672,20556675,20556676,20556677,20556678,20556679,20556680,20556682,20556683,20556685,20556686,20556688,20556690,20556691,20556692,20556696,20556698,20556699,20556700,20556701,20556703,20556706,20556707,20556708,20556711,20556713,20556716,20556717,20556718,20556720,20556721,20556722,20556723,20556724,20556725,20556727,20556731,20556732,20556735,20556736,20556738,20556739,20556740,20556741,20556742,20556743,20556744,20556747,20556750,20556768,20556769,20556771,20556772,20556782,20556784,20556788,20556789,20556790,20556795,20556798,20556814,20556817,20556658,20556666,20556689,20556709,20556710,20556729,20556770,20556773,20556785,20556787,20556792,20556793,20556794,20556796,20556797,20556801,20556802,20556803,20556804,20556805,20556806,20556807,20556809,20556810,20556811,20556812,20556813,20556815,20556816,20556752,20556800,20556681,20556786,20556766,20556730,20556765,20556799,20556673,300000200,20556745,20556791,20556753,20556764,20556763,300000201,20556734,300000202,300000203,300000204,210115271,210115272; creature_addon 20556652,20556656,20556660,20556662,20556671,20556684,20556695,20556704,20556714,20556737,20556746,20556653,20556661,20556669,20556674,20556694,20556705,20556712,20556715,20556726,20556748,20556752,20556800,20556681,20556786,20556766,20556730,20556765,20556799,20556673,300000200,20556745,20556791,20556753,20556764,20556763,300000201,20556734,300000202,300000203,300000204,210115271,210115272; creature_template 35505,35509; smart_scripts 35504,35505,35509

-- barricade guards
UPDATE `creature` SET `position_x`=-1799.77, `position_y`=1402.17, `position_z`=19.97, `orientation`=4.957 WHERE `guid`=20556662;
UPDATE `creature` SET `position_x`=-1790.35, `position_y`=1399.43, `position_z`=20.38, `orientation`=5.114 WHERE `guid`=20556656;
UPDATE `creature` SET `position_x`=-1800.22, `position_y`=1398.86, `position_z`=19.99, `orientation`=5.114 WHERE `guid`=20556684;
UPDATE `creature` SET `position_x`=-1798.17, `position_y`=1404.51, `position_z`=19.92, `orientation`=5.190 WHERE `guid`=20556671;
UPDATE `creature` SET `position_x`=-1803.91, `position_y`=1395.08, `position_z`=20.37, `orientation`=5.114 WHERE `guid`=20556695;
UPDATE `creature` SET `position_x`=-1774.82, `position_y`=1400.55, `position_z`=20.38, `orientation`=5.114 WHERE `guid`=20556704;
UPDATE `creature` SET `position_x`=-1769.11, `position_y`=1410.07, `position_z`=19.87, `orientation`=5.053 WHERE `guid`=20556737;
UPDATE `creature` SET `position_x`=-1772.23, `position_y`=1402.64, `position_z`=19.87, `orientation`=5.034 WHERE `guid`=20556746;
UPDATE `creature` SET `position_x`=-1766.27, `position_y`=1409.79, `position_z`=19.87, `orientation`=5.157 WHERE `guid`=20556714;
UPDATE `creature` SET `position_x`=-1759.49, `position_y`=1410.24, `position_z`=20.95, `orientation`=5.114 WHERE `guid`=20556652;
UPDATE `creature` SET `position_x`=-1755.90, `position_y`=1409.44, `position_z`=19.87, `orientation`=5.106 WHERE `guid`=20556660;
UPDATE `creature` SET `position_x`=-1802.12, `position_y`=1389.58, `position_z`=20.37, `orientation`=4.765 WHERE `guid`=20556669;
UPDATE `creature` SET `position_x`=-1805.08, `position_y`=1393.40, `position_z`=20.37, `orientation`=5.358 WHERE `guid`=20556748;
UPDATE `creature` SET `position_x`=-1794.82, `position_y`=1397.10, `position_z`=19.94, `orientation`=4.852 WHERE `guid`=20556661;
UPDATE `creature` SET `position_x`=-1798.78, `position_y`=1395.31, `position_z`=19.98, `orientation`=5.156 WHERE `guid`=20556715;
UPDATE `creature` SET `position_x`=-1794.44, `position_y`=1393.84, `position_z`=19.98, `orientation`=4.707 WHERE `guid`=20556705;
UPDATE `creature` SET `position_x`=-1765.90, `position_y`=1396.70, `position_z`=19.96, `orientation`=4.765 WHERE `guid`=20556694;
UPDATE `creature` SET `position_x`=-1758.48, `position_y`=1399.42, `position_z`=19.87, `orientation`=4.742 WHERE `guid`=20556674;
UPDATE `creature` SET `position_x`=-1757.51, `position_y`=1402.98, `position_z`=19.87, `orientation`=4.722 WHERE `guid`=20556712;
UPDATE `creature` SET `position_x`=-1767.69, `position_y`=1400.51, `position_z`=20.01, `orientation`=5.622 WHERE `guid`=20556653;
UPDATE `creature` SET `position_x`=-1763.82, `position_y`=1401.57, `position_z`=19.96, `orientation`=5.356 WHERE `guid`=20556726;
UPDATE `creature_addon` SET `emote`=214 WHERE `guid` IN (20556652,20556656,20556660,20556662,20556671,20556684,20556695,20556704,20556714,20556737,20556746);
DELETE FROM `creature_addon` WHERE `guid` IN (20556653,20556661,20556669,20556674,20556694,20556705,20556712,20556715,20556726,20556748);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(20556653, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556661, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556669, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556674, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556694, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556705, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556712, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556715, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556726, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, ''),
(20556748, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 0, '');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=35509;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (35504,35509) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(35504, 0, 0, 0, 0, 0, 100, 0, 1000, 2000, 3500, 3500, 11, 67595, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Gilneas City Guard - In Combat - Cast Shoot on Victim'),
(35504, 0, 1, 0, 1, 0, 100, 0, 2000, 2000, 2000, 2000, 49, 0, 0, 0, 0, 0, 0, 19, 35505, 20, 0, 0, 0, 0, 0, 'Gilneas City Guard - Out of Combat - Attack the closest Bloodfang Ripper within 20 yd'),
(35509, 0, 0, 0, 0, 0, 100, 0, 1000, 2000, 3500, 3500, 11, 67595, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Gilneas City Guard - In Combat - Cast Shoot on Victim');

-- Lord Godfrey
DELETE FROM `creature_addon` WHERE `guid`=210115272;
DELETE FROM `creature` WHERE `guid`=210115272;
UPDATE `creature` SET `position_x`=-1785.66, `position_y`=1437.61, `position_z`=20.21, `orientation`=0.646 WHERE `guid`=210115271;
UPDATE `creature_addon` SET `SheathState`=1 WHERE `guid`=210115271;

-- Bloodfang Rippers
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_bloodfang_ripper' WHERE `entry`=35505;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35505 AND `source_type`=0;
DELETE FROM `creature` WHERE `guid` IN (20556658,20556666,20556689,20556709,20556710,20556729,20556770,20556773,20556785,20556787,20556792,20556793,20556794,20556796,20556797,20556801,20556802,20556803,20556804,20556805,20556806,20556807,20556809,20556810,20556811,20556812,20556813,20556815,20556816);
UPDATE `creature` SET `position_x`=-1730.99, `position_y`=1359.91, `position_z`=19.89, `orientation`=2.881, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556747;
UPDATE `creature` SET `position_x`=-1744.25, `position_y`=1369.38, `position_z`=20.06, `orientation`=3.208, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556795;
UPDATE `creature` SET `position_x`=-1760.70, `position_y`=1372.47, `position_z`=19.97, `orientation`=1.720, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556782;
UPDATE `creature` SET `position_x`=-1743.11, `position_y`=1372.35, `position_z`=20.07, `orientation`=3.358, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556667;
UPDATE `creature` SET `position_x`=-1737.93, `position_y`=1380.58, `position_z`=19.93, `orientation`=3.322, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556769;
UPDATE `creature` SET `position_x`=-1720.77, `position_y`=1369.14, `position_z`=19.87, `orientation`=3.544, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556750;
UPDATE `creature` SET `position_x`=-1751.63, `position_y`=1377.69, `position_z`=19.95, `orientation`=3.511, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556784;
UPDATE `creature` SET `position_x`=-1731.91, `position_y`=1357.73, `position_z`=19.83, `orientation`=2.221, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556735;
UPDATE `creature` SET `position_x`=-1730.82, `position_y`=1345.55, `position_z`=19.75, `orientation`=2.094, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556717;
UPDATE `creature` SET `position_x`=-1749.57, `position_y`=1377.16, `position_z`=19.98, `orientation`=0.261, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556768;
UPDATE `creature` SET `position_x`=-1738.78, `position_y`=1360.94, `position_z`=19.88, `orientation`=2.276, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556711;
UPDATE `creature` SET `position_x`=-1745.73, `position_y`=1379.92, `position_z`=19.94, `orientation`=3.316, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556817;
UPDATE `creature` SET `position_x`=-1780.80, `position_y`=1364.76, `position_z`=19.93, `orientation`=2.057, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556696;
UPDATE `creature` SET `position_x`=-1750.68, `position_y`=1368.72, `position_z`=19.94, `orientation`=3.033, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556789;
UPDATE `creature` SET `position_x`=-1736.51, `position_y`=1382.90, `position_z`=19.92, `orientation`=2.917, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556788;
UPDATE `creature` SET `position_x`=-1741.62, `position_y`=1358.57, `position_z`=19.87, `orientation`=2.276, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556700;
UPDATE `creature` SET `position_x`=-1763.65, `position_y`=1363.85, `position_z`=19.86, `orientation`=1.558, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556727;
UPDATE `creature` SET `position_x`=-1772.70, `position_y`=1339.60, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556716;
UPDATE `creature` SET `position_x`=-1725.00, `position_y`=1378.10, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556680;
UPDATE `creature` SET `position_x`=-1745.20, `position_y`=1321.40, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556699;
UPDATE `creature` SET `position_x`=-1752.40, `position_y`=1332.20, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556742;
UPDATE `creature` SET `position_x`=-1731.20, `position_y`=1345.70, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556707;
UPDATE `creature` SET `position_x`=-1760.70, `position_y`=1339.20, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556650;
UPDATE `creature` SET `position_x`=-1705.10, `position_y`=1350.50, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556740;
UPDATE `creature` SET `position_x`=-1726.55, `position_y`=1316.40, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556725;
UPDATE `creature` SET `position_x`=-1731.05, `position_y`=1378.15, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556738;
UPDATE `creature` SET `position_x`=-1739.80, `position_y`=1321.70, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556692;
UPDATE `creature` SET `position_x`=-1731.20, `position_y`=1389.60, `position_z`=20.40, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556739;
UPDATE `creature` SET `position_x`=-1752.35, `position_y`=1328.10, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556686;
UPDATE `creature` SET `position_x`=-1743.40, `position_y`=1329.10, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556736;
UPDATE `creature` SET `position_x`=-1722.80, `position_y`=1355.80, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556698;
UPDATE `creature` SET `position_x`=-1731.30, `position_y`=1389.50, `position_z`=20.40, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556691;
UPDATE `creature` SET `position_x`=-1772.00, `position_y`=1354.50, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556685;
UPDATE `creature` SET `position_x`=-1734.90, `position_y`=1326.80, `position_z`=20.30, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556683;
UPDATE `creature` SET `position_x`=-1740.70, `position_y`=1358.60, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556668;
UPDATE `creature` SET `position_x`=-1718.80, `position_y`=1358.70, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556663;
UPDATE `creature` SET `position_x`=-1691.50, `position_y`=1337.70, `position_z`=15.10, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556701;
UPDATE `creature` SET `position_x`=-1716.70, `position_y`=1357.30, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556713;
UPDATE `creature` SET `position_x`=-1770.00, `position_y`=1352.70, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556688;
UPDATE `creature` SET `position_x`=-1747.70, `position_y`=1328.80, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556677;
UPDATE `creature` SET `position_x`=-1735.40, `position_y`=1319.50, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556718;
UPDATE `creature` SET `position_x`=-1727.70, `position_y`=1318.50, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556723;
UPDATE `creature` SET `position_x`=-1705.20, `position_y`=1351.10, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556682;
UPDATE `creature` SET `position_x`=-1771.00, `position_y`=1358.30, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556670;
UPDATE `creature` SET `position_x`=-1686.50, `position_y`=1337.50, `position_z`=15.10, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556676;
UPDATE `creature` SET `position_x`=-1740.70, `position_y`=1360.90, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556706;
UPDATE `creature` SET `position_x`=-1718.80, `position_y`=1369.80, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556771;
UPDATE `creature` SET `position_x`=-1739.80, `position_y`=1322.10, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556678;
UPDATE `creature` SET `position_x`=-1737.60, `position_y`=1359.30, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556675;
UPDATE `creature` SET `position_x`=-1739.20, `position_y`=1372.55, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556665;
UPDATE `creature` SET `position_x`=-1734.70, `position_y`=1363.30, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556720;
UPDATE `creature` SET `position_x`=-1768.00, `position_y`=1350.10, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556743;
UPDATE `creature` SET `position_x`=-1733.35, `position_y`=1348.20, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556657;
UPDATE `creature` SET `position_x`=-1762.60, `position_y`=1349.70, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556724;
UPDATE `creature` SET `position_x`=-1724.80, `position_y`=1360.40, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556679;
UPDATE `creature` SET `position_x`=-1718.50, `position_y`=1352.70, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556732;
UPDATE `creature` SET `position_x`=-1686.60, `position_y`=1351.30, `position_z`=15.10, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556722;
UPDATE `creature` SET `position_x`=-1722.70, `position_y`=1359.50, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556741;
UPDATE `creature` SET `position_x`=-1729.10, `position_y`=1358.80, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556690;
UPDATE `creature` SET `position_x`=-1719.20, `position_y`=1359.40, `position_z`=19.70, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556708;
UPDATE `creature` SET `position_x`=-1708.20, `position_y`=1306.70, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556798;
UPDATE `creature` SET `position_x`=-1740.20, `position_y`=1318.50, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556703;
UPDATE `creature` SET `position_x`=-1711.40, `position_y`=1354.40, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556744;
UPDATE `creature` SET `position_x`=-1710.60, `position_y`=1360.35, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556654;
UPDATE `creature` SET `position_x`=-1708.30, `position_y`=1351.60, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556664;
UPDATE `creature` SET `position_x`=-1690.00, `position_y`=1338.50, `position_z`=15.10, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556659;
UPDATE `creature` SET `position_x`=-1722.70, `position_y`=1367.20, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556790;
UPDATE `creature` SET `position_x`=-1674.40, `position_y`=1342.00, `position_z`=15.10, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556651;
UPDATE `creature` SET `position_x`=-1710.60, `position_y`=1348.85, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556655;
UPDATE `creature` SET `position_x`=-1744.90, `position_y`=1369.70, `position_z`=20.00, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556814;
UPDATE `creature` SET `position_x`=-1769.20, `position_y`=1348.20, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556672;
UPDATE `creature` SET `position_x`=-1769.10, `position_y`=1352.90, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556731;
UPDATE `creature` SET `position_x`=-1764.40, `position_y`=1350.10, `position_z`=19.80, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556721;
UPDATE `creature` SET `position_x`=-1748.00, `position_y`=1378.30, `position_z`=19.90, `spawntimesecs`=20, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556772;

-- Bloodfang Lurkers
DELETE FROM `creature` WHERE `guid` BETWEEN 300000200 AND 300000204;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000200,35463,654,4755,4757,'0',0,171,0,-1,0,0,-1789.34,1510.26,19.87,0.947,120,5,0,1,0,1,0,0,0,0,0,'',0),
(300000201,35463,654,4755,4757,'0',0,171,0,-1,0,0,-1738.73,1493.93,25.42,4.519,120,5,0,1,0,1,0,0,0,0,0,'',0),
(300000202,35463,654,4755,4757,'0',0,171,0,-1,0,0,-1715.94,1482.23,22.13,2.416,120,5,0,1,0,1,0,0,0,0,0,'',0),
(300000203,35463,654,4755,4757,'0',0,171,0,-1,0,0,-1729.03,1476.22,24.16,5.948,120,5,0,1,0,1,0,0,0,0,0,'',0),
(300000204,35463,654,4755,4757,'0',0,171,0,-1,0,0,-1730.73,1463.92,24.65,1.564,120,5,0,1,0,1,0,0,0,0,0,'',0);
UPDATE `creature` SET `position_x`=-1788.84, `position_y`=1453.46, `position_z`=19.44, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556752;
UPDATE `creature` SET `position_x`=-1762.63, `position_y`=1513.99, `position_z`=26.31, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556800;
UPDATE `creature` SET `position_x`=-1741.70, `position_y`=1512.94, `position_z`=26.31, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556681;
UPDATE `creature` SET `position_x`=-1756.66, `position_y`=1482.34, `position_z`=25.22, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556786;
UPDATE `creature` SET `position_x`=-1800.38, `position_y`=1474.85, `position_z`=20.37, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556766;
UPDATE `creature` SET `position_x`=-1761.80, `position_y`=1496.27, `position_z`=26.31, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556730;
UPDATE `creature` SET `position_x`=-1762.85, `position_y`=1460.22, `position_z`=20.56, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556765;
UPDATE `creature` SET `position_x`=-1801.76, `position_y`=1485.84, `position_z`=19.79, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556799;
UPDATE `creature` SET `position_x`=-1788.97, `position_y`=1483.58, `position_z`=20.27, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556673;
UPDATE `creature` SET `position_x`=-1806.90, `position_y`=1506.37, `position_z`=19.89, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556745;
UPDATE `creature` SET `position_x`=-1806.88, `position_y`=1444.34, `position_z`=19.15, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556791;
UPDATE `creature` SET `position_x`=-1755.09, `position_y`=1438.22, `position_z`=21.44, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556753;
UPDATE `creature` SET `position_x`=-1808.50, `position_y`=1529.47, `position_z`=20.58, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556764;
UPDATE `creature` SET `position_x`=-1789.33, `position_y`=1524.28, `position_z`=20.39, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556763;
UPDATE `creature` SET `position_x`=-1730.53, `position_y`=1504.95, `position_z`=26.21, `wander_distance`=5, `MovementType`=1 WHERE `guid`=20556734;
DELETE FROM `creature_addon` WHERE `guid` IN (20556752,20556800,20556681,20556786,20556766,20556730,20556765,20556799,20556673,300000200,20556745,20556791,20556753,20556764,20556763,300000201,20556734,300000202,300000203,300000204);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(20556752, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556681, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556786, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556766, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556765, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556799, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556673, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(300000200, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556745, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556791, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556753, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556764, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556763, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(300000201, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(20556734, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(300000202, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(300000203, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916'),
(300000204, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '5916');
