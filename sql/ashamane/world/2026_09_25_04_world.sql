-- Greymane Court, Last Stand 14222: eight Northgate Rebels 41015 hold the cathedral steps
-- (three were missing) and fight through npc_northgate_rebel: rooted, gun at range, sword and
-- Cleave in reach, Taunt and Demoralizing Shout. The Frenzied Stalkers 35627 wander 4 yd round
-- their spawns, lie 5.7 s and come back 18-30 s later (npc_frenzied_stalker); they no longer
-- offer Last Stand. Phase 105 from Never Surrender rewarded until Last Chance at Humanity
-- rewarded, over Gilneas City. Needs the rebuilt worldserver and a restart.
-- @touched: creature 20557427,20557428,20557429,20557383,20557384,20557385,20557386,20557388,20557389,20557390,20557391,20557392,20557393,20557394,20557396,20557397,20557398,20557402,20557403,20557404,20557405,20557406,20557407,20557408,20557409,20557410,20557411,20557412,20557413,20557414,20557415,20557416,20557417,20557418,20557419,20557420,20557421,20557422,20557423,20557424,20557425,20557426; creature_addon 20557401; creature_template 41015,35627; smart_scripts 41015,35627; creature_queststarter 35627; phase_area 4755; conditions 26/105/4755

DELETE FROM `creature` WHERE `guid` IN (20557427,20557428,20557429);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(20557427,41015,654,4755,4761,'0',0,179,0,-1,0,0,-1584.41,1533.32,29.31,0.835,120,0,0,0,0,0,0,0,0,0,0,'',0),
(20557428,41015,654,4755,4761,'0',0,179,0,-1,0,0,-1579.90,1522.12,29.32,1.040,120,0,0,0,0,0,0,0,0,0,0,'',0),
(20557429,41015,654,4755,4761,'0',0,179,0,-1,0,0,-1584.96,1510.63,29.31,1.060,120,0,0,0,0,0,0,0,0,0,0,'',0);

DELETE FROM `creature_addon` WHERE `guid`=20557401;

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_northgate_rebel', `InhabitType`=9 WHERE `entry`=41015;
DELETE FROM `smart_scripts` WHERE `entryorguid`=41015 AND `source_type`=0;

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_frenzied_stalker', `npcflag`=0 WHERE `entry`=35627;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35627 AND `source_type`=0;
DELETE FROM `creature_queststarter` WHERE `id`=35627 AND `quest`=14222;
UPDATE `creature` SET `MovementType`=1, `wander_distance`=4 WHERE `id`=35627 AND `guid` IN (20557383,20557384,20557385,20557386,20557388,20557389,20557390,20557391,20557392,20557393,20557394,20557396,20557397,20557398,20557402,20557403,20557404,20557405,20557406,20557407,20557408,20557409,20557410,20557411,20557412,20557413,20557414,20557415,20557416,20557417,20557418,20557419,20557420,20557421,20557422,20557423,20557424,20557425,20557426);

DELETE FROM `phase_area` WHERE `AreaId`=4755 AND `PhaseId`=105;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4755,105,'Gilneas City - Never Surrender rewarded until Last Chance at Humanity rewarded');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=105 AND `SourceEntry`=4755;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,105,4755,0,0,8,0,14221,0,0,0,0,0,'','Phase 105 in Gilneas City if Never Surrender, Sometimes Retreat rewarded'),
(26,105,4755,0,0,8,0,14375,0,0,1,0,0,'','Phase 105 in Gilneas City until Last Chance at Humanity rewarded');
