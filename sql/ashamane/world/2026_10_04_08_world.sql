-- Gilneas, Rygna 37045 (Queen-Sized Troubles 24501): one spawn in her lair, back ~3.5 min after a
-- looted kill (elite corpse 300 s, halved when looted, + 60). Poison and Sticky Webbing in combat;
-- twice an Ogre Minion's health; scales 5-20; drops at their Wowhead rates. Needs a restart.

-- duplicate of 802212 on the same spot
DELETE FROM `creature` WHERE `id`=37045 AND `guid`=802224;
DELETE FROM `creature_addon` WHERE `guid`=802224;

UPDATE `creature` SET `spawntimesecs`=60 WHERE `guid`=802212 AND `id`=37045;

UPDATE `creature_template` SET `HealthModifier`=2 WHERE `entry`=37045;

DELETE FROM `creature_template_scaling` WHERE `Entry`=37045;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37045,5,20,0,0,0);

-- cast flags 32 = only if the target lacks the aura
DELETE FROM `smart_scripts` WHERE `entryorguid`=37045 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37045,0,0,0,0,0,100,0,5000,8000,12000,15000,0,'',11,69964,32,0,0,0,0,2,0,0,0,0,0,0,0,'Rygna - In combat - Cast Poison on victim'),
(37045,0,1,0,0,0,100,0,8000,11000,18000,22000,0,'',11,75530,32,0,0,0,0,2,0,0,0,0,0,0,0,'Rygna - In combat - Cast Sticky Webbing on victim');

-- loot
DELETE FROM `creature_loot_template` WHERE `Entry`=37045 AND `Item` IN (2553,3370,6271,6342,9761,1476,62530,3167,1288,818,7100);
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(37045,1476,0,4.34,0,1,0,1,1,'Snapped Spider Limb'),
(37045,62530,0,1.65,0,1,0,1,1,'Spider Hair'),
(37045,3167,0,0.93,0,1,0,1,1,'Thick Spider Hair'),
(37045,1288,0,0.39,0,1,0,1,1,'Large Venom Sac'),
(37045,818,0,0.16,0,1,0,1,1,'Tigerseye'),
(37045,7100,0,0.15,0,1,0,1,1,'Sticky Ichor');
UPDATE `creature_loot_template` SET `Chance`=79.5 WHERE `Entry`=37045 AND `Item`=7101;
UPDATE `creature_loot_template` SET `Chance`=0.13 WHERE `Entry`=37045 AND `Item`=767;
UPDATE `creature_loot_template` SET `Chance`=0.06 WHERE `Entry`=37045 AND `Item`=5069;
UPDATE `creature_loot_template` SET `Chance`=0.04 WHERE `Entry`=37045 AND `Item`=9743;
