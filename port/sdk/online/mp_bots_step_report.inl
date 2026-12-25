// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). The logs, and the finished set of inputs.
void s_bot_now::report()
{
    // ---- 7. Simulation log (and the playtest log): where this bot is and what it is doing, once a second ----
    if (bot_tele_on()) {
        brain.tele_distance += vec_dist_2d(my_pos, brain.tele_last_pos);
        brain.tele_last_pos = my_pos;
        if (now_tick >= brain.tele_next_tick) {
            brain.tele_next_tick = now_tick + 30;
            int near_node = nav_find_nearest(my_pos);
            long vantage = (near_node >= 0 && vec_dist(my_pos, g_nav.nodes[near_node].pos) < 3.0f)
                ? (long)(g_nav.nodes[near_node].vantage * 100.0f) : -999;
            char line[320];
            csnzprintf(line, sizeof(line),
                "botsim S t=%ld p=%ld x=%ld y=%ld z=%ld sh=%ld m=%s tg=%ld vis=%d v=%ld d=%ld f=%d br=%d w=%d ed=%ld rz=%d wd=%ld pi=%ld aa=%ld tk=%d td=%ld fo=%d\n",
                now_tick, player_absolute_index, (long)(my_pos.x * 100.0f), (long)(my_pos.y * 100.0f),
                (long)(my_pos.z * 100.0f), (long)(cur_shield * 100.0f), k_bot_mode_names[brain.mode],
                best_enemy_handle != NONE ? (best_enemy_handle & 0xFFFF) : -1L, enemies_visible_count, vantage,
                (long)(brain.tele_distance * 100.0f), primary_trigger > 0.0f ? 1 : 0, move_branch,
                holding_melee_only ? 2 : (scoped_wep ? 1 : 0),
                best_enemy_unit ? (long)(best_enemy_dist * 100.0f) : -1L,
                !best_enemy_unit ? 0 : (best_enemy_dist <= wep_use.full ? 1 : (best_enemy_dist <= wep_use.reach ? 2 : 3)),
                primary_def_index != NONE ? (primary_def_index & 0xFFFF) : -1L, (long)(brain.pitch * 100.0f),
                action->aim_assist_data.object_index != NONE ? (long)(action->aim_assist_data.primary_autoaim_level * 100.0f) : -1L,
                task.kind * 10 + task.weight, task.kind != _bot_task_none ? (long)(task_dist * 100.0f) : -1L, focus);
            bot_tele_out(line);
            // ... and what it was making for and why: the objective's place, where it was going this second (nav),
            // whether the map had a way there (rs 1 yes, 2 only as near as it goes, 3 none), how short of it that
            // fell, why it put the objective or the fight first, retreating, holding a spot, its side's urgency.
            char line2[320];
            csnzprintf(line2, sizeof(line2),
                "botsim S2 t=%ld p=%ld tx=%ld ty=%ld tz=%ld nx=%ld ny=%ld nz=%ld nav=%d rs=%d ug=%ld fw=%d ret=%d hold=%d urg=%d cut=%d plan=%d veh=%ld pl=%d thr=%d sg=%d\n",
                now_tick, player_absolute_index, (long)(task.pos.x * 100.0f), (long)(task.pos.y * 100.0f),
                (long)(task.pos.z * 100.0f), (long)(nav_target.x * 100.0f), (long)(nav_target.y * 100.0f),
                (long)(nav_target.z * 100.0f), has_nav_target ? 1 : 0, brain.route_state,
                (now_tick - brain.unreach_last_tick < 60) ? (long)(brain.unreach_gap * 100.0f) : -1L, brain.focus_why,
                running_to_cover ? 2 : (retreating ? 1 : 0), holding ? 1 : 0,
                (int)(world_urgency(g_obj_players[player_absolute_index & 15].side) * 100.0f), brain.hunt_cutting_off ? 1 : 0,
                brain.plan_kind, brain.veh_want != NONE ? (long)(brain.veh_want & 0xFFFF) : -1L,
                // (The place it is in, and how much enemy it reckons can see into it: mp_bots_picture.inl.)
                my_place, (my_place >= 0) ? (int)(g_pic_threat[player_absolute_index & 15][my_place] * 100.0f) : -1,
                stands_ground ? 1 : 0);
            bot_tele_out(line2);
            brain.tele_distance = 0.0f;
            if (bot_sim_enabled())
                sim_log_strangers(now_tick);
        }
    }

    // Late look changes must preserve the world direction that cleared the obstacle checks.
    if ((route_active || sidestepping) && brain.yaw != move_yaw_basis) {
        float delta = move_yaw_basis - brain.yaw;
        float fwd = move_fwd;
        move_fwd = fwd * cosf(delta) - move_left * sinf(delta);
        move_left = fwd * sinf(delta) + move_left * cosf(delta);
    }

    // ---- 8. Fill final player_action ----
    action->control_context = 1;
    action->control_context_identifier = (unsigned long)(my_unit->unit.control_context_identifier & 0xFu);
    action->desired_facing_angles.yaw = brain.yaw;
    action->desired_facing_angles.pitch = brain.pitch;
    action->throttle.i = clampf(move_fwd, -1.0f, 1.0f);
    action->throttle.j = clampf(move_left, -1.0f, 1.0f);
    if (port_diag_enabled()) {
        PD_ADD(PM_BOT_ACTIONS, 1);
        // Rotate the sampled slot and keep related decisions on the very same tick.
        if (now_tick % 150 == bot_slot * 9) {
            PD_EVENT(PD_BOT, bot_slot, brain.skill_tier, brain.mode, intent_kind);
            PD_EVENT(PD_ROUTE, bot_slot, brain.route_from_node, brain.route_step_node, brain.route_goal_node);
            if (brain.route_idx >= 0 && brain.route_idx < brain.route_len)
                PD_EVENT(PD_PATH, bot_slot, brain.route_idx, brain.route_len, brain.route_nodes[brain.route_idx]);
            const auto role = carried && g_director.order[bot_slot].role == _dir_carry ? _dir_carry : duty;
            PD_EVENT(PD_TEAM, bot_slot, role ? role : job.role, role != _dir_free || advice.shared, can_coach);
            PD_EVENT(PD_TEMPER, bot_slot, temper.bold * 100, temper.flank * 100, temper.team * 100);
            PD_EVENT(PD_COMBAT, bot_slot, brain.focus_why, best_enemy_unit != 0, primary_trigger > 0.0f);
            PD_EVENT(PD_OBJECTIVE, 3, bot_slot, task.kind, task.weight);
        }
    }
    if (bot_tele_on()) {
        auto &trace = brain.travel_trace;
        int layers = (g_surf.ready ? 1 : 0) | (places_ready() ? 2 : 0);
        if (!trace.sampled || layers != trace.layers) {
            trace.layers = layers;
            tele_event(now_tick, player_absolute_index, "layers", layers, g_nav.count);
        }
        if (!trace.sampled || trace.branch != move_branch || trace.intent != intent_kind) {
            trace.branch = move_branch;
            trace.intent = intent_kind;
            tele_event(now_tick, player_absolute_index, "steer", intent_kind, move_branch);
            tele_event(now_tick, player_absolute_index, "stick", (long)(action->throttle.i * 100), (long)(action->throttle.j * 100));
        }
        trace.sampled = true;
    }
    action->primary_trigger = primary_trigger;
    action->secondary_trigger = 0.0f;
    action->control_flags = flags;
    if (moving_lane && (flags & (1UL << 1)) && brain.leap_tick == now_tick)
        nav_lane_observation(bot_slot, now_tick, moving_lane, me->unit_index, my_pos, "input");
    // Log an interrupted approach separately from a physically missed
    // jump. These are the flags at cancellation, not inferred impacts.
    if (was_entering && !tx_aborted && !tx_landed && motion_tx_get(bot_slot)->lane != observed_lane &&
        bot_tele_on()) {
        const bool blocked = tracked_lane && (nav_lane_vetoed(bot_slot,*tracked_lane,now_tick) ||
            tracked_lane->blocked_until > now_tick);
        const char *why = !valid_lane ? "invalid" : blocked ? "deferred" : in_vehicle ? "vehicle" :
            escaping ? "escape" : dodging ? "dodge" : running_to_cover ? "cover" : holding ? "hold" :
            !route_active && best_enemy_unit ? "fight" : !route_active ? "no_goal" : "replan";
        nav_lane_observation(bot_slot,now_tick,observed_lane,me->unit_index,my_pos,"cancel",why);
    }
    if (test_journey) {
        int id = brain.route_idx >= 0 && brain.route_idx < brain.route_len ? brain.route_lanes[brain.route_idx] : 0;
        sim_journey_control(bot_slot,now_tick,my_pos,nav_target,brain.route_from_node,brain.route_step_node,id,
            action->throttle.i,action->throttle.j,(action->control_flags & (1UL << 1)) != 0,on_ground);
    }
    action->action_flags = (unsigned short)(button_flags & 0x3FFFu);
    action->desired_weapon_set = desired_weapons;
    action->desired_grenade_index = desired_grenade;
    action->desired_zoom_level = desired_zoom;
    action->player_velocity_exceeds_motion_sensor_threshold =
        ((flags & (1UL << 0)) == 0 && (move_fwd * move_fwd + move_left * move_left) > 0.25f);

    if (record) {
        auto &f=*record;
        f.pos=my_pos;
        const auto &v=my_unit->object.translational_velocity;
        f.velocity={v.i,v.j,v.k};
        f.goal=travel_destination;
        f.target=nav_target;
        f.intent=intent_kind;
        f.task=task.kind;
        f.plan=brain.plan_kind;
        if (reasoning==2) f.state|=horizon_bits(horizon);
        f.focus=brain.focus_why;
        f.branch=move_branch;
        f.mode=brain.mode;
        f.state|=(on_ground?1:0)|(holding?2:0)|(in_vehicle?4:0)|(has_nav_target?8:0)|
            (route_active?16:0)|(tx_landed?256:0)|(dodging?512:0)|(retreating?1024:0);
        f.buttons=(int)flags;
        f.from=brain.route_from_node;
        f.step=brain.route_step_node;
        f.cursor=brain.route_idx;
        f.length=brain.route_len;
        f.route_state=brain.route_state;
        for (int i=0;i<f.length && i<12;++i) f.route[i]=brain.route_nodes[i];
        const auto &cross=*motion_tx_get(bot_slot);
        f.phase=cross.phase;
        f.speed_trait=tx_speed;
        f.gravity_trait=tx_gravity;
        f.kind=cross.kind;
        f.src=cross.src_rect;
        f.dst=cross.dst_rect;
        f.takeoff=cross.takeoff;
        f.landing=cross.land;
        f.forward=action->throttle.i;
        f.left=action->throttle.j;
        f.yaw=brain.yaw;
        f.pitch=brain.pitch;
        f.shield=cur_shield;
        f.place=my_place;
        f.threat=my_place>=0 ? g_pic_threat[bot_slot][my_place] : -1;
        f.human=-1;
        for (int i=0;i<16;++i) {
            const auto &p=g_obj_players[i];
            if (p.present && p.alive && !p.bot && (f.human<0 ||
                vec_dist_sq(p.pos,my_pos)<vec_dist_sq(f.human_pos,my_pos))) {
                f.human=i;
                f.human_pos=p.pos;
            }
        }
        record_push(g_record_history[bot_slot],f,record_write);
        static long last_record_flush=-1;
        if (g_record_file && (f.bookmark || now_tick%30==0) && !g_record_stopped && last_record_flush!=now_tick) {
            if (fflush(g_record_file)!=0)
                record_stop("botsim FRAMES stopped=flush\n");
            last_record_flush=now_tick;
        }
    }
}
