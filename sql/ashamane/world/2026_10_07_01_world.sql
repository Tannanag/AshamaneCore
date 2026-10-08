-- Gilneas, the mines (phase 186), Liberation Day 24575: the Ball and Chains are locked (flag 2), so a Slaver's Key
-- can open them; the client casts the key's Opening only at a locked object. 32 (NODESPAWN) stays, see
-- go_gilneas_ball_and_chain. Needs a restart and the new worldserver.
-- @touched: gameobject_template_addon 201775

DELETE FROM `gameobject_template_addon` WHERE `entry`=201775;
INSERT INTO `gameobject_template_addon` (`entry`,`faction`,`flags`,`mingold`,`maxgold`,`WorldEffectID`) VALUES
(201775,0,34,0,0,0);
