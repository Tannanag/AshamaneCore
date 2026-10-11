-- Gilneas, The Battle for Gilneas City 24904: slaying Gorerot is the quest's first step; "Battle for
-- Gilneas City Complete" is sequenced (Flags 2) after it, and spell_gilneas_bfgc_complete gives its credit
-- only to players who have slain Gorerot. Storage index 0 stays with 38854 for quests already in a log.
-- The 19 Forsaken Crossbowmen of the Military District West respawn like the rest (285 s), not ~1 min.
-- Needs the rebuilt worldserver and a restart; the cache bump makes clients re-query the quest.

DELETE FROM `quest_objectives` WHERE `ID` IN (392908,265467);
INSERT INTO `quest_objectives` (`ID`,`QuestID`,`Type`,`Order`,`StorageIndex`,`ObjectID`,`Amount`,`Flags`,`Flags2`,`ProgressBarWeight`,`Description`,`VerifiedBuild`) VALUES
(392908,24904,0,0,1,38331,1,0,0,0,'',0),
(265467,24904,0,1,0,38854,1,2,0,0,'Battle for Gilneas City Complete',25549);

DELETE FROM `spell_script_names` WHERE `spell_id`=72349;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(72349,'spell_gilneas_bfgc_complete');

UPDATE `creature` SET `spawntimesecs`=285 WHERE `id`=38210 AND `guid` IN (300000522,300000523,300000524,300000525,300000527,300000532,300000535,300000537,300000538,300000539,300000540,300000541,300000542,300000543,300000544,300000546,300000552,300000553,300000555);

UPDATE `version` SET `cache_id`=`cache_id`+1;
