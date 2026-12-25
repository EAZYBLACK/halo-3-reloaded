// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Round what stands in the way, and round the others.
void s_bot_now::avoid()
{
    // Obstacle steering while travelling (sees BSP + ALL Forge crates, containers, ramps & scenery!).
    // Suppress obstacle whiskers/crate repulsion while lining up for or executing a surveyed physical crossing,
    // so a climbable ledge or crate face never steers the bot sideways off takeoff.
    const bool crossing_exec = spawn_exit || (!in_vehicle && !dodging &&
        ((has_tx_exec && (tx_exec.in_takeoff_zone || tx_exec.want_jump || tx_exec.committed || tx_exec.backing_up)) ||
         brain.leap_tick == now_tick ||
         (tx_committed && motion_tx_get(bot_slot)->kind >= _motion_tx_hop &&
          motion_tx_get(bot_slot)->kind <= _motion_tx_gap)));
    bool steering = (!in_vehicle && !dodging && !crossing_exec &&
        (!best_enemy_unit || route_active) &&
        (fabsf(move_fwd) > 0.1f || fabsf(move_left) > 0.1f));
    if (steering) {
        const s_walk_rays walking;
        float cos_y = cosf(brain.yaw), sin_y = sinf(brain.yaw);
        float world_mx = move_fwd * cos_y - move_left * sin_y;
        float world_my = move_fwd * sin_y + move_left * cos_y;
        float mlen = sqrtf(world_mx * world_mx + world_my * world_my);
        if (mlen > 0.05f) {
            float move_yaw = atan2f(world_my, world_mx);
            float dir_x = world_mx / mlen;
            float dir_y = world_my / mlen;

            real_point3d knee = { my_pos.x, my_pos.y, my_pos.z + 0.28f };
            real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.68f };
            real_vector3d fwd_ray = { dir_x * 1.15f, dir_y * 1.15f, 0.0f };
            float t_knee = 1.0f, t_chest = 1.0f;
            bool hit_knee = bot_ray_solid(knee, fwd_ray, me->unit_index, &t_knee);
            bool hit_chest = bot_ray_solid(chest, fwd_ray, me->unit_index, &t_chest, 0,
                record ? &record->obstacle_normal : nullptr);
            if (record && hit_chest) {
                record->state|=32;
                record->obstacle={chest.x+t_chest*fwd_ray.i,chest.y+t_chest*fwd_ray.j,chest.z+t_chest*fwd_ray.k};
            }
            bool can_jump_now = (now_tick >= brain.jump_cooldown_tick);
            // Something chest-high right ahead that is clear above head height is a ledge to jump onto rather
            // than a wall to walk around, when the way on is higher up (crouching in the air to clear it).
            // The same goes for something up to jump height across a leg of a route (a railing, a platform lip):
            // the graph only has that leg because it can be jumped.
            bool ledge = false;
            float my_hop = bot_player_effective_hop(me);
            if (hit_chest && t_chest < 0.70f && can_jump_now) {
                float t_top = 1.0f;
                if (nav_target.z > my_pos.z + 0.45f && now_tick >= brain.ledge_retry_tick) {
                    real_point3d head = { my_pos.x, my_pos.y, my_pos.z + clampf(my_hop + 0.19f, 0.90f, 2.4f) };
                    ledge = !bot_ray_solid(head, fwd_ray, me->unit_index, &t_top) || t_top > t_chest + 0.30f;
                    if (ledge) {
                        if (now_tick - brain.ledge_try_tick < 90 && my_pos.z < brain.ledge_try_z + 0.3f)
                            brain.ledge_retry_tick = now_tick + 240;
                        brain.ledge_try_tick = now_tick;
                        brain.ledge_try_z = my_pos.z;
                        ledge = (now_tick >= brain.ledge_retry_tick);
                    }
                } else if (brain.route_step_node >= 0) {
                    real_point3d over = { my_pos.x, my_pos.y, my_pos.z + clampf(my_hop + 0.04f, 0.80f, 2.2f) };
                    ledge = !bot_ray_solid(over, fwd_ray, me->unit_index, 0);
                }
            }

            if ((hit_knee || hit_chest) && brain.dbg_vault < 250)
                brain.dbg_vault++;
            // Walking and getting nowhere (counted over ticks in a row)?
            float moved_len = sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j);
            brain.slow_ticks = (moved_len < 0.035f && now_tick - brain.slow_tick == 1 &&
                now_tick - brain.still_tick > 12) ? brain.slow_ticks + 1 : 0;
            brain.slow_tick = now_tick;
            bool vaulted = false;
            if (hit_knee && !hit_chest && t_knee < 0.75f && can_jump_now) {
                // Something low ahead. A player jumps what has to be jumped: an upright face more than a step
                // high (a crate, a barrier, a kerb). A ramp, a flight of steps or a low lip is walked up, and
                // only jumped if it turns out to stop the bot. (Hopping up every slope looked like a nervous tic.)
                real_point3d shin = { my_pos.x, my_pos.y, my_pos.z + 0.42f };
                float t_shin = 1.0f;
                bool hit_shin = bot_ray_solid(shin, fwd_ray, me->unit_index, &t_shin);
                bool upright = (hit_shin && (t_shin - t_knee) * 1.15f < 0.12f);
                if (upright || brain.slow_ticks >= 3) {
                    do_jump(upright ? _bot_jump_vault : _bot_jump_bump, 20);
                    vaulted = (flags & (1UL << 1)) != 0;
                }
            } else if (ledge) {
                do_jump(_bot_jump_ledge, 30);
                vaulted = (flags & (1UL << 1)) != 0;
                if (vaulted)
                    brain.gandhi_crouch_until_tick = now_tick + 12;
            }
            // Something low right in front that is not going to be jumped (nowhere to land beyond it): go round it
            // like a wall instead of pushing against it.
            bool low_block = (hit_knee && !hit_chest && t_knee < 0.45f && !vaulted && can_jump_now &&
                brain.slow_ticks >= 3);
            if (vaulted) {
                // in the air
            } else if (hit_chest || low_block) {
                // Solid wall or Forge crate ahead -> fan 4 whiskers (±28°, ±62°) and steer smoothly around the
                // corner. Having picked a side to go round, the bot keeps to it for a moment (unless the other is
                // much the clearer): choosing afresh every tick had it dithering left and right in front of things.
                static const float k_angles[4] = { 0.49f, -0.49f, 1.08f, -1.08f };
                const real_point3d &feeler = hit_chest ? chest : knee;
                float best_clear = -1.0f;
                float best_steer_yaw = move_yaw + 1.08f;
                int best_side = 1;
                for (int w = 0; w < 4; w++) {
                    float a = move_yaw + k_angles[w];
                    real_vector3d r = { cosf(a) * 1.65f, sinf(a) * 1.65f, 0.0f };
                    float tw = 1.0f;
                    bool hw = bot_ray_solid(feeler, r, me->unit_index, &tw);
                    float clear_score = hw ? tw : (1.5f - fabsf(k_angles[w]) * 0.25f);
                    int side = (k_angles[w] > 0.0f) ? 1 : -1;
                    if (now_tick < brain.steer_side_until_tick && side == brain.steer_side)
                        clear_score += 0.35f;
                    if (clear_score > best_clear) {
                        best_clear = clear_score;
                        best_steer_yaw = a;
                        best_side = side;
                    }
                }
                brain.steer_side = best_side;
                brain.steer_side_until_tick = now_tick + 20;
                float rel = angle_diff(brain.yaw, best_steer_yaw);
                move_fwd = cosf(rel);
                move_left = sinf(rel);
                if (brain.dbg_whisker < 250)
                    brain.dbg_whisker++;
                // If a tight g_surf funnel line is repeatedly snagging a corner/pillar lip, immediately yield back
                // to the safe waypoint centerline instead of grinding against the corner for a full second!
                if (brain.surf_on && brain.dbg_whisker >= 5) {
                    brain.surf_short_until = now_tick + 90;
                    brain.surf_on = false;
                }
                // Turn look gently toward the clear path too so the bot rounds corners naturally (not while its
                // eyes are on an enemy).
                if (!best_enemy_unit) {
                    float turn_step = clampf(angle_diff(brain.yaw, best_steer_yaw), -max_step * 0.6f, max_step * 0.6f);
                    brain.yaw = wrap_yaw(brain.yaw + turn_step);
                    move_fwd = cosf(rel - turn_step);
                    move_left = sinf(rel - turn_step);
                }
            } else {
                // Proactive side-shoulder scrape prevention (avoid rubbing along walls/crates at shallow angles).
                real_vector3d l25 = { cosf(move_yaw + 0.44f) * 0.78f, sinf(move_yaw + 0.44f) * 0.78f, 0.0f };
                real_vector3d r25 = { cosf(move_yaw - 0.44f) * 0.78f, sinf(move_yaw - 0.44f) * 0.78f, 0.0f };
                bool hl = bot_ray_solid(chest, l25, me->unit_index, 0);
                bool hr = bot_ray_solid(chest, r25, me->unit_index, 0);
                if (hl && !hr)
                    move_left = clampf(move_left - 0.55f, -1.0f, 1.0f);
                else if (hr && !hl)
                    move_left = clampf(move_left + 0.55f, -1.0f, 1.0f);
                if (hl != hr && brain.dbg_scrape < 250)
                    brain.dbg_scrape++;

                // ---- Local Teammate Separation, Doorway Yielding & Dynamic Vehicle/Crate Avoidance ----
                // Eliminates tight doorway/bridge/lift body-blocking (especially around human teammates) and steers
                // cleanly around parked vehicles & Forge crates even while following a static g_surf funnel line.
                {
                    float sep_x = 0.0f, sep_y = 0.0f;
                    int my_side_sep = g_obj_players[player_absolute_index & 15].side;
                    for (int p = 0; p < 16; p++) {
                        if (p == player_absolute_index)
                            continue;
                        const s_obj_player &o = g_obj_players[p];
                        if (!o.present || !o.alive || (team_game && o.side != my_side_sep))
                            continue;
                        if (fabsf(o.pos.z - my_pos.z) > 1.15f)
                            continue;
                        float dx = my_pos.x - o.pos.x, dy = my_pos.y - o.pos.y;
                        float d2 = dx * dx + dy * dy;
                        float rad = o.bot ? 1.45f : 1.75f; // extra generous doorway clearance for human teammates!
                        if (d2 >= rad * rad || d2 < 0.0004f)
                            continue;
                        float d = sqrtf(d2);
                        float nx = dx / d, ny = dy / d;
                        float strength = (rad - d) / rad;
                        // Head-on in a doorway/corridor: add consistent right-hand yielding pass so two bots slide
                        // cleanly past each other instead of deadlocking head-to-head!
                        float ahead_dot = (-nx * dir_x - ny * dir_y);
                        if (ahead_dot > 0.30f) {
                            // Right-hand pass vector relative to our travel direction (+dir_y, -dir_x)
                            float pass_sign = (o.bot && player_absolute_index > p) ? 1.0f : 1.0f;
                            float rx = dir_y * pass_sign, ry = -dir_x * pass_sign;
                            sep_x += (nx * 0.65f + rx * 0.95f) * strength * (o.bot ? 0.95f : 1.25f);
                            sep_y += (ny * 0.65f + ry * 0.95f) * strength * (o.bot ? 0.95f : 1.25f);
                        } else {
                            sep_x += nx * strength * 0.55f;
                            sep_y += ny * strength * 0.55f;
                        }
                    }
                    // Dynamic parked vehicles & solid crates on our floor (g_surf is static geometry only!).
                    s_data_array *objs_av = tls_object_header_data();
                    if (objs_av && objs_av->data) {
                        long olimit = objs_av->first_unallocated;
                        if (olimit > 1024) olimit = 1024;
                        for (long oi = 0; oi < olimit; oi++) {
                            const s_object_header *oh = (const s_object_header *)((const unsigned char *)objs_av->data + oi * objs_av->size);
                            if (!oh || oh->identifier == 0 || !oh->datum)
                                continue;
                            if (oh->object_type != _object_type_vehicle && oh->object_type != _object_type_crate)
                                continue;
                            const object_datum *od = (const object_datum *)oh->datum;
                            if (od->parent_object_index != NONE || fabsf(od->relative_position.z - my_pos.z) > 1.4f)
                                continue;
                            float orad = clampf(od->bounding_radius, 0.45f, 3.2f) + 0.85f;
                            float dx = my_pos.x - od->relative_position.x, dy = my_pos.y - od->relative_position.y;
                            float d2 = dx * dx + dy * dy;
                            if (d2 >= orad * orad || d2 < 0.01f)
                                continue;
                            // Don't repel away from a vehicle we are intentionally trying to board!
                            long oh_idx = ((long)(unsigned short)oh->identifier << 16) | (oi & 0xFFFF);
                            // A shield door is a crate too, and is walked through: steering clear of the middle of it
                            // put the bot against its frame.
                            if (oh->object_type == _object_type_crate && bot_object_walk_through(oh_idx) &&
                                !bot_ab_off(player_absolute_index, _bot_ab_stalls))
                                continue;
                            if (task.kind == _bot_task_board && task.object_index == oh_idx)
                                continue;
                            float d = sqrtf(d2);
                            float nx = dx / d, ny = dy / d;
                            float ahead_dot = (-nx * dir_x - ny * dir_y);
                            if (ahead_dot > 0.15f) {
                                float str = (orad - d) / orad;
                                float cross = dir_x * ny - dir_y * nx;
                                float tside = (cross >= 0.0f) ? 1.0f : -1.0f;
                                sep_x += (nx * 0.5f - dir_y * tside * 0.9f) * str * 1.1f;
                                sep_y += (ny * 0.5f + dir_x * tside * 0.9f) * str * 1.1f;
                            }
                        }
                    }
                    float sep_len = sqrtf(sep_x * sep_x + sep_y * sep_y);
                    if (sep_len > 0.08f) {
                        float blend_x = dir_x + clampf(sep_x, -1.1f, 1.1f);
                        float blend_y = dir_y + clampf(sep_y, -1.1f, 1.1f);
                        float blen = sqrtf(blend_x * blend_x + blend_y * blend_y);
                        if (blen > 0.05f) {
                            float sep_yaw = atan2f(blend_y, blend_x);
                            // Never let separation steer a bot off a Construct ledge, Blackout catwalk or Narrows bridge!
                            bool sep_safe = ground_toward(sep_yaw, 0.95f, 2.2f);
                            if (sep_safe && g_surf.ready) {
                                float sm = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
                                real_point3d sp = { my_pos.x + cosf(sep_yaw) * 0.85f, my_pos.y + sinf(sep_yaw) * 0.85f, my_pos.z };
                                if (surf_find_support(sp, sm, 0.45f, 0.55f) < 0 && drop_toward(sep_yaw, 0.95f, 1.0f) > 0.75f)
                                    sep_safe = false;
                            }
                            if (sep_safe) {
                                float rel = angle_diff(brain.yaw, sep_yaw);
                                move_fwd = cosf(rel);
                                move_left = sinf(rel);
                                move_yaw = sep_yaw;
                            }
                        }
                    }
                }

                // Cliff/pit guard: verify solid floor (structure OR Forge platform) exists ahead!
                // (A leg of the route that goes down a drop is meant: the graph only has drops a player lands
                // from. Otherwise a bot would shuffle along the top of a ledge its way led off.)
                float guard_drop = (brain.route_step_node >= 0 && brain.route_step_node < g_nav.count &&
                    g_nav.nodes[brain.route_step_node].pos.z < my_pos.z - 1.0f) ? 3.7f : 2.45f;
                // A bigger drop than that with the way on down below it (a high place with no walk down: a sniper
                // perch, somewhere a player spawns or was thrown onto): a player looks over the edge for a moment
                // and hops down, so long as it is onto ground players walk on. Not off the map.
                if (now_tick - brain.cliff_held_tick > 45)
                    brain.cliff_held_ticks = 0;
                // (Not along the floor's line: it only crosses floor (mp_bots_surface.inl). Turned off it, round
                // something in the way, or drifting toward a narrow edge, the edge is looked for as before.)
                bool along_line = false;
                if (brain.surf_on && fabsf(angle_diff(move_yaw,
                    atan2f(nav_target.y - my_pos.y, nav_target.x - my_pos.x))) < 0.35f) {
                    float sm = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
                    real_point3d step_ahead = { my_pos.x + cosf(move_yaw) * 0.85f, my_pos.y + sinf(move_yaw) * 0.85f, my_pos.z };
                    along_line = surf_find_support(step_ahead, sm, 0.45f, 0.55f) >= 0;
                }
                bool at_drop = (!along_line && brain.stuck_escape_ticks <= 0 && now_tick >= brain.leap_until_tick &&
                    !ground_toward(move_yaw, 1.10f, guard_drop));
                if (at_drop && nav_target.z < my_pos.z - 1.0f) {
                    float deep = drop_toward(move_yaw, 1.10f, 6.5f);
                    real_point3d land = { my_pos.x + cosf(move_yaw) * 1.10f, my_pos.y + sinf(move_yaw) * 1.10f,
                        my_pos.z - deep };
                    if (deep < 90.0f && nav_floor_known(land)) {
                        brain.cliff_held_ticks++;
                        brain.cliff_held_tick = now_tick;
                        if (brain.cliff_held_ticks >= 12) {
                            at_drop = false; // over it goes
                        } else {
                            at_drop = false;
                            move_fwd = 0.0f; // the pause at the edge
                            move_left = 0.0f;
                        }
                    }
                }
                if (at_drop) {
                    if (brain.dbg_cliff < 250)
                        brain.dbg_cliff++;
                    if (bot_tele_on() && (now_tick % 30) == 0) {
                        float deep = drop_toward(move_yaw, 1.10f, 6.5f);
                        real_point3d land = { my_pos.x + cosf(move_yaw) * 1.10f, my_pos.y + sinf(move_yaw) * 1.10f,
                            my_pos.z - deep };
                        char line[200];
                        csnzprintf(line, sizeof(line), "botsim C t=%ld p=%ld x=%d y=%d z=%d yaw=%d tx=%d ty=%d tz=%d step=%d deep=%d known=%d br=%d\n",
                            now_tick, player_absolute_index, (int)(my_pos.x * 100.0f), (int)(my_pos.y * 100.0f),
                            (int)(my_pos.z * 100.0f), (int)(move_yaw * 57.3f), (int)(nav_target.x * 100.0f),
                            (int)(nav_target.y * 100.0f), (int)(nav_target.z * 100.0f), (int)brain.route_step_node,
                            (int)(deep * 100.0f), nav_floor_known(land) ? 1 : 0, move_branch);
                        bot_tele_out(line);
                    }
                    float side = (brain.strafe_dir > 0) ? 1.57f : -1.57f;
                    float safe_yaw = wrap_yaw(move_yaw + side);
                    bool safe = ground_toward(safe_yaw, 1.0f, 2.4f);
                    if (!safe) {
                        safe_yaw = wrap_yaw(move_yaw - side);
                        safe = ground_toward(safe_yaw, 1.0f, 2.4f);
                    }
                    if (!safe) {
                        safe_yaw = wrap_yaw(move_yaw + k_pi);
                        safe = ground_toward(safe_yaw, 1.0f, 2.4f);
                    }
                    if (safe) {
                        float rel = angle_diff(brain.yaw, safe_yaw);
                        move_fwd = cosf(rel) * 0.6f;
                        move_left = sinf(rel);
                    } else {
                        move_fwd = 0.0f;
                        move_left = 0.0f;
                    }
                    brain.goal_node = -1;
                    brain.hold_on_arrival = false;
                    brain.route_tick = 0;
                }
            }
        }
    }
}
