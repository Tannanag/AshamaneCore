-- Gilneas, Horrid Abomination 36231: Restitching emote.
-- @touched: creature_text 36231 group 1

DELETE FROM `creature_text` WHERE `CreatureID`=36231 AND `GroupID`=1;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36231,1,0,'%s''s wounds begin to heal.',16,0,100,0,0,0,36488,0,'Horrid Abomination - Restitching');
