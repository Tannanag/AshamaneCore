-- Gilneas City, Merchant Square: Evacuate the Merchant Square 14098. The Merchant
-- Square Door 195327 gets lock 1944, the spell lock that makes the client cast
-- 67869 Knocking on the door itself (1 s cast with the knocking animation); the
-- goober spell 67869 that was set by hand and the go_merchant_square_door script,
-- which summoned one of the three entries directly and skipped the cast, are gone.
-- The cast's own script then picks 68087 (a Frightened Citizen 34981) or 68070
-- (a Frightened Citizen 35836 with a Rampaging Worgen 35660 after it), each
-- summoned at the door's trigger 35374. The summoned worgen enrages with 56646
-- at low health instead of 8599. The evacuation markers 35006, 35010 and 35011
-- lose the second model 20570 (an imp) and keep the invisible 17612 only.
-- Needs a worldserver rebuild (script change) and restart.
-- @touched: gameobject_template 195327; smart_scripts 35660; creature_template 35006,35010,35011

UPDATE `gameobject_template` SET `Data0`=1944, `Data10`=0, `ScriptName`='' WHERE `entry`=195327;

UPDATE `smart_scripts` SET `action_param1`=56646, `comment`='Rampaging Worgen - Between 0-30% Health - Cast Enrage (No Repeat)' WHERE `entryorguid`=35660 AND `source_type`=0 AND `id`=0;

UPDATE `creature_template` SET `modelid1`=17612, `modelid2`=0 WHERE `entry` IN (35006, 35010, 35011);
