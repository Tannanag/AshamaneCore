-- Gilneas, Tal'doren (phase 186): Neither Human Nor Beast 24593 turn-in. Lorna Crowley, Lord Godfrey and King Genn
-- Greymane are summoned on the triggers at the west entrance and play the reunion with Lord Darius Crowley
-- (npc_gilneas_taldoren_lorna/_godfrey/_genn). Needs a restart.
-- @touched: creature 802226,802228,802230; conditions 13/72774,72775,72776; creature_template 38766,38767,38768; creature_template_scaling 38766,38767,38768; creature_text 37195,38766,38767,38768

UPDATE `creature` SET `PhaseId`=186, `PhaseGroup`=0 WHERE `id`=35374 AND `guid` IN (802226,802228,802230);

-- Each summon goes on its own trigger; the wells' triggers are nearer the player.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (72774,72775,72776);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,72774,0,0,31,0,3,35374,802230,0,0,0,'','Summon Lorna - Generic Trigger at the west entrance'),
(13,1,72775,0,0,31,0,3,35374,802228,0,0,0,'','Summon Godfrey - Generic Trigger at the west entrance'),
(13,1,72776,0,0,31,0,3,35374,802226,0,0,0,'','Summon Greymane - Generic Trigger at the west entrance');

UPDATE `creature_template` SET `ScriptName`='npc_gilneas_taldoren_lorna' WHERE `entry`=38768;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_taldoren_godfrey' WHERE `entry`=38766;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_taldoren_genn' WHERE `entry`=38767;

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38766,38767,38768);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38766,5,20,0,0,0),
(38767,5,20,0,0,0),
(38768,5,20,0,0,0);

DELETE FROM `creature_text` WHERE `CreatureID`=37195 AND `GroupID` IN (1,2,3);
DELETE FROM `creature_text` WHERE `CreatureID` IN (38766,38767,38768);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(37195,1,0,'Lorna!',14,0,100,0,0,19511,38641,0,'Lord Darius Crowley to Player'),
(37195,2,0,'Does this toad speak for you, Genn?  Do you come to our dwelling as a friend?  Or do you come as a tyrant?',14,0,100,0,0,19510,38640,0,'Lord Darius Crowley to Player'),
(37195,3,0,'Aye, Genn.  It is not law that binds us.  It is something far stronger.  My men are ready to give their lives under your command.',12,0,100,273,0,19512,38642,0,'Lord Darius Crowley to Player'),
(38768,0,0,'Father!',14,0,100,0,0,19697,38636,0,'Lorna Crowley to Player'),
(38766,0,0,'Crowley!  You and your elven allies are hereby ordered to serve along the king''s army.  Cursed or not, you are still bound by Gilnean law!',12,0,100,25,0,19636,38639,0,'Lord Godfrey to Player'),
(38766,1,0,'Impossible!',14,0,100,0,0,19637,38661,0,'Lord Godfrey to Player'),
(38767,0,0,'No, old friend.  I''ve come to you as an equal.',12,0,100,0,0,19723,38637,0,'King Genn Greymane to Player'),
(38767,1,0,'It is decided, then.  We will unite all Gilneans and drive the Forsaken from our lands.',12,0,100,0,0,19724,38638,0,'King Genn Greymane to Player');
