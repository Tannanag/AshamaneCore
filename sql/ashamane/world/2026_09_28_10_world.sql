-- Gilneas, Leader of the Pack 14386: the Mastiff Whistle's summon marker is checked on the
-- target, not the caster, so the whistle can be used.
-- @touched: conditions 13/4/68682

UPDATE `conditions` SET `ConditionTarget`=0 WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=4 AND `SourceEntry`=68682 AND `ConditionTypeOrReference`=31 AND `ConditionValue2`=36198;
