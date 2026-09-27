-- Gilneas, In Need of Ingredients 14320: Invasion Camera finds the camera, so the cinematic plays at the turn-in.
-- @touched: gameobject 51003241; conditions (13,2,69296); gameobject_template 196394

UPDATE `gameobject` SET `PhaseId`=181 WHERE `guid`=51003241;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=2 AND `SourceEntry`=69296;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,2,69296,0,0,31,0,5,197337,0,0,0,0,'','Invasion Camera targets Gilneas Invasion Camera');

UPDATE `gameobject_template` SET `ScriptName`='' WHERE `entry`=196394;
