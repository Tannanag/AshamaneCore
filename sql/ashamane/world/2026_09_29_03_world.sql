-- Gilneas, Grandma's Cat 14401: Chance 36459 on its spot once, clickable with the quest taken;
-- the click brings Lucius the Cruel 36461 and a worgen Grandma Wahl 36458 in
-- (npc_gilneas_chance, npc_gilneas_lucius_the_cruel, npc_gilneas_grandma_wahl in
-- Gilneas/chapter2.cpp), so neither stands there as a spawn. Grandma at her house is unarmed;
-- the one who comes for the cat carries the rolling pin. Lucius drops what Wowhead lists and
-- Chance even when Grandma deals the blows. Grandma Wahl offers the quest only once I Can't
-- Wear This 14400 is done. Needs a worldserver rebuild and restart.
-- @touched: creature,creature_addon 801834,801906,801956,801836,801901,801893,801903; creature_template 36458,36459,36461; creature_equip_template 36458; npc_spellclick_spells 36459; conditions 18/36459/68743, 13/1/69300; creature_text 36458,36461; creature_loot_template 36461; quest_template_addon 14401

-- Chance once; Lucius and the second Grandma only as the scene's summons
DELETE FROM `creature` WHERE `guid` IN (801906,801956) AND `id`=36459;
DELETE FROM `creature` WHERE `guid` IN (801836,801901) AND `id`=36461;
DELETE FROM `creature` WHERE `guid`=801903 AND `id`=36458;
DELETE FROM `creature_addon` WHERE `guid` IN (801906,801956,801836,801901,801903);

-- equipment 2 is empty; summons load 1
DELETE FROM `creature_equip_template` WHERE `CreatureID`=36458 AND `ID`=2;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`AppearanceModID1`,`ItemVisual1`,`ItemID2`,`AppearanceModID2`,`ItemVisual2`,`ItemID3`,`AppearanceModID3`,`ItemVisual3`,`VerifiedBuild`) VALUES
(36458,2,0,0,0,0,0,0,0,0,0,0);
UPDATE `creature` SET `equipment_id`=2 WHERE `guid`=801893 AND `id`=36458;

UPDATE `creature_template` SET `npcflag`=16777216, `ScriptName`='npc_gilneas_chance' WHERE `entry`=36459;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_lucius_the_cruel', `flags_extra`=`flags_extra`|2097152 WHERE `entry`=36461;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_grandma_wahl' WHERE `entry`=36458;

UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=36459 AND `spell_id`=68743;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=36459 AND `SourceEntry`=68743;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=69300;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,36459,68743,0,0,9,0,14401,0,0,0,0,0,'','Chance - spellclick with Grandma''s Cat taken'),
(13,1,69300,0,0,31,0,3,36461,0,0,0,0,'','Make Lucius Vulnerable - Lucius the Cruel');

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=36420 WHERE `CreatureID`=36461 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=36421 WHERE `CreatureID`=36458 AND `GroupID`=0 AND `ID`=0;

DELETE FROM `creature_loot_template` WHERE `Entry`=36461;
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(36461,49281,0,100,1,1,0,1,1,'Chance the Cat'),
(36461,2589,0,0.18,0,1,0,1,1,'Linen Cloth'),
(36461,9754,0,0.13,0,1,0,1,1,'Nomad Cloak'),
(36461,2960,0,0.01,0,1,0,1,1,'Journeyman''s Gloves');

UPDATE `quest_template_addon` SET `PrevQuestID`=14400 WHERE `ID`=14401;
