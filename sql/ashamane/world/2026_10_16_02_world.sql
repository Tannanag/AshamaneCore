-- Admiral Nightwind 36616: "I am ready." only while he has Rut'theran Village 14434 for the player
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=12609 AND `SourceEntry`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,12609,0,0,0,8,0,26706,0,0,0,0,0,'','Admiral Nightwind - show gossip option 0 if Endgame rewarded'),
(15,12609,0,0,0,47,0,14434,11,0,0,0,0,'','Admiral Nightwind - show gossip option 0 if Rut''theran Village not taken, complete or in progress');
