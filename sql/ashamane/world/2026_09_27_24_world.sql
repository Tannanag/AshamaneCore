-- Gilneas, You Can't Take 'Em Alone 14348: Liam's shot 68559 goes back to its own visual row,
-- which the hotfix now points at a bullet.
-- @touched: spell_script_names 68559; version.hotfix_cache_id

DELETE FROM `spell_script_names` WHERE `spell_id`=68559;
UPDATE `version` SET `hotfix_cache_id`=3;
