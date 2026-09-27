-- Duskhaven to Greymane Manor: the phase chain after 181 is cast at each turn-in.
-- 182 (68482) from Invasion 14321 until Leader of the Pack 14386 is rewarded;
-- 183 (68483) from Leader of the Pack 14386 (not 14396) until To Greymane Manor 14465
-- (at Greymane Manor 4817, until The King's Observatory 14466); 186 (69484) from
-- The King's Observatory 14466 (not 14467).
-- quest_end_status 43 = end quest not yet rewarded. `.reload spell_area` is enough.
-- @touched: spell_area 68482,68483,69484

UPDATE `spell_area` SET `flags`=7, `quest_end`=14386, `quest_end_status`=43 WHERE `spell`=68482 AND `quest_start`=14321 AND `area` IN (4714,4786,4792,4793,4806,4807,4808,4818,5720);
UPDATE `spell_area` SET `flags`=7, `quest_start`=14386, `quest_end_status`=43 WHERE `spell`=68483 AND `quest_start` IN (14396,14386) AND `area` IN (4714,4786,4792,4793,4806,4807,4808,4817,4818,5720);
UPDATE `spell_area` SET `quest_end`=14466 WHERE `spell`=68483 AND `quest_start`=14386 AND `area`=4817;
UPDATE `spell_area` SET `flags`=7, `quest_start`=14466 WHERE `spell`=69484 AND `quest_start` IN (14467,14466) AND `area` IN (4714,4730,4731,4732,4734,4787,4788,4794,4817,4842,6545);
