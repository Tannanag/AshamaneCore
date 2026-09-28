-- Gilneas, You Can't Take 'Em Alone 14348: Liam's shot 68559 flies a bullet.
-- Its visual row points at SpellVisual 10208, the one of Shoot 6660.
-- Needs a worldserver restart and 2026_09_27_24_world.sql's cache bump.

DELETE FROM `spell_x_spell_visual` WHERE `ID`=29166;
INSERT INTO `spell_x_spell_visual` (`SpellVisualID`,`ID`,`Probability`,`CasterPlayerConditionID`,`CasterUnitConditionID`,`ViewerPlayerConditionID`,`ViewerUnitConditionID`,`SpellIconFileID`,`ActiveIconFileID`,`Flags`,`DifficultyID`,`Priority`,`SpellID`,`VerifiedBuild`) VALUES
(10208,29166,1,0,0,0,0,0,0,0,0,0,68559,0);

DELETE FROM `hotfix_data` WHERE `TableHash`=0x27B7A01A AND `RecordId`=29166;
INSERT INTO `hotfix_data` (`TableHash`,`RecordId`,`Deleted`) VALUES
(0x27B7A01A,29166,0);
