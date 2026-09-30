-- Gilneas, Exodus 24438. Update Zone Auras DEMON CREATOR 89180 reaches the player who put the coach
-- out, and Eject Passenger 1 77946 puts the carriage's first-seat passenger off.
-- Needs the rebuilt worldserver and a restart.
-- @touched: spell_script_names 89180,77946

DELETE FROM `spell_script_names` WHERE `spell_id` IN (89180,77946) AND `ScriptName` IN ('spell_gilneas_exodus_update_zone_auras','spell_gilneas_exodus_eject_passenger');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(89180,'spell_gilneas_exodus_update_zone_auras'),
(77946,'spell_gilneas_exodus_eject_passenger');
