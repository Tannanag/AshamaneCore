-- Gilneas City, Save Krennan Aranas 14293: Krennan hangs in the tree by the neck, and the
-- rescued Krennan 35907 is the one Rescue Krennan summons, not a rider from the start.
-- The horse runs on npc_greymanes_horse (ScriptName outranks AIName), so its SmartAI rows
-- and waypoints never ran. creature_addon: needs a worldserver restart.
-- @touched: creature_addon 20556808

DELETE FROM `vehicle_template_accessory` WHERE `entry`=35905 AND `accessory_entry`=35907;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=35905 AND `spell_id`=63151;

UPDATE `creature_template` SET `AIName`='' WHERE `entry`=35905;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35905 AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=3590500 AND `source_type`=9;
DELETE FROM `waypoints` WHERE `entry`=35905;

-- 472 = STATE_STRANGULATE
UPDATE `creature_addon` SET `emote`=472 WHERE `guid`=20556808;

UPDATE `creature_text` SET `Sound`=20921 WHERE `CreatureID`=35753 AND `GroupID`=0 AND `ID`=0;
