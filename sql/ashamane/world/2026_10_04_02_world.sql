-- Gilneas, Introductions Are in Order 24472: the turn-in at Prince Liam Greymane
-- Liam plants Koroth's stolen banner, a Forsaken squadron marches down to it and Koroth the
-- Hillbreaker smashes it (chapter3.cpp). The squadron and this Koroth are summoned per turn-in
-- and carry Generic Quest Invisibility 10, so only players under the reward's 95840 see them.
-- Needs a worldserver restart (creature_template_addon, ScriptName).

-- The standing copies of the fight go; the scene summons its own.
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 802085 AND 802112;
DELETE FROM `creature` WHERE `guid` BETWEEN 802085 AND 802112 AND `id` IN (37805, 37806, 37807, 37808);

UPDATE `creature_template` SET `ScriptName` = 'npc_gilneas_crash_site_liam' WHERE `entry` = 37065;
UPDATE `creature_template` SET `ScriptName` = 'npc_gilneas_forsaken_squadron' WHERE `entry` IN (37805, 37806, 37807);
UPDATE `creature_template` SET `ScriptName` = 'npc_gilneas_koroth_banner_fight' WHERE `entry` = 37808;

-- 80852 hides them, 84481 lets them see each other.
DELETE FROM `creature_template_addon` WHERE `entry` IN (37805, 37806, 37807, 37808);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(37805, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, '80852 84481'),
(37806, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, '80852 84481'),
(37807, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, '80852 84481'),
(37808, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, '80852 84481');

-- Liam roars as he walks back, not with his lines.
UPDATE `creature_text` SET `Emote` = 0, `Sound` = 19605, `BroadcastTextId` = 37410 WHERE `CreatureID` = 37065 AND `GroupID` = 0;
UPDATE `creature_text` SET `Emote` = 0, `Sound` = 19606, `BroadcastTextId` = 37411 WHERE `CreatureID` = 37065 AND `GroupID` = 1;
UPDATE `creature_text` SET `Sound` = 0, `BroadcastTextId` = 37412 WHERE `CreatureID` = 37806 AND `GroupID` = 0;
UPDATE `creature_text` SET `Sound` = 0, `BroadcastTextId` = 37409 WHERE `CreatureID` = 37808 AND `GroupID` = 0;

-- Place Banner lands on the trigger at the road; Hillbreaker AoE takes in the squadron.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (70511, 86112);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 70511, 0, 0, 31, 0, 3, 35374, 0, 0, 0, 0, '', 'Place Banner - Generic Trigger'),
(13, 1, 86112, 0, 0, 31, 0, 3, 37805, 0, 0, 0, 0, '', 'Hillbreaker AoE - Forsaken Soldier'),
(13, 1, 86112, 0, 1, 31, 0, 3, 37806, 0, 0, 0, 0, '', 'Hillbreaker AoE - Captain Asther'),
(13, 1, 86112, 0, 2, 31, 0, 3, 37807, 0, 0, 0, 0, '', 'Hillbreaker AoE - Forsaken Catapult');

-- Liam stands in 186; in phase group 372 the trigger was out of his reach.
UPDATE `creature` SET `PhaseId` = 186, `PhaseGroup` = 0 WHERE `guid` = 802033;
