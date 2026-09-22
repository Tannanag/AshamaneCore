-- Gilneas City: the eight Slain Guard 39095 bodies lie there through every phase of the
-- city (169, 170, 171, 172 and 179 = phase group 446), not only the first two, and each
-- wears the model it has instead of a random one of the two.
-- @touched: creature 20556270,20556294,20556467,20556471,20556517,20556526,20556527,20556539

UPDATE `creature` SET `PhaseGroup`=446 WHERE `guid` IN (20556270,20556294,20556467,20556471,20556517,20556526,20556527,20556539);

UPDATE `creature` SET `modelid`=29466 WHERE `guid` IN (20556294,20556517);
UPDATE `creature` SET `modelid`=29467 WHERE `guid` IN (20556270,20556467,20556471,20556526,20556527,20556539);
