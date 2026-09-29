-- Gilneas: Sebastian Hayward 36456 stays out of his brothers' fights with the Forsaken
-- Castaways beside him. Needs a restart.
-- @touched: creature_template 36456

UPDATE `creature_template` SET `AIName`='PassiveAI' WHERE `entry`=36456;
