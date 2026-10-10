-- Gilneas: The Battle for Gilneas City 24904 - the Gilnean Militia that march with the player, and the
-- Rapier of the Gilnean Patriots 50334 (the quest's start item, spell 71388)
-- Needs the rebuilt worldserver (npc_gilneas_battle_militia, player_gilneas_battle_militia) and a restart.

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_battle_militia' WHERE `entry`=38221;

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38221,38348);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38221,5,20,0,0,0),
(38348,5,20,0,0,0);

-- The rapier inspires the Gilnean Militia and the Worgen Warriors round the spot it is used on.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=71388;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,3,71388,0,0,31,0,3,38221,0,0,0,0,'','Rapier of the Gilnean Patriots - Gilnean Militia'),
(13,3,71388,0,1,31,0,3,38348,0,0,0,0,'','Rapier of the Gilnean Patriots - Worgen Warrior');
