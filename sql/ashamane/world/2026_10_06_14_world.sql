-- Gilneas, Tal'doren: the Wells of Tal'doren open with the 1 s Opening; their lock called for the 8 s one.
-- @touched: gameobject_template 201950,201951,201952; version.cache_id

UPDATE `gameobject_template` SET `Data0`=93 WHERE `entry` IN (201950,201951,201952);
UPDATE `version` SET `cache_id`=`cache_id`+1;
