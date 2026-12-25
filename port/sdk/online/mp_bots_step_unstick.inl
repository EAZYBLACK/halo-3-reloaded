// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Noticing that it gets nowhere, and what to do about it.
void s_bot_now::unstick()
{
    // Walking the floor's line, and not yet where it leads: trying to get somewhere, whatever the corner in front says.
    if (brain.surf_on && !holding && vec_dist_2d(my_pos, brain.surf_goal) > 0.6f)
        trying_to_travel = true;
    if (route_active && !in_vehicle) {
        if (brain.surf_on)
            g_surf_ticks_on++;
        else
            g_surf_ticks_off++;
    }

    // Smart 8-Way Stuck Detection & Recovery (every ~0.85s).
    // Riding a vertical grav lift or man cannon moves vertically/ballistically: never flag that as horizontally stuck.
    on_portal_ride = (brain.launched || (my_unit && now_tick >= my_unit->unit.last_in_phantom_volume_time &&
        now_tick - my_unit->unit.last_in_phantom_volume_time <= 8));
    if (in_vehicle || on_portal_ride) {
        brain.motion.have_foothold = false;
        brain.motion.have_previous = false;
    } else if (on_ground && brain.stuck_escape_ticks <= 0) {
        motion_footing(brain.motion, my_pos);
    }
    // A run-up can fill the 26-tick walking window just as we leave the lip.
    // Let the bounded crossing deadline handle a wedge during flight. Do not
    // spend a pre-jump recovery window steering sideways in mid-air.
    const auto &active_move = *motion_tx_get(bot_slot);
    const bool crossing_flight = motion_tx_committed(bot_slot, now_tick) &&
        active_move.kind >= _motion_tx_hop && active_move.kind <= _motion_tx_gap &&
        (!on_ground || (active_move.jump_tick > 0 && active_move.jump_tick == now_tick));
    if (crossing_flight)
        brain.stuck_travel_ticks = 0;
    walking_route = route_active && !spawn_exit && !crossing_flight && !holding && !waiting_screen && on_ground && !in_vehicle && !on_portal_ride &&
        !dodging && brain.stuck_escape_ticks <= 0 && brain.leap_kind == 0 && now_tick >= brain.leap_until_tick;
    const bool entering = intent_kind == _intent_objective && task.kind == _bot_task_stand && !task_inside;
    bool pacing = motion_loop(brain.motion.foot, now_tick, walking_route &&
        (entering || vec_dist_sq(my_pos, travel_destination) > 2.25f), my_pos, travel_destination, false);
    // Independent detection for repeated false success / lack of displacement during active travel,
    // without depending on the ordinary stuck gate and without penalizing intentional holds or combat.
    {
        const bool nav_travel_expected = route_active && !spawn_exit && !crossing_flight && !holding && !waiting_screen && !sidestepping &&
            !dodging && !diverting && !in_vehicle && !on_portal_ride && !riding_lift &&
            !best_enemy_unit && !retreating && brain.mode != _bot_mode_hold &&
            now_tick - brain.last_damage_tick > 20 && brain.stuck_escape_ticks <= 0 &&
            (entering || vec_dist_sq(my_pos, travel_destination) > 2.25f ||
             fabsf(my_pos.z - travel_destination.z) >= 0.85f);
        if (record && nav_travel_expected) record->state|=64;
        int stall_from = brain.route_from_node;
        int stall_to = brain.route_step_node;
        if (stall_from < 0 && brain.route_idx > 0 && brain.route_idx < brain.route_len)
            stall_from = brain.route_nodes[brain.route_idx - 1];
        if (stall_to < 0 && brain.route_idx >= 0 && brain.route_idx < brain.route_len && brain.route_nodes[0] >= 0)
            stall_to = brain.route_nodes[brain.route_idx];
        int delay_from = -1, delay_to = -1;
        int nav_stall = motion_stall_check(bot_slot, me->unit_index, now_tick, nav_travel_expected,
            my_pos, travel_destination, stall_from, stall_to, &delay_from, &delay_to);
        if (nav_stall != _motion_stall_none) {
            if (moving_lane)
                defer_lane();
            else if (delay_from >= 0 && delay_to >= 0)
                motion_delay_leg(brain.motion, delay_from, delay_to, now_tick);
            if (brain.surf_on)
                motion_delay_crossing(brain, my_pos, now_tick);
            tele_event(now_tick, bot_slot,
                nav_stall == _motion_stall_false_success ? "crossfalse" : "navstall",
                delay_from, delay_to);
            motion_tx_clear(bot_slot);
            motion_tx_discard_pending(bot_slot);
            brain.leap_kind = 0;
            brain.leap_go = false;
            brain.leap_until_tick = 0;
            brain.surf_on = false;
            brain.surf_pt_count = 0;
            brain.route_tick = 0;
            brain.route_len = 0;
            brain.route_step_node = -1;
            brain.route_from_node = -1;
            brain.no_cut_until_tick = now_tick + 120;
        }
    }
    // Getting nowhere: four seconds and not a world unit from where it was, with somewhere still to go, and not
    // holding a spot, fighting, falling back or riding. Whatever kept it still (a waypoint just over its head,
    // a stop short of a pad, a step it reads as "there"), that is being stuck, and is dealt with as such.
    {
        // (Off the ground counts too: a bot wedged on a lip the game takes for mid-air hangs there motionless. One
        // really in the air has moved well over a unit in four seconds.)
        bool idle_ok = holding || (best_enemy_unit && !route_active) || retreating || in_vehicle || on_portal_ride || !has_nav_target;
        // A corner can be under our feet even with most of the trip still ahead.
        bool far_to_go = (walking_route && brain.route_state == 1 && vec_dist_sq(my_pos, travel_destination) > 2.25f) ||
            (task.kind != _bot_task_none && vec_dist(my_pos, task.pos) > 3.0f) ||
            (brain.route_step_node >= 0 && vec_dist(my_pos, nav_target) > 0.6f);
        if (idle_ok || !far_to_go || brain.idle_watch_tick == 0 || now_tick < brain.idle_watch_tick ||
            vec_dist(my_pos, brain.idle_watch_pos) > 1.0f)
        {
            brain.idle_watch_pos = my_pos;
            brain.idle_watch_tick = now_tick > 0 ? now_tick : 1;
        } else if (now_tick - brain.idle_watch_tick > 120) {
            trying_to_travel = true;
            if (now_tick - brain.idle_watch_tick == 121) {
                if (g_bt.active && g_bt.authority && port_config_bot_telemetry() >= 1)
                    ++g_bt.movement.idle;
                brain.route_tick = 0; // (and the way is worked out again)
                tele_event(now_tick, player_absolute_index, "idlewake", brain.route_step_node,
                    (long)(vec_dist(my_pos, nav_target) * 100.0f));
            }
        }
    }
    if (trying_to_travel && !spawn_exit && !crossing_flight && !dodging && !waiting_screen && !on_portal_ride)
        brain.stuck_travel_ticks++;
    if (vec_dist_sq(my_pos, brain.stuck_from) < 1.0f) // (more is a teleporter, or a new life)
        brain.stuck_walked += vec_dist_2d(my_pos, brain.stuck_from);
    brain.stuck_from = my_pos;
    if (bot_tele_on() || (g_bt.active && g_bt.authority))
        travel_observe(brain, now_tick, player_absolute_index, my_pos, intent_kind, on_ground, in_vehicle);
    if (pacing || now_tick - brain.stuck_check_tick >= 26) {
        float moved = vec_dist(my_pos, brain.stuck_check_pos);
        // Stuck means having tried to walk somewhere for the whole of the last second and got nowhere. (A bot
        // that stood its ground in a fight for part of it is not stuck.)
        bool tried_throughout = (brain.stuck_travel_ticks >= 23);
        // One that walked all the while, and is back where it was, has turned round: nothing is in its way. If it is
        // still here after another second, then something is.
        const bool turned = tried_throughout && !pacing && moved < 0.42f && brain.stuck_walked > 0.7f && !brain.stuck_turned &&
            !bot_ab_off(player_absolute_index, _bot_ab_stalls);
        brain.stuck_turned = turned;
        if (turned)
            tele_event(now_tick, player_absolute_index, "turned", intent_kind, move_branch);
        else
            brain.stuck_check_pos = my_pos;
        brain.stuck_check_tick = now_tick;
        brain.stuck_travel_ticks = 0;
        brain.stuck_walked = 0.0f;
        const int dbg[7] = { brain.dbg_cliff, brain.dbg_whisker, brain.dbg_vault, brain.dbg_edge, brain.dbg_replan,
            brain.dbg_retarget, brain.dbg_scrape };
        brain.dbg_cliff = brain.dbg_whisker = brain.dbg_vault = brain.dbg_edge = 0;
        brain.dbg_replan = brain.dbg_retarget = brain.dbg_scrape = 0;
        const int dbg_extra = (int)brain.dbg_branch_switch * 10 + (int)brain.dbg_stop_why;
        brain.dbg_branch_switch = 0;
        brain.dbg_stop_why = 0;
        if (pacing || (tried_throughout && moved < 0.42f && !turned && !on_portal_ride && !in_vehicle && !holding && !dodging)) {
            brain.motion.foot.last_tick = 0;
            bot_telemetry_note_stuck(my_pos);
            if (bot_tele_on() || (g_bt.active && g_bt.authority))
                travel_stall(brain, now_tick, player_absolute_index, my_pos, nav_target, intent_kind, pacing);
            if (pacing)
                tele_event(now_tick, player_absolute_index, "pacing", brain.route_from_node, brain.route_step_node);
            bool on_leg = route_active && bot_on_leg(my_pos, brain.route_from_node, brain.route_step_node, 1.0f);
            if (walking_route)
                motion_delay_crossing(brain, my_pos, now_tick);
            // Stuck in the same place as last time: each time running the bot tries harder to get out (a bigger
            // drop, then a jump, then anywhere that is not off the map), and gives up on the waypoint it cannot
            // get to.
            if (now_tick - brain.stuck_last_tick < 150 && vec_dist_2d(my_pos, brain.stuck_last_pos) < 2.0f)
                brain.stuck_streak++;
            else
                brain.stuck_streak = 1;
            brain.stuck_last_tick = now_tick;
            brain.stuck_last_pos = my_pos;
            // A repeated stall on foot is evidence against this approach,
            // even when the obstacle probes never classify it as a wall.
            if (reasoning==2 && walking_route && !moving_lane && brain.stuck_streak>=2 &&
                brain.route_step_node>=0 && brain.route_step_node==brain.stuck_last_step) {
                motion_delay_leg(brain.motion,brain.route_from_node,brain.route_step_node,now_tick);
                brain.route_tick=0;
                brain.surf_short_until=now_tick+150;
                brain.surf_on=false;
                brain.surf_pt_count=0;
            }
            float escape_drop = motion_escape_drop(brain.stuck_streak);
            // Immediately back off tight g_surf funnel cuts when corner-whiskers, scrapes, or edge-stops caused the stall,
            // and mark repeatedly edge-blocked steps unreachable on the first stall so bots never loop 3-10x!
            if (pacing || dbg[1] >= 6 || dbg[3] >= 6 || dbg[6] >= 8) {
                brain.surf_short_until = now_tick + 150;
                brain.surf_on = false;
                brain.surf_pt_count = 0;
                brain.route_tick = 0;
            }
            {
                int step = brain.route_step_node;
                if (step >= 0 && step < g_nav.count) {
                    const real_point3d &sp = g_nav.nodes[step].pos;
                    bool other_floor = (vec_dist_2d(my_pos, sp) < 2.5f && fabsf(sp.z - my_pos.z) >= 1.0f);
                    bool edge_blocked = (dbg[3] >= 12);
                    bool again = (step == brain.stuck_last_step && now_tick - brain.stuck_last_step_tick < 450);
                    // Keep the destination available from another side when only this approach failed.
                    if (!moving_lane && (other_floor || (!on_leg && !pacing && (edge_blocked || again))) &&
                        !bot_ab_off(player_absolute_index, _bot_ab_plan)) {
                        bot_unreach_note(brain, step, now_tick);
                        brain.route_tick = 0;
                        tele_event(now_tick, player_absolute_index, "unreach", step, other_floor ? 1 : (edge_blocked ? 3 : 2));
                    }
                }
                brain.stuck_last_step = step;
                brain.stuck_last_step_tick = now_tick;
            }
            // (A waypoint it is beside and level with, that is. One on the floor above is not at fault.)
            // (Not on a surveyed map: the waypoint is reached by the level's own rules; this bot leaves it out of its
            // routes for a while, above.)
            if (!pacing && brain.stuck_streak == 3 && brain.route_step_node >= 0 && !bot_nav_bake_enabled() && !g_nav.surveyed &&
                fabsf(g_nav.nodes[brain.route_step_node].pos.z - my_pos.z) < 1.3f &&
                vec_dist_2d(my_pos, g_nav.nodes[brain.route_step_node].pos) < 4.0f)
            {
                nav_kill_node(brain.route_step_node);
            }
            // Look for a way back onto connected floor, avoiding a direction that just failed.
            real_point3d chest = { my_pos.x, my_pos.y, my_pos.z + 0.55f };
            float best_open_t = -1.0f;
            float best_open_yaw = wrap_yaw(brain.yaw + k_pi * 0.5f);
            for (int dir = 0; dir < 8; dir++) {
                float ang = wrap_yaw(brain.yaw + (float)dir * (k_two_pi / 8.0f) + 0.39f);
                // Not off an edge: the most open way out of a corner is often the one with nothing under it.
                if (!ground_toward(ang, 0.9f, escape_drop) ||
                    (brain.stuck_streak < 4 && !ground_toward(ang, 1.8f, escape_drop)))
                {
                    continue;
                }
                real_vector3d probe = { cosf(ang) * 2.8f, sinf(ang) * 2.8f, 0.0f };
                float t = 1.0f;
                bool hit = bot_ray_solid(chest, probe, me->unit_index, &t);
                if (hit && t < 0.15f)
                    continue;
                float score = (hit ? t : 1.5f) + motion_escape_score(brain, my_pos, ang);
                if (score > best_open_t) {
                    best_open_t = score;
                    best_open_yaw = ang;
                }
            }
            brain.stuck_escape_yaw = best_open_yaw;
            brain.stuck_escape_ticks = (best_open_t >= 0.0f) ? 20 : 0;
            brain.goal_node = -1; // Pick a fresh route
            brain.hold_on_arrival = false;
            brain.route_tick = 0;
            brain.route_len = 0; // and plan the way afresh, not carrying on to the same waypoint
            brain.no_cut_until_tick = now_tick + 240;
            if (running_to_cover)
                brain.has_cover = false; // that cover cannot be reached: look for another
            brain.fight_spot_node = -1;
            // Distinguish a temporary obstruction from a failure on the route itself.
            bool dropped = false;
            if (moving_lane) {
                defer_lane();
            } else if (on_leg) {
                // A thing in the way (a vehicle, a crate, a player) is not the map's fault: the link closes while it
                // is there, and the map keeps it (mp_bots_terrain.inl). Only the level itself gets the link struck.
                long thing = NONE;
                bool by_player = false;
                if (nav_link_blocked_by_thing(brain.route_from_node, brain.route_step_node, me->unit_index,
                        player_absolute_index, &thing, &by_player))
                {
                    nav_tmp_cut(brain.route_from_node, brain.route_step_node, thing, now_tick, by_player ? 90 : 900);
                    tele_event(now_tick, player_absolute_index, "blocked", by_player ? 2 : 1, brain.route_step_node);
                    dropped = true;
                } else {
                    motion_delay_leg(brain.motion, brain.route_from_node, brain.route_step_node, now_tick);
                    if (!pacing) // A loop alone is no evidence against the shared graph.
                        dropped = nav_strike_edge(brain.route_from_node, brain.route_step_node);
                }
            }
            tele_event(now_tick, player_absolute_index, "stuck", brain.mode, dropped ? 1 : 0);
            if (bot_tele_on()) {
                // What is in the way, toward where the bot was going: at knee, chest and jump height (how far
                // along a 1.15 wu probe, -1 nothing), whether there is ground that way, how near the nearest other
                // player is, and how hard the bot was pushing the stick.
                float tyaw = atan2f(nav_target.y - my_pos.y, nav_target.x - my_pos.x);
                real_vector3d probe = { cosf(tyaw) * 1.15f, sinf(tyaw) * 1.15f, 0.0f };
                int hits[3];
                static const float k_heights[3] = { 0.28f, 0.68f, 0.90f };
                for (int h = 0; h < 3; h++) {
                    real_point3d o = { my_pos.x, my_pos.y, my_pos.z + k_heights[h] };
                    float t = 1.0f;
                    hits[h] = bot_ray_solid(o, probe, me->unit_index, &t) ? (int)(t * 115.0f) : -1;
                }
                float nearest_other = 99.0f;
                c_data_iterator<player_datum> oit;
                oit.begin(players);
                while (oit.next()) {
                    player_datum *other = oit.get_datum();
                    if (!other || other == me || other->unit_index == NONE)
                        continue;
                    object_datum *ou = (object_datum *)object_try_and_get_unsafe_and_verify_type(other->unit_index, _object_mask_unit);
                    if (ou && vec_dist(ou->relative_position, my_pos) < nearest_other)
                        nearest_other = vec_dist(ou->relative_position, my_pos);
                }
                // A finer look: rays every tenth of a world unit of height from the shins to above the head (which of
                // them hit, as bits, lowest first), and the same with the line-of-sight test the bots see with.
                int band = 0, band_los = 0;
                for (int h = 0; h < 12; h++) {
                    real_point3d o = { my_pos.x, my_pos.y, my_pos.z + 0.10f + 0.10f * (float)h };
                    if (bot_ray_solid(o, probe, me->unit_index, 0))
                        band |= 1 << h;
                    real_point3d to = { o.x + probe.i, o.y + probe.j, o.z };
                    if (!bot_has_los(o, to, me->unit_index, NONE))
                        band_los |= 1 << h;
                }
                // What it is that is in the way at chest height: the level (-1), or a thing: its type.
                collision_result thing_hit;
                int thing_type = -2;
                if (bot_ray_world(k_bot_world_solid_flags, { my_pos.x, my_pos.y, my_pos.z + 0.68f }, probe, me->unit_index, thing_hit)) {
                    const object_datum *thing = thing_hit.type == _collision_result_object && thing_hit.object_index != NONE ?
                        (const object_datum *)object_try_and_get_unsafe_and_verify_type(thing_hit.object_index, _object_mask_all) : 0;
                    thing_type = thing ? (int)thing->object_type : -1;
                }
                int speed = (int)(sqrtf(moved_vec.i * moved_vec.i + moved_vec.j * moved_vec.j) * 3000.0f);
                char line[448];
                csnzprintf(line, sizeof(line), "botsim X t=%ld p=%ld x=%d y=%d z=%d tx=%d ty=%d tz=%d from=%d step=%d br=%d kn=%d ch=%d ov=%d gr=%d pl=%d mv=%d streak=%d cliff=%d whisk=%d obst=%d edge=%d replan=%d retarget=%d scrape=%d band=%d los=%d sp=%d sf=%d pc=%d bsw=%d ob=%d\n",
                    now_tick, player_absolute_index, (int)(my_pos.x * 100.0f), (int)(my_pos.y * 100.0f),
                    (int)(my_pos.z * 100.0f), (int)(nav_target.x * 100.0f), (int)(nav_target.y * 100.0f),
                    (int)(nav_target.z * 100.0f), brain.route_from_node, brain.route_step_node, move_branch,
                    hits[0], hits[1], hits[2], ground_toward(tyaw, 0.75f, 3.6f) ? 1 : 0, (int)(nearest_other * 100.0f),
                    (int)(sqrtf(move_fwd * move_fwd + move_left * move_left) * 100.0f), brain.stuck_streak,
                    dbg[0], dbg[1], dbg[2], dbg[3], dbg[4], dbg[5], dbg[6], band, band_los, speed,
                    brain.surf_on ? 1 : 0, brain.surf_pt_count, dbg_extra, thing_type);
                bot_tele_out(line);
                // The floor toward where it was going, every fifth of a world unit out to 1.6: how far below the
                // bot's feet (hundredths; 999 none within 4), by the test the bots walk by and by the one the graph
                // was built with.
                {
                    char pf[320];
                    csnzprintf(pf, sizeof(pf), "botsim P t=%ld p=%ld", now_tick, player_absolute_index);
                    int pn = (int)strlen(pf);
                    for (int k = 1; k <= 8 && pn < (int)sizeof(pf) - 40; k++) {
                        float dist = 0.2f * (float)k;
                        real_point3d o = { my_pos.x + cosf(tyaw) * dist, my_pos.y + sinf(tyaw) * dist, my_pos.z + 0.62f };
                        real_vector3d down = { 0.0f, 0.0f, -4.62f };
                        float t1 = 1.0f, t2 = 1.0f;
                        int a = bot_ray_solid(o, down, me->unit_index, &t1) ? (int)((t1 * 4.62f - 0.62f) * 100.0f) : 999;
                        real_point3d o2 = { o.x, o.y, my_pos.z + 0.80f };
                        real_vector3d down2 = { 0.0f, 0.0f, -4.80f };
                        int b = bot_ray_static(o2, down2, &t2) ? (int)((t2 * 4.80f - 0.80f) * 100.0f) : 999;
                        csnzprintf(pf + pn, sizeof(pf) - pn, " %d/%d", a, b);
                        pn += (int)strlen(pf + pn);
                    }
                    if (pn < (int)sizeof(pf) - 2) {
                        pf[pn] = '\n';
                        pf[pn + 1] = 0;
                    }
                    bot_tele_out(pf);
                }
                // Nothing in the way and yet nowhere: the last second tick by tick (position and target relative
                // to where the bot is now, in hundredths; the way it pushed; the waypoint it was walking to).
                static int traces_left = 60;
                if (band == 0 && traces_left > 0) {
                    traces_left--;
                    char tr[1400];
                    csnzprintf(tr, sizeof(tr), "botsim T t=%ld p=%ld", now_tick, player_absolute_index);
                    int n = (int)strlen(tr);
                    for (int k = 1; k <= 26 && n < (int)sizeof(tr) - 48; k += 2) {
                        int slot = (int)((now_tick + k) % 26);
                        csnzprintf(tr + n, sizeof(tr) - n, " |%d,%d>%d,%d m%d,%d s%d b%d",
                            brain.dbg_tr_x[slot] - (int)(my_pos.x * 100.0f), brain.dbg_tr_y[slot] - (int)(my_pos.y * 100.0f),
                            brain.dbg_tr_tx[slot] - (int)(my_pos.x * 100.0f), brain.dbg_tr_ty[slot] - (int)(my_pos.y * 100.0f),
                            (int)brain.dbg_tr_mx[slot], (int)brain.dbg_tr_my[slot], (int)brain.dbg_tr_step[slot],
                            (int)brain.dbg_tr_br[slot]);
                        n += (int)strlen(tr + n);
                    }
                    if (n < (int)sizeof(tr) - 2) {
                        tr[n] = '\n';
                        tr[n + 1] = 0;
                    }
                    bot_tele_out(tr);
                }
            }
        }
    }
}
