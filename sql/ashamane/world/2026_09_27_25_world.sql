-- Gilneas, Save the Children! 14368: the player's line, the child's answer and run to the cellar.
-- @touched: creature_template 36287,36288,36289; creature_text 36287,36288,36289; spell_script_names 68596,68597,68598; conditions 18/36287,36288,36289

UPDATE `creature_template` SET `npcflag`=16777216, `AIName`='', `ScriptName`='npc_gilneas_frightened_child' WHERE `entry` IN (36287,36288,36289);

DELETE FROM `creature_text` WHERE `CreatureID` IN (36287,36288,36289);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36287,1,0,'You are scary!  I just want my mommy!',12,0,100,0,0,0,36325,0,'Cynthia - rescued'),
(36288,1,0,'Are you one of the good worgen, $g mister:ma''am;?  Did you see Cynthia hiding in the sheds outside?',12,0,100,0,0,0,36326,0,'Ashley - rescued'),
(36289,1,0,'Don''t hurt me!  I was just looking for my sisters!  I think Ashley''s inside that house!',12,0,100,0,0,0,36324,0,'James - rescued');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (68596,68597,68598);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68596,'spell_gilneas_save_the_children'),
(68597,'spell_gilneas_save_the_children'),
(68598,'spell_gilneas_save_the_children');

-- Clickable while 14368 is in the log.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup` IN (36287,36288,36289);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,36287,68597,0,0,47,0,14368,10,0,0,0,0,'','Cynthia - spellclick with Save the Children! taken'),
(18,36288,68598,0,0,47,0,14368,10,0,0,0,0,'','Ashley - spellclick with Save the Children! taken'),
(18,36289,68596,0,0,47,0,14368,10,0,0,0,0,'','James - spellclick with Save the Children! taken');
