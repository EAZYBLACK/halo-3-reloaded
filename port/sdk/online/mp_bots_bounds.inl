// In bounds and out of bounds: what the game itself knows about the edge of a map, asked of any point.
// (Part of mp_bots.cpp, which includes this file. It is not compiled on its own.)
//
// A map's makers mark its edge in two ways that nothing shows on screen:
//   - kill zones: boxes where anyone who enters dies (under the map, over the cliff, behind the scenery)
//   - soft barriers (the level's "soft ceilings"): one-sided surfaces with nothing to see. In front of one, even
//     touching it, nothing happens; a player or a vehicle whose middle has passed through to the back of it is
//     pushed out again, harder the further in (object_update_soft_ceiling). Rays pass straight through them, so
//     the bots' map of the level, which is grown by ray, cannot find them on its own. Some hold back only people
//     on foot, or only vehicles.
// The bots ask both: no waypoint is put at such a place and no link is taken across one, a map remembered from
// before this was asked is gone over once and has such waypoints taken out, and nothing a bot sets off for
// (a vehicle, a seat) is somewhere like that.
//
// The third thing that keeps a player in is ordinary geometry: a fence, a wall, a drop. The waypoint map already
// stops at those. So the other half of "is it in bounds" is "can a player walk there from the map": nav_can_walk_to,
// below, which follows the ground from the nearest waypoints as the map's own link test does.

// How far behind a soft barrier the game still feels it: one world unit for a person, three for a vehicle (the
// game's own figures). A line is asked about in steps no longer than this, so it cannot step over a barrier.
static const float k_bot_barrier_reach_foot = 1.0f;
static const float k_bot_barrier_reach_vehicle = 3.0f;

static long g_bounds_scenario;
static bool g_bounds_any_kill;    // this map has kill zones
static int g_bounds_cursor;       // going over a remembered map: the next waypoint to look at
static bool g_bounds_checked;     // ... and it has all been looked at
static int g_bounds_removed, g_bounds_cut;

static bool bot_in_kill_zone(const real_point3d &p)
{
    const scenario *sc = global_scenario;
    if (!sc)
        return false;
    long n = sc->kill_trigger_volume_indices.count;
    const short *idx = (const short *)sc->kill_trigger_volume_indices.address;
    if (n <= 0 || !idx)
        return false;
    if (n > 64)
        n = 64;
    for (long i = 0; i < n; i++) {
        if (idx[i] != -1 && scenario_trigger_volume_test_point(idx[i], &p))
            return true;
    }
    return false;
}

static bool bot_at_soft_barrier(const real_point3d &feet, bool vehicle)
{
    static objects_soft_ceiling_results results;
    unsigned long mask = 0;
    real_point3d p = { feet.x, feet.y, feet.z + 0.4f };
    // (0: a person, 1: a vehicle. The sixth and seventh arguments are where the thing is and where its middle is;
    // "on the ground" brings in the surfaces marked for sliding off. Bit 1 of the mask: a surface that kills.)
    scenario_soft_ceilings_query_triangles_in_sphere(&results, &mask, vehicle ? 1 : 0, false, 0.5f, &p, &p, true,
        vehicle ? k_bot_barrier_reach_vehicle : k_bot_barrier_reach_foot);
    if ((mask & 2ul) != 0)
        return true;
    // Behind one of them: on the back of its plane, and squarely behind its face (not merely level with it, off
    // to one side of where it ends).
    long n = results.contact_point_count;
    if (n > 256)
        n = 256;
    for (long i = 0; i < n; i++) {
        const objects_soft_ceiling_hit &hit = results.contact_points[i];
        if (hit.plane_distance < -0.02f && hit.distance <= -hit.plane_distance * 1.25f + 0.1f)
            return true;
    }
    return false;
}

// Is this spot (given at foot height) outside where the map's makers let that kind of thing go?
static bool bot_out_of_bounds(const real_point3d &feet, bool vehicle = false)
{
    real_point3d waist = { feet.x, feet.y, feet.z + 0.4f };
    if (bot_in_kill_zone(waist))
        return true;
    return bot_at_soft_barrier(feet, vehicle);
}

// Does the straight line between two spots leave the map on the way?
static bool bot_line_out_of_bounds(const real_point3d &a, const real_point3d &b, bool vehicle = false)
{
    float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    float reach = vehicle ? k_bot_barrier_reach_vehicle : k_bot_barrier_reach_foot;
    int steps = (int)(len / reach) + 1;
    if (steps > 128)
        steps = 128;
    for (int i = 0; i <= steps; i++) {
        float f = (float)i / (float)steps;
        real_point3d p = { a.x + dx * f, a.y + dy * f, a.z + dz * f };
        if (bot_out_of_bounds(p, vehicle))
            return true;
    }
    return false;
}
