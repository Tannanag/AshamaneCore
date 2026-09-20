-- Gilneas City, Merchant Square: the ten Shadowy Figures 34867 on the roofs get
-- npc_shadowy_figure (Gilneas/chapter1.cpp) on the template, which keys what each one
-- does on its spawn point: one roars, one kneels and paces, one kneels and shuffles,
-- three jump between two roof points, four stand still. The template carries the
-- script so the eleventh, which the gate runner summons on the ground, runs it too.
-- 20556264 and 20556277 move onto the roof points they jump from; 20556242 kneels
-- like its neighbour on the next ridge already does.
-- Needs a worldserver rebuild (new script) and restart.
-- @touched: creature_template 34867; creature 20556264,20556277; creature_addon 20556242

UPDATE `creature_template` SET `ScriptName`='npc_shadowy_figure' WHERE `entry`=34867;

UPDATE `creature` SET `position_x`=-1513.757, `position_y`=1319.587, `position_z`=72.69, `orientation`=3.457 WHERE `guid`=20556264;
UPDATE `creature` SET `position_x`=-1421.311, `position_y`=1409.007, `position_z`=63.297, `orientation`=1.522 WHERE `guid`=20556277;

UPDATE `creature_addon` SET `StandState`=8 WHERE `guid`=20556242;
