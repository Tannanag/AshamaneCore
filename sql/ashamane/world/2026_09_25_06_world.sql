-- Duskhaven stockade: Krennan, Godfrey and Genn are summoned for the locked player instead of standing there.
-- @touched: creature 210115279,210115280; creature_template 36330,36331,36332; creature_text 36332; smart_scripts 35566; phase_area 4786; conditions 26/105/4786; spell_script_names 68630

DELETE FROM `creature` WHERE `guid` IN (210115279,210115280);
DELETE FROM `creature_addon` WHERE `guid` IN (210115279,210115280);

UPDATE `creature_template` SET `ScriptName`='npc_stockade_lord_godfrey' WHERE `entry`=36330;
UPDATE `creature_template` SET `ScriptName`='npc_stockade_krennan_aranas' WHERE `entry`=36331;
UPDATE `creature_template` SET `ScriptName`='npc_stockade_genn_greymane' WHERE `entry`=36332;

UPDATE `creature_text` SET `BroadcastTextId`=36340 WHERE `CreatureID`=36332 AND `GroupID`=0 AND `ID`=0;

-- Last Stand reward: bind to Duskhaven and learn Altered Form with the teleport
UPDATE `smart_scripts` SET `action_param1`=72799, `comment`='Linked - Invoker: Cast spell 72799 to Action invoker' WHERE `entryorguid`=35566 AND `source_type`=0 AND `id`=2;

DELETE FROM `phase_area` WHERE `AreaId`=4786 AND `PhaseId`=105;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4786,105,'Duskhaven - Last Stand rewarded until Last Chance at Humanity rewarded');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=105 AND `SourceEntry`=4786;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,105,4786,0,0,8,0,14222,0,0,0,0,0,'','Phase 105 in Duskhaven if Last Stand rewarded'),
(26,105,4786,0,0,8,0,14375,0,0,1,0,0,'','Phase 105 in Duskhaven until Last Chance at Humanity rewarded');

DELETE FROM `spell_script_names` WHERE `spell_id`=68630;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68630,'spell_gilneas_curse_of_the_worgen_lock');
