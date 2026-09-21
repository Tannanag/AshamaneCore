-- Gilneas City, Merchant Square: the Gilneas City Guards 34916 of phase 170 get
-- ReactorAI, so they no longer go for the Rampaging Worgen on sight and only fight
-- back when hit; npc_rampaging_worgen no longer sends the worgen at them either.
-- Needs a worldserver rebuild (script change) and restart.
-- @touched: creature_template 34916

UPDATE `creature_template` SET `AIName`='ReactorAI' WHERE `entry`=34916;
