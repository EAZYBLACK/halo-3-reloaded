// Part of mp_bots.cpp: is there ground that way, and jumping onto it. (Steps of a bot's turn: mp_bots_now.inl.)

// How far below the bot's feet the ground is at a point that way: 0 when something solid is in the way before
// it, 99 when there is none within max_drop.
float s_bot_now::drop_toward(float world_yaw, float dist, float max_drop)
{
    real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.62f };
    real_vector3d out = { cosf(world_yaw) * dist, sinf(world_yaw) * dist, 0.0f };
    if (bot_ray_solid(chest, out, me->unit_index, 0))
        return 0.0f;
    real_point3d ahead = { chest.x + out.i, chest.y + out.j, chest.z };
    real_vector3d down = { 0.0f, 0.0f, -(max_drop + 0.62f) };
    float t = 1.0f, level = 1.0f;
    if (!bot_ray_solid(ahead, down, me->unit_index, &t, &level)) {
        // Nothing under that point. Look again a hand's breadth further on and to one side before calling it
        // a drop: a ray can slip through the hairline seam between two pieces of floor.
        real_point3d again = { ahead.x + cosf(world_yaw) * 0.09f - sinf(world_yaw) * 0.06f,
            ahead.y + sinf(world_yaw) * 0.09f + cosf(world_yaw) * 0.06f, ahead.z };
        if (!bot_ray_solid(again, down, me->unit_index, &t, &level))
            return 99.0f;
    }
    if (chest.z - t * (max_drop + 0.62f) < floor_bottom_here)
        return 99.0f; // something solid, but under the bottom of the map
    // Downhill and too steep to stand on: a slide, not a floor. What counts is where it ends: on level ground a
    // little further on and further down (the banked foot of a wall, the side of a ramp), or nowhere (the rim
    // round the outside of a map).
    if (level < k_bot_steep && t * (max_drop + 0.62f) - 0.62f > 0.25f) {
        static const float k_slide[4] = { 0.25f, 0.6f, 1.0f, 1.5f };
        real_vector3d deep = { 0.0f, 0.0f, -(max_drop + 0.62f + 1.5f) };
        for (int k = 0; k < 4; k++) {
            real_point3d further = { ahead.x + cosf(world_yaw) * k_slide[k], ahead.y + sinf(world_yaw) * k_slide[k],
                ahead.z };
            float t2 = 1.0f, level2 = 1.0f;
            if (!bot_ray_solid(further, deep, me->unit_index, &t2, &level2))
                return 99.0f;
            float fall = t2 * (max_drop + 0.62f + 1.5f);
            if (chest.z - fall < floor_bottom_here)
                return 99.0f;
            if (level2 >= k_bot_steep)
                return fall - 0.62f;
        }
        return 99.0f;
    }
    return t * (max_drop + 0.62f) - 0.62f;
}

bool s_bot_now::ground_toward(float world_yaw, float dist, float max_drop)
{
    return drop_toward(world_yaw, dist, max_drop) < 90.0f;
}

// Is there ground to come down on, a running jump's length that way? (A jump at a run carries three strides and
// more.) Ground all the way along, and where it lands somewhere players walk.
bool s_bot_now::jump_lands(float going, int *dbg)
{
    if (!ground_toward(going, 1.0f, 1.2f) || !ground_toward(going, 1.5f, 1.2f))
        return false;
    float far_drop = drop_toward(going, 2.0f, 1.2f);
    if (far_drop > 90.0f)
        return false;
    float past_drop = drop_toward(going, 2.6f, 2.0f);
    if (past_drop > 90.0f || !ground_toward(going, 3.2f, 2.0f))
        return false;
    if (dbg) {
        dbg[2] = (int)(-far_drop * 100.0f);
        dbg[3] = (int)(-past_drop * 100.0f);
    }
    real_point3d land = { my_pos.x + cosf(going) * 2.0f, my_pos.y + sinf(going) * 2.0f, my_pos.z - far_drop };
    return nav_floor_known(land);
}

// Every jump goes through here so it is logged with its reason. Except when jumping up onto something, a bot
// does not jump unless there is ground where the jump will carry it: no leaping off the edge of the map.
void s_bot_now::do_jump(int reason, long cooldown, bool forced)
{
    if (!forced && !on_ground && !in_vehicle)
        return; // already in the air
    // Leave a planned running start intact. Emergency evasion still wins.
    if (!forced && has_tx_exec && brain.leap_kind == _nav_special_gap && tx_exec.in_takeoff_zone &&
        (reason == _bot_jump_idle || reason == _bot_jump_close_fight || reason == _bot_jump_evade))
        return;
    int dbg_land[6] = { 9999, 9999, 9999, 9999, 9999, 9999 }; // sim only: what it found where it will come down
    bool plain_jump = (reason != _bot_jump_vault && reason != _bot_jump_ledge && reason != _bot_jump_bump);
    // A jump carries the bot the way it is already running, whichever way it has just decided to go: that way
    // has to have somewhere to land too.
    if (!forced && plain_jump) {
        float run = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
        if (run > 0.03f && run < 0.5f && !jump_lands(atan2f(moved_vec.j, moved_vec.i), 0))
            return;
    }
    if (!forced && (fabsf(move_fwd) > 0.1f || fabsf(move_left) > 0.1f)) {
        float going = brain.yaw + atan2f(move_left, move_fwd);
        if (plain_jump) {
            if (!jump_lands(going, dbg_land))
                return;
        } else {
            // Jumping up onto or over something: there has to be a top to land on or ground beyond it (a
            // railing at the edge of the map has neither).
            // Checked at four points along the jump, so that the top of the railing itself, or a beam beyond
            // it, is not taken for somewhere to land.
            // (The far two may be a drop the bot can survive, so a ledge with lower ground behind it can
            // still be jumped onto.)
            // (And all four when the leg of the route being walked goes down: over a railing and off a ledge.)
            bool leg_down = (brain.route_step_node >= 0 && brain.route_step_node < g_nav.count &&
                g_nav.nodes[brain.route_step_node].pos.z < my_pos.z - 1.0f);
            // (A jump that comes down on lower ground carries further: two more points for that.)
            static const float k_landing[6] = { 1.0f, 1.5f, 2.0f, 2.6f, 3.2f, 3.8f };
            bool lands_low = false;
            for (int k = 0; k < 6; k++) {
                if (k >= 4 && !lands_low)
                    break;
                float dist = k_landing[k];
                real_point3d over = { my_pos.x + cosf(going) * dist, my_pos.y + sinf(going) * dist, my_pos.z + 1.25f };
                real_vector3d down = { 0.0f, 0.0f, (k < 2 && !leg_down) ? -2.85f : -4.85f };
                // Something solid at the top of the jump before that point (the next step up, a wall): the
                // bot is not going to sail past it, so what is beyond does not matter.
                real_point3d apex = { my_pos.x, my_pos.y, my_pos.z + 1.25f };
                real_vector3d reach_ray = { over.x - apex.x, over.y - apex.y, 0.0f };
                if (bot_ray_solid(apex, reach_ray, me->unit_index, 0)) {
                    // (Hopping over something low, that has to be past the far side of it: a beam overhead
                    // this side of where the bot comes down tells it nothing about what is there.)
                    if (reason != _bot_jump_ledge && k < 2)
                        return;
                    dbg_land[k] = 8888;
                    break;
                }
                float tl = 1.0f, land_level = 1.0f;
                if (!bot_ray_solid(over, down, me->unit_index, &tl, &land_level))
                    return;
                if (k >= 1 && land_level < k_bot_steep)
                    return; // it would slide off
                // Where it comes down: only where players walk. (The top of the railing round a map, and the
                // rim outside it, are solid too.)
                real_point3d land = { over.x, over.y, over.z + down.k * tl };
                if (land.z < floor_bottom_here)
                    return;
                dbg_land[k] = (int)((land.z - my_pos.z) * 100.0f);
                // (At the height they walk at, when it is not a drop down: the top of a railing and the rim
                // beside the floor are a foot or two above it.)
                if (k == 1 && land.z >= my_pos.z - 0.9f && !nav_floor_known(land, 0.5f))
                    return;
                // Over a railing and down onto a lower level is a jump for a route that goes that way (the graph
                // only has the ones a player lands). Otherwise a bot hops things on the level it is on: from a
                // high platform a running jump carries a long way past whatever is just below.
                if (land.z < my_pos.z - 0.9f && !leg_down && reason != _bot_jump_ledge)
                    return;
                if (k >= 1 && land.z < my_pos.z - 0.9f) {
                    if (!nav_floor_known(land))
                        return;
                    if (k >= 2)
                        lands_low = true;
                }
            }
        }
    }
    flags |= (1UL << 1);
    brain.jump_cooldown_tick = now_tick + cooldown;
    brain.last_jump_reason = reason;
    brain.last_jump_tick = now_tick;
    brain.jump_air = true;
    brain.jump_dir_valid = (fabsf(move_fwd) > 0.1f || fabsf(move_left) > 0.1f);
    brain.jump_dir_yaw = brain.yaw + atan2f(move_left, move_fwd);
    tele_event(now_tick, player_absolute_index, "jump", reason, brain.mode);
    if (bot_tele_on()) {
        char line[200];
        csnzprintf(line, sizeof(line), "botsim J t=%ld p=%ld r=%d f=%d x=%d y=%d z=%d dir=%d mv=%d land=%d,%d,%d,%d,%d,%d\n",
            now_tick, player_absolute_index, reason, forced ? 1 : 0, (int)(my_pos.x * 100.0f), (int)(my_pos.y * 100.0f),
            (int)(my_pos.z * 100.0f), (int)(brain.jump_dir_yaw * 57.3f), brain.jump_dir_valid ? 1 : 0,
            dbg_land[0], dbg_land[1], dbg_land[2], dbg_land[3], dbg_land[4], dbg_land[5]);
        bot_tele_out(line);
    }
}

// Walk straight at a point, whichever way the bot is looking.
float s_bot_now::walk_toward(const real_point3d &target, float stop_within)
{
    float dx = target.x - my_pos.x;
    float dy = target.y - my_pos.y;
    float hdist = sqrtf(dx * dx + dy * dy);
    if (hdist > stop_within) {
        float rel = angle_diff(brain.yaw, atan2f(dy, dx));
        move_fwd = cosf(rel);
        move_left = sinf(rel);
    }
    return hdist;
}

void s_bot_now::defer_lane()
{
    if (!moving_lane || nav_lane_vetoed(bot_slot, g_nav_lanes.lanes[moving_lane], now_tick))
        return;
    nav_lane_veto(bot_slot, moving_lane, now_tick);
    tele_event(now_tick, bot_slot, "lanestall", moving_lane, brain.route_step_node);
    if (!tx_committed)
        motion_tx_clear(bot_slot);
}
