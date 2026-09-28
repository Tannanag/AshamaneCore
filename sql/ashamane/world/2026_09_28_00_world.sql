-- Gilneas, Leader of the Pack 14386 in phase 182: one Dark Ranger Thyala, mounted, back 30 s
-- after she falls; the Attack Mastiffs only come when whistled.
-- @touched: creature_template 36312,36405,36409; smart_scripts 36312,36405,36409; creature,creature_addon 801510,801699,801700,801654,801655,801666,801701,801702, every 36405 spawn; creature_loot_template 36312
-- Needs a restart.

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_dark_ranger_thyala', `flags_extra`=`flags_extra`|0x00200000 WHERE `entry`=36312;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_attack_mastiff' WHERE `entry` IN (36405,36409);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36312,36405,36409);

-- the mastiffs are summons, not spawns
DELETE FROM `creature_addon` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id`=36405);
DELETE FROM `creature` WHERE `id`=36405;

-- one Thyala, on her spot, mounted by the template addon
SET @gone := '801510,801699,801654,801655,801666,801701,801702';
DELETE FROM `creature` WHERE `id` IN (36312,36198) AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone) OR `guid`=801700;
UPDATE `creature` SET `spawntimesecs`=30 WHERE `guid`=801700 AND `id`=36312;

DELETE FROM `creature_loot_template` WHERE `Entry`=36312 AND `Item` IN (2070,2555,4536,5363,6150,6342,6555,9746,9762,9744,15933,4701);
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(36312,6555,0,0.49,0,1,0,1,1,''),
(36312,9746,0,0.24,0,1,0,1,1,''),
(36312,9762,0,0.23,0,1,0,1,1,''),
(36312,9744,0,0.16,0,1,0,1,1,''),
(36312,15933,0,0.16,0,1,0,1,1,''),
(36312,4701,0,0.14,0,1,0,1,1,'');
