-- Gilneas: the Orc Gunship 204423 rides at anchor off the Duskmist Shore, seen in every phase;
-- the flying gunship 203428 is kept for later in phase 166, which nothing grants.
-- @touched: transports 28,31; gameobject_template 204423
-- Needs a restart.

UPDATE `gameobject_template` SET `ScriptName`='go_gilneas_orc_gunship' WHERE `entry`=204423;

DELETE FROM `transports` WHERE `guid`=31 OR `entry`=204423;
INSERT INTO `transports` (`guid`,`entry`,`name`,`phaseUseFlags`,`phaseid`,`phasegroup`,`ScriptName`) VALUES
(31,204423,'Worgen area - Orc Gunship at anchor',1,0,0,'');

UPDATE `transports` SET `phaseUseFlags`=0, `phaseid`=166, `phasegroup`=0 WHERE `guid`=28 AND `entry`=203428;
