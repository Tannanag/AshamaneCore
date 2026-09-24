-- Gilneas City, Military District in phase 172: the afflicted at the bridge.
-- 18 Afflicted Gilneans 50471 stand in front of the guards and go for them, 9 come down the
-- stairs and leap onto the guard line, 5 stand back (npc_afflicted_gilnean). The eight
-- Gilneas City Guards 50474 hit back, shoot idle afflicted and one of them yells
-- (npc_gilneas_bridge_guard). 20 surplus afflicted go.
-- Needs the rebuilt worldserver and a restart (creature rows and addons).
-- @touched: creature 20556912,20557146,20556993,20556991,20556939,20556865,20556916,20556832,20556947,20556870,20556946,20556911,20556849,20556823,20556835,20556886,20556877,20556824,20556858,20556906,20556998,20556821,20556846,20556838,20556829,20556843,20556818,20556850,20556857,20556854,20556863,20556841,20556831,20556833,20556836,20556840,20556842,20556848,20556852,20556853,20556855,20556872,20556873,20556881,20556884,20556889,20556913,20556914,20556915,20556941,20556944,20556945,20556859,20556864,20556887,20556822,20556844; creature_addon 20556870,20556946,20556911,20556849,20556823,20556835,20556886,20556877,20556824,20556858,20556906,20556998,20556821,20556846,20556838,20556829,20556843,20556818,20556850,20556857,20556854,20556863,20556841; creature_template 50471,50474; smart_scripts 50471,50474; creature_text 50474

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_afflicted_gilnean' WHERE `entry`=50471;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gilneas_bridge_guard' WHERE `entry`=50474;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (50471,50474) AND `source_type`=0;

DELETE FROM `creature_addon` WHERE `guid` IN (20556831,20556833,20556836,20556840,20556842,20556848,20556852,20556853,20556855,20556872,20556873,20556881,20556884,20556889,20556913,20556914,20556915,20556941,20556944,20556945);
DELETE FROM `creature` WHERE `guid` IN (20556831,20556833,20556836,20556840,20556842,20556848,20556852,20556853,20556855,20556872,20556873,20556881,20556884,20556889,20556913,20556914,20556915,20556941,20556944,20556945) AND `id`=50471;

-- runners
UPDATE `creature` SET `position_x`=-1747.65, `position_y`=1512.80, `position_z`=26.77, `orientation`=3.131, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556912;
UPDATE `creature` SET `position_x`=-1747.44, `position_y`=1517.14, `position_z`=26.91, `orientation`=3.927, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20557146;
UPDATE `creature` SET `position_x`=-1746.39, `position_y`=1515.13, `position_z`=26.75, `orientation`=3.104, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556993;
UPDATE `creature` SET `position_x`=-1746.20, `position_y`=1507.80, `position_z`=26.30, `orientation`=2.094, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556991;
UPDATE `creature` SET `position_x`=-1745.14, `position_y`=1509.38, `position_z`=26.31, `orientation`=2.941, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556939;
UPDATE `creature` SET `position_x`=-1740.29, `position_y`=1515.91, `position_z`=26.30, `orientation`=4.710, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556865;
UPDATE `creature` SET `position_x`=-1733.66, `position_y`=1511.48, `position_z`=26.31, `orientation`=3.120, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556916;
UPDATE `creature` SET `position_x`=-1731.63, `position_y`=1506.80, `position_z`=26.30, `orientation`=3.157, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556832;
UPDATE `creature` SET `position_x`=-1730.78, `position_y`=1516.52, `position_z`=26.30, `orientation`=4.391, `spawntimesecs`=15, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556947;

-- standers
UPDATE `creature` SET `position_x`=-1791.48, `position_y`=1486.66, `position_z`=20.06, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556870;
UPDATE `creature` SET `position_x`=-1790.45, `position_y`=1482.69, `position_z`=20.16, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556946;
UPDATE `creature` SET `position_x`=-1789.44, `position_y`=1518.11, `position_z`=20.39, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556911;
UPDATE `creature` SET `position_x`=-1788.46, `position_y`=1510.37, `position_z`=19.87, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556849;
UPDATE `creature` SET `position_x`=-1784.35, `position_y`=1511.44, `position_z`=20.23, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556823;
UPDATE `creature` SET `position_x`=-1783.92, `position_y`=1507.01, `position_z`=20.42, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556835;
UPDATE `creature` SET `position_x`=-1783.30, `position_y`=1515.66, `position_z`=20.73, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556886;
UPDATE `creature` SET `position_x`=-1782.25, `position_y`=1507.20, `position_z`=21.19, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556877;
UPDATE `creature` SET `position_x`=-1781.17, `position_y`=1516.80, `position_z`=21.72, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556824;
UPDATE `creature` SET `position_x`=-1779.69, `position_y`=1505.76, `position_z`=22.63, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556858;
UPDATE `creature` SET `position_x`=-1778.19, `position_y`=1513.90, `position_z`=22.93, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556906;
UPDATE `creature` SET `position_x`=-1775.72, `position_y`=1517.07, `position_z`=24.12, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556998;
UPDATE `creature` SET `position_x`=-1775.42, `position_y`=1506.26, `position_z`=24.43, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556821;
UPDATE `creature` SET `position_x`=-1769.91, `position_y`=1514.13, `position_z`=25.89, `orientation`=2.845, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556846;
UPDATE `creature` SET `position_x`=-1764.14, `position_y`=1468.70, `position_z`=21.79, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556838;
UPDATE `creature` SET `position_x`=-1761.46, `position_y`=1464.10, `position_z`=20.89, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556829;
UPDATE `creature` SET `position_x`=-1758.81, `position_y`=1466.87, `position_z`=21.37, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556843;
UPDATE `creature` SET `position_x`=-1756.09, `position_y`=1466.74, `position_z`=22.06, `orientation`=4.224, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556818;

-- onlookers
UPDATE `creature` SET `position_x`=-1765.78, `position_y`=1476.90, `position_z`=23.83, `orientation`=5.184, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556850;
UPDATE `creature` SET `position_x`=-1760.65, `position_y`=1507.04, `position_z`=26.31, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556857;
UPDATE `creature` SET `position_x`=-1766.41, `position_y`=1513.14, `position_z`=26.31, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556854;
UPDATE `creature` SET `position_x`=-1755.75, `position_y`=1513.79, `position_z`=26.31, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556863;
UPDATE `creature` SET `position_x`=-1739.05, `position_y`=1513.16, `position_z`=26.31, `orientation`=3.316, `spawntimesecs`=30, `wander_distance`=0, `MovementType`=0 WHERE `guid`=20556841;

-- standers and onlookers hold READY_UNARMED
DELETE FROM `creature_addon` WHERE `guid` IN (20556870,20556946,20556911,20556849,20556823,20556835,20556886,20556877,20556824,20556858,20556906,20556998,20556821,20556846,20556838,20556829,20556843,20556818,20556850,20556857,20556854,20556863,20556841);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(20556870,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556946,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556911,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556849,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556823,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556835,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556886,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556877,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556824,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556858,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556906,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556998,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556821,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556846,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556838,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556829,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556843,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556818,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556850,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556857,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556854,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556863,0,0,0,0,0,1,0,27,0,0,0,0,''),
(20556841,0,0,0,0,0,1,0,27,0,0,0,0,'');

-- guards
UPDATE `creature` SET `orientation`=6.205 WHERE `guid`=20556859;
UPDATE `creature` SET `orientation`=6.220 WHERE `guid`=20556864;
UPDATE `creature` SET `orientation`=0 WHERE `guid`=20556887;
UPDATE `creature` SET `orientation`=5.866 WHERE `guid`=20556822;
UPDATE `creature` SET `orientation`=6.197 WHERE `guid`=20556844;

DELETE FROM `creature_text` WHERE `CreatureID`=50474;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(50474,0,0,'They''re turning our people into MONSTERS!!',14,0,100,0,0,0,50263,0,'Gilneas City Guard'),
(50474,0,1,'Hold them back!  We must protect the survivors!',14,0,100,0,0,0,50264,0,'Gilneas City Guard'),
(50474,0,2,'Don''t look into their eyes!  They''re not the people you once knew!',14,0,100,0,0,0,50265,0,'Gilneas City Guard');
