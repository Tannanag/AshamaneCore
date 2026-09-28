-- Gilneas, Forsaken Catapult 36283: clickable. UNIT_FLAG_NOT_SELECTABLE kept the client from
-- offering the spell click at all; immune to players and NPCs instead, so nobody fights it.
-- @touched: creature_template 36283
-- Needs a restart.

UPDATE `creature_template` SET `unit_flags`=768 WHERE `entry`=36283;
