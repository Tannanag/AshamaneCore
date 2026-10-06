-- Gilneas, Wood's End Cabin (phase 186): Take Back What's Ours 24646. The Worn Coffer with the Scythe, the Horn
-- of Tal'doren calling Tobias Mistmantle 38029 and his Tal'doren Trackers 38027 on the Veteran Dark Rangers 38022,
-- and the ten ranger posts, one walking a line. Scale 38022, 38027, 38029 to 5-20. Needs a restart.
-- @touched: gameobject 300000087; gameobject_template_addon 201939; creature 802295,802296,802297,802298,802300,802301,802302,802303,802306,802307,802308,802309,802310,802311,802313,802320,802339,802346; creature_addon 802295,802296,802297,802298,802301,802302,802303,802320,802339; waypoint_data 8023030; creature_template 38027,38029; spell_script_names 71061,71008; conditions 13/71011,13/71018; creature_text 38029; creature_template_scaling 38022,38027,38029

DELETE FROM `gameobject` WHERE `guid`=300000087;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000087,201939,654,4714,4730,'0',0,186,0,-1,-2118.8142,1630.4861,-41.628082,3.9444458,0,0,-0.92050457,0.3907318,1,255,1,0,'',0);

UPDATE `gameobject_template_addon` SET `flags`=4 WHERE `entry`=201939;

-- Tobias is summoned by the horn; the standing ones are gone.
DELETE FROM `creature` WHERE `id`=38029 AND `guid` IN (802301,802320,802339);
DELETE FROM `creature_addon` WHERE `guid` IN (802301,802320,802339);

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_tobias_horn' WHERE `entry`=38029;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_taldoren_tracker' WHERE `entry`=38027;

DELETE FROM `spell_script_names` WHERE `spell_id`=71061 AND `ScriptName`='spell_gilneas_horn_of_taldoren';
DELETE FROM `spell_script_names` WHERE `spell_id`=71008 AND `ScriptName`='spell_gilneas_summon_taldoren_tracker';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(71061,'spell_gilneas_horn_of_taldoren'),
(71008,'spell_gilneas_summon_taldoren_tracker');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (71011,71018);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,71011,0,0,31,0,3,38022,0,0,0,0,'','Forcecast Summon Tal''doren Tracker - Veteran Dark Ranger'),
(13,1,71018,0,0,31,0,3,38027,0,0,0,0,'','Retreat Trackers - Tal''doren Tracker');

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37795 WHERE `CreatureID`=38029 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37796 WHERE `CreatureID`=38029 AND `GroupID`=1 AND `ID`=0;

-- Veteran Dark Rangers: ten posts. Stacked and stray rows go; four of the stacked rows are moved onto the
-- posts that had none. Back about 61 s after a kill (corpse delay + 1).
DELETE FROM `creature` WHERE `id`=38022 AND `guid` IN (802295,802296,802297,802298,802302);
DELETE FROM `creature_addon` WHERE `guid` IN (802295,802296,802297,802298,802302);

UPDATE `creature` SET `position_x`=-2131.1736, `position_y`=1617.7083, `position_z`=-43.580788, `orientation`=3.6128316 WHERE `id`=38022 AND `guid`=802309;
UPDATE `creature` SET `position_x`=-2128.7378, `position_y`=1614.8055, `position_z`=-43.497684, `orientation`=3.6128316 WHERE `id`=38022 AND `guid`=802306;
UPDATE `creature` SET `position_x`=-2112.467, `position_y`=1618.9462, `position_z`=-43.035923, `orientation`=5.1836276 WHERE `id`=38022 AND `guid`=802307;
UPDATE `creature` SET `position_x`=-2142.1667, `position_y`=1630.1736, `position_z`=-42.557053, `orientation`=3.0717795 WHERE `id`=38022 AND `guid`=802310;
UPDATE `creature` SET `position_x`=-2139.6216, `position_y`=1621.0712, `position_z`=-43.504192, `orientation`=3.6128316 WHERE `id`=38022 AND `guid`=802311;
UPDATE `creature` SET `position_x`=-2125.5747, `position_y`=1625.2535, `position_z`=-42.153442, `orientation`=3.6128316 WHERE `id`=38022 AND `guid`=802308;
UPDATE `creature` SET `position_x`=-2133.62, `position_y`=1613.68, `position_z`=-43.59, `orientation`=2.664 WHERE `id`=38022 AND `guid`=802303;

UPDATE `creature` SET `spawntimesecs`=1, `wander_distance`=0, `MovementType`=0 WHERE `id`=38022 AND `guid` IN (802300,802306,802307,802308,802309,802310,802311,802313,802346);
UPDATE `creature` SET `spawntimesecs`=1, `wander_distance`=0, `MovementType`=2 WHERE `id`=38022 AND `guid`=802303;
UPDATE `creature_addon` SET `path_id`=8023030 WHERE `guid`=802303;

DELETE FROM `waypoint_data` WHERE `id`=8023030;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8023030,1,-2133.62,1613.68,-43.59,0,0,0,0,100,0),
(8023030,2,-2147.18,1620.68,-43.30,0,0,0,0,100,0),
(8023030,3,-2149.54,1632.14,-42.37,0,0,0,0,100,0),
(8023030,4,-2149.53,1644.34,-39.85,0,0,0,0,100,0),
(8023030,5,-2149.54,1632.14,-42.37,0,0,0,0,100,0),
(8023030,6,-2147.18,1620.68,-43.30,0,0,0,0,100,0);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38022,38027,38029);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38022,5,20,0,0,0),
(38027,5,20,0,0,0),
(38029,5,20,0,0,0);
