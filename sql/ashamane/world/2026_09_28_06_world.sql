-- Gilneas, Forsaken Catapult 36283: not selectable and immune to players again. The ride is offered
-- through its interact spell (69434, set by npc_forsaken_catapult) instead of the selectable flag.
-- @touched: creature_template 36283
-- Needs a restart.

UPDATE `creature_template` SET `unit_flags`=33554688 WHERE `entry`=36283;
