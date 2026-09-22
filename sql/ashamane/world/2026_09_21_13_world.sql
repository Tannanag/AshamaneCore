-- Gilneas City, the prison roof: the two permanent Worgen Runts 35456 (cathedral roof
-- and the roof south of the prison) go; the Bloodfang Bloodletter 35457 stays.
-- Needs a restart (creature rows).
-- @touched: creature 300000198,300000199

DELETE FROM `creature` WHERE `guid` IN (300000198,300000199);
