// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). In the air: a jump, a fall, a lift, a man cannon.
void s_bot_now::air()
{
    // In the air. A jump goes where it was aimed: that is where the bot looked for somewhere to come down, and
    // players do not change their minds half way over a gap. And nobody, jumping or knocked off their feet, steers
    // out over a drop: with floor under it and none ahead the bot pulls back, and with none under it either it
    // makes for the nearest place there is some.
    if (brain.jump_air && on_ground && now_tick - brain.last_jump_tick > 4)
        brain.jump_air = false;
    // (None of it when something has thrown the bot: faster than anyone runs, or higher than anyone jumps. A man
    // cannon knows where it is sending people, and steering against it drops them short.)
    bool in_phantom_now = (!in_vehicle && my_unit && now_tick >= my_unit->unit.last_in_phantom_volume_time &&
        now_tick - my_unit->unit.last_in_phantom_volume_time <= 6);
    if (on_ground && !in_phantom_now || in_vehicle) {
        brain.launched = false;
    } else if (!brain.launched) {
        float thrown = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
        if (in_phantom_now || (thrown > 0.105f && thrown < 2.0f) || my_pos.z > brain.ground_pos.z + 1.3f) {
            brain.launched = true;
            tele_event(now_tick, player_absolute_index, "launch", (long)(thrown * 1000.0f), in_phantom_now ? 1 : 0);
        }
    }
    // Riding a man cannon: hands off the stick while airborne so we never counter-steer short of the landing pad.
    // Riding a grav lift: stay gently centered until near top height, then step squarely onto the exit ledge.
    if (!in_vehicle && brain.launched && !on_ground) {
        if (brain.leap_kind == _nav_special_cannon) {
            move_fwd = 0.0f;
            move_left = 0.0f;
        } else if (brain.leap_kind == _nav_special_lift) {
            bool exit_now = my_pos.z >= brain.leap_land.z - 0.55f;
            const auto &aim = exit_now ? brain.leap_land : brain.leap_takeoff;
            float dx = aim.x - my_pos.x, dy = aim.y - my_pos.y;
            move_fwd = move_left = 0.0f;
            if (dx * dx + dy * dy > 0.15f) {
                float rel = angle_diff(brain.yaw, atan2f(dy, dx));
                float push = exit_now ? 1.0f : 0.35f;
                move_fwd = cosf(rel) * push;
                move_left = sinf(rel) * push;
            }
        }
    }
    // Safety net: if a phantom volume holds a bot off the ground without carrying it closer to the landing for
    // ~1.1 s, ban that portal link from A* routes and force an immediate replan.
    if (!in_vehicle && (brain.leap_kind == _nav_special_lift || brain.leap_kind == _nav_special_cannon) &&
        brain.route_from_node >= 0 && brain.route_step_node >= 0)
    {
        const s_nav_special *psp = nav_special_find(brain.route_from_node, brain.route_step_node);
        if (psp && bot_portal_watch_ride((int)player_absolute_index, now_tick, my_pos, psp, in_phantom_now, on_ground)) {
            brain.route_tick = 0;
            brain.leap_until_tick = 0;
            brain.launched = false;
            tele_event(now_tick, player_absolute_index, "pban", brain.route_from_node, brain.route_step_node);
        }
    }
    const s_motion_tx *air_tx = motion_tx_get(bot_slot);
    const bool air_phys_cross = !in_vehicle && !on_ground && !brain.launched &&
        (air_tx->phase == _motion_tx_commit || air_tx->phase == _motion_tx_exit) &&
        air_tx->kind >= _motion_tx_hop && air_tx->kind <= _motion_tx_gap;
    bool in_air = (!on_ground && fabsf(moved_up) > 0.004f);
    if (air_phys_cross) {
        float vel_x = 0.0f, vel_y = 0.0f;
        if (dt > 0.001f && moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j < 1.5f * 1.5f) {
            vel_x = moved_vec.i / dt;
            vel_y = moved_vec.j / dt;
        }
        float wx = 0.0f, wy = 0.0f;
        // A swept lane has a precise landing centre. Correct for predicted
        // drift and overshoot without moving that centre past the clear patch.
        if (motion_tx_air_steer(*air_tx, my_pos, vel_x, vel_y, tx_phys.run_speed, &wx, &wy)) {
            if (air_tx->lane) {
                real_point3d aim = air_tx->land;
                bot_profile_velocity(*air_tx, my_pos, vel_x, vel_y, now_tick, tx_phys, wx, wy, aim);
            }
            float cy = cosf(brain.yaw), sy = sinf(brain.yaw);
            move_fwd = wx * cy + wy * sy;
            move_left = -wx * sy + wy * cy;
        }
    } else if (!in_vehicle && in_air && !brain.launched) {
        if (brain.jump_air && now_tick - brain.last_jump_tick < 60) {
            if (brain.jump_dir_valid) {
                float rel = angle_diff(brain.yaw, brain.jump_dir_yaw);
                move_fwd = cosf(rel);
                move_left = sinf(rel);
            } else {
                move_fwd = 0.0f;
                move_left = 0.0f;
            }
        }
        real_point3d feet = { my_pos.x, my_pos.y, my_pos.z + 0.3f };
        real_vector3d under = { 0.0f, 0.0f, -6.9f };
        float tu = 1.0f;
        bool floor_under = bot_ray_solid(feet, under, me->unit_index, &tu) &&
            feet.z - tu * 6.9f >= nav_floor_bottom();
        float vel = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
        if (floor_under) {
            bool pushing = (fabsf(move_fwd) > 0.1f || fabsf(move_left) > 0.1f);
            float going = pushing ? brain.yaw + atan2f(move_left, move_fwd) : atan2f(moved_vec.j, moved_vec.i);
            if ((pushing || vel > 0.02f) && drop_toward(going, 0.7f, 6.6f) > 90.0f) {
                move_fwd = 0.0f;
                move_left = 0.0f;
                if (vel > 0.02f && vel < 0.5f) {
                    float rel = angle_diff(brain.yaw, atan2f(-moved_vec.j, -moved_vec.i));
                    move_fwd = cosf(rel);
                    move_left = sinf(rel);
                }
            }
        } else if (g_nav.count >= 8 && g_nav.flood_cursor >= g_nav.count) {
            int back = nav_find_nearest(my_pos);
            if (back >= 0) {
                const real_point3d &bp = g_nav.nodes[back].pos;
                float rel = angle_diff(brain.yaw, atan2f(bp.y - my_pos.y, bp.x - my_pos.x));
                move_fwd = cosf(rel);
                move_left = sinf(rel);
            }
        }
    }
}
