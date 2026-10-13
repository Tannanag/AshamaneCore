-- Gilneas: Endgame 26706 - the hand-in at Keel Harbor: Lorna's yell and the survivors boarding the night elf ship.
-- The survivors are summoned per player by npc_gilneas_keel_harbor_survivor, a SmartAI subclass, so the
-- camp's other 38781 spawns keep their smart_scripts. Needs the rebuilt worldserver and a restart.

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 804851 AND 804856;
DELETE FROM `creature` WHERE `guid` BETWEEN 804851 AND 804856 AND `id`=38781;

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_keel_harbor_survivor' WHERE `entry`=38781;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_keel_harbor_lorna' WHERE `entry`=43727;

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=39625, `Emote`=0 WHERE `CreatureID`=38781 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=50609 WHERE `CreatureID`=43727 AND `GroupID`=0 AND `ID`=0;
