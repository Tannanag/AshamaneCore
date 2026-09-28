-- Gilneas, Forsaken Catapults 36283 and Forsaken Machinists 36292 in phase 182: one catapult per
-- spot with its Machinist, boulders at the farmstead, and the player's launch onto the ships.
-- @touched: creature_template 36283; vehicle_template_accessory 36283; creature,creature_addon 801354,801355,801358,801363,801365,801367,801371,801372,801374,801375,801386,801387,801391,801392,801415,801417,801435,801436,801492,801493,801537,801538,801541,801542,801563,801566,801567,801572,801574,801576,801579,801585,801591,801593,801599,801602,801614,801623,801640,801641; conditions 13/68591,68659; spell_script_names 68591,68659,69434; creature_text 36283
-- Needs a restart.

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_forsaken_catapult' WHERE `entry`=36283;

-- summontype 0 unsummoned the Machinist on its first update; its corpse lies two minutes
UPDATE `vehicle_template_accessory` SET `summontype`=6, `summontimer`=120000 WHERE `entry`=36283 AND `accessory_entry`=36292;

-- the second and third row on a spot; the Machinists are the catapult's accessory
SET @gone := '801542,801614,801602,801537,801623,801415,801579,801492,801563,801566,801641,801435,801572,801354,801358,801365,801371,801375,801386,801392,801417,801436,801493,801538,801541,801567,801574,801576,801585,801591,801593,801599,801640';
DELETE FROM `creature` WHERE `id` IN (36283,36292) AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

UPDATE `creature` SET `spawntimesecs`=60 WHERE `id`=36283;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (68591,68659);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,68591,0,0,31,0,3,36286,0,0,0,0,'','Fiery Boulder - Generic Trigger LAB - Multiphase (Gigantic AOI)'),
(13,1,68591,0,1,31,0,3,36449,0,0,0,0,'','Fiery Boulder - Generic Trigger LAB - Multiphase (Gigantic)'),
(13,1,68659,0,0,31,0,3,36286,0,0,0,0,'','Launch - Generic Trigger LAB - Multiphase (Gigantic AOI)');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (68591,68659,69434);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(68591,'spell_gilneas_fiery_boulder'),
(68659,'spell_gilneas_catapult_launch'),
(69434,'spell_gilneas_ride_forsaken_catapult');

DELETE FROM `creature_text` WHERE `CreatureID`=36283;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36283,0,0,'You must return to the Duskmist Shore!',42,0,100,0,0,0,50651,0,'Forsaken Catapult - driven off the shore');
