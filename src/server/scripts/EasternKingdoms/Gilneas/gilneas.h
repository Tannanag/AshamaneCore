/*
* Copyright (C) 2008-2020 TrinityCore <https://www.trinitycore.org/>
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef GILNEAS_M_
#define GILNEAS_M_

/*######
## Shadowy Figure 34867 - the ground one by the south-east gate of Merchant Square
######*/

// Put out by the Panicked Citizen runner that spawns beside it; it darts 8 yd west
// first, then runs after the citizen up the east side of the square. Node 1 is where
// the runner summons it.
uint32 const shadowyFigureChasePathSize = 8;

Position const shadowyFigureChasePath[shadowyFigureChasePathSize] =
{
    { -1397.469f, 1340.787f, 35.706f },
    { -1404.601f, 1337.215f, 35.739f },
    { -1382.910f, 1342.005f, 35.739f },
    { -1371.120f, 1351.326f, 36.153f },
    { -1368.863f, 1377.066f, 36.153f },
    { -1368.078f, 1411.813f, 36.154f },
    { -1367.785f, 1445.033f, 36.154f },
    { -1378.724f, 1461.153f, 36.154f },
};

/*######
## Quest 14293 - Save Krennan Aranas
######*/

uint32 const pathSize1 = 7;
Position const greymanesHorsePath1[pathSize1] =
{
    { -1797.425f, 1396.941f, 20.07336f },
    { -1788.675f, 1378.441f, 20.07336f },
    { -1780.925f, 1368.941f, 20.07336f },
    { -1767.425f, 1358.191f, 19.82336f },
    { -1746.425f, 1358.691f, 20.07336f },
    { -1726.175f, 1354.191f, 19.82336f },
    { -1709.064f, 1348.535f, 19.78232f }
};

uint32 const pathSize2 = 13;
Position const greymanesHorsePath2[] =
{
    { -1664.807f, 1345.011f, 15.48499f },
    { -1662.807f, 1354.511f, 15.48499f },
    { -1667.307f, 1362.511f, 15.48499f },
    { -1674.307f, 1363.761f, 15.48499f },
    { -1686.057f, 1355.011f, 15.48499f },
    { -1691.057f, 1347.261f, 15.48499f },
    { -1705.807f, 1350.011f, 19.98499f },
    { -1731.307f, 1360.011f, 19.98499f },
    { -1744.807f, 1370.511f, 20.23499f },
    { -1758.807f, 1389.511f, 19.98499f },
    { -1768.307f, 1410.011f, 19.98499f },
    { -1771.557f, 1423.011f, 19.98499f },
    { -1770.955f, 1430.332f, 19.83506f }
};

/*######
## Quest 14212 - Sacrifices
######*/

// Crowley's Horse 35231: from the first barricade to the second
uint32 const crowleysHorsePath1Size = 16;
Position const crowleysHorsePath1[crowleysHorsePath1Size] =
{
    { -1714.762f, 1673.160f, 20.492f },
    { -1686.120f, 1655.639f, 20.489f },
    { -1668.156f, 1639.432f, 20.489f },
    { -1666.630f, 1628.859f, 20.489f },
    { -1670.760f, 1617.430f, 20.489f },
    { -1693.648f, 1592.639f, 20.486f },
    { -1708.017f, 1590.550f, 20.486f },
    { -1719.366f, 1595.649f, 20.486f },
    { -1720.566f, 1610.141f, 20.486f },
    { -1711.898f, 1629.703f, 20.486f },
    { -1698.149f, 1656.483f, 20.490f },
    { -1696.424f, 1682.012f, 20.484f },
    { -1684.675f, 1700.120f, 20.379f },
    { -1658.309f, 1710.312f, 20.501f },
    { -1625.477f, 1712.299f, 22.008f },
    { -1592.095f, 1710.710f, 20.485f }
};

// Crowley's Horse 35231: from the second barricade round the court and up the cathedral steps
uint32 const crowleysHorsePath2Size = 19;
Position const crowleysHorsePath2[crowleysHorsePath2Size] =
{
    { -1566.710f, 1708.040f, 20.485f },
    { -1545.082f, 1684.233f, 20.542f },
    { -1542.793f, 1656.083f, 20.485f },
    { -1542.998f, 1640.535f, 20.485f },
    { -1520.733f, 1618.097f, 20.486f },
    { -1498.792f, 1621.738f, 20.486f },
    { -1468.356f, 1630.780f, 20.486f },
    { -1441.646f, 1627.670f, 20.486f },
    { -1429.844f, 1616.627f, 20.486f },
    { -1417.991f, 1586.554f, 20.485f },
    { -1429.177f, 1548.783f, 20.776f },
    { -1447.417f, 1532.790f, 20.486f },
    { -1463.104f, 1535.031f, 20.486f },
    { -1483.035f, 1544.151f, 20.556f },
    { -1505.156f, 1568.611f, 20.486f },
    { -1510.980f, 1571.320f, 23.810f },
    { -1516.480f, 1574.320f, 26.560f },
    { -1531.599f, 1581.872f, 26.600f },
    { -1540.594f, 1574.429f, 29.397f }
};

// Crowley's Horse 44428, the second ride: down the cathedral steps, round the east
// side of the court and back up
uint32 const crowleysHorsePath3Size = 23;
Position const crowleysHorsePath3[crowleysHorsePath3Size] =
{
    { -1539.030f, 1570.910f, 29.289f },
    { -1527.420f, 1571.010f, 26.780f },
    { -1516.170f, 1571.010f, 26.530f },
    { -1512.360f, 1570.780f, 24.341f },
    { -1506.160f, 1567.760f, 21.340f },
    { -1498.900f, 1564.350f, 20.486f },
    { -1487.090f, 1557.590f, 20.585f },
    { -1474.180f, 1542.680f, 20.530f },
    { -1457.600f, 1532.640f, 20.486f },
    { -1438.010f, 1525.310f, 20.736f },
    { -1424.200f, 1545.700f, 20.572f },
    { -1411.290f, 1556.160f, 20.472f },
    { -1414.190f, 1577.650f, 20.481f },
    { -1427.470f, 1617.300f, 20.486f },
    { -1445.540f, 1633.900f, 20.486f },
    { -1470.710f, 1658.210f, 20.486f },
    { -1491.050f, 1658.740f, 20.486f },
    { -1515.330f, 1641.180f, 20.486f },
    { -1526.750f, 1630.370f, 20.486f },
    { -1528.420f, 1610.710f, 20.486f },
    { -1530.100f, 1602.780f, 23.790f },
    { -1532.600f, 1595.280f, 26.790f },
    { -1532.390f, 1585.360f, 26.600f }
};

#endif // GILNEAS_M_
