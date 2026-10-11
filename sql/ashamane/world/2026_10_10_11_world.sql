-- Gilneas: Slowing the Inevitable 24920 - the Captured Riding Bat (phase 188).
-- npc_gilneas_captured_riding_bat flies the player's bat out over the plague fields and round them until
-- Fly Back (spell_gilneas_riding_bat_fly_back) brings it back to the cathedral square.
-- Needs the rebuilt worldserver and a restart.

-- The player casts the click spell: the bat is theirs and they ride it. Only with 24920 in the log.
UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=38615 AND `spell_id`=72472;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=38615;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,38615,72472,0,0,9,0,24920,0,0,0,0,0,'','Captured Riding Bat - ride with Slowing the Inevitable taken'),
(18,38615,72472,0,1,47,0,24920,2,0,0,0,0,'','Captured Riding Bat - ride with Slowing the Inevitable complete');

-- Bar: Iron Bomb, Fly Back. InhabitType 4 keeps it in the air once the rider is set down.
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_captured_riding_bat',`AIName`='',`InhabitType`=4,`spell1`=72246,`spell2`=72849 WHERE `entry`=38540;

-- Iron Bomb hits the Forsaken Invaders, Catapults and Plaguesmiths only.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=72247;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,72247,0,0,31,0,3,38363,0,0,0,0,'','Iron Bomb - Forsaken Invader'),
(13,1,72247,0,1,31,0,3,38287,0,0,0,0,'','Iron Bomb - Forsaken Catapult'),
(13,1,72247,0,2,31,0,3,38364,0,0,0,0,'','Iron Bomb - Forsaken Plaguesmith');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (72247,72849);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72849,'spell_gilneas_riding_bat_fly_back');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38540,38615);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38540,5,20,0,0,0),
(38615,5,20,0,0,0);
