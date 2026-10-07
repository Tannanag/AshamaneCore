-- Gilneas, Tempest's Reach (phase 186): Betrayal at Tempest's Reach 24592 turn-in. King Genn Greymane 37876 tells Lord
-- Godfrey 37875 it is over; Godfrey runs to the cliff and leaps off. From the reward on the player carries 61899 Force
-- Reaction 1 anywhere in Gilneas, so the watchmen, mastiffs, Walden and Ashbury (faction 1065) are friendly. The standing
-- Godfrey is in phase 196, held from The King's Observatory 14466 rewarded (when phase 186 begins) until 24592
-- rewarded. Scale 37875, 37876 to 5-20. Needs a worldserver rebuild and restart.
-- @touched: creature 802361,802449; creature_addon 802449; phase_area 4714/196; conditions 26/196/4714; spell_area 61899/4714; creature_template 37875,37876; creature_text 37875,37876; creature_template_scaling 37875,37876

-- a second Godfrey on the same spot
DELETE FROM `creature` WHERE `id`=37875 AND `guid`=802449;
DELETE FROM `creature_addon` WHERE `guid`=802449;

UPDATE `creature` SET `PhaseId`=196 WHERE `id`=37875 AND `guid`=802361;

DELETE FROM `phase_area` WHERE `AreaId`=4714 AND `PhaseId`=196;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4714,196,'Gilneas - Lord Godfrey at Tempest''s Reach until Betrayal at Tempest''s Reach rewarded');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=196 AND `SourceEntry`=4714;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,196,4714,0,0,8,0,14466,0,0,0,0,0,'','Phase 196 in Gilneas once phase 186 has begun'),
(26,196,4714,0,0,8,0,24592,0,0,1,0,0,'','Phase 196 in Gilneas until Betrayal at Tempest''s Reach rewarded');

-- flags 7: on entering the zone and at once on the reward
DELETE FROM `spell_area` WHERE `spell`=61899 AND `area`=4714;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`teamId`,`racemask`,`gender`,`flags`,`quest_start_status`,`quest_end_status`) VALUES
(61899,4714,24592,0,0,-1,0,2,7,64,0);

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_tempests_reach_genn' WHERE `entry`=37876;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_tempests_reach_godfrey' WHERE `entry`=37875;

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=38632 WHERE `CreatureID`=37876 AND `GroupID`=0 AND `ID`=0;
DELETE FROM `creature_text` WHERE `CreatureID`=37875 AND `GroupID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(37875,0,0,'No... I''d sooner die than have one of your kind for a king!',12,0,100,0,0,19631,38633,0,'Lord Godfrey - Betrayal at Tempest''s Reach turn-in');

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (37875,37876);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37875,5,20,0,0,0),
(37876,5,20,0,0,0);
