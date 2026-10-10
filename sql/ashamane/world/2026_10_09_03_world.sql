-- Gilneas: The Battle for Gilneas City 24904 - Prince Liam's speech at the Livery Outpost gate
-- Needs the rebuilt worldserver (npc_gilneas_battle_liam, player_gilneas_battle_liam) and a restart.
-- The standing Liam 802761 is in phase 197, held from Push Them Out 24676 rewarded until 24904 is
-- taken; the one who speaks is summoned per accept and has the template addon only.

DELETE FROM `creature_text` WHERE `CreatureID`=38218;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(38218,0,0,'The Forsaken think we''re weak.  A broken people.  They think we''ll roll over like a scared dog.',14,0,100,0,0,19623,37888,0,'Prince Liam Greymane - Battle speech 1'),
(38218,1,0,'How wrong they are.  We will fight them in the fields until the last trench collapses and the last cannon is silenced.',14,0,100,0,0,19624,37893,0,'Prince Liam Greymane - Battle speech 2'),
(38218,2,0,'We will fight them on the streets until the last shot is fired.  And when there''s no more ammunition, we''ll crush their skulls with the stones that pave our city.',14,0,100,0,0,19625,37891,0,'Prince Liam Greymane - Battle speech 3'),
(38218,3,0,'We will fight them in the alleys, until our knuckles are skinned and bloody and our rapiers lay on the ground shattered.',14,0,100,0,0,19626,37892,0,'Prince Liam Greymane - Battle speech 4'),
(38218,4,0,'And if we find ourselves surrounded and disarmed... wounded and without hope... we will lift our heads in defiance and spit in their faces.',14,0,100,25,0,19627,37895,0,'Prince Liam Greymane - Battle speech 5'),
(38218,5,0,'But we will... NEVER SURRENDER!!!!!',14,0,100,0,0,19628,37896,0,'Prince Liam Greymane - Battle speech 6'),
(38218,6,0,'FOR GILNEAS!!!',14,0,100,0,0,19651,37897,0,'Prince Liam Greymane - Battle speech 7, the charge');

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_battle_liam' WHERE `entry`=38218;

DELETE FROM `creature_template_addon` WHERE `entry`=38218;
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(38218,0,2409,0,0,0,1,0,0,0,0,0,0,'');

DELETE FROM `creature_template_scaling` WHERE `Entry`=38218;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38218,5,20,0,0,0);

-- zoneId/areaId 0: recomputed from the map on load.
UPDATE `creature` SET `position_x`=-1408.66, `position_y`=1260.02, `position_z`=36.51, `orientation`=1.798,
    `PhaseId`=197, `PhaseGroup`=0, `wander_distance`=0, `MovementType`=0, `zoneId`=0, `areaId`=0
WHERE `guid`=802761 AND `id`=38218;

DELETE FROM `creature_addon` WHERE `guid`=802761;
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(802761,0,2409,0,0,0,1,0,0,0,0,0,0,'72069');

DELETE FROM `phase_area` WHERE `AreaId`=4714 AND `PhaseId`=197;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4714,197,'Gilneas - Prince Liam at the Livery Outpost gate from Push Them Out rewarded until The Battle for Gilneas City taken');

-- 47 = quest state; mask 74 = in progress | complete | rewarded.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=197 AND `SourceEntry`=4714;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,197,4714,0,0,8,0,24676,0,0,0,0,0,'','Phase 197 in Gilneas once Push Them Out is rewarded'),
(26,197,4714,0,0,47,0,24904,74,0,1,0,0,'','Phase 197 in Gilneas until The Battle for Gilneas City is taken');
