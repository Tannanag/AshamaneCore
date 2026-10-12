-- Gilneas, Endgame 26706: Tobias Mistmantle's signal and the hippogryphs to the Orc Gunship
-- Needs the rebuilt worldserver and a restart.

-- Parked Hippogryphs: the clicker casts Summon Hippogryph 81877, while 26706 is taken and boarding is open
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216, `ScriptName`='npc_gilneas_endgame_parked_hippogryph' WHERE `entry`=43747;
UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=43747 AND `spell_id`=81877;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=43747 AND `SourceEntry`=81877;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,43747,81877,0,0,9,0,26706,0,0,0,0,0,'condition_gilneas_endgame_boarding_open','Hippogryph - click while 26706 is taken and boarding is open');

-- The ridden Hippogryph flies the player to the gunship's rafters
UPDATE `creature_template` SET `InhabitType`=4, `ScriptName`='npc_gilneas_endgame_hippogryph' WHERE `entry`=43751;

DELETE FROM `creature_template_scaling` WHERE `Entry`=43751;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(43751,5,20,0,0,0);

-- Tobias Mistmantle: one line per group, 0-5 while boarding is shut, 6-7 while it is open
UPDATE `creature` SET `ScriptName`='npc_gilneas_endgame_tobias' WHERE `guid`=804207 AND `id`=43749;

DELETE FROM `creature_text` WHERE `CreatureID`=43749;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(43749,0,0,'Hold your horses, friend.  We''ll hit them when we''re all ready.',12,0,100,0,0,0,43839,0,'Tobias Mistmantle'),
(43749,1,0,'Let''s give everyone time to gather.  We''ll need a handful of people to come with us.',12,0,100,0,0,0,43840,0,'Tobias Mistmantle'),
(43749,2,0,'We''ll set flight once everyone is ready.',12,0,100,0,0,0,43837,0,'Tobias Mistmantle'),
(43749,3,0,'We must bide our time.  They won''t know what hit them.',12,0,100,0,0,0,43816,0,'Tobias Mistmantle'),
(43749,4,0,'We must wait for the right time to strike!',12,0,100,0,0,0,43815,0,'Tobias Mistmantle'),
(43749,5,0,'Patience, friends.  We will strike soon.',12,0,100,0,0,0,43838,0,'Tobias Mistmantle'),
(43749,6,0,'Time to go!',12,0,100,0,0,0,43813,0,'Tobias Mistmantle'),
(43749,7,0,'Hop on a hippogryph, now''s our chance!',12,0,100,0,0,0,43814,0,'Tobias Mistmantle');
