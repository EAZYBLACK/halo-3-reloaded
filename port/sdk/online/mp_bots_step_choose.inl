// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). What it does now, and where. Ends with one destination.
void s_bot_now::choose()
{
    if (one_mind)
        decide(); // (mp_bots_step_decide.inl)
    else
        weigh_everything();
}

// The earlier way, to compare with (_bot_ab_choice): every option weighed again each tick, and which of it wins.
void s_bot_now::weigh_everything()
{
    // Hunting an enemy who got out of sight: first to where they were last seen, then on the way they were going.
    bool chasing = false;
    if (!best_enemy_unit && !retreating && brain.has_last_known_enemy) {
        if (vec_dist_2d(my_pos, brain.chase_pos) < 1.3f) {
            float vx = brain.last_known_enemy_vel.i, vy = brain.last_known_enemy_vel.j;
            float vlen = sqrtf(vx * vx + vy * vy);
            if (brain.chase_stage == 0 && vlen > 0.6f && g_nav.count > 0) {
                real_point3d ahead = { brain.last_known_enemy_pos.x + vx / vlen * 5.0f,
                    brain.last_known_enemy_pos.y + vy / vlen * 5.0f, brain.last_known_enemy_pos.z };
                int n = nav_find_nearest(ahead);
                if (n >= 0 && vec_dist_2d(g_nav.nodes[n].pos, ahead) < 4.0f &&
                    vec_dist_2d(g_nav.nodes[n].pos, my_pos) > 1.5f)
                {
                    brain.chase_pos = g_nav.nodes[n].pos;
                    brain.chase_stage = 1;
                    chasing = true;
                } else {
                    brain.has_last_known_enemy = false;
                }
            } else {
                brain.has_last_known_enemy = false;
            }
        } else {
            chasing = true;
        }
    }

    // ---- After a fight: stopping for a moment ----
    // The fight is over (he is dead, or gone) and nobody else is in sight. A bot used to set straight off for the
    // next thing whatever state it was in, and never stood anywhere for long: in a whole match a bot took up a
    // position once or twice. People stop. With the shield low, anyone steps out of sight of where the enemy went
    // until it is back, the bold a little later than the careful. And a patient player, having won a piece of
    // ground, stays on it a while and watches the way the enemy came, where a restless one is already off.
    if (brain.settle_recharge && (!can_recharge || cur_shield >= 0.80f || best_enemy_unit != 0 || retreating)) {
        brain.settle_recharge = false;
        if (!can_recharge || (cur_shield >= 0.80f && !best_enemy_unit && !retreating))
            brain.hold_until_tick = now_tick; // (shield back: on with it)
    }
    if (lost_target_now && !bot_ab_off(player_absolute_index, k_bot_ab_character) && !best_enemy_unit && !retreating &&
        !in_vehicle && !carried && task.kind == _bot_task_none && g_nav.count > 0 && now_tick >= brain.hold_until_tick &&
        // (Not with a nearly dead enemy just gone round the corner: he is finished off first.)
        !(brain.last_known_enemy_weak && brain.recent_target_player_index != NONE &&
            plan_player_alive((int)(brain.recent_target_player_index & 0xFFFF))))
    {
        bool low = can_recharge && (cur_shield < 0.50f - 0.18f * temper.bold);
        bool stay = (!low && temper.patient > 0.05f && bot_rand_float() < 0.08f + 0.45f * temper.patient);
        if (low || stay) {
            int node = bot_pick_settle_node(my_pos, brain.last_known_enemy_pos, !low);
            if (node >= 0) {
                brain.hold_node = node;
                brain.hold_spot = g_nav.nodes[node].pos;
                brain.hold_until_tick = now_tick + (low ? 270
                    : (long)((120.0f + (float)(bot_rand() % 150u)) * (1.0f + 0.3f * temper.patient)));
                brain.hold_shift_tick = now_tick + 75;
                brain.watch_next_tick = 0;
                brain.hold_on_arrival = false;
                brain.settle_recharge = low;
                tele_event(now_tick, player_absolute_index, "settle", low ? 1 : 0, (long)(cur_shield * 100.0f));
            }
        }
    }

    real_point3d action_pos = my_pos;
    // On the way to a position it means to hold, or holding one: gunfire elsewhere does not pull the bot off it.
    bool committed_to_spot =
        (brain.hold_on_arrival && brain.goal_node >= 0 && brain.goal_node < g_nav.count &&
            now_tick - brain.path_recalc_tick < 450) ||
        (now_tick < brain.hold_until_tick && brain.hold_node >= 0 && brain.hold_node < g_nav.count);
    // What the bot's task leaves room for: with a place or a teammate to stay around, a side trip only as far as
    // that; keeping out of the enemy's way, none.
    auto task_allows = [&](const real_point3d &where) -> bool {
        if (task.kind == _bot_task_none)
            return true;
        if (task.shy)
            return false;
        return !task_roam || game_post_allows(task, where);
    };
    if (chasing && !task_allows(brain.chase_pos)) {
        chasing = false;
        brain.has_last_known_enemy = false;
    }
    // Gunfire to go and look at (worked out below as before; a plan weighs it too).
    real_point3d heard_pos = my_pos;
    bool heard = (!best_enemy_unit && now_tick >= brain.no_route_until_tick &&
        find_nearest_action_spot(my_pos, player_absolute_index, now_tick, 28.0f,
            now_tick < brain.answered_until_tick ? &brain.answered_pos : 0, &heard_pos) && task_allows(heard_pos));

    // ---- The plan (mp_bots_plan.inl): what the bot has made up its mind to do between fights ----
    const bool plans_on = !bot_ab_off(player_absolute_index, _bot_ab_plan) && !in_vehicle && g_nav.count > 0;
    real_point3d plan_target = my_pos;
    int plan_mode = _bot_mode_roam;
    bool planned = false;
    if (plans_on) {
        s_plan_ctx pc = plan_view(heard, heard_pos);
        pc.preferred=reasoning!=2?_plan_none:horizon.goal==lg_enable?_plan_support:
            horizon.goal==lg_pressure?_plan_push:horizon.goal==lg_control?_plan_control:_plan_none;
        planned = bot_plan_tick(brain, pc, &plan_target, &plan_mode);
        if (planned) {
            // The plan decides; the old pulls (the enemy who got away, the tracker, gunfire) wait their turn.
            chasing = false;
            brain.radar_hunting = false;
            pad_in_reach();
        }
    }
    if (reasoning==2) {
        s_method_input method={};
        method.now=now_tick; method.task=task.kind; method.key=task.key;
        method.subject=task.player_abs; method.object=task.object_index;
        method.destination=task.pos; method.distance=task_dist;
        if (task.kind==_bot_task_none) {
            method.plan=brain.plan_kind;
            method.destination=brain.plan_pos; method.distance=vec_dist(my_pos,brain.plan_pos);
            method.key=brain.plan_kind;
            method.subject=brain.plan_kind?brain.plan_player:-1;
        }
        method.fixed=task.kind==_bot_task_stand || task.kind==_bot_task_take;
        method.critical=carried || interaction || close_clock;
        method.attack=task_goto; method.hunt=task.kind==_bot_task_hunt;
        method.guard=task.kind==_bot_task_guard;
        method.escort=task.kind==_bot_task_escort && duty!=_dir_flank && duty!=_dir_advance;
        method.crowded=reasoning_answer.split_with>=0;
        method.wide=duty==_dir_flank || duty==_dir_cutoff || (task.advice&ba_lane);
        method.flank=temper.flank; method.patient=temper.patient;
        method.risk=my_place>=0?g_pic_threat[squad_slot][my_place]:0.f;
        method.arrived=task_inside;
        method.blocked=now_tick<brain.no_route_until_tick;
        method.failed=brain.stuck_last_tick>0 && now_tick-brain.stuck_last_tick<=2;
        if (horizon.supporting!=reasoning_answer.assist && !horizon.revision) horizon.revision=rv_team;
        horizon.supporting=reasoning_answer.assist;
        if (horizon_method(horizon,method) && horizon.revision==rv_blocked) brain.route_tick=0;
    }
    has_action_spot = (!planned && !best_enemy_unit && !chasing && !committed_to_spot &&
        now_tick >= brain.no_route_until_tick &&
        find_nearest_action_spot(my_pos, player_absolute_index, now_tick, 28.0f,
            now_tick < brain.answered_until_tick ? &brain.answered_pos : 0, &action_pos));
    // Going to a fight has an end: close enough to see the spot, and nobody in sight to shoot. Whoever was firing
    // is a teammate, or the fight has moved on. The bot gets on with what it was doing and leaves that corner alone
    // for a while. (Without this it hovered at the edge of the shooter's spot, stepping in and out, and so did
    // every other teammate who had heard it: a knot of bots standing about.)
    if (has_action_spot && !task_allows(action_pos))
        has_action_spot = false;
    if (has_action_spot && vec_dist_2d(my_pos, action_pos) < 5.5f && fabsf(my_pos.z - action_pos.z) < 2.0f) {
        real_vector3d to_spot = { action_pos.x - my_eye.x, action_pos.y - my_eye.y, action_pos.z + 0.5f - my_eye.z };
        if (vec_dist_2d(my_pos, action_pos) < 2.8f || !bot_ray_static(my_eye, to_spot, 0)) {
            brain.answered_pos = action_pos;
            brain.answered_until_tick = now_tick + 450 + (long)(bot_rand() % 300u); // 15..25 seconds
            has_action_spot = false;
            tele_event(now_tick, player_absolute_index, "answered", (long)(vec_dist_2d(my_pos, action_pos) * 100.0f), 0);
        }
    }

    // A dot on the tracker and nobody in sight: go and find them, unless the bot is hurt (then it only keeps an
    // eye that way) or is holding a position (then it turns to face them and waits).
    // Not every dot is run down. One at the edge of the tracker is someone to keep in mind; how near it has to come
    // before the bot drops what it was doing depends on the bot (a roamer goes for nearly any, a bot that likes its
    // positions only for one that is close). The enemy it was just fighting it follows whatever the distance. Once
    // set off it sees it through.
    radar_hunt = false;
    if (!planned && brain.radar_player != NONE && !best_enemy_unit && !committed_to_spot && !retreating && cur_shield > 0.5f &&
        brain.radar_node >= 0 && brain.radar_node < g_nav.count && now_tick >= brain.no_route_until_tick &&
        task_allows(brain.radar_pos))
    {
        float reach = 3.6f + 4.6f * (1.0f - brain.positional);
        if (!brain.radar_hunting && (vec_dist_2d(my_pos, brain.radar_pos) < reach ||
            (brain.has_last_known_enemy && brain.radar_player == brain.recent_target_player_index)))
        {
            brain.radar_hunting = true;
            tele_event(now_tick, player_absolute_index, "rhunt", (long)(vec_dist_2d(my_pos, brain.radar_pos) * 100.0f),
                brain.radar_level);
        }
        radar_hunt = brain.radar_hunting;
    }

    likes_high_ground = !bot_ab_off(player_absolute_index, _bot_ab_high_ground);
    nav_target = my_pos;
    has_nav_target = false;
    holding = false;
    to_fight_spot = false;  // heading for higher ground to fight from
    approach_by_route = false;  // closing in on an enemy by the way round, not straight at them
    task_through = false;  // the objective comes before this fight: keep going, shooting on the way
    mode = _bot_mode_roam;
    intent_kind = _intent_none;

    // ---- 3b. Unified Scored Intent Arbiter (mp_bots_intent.inl) ----
    // What goes with each of them comes first (mp_bots_step_options.inl).
    fight_where();

    shift_spot();
    patrol();

    // Gather all active intent candidates and let the ONE unified arbiter pick the winner!
    s_bot_intent_cand cands[13];
    int cand_count = 0;
    auto push_cand = [&](int kind, float score, const real_point3d &tgt, int md, bool hld, bool apr, bool tfs,
        bool thr, bool emg, int sub)
    {
        if (cand_count >= 13)
            return;
        s_bot_intent_cand &c = cands[cand_count++];
        if (reasoning==2) score+=horizon_bid(horizon,kind,sub,emg);
        c.kind = kind;
        if (reasoning==2 && kind==_intent_objective && (task.advice&ba_priority))
            score+=0.55f;
        c.score = score;
        c.target = tgt;
        c.mode = md;
        c.holding = hld;
        c.approach_by_route = apr;
        c.to_fight_spot = tfs;
        c.task_through = thr;
        c.emergency = emg;
        c.sub_id = sub;
    };

    weigh_contact();

    if (running_to_cover) {
        push_cand(_intent_cover, 10.5f+(reasoning==2?reasoning_answer.cover_delta:0.f),
            brain.cover_pos, _bot_mode_retreat, false, false, false, false, true, 0);
    }
    if (rush_big) {
        brain.fight_spot_node = -1;
        push_cand(_intent_board, 9.2f, brain.big_pos, _bot_mode_engage, false, true, false, false, true, 0);
    }
    if (best_enemy_unit && !(pass_contact && want_task_through)) {
        float escore = 6.2f + g_game.kill_share * 1.4f;
        if (best_enemy_dist < 5.5f) escore += 2.2f;
        else if (best_enemy_dist < 10.0f) escore += 0.9f;
        if (enemy_weak) escore += 0.8f;
        if (threat_sense) escore += clampf(brain.target_danger * 0.6f, 0.0f, 1.4f);
        if (recently_hit) escore += 0.7f;
        if (not_worth_it) escore -= 2.0f;
        if (want_task_through) escore -= 1.8f;
        if (team_sense && !carried && !task_inside && best_enemy_dist > 5.0f) {
            if (unsupported) escore -= 1.1f;
            if (duty == _dir_help && task_dist < 8.0f) escore += 0.8f;
            if (team_post(duty) && !game_post_allows(task, enemy_pos) && !recently_hit)
                escore -= 1.5f;
        }
        bool emg = (best_enemy_dist < 5.5f || (recently_hit && best_enemy_dist < 11.0f));
        if (reasoning==2) escore+=reasoning_answer.fight_delta;
        push_cand(_intent_engage, escore, engage_target, retreating ? _bot_mode_retreat : _bot_mode_engage,
            false, engage_approach_route, engage_to_fight_spot, false, emg, (int)(best_enemy_handle & 0xFFFF));
    }
    // Advice competes with the bot's own plans. Leave a direct path for
    // the primary pursuer and anyone who actually sees the carrier.
    can_coach = job.role && !carried && !in_vehicle && !running_to_cover && !rush_big &&
        places_sense && !bot_ab_off(player_absolute_index, _bot_ab_objective) &&
        g_director.units[player_absolute_index & 15] == me->unit_index &&
        (!best_enemy_unit || best_enemy_dist > 8.0f) && vec_dist_sq(my_pos, job.target) > 2.25f;
    const bool split_hunt = job_splits_hunt(), post = job_posts();
    if (can_coach && (split_hunt || post || task.kind == _bot_task_none ||
        (task.kind == _bot_task_guard && task.weight == 1 && !task.shy))) {
        const float score = job_worth();
        push_cand(_intent_coach, score, job.target, _bot_mode_roam, false, false, false,
            false, false, job.slot);
    }
    if (task_goto && (task_dist > 0.4f || interaction) && (reasoning==2 || (!split_hunt && !post))) {
        const float oscore = task_worth();
        bool obj_emg = (carried != 0 || task.weight >= 2);
        int obj_mode = (best_enemy_unit != 0 && want_task_through) ? _bot_mode_engage
            : ((task.kind == _bot_task_hunt) ? _bot_mode_chase : _bot_mode_roam);
        push_cand(_intent_objective, oscore, task.pos, obj_mode,
            false, false, false, want_task_through, obj_emg, task.kind);
    } else if (task.kind == _bot_task_stand && task_inside) {
        float sscore = 6.6f + (carried ? 2.2f : 0.0f) + (objective_focus ? 1.4f : 0.0f);
        if (interaction) sscore += 2.0f;
        push_cand(_intent_objective, sscore, brain.task_spot, _bot_mode_hold, true, false, false, false,
            carried != 0 || interaction, _bot_task_stand);
    }
    // Use separate departure and arrival distances. Combat can still interrupt.
    const bool escort_post = !post && task.kind == _bot_task_escort && task.has_dest;
    const bool guard_post = task.kind == _bot_task_guard && (task.key == k_order_task_key || team_post(duty));
    const float boundary = escort_post ? (task.directed ? 2.f : 3.f) : task.radius + 1.f;
    const bool assigned_post = reasoning == 2 && (escort_post || guard_post) && !in_vehicle;
    const bool return_now = post_return_update(brain.post_return, assigned_post ? task.kind : 0,
        task.key, task.object_index, boundary, task_dist);
    const bool outside_post = assigned_post ? return_now : task_dist > boundary;
    if (escort_post && !in_vehicle && !running_to_cover &&
        outside_post && (!best_enemy_unit || best_enemy_dist > 6.0f)) {
        // Close up even if a patrol hold is still active. A close fight or
        // forced retreat takes precedence over maintaining the formation.
        float urgency = task.directed && task_dist > 7.0f ? 1.8f : 0.0f;
        push_cand(_intent_objective, (task.weight >= 2 ? 7.0f : 5.4f) + urgency, task.pos, _bot_mode_roam,
            false, false, false, best_enemy_unit != 0, false, task.kind);
    }
    if (guard_post && !in_vehicle && !running_to_cover &&
        outside_post && (!best_enemy_unit || best_enemy_dist > 6.0f)) {
        // Told to hold a place, and drawn away from it (a chase, a gun to pick up): back to it.
        float return_score = task_dist > 8.0f ? 7.6f : 6.4f;
        if (duty == _dir_help || duty == _dir_cutoff || duty == _dir_cover || duty == _dir_search) return_score += 0.8f;
        push_cand(_intent_objective, return_score, task.pos, _bot_mode_roam,
            false, false, false, best_enemy_unit != 0, false, task.kind);
    }
    // Only gate movement bids. A pickup already within reach remains usable.
    if (want_pickup && (!assigned_post || primary_empty ||
        post_allows_detour(return_now, boundary, vec_dist(task.pos, pickup_pos)))) {
        if (primary_empty) {
            push_cand(_intent_pickup, 8.4f, pickup_pos, _bot_mode_roam, false, false, false, false, true, 1);
        } else if (pickup_detour) {
            float pscore = 3.4f + brain.pickup_value * 1.55f;
            if (brain.pickup_is_powerup) pscore += 0.6f;
            push_cand(_intent_pickup, pscore, pickup_pos, _bot_mode_roam, false, false, false, false, false, 2);
        } else {
            push_cand(_intent_pickup, 2.3f + brain.pickup_value * 1.0f, pickup_pos, _bot_mode_roam, false, false, false, false, false, 3);
        }
    }
    if (planned) {
        float plscore = 3.2f;
        if (brain.plan_kind == _plan_relocate) plscore = 7.2f;
        else if (brain.plan_kind == _plan_hunt) plscore = 4.6f;
        else if (brain.plan_kind == _plan_control) plscore = 4.4f;
        else if (brain.plan_kind == _plan_support) plscore = 4.2f;
        else if (brain.plan_kind == _plan_push) plscore = 3.5f;
        else if (brain.plan_kind == _plan_investigate) plscore = 3.1f;
        push_cand(_intent_plan, plscore, plan_target, plan_mode, false, false, false, false,
            brain.plan_kind == _plan_relocate, brain.plan_kind);
    }
    if (radar_hunt) {
        real_point3d rt = g_nav.nodes[brain.radar_node].pos;
        if (brain.has_last_known_enemy && brain.radar_player == brain.recent_target_player_index) {
            brain.chase_pos = rt;
            brain.chase_stage = 1;
        }
        push_cand(_intent_chase, 3.6f + (brain.last_known_enemy_weak ? 0.8f : 0.0f), rt, _bot_mode_chase,
            false, false, false, false, false, 1);
    } else if (chasing) {
        real_point3d ct = brain.chase_pos;
        if (brain.fight_spot_node >= 0 && brain.fight_spot_node < g_nav.count && !brain.last_known_enemy_weak)
            ct = g_nav.nodes[brain.fight_spot_node].pos;
        push_cand(_intent_chase, 3.5f + (brain.last_known_enemy_weak ? 0.9f : 0.0f), ct, _bot_mode_chase,
            false, false, false, false, false, 2);
    }
    // Out of sight beside its spot, or he has just ducked out of his: back to it, and watch where he was for a
    // couple of seconds before going after him. (A bold one goes sooner; a man nearly down is gone after at once.)
    if (stand.set && !best_enemy_unit && !retreating && !in_vehicle && !brain.last_known_enemy_weak &&
        plan_player_alive((int)(stand.enemy & 15)))
    {
        if (stand.watch_tick == 0)
            stand.watch_tick = now_tick;
        if (now_tick - stand.watch_tick > 60 + (long)(45.0f * (temper.patient > 0.0f ? temper.patient : 0.0f))) {
            stand_drop(stand, (int)player_absolute_index, now_tick, _stand_gone, 0);
        } else {
            const bool there = (vec_dist_2d(my_pos, stand.fire) < 0.7f);
            push_cand(_intent_hold, 4.9f - 0.9f * temper.bold, stand.fire, _bot_mode_hold, there, false, false, false,
                false, -2);
        }
    } else {
        stand.watch_tick = 0;
    }
    if (has_action_spot) {
        real_point3d act_t = action_pos;
        if (!in_vehicle && g_nav.vantage_ready && likes_high_ground && now_tick >= brain.overlook_check_tick) {
            brain.overlook_check_tick = now_tick + 150;
            if (bot_rand_float() < brain.positional) {
                int spot = find_overlook(my_pos, action_pos, player_absolute_index, now_tick);
                if (spot >= 0) {
                    brain.goal_node = spot;
                    brain.hold_on_arrival = true;
                    brain.path_recalc_tick = now_tick;
                    brain.route_tick = 0;
                    act_t = g_nav.nodes[spot].pos;
                    tele_event(now_tick, player_absolute_index, "overlook", spot,
                        (long)(g_nav.nodes[spot].vantage * 100.0f));
                }
            }
        }
        push_cand(_intent_action, 2.9f, act_t, _bot_mode_roam, false, false, false, false, false, 0);
    }
    if (roam_ready) {
        if (roam_is_hold) {
            float hscore = 2.6f + 0.95f * brain.positional + (task_roam ? 0.7f : 0.0f);
            // (A patient bot is harder to pull off its place, and one getting its shield back harder still.)
            hscore += 0.4f * (temper.patient > 0.0f ? temper.patient : 0.0f) + (brain.settle_recharge ? 1.5f : 0.0f);
            if (g_nav.vantage_ready && brain.hold_node >= 0 && brain.hold_node < g_nav.count &&
                g_nav.nodes[brain.hold_node].vantage >= g_nav.vantage_good * 0.75f)
                hscore += 0.75f; // Slayer & guard high-vantage anchors hold cleanly against low-value noise!
            push_cand(_intent_hold, hscore, roam_target, _bot_mode_hold, true, false, false, false, false, brain.hold_node);
        } else {
            push_cand(_intent_roam, 2.0f + (task_roam ? 1.0f : 0.0f), roam_target, _bot_mode_roam,
                false, false, false, false, false, brain.goal_node);
        }
    }

    start_record();
    const bool offer_assist=reasoning_answer.assist && !finish_runup && !rush_big && !running_to_cover;
    if (reasoning==2 && offer_assist) {
        int peer=reasoning_answer.signal.peer;
        push_cand(_intent_support,reasoning_answer.assist_score,g_reason_read[peer].position,
            _bot_mode_roam,false,false,false,best_enemy_unit!=0,false,peer);
    }
    float evaluated[13]={};
    s_bot_intent_cand win;
    memset(&win, 0, sizeof(win));
    bool just_stuck = (now_tick < brain.no_route_until_tick || now_tick - brain.stuck_last_tick <= 6);
    bool emg_interrupt = (running_to_cover || rush_big || (best_enemy_unit && best_enemy_dist < 5.5f) ||
        (cur_shield <= 0.25f && recently_hit) || (primary_empty && want_pickup) || in_vehicle);
    if (bot_intent_decide((int)player_absolute_index, me->unit_index, now_tick, my_pos,
            my_unit->object.translational_velocity, carried != 0, task.kind, just_stuck, emg_interrupt,
            cands, cand_count, &win, reasoning==1?evaluated:nullptr))
    {
        nav_target = win.target;
        has_nav_target = true;
        mode = win.mode;
        holding = win.holding;
        approach_by_route = win.approach_by_route;
        to_fight_spot = win.to_fight_spot;
        task_through = win.task_through;
        intent_kind = win.kind;
        if (intent_kind == _intent_coach)
            g_director_live.followed[player_absolute_index & 15] = now_tick;
        if (task_through) {
            to_fight_spot = false;
            approach_by_route = false;
            brain.fight_spot_node = -1;
        }
    }
    if (reasoning) {
        // Shadow compares bids on the same live observations. Never call the
        // stateful arbiter twice or advance the game's random stream.
        int predicted=intent_kind;
        if (reasoning==1 && (offer_assist || reasoning_answer.cover_delta!=0.f)) {
            float best=-1e9f;
            for (int i=0;i<cand_count;i++) {
                int k=cands[i].kind;
                float bid=evaluated[i]+(k==_intent_cover?reasoning_answer.cover_delta:
                    k==_intent_engage?reasoning_answer.fight_delta:0.f);
                if (bid>best) {best=bid; predicted=k;}
            }
            if (offer_assist && reasoning_answer.assist_score>best) predicted=_intent_support;
        }
        reason_publish(squad_slot,reasoning_answer,intent_kind,predicted,now_tick,reasoning==2);
        if (reasoning==2 && running_to_cover && intent_kind==_intent_engage &&
            reasoning_answer.cover_delta<0.f) {
            running_to_cover=false;
            mode=_bot_mode_engage;
        }
    }
    if (reasoning==2 && horizon_finish(horizon,intent_kind,now_tick))
        tele_event(now_tick,squad_slot,"horizon",horizon_bits(horizon)>>16,intent_kind);
    if (movement_only) {
        // Supply the travel intent. The usual planner, crossing controller,
        // safety checks and action generation still run on the actual biped.
        has_nav_target = true;
        nav_target = task.pos;
        intent_kind = _intent_objective;
        mode = _bot_mode_chase;
        to_fight_spot = approach_by_route = holding = false;
        task_through = true;
    }
    if (best_enemy_unit && task_inside && task.kind == _bot_task_stand) {
        to_fight_spot = false;
        approach_by_route = false;
        brain.fight_spot_node = -1;
    }
}
