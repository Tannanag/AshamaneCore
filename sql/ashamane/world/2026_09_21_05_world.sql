-- Gilneas City, Military District, phase 170: Loren the Fence 35871 stands in
-- stealth (emote 433) and Huntsman Blake 35874 holds his rifle ready (emote 214);
-- Sergeant Cleese 35839, Myriam Spellwaker 35872 and Lord Godfrey 35115 take their
-- exact posts, Myriam turned to face the Bloodfang she spars with; Fenegan Cobbler
-- 68993 stands by his Gilnean Steed. Todd Abel is left out on purpose.
-- Needs a restart (creature_addon has no reload).
-- @touched: creature_addon 20556464,20556450; creature 20556459,20556448,20556494,300000196

UPDATE `creature_addon` SET `emote`=433 WHERE `guid`=20556464;
UPDATE `creature_addon` SET `emote`=214 WHERE `guid`=20556450;

UPDATE `creature` SET `position_x`=-1687.83, `position_y`=1332.42, `position_z`=15.13, `orientation`=1.427 WHERE `guid`=20556459;
UPDATE `creature` SET `orientation`=0.850 WHERE `guid`=20556448;
UPDATE `creature` SET `position_x`=-1766.76, `position_y`=1352.66, `position_z`=19.91, `orientation`=5.149 WHERE `guid`=20556494;

DELETE FROM `creature` WHERE `guid`=300000196;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000196,68993,654,4755,4756,'0',0,170,0,-1,0,0,-1675.29,1312.40,20.38,0.637,120,0,0,1,0,0,0,0,0,0,0,'',0);
