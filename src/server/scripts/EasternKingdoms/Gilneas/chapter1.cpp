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
#include "CinematicMgr.h"
#include "CombatAI.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Log.h"
#include "Player.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Timer.h"
#include "Vehicle.h"
#include "WaypointManager.h"
#include "World.h"
#include <array>

/*######
## Prince Liam Greymane 34850 - the address to the guards of Merchant Square
######*/

// Liam speaks to his guards every 20.6 s, always in the same order: the Scourge line,
// then "Stand ready", then the perimeter. A new worgen arrives beside him under the race
// intro cinematic, so a line is held back -- the order and the clock run on -- while a
// player within say range is watching a cinematic. The first line after a grid load waits
// a full beat as well: that load is usually the new character's own login, and the
// cinematic has been sent by then but only counts as watched once the client starts it.
uint8 const liamAddressOrder[] = { 2, 0, 1 };
uint32 const LiamAddressInterval = 20600;

struct npc_prince_liam_greymane_merchant_square : public ScriptedAI
{
    npc_prince_liam_greymane_merchant_square(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = LiamAddressInterval;
        uint8 group = liamAddressOrder[_next];
        _next = (_next + 1) % std::size(liamAddressOrder);

        if (!IsAnyoneWatchingCinematic())
            Talk(group);
    }

private:
    bool IsAnyoneWatchingCinematic() const
    {
        std::list<Player*> players;
        me->GetPlayerListInGrid(players, sWorld->getFloatConfig(CONFIG_LISTEN_RANGE_SAY));
        for (Player* player : players)
            if (player->GetCinematicMgr()->IsOnCinematic())
                return true;
        return false;
    }

    uint32 _timer = LiamAddressInterval;
    uint8 _next = 0;
};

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

// The prison roof. Crowley's aura 66894 on the player ticks five times over its 90 s
// (on apply, every 29 s, and once more as it expires), and each tick puts one of
// three things on the roofs at random: an Alpha 35167 that runs onto the cathedral
// ledge and stands there for its 180 s, with a pack of seven runts down the house
// roof; a runt 35188 that leaps straight from the cathedral peak onto the prison,
// with a pack of nine runts on the cathedral roof and a tenth on the house roof; or
// an Alpha 35170 that leaps from the cathedral roof onto the prison alone. A pack
// comes with its leader only when that side's last pack is at least 45 s old, so
// the same side twice in a row gets the leader alone. The tick's own summon spells
// (66836, 66925, 66849) place their leader at a nearby-entry destination that has
// nothing to resolve against on this core, so the leaders are summoned here at the
// points the spells use. The 119 s to the quest credit is aura 68218, cast once by
// 66894's first effect.
//
// Every runt runs its own spline along the roof to a jump-off and leaps from there:
// the house leaps are fast and flat, the cathedral ones a 5 yd arc. Three of the
// cathedral runts go down to the lower ledge and leap only 48 s after the pack. A
// landed runt goes for the player who holds the aura; one that finds nobody wanders
// the landing spot until killed, and is cleaned up here after five idle minutes.
//
// The four permanent roof spawns make the same arrival, so they share the AI: a
// Bloodfang Bloodletter 35457 on the house roof and a runt on the cathedral roof
// leap onto the prison and go for Crowley, a runt from the roof south of the
// prison leaps up onto it and wanders there, and a Bloodfang Worgen 35118 runs the
// roof north-west of the prison and leaps down onto it. Their spawn rows carry no movement; the
// route is keyed on the spawn point, found in the constructor for the grid load and
// restarted by JustRespawned, as for the Rampaging Worgen above. The react state is
// passive on the way, since Creature::Respawn resets it to aggressive.
enum PrisonRoof
{
    NPC_WORGEN_RUNT                 = 35456,
    NPC_WORGEN_RUNT_PEAK            = 35188,
    NPC_WORGEN_ALPHA_LEDGE          = 35167,
    NPC_WORGEN_ALPHA_LEAPER         = 35170,
    NPC_LORD_DARIUS_CROWLEY         = 35077,
    NPC_BLOODFANG_WORGEN            = 35118,

    SAY_RUNT_FRENZY                 = 0,

    ROUTE_HOUSE_FIRST               = 0,    // the seven of the house pack
    ROUTE_CATHEDRAL_FIRST           = 7,    // the ten of the cathedral pack, the last one on the house roof
    ROUTE_CATHEDRAL_LAST            = 16,
    ROUTE_PEAK_RUNT                 = 17,
    ROUTE_ALPHA_LEDGE               = 18,
    ROUTE_ALPHA_LEAPER              = 19
    // 20-23 belong to the permanent spawns and are found by spawn point
};

enum PrisonRoofArrival
{
    ARRIVAL_PLAYER,     // go for the player who summoned the pack
    ARRIVAL_CROWLEY,    // go for Crowley
    ARRIVAL_WANDER,     // wander the landing spot
    ARRIVAL_STAND       // stand where the run ends
};

struct PrisonRoofRoute
{
    Position spawn;
    Movement::PointsArray nodes;    // the run to the jump-off, node 1 is the spawn point; empty for a leap from the spawn
    Position leapTo;                // where the leap lands; speed 0 for no leap
    float leapSpeed;
    float leapApex;
    uint32 holdMs;                  // wait at the jump-off before the leap
    PrisonRoofArrival arrival;
};

PrisonRoofRoute const prisonRoofRoutes[] =
{
    // house pack
    {
        { -1729.345f, 1526.495f, 55.480f, 4.677f },
        { { -1729.345f, 1526.495f, 55.480f }, { -1723.921f, 1525.982f, 55.633f }, { -1718.885f, 1525.880f, 55.898f }, { -1718.002f, 1516.054f, 55.365f }, { -1718.162f, 1512.458f, 55.416f }, { -1717.852f, 1508.871f, 55.641f }, { -1717.868f, 1507.030f, 55.781f }, { -1717.939f, 1498.912f, 56.208f }, { -1717.975f, 1494.827f, 56.341f }, { -1717.666f, 1491.978f, 56.466f }, { -1717.708f, 1491.591f, 56.513f } },
        { -1694.03f, 1466.33f, 52.29f }, 40.0f, 1.84f, 0, ARRIVAL_PLAYER
    },
    {
        { -1709.630f, 1527.464f, 56.861f, 4.677f },
        { { -1709.630f, 1527.464f, 56.861f }, { -1713.971f, 1526.953f, 56.131f }, { -1718.249f, 1525.915f, 55.916f }, { -1718.002f, 1516.054f, 55.365f }, { -1718.162f, 1512.458f, 55.416f }, { -1717.852f, 1508.871f, 55.641f }, { -1717.866f, 1507.038f, 55.780f }, { -1717.928f, 1498.872f, 56.210f }, { -1717.947f, 1496.298f, 56.294f } },
        { -1688.92f, 1455.69f, 52.29f }, 40.0f, 3.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1717.750f, 1513.727f, 55.479f, 4.677f },
        { { -1717.750f, 1513.727f, 55.479f }, { -1717.760f, 1512.465f, 55.416f }, { -1717.787f, 1508.872f, 55.641f }, { -1717.799f, 1507.277f, 55.748f }, { -1717.864f, 1498.657f, 56.220f }, { -1717.887f, 1495.557f, 56.317f } },
        { -1699.46f, 1468.43f, 52.29f }, 40.0f, 1.65f, 0, ARRIVAL_PLAYER
    },
    {
        { -1724.719f, 1526.731f, 55.662f, 4.677f },
        { { -1724.719f, 1526.731f, 55.662f }, { -1722.337f, 1526.383f, 55.703f }, { -1718.885f, 1525.880f, 55.898f }, { -1718.002f, 1516.054f, 55.365f }, { -1718.162f, 1512.458f, 55.416f }, { -1717.852f, 1508.871f, 55.641f }, { -1717.845f, 1507.113f, 55.776f }, { -1717.810f, 1498.482f, 56.229f }, { -1717.793f, 1494.123f, 56.371f } },
        { -1697.73f, 1469.52f, 52.29f }, 40.0f, 1.53f, 0, ARRIVAL_PLAYER
    },
    {
        { -1713.974f, 1526.625f, 56.220f, 4.677f },
        { { -1713.974f, 1526.625f, 56.220f }, { -1718.249f, 1525.915f, 55.916f }, { -1718.002f, 1516.054f, 55.365f }, { -1718.162f, 1512.458f, 55.416f }, { -1717.852f, 1508.871f, 55.641f }, { -1717.891f, 1506.948f, 55.785f }, { -1718.047f, 1499.267f, 56.190f }, { -1718.125f, 1495.405f, 56.319f }, { -1717.693f, 1492.178f, 56.457f } },
        { -1701.65f, 1470.94f, 52.29f }, 40.0f, 1.10f, 0, ARRIVAL_PLAYER
    },
    {
        { -1718.104f, 1524.071f, 55.816f, 4.677f },
        { { -1718.104f, 1524.071f, 55.816f }, { -1718.125f, 1516.053f, 55.363f }, { -1718.134f, 1512.459f, 55.416f }, { -1718.143f, 1508.866f, 55.641f }, { -1718.151f, 1506.013f, 55.831f }, { -1718.167f, 1499.665f, 56.170f }, { -1718.172f, 1497.578f, 56.243f } },
        { -1693.91f, 1468.46f, 52.29f }, 40.0f, 2.19f, 0, ARRIVAL_PLAYER
    },
    {
        { -1718.262f, 1518.557f, 55.560f, 4.677f },
        { { -1718.262f, 1518.557f, 55.560f }, { -1718.073f, 1516.100f, 55.746f }, { -1718.073f, 1512.350f, 55.746f }, { -1718.073f, 1508.850f, 55.996f }, { -1718.073f, 1506.350f, 55.996f }, { -1718.073f, 1501.100f, 56.246f }, { -1717.823f, 1496.850f, 56.496f }, { -1717.883f, 1492.643f, 56.433f } },
        { -1697.30f, 1464.65f, 52.29f }, 40.0f, 1.85f, 0, ARRIVAL_PLAYER
    },
    // cathedral pack
    {
        { -1618.054f, 1489.644f, 68.452f, 4.677f },
        { { -1618.054f, 1489.644f, 68.452f }, { -1623.286f, 1487.054f, 70.163f }, { -1624.036f, 1486.804f, 70.413f }, { -1629.536f, 1484.304f, 72.663f }, { -1631.036f, 1483.554f, 73.163f }, { -1632.036f, 1483.054f, 73.163f }, { -1636.536f, 1480.804f, 68.663f }, { -1637.786f, 1480.054f, 67.663f }, { -1638.536f, 1479.804f, 66.913f }, { -1639.017f, 1479.465f, 66.375f } },
        { -1681.57f, 1455.77f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1625.620f, 1487.033f, 71.278f, 4.677f },
        { { -1625.620f, 1487.033f, 71.278f }, { -1632.201f, 1484.226f, 74.387f }, { -1634.451f, 1483.476f, 72.887f }, { -1635.701f, 1482.976f, 70.887f }, { -1639.282f, 1481.420f, 66.996f } },
        { -1677.47f, 1454.94f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1622.665f, 1489.818f, 71.038f, 4.677f },
        { { -1622.665f, 1489.818f, 71.038f }, { -1623.385f, 1489.305f, 71.265f }, { -1624.385f, 1488.555f, 71.515f }, { -1630.135f, 1484.305f, 73.265f }, { -1631.135f, 1483.555f, 73.265f }, { -1631.885f, 1483.055f, 73.015f }, { -1635.606f, 1480.292f, 68.992f } },
        { -1677.43f, 1450.77f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1622.424f, 1483.882f, 67.674f, 4.677f },
        { { -1622.424f, 1483.882f, 67.674f }, { -1623.139f, 1483.600f, 68.579f }, { -1624.639f, 1483.350f, 69.329f }, { -1628.889f, 1482.100f, 71.079f }, { -1629.889f, 1481.850f, 71.579f }, { -1631.889f, 1481.600f, 71.579f }, { -1637.639f, 1480.100f, 67.579f }, { -1638.139f, 1479.850f, 67.329f }, { -1638.639f, 1479.600f, 66.829f }, { -1639.354f, 1479.318f, 65.983f } },
        { -1672.56f, 1448.06f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1630.399f, 1481.660f, 71.415f, 4.677f },
        { { -1630.399f, 1481.660f, 71.415f }, { -1632.203f, 1481.123f, 71.594f }, { -1639.006f, 1478.586f, 65.773f } },
        { -1677.66f, 1450.93f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    {
        { -1631.979f, 1491.585f, 71.115f, 4.677f },
        { { -1631.979f, 1491.585f, 71.115f }, { -1634.040f, 1488.999f, 72.055f }, { -1635.040f, 1487.749f, 72.305f }, { -1635.290f, 1487.499f, 72.305f }, { -1636.290f, 1485.999f, 71.805f }, { -1640.601f, 1480.913f, 65.494f } },
        { -1669.81f, 1442.34f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_PLAYER
    },
    // the three that go down to the lower ledge and leap 48 s after the pack
    {
        { -1627.273f, 1499.689f, 68.894f, 4.677f },
        { { -1627.273f, 1499.689f, 68.894f }, { -1639.32f, 1475.43f, 61.18f } },
        { -1674.15f, 1448.90f, 52.29f }, 16.0f, 5.00f, 45000, ARRIVAL_PLAYER
    },
    {
        { -1634.344f, 1491.300f, 70.101f, 4.677f },
        { { -1634.344f, 1491.300f, 70.101f }, { -1635.98f, 1472.67f, 61.19f } },
        { -1683.13f, 1455.39f, 52.29f }, 16.0f, 5.00f, 45000, ARRIVAL_PLAYER
    },
    {
        { -1638.570f, 1489.736f, 68.553f, 4.677f },
        { { -1638.570f, 1489.736f, 68.553f }, { -1641.00f, 1475.01f, 61.19f } },
        { -1677.71f, 1452.20f, 52.29f }, 16.0f, 5.00f, 45000, ARRIVAL_PLAYER
    },
    // the cathedral pack's tenth, on the house roof
    {
        { -1720.653f, 1526.708f, 55.911f, 4.997f },
        { { -1720.653f, 1526.708f, 55.821f }, { -1720.508f, 1526.215f, 55.834f }, { -1718.885f, 1525.871f, 55.880f }, { -1718.006f, 1516.043f, 55.354f }, { -1718.162f, 1512.453f, 55.404f }, { -1717.866f, 1508.866f, 55.632f }, { -1717.867f, 1507.063f, 55.756f }, { -1718.053f, 1500.773f, 56.143f }, { -1717.709f, 1496.690f, 56.249f }, { -1717.990f, 1491.962f, 56.464f }, { -1717.950f, 1489.967f, 56.704f } },
        { -1690.77f, 1456.38f, 52.29f }, 40.0f, 2.84f, 0, ARRIVAL_PLAYER
    },
    // the runt 35188 from the cathedral peak
    {
        { -1636.08f, 1482.13f, 71.45f, 4.081f },
        { },
        { -1671.915f, 1446.734f, 52.287f }, 14.4f, 7.08f, 0, ARRIVAL_PLAYER
    },
    // the Alpha 35167 that runs onto the cathedral ledge
    {
        { -1619.29f, 1510.86f, 67.52f, 3.919f },
        { { -1619.29f, 1510.86f, 67.14f }, { -1619.77f, 1510.38f, 67.16f }, { -1622.37f, 1507.82f, 67.06f }, { -1623.55f, 1506.66f, 67.16f }, { -1625.69f, 1504.55f, 67.06f }, { -1626.43f, 1503.83f, 68.17f }, { -1627.14f, 1503.12f, 67.13f }, { -1634.70f, 1495.68f, 67.44f }, { -1635.11f, 1495.28f, 68.18f }, { -1635.55f, 1494.85f, 67.53f }, { -1637.90f, 1492.53f, 67.38f }, { -1638.98f, 1491.47f, 67.55f }, { -1639.32f, 1491.14f, 67.35f } },
        { }, 0.0f, 0.0f, 0, ARRIVAL_STAND
    },
    // the Alpha 35170 that leaps from the cathedral roof
    {
        { -1607.93f, 1499.38f, 68.81f, 3.979f },
        { },
        { -1655.80f, 1432.00f, 52.29f }, 16.0f, 23.2f, 0, ARRIVAL_PLAYER
    },
    // permanent spawns: the cathedral-roof runt
    {
        { -1611.757f, 1493.896f, 67.437f, 4.677f },
        { { -1611.757f, 1493.896f, 67.437f }, { -1615.192f, 1492.120f, 68.221f }, { -1623.192f, 1487.620f, 70.471f }, { -1624.192f, 1487.120f, 70.721f }, { -1629.692f, 1484.370f, 72.971f }, { -1630.942f, 1483.620f, 73.221f }, { -1631.942f, 1483.120f, 73.221f }, { -1637.192f, 1480.370f, 67.971f }, { -1638.442f, 1479.620f, 66.971f }, { -1639.192f, 1479.370f, 66.221f }, { -1639.628f, 1478.843f, 65.506f } },
        { -1677.14f, 1454.62f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_CROWLEY
    },
    // the runt from the roof south of the prison
    {
        { -1647.20f, 1357.11f, 51.18f, 1.568f },
        { { -1647.20f, 1357.11f, 51.18f }, { -1647.18f, 1363.13f, 50.58f }, { -1647.17f, 1367.02f, 50.44f }, { -1647.16f, 1370.52f, 50.63f }, { -1647.15f, 1373.99f, 51.15f }, { -1647.14f, 1377.05f, 51.00f }, { -1647.31f, 1377.37f, 51.37f }, { -1649.06f, 1380.62f, 51.62f }, { -1652.06f, 1382.37f, 52.12f }, { -1652.95f, 1382.65f, 52.25f } },
        { -1672.11f, 1395.95f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_WANDER
    },
    // the Bloodfang Bloodletter on the house roof
    {
        { -1718.165f, 1521.936f, 55.717f, 4.732f },
        { { -1718.165f, 1521.936f, 55.717f }, { -1718.047f, 1516.043f, 55.353f }, { -1717.975f, 1512.457f, 55.404f }, { -1717.903f, 1508.864f, 55.632f }, { -1717.867f, 1507.065f, 55.752f }, { -1717.741f, 1500.762f, 56.144f }, { -1717.672f, 1497.330f, 56.232f } },
        { -1681.76f, 1452.84f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_CROWLEY
    },
    // the Bloodfang Worgen on the roof north-west of the prison
    {
        { -1747.24f, 1489.73f, 56.73f, 4.713f },
        { { -1747.238f, 1489.733f, 56.733f }, { -1747.237f, 1486.440f, 56.181f }, { -1747.235f, 1480.558f, 55.710f }, { -1747.234f, 1477.436f, 55.589f }, { -1747.233f, 1473.846f, 55.493f }, { -1747.193f, 1468.304f, 55.480f }, { -1747.193f, 1463.304f, 55.480f }, { -1747.193f, 1459.804f, 56.480f }, { -1747.193f, 1455.554f, 55.480f }, { -1747.151f, 1453.983f, 55.245f } },
        { -1740.22f, 1432.11f, 52.29f }, 16.0f, 5.00f, 0, ARRIVAL_WANDER
    }
};

struct npc_prison_roof_worgen : public ScriptedAI
{
    npc_prison_roof_worgen(Creature* creature) : ScriptedAI(creature)
    {
        if (me->IsSummon())
        {
            me->SetReactState(REACT_PASSIVE);
            _state = STATE_WAIT_ROUTE;      // the summoner hands the route over in DoAction
            return;
        }

        Position const& home = me->GetHomePosition();
        for (PrisonRoofRoute const& route : prisonRoofRoutes)
            if (home.GetExactDist(&route.spawn) < 2.0f)
                _route = &route;
        _state = _route ? STATE_SPAWNED : STATE_ACTIVE;
    }

    void Reset() override
    {
        _enraged = false;
    }

    void JustRespawned() override
    {
        _events.Reset();
        _state = _route ? STATE_SPAWNED : STATE_ACTIVE;
    }

    void IsSummonedBy(Unit* summoner) override
    {
        _summoner = summoner->GetGUID();
        if (me->GetEntry() == NPC_WORGEN_ALPHA_LEDGE)
            _events.ScheduleEvent(EVENT_EXPIRE, 180s);
    }

    void DoAction(int32 route) override
    {
        if (route < 0 || route >= int32(std::size(prisonRoofRoutes)))
            return;

        _route = &prisonRoofRoutes[route];
        _state = STATE_SPAWNED;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_enraged || (me->GetEntry() != NPC_WORGEN_RUNT && me->GetEntry() != NPC_WORGEN_RUNT_PEAK && me->GetEntry() != NPC_BLOODFANG_WORGEN))
            return;

        // the runts frenzy at 10%, the ambient Bloodfang keeps its own 30%
        if (!me->HealthBelowPctDamaged(me->GetEntry() == NPC_BLOODFANG_WORGEN ? 30 : 10, damage))
            return;

        _enraged = true;
        DoCastSelf(SPELL_ENRAGE);
        Talk(SAY_RUNT_FRENZY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(6s);
    }

    void JustReachedHome() override
    {
        if (_state == STATE_ACTIVE && _route && _route->arrival != ARRIVAL_STAND)
            me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EXPIRE:
                    me->KillSelf();
                    break;
                case EVENT_IDLE_DESPAWN:
                    if (me->IsInCombat())
                        _events.ScheduleEvent(EVENT_IDLE_DESPAWN, 1min);
                    else
                        me->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }
        }

        if (_state != STATE_ACTIVE)
        {
            UpdateArrival(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    enum State
    {
        STATE_WAIT_ROUTE,
        STATE_SPAWNED,
        STATE_RUN,
        STATE_HOLD,
        STATE_LEAP,
        STATE_ACTIVE
    };

    void UpdateArrival(uint32 diff)
    {
        switch (_state)
        {
            case STATE_SPAWNED:
                me->SetReactState(REACT_PASSIVE);
                if (_route->nodes.size() > 1)
                {
                    Movement::MoveSplineInit init(me);
                    init.MovebyPath(_route->nodes);
                    init.Launch();
                    _state = STATE_RUN;
                }
                else
                {
                    _timer = _route->holdMs;
                    _state = STATE_HOLD;
                }
                break;
            case STATE_RUN:
                if (!me->movespline->Finalized())
                    break;
                _timer = _route->holdMs;
                _state = STATE_HOLD;
                break;
            case STATE_HOLD:
                if (_timer > diff)
                {
                    _timer -= diff;
                    break;
                }
                if (_route->leapSpeed > 0.0f)
                {
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(_route->leapTo.GetPositionX(), _route->leapTo.GetPositionY(), _route->leapTo.GetPositionZ(), false);
                    init.SetParabolic(_route->leapApex, 0.0f);
                    init.SetVelocity(_route->leapSpeed);
                    init.Launch();
                    _state = STATE_LEAP;
                }
                else
                    Land();
                break;
            case STATE_LEAP:
                if (me->movespline->Finalized())
                    Land();
                break;
            default:
                break;
        }
    }

    void Land()
    {
        _state = STATE_ACTIVE;
        me->SetHomePosition(me->GetPosition());
        me->SetReactState(REACT_AGGRESSIVE);

        switch (_route->arrival)
        {
            case ARRIVAL_PLAYER:
                if (Player* player = ObjectAccessor::GetPlayer(*me, _summoner))
                    if (player->IsAlive() && me->IsWithinDist(player, 100.0f))
                        AttackStart(player);
                if (!me->GetVictim())
                    me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
                _events.ScheduleEvent(EVENT_IDLE_DESPAWN, 5min);
                break;
            case ARRIVAL_CROWLEY:
                if (Creature* crowley = me->FindNearestCreature(NPC_LORD_DARIUS_CROWLEY, 60.0f))
                    AttackStart(crowley);
                else
                    me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
                break;
            case ARRIVAL_WANDER:
                me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
                break;
            case ARRIVAL_STAND:
                me->SetReactState(REACT_DEFENSIVE);
                break;
        }
    }

    static constexpr uint32 EVENT_EXPIRE = 1;
    static constexpr uint32 EVENT_IDLE_DESPAWN = 2;
    static constexpr float WANDER_DISTANCE = 5.0f;

    EventMap _events;
    PrisonRoofRoute const* _route = nullptr;
    State _state = STATE_ACTIVE;
    ObjectGuid _summoner;
    uint32 _timer = 0;
    bool _enraged = false;
};

// 66894 Gilneas Prison Periodic, on the player from Crowley's 66914 at the accept.
class spell_gilneas_prison_periodic : public AuraScript
{
    PrepareAuraScript(spell_gilneas_prison_periodic);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Tick();
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Tick();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            Tick();
    }

    void Tick()
    {
        Unit* player = GetTarget();
        switch (urand(0, 2))
        {
            case 0:
                Summon(player, NPC_WORGEN_ALPHA_LEDGE, ROUTE_ALPHA_LEDGE);
                if (PackDue(_lastHousePack))
                    for (uint32 route = ROUTE_HOUSE_FIRST; route < ROUTE_CATHEDRAL_FIRST; ++route)
                        Summon(player, NPC_WORGEN_RUNT, route);
                break;
            case 1:
                Summon(player, NPC_WORGEN_RUNT_PEAK, ROUTE_PEAK_RUNT);
                if (PackDue(_lastCathedralPack))
                    for (uint32 route = ROUTE_CATHEDRAL_FIRST; route <= ROUTE_CATHEDRAL_LAST; ++route)
                        Summon(player, NPC_WORGEN_RUNT, route);
                break;
            default:
                Summon(player, NPC_WORGEN_ALPHA_LEAPER, ROUTE_ALPHA_LEAPER);
                break;
        }
    }

    static void Summon(Unit* player, uint32 entry, uint32 route)
    {
        if (Creature* worgen = player->SummonCreature(entry, prisonRoofRoutes[route].spawn))
            worgen->AI()->DoAction(route);
    }

    static bool PackDue(uint32& lastPack)
    {
        if (lastPack && GetMSTimeDiffToNow(lastPack) < PACK_GATE)
            return false;
        lastPack = getMSTime();
        return true;
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_gilneas_prison_periodic::HandleApply, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_gilneas_prison_periodic::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_gilneas_prison_periodic::HandleRemove, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    static constexpr uint32 PACK_GATE = 45000;

    uint32 _lastHousePack = 0;
    uint32 _lastCathedralPack = 0;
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

    EVENT_PULL_PLAYER       = 1,
    EVENT_COSMETIC_ATTACK,
    EVENT_SHOOT_JOSIAH
};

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
                me->SetFacingToObject(summoner);
                _events.ScheduleEvent(EVENT_PULL_PLAYER, Milliseconds(50));
                _events.ScheduleEvent(EVENT_COSMETIC_ATTACK, Milliseconds(350));
                _events.ScheduleEvent(EVENT_SHOOT_JOSIAH, Milliseconds(1160));
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->DespawnOrUnsummon(Seconds(15));
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch(eventId)
                    {
                        case EVENT_PULL_PLAYER:
                            // the trigger standing at Lorna's side pulls the player away from the bite
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                                if (Creature* lorna = me->FindNearestCreature(NPC_LORNA_CROWLEY, 30.0f, true))
                                    if (Creature* labTrigger = lorna->FindNearestCreature(NPC_GENERIC_TRIGGER_LAB, 5.0f, true))
                                        labTrigger->CastSpell(player, SPELL_PULL_TO, true);
                            break;
                        case EVENT_COSMETIC_ATTACK:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                                DoCast(player, SPELL_COSMETIC_ATTACK, true);
                            break;
                        case EVENT_SHOOT_JOSIAH:
                            // Lorna drops him where he stands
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
## Bloodfang Ripper 35505 - the plaza south of the barricade
######*/

// The rippers roam the plaza within 5 yd of their spawn points. One that comes back
// from the dead does not roam at first: it runs at the barricade -- to one of a fixed
// set of points short of the line, now and then a leap to one of two of them, or
// straight at a swordsman -- and attacks the nearest Gilneas City Guard 35509, whose
// Shoot kills it a second or two later. The corpse lies 15 s and the ripper is back
// 1-15 s after it goes, so a ripper that dies at the barricade keeps coming back to it.
//
// About one run in four stops at its point instead: the ripper stands 1-3 s, runs home
// and roams until something kills it. So a chain of charges from one spawn lasts about
// four runs and then goes quiet. New chains start when a roamer dies -- a player kills
// it, or it chases a rider on King Greymane's Horse 35905 through the pack and runs into
// the guards -- because every ripper that respawns charges. The run points are 24 yd or
// more from every rifleman, so a ripper that stops there is not shot. A straight chase
// at a swordsman never stops short.
//
// The posts below are the spawns the charges start from; the six marked true are
// charging when the district loads, each making its first run 1-30 s after the grid
// load. A ripper that is not a post picks from the legs of the nearest one.
// JustRespawned only fires from Creature::Respawn, not on the first grid load.
//
// The death has to go through DespawnOrUnsummon with a forced timer: that zeroes the
// corpse delay, where the ordinary respawn would add Corpse.Decay.NORMAL (60 s) to
// spawntimesecs. spawntimesecs on the rows is not used.
enum BloodfangRipper
{
    NPC_GILNEAS_CITY_GUARD_SWORD    = 35509,
    NPC_GILNEAS_CITY_GUARD_RIFLE    = 35504,
    POINT_RIPPER_CHARGE             = 1
};

enum class RipperLeg : uint8
{
    Run,        // run to the point, then attack
    Jump,       // leap to the point at 16 yd/s, apex as given, then attack
    Chase       // attack from the spawn point
};

struct BloodfangRipperLeg
{
    RipperLeg kind;
    Position to;
    float apex;
};

struct BloodfangRipperPost
{
    Position spawn;
    bool chargesAtLoad;
    std::vector<BloodfangRipperLeg> legs;   // one is picked at random per run; repeats weight it
};

std::vector<BloodfangRipperPost> const bloodfangRipperPosts =
{
    { { -1730.82f, 1345.55f, 19.75f }, true, {
        { RipperLeg::Run, { -1748.75f, 1376.62f, 19.86f }, 0.0f },
        { RipperLeg::Run, { -1775.90f, 1363.92f, 19.82f }, 0.0f },
        { RipperLeg::Run, { -1774.05f, 1368.27f, 19.77f }, 0.0f },
        { RipperLeg::Run, { -1774.05f, 1368.27f, 19.77f }, 0.0f },
        { RipperLeg::Jump, { -1772.79f, 1359.92f, 19.67f }, 15.0f },
        { RipperLeg::Run, { -1757.39f, 1381.72f, 19.85f }, 0.0f },
        { RipperLeg::Run, { -1748.75f, 1376.62f, 19.86f }, 0.0f } } },
    { { -1731.91f, 1357.73f, 19.83f }, false, {
        { RipperLeg::Run, { -1773.60f, 1369.53f, 19.92f }, 0.0f },
        { RipperLeg::Run, { -1747.12f, 1377.71f, 19.88f }, 0.0f },
        { RipperLeg::Run, { -1747.12f, 1377.71f, 19.88f }, 0.0f },
        { RipperLeg::Run, { -1747.12f, 1377.71f, 19.88f }, 0.0f } } },
    { { -1741.62f, 1358.57f, 19.87f }, false, {
        { RipperLeg::Run, { -1756.83f, 1382.16f, 19.91f }, 0.0f } } },
    { { -1730.99f, 1359.91f, 19.89f }, false, {
        { RipperLeg::Run, { -1775.37f, 1365.67f, 19.72f }, 0.0f } } },
    { { -1738.78f, 1360.94f, 19.88f }, true, {
        { RipperLeg::Run, { -1756.83f, 1382.16f, 19.91f }, 0.0f },
        { RipperLeg::Run, { -1775.37f, 1365.67f, 19.72f }, 0.0f },
        { RipperLeg::Run, { -1773.53f, 1369.80f, 19.84f }, 0.0f },
        { RipperLeg::Run, { -1756.83f, 1382.16f, 19.91f }, 0.0f },
        { RipperLeg::Jump, { -1751.68f, 1380.16f, 19.84f }, 5.3f },
        { RipperLeg::Run, { -1775.37f, 1365.67f, 19.72f }, 0.0f },
        { RipperLeg::Run, { -1756.83f, 1382.16f, 19.91f }, 0.0f },
        { RipperLeg::Run, { -1757.60f, 1381.57f, 19.83f }, 0.0f },
        { RipperLeg::Run, { -1775.37f, 1365.67f, 19.72f }, 0.0f } } },
    { { -1763.65f, 1363.85f, 19.86f }, false, {
        { RipperLeg::Run, { -1763.44f, 1379.78f, 19.83f }, 0.0f } } },
    { { -1780.80f, 1364.76f, 19.93f }, true, {
        { RipperLeg::Chase, { }, 0.0f },
        { RipperLeg::Chase, { }, 0.0f },
        { RipperLeg::Chase, { }, 0.0f },
        { RipperLeg::Run, { -1769.05f, 1381.58f, 20.03f }, 0.0f },
        { RipperLeg::Run, { -1768.69f, 1381.31f, 20.07f }, 0.0f },
        { RipperLeg::Run, { -1768.69f, 1381.31f, 20.07f }, 0.0f },
        { RipperLeg::Run, { -1769.05f, 1381.58f, 20.03f }, 0.0f },
        { RipperLeg::Chase, { }, 0.0f } } },
    { { -1750.68f, 1368.72f, 19.94f }, true, {
        { RipperLeg::Run, { -1758.16f, 1381.21f, 19.72f }, 0.0f },
        { RipperLeg::Run, { -1773.28f, 1371.18f, 19.95f }, 0.0f },
        { RipperLeg::Run, { -1773.28f, 1371.18f, 19.95f }, 0.0f },
        { RipperLeg::Run, { -1773.28f, 1371.18f, 19.95f }, 0.0f },
        { RipperLeg::Jump, { -1751.68f, 1380.16f, 19.84f }, 3.0f },
        { RipperLeg::Run, { -1752.38f, 1375.14f, 19.86f }, 0.0f } } },
    { { -1720.77f, 1369.14f, 19.87f }, false, {
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f } } },
    { { -1744.25f, 1369.38f, 20.06f }, false, {
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f },
        { RipperLeg::Jump, { -1772.79f, 1359.92f, 19.67f }, 8.5f } } },
    { { -1743.11f, 1372.35f, 20.07f }, true, {
        { RipperLeg::Run, { -1747.16f, 1377.68f, 19.83f }, 0.0f },
        { RipperLeg::Run, { -1775.22f, 1368.79f, 19.81f }, 0.0f },
        { RipperLeg::Run, { -1775.22f, 1368.79f, 19.81f }, 0.0f },
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f },
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f },
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f },
        { RipperLeg::Run, { -1773.86f, 1368.75f, 19.79f }, 0.0f },
        { RipperLeg::Jump, { -1751.68f, 1380.16f, 19.84f }, 3.0f } } },
    { { -1760.70f, 1372.47f, 19.97f }, false, {
        { RipperLeg::Run, { -1775.35f, 1369.61f, 19.80f }, 0.0f },
        { RipperLeg::Run, { -1773.22f, 1371.88f, 20.05f }, 0.0f },
        { RipperLeg::Run, { -1761.82f, 1379.89f, 19.82f }, 0.0f },
        { RipperLeg::Run, { -1761.82f, 1379.89f, 19.82f }, 0.0f },
        { RipperLeg::Run, { -1761.82f, 1379.89f, 19.82f }, 0.0f } } },
    { { -1749.57f, 1377.16f, 19.98f }, false, {
        { RipperLeg::Run, { -1755.95f, 1383.01f, 19.88f }, 0.0f },
        { RipperLeg::Jump, { -1772.79f, 1359.92f, 19.67f }, 7.9f } } },
    { { -1751.63f, 1377.69f, 19.95f }, false, {
        { RipperLeg::Run, { -1775.93f, 1371.53f, 19.79f }, 0.0f },
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f } } },
    { { -1745.73f, 1379.92f, 19.94f }, false, {
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f },
        { RipperLeg::Chase, { }, 0.0f },
        { RipperLeg::Chase, { }, 0.0f },
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f },
        { RipperLeg::Run, { -1754.59f, 1384.89f, 19.87f }, 0.0f } } },
    { { -1737.93f, 1380.58f, 19.93f }, false, {
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f },
        { RipperLeg::Run, { -1742.60f, 1383.33f, 19.93f }, 0.0f },
        { RipperLeg::Run, { -1754.31f, 1385.42f, 19.89f }, 0.0f },
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f } } },
    { { -1736.51f, 1382.90f, 19.92f }, true, {
        { RipperLeg::Jump, { -1772.79f, 1359.92f, 19.67f }, 15.0f },
        { RipperLeg::Run, { -1754.31f, 1385.42f, 19.89f }, 0.0f },
        { RipperLeg::Run, { -1754.31f, 1385.42f, 19.89f }, 0.0f },
        { RipperLeg::Run, { -1743.40f, 1381.83f, 19.93f }, 0.0f },
        { RipperLeg::Run, { -1773.96f, 1376.04f, 20.07f }, 0.0f },
        { RipperLeg::Run, { -1775.93f, 1371.53f, 19.79f }, 0.0f } } },
};

struct npc_bloodfang_ripper : public ScriptedAI
{
    npc_bloodfang_ripper(Creature* creature) : ScriptedAI(creature)
    {
        Position const& home = me->GetHomePosition();
        float nearest = 0.0f;
        for (BloodfangRipperPost const& post : bloodfangRipperPosts)
        {
            float dist = home.GetExactDist2d(&post.spawn);
            if (!_post || dist < nearest)
            {
                _post = &post;
                nearest = dist;
            }
        }

        if (nearest < 0.1f && _post->chargesAtLoad)
            _chargeTimer = urand(1000, 30000);
    }

    void JustRespawned() override
    {
        _chargeTimer = 1;
        _chargeDone = false;
    }

    void AttackStart(Unit* who) override
    {
        // Unit::Attack calls every idle ripper within CreatureFamilyAssistanceRadius (10 yd)
        // into the fight. Against a guard that pulls the roamers standing around the run
        // points into the barricade, and each comes back as a charger. A ripper fighting a
        // player or a rider still calls for help.
        if (who && (who->GetEntry() == NPC_GILNEAS_CITY_GUARD_SWORD || who->GetEntry() == NPC_GILNEAS_CITY_GUARD_RIFLE))
            me->SetNoCallAssistance(true);

        ScriptedAI::AttackStart(who);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _pauseTimer = 0;
        _stopShort = false;
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(15000, Seconds(urand(1, 15)));
    }

    void JustReachedHome() override
    {
        // the stop at the run point put the idle generator in place of the roam
        me->GetMotionMaster()->MoveRandom();
    }

    // A jump cut short by a knockback informs from inside MotionMaster::Mutate, where neither a
    // new movement nor entering combat is safe; the end of the charge is handled on the next update.
    void MovementInform(uint32 type, uint32 id) override
    {
        if ((type == POINT_MOTION_TYPE || type == EFFECT_MOTION_TYPE) && id == POINT_RIPPER_CHARGE)
            _chargeDone = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_chargeDone)
        {
            _chargeDone = false;
            if (_stopShort)
            {
                me->GetMotionMaster()->MoveIdle();
                _pauseTimer = urand(1000, 3000);
            }
            else
                AttackNearestSwordsman();
        }

        if (!me->IsInCombat())
        {
            if (_chargeTimer)
            {
                if (_chargeTimer <= diff)
                {
                    _chargeTimer = 0;
                    Charge();
                }
                else
                    _chargeTimer -= diff;
            }

            if (_pauseTimer)
            {
                if (_pauseTimer <= diff)
                {
                    _pauseTimer = 0;
                    _stopShort = false;
                    me->GetMotionMaster()->MoveTargetedHome();
                }
                else
                    _pauseTimer -= diff;
            }
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void Charge()
    {
        BloodfangRipperLeg const& leg = Trinity::Containers::SelectRandomContainerElement(_post->legs);
        _stopShort = leg.kind != RipperLeg::Chase && roll_chance_i(23);
        switch (leg.kind)
        {
            case RipperLeg::Run:
                me->GetMotionMaster()->MovePoint(POINT_RIPPER_CHARGE, leg.to);
                break;
            case RipperLeg::Jump:
                // MoveJump takes the launch speed; the apex is speedZ^2 / 2g
                me->GetMotionMaster()->MoveJump(leg.to, JUMP_SPEED, std::sqrt(2.0f * Movement::gravity * leg.apex), POINT_RIPPER_CHARGE);
                break;
            case RipperLeg::Chase:
                AttackNearestSwordsman();
                break;
        }
    }

    void AttackNearestSwordsman()
    {
        if (Creature* guard = me->FindNearestCreature(NPC_GILNEAS_CITY_GUARD_SWORD, 50.0f))
            AttackStart(guard);
    }

    static constexpr float JUMP_SPEED = 16.0f;

    BloodfangRipperPost const* _post = nullptr;
    bool _stopShort = false;
    bool _chargeDone = false;
    uint32 _chargeTimer = 0;
    uint32 _pauseTimer = 0;
};

/*######
## Quest 14204 - From the Shadows
######*/

enum FromTheShadows
{
    NPC_GILNEAN_MASTIFF = 35631,
    SPELL_ATTACK_LURKER = 67805
};

// 67807 Summon Gilnean Mastiff, from the quest item. Using it with the mastiff out
// dismisses it; a new one comes out on defensive.
class spell_gilneas_summon_gilnean_mastiff : public SpellScript
{
    PrepareSpellScript(spell_gilneas_summon_gilnean_mastiff);

    void HandleDismiss(SpellEffIndex effIndex)
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        std::list<TempSummon*> mastiffs;
        player->GetAllMinionsByEntry(mastiffs, NPC_GILNEAN_MASTIFF);

        TC_LOG_ERROR("scripts", "spell_gilneas_summon_gilnean_mastiff: %s, pet %s, quest slot %s, %u mastiff(s) controlled",
            player->GetName().c_str(), player->GetPetGUID().ToString().c_str(),
            player->m_SummonSlot[SUMMON_SLOT_QUEST].ToString().c_str(), uint32(mastiffs.size()));

        if (mastiffs.empty())
            return;

        PreventHitDefaultEffect(effIndex);
        for (TempSummon* mastiff : mastiffs)
            mastiff->UnSummon();
        player->SendRemoveControlBar();
    }

    // The bar holds Attack Lurker alone: no commands, no stances.
    void HandleSummon(Creature* summon)
    {
        summon->SetReactState(REACT_DEFENSIVE);
        if (CharmInfo* charmInfo = summon->GetCharmInfo())
        {
            charmInfo->InitEmptyActionBar(false);
            charmInfo->SetActionBar(ACTION_BAR_INDEX_START, SPELL_ATTACK_LURKER, ACT_PASSIVE);
        }
        if (Player* player = GetCaster()->ToPlayer())
            player->CharmSpellInitialize();
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_gilneas_summon_gilnean_mastiff::HandleDismiss, EFFECT_0, SPELL_EFFECT_SUMMON);
        OnEffectSummon += SpellOnEffectSummonFn(spell_gilneas_summon_gilnean_mastiff::HandleSummon);
    }
};

/*######
## Quest 14293 - Save Krennan Aranas
######*/

Position const greymanesHorseJumpPos = { -1676.16f, 1346.19f, 15.1349f };

// Both road legs run at 10.4 yd/s; the leap to the tree is 16 yd/s with a 6 yd apex.
float const GREYMANES_HORSE_RIDE_SPEED = 10.4f;
float const GREYMANES_HORSE_JUMP_SPEED = 16.0f;
float const GREYMANES_HORSE_JUMP_APEX  = 6.0f;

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

            // Krennan 35907 is summoned by the rider's Rescue Krennan (68219 -> 68228, which needs
            // the spell focus at the tree) and seats himself on seat 1; that starts the way back.
            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply && passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _events.ScheduleEvent(EVENT_START_PATH_1, Milliseconds(3900));
                }
                else if (apply && passenger->GetEntry() == NPC_RESCUED_KRENNAN)
                {
                    _events.CancelEvent(EVENT_ANNOUNCE_RESCUE);
                    _events.ScheduleEvent(EVENT_START_PATH_2, Milliseconds(1250));
                }
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type != EFFECT_MOTION_TYPE)
                    return;

                if (pointId == pathSize1 && _currentPath == PATH_KRENNAN_TREE)
                    _events.ScheduleEvent(EVENT_JUMP_TO_KRENNAN, Milliseconds(1));
                else if (pointId == EVENT_JUMP && _currentPath == PATH_KRENNAN_TREE)
                    _events.ScheduleEvent(EVENT_ANNOUNCE_RESCUE, Seconds(1));
                else if (pointId == pathSize2 && _currentPath == PATH_KRENNAN_BACK)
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
                            // The spline takes the run speed at launch.
                            me->SetSpeed(MOVE_RUN, GREYMANES_HORSE_RIDE_SPEED);
                            me->GetMotionMaster()->MoveSmoothPath(pathSize1, greymanesHorsePath1, pathSize1);
                            break;
                        case EVENT_JUMP_TO_KRENNAN:
                            me->GetMotionMaster()->MoveJump(greymanesHorseJumpPos, GREYMANES_HORSE_JUMP_SPEED,
                                std::sqrt(2.0f * Movement::gravity * GREYMANES_HORSE_JUMP_APEX));
                            break;
                        case EVENT_ANNOUNCE_RESCUE:
                            if (me->GetVehicleKit()->GetPassenger(1))
                                break;
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                            {
                                Talk(SAY_ANNOUNCE_RESCUE, passenger);
                                if (Creature* krennan = me->FindNearestCreature(NPC_TRAPPED_KRENNAN, 30.0f, true))
                                    krennan->AI()->Talk(SAY_TRAPPED, passenger);
                            }
                            break;
                        case EVENT_START_PATH_2:
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            _currentPath = PATH_KRENNAN_BACK;
                            me->SetSpeed(MOVE_RUN, GREYMANES_HORSE_RIDE_SPEED);
                            me->GetMotionMaster()->MoveSmoothPath(pathSize2, greymanesHorsePath2, pathSize2);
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

                            me->SetControlled(true, UNIT_STATE_ROOT);

                            // Krennan is rooted first so, once on the ground, he stays by the horse
                            // instead of following the player whose guardian he is.
                            Creature* krennan = nullptr;
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(1))
                                krennan = passenger->ToCreature();

                            if (Unit* player = me->GetVehicleKit()->GetPassenger(0))
                                player->ExitVehicle();

                            if (krennan)
                            {
                                krennan->AddUnitState(UNIT_STATE_ROOT);
                                krennan->ExitVehicle();
                                krennan->AI()->Talk(SAY_RESCUED, me);
                                krennan->DespawnOrUnsummon(Seconds(7));
                            }

                            me->DespawnOrUnsummon(Milliseconds(2600));
                            break;
                        }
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
## Quest 14293 - Save Krennan Aranas, the turn-in
######*/

// At the turn-in Lord Godfrey 35906 puts the player in the Cannon Camera (93555 ->
// 93522, 7 s; the camera shot is the seat's) and sets data on the Commandeered Cannon
// by the old barricade. 1.2 s later the cannon summons five Bloodfang Rippers 35916 and
// 0.4 s after that eight more, each running at the barricade from its own point; at 4.0,
// 6.4 and 9.2 s it fires Cannon Fire 68235 at the nearest living ripper. A shot knocks
// back and kills most of the rippers within 15 yd of the impact; one in four survives
// it, enrages once it is back on its feet and goes for the cannon. The rippers exist
// only in this scene: they are the cannon's summons, so they share its phase 172, and a
// corpse goes 17 s after the death.
enum CommandeeredCannon
{
    NPC_BLOODFANG_RIPPER_CANNON     = 35916,

    SPELL_CANNON_FIRE               = 68235,
    SPELL_RIPPER_ENRAGE             = 8599,

    DATA_START_BARRAGE              = 1,
    POINT_RIPPER_BARRICADE          = 1,

    EVENT_SUMMON_RIPPERS_FIRST      = 1,
    EVENT_SUMMON_RIPPERS_SECOND,
    EVENT_CANNON_FIRE
};

struct CannonRipperRun
{
    Position spawn;
    Position to;
};

// the first five are summoned 0.4 s before the rest
std::array<CannonRipperRun, 13> const cannonRipperRuns =
{ {
    { { -1726.75f, 1364.60f, 19.93f, 2.837f }, { -1764.61f, 1395.76f, 19.90f } },
    { { -1734.39f, 1359.89f, 19.91f, 2.407f }, { -1763.95f, 1393.41f, 19.91f } },
    { { -1737.69f, 1352.99f, 19.87f, 2.026f }, { -1760.62f, 1399.95f, 19.84f } },
    { { -1730.29f, 1390.38f, 20.77f, 0.000f }, { -1760.93f, 1393.67f, 19.94f } },
    { { -1728.28f, 1353.20f, 19.68f, 1.743f }, { -1761.46f, 1400.00f, 19.86f } },
    { { -1744.36f, 1363.38f, 19.90f, 2.024f }, { -1762.51f, 1400.79f, 19.87f } },
    { { -1732.77f, 1367.84f, 19.90f, 3.367f }, { -1765.02f, 1398.49f, 19.99f } },
    { { -1724.39f, 1348.46f, 19.68f, 2.246f }, { -1753.22f, 1384.45f, 19.83f } },
    { { -1715.22f, 1352.84f, 19.86f, 2.551f }, { -1753.87f, 1384.05f, 19.86f } },
    { { -1734.54f, 1344.55f, 19.88f, 1.993f }, { -1758.98f, 1388.42f, 19.98f } },
    { { -1719.36f, 1357.51f, 19.78f, 2.997f }, { -1763.57f, 1400.09f, 19.91f } },
    { { -1721.18f, 1350.43f, 19.87f, 2.448f }, { -1749.45f, 1373.95f, 20.02f } },
    { { -1746.52f, 1361.11f, 19.87f, 2.051f }, { -1760.20f, 1387.39f, 19.90f } },
} };

size_t const CANNON_RIPPERS_FIRST_BATCH = 5;
uint32 const CANNON_RIPPER_CORPSE_MS = 17000;

// A turn-in during a running barrage starts a second one alongside it.
struct npc_gilneas_commandeered_cannon : public ScriptedAI
{
    npc_gilneas_commandeered_cannon(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void SetData(uint32 type, uint32 /*value*/) override
    {
        if (type != DATA_START_BARRAGE)
            return;

        _events.ScheduleEvent(EVENT_SUMMON_RIPPERS_FIRST, Milliseconds(1200));
        _events.ScheduleEvent(EVENT_SUMMON_RIPPERS_SECOND, Milliseconds(1600));
        _events.ScheduleEvent(EVENT_CANNON_FIRE, Milliseconds(4000));
        _events.ScheduleEvent(EVENT_CANNON_FIRE, Milliseconds(6400));
        _events.ScheduleEvent(EVENT_CANNON_FIRE, Milliseconds(9200));
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUMMON_RIPPERS_FIRST:
                    SummonRippers(0, CANNON_RIPPERS_FIRST_BATCH);
                    break;
                case EVENT_SUMMON_RIPPERS_SECOND:
                    SummonRippers(CANNON_RIPPERS_FIRST_BATCH, cannonRipperRuns.size());
                    break;
                case EVENT_CANNON_FIRE:
                    // the spell finds its own target: the nearest living ripper (conditions)
                    me->CastSpell(nullptr, SPELL_CANNON_FIRE, TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void SummonRippers(size_t first, size_t last)
    {
        for (size_t i = first; i < last; ++i)
            if (TempSummon* ripper = me->SummonCreature(NPC_BLOODFANG_RIPPER_CANNON, cannonRipperRuns[i].spawn,
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, CANNON_RIPPER_CORPSE_MS))
                ripper->GetMotionMaster()->MovePoint(POINT_RIPPER_BARRICADE, cannonRipperRuns[i].to);
    }

    EventMap _events;
};

// 465 health against Cannon Fire's 412-587 is what leaves one ripper in four standing.
// A ripper that reaches its point out of combat goes for the cannon; one that evades
// vanishes instead of walking back to its summon point. Two minutes is the cap.
struct npc_bloodfang_ripper_cannon_fodder : public ScriptedAI
{
    npc_bloodfang_ripper_cannon_fodder(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _cannonGUID = summoner->GetGUID();
        me->SetMaxHealth(RIPPER_HEALTH);
        me->SetFullHealth();
        me->DespawnOrUnsummon(Minutes(2));
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_RIPPER_BARRICADE && !me->IsInCombat())
            if (Creature* cannon = ObjectAccessor::GetCreature(*me, _cannonGUID))
                AttackStart(cannon);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!UpdateVictim())
            return;

        if (!_enraged && HealthBelowPct(30) && me->movespline->Finalized())
        {
            _enraged = true;
            DoCastSelf(SPELL_RIPPER_ENRAGE);
        }

        DoMeleeAttackIfReady();
    }

private:
    static constexpr uint32 RIPPER_HEALTH = 465;

    ObjectGuid _cannonGUID;
    bool _enraged = false;
};

/*######
## Phase 172 - the afflicted at the bridge
######*/

// Once Krennan is saved, eight Gilneas City Guards 50474 hold the bridge north of the
// old barricade and the Afflicted Gilneans 50471 come at them without end. What an
// afflicted does is fixed to its spawn point. Eighteen stand in front of the guards,
// fists up (their creature_addon), and go for the nearest guard 5-8 s after they
// appear. Nine come in from the east along the stairs at their run speed of 8 yd/s and
// leap the last stretch onto the guard line at 16 yd/s under default gravity: two leap
// straight from the top, two run to the head of the stairs first, and five run to the
// head, turn back along the top and run at it again. A runner goes for the nearest
// guard 11.7 s after it appears, or as it lands if that is later, and is passive on the
// way in. Five more stand on the stairs and further back and never join in; like a
// stander that is still waiting, they fight back when hit. A player nearer than the
// nearest guard is attacked instead of the guard.
//
// A stander comes back 30 s after it dies and a runner 15 s, whoever killed it; the
// corpse lies 17 and 14 s. So the death has to go through DespawnOrUnsummon with a
// forced timer, as for the rippers above. Nobody calls for help: an afflicted that
// engages would otherwise pull every idle one within 10 yd into the fight.
//
// After a grid load the standers take 5-30 s and the runners 0-15 s before their first
// move, so they do not all come at once. The route is keyed on the spawn point, found
// in the constructor for the grid load and restarted by JustRespawned. Landing moves
// the home position down so an evade returns to the guard line, not up the stairs.
enum AfflictedGilnean
{
    NPC_GILNEAS_CITY_GUARD_BRIDGE   = 50474,

    SAY_BRIDGE_GUARD                = 0
};

struct AfflictedGilneanRoute
{
    Position spawn;
    std::vector<G3D::Vector3> run;  // after the spawn point; empty: the leap starts there
    Position landing;
};

std::vector<AfflictedGilneanRoute> const afflictedGilneanRoutes =
{
    // leap straight from the top
    { { -1747.65f, 1512.80f, 26.77f }, { }, { -1786.18f, 1513.20f, 19.78f } },
    { { -1746.39f, 1515.13f, 26.75f }, { }, { -1786.70f, 1516.66f, 20.35f } },
    // to the head of the stairs, then the leap
    { { -1746.20f, 1507.80f, 26.30f }, {
        { -1748.03f, 1510.98f, 26.22f }, { -1750.00f, 1510.42f, 26.22f }, { -1762.50f, 1510.42f, 26.22f },
        { -1766.49f, 1510.94f, 26.22f }, { -1766.97f, 1510.86f, 26.48f }, { -1768.27f, 1510.65f, 26.49f },
        { -1771.41f, 1510.14f, 25.17f }, { -1772.05f, 1510.03f, 25.00f } }, { -1787.51f, 1514.08f, 19.78f } },
    { { -1730.78f, 1516.52f, 26.30f }, {
        { -1731.25f, 1515.10f, 26.22f }, { -1759.38f, 1515.10f, 26.22f }, { -1760.42f, 1514.58f, 26.22f },
        { -1762.50f, 1513.54f, 26.22f }, { -1764.05f, 1512.88f, 26.22f } }, { -1786.83f, 1508.74f, 19.78f } },
    // to the head of the stairs, back along the top, down again and the leap
    { { -1731.63f, 1506.80f, 26.30f }, {
        { -1733.33f, 1506.77f, 26.22f }, { -1735.73f, 1506.71f, 26.99f }, { -1736.76f, 1506.71f, 27.09f },
        { -1741.14f, 1507.81f, 26.22f }, { -1758.07f, 1512.02f, 26.22f }, { -1764.58f, 1513.54f, 26.22f },
        { -1766.50f, 1513.02f, 26.22f }, { -1766.98f, 1512.89f, 26.48f }, { -1768.28f, 1512.54f, 26.49f },
        { -1771.41f, 1511.70f, 25.17f }, { -1772.41f, 1511.43f, 24.91f }, { -1768.28f, 1511.40f, 26.49f },
        { -1766.98f, 1511.10f, 26.48f }, { -1764.40f, 1510.60f, 26.22f }, { -1748.03f, 1510.98f, 26.22f },
        { -1764.76f, 1510.52f, 26.22f }, { -1766.97f, 1510.86f, 26.48f }, { -1768.27f, 1510.65f, 26.49f },
        { -1771.41f, 1510.14f, 25.17f }, { -1772.05f, 1510.03f, 25.00f }, { -1777.74f, 1510.53f, 23.01f } },
        { -1786.70f, 1516.66f, 20.35f } },
    { { -1740.29f, 1515.91f, 26.30f }, {
        { -1740.29f, 1515.62f, 26.22f }, { -1758.07f, 1512.02f, 26.22f }, { -1764.58f, 1513.54f, 26.22f },
        { -1766.50f, 1513.02f, 26.22f }, { -1766.98f, 1512.89f, 26.48f }, { -1768.28f, 1512.54f, 26.49f },
        { -1771.41f, 1511.70f, 25.17f }, { -1772.41f, 1511.43f, 24.91f }, { -1768.28f, 1511.40f, 26.49f },
        { -1766.98f, 1511.10f, 26.48f }, { -1764.40f, 1510.60f, 26.22f }, { -1748.03f, 1510.98f, 26.22f },
        { -1764.76f, 1510.52f, 26.22f }, { -1766.97f, 1510.86f, 26.48f }, { -1768.27f, 1510.65f, 26.49f },
        { -1771.41f, 1510.14f, 25.17f }, { -1772.05f, 1510.03f, 25.00f }, { -1777.74f, 1510.53f, 23.01f } },
        { -1786.70f, 1516.66f, 20.35f } },
    { { -1733.66f, 1511.48f, 26.31f }, {
        { -1758.07f, 1512.02f, 26.22f }, { -1764.58f, 1513.54f, 26.22f },
        { -1766.50f, 1513.02f, 26.22f }, { -1766.98f, 1512.89f, 26.48f }, { -1768.28f, 1512.54f, 26.49f },
        { -1771.41f, 1511.70f, 25.17f }, { -1772.41f, 1511.43f, 24.91f }, { -1768.28f, 1511.40f, 26.49f },
        { -1766.98f, 1511.10f, 26.48f }, { -1764.40f, 1510.60f, 26.22f }, { -1748.03f, 1510.98f, 26.22f },
        { -1764.76f, 1510.52f, 26.22f }, { -1766.97f, 1510.86f, 26.48f }, { -1768.27f, 1510.65f, 26.49f },
        { -1771.41f, 1510.14f, 25.17f }, { -1772.05f, 1510.03f, 25.00f }, { -1777.74f, 1510.53f, 23.01f } },
        { -1786.70f, 1516.66f, 20.35f } },
    { { -1747.44f, 1517.14f, 26.91f }, {
        { -1748.09f, 1516.49f, 26.84f }, { -1749.48f, 1515.10f, 26.22f }, { -1758.07f, 1512.02f, 26.22f },
        { -1764.58f, 1513.54f, 26.22f }, { -1766.50f, 1513.02f, 26.22f }, { -1766.98f, 1512.89f, 26.48f },
        { -1768.28f, 1512.54f, 26.49f }, { -1771.41f, 1511.70f, 25.17f }, { -1772.41f, 1511.43f, 24.91f },
        { -1768.28f, 1511.40f, 26.49f }, { -1766.98f, 1511.10f, 26.48f }, { -1764.40f, 1510.60f, 26.22f },
        { -1748.03f, 1510.98f, 26.22f }, { -1764.76f, 1510.52f, 26.22f }, { -1766.97f, 1510.86f, 26.48f },
        { -1768.27f, 1510.65f, 26.49f }, { -1771.41f, 1510.14f, 25.17f }, { -1772.05f, 1510.03f, 25.00f },
        { -1777.74f, 1510.53f, 23.01f } }, { -1786.54f, 1512.07f, 19.78f } },
    { { -1745.14f, 1509.38f, 26.31f }, {
        { -1758.07f, 1512.02f, 26.22f }, { -1764.58f, 1513.54f, 26.22f },
        { -1766.50f, 1513.02f, 26.22f }, { -1766.98f, 1512.89f, 26.48f }, { -1768.28f, 1512.54f, 26.49f },
        { -1771.41f, 1511.70f, 25.17f }, { -1772.41f, 1511.43f, 24.91f }, { -1768.28f, 1511.40f, 26.49f },
        { -1766.98f, 1511.10f, 26.48f }, { -1764.40f, 1510.60f, 26.22f }, { -1748.26f, 1509.40f, 26.22f },
        { -1764.71f, 1508.85f, 26.22f }, { -1766.80f, 1508.10f, 26.49f }, { -1768.10f, 1508.30f, 26.49f },
        { -1771.78f, 1508.87f, 25.07f }, { -1777.45f, 1509.45f, 23.12f } }, { -1786.71f, 1508.75f, 19.78f } },
};

std::array<Position, 5> const afflictedGilneanOnlookers =
{ {
    { -1765.78f, 1476.90f, 23.83f },
    { -1760.65f, 1507.04f, 26.31f },
    { -1766.41f, 1513.14f, 26.31f },
    { -1755.75f, 1513.79f, 26.31f },
    { -1739.05f, 1513.16f, 26.31f },
} };

struct npc_afflicted_gilnean : public ScriptedAI
{
    npc_afflicted_gilnean(Creature* creature) : ScriptedAI(creature)
    {
        me->SetNoCallAssistance(true);

        Position const& home = me->GetHomePosition();
        for (AfflictedGilneanRoute const& route : afflictedGilneanRoutes)
            if (home.GetExactDist2d(&route.spawn) < 0.5f)
                _route = &route;

        for (Position const& onlooker : afflictedGilneanOnlookers)
            if (home.GetExactDist2d(&onlooker) < 0.5f)
                _onlooker = true;

        if (_onlooker)
            me->SetReactState(REACT_DEFENSIVE);
        else if (_route)
            Arrive(urand(0, 15000));
        else
            Arrive(urand(5200, 30000));
    }

    void JustRespawned() override
    {
        if (_onlooker)
            me->SetReactState(REACT_DEFENSIVE);
        else if (_route)
            Arrive(0);
        else
            Arrive(urand(5200, 7700));
    }

    void EnterCombat(Unit* /*who*/) override
    {
        // a player hitting a stander that is still waiting or a runner that has landed;
        // a runner on its way in finishes the route first
        if ((_state == STATE_WAIT && !_route) || _state == STATE_LANDED)
            Activate();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_route)
            me->DespawnOrUnsummon(RUNNER_CORPSE_MS, Seconds(RUNNER_RESPAWN_S));
        else
            me->DespawnOrUnsummon(STANDER_CORPSE_MS, Seconds(STANDER_RESPAWN_S));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state != STATE_ACTIVE && !_onlooker)
        {
            UpdateArrival(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    enum State
    {
        STATE_WAIT,     // a stander before its moment, a runner before its route
        STATE_RUN,
        STATE_LEAP,
        STATE_LANDED,
        STATE_ACTIVE
    };

    void Arrive(uint32 delay)
    {
        _state = STATE_WAIT;
        _timer = delay;
        _attackTimer = 0;
        me->SetReactState(_route ? REACT_PASSIVE : REACT_DEFENSIVE);
    }

    void UpdateArrival(uint32 diff)
    {
        if (_state != STATE_WAIT && _state != STATE_ACTIVE)
            _attackTimer = _attackTimer > diff ? _attackTimer - diff : 0;

        switch (_state)
        {
            case STATE_WAIT:
                if (_timer > diff)
                {
                    _timer -= diff;
                    break;
                }
                if (!_route)
                {
                    Activate();
                    break;
                }
                _attackTimer = RUNNER_ATTACK_MS;
                if (_route->run.empty())
                    Leap();
                else
                {
                    // MoveSplineInit::Launch overwrites the first point with the current position
                    Movement::PointsArray path;
                    path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                    path.insert(path.end(), _route->run.begin(), _route->run.end());
                    Movement::MoveSplineInit init(me);
                    init.MovebyPath(path);
                    init.SetVelocity(RUN_SPEED);
                    init.Launch();
                    _state = STATE_RUN;
                }
                break;
            case STATE_RUN:
                if (me->movespline->Finalized())
                    Leap();
                break;
            case STATE_LEAP:
                if (me->movespline->Finalized())
                {
                    me->SetHomePosition(me->GetPosition());
                    me->SetReactState(REACT_DEFENSIVE);
                    _state = STATE_LANDED;
                }
                break;
            case STATE_LANDED:
                if (!_attackTimer)
                    Activate();
                break;
            default:
                break;
        }
    }

    // 16 yd/s at default gravity: the apex follows from the flight time
    void Leap()
    {
        Position const& to = _route->landing;
        float flightTime = me->GetExactDist(&to) / LEAP_SPEED;
        me->HandleEmoteCommand(EMOTE_ONESHOT_READY_UNARMED);
        Movement::MoveSplineInit init(me);
        init.MoveTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false);
        init.SetParabolic(Movement::gravity * flightTime * flightTime / 8.0f, 0.0f);
        init.SetVelocity(LEAP_SPEED);
        init.Launch();
        _state = STATE_LEAP;
    }

    void Activate()
    {
        _state = STATE_ACTIVE;
        me->SetReactState(REACT_AGGRESSIVE);
        if (me->IsInCombat())
            return;

        Unit* target = me->FindNearestCreature(NPC_GILNEAS_CITY_GUARD_BRIDGE, 60.0f);
        if (Player* player = me->SelectNearestPlayer(target ? me->GetDistance(target) : 60.0f))
            if (me->IsValidAttackTarget(player))
                target = player;

        if (target)
            AttackStart(target);
    }

    static constexpr float RUN_SPEED = 8.0f;
    static constexpr float LEAP_SPEED = 16.0f;
    static constexpr uint32 RUNNER_ATTACK_MS = 11700;
    static constexpr uint32 RUNNER_CORPSE_MS = 14000;
    static constexpr uint32 RUNNER_RESPAWN_S = 1;
    static constexpr uint32 STANDER_CORPSE_MS = 17000;
    static constexpr uint32 STANDER_RESPAWN_S = 13;

    AfflictedGilneanRoute const* _route = nullptr;
    bool _onlooker = false;
    State _state = STATE_WAIT;
    uint32 _timer = 0;
    uint32 _attackTimer = 0;
};

// The guards never start a fight: they stand their posts (the template roots them), sword
// ready (their creature_addon), and hit back at whatever attacks them. None of them goes
// below 85 % health. The one at (-1790.66, 1515.19) yells one of three lines every
// 18-24 s.
Position const bridgeGuardYellerPost = { -1790.66f, 1515.19f, 19.87f };

struct npc_gilneas_bridge_guard : public ScriptedAI
{
    npc_gilneas_bridge_guard(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_DEFENSIVE);
        me->SetNoCallAssistance(true);
        _yeller = me->GetHomePosition().GetExactDist2d(&bridgeGuardYellerPost) < 0.5f;
        _yellTimer = urand(0, YELL_MAX_MS);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        uint64 floor = me->CountPctFromMaxHealth(HEALTH_FLOOR_PCT);
        uint64 room = me->GetHealth() > floor ? me->GetHealth() - floor : 0;
        damage = uint32(std::min<uint64>(damage, room));
    }

    void UpdateAI(uint32 diff) override
    {
        if (_yeller)
        {
            if (_yellTimer <= diff)
            {
                Talk(SAY_BRIDGE_GUARD);
                _yellTimer = urand(YELL_MIN_MS, YELL_MAX_MS);
            }
            else
                _yellTimer -= diff;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    static constexpr uint32 YELL_MIN_MS = 18000;
    static constexpr uint32 YELL_MAX_MS = 24000;
    static constexpr uint32 HEALTH_FLOOR_PCT = 85;

    bool _yeller = false;
    uint32 _yellTimer = 0;
};

/*######
## Quest 14212 - Sacrifices
######*/

// Crowley's Horse 35231 (67001, Crowley on seat 1) waits 2.3 s, leaps the first barricade,
// runs the court at 12.6 yd/s, leaps the second barricade 0.9 s after reaching it and ends
// on the cathedral steps. The 44428 from beside Tobias Mistmantle (82992) takes the rider
// round the east side of the court at 9 yd/s and back up the steps, as often as needed.
// Both leaps are 4 yd high. At the end the rider is set down; the core unsummons the horse
// when its owner leaves it and Crowley when he leaves the horse.
float const CROWLEYS_HORSE_RIDE_SPEED   = 12.6f;
float const CROWLEYS_HORSE_2_RIDE_SPEED = 9.0f;
float const CROWLEYS_HORSE_JUMP_APEX    = 4.0f;

Position const crowleysHorseJumpPos1 = { -1714.762f, 1673.160f, 20.492f };
Position const crowleysHorseJumpPos2 = { -1566.710f, 1708.040f, 20.485f };

enum CrowleysHorse
{
    NPC_CROWLEYS_HORSE          = 35231,
    NPC_CROWLEYS_HORSE_2        = 44428,

    SPELL_THROW_TORCH           = 67063,

    EVENT_HORSE_JUMP_1          = 1,
    EVENT_HORSE_PATH_1,
    EVENT_HORSE_JUMP_2,
    EVENT_HORSE_PATH_2,
    EVENT_HORSE_PATH_3,
    EVENT_HORSE_SET_DOWN
};

struct npc_crowleys_horse : public VehicleAI
{
    npc_crowleys_horse(Creature* creature) : VehicleAI(creature) { }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply || passenger->GetTypeId() != TYPEID_PLAYER || _stage != STAGE_WAIT)
            return;

        me->SetControlled(true, UNIT_STATE_ROOT);
        if (me->GetEntry() == NPC_CROWLEYS_HORSE_2)
            _events.ScheduleEvent(EVENT_HORSE_PATH_3, Milliseconds(1850));
        else
            _events.ScheduleEvent(EVENT_HORSE_JUMP_1, Milliseconds(2300));
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (_stage == STAGE_JUMP_1 && pointId == EVENT_JUMP)
            _events.ScheduleEvent(EVENT_HORSE_PATH_1, Milliseconds(900));
        else if (_stage == STAGE_PATH_1 && pointId == crowleysHorsePath1Size)
            _events.ScheduleEvent(EVENT_HORSE_JUMP_2, Milliseconds(870));
        else if (_stage == STAGE_JUMP_2 && pointId == EVENT_JUMP)
            _events.ScheduleEvent(EVENT_HORSE_PATH_2, Milliseconds(200));
        else if (_stage == STAGE_PATH_2 && pointId == crowleysHorsePath2Size)
            _events.ScheduleEvent(EVENT_HORSE_SET_DOWN, Milliseconds(100));
        else if (_stage == STAGE_PATH_3 && pointId == crowleysHorsePath3Size)
            _events.ScheduleEvent(EVENT_HORSE_SET_DOWN, Milliseconds(500));
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HORSE_JUMP_1:
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    _stage = STAGE_JUMP_1;
                    Jump(crowleysHorseJumpPos1, 16.4f);
                    break;
                case EVENT_HORSE_PATH_1:
                    _stage = STAGE_PATH_1;
                    Run(crowleysHorsePath1, crowleysHorsePath1Size, CROWLEYS_HORSE_RIDE_SPEED);
                    break;
                case EVENT_HORSE_JUMP_2:
                    _stage = STAGE_JUMP_2;
                    Jump(crowleysHorseJumpPos2, 18.0f);
                    break;
                case EVENT_HORSE_PATH_2:
                    _stage = STAGE_PATH_2;
                    Run(crowleysHorsePath2, crowleysHorsePath2Size, CROWLEYS_HORSE_RIDE_SPEED);
                    break;
                case EVENT_HORSE_PATH_3:
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    _stage = STAGE_PATH_3;
                    Run(crowleysHorsePath3, crowleysHorsePath3Size, CROWLEYS_HORSE_2_RIDE_SPEED);
                    break;
                case EVENT_HORSE_SET_DOWN:
                    SetDown();
                    break;
                default:
                    break;
            }
        }
    }

private:
    enum Stage
    {
        STAGE_WAIT,
        STAGE_JUMP_1,
        STAGE_PATH_1,
        STAGE_JUMP_2,
        STAGE_PATH_2,
        STAGE_PATH_3,
        STAGE_DONE
    };

    void Jump(Position const& pos, float speedXY)
    {
        me->GetMotionMaster()->MoveJump(pos, speedXY, std::sqrt(2.0f * Movement::gravity * CROWLEYS_HORSE_JUMP_APEX));
    }

    // The spline takes the run speed at launch.
    void Run(Position const* path, uint32 size, float speed)
    {
        me->SetSpeed(MOVE_RUN, speed);
        me->GetMotionMaster()->MoveSmoothPath(size, path, size);
    }

    // Whatever is after the horse or the rider gives up.
    void SetDown()
    {
        _stage = STAGE_DONE;
        me->SetControlled(true, UNIT_STATE_ROOT);

        std::vector<Unit*> attackers(me->getAttackers().begin(), me->getAttackers().end());
        if (Unit* rider = me->GetVehicleKit()->GetPassenger(0))
            attackers.insert(attackers.end(), rider->getAttackers().begin(), rider->getAttackers().end());

        for (Unit* attacker : attackers)
            if (Creature* creature = attacker->ToCreature())
                if (creature->IsAIEnabled && !creature->IsInEvadeMode())
                    creature->AI()->EnterEvadeMode();

        me->RemoveAurasDueToSpell(VEHICLE_SPELL_RIDE_HARDCODED);
        me->DespawnOrUnsummon(Seconds(3));
    }

    EventMap _events;
    Stage _stage = STAGE_WAIT;
};

/*######
## Bloodfang Stalker 35229, 51277 - Sacrifices 14212
######*/

// A stalker the torch lands on, or that a Crowley's Horse passes close to, runs after the
// horse and gives up 16 s after its last torch (or after it went for the horse, if no torch
// came). A 51277 is called up by the rider (spell_gen_throw_torch) and goes for the horse at
// once. Both enrage at 30 %.
//
// The corpse lies 5.7 s. DespawnOrUnsummon with a forced timer skips Corpse.Decay.NORMAL, so
// a stalker in the court is back 20-110 s after it dies.
uint32 const BLOODFANG_STALKER_CHASE_MS = 16200;
uint32 const BLOODFANG_STALKER_CORPSE_MS = 5700;

enum BloodfangStalker
{
    NPC_NORTHGATE_REBEL         = 36057
};

struct npc_bloodfang_stalker : public ScriptedAI
{
    npc_bloodfang_stalker(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* who) override
    {
        // Unit::Attack would pull every idle stalker within 10 yd onto the rebel as well.
        if (who && who->GetEntry() == NPC_NORTHGATE_REBEL)
            me->SetNoCallAssistance(true);

        ScriptedAI::AttackStart(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(BLOODFANG_STALKER_CORPSE_MS, Seconds(RespawnAfterCorpse()));
    }

    virtual uint32 RespawnAfterCorpse() const
    {
        return urand(15, 105);
    }

    void Reset() override
    {
        _enraged = false;
        _chaseTimer = 0;
    }

    void IsSummonedBy(Unit* summoner) override
    {
        if (Unit* horse = summoner->GetVehicleBase())
            if (IsCrowleysHorse(horse))
                ChaseHorse(horse);
    }

    void EnterCombat(Unit* who) override
    {
        if (IsCrowleysHorse(who))
            _chaseTimer = BLOODFANG_STALKER_CHASE_MS;
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_THROW_TORCH)
            return;

        Unit* horse = IsCrowleysHorse(caster) ? caster : caster->GetVehicleBase();
        if (IsCrowleysHorse(horse))
            ChaseHorse(horse);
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
        if (!UpdateVictim())
            return;

        if (_chaseTimer)
        {
            if (!IsCrowleysHorse(me->GetVictim()))
                _chaseTimer = 0;
            else if (_chaseTimer <= diff)
            {
                _chaseTimer = 0;
                EnterEvadeMode();
                return;
            }
            else
                _chaseTimer -= diff;
        }

        DoMeleeAttackIfReady();
    }

private:
    static bool IsCrowleysHorse(Unit const* unit)
    {
        return unit && (unit->GetEntry() == NPC_CROWLEYS_HORSE || unit->GetEntry() == NPC_CROWLEYS_HORSE_2);
    }

    void ChaseHorse(Unit* horse)
    {
        if (me->GetVictim() != horse)
            AttackStart(horse);
        _chaseTimer = BLOODFANG_STALKER_CHASE_MS;
    }

    bool _enraged = false;
    uint32 _chaseTimer = 0;
};

// The stalkers on these spawns (creature.ScriptName) go for the Northgate Rebel nearest their
// spawn point whenever they spawn: they run at 8 yd/s until 50 yd from it, then either leap onto
// it (24 yd/s, 10.5 yd apex) or sprint at 10.4 yd/s to 1 yd short, and attack on arrival. The
// rebels cannot be hurt, so a stalker fights until the rebels or a player kill it, and is back
// charging 3 s after its corpse goes. One that evades runs home into the pack and charges again.
//
// Home stays at the spawn. Creature::CanCreatureAttack drops a victim more than ThreatRadius
// (60 yd) + m_CombatDistance from home, and most spawns are further than that from their rebel,
// so the combat distance is raised while the stalker fights and put back when it resets. Raising
// it out of combat would widen its aggro reach as well.
float const BLOODFANG_STALKER_LEAP_RANGE  = 50.0f;
float const BLOODFANG_STALKER_LEAP_SPEED  = 24.0f;
float const BLOODFANG_STALKER_LEAP_APEX   = 10.47f;
float const BLOODFANG_STALKER_SPRINT      = 10.4f;
float const BLOODFANG_STALKER_REBEL_RANGE = 120.0f;
float const BLOODFANG_STALKER_ENGAGE_RANGE = 5.0f;
float const BLOODFANG_STALKER_LEASH_EXTRA  = 80.0f;

enum BloodfangStalkerCharger
{
    POINT_STALKER_APPROACH      = 1,
    POINT_STALKER_ARRIVE        = 2
};

struct npc_bloodfang_stalker_charger : public npc_bloodfang_stalker
{
    npc_bloodfang_stalker_charger(Creature* creature) : npc_bloodfang_stalker(creature)
    {
        _chargeTimer = urand(500, 5000);
    }

    void JustRespawned() override
    {
        _chargeTimer = 1;
        _legDone = 0;
    }

    void Reset() override
    {
        npc_bloodfang_stalker::Reset();
        me->m_CombatDistance = 0.0f;
        _legDone = 0;
    }

    void AttackStart(Unit* who) override
    {
        me->m_CombatDistance = BLOODFANG_STALKER_LEASH_EXTRA;
        npc_bloodfang_stalker::AttackStart(who);
    }

    void JustReachedHome() override
    {
        me->m_CombatDistance = 0.0f;
        _chargeTimer = urand(1000, 3000);
    }

    // the same guid comes back; right after the destroy the client slides the old model over
    uint32 RespawnAfterCorpse() const override
    {
        return 3;
    }

    // A knockback (the Rebel Cannon's shell) that cuts the leap short still informs, from inside
    // MotionMaster::Mutate with the controlled slot emptied, and entering combat there reads that
    // slot. The next leg or the attack waits for the next update.
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        if (id == POINT_STALKER_APPROACH || id == POINT_STALKER_ARRIVE)
            _legDone = id;
    }

    void UpdateAI(uint32 diff) override
    {
        if (uint32 leg = _legDone)
        {
            _legDone = 0;
            Creature* rebel = ObjectAccessor::GetCreature(*me, _rebelGUID);
            if (rebel && rebel->IsAlive())
            {
                if (leg == POINT_STALKER_APPROACH)
                    FinalLeg(rebel);
                else
                    AttackStart(rebel);
            }
        }

        if (_chargeTimer && !me->IsInCombat())
        {
            if (_chargeTimer <= diff)
            {
                _chargeTimer = 0;
                Charge();
            }
            else
                _chargeTimer -= diff;
        }

        npc_bloodfang_stalker::UpdateAI(diff);
    }

private:
    void Charge()
    {
        Creature* rebel = me->FindNearestCreature(NPC_NORTHGATE_REBEL, BLOODFANG_STALKER_REBEL_RANGE);
        if (!rebel)
            return;

        _rebelGUID = rebel->GetGUID();
        float dist = me->GetExactDist2d(rebel);
        if (dist <= BLOODFANG_STALKER_ENGAGE_RANGE)
        {
            AttackStart(rebel);
            return;
        }

        if (dist <= BLOODFANG_STALKER_LEAP_RANGE)
        {
            FinalLeg(rebel);
            return;
        }

        me->GetMotionMaster()->MovePoint(POINT_STALKER_APPROACH, PointFromRebel(rebel, BLOODFANG_STALKER_LEAP_RANGE));
    }

    void FinalLeg(Creature* rebel)
    {
        if (roll_chance_i(45))
        {
            // MoveJump takes the launch speed; the apex is speedZ^2 / 2g
            me->GetMotionMaster()->MoveJump(rebel->GetPosition(), BLOODFANG_STALKER_LEAP_SPEED,
                std::sqrt(2.0f * Movement::gravity * BLOODFANG_STALKER_LEAP_APEX), POINT_STALKER_ARRIVE);
            return;
        }

        Position pos = PointFromRebel(rebel, 1.0f);
        me->GetMotionMaster()->MoveCharge(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
            BLOODFANG_STALKER_SPRINT, POINT_STALKER_ARRIVE, true);
    }

    // the point on the line from the rebel to this stalker, dist yards out from the rebel
    Position PointFromRebel(Creature const* rebel, float dist) const
    {
        float angle = rebel->GetAngle(me);
        float x = rebel->GetPositionX() + dist * std::cos(angle);
        float y = rebel->GetPositionY() + dist * std::sin(angle);
        float z = rebel->GetPositionZ();
        me->UpdateAllowedPositionZ(x, y, z);
        return { x, y, z };
    }

    ObjectGuid _rebelGUID;
    uint32 _chargeTimer = 0;
    uint32 _legDone = 0;
};

/*######
## Northgate Rebel 36057 - By Blood and Ash 14218, 41015 - Last Stand 14222
######*/

// Rooted on the cathedral steps. A rebel takes up the nearest stalker within 30 yd that is
// already fighting (its own aggro reach would never lift the ones on the upper steps), cleaves
// in melee, shoots or multi-shots from range, and shouts now and then. The Last Stand rebels
// fight Frenzied Stalkers instead, shoot every 2-3 s, taunt in melee and use their own shout.
// They also take up an idle stalker within 16 yd: creature aggro only fires when one of the
// two moves, so a stalker standing beside a rooted rebel would otherwise wait for a player.
// They hold READY1H with the sword and READY_RIFLE with the gun; starting an attack clears
// the emote state, so it is set again with every weapon change.
float const NORTHGATE_REBEL_ASSIST_RANGE = 30.0f;
float const NORTHGATE_REBEL_LAST_STAND_REACH = 16.0f;

// 59146 has no visual in this client and 21390 uses the ranged slot, which draws no weapon
// for a creature; 6660 and 205765 fire the same shot and volley without either problem.
int32 const NORTHGATE_REBEL_SHOOT_DAMAGE = 666;
int32 const NORTHGATE_REBEL_MULTI_SHOT_DAMAGE = 87;

enum NorthgateRebel
{
    NPC_BLOODFANG_STALKER       = 35229,
    NPC_BLOODFANG_STALKER_SUMMON = 51277,
    NPC_NORTHGATE_REBEL_LAST_STAND = 41015,
    NPC_FRENZIED_STALKER        = 35627,

    SPELL_REBEL_CLEAVE          = 15496,
    SPELL_REBEL_DEMO_SHOUT      = 61044,
    SPELL_REBEL_SHOOT           = 6660,
    SPELL_REBEL_MULTI_SHOT      = 205765,
    SPELL_REBEL_TAUNT           = 37548,
    SPELL_REBEL_LAST_STAND_SHOUT = 16244,

    EVENT_REBEL_CLEAVE          = 1,
    EVENT_REBEL_SHOUT,
    EVENT_REBEL_RANGED,
    EVENT_REBEL_TAUNT
};

struct npc_northgate_rebel : public ScriptedAI
{
    npc_northgate_rebel(Creature* creature) : ScriptedAI(creature),
        _lastStand(creature->GetEntry() == NPC_NORTHGATE_REBEL_LAST_STAND) { }

    void Reset() override
    {
        _events.Reset();
        _scanTimer = urand(1000, 2000);
        SetRanged(false);
    }

    // The gun is only drawn for a shot if it is already in hand and the rebel is not holding
    // a melee attack, so a stalker out of reach gets the gun and no melee claim.
    void AttackStart(Unit* who) override
    {
        if (!who)
            return;

        bool ranged = !me->IsWithinMeleeRange(who);
        if (ranged && me->HasUnitState(UNIT_STATE_MELEE_ATTACKING) && me->GetVictim() && me->GetVictim() != who)
            me->SendMeleeAttackStop(me->GetVictim());

        if (me->Attack(who, !ranged))
            me->GetMotionMaster()->MoveChase(who);

        SetRanged(ranged);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_REBEL_CLEAVE, Seconds(2));
        _events.ScheduleEvent(EVENT_REBEL_RANGED, Seconds(1), Seconds(3));
        if (_lastStand)
        {
            _events.ScheduleEvent(EVENT_REBEL_SHOUT, Seconds(10), Seconds(20));
            _events.ScheduleEvent(EVENT_REBEL_TAUNT, Seconds(3), Seconds(10));
        }
        else
            _events.ScheduleEvent(EVENT_REBEL_SHOUT, Seconds(3), Seconds(10));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (_scanTimer <= diff)
            {
                _scanTimer = urand(1000, 2000);
                if (Unit* stalker = FindStalker())
                    AttackStart(stalker);
            }
            else
                _scanTimer -= diff;
            return;
        }

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        bool ranged = !me->IsWithinMeleeRange(me->GetVictim());
        if (ranged != _ranged)
        {
            me->Attack(me->GetVictim(), !ranged);
            SetRanged(ranged);
        }

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_REBEL_CLEAVE:
                    if (me->IsWithinMeleeRange(me->GetVictim()))
                    {
                        DoCastVictim(SPELL_REBEL_CLEAVE);
                        _events.Repeat(Seconds(2), Seconds(10));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_REBEL_SHOUT:
                    if (_lastStand)
                    {
                        DoCastSelf(SPELL_REBEL_LAST_STAND_SHOUT);
                        _events.Repeat(Seconds(15), Seconds(50));
                    }
                    else
                    {
                        DoCastSelf(SPELL_REBEL_DEMO_SHOUT);
                        _events.Repeat(Seconds(15), Seconds(30));
                    }
                    break;
                case EVENT_REBEL_TAUNT:
                    if (me->IsWithinMeleeRange(me->GetVictim()))
                    {
                        DoCastVictim(SPELL_REBEL_TAUNT);
                        _events.Repeat(Seconds(10), Seconds(25));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                case EVENT_REBEL_RANGED:
                    if (!me->IsWithinMeleeRange(me->GetVictim()) && me->IsWithinCombatRange(me->GetVictim(), NORTHGATE_REBEL_ASSIST_RANGE))
                    {
                        if (_lastStand)
                        {
                            DoCastVictim(SPELL_REBEL_SHOOT);
                            _events.Repeat(Milliseconds(2100), Milliseconds(2800));
                            break;
                        }

                        if (roll_chance_i(50))
                            me->CastCustomSpell(me->GetVictim(), SPELL_REBEL_SHOOT, &NORTHGATE_REBEL_SHOOT_DAMAGE, nullptr, nullptr, false);
                        else
                            me->CastCustomSpell(me->GetVictim(), SPELL_REBEL_MULTI_SHOT, &NORTHGATE_REBEL_MULTI_SHOT_DAMAGE, nullptr, nullptr, false);
                        _events.Repeat(Seconds(3), Milliseconds(7500));
                    }
                    else
                        _events.Repeat(Seconds(1));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void SetRanged(bool ranged)
    {
        _ranged = ranged;
        me->SetSheath(ranged ? SHEATH_STATE_RANGED : SHEATH_STATE_MELEE);
        if (_lastStand)
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, ranged ? EMOTE_STATE_READY_RIFLE : EMOTE_STATE_READY1H);
    }

    Unit* FindStalker() const
    {
        std::list<Creature*> stalkers;
        if (_lastStand)
            me->GetCreatureListWithEntryInGrid(stalkers, NPC_FRENZIED_STALKER, NORTHGATE_REBEL_ASSIST_RANGE);
        else
        {
            me->GetCreatureListWithEntryInGrid(stalkers, NPC_BLOODFANG_STALKER, NORTHGATE_REBEL_ASSIST_RANGE);
            me->GetCreatureListWithEntryInGrid(stalkers, NPC_BLOODFANG_STALKER_SUMMON, NORTHGATE_REBEL_ASSIST_RANGE);
        }

        Creature* nearest = nullptr;
        for (Creature* stalker : stalkers)
        {
            if (!stalker->IsAlive() || !me->IsWithinLOSInMap(stalker))
                continue;
            if (!stalker->IsInCombat() && !(_lastStand && me->IsWithinDistInMap(stalker, NORTHGATE_REBEL_LAST_STAND_REACH)))
                continue;
            if (!nearest || me->GetDistance(stalker) < me->GetDistance(nearest))
                nearest = stalker;
        }
        return nearest;
    }

    EventMap _events;
    uint32 _scanTimer = 0;
    bool _ranged = false;
    bool const _lastStand;
};

/*######
## Frenzied Stalker 35627 - Last Stand 14222
######*/

// The corpse lies 5.7 s and the stalker is back 18-30 s after it goes. One that takes on a
// rebel does not pull the idle ones in with it.
struct npc_frenzied_stalker : public ScriptedAI
{
    npc_frenzied_stalker(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* who) override
    {
        if (who && who->GetEntry() == NPC_NORTHGATE_REBEL_LAST_STAND)
            me->SetNoCallAssistance(true);

        ScriptedAI::AttackStart(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(BLOODFANG_STALKER_CORPSE_MS, Seconds(urand(18, 30)));
    }
};

// 94741 Summon Bloodfang Stalker, forced on the rider by a torched 35229 (94742): the stalker
// comes up anywhere within the effect radius (50 yd) of the rider, not at the rider's side.
class spell_gilneas_summon_bloodfang_stalker : public SpellScript
{
    PrepareSpellScript(spell_gilneas_summon_bloodfang_stalker);

    void SetDest(SpellDestination& dest)
    {
        Unit* caster = GetCaster();
        Position pos = caster->GetPosition();
        caster->MovePositionToFirstCollision(pos, GetEffectInfo(EFFECT_0)->CalcRadius(caster), frand(0.0f, 2.0f * float(M_PI)));
        dest.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_gilneas_summon_bloodfang_stalker::SetDest, EFFECT_0, TARGET_DEST_CASTER_SUMMON);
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

/*######
## Duskhaven stockade — Krennan 36331, Godfrey 36330, Genn 36332
######*/

// Last Stand's reward puts the player in the stockade under 68630 (the teleport, with the
// stun and invisibility of 68631 linked to it); Last Chance at Humanity's reward spell 68639
// takes it away. 5.1 s after the lock goes on -- or after the Last Stand movie, if it is
// still playing then -- Krennan appears beside the player and steps up to the bars, Godfrey
// walks in from the gate 11.8 s after him and Genn 8.5 s after Godfrey. Each speaks on
// arriving, and Genn takes the quest once his second line is done. The three belong to the
// player and nobody else sees them; they go when the player leaves, loses the lock or hands
// the quest in, and a player who logs back in still locked gets the scene again.
//
// 68630 triggers 69123 as well, but at the cast the teleport has not landed, and 69123 and
// the two summon spells after it find their spot through a trigger 0 yd from the caster.
// The three are summoned here instead, at those triggers' positions.
enum DuskhavenStockade
{
    QUEST_LAST_CHANCE_AT_HUMANITY   = 14375,

    SPELL_CURSE_OF_THE_WORGEN_LOCK  = 68630,
    SPELL_STOCKADE_SUMMON_KRENNAN   = 69123,
    SPELL_STOCKADE_SUMMON_GODFREY   = 68632,
    SPELL_STOCKADE_SUMMON_GREYMANE  = 68634,
    SPELL_LAST_STAND_COMPLETE       = 72799,

    MOVIE_LAST_STAND                = 21,

    NPC_STOCKADE_GODFREY            = 36330,
    NPC_STOCKADE_KRENNAN            = 36331,
    NPC_STOCKADE_GREYMANE           = 36332,

    POINT_STOCKADE_ARRIVE           = 1,

    EVENT_STOCKADE_CHECK_PLAYER     = 1,
    EVENT_STOCKADE_WALK,
    EVENT_STOCKADE_TALK,
    EVENT_STOCKADE_SUMMON_NEXT,
    EVENT_STOCKADE_SECOND_LINE,
    EVENT_STOCKADE_TURN
};

Position const StockadeCellPos     = { -1818.40f, 2294.25f, 42.21f };
Position const StockadeKrennanPos  = { -1815.90f, 2283.85f, 42.49f, 2.478f };
Position const StockadeKrennanStop = { -1819.53f, 2291.25f, 42.18f };
Position const StockadeGodfreyPos  = { -1844.04f, 2289.63f, 42.49f, 0.241f };
Position const StockadeGodfreyStop = { -1821.92f, 2295.05f, 42.10f };
Position const StockadeGreymanePos = { -1846.71f, 2288.75f, 42.49f, 0.149f };
Position const StockadeGreymaneStop = { -1821.09f, 2292.60f, 42.10f };

Milliseconds const StockadeSceneDelay = 5100ms;
float const StockadeGreymaneLineFacing = 1.326f;
float const StockadeGreymaneEndFacing = 5.498f;

static void SummonStockadeFigure(Player* player, uint32 entry, uint32 spellId, Position const& pos)
{
    if (TempSummon* summon = player->SummonCreature(entry, pos))
        summon->SetUInt32Value(UNIT_CREATED_BY_SPELL, spellId);
}

static void StartStockadeScene(Player* player)
{
    if (!player->IsInWorld() || player->GetMovie() || !player->HasAura(SPELL_CURSE_OF_THE_WORGEN_LOCK)
        || player->GetQuestRewardStatus(QUEST_LAST_CHANCE_AT_HUMANITY) || player->GetDistance(StockadeCellPos) > 20.0f)
        return;

    std::list<Creature*> krennans;
    player->GetCreatureListWithEntryInGrid(krennans, NPC_STOCKADE_KRENNAN, 60.0f);
    for (Creature* krennan : krennans)
        if (TempSummon* summon = krennan->ToTempSummon())
            if (summon->GetSummonerGUID() == player->GetGUID())
                return;

    SummonStockadeFigure(player, NPC_STOCKADE_KRENNAN, SPELL_STOCKADE_SUMMON_KRENNAN, StockadeKrennanPos);
}

class StockadeSceneEvent : public BasicEvent
{
public:
    explicit StockadeSceneEvent(Player* player) : _player(player) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        StartStockadeScene(_player);
        return true;
    }

private:
    Player* _player;
};

static void ScheduleStockadeScene(Player* player)
{
    player->m_Events.AddEvent(new StockadeSceneEvent(player), player->m_Events.CalculateTime(StockadeSceneDelay.count()));
}

// A summoned figure's own concerns: private to its summoner from the first create, and
// gone once the player it plays for is. A permanent spawn of the entry is left as it was.
struct npc_duskhaven_stockade_figure : public ScriptedAI
{
    npc_duskhaven_stockade_figure(Creature* creature) : ScriptedAI(creature)
    {
        // Through the Creature*: TempSummon's copy of the flag is never read. The AI is
        // built inside AddToWorld, before the first create goes out.
        if (me->IsSummon())
            me->SetVisibleBySummonerOnly(true);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        _playerGUID = summoner->GetGUID();
        _events.ScheduleEvent(EVENT_STOCKADE_CHECK_PLAYER, 1s);
        OnSummoned();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_STOCKADE_ARRIVE)
            _arrived = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_playerGUID)
        {
            ScriptedAI::UpdateAI(diff);
            return;
        }

        Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID);

        if (_arrived)
        {
            _arrived = false;
            OnArrived(player);
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_STOCKADE_CHECK_PLAYER)
            {
                OnEvent(eventId, player);
                continue;
            }

            if (!player || !player->HasAura(SPELL_CURSE_OF_THE_WORGEN_LOCK)
                || player->GetQuestRewardStatus(QUEST_LAST_CHANCE_AT_HUMANITY) || !me->IsWithinDistInMap(player, 100.0f))
            {
                me->DespawnOrUnsummon();
                return;
            }
            _events.ScheduleEvent(EVENT_STOCKADE_CHECK_PLAYER, 1s);
        }
    }

protected:
    virtual void OnSummoned() { }
    virtual void OnArrived(Player* /*player*/) { }
    virtual void OnEvent(uint32 /*eventId*/, Player* /*player*/) { }

    void WalkTo(Position const& pos, float speedRate)
    {
        me->SetWalk(true);
        me->SetSpeedRate(MOVE_WALK, speedRate);
        me->GetMotionMaster()->MovePoint(POINT_STOCKADE_ARRIVE, pos);
    }

    EventMap _events;
    ObjectGuid _playerGUID;
    bool _arrived = false;
};

// 3 yd/s up to the bars, "I am not giving up on you" 6.9 s after appearing.
struct npc_stockade_krennan_aranas : public npc_duskhaven_stockade_figure
{
    npc_stockade_krennan_aranas(Creature* creature) : npc_duskhaven_stockade_figure(creature) { }

    void OnSummoned() override
    {
        _events.ScheduleEvent(EVENT_STOCKADE_WALK, 2040ms);
        _events.ScheduleEvent(EVENT_STOCKADE_TALK, 6920ms);
        _events.ScheduleEvent(EVENT_STOCKADE_SUMMON_NEXT, 11765ms);
    }

    void OnEvent(uint32 eventId, Player* player) override
    {
        switch (eventId)
        {
            case EVENT_STOCKADE_WALK:
                WalkTo(StockadeKrennanStop, 1.2f);
                break;
            case EVENT_STOCKADE_TALK:
                Talk(0, player);
                break;
            case EVENT_STOCKADE_SUMMON_NEXT:
                if (player)
                    SummonStockadeFigure(player, NPC_STOCKADE_GODFREY, SPELL_STOCKADE_SUMMON_GODFREY, StockadeGodfreyPos);
                break;
            default:
                break;
        }
    }
};

// Walks in from the gate and faces the player to speak.
struct npc_stockade_lord_godfrey : public npc_duskhaven_stockade_figure
{
    npc_stockade_lord_godfrey(Creature* creature) : npc_duskhaven_stockade_figure(creature) { }

    void OnSummoned() override
    {
        WalkTo(StockadeGodfreyStop, 1.0f);
        _events.ScheduleEvent(EVENT_STOCKADE_SUMMON_NEXT, 8490ms);
    }

    void OnArrived(Player* player) override
    {
        if (player)
            me->SetFacingToObject(player);
        Talk(0, player);
    }

    void OnEvent(uint32 eventId, Player* player) override
    {
        if (eventId == EVENT_STOCKADE_SUMMON_NEXT && player)
            SummonStockadeFigure(player, NPC_STOCKADE_GREYMANE, SPELL_STOCKADE_SUMMON_GREYMANE, StockadeGreymanePos);
    }
};

// Walks in behind Godfrey at 3 yd/s and gives his two lines 9.3 s apart; 3.6 s after the
// second he turns to Krennan and only then offers Last Chance at Humanity.
struct npc_stockade_genn_greymane : public npc_duskhaven_stockade_figure
{
    npc_stockade_genn_greymane(Creature* creature) : npc_duskhaven_stockade_figure(creature)
    {
        if (me->IsSummon())
            me->SetUInt64Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
    }

    void OnSummoned() override
    {
        WalkTo(StockadeGreymaneStop, 1.2f);
    }

    void OnArrived(Player* player) override
    {
        me->SetFacingTo(StockadeGreymaneLineFacing);
        Talk(0, player);
        _events.ScheduleEvent(EVENT_STOCKADE_SECOND_LINE, 9310ms);
    }

    void OnEvent(uint32 eventId, Player* player) override
    {
        switch (eventId)
        {
            case EVENT_STOCKADE_SECOND_LINE:
                Talk(1, player);
                _events.ScheduleEvent(EVENT_STOCKADE_TURN, 3640ms);
                break;
            case EVENT_STOCKADE_TURN:
                me->SetFacingTo(StockadeGreymaneEndFacing);
                me->SetUInt64Value(UNIT_NPC_FLAGS, me->GetCreatureTemplate()->npcflag);
                if (player)
                    player->SendQuestGiverStatusMultiple();
                break;
            default:
                break;
        }
    }
};

class spell_gilneas_curse_of_the_worgen_lock : public SpellScript
{
    PrepareSpellScript(spell_gilneas_curse_of_the_worgen_lock);

    void PreventKrennan(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_gilneas_curse_of_the_worgen_lock::PreventKrennan, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_gilneas_curse_of_the_worgen_lock::PreventKrennan, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// Applied at the reward and again from the saved auras at login.
class spell_gilneas_curse_of_the_worgen_lock_aura : public AuraScript
{
    PrepareAuraScript(spell_gilneas_curse_of_the_worgen_lock_aura);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Player* player = GetTarget()->ToPlayer())
            ScheduleStockadeScene(player);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_gilneas_curse_of_the_worgen_lock_aura::HandleApply, EFFECT_1, SPELL_AURA_LINKED, AURA_EFFECT_HANDLE_REAL);
    }
};

// Last Chance at Humanity's reward spell: its script effect names the lock to lift (68630,
// which takes 68631 with it); the other two effects are the intro completion and the step
// out of the cell.
class spell_gilneas_forcecast_worgen_intro_completion : public SpellScript
{
    PrepareSpellScript(spell_gilneas_forcecast_worgen_intro_completion);

    void RemoveLock(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(uint32(GetEffectValue()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gilneas_forcecast_worgen_intro_completion::RemoveLock, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// The end of the Last Stand movie puts the player back on the stockade spot (72799 carries
// the teleport) and starts the scene if the movie held it back.
class player_duskhaven_stockade : public PlayerScript
{
public:
    player_duskhaven_stockade() : PlayerScript("player_duskhaven_stockade") { }

    void OnMovieComplete(Player* player, uint32 movieId) override
    {
        if (movieId != MOVIE_LAST_STAND || !player->HasAura(SPELL_CURSE_OF_THE_WORGEN_LOCK))
            return;

        player->CastSpell(player, SPELL_LAST_STAND_COMPLETE, true);
        ScheduleStockadeScene(player);
    }
};

void AddSC_gilneas_c1()
{
    RegisterCreatureAI(npc_prince_liam_greymane_merchant_square);
    RegisterCreatureAI(npc_panicked_citizen_runner);
    RegisterCreatureAI(npc_shadowy_figure);
    RegisterCreatureAI(npc_rampaging_worgen);
    RegisterCreatureAI(npc_frightened_citizen);
    RegisterCreatureAI(npc_rampaging_worgen_evacuation);
    RegisterCreatureAI(npc_prison_roof_worgen);
    RegisterAuraScript(spell_gilneas_prison_periodic);
    new npc_josiah_avery();
    RegisterCreatureAI(npc_bloodfang_ripper);
    RegisterSpellScript(spell_gilneas_summon_gilnean_mastiff);
    new npc_greymanes_horse();
    RegisterCreatureAI(npc_gilneas_commandeered_cannon);
    RegisterCreatureAI(npc_bloodfang_ripper_cannon_fodder);
    RegisterCreatureAI(npc_afflicted_gilnean);
    RegisterCreatureAI(npc_gilneas_bridge_guard);
    RegisterCreatureAI(npc_crowleys_horse);
    RegisterCreatureAI(npc_bloodfang_stalker);
    RegisterCreatureAI(npc_bloodfang_stalker_charger);
    RegisterCreatureAI(npc_northgate_rebel);
    RegisterCreatureAI(npc_frenzied_stalker);
    RegisterSpellScript(spell_gilneas_summon_bloodfang_stalker);
    RegisterCreatureAI(npc_gilnean_crow);
    RegisterCreatureAI(npc_stockade_krennan_aranas);
    RegisterCreatureAI(npc_stockade_lord_godfrey);
    RegisterCreatureAI(npc_stockade_genn_greymane);
    RegisterSpellAndAuraScriptPair(spell_gilneas_curse_of_the_worgen_lock, spell_gilneas_curse_of_the_worgen_lock_aura);
    new player_duskhaven_stockade();
    RegisterSpellScript(spell_gilneas_forcecast_worgen_intro_completion);
}
