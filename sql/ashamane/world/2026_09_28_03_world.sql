-- Gilneas, Gasping for Breath 14395: carry a Drowning Watchman out of the water on your back.
-- The click shows while 14395 is in the log and you are not already carrying one.
-- @touched: creature_template 36440; conditions 18/36440/68735; spell_script_names 68737,68739,68741; creature_text 36440; creature 801747,801748,801749,801750,801769,801770,801771 + every 36440 row (spawntimesecs); creature_addon every 36440 row; gameobject 51003286-51003298 (197333); areatrigger_scripts 5542-5550,5574-5577

UPDATE `creature_template` SET `npcflag`=16777216, `ScriptName`='npc_gilneas_drowning_watchman' WHERE `entry`=36440;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=36440 AND `SourceEntry`=68735;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,36440,68735,0,0,9,0,14395,0,0,0,0,0,'','Drowning Watchman - spellclick with Gasping for Breath taken'),
(18,36440,68735,0,0,1,0,68735,0,0,1,0,0,'','Drowning Watchman - spellclick when not carrying one'),
(18,36440,68735,0,1,47,0,14395,2,0,0,0,0,'','Drowning Watchman - spellclick with Gasping for Breath complete'),
(18,36440,68735,0,1,1,0,68735,0,0,1,0,0,'','Drowning Watchman - spellclick when not carrying one');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (68737,68739,68741);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68737,'spell_gilneas_save_drowning_militia'),
(68739,'spell_gilneas_drowning_militia_dummy'),
(68741,'spell_gilneas_drowning_vehicle_exit');

DELETE FROM `creature_text` WHERE `CreatureID`=36440;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36440,0,0,'Thank you... *gasp*   I owe you my life.',12,0,100,0,0,0,36417,0,'Drowning Watchman - rescued'),
(36440,0,1,'I... I thought I was a goner.  Thanks.',12,0,100,0,0,0,36418,0,'Drowning Watchman - rescued'),
(36440,0,2,'The land gave way from under our feet...  I thought I was dead.  I owe you one.',12,0,100,0,0,0,36419,0,'Drowning Watchman - rescued');

-- Four of the six doubled watchmen go to the four spots nobody stood on; the other two go.
UPDATE `creature` SET `areaId`=5720, `position_x`=-2090.474, `position_y`=2612.577, `position_z`=-32.96537 WHERE `guid`=801748 AND `id`=36440;
UPDATE `creature` SET `areaId`=5720, `position_x`=-2086.08,  `position_y`=2571.24,  `position_z`=-27.22697 WHERE `guid`=801749 AND `id`=36440;
UPDATE `creature` SET `areaId`=5720, `position_x`=-2078.601, `position_y`=2586.965, `position_z`=-25.64573 WHERE `guid`=801750 AND `id`=36440;
UPDATE `creature` SET `areaId`=4714, `position_x`=-1901.65,  `position_y`=2673.14,  `position_z`=-25.97837 WHERE `guid`=801769 AND `id`=36440;
DELETE FROM `creature` WHERE `guid` IN (801770,801771) AND `id`=36440;
UPDATE `creature` SET `spawntimesecs`=30 WHERE `id`=36440;

-- The spawn rows' empty aura list took away the template's Drowning.
DELETE FROM `creature_addon` WHERE `guid` IN (801712,801714,801716,801718,801719,801721,801722,801723,801726,801727,801729,801731,801733,801734,801735,801736,801738,801739,801742,801743,801744,801745,801746,801748,801749,801750,801751,801752,801753,801754,801755,801757,801758,801759,801761,801763,801764,801765,801766,801767,801768,801769,801770,801771,801897,801898);

UPDATE `creature` SET `position_x`=-1940.40, `position_y`=2636.11, `position_z`=-8.76 WHERE `guid`=801747 AND `id`=36460;

-- The sparkles come with the watchman now.
DELETE FROM `gameobject_addon` WHERE `guid` IN (SELECT `guid` FROM `gameobject` WHERE `id`=197333);
DELETE FROM `gameobject` WHERE `id`=197333;

DELETE FROM `areatrigger_scripts` WHERE `entry` IN (5542,5543,5544,5545,5546,5547,5548,5549,5550,5574,5575,5576,5577);
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES
(5542,'at_gilneas_duskmist_shore_rescue'),
(5543,'at_gilneas_duskmist_shore_rescue'),
(5544,'at_gilneas_duskmist_shore_rescue'),
(5545,'at_gilneas_duskmist_shore_rescue'),
(5546,'at_gilneas_duskmist_shore_rescue'),
(5547,'at_gilneas_duskmist_shore_rescue'),
(5548,'at_gilneas_duskmist_shore_rescue'),
(5549,'at_gilneas_duskmist_shore_rescue'),
(5550,'at_gilneas_duskmist_shore_rescue'),
(5574,'at_gilneas_duskmist_shore_rescue'),
(5575,'at_gilneas_duskmist_shore_rescue'),
(5576,'at_gilneas_duskmist_shore_rescue'),
(5577,'at_gilneas_duskmist_shore_rescue');
