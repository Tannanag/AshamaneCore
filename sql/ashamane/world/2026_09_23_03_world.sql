-- Gilneas City, Military District in phase 172: the guards can kill the Afflicted Gilneans.
-- The sparring limit held them at 85 % against melee and at 1 health against Shoot 93634.
-- Needs a restart (sparring data loads at startup).
-- @touched: creature_sparring_template 50471

DELETE FROM `creature_sparring_template` WHERE `CreatureID`=50471;
