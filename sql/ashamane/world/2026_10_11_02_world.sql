-- Gilneas: Slowing the Inevitable 24920 - the Forsaken Invaders 38363 on the plague fields (phase 188).
-- 228 stand (23 of them with plague guns shoot plague), 18 walk short beats, 56 run plague barrels
-- between the spigots and the catapults (npc_gilneas_plague_barrel_runner, the routes are in the script).
-- The barrel is summoned by the runner, so the permanent accessory and the click-to-ride row go.
-- The formation followers 300000618-300000681 are not touched. Needs the rebuilt worldserver and a restart.

-- rows on map 0 at the catapult seat offset, and rows with no invader of their own
DELETE FROM `creature_addon` WHERE `guid` IN (803317,803330,803334,803336,803342,803344,803349,803356,803368,803376,803405,803418,803426,803435,803437,803445,803448,803458,803480,803484,803538,803556,803569,803572,803590,803607,803615,803618,803641,803662,803664,803693,803704,803714,803718,803745,803749,803759,803764,803768,803782,803794,803797,803808,803817,803829,803830,803831,803908,803915,803916,803917,803921,803922,803923);
DELETE FROM `creature` WHERE `id`=38363 AND `guid` IN (803317,803330,803334,803336,803342,803344,803349,803356,803368,803376,803405,803418,803426,803435,803437,803445,803448,803458,803480,803484,803538,803556,803569,803572,803590,803607,803615,803618,803641,803662,803664,803693,803704,803714,803718,803745,803749,803759,803764,803768,803782,803794,803797,803808,803817,803829,803830,803831,803908,803915,803916,803917,803921,803922,803923);
DELETE FROM `creature_addon` WHERE `guid` IN (803362,803365,803371,803373,803375,803379,803385,803388,803389,803391,803398,803399,803401,803412,803415,803434,803436,803439,803441,803442,803446,803447,803451,803453,803454,803464,803472,803475,803476,803477,803485,803508,803515,803520,803521,803524,803531,803550,803559,803578,803580,803626,803629,803630,803631,803632,803633,803634,803635,803636,803644,803708,803710,803712,803713,803731,803732,803734,803738,803748,803754,803755,803756,803758,803762,803765,803776,803781,803784,803787,803788,803789,803791,803792,803816,803819,803824,803825,803853,803854,803856,803857,803858,803859,803860,803861,803862,803863,803864,803866,803868,803869,803870,803871,803872,803873,803874,803875,803876,803877,803878,803879,803882,803883,803884,803885,803887,803888,803889,803890,803891,803892,803893,803894,803895,803896,803899,803900,803901,803903,803904,803905,803906,803909,803913);
DELETE FROM `creature` WHERE `id`=38363 AND `guid` IN (803362,803365,803371,803373,803375,803379,803385,803388,803389,803391,803398,803399,803401,803412,803415,803434,803436,803439,803441,803442,803446,803447,803451,803453,803454,803464,803472,803475,803476,803477,803485,803508,803515,803520,803521,803524,803531,803550,803559,803578,803580,803626,803629,803630,803631,803632,803633,803634,803635,803636,803644,803708,803710,803712,803713,803731,803732,803734,803738,803748,803754,803755,803756,803758,803762,803765,803776,803781,803784,803787,803788,803789,803791,803792,803816,803819,803824,803825,803853,803854,803856,803857,803858,803859,803860,803861,803862,803863,803864,803866,803868,803869,803870,803871,803872,803873,803874,803875,803876,803877,803878,803879,803882,803883,803884,803885,803887,803888,803889,803890,803891,803892,803893,803894,803895,803896,803899,803900,803901,803903,803904,803905,803906,803909,803913);

DELETE FROM `vehicle_template_accessory` WHERE `entry`=38363;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=38363;
UPDATE `creature_template` SET `ScriptName`='npc_gilneas_empty_plague_barrel' WHERE `entry`=38366;
DELETE FROM `creature_template_scaling` WHERE `Entry` IN (38366,38375);
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(38366,5,20,0,0,0),
(38375,5,20,0,0,0);

UPDATE `creature` SET `spawntimesecs`=15 WHERE `id`=38363 AND `map`=654;
-- equipment 2 is empty; 1 is the plague gun
UPDATE `creature` SET `equipment_id`=2, `wander_distance`=0, `MovementType`=0, `ScriptName`='' WHERE `id`=38363 AND `guid` IN (803303,803305,803306,803307,803308,803309,803310,803311,803312,803313,803314,803315,803316,803318,803319,803321,803322,803323,803324,803325,803326,803327,803328,803329,803331,803332,803333,803335,803338,803339,803340,803341,803345,803346,803347,803348,803350,803351,803353,803355,803357,803358,803359,803360,803364,803366,803367,803370,803372,803377,803378,803380,803381,803382,803383,803390,803392,803393,803395,803396,803397,803400,803402,803403,803404,803406,803407,803408,803411,803413,803414,803416,803420,803421,803422,803423,803424,803427,803428,803430,803462,803465,803467,803470,803471,803473,803474,803478,803483,803488,803489,803492,803494,803495,803498,803499,803501,803502,803505,803514,803516,803522,803535,803537,803539,803541,803544,803547,803548,803549,803551,803552,803555,803560,803561,803562,803563,803564,803565,803566,803568,803570,803574,803575,803576,803586,803589,803592,803605,803609,803611,803613,803617,803623,803637,803639,803640,803642,803643,803645,803646,803647,803648,803650,803653,803654,803655,803657,803660,803661,803667,803675,803676,803678,803681,803682,803685,803687,803689,803691,803694,803696,803699,803700,803701,803702,803716,803717,803719,803720,803723,803725,803726,803727,803728,803729,803733,803735,803736,803740,803742,803744,803746,803747,803750,803752,803761,803763,803767,803769,803770,803772,803774,803778,803783,803786,803796,803798,803799,803800,803805,803809,803810,803813,803814,803815,803818,803820,803821,803826,803827,803832,803833,803834,803835,803836,803837,803838,803839,803840,803841,803842,803843,803844,803847,803849,803850,803851,803394,803425,803481,803504,803523,803533,803571,803588,803604,803649,803659,803677,803679,803697,803724,803743,803779,803855,803449,803450,803456,803457,803459,803461,803466,803469,803479,803482,803486,803487,803496,803506,803507,803509,803525,803526,803527,803529,803530,803534,803542,803545,803557,803573,803577,803579,803582,803584,803593,803594,803595,803596,803597,803599,803601,803602,803603,803606,803608,803610,803614,803616,803619,803627,803638,803680,803683,803705,803707,803898,803902,803907,803911,803912);
UPDATE `creature_addon` SET `path_id`=0, `emote`=0, `SheathState`=1 WHERE `guid` IN (803303,803305,803306,803307,803308,803309,803310,803311,803312,803313,803314,803315,803316,803318,803319,803321,803322,803323,803324,803325,803326,803327,803328,803329,803331,803332,803333,803335,803338,803339,803340,803341,803345,803346,803347,803348,803350,803351,803353,803355,803357,803358,803359,803360,803364,803366,803367,803370,803372,803377,803378,803380,803381,803382,803383,803390,803392,803393,803395,803396,803397,803400,803402,803403,803404,803406,803407,803408,803411,803413,803414,803416,803420,803421,803422,803423,803424,803427,803428,803430,803462,803465,803467,803470,803471,803473,803474,803478,803483,803488,803489,803492,803494,803495,803498,803499,803501,803502,803505,803514,803516,803522,803535,803537,803539,803541,803544,803547,803548,803549,803551,803552,803555,803560,803561,803562,803563,803564,803565,803566,803568,803570,803574,803575,803576,803586,803589,803592,803605,803609,803611,803613,803617,803623,803637,803639,803640,803642,803643,803645,803646,803647,803648,803650,803653,803654,803655,803657,803660,803661,803667,803675,803676,803678,803681,803682,803685,803687,803689,803691,803694,803696,803699,803700,803701,803702,803716,803717,803719,803720,803723,803725,803726,803727,803728,803729,803733,803735,803736,803740,803742,803744,803746,803747,803750,803752,803761,803763,803767,803769,803770,803772,803774,803778,803783,803786,803796,803798,803799,803800,803805,803809,803810,803813,803814,803815,803818,803820,803821,803826,803827,803832,803833,803834,803835,803836,803837,803838,803839,803840,803841,803842,803843,803844,803847,803849,803850,803851,803394,803425,803481,803504,803523,803533,803571,803588,803604,803649,803659,803677,803679,803697,803724,803743,803779,803855,803449,803450,803456,803457,803459,803461,803466,803469,803479,803482,803486,803487,803496,803506,803507,803509,803525,803526,803527,803529,803530,803534,803542,803545,803557,803573,803577,803579,803582,803584,803593,803594,803595,803596,803597,803599,803601,803602,803603,803606,803608,803610,803614,803616,803619,803627,803638,803680,803683,803705,803707,803898,803902,803907,803911,803912);

-- shooters
UPDATE `creature` SET `equipment_id`=1, `ScriptName`='npc_gilneas_plague_shooter' WHERE `id`=38363 AND `guid` IN (803305,803307,803309,803310,803311,803312,803313,803316,803318,803319,803322,803324,803326,803327,803329,803331,803333,803347,803360,803364,803372,803377,803395);
UPDATE `creature_addon` SET `SheathState`=2 WHERE `guid` IN (803305,803307,803309,803310,803311,803312,803313,803316,803318,803319,803322,803324,803326,803327,803329,803331,803333,803347,803360,803364,803372,803377,803395);

-- barrel runners, each on a point of its network
UPDATE `creature` SET `position_x`=-1126.884, `position_y`=1655.656, `position_z`=32.468, `orientation`=5.956, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803449;
UPDATE `creature` SET `position_x`=-1122.314, `position_y`=1643.437, `position_z`=32.437, `orientation`=4.009, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803450;
UPDATE `creature` SET `position_x`=-1042.668, `position_y`=1648.337, `position_z`=52.641, `orientation`=4.025, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803456;
UPDATE `creature` SET `position_x`=-1104.330, `position_y`=1648.000, `position_z`=31.004, `orientation`=3.912, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803457;
UPDATE `creature` SET `position_x`=-1125.592, `position_y`=1658.965, `position_z`=32.617, `orientation`=3.999, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803459;
UPDATE `creature` SET `position_x`=-1099.560, `position_y`=1643.580, `position_z`=33.320, `orientation`=3.828, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803461;
UPDATE `creature` SET `position_x`=-1119.943, `position_y`=1641.292, `position_z`=32.313, `orientation`=3.936, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803466;
UPDATE `creature` SET `position_x`=-1024.991, `position_y`=1642.552, `position_z`=52.780, `orientation`=4.703, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803469;
UPDATE `creature` SET `position_x`=-1108.484, `position_y`=1626.320, `position_z`=32.582, `orientation`=0.911, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803479;
UPDATE `creature` SET `position_x`=-1111.918, `position_y`=1629.102, `position_z`=32.366, `orientation`=4.040, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803482;
UPDATE `creature` SET `position_x`=-1042.080, `position_y`=1646.889, `position_z`=52.641, `orientation`=0.794, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803486;
UPDATE `creature` SET `position_x`=-1111.106, `position_y`=1628.403, `position_z`=32.431, `orientation`=4.175, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803487;
UPDATE `creature` SET `position_x`=-1028.890, `position_y`=1678.650, `position_z`=52.810, `orientation`=2.551, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803496;
UPDATE `creature` SET `position_x`=-1029.167, `position_y`=1683.945, `position_z`=52.808, `orientation`=2.329, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803506;
UPDATE `creature` SET `position_x`=-1029.554, `position_y`=1677.231, `position_z`=52.810, `orientation`=4.025, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803507;
UPDATE `creature` SET `position_x`=-1012.340, `position_y`=1667.860, `position_z`=52.819, `orientation`=0.639, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803509;
UPDATE `creature` SET `position_x`=-1024.991, `position_y`=1642.552, `position_z`=52.780, `orientation`=3.573, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803525;
UPDATE `creature` SET `position_x`=-1029.210, `position_y`=1679.170, `position_z`=52.810, `orientation`=2.745, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803526;
UPDATE `creature` SET `position_x`=-1012.477, `position_y`=1668.453, `position_z`=52.805, `orientation`=2.653, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803527;
UPDATE `creature` SET `position_x`=-1025.655, `position_y`=1684.094, `position_z`=52.806, `orientation`=2.745, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803529;
UPDATE `creature` SET `position_x`=-1012.340, `position_y`=1667.860, `position_z`=52.819, `orientation`=5.332, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803530;
UPDATE `creature` SET `position_x`=-1040.957, `position_y`=1646.589, `position_z`=52.652, `orientation`=2.653, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803534;
UPDATE `creature` SET `position_x`=-1011.578, `position_y`=1667.799, `position_z`=52.896, `orientation`=2.551, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803542;
UPDATE `creature` SET `position_x`=-1024.095, `position_y`=1639.885, `position_z`=52.781, `orientation`=4.397, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803545;
UPDATE `creature` SET `position_x`=-1000.293, `position_y`=1598.024, `position_z`=35.885, `orientation`=4.607, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803557;
UPDATE `creature` SET `position_x`=-996.040, `position_y`=1600.214, `position_z`=37.120, `orientation`=4.529, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803573;
UPDATE `creature` SET `position_x`=-995.526, `position_y`=1600.682, `position_z`=37.332, `orientation`=3.285, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803577;
UPDATE `creature` SET `position_x`=-939.156, `position_y`=1626.562, `position_z`=68.354, `orientation`=1.668, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803579;
UPDATE `creature` SET `position_x`=-985.866, `position_y`=1567.679, `position_z`=35.222, `orientation`=4.506, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803582;
UPDATE `creature` SET `position_x`=-938.194, `position_y`=1627.427, `position_z`=68.359, `orientation`=4.246, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803584;
UPDATE `creature` SET `position_x`=-964.391, `position_y`=1530.208, `position_z`=46.870, `orientation`=2.341, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803593;
UPDATE `creature` SET `position_x`=-911.179, `position_y`=1569.415, `position_z`=32.856, `orientation`=4.944, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803594;
UPDATE `creature` SET `position_x`=-938.542, `position_y`=1626.891, `position_z`=68.356, `orientation`=1.182, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803595;
UPDATE `creature` SET `position_x`=-911.983, `position_y`=1645.755, `position_z`=68.383, `orientation`=3.070, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803596;
UPDATE `creature` SET `position_x`=-926.042, `position_y`=1626.550, `position_z`=68.356, `orientation`=2.957, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803597;
UPDATE `creature` SET `position_x`=-928.064, `position_y`=1626.488, `position_z`=68.356, `orientation`=4.161, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803599;
UPDATE `creature` SET `position_x`=-912.151, `position_y`=1644.747, `position_z`=68.398, `orientation`=4.944, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803601;
UPDATE `creature` SET `position_x`=-938.542, `position_y`=1626.891, `position_z`=68.356, `orientation`=4.975, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803602;
UPDATE `creature` SET `position_x`=-911.689, `position_y`=1644.609, `position_z`=68.392, `orientation`=5.664, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803603;
UPDATE `creature` SET `position_x`=-944.783, `position_y`=1499.120, `position_z`=45.295, `orientation`=5.777, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803606;
UPDATE `creature` SET `position_x`=-964.721, `position_y`=1530.208, `position_z`=46.859, `orientation`=2.033, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803608;
UPDATE `creature` SET `position_x`=-880.208, `position_y`=1568.984, `position_z`=30.466, `orientation`=0.487, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803610;
UPDATE `creature` SET `position_x`=-926.042, `position_y`=1626.550, `position_z`=68.356, `orientation`=4.142, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803614;
UPDATE `creature` SET `position_x`=-912.151, `position_y`=1644.747, `position_z`=68.398, `orientation`=2.658, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803616;
UPDATE `creature` SET `position_x`=-911.983, `position_y`=1645.755, `position_z`=68.383, `orientation`=2.658, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803619;
UPDATE `creature` SET `position_x`=-872.073, `position_y`=1529.570, `position_z`=34.155, `orientation`=4.869, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803627;
UPDATE `creature` SET `position_x`=-872.073, `position_y`=1529.570, `position_z`=34.155, `orientation`=4.917, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803638;
UPDATE `creature` SET `position_x`=-943.939, `position_y`=1498.844, `position_z`=45.364, `orientation`=1.155, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803680;
UPDATE `creature` SET `position_x`=-927.226, `position_y`=1509.418, `position_z`=44.428, `orientation`=5.549, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803683;
UPDATE `creature` SET `position_x`=-894.961, `position_y`=1532.890, `position_z`=35.403, `orientation`=2.657, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803705;
UPDATE `creature` SET `position_x`=-890.523, `position_y`=1536.280, `position_z`=33.605, `orientation`=3.993, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803707;
UPDATE `creature` SET `position_x`=-991.080, `position_y`=1596.595, `position_z`=37.083, `orientation`=1.098, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803898;
UPDATE `creature` SET `position_x`=-1026.575, `position_y`=1643.295, `position_z`=52.772, `orientation`=1.174, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803902;
UPDATE `creature` SET `position_x`=-965.835, `position_y`=1529.167, `position_z`=46.917, `orientation`=2.268, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803907;
UPDATE `creature` SET `position_x`=-1029.443, `position_y`=1685.342, `position_z`=52.807, `orientation`=2.772, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803911;
UPDATE `creature` SET `position_x`=-1026.575, `position_y`=1643.295, `position_z`=52.772, `orientation`=1.173, `ScriptName`='npc_gilneas_plague_barrel_runner' WHERE `id`=38363 AND `guid`=803912;

-- walkers: each spawn stands on the last point of its path
UPDATE `creature` SET `position_x`=-1292.270, `position_y`=1773.200, `position_z`=12.103, `orientation`=5.707, `MovementType`=2 WHERE `id`=38363 AND `guid`=803394;
UPDATE `creature_addon` SET `path_id`=8033940 WHERE `guid`=803394;
DELETE FROM `waypoint_data` WHERE `id`=8033940;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8033940,1,-1291.073,1776.622,12.084,0.000,0,0,0,100,0),
(8033940,2,-1294.807,1771.394,12.065,0.000,0,0,0,100,0),
(8033940,3,-1291.073,1776.622,12.084,0.000,0,0,0,100,0),
(8033940,4,-1294.807,1771.394,12.065,0.000,0,0,0,100,0),
(8033940,5,-1292.270,1773.200,12.103,5.707,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1179.580, `position_y`=1692.540, `position_z`=28.761, `orientation`=5.393, `MovementType`=2 WHERE `id`=38363 AND `guid`=803425;
UPDATE `creature_addon` SET `path_id`=8034250 WHERE `guid`=803425;
DELETE FROM `waypoint_data` WHERE `id`=8034250;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8034250,1,-1178.120,1695.345,28.793,0.000,0,0,0,100,0),
(8034250,2,-1182.002,1690.835,28.724,0.000,0,0,0,100,0),
(8034250,3,-1178.120,1695.345,28.793,0.000,0,0,0,100,0),
(8034250,4,-1182.002,1690.835,28.724,0.000,0,0,0,100,0),
(8034250,5,-1178.120,1695.345,28.793,0.000,0,0,0,100,0),
(8034250,6,-1182.002,1690.835,28.724,0.000,0,0,0,100,0),
(8034250,7,-1179.580,1692.540,28.761,5.393,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1091.110, `position_y`=1625.880, `position_z`=33.512, `orientation`=5.672, `MovementType`=2 WHERE `id`=38363 AND `guid`=803481;
UPDATE `creature_addon` SET `path_id`=8034810 WHERE `guid`=803481;
DELETE FROM `waypoint_data` WHERE `id`=8034810;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8034810,1,-1093.337,1623.821,33.397,0.000,0,0,0,100,0),
(8034810,2,-1090.155,1628.991,33.587,0.000,0,0,0,100,0),
(8034810,3,-1093.337,1623.821,33.397,0.000,0,0,0,100,0),
(8034810,4,-1090.155,1628.991,33.587,0.000,0,0,0,100,0),
(8034810,5,-1093.337,1623.821,33.397,0.000,0,0,0,100,0),
(8034810,6,-1090.155,1628.991,33.587,0.000,0,0,0,100,0),
(8034810,7,-1091.110,1625.880,33.512,5.672,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1206.540, `position_y`=1597.640, `position_z`=24.516, `orientation`=4.599, `MovementType`=2 WHERE `id`=38363 AND `guid`=803504;
UPDATE `creature_addon` SET `path_id`=8035040 WHERE `guid`=803504;
DELETE FROM `waypoint_data` WHERE `id`=8035040;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8035040,1,-1206.911,1594.375,24.625,0.000,0,0,0,100,0),
(8035040,2,-1208.082,1601.224,24.274,0.000,0,0,0,100,0),
(8035040,3,-1206.911,1594.375,24.625,0.000,0,0,0,100,0),
(8035040,4,-1208.082,1601.224,24.274,0.000,0,0,0,100,0),
(8035040,5,-1206.911,1594.375,24.625,0.000,0,0,0,100,0),
(8035040,6,-1208.082,1601.224,24.274,0.000,0,0,0,100,0),
(8035040,7,-1206.540,1597.640,24.516,4.599,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1013.580, `position_y`=1652.189, `position_z`=52.966, `orientation`=2.736, `MovementType`=2 WHERE `id`=38363 AND `guid`=803523;
UPDATE `creature_addon` SET `path_id`=8035230 WHERE `guid`=803523;
DELETE FROM `waypoint_data` WHERE `id`=8035230;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8035230,1,-1022.142,1655.870,52.806,0.000,0,0,0,100,0),
(8035230,2,-1031.302,1661.116,52.785,0.000,0,0,0,100,0),
(8035230,3,-1035.111,1666.800,52.789,0.000,0,0,0,100,0),
(8035230,4,-1043.220,1670.061,52.744,0.000,0,0,0,100,0),
(8035230,5,-1049.538,1667.590,52.684,0.000,0,0,0,100,0),
(8035230,6,-1043.220,1670.061,52.744,0.000,0,0,0,100,0),
(8035230,7,-1035.111,1666.800,52.789,0.000,0,0,0,100,0),
(8035230,8,-1031.302,1661.116,52.785,0.000,0,0,0,100,0),
(8035230,9,-1022.142,1655.870,52.806,0.000,0,0,0,100,0),
(8035230,10,-1013.580,1652.189,52.966,0.000,0,0,0,100,0);

UPDATE `creature` SET `position_x`=-1017.270, `position_y`=1593.860, `position_z`=34.541, `orientation`=5.986, `MovementType`=2 WHERE `id`=38363 AND `guid`=803533;
UPDATE `creature_addon` SET `path_id`=8035330 WHERE `guid`=803533;
DELETE FROM `waypoint_data` WHERE `id`=8035330;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8035330,1,-1017.028,1597.219,34.740,0.000,0,0,0,100,0),
(8035330,2,-1018.844,1591.500,34.264,0.000,0,0,0,100,0),
(8035330,3,-1017.028,1597.219,34.740,0.000,0,0,0,100,0),
(8035330,4,-1018.844,1591.500,34.264,0.000,0,0,0,100,0),
(8035330,5,-1017.028,1597.219,34.740,0.000,0,0,0,100,0),
(8035330,6,-1018.844,1591.500,34.264,0.000,0,0,0,100,0),
(8035330,7,-1017.270,1593.860,34.541,5.986,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1040.940, `position_y`=1547.730, `position_z`=46.677, `orientation`=5.750, `MovementType`=2 WHERE `id`=38363 AND `guid`=803571;
UPDATE `creature_addon` SET `path_id`=8035710 WHERE `guid`=803571;
DELETE FROM `waypoint_data` WHERE `id`=8035710;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8035710,1,-1043.505,1546.260,46.771,0.000,0,0,0,100,0),
(8035710,2,-1041.092,1551.299,46.345,0.000,0,0,0,100,0),
(8035710,3,-1043.505,1546.260,46.771,0.000,0,0,0,100,0),
(8035710,4,-1041.092,1551.299,46.345,0.000,0,0,0,100,0),
(8035710,5,-1043.505,1546.260,46.771,0.000,0,0,0,100,0),
(8035710,6,-1041.092,1551.299,46.345,0.000,0,0,0,100,0),
(8035710,7,-1043.505,1546.260,46.771,0.000,0,0,0,100,0),
(8035710,8,-1041.092,1551.299,46.345,0.000,0,0,0,100,0),
(8035710,9,-1040.940,1547.730,46.677,5.750,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-956.889, `position_y`=1574.059, `position_z`=35.079, `orientation`=6.182, `MovementType`=2 WHERE `id`=38363 AND `guid`=803588;
UPDATE `creature_addon` SET `path_id`=8035880 WHERE `guid`=803588;
DELETE FROM `waypoint_data` WHERE `id`=8035880;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8035880,1,-943.965,1572.738,35.051,0.000,0,0,0,100,0),
(8035880,2,-956.889,1574.059,35.079,6.182,9700,0,0,100,0),
(8035880,3,-967.913,1577.036,35.411,0.000,0,0,0,100,0),
(8035880,4,-956.889,1574.059,35.079,6.182,9700,0,0,100,0);

UPDATE `creature` SET `position_x`=-910.465, `position_y`=1653.960, `position_z`=68.092, `orientation`=2.796, `MovementType`=2 WHERE `id`=38363 AND `guid`=803604;
UPDATE `creature_addon` SET `path_id`=8036040 WHERE `guid`=803604;
DELETE FROM `waypoint_data` WHERE `id`=8036040;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036040,1,-917.569,1656.516,68.405,0.000,0,0,0,100,0),
(8036040,2,-927.875,1656.618,68.358,0.000,0,0,0,100,0),
(8036040,3,-938.075,1665.708,66.447,0.000,0,0,0,100,0),
(8036040,4,-927.875,1656.618,68.358,0.000,0,0,0,100,0),
(8036040,5,-917.569,1656.516,68.405,0.000,0,0,0,100,0),
(8036040,6,-910.465,1653.960,68.092,0.000,0,0,0,100,0);

UPDATE `creature` SET `position_x`=-837.309, `position_y`=1558.030, `position_z`=28.067, `orientation`=0.559, `MovementType`=2 WHERE `id`=38363 AND `guid`=803649;
UPDATE `creature_addon` SET `path_id`=8036490 WHERE `guid`=803649;
DELETE FROM `waypoint_data` WHERE `id`=8036490;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036490,1,-840.648,1560.984,27.839,0.000,0,0,0,100,0),
(8036490,2,-835.889,1554.795,28.034,0.000,0,0,0,100,0),
(8036490,3,-840.648,1560.984,27.839,0.000,0,0,0,100,0),
(8036490,4,-835.889,1554.795,28.034,0.000,0,0,0,100,0),
(8036490,5,-837.309,1558.030,28.067,0.559,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-838.833, `position_y`=1547.520, `position_z`=28.021, `orientation`=5.690, `MovementType`=2 WHERE `id`=38363 AND `guid`=803659;
UPDATE `creature_addon` SET `path_id`=8036590 WHERE `guid`=803659;
DELETE FROM `waypoint_data` WHERE `id`=8036590;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036590,1,-841.564,1545.795,28.023,0.000,0,0,0,100,0),
(8036590,2,-838.318,1551.188,28.034,0.000,0,0,0,100,0),
(8036590,3,-841.564,1545.795,28.023,0.000,0,0,0,100,0),
(8036590,4,-838.318,1551.188,28.034,0.000,0,0,0,100,0),
(8036590,5,-841.564,1545.795,28.023,0.000,0,0,0,100,0),
(8036590,6,-838.318,1551.188,28.034,0.000,0,0,0,100,0),
(8036590,7,-841.564,1545.795,28.023,0.000,0,0,0,100,0),
(8036590,8,-838.318,1551.188,28.034,0.000,0,0,0,100,0),
(8036590,9,-838.833,1547.520,28.021,5.690,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-969.188, `position_y`=1506.891, `position_z`=47.601, `orientation`=1.585, `MovementType`=2 WHERE `id`=38363 AND `guid`=803677;
UPDATE `creature_addon` SET `path_id`=8036770 WHERE `guid`=803677;
DELETE FROM `waypoint_data` WHERE `id`=8036770;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036770,1,-969.264,1512.411,47.357,0.000,0,0,0,100,0),
(8036770,2,-965.837,1517.597,47.230,0.000,0,0,0,100,0),
(8036770,3,-959.760,1519.332,47.461,0.000,0,0,0,100,0),
(8036770,4,-965.837,1517.597,47.230,0.000,0,0,0,100,0),
(8036770,5,-969.264,1512.411,47.357,0.000,0,0,0,100,0),
(8036770,6,-969.188,1506.891,47.601,0.000,0,0,0,100,0);

UPDATE `creature` SET `position_x`=-971.519, `position_y`=1523.854, `position_z`=47.048, `orientation`=4.582, `MovementType`=2 WHERE `id`=38363 AND `guid`=803679;
UPDATE `creature_addon` SET `path_id`=8036790 WHERE `guid`=803679;
DELETE FROM `waypoint_data` WHERE `id`=8036790;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036790,1,-972.569,1515.851,47.304,0.000,0,0,0,100,0),
(8036790,2,-977.087,1512.856,47.505,0.000,0,0,0,100,0),
(8036790,3,-984.818,1512.901,47.771,0.000,0,0,0,100,0),
(8036790,4,-977.087,1512.856,47.505,0.000,0,0,0,100,0),
(8036790,5,-972.569,1515.851,47.304,0.000,0,0,0,100,0),
(8036790,6,-971.519,1523.854,47.048,0.000,0,0,0,100,0);

UPDATE `creature` SET `position_x`=-991.200, `position_y`=1453.910, `position_z`=47.187, `orientation`=0.314, `MovementType`=2 WHERE `id`=38363 AND `guid`=803697;
UPDATE `creature_addon` SET `path_id`=8036970 WHERE `guid`=803697;
DELETE FROM `waypoint_data` WHERE `id`=8036970;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8036970,1,-992.582,1457.260,46.579,0.000,0,0,0,100,0),
(8036970,2,-991.229,1450.566,47.527,0.000,0,0,0,100,0),
(8036970,3,-992.582,1457.260,46.579,0.000,0,0,0,100,0),
(8036970,4,-991.229,1450.566,47.527,0.000,0,0,0,100,0),
(8036970,5,-991.200,1453.910,47.187,0.314,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1054.137, `position_y`=1404.444, `position_z`=40.446, `orientation`=6.039, `MovementType`=2 WHERE `id`=38363 AND `guid`=803724;
UPDATE `creature_addon` SET `path_id`=8037240 WHERE `guid`=803724;
DELETE FROM `waypoint_data` WHERE `id`=8037240;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8037240,1,-1055.882,1400.833,39.489,0.000,0,0,0,100,0),
(8037240,2,-1054.153,1408.852,41.053,0.000,0,0,0,100,0),
(8037240,3,-1055.882,1400.833,39.489,0.000,0,0,0,100,0),
(8037240,4,-1054.153,1408.852,41.053,0.000,0,0,0,100,0),
(8037240,5,-1055.882,1400.833,39.489,0.000,0,0,0,100,0),
(8037240,6,-1054.153,1408.852,41.053,0.000,0,0,0,100,0),
(8037240,7,-1054.137,1404.444,40.446,6.039,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1113.860, `position_y`=1461.180, `position_z`=32.440, `orientation`=4.237, `MovementType`=2 WHERE `id`=38363 AND `guid`=803743;
UPDATE `creature_addon` SET `path_id`=8037430 WHERE `guid`=803743;
DELETE FROM `waypoint_data` WHERE `id`=8037430;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8037430,1,-1113.995,1465.109,32.508,0.000,0,0,0,100,0),
(8037430,2,-1115.415,1458.158,32.222,0.000,0,0,0,100,0),
(8037430,3,-1113.995,1465.109,32.508,0.000,0,0,0,100,0),
(8037430,4,-1115.415,1458.158,32.222,0.000,0,0,0,100,0),
(8037430,5,-1113.995,1465.109,32.508,0.000,0,0,0,100,0),
(8037430,6,-1113.860,1461.180,32.440,4.237,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1200.980, `position_y`=1484.260, `position_z`=24.537, `orientation`=5.934, `MovementType`=2 WHERE `id`=38363 AND `guid`=803779;
UPDATE `creature_addon` SET `path_id`=8037790 WHERE `guid`=803779;
DELETE FROM `waypoint_data` WHERE `id`=8037790;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8037790,1,-1202.625,1480.839,24.086,0.000,0,0,0,100,0),
(8037790,2,-1200.786,1488.790,25.020,0.000,0,0,0,100,0),
(8037790,3,-1202.625,1480.839,24.086,0.000,0,0,0,100,0),
(8037790,4,-1200.786,1488.790,25.020,0.000,0,0,0,100,0),
(8037790,5,-1202.625,1480.839,24.086,0.000,0,0,0,100,0),
(8037790,6,-1200.786,1488.790,25.020,0.000,0,0,0,100,0),
(8037790,7,-1202.625,1480.839,24.086,0.000,0,0,0,100,0),
(8037790,8,-1200.786,1488.790,25.020,0.000,0,0,0,100,0),
(8037790,9,-1200.980,1484.260,24.537,5.934,5300,0,0,100,0);

UPDATE `creature` SET `position_x`=-1229.100, `position_y`=1727.571, `position_z`=20.212, `orientation`=5.603, `MovementType`=2 WHERE `id`=38363 AND `guid`=803855;
UPDATE `creature_addon` SET `path_id`=8038550 WHERE `guid`=803855;
DELETE FROM `waypoint_data` WHERE `id`=8038550;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_type`,`action`,`action_chance`,`wpguid`) VALUES
(8038550,1,-1231.656,1726.163,20.104,0.000,0,0,0,100,0),
(8038550,2,-1228.080,1731.198,20.181,0.000,0,0,0,100,0),
(8038550,3,-1231.656,1726.163,20.104,0.000,0,0,0,100,0),
(8038550,4,-1228.080,1731.198,20.181,0.000,0,0,0,100,0),
(8038550,5,-1231.656,1726.163,20.104,0.000,0,0,0,100,0),
(8038550,6,-1228.080,1731.198,20.181,0.000,0,0,0,100,0),
(8038550,7,-1229.100,1727.571,20.212,5.603,5300,0,0,100,0);

