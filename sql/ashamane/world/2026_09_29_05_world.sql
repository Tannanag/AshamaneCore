-- Gilneas, the Duskhaven return quest: only the giver whose storyline is finished last offers one.
-- Each return quest needs the other two storylines rewarded (Grandma 14401, Crowley 14416, Hayward
-- 14404 + 14412); its own storyline is already required through NextQuestID. One exclusive group,
-- so abandoning one lets another giver offer theirs. NextQuestID 14465 on all three already means
-- "any one of them" for To Greymane Manor.
-- @touched: quest_template_addon 14402,14405,14463; conditions 19/14402,14405,14463

UPDATE `quest_template_addon` SET `ExclusiveGroup`=14402 WHERE `ID` IN (14402,14405,14463);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry` IN (14402,14405,14463);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,14402,0,0,8,0,14416,0,0,0,0,0,'','Ready to Go - The Hungry Ettin rewarded'),
(19,0,14402,0,0,8,0,14404,0,0,0,0,0,'','Ready to Go - Not Quite Shipshape rewarded'),
(19,0,14402,0,0,8,0,14412,0,0,0,0,0,'','Ready to Go - Washed Up rewarded'),
(19,0,14463,0,0,8,0,14401,0,0,0,0,0,'','Horses for Duskhaven - Grandma''s Cat rewarded'),
(19,0,14463,0,0,8,0,14404,0,0,0,0,0,'','Horses for Duskhaven - Not Quite Shipshape rewarded'),
(19,0,14463,0,0,8,0,14412,0,0,0,0,0,'','Horses for Duskhaven - Washed Up rewarded'),
(19,0,14405,0,0,8,0,14401,0,0,0,0,0,'','Escape By Sea - Grandma''s Cat rewarded'),
(19,0,14405,0,0,8,0,14416,0,0,0,0,0,'','Escape By Sea - The Hungry Ettin rewarded'),
(19,0,14405,0,0,8,0,14412,0,0,0,0,0,'','Escape By Sea - Washed Up rewarded');
