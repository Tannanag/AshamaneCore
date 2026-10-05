-- Gilneas, Losing Your Tail 24616: Belysra's Talisman 70797 can be used inside the Dark Scout's
-- Freezing Trap 70794 and breaks it. Its mechanic immunity (effect 0) is Freeze instead of Charm;
-- the spell already dispels on immunity, so applying it removes the trap.
-- Needs a worldserver restart and 2026_10_04_09_world.sql's cache bump.

DELETE FROM `spell_effect` WHERE `ID`=72512;
INSERT INTO `spell_effect` (`ID`,`Effect`,`EffectBasePoints`,`EffectIndex`,`EffectAura`,`DifficultyID`,`EffectAmplitude`,`EffectAuraPeriod`,`EffectBonusCoefficient`,`EffectChainAmplitude`,`EffectChainTargets`,`EffectDieSides`,`EffectItemType`,`EffectMechanic`,`EffectPointsPerResource`,`EffectRealPointsPerLevel`,`EffectTriggerSpell`,`EffectPosFacing`,`EffectAttributes`,`BonusCoefficientFromAP`,`PvpMultiplier`,`Coefficient`,`Variance`,`ResourceCoefficient`,`GroupSizeBasePointsCoefficient`,`EffectSpellClassMask1`,`EffectSpellClassMask2`,`EffectSpellClassMask3`,`EffectSpellClassMask4`,`EffectMiscValue1`,`EffectMiscValue2`,`EffectRadiusIndex1`,`EffectRadiusIndex2`,`ImplicitTarget1`,`ImplicitTarget2`,`SpellID`,`VerifiedBuild`) VALUES
(72512,6,0,0,77,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,13,0,0,0,1,0,70797,0);

DELETE FROM `hotfix_data` WHERE `TableHash`=0xF04238A5 AND `RecordId`=72512;
INSERT INTO `hotfix_data` (`TableHash`,`RecordId`,`Deleted`) VALUES
(0xF04238A5,72512,0);
