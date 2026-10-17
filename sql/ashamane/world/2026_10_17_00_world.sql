-- Gilneas City, Merchant Square: Prince Liam Greymane 34850 keeps quiet while a nearby player watches the race intro cinematic
-- The address loop moves from SmartAI into npc_prince_liam_greymane_merchant_square. Needs a worldserver restart.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_prince_liam_greymane_merchant_square' WHERE `entry`=34850;

DELETE FROM `smart_scripts` WHERE `entryorguid`=34850 AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=3485000 AND `source_type`=9;
