-- Gilneas City, Greymane Court in phase 172: the Northgate Rebels 36057 move from SmartAI to
-- npc_northgate_rebel, so the ones on the upper steps take up the stalkers fighting below them.
-- Needs the rebuilt worldserver and a restart.
-- @touched: creature_template 36057; smart_scripts 36057

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_northgate_rebel' WHERE `entry`=36057;

DELETE FROM `smart_scripts` WHERE `entryorguid`=36057 AND `source_type`=0;
