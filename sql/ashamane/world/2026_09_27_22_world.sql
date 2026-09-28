-- Captive Worgen 36698/36797/36798 in the Duskhaven stockade: In Stocks 69196 on the spawn rows,
-- which otherwise replace the template addon that carries it. Phase 181 and 182 copies.
-- Needs a restart.
-- @touched: creature_addon 801235,801253,801256,804909,804914,804915

UPDATE `creature_addon` SET `auras`='69196' WHERE `guid` IN (801235,801253,801256,804909,804914,804915);
