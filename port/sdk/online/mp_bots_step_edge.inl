// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). The last look before the stick moves: no walking off an edge it would not walk off on purpose.
void s_bot_now::edge()
{
    // Apply the turn speed after local avoidance, which can replace the stick direction.
    const bool measured_run = moving_lane && on_ground && has_tx_exec && tx_exec.run_fraction > 0.f &&
        !diverting && !sidestepping && !dodging && !escaping && !waiting_screen && !waiting_landing &&
        brain.route_step_node >= 0 && brain.stuck_escape_ticks <= 0;
    if (measured_run) {
        move_fwd *= tx_exec.run_fraction;
        move_left *= tx_exec.run_fraction;
    } else if (walking_route && !active_phys_cross && !diverting && brain.stuck_escape_ticks <= 0 && !(flags & (1UL << 1))) {
        float speed = motion_corner_speed(brain, my_pos, moved_vec, dt);
        move_fwd *= speed;
        move_left *= speed;
    }
    // An audited spawn path has its own end-to-end clearance, velocity
    // and drop checks. The nearest waypoint can be directly underneath it.
    if (spawn_exit) {
        move_fwd = spawn_input.x*cosf(brain.yaw) + spawn_input.y*sinf(brain.yaw);
        move_left = spawn_input.y*cosf(brain.yaw) - spawn_input.x*sinf(brain.yaw);
    } else if (!in_vehicle && (fabsf(move_fwd) > 0.1f || fabsf(move_left) > 0.1f)) {
        float going = brain.yaw + atan2f(move_left, move_fwd);
        float lethal = brain.stuck_escape_ticks > 0 ? motion_escape_drop(brain.stuck_streak)
            : (brain.cliff_held_ticks >= 12 && now_tick - brain.cliff_held_tick <= 45) ? 6.6f : 3.6f;
        float drop = on_ground ? drop_toward(going, 0.75f, lethal) : 0.0f;
        bool off_map = (drop > 90.0f);
        // On the way into a jump or a drop the survey worked out with the game's own physics (g_nav_special), near
        // its take-off and going toward where it lands: the edge ahead is the way, not the end of the map. Over a
        // gap only up to a step short of the edge, or as the jump is made (no jump, and the bot stops there).
        bool trust_leap = false;
        const bool recent_leap = (brain.leap_tick > 0 && now_tick >= brain.leap_tick && now_tick - brain.leap_tick <= 4);
        if (on_ground && brain.leap_kind >= _nav_special_hop && brain.leap_kind <= _nav_special_gap &&
            brain.route_step_node >= 0)
        {
            float to_take = vec_dist_2d(my_pos, brain.leap_takeoff);
            const real_point3d &leap_aim = (has_tx_exec && !tx_exec.backing_up) ? tx_exec.aim_target : brain.leap_land;
            float ldx = leap_aim.x - my_pos.x, ldy = leap_aim.y - my_pos.y;
            if (ldx * ldx + ldy * ldy < 0.04f * 0.04f) {
                ldx = brain.leap_land.x - brain.leap_takeoff.x;
                ldy = brain.leap_land.y - brain.leap_takeoff.y;
            }
            float to_land = atan2f(ldy, ldx);
            trust_leap = to_take < 1.6f && fabsf(angle_diff(going, to_land)) < 0.6f &&
                (brain.leap_kind != _nav_special_gap || recent_leap ||
                 (moving_lane ? measured_run && tx_exec.supported_step : to_take > 0.3f));
        }
        if (!trust_leap && on_ground && motion_tx_committed(bot_slot, now_tick)) {
            const s_motion_tx *atx = motion_tx_get(bot_slot);
            if (atx->kind >= _motion_tx_hop && atx->kind <= _motion_tx_gap) {
                const real_point3d &leap_aim = (has_tx_exec && !tx_exec.backing_up) ? tx_exec.aim_target : atx->land;
                float ldx = leap_aim.x - my_pos.x, ldy = leap_aim.y - my_pos.y;
                if (ldx * ldx + ldy * ldy < 0.04f * 0.04f) {
                    ldx = atx->land.x - atx->takeoff.x;
                    ldy = atx->land.y - atx->takeoff.y;
                }
                float to_land = atan2f(ldy, ldx);
                if (fabsf(angle_diff(going, to_land)) < 0.7f &&
                    (atx->kind != _motion_tx_gap || vec_dist_2d(my_pos, atx->takeoff) > 0.3f || recent_leap))
                    trust_leap = true;
            }
        }
        // Standing somewhere players do not walk (up on a railing, out on the rim of the map): the only way to go
        // is back toward where they do (preferring the nearest walkable surface on this storey).
        if (on_ground && !off_map && !trust_leap && brain.stuck_escape_ticks <= 0 && !nav_floor_known(my_pos)) {
            real_point3d bp = my_pos;
            bool have_back = false;
            if (g_surf.ready) {
                int near_r = surf_find(my_pos, 3, 1.0f);
                if (near_r >= 0) {
                    bp = surf_closest_point(near_r, my_pos);
                    have_back = true;
                }
            }
            if (!have_back) {
                int back = nav_find_nearest(my_pos);
                if (back >= 0) {
                    bp = g_nav.nodes[back].pos;
                    have_back = true;
                }
            }
            if (have_back) {
                float bx = bp.x - my_pos.x, by = bp.y - my_pos.y;
                if (bx * cosf(going) + by * sinf(going) < 0.0f) {
                    float rel = angle_diff(brain.yaw, atan2f(by, bx));
                    move_fwd = cosf(rel);
                    move_left = sinf(rel);
                    going = brain.yaw + atan2f(move_left, move_fwd);
                    drop = drop_toward(going, 0.75f, lethal);
                    off_map = (drop > 90.0f);
                }
            }
        }
        // (And just in front of its feet: a gap narrower than that still swallows a player.)
        bool far_miss = off_map;
        bool near_miss = (on_ground && drop_toward(going, 0.4f, lethal) > 90.0f);
        if (near_miss)
            off_map = true;
        unsigned char stop_why = far_miss ? 1 : near_miss ? 2 : 0;
        // A crack in the floor is not the edge of it. With level floor carrying on a step beyond (nothing in the
        // way, the same height as here), a gap the rays fall through at only one of the two points is narrower
        // than a foot and is walked over, as players do without noticing it; a wider one is hopped at a run.
        if (on_ground && off_map && !trust_leap) {
            auto floor_at = [&](float dist) -> bool {
                real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.62f };
                real_vector3d out = { cosf(going) * dist, sinf(going) * dist, 0.0f };
                if (bot_ray_solid(chest, out, me->unit_index, 0))
                    return false;
                real_point3d ahead = { chest.x + out.i, chest.y + out.j, chest.z };
                real_vector3d down = { 0.0f, 0.0f, -1.07f };
                float t = 1.0f;
                if (!bot_ray_solid(ahead, down, me->unit_index, &t))
                    return false;
                return t * 1.07f > 0.22f; // the floor is within a step of where the bot stands
            };
            if (floor_at(1.15f) && floor_at(1.55f)) {
                float run = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
                if (!(near_miss && far_miss)) {
                    off_map = false;
                    drop = 0.0f;
                } else if (run > 0.05f && run < 0.5f && now_tick >= brain.jump_cooldown_tick) {
                    do_jump(_bot_jump_bump, 20, true);
                    off_map = false;
                    drop = 0.0f;
                }
            }
        }
        // Somewhere a bot has already fallen from this match, going the same way.
        // Unless the map of the floor itself has floor at this height a stride and two strides on: then that bot
        // was knocked or slid off somewhere beside the way, and the way itself is sound.
        bool floor_ahead = false;
        if (on_ground && !off_map && g_surf.ready) {
            float sm = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
            real_point3d a1 = { my_pos.x + cosf(going) * 0.75f, my_pos.y + sinf(going) * 0.75f, my_pos.z };
            real_point3d a2 = { my_pos.x + cosf(going) * 1.5f, my_pos.y + sinf(going) * 1.5f, my_pos.z };
            floor_ahead = surf_find_support(a1, sm, 0.45f, 0.55f) >= 0 &&
                surf_find_support(a2, sm, 0.45f, 0.55f) >= 0;
        }
        if (on_ground && !off_map && brain.stuck_escape_ticks <= 0 && !floor_ahead) {
            int falls = g_nav.fall_count < 16 ? g_nav.fall_count : 16;
            float gx = cosf(going), gy = sinf(going);
            for (int k = 0; k < falls && !off_map; k++) {
                const real_point3d &fp = g_nav.fall_pos[k];
                float dx = fp.x - my_pos.x, dy = fp.y - my_pos.y;
                // Standing at it, or walking up to it, and heading the way that bot went.
                if (fabsf(fp.z - my_pos.z) < 1.0f && dx * dx + dy * dy < 1.3f * 1.3f &&
                    gx * g_nav.fall_dx[k] + gy * g_nav.fall_dy[k] > 0.5f &&
                    (dx * dx + dy * dy < 0.5f * 0.5f || dx * gx + dy * gy > 0.0f))
                {
                    off_map = true;
                    stop_why = 3;
                }
            }
        }
        // Sliding along something at an angle to where it is pushing: the way it is really going counts too.
        float moved_len = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
        if (on_ground && !off_map && moved_len > 0.03f && moved_len < 0.5f) {
            float moved_yaw = atan2f(moved_vec.j, moved_vec.i);
            if (fabsf(angle_diff(going, moved_yaw)) > 0.35f && drop_toward(moved_yaw, 0.75f, lethal) > 90.0f) {
                off_map = true;
                stop_why = 4;
            }
        }
        // A real step down: only onto somewhere players walk, unless the bot is getting itself unstuck.
        bool known = true;
        bool hopping_down = (brain.cliff_held_ticks >= 12 && now_tick - brain.cliff_held_tick <= 45);
        if (on_ground && !off_map && drop > 0.9f && brain.stuck_escape_ticks <= 0 && !hopping_down) {
            real_point3d land = { my_pos.x + cosf(going) * 0.75f, my_pos.y + sinf(going) * 0.75f, my_pos.z - drop };
            known = nav_floor_known(land);
            // And room to land: ground a stride further on as well, not a beam or the lip of something. (A drop
            // that is a leg of the route being walked is taken on trust: the graph only has ones a player lands.)
            bool leg_drop = (brain.route_step_node >= 0 && brain.route_from_node >= 0 &&
                brain.route_step_node < g_nav.count &&
                g_nav.nodes[brain.route_step_node].pos.z < my_pos.z - 0.9f);
            if (known && !leg_drop) {
                float beyond = drop_toward(going, 1.5f, lethal);
                known = (beyond < 90.0f && beyond < drop + 1.2f);
            }
            off_map = !known;
            if (off_map)
                stop_why = 5;
        }
        if (on_ground) {
            brain.dbg_ground_drop = (short)(drop * 100.0f);
            brain.dbg_ground_known = known ? 1 : 0;
        }
        if (trust_leap)
            off_map = false;
        // Project the body's motion, including sideways drift and dodges, beyond the fixed foot probes.
        // Slow or counter-brake on approach to an exposed edge. Missing survey data alone never stops a bot:
        // the live floor test also has to fail. Leave deliberate drops, jumps and launches alone.
        const bool intend_drop = (brain.route_step_node >= 0 && brain.route_step_node < g_nav.count &&
            g_nav.nodes[brain.route_step_node].pos.z < my_pos.z - 0.9f && !off_map && drop > 0.75f);
        const float foot_radius = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
        const float speed_now = (dt > 0.001f) ? (moved_len / dt) : 0.0f;
        bool check_momentum = on_ground && !on_portal_ride && !trust_leap && !tx_committed && !hopping_down &&
            !intend_drop && !(flags & (1UL << 1)) && now_tick >= brain.leap_until_tick &&
            moved_len > 0.015f && moved_len < 0.5f;
        auto projected_exposed = [&](float yaw, float dist) -> bool {
            real_point3d proj = { my_pos.x + cosf(yaw) * dist, my_pos.y + sinf(yaw) * dist, my_pos.z };
            if (g_surf.ready && surf_find_support(proj, foot_radius, 0.45f, 0.55f) >= 0)
                return false;
            float pd = drop_toward(yaw, dist, lethal);
            if (pd > 90.0f)
                return true;
            if (pd > 0.9f && !hopping_down && brain.stuck_escape_ticks <= 0) {
                real_point3d pland = { proj.x, proj.y, my_pos.z - pd };
                if (!nav_floor_known(pland))
                    return true;
            }
            return false;
        };
        if (check_momentum && !off_map && drop < 0.45f && !brain.leap_kind) {
            float moved_yaw = atan2f(moved_vec.j, moved_vec.i);
            float d_near = clampf(speed_now * 0.16f + foot_radius, 0.35f, 0.90f);
            float d_stop = clampf(speed_now * 0.34f + foot_radius, 0.65f, 1.50f);
            float align = (moved_vec.i * cosf(going) + moved_vec.j * sinf(going)) / moved_len;
            if (projected_exposed(moved_yaw, d_near)) {
                if (record) record->state|=2048;
                float back = atan2f(-moved_vec.j, -moved_vec.i);
                bool back_safe = ground_toward(back, 0.4f, 0.7f) && ground_toward(back, 0.75f, 0.7f);
                if (align > 0.15f) {
                    move_fwd = 0.0f;
                    move_left = 0.0f;
                    if (back_safe) {
                        float brake = clampf(speed_now * 0.30f, 0.0f, 0.85f);
                        move_fwd = brake * cosf(angle_diff(brain.yaw, back));
                        move_left = brake * sinf(angle_diff(brain.yaw, back));
                    }
                } else if (back_safe) {
                    // Turning along an exposed corner: damp outward carry while keeping safe inward steering.
                    float brake = clampf(speed_now * 0.20f, 0.0f, 0.55f);
                    move_fwd = clampf(move_fwd * 0.65f + brake * cosf(angle_diff(brain.yaw, back)), -1.0f, 1.0f);
                    move_left = clampf(move_left * 0.65f + brake * sinf(angle_diff(brain.yaw, back)), -1.0f, 1.0f);
                } else {
                    move_fwd *= 0.50f;
                    move_left *= 0.50f;
                }
            } else if (d_stop > 0.80f && align > 0.10f && projected_exposed(moved_yaw, d_stop)) {
                if (record) record->state|=4096;
                float scale = dodging ? 0.55f : 0.42f;
                move_fwd *= scale;
                move_left *= scale;
            }
        }
        if (on_ground && off_map) {
            brain.dbg_stop_why = stop_why;
            move_fwd = 0.0f;
            move_left = 0.0f;
            // A neutral stick still lets momentum carry the body over the lip. Brake
            // against actual travel for this tick only if there is footing behind.
            if (check_momentum && (moved_vec.i * cosf(going) + moved_vec.j * sinf(going) > 0.0f ||
                projected_exposed(atan2f(moved_vec.j, moved_vec.i), clampf(speed_now * 0.18f + foot_radius, 0.35f, 0.90f)))) {
                float back = atan2f(-moved_vec.j, -moved_vec.i);
                if (ground_toward(back, 0.4f, 0.7f) && ground_toward(back, 0.75f, 0.7f)) {
                    float brake = clampf(moved_len * 0.30f / dt, 0.0f, 0.85f);
                    move_fwd = brake * cosf(angle_diff(brain.yaw, back));
                    move_left = brake * sinf(angle_diff(brain.yaw, back));
                }
            }
            brain.still_tick = now_tick;
            brain.goal_node = -1;
            brain.hold_on_arrival = false;
            brain.route_tick = 0;
            // The way out of being stuck led here: another one, then. (One picked this very tick, a moment ago, has not
            // been tried yet: what is stopped here is still the way it was going before.)
            if (escaping || bot_ab_off(player_absolute_index, _bot_ab_stalls))
                brain.stuck_escape_ticks = 0;
            brain.fight_spot_node = -1;
            if (running_to_cover)
                brain.has_cover = false;
            if (move_branch == 4)
                brain.approach_route_until_tick = now_tick + 60;
            // On the way up to a spot to fight from: forget about spots for a few seconds, or the same one is picked
            // again and the bot stands at the edge.
            if (move_branch == 3)
                brain.fight_spot_check_tick = now_tick + 150;
            if (brain.dbg_edge < 250)
                brain.dbg_edge++;
            if (now_tick - brain.edge_stop_tick > 30) {
                if (walking_route)
                    motion_delay_crossing(brain, my_pos, now_tick);
                // A leg of a route that leads off the map: the link is suspect. (When the bot is on that leg and going
                // along it. Stopped at an edge on its way across to the leg, it is the short cut that was wrong.)
                if (moving_lane) {
                    defer_lane();
                } else if (brain.route_step_node >= 0 && brain.route_from_node >= 0 &&
                    bot_on_leg(my_pos, brain.route_from_node, brain.route_step_node, 0.8f))
                {
                    const real_point3d &la = g_nav.nodes[brain.route_from_node].pos;
                    const real_point3d &lb = g_nav.nodes[brain.route_step_node].pos;
                    float lx = lb.x - la.x, ly = lb.y - la.y;
                    float ll = sqrtf(lx * lx + ly * ly);
                    if (ll > 0.01f && (lx * cosf(going) + ly * sinf(going)) / ll > 0.5f) {
                        if (route_active)
                            motion_delay_leg(brain.motion, brain.route_from_node, brain.route_step_node, now_tick);
                        nav_strike_edge(brain.route_from_node, brain.route_step_node);
                    }
                }
                tele_event(now_tick, player_absolute_index, "edge", move_branch, brain.mode);
                if (bot_tele_on()) {
                    char line[192];
                    csnzprintf(line, sizeof(line), "botsim G t=%ld p=%ld x=%d y=%d z=%d tx=%d ty=%d tz=%d from=%d step=%d br=%d\n",
                        now_tick, player_absolute_index, (int)(my_pos.x * 100.0f), (int)(my_pos.y * 100.0f),
                        (int)(my_pos.z * 100.0f), (int)(nav_target.x * 100.0f), (int)(nav_target.y * 100.0f),
                        (int)(nav_target.z * 100.0f), brain.route_from_node, brain.route_step_node, move_branch);
                    bot_tele_out(line);
                }
            }
            brain.edge_stop_tick = now_tick;
        }
    } else if (!in_vehicle && on_ground && !on_portal_ride && !brain.leap_kind && !tx_committed &&
        now_tick >= brain.leap_until_tick && !(flags & (1UL << 1))) {
        // Neutral stick still lets inertia carry a bot over a lip (e.g., pausing behind cover or stopping after a dodge).
        float moved_len = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
        if (moved_len > 0.025f && moved_len < 0.5f && dt > 0.001f) {
            float foot_radius = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
            float d_near = clampf((moved_len / dt) * 0.18f + foot_radius, 0.35f, 0.90f);
            float moved_yaw = atan2f(moved_vec.j, moved_vec.i);
            real_point3d proj = { my_pos.x + cosf(moved_yaw) * d_near, my_pos.y + sinf(moved_yaw) * d_near, my_pos.z };
            bool surf_ok = g_surf.ready && surf_find_support(proj, foot_radius, 0.45f, 0.55f) >= 0;
            if (!surf_ok && drop_toward(moved_yaw, d_near, 3.6f) > 90.0f) {
                float back = atan2f(-moved_vec.j, -moved_vec.i);
                if (ground_toward(back, 0.4f, 0.7f) && ground_toward(back, 0.75f, 0.7f)) {
                    float brake = clampf(moved_len * 0.32f / dt, 0.0f, 0.85f);
                    move_fwd = brake * cosf(angle_diff(brain.yaw, back));
                    move_left = brake * sinf(angle_diff(brain.yaw, back));
                }
            }
        }
    }
    if (now_tick < brain.gandhi_crouch_until_tick && !best_enemy_unit && !in_vehicle)
        flags |= (1UL << 0); // crouch held in the air to clear a ledge
    if (!in_vehicle && motion_tx_want_crouch(bot_slot, now_tick, on_ground))
        flags |= (1UL << 0); // mid-air crouch-tuck for committed hop/climb/gap
    if (retreating && brain.has_cover && brain.cover_crouch && !in_vehicle &&
        vec_dist_2d(my_pos, brain.cover_pos) < 1.35f)
        flags |= (1UL << 0); // crouch behind low-wall / crate cover while recharging shields!
    if (bot_tele_on()) {
        int slot = (int)(now_tick % 26);
        float cy = cosf(brain.yaw), sy = sinf(brain.yaw);
        brain.dbg_tr_x[slot] = (short)(my_pos.x * 100.0f);
        brain.dbg_tr_y[slot] = (short)(my_pos.y * 100.0f);
        brain.dbg_tr_tx[slot] = (short)(nav_target.x * 100.0f);
        brain.dbg_tr_ty[slot] = (short)(nav_target.y * 100.0f);
        brain.dbg_tr_step[slot] = (short)brain.route_step_node;
        brain.dbg_tr_mx[slot] = (signed char)((move_fwd * cy - move_left * sy) * 100.0f);
        brain.dbg_tr_my[slot] = (signed char)((move_fwd * sy + move_left * cy) * 100.0f);
        brain.dbg_tr_br[slot] = (unsigned char)move_branch;
    }

    move_yaw_basis = brain.yaw;
}
