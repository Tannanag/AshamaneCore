-- Gilneas City: the phase auras of the worgen start are granted the moment the quest
-- is rewarded. The rows carried flags 1 (AUTOCAST), which Player::SendQuestUpdate
-- ignores, so the phase only arrived on the next area change (flags: 1 on area
-- enter, 2 auto-remove, 4 on quest status change).
-- Phase 170 (59073) is one zone-wide phase from the Lockdown! 14078 reward: the
-- 4714/4755/4757 rows gated it on Royal Orders 14099, which also stripped the aura
-- from anyone walking into the Military District before that quest was complete.
-- `.reload spell_area` picks it up; a character already past
-- the turn-in gets the phase on relog or on the next area change.
-- @touched: spell_area 59073,72870,72872,76642,49416

UPDATE `spell_area` SET `quest_start`=14078, `quest_start_status`=64, `quest_end`=14159, `quest_end_status`=43, `flags`=7 WHERE `spell`=59073 AND `area` IN (4714,4755,4756,4757);
UPDATE `spell_area` SET `flags`=7 WHERE `spell`=72870 AND `area` IN (4757,4758);
UPDATE `spell_area` SET `flags`=7 WHERE `spell`=72872 AND `area` IN (4755,4757,4758,4759,4761);
UPDATE `spell_area` SET `flags`=7 WHERE `spell`=76642 AND `area` IN (4757,4758,4759,4761);
UPDATE `spell_area` SET `flags`=7 WHERE `spell`=49416 AND `area` IN (4756,4757);
