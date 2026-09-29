-- Gilneas, Forsaken Machinist 36292: passive in his catapult seat; he neither aggroes nor fights back.
-- @touched: creature_template 36292
-- Needs a restart.

UPDATE `creature_template` SET `AIName`='PassiveAI' WHERE `entry`=36292;
