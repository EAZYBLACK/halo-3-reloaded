// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Which way to push the stick: away from a grenade, to cover, round an enemy, along the way. And the planned jumps.
void s_bot_now::steer()
{
    // ---- 5. Movement ----
    move_fwd = 0.0f;
    move_left = 0.0f;
    flags = 0;
    button_flags = 0;
    trying_to_travel = false;  // walking somewhere this tick (for noticing being stuck)

    // Is there ground `dist` away in a world direction, no more than `max_drop` below the bot's feet?
    // (Looked for from chest height: rising ground or a wall in the way counts as ground, since there is no
    // walking off that. Probing down from near foot level misses the surface of a ramp or step going up.)
    // Is the bot on its feet (not in the air from a jump, a fall or a blast), and which way did it actually move
    // since the last tick (pushing at an angle against a railing, a player slides along it)?
    moved_vec = { my_pos.x - brain.last_pos.x, my_pos.y - brain.last_pos.y, 0.0f };
    moved_up = my_pos.z - brain.last_pos.z;
    // The bottom of the map for this bot: never above the floor it stands on. (A map out of date with where the game
    // is - a Forge court built far under the level's own floor - put every bot "over a bottomless drop" on solid
    // ground, in every direction, and none of them moved.)
    floor_bottom_here = (nav_floor_bottom() < my_pos.z - 1.5f) ? nav_floor_bottom() : my_pos.z - 1.5f;

    if (now_tick >= brain.strafe_switch_tick) {
        brain.strafe_dir = -brain.strafe_dir;
        brain.strafe_active = (bot_rand_float() < skill.strafe_chance);
        // Strafe like a person: hold a direction for 0.45..1.2s, with the odd quick double-back (about one in
        // five). Reversing faster than that never gets the Spartan moving, it just shakes on the spot.
        long hold = 14 + (long)(bot_rand() % 23u);
        if ((bot_rand() % 5u) == 0)
            hold = 7 + (long)(bot_rand() % 5u);
        brain.strafe_switch_tick = now_tick + hold;
        if ((bot_rand() & 3) == 0)
            brain.strafe_style = (int)(bot_rand() % 3u);
        // Crouch-strafers dip for a moment at the start of some strafes (decided once here, then held, so the
        // crouch does not flicker on and off).
        if (best_enemy_unit && brain.strafe_style == 2 && bot_rand_float() < skill.crouch_strafe_chance * 0.5f)
            brain.gandhi_crouch_until_tick = now_tick + 6 + (long)(bot_rand() % 6u);
    }

    // A grenade landing next to the bot comes before everything else: once the bot has had a moment to notice it,
    // it runs (and jumps) clear, whatever else it was doing. It can keep aiming and shooting while it does.
    const s_bot_hazard *hazard = (in_vehicle || bot_ab_off(player_absolute_index, _bot_ab_dodge))
        ? 0 : find_threatening_hazard(my_pos, my_eye, brain.yaw, g_view[player_absolute_index & 15].behind);
    dodging = false;
    if (hazard) {
        if (brain.hazard_object != hazard->object_index) {
            brain.hazard_object = hazard->object_index;
            brain.hazard_seen_tick = now_tick;
            // (It comes to the bot a reaction late as it is.)
            brain.hazard_notice_ticks = bot_reflex_on(player_absolute_index) ? 1 : 3 + skill.reaction_ticks / 2;
        }
        long notice = brain.hazard_notice_ticks;
        if (now_tick - brain.hazard_seen_tick == notice)
            tele_event(now_tick, player_absolute_index, "dodge", (long)(vec_dist_2d(my_pos, hazard->pos) * 100.0f), brain.mode);
        dodging = (now_tick - brain.hazard_seen_tick >= notice);
    } else {
        brain.hazard_object = NONE;
    }

    // An imminent crossing interrupts any ordinary task, including a hold.
    // Grenade escapes and airborne traversal already have their own steering.
    sidestepping = !dodging && on_ground && !in_vehicle && !brain.launched && !riding_lift &&
        !bot_ab_off(player_absolute_index, _bot_ab_dodge) &&
        travel_avoid_vehicle(brain, (int)player_absolute_index, now_tick, me->unit_index,
            my_pos, my_unit->object.translational_velocity);
    float diversion_yaw = 0.0f;
    bool optional_step = !sidestepping && !dodging && under_pressure && route_active && on_ground &&
        !direct_entry && !brain.launched && !brain.leap_kind && !brain.leap_go &&
        now_tick >= brain.leap_until_tick && brain.stuck_escape_ticks <= 0 &&
        !nav_node_on_object(brain.route_step_node) && !nav_node_on_object(brain.route_from_node) &&
        vec_dist_sq(my_pos, travel_destination) > 2.5f * 2.5f &&
        (!task_goto || task_dist > 3.0f) && best_enemy_dist > 1.4f &&
        !bot_ab_off(player_absolute_index, _bot_ab_dodge);
    bool vulnerable = recently_hit || enemies_visible_count > 1 || (delivery && !response.ahead);
    // A short pause behind actual cover lets a trailing teammate catch up.
    // Leaving shelter, an urgent clock, a fresh hit or a hazard cancels it.
    waiting_screen = optional_step && delivery && !hurry && team_game &&
        now_tick - brain.last_damage_tick > 5 && !best_enemy_unit &&
        travel_wait_for_screen(brain, (int)player_absolute_index, now_tick, my_pos);
    if (!waiting_screen)
        response.wait_until = 0;
    // A deliberate pause at takeoff is not a stall. Dodges still win.
    waiting_screen |= waiting_landing && !dodging && !sidestepping && !running_to_cover;
    diverting = optional_step && !waiting_screen && travel_manoeuvre(brain, (int)player_absolute_index,
        now_tick, me->unit_index, my_pos, nav_target, vulnerable, hurry, &diversion_yaw);
    if (!optional_step)
        response.move_until = 0;
    // What is moving the bot this tick: 1 grenade dodge, 2 cover run, 3 fight spot, 4 fight, 5 unsticking, 6 travel,
    // 7 closing in by the route, 8 travel with contact, 9 vehicle escape,
    // 10 tactical step, 11 briefly waiting for a screen behind cover.
    if (now_tick - brain.stuck_last_tick > 45)
        brain.stuck_escape_ticks = 0;
    escaping = route_active && brain.stuck_escape_ticks > 0;
    move_branch = sidestepping ? 9 : waiting_screen ? 11 : diverting ? 10 : dodging ? 1 :
        running_to_cover ? 2 : escaping ? 5 : to_fight_spot ? 3
        : approach_by_route ? 7 : travel_with_contact ? 8 : best_enemy_unit ? 4 : has_nav_target ? 6 : 0;
    if (move_branch != brain.dbg_branch_last && brain.dbg_branch_switch < 250)
        brain.dbg_branch_switch++;
    brain.dbg_branch_last = (unsigned char)move_branch;
    g_strike_tick = now_tick;
    brain.last_pos = my_pos;
    if (on_ground) {
        brain.ground_pos = my_pos;
        brain.ground_tick = now_tick;
        brain.ground_branch = move_branch;
    }

    // Keep this ID even if the recovery below clears the route first.
    const int path_lane = route_active && brain.route_idx >= 0 && brain.route_idx < brain.route_len
        ? brain.route_lanes[brain.route_idx] : 0;
    moving_lane = nav_lane_get(path_lane, brain.route_from_node, brain.route_step_node) ? path_lane : 0;
    active_phys_cross = (has_tx_exec && (tx_exec.in_takeoff_zone || tx_exec.backing_up || tx_exec.committed)) ||
        (tx_committed && motion_tx_get(bot_slot)->kind >= _motion_tx_hop &&
         motion_tx_get(bot_slot)->kind <= _motion_tx_gap);
    // Dodge a live grenade before committing to an exit. Once airborne,
    // finish steering to the tested landing rather than changing direction.
    if (spawn_exit && dodging && on_ground && !g_spawn_audit.lives[bot_slot].drive.airborne) {
        g_spawn_audit.lives[bot_slot].drive = {};
        spawn_exit = false;
    }
    if (spawn_exit) {
        move_fwd = spawn_input.x*cosf(brain.yaw) + spawn_input.y*sinf(brain.yaw);
        move_left = spawn_input.y*cosf(brain.yaw) - spawn_input.x*sinf(brain.yaw);
        if (spawn_input.jump) do_jump(_bot_jump_ledge,16,true);
    } else if (waiting_screen) {
        move_fwd = move_left = 0.0f;
    } else if (sidestepping || diverting) {
        float rel = angle_diff(brain.yaw, sidestepping ? response.sidestep_yaw : diversion_yaw);
        move_fwd = cosf(rel);
        move_left = sinf(rel);
        if (sidestepping) {
            dodging = true;
            brain.leap_go = false;
        }
    } else if (dodging) {
        float ax = my_pos.x - hazard->pos.x;
        float ay = my_pos.y - hazard->pos.y;
        float alen = sqrtf(ax * ax + ay * ay);
        float away_yaw = (alen > 0.05f) ? atan2f(ay, ax) : wrap_yaw(brain.yaw + k_pi);
        // Straight away from it, or off to either side if a wall or a drop is in the way. Better to take the
        // grenade than to run off the edge of the map.
        static const float k_offsets[5] = { 0.0f, 0.87f, -0.87f, 1.57f, -1.57f };
        real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.55f };
        float best_clear = -1.0f;
        float best_yaw = away_yaw;
        for (int o = 0; o < 5; o++) {
            float a = away_yaw + k_offsets[o];
            if (!ground_toward(a, 1.1f, 2.0f) || !ground_toward(a, 2.2f, 2.0f))
                continue;
            real_vector3d probe = { cosf(a) * 2.2f, sinf(a) * 2.2f, 0.0f };
            float t = 1.0f;
            bool hit = bot_ray_solid(chest, probe, me->unit_index, &t);
            float clear = hit ? t : (1.3f - fabsf(k_offsets[o]) * 0.12f);
            if (clear > best_clear) {
                best_clear = clear;
                best_yaw = a;
            }
        }
        if (best_clear > 0.0f) {
            float rel = angle_diff(brain.yaw, best_yaw);
            move_fwd = cosf(rel);
            move_left = sinf(rel);
            if (now_tick >= brain.jump_cooldown_tick && alen < hazard->radius - 0.3f && best_clear > 0.45f)
                do_jump(_bot_jump_grenade, 40);
        }
    } else if (running_to_cover) {
        // Run for cover (the aim stays on the enemy if one is in view, so the bot shoots back as it goes).
        const bool local = brain.cover_node < 0 && vec_dist_sq(nav_target, brain.cover_pos) < 0.01f;
        float hdist = walk_toward(nav_target, active_phys_cross ? 0.08f : local ? k_local_cover_stop : 0.45f);
        trying_to_travel = (hdist > 0.8f);
        // Leaving a fight under fire: one jump on the way out makes the last shots harder to land.
        if (now_tick - brain.retreat_started_tick < 20 && now_tick - brain.last_damage_tick <= 10 &&
            hdist > 2.0f && now_tick >= brain.jump_cooldown_tick && bot_rand_float() < 0.12f * skill.jump_combat_chance)
        {
            do_jump(_bot_jump_evade, 70);
        }
    } else if (escaping) {
        brain.stuck_escape_ticks--;
        // Walk straight toward the verified open escape direction!
        float rel = angle_diff(brain.yaw, brain.stuck_escape_yaw);
        move_fwd = cosf(rel);
        move_left = sinf(rel);
        if (!ground_toward(brain.stuck_escape_yaw, 0.8f, motion_escape_drop(brain.stuck_streak)))
        {
            move_fwd = 0.0f;
            move_left = 0.0f;
            brain.stuck_escape_ticks = 0;
        } else if (brain.stuck_streak >= 2 && brain.stuck_escape_ticks == 17 && now_tick >= brain.jump_cooldown_tick &&
            jump_lands(brain.stuck_escape_yaw, 0))
        {
            do_jump(_bot_jump_unstick, 22, true); // wedged: jump clear
        }
        // Only jump forward if there's a low step in front of our escape direction, never blindly backwards.
        if (brain.stuck_escape_ticks == 12 && move_fwd > 0.5f && now_tick >= brain.jump_cooldown_tick)
            do_jump(_bot_jump_unstick, 22);
    } else if (to_fight_spot || approach_by_route) {
        float hdist = walk_toward(nav_target, active_phys_cross ? 0.08f : 0.3f);
        trying_to_travel = (hdist > 0.8f);
        if (hdist > 1.5f && !carried && !brain.surf_on && !active_phys_cross && now_tick >= brain.no_cut_until_tick)
            move_left = clampf(move_left + (float)brain.strafe_dir * 0.30f, -1.0f, 1.0f);
    } else if (best_enemy_unit && !travel_with_contact) {
        bool i_am_weak = (retreating || (cur_shield <= 0.12f && foe_shield > 0.35f));
        // Press a nearly-dead enemy rather than letting them get away, unless the bot is in worse shape.
        bool press = (enemy_weak && !i_am_weak &&
            (cur_shield > 0.35f - 0.12f * temper.bold || foe_shield < cur_shield) &&
            best_enemy_dist < 14.0f + 4.0f * temper.bold);
        float ideal_dist = stand_ideal;
        float strafe_scale = brain.strafe_active ? 1.0f : 0.25f;
        bool back_smack_chance = (!in_vehicle && best_threat.vehicle == NONE && best_threat.facing < -0.50f &&
            best_enemy_dist < 3.6f && !i_am_weak && (!wep_use.headshot_through_shields || best_enemy_dist < 2.2f));
        bool melee_want_jump = false;

        if (holding_melee_only) {
            bool under_fire_m = (now_tick - brain.last_damage_tick) <= 12;
            bot_melee_footsies_move(now_tick, brain, skill, wep_use, enemy_wep_use, best_enemy_dist,
                best_threat.facing, cur_shield, under_fire_m, blade_sense, &move_fwd, &move_left, &melee_want_jump);
        } else if (back_smack_chance) {
            // Enemy's back is turned nearby: close straight in for an instant Halo 3 back-smack!
            move_fwd = 1.0f;
            move_left = 0.0f;
        } else if (press) {
            move_fwd = 1.0f;
            move_left = (float)brain.strafe_dir * 0.50f * strafe_scale;
        } else if (i_am_weak && stand.set && vec_dist_2d(my_pos, stand.hide) < 3.2f && vec_dist_2d(my_pos, stand.hide) > 0.3f) {
            // Shields popped with its corner beside it: round that.
            const float rel = angle_diff(brain.yaw, atan2f(stand.hide.y - my_pos.y, stand.hide.x - my_pos.x));
            move_fwd = cosf(rel);
            move_left = sinf(rel);
        } else if (i_am_weak) {
            // Shields popped and no cover to run to -> angle diagonally backward/sideways!
            move_fwd = -0.80f;
            move_left = (float)brain.strafe_dir * 0.85f;
        } else if (best_enemy_dist > ideal_dist + 1.8f) {
            move_fwd = 0.90f;
            move_left = (float)brain.strafe_dir * (brain.strafe_style == 1 ? 0.65f : 0.85f) * strafe_scale;
        } else if (best_enemy_dist < ideal_dist - 1.4f && best_enemy_dist > 1.6f) {
            move_fwd = -0.55f;
            move_left = (float)brain.strafe_dir * 0.95f * strafe_scale;
        } else {
            // Mid-range duel: diagonal push/pull mixed with crisp full-speed strafe!
            move_fwd = (brain.strafe_style == 1) ? 0.45f : ((brain.strafe_style == 2) ? -0.25f : 0.20f);
            move_fwd = clampf(move_fwd + 0.25f * temper.bold, -0.6f, 0.8f);
            move_left = (float)brain.strafe_dir * 1.0f * strafe_scale;
        }

        // Corner peek-shooting: with a precision/explosive weapon at mid-long range next to a solid corner
        // (wall on one side, open on the other), rhythmically peek out to shoot and dip back behind the corner!
        const bool at_stand = (stand.set && stand.reached && vec_dist_2d(my_pos, stand.fire) <= 1.8f);
        if (!holding_melee_only && !in_vehicle && !press && !back_smack_chance && !at_stand &&
            best_enemy_dist > 5.0f && (!wep_use.automatic || wep_use.explosive))
        {
            float cy_p = cosf(brain.yaw), sy_p = sinf(brain.yaw);
            real_point3d chest_p = { my_pos.x, my_pos.y, my_pos.z + 0.55f };
            real_vector3d l_ray = { -sy_p * 1.45f, cy_p * 1.45f, 0.0f };
            real_vector3d r_ray = { sy_p * 1.45f, -cy_p * 1.45f, 0.0f };
            bool wall_l = bot_ray_solid(chest_p, l_ray, me->unit_index, 0);
            bool wall_r = bot_ray_solid(chest_p, r_ray, me->unit_index, 0);
            if (wall_l != wall_r) {
                int cover_side = wall_l ? 1 : -1; // +1 = wall is to our left, -1 = wall is to our right
                if (now_tick >= brain.peek_until_tick) {
                    // Alternate peeking out (~0.45s) and dipping behind cover (~0.35s) — tuck longer if hurt or reloading.
                    bool tuck = (brain.peek_dir != cover_side) || needs_reload || (can_recharge && cur_shield < 0.45f);
                    brain.peek_dir = tuck ? cover_side : -cover_side;
                    brain.peek_until_tick = now_tick + (tuck ? 11 + (long)(bot_rand() % 6u) : 13 + (long)(bot_rand() % 8u));
                }
                move_left = (float)brain.peek_dir * 0.90f;
                if (move_fwd > 0.2f)
                    move_fwd = 0.0f;
            } else {
                brain.peek_dir = 0;
            }
        }

        if (!holding_melee_only && !press && !i_am_weak) {
            // High ground is worth keeping: shooting down at someone within the weapon's reach, do not walk down
            // to them. The same goes for a position the bot chose to hold.
            float reach = wep_reach;
            bool above = (my_pos.z > enemy_pos.z + 0.7f && best_enemy_dist < reach);
            bool holding_here = (now_tick < brain.hold_until_tick && brain.hold_node >= 0 &&
                brain.hold_node < g_nav.count && best_enemy_dist < reach);
            if ((above || holding_here || at_stand) && move_fwd > 0.0f)
                move_fwd = 0.0f;
            if (task_inside && (task.area || duty == _dir_return)) {
                // In the hill (the territory, the goal): the fight stays in it. A step that would take the bot out
                // is turned back toward the middle.
                float cy = cosf(brain.yaw), sy = sinf(brain.yaw);
                float wx = move_fwd * cy - move_left * sy, wy = move_fwd * sy + move_left * cy;
                real_point3d next = { my_pos.x + wx * 0.8f, my_pos.y + wy * 0.8f, my_pos.z };
                if (task.area ? !obj_in_area(task.area, next) : vec_dist_sq(next, task.pos) >= task.radius*task.radius) {
                    float rel = angle_diff(brain.yaw, atan2f(task.pos.y - my_pos.y, task.pos.x - my_pos.x));
                    float speed = duty == _dir_return ? clampf(task_dist,0.0f,0.7f) : 0.8f;
                    move_fwd = cosf(rel) * speed;
                    move_left = clampf(sinf(rel) * speed + (duty == _dir_return ? 0.0f : (float)brain.strafe_dir*0.3f), -1.0f, 1.0f);
                }
            }
            if (holding_here || at_stand) {
                // Drifted off the held spot while strafing: work back toward it.
                // (Closer in at a corner, or the strafing takes it out into the open.)
                const real_point3d &hp = at_stand ? stand.fire : g_nav.nodes[brain.hold_node].pos;
                const float drift = at_stand ? 0.8f : 1.6f;
                float hx = hp.x - my_pos.x, hy = hp.y - my_pos.y;
                if (hx * hx + hy * hy > drift * drift) {
                    float rel = angle_diff(brain.yaw, atan2f(hy, hx));
                    move_fwd = cosf(rel) * 0.8f;
                    move_left = clampf(sinf(rel) * 0.8f + (float)brain.strafe_dir * 0.3f, -1.0f, 1.0f);
                }
            }
        }

        // Check side/rear wall clearance during combat so we never strafe or backpedal into a Forge crate!
        if (!in_vehicle) {
            float cy = cosf(brain.yaw), sy = sinf(brain.yaw);
            real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.55f };
            // About to strafe into a wall or crate: go the other way. With a wall close on both sides (a corridor,
            // a doorway, inside a container) there is no room to strafe at all, so dance forward and back
            // instead. Flipping every tick between two walls is what made bots shake side to side.
            if (fabsf(move_left) > 0.2f) {
                float side = (move_left > 0.0f) ? 1.0f : -1.0f;
                real_vector3d side_ray = { -side * sy * 0.60f, side * cy * 0.60f, 0.0f };
                if (bot_ray_solid(chest, side_ray, me->unit_index, 0)) {
                    real_vector3d other_ray = { side * sy * 0.60f, -side * cy * 0.60f, 0.0f };
                    if (bot_ray_solid(chest, other_ray, me->unit_index, 0)) {
                        move_left = 0.0f;
                        if (!holding_melee_only && !i_am_weak)
                            move_fwd = (brain.strafe_dir > 0) ? 0.85f : -0.70f;
                    } else {
                        brain.strafe_dir = -brain.strafe_dir;
                        brain.strafe_switch_tick = now_tick + 14 + (long)(bot_rand() % 14u);
                        move_left = -move_left;
                    }
                }
            }
            // Check rear clearance if backpedaling; stop backing into walls!
            if (move_fwd < -0.2f) {
                real_vector3d back_ray = { -cy * 0.85f, -sy * 0.85f, 0.0f };
                if (bot_ray_solid(chest, back_ray, me->unit_index, 0))
                    move_fwd = 0.25f;
            }
            // Do not strafe or back off a ledge mid-fight: keep to ground that is there.
            float wx = move_fwd * cy - move_left * sy;
            float wy = move_fwd * sy + move_left * cy;
            float wlen = sqrtf(wx * wx + wy * wy);
            if (wlen > 0.2f) {
                // Chasing down a nearly dead enemy the bot will follow them off a drop it can survive, but not
                // off the map.
                float allowed_drop = press ? 3.0f : 1.25f;
                if (!ground_toward(atan2f(wy, wx), 0.9f, allowed_drop)) {
                    // Wanted to get closer and the straight way is off a ledge: go round (section 3, next tick).
                    if (move_fwd > 0.3f)
                        brain.approach_route_until_tick = now_tick + 60;
                    brain.strafe_dir = -brain.strafe_dir;
                    brain.strafe_switch_tick = now_tick + 14 + (long)(bot_rand() % 14u);
                    move_left = -move_left;
                    if (move_fwd < 0.0f || press)
                        move_fwd = 0.0f;
                    // The other way is no better: sidestep along the edge, whichever way there is ground, and only
                    // failing that stand still.
                    float back_yaw = brain.yaw + atan2f(move_left, move_fwd);
                    if ((fabsf(move_left) > 0.1f || fabsf(move_fwd) > 0.1f) && !ground_toward(back_yaw, 0.9f, allowed_drop)) {
                        move_fwd = 0.0f;
                        if (fabsf(move_left) < 0.1f)
                            move_left = (float)brain.strafe_dir;
                        float side = (move_left > 0.0f) ? 1.5708f : -1.5708f;
                        if (!ground_toward(brain.yaw + side, 0.9f, allowed_drop)) {
                            move_left = -move_left;
                            if (!ground_toward(brain.yaw - side, 0.9f, allowed_drop))
                                move_left = 0.0f;
                        }
                    }
                }
            }
        }

        // Jumping in a fight is a decision, not a twitch. A bot jumps to throw off someone who is landing shots
        // on it at short to medium range, in a point-blank scrap where a jump wins the melee, or to hop-evade
        // a Gravity Hammer / closing fire in melee footsies, and then not again for a couple of seconds.
        if (holding_melee_only && melee_want_jump && !in_vehicle && now_tick >= brain.jump_cooldown_tick) {
            do_jump(_bot_jump_close_fight, 45 + (long)(bot_rand() % 25u));
        } else if (!holding_melee_only && !in_vehicle && best_enemy_dist > 1.2f && move_fwd >= -0.15f &&
            now_tick >= brain.jump_cooldown_tick &&
            !(wep_use.charge_kind == _bot_charge_auto_fire && primary_weapon && primary_weapon->triggers[0].state == 1))
        {
            bool under_fire = (now_tick - brain.last_damage_tick) <= 10 &&
                !bot_ab_off(player_absolute_index, _bot_ab_evade_jump);
            float chance = 0.0f;
            int reason = 0;
            if (under_fire && best_enemy_dist < 9.0f) {
                chance = 0.045f * skill.jump_combat_chance;
                reason = _bot_jump_evade;
            }
            if (best_enemy_dist < 2.6f && reaction_ready) {
                chance += 0.05f * skill.jump_combat_chance;
                if (!reason)
                    reason = _bot_jump_close_fight;
            }
            if (reason && bot_rand_float() < chance) {
                do_jump(reason, 60 + (long)(bot_rand() % 30u));
                if (bot_rand_float() < skill.crouch_strafe_chance)
                    brain.gandhi_crouch_until_tick = now_tick + 11; // Classic Halo 3 Gandhi-hop!
            }
        }
        if (now_tick < brain.gandhi_crouch_until_tick && !in_vehicle)
            flags |= (1UL << 0); // Held crouch: mid-air (Gandhi-hop) or a dip at the start of a strafe
    } else if (has_nav_target) {
        float hdist = walk_toward(nav_target, direct_entry ? 0.06f : (active_phys_cross ? 0.08f : (holding ? 0.30f : 0.35f)));
        trying_to_travel = (!holding && hdist > 0.8f);
        // Standing over or under the waypoint it is walking to, on another floor, is not having got there: it is
        // not getting there, and is dealt with as being stuck is (the leg is given up and another way found).
        if (!holding && brain.route_step_node >= 0 && fabsf(nav_target.z - my_pos.z) >= 1.0f)
            trying_to_travel = true;
        // Over the spot but still well above or below it (on a lip over a drop, on a box beside the waypoint): not
        // there yet, so standing still here counts as stuck and the bot works its way off.
        if (!holding && brain.route_step_node >= 0 && fabsf(nav_target.z - my_pos.z) >= 0.45f)
            trying_to_travel = true;
        // Right over or under it, for a third of a second: there is no walking to it from here (whatever the graph
        // says: a floor in between). That link goes, every waypoint stacked over or under the bot here is left out
        // of its routes for a while, and the way is planned again at once, rather than pacing about over the spot
        // until it counts as stuck.
        bool over_under = (!holding && !moving_lane && !brain.surf_on && brain.leap_kind == 0 &&
            brain.route_step_node >= 0 && brain.route_step_node < g_nav.count &&
            vec_dist_2d(my_pos, g_nav.nodes[brain.route_step_node].pos) < 2.0f &&
            fabsf(g_nav.nodes[brain.route_step_node].pos.z - my_pos.z) >= 1.2f &&
            !bot_ab_off(player_absolute_index, _bot_ab_plan));
        if (!over_under) {
            brain.overunder_tick = 0;
        } else if (brain.overunder_tick == 0) {
            brain.overunder_tick = now_tick;
        } else if (now_tick - brain.overunder_tick >= 10) {
            int step = brain.route_step_node;
            int prev = brain.route_from_node;
            if (prev < 0 && brain.route_idx > 0 && brain.route_idx < brain.route_len)
                prev = brain.route_nodes[brain.route_idx - 1];
            bool removed = false;
            if (prev >= 0 && prev < g_nav.count && fabsf(g_nav.nodes[prev].pos.z - my_pos.z) < 1.0f) {
                nav_strike_edge(prev, step);
                removed = nav_strike_edge(prev, step);
            }
            int blocked = 0;
            for (int i = 0; i < g_nav.count && blocked < 6; i++) {
                const real_point3d &np = g_nav.nodes[i].pos;
                if (g_nav.nodes[i].kind != 5 && vec_dist_2d(np, my_pos) < 3.0f && fabsf(np.z - my_pos.z) >= 1.2f &&
                    !bot_node_unreachable(&brain, i, now_tick))
                {
                    bot_unreach_note(brain, i, now_tick);
                    blocked++;
                }
            }
            tele_event(now_tick, player_absolute_index, "unreach", step, 10 + (removed ? 1 : 0) + blocked * 100);
            brain.overunder_tick = 0;
            brain.route_tick = 0;
            brain.route_len = 0;
            brain.stuck_check_pos = my_pos;
            brain.stuck_check_tick = now_tick;
            brain.stuck_travel_ticks = 0;
        }
        // Now and then a player on the move hops for no reason at all. Rarely: about twice a minute.
        if (!in_vehicle && !holding && move_fwd > 0.7f && hdist > 3.0f && now_tick >= brain.jump_cooldown_tick &&
            bot_rand_float() < 0.0012f)
        {
            do_jump(_bot_jump_idle, 90);
        }
    }

    // A planned jump (a ledge, a railing, a gap: g_nav_special), from the take-off point once aligned with the landing.
    // Mid-air crouch-tuck is driven by the committed crossing timer so takeoff keeps full standing run speed.
    if (brain.leap_go && !in_vehicle && on_ground && !waiting_screen && !dodging && !sidestepping && !escaping &&
        now_tick - brain.leap_tick > 16) {
        const real_point3d &jump_aim = has_tx_exec ? tx_exec.aim_target : brain.leap_land;
        float jdx = jump_aim.x - my_pos.x, jdy = jump_aim.y - my_pos.y;
        if (jdx * jdx + jdy * jdy < 0.04f * 0.04f) {
            jdx = brain.leap_land.x - brain.leap_takeoff.x;
            jdy = brain.leap_land.y - brain.leap_takeoff.y;
        }
        float to_land = atan2f(jdy, jdx);
        float align_tol = has_tx_exec ? tx_exec.align_tol : 0.5f;
        // Going that way is what counts, not looking that way (the eyes may be on a corner or an enemy).
        bool going_there = (fabsf(move_fwd) > 0.3f || fabsf(move_left) > 0.3f) &&
            fabsf(angle_diff(brain.yaw + atan2f(move_left, move_fwd), to_land)) < align_tol;
        const bool aligned = going_there || fabsf(angle_diff(brain.yaw, to_land)) < align_tol;
        // The last periodic check may predate a vehicle rolling into the
        // arc. Stop before the lip instead of spending a jump on it.
        if (aligned && moving_lane && !tx_committed &&
            !nav_lane_ready(bot_slot, moving_lane, me->unit_index, now_tick, tx_phys, true)) {
            motion_tx_clear(bot_slot);
            brain.route_tick = 0;
            brain.route_len = 0;
            brain.route_step_node = -1;
            brain.leap_until_tick = 0;
            brain.leap_go = false;
            brain.leap_kind = 0;
            move_fwd = move_left = 0.f;
        } else if (aligned) {
            if (fabsf(move_fwd) <= 0.3f && fabsf(move_left) <= 0.3f) {
                float rel = angle_diff(brain.yaw, to_land);
                move_fwd = cosf(rel);
                move_left = sinf(rel);
            }
            do_jump(_bot_jump_ledge, 16, true);
            motion_tx_note_jump(bot_slot, me->unit_index, now_tick, my_pos, &tx_phys);
            if (moving_lane)
                tele_event(now_tick, bot_slot, "lanejump", moving_lane, (long)(vec_dist_2d(my_pos, brain.leap_takeoff) * 100.f));
            brain.leap_tick = now_tick;
            brain.leap_until_tick = now_tick + (has_tx_exec ? tx_exec.leap_window_ticks : 30);
            brain.gandhi_crouch_until_tick = 0;
            tele_event(now_tick, player_absolute_index, "leap", brain.leap_kind,
                (long)(vec_dist_2d(my_pos, brain.leap_land) * 100.0f));
        }
    }
}
