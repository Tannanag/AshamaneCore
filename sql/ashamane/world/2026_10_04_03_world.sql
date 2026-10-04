-- Gilneas: the Swamp Crocolisks 37078 of Stranded at the Marsh 24468 scale to the player within
-- 5-20, instead of rolling a fixed level from 5 to 20.
-- Needs a restart.
-- @touched: creature_template_scaling 37078

DELETE FROM `creature_template_scaling` WHERE `Entry`=37078;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37078,5,20,0,0,0);
