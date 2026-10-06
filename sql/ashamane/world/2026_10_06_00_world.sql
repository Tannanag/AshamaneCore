-- Gilneas, Tal'doren (phase 186): Neither Human Nor Beast 24593. Opening a well lights the trigger under it and the
-- druid beside it gives his blessing (go_gilneas_taldoren_well). The wells lose their own spell, which put the aura on
-- the player. Needs a restart.
-- @touched: creature 802245,802260,802273; gameobject_template 201950,201951,201952; creature_text 36814,37870,37873; version.cache_id

UPDATE `creature` SET `PhaseId`=186, `PhaseGroup`=0 WHERE `id`=35374 AND `guid` IN (802245,802260,802273);

UPDATE `gameobject_template` SET `Data10`=0, `ScriptName`='go_gilneas_taldoren_well' WHERE `entry` IN (201950,201951,201952);
UPDATE `version` SET `cache_id`=`cache_id`+1;

UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37727 WHERE `CreatureID`=37870 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37729 WHERE `CreatureID`=37873 AND `GroupID`=0 AND `ID`=0;
UPDATE `creature_text` SET `Sound`=0, `BroadcastTextId`=37730 WHERE `CreatureID`=36814 AND `GroupID`=0 AND `ID`=0;
