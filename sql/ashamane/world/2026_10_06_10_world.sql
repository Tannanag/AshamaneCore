-- Gilneas, the mines (phase 186), Liberation Day 24575: every Forsaken Slavedriver killed while the quest is open drops
-- a Slaver's Key. Each of the 18 Enslaved Villagers works beside its own Ball and Chain; a key opens the chain, the
-- villager stops mining, says a line, runs off and is gone, back 31 s later. The chain goes 1.2 s after it opens and is
-- back 36 s after that. 11 villagers stacked on the same spots are removed. Needs a restart and the new worldserver.
-- The chain's addon flag 32 (NODESPAWN) keeps the core from fading it at once; go_gilneas_ball_and_chain does it.
-- @touched: creature 802623,802629,802631,802632,802634,802635,802637,802641,802643,802655,802657; creature_addon 802548,802553,802558,802559,802561,802569,802570,802575,802580,802582,802585,802588,802590,802595,802598,802600,802621,802627; gameobject 300000088-300000105; creature_loot_template 37701/49881; creature_template 37694; gameobject_template 201775; gameobject_template_addon 201775; creature_text 37694; conditions 13/70354; creature_template_scaling 37694

-- Slaver's Key 49881
UPDATE `creature_loot_template` SET `Chance`=100, `QuestRequired`=1 WHERE `Entry`=37701 AND `Item`=49881;

-- Ball and Chain 201775
UPDATE `gameobject_template` SET `ScriptName`='go_gilneas_ball_and_chain' WHERE `entry`=201775;
DELETE FROM `gameobject_template_addon` WHERE `entry`=201775;
INSERT INTO `gameobject_template_addon` (`entry`,`faction`,`flags`,`mingold`,`maxgold`,`WorldEffectID`) VALUES
(201775,0,32,0,0,0);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 300000088 AND 300000105;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000088,201775,654,4714,4732,'0',0,186,0,-1,-1187.8524,870.61115,23.513315,5.916668,0,0,-0.182235,0.983255,36,255,1,0,'',0),
(300000089,201775,654,4714,4732,'0',0,186,0,-1,-1187.4132,1057.868,36.53125,4.520403,0,0,-0.771625,0.636078,36,255,1,0,'',0),
(300000090,201775,654,4714,4732,'0',0,186,0,-1,-1183.5365,951.75,28.46598,1.989672,0,0,0.83867,0.54464,36,255,1,0,'',0),
(300000091,201775,654,4714,4732,'0',0,186,0,-1,-1170.0903,870.2778,23.60718,1.989672,0,0,0.83867,0.54464,36,255,1,0,'',0),
(300000092,201775,654,4714,4732,'0',0,186,0,-1,-1166.731,1026.0903,43.7643,1.989672,0,0,0.83867,0.54464,36,255,1,0,'',0),
(300000093,201775,654,4714,4732,'0',0,186,0,-1,-1147.9514,1024.9757,43.16725,0.767944,0,0,0.374606,0.927184,36,255,1,0,'',0),
(300000094,201775,654,4714,4732,'0',0,186,0,-1,-1139.0747,954.6389,41.421253,0.872664,0,0,0.422618,0.906308,36,255,1,0,'',0),
(300000095,201775,654,4714,4732,'0',0,186,0,-1,-1112.5695,931.191,40.862247,5.166176,0,0,-0.529919,0.848048,36,255,1,0,'',0),
(300000096,201775,654,4714,4732,'0',0,186,0,-1,-1097.033,835.92017,36.759205,4.939284,0,0,-0.622514,0.782609,36,255,1,0,'',0),
(300000097,201775,654,4714,4732,'0',0,186,0,-1,-1094.5399,991.42535,46.328724,4.01426,0,0,-0.906307,0.422619,36,255,1,0,'',0),
(300000098,201775,654,4714,4732,'0',0,186,0,-1,-1082.7673,907.5643,36.938988,3.159062,0,0,-0.999962,0.008735,36,255,1,0,'',0),
(300000099,201775,654,4714,4732,'0',0,186,0,-1,-1075.5521,942.1268,40.091846,4.485496,0,0,-0.782608,0.622515,36,255,1,0,'',0),
(300000100,201775,654,4714,4732,'0',0,186,0,-1,-1071.7535,874.5226,36.28397,4.939284,0,0,-0.622514,0.782609,36,255,1,0,'',0),
(300000101,201775,654,4714,4732,'0',0,186,0,-1,-1064.066,849.77954,36.50667,4.939284,0,0,-0.622514,0.782609,36,255,1,0,'',0),
(300000102,201775,654,4714,4732,'0',0,186,0,-1,-1057.8993,928.2465,41.19948,4.939284,0,0,-0.622514,0.782609,36,255,1,0,'',0),
(300000103,201775,654,4714,4732,'0',0,186,0,-1,-1052.9879,965.23956,44.932674,4.01426,0,0,-0.906307,0.422619,36,255,1,0,'',0),
(300000104,201775,654,4714,4732,'0',0,186,0,-1,-1018.9948,997.10767,40.722034,4.520403,0,0,-0.771625,0.636078,36,255,1,0,'',0),
(300000105,201775,654,4714,4732,'0',0,186,0,-1,-1015.9896,980.6684,39.476883,2.373644,0,0,0.927183,0.374608,36,255,1,0,'',0);

-- Rescue Enslaved Villager 70354 picks the villager beside the chain
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=70354;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,70354,0,0,31,0,3,37694,0,0,0,0,'','Rescue Enslaved Villager - Enslaved Villager');

-- Enslaved Villager 37694
DELETE FROM `creature` WHERE `id`=37694 AND `guid` IN (802623,802629,802631,802632,802634,802635,802637,802641,802643,802655,802657);
DELETE FROM `creature_addon` WHERE `guid` IN (802623,802629,802631,802632,802634,802635,802637,802641,802643,802655,802657);
UPDATE `creature_addon` SET `emote`=233 WHERE `guid` IN (802548,802553,802558,802559,802561,802569,802570,802575,802580,802582,802585,802588,802590,802595,802598,802600,802621,802627);

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_enslaved_villager' WHERE `entry`=37694;

DELETE FROM `creature_text` WHERE `CreatureID`=37694;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(37694,0,0,'It''s true then?  Even those afflicted by the Curse are fighting the Forsaken!',12,0,100,0,0,0,37238,0,'Enslaved Villager'),
(37694,0,1,'The Forsaken will pay for what they''ve done!',12,0,100,0,0,0,37239,0,'Enslaved Villager');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37694;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37694,5,20,0,0,0);
