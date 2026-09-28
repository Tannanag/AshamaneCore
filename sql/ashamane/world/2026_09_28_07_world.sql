-- Gilneas, Forsaken Catapult 36283: clickable again once its Machinist is dead. Immune to players
-- and NPCs instead of not selectable, which kept the client from offering the ride.
-- @touched: creature_template 36283
-- Needs a restart.

UPDATE `creature_template` SET `unit_flags`=768 WHERE `entry`=36283;
