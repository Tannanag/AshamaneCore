-- Gilneas, Tal'doren (phase 186): At Our Doorstep 24627 hand-in, Tobias Mistmantle 38051 runs up to Lord
-- Darius Crowley, reports the Scythe taken, takes Crowley's order and runs off. Scale 38051 to 5-20.
-- Needs a restart.
-- @touched: creature_template 38051; spell_script_names 71036; creature_text 38051,37195; creature_template_scaling 38051

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_tobias_doorstep' WHERE `entry`=38051;

DELETE FROM `spell_script_names` WHERE `spell_id`=71036 AND `ScriptName`='spell_gilneas_summon_tobias';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(71036,'spell_gilneas_summon_tobias');

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37810 WHERE `CreatureID`=38051 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37812 WHERE `CreatureID`=38051 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `Emote`=53, `BroadcastTextId`=37819 WHERE `CreatureID`=37195 AND `GroupID`=0 AND `ID`=0;

DELETE FROM `creature_template_scaling` WHERE `Entry`=38051;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38051,5,20,0,0,0);
