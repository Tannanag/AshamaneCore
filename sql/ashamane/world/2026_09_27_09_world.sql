-- Duskhaven: one Duskhaven Villager 36453 by Fenegan Cobbler runs six legs across the square
-- at 8 yd/s and vanishes at the far end, then the next one sets off 57-75 s after the last.
-- One spawn for 181, 182 and 183 (PhaseGroup 431), so one clock whatever the phase.
-- npc_duskhaven_villager_runner (Gilneas/chapter2.cpp) reads the route from the waypoint_data
-- path in creature_addon (guid*10, node 1 = the spawn point) and rolls the period itself.
-- Removed: ten more rows stacked on the spawn point and three standing on a leg mid-run
-- (801411, 801422, 801958).
-- Needs a worldserver rebuild (new script) and restart.
-- @touched: creature,creature_addon 801284,801290,801291,801297,801331,804887,804888,804889,804890,804891,801819,801411,801422,801958; waypoint_data 8012840

DELETE FROM `creature` WHERE `guid` IN (801290,801291,801297,801331,804887,804888,804889,804890,804891,801819,801411,801422,801958);
DELETE FROM `creature_addon` WHERE `guid` IN (801290,801291,801297,801331,804887,804888,804889,804890,804891,801819,801411,801422,801958);

UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=431, `position_x`=-1865.710, `position_y`=2244.677, `position_z`=42.407, `orientation`=2.142, `spawntimesecs`=66, `wander_distance`=0, `MovementType`=0, `ScriptName`='npc_duskhaven_villager_runner' WHERE `guid`=801284;

DELETE FROM `creature_addon` WHERE `guid`=801284;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(801284,8012840,0,0,0,0,1,0,0,0,0,0,0,NULL);

DELETE FROM `waypoint_data` WHERE `id`=8012840;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8012840,1,-1865.710,2244.677,42.407,0,0,1,0,100,0),
(8012840,2,-1874.833,2258.868,42.323,0,0,1,0,100,0),
(8012840,3,-1894.193,2257.021,42.323,0,0,1,0,100,0),
(8012840,4,-1916.847,2239.846,40.844,0,0,1,0,100,0),
(8012840,5,-1927.408,2227.492,36.869,0,0,1,0,100,0),
(8012840,6,-1939.424,2230.359,36.102,0,0,1,0,100,0),
(8012840,7,-1941.524,2248.212,35.752,0,0,1,0,100,0);
