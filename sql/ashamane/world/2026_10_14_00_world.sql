-- Gilneas: Patriarch's Blessing 24679, Liam's funeral camera
-- The player rides the Gilneas Funeral Camera round Liam's coffin while Genn, Crowley, Lorna and a clone of the
-- player mourn him. Liam's body and the militia are no longer part of it.

UPDATE `creature_template` SET `ScriptName`='' WHERE `entry` IN (50880,50898,50910);
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_funeral_mourner',`minlevel`=5,`maxlevel`=20 WHERE `entry` IN (50881,51146);
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_funeral_camera',`minlevel`=5,`maxlevel`=20,`InhabitType`=4 WHERE `entry`=51083;

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (50881,51083,51146);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(50881,5,20,0,0,0),
(51083,5,20,0,0,0),
(51146,5,20,0,0,0);

-- Lorna holds her gun in one hand only.
UPDATE `creature_equip_template` SET `ItemID2`=0 WHERE `CreatureID`=50881 AND `ID`=1;

DELETE FROM `creature_text` WHERE `CreatureID` IN (50880,50881,50893,50902);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(50893,0,0,'May the Light bless the spirits of our ancestors, for they''ve chosen to allow my son to rest upon this holy ground.',12,0,100,1,0,19713,50471,0,'King Genn Greymane - funeral, first line'),
(50893,1,0,'It is here, surrounded by the heroes and patriots of Gilneas where he belongs.',12,0,100,1,0,19714,50472,0,'King Genn Greymane - funeral, second line'),
(50893,2,0,'We''ll return, Liam.  I swear this to you.',12,0,100,66,0,19715,50473,0,'King Genn Greymane - funeral, last line'),
(50881,0,0,'You were a true man of the people, Liam.  Unlike any Royal I ever met.  We''ll make them pay for this.',12,0,100,0,0,19686,44223,0,'Lorna Crowley - funeral'),
(50902,0,0,'Gilneas will remember your courage forever, Liam.',12,0,100,66,0,19497,50477,0,'Lord Darius Crowley - funeral');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (41054,94245);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(41054,'spell_gen_clone_weapon_aura'),
(94245,'spell_gilneas_funeral_custom_ride');
