-- Gilneas, Losing Your Tail 24616: the Dark Scout's trap on the road north of Belysra Starbreeze.
-- Needs a worldserver restart (creature ScriptName) and 2026_10_04_00_hotfixes.sql, whose talisman
-- override only reaches clients through the cache bump below: they must fully exit and relaunch.
-- @touched: creature 802215,802216; creature_template 37953; creature_template_scaling 37953; creature_text 37953; creature_loot_template 37953; conditions 13/70797; spell_script_names 70797; spell_area 70793,49416 on 4730; creature_questender 48640/24616; version.hotfix_cache_id

-- The two trap triggers stood in the Gilneas City phases.
UPDATE `creature` SET `PhaseId`=186, `PhaseGroup`=0, `ScriptName`='npc_gilneas_dark_scout_trap' WHERE `guid` IN (802215,802216);

UPDATE `creature_template` SET `faction`=118, `minlevel`=5, `maxlevel`=20, `HealthModifier`=1.6, `BaseAttackTime`=2000, `ScriptName`='npc_gilneas_dark_scout' WHERE `entry`=37953;

DELETE FROM `creature_template_scaling` WHERE `Entry`=37953;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37953,5,20,0,0,0);

-- Type 42 = raid boss whisper.
DELETE FROM `creature_text` WHERE `CreatureID`=37953;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(37953,0,0,'Such easy prey.  Sylvanas will be most pleased!',12,0,100,0,0,0,37672,0,'Dark Scout to Player'),
(37953,1,0,'How did you--?!  It doesn''t matter -- I don''t need a trap to defeat you.',12,0,100,0,0,0,37673,0,'Dark Scout to Player'),
(37953,2,0,'Use Belysra''s Talisman to escape before the Dark Scout shoots you!$B$B|TInterface\\Icons\\inv_jewelry_talisman_10.blp:64|t',42,0,100,1,0,0,37674,0,'Dark Scout to Player');

-- Belysra's Talisman: its dummy (effect 1) reaches the Dark Scout.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=70797;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,2,70797,0,0,31,0,3,37953,0,0,0,0,'','Belysra''s Talisman - Dark Scout');

DELETE FROM `spell_script_names` WHERE `spell_id`=70797;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(70797,'spell_gilneas_belysras_talisman');

-- In the Blackwald with 24616 in the log (status 10 = incomplete or complete).
DELETE FROM `spell_area` WHERE `spell` IN (70793,49416) AND `area`=4730;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`teamId`,`racemask`,`gender`,`flags`,`quest_start_status`,`quest_end_status`) VALUES
(70793,4730,24616,0,0,-1,0,2,7,10,0),
(49416,4730,24616,0,0,-1,0,2,7,10,0);

DELETE FROM `creature_questender` WHERE `id`=48640 AND `quest`=24616;

DELETE FROM `creature_loot_template` WHERE `Entry`=37953;
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(37953,2589,0,39.39,0,1,0,1,3,''),
(37953,4540,0,3.37,0,1,0,1,1,''),
(37953,159,0,1.38,0,1,0,1,1,''),
(37953,774,0,0.87,0,1,0,1,1,''),
(37953,118,0,0.86,0,1,0,1,1,''),
(37953,2773,0,0.56,0,1,0,1,1,''),
(37953,8181,0,0.41,0,1,0,1,1,''),
(37953,3370,0,0.38,0,1,0,1,1,''),
(37953,1416,0,0.37,0,1,0,1,1,''),
(37953,4563,0,0.37,0,1,0,1,1,''),
(37953,6508,0,0.37,0,1,0,1,1,''),
(37953,1414,0,0.35,0,1,0,1,1,''),
(37953,1429,0,0.33,0,1,0,1,1,''),
(37953,2635,0,0.32,0,1,0,1,1,''),
(37953,2963,0,0.32,0,1,0,1,1,''),
(37953,3200,0,0.32,0,1,0,1,1,''),
(37953,2960,0,0.31,0,1,0,1,1,''),
(37953,1412,0,0.3,0,1,0,1,1,''),
(37953,2642,0,0.29,0,1,0,1,1,''),
(37953,4662,0,0.29,0,1,0,1,1,''),
(37953,1422,0,0.28,0,1,0,1,1,''),
(37953,2774,0,0.28,0,1,0,1,1,''),
(37953,1420,0,0.28,0,1,0,1,1,''),
(37953,3373,0,0.28,0,1,0,1,1,''),
(37953,4663,0,0.27,0,1,0,1,1,''),
(37953,1418,0,0.27,0,1,0,1,1,''),
(37953,768,0,0.27,0,1,0,1,1,''),
(37953,1417,0,0.27,0,1,0,1,1,''),
(37953,2138,0,0.26,0,1,0,1,1,''),
(37953,1411,0,0.26,0,1,0,1,1,''),
(37953,1430,0,0.26,0,1,0,1,1,''),
(37953,818,0,0.25,0,1,0,1,1,''),
(37953,4541,0,0.25,0,1,0,1,1,''),
(37953,1415,0,0.24,0,1,0,1,1,''),
(37953,1425,0,0.24,0,1,0,1,1,''),
(37953,1419,0,0.23,0,1,0,1,1,''),
(37953,4658,0,0.23,0,1,0,1,1,''),
(37953,1431,0,0.22,0,1,0,1,1,''),
(37953,1413,0,0.21,0,1,0,1,1,''),
(37953,4666,0,0.21,0,1,0,1,1,''),
(37953,1427,0,0.21,0,1,0,1,1,''),
(37953,2648,0,0.21,0,1,0,1,1,''),
(37953,2643,0,0.2,0,1,0,1,1,''),
(37953,6520,0,0.2,0,1,0,1,1,''),
(37953,2212,0,0.19,0,1,0,1,1,''),
(37953,3190,0,0.19,0,1,0,1,1,''),
(37953,1433,0,0.19,0,1,0,1,1,''),
(37953,2213,0,0.19,0,1,0,1,1,''),
(37953,15895,0,0.19,0,1,0,1,1,''),
(37953,767,0,0.19,0,1,0,1,1,''),
(37953,2968,0,0.19,0,1,0,1,1,''),
(37953,2645,0,0.18,0,1,0,1,1,''),
(37953,4665,0,0.18,0,1,0,1,1,''),
(37953,2455,0,0.18,0,1,0,1,1,''),
(37953,4659,0,0.17,0,1,0,1,1,''),
(37953,858,0,0.17,0,1,0,1,1,''),
(37953,1423,0,0.17,0,1,0,1,1,''),
(37953,2959,0,0.17,0,1,0,1,1,''),
(37953,3214,0,0.17,0,1,0,1,1,''),
(37953,2646,0,0.16,0,1,0,1,1,''),
(37953,3641,0,0.16,0,1,0,1,1,''),
(37953,1438,0,0.15,0,1,0,1,1,''),
(37953,2598,0,0.14,0,1,0,1,1,''),
(37953,2140,0,0.13,0,1,0,1,1,''),
(37953,6509,0,0.12,0,1,0,1,1,''),
(37953,3189,0,0.12,0,1,0,1,1,''),
(37953,4561,0,0.11,0,1,0,1,1,''),
(37953,8180,0,0.11,0,1,0,1,1,''),
(37953,727,0,0.11,0,1,0,1,1,''),
(37953,2958,0,0.11,0,1,0,1,1,''),
(37953,6513,0,0.11,0,1,0,1,1,''),
(37953,8179,0,0.11,0,1,0,1,1,''),
(37953,4562,0,0.1,0,1,0,1,1,''),
(37953,8178,0,0.1,0,1,0,1,1,''),
(37953,9742,0,0.1,0,1,0,1,1,'');

UPDATE `version` SET `hotfix_cache_id`=4;
