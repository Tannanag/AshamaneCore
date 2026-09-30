-- Gilneas, Exodus 24438. The Ogre Ambushers' Throw Boulder 72768 lands on the road in front of the
-- passing stagecoach (spell_gilneas_exodus_throw_boulder); on its own it had nowhere to land.
-- Needs the rebuilt worldserver and a restart.
-- @touched: spell_script_names 72768

DELETE FROM `spell_script_names` WHERE `spell_id`=72768 AND `ScriptName`='spell_gilneas_exodus_throw_boulder';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72768,'spell_gilneas_exodus_throw_boulder');
