-- Gilneas City, Merchant Square: the Merchant Square Door 195327 swings open on the
-- knock, closes 15 s later and stays where it is, ready for the next knock. Without
-- the no-despawn flag on the template addon the close runs on into the despawn
-- animation and a flag reset, which the door never shows. The flag is already on the
-- live object at load, so nothing changes on the wire before the first knock.
-- Needs a restart.
-- @touched: gameobject_template_addon 195327

UPDATE `gameobject_template_addon` SET `flags`=36 WHERE `entry`=195327;
