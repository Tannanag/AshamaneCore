-- Duskhaven vendors: Chris Moller's pie option opens his shop, and his pie-or-cake chat no longer
-- drops a map pin on him; Marie Allen's second copy stands in the storm cellar in 183, not stacked
-- on the first in 182.
-- `.reload gossip_menu_option`; the creature row needs a restart.
-- @touched: gossip_menu_option 11794; gossip_menu_option_action 11794,11795; creature 801670

UPDATE `gossip_menu_option` SET `OptionType`=3, `OptionNpcflag`=128 WHERE `MenuID`=11794 AND `OptionIndex`=0;

UPDATE `gossip_menu_option_action` SET `ActionPoiId`=0 WHERE `MenuID` IN (11794,11795);

UPDATE `creature` SET `PhaseId`=183 WHERE `guid`=801670 AND `id`=36779;
