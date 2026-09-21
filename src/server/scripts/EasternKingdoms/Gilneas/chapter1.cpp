/*
* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "gilneas.h"
#include "ScriptMgr.h"
#include "CombatAI.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WaypointManager.h"

/*######
## Panicked Citizen 34851 - the runners of Merchant Square
######*/

// Nine spawn points around Merchant Square each put out a Panicked Citizen that runs
// one fixed route at its run speed of 8 yd/s and vanishes where the route ends; the
// spawn point then puts out the next one, 51-77 s from one spawn to the next (187 s
// for the one at the south-east gate). The route is the waypoint_data path the
// spawn's creature_addon names, node 1 on the spawn point, and it goes out as a single
// linear spline: the waypoint generator would stop and re-aim at every node. The
// spawn's spawntimesecs is the spawn-to-spawn period, so on arrival the citizen
// despawns with whatever is left of it as the respawn timer -- DespawnOrUnsummon with
// a forced timer zeroes the corpse delay, so that is exactly when the next one
// appears. JustRespawned only fires from Creature::Respawn, not on the first grid
// load, which is why the leg starts from UpdateAI. A spawn without a path row does
// nothing. The spawns are MovementType 0 so no generator moves them under the spline.
//
// The nine clocks run independently of each other: a grid load would start them all
// at once and, with periods this close, keep the runners bunched for many cycles. So
// on its first tick after the load each runner despawns at once and comes back at a
// random point in its own cycle; from then on the period holds.
//
// The runner by the south-east gate is not alone: a Shadowy Figure appears beside it
// in the same instant, every time, and runs after it. The two are one clock, so the
// runner summons the worgen as it sets off; npc_shadowy_figure takes it from there.
enum PanickedCitizenRunner
{
    NPC_SHADOWY_FIGURE          = 34867
};

Position const panickedCitizenGateSpawn = { -1393.288f, 1339.969f, 35.583f };
Position const shadowyFigureChaseSpawn  = { -1397.469f, 1340.787f, 35.706f, 3.606f };

struct npc_panicked_citizen_runner : public NullCreatureAI
{
    npc_panicked_citizen_runner(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        _alive = 0;
        _running = false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_fresh)
        {
            _fresh = false;
            me->DespawnOrUnsummon(0, Seconds(urand(1, std::max<uint32>(me->GetRespawnDelay(), 1))));
            return;
        }

        _alive += diff;

        if (!_running)
        {
            WaypointPath const* path = sWaypointMgr->GetPath(me->GetWaypointPath());
            if (!path || path->size() < 2)
                return;

            std::vector<Position> route;
            route.reserve(path->size());
            for (WaypointData const* node : *path)
                route.emplace_back(node->x, node->y, node->z);

            // MoveSplineInit::Launch overwrites the first point with the current
            // position, which is node 1: the spawn point.
            me->GetMotionMaster()->MoveSmoothPath(POINT_ROUTE_END, route.data(), route.size(), false, false);
            _running = true;

            if (me->GetHomePosition().GetExactDist2d(&panickedCitizenGateSpawn) < 2.0f)
                me->SummonCreature(NPC_SHADOWY_FIGURE, shadowyFigureChaseSpawn, TEMPSUMMON_TIMED_DESPAWN, 25 * IN_MILLISECONDS);
            return;
        }

        if (!me->movespline->Finalized())
            return;

        uint32 period = me->GetRespawnDelay();
        uint32 ran = _alive / IN_MILLISECONDS;
        me->DespawnOrUnsummon(0, Seconds(period > ran ? period - ran : 1));
    }

private:
    static constexpr uint32 POINT_ROUTE_END = 1;

    uint32 _alive = 0;
    bool _running = false;
    bool _fresh = true;
};

/*######
## Shadowy Figure 34867 - the worgen on the roofs of Merchant Square
######*/

// Ten Shadowy Figures sit on the roofs around Merchant Square in the default phase and
// what each does is fixed to where it stands. One roars every 2.4 s. One kneels and
// every 7.3 s stands up, walks 4.8 yd along its ridge and kneels again where it stops;
// one kneels and every 6.1 s stands up, shuffles 3.5 yd out and back and kneels again.
// Three jump back and forth between two roof points at 16 yd/s on a parabola every
// 7.3-8.5 s, each pair with its own apex. The other four never move. The kneelers'
// stand state comes from their creature_addon rows; the script only breaks it for the
// move. Moves go out as raw splines: there is no ground path between two roofs.
//
// The eleventh is the one on the ground: the gate runner summons it (see above) and it
// runs the fixed route in gilneas.h at its run speed of 8 yd/s, vanishing at the end.
// It has no spawn row, so it is told apart by being a summon.
//
// Each roof mover starts its cycle at a random point after a grid load so the three
// jumpers do not take off together.
enum ShadowyFigureKind
{
    KIND_ROAR,
    KIND_PACE,
    KIND_SHUFFLE,
    KIND_JUMP
};

struct ShadowyFigurePost
{
    Position spawn;
    ShadowyFigureKind kind;
    Position target;
    float apex;
    uint32 period;
};

ShadowyFigurePost const shadowyFigurePosts[] =
{
    { { -1531.320f, 1370.038f, 71.835f }, KIND_ROAR,    { },                                  0.0f, 2400 },
    { { -1421.560f, 1386.360f, 71.876f }, KIND_PACE,    { -1421.680f, 1391.150f, 71.270f },   0.0f, 7300 },
    { { -1446.231f, 1340.991f, 71.157f }, KIND_SHUFFLE, { -1445.241f, 1337.629f, 71.136f },   0.0f, 6100 },
    { { -1421.311f, 1409.007f, 63.297f }, KIND_JUMP,    { -1420.115f, 1433.424f, 71.269f },   6.4f, 7300 },
    { { -1464.899f, 1450.804f, 71.770f }, KIND_JUMP,    { -1506.570f, 1451.028f, 71.198f },   9.0f, 8500 },
    { { -1513.757f, 1319.587f, 72.690f }, KIND_JUMP,    { -1488.443f, 1327.366f, 71.063f },   4.0f, 7300 }
};

struct npc_shadowy_figure : public NullCreatureAI
{
    npc_shadowy_figure(Creature* creature) : NullCreatureAI(creature)
    {
        if (me->IsSummon())
            return;

        for (ShadowyFigurePost const& post : shadowyFigurePosts)
            if (me->GetHomePosition().GetExactDist2d(&post.spawn) < 2.0f)
                _post = &post;
    }

    void Reset() override
    {
        _events.Reset();
        _moving = false;
        _toTarget = true;
        if (_post)
            _events.ScheduleEvent(EVENT_ACT, Milliseconds(urand(1000, _post->period)));
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->GetMotionMaster()->MoveSmoothPath(POINT_CHASE_END, shadowyFigureChasePath, shadowyFigureChasePathSize, false, false);
        _moving = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_moving && me->movespline->Finalized())
        {
            _moving = false;
            if (me->IsSummon())
            {
                me->DespawnOrUnsummon();
                return;
            }
            if (_post->kind == KIND_PACE || _post->kind == KIND_SHUFFLE)
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
        }

        if (!_post)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_ACT)
                continue;

            _events.ScheduleEvent(EVENT_ACT, Milliseconds(_post->period));
            if (_moving)
                continue;

            switch (_post->kind)
            {
                case KIND_ROAR:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                    break;
                case KIND_PACE:
                {
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    Movement::MoveSplineInit init(me);
                    Position const& to = _toTarget ? _post->target : _post->spawn;
                    init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
                    init.SetWalk(true);
                    init.Launch();
                    _toTarget = !_toTarget;
                    _moving = true;
                    break;
                }
                case KIND_SHUFFLE:
                {
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    Movement::MoveSplineInit init(me);
                    init.MovebyPath({ AsVector3(_post->spawn), AsVector3(_post->target), AsVector3(_post->spawn) });
                    init.SetWalk(true);
                    init.Launch();
                    _moving = true;
                    break;
                }
                case KIND_JUMP:
                {
                    Movement::MoveSplineInit init(me);
                    Position const& to = _toTarget ? _post->target : _post->spawn;
                    init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
                    init.SetParabolic(_post->apex, 0.0f);
                    init.SetVelocity(JUMP_SPEED);
                    init.Launch();
                    _toTarget = !_toTarget;
                    _moving = true;
                    break;
                }
            }
        }
    }

private:
    static G3D::Vector3 AsVector3(Position const& pos) { return { pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() }; }

    static constexpr uint32 EVENT_ACT = 1;
    static constexpr uint32 POINT_CHASE_END = 1;
    static constexpr float JUMP_SPEED = 16.0f;

    EventMap _events;
    ShadowyFigurePost const* _post = nullptr;
    bool _moving = false;
    bool _toTarget = true;
};

/*######
## Rampaging Worgen 34884 - the pack in Merchant Square (phase 170)
######*/

// Thirty-seven Rampaging Worgen hold the square once Lockdown! is turned in, and what
// each does is fixed to its spawn point. Thirty-two come in from above, on twenty-one
// spawn points (eleven of them carry two rows): nineteen on the roofs and two on the
// ground behind the east row of houses. Each runs its ridge nodes at 16 yd/s (one at
// its run speed of 8) and leaps the last segment of the route on a parabola - that
// segment crosses a gap or drops down the roof - straight into a 2.5 s pause on the
// edge, then leaps to a fixed landing at 16 yd/s with a 5 yd apex (a few short hops
// arc 3 yd). Three land on a ledge and hop to the ground 3 s later.
// On the ground a worgen is the plain fighter: aggressive, attacks the nearest
// Gilneas City Guard within 15 yd every 3 s while out of combat, roams 5 yd at walk
// when idle and enrages once below 30 %. Four work at the market stalls with the
// emote from their creature_addon rows and never seek out a guard; they chase only
// when hit. One prowls a flat roof at (-1497, 1451) and never comes down. A worgen
// whose spawn is in none of the tables is simply the plain fighter.
//
// The ridge run and the leaps go out as raw splines: there is no ground path from a
// roof. The run is a plain linear path and each leap a two-point parabola, the two
// spline shapes the client is known to take; a smooth spline with a parabola on it
// is not one of them.
// They run under the idle generator, so the spawn rows are MovementType 0 and the
// script starts the wander itself once the worgen is down. Reset() fires on every
// evade, so the route is keyed on the spawn instead: the constructor for the grid
// load (JustRespawned never fires there) and JustRespawned for every respawn, which
// Creature::Respawn puts back on the spawn point. Landing moves the home position
// down so an evade returns to the landing spot, not to the roof; the corpse removal
// resets it before the next respawn. The react state is passive in the air, since
// Creature::Respawn resets it to aggressive before JustRespawned runs.
enum RampagingWorgen
{
    NPC_GILNEAS_CITY_GUARD_170  = 34916,
    SPELL_ENRAGE                = 8599,
    SAY_ENRAGE                  = 0
};

struct RampagingWorgenLeap
{
    Position to;
    float speed;
    float apex;
};

struct RampagingWorgenRoute
{
    Position spawn;
    Movement::PointsArray nodes;    // node 1 is the spawn point, the last is the jump-off
    float speed;
    float amplitude;                // apex of the leap along the last segment
    RampagingWorgenLeap jump;
    RampagingWorgenLeap hop;        // speed 0 when the jump lands on the ground
};

RampagingWorgenRoute const rampagingWorgenRoutes[] =
{
    {
        { -1594.668f, 1336.297f, 60.990f, 6.237f },
        { { -1594.668f, 1336.297f, 60.990f }, { -1583.484f, 1335.781f, 62.997f }, { -1573.226f, 1333.057f, 58.871f } },
        16.0f, 3.00f,
        { { -1539.020f, 1335.850f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1583.057f, 1333.057f, 63.347f, 1.494f },
        { { -1583.057f, 1333.057f, 63.347f }, { -1582.349f, 1342.276f, 71.650f }, { -1571.002f, 1351.120f, 61.180f } },
        16.0f, 2.99f,
        { { -1564.100f, 1361.270f, 35.567f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1582.484f, 1344.292f, 71.547f, 4.692f },
        { { -1582.484f, 1344.292f, 71.547f }, { -1582.554f, 1340.887f, 71.793f }, { -1573.484f, 1333.042f, 58.794f } },
        16.0f, 4.00f,
        { { -1535.170f, 1332.430f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1576.019f, 1377.854f, 71.787f, 6.259f },
        { { -1576.019f, 1377.854f, 71.787f }, { -1560.151f, 1377.470f, 73.246f }, { -1528.896f, 1381.031f, 58.566f } },
        16.0f, 5.00f,
        { { -1508.870f, 1395.770f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1572.330f, 1441.460f, 71.896f, 4.858f },
        { { -1572.330f, 1441.460f, 71.896f }, { -1571.880f, 1438.396f, 71.566f }, { -1560.042f, 1433.979f, 69.055f } },
        16.0f, 4.00f,
        { { -1538.950f, 1427.150f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1571.531f, 1409.302f, 71.550f, 0.061f },
        { { -1571.531f, 1409.302f, 71.550f }, { -1559.139f, 1410.059f, 73.602f }, { -1523.646f, 1411.805f, 39.712f } },
        16.0f, 5.00f,
        { { -1517.400f, 1425.160f, 35.556f }, 16.0f, 3.00f },
        { }
    },
    {
        { -1558.840f, 1306.861f, 73.162f, 0.345f },
        { { -1558.840f, 1306.861f, 73.162f }, { -1555.809f, 1307.950f, 72.828f }, { -1534.212f, 1313.592f, 72.273f }, { -1535.139f, 1328.153f, 66.558f } },
        16.0f, 2.32f,
        { { -1532.060f, 1346.520f, 35.668f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1539.394f, 1370.750f, 63.336f, 3.168f },
        { { -1539.394f, 1370.750f, 63.336f }, { -1547.212f, 1370.543f, 64.549f }, { -1561.240f, 1380.073f, 55.512f } },
        16.0f, 4.00f,
        { { -1553.060f, 1397.020f, 35.565f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1522.747f, 1458.594f, 63.983f, 4.868f },
        { { -1522.747f, 1458.594f, 63.983f }, { -1521.510f, 1450.690f, 71.236f } },
        16.0f, 3.00f,
        { { -1521.330f, 1408.150f, 40.118f }, 16.0f, 5.00f },
        { { -1522.180f, 1395.390f, 35.556f }, 16.0f, 3.00f }
    },
    {
        { -1490.005f, 1370.417f, 71.986f, 3.163f },
        { { -1490.005f, 1370.417f, 71.986f }, { -1497.410f, 1370.259f, 73.238f }, { -1518.545f, 1381.559f, 40.911f } },
        16.0f, 5.00f,
        { { -1527.770f, 1397.330f, 35.556f }, 16.0f, 3.41f },
        { }
    },
    {
        { -1477.299f, 1322.504f, 65.578f, 2.029f },
        { { -1477.299f, 1322.504f, 65.578f }, { -1478.019f, 1323.964f, 65.737f }, { -1477.748f, 1329.990f, 70.823f } },
        16.0f, 3.00f,
        { { -1485.250f, 1358.220f, 61.231f }, 16.0f, 5.00f },
        { { -1511.610f, 1340.520f, 35.556f }, 16.0f, 5.00f }
    },
    {
        { -1476.222f, 1330.286f, 71.114f, 0.352f },
        { { -1476.222f, 1330.286f, 71.114f }, { -1471.240f, 1332.116f, 70.544f }, { -1463.252f, 1333.839f, 70.239f }, { -1476.055f, 1342.712f, 64.172f } },
        8.0f, 10.53f,
        { { -1501.050f, 1347.990f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1441.899f, 1450.797f, 71.416f, 3.141f },
        { { -1441.899f, 1450.797f, 71.416f }, { -1456.866f, 1450.804f, 71.394f }, { -1476.776f, 1440.854f, 60.718f } },
        16.0f, 5.00f,
        { { -1491.300f, 1412.480f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1421.830f, 1399.132f, 71.703f, 4.734f },
        { { -1421.830f, 1399.132f, 71.703f }, { -1421.443f, 1381.375f, 72.710f }, { -1461.004f, 1370.682f, 64.398f } },
        16.0f, 5.00f,
        { { -1459.820f, 1386.060f, 36.004f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1420.285f, 1438.854f, 71.380f, 4.711f },
        { { -1420.285f, 1438.854f, 71.380f }, { -1420.305f, 1427.311f, 72.922f }, { -1421.380f, 1413.828f, 64.132f } },
        16.0f, 2.45f,
        { { -1437.750f, 1394.520f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1396.460f, 1351.997f, 71.082f, 3.366f },
        { { -1396.460f, 1351.997f, 71.082f }, { -1401.122f, 1350.932f, 70.776f }, { -1421.379f, 1378.561f, 73.314f } },
        16.0f, 5.00f,
        { { -1437.560f, 1364.630f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1387.137f, 1385.486f, 64.509f, 4.657f },
        { { -1387.137f, 1385.486f, 64.509f }, { -1387.498f, 1378.988f, 65.385f }, { -1425.561f, 1358.085f, 65.881f } },
        16.0f, 5.00f,
        { { -1447.210f, 1394.150f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1386.695f, 1436.627f, 71.880f, 4.654f },
        { { -1386.695f, 1436.627f, 71.880f }, { -1387.120f, 1429.290f, 71.678f }, { -1387.314f, 1413.023f, 71.755f }, { -1387.639f, 1394.061f, 72.981f }, { -1421.267f, 1380.352f, 72.883f } },
        16.0f, 12.43f,
        { { -1444.520f, 1388.680f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1375.913f, 1426.943f, 65.642f, 3.177f },
        { { -1375.913f, 1426.943f, 65.642f }, { -1387.140f, 1426.550f, 71.656f } },
        16.0f, 3.00f,
        { { -1417.490f, 1417.120f, 42.589f }, 16.0f, 5.00f },
        { { -1446.680f, 1420.500f, 35.556f }, 16.0f, 5.00f }
    },
    {
        { -1374.153f, 1389.038f, 36.237f, 5.103f },
        { { -1374.153f, 1389.038f, 36.237f }, { -1373.023f, 1386.290f, 36.154f }, { -1398.736f, 1363.804f, 35.556f } },
        16.0f, 5.00f,
        { { -1435.170f, 1356.010f, 35.556f }, 16.0f, 5.00f },
        { }
    },
    {
        { -1371.455f, 1346.750f, 36.236f, 1.594f },
        { { -1371.455f, 1346.750f, 36.236f }, { -1371.759f, 1359.967f, 36.153f }, { -1388.774f, 1370.519f, 35.808f } },
        16.0f, 4.00f,
        { { -1442.830f, 1381.440f, 35.556f }, 16.0f, 5.00f },
        { }
    }
};

Position const rampagingWorgenStalls[] =
{
    { -1520.884f, 1382.729f, 36.085f },
    { -1497.306f, 1439.811f, 36.055f },
    { -1470.932f, 1383.085f, 36.087f },
    { -1470.778f, 1441.059f, 36.344f }
};

Position const rampagingWorgenRoofWalk = { -1497.450f, 1450.830f, 71.380f };

struct npc_rampaging_worgen : public ScriptedAI
{
    npc_rampaging_worgen(Creature* creature) : ScriptedAI(creature)
    {
        Position const& home = me->GetHomePosition();
        for (RampagingWorgenRoute const& route : rampagingWorgenRoutes)
            if (home.GetExactDist(&route.spawn) < 2.0f)
                _route = &route;
        for (Position const& stall : rampagingWorgenStalls)
            if (home.GetExactDist(&stall) < 2.0f)
                _stall = true;
        _roofWalker = home.GetExactDist(&rampagingWorgenRoofWalk) < 2.0f;
    }

    void Reset() override
    {
        _enraged = false;
        _guardTimer = 3000;
        _walkTimer = 1000;
    }

    void JustRespawned() override
    {
        _events.Reset();
        _state = STATE_SPAWNED;
        _moving = false;
    }

    void EnterCombat(Unit* /*who*/) override
    {
        if (_stall)
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_enraged || !me->HealthBelowPctDamaged(30, damage))
            return;

        _enraged = true;
        DoCastSelf(SPELL_ENRAGE);
        Talk(SAY_ENRAGE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state != STATE_ACTIVE)
        {
            UpdateArrival(diff);
            return;
        }

        if (_roofWalker && !me->IsInCombat())
            UpdateRoofWalk(diff);

        if (!_stall && !_roofWalker && !me->IsInCombat())
        {
            if (_guardTimer <= diff)
            {
                _guardTimer = 3000;
                if (Creature* guard = me->FindNearestCreature(NPC_GILNEAS_CITY_GUARD_170, 15.0f))
                    AttackStart(guard);
            }
            else
                _guardTimer -= diff;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    enum State
    {
        STATE_SPAWNED,
        STATE_RIDGE,
        STATE_ROUTE,
        STATE_JUMP,
        STATE_HOP,
        STATE_ACTIVE
    };

    void UpdateArrival(uint32 diff)
    {
        if (_state == STATE_SPAWNED)
        {
            if (!_route)
            {
                _state = STATE_ACTIVE;
                return;
            }

            me->SetReactState(REACT_PASSIVE);
            if (_route->nodes.size() > 2)
            {
                Movement::MoveSplineInit init(me);
                init.MovebyPath(Movement::PointsArray(_route->nodes.begin(), _route->nodes.end() - 1));
                init.SetVelocity(_route->speed);
                init.Launch();
                _moving = true;
                _state = STATE_RIDGE;
            }
            else
                LeapAlongRoute();
            return;
        }

        if (_moving && me->movespline->Finalized())
        {
            _moving = false;
            switch (_state)
            {
                case STATE_RIDGE:
                    LeapAlongRoute();
                    break;
                case STATE_ROUTE:
                    _events.ScheduleEvent(EVENT_JUMP, 2500ms);
                    break;
                case STATE_JUMP:
                    if (_route->hop.speed > 0.0f)
                        _events.ScheduleEvent(EVENT_HOP, 3s);
                    else
                        _events.ScheduleEvent(EVENT_LAND, 1500ms);
                    break;
                case STATE_HOP:
                    _events.ScheduleEvent(EVENT_LAND, 1500ms);
                    break;
                default:
                    break;
            }
        }

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_JUMP:
                    Leap(_route->jump);
                    _state = STATE_JUMP;
                    break;
                case EVENT_HOP:
                    Leap(_route->hop);
                    _state = STATE_HOP;
                    break;
                case EVENT_LAND:
                    _state = STATE_ACTIVE;
                    me->SetHomePosition(me->GetPosition());
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
                    _guardTimer = 1;
                    break;
                default:
                    break;
            }
        }
    }

    void LeapAlongRoute()
    {
        G3D::Vector3 const& edge = _route->nodes.back();
        Movement::MoveSplineInit init(me);
        init.MoveTo(edge.x, edge.y, edge.z, false);
        init.SetParabolic(_route->amplitude, 0.0f);
        init.SetVelocity(_route->speed);
        init.Launch();
        _moving = true;
        _state = STATE_ROUTE;
    }

    void Leap(RampagingWorgenLeap const& leap)
    {
        Movement::MoveSplineInit init(me);
        init.MoveTo(leap.to.GetPositionX(), leap.to.GetPositionY(), leap.to.GetPositionZ(), false);
        init.SetParabolic(leap.apex, 0.0f);
        init.SetVelocity(leap.speed);
        init.Launch();
        _moving = true;
    }

    // Short walks to random points of the flat roof, 1-4 s apart.
    void UpdateRoofWalk(uint32 diff)
    {
        if (!me->movespline->Finalized())
            return;

        if (_walkTimer > diff)
        {
            _walkTimer -= diff;
            return;
        }

        _walkTimer = urand(1000, 4000);
        float angle = frand(0.0f, float(M_PI * 2));
        float distance = frand(1.0f, WANDER_DISTANCE);
        Position to(rampagingWorgenRoofWalk.GetPositionX() + std::cos(angle) * distance, rampagingWorgenRoofWalk.GetPositionY() + std::sin(angle) * distance, rampagingWorgenRoofWalk.GetPositionZ());
        if (me->GetExactDist(&to) < 0.5f)
            return;

        Movement::MoveSplineInit init(me);
        init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
        init.SetWalk(true);
        init.Launch();
    }

    static constexpr uint32 EVENT_JUMP = 1;
    static constexpr uint32 EVENT_HOP = 2;
    static constexpr uint32 EVENT_LAND = 3;
    static constexpr float WANDER_DISTANCE = 5.0f;

    EventMap _events;
    RampagingWorgenRoute const* _route = nullptr;
    State _state = STATE_SPAWNED;
    uint32 _guardTimer = 3000;
    uint32 _walkTimer = 1000;
    bool _stall = false;
    bool _roofWalker = false;
    bool _moving = false;
    bool _enraged = false;
};

/*######
## Quest 14098 - Evacuate the Merchant Square
######*/

// A knock on a Merchant Square Door summons its citizen, and sometimes a worgen after
// it, on the trigger inside the doorway. The first leg is a fixed route out through
// the door frame (the doorway has no pathfinding route); the citizen then runs to a
// point on the square, if the door has one, and on to the gate.
enum FrightenedCitizen
{
    SAY_FRIGHTENED_CITIZEN_RESCUE   = 0,
    SAY_WORGEN_ENRAGE               = 0,

    SPELL_ENRAGE_HASTE              = 56646,

    CREDIT_35830                    = 35830,

    POINT_DOOR_EXIT                 = 1,
    POINT_SQUARE                    = 2,
    POINT_GATE                      = 3,

    EVENT_CREDIT_AND_RUN            = 1,
    EVENT_LEAVE_HOUSE               = 2,
    EVENT_HUNT                      = 3
};

struct EvacuationDoor
{
    Position spawn;                 // the door's trigger, where the summon lands
    std::vector<Position> exit;     // out through the door, the spawn point first
    bool hasSquare;
    Position square;
};

Position const evacuationGate = { -1569.8f, 1323.2f, 35.6f };

std::vector<EvacuationDoor> const evacuationDoors =
{
    { { -1573.93f, 1381.87f, 36.99f }, { { -1573.93f, 1381.87f, 36.99f }, { -1571.10f, 1383.26f, 36.99f }, { -1570.84f, 1384.08f, 37.00f }, { -1570.27f, 1384.89f, 37.00f }, { -1569.99f, 1386.06f, 36.36f }, { -1569.60f, 1387.68f, 36.41f } }, true, { -1553.1f, 1394.0f, 35.6f } },
    { { -1566.31f, 1413.51f, 36.64f }, { { -1566.31f, 1413.51f, 36.64f }, { -1565.56f, 1413.15f, 36.64f }, { -1564.25f, 1410.68f, 36.64f }, { -1562.61f, 1410.14f, 36.64f }, { -1561.41f, 1410.00f, 36.05f }, { -1561.02f, 1409.96f, 36.03f }, { -1559.24f, 1409.76f, 35.97f } }, true, { -1547.3f, 1408.9f, 35.6f } },
    { { -1533.91f, 1447.53f, 36.64f }, { { -1533.91f, 1447.53f, 36.64f }, { -1534.16f, 1447.38f, 36.64f }, { -1536.50f, 1445.92f, 36.64f }, { -1537.03f, 1444.28f, 36.64f }, { -1537.21f, 1443.08f, 36.00f }, { -1537.43f, 1441.55f, 35.98f }, { -1537.60f, 1440.43f, 35.97f } }, false, { } },
    { { -1516.33f, 1375.24f, 36.53f }, { { -1516.33f, 1375.24f, 36.53f }, { -1516.12f, 1374.76f, 36.53f }, { -1515.00f, 1372.10f, 36.53f }, { -1513.36f, 1371.57f, 36.53f }, { -1512.19f, 1371.46f, 35.99f }, { -1511.78f, 1371.42f, 36.00f }, { -1508.22f, 1371.37f, 36.00f }, { -1506.77f, 1371.35f, 35.56f } }, false, { } },
    { { -1490.54f, 1367.53f, 36.53f }, { { -1490.54f, 1367.53f, 36.53f }, { -1491.98f, 1369.91f, 36.53f }, { -1492.25f, 1370.35f, 36.53f } }, true, { -1494.6f, 1341.2f, 35.6f } },
    { { -1459.78f, 1447.69f, 36.64f }, { { -1459.78f, 1447.69f, 36.64f }, { -1460.54f, 1447.27f, 36.64f }, { -1462.97f, 1445.92f, 36.64f }, { -1463.50f, 1444.28f, 36.64f }, { -1463.67f, 1443.09f, 36.00f }, { -1463.85f, 1441.79f, 35.98f }, { -1463.95f, 1441.07f, 35.98f } }, true, { -1474.2f, 1426.7f, 35.6f } },
    { { -1425.08f, 1409.70f, 36.78f }, { { -1425.08f, 1409.70f, 36.78f }, { -1422.31f, 1411.31f, 36.79f }, { -1421.92f, 1412.21f, 36.79f }, { -1421.58f, 1412.98f, 36.79f }, { -1421.45f, 1414.15f, 36.00f }, { -1421.33f, 1415.59f, 36.00f }, { -1421.35f, 1416.15f, 35.56f }, { -1421.13f, 1417.47f, 35.56f } }, true, { -1436.3f, 1420.5f, 35.6f } },
    { { -1423.91f, 1432.49f, 36.41f }, { { -1423.91f, 1432.49f, 36.41f }, { -1424.02f, 1432.78f, 36.41f }, { -1425.08f, 1435.50f, 36.41f }, { -1426.72f, 1435.39f, 36.42f }, { -1427.91f, 1435.30f, 35.80f }, { -1428.31f, 1435.28f, 35.76f }, { -1428.84f, 1435.50f, 35.77f }, { -1431.40f, 1436.61f, 35.91f }, { -1432.41f, 1437.04f, 35.85f } }, true, { -1437.0f, 1421.7f, 35.6f } },
    { { -1391.25f, 1399.27f, 36.41f }, { { -1391.25f, 1399.27f, 36.41f }, { -1392.84f, 1402.06f, 36.41f }, { -1393.74f, 1402.46f, 36.42f }, { -1394.52f, 1402.79f, 36.42f }, { -1395.29f, 1402.92f, 36.11f }, { -1395.95f, 1403.03f, 35.92f }, { -1396.41f, 1403.11f, 35.95f }, { -1397.94f, 1403.38f, 35.95f } }, true, { -1402.6f, 1392.7f, 35.6f } },
    // the five doors on the west side: straight out to the marker in front of each
    { { -1545.37f, 1306.57f, 36.50f }, { { -1545.37f, 1306.57f, 36.50f }, { -1551.7f, 1308.9f, 36.0f } }, false, { } },
    { { -1587.82f, 1356.02f, 36.61f }, { { -1587.82f, 1356.02f, 36.61f }, { -1583.4f, 1363.1f, 35.7f } }, false, { } },
    { { -1531.89f, 1318.65f, 36.66f }, { { -1531.89f, 1318.65f, 36.66f }, { -1530.5f, 1326.7f, 35.6f } }, false, { } },
    { { -1579.76f, 1339.98f, 36.61f }, { { -1579.76f, 1339.98f, 36.61f }, { -1571.9f, 1335.8f, 35.7f } }, false, { } },
    { { -1489.31f, 1330.34f, 36.57f }, { { -1489.31f, 1330.34f, 36.57f }, { -1487.2f, 1338.2f, 35.6f } }, false, { } }
};

EvacuationDoor const* FindEvacuationDoor(Position const& pos)
{
    for (EvacuationDoor const& door : evacuationDoors)
        if (door.spawn.GetExactDist2d(&pos) < 2.0f)
            return &door;
    return nullptr;
}

// 34981 and 35836
struct npc_frightened_citizen : public PassiveAI
{
    npc_frightened_citizen(Creature* creature) : PassiveAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        _door = FindEvacuationDoor(me->GetPosition());
        if (_door)
            me->GetMotionMaster()->MoveSmoothPath(POINT_DOOR_EXIT, _door->exit.data(), _door->exit.size(), false, false);
        else
            me->GetMotionMaster()->MovePoint(POINT_GATE, evacuationGate, true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_DOOR_EXIT)
        {
            Talk(SAY_FRIGHTENED_CITIZEN_RESCUE);
            _events.ScheduleEvent(EVENT_CREDIT_AND_RUN, Milliseconds(1200));
        }
        else if (type == POINT_MOTION_TYPE && id == POINT_SQUARE)
            me->GetMotionMaster()->MovePoint(POINT_GATE, evacuationGate, true);
        else if (type == POINT_MOTION_TYPE && id == POINT_GATE)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_CREDIT_AND_RUN)
        {
            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                if (Player* player = summoner->ToPlayer())
                    player->KilledMonsterCredit(CREDIT_35830);

            if (_door && _door->hasSquare)
                me->GetMotionMaster()->MovePoint(POINT_SQUARE, _door->square, true);
            else
                me->GetMotionMaster()->MovePoint(POINT_GATE, evacuationGate, true);
        }
    }

private:
    EventMap _events;
    EvacuationDoor const* _door = nullptr;
};

// 35660 - the worgen that comes out of the door after a citizen. It waits inside,
// untouchable, runs out the same way, and only then can be fought; it goes for the
// player who knocked.
struct npc_rampaging_worgen_evacuation : public ScriptedAI
{
    npc_rampaging_worgen_evacuation(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _summoner = summoner->GetGUID();
        _door = FindEvacuationDoor(me->GetPosition());
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_LEAVE_HOUSE, Milliseconds(2400));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_DOOR_EXIT)
            _events.ScheduleEvent(EVENT_HUNT, Milliseconds(500));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_enraged && me->HealthBelowPctDamaged(30, damage))
        {
            _enraged = true;
            DoCast(me, SPELL_ENRAGE_HASTE);
            Talk(SAY_WORGEN_ENRAGE);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LEAVE_HOUSE:
                    if (_door)
                        me->GetMotionMaster()->MoveSmoothPath(POINT_DOOR_EXIT, _door->exit.data(), _door->exit.size(), false, false);
                    else
                        _events.ScheduleEvent(EVENT_HUNT, Milliseconds(1));
                    break;
                case EVENT_HUNT:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* summoner = ObjectAccessor::GetUnit(*me, _summoner))
                        AttackStart(summoner);
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    ObjectGuid _summoner;
    EvacuationDoor const* _door = nullptr;
    bool _enraged = false;
};

/*######
## Quest 14154 - By the Skin of his Teeth
######*/

enum WorgenRunt
{
    EVENT_JUMP_TO_PRISON            = 1,
    EVENT_AGGRO_PLAYER              = 2,
    EVENT_FORCE_DESPAWN             = 3,

    PHASE_ROOF                      = 0,
    PHASE_COMBAT                    = 1,

    WORGEN_ID_ROOF_1                = 0,
    WORGEN_ID_ROOF_2                = 1,
    WORGEN_ID_ROOF_3                = 2,
    WORGEN_ID_ROOF_4                = 3,
    WORGEN_ID_ROOF_5                = 4,
    WORGEN_ID_ROOF_6                = 5,
    WORGEN_ID_ROOF_7                = 6,

    WORGEN_ID_CATHEDRAL_1           = 7,
    WORGEN_ID_CATHEDRAL_2           = 8,
    WORGEN_ID_CATHEDRAL_3           = 9,
    WORGEN_ID_CATHEDRAL_4           = 10,
    WORGEN_ID_CATHEDRAL_5           = 11,
    WORGEN_ID_CATHEDRAL_6           = 12,
    WORGEN_ID_CATHEDRAL_7           = 13,
    WORGEN_ID_CATHEDRAL_8           = 14,
    WORGEN_ID_CATHEDRAL_9           = 15,

    NPC_WORGEN_RUNT_SPELL           = 35188,
};

Position const runtSpellSummonJumpPos = { -1671.915f, 1446.734f, 52.28712f };

class npc_worgen_runt : public CreatureScript
{
    public:
        npc_worgen_runt() :  CreatureScript("npc_worgen_runt") { }

        struct npc_worgen_runtAI : public ScriptedAI
        {
            npc_worgen_runtAI(Creature* creature) : ScriptedAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _worgenID = 0;
                _wayPointCounter = 0;
                _jumped = false;
                _playerGuid = ObjectGuid::Empty;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _events.SetPhase(PHASE_COMBAT);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->setActive(true); // we are in a phased and cut off map so we're fine to use that here
                _events.SetPhase(PHASE_ROOF);
                _events.ScheduleEvent(EVENT_FORCE_DESPAWN, Seconds(70), 0, PHASE_ROOF);
                _playerGuid = summoner->GetGUID();
                if (me->GetEntry() == NPC_WORGEN_RUNT_SPELL)
                    me->GetMotionMaster()->MoveJump(runtSpellSummonJumpPos, 16.0f, 4.371286f);
            }

            void DoAction(int32 action) override
            {
                _worgenID = action;
                switch (_worgenID) // ugly as fuck but needed for individual controls
                {
                    // House roof cases
                    case WORGEN_ID_ROOF_1:
                        _wayPointCounter = runtHousePathSize1;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize1, worgenRuntHousePath1, runtHousePathSize1);
                        break;
                    case WORGEN_ID_ROOF_2:
                        _wayPointCounter = runtHousePathSize2;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize2, worgenRuntHousePath2, runtHousePathSize2);
                        break;
                    case WORGEN_ID_ROOF_3:
                        _wayPointCounter = runtHousePathSize3;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize3, worgenRuntHousePath3, runtHousePathSize3);
                        break;
                    case WORGEN_ID_ROOF_4:
                        _wayPointCounter = runtHousePathSize4;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize4, worgenRuntHousePath4, runtHousePathSize4);
                        break;
                    case WORGEN_ID_ROOF_5:
                        _wayPointCounter = runtHousePathSize5;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize5, worgenRuntHousePath5, runtHousePathSize5);
                        break;
                    case WORGEN_ID_ROOF_6:
                        _wayPointCounter = runtHousePathSize6;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize6, worgenRuntHousePath6, runtHousePathSize6);
                        break;
                    case WORGEN_ID_ROOF_7:
                        _wayPointCounter = runtHousePathSize7;
                        me->GetMotionMaster()->MoveSmoothPath(runtHousePathSize7, worgenRuntHousePath7, runtHousePathSize7);
                        break;
                    // Cathedral cases
                    case WORGEN_ID_CATHEDRAL_1:
                        _wayPointCounter = runtCathedralPathSize1;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize1, worgenRuntCathedralPath1, runtCathedralPathSize1);
                        break;
                    case WORGEN_ID_CATHEDRAL_2:
                        _wayPointCounter = runtCathedralPathSize2;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize2, worgenRuntCathedralPath1, runtCathedralPathSize2);
                        break;
                    case WORGEN_ID_CATHEDRAL_3:
                        _wayPointCounter = runtCathedralPathSize3;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize3, worgenRuntCathedralPath1, runtCathedralPathSize3);
                        break;
                    case WORGEN_ID_CATHEDRAL_4:
                        _wayPointCounter = runtCathedralPathSize4;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize4, worgenRuntCathedralPath1, runtCathedralPathSize4);
                        break;
                    case WORGEN_ID_CATHEDRAL_5:
                        _wayPointCounter = runtCathedralPathSize5;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize5, worgenRuntCathedralPath1, runtCathedralPathSize5);
                        break;
                    case WORGEN_ID_CATHEDRAL_6:
                        _wayPointCounter = runtCathedralPathSize6;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize6, worgenRuntCathedralPath1, runtCathedralPathSize6);
                        break;
                    case WORGEN_ID_CATHEDRAL_7:
                        _wayPointCounter = runtCathedralPathSize7;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize7, worgenRuntCathedralPath1, runtCathedralPathSize7);
                        break;
                    case WORGEN_ID_CATHEDRAL_8:
                        _wayPointCounter = runtCathedralPathSize8;
                        me->GetMotionMaster()->MoveSmoothPath(runtCathedralPathSize8, worgenRuntCathedralPath1, runtCathedralPathSize8);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(Seconds(5));
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == _wayPointCounter && !_jumped)
                {
                    _jumped = true;
                    _events.ScheduleEvent(EVENT_JUMP_TO_PRISON, Milliseconds(1));
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() && !_events.IsInPhase(PHASE_ROOF))
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_FORCE_DESPAWN:
                            me->DespawnOrUnsummon();
                            break;
                        case EVENT_JUMP_TO_PRISON:
                            me->GetMotionMaster()->MoveJump(worgenRuntJumpPos[_worgenID], 16.0f, _worgenID < WORGEN_ID_CATHEDRAL_1 ? 19.2911f : frand(3.945607f, 4.852813f));
                            me->SetHomePosition(worgenRuntJumpPos[_worgenID]);
                            _events.ScheduleEvent(EVENT_AGGRO_PLAYER, Seconds(2));
                            break;
                        case EVENT_AGGRO_PLAYER:
                            if (Unit* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                                if (me->IsAIEnabled && me->GetHomePosition().IsInDist(player, 100.0f))
                                    me->AI()->AttackStart(player);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        private:
            uint32 _worgenID;
            uint32 _wayPointCounter;
            bool _jumped;
            ObjectGuid _playerGuid;
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_worgen_runtAI(creature);
        }
};

/*######
## Quest 14159 - The Rebel Lord's Arsenal
######*/

enum TheRebelLordsArsena
{
    PHASE_ID_SUMMON         = 170,
    PHASE_ID_WOUND          = 171,
    NPC_LORNA_CROWLEY       = 35378,
    NPC_GENERIC_TRIGGER_LAB = 35374,

    SPELL_SHOOT_INSTAKILL   = 67593,
    SPELL_COSMETIC_ATTACK   = 42880,
    SPELL_PULL_TO           = 67357,

    EVENT_COSMETIC_ATTACK   = 1,
    EVENT_JUMP_TO_PLAYER,
    EVENT_SHOOT_JOSIAH
};

Position const josiahJumpPos = { -1796.63f, 1427.73f, 12.4624f };

class npc_josiah_avery : public CreatureScript
{
    public:
        npc_josiah_avery() :  CreatureScript("npc_josiah_avery") { }

        struct npc_josiah_averyAI : public PassiveAI
        {
            npc_josiah_averyAI(Creature* creature) : PassiveAI(creature) { }

            void IsSummonedBy(Unit* summoner) override
            {
                PhasingHandler::AddPhase(me, PHASE_ID_SUMMON, true);
                PhasingHandler::AddPhase(me, PHASE_ID_WOUND, true);
                _playerGuid = summoner->GetGUID();
                _events.ScheduleEvent(EVENT_COSMETIC_ATTACK, Milliseconds(500));
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(Seconds(5));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_COSMETIC_ATTACK:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                            {
                                DoCast(player, SPELL_COSMETIC_ATTACK);
                                if (Creature* lorna = me->FindNearestCreature(NPC_LORNA_CROWLEY, 30.0f, true))
                                    if (Creature* labTrigger = lorna->FindNearestCreature(NPC_GENERIC_TRIGGER_LAB, 5.0f, true))
                                        labTrigger->CastSpell(player, SPELL_PULL_TO);

                                _events.ScheduleEvent(EVENT_JUMP_TO_PLAYER, Seconds(1));
                            }
                            break;
                        case EVENT_JUMP_TO_PLAYER:
                            me->GetMotionMaster()->MoveJump(josiahJumpPos, 10.0f, 14.18636f);
                            _events.ScheduleEvent(EVENT_SHOOT_JOSIAH, Milliseconds(500));
                            break;
                        case EVENT_SHOOT_JOSIAH:
                            if (Creature* lorna = me->FindNearestCreature(NPC_LORNA_CROWLEY, 30.0f, true))
                                lorna->CastSpell(me, SPELL_SHOOT_INSTAKILL, true);
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            ObjectGuid _playerGuid;
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_josiah_averyAI(creature);
        }
};

/*######
## Quest 14293 - Save Krennan Aranas
######*/

Position const greymanesHorseJumpPos = { -1676.16f, 1346.19f, 15.1349f };

enum GreymanesHorse
{
    SAY_ANNOUNCE_RESCUE     = 0,
    SAY_RESCUED             = 0,
    SAY_TRAPPED             = 0,

    PATH_KRENNAN_TREE       = 0,
    PATH_KRENNAN_BACK       = 1,

    EVENT_START_PATH_1      = 1,
    EVENT_START_PATH_2,
    EVENT_JUMP_TO_KRENNAN,
    EVENT_ANNOUNCE_RESCUE,
    EVENT_DISMOUNT_PLAYER,

    NPC_RESCUED_KRENNAN     = 35907,
    NPC_TRAPPED_KRENNAN     = 35753,
};

class npc_greymanes_horse : public CreatureScript
{
    public:
        npc_greymanes_horse() : CreatureScript("npc_greymanes_horse") { }

        struct npc_greymanes_horseAI : public VehicleAI
        {
            npc_greymanes_horseAI(Creature* creature) : VehicleAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _currentPath = PATH_KRENNAN_TREE;
            }

            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_START_PATH_1, Seconds(1));
                }
                else if (apply && passenger->GetEntry() == NPC_RESCUED_KRENNAN)
                    _events.ScheduleEvent(EVENT_START_PATH_2, Seconds(1));
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == pathSize1 && _currentPath == PATH_KRENNAN_TREE)
                    _events.ScheduleEvent(EVENT_JUMP_TO_KRENNAN, Milliseconds(1));
                else if (type == EFFECT_MOTION_TYPE && pointId == pathSize2 && _currentPath == PATH_KRENNAN_BACK)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START_PATH_1:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            _currentPath = PATH_KRENNAN_TREE;
                            me->GetMotionMaster()->MoveSmoothPath(pathSize1, greymanesHorsePath1, pathSize1);
                            break;
                        case EVENT_JUMP_TO_KRENNAN:
                            me->GetMotionMaster()->MoveJump(greymanesHorseJumpPos, 16.0f, 14.00968f);
                            _events.ScheduleEvent(EVENT_ANNOUNCE_RESCUE, Seconds(2));
                            break;
                        case EVENT_ANNOUNCE_RESCUE:
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                            {
                                Talk(SAY_ANNOUNCE_RESCUE, passenger);
                                if (Creature* krennan = me->FindNearestCreature(NPC_TRAPPED_KRENNAN, 30.0f, true))
                                    krennan->AI()->Talk(SAY_TRAPPED, passenger);
                            }
                            break;
                        case EVENT_START_PATH_2:
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            _currentPath = PATH_KRENNAN_BACK;
                            me->GetMotionMaster()->MoveSmoothPath(pathSize2, greymanesHorsePath2, pathSize2);
                            break;
                        case EVENT_DISMOUNT_PLAYER:
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(1))
                            {
                                if (Unit* player = me->GetVehicleKit()->GetPassenger(0))
                                {
                                    if (Creature* krennan = passenger->ToCreature())
                                    {
                                        std::vector<Unit*> storedAttackers;

                                        for (Unit* attacker : me->getAttackers())
                                            storedAttackers.push_back(attacker);

                                        for (Unit* attacker : storedAttackers)
                                        {
                                            if (Creature* creature = attacker->ToCreature())
                                                if (creature->IsAIEnabled)
                                                    creature->AI()->EnterEvadeMode();
                                        }

                                        player->ExitVehicle();
                                        krennan->AddUnitState(UNIT_STATE_ROOT);
                                        krennan->ExitVehicle();
                                        krennan->AI()->Talk(SAY_RESCUED, me);
                                        krennan->DespawnOrUnsummon(Seconds(7));
                                    }
                                }
                            }
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            EventMap _events;
            uint32 _currentPath;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_greymanes_horseAI(creature);
        }
};

/*######
## Quest 14212 - Sacrifices
######*/

enum CrowleysHorse
{
    EVENT_JUMP_OVER_BARRICADES_1 = 1,
    EVENT_JUMP_OVER_BARRICADES_2,
    EVENT_MOVE_PATH_MAIN_1,
    EVENT_MOVE_PATH_MAIN_2,
    EVENT_MOVE_OFF_PATH = 6,

    PATH_ID_CROWLEYS_HORSE_1    = 352310,
    PATH_ID_CROWLEYS_HORSE_2    = 352311,
    PATH_ID_CROWLEYS_HORSE_3    = 444280,

    SPELL_THROW_TORCH           = 67063,
    NPC_CROWLEYS_HORSE_2        = 44428,
};

Position const crowleysHorseJumpPos = { -1714.762f, 1673.16f, 20.49182f };
Position const crowleysHorseJumpPos2 = { -1566.71f, 1708.04f, 20.4849f };

class npc_crowleys_horse : public CreatureScript
{
    public:
        npc_crowleys_horse() : CreatureScript("npc_crowleys_horse") { }

        struct npc_crowleys_horseAI : public VehicleAI
        {
            npc_crowleys_horseAI(Creature* creature) : VehicleAI(creature)
            {
                Initialize();
            }

            void Initialize()
            {
                _currentPath = 0;
            }

            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply && passenger->GetTypeId() == TYPEID_PLAYER && me->GetEntry() != NPC_CROWLEYS_HORSE_2)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_JUMP_OVER_BARRICADES_1, Seconds(2));
                }
                else if (apply && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_MOVE_OFF_PATH, Seconds(2));
                }
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == WAYPOINT_MOTION_TYPE && pointId == 14 && _currentPath == PATH_ID_CROWLEYS_HORSE_1)
                    _events.ScheduleEvent(EVENT_JUMP_OVER_BARRICADES_2, Seconds(1));
                else if (type == WAYPOINT_MOTION_TYPE && pointId ==  15 && _currentPath == PATH_ID_CROWLEYS_HORSE_2)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
                else if (type == WAYPOINT_MOTION_TYPE && pointId == 16 && _currentPath == PATH_ID_CROWLEYS_HORSE_3)
                    _events.ScheduleEvent(EVENT_DISMOUNT_PLAYER, Milliseconds(1));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JUMP_OVER_BARRICADES_1:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            me->GetMotionMaster()->MoveJump(crowleysHorseJumpPos, 16.0f, 18.56182f);
                            _events.ScheduleEvent(EVENT_MOVE_PATH_MAIN_1, Seconds(2));
                            break;
                        case EVENT_MOVE_PATH_MAIN_1:
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_1, false);
                            _currentPath = PATH_ID_CROWLEYS_HORSE_1;
                            break;
                        case EVENT_JUMP_OVER_BARRICADES_2:
                            me->GetMotionMaster()->MoveJump(crowleysHorseJumpPos2, 16.0f, 18.56182f);
                            _events.ScheduleEvent(EVENT_MOVE_PATH_MAIN_2, Seconds(2));
                            break;
                        case EVENT_MOVE_PATH_MAIN_2:
                            _currentPath = PATH_ID_CROWLEYS_HORSE_2;
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_2, false);
                            break;
                        case EVENT_DISMOUNT_PLAYER:
                        {
                            std::vector<Unit*> storedAttackers;

                            for (Unit* attacker : me->getAttackers())
                                storedAttackers.push_back(attacker);

                            for (Unit* attacker : storedAttackers)
                            {
                                if (Creature* creature = attacker->ToCreature())
                                    if (creature->IsAIEnabled)
                                        creature->AI()->EnterEvadeMode();
                            }

                            me->RemoveAurasDueToSpell(VEHICLE_SPELL_RIDE_HARDCODED);
                            me->DespawnOrUnsummon(Seconds(5));
                            break;
                        }
                        case EVENT_MOVE_OFF_PATH:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            _currentPath = PATH_ID_CROWLEYS_HORSE_3;
                            me->GetMotionMaster()->MovePath(PATH_ID_CROWLEYS_HORSE_3, false);
                            break;
                        default:
                            break;
                    }
                }
            }
        private:
            EventMap _events;
            uint32 _currentPath;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_crowleys_horseAI(creature);
        }
};

/*######
## Gilnean Crow 50260
######*/

// Crows sit on the ground in clusters, in the fly animation tier with gravity off,
// and scatter when a Crow Scatter Trap 207417 pings them with 93275. A pinged crow
// stands up and 0.4 s later flies three straight legs at 8 yd/s: 7 yd out and 7 yd up
// in a random direction, the same again turned 160 degrees, then 10-29 yd nearly level
// in a new random direction. It is gone 4 s after the ping, mid-leg, and its spawn
// point puts the next one out on the spawn's respawn timer. The legs go out as raw
// splines: a point generator would path-find toward a spot in the air.
//
// The template carries CREATURE_FLAG_EXTRA_NO_MOVE_FLAGS_UPDATE so the script owns the
// movement flags: gravity stays off while the crow sits, which is what makes the first
// leg a flying spline rather than a run up an invisible ramp. Reset also clears the
// fall the core's death-fall leaves on a despawned flyer, and the crow is taken off the
// clients before the despawn so that fall is never shown.
enum GilneanCrow
{
    SPELL_PING_GILNEAN_CROW = 93275,

    EVENT_CROW_LEG_1        = 1,
    EVENT_CROW_LEG_2        = 2,
    EVENT_CROW_LEG_3        = 3,
    EVENT_CROW_DESPAWN      = 4,

    ANIM_TIER_FLY           = 3
};

struct npc_gilnean_crow : public PassiveAI
{
    npc_gilnean_crow(Creature* creature) : PassiveAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _scattered = false;
        me->SetFall(false);
        me->SetDisableGravity(true);
        me->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, ANIM_TIER_FLY);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_PING_GILNEAN_CROW || _scattered)
            return;

        _scattered = true;
        _heading = frand(0.0f, float(M_PI * 2));
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _events.ScheduleEvent(EVENT_CROW_LEG_1, 400ms);
        _events.ScheduleEvent(EVENT_CROW_LEG_2, 1600ms);
        _events.ScheduleEvent(EVENT_CROW_LEG_3, 2800ms);
        _events.ScheduleEvent(EVENT_CROW_DESPAWN, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CROW_LEG_1:
                    Fly(_heading, 7.1f, 7.1f);
                    break;
                case EVENT_CROW_LEG_2:
                    _heading += float(M_PI * 160.0 / 180.0);
                    Fly(_heading, 7.1f, 7.1f);
                    break;
                case EVENT_CROW_LEG_3:
                    Fly(frand(0.0f, float(M_PI * 2)), frand(10.0f, 29.0f), frand(1.0f, 6.0f));
                    break;
                case EVENT_CROW_DESPAWN:
                    me->DestroyForNearbyPlayers();
                    me->DespawnOrUnsummon(0, Seconds(me->GetRespawnDelay()));
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Fly(float heading, float distance, float climb)
    {
        Movement::MoveSplineInit init(me);
        init.MoveTo(me->GetPositionX() + std::cos(heading) * distance, me->GetPositionY() + std::sin(heading) * distance, me->GetPositionZ() + climb, false);
        init.SetFly();
        init.SetVelocity(8.0f);
        init.Launch();
    }

    EventMap _events;
    float _heading = 0.0f;
    bool _scattered = false;
};

void AddSC_gilneas_c1()
{
    RegisterCreatureAI(npc_panicked_citizen_runner);
    RegisterCreatureAI(npc_shadowy_figure);
    RegisterCreatureAI(npc_rampaging_worgen);
    RegisterCreatureAI(npc_frightened_citizen);
    RegisterCreatureAI(npc_rampaging_worgen_evacuation);
    new npc_worgen_runt();
    new npc_josiah_avery();
    new npc_greymanes_horse();
    new npc_crowleys_horse();
    RegisterCreatureAI(npc_gilnean_crow);
}
