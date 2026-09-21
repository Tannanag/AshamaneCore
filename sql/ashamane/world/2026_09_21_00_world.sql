-- Gilneas City, Merchant Square: the 30 Gilneas City Guards 34916 of phase 170 stand
-- ready with the state emote 333 (EMOTE_STATE_READY1H) instead of the one-shot 45
-- held as a state. A one-shot held as a state and cleared on the engage tick, on five
-- or more guards at once, sends the client into a runaway anim-kit allocation.
-- Needs a restart (creature_addon has no reload).
-- @touched: creature_addon 20556335,20556341,20556345,20556347,20556360,20556369,20556374,20556375,20556382,20556384,20556385,20556389,20556392,20556393,20556394,20556396,20556398,20556400,20556401,20556402,20556403,20556404,20556405,20556406,20556407,20556408,20556409,20556410,20556411,20556412

UPDATE `creature_addon` `a` JOIN `creature` `c` ON `c`.`guid`=`a`.`guid` SET `a`.`emote`=333 WHERE `c`.`id`=34916 AND `a`.`emote`=45;
