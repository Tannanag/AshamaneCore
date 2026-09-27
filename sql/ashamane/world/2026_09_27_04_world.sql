-- Duskhaven: phase 181 (68481) is cast at the Last Chance at Humanity 14375 turn-in and held
-- until Invasion 14321 is rewarded. flags 7 casts it at the reward; quest_end_status 43 is
-- "14321 not yet rewarded" (64 meant only after it). `.reload spell_area` is enough.
-- @touched: spell_area 68481

UPDATE `spell_area` SET `flags`=7, `quest_end_status`=43 WHERE `spell`=68481 AND `quest_start`=14375 AND `quest_end`=14321 AND `area` IN (4714,4786,4792,4793,4806,4807,4808,4818,5720);
