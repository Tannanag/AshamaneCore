-- Gilneas: They Have Allies, But So Do We 24681, Towering Ancient's Smash
-- Smash 70716 carries on from its target to two more Orc Raiders or Wolfmaw Outriders only, never to the ancient that
-- cast it.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=70716;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,5,70716,0,0,31,0,3,37916,0,0,0,0,'','Smash - Orc Raider'),
(13,5,70716,0,1,31,0,3,37938,0,0,0,0,'','Smash - Wolfmaw Outrider');
