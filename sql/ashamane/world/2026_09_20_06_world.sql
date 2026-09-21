-- Gilneas City, Merchant Square: the Gilneas City Guards 34916 of phase 170 go back
-- to the default AI and fight the Rampaging Worgen on sight again; the worgen seek
-- out the guards again too. The client hang that put the guards on ReactorAI was
-- the guards' one-shot emote held as a state (2026_09_21_00), not the fighting.
-- Needs a worldserver rebuild (script change) and restart.
-- @touched: creature_template 34916

UPDATE `creature_template` SET `AIName`='' WHERE `entry`=34916;
