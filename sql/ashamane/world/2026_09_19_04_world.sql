-- Gilneas City: the 13 Rats 4075 that roam in the Military District and
-- Greymane Court (phases 170 and 172) get their wander radius, 8-15 yd per
-- spawn. They walk at 2.5 yd/s.
-- Rats in phases 181-190 are untouched. Needs a worldserver restart.
-- @touched: creature 20556447,20556492,20556495,20556959,20556972,20556992,20556995,20557027,20557163,20557177,20557273,20557275,20557280

UPDATE `creature` SET `MovementType`=1, `wander_distance`=8 WHERE `id`=4075 AND `guid` IN (20556447,20557027);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=9 WHERE `id`=4075 AND `guid` IN (20556492,20556959);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=10 WHERE `id`=4075 AND `guid` IN (20556972,20557177);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=13 WHERE `id`=4075 AND `guid` IN (20556495,20556995,20557163,20557275,20557280);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=14 WHERE `id`=4075 AND `guid` IN (20556992);
UPDATE `creature` SET `MovementType`=1, `wander_distance`=15 WHERE `id`=4075 AND `guid` IN (20557273);
