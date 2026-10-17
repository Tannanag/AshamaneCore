-- Lorna Crowley, Worgen Warrior, Gilnean Sharpshooter (gunship): no movement flag update, gravity set by the rope
UPDATE `creature_template` SET `flags_extra`=`flags_extra`|0x200 WHERE `entry` IN (43566,43651,43703);
