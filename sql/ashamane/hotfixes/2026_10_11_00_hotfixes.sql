-- Gilneas, The Battle for Gilneas City 24904: the Damaged Catapult's Fiery Boulder 72050 lands where the
-- rider aims it. Its range was Self Only, so the trajectory was cut short onto the catapult and the
-- triggered cast then failed its range check; 150 yd (index 152), as the Emberstone Cannon.
-- Server side only (the client never checks 72050's range): no hotfix_data row. Needs a worldserver restart.

DELETE FROM `spell_misc` WHERE `ID`=51872;
INSERT INTO `spell_misc` (`ID`,`CastingTimeIndex`,`DurationIndex`,`RangeIndex`,`SchoolMask`,`SpellIconFileDataID`,`Speed`,`ActiveIconFileDataID`,`LaunchDelay`,`DifficultyID`,`Attributes1`,`Attributes2`,`Attributes3`,`Attributes4`,`Attributes5`,`Attributes6`,`Attributes7`,`Attributes8`,`Attributes9`,`Attributes10`,`Attributes11`,`Attributes12`,`Attributes13`,`Attributes14`,`SpellID`,`VerifiedBuild`) VALUES
(51872,1,9,152,5,132386,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,72050,0);
