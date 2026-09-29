-- Gilneas, I Can't Wear This 14400: Grandma's Good Clothes 196472 stand in phases 182-183
-- (PhaseGroup 471) instead of every phase, and are back 1 s after they are looted. Grandma
-- Wahl offers the quest only once Grandma's Lost It Alright 14399 is done. Needs a restart.
-- @touched: gameobject 51003260; quest_template_addon 14400

UPDATE `gameobject` SET `PhaseId`=0, `PhaseGroup`=471, `spawntimesecs`=1 WHERE `guid`=51003260 AND `id`=196472;

UPDATE `quest_template_addon` SET `PrevQuestID`=14399 WHERE `ID`=14400;
