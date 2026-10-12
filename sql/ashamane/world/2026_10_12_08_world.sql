-- Gilneas, They Have Allies, But So Do We 24681: the Orc Raiders on the Headlands
-- One spawn per point, back 30 s after death (18 s corpse + 12 s). Raiders within reach of a
-- Towering Ancient (centre within 58.5 yd, inside the 60 yd leash from their spawn) run at it and fight;
-- the rest stand until something comes to them. creature_addon and AIName need a worldserver restart.

-- Stacked rows and rows on no spawn point
DELETE FROM `creature_addon` WHERE `guid` IN (804220,804221,804222,804223,804224,804225,804226,804229,804230,804232,804238,804240,804242,804254,804255,804256,804260,804270,804274,804277,804313,804320,804334,804338,804339,804340,804349,804361,804368,804377,804378,804379,804384,804386,804392,804396,804397,804398,804399,804403,804418,804424,804425,804427,804428,804429,804430,804431,804432,804433,804434,804446,804447,804448,804450,804461,804462,804466,804469,804486,804487,804488,804489,804490,804491,804492,804494,804495,804496,804498,804501,804502,804504,804505,804507,804508,804509,804510,804511,804512,804513,804514,804515,804516,804517,804518,804519,804520,804521,804522,804523,804524,804525,804526,804527,804528,804529,804530,804534,804535,804538,804539,804540,804543,804544,804581,804584,804586,804587,804588,804589,804591,804592,804594,804595,804596,804597,804603,804604,804605,804618,804619,804621,804646,804679,804680,804681,804682,804683,804684,804685,804686,804687,804688,804689,804690,804691,804692,804693,804694,804695,804696,804697,804698,804699,804700,804701,804702,804703,804720,804721,804722,804723,804725,804726,804727,804728,804729,804730,804732,804734,804735,804736,804737,804738,804739,804740,804741,804742,804743,804744);
DELETE FROM `creature` WHERE `id`=37916 AND `guid` IN (804220,804221,804222,804223,804224,804225,804226,804229,804230,804232,804238,804240,804242,804254,804255,804256,804260,804270,804274,804277,804313,804320,804334,804338,804339,804340,804349,804361,804368,804377,804378,804379,804384,804386,804392,804396,804397,804398,804399,804403,804418,804424,804425,804427,804428,804429,804430,804431,804432,804433,804434,804446,804447,804448,804450,804461,804462,804466,804469,804486,804487,804488,804489,804490,804491,804492,804494,804495,804496,804498,804501,804502,804504,804505,804507,804508,804509,804510,804511,804512,804513,804514,804515,804516,804517,804518,804519,804520,804521,804522,804523,804524,804525,804526,804527,804528,804529,804530,804534,804535,804538,804539,804540,804543,804544,804581,804584,804586,804587,804588,804589,804591,804592,804594,804595,804596,804597,804603,804604,804605,804618,804619,804621,804646,804679,804680,804681,804682,804683,804684,804685,804686,804687,804688,804689,804690,804691,804692,804693,804694,804695,804696,804697,804698,804699,804700,804701,804702,804703,804720,804721,804722,804723,804725,804726,804727,804728,804729,804730,804732,804734,804735,804736,804737,804738,804739,804740,804741,804742,804743,804744);

-- The rows kept, each moved onto its point
UPDATE `creature` SET `position_x`=-1405.045, `position_y`=2324.247, `position_z`=51.205, `orientation`=5.207, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804236 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1348.305, `position_y`=2444.976, `position_z`=68.867, `orientation`=1.559, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804237 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1350.316, `position_y`=2456.552, `position_z`=71.985, `orientation`=1.455, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804239 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1382.686, `position_y`=2488.144, `position_z`=81.607, `orientation`=5.975, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804241 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1391.007, `position_y`=2332.431, `position_z`=51.564, `orientation`=4.583, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804245 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1335.899, `position_y`=2439.757, `position_z`=66.891, `orientation`=1.883, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804246 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1400.589, `position_y`=2483.415, `position_z`=84.565, `orientation`=6.163, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804247 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1375.970, `position_y`=2336.215, `position_z`=53.464, `orientation`=4.178, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804251 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1356.507, `position_y`=2412.003, `position_z`=65.824, `orientation`=3.736, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804252 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1310.290, `position_y`=2416.238, `position_z`=61.905, `orientation`=5.844, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804253 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1300.061, `position_y`=2457.774, `position_z`=68.085, `orientation`=2.758, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804263 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1305.851, `position_y`=2454.411, `position_z`=68.376, `orientation`=2.648, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804265 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1373.090, `position_y`=2508.467, `position_z`=83.556, `orientation`=5.388, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804268 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1297.005, `position_y`=2444.226, `position_z`=63.391, `orientation`=0.074, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804278 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1300.585, `position_y`=2449.089, `position_z`=65.996, `orientation`=2.608, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804281 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1307.858, `position_y`=2444.771, `position_z`=65.954, `orientation`=2.463, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804291 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1388.144, `position_y`=2507.242, `position_z`=85.114, `orientation`=5.639, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804292 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1380.031, `position_y`=2458.486, `position_z`=76.768, `orientation`=0.788, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804295 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1390.799, `position_y`=2491.708, `position_z`=83.467, `orientation`=5.954, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804296 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1362.896, `position_y`=2477.936, `position_z`=77.470, `orientation`=3.421, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804297 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1372.703, `position_y`=2553.157, `position_z`=92.364, `orientation`=5.027, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804298 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1317.017, `position_y`=2543.653, `position_z`=82.402, `orientation`=0.082, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804299 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1380.391, `position_y`=2554.681, `position_z`=93.382, `orientation`=5.109, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804300 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1267.826, `position_y`=2448.706, `position_z`=60.857, `orientation`=6.264, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804301 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1265.245, `position_y`=2443.181, `position_z`=58.992, `orientation`=0.221, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804302 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1260.965, `position_y`=2443.323, `position_z`=58.979, `orientation`=0.264, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804305 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1260.033, `position_y`=2505.084, `position_z`=71.185, `orientation`=1.366, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804323 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1315.318, `position_y`=2549.790, `position_z`=82.932, `orientation`=6.272, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804324 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1341.906, `position_y`=2572.711, `position_z`=89.677, `orientation`=6.029, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804327 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1346.333, `position_y`=2576.650, `position_z`=90.898, `orientation`=6.002, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804328 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1297.179, `position_y`=2422.038, `position_z`=61.460, `orientation`=0.449, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804329 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1384.271, `position_y`=2434.156, `position_z`=71.617, `orientation`=4.646, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804330 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1251.071, `position_y`=2506.306, `position_z`=71.777, `orientation`=1.567, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804331 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1356.316, `position_y`=2570.814, `position_z`=92.868, `orientation`=4.802, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804332 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1275.651, `position_y`=2511.373, `position_z`=71.693, `orientation`=0.990, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804333 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1369.290, `position_y`=2564.615, `position_z`=94.215, `orientation`=4.952, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804335 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1339.743, `position_y`=2565.517, `position_z`=88.290, `orientation`=4.620, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804336 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1350.004, `position_y`=2568.780, `position_z`=90.590, `orientation`=4.735, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804337 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1392.191, `position_y`=2480.490, `position_z`=81.999, `orientation`=6.206, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804341 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1264.734, `position_y`=2494.238, `position_z`=68.465, `orientation`=5.158, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804342 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1254.951, `position_y`=2494.752, `position_z`=69.195, `orientation`=4.969, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804343 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1320.809, `position_y`=2472.405, `position_z`=71.073, `orientation`=2.971, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804344 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1343.078, `position_y`=2463.557, `position_z`=72.836, `orientation`=3.421, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804345 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1272.755, `position_y`=2489.524, `position_z`=68.773, `orientation`=5.489, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804346 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1340.788, `position_y`=2442.794, `position_z`=67.778, `orientation`=1.776, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804347 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1386.651, `position_y`=2459.488, `position_z`=79.470, `orientation`=0.737, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804348 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1361.752, `position_y`=2460.460, `position_z`=73.286, `orientation`=0.877, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804351 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1372.430, `position_y`=2431.847, `position_z`=71.559, `orientation`=4.366, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804370 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1356.672, `position_y`=2523.382, `position_z`=84.865, `orientation`=4.899, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804371 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1415.076, `position_y`=2408.422, `position_z`=72.781, `orientation`=5.735, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804372 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1343.450, `position_y`=2446.227, `position_z`=69.027, `orientation`=1.715, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804373 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1271.191, `position_y`=2444.451, `position_z`=60.977, `orientation`=0.132, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804374 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1271.472, `position_y`=2579.941, `position_z`=83.318, `orientation`=5.300, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804375 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1390.240, `position_y`=2425.719, `position_z`=72.218, `orientation`=4.804, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804376 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1212.589, `position_y`=2490.045, `position_z`=65.973, `orientation`=4.087, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804380 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1294.797, `position_y`=2385.658, `position_z`=52.953, `orientation`=6.206, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804385 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1254.776, `position_y`=2443.681, `position_z`=59.299, `orientation`=0.362, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804387 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1353.997, `position_y`=2435.396, `position_z`=68.212, `orientation`=1.425, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804388 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1238.380, `position_y`=2390.186, `position_z`=50.393, `orientation`=3.791, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804390 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1231.425, `position_y`=2481.806, `position_z`=65.561, `orientation`=4.587, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804391 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1176.856, `position_y`=2450.023, `position_z`=59.036, `orientation`=3.169, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804393 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1169.726, `position_y`=2437.814, `position_z`=57.608, `orientation`=6.074, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804394 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1171.505, `position_y`=2453.010, `position_z`=59.544, `orientation`=5.853, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804395 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1276.557, `position_y`=2329.903, `position_z`=45.089, `orientation`=4.413, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804400 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1171.764, `position_y`=2403.191, `position_z`=54.180, `orientation`=4.877, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804401 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1244.920, `position_y`=2330.844, `position_z`=42.373, `orientation`=3.666, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804417 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1225.134, `position_y`=2382.125, `position_z`=49.413, `orientation`=3.384, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804423 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1254.179, `position_y`=2501.352, `position_z`=71.160, `orientation`=1.572, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804426 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1374.292, `position_y`=2455.852, `position_z`=74.431, `orientation`=0.678, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804435 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1221.240, `position_y`=2509.301, `position_z`=70.664, `orientation`=2.212, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804449 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1312.288, `position_y`=2517.046, `position_z`=79.797, `orientation`=3.983, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804451 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1308.021, `position_y`=2491.497, `position_z`=72.313, `orientation`=3.489, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804452 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1162.028, `position_y`=2444.811, `position_z`=57.381, `orientation`=5.917, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804455 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1164.672, `position_y`=2431.698, `position_z`=57.652, `orientation`=6.166, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804456 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1266.898, `position_y`=2512.854, `position_z`=71.462, `orientation`=0.977, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804457 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1279.774, `position_y`=2412.047, `position_z`=57.463, `orientation`=5.174, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804458 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1266.844, `position_y`=2416.224, `position_z`=55.820, `orientation`=0.925, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804459 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1152.970, `position_y`=2400.663, `position_z`=54.589, `orientation`=4.386, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804460 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1234.189, `position_y`=2377.620, `position_z`=48.628, `orientation`=3.302, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804463 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1228.675, `position_y`=2354.080, `position_z`=45.538, `orientation`=2.597, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804464 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1138.269, `position_y`=2432.786, `position_z`=58.865, `orientation`=6.015, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804465 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1258.908, `position_y`=2407.422, `position_z`=53.544, `orientation`=4.663, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804467 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1178.446, `position_y`=2530.706, `position_z`=74.991, `orientation`=2.893, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804468 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1245.715, `position_y`=2415.108, `position_z`=56.215, `orientation`=1.483, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804493 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1193.594, `position_y`=2373.872, `position_z`=51.046, `orientation`=5.955, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804497 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1292.167, `position_y`=2332.936, `position_z`=46.449, `orientation`=5.074, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804499 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1220.073, `position_y`=2468.562, `position_z`=62.627, `orientation`=3.873, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804500 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1258.677, `position_y`=2308.267, `position_z`=41.311, `orientation`=3.119, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804503 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1383.521, `position_y`=2347.450, `position_z`=54.627, `orientation`=4.457, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804506 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1414.517, `position_y`=2385.742, `position_z`=67.778, `orientation`=0.200, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804533 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1421.641, `position_y`=2407.967, `position_z`=73.513, `orientation`=5.834, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804536 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1391.562, `position_y`=2468.195, `position_z`=81.284, `orientation`=0.200, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804541 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1406.958, `position_y`=2429.052, `position_z`=77.124, `orientation`=5.198, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804542 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1397.429, `position_y`=2497.849, `position_z`=86.371, `orientation`=6.141, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804582 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1276.326, `position_y`=2504.445, `position_z`=70.697, `orientation`=1.054, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804607 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1211.280, `position_y`=2562.538, `position_z`=79.363, `orientation`=3.469, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804620 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1157.302, `position_y`=2607.273, `position_z`=80.394, `orientation`=5.298, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804643 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1169.880, `position_y`=2572.503, `position_z`=78.620, `orientation`=3.423, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804644 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1162.262, `position_y`=2608.654, `position_z`=80.698, `orientation`=3.733, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804645 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1174.517, `position_y`=2578.901, `position_z`=78.586, `orientation`=3.514, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804647 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1184.163, `position_y`=2554.014, `position_z`=78.307, `orientation`=3.215, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804648 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1174.387, `position_y`=2555.138, `position_z`=77.870, `orientation`=3.220, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804649 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1178.155, `position_y`=2543.852, `position_z`=77.131, `orientation`=3.070, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804650 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1166.354, `position_y`=2564.141, `position_z`=77.510, `orientation`=5.690, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804651 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1162.075, `position_y`=2604.408, `position_z`=80.295, `orientation`=3.699, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804652 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1191.305, `position_y`=2547.350, `position_z`=78.083, `orientation`=3.112, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804653 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1181.075, `position_y`=2563.980, `position_z`=78.431, `orientation`=3.352, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804654 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1146.278, `position_y`=2615.312, `position_z`=80.346, `orientation`=5.171, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804655 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1146.615, `position_y`=2606.887, `position_z`=79.427, `orientation`=5.211, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804657 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1157.507, `position_y`=2555.524, `position_z`=75.490, `orientation`=5.722, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804659 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1146.320, `position_y`=2600.559, `position_z`=78.575, `orientation`=5.240, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804660 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1162.934, `position_y`=2551.839, `position_z`=76.296, `orientation`=5.805, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804663 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1162.514, `position_y`=2541.497, `position_z`=75.398, `orientation`=5.937, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804674 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1264.040, `position_y`=2478.705, `position_z`=66.199, `orientation`=5.400, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804724 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1247.629, `position_y`=2317.580, `position_z`=41.635, `orientation`=3.421, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804731 AND `id`=37916;
UPDATE `creature` SET `position_x`=-1396.717, `position_y`=2430.035, `position_z`=75.409, `orientation`=4.957, `spawntimesecs`=12, `wander_distance`=0, `MovementType`=0 WHERE `guid`=804733 AND `id`=37916;

-- The points that had no row
DELETE FROM `creature` WHERE `guid` BETWEEN 300000686 AND 300000779;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 300000686 AND 300000779;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`dynamicflags`,`ScriptName`,`VerifiedBuild`) VALUES
(300000686,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1404.347,2423.446,75.281,5.205,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000687,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1388.934,2514.748,85.651,6.254,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000688,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1377.087,2321.806,49.483,3.913,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000689,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1366.557,2505.445,82.583,5.293,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000690,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1342.849,2552.014,87.136,4.645,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000691,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1308.304,2542.292,80.934,0.118,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000692,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1270.575,2503.306,70.210,1.165,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000693,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1264.797,2614.012,84.973,4.923,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000694,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1261.573,2448.503,60.409,6.269,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000695,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1260.875,2325.641,43.201,3.791,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000696,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1241.528,2589.910,80.946,4.486,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000697,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1210.385,2586.595,79.218,3.888,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000698,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1152.745,2609.768,80.365,5.249,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000699,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1151.510,2557.445,74.073,5.648,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000700,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1146.174,2552.794,72.511,5.658,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000701,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1141.344,2564.319,72.750,5.465,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000702,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1140.757,2560.145,72.091,5.504,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000703,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1135.629,2388.229,54.133,3.427,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000704,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1135.354,2482.931,64.003,0.416,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000705,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1134.095,2465.974,61.046,5.222,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000706,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1133.894,2552.858,69.863,5.511,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000707,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1133.517,2421.635,58.686,0.170,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000708,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1133.507,2562.081,71.062,5.389,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000709,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1132.745,2557.068,70.251,5.439,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000710,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1132.024,2544.872,69.686,5.616,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000711,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1129.575,2426.545,58.152,6.221,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000712,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1126.167,2572.337,71.870,5.188,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000713,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1123.043,2551.152,68.130,5.357,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000714,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1120.559,2422.839,57.428,0.276,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000715,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1120.309,2554.785,68.263,5.254,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000716,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1114.064,2556.050,67.871,5.107,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000717,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1111.227,2411.762,55.436,1.585,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000718,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1109.908,2559.502,67.923,4.985,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000719,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1106.512,2549.913,67.206,4.965,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000720,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1105.660,2484.392,61.021,1.346,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000721,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1102.635,2473.743,59.999,0.642,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000722,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1101.868,2465.274,60.257,4.466,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000723,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1100.109,2587.497,72.462,4.738,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000724,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1093.186,2589.044,71.218,4.639,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000725,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1092.670,2597.564,71.224,4.640,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000726,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1091.549,2492.672,62.001,1.831,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000727,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1088.882,2503.848,63.711,2.151,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000728,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1087.879,2484.780,60.284,1.874,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000729,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1087.611,2594.208,70.565,4.571,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000730,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1087.451,2598.979,71.080,4.578,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000731,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1087.269,2513.336,64.809,2.718,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000732,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1086.170,2478.570,59.768,1.869,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000733,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1085.783,2601.913,71.266,4.563,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000734,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1083.085,2590.950,70.004,4.505,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000735,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1082.799,2381.547,48.903,2.149,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000736,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1082.502,2602.138,71.104,4.525,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000737,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1082.425,2510.444,63.597,2.682,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000738,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1080.701,2498.021,61.436,2.287,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000739,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1080.516,2502.523,62.063,2.417,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000740,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1079.247,2488.500,60.248,2.141,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000741,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1079.035,2555.227,65.615,4.229,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000742,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1078.885,2598.497,70.427,4.474,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000743,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1074.099,2408.479,52.270,2.716,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000744,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1071.932,2444.010,57.478,3.226,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000745,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1070.175,2381.512,47.462,2.326,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000746,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1068.502,2569.062,66.578,4.180,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000747,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1064.701,2596.113,68.754,4.304,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000748,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1060.938,2421.503,53.947,3.064,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000749,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1056.786,2556.071,64.414,4.332,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000750,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1052.932,2528.523,61.894,2.674,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000751,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1043.778,2554.500,63.754,3.726,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000752,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1042.465,2562.583,64.537,3.811,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000753,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1037.269,2550.872,63.211,3.631,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000754,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1037.189,2556.411,63.715,3.698,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000755,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1036.891,2561.088,64.063,3.749,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000756,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1032.260,2559.589,63.804,3.699,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000757,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1031.805,2567.672,64.468,3.779,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000758,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1029.722,2499.705,60.216,4.524,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000759,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1026.590,2552.811,63.935,3.589,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000760,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1024.424,2497.635,60.015,5.046,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000761,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1021.621,2460.269,57.262,5.911,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000762,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1018.495,2479.828,59.423,5.054,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000763,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1015.986,2524.806,61.063,4.628,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000764,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1014.759,2497.976,59.922,4.827,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000765,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1005.707,2502.217,59.765,4.622,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000766,37916,654,4714,4725,'0',0,189,0,-1,0,0,-1004.668,2513.431,60.105,4.622,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000767,37916,654,4714,4725,'0',0,189,0,-1,0,0,-997.530,2432.634,55.764,2.063,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000768,37916,654,4714,4725,'0',0,189,0,-1,0,0,-997.425,2467.677,57.088,3.907,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000769,37916,654,4714,4725,'0',0,189,0,-1,0,0,-995.938,2493.766,59.414,4.361,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000770,37916,654,4714,4725,'0',0,189,0,-1,0,0,-992.656,2444.323,56.293,2.559,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000771,37916,654,4714,4725,'0',0,189,0,-1,0,0,-989.476,2469.745,56.829,3.744,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000772,37916,654,4714,4725,'0',0,189,0,-1,0,0,-984.667,2492.174,58.629,4.108,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000773,37916,654,4714,4725,'0',0,189,0,-1,0,0,-983.346,2533.993,59.975,4.730,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000774,37916,654,4714,4725,'0',0,189,0,-1,0,0,-965.057,2493.800,57.644,4.066,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000775,37916,654,4714,4725,'0',0,189,0,-1,0,0,-962.849,2439.830,54.441,2.816,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000776,37916,654,4714,4725,'0',0,189,0,-1,0,0,-959.531,2454.280,54.855,3.113,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000777,37916,654,4714,4725,'0',0,189,0,-1,0,0,-954.434,2475.439,55.895,3.483,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000778,37916,654,4714,4725,'0',0,189,0,-1,0,0,-947.465,2449.799,54.218,3.047,12,0,0,0,0,0,0,0,0,0,0,'',0),
(300000779,37916,654,4714,4725,'0',0,189,0,-1,0,0,-944.149,2460.920,54.614,3.221,12,0,0,0,0,0,0,0,0,0,0,'',0);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`StandState`,`AnimTier`,`VisFlags`,`SheathState`,`PvPFlags`,`emote`,`aiAnimKit`,`movementAnimKit`,`meleeAnimKit`,`visibilityDistanceType`,`auras`) VALUES
(300000686,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000687,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000688,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000689,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000690,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000691,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000692,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000693,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000694,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000695,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000696,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000697,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000698,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000699,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000700,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000701,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000702,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000703,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000704,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000705,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000706,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000707,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000708,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000709,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000710,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000711,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000712,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000713,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000714,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000715,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000716,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000717,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000718,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000719,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000720,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000721,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000722,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000723,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000724,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000725,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000726,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000727,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000728,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000729,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000730,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000731,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000732,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000733,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000734,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000735,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000736,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000737,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000738,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000739,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000740,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000741,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000742,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000743,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000744,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000745,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000746,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000747,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000748,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000749,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000750,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000751,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000752,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000753,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000754,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000755,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000756,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000757,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000758,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000759,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000760,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000761,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000762,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000763,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000764,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000765,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000766,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000767,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000768,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000769,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000770,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000771,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000772,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000773,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000774,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000775,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000776,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000777,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000778,0,0,0,0,0,1,0,0,0,0,0,0,''),
(300000779,0,0,0,0,0,1,0,0,0,0,0,0,'');

-- Kill credit needs only the player's tap: the ancients wear most raiders down before a glaive lands.
UPDATE `creature_template` SET `AIName`='SmartAI', `flags_extra`=`flags_extra`|2097152 WHERE `entry`=37916;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=37916;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37916,0,0,0,37,0,100,0,0,0,0,0,0,'',116,18,0,0,0,0,0,1,0,0,0,0,0,0,0,'Orc Raider - On AI init - Set corpse delay 18 s'),
(37916,0,1,0,25,0,100,0,0,0,0,0,0,'',116,18,0,0,0,0,0,1,0,0,0,0,0,0,0,'Orc Raider - On reset - Set corpse delay 18 s'),
(37916,0,2,0,1,0,100,0,1000,2000,1000,2000,0,'',49,0,0,0,0,0,0,19,37914,41,0,0,0,0,0,'Orc Raider - OOC - Attack the nearest Towering Ancient in reach');

DELETE FROM `creature_template_scaling` WHERE `Entry`=37916;
INSERT INTO `creature_template_scaling` (`Entry`,`LevelScalingMin`,`LevelScalingMax`,`LevelScalingDeltaMin`,`LevelScalingDeltaMax`,`VerifiedBuild`) VALUES
(37916,5,20,0,0,0);
