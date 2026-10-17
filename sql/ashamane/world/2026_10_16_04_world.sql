-- Worgen: a new character starts in human form with no worgen abilities. Darkflight and the
-- racials come with the Last Stand turn-in (72788), Two Forms with Neither Human Nor Beast (72857),
-- which also lifts the forced worgen form of Last Stand.
DELETE FROM `playercreateinfo_cast_spell` WHERE `raceMask` = 2097152 AND `classMask` = 1437 AND `spell` IN (72792, 72857, 95759);

DELETE FROM `spell_script_names` WHERE `spell_id` = 72857 AND `ScriptName` = 'spell_gilneas_learn_two_forms';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(72857, 'spell_gilneas_learn_two_forms');
