-- Gilneas City, Military District: the Commandeered Cannons are not vehicles.
-- Nobody rides them, and the enterable seat made the client offer them on mouseover.

UPDATE `creature_template` SET `VehicleId`=0 WHERE `entry`=35914;
