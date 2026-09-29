-- Gilneas: Forsaken Castaway 36488, Sebastian 36456 and Tim, Walt, Trent and Ron Hayward
-- 36454/36455/36491/36492 scale to the player within 5-20, as the rest of the chapter does,
-- instead of rolling a fixed level from 5 to 20. Needs a restart.
-- @touched: creature_template_scaling 36454,36455,36456,36488,36491,36492

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36454,36455,36456,36488,36491,36492);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36454,5,20,0,0,0),
(36455,5,20,0,0,0),
(36456,5,20,0,0,0),
(36488,5,20,0,0,0),
(36491,5,20,0,0,0),
(36492,5,20,0,0,0);
