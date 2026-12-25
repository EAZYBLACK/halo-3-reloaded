// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). The way to that destination: waypoints, crossings, and the line along the floor.
void s_bot_now::route()
{
    brain.mode = mode;

    // Getting to somewhere that cannot be walked to in a straight line (an objective, a fight, the last place an
    // enemy was seen, cover, a roaming destination): follow the waypoint graph. A route is planned and then
    // followed waypoint by waypoint; it is planned again when the destination moves to another waypoint, every
    // couple of seconds, when the stored part of it runs out, or when something else asks (route_tick = 0).
    // Once travel wins, looking at a contact must not silently replace the trip with a strafe.
    travel_with_contact = best_enemy_unit && has_nav_target && !holding &&
        intent_kind != _intent_none && intent_kind != _intent_engage;
    route_active = ((!best_enemy_unit || running_to_cover || to_fight_spot || approach_by_route || travel_with_contact) &&
        has_nav_target && !holding);
    travel_destination = nav_target;  // before the graph replaces it with the next corner
    brain.surf_on = false;
    {
        real_point3d feet = { my_pos.x, my_pos.y, my_pos.z + 0.3f };
        real_vector3d under = { 0.0f, 0.0f, -0.6f };
        on_ground = bot_ray_solid(feet, under, me->unit_index, 0, 0, record ? &record->ground_normal : nullptr);
        if (on_ground && !in_vehicle && bot_motor_airborne(my_unit))
            on_ground = false;
    }
    bot_slot = (int)(player_absolute_index & 15);
    tx_speed = 1.0f; tx_gravity = 1.0f;
    {
        auto *mt = me->player_traits.get_movement_traits();
        tx_speed = clampf(mt->get_speed(), 0.25f, 3.0f);
        tx_gravity = clampf(mt->get_gravity(), 0.25f, 3.0f);
    }
    tx_phys = motion_tx_default_phys(tx_speed, tx_gravity);
    if (g_phys.read) {
        float base_tg = g_phys.trait_gravity > 0.05f ? g_phys.trait_gravity : 1.0f;
        float base_ts = g_phys.trait_speed > 0.05f ? g_phys.trait_speed : 1.0f;
        float scale_g = (g_phys.gravity_scale > 0.05f && g_phys.gravity_scale < 5.0f)
            ? g_phys.gravity_scale / base_tg : 1.0f;
        float base_g = g_phys.gravity > 0.25f ? g_phys.gravity * scale_g : 4.17f;
        tx_phys.gravity = base_g * tx_gravity;
        if (g_phys.jump_velocity > 0.5f)
            tx_phys.jump_velocity = g_phys.jump_velocity;
        if (g_phys.run_speed > 0.5f)
            tx_phys.run_speed = (g_phys.run_speed / base_ts) * tx_speed;
        if (g_phys.stand_height > g_phys.crouch_height)
            tx_phys.tuck_height = g_phys.stand_height - g_phys.crouch_height;
    }
    tx_aborted = false;
    tx_landed = false;
    waiting_landing = false;
    tx_exec = {};
    has_tx_exec = false;
    const auto &previous_tx = *motion_tx_get(bot_slot);
    observed_lane = previous_tx.lane;
    was_entering = observed_lane && previous_tx.phase == _motion_tx_entry &&
        previous_tx.unit_index == me->unit_index;
    const bool was_airborne = previous_tx.ever_airborne;
    tracked_lane = nav_lane_get(previous_tx.lane, previous_tx.from_node, previous_tx.to_node);
    valid_lane = tracked_lane && (previous_tx.phase != _motion_tx_entry ||
        nav_lane_usable(*tracked_lane, now_tick, tx_phys.gravity, tx_phys.jump_velocity, tx_phys.run_speed, tx_phys.tuck_height));
    bool tx_valid = motion_tx_validate(bot_slot, me->unit_index, now_tick, in_vehicle, tx_speed, tx_gravity,
        my_pos, on_ground, brain.motion, &tx_aborted, &tx_landed, &tx_phys, valid_lane);
    if (observed_lane && (tx_landed || tx_aborted || (tx_valid && !was_airborne && previous_tx.ever_airborne)))
        nav_lane_observation(bot_slot, now_tick, observed_lane, me->unit_index, my_pos, tx_landed ? "land" : tx_aborted ? "abort" : "air");
    if (tx_aborted) {
        brain.route_tick = 0;
        brain.leap_until_tick = 0;
    }
    if (tx_landed) {
        brain.leap_until_tick = 0;
        brain.leap_go = false;
        brain.leap_kind = 0;
    }
    tx_committed = tx_valid && motion_tx_committed(bot_slot, now_tick);
    riding_lift = brain.leap_kind == _nav_special_lift && !in_vehicle &&
        (brain.launched || now_tick < brain.leap_until_tick) && my_pos.z > brain.leap_takeoff.z + 0.4f &&
        my_pos.z < brain.leap_land.z + (brain.launched ? 1.5f : 0.25f) &&
        vec_dist_2d(my_pos, brain.leap_takeoff) < 4.0f;
    // Resolve only the missing connector at the beginning of a life. A
    // verified landing hands the original objective back to normal routing.
    spawn_input = {};
    real_vector3d spawn_velocity = {(my_pos.x-brain.last_pos.x)/dt,(my_pos.y-brain.last_pos.y)/dt,0.0f};
    spawn_exit = spawn_drive_tick(bot_slot,me->unit_index,brain.spawn_tick,now_tick,my_pos,
        spawn_velocity,tx_phys,on_ground,!in_vehicle && !riding_lift && !tx_committed && !brain.launched,
        route_active && !task_inside && !running_to_cover &&
        (vec_dist_sq(my_pos,travel_destination) > 4.0f || fabsf(my_pos.z-travel_destination.z) > 0.85f),
        spawn_input,nav_target);
    direct_entry = !spawn_exit && !riding_lift && !tx_committed && route_active && !in_vehicle && !task_inside &&
        intent_kind == _intent_objective && task.kind == _bot_task_stand &&
        vec_dist_sq(nav_target, task.pos) < 0.25f && now_tick >= brain.no_cut_until_tick &&
        travel_enter_area(my_pos, me->unit_index, task, &nav_target);
    if (direct_entry || spawn_exit) {
        if (spawn_exit) {
            brain.route_tick = 0;
            brain.leap_until_tick = 0;
            brain.stuck_escape_ticks = 0;
        }
        brain.route_step_node = brain.route_from_node = -1;
        brain.leap_kind = 0;
        brain.leap_go = false;
        brain.route_len = 0;
        brain.route_state = 1;
        motion_tx_clear(bot_slot);
        motion_tx_discard_pending(bot_slot);
    } else if (riding_lift) {
        // Preserve the exit while the bot is between floors, even when its
        // destination changes or a normal route refresh comes due mid-ride.
        nav_target = brain.leap_land;
        brain.route_tick = 0;
        if (brain.route_from_node >= 0 && brain.route_step_node >= 0) {
            motion_tx_track(bot_slot, me->unit_index, now_tick, tx_speed, tx_gravity, brain.route_from_node,
                brain.route_step_node, _motion_tx_lift, brain.leap_takeoff, brain.leap_land, true, my_pos, on_ground);
        }
    } else if (route_active && g_nav.count > 0 &&
        (vec_dist_sq(my_pos, nav_target) > 2.25f || fabsf(my_pos.z - nav_target.z) >= 0.85f ||
         (tracked_lane && tx_valid) || (g_nav_lanes.count && vec_dist_sq(my_pos,nav_target) > .25f &&
             !nav_walk_clear(my_pos,nav_target,me->unit_index,.5f)))) {
        auto walkable_to = [&](const real_point3d &q, float max_drop) -> bool {
            return nav_walk_clear(my_pos, q, me->unit_index, max_drop);
        };
        // The furthest of the next few waypoints of the route that can be walked straight to with no step or drop
        // on the way: a person walks the line, not waypoint to waypoint. -1 when there is none beyond `first`.
        auto furthest_walkable = [&](int first, int last) -> int {
            if (now_tick < brain.no_cut_until_tick)
                return -1; // just got stuck taking one: something is in the way that cannot be seen
            // A clear line to a landing does not replace the takeoff or the ramp onto a deck.
            for (int k = first + 1; k <= last; ++k) {
                int a = brain.route_nodes[k - 1], b = brain.route_nodes[k];
                if (brain.route_lanes[k] || nav_special_find(a, b) || nav_node_on_object(a) != nav_node_on_object(b)) {
                    last = k - 1;
                    break;
                }
            }
            for (int k = last; k > first; k--) {
                bool level = true;
                real_point3d prev = my_pos;
                for (int j = first; j <= k && level; j++) {
                    const real_point3d &q = g_nav.nodes[brain.route_nodes[j]].pos;
                    level = (fabsf(q.z - prev.z) < 0.12f + 0.35f * vec_dist_2d(q, prev));
                    prev = q;
                }
                if (level && walkable_to(g_nav.nodes[brain.route_nodes[k]].pos, 0.5f))
                    return k;
            }
            return -1;
        };
        const float reach = clampf(g_nav.step * 0.4f, 0.45f, 1.0f);
        int dst_wp = nav_find_nearest(nav_target, true);
        // (A stored route of one waypoint numbered -1 means "nothing to follow, walk straight at it".)
        bool no_route = (brain.route_len == 1 && brain.route_nodes[0] == -1);
        for (int k = 0; k < brain.route_len && !no_route; k++) {
            if (brain.route_nodes[k] < 0 || brain.route_nodes[k] >= g_nav.count ||
                g_nav.nodes[brain.route_nodes[k]].kind == 5 ||
                (k > 0 && k >= brain.route_idx && brain.route_lanes[k] &&
                    !nav_lane_get(brain.route_lanes[k], brain.route_nodes[k-1], brain.route_nodes[k])) ||
                (k > brain.route_idx && !brain.route_lanes[k] &&
                    !bot_map_has_link(g_nav.nodes[brain.route_nodes[k - 1]], brain.route_nodes[k])))
                brain.route_len = 0;
        }
        int tx_done_to = -1;
        const int tx_consumed = motion_tx_consume_route(bot_slot, me->unit_index, now_tick, brain.route_nodes,
            brain.route_len, &brain.route_idx, &brain.route_from_node, dst_wp, nullptr, &tx_done_to);
        if (tx_consumed == _motion_tx_consume_final_dest && tx_done_to >= 0) {
            const bool can_continue_dest = fabsf(travel_destination.z - my_pos.z) < 1.0f &&
                walkable_to(travel_destination, 1.5f);
            if (can_continue_dest) {
                brain.route_nodes[0] = -1;
                brain.route_len = 1;
                brain.route_idx = 0;
                brain.route_from_node = -1;
                brain.route_goal_node = dst_wp;
                brain.route_tick = now_tick;
                no_route = true;
            } else {
                brain.route_nodes[0] = (short)tx_done_to;
                brain.route_len = 1;
                brain.route_idx = 0;
                brain.route_from_node = -1;
                brain.route_goal_node = dst_wp;
                brain.route_tick = now_tick;
            }
        }
        bool replan = (brain.route_tick == 0 || brain.route_len <= 0 || brain.route_idx >= brain.route_len ||
            dst_wp != brain.route_goal_node || now_tick - brain.route_tick >= (no_route ? 10 : 60));
        if ((tx_committed || (tx_valid && on_runway && dst_wp == brain.route_goal_node)) &&
            brain.route_len > 0 && brain.route_idx < brain.route_len && brain.route_nodes[0] >= 0)
            replan = false;
        if (!replan && !no_route && brain.route_idx == brain.route_len - 1 &&
            brain.route_nodes[brain.route_idx] != dst_wp &&
            vec_dist_2d(my_pos, g_nav.nodes[brain.route_nodes[brain.route_idx]].pos) < reach &&
            fabsf(g_nav.nodes[brain.route_nodes[brain.route_idx]].pos.z - my_pos.z) < 1.0f)
        {
            replan = true; // walked the stored part of it
        }

        if (replan) {
            if (brain.dbg_replan < 250)
                brain.dbg_replan++;
            int prev_target = (brain.route_len > 0 && brain.route_idx < brain.route_len)
                ? brain.route_nodes[brain.route_idx] : -1;
            int prev_from = brain.route_from_node;
            memset(brain.route_lanes, 0, sizeof(brain.route_lanes));
            brain.route_tick = now_tick;
            brain.route_len = 0;
            brain.route_idx = 0;
            brain.route_goal_node = dst_wp;
            brain.route_step_node = -1;
            brain.route_from_node = -1;
            // Only somewhere close, on the same level and in plain view is walked straight at. Anything else goes by
            // the graph: a clear line to a far-off spot says nothing about the railings, drops and steps between.
            float ddx = nav_target.x - my_pos.x, ddy = nav_target.y - my_pos.y;
            bool walk_straight = (now_tick >= brain.no_cut_until_tick &&
                ddx * ddx + ddy * ddy < 3.5f * 3.5f && fabsf(nav_target.z - my_pos.z) < 0.7f &&
                walkable_to(nav_target, 1.7f));
            int my_wp = walk_straight ? -1 : nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick);
            int tx_anchor = -1;
            if (!walk_straight && motion_tx_should_anchor_to(bot_slot, me->unit_index, now_tick, my_pos, my_wp, &tx_anchor))
                my_wp = tx_anchor;
            if (my_wp >= 0 && dst_wp >= 0) {
                // Running for cover or after a weak enemy takes the short way; otherwise the raised way.
                float height_pref = (likes_high_ground && !running_to_cover && mode != _bot_mode_chase)
                    ? 0.15f + 0.30f * brain.positional : 0.0f;
                // Which way round: by what its side has learned, where the team is going and its own mood. A run
                // for cover only minds the danger.
                s_route_prefs prefs = {};
                prefs.adaptive_crossings=reasoning==2;
                prefs.traffic = (places_sense && !running_to_cover && !hurry) ?
                    director_heat((int)player_absolute_index) : 0;
                prefs.response = under_pressure ? &response : 0;
                prefs.cautious = (carried || recently_hit) && !hurry;
                prefs.self = (int)player_absolute_index;
                prefs.side = bot_know_side(player_absolute_index);
                prefs.team_game = team_game;
                prefs.now_tick = now_tick;
                prefs.danger_weight = 0.9f + 0.1f * (float)brain.skill_tier;
                prefs.crowd_weight = running_to_cover ? 0.0f : 0.05f + 0.30f * brain.lone;
                prefs.taste = (running_to_cover || hurry) ? 0.0f : 0.25f;
                prefs.taste_seed = (unsigned long)player_absolute_index * 2654435761ul +
                    g_bot_lives[player_absolute_index & 15] * 40503ul;
                // Where its own last lives ended, more so where more than one did: another way this time. (Not on
                // a run for cover: that takes the nearest.)
                prefs.who = &brain;
                prefs.exploring = intent_kind == _intent_roam && task.kind == _bot_task_none;
                auto *motion_traits = me->player_traits.get_movement_traits();
                float speed = clampf(motion_traits->get_speed(), 0.25f, 3.0f);
                float gravity = clampf(motion_traits->get_gravity(), 0.25f, 3.0f);
                prefs.gravity = tx_phys.gravity;
                prefs.jump_velocity = tx_phys.jump_velocity;
                prefs.run_speed = tx_phys.run_speed;
                prefs.tuck_height = tx_phys.tuck_height;
                prefs.caution = (prefs.cautious ? 1.35f : 1.f) - .35f * temper.bold;
                prefs.jump_reach = g_phys.read ? bot_player_effective_hop(me) : 0.0f;
                prefs.gap_reach = g_phys.read ? g_phys.gap * speed / g_phys.trait_speed * g_phys.trait_gravity / gravity : 0.0f;
                prefs.avoid_count = (running_to_cover || bot_ab_off(player_absolute_index, _bot_ab_adapt)) ? 0
                    : bot_adapt_marks((int)player_absolute_index, now_tick, prefs.avoid_pos, prefs.avoid_weight);
                // Ground it reckons the enemy can see into counts as longer: hardly at all for the bold, who go
                // straight at them, a good deal for the careful and for those who like to come round the side.
                // Contacts should increase exposure costs during travel.
                float pressure[PLACE_MAX];
                if (places_sense && (!best_enemy_unit || under_pressure || travel_with_contact)) {
                    const bool learn = !bot_ab_off(player_absolute_index, _bot_ab_patterns);
                    int source = place_of_node(my_wp), destination = place_of_node(dst_wp);
                    bool pursuit = learn && destination >= 0 && intent_kind == _intent_objective &&
                        task.kind == _bot_task_hunt && task_dist > 6.0f;
                    for (int room = 0; room < g_places.count; ++room) {
                        float activity = learn ? bot_pattern_cost(prefs.self, room, now_tick) : 0.0f;
                        bool endpoint = room == source || room == destination;
                        float cost = journey_pressure(g_pic_threat[prefs.self][room], activity,
                            endpoint, hurry, carried != 0);
                        pressure[room] = journey_approach(cost, pursuit ? g_places.sees[destination][room] : 0,
                            pursuit, endpoint, hurry);
                    }
                    prefs.place_cost = pressure;
                }
                prefs.place_weight = clampf(0.45f - 0.45f * temper.bold + (temper.flank > 0.0f ? 1.3f : 0.6f) * temper.flank,
                    0.0f, 1.8f);
                if (reasoning==2 && !running_to_cover && !hurry &&
                    (intent_kind==_intent_objective || intent_kind==_intent_plan)) {
                    if (horizon.method==mt_flank || horizon.method==mt_reposition) {
                        prefs.crowd_weight+=.4f;
                        prefs.danger_weight+=.6f;
                        prefs.place_weight+=.45f;
                    } else if (horizon.method==mt_screen || horizon.method==mt_regroup) {
                        prefs.crowd_weight*=.4f;
                    } else if (horizon.method==mt_secure) prefs.danger_weight+=.45f;
                }
                if (intent_kind == _intent_objective && !running_to_cover && !hurry) {
                    if (duty == _dir_flank || duty == _dir_cutoff || (duty == _dir_search && order.slot != 0) ||
                        (reasoning==2 && (task.advice&ba_lane))) {
                        prefs.crowd_weight += 0.28f;
                        prefs.place_weight += 0.38f + 0.12f*temper.flank;
                    } else if (duty == _dir_support || duty == _dir_help ||
                        (reasoning==2 && (task.advice&ba_converge))) {
                        prefs.crowd_weight *= 0.35f;
                        prefs.taste *= 0.5f;
                    }
                }
                if (reasoning==2 && reasoning_answer.split_with>=0 && intent_kind==_intent_objective &&
                    !running_to_cover && !hurry && task_dist>6.f) {
                    prefs.crowd_weight+=0.45f+0.2f*temper.flank;
                    tele_event(now_tick,squad_slot,"splitlane",reasoning_answer.split_with,task.kind);
                }
                if (under_pressure || delivery) {
                    prefs.place_weight += prefs.cautious ? 1.35f : 0.6f;
                    prefs.danger_weight += prefs.cautious ? 0.8f : 0.25f;
                    prefs.crowd_weight *= 0.25f;
                    height_pref *= 0.45f;
                }
                // The routing A/B switch affects tactical choices only.
                if (bot_ab_off(player_absolute_index, _bot_ab_routes)) {
                    const auto movement = prefs;
                    prefs = {};
                    prefs.self = movement.self;
                    prefs.side = movement.side;
                    prefs.adaptive_crossings=movement.adaptive_crossings;
                    prefs.now_tick = now_tick;
                    prefs.gravity = tx_phys.gravity;
                    prefs.jump_velocity = tx_phys.jump_velocity;
                    prefs.run_speed = tx_phys.run_speed;
                    prefs.tuck_height = tx_phys.tuck_height;
                    prefs.jump_reach = movement.jump_reach;
                    prefs.gap_reach = movement.gap_reach;
                }
                // A waypoint just outside the target is not an arrival, even when nearest its centre.
                const c_area *area = (intent_kind == _intent_objective && task.kind == _bot_task_stand &&
                    !task_inside && vec_dist_sq(nav_target, task.pos) < 0.25f) ? task.area : 0;
                bool outside = area && !obj_in_area(area, g_nav.nodes[dst_wp].pos);
                bool close_direct = false;
                int first = outside ? -1 : (my_wp == dst_wp ? my_wp :
                    nav_next_step(my_wp, dst_wp, height_pref, &prefs));
                int reselect_anchor = -1;
                if (first >= 0 && first != my_wp &&
                    motion_tx_route_reselects_recent(bot_slot, me->unit_index, now_tick, my_pos, my_wp,
                        g_route_ahead, g_route_ahead_count, &reselect_anchor) &&
                    reselect_anchor != my_wp) {
                    tele_event(now_tick, bot_slot, "crossblock", my_wp, reselect_anchor);
                    my_wp = reselect_anchor;
                    first = outside ? -1 : (my_wp == dst_wp ? my_wp :
                        nav_next_step(my_wp, dst_wp, height_pref, &prefs));
                }
                brain.route_state = (first >= 0) ? 1 : 3;
                if (first < 0) {
                    float gap = 0.0f;
                    int alt = nav_closest_reachable(my_wp, nav_target, area, &gap, &prefs);
                    bool alt_in_area = alt >= 0 && area && obj_in_area(area, g_nav.nodes[alt].pos);
                    // Already on the last patch: close the remaining distance, even when the
                    // waypoint itself lies just outside a small volume.
                    close_direct = alt == my_wp && area && vec_dist_sq(my_pos, nav_target) < 6.0f * 6.0f &&
                        fabsf(my_pos.z - nav_target.z) < 0.85f && walkable_to(nav_target, 1.7f);
                    if (alt >= 0 && alt != my_wp) {
                        first = nav_next_step(my_wp, alt, height_pref, &prefs);
                        if (first >= 0)
                            brain.route_state = 2;
                    }
                    if (close_direct)
                        brain.route_state = 1;
                    else if (alt_in_area && first >= 0)
                        brain.route_state = 4;
                    if (!close_direct && gap > 1.5f && !alt_in_area && vec_dist(nav_target, task.pos) < 0.5f &&
                        task.kind != _bot_task_none) {
                        if (now_tick - brain.unreach_last_tick > 90) {
                            if (g_bt.active && g_bt.authority && port_config_bot_telemetry() >= 1)
                                ++g_bt.movement.no_route;
                            tele_event(now_tick, player_absolute_index, "noroute", task.kind * 10 + task.weight,
                                (long)(gap * 100.0f));
                            nav_noroute_log(now_tick, player_absolute_index, my_wp, dst_wp, alt, gap);
                        }
                        brain.unreach_last_tick = now_tick;
                        brain.unreach_gap = gap;
                        if (task.kind == _bot_task_hunt && task.object_index != NONE) {
                            brain.hunt_blocked_unit = task.object_index;
                            brain.hunt_blocked_at = task.pos;
                            brain.hunt_blocked_until = now_tick + 120;
                        }
                    }
                }
                if (first >= 0) {
                    if (bot_tele_on() && prefs.place_cost && first != prev_target && first != my_wp) {
                        int room = place_of_node(first);
                        if (room >= 0) {
                            tele_event(now_tick, player_absolute_index, "approach", first, dst_wp);
                            tele_event(now_tick, player_absolute_index, "pressure", room,
                                (long)(100.0f * pressure[room] * prefs.place_weight));
                        }
                    }
                    brain.route_nodes[brain.route_len++] = (short)my_wp;
                    if (first != my_wp) {
                        for (int k = 0; k < g_route_ahead_count && brain.route_len < 12; k++) {
                            brain.route_lanes[brain.route_len] = g_route_lanes[k];
                            brain.route_nodes[brain.route_len++] = (short)g_route_ahead[k];
                        }
                    }
                    // Where to pick the route up: the waypoint the bot was already heading for if it is still on
                    // it, otherwise the furthest of the first few that can be walked straight to, otherwise the
                    // start of it.
                    int start = -1;
                    for (int k = 0; k < brain.route_len && k <= 4 && start < 0; k++) {
                        if (k > 0 && (brain.route_lanes[k] || motion_tx_is_required_link(brain.route_nodes[k - 1], brain.route_nodes[k])))
                            break;
                        if (brain.route_nodes[k] == prev_target)
                            start = k;
                    }
                    if (start < 0)
                        start = furthest_walkable(0, brain.route_len - 1 < 3 ? brain.route_len - 1 : 3);
                    // Part of the way along the first link already (on the steps, on the ramp): carry on along it
                    // rather than going back to where it starts.
                    bool on_first_link = false;
                    if (start < 0 && brain.route_len >= 2 &&
                        !brain.route_lanes[1] && !motion_tx_is_required_link(brain.route_nodes[0], brain.route_nodes[1])) {
                        const real_point3d &la = g_nav.nodes[brain.route_nodes[0]].pos;
                        const real_point3d &lb = g_nav.nodes[brain.route_nodes[1]].pos;
                        float abx = lb.x - la.x, aby = lb.y - la.y;
                        float ab2 = abx * abx + aby * aby;
                        if (ab2 > 0.01f) {
                            float lt = ((my_pos.x - la.x) * abx + (my_pos.y - la.y) * aby) / ab2;
                            float px = la.x + abx * lt - my_pos.x, py = la.y + aby * lt - my_pos.y;
                            float pz = la.z + (lb.z - la.z) * lt;
                            if (lt > 0.15f && lt < 1.0f && px * px + py * py < 0.6f * 0.6f && fabsf(pz - my_pos.z) < 0.7f) {
                                start = 1;
                                on_first_link = true;
                            }
                        }
                    }
                    if (start < 0)
                        start = 0;
                    const int landed_anchor = motion_tx_anchor_node(bot_slot, me->unit_index, now_tick, my_pos);
                    if (start == 0 && landed_anchor >= 0 && brain.route_nodes[0] == landed_anchor &&
                        brain.route_len >= 2 &&
                        (brain.route_lanes[1] || motion_tx_is_required_link(brain.route_nodes[0], brain.route_nodes[1]) ||
                         (g_surf.ready && surf_find_support(my_pos, 0.35f, 0.45f, 0.85f) >= 0) ||
                         walkable_to(g_nav.nodes[brain.route_nodes[1]].pos, 0.5f))) {
                        start = 1;
                        on_first_link = true;
                    }
                    brain.route_idx = start;
                    if (on_first_link)
                        brain.route_from_node = brain.route_nodes[0];
                    // Still on the same leg as before: remember where it started (a leg a bot keeps getting
                    // stuck on is taken out of the graph).
                    if (start > 0 && brain.route_nodes[start] == prev_target && brain.route_nodes[start - 1] == prev_from &&
                        !motion_tx_recently_completed(bot_slot, me->unit_index, now_tick, prev_from, prev_target, my_pos))
                        brain.route_from_node = prev_from;
                    if (landed_anchor >= 0 && brain.route_len == 1 && brain.route_nodes[0] == landed_anchor &&
                        landed_anchor == dst_wp && fabsf(travel_destination.z - my_pos.z) < 1.0f &&
                        (walkable_to(travel_destination, 1.5f) ||
                         (g_surf.ready && surf_find_support(my_pos, 0.35f, 0.45f, 0.85f) >= 0 &&
                          vec_dist_2d(my_pos, travel_destination) < 8.0f))) {
                        brain.route_nodes[0] = -1;
                        brain.route_idx = 0;
                        brain.route_from_node = -1;
                    }
                } else if (!close_direct) {
                    // No way there along the graph from this waypoint: the bot is somewhere the graph does not
                    // lead out of (it jumped or fell onto something). Make for the nearest waypoint that does
                    // have a way there, as a player would hop down; failing that a roaming bot picks somewhere
                    // else to go, a hunting bot gives up the hunt, one running for cover looks for other cover.
                    int exit_node = -1;
                    int near_node[8];
                    float near_d2[8];
                    int near_count = 0;
                    for (int i = 0; i < g_nav.count; i++) {
                        float d2 = vec_dist_sq(my_pos, g_nav.nodes[i].pos);
                        if (i == my_wp || d2 >= 8.0f * 8.0f || g_nav.nodes[i].pos.z > my_pos.z + 0.6f ||
                            g_nav.nodes[i].kind == 5)
                        {
                            continue;
                        }
                        int k = near_count < 8 ? near_count : 7;
                        if (near_count == 8 && d2 >= near_d2[7])
                            continue;
                        while (k > 0 && near_d2[k - 1] > d2) {
                            near_d2[k] = near_d2[k - 1];
                            near_node[k] = near_node[k - 1];
                            k--;
                        }
                        near_d2[k] = d2;
                        near_node[k] = i;
                        if (near_count < 8)
                            near_count++;
                    }
                    for (int k = 0; k < near_count && exit_node < 0; k++) {
                        if (walkable_to(g_nav.nodes[near_node[k]].pos, 1.7f) &&
                            (near_node[k] == dst_wp || nav_next_step(near_node[k], dst_wp, 0.f, &prefs) >= 0))
                            exit_node = near_node[k];
                    }
                    if (exit_node >= 0) {
                        brain.route_nodes[0] = (short)exit_node;
                        brain.route_len = 1;
                    } else if (intent_kind == _intent_roam) {
                        brain.goal_node = -1;
                        picture_goal_no_way((int)(player_absolute_index & 15));
                    } else if (mode == _bot_mode_chase && radar_hunt) {
                        // No way to where the dot is.
                        brain.radar_ignore_player = brain.radar_player;
                        brain.radar_ignore_pos = brain.radar_pos;
                        brain.radar_ignore_until_tick = now_tick + 150 * (long)(1 + (brain.radar_giveups < 5 ? brain.radar_giveups : 5));
                        brain.radar_giveups++;
                        brain.radar_player = NONE;
                    } else if (mode == _bot_mode_chase) {
                        brain.has_last_known_enemy = false;
                    } else if (running_to_cover) {
                        brain.has_cover = false;
                    } else if (approach_by_route) {
                        brain.approach_blocked_until_tick = now_tick + 90;
                    } else if (to_fight_spot) {
                        brain.fight_spot_node = -1;
                        stand_drop(stand, (int)player_absolute_index, now_tick, _stand_late, 90);
                    }
                    // Drawn there by the sound of a fight: leave it be for a few seconds.
                    if (exit_node < 0 && !best_enemy_unit && has_action_spot)
                        brain.no_route_until_tick = now_tick + 240;
                }
            }
            if (brain.route_len == 0) {
                // Nothing to follow: remembered as such, so the search is not run again every tick.
                brain.route_nodes[0] = -1;
                brain.route_len = 1;
            }
        }

        if (brain.route_len > 0 && brain.route_nodes[0] >= 0) {
            // Reached the waypoint being walked to: on to the next. Required transitions
            // confirm arrival on the intended surface before advancing.
            while (brain.route_idx < brain.route_len - 1) {
                int cur_node = brain.route_nodes[brain.route_idx];
                const real_point3d &cp = g_nav.nodes[cur_node].pos;
                if (brain.route_lanes[brain.route_idx] || motion_tx_is_required_link(brain.route_from_node, cur_node)) {
                    const s_motion_tx *atx = motion_tx_get(bot_slot);
                    // A graph node can be closer than the jump is long. Only
                    // a confirmed landing can consume a measured crossing.
                    if (brain.route_lanes[brain.route_idx])
                        break;
                    bool confirmed = (atx->phase != _motion_tx_none && atx->from_node == brain.route_from_node &&
                        atx->to_node == cur_node)
                        ? motion_tx_surface_confirmed(*atx, my_pos, on_ground)
                        : (on_ground && vec_dist_2d(my_pos, cp) < reach && fabsf(cp.z - my_pos.z) < 0.75f);
                    if (!confirmed)
                        break;
                    if (atx->phase != _motion_tx_none && atx->from_node == brain.route_from_node &&
                        atx->to_node == cur_node) {
                        motion_tx_note_completed(bot_slot, me->unit_index, now_tick, atx->from_node, atx->to_node,
                            atx->kind, atx->takeoff, atx->land, my_pos, false);
                    }
                    motion_tx_clear(bot_slot);
                    brain.leap_until_tick = 0;
                } else if (vec_dist_2d(my_pos, cp) >= reach || fabsf(cp.z - my_pos.z) >= 1.0f) {
                    break;
                }
                brain.route_from_node = cur_node;
                brain.route_idx++;
            }
            // On the floor of a waypoint further along (mp_bots_surface.inl): got that far, whichever way it came.
            // (The floor's line to the next of them takes it from there: no waypoint has to be stood on.)
            const int surf_here = g_surf.ready ? surf_find_support(my_pos, 0.22f, 0.45f, 0.55f) : -1;
            const bool cur_leg_required = brain.route_lanes[brain.route_idx] || motion_tx_is_required_link(brain.route_from_node, brain.route_nodes[brain.route_idx]);
            bool surf_on_owner_last = false;
            const s_motion_tx &crossing = *motion_tx_get(bot_slot);
            bool awaiting_landing = cur_leg_required && crossing.phase != _motion_tx_none &&
                crossing.from_node == brain.route_from_node && crossing.to_node == brain.route_nodes[brain.route_idx] &&
                !motion_tx_surface_confirmed(crossing, my_pos, on_ground);
            if (surf_here >= 0 && !brain.route_lanes[brain.route_idx] && !awaiting_landing && (!cur_leg_required || on_ground)) {
                int owner = g_surf.rects[surf_here].owner;
                if (owner < 0 || owner >= g_nav.count || fabsf(g_nav.nodes[owner].pos.z - my_pos.z) > 0.85f)
                    owner = -1;
                int last = brain.route_idx + 4 < brain.route_len - 1 ? brain.route_idx + 4 : brain.route_len - 1;
                for (int k = brain.route_idx + 1; k <= last; ++k) {
                    int a = brain.route_nodes[k - 1], b = brain.route_nodes[k];
                    if (brain.route_lanes[k] || nav_special_find(a, b) || nav_node_on_object(a) != nav_node_on_object(b)) {
                        last = k - 1;
                        break;
                    }
                }
                for (int k = last; k >= brain.route_idx; k--) {
                    if (brain.route_nodes[k] != owner)
                        continue;
                    if (k == brain.route_idx && cur_leg_required) {
                        if (crossing.phase != _motion_tx_none && crossing.from_node == brain.route_from_node &&
                            crossing.to_node == brain.route_nodes[k]) {
                            motion_tx_note_completed(bot_slot, me->unit_index, now_tick, crossing.from_node,
                                crossing.to_node, crossing.kind, crossing.takeoff, crossing.land, my_pos, false);
                        }
                        motion_tx_clear(bot_slot);
                        brain.leap_until_tick = 0;
                    }
                    if (k < brain.route_len - 1) {
                        brain.route_from_node = brain.route_nodes[k];
                        brain.route_idx = k + 1;
                    } else {
                        surf_on_owner_last = true;
                        if (brain.route_nodes[k] != dst_wp) {
                            brain.route_tick = 0;
                            if (cur_leg_required)
                                brain.route_from_node = -1;
                        }
                    }
                    break;
                }
            }
            // A few times a second, look further along it for a waypoint that can be walked straight to. (Not on the
            // floor: there the line along it does that. Never smooth across a committed/required transition.)
            if (surf_here < 0 && !cur_leg_required && !tx_committed &&
                ((now_tick + player_absolute_index) & 3) == 0 && brain.route_idx < brain.route_len - 1) {
                int last = brain.route_idx + 4 < brain.route_len - 1 ? brain.route_idx + 4 : brain.route_len - 1;
                int further = furthest_walkable(brain.route_idx, last);
                if (further > brain.route_idx) {
                    brain.route_idx = further;
                    brain.route_from_node = -1;
                }
            }
            int target_node = brain.route_nodes[brain.route_idx];
            // Standing on the last waypoint, the one nearest the destination: nothing left to follow, so walk at
            // the destination itself.
            bool end_of_route = (!brain.route_lanes[brain.route_idx] && brain.route_idx == brain.route_len - 1 && target_node == dst_wp &&
                ((vec_dist_2d(my_pos, g_nav.nodes[target_node].pos) < 1.2f &&
                  fabsf(g_nav.nodes[target_node].pos.z - my_pos.z) < 1.0f) || surf_on_owner_last));
            brain.route_step_node = end_of_route ? -1 : target_node;
            // Well below the leg being walked (knocked off it, or fell): the way is planned again from where the
            // bot is now, rather than walked at from underneath.
            if (brain.route_step_node >= 0 && now_tick - brain.route_tick > 8) {
                float leg_z = g_nav.nodes[brain.route_step_node].pos.z;
                float margin = 1.6f;
                if (brain.route_from_node >= 0 && brain.route_from_node < g_nav.count) {
                    margin = 1.3f;
                    if (g_nav.nodes[brain.route_from_node].pos.z < leg_z)
                        leg_z = g_nav.nodes[brain.route_from_node].pos.z;
                }
                if (my_pos.z < leg_z - margin)
                    brain.route_tick = 0;
            }
        } else {
            brain.route_step_node = -1;
        }
        if (brain.route_step_node >= 0)
            nav_target = g_nav.nodes[brain.route_step_node].pos;
        if (brain.route_step_node >= 0 && brain.route_from_node >= 0 &&
            motion_tx_recently_completed(bot_slot, me->unit_index, now_tick,
                brain.route_from_node, brain.route_step_node, my_pos)) {
            tele_event(now_tick, bot_slot, "crossblock", brain.route_from_node, brain.route_step_node);
            if (brain.route_idx < brain.route_len - 1 && brain.route_nodes[brain.route_idx] == brain.route_step_node) {
                brain.route_from_node = brain.route_step_node;
                brain.route_idx++;
                brain.route_step_node = brain.route_nodes[brain.route_idx];
                nav_target = g_nav.nodes[brain.route_step_node].pos;
            } else {
                brain.route_from_node = -1;
                if (brain.route_step_node != dst_wp) {
                    brain.route_tick = 0;
                } else if (fabsf(travel_destination.z - my_pos.z) < 1.0f &&
                    (walkable_to(travel_destination, 1.5f) ||
                     (g_surf.ready && surf_find_support(my_pos, 0.35f, 0.45f, 0.85f) >= 0 &&
                      vec_dist_2d(my_pos, travel_destination) < 8.0f))) {
                    brain.route_step_node = -1;
                    nav_target = travel_destination;
                }
            }
        }
        // A link that takes a jump or a drop: to the take-off point first, then over to where it comes down.
        brain.leap_kind = 0;
        brain.leap_go = false;
        if (brain.route_step_node >= 0 && brain.route_from_node >= 0) {
            const int lane_id = brain.route_idx >= 0 && brain.route_idx < brain.route_len
                ? brain.route_lanes[brain.route_idx] : 0;
            const auto *lane = nav_lane_get(lane_id, brain.route_from_node, brain.route_step_node);
            const s_nav_special *sp = lane ? &lane->edge : nav_special_find(brain.route_from_node, brain.route_step_node);
            s_motion_lane corridor = {};
            if (lane) {
                nav_lane_log_once(lane_id, now_tick);
                corridor = {lane_id, lane->runway, lane->width,
                    nav_lane_speed(*lane, tx_phys.gravity, tx_phys.jump_velocity, tx_phys.tuck_height), lane->crouch != 0};
            }
            if (lane && !tx_committed) {
                const bool inspect = !tx_valid || previous_tx.lane != lane_id ||
                    ((now_tick + bot_slot) % 8 == 0 && vec_dist_2d(my_pos, lane->edge.takeoff) < 2.3f);
                if (!nav_lane_ready(bot_slot, lane_id, me->unit_index, now_tick, tx_phys, inspect)) {
                    motion_tx_clear(bot_slot);
                    brain.route_tick = 0;
                    brain.route_len = 0;
                    brain.route_step_node = -1;
                    brain.leap_until_tick = 0;
                    nav_target = my_pos;
                    sp = nullptr;
                }
            }
            if (sp) {
                brain.leap_kind = sp->kind;
                brain.leap_takeoff = sp->takeoff;
                brain.leap_land = sp->land;
                float to_take = vec_dist_2d(my_pos, sp->takeoff);
                // Into a lift or onto a cannon: through the middle of it, the way it carries, not up to it and stop
                // (a bot stopping a stride short of the pad never set it off).
                auto walk_in = [&]() -> real_point3d {
                    real_point3d t = sp->takeoff;
                    float wx = sp->land.x - sp->takeoff.x, wy = sp->land.y - sp->takeoff.y;
                    float wl = sqrtf(wx * wx + wy * wy);
                    if (wl > 0.5f) {
                        t.x += wx / wl * 0.8f;
                        t.y += wy / wl * 0.8f;
                    }
                    return t;
                };
                if (sp->kind == _nav_special_teleporter) {
                    // Walk straight into the teleporter pad; complete once carried near the exit.
                    nav_target = (vec_dist_2d(my_pos, sp->land) < 3.5f && fabsf(my_pos.z - sp->land.z) < 2.0f)
                        ? sp->land : sp->takeoff;
                    if (to_take < 1.8f)
                        brain.leap_until_tick = now_tick + 25;
                } else if (sp->kind == _nav_special_lift) {
                    // Grav lift: walk into the base; once lifted by the phantom volume, steer smoothly onto the upper rim.
                    bool in_lift = (now_tick >= my_unit->unit.last_in_phantom_volume_time &&
                        now_tick - my_unit->unit.last_in_phantom_volume_time <= 8) || (my_pos.z > sp->takeoff.z + 0.7f);
                    if (in_lift) {
                        nav_target = sp->land;
                        brain.leap_until_tick = now_tick + 20;
                    } else {
                        nav_target = sp->pad[0] ? sp->takeoff : walk_in();
                        if (to_take < 1.5f)
                            brain.leap_until_tick = now_tick + 15;
                    }
                } else if (sp->kind == _nav_special_cannon) {
                    // Man cannon: walk into the launch pad; once launched, let the cannon arc carry the bot cleanly.
                    bool in_cannon = brain.launched || (now_tick >= my_unit->unit.last_in_phantom_volume_time &&
                        now_tick - my_unit->unit.last_in_phantom_volume_time <= 8);
                    if (in_cannon) {
                        nav_target = sp->land;
                        brain.leap_until_tick = now_tick + 40;
                    } else {
                        nav_target = walk_in();
                        if (to_take < 1.6f)
                            brain.leap_until_tick = now_tick + 20;
                    }
                } else {
                    float step_dx = my_pos.x - brain.last_pos.x;
                    float step_dy = my_pos.y - brain.last_pos.y;
                    float vel_x = 0.0f, vel_y = 0.0f;
                    if (dt > 0.001f && step_dx * step_dx + step_dy * step_dy < 1.5f * 1.5f) {
                        vel_x = step_dx / dt;
                        vel_y = step_dy / dt;
                    }
                    if (record) {
                        record->gravity=tx_phys.gravity;
                        record->jump_velocity=tx_phys.jump_velocity;
                        record->run_speed=tx_phys.run_speed;
                        record->tuck_height=tx_phys.tuck_height;
                        record->approach_x=vel_x;
                        record->approach_y=vel_y;
                    }
                    motion_tx_plan_exec(bot_slot, now_tick, (unsigned char)sp->kind, sp->takeoff, sp->land,
                        my_pos, vel_x, vel_y, on_ground, brain.leap_tick, brain.leap_until_tick, tx_phys, &tx_exec,
                        lane ? &corridor : nullptr);
                    has_tx_exec = true;
                    nav_target = tx_exec.aim_target;
                    brain.leap_go = tx_exec.want_jump;
                    if (brain.leap_go && sp->kind == _nav_special_drop) {
                        // A safe walk-off can become lethal with a jump's extra height.
                        float rise = tx_phys.jump_velocity * tx_phys.jump_velocity /
                            (2.0f * clampf(tx_phys.gravity, 0.5f, 30.0f));
                        if (my_pos.z + rise - sp->land.z > g_phys.safe_fall)
                            brain.leap_go = false;
                    }
                    if (sp->kind == _nav_special_drop && on_ground && to_take < 1.2f && !tx_exec.backing_up)
                        brain.leap_until_tick = now_tick + 20;
                }
                bool in_phantom_sp = (now_tick >= my_unit->unit.last_in_phantom_volume_time &&
                    now_tick - my_unit->unit.last_in_phantom_volume_time <= 8);
                bool sp_committed = false;
                if (sp->kind == _nav_special_lift)
                    sp_committed = in_phantom_sp || brain.launched || (my_pos.z > sp->takeoff.z + 0.45f);
                else if (sp->kind == _nav_special_cannon)
                    sp_committed = in_phantom_sp || brain.launched;
                else if (sp->kind == _nav_special_teleporter)
                    sp_committed = to_take < 1.0f || (vec_dist_2d(my_pos, sp->land) < 3.5f && fabsf(my_pos.z - sp->land.z) < 2.0f);
                else
                    sp_committed = has_tx_exec ? tx_exec.committed : (!on_ground || now_tick < brain.leap_until_tick);
                motion_tx_track(bot_slot, me->unit_index, now_tick, tx_speed, tx_gravity, brain.route_from_node,
                    brain.route_step_node, (unsigned char)sp->kind, sp->takeoff, sp->land, sp_committed, my_pos, on_ground,
                    &tx_phys, lane ? &corridor : nullptr);
                // Lining up for a crossing: briefly yield if a teammate occupies the landing; if it stays
                // blocked, delay this directional leg and choose another way.
                if (!in_vehicle && on_ground && !sp_committed && to_take < 1.9f &&
                    (sp->kind <= _nav_special_gap || sp->kind == _nav_special_lift)) {
                    bool ally_on_land = false;
                    if (team_game) {
                        int my_side = bot_know_side(player_absolute_index);
                        for (int p = 0; p < 16; ++p) {
                            const s_obj_player &o = g_obj_players[p];
                            if (p == bot_slot || !o.present || !o.alive || o.side != my_side)
                                continue;
                            if (vec_dist_2d(o.pos, sp->land) < 0.85f && fabsf(o.pos.z - sp->land.z) < 1.0f) {
                                ally_on_land = true;
                                break;
                            }
                        }
                    }
                    int yact = motion_tx_landing_yield(bot_slot, now_tick, ally_on_land,
                        !under_pressure && !best_enemy_unit);
                    if (yact == 1) {
                        brain.leap_go = false;
                        brain.leap_until_tick = 0;
                        waiting_landing = true;
                        nav_target = my_pos;
                    } else if (yact == 2) {
                        brain.leap_go = false;
                        brain.leap_until_tick = 0;
                        if (lane)
                            nav_lane_veto(bot_slot, lane_id, now_tick);
                        else
                            motion_delay_leg(brain.motion, brain.route_from_node, brain.route_step_node, now_tick);
                        motion_tx_clear(bot_slot);
                        brain.route_tick = 0;
                    }
                }
            } else if (brain.route_step_node >= 0 && nav_node_on_object(brain.route_from_node) != nav_node_on_object(brain.route_step_node)) {
                const real_point3d &from_p = g_nav.nodes[brain.route_from_node].pos;
                const real_point3d &to_p = g_nav.nodes[brain.route_step_node].pos;
                bool plat_commit = (vec_dist_2d(my_pos, to_p) < 1.8f);
                motion_tx_track(bot_slot, me->unit_index, now_tick, tx_speed, tx_gravity, brain.route_from_node,
                    brain.route_step_node, _motion_tx_platform, from_p, to_p, plat_commit, my_pos, on_ground);
            } else if (!tx_committed) {
                motion_tx_clear(bot_slot);
            }
        } else if (!tx_committed) {
            motion_tx_clear(bot_slot);
        }
        // ---- Along the floor itself (mp_bots_surface.inl) ----
        // From where the bot stands to where the route leads next - the take-off of a jump or a drop, the furthest of
        // the next few waypoints reached by walking, or at the end of it the destination - along the floor and round
        // its corners, the shortest way. Worked out again a few times a second; corners passed in between are dropped.
        // Off the floor (in the air, on a vehicle, somewhere it does not reach) the bot goes waypoint to waypoint as
        // before.
        if (g_surf.ready && !in_vehicle && now_tick >= brain.leap_until_tick && !brain.leap_go && !tx_committed &&
            !(has_tx_exec && (tx_exec.in_takeoff_zone || tx_exec.backing_up)) &&
            !nav_node_on_object(brain.route_from_node) && !nav_node_on_object(brain.route_step_node)) {
            // Keep the local surface planner in sync with active temporary graph cuts and auto-reopen cleared blocks.
            static long s_surf_cut_sync_tick = -1;
            if (s_surf_cut_sync_tick != now_tick) {
                s_surf_cut_sync_tick = now_tick;
                surf_blocks_tick(now_tick);
                surf_cut_blocks_begin();
                for (int ci = 0; ci < NAV_TMP_CUTS; ++ci) {
                    const s_nav_tmp_cut &c = g_nav_tmp_cuts[ci];
                    if (c.a == 0 || c.until <= now_tick)
                        continue;
                    surf_cut_blocks_push((short)(c.a - 1), (short)(c.b - 1), c.pos,
                        c.object != NONE ? 1.15f : 0.85f, c.until, c.object != NONE ? 300 : 180);
                }
            }
            real_point3d goal = nav_target;
            int goal_idx = -1;
            float max_len = 0.0f;
            bool wanted = true;
            if (brain.leap_kind != 0) {
                goal = has_tx_exec && brain.leap_kind == _nav_special_gap && !tx_exec.in_takeoff_zone
                    ? tx_exec.aim_target : brain.leap_takeoff;
                wanted = vec_dist_2d(my_pos, goal) > 1.3f; // (from there the jump is taken as before)
                max_len = vec_dist(my_pos, goal) * 2.0f + 4.0f;
            } else if (brain.route_step_node >= 0) {
                goal_idx = brain.route_idx;
                goal = g_nav.nodes[brain.route_step_node].pos;
                float graph_len = vec_dist(my_pos, goal);
                max_len = graph_len * 1.4f + 2.0f;
                if (now_tick >= brain.surf_short_until && !under_pressure) {
                    int last = brain.route_idx + 3 < brain.route_len - 1 ? brain.route_idx + 3 : brain.route_len - 1;
                    for (int k = brain.route_idx + 1; k <= last; k++) {
                        int a = brain.route_nodes[k - 1], b = brain.route_nodes[k];
                        if (a < 0 || b < 0 || brain.route_lanes[k] || nav_node_on_object(b) || nav_special_find(a, b) ||
                            g_nav.nodes[b].pos.z < g_nav.nodes[a].pos.z - 0.75f)
                            break;
                        graph_len += vec_dist(g_nav.nodes[a].pos, g_nav.nodes[b].pos);
                        goal_idx = k;
                        goal = g_nav.nodes[b].pos;
                    }
                    max_len = graph_len * 1.4f + 2.0f;
                }
            } else {
                max_len = vec_dist(my_pos, goal) * 2.0f + 4.0f;
            }
            // Detect a parked vehicle or moved crate obstructing the immediate floor segment and route around it.
            if (wanted && brain.surf_pt_count > 0 && ((now_tick + player_absolute_index) & 7) == 0) {
                float dx = brain.surf_pts[0].x - my_pos.x, dy = brain.surf_pts[0].y - my_pos.y;
                float d2d = sqrtf(dx * dx + dy * dy);
                if (d2d > 0.45f) {
                    float probe_len = d2d < 2.2f ? d2d : 2.2f;
                    real_point3d pf = { my_pos.x, my_pos.y, my_pos.z + 0.55f };
                    real_vector3d pd = { dx / d2d * probe_len, dy / d2d * probe_len,
                        (brain.surf_pts[0].z - my_pos.z) * (probe_len / d2d) };
                    const s_walk_rays walking;
                    collision_result hit;
                    if (bot_ray_world(k_bot_world_solid_flags, pf, pd, me->unit_index, hit) &&
                        hit.type == _collision_result_object && hit.object_index != NONE &&
                        hit.object_index != my_unit->object.parent_object_index && !bot_ray_static(pf, pd, 0)) {
                        real_point3d opos;
                        object_get_origin(hit.object_index, &opos);
                        if (vec_dist_sq(opos, travel_destination) > 2.5f * 2.5f &&
                            (!best_enemy_unit || hit.object_index != best_enemy_unit->object.parent_object_index)) {
                            bool is_player = false;
                            bool is_enemy_unit = false;
                            for (int p = 0; p < 16; ++p) {
                                const s_obj_player &o = g_obj_players[p];
                                if (o.present && o.alive && o.unit == hit.object_index) {
                                    is_player = true;
                                    if (!team_game || o.side != bot_know_side(player_absolute_index))
                                        is_enemy_unit = true;
                                    break;
                                }
                            }
                            if (!is_enemy_unit) {
                                short r0 = -1, r1 = -1;
                                int cur_r = surf_find_support(my_pos, 0.30f, 0.45f, 0.65f);
                                for (int k = 0; cur_r >= 0 && k + 1 < brain.surf_rect_count; ++k) {
                                    if (brain.surf_rects[k] == cur_r) {
                                        r0 = brain.surf_rects[k];
                                        r1 = brain.surf_rects[k + 1];
                                        break;
                                    }
                                }
                                surf_block_add(now_tick, r0, r1, (short)brain.route_from_node, (short)brain.route_step_node,
                                    opos, is_player ? 0.75f : 1.15f, hit.object_index, is_player ? 60 : 300);
                                brain.surf_pt_count = 0;
                            }
                        }
                    }
                }
            }
            // (A line is kept for half a second unless where it leads moves or the bot is off it: worked out again
            // every few ticks, small changes of position swapped one corner for another and the bot wavered.)
            bool same_goal = vec_dist(goal, brain.surf_goal) <= 1.0f;
            int here = surf_find_support(my_pos, 0.35f, 0.45f, 0.85f);
            if (here < 0)
                here = surf_find(my_pos, 2);
            bool on_line = false;
            for (int k = 0; k < brain.surf_rect_count && !on_line; k++)
                on_line = (brain.surf_rects[k] == here);
            bool redo = wanted && (brain.surf_pt_count <= 0 || now_tick - brain.surf_tick >= 15 || !same_goal || !on_line);
            if (redo && now_tick - brain.surf_tick < 3 && brain.surf_pt_count > 0 && same_goal)
                redo = false; // (not every tick, whatever happens)
            if (redo) {
                static real_point3d s_pts[8];
                static short s_rects[64];
                int pc = 0, rc = 0;
                float len = 0.0f;
                const auto *avoid = brain.motion.crossing.any(now_tick) ? &brain.motion.crossing : nullptr;
                bool ok = surf_line(my_pos, goal, max_len, s_pts, &pc, 8, s_rects, &rc, 64, &len, avoid,
                    &brain.motion, now_tick);
                if (!ok && goal_idx > brain.route_idx && brain.route_step_node >= 0) {
                    // Not that far along the floor: the next waypoint only, for a while.
                    brain.surf_short_until = now_tick + 45;
                    goal_idx = brain.route_idx;
                    goal = g_nav.nodes[brain.route_step_node].pos;
                    max_len = vec_dist(my_pos, goal) * 1.4f + 2.0f;
                    ok = surf_line(my_pos, goal, max_len, s_pts, &pc, 8, s_rects, &rc, 64, &len, avoid,
                        &brain.motion, now_tick);
                }
                brain.surf_tick = now_tick;
                if (ok) {
                    brain.surf_goal = goal;
                    brain.surf_goal_idx = goal_idx;
                    memcpy(brain.surf_pts, s_pts, sizeof(real_point3d) * (size_t)pc);
                    brain.surf_pt_count = pc;
                    brain.surf_rect_count = rc < 64 ? rc : 64;
                    memcpy(brain.surf_rects, s_rects, sizeof(short) * (size_t)brain.surf_rect_count);
                } else if (!(same_goal && on_line)) {
                    // (No line from here: off the floor, or no way along it. While still on the old one to the same
                    // place, that one is kept.)
                    brain.surf_pt_count = 0;
                    brain.surf_rect_count = 0;
                }
            }
            if (wanted && brain.surf_pt_count > 0) {
                // Corners got to, or walked past, are behind it. Never pop an exposed corner early if the
                // shortcut chord to the next corner leaves walkable surface.
                float sm = g_phys.radius > 0.05f ? clampf(g_phys.radius, 0.18f, 0.28f) : 0.22f;
                while (brain.surf_pt_count > 1) {
                    const real_point3d &c0 = brain.surf_pts[0], &c1 = brain.surf_pts[1];
                    float past = (my_pos.x - c0.x) * (c1.x - c0.x) + (my_pos.y - c0.y) * (c1.y - c0.y);
                    float d0 = vec_dist_2d(my_pos, c0);
                    if (d0 >= 0.55f && (past <= 0.0f || d0 >= 1.2f))
                        break;
                    if (d0 >= 0.28f && !surf_segment_supported(my_pos, c1, sm, 0.45f, 0.55f, 1.8f))
                        break;
                    for (int k = 1; k < brain.surf_pt_count; k++)
                        brain.surf_pts[k - 1] = brain.surf_pts[k];
                    brain.surf_pt_count--;
                }
                nav_target = brain.surf_pts[0];
                brain.surf_on = true;
            }
        }
        // Right over the waypoint it is going to, which is well below (the way there is a drop off this ledge): walking
        // at it would be standing still on top of it. It carries on the way it was going, off the edge, as a player
        // steps off.
        if (!brain.surf_on && brain.route_step_node >= 0 && !brain.leap_go && nav_target.z < my_pos.z - 0.45f &&
            vec_dist_2d(my_pos, nav_target) < 0.7f)
        {
            int prev = brain.route_from_node;
            if (prev < 0 && brain.route_idx > 0 && brain.route_idx < brain.route_len)
                prev = brain.route_nodes[brain.route_idx - 1];
            float ddx = 0.0f, ddy = 0.0f;
            if (prev >= 0 && prev < g_nav.count && prev != brain.route_step_node) {
                ddx = g_nav.nodes[brain.route_step_node].pos.x - g_nav.nodes[prev].pos.x;
                ddy = g_nav.nodes[brain.route_step_node].pos.y - g_nav.nodes[prev].pos.y;
            }
            float dl = sqrtf(ddx * ddx + ddy * ddy);
            if (dl < 0.1f) {
                ddx = cosf(brain.yaw);
                ddy = sinf(brain.yaw);
                dl = 1.0f;
            }
            float drop = my_pos.z - nav_target.z;
            nav_target.x += ddx / dl * 1.2f;
            nav_target.y += ddy / dl * 1.2f;
            // (The map says the waypoint is reached this way, so the edge is not one to stop at - if the fall is safe.)
            float safe = (g_phys.safe_fall > 0.5f) ? g_phys.safe_fall : 4.0f;
            if (drop <= safe + 0.3f)
                brain.leap_until_tick = now_tick + 12;
        }
        if (brain.route_step_node != brain.dbg_last_step && brain.dbg_retarget < 250)
            brain.dbg_retarget++;
        brain.dbg_last_step = brain.route_step_node;
    } else {
        brain.leap_kind = 0;
        brain.leap_go = false;
        brain.route_step_node = -1;
        brain.route_tick = 0;
        brain.route_len = 0;
        if (!tx_committed)
            motion_tx_clear(bot_slot);
        motion_tx_discard_pending(bot_slot);
    }
    if (approach_by_route && brain.route_step_node < 0 && now_tick < brain.approach_blocked_until_tick)
        approach_by_route = false;
}
