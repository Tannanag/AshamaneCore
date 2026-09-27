-- Duskhaven trainers: each class trainer greets its own class with one text and everyone else
-- with the other; Loren the Fence gets her rogue text; Myriam and Almyra lose an option that led
-- nowhere; Fielding greets non-cooks with "I can teach you how to cook!" and cooks with the other
-- line; the old expert/artisan referrals are gone from the cooking and first aid menus.
-- `.reload gossip_menu`, `.reload gossip_menu_option`, `.reload npc_text` and `.reload conditions`.
-- @touched: gossip_menu 5853,5855,10837,10838,10843,14175,14176,14177,14290; gossip_menu_option 10837,10838; npc_text 14842; conditions 14

DELETE FROM `npc_text` WHERE `ID`=14842;
INSERT INTO `npc_text` (`ID`,`Probability0`,`BroadcastTextID0`,`VerifiedBuild`) VALUES
(14842,1,36070,0);

DELETE FROM `gossip_menu` WHERE `MenuId` IN (5853,5855,10837,10838,10843,14175,14176,14177);
INSERT INTO `gossip_menu` (`MenuId`,`TextId`,`VerifiedBuild`) VALUES
(5853,7015,27547),
(5853,7021,27547),
(5855,7028,27547),
(10837,14840,0),
(10837,14841,27547),
(10838,14844,0),
(10838,14845,27547),
(10843,14842,0),
(10843,14843,27547),
(14175,15028,0),
(14175,15029,27547),
(14176,14831,0),
(14176,14832,27547),
(14177,14847,27547),
(14177,14848,0);

DELETE FROM `gossip_menu_option` WHERE `MenuId` IN (10837,10838) AND `OptionIndex`=0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=14 AND `SourceGroup` IN (5853,5855,10837,10838,10843,14175,14176,14177,14290);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(14,5853,7015,0,0,7,0,185,1,0,0,0,0,'','Fielding Chesterhill - knows cooking'),
(14,5853,7021,0,0,7,0,185,1,0,1,0,0,'','Fielding Chesterhill - does not know cooking'),
(14,10837,14840,0,0,15,0,128,0,0,0,0,0,'','Myriam Spellwaker - mage'),
(14,10837,14841,0,0,15,0,128,0,0,1,0,0,'','Myriam Spellwaker - not mage'),
(14,10838,14844,0,0,15,0,16,0,0,0,0,0,'','Sister Almyra - priest'),
(14,10838,14845,0,0,15,0,16,0,0,1,0,0,'','Sister Almyra - not priest'),
(14,10843,14842,0,0,15,0,8,0,0,0,0,0,'','Loren the Fence - rogue'),
(14,10843,14843,0,0,15,0,8,0,0,1,0,0,'','Loren the Fence - not rogue'),
(14,14175,15028,0,0,15,0,4,0,0,0,0,0,'','Huntsman Blake - hunter'),
(14,14175,15029,0,0,15,0,4,0,0,1,0,0,'','Huntsman Blake - not hunter'),
(14,14176,14831,0,0,15,0,1,0,0,0,0,0,'','Sergeant Cleese - warrior'),
(14,14176,14832,0,0,15,0,1,0,0,1,0,0,'','Sergeant Cleese - not warrior'),
(14,14177,14847,0,0,15,0,256,0,0,0,0,0,'','Vitus Darkwalker - warlock'),
(14,14177,14848,0,0,15,0,256,0,0,1,0,0,'','Vitus Darkwalker - not warlock'),
(14,14290,14836,0,0,15,0,1024,0,0,0,0,0,'','Celestine of the Harvest - druid'),
(14,14290,14835,0,0,15,0,1024,0,0,1,0,0,'','Celestine of the Harvest - not druid');
