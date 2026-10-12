-- Gilneas, Endgame 26706: Lorna Crowley's assault on the Orc Gunship 203428 (map 749 = offsets on the ship)
-- Lorna's party and the rappel ropes ride the ship; the gunship's AI runs the assault on its own clock and
-- reloads its passengers as it draws up at anchor. Needs the rebuilt worldserver and a restart.

-- Lorna, the sharpshooters on the rafters and the upper deck, the worgen on the rafters
UPDATE `creature` SET `map`=749, `zoneId`=0, `areaId`=0, `PhaseId`=191, `PhaseGroup`=0, `wander_distance`=0, `MovementType`=0
WHERE (`id`=43566 AND `guid`=804788) OR (`id`=43703 AND `guid` IN (804791,804809,804812,804815)) OR (`id`=43651 AND `guid`=804795);

-- 16 ropes; the three doubles go and the missing starboard rope is added
UPDATE `creature` SET `map`=749, `zoneId`=0, `areaId`=0, `PhaseId`=191, `PhaseGroup`=0, `wander_distance`=0, `MovementType`=0
WHERE `id`=43793 AND `guid` IN (804792,804794,804797,804798,804800,804803,804804,804805,804808,804814,804819,804821,804822,804823,804829);

-- Doubles (804841-804843 ropes, 804847 sharpshooter); 804838-804840 are the worgen the assault brings in
DELETE FROM `creature` WHERE (`id`=43793 AND `guid` IN (804841,804842,804843)) OR (`id`=43703 AND `guid`=804847) OR (`id`=43651 AND `guid` IN (804838,804839,804840));
DELETE FROM `creature_addon` WHERE `guid` IN (804838,804839,804840,804841,804842,804843,804847);

DELETE FROM `creature` WHERE `guid`=300000780;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000780,43793,749,0,0,'0',0,191,0,-1,0,0,13.32,12.65,34.78,0,7200,0,0,0,0,0,0,0,0,0,0,'',0);

-- Lorna holds her rifle ready and carries For Gilneas!; she and the rafter worgen cannot be worn below 45-90 %
UPDATE `creature_addon` SET `SheathState`=2, `emote`=214, `auras`='81790 151597' WHERE `guid`=804788;
UPDATE `creature_addon` SET `auras`='151597' WHERE `guid`=804795;

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_endgame_lorna' WHERE `entry`=43566;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_endgame_assault_soldier' WHERE `entry` IN (43651,43703);
UPDATE `gameobject_template` SET `ScriptName`='go_gilneas_endgame_gunship' WHERE `entry`=203428;
UPDATE `gameobject_template` SET `ScriptName`='go_gilneas_endgame_rope' WHERE `entry`=204428;

-- Jump 1/2 seat the caster on a rope on the deck, Rope 1/2 hang the line from the rafters
DELETE FROM `spell_script_names` WHERE `spell_id` IN (81421,81422,81974,81992);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(81421,'spell_gilneas_endgame_rope_jump'),
(81422,'spell_gilneas_endgame_rope_jump'),
(81974,'spell_gilneas_endgame_rope_anchor'),
(81992,'spell_gilneas_endgame_rope_anchor');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (81421,81422,81974,81992);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,81421,0,0,31,0,3,43793,0,0,0,0,'','Jump 1 - Gilneas Vehicle Rope'),
(13,1,81422,0,0,31,0,3,43793,0,0,0,0,'','Jump 2 - Gilneas Vehicle Rope'),
(13,2,81974,0,0,31,0,3,43793,0,0,0,0,'','Rope 1 - Gilneas Vehicle Rope'),
(13,2,81992,0,0,31,0,3,43793,0,0,0,0,'','Rope 2 - Gilneas Vehicle Rope');

-- Lorna's lines with their voice, and the Navigator's answer to the surrender
UPDATE `creature_text` SET `Sound`=19687, `BroadcastTextId`=43696 WHERE `CreatureID`=43566 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19688, `BroadcastTextId`=43697 WHERE `CreatureID`=43566 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19689, `BroadcastTextId`=43698 WHERE `CreatureID`=43566 AND `GroupID`=2 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19690, `BroadcastTextId`=43817 WHERE `CreatureID`=43566 AND `GroupID`=3 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19691, `BroadcastTextId`=43818 WHERE `CreatureID`=43566 AND `GroupID`=4 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19692, `BroadcastTextId`=43699 WHERE `CreatureID`=43566 AND `GroupID`=5 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19693, `BroadcastTextId`=44221 WHERE `CreatureID`=43566 AND `GroupID`=6 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19694, `BroadcastTextId`=44222 WHERE `CreatureID`=43566 AND `GroupID`=7 AND `ID`=0;

DELETE FROM `creature_text` WHERE `CreatureID`=43767;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(43767,0,0,'[Orcish] Dabu?',12,0,100,0,0,6194,43821,0,'Navigator');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (43566,43651,43703,43793);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(43566,5,20,0,0,0),
(43651,5,20,0,0,0),
(43703,5,20,0,0,0),
(43793,5,20,0,0,0);
UPDATE `creature_template` SET `minlevel`=5, `maxlevel`=20 WHERE `entry`=43793;
