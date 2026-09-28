-- Gilneas, Forsaken Catapult 36283: Horde and not selectable while its Machinist is aboard;
-- npc_forsaken_catapult turns it friendly (35) and clickable when he dies, and back when its rider
-- is out.
-- @touched: creature_template 36283
-- Needs a restart.

UPDATE `creature_template` SET `faction`=1735, `unit_flags`=33554688 WHERE `entry`=36283;
