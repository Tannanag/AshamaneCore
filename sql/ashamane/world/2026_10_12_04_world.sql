-- Gilneas: Patriarch's Blessing 24679, Aderic's Tomb and Liam's funeral
-- Aderic's Tomb is the spell focus Place Blessed Offerings 72853 needs. Placing the offerings has Genn, Lorna,
-- Crowley and four militia gather round Liam at the tomb for that player only. PhaseGroup 503 = 188, 189, 191, 192.

DELETE FROM `gameobject` WHERE `guid`=300000134;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`isActive`,`ScriptName`,`VerifiedBuild`) VALUES
(300000134,201964,654,4714,4727,'0',0,0,503,-1,-1647.23,1902.14,31.81,0.419,0,0,0.2079709,0.9781350,120,255,1,0,'',0);

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_funeral_mourner',`minlevel`=5,`maxlevel`=20 WHERE `entry` IN (50880,50893,50898,50902,50910);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (50880,50893,50898,50902,50910);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(50880,5,20,0,0,0),
(50893,5,20,0,0,0),
(50898,5,20,0,0,0),
(50902,5,20,0,0,0),
(50910,5,20,0,0,0);

DELETE FROM `creature_text` WHERE `CreatureID` IN (50880,50893,50902);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(50893,0,0,'May the Light bless the spirits of our ancestors, for they''ve chosen to allow my son to rest upon this holy ground.',12,0,100,1,0,19713,50471,0,'King Genn Greymane - funeral, first line'),
(50893,1,0,'It is here, surrounded by the heroes and patriots of Gilneas where he belongs.',12,0,100,1,0,19714,50472,0,'King Genn Greymane - funeral, second line'),
(50893,2,0,'We''ll return, Liam.  I swear this to you.',12,0,100,0,0,19715,50473,0,'King Genn Greymane - funeral, kneeling'),
(50880,0,0,'You were a true man of the people, Liam.  Unlike any Royal I ever met.  We''ll make them pay for this.',12,0,100,1,0,19686,0,0,'Lorna Crowley - funeral'),
(50902,0,0,'Gilneas will remember your courage forever, Liam.',12,0,100,1,0,19497,50477,0,'Lord Darius Crowley - funeral');

DELETE FROM `spell_script_names` WHERE `spell_id`=72853;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72853,'spell_gilneas_place_blessed_offerings');
