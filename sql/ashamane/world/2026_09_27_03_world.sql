-- Duskhaven, phases 181-183: the two Duskhaven Villagers 36453 standing together at
-- (-1901, 2264) talk (STATE_TALK 378, phases 181-182), and Fenegan Cobbler 68993 stands working
-- (STATE_USESTANDING 69). Needs a restart.
-- @touched: creature_addon 801248,801273,804884,804886,801254,804942,801807

UPDATE `creature_addon` SET `emote`=378 WHERE `guid` IN (801248,801273,804884,804886);
UPDATE `creature_addon` SET `emote`=69 WHERE `guid` IN (801254,804942,801807);
