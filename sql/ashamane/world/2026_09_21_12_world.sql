-- Gilneas City, Military District, phase 170: the Bloodfang Worgen 35118 that spawns on
-- the roof north-west of the prison runs npc_prison_roof_worgen: it runs the roof south
-- and leaps down onto the prison roof, then wanders there.
-- Needs a worldserver rebuild (script change) and restart.
-- @touched: creature 20556613

UPDATE `creature` SET `ScriptName`='npc_prison_roof_worgen' WHERE `guid`=20556613;
