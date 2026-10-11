-- Gilneas: The Hunt For Sylvanas 24902 - Sylvanas meets General Warhowl on the cathedral wall.
-- Tobias's leap into the water summons the three for the player; the scene is in
-- npc_gilneas_hunt_*. The quest now completes only on Sylvanas's last line, not on accept.
-- Needs the rebuilt worldserver and a restart.

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_hunt_sylvanas',`minlevel`=5,`maxlevel`=20 WHERE `entry`=38530;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_hunt_general_warhowl',`minlevel`=5,`maxlevel`=20 WHERE `entry`=38533;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_hunt_high_executor_crenshaw',`minlevel`=5,`maxlevel`=20 WHERE `entry`=38537;

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38530,38533,38537);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38530,5,20,0,0,0),
(38533,5,20,0,0,0),
(38537,5,20,0,0,0);

UPDATE `quest_template_addon` SET `SpecialFlags`=`SpecialFlags`|2 WHERE `ID`=24902;

UPDATE `creature_text` SET `Sound`=20492,`Emote`=1,`BroadcastTextId`=38422 WHERE `CreatureID`=38530 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=20493,`Emote`=0,`BroadcastTextId`=38423 WHERE `CreatureID`=38530 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=20494,`Emote`=0,`BroadcastTextId`=38424 WHERE `CreatureID`=38530 AND `GroupID`=2 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=20495,`Emote`=0,`BroadcastTextId`=38425 WHERE `CreatureID`=38530 AND `GroupID`=3 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=22620,`Emote`=1,`BroadcastTextId`=38426 WHERE `CreatureID`=38533 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=22621,`Emote`=274,`BroadcastTextId`=38427 WHERE `CreatureID`=38533 AND `GroupID`=1 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=22622,`Emote`=66,`BroadcastTextId`=38428 WHERE `CreatureID`=38533 AND `GroupID`=2 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=20917,`Emote`=66,`BroadcastTextId`=38440 WHERE `CreatureID`=38537 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=20918,`Emote`=66,`BroadcastTextId`=38441 WHERE `CreatureID`=38537 AND `GroupID`=1 AND `ID`=0;
