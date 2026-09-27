-- Profession guides (Jack "All-Trades" Derrington 50247 and the ten others on menu 12180): every page
-- of the guide menus carries "Train me in X" at index 0-10, one per profession, shown only to players
-- who already have that profession and opening its trainer; nobody else sees them.
-- `.reload gossip_menu_option` and `.reload conditions`.
-- @touched: gossip_menu_option, gossip_menu_option_trainer, gossip_menu_option_action, conditions 15 (menus 12180-12199, index 0-10)

DROP TEMPORARY TABLE IF EXISTS `tmp_guide_menu`;
DROP TEMPORARY TABLE IF EXISTS `tmp_guide_prof`;
CREATE TEMPORARY TABLE `tmp_guide_menu` (`MenuId` INT UNSIGNED NOT NULL PRIMARY KEY);
CREATE TEMPORARY TABLE `tmp_guide_prof` (`OptionIndex` INT UNSIGNED NOT NULL PRIMARY KEY, `Name` VARCHAR(32) NOT NULL, `BroadcastTextId` INT UNSIGNED NOT NULL, `SkillId` INT UNSIGNED NOT NULL, `TrainerId` INT UNSIGNED NOT NULL);

INSERT INTO `tmp_guide_menu` VALUES
(12180),(12185),(12186),(12188),(12189),(12190),(12191),(12192),(12193),(12195),(12196),(12197),(12198),(12199);

INSERT INTO `tmp_guide_prof` VALUES
(0, 'Alchemy', 47109, 171, 59),
(1, 'Blacksmithing', 47110, 164, 80),
(2, 'Enchanting', 47111, 333, 51),
(3, 'Engineering', 47119, 202, 102),
(4, 'Herbalism', 47112, 182, 388),
(5, 'Inscription', 47113, 773, 387),
(6, 'Jewelcrafting', 47114, 755, 48),
(7, 'Leatherworking', 47115, 165, 103),
(8, 'Mining', 47116, 186, 389),
(9, 'Skinning', 47117, 393, 390),
(10, 'Tailoring', 47118, 197, 117);

DELETE o FROM `gossip_menu_option` o JOIN `tmp_guide_menu` m ON m.`MenuId`=o.`MenuId` WHERE o.`OptionIndex`<11;
DELETE t FROM `gossip_menu_option_trainer` t JOIN `tmp_guide_menu` m ON m.`MenuId`=t.`MenuId` WHERE t.`OptionIndex`<11;
DELETE a FROM `gossip_menu_option_action` a JOIN `tmp_guide_menu` m ON m.`MenuId`=a.`MenuId` WHERE a.`OptionIndex`<11;
DELETE c FROM `conditions` c JOIN `tmp_guide_menu` m ON m.`MenuId`=c.`SourceGroup` WHERE c.`SourceTypeOrReferenceId`=15 AND c.`SourceEntry`<11;

INSERT INTO `gossip_menu_option` (`MenuId`, `OptionIndex`, `OptionIcon`, `OptionText`, `OptionBroadcastTextId`, `OptionType`, `OptionNpcFlag`, `VerifiedBuild`)
SELECT m.`MenuId`, p.`OptionIndex`, 3, CONCAT('Train me in ', p.`Name`, '.'), p.`BroadcastTextId`, 5, 16, 0 FROM `tmp_guide_menu` m CROSS JOIN `tmp_guide_prof` p;

INSERT INTO `gossip_menu_option_trainer` (`MenuId`, `OptionIndex`, `TrainerId`)
SELECT m.`MenuId`, p.`OptionIndex`, p.`TrainerId` FROM `tmp_guide_menu` m CROSS JOIN `tmp_guide_prof` p;

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT 15, m.`MenuId`, p.`OptionIndex`, 0, 0, 7, 0, p.`SkillId`, 1, 0, 0, 0, 0, '', CONCAT('Profession guide - show Train me in ', p.`Name`, ' only if the player has it') FROM `tmp_guide_menu` m CROSS JOIN `tmp_guide_prof` p;

DROP TEMPORARY TABLE `tmp_guide_menu`;
DROP TEMPORARY TABLE `tmp_guide_prof`;
