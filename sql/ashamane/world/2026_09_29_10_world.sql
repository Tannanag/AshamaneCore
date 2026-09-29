-- Gilneas, The King's Observatory 14466. The observatory and the manor grounds are area 6545, not
-- 4817, so after To Greymane Manor 14465 a player walking up to King Genn Greymane lost phase 183 and
-- could not see him; 183 now lasts on 6545 until 14466 is rewarded, as on 4817. Genn stays in the
-- observatory after the switch to 186 (group 432 = 183-186) to offer Alas, Gilneas! 14467.
-- @touched: creature 802020; spell_area 68483/6545

UPDATE `creature` SET `PhaseId`=0, `PhaseGroup`=432 WHERE `guid`=802020;

DELETE FROM `spell_area` WHERE `spell`=68483 AND `area`=6545;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `teamId`, `racemask`, `gender`, `flags`, `quest_start_status`, `quest_end_status`) VALUES
(68483, 6545, 14386, 14466, 0, -1, 0, 2, 7, 64, 43);
