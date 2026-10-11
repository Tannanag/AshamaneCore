-- Gilneas: The Hunt For Sylvanas 24902 - Tobias Mistmantle 38507 leads the player to the canal.
-- Accepting the quest summons him (player script); his route, waits and lines are in
-- npc_gilneas_tobias_hunt. Needs the rebuilt worldserver and a restart.

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_tobias_hunt',`minlevel`=5,`maxlevel`=20 WHERE `entry`=38507;

DELETE FROM `creature_template_scaling` WHERE `Entry`=38507;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38507,5,20,0,0,0);

-- Only the first line carries the roar.
UPDATE `creature_text` SET `Sound`=0,`Emote`=15,`BroadcastTextId`=38399 WHERE `CreatureID`=38507 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0,`Emote`=0,`BroadcastTextId`=38400 WHERE `CreatureID`=38507 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0,`Emote`=0,`BroadcastTextId`=38401 WHERE `CreatureID`=38507 AND `GroupID`=2 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0,`Emote`=0,`BroadcastTextId`=38402 WHERE `CreatureID`=38507 AND `GroupID`=3 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0,`Emote`=0,`BroadcastTextId`=38403 WHERE `CreatureID`=38507 AND `GroupID`=4 AND `ID`=0;

DELETE FROM `spell_script_names` WHERE `spell_id`=72470 AND `ScriptName`='spell_gilneas_summon_tobias_hunt';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72470,'spell_gilneas_summon_tobias_hunt');
