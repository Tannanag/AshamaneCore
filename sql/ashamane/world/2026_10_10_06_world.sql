-- Gilneas: The Battle for Gilneas City 24904 - Sylvanas in the cathedral square (phase 187).
-- npc_gilneas_battle_sylvanas is shielded by the Soultethered Banshees (npc_gilneas_soultethered_banshee),
-- summons King Genn Greymane (npc_gilneas_battle_genn) with nine militia when a fight starts, and under 40 %
-- runs the end: the wail, Prince Liam (npc_gilneas_battle_liam_sylvanas), the credit, Shoot Liam.
-- Genn, Liam and Genn's militia are summons now: their standing rows go.
-- Lorna Crowley and her two worgen are seen from the credit on: phase 191 in Gilneas City while 24904 is
-- complete, PhaseGroup 580 = {188,189,190,191} (580 also holds 189: keep that in mind when 189 is granted).
-- Needs the rebuilt worldserver and a restart.

DELETE FROM `creature` WHERE `guid` IN (802822,802823,802824,802825,802826,802827,802828,802829,802830,802831,802832,802833,802834,802835,802836,802837,802838,802839,802840,802841,802842,802843,802844,802845,802846,802847,802848,802849,802851);
DELETE FROM `creature_addon` WHERE `guid` IN (802822,802823,802824,802825,802826,802827,802828,802829,802830,802831,802832,802833,802834,802835,802836,802837,802838,802839,802840,802841,802842,802843,802844,802845,802846,802847,802848,802849,802851);

-- Sylvanas can be attacked (no IMMUNE_TO_PC). HealthModifier 100 -> 29.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_battle_sylvanas',`unit_flags`=32832,`HealthModifier`=29 WHERE `entry`=38469;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_battle_genn' WHERE `entry`=38470;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_soultethered_banshee' WHERE `entry`=38473;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_gilneas_battle_liam_sylvanas' WHERE `entry`=38474;
UPDATE `creature` SET `spawntimesecs`=30 WHERE `guid`=802781 AND `id`=38469;

DELETE FROM `creature_text` WHERE `CreatureID` IN (38469,38470,38474);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(38469,0,0,'Enough!',14,0,100,0,0,0,38366,0,'Lady Sylvanas Windrunner - under 40 %'),
(38469,1,0,'Let''s see how brave Gilneas gets on without its stubborn leader!',14,0,100,0,0,0,38368,0,'Lady Sylvanas Windrunner - after the wail'),
(38469,2,0,'Such a waste.  That arrow''s poison was not meant to be wasted on your whelp.  We''ll meet again, Genn!',12,0,100,0,0,0,38370,0,'Lady Sylvanas Windrunner - Liam shot'),
(38470,0,0,'Block their retreat, Liam!  We''ve got them right where we want them!',14,0,100,0,0,19725,38364,0,'King Genn Greymane - on his way in'),
(38470,1,0,'SYLVANAS!!',14,0,100,0,0,19726,38365,0,'King Genn Greymane - at the square'),
(38470,2,0,'LIAM!!  NO!!!',14,0,100,0,0,19727,38485,0,'King Genn Greymane - Liam shot'),
(38474,0,0,'FATHER!!!',14,0,100,0,0,19612,38369,0,'Prince Liam Greymane - at the square'),
(38474,1,0,'We did it, father...',12,0,100,0,0,20562,38371,0,'Prince Liam Greymane - unused'),
(38474,2,0,'We took back our city... we took back...',12,0,100,0,0,20563,38372,0,'Prince Liam Greymane - unused');

DELETE FROM `spell_script_names` WHERE `spell_id`=72384 AND `ScriptName`='spell_gilneas_despawn_forsaken';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72384,'spell_gilneas_despawn_forsaken');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (72107,72112,72116,72384);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,72112,0,0,31,0,3,38469,0,0,0,0,'','Banshee''s Shield - Lady Sylvanas Windrunner'),
(13,1,72107,0,0,31,0,3,38469,0,0,0,0,'','Genn Vs Sylvanas - Lady Sylvanas Windrunner'),
(13,1,72116,0,0,31,0,3,38474,0,0,0,0,'','Shoot Liam - Prince Liam Greymane'),
(13,1,72384,0,0,31,0,3,38192,0,0,0,0,'','Despawn Forsaken - Forsaken Infantry'),
(13,1,72384,0,1,31,0,3,38473,0,0,0,0,'','Despawn Forsaken - Soultethered Banshee');

DELETE FROM `phase_area` WHERE `AreaId`=4755 AND `PhaseId`=191;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4755,191,'Gilneas City - Lorna Crowley at the cathedral while The Battle for Gilneas City is complete');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=191 AND `SourceEntry`=4755;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,191,4755,0,0,47,0,24904,2,0,0,0,0,'','Phase 191 in Gilneas City while The Battle for Gilneas City is complete');
UPDATE `creature` SET `PhaseId`=0,`PhaseGroup`=580 WHERE `guid` IN (802814,802816,802818) AND `id` IN (38611,38613);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38469,38470,38473,38474,38611);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38469,5,20,0,0,0),
(38470,5,20,0,0,0),
(38473,5,20,0,0,0),
(38474,5,20,0,0,0),
(38611,5,20,0,0,0);
