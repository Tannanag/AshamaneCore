-- Gilneas, Save the Children! 14368: the children's click cursor appears at accept, and the
-- clicking player casts the rescue on the child.
-- @touched: conditions 18/36287,36288,36289; npc_spellclick_spells 36287,36288,36289

UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry` IN (36287,36288,36289);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup` IN (36287,36288,36289);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,36287,68597,0,0,9,0,14368,0,0,0,0,0,'','Cynthia - spellclick with Save the Children! taken'),
(18,36287,68597,0,1,47,0,14368,2,0,0,0,0,'','Cynthia - spellclick with Save the Children! complete'),
(18,36288,68598,0,0,9,0,14368,0,0,0,0,0,'','Ashley - spellclick with Save the Children! taken'),
(18,36288,68598,0,1,47,0,14368,2,0,0,0,0,'','Ashley - spellclick with Save the Children! complete'),
(18,36289,68596,0,0,9,0,14368,0,0,0,0,0,'','James - spellclick with Save the Children! taken'),
(18,36289,68596,0,1,47,0,14368,2,0,0,0,0,'','James - spellclick with Save the Children! complete');
