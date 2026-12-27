// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Where to look.
void s_bot_now::aim()
{
    // ---- 4. Aiming ----
    // The bot does nothing about an enemy until its reaction time has passed since first seeing them.
    reaction_ready = (best_enemy_unit != 0 && (now_tick - brain.target_spotted_tick) >=
        (brain.react_ticks > 0 ? brain.react_ticks : skill.reaction_ticks));
    if (now_tick >= brain.aim_drift_next_tick) {
        // Pick a tiny new steady offset every 0.55..1.0s — smooth, natural, never shakes side to side!
        brain.aim_drift_goal_yaw = bot_rand_signed() * skill.aim_jitter;
        brain.aim_drift_goal_pitch = bot_rand_signed() * skill.aim_jitter * 0.55f;
        brain.aim_drift_next_tick = now_tick + 16 + (long)(bot_rand() % 16u);
    }
    float drift_lerp = clampf(dt * 3.2f, 0.0f, 1.0f);
    brain.aim_drift_yaw += (brain.aim_drift_goal_yaw - brain.aim_drift_yaw) * drift_lerp;
    brain.aim_drift_pitch += (brain.aim_drift_goal_pitch - brain.aim_drift_pitch) * drift_lerp;

    // The hand (k_bot_hand): how far off the point it means to aim at the crosshair is just now. The same slow,
    // smooth wander as above, never a shake, but as wide as the shot is hard, and wider or narrower by what the
    // bot's own count of shots and hits says it must be to land no more than people do (Bot Difficulty widens or
    // narrows it further: bot_difficulty_hand_scale).
    const bool hand_on = !bot_ab_off(player_absolute_index, _bot_ab_hand);
    const s_bot_hand &hand = k_bot_hand[brain.skill_tier];
    const int hand_class = bot_hand_class(wep_use, holding_melee_only);
    const float hand_loose = bot_hand_count(brain.skill_tier, player_absolute_index, hand_class, hand) *
                             bot_difficulty_hand_scale(player_absolute_index);
    hand_yaw = brain.aim_drift_yaw; hand_pitch = brain.aim_drift_pitch;
    if (hand_on) {
        float amp = hand.steady;
        if (best_enemy_unit && best_enemy_dist > 0.3f) {
            // How fast the target crosses the view: its movement against the bot's own, across the line between.
            const real_vector3d &mv = my_unit->object.translational_velocity;
            const real_vector3d &ev = brain.track_vel[brain.track_head];
            real_vector3d line = { enemy_pos.x - my_pos.x, enemy_pos.y - my_pos.y, enemy_pos.z - my_pos.z };
            float line_len = sqrtf(line.i * line.i + line.j * line.j + line.k * line.k);
            if (line_len > 0.3f) {
                real_vector3d rel = { ev.i - mv.i, ev.j - mv.j, ev.k - mv.k };
                float along = (rel.i * line.i + rel.j * line.j + rel.k * line.k) / line_len;
                float across2 = rel.i * rel.i + rel.j * rel.j + rel.k * rel.k - along * along;
                // (No more for someone crossing at arm's length than for someone at a few paces: up close the
                // target fills the view, and people land most of their shots there.)
                amp += hand.track * clampf(sqrtf(across2 > 0.0f ? across2 : 0.0f) / line_len, 0.0f, 0.5f);
            }
        }
        if (!on_ground)
            amp += hand.air;
        // (The knock itself is there at once, before the bot has made anything of it.)
        long hurt_age = now_tick - (bot_reflex_on(player_absolute_index) ? g_obj_players[player_absolute_index & 15].hit_tick
            : brain.last_damage_tick);
        if (hurt_age >= 0 && hurt_age < 15)
            amp += hand.hurt * (1.0f - (float)hurt_age / 15.0f);
        if (my_unit->unit.current_zoom_level >= 0) {
            // Through a scope the same hand covers less of the world.
            float mag = (my_unit->unit.current_zoom_level >= 1) ? wep_use.zoom_max : wep_use.zoom_min;
            if (mag > 1.0f)
                amp /= sqrtf(mag);
        }
        amp *= hand_loose;
        brain.hand_amp += (amp - brain.hand_amp) * clampf(dt * 5.0f, 0.0f, 1.0f);
        if (now_tick >= brain.hand_next_tick) {
            brain.hand_goal_yaw = bot_hand_bell();
            brain.hand_goal_pitch = bot_hand_bell();
            brain.hand_lead_goal = 1.0f + bot_rand_signed() * hand.lead_slack;
            brain.hand_next_tick = now_tick + 14 + (long)(bot_rand() % 18u);
        }
        brain.hand_u_yaw += (brain.hand_goal_yaw - brain.hand_u_yaw) * drift_lerp;
        brain.hand_u_pitch += (brain.hand_goal_pitch - brain.hand_u_pitch) * drift_lerp;
        if (brain.hand_lead <= 0.0f)
            brain.hand_lead = 1.0f;
        brain.hand_lead += (brain.hand_lead_goal - brain.hand_lead) * drift_lerp;
        float settle_keep = 1.0f - clampf(dt * 3.5f, 0.0f, 1.0f);
        brain.hand_settle_yaw *= settle_keep;
        brain.hand_settle_pitch *= settle_keep;
        hand_yaw = brain.hand_u_yaw * brain.hand_amp + brain.hand_settle_yaw;
        hand_pitch = brain.hand_u_pitch * brain.hand_amp * 0.6f + brain.hand_settle_pitch;
    }

    desired_yaw = brain.yaw;
    desired_pitch = 0.0f;

    // Check if we want to look at last_known_enemy_pos to throw a flush grenade, and pick the best grenade type.
    wants_cover_flush = false;
    has_grenade = false;
    desired_weapons = my_unit->unit.desired_weapon_set;
    desired_grenade = my_unit->unit.desired_grenade_index;
    desired_zoom = -1;
    memset(&nade_info, 0, sizeof(nade_info));
    {
        int nade_sit = 0; // 0: direct stick/duel, 1: cover flush, 2: anti-vehicle, 3: cluster/retreat
        if (!best_enemy_unit && brain.has_last_known_enemy && !brain.flushed_last_known)
            nade_sit = 1;
        else if (best_enemy_unit && best_threat.vehicle != NONE)
            nade_sit = 2;
        else if (retreating || enemies_visible_count >= 2)
            nade_sit = 3;
        short picked_g = bot_pick_grenade_slot(my_unit, nade_sit, &nade_info);
        if (picked_g >= 0) {
            desired_grenade = picked_g;
            has_grenade = true;
        } else if (desired_grenade < 0 || desired_grenade >= 4 || my_unit->unit.grenade_counts[desired_grenade] <= 0) {
            short next_g = unit_inventory_next_grenade(me->unit_index, desired_grenade, 1);
            if (next_g >= 0) {
                desired_grenade = next_g;
                nade_info = bot_grenade_info(desired_grenade);
                has_grenade = (desired_grenade >= 0 && desired_grenade < 4 && my_unit->unit.grenade_counts[desired_grenade] > 0);
            }
        } else {
            nade_info = bot_grenade_info(desired_grenade);
            has_grenade = true;
        }
    }

    last_known_dist = brain.has_last_known_enemy ? vec_dist(my_pos, brain.last_known_enemy_pos) : 999.0f;
    long lost_age = now_tick - brain.target_lost_tick;
    if (!best_enemy_unit && brain.has_last_known_enemy && !brain.flushed_last_known &&
        has_grenade && now_tick >= brain.grenade_cooldown_tick &&
        lost_age >= 5 && lost_age <= 75 &&
        last_known_dist >= 2.2f && last_known_dist <= 12.0f)
    {
        // A grenade after someone who ducked out of sight is for finishing them, or now and then for keeping them
        // from coming straight back round the corner. Made up once for each time someone gets away.
        if (grenade_sense && !brain.flush_decided) {
            brain.flush_decided = true;
            if (bot_rand_float() > (brain.last_known_enemy_weak ? 0.7f : 0.15f))
                brain.flushed_last_known = true;
        }
        if (!brain.flushed_last_known)
            wants_cover_flush = true;
    }

    real_point3d flush_target_pt = brain.last_known_enemy_pos;
    flush_arc_ok = false;

    bool at_cover = (running_to_cover && vec_dist_2d(my_pos, brain.cover_pos) < 2.0f);

    // Facing a dot on the tracker while on the way somewhere: fine when it is roughly ahead or to the side, or
    // close. Nobody runs any distance backwards to keep facing a dot well behind them: they look where they are going.
    bool radar_look_ok = true;
    if (brain.radar_player != NONE && has_nav_target && !holding) {
        real_point3d toward = (brain.route_step_node >= 0 && brain.route_step_node < g_nav.count)
            ? g_nav.nodes[brain.route_step_node].pos : nav_target;
        float dot_dist = vec_dist_2d(my_pos, brain.radar_pos);
        if (vec_dist_2d(my_pos, toward) > 0.8f && dot_dist > 3.5f) {
            float travel_yaw = atan2f(toward.y - my_pos.y, toward.x - my_pos.x);
            float dot_yaw = atan2f(brain.radar_pos.y - my_pos.y, brain.radar_pos.x - my_pos.x);
            radar_look_ok = (fabsf(angle_diff(travel_yaw, dot_yaw)) < 1.9f);
        }
    }

    if (rush_look) {
        float dx = brain.big_pos.x - my_eye.x, dy = brain.big_pos.y - my_eye.y, dz = brain.big_pos.z + 0.3f - my_eye.z;
        float hdist = sqrtf(dx * dx + dy * dy);
        desired_yaw = wrap_yaw(atan2f(dy, dx));
        desired_pitch = clampf(atan2f(dz, hdist > 0.1f ? hdist : 0.1f), -1.2f, 1.2f);
    } else if (best_enemy_unit && reaction_ready && !look_where_going) {
        // Aim from a slightly old sighting of the target, carried forward along the way it was moving then. On a
        // target moving steadily that lands exactly on them. When they reverse a strafe or jump, the bot keeps
        // aiming where they would have been until its read catches up, and misses for that moment.
        // (Bot Difficulty makes the read older on Easy and newer on Legendary and Mythic, with the hand as without it.)
        int delay = (hand_on ? bot_difficulty_track_delay(bot_difficulty_of(player_absolute_index), hand.track_delay)
                             : skill.track_delay_ticks) + bot_reflex_lag_ticks(player_absolute_index);
        if (delay > brain.track_count - 1)
            delay = brain.track_count - 1;
        if (delay < 0)
            delay = 0;
        int sample = (brain.track_head - delay + BOT_TRACK_HISTORY) % BOT_TRACK_HISTORY;
        real_point3d aim_pt = brain.track_pos[sample];
        const real_vector3d &seen_vel = brain.track_vel[sample];

        // Weapon- and posture-aware aim height:
        //   - Respect enemy crouch posture (crouch_amount 0..1 lowers chest & head cleanly).
        //   - Explosives (Rocket/Brute Shot/Fuel Rod) aim at feet/ground for reliable splash when enemy is on foot.
        //   - Headshot power weapons (Sniper/Beam Rifle) aim head EVEN ON FULL SHIELDS.
        //   - Precision weapons (BR/Carbine/Magnum) aim high-chest while shielded, shifting cleanly to head on pop.
        //   - Non-headshot weapons (AR/SMG/PR/Shotgun/Laser) stay center-mass for maximum hit rate.
        bool enemy_in_veh = (best_enemy_unit->object.parent_object_index != NONE);
        float enemy_crouch = enemy_in_veh ? 0.0f : clampf(best_enemy_unit->unit.crouch, 0.0f, 1.0f);
        float chest_z = 0.42f - 0.14f * enemy_crouch;
        float head_z = 0.60f - 0.17f * enemy_crouch;
        bool shields_down = (foe_shield <= 0.10f);
        float target_z = chest_z;
        if (wep_use.explosive && !enemy_in_veh) {
            // Check if enemy is near solid ground so splash catches their feet; if high mid-air, aim center-mass.
            real_point3d e_probe = { aim_pt.x, aim_pt.y, aim_pt.z + 0.35f };
            real_vector3d e_down = { 0.0f, 0.0f, -1.6f };
            float ft = 1.0f;
            if (bot_ray_solid(e_probe, e_down, best_enemy_unit_index, &ft))
                target_z = (0.35f - ft * 1.6f) + 0.05f;
            else
                target_z = chest_z;
        } else if (wep_use.headshot_through_shields) {
            // A sniper's head shot is for someone standing still, or coming straight on, or walking steadily. On
            // someone strafing a player puts it in the body, which is three times the size, and does it twice; and
            // with the shield already gone the body is all it takes. (Bots used to go for the head every time and
            // landed anything at all in one sniper fight in three, where the people they met landed in most.)
            float head_share = 1.0f;
            if (hand_on) {
                float lx = aim_pt.x - my_eye.x, ly = aim_pt.y - my_eye.y;
                float ll = sqrtf(lx * lx + ly * ly);
                float across = (ll > 0.1f) ? fabsf(seen_vel.j * lx - seen_vel.i * ly) / ll : 0.0f;
                head_share = shields_down ? 0.0f : clampf(1.0f - (across - 0.5f) / 1.1f, 0.0f, 1.0f);
            }
            target_z = chest_z + 0.03f + (head_z - chest_z - 0.03f) * skill.headshot_skill * head_share;
        } else if (wep_use.headshot_capable) {
            target_z = shields_down ? (chest_z + (head_z - chest_z) * skill.headshot_skill) : (chest_z + 0.04f);
        }
        aim_pt.z += target_z;

        // How far ahead to carry the sighting: its age, the time the crosshair takes to settle, and the time this
        // weapon's shot takes to get there (next to nothing for a Battle Rifle, a lot for a Needler or rocket).
        float flight = 0.0f;
        if (primary_weapon && !holding_melee_only) {
            flight = weapon_estimate_time_to_target(primary_weapon_index, 0, best_enemy_dist);
            if (!(flight >= 0.0f) || flight > 2.0f)
                flight = 0.0f; // nonsense from an odd weapon: do not lead
            if (flight > 0.55f)
                flight = 0.55f;
        }
        float ahead = (float)delay * dt + 0.9f / skill.aim_gain + flight * skill.lead_accuracy;
        if (hand_on)
            ahead *= brain.hand_lead; // a person's lead on a moving target is a little long or short
        aim_pt.x += seen_vel.i * ahead;
        aim_pt.y += seen_vel.j * ahead;
        aim_pt.z += seen_vel.k * ahead * (wep_use.explosive ? 0.15f : 0.5f);

        float dx = aim_pt.x - my_eye.x;
        float dy = aim_pt.y - my_eye.y;
        float dz = aim_pt.z - my_eye.z;
        float hdist = sqrtf(dx * dx + dy * dy);
        float true_yaw = atan2f(dy, dx);
        float true_pitch = atan2f(dz, hdist > 0.05f ? hdist : 0.05f);
        if (hand_on && brain.hand_settle_due) {
            // The swing onto someone new ends a little off, by the size of the swing, and is then corrected.
            brain.hand_settle_due = false;
            float swing = fabsf(angle_diff(brain.yaw, true_yaw)) + fabsf(true_pitch - brain.pitch);
            float off = clampf(swing * hand.settle, 0.0f, 0.10f);
            brain.hand_settle_yaw = bot_hand_bell() * off;
            brain.hand_settle_pitch = bot_hand_bell() * off * 0.5f;
            hand_yaw += brain.hand_settle_yaw;
            hand_pitch += brain.hand_settle_pitch;
        }
        desired_yaw = wrap_yaw(true_yaw + hand_yaw);
        desired_pitch = clampf(true_pitch + hand_pitch, -1.35f, 1.35f);
    } else if (wants_cover_flush) {
        // Flush enemy hiding behind cover with a ballistic throw (or corner-bank for Frags)!
        flush_target_pt = brain.last_known_enemy_pos;
        flush_target_pt.z += 0.12f;
        if (nade_info.kind == _bot_nade_frag) {
            real_point3d bank_pt;
            if (bot_find_frag_bank_point(my_eye, brain.last_known_enemy_pos, me->unit_index, &bank_pt))
                flush_target_pt = bank_pt;
        }
        float gy = desired_yaw, gp = desired_pitch;
        if (bot_solve_grenade_arc(nade_info, my_eye, flush_target_pt, &gy, &gp, 0)) {
            desired_yaw = gy;
            desired_pitch = gp;
            flush_arc_ok = true;
        } else {
            float dx = flush_target_pt.x - my_eye.x;
            float dy = flush_target_pt.y - my_eye.y;
            float dz = flush_target_pt.z - my_eye.z;
            float hdist = sqrtf(dx * dx + dy * dy);
            desired_yaw = wrap_yaw(atan2f(dy, dx));
            desired_pitch = clampf(atan2f(dz, hdist > 0.1f ? hdist : 0.1f) + last_known_dist * 0.032f, -1.1f, 1.1f);
        }
    } else if (now_tick >= brain.hurt_react_tick && now_tick < brain.hurt_turn_until_tick && !running_to_cover) {
        desired_yaw = brain.hurt_yaw;
        desired_pitch = 0.0f;
    } else if (route_active && brain.stuck_escape_ticks > 0 && now_tick - brain.stuck_last_tick <= 45) {
        desired_yaw = brain.stuck_escape_yaw;
        desired_pitch = 0.0f;
    } else if (task.kind == _bot_task_board && !best_enemy_unit && task_dist < 2.5f) {
        // At the vehicle: look at the seat (the game lets in a player who is looking at it).
        float dx = board_look.x - my_eye.x, dy = board_look.y - my_eye.y, dz = board_look.z - my_eye.z;
        float hdist = sqrtf(dx * dx + dy * dy);
        desired_yaw = wrap_yaw(atan2f(dy, dx));
        desired_pitch = clampf(atan2f(dz, hdist > 0.1f ? hdist : 0.1f), -1.2f, 1.2f);
    } else if (brain.radar_player != NONE && brain.radar_level == 0 && brain.radar_face && !best_enemy_unit &&
               !running_to_cover && radar_look_ok)
    {
        // A dot on the tracker, taken to be on this floor: turn to face it. (The tracker gives no height, so level.)
        desired_yaw = wrap_yaw(atan2f(brain.radar_pos.y - my_pos.y, brain.radar_pos.x - my_pos.x));
        desired_pitch = 0.0f;
    } else if ((at_cover || holding || has_nav_target) && (!best_enemy_unit || look_where_going)) {
        // Decoupled human gaze (mp_bots_gaze.inl): look down the corridor at head height, pre-aim corners before
        // rounding them, sweep genuine open sightlines when holding/in cover, and glance at active threat lanes.
        s_gaze_ctx gc;
        memset(&gc, 0, sizeof(gc));
        gc.now_tick = now_tick;
        gc.abs = (int)player_absolute_index;
        gc.unit_index = me->unit_index;
        gc.my_pos = my_pos;
        gc.my_eye = my_eye;
        gc.cur_yaw = brain.yaw;
        gc.cur_pitch = brain.pitch;
        gc.holding = (holding && !best_enemy_unit);
        gc.at_cover = (at_cover && !best_enemy_unit);
        gc.look_where_going = look_where_going;
        gc.on_ground = on_ground;
        gc.launched = brain.launched;
        gc.leap_active = (brain.leap_go || (brain.leap_kind >= _nav_special_hop && brain.leap_kind <= _nav_special_gap &&
            vec_dist_2d(my_pos, brain.leap_takeoff) < 1.4f));
        gc.leap_land = brain.leap_land;
        gc.has_lookahead = nav_route_lookahead(brain, my_pos, &gc.look_near, &gc.look_far, &gc.has_corner);
        gc.nav_target = nav_target;
        gc.has_nav_target = has_nav_target;
        if (at_cover && know_threat) {
            gc.has_threat = true;
            gc.threat_pos = brain.threat_pos;
        } else if (brain.guard_alert) {
            gc.has_threat = true;
            gc.threat_pos = brain.guard_alert_pos;
        } else if (hurt_watch && brain.hurt_by_tick > brain.target_lost_tick) {
            // Somebody over there shot at it a few seconds ago, and it has not found out who.
            gc.has_threat = true;
            gc.threat_pos = brain.hurt_pos;
        } else if (brain.has_last_known_enemy && now_tick - brain.target_lost_tick <= (pic_watch_count > 0 ? 120 : 240)) {
            gc.has_threat = true;
            gc.threat_pos = brain.last_known_enemy_pos;
        } else if (stand.set) {
            gc.has_threat = true;
            gc.threat_pos = stand.enemy_at;
        }
        gc.has_enemy_area = has_enemy_area;
        gc.enemy_area_pos = enemy_area_pos;
        gc.watch_count = pic_watch_count;
        for (int i = 0; i < pic_watch_count && i < 3; i++) {
            gc.watch_pos[i] = pic_watch_pos[i];
            gc.watch_weight[i] = pic_watch_weight[i];
        }
        gc.positional = brain.positional;
        bot_gaze_compute(gc, &desired_yaw, &desired_pitch);
    }
}
