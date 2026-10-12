-- Gilneas, They Have Allies, But So Do We 24681: the Glaive Thrower
-- Needs a worldserver restart.

-- The parked thrower: the clicker casts Ride Glaive Thrower 71238 (summons 37927 and seats them),
-- clickable while 24681 is in the log, incomplete or complete
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216 WHERE `entry`=38150;
UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=38150 AND `spell_id`=71238;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=38150 AND `SourceEntry`=71238;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,38150,71238,0,0,9,0,24681,0,0,0,0,0,'','Glaive Thrower - click while 24681 is taken'),
(18,38150,71238,0,1,47,0,24681,2,0,0,0,0,'','Glaive Thrower - click while 24681 is complete');

-- The ridden thrower: vehicle 866, bar Launch Glaive / Glaive Barrage / Double Speed, 8 yd/s
UPDATE `creature_template` SET `VehicleId`=866, `spell1`=70735, `spell2`=70732, `spell3`=59737, `spell4`=0, `speed_walk`=3.2 WHERE `entry`=37927;

DELETE FROM `creature_template_scaling` WHERE `Entry`=37927;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37927,5,20,0,0,0);
