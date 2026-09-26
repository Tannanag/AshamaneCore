-- Last Chance at Humanity: the player casts the reward spell, which lifts the stockade lock.
-- @touched: quest_template 14375; spell_script_names 68639

UPDATE `quest_template` SET `Flags`=2097160 WHERE `ID`=14375;

DELETE FROM `spell_script_names` WHERE `spell_id`=68639;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68639,'spell_gilneas_forcecast_worgen_intro_completion');
