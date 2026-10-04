-- Gilneas, Introductions Are in Order 24472 in phase 186: Koroth's Banner stands in Koroth's Den,
-- fades when taken and is back 15 s later; Koroth walks to the empty pole, yells at the thief and
-- walks back. Needs a recompile, install and restart.

DELETE FROM `gameobject` WHERE `guid`=300000005;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000005,201594,654,4714,4794,'0',0,186,0,-1,-2278.3994,1969.408,98.087875,3.47321,0,0,-0.9862852,0.1650499,15,255,1,0,'',0);

-- Data3 consumable: the banner fades out when looted. Koroth reacts to the item's spell, not to the
-- object, so the object needs no script.
UPDATE `gameobject_template` SET `size`=2, `Data3`=1, `ScriptName`='' WHERE `entry`=201594;
UPDATE `gameobject_template_addon` SET `flags`=4 WHERE `entry`=201594;

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gilneas_koroth_the_hillbreaker' WHERE `entry`=36294;

DELETE FROM `spell_script_names` WHERE `spell_id`=69858;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(69858,'spell_gilneas_koroths_banner_swiped');

UPDATE `creature_text` SET `BroadcastTextId`=36914, `Sound`=0 WHERE `CreatureID`=36294 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `BroadcastTextId`=36913, `Sound`=0 WHERE `CreatureID`=36294 AND `GroupID`=1 AND `ID`=0;

-- gameobject_template changed: make clients re-query it
UPDATE `version` SET `cache_id`=`cache_id`+1;
