-- Gilneas: Prince Liam Greymane 37065 at the crash site offers Stranded at the Marsh 24468 alone
-- after Exodus 24438, and Introductions Are in Order 24472 only once 24468 is rewarded; Stormglen
-- 24483 waits for 24472. 24468 gets its progress text. The NPCs of both quests scale within 5-20.
-- Needs a restart.
-- @touched: quest_template_addon 24468,24472; quest_request_items 24468; creature_template_scaling 36293,36294,37065,37067,37805,37806,37807,37808

UPDATE `quest_template_addon` SET `NextQuestID`=0 WHERE `ID`=24468;
UPDATE `quest_template_addon` SET `PrevQuestID`=24468 WHERE `ID`=24472;

DELETE FROM `quest_request_items` WHERE `ID`=24468;
INSERT INTO `quest_request_items` (`ID`,`EmoteOnComplete`,`EmoteOnIncomplete`,`EmoteOnCompleteDelay`,`EmoteOnIncompleteDelay`,`CompletionText`,`VerifiedBuild`) VALUES
(24468,0,0,0,0,'Were any of the passengers still alive?',0);

DELETE FROM `creature_template_scaling` WHERE `Entry` IN (36293,36294,37065,37067,37805,37806,37807,37808);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(36293,5,20,0,0,0),
(36294,5,20,0,0,0),
(37065,5,20,0,0,0),
(37067,5,20,0,0,0),
(37805,5,20,0,0,0),
(37806,5,20,0,0,0),
(37807,5,20,0,0,0),
(37808,5,20,0,0,0);
