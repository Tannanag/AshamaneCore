-- Gilneas, The Blackwald 24578: needs Pieces of the Past 24495 and Queen-Sized Troubles 24501 rewarded.
-- @touched: conditions 19/24578

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry`=24578;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,24578,0,0,8,0,24495,0,0,0,0,0,'','The Blackwald - Pieces of the Past rewarded'),
(19,0,24578,0,0,8,0,24501,0,0,0,0,0,'','The Blackwald - Queen-Sized Troubles rewarded');
