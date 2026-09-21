-- Client cache version 7 → 8: the Merchant Square Door 195327 changed its lock
-- (2026_09_21_01), and the client keeps gameobject query answers in its cache until
-- this id changes, so it kept knocking with the generic Opening spell 6477 for the
-- old lock instead of 67869 Knocking.
-- Needs a restart.
-- @touched: version

UPDATE `version` SET `cache_id`=8;
