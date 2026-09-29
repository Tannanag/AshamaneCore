-- Gilneas: Forsaken Scout 36671 and Lucius the Cruel 36461 scale to the player within 5-20, as
-- the other Forsaken in the chapter do, instead of rolling a fixed level from 5 to 20.
-- Needs a restart.
-- @touched: creature_template_scaling 36671,36461

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36671,36461);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36671,5,20,0,0,0),
(36461,5,20,0,0,0);
