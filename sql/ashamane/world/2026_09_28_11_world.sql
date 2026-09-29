-- Gilneas: the flooded coast (terrain 655) replaces the intact one (638) when Leader of the Pack
-- 14386 is rewarded, not when As the Land Shatters 14396 is taken.
-- @touched: conditions 25/638, 25/655

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=25 AND `SourceEntry` IN (638,655) AND `ConditionTypeOrReference`=47 AND `ConditionValue1` IN (14386,14396);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(25,0,638,0,0,47,0,14386,64,0,1,0,0,'','Gilneas - intact coast until Leader of the Pack is rewarded'),
(25,0,655,0,0,47,0,14386,64,0,0,0,0,'','Gilneas - flooded coast once Leader of the Pack is rewarded');
