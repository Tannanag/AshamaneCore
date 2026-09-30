-- Gilneas, Exodus 24438. Phase 186 (69484) keeps only its zone row; the area rows were all inside
-- zone 4714 and added nothing. Every row keyed on the ride aura 72764 is re-checked as the player
-- gets off the coach, and a row for an area they are not in took 186 away again, so the coach
-- dropped out of sight for an instant. Needs a restart.
-- @touched: spell_area 69484

DELETE FROM `spell_area` WHERE `spell`=69484 AND `quest_start`=14466 AND `area`<>4714;
