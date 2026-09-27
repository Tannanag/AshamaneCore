-- Gilneas chapter 2 quest chain: progress text for the quests that had none, and no second giver on
-- Kill or Be Killed, The Allens' Storm Cellar, Evacuation and The Hayward Brothers (each is handed in
-- to that NPC, not offered by it).
-- `.reload creature_queststarter` and `.reload quest_template`.
-- @touched: quest_request_items 14348,14368,14382,14386,14412,14416; creature_queststarter (14336,36140),(14367,36290),(14397,36452),(14403,36456)

DELETE FROM `quest_request_items` WHERE `ID` IN (14348,14368,14382,14386,14412,14416);
INSERT INTO `quest_request_items` (`ID`,`EmoteOnComplete`,`EmoteOnIncomplete`,`EmoteOnCompleteDelay`,`EmoteOnIncompleteDelay`,`CompletionText`,`VerifiedBuild`) VALUES
(14348,0,0,0,0,'They just keep coming, don\'t they?',0),
(14368,0,0,0,0,'I... I don\'t know if I can go on without them.',0),
(14382,0,0,0,0,'You\'re back, $n. How\'s the situation outside?',0),
(14386,0,0,0,0,'Is it done yet, $n?',0),
(14412,0,0,0,0,'Bloody Forsaken! Not even the ocean wants them!',0),
(14416,0,0,0,0,'You\'re back, $n.',0);

DELETE FROM `creature_queststarter` WHERE (`quest`,`id`) IN ((14336,36140),(14367,36290),(14397,36452),(14403,36456));
