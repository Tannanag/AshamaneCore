-- Gilneas: PhaseGroup 10001 = {167,188,190}, Lorna Crowley and her two worgen at the cathedral.
-- Server side only (the client never sees phase groups): no hotfix_data row. Needs a worldserver restart.
DELETE FROM `phase_x_phase_group` WHERE `ID` IN (10002,10003,10004) OR `PhaseGroupID`=10001;
INSERT INTO `phase_x_phase_group` (`ID`,`PhaseID`,`PhaseGroupID`,`VerifiedBuild`) VALUES
(10002,167,10001,0),
(10003,188,10001,0),
(10004,190,10001,0);
