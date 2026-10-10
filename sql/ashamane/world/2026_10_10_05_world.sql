-- Gilneas: The Battle for Gilneas City 24904 - Gorerot in the Military District (phase 187).
-- npc_gilneas_gorerot summons Lord Darius Crowley (npc_gilneas_battle_crowley) and eight Worgen Warriors at
-- the West end when the fight starts; the worgen ride Gorerot and are thrown off. Damaged Catapults
-- (npc_gilneas_damaged_catapult) burn once ridden and stand again 10 s after they are gone.
-- Crowley and his squad are summons now: the stacked worgen rows and Crowley's wandering row go.
-- Needs the rebuilt worldserver and a restart.

DELETE FROM `creature` WHERE `guid` IN (802707,802686,802689,802691,802693,802701,802704,802708,802711,802714,802720,802723,802728,802730,802733,802735,802738,802741,802750,802751,802755,802760,802764);
DELETE FROM `creature_addon` WHERE `guid` IN (802707,802686,802689,802691,802693,802701,802704,802708,802711,802714,802720,802723,802728,802730,802733,802735,802738,802741,802750,802751,802755,802760,802764);

-- Gorerot: back about a minute after he falls (10 s corpse, set by the script). HealthModifier 300 -> 100:
-- the catapults bring him down in about a minute and a half.
DELETE FROM `creature` WHERE `guid`=300000617;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000617,38331,654,0,0,'0',0,187,0,-1,0,0,-1701.83,1419.90,21.75,4.655,50,0,0,0,0,0,0,0,0,0,0,'',0);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_gorerot',`HealthModifier`=100 WHERE `entry`=38331;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_battle_crowley' WHERE `entry`=38415;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_damaged_catapult' WHERE `entry`=38377;

DELETE FROM `creature_text` WHERE `CreatureID`=38415;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(38415,0,0,'He''s too strong!  Use the catapults to bring him down!',14,0,100,0,0,19499,38662,0,'Lord Darius Crowley - Gorerot under a quarter health'),
(38415,1,0,'Let us join your father''s force''s, Liam.  They''ll need our help against Sylvanas.',14,0,100,0,0,19500,38361,0,'Lord Darius Crowley - Gorerot dead');

-- Feral Leap lands on Gorerot.
DELETE FROM `spell_script_names` WHERE `spell_id`=71921 AND `ScriptName`='spell_gilneas_crowley_feral_leap';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(71921,'spell_gilneas_crowley_feral_leap');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=71921;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,71921,0,0,31,0,3,38331,0,0,0,0,'','Feral Leap - Gorerot');

-- Damaged Catapults: ride only with 24904 in the log; the respawn after a ride is set by the script.
UPDATE `creature` SET `spawntimesecs`=10 WHERE `id`=38377 AND `guid` IN (802666,802672,802674,802675,802695);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=38377;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,38377,69434,0,0,9,0,24904,0,0,0,0,0,'','Damaged Catapult - ride with The Battle for Gilneas City taken');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38331,38377,38415);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38331,5,20,0,0,0),
(38377,5,20,0,0,0),
(38415,5,20,0,0,0);
