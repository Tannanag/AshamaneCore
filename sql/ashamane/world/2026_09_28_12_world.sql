-- Gilneas, Gasping for Breath 14395: the clicker casts the rescue, and the sparkles have no tooltip.
-- @touched: npc_spellclick_spells 36440; gameobject_template_addon 197333

UPDATE `npc_spellclick_spells` SET `cast_flags`=1 WHERE `npc_entry`=36440 AND `spell_id`=68735;

UPDATE `gameobject_template_addon` SET `flags`=20 WHERE `entry`=197333;
