-- Gilneas, You Can't Take 'Em Alone 14348: Liam's shot at a kegged abomination flies a bullet.
-- @touched: spell_script_names 68559

DELETE FROM `spell_script_names` WHERE `spell_id`=68559;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68559,'spell_gilneas_liam_shoot_abomination');
