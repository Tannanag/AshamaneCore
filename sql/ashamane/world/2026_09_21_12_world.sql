-- Gilneas City, the prison roof: the Worgen Runts 35456/35188 and Worgen Alphas
-- 35167/35170 of By the Skin of His Teeth 14154 give no experience; the Bloodfang
-- Bloodletter 35457 keeps paying.
-- Needs a restart or `.reload creature_template` (creature_template).
-- @touched: creature_template 35456,35188,35167,35170

UPDATE `creature_template` SET `flags_extra`=`flags_extra`|64 WHERE `entry` IN (35456,35188,35167,35170);
