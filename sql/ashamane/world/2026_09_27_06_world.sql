-- Duskhaven Villager 36453: the two lines a villager may say when a quake shakes Duskhaven
-- (map_gilneas_duskhaven_quakes). `.reload creature_text` is enough.
-- @touched: creature_text 36453

DELETE FROM `creature_text` WHERE `CreatureID`=36453 AND `GroupID` IN (0,1);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36453,0,0,'Oh, no.  Not another one!',12,0,100,0,0,0,36588,0,'Duskhaven Villager - quake'),
(36453,1,0,'The end is upon us!',12,0,100,0,0,0,36589,0,'Duskhaven Villager - quake');
