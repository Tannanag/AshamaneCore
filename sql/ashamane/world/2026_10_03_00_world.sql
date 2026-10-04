-- Gilneas, Stranded at the Marsh 24468 in phase 186: each Crash Survivor fights its own Swamp
-- Crocolisk (faction 2208, enemy of the survivors' 2207 and of players); the pair comes back together.
-- Needs a restart.

UPDATE `creature_template` SET `faction`=2208, `minlevel`=5, `maxlevel`=20, `BaseAttackTime`=2000, `RangeAttackTime`=2000, `AIName`='', `ScriptName`='npc_gilneas_marsh_crocolisk' WHERE `entry`=37078;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gilneas_crash_survivor' WHERE `entry`=37067;

-- two survivors with no crocolisk
DELETE FROM `creature` WHERE `guid` IN (802035,802058) AND `id`=37067;
DELETE FROM `creature_addon` WHERE `guid` IN (802035,802058);

-- 1 club, 2 shovel, 3 pitchfork
UPDATE `creature` SET `equipment_id`=1 WHERE `guid`=802064 AND `id`=37067;
UPDATE `creature` SET `equipment_id`=2 WHERE `guid` IN (802038,802047,802052,802053,802063,802068) AND `id`=37067;
UPDATE `creature` SET `equipment_id`=3 WHERE `guid` IN (802051,802057,802069) AND `id`=37067;

-- one crocolisk beside each survivor
DELETE FROM `creature` WHERE `guid` BETWEEN 300000215 AND 300000224;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000215,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2090.77,1769.82,5.51,3.124,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000216,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2084.58,1742.11,5.66,4.677,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000217,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2078.92,1802.41,5.96,4.677,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000218,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2062.98,1811.81,6.75,4.677,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000219,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2045.41,1781.03,5.89,4.677,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000220,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2041.48,1753.80,7.01,4.363,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000221,37078,654,4714,4714,'0',0,186,0,-1,0,0,-2035.11,1822.58,6.41,5.550,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000222,37078,654,4714,4714,'0',0,186,0,-1,0,0,-1994.76,1820.89,6.11,6.248,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000223,37078,654,4714,4714,'0',0,186,0,-1,0,0,-1974.43,1754.42,6.10,4.677,120,0,0,0,0,0,0,0,0,0,0,'',0),
(300000224,37078,654,4714,4714,'0',0,186,0,-1,0,0,-1972.23,1796.59,6.97,0.175,120,0,0,0,0,0,0,0,0,0,0,'',0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000215 AND 300000224;
