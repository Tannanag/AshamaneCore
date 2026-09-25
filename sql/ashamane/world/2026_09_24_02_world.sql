-- Gilneas City, Sacrifices 14212: Crowley's Horse and the Bloodfang Stalkers.
-- Both horses run on npc_crowleys_horse, whose routes are in the script, so the SmartAI rows
-- and waypoints of 35231 never ran. The horse is attackable and sturdy enough to last a ride.
-- The torch reaches the summoned stalkers 51277 too; the second horse is offered only while
-- the stalkers still need rounding up.

UPDATE `creature_template` SET `AIName`='', `unit_flags`=8, `HealthModifier`=112 WHERE `entry`=35231;
UPDATE `creature_template` SET `HealthModifier`=112 WHERE `entry`=44428;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35231 AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=3523100 AND `source_type`=9;
DELETE FROM `waypoint_data` WHERE `id` IN (352310,352311,444280);

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_bloodfang_stalker' WHERE `entry`=35229;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_bloodfang_stalker' WHERE `entry`=51277;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35229 AND `source_type`=0;

DELETE FROM `creature_text` WHERE `CreatureID` IN (35229,51277);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(35229,0,0,'%s goes into a frenzy!',16,0,100,0,0,0,38630,0,'Bloodfang Stalker - Enrage'),
(51277,0,0,'%s goes into a frenzy!',16,0,100,0,0,0,38630,0,'Bloodfang Stalker - Enrage');

UPDATE `creature_text` SET `Sound`=19506 WHERE `CreatureID`=35230 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=19505 WHERE `CreatureID`=35230 AND `GroupID`=1 AND `ID`=0;
UPDATE `smart_scripts` SET `event_param1`=7900, `event_param2`=7900 WHERE `entryorguid`=35230 AND `source_type`=0 AND `id`=0;
UPDATE `smart_scripts` SET `event_param1`=38600, `event_param2`=38600 WHERE `entryorguid`=35230 AND `source_type`=0 AND `id`=1;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=7 AND `SourceEntry`=67063;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,7,67063,0,0,31,0,3,35229,0,0,0,0,'','Throw Torch - Target Bloodfang Stalker'),
(13,7,67063,0,1,31,0,3,51277,0,0,0,0,'','Throw Torch - Target Bloodfang Stalker (summoned)');

-- mask 8 = incomplete
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=44429 AND `SourceEntry`=82992;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,44429,82992,0,0,47,0,14212,8,0,0,0,0,'','Crowley''s Horse - Sacrifices incomplete for spellclick');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (67063,94741);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(67063,'spell_gen_throw_torch'),
(94741,'spell_gilneas_summon_bloodfang_stalker');
