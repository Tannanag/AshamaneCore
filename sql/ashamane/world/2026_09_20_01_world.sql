-- Gilneas City: the Gilnean Crow 50260 clusters and their Crow Scatter Traps 207417.
-- Ping Gilnean Crow 93275 now targets only crows; the traps take the phase of the
-- crows they cover (a trap in no phase is invisible to anyone the zone has phased,
-- so only the cluster at Walden's corpse could ever fire) and the extra traps stacked
-- on the bridge and Military District spots go, so a crow is pinged once. The bridge
-- and the 171 Military District clusters lose the crows stacked two to four deep on
-- the same spots, leaving nine per cluster. Traps come back 30 s after firing and a
-- scattered crow 35 s after it flies off. The crow template owns its movement flags
-- so the script can keep gravity off on the ground.
-- @touched: conditions 93275; creature_template 50260; gameobject 207417; creature 50260 (Gilneas City and the Duskhaven trap clusters); creature_addon (deleted crows)

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=93275;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,93275,0,0,31,0,3,50260,0,0,0,0,'','Ping Gilnean Crow - target Gilnean Crow');

UPDATE `creature_template` SET `flags_extra`=`flags_extra`|512 WHERE `entry`=50260;

-- traps: one per cluster and phase
DELETE FROM `gameobject` WHERE `id`=207417 AND `guid` IN (20406547,20406552,20406553,20406559);
UPDATE `gameobject` SET `spawntimesecs`=30 WHERE `id`=207417;
UPDATE `gameobject` SET `PhaseId`=170 WHERE `guid`=20406546;
UPDATE `gameobject` SET `PhaseId`=171 WHERE `guid`=20406558;
UPDATE `gameobject` SET `PhaseId`=172 WHERE `guid`=20406560;
UPDATE `gameobject` SET `PhaseId`=181 WHERE `guid` IN (51003224,51003239);
UPDATE `gameobject` SET `PhaseId`=182 WHERE `guid` IN (51003236,51003242,51003244,51003262);
UPDATE `gameobject` SET `PhaseId`=0, `PhaseGroup`=415 WHERE `guid`=51003237;

-- crows: one per spot on the bridge (170) and in the Military District (171)
SET @gone := '20556594,20556610,20556607,20556433,20556595,20556608,20556593,20556606,20556592,20556559,20556591,20556564,20556587,20556562,20556589,20556565,20556588,20556609,20556431,20556432,20556434,20556435,20556774,20556775,20556776,20556777,20556778,20556779,20556780,20556781,20556783';
DELETE FROM `creature` WHERE `id`=50260 AND FIND_IN_SET(`guid`, @gone);
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @gone);

UPDATE `creature` SET `spawntimesecs`=35 WHERE `id`=50260 AND `map`=654 AND `position_y`<1600;
UPDATE `creature` SET `spawntimesecs`=35 WHERE `id`=50260 AND `guid` IN (801229,801238,801250,801268,801274,801285,801286,801287,801288,801289,801292,801293,801294,801295,801296,801298,801299,801300,801301,801305,801321,801322,801323,801324,801325,801326,801327,801328,801329,801330,801332,801337,801345,801349,801351,801429,801430,801431,801432,801433,801437,801438,801439,801440,801441,801685,801687,801688,801689,801692,804920,804921,804922,804923,804924,804925,804926,804927,804928,804929,804930,804931,804932,804933,804934,804935,804936,804937,804938,804939);
