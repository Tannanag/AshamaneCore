-- Gilneas, Endgame 26706: the Orc Gunship 203428 blows up and a Wyvern 43713 flies each player aboard home to Keel Harbor
-- Needs the rebuilt worldserver and a restart.

-- 81780 Force Cast Summon Wyvern: the script narrows it to the living players on the ship
DELETE FROM `spell_script_names` WHERE `spell_id`=81780 AND `ScriptName`='spell_gilneas_endgame_summon_wyvern';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(81780,'spell_gilneas_endgame_summon_wyvern');

UPDATE `creature_template` SET `InhabitType`=4, `ScriptName`='npc_gilneas_endgame_wyvern' WHERE `entry`=43713;

DELETE FROM `creature_template_scaling` WHERE `Entry`=43713;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(43713,5,20,0,0,0);
