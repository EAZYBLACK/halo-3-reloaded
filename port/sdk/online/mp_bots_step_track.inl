// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). What the motion tracker showed, and keeping or changing the target.
void s_bot_now::track()
{
    // ---- Motion tracker: what the glance showed, and what to make of it ----
    if (radar_read) {
        brain.radar_next_read_tick = now_tick +
            (best_enemy_unit ? 24 + (long)(bot_rand() % 26u) : 7 + (long)(bot_rand() % 9u));
        if (radar_best_handle != NONE && !bot_ab_off(player_absolute_index, _bot_ab_places))
            picture_note((int)(player_absolute_index & 15), (int)(radar_best_handle & 0xFFFF), radar_best_pos, now_tick, _pic_tracker);
        if (radar_best_handle != NONE) {
            // A different player's dot at the spot the bot is already minding is the same business (several enemies
            // standing together: the nearest of them changes from glance to glance, and starting afresh each time
            // meant the bot never got as far as working out they were on another floor, or giving up).
            bool minded = true;
            bool same_spot = (brain.radar_player != NONE && brain.radar_player != radar_best_handle &&
                (radar_best_pos.x - brain.radar_pos.x) * (radar_best_pos.x - brain.radar_pos.x) +
                (radar_best_pos.y - brain.radar_pos.y) * (radar_best_pos.y - brain.radar_pos.y) < 4.0f * 4.0f);
            if (same_spot)
                brain.radar_player = radar_best_handle;
            long &due = g_sense_self[player_absolute_index & 15].dot_due;
            if (brain.radar_player != radar_best_handle && bot_reflex_on(player_absolute_index) &&
                (due == 0 || now_tick < due || now_tick - due > 60)) {
                // (A new dot: a moment to take it in, and it is minded from the glance after.)
                if (due == 0 || now_tick - due > 60)
                    due = now_tick + sense_react((int)player_absolute_index, _bot_react_turn, now_tick);
                brain.radar_next_read_tick = due;
                minded = false;
            } else if (brain.radar_player != radar_best_handle) {
                due = 0;
                brain.radar_player = radar_best_handle;
                brain.radar_first_tick = now_tick;
                brain.radar_level = 0;
                brain.radar_clear_looks = 0;
                brain.radar_node = -1;
                brain.radar_face = false;
                brain.radar_hunting = false;
                float d = sqrtf((radar_best_pos.x - my_pos.x) * (radar_best_pos.x - my_pos.x) +
                    (radar_best_pos.y - my_pos.y) * (radar_best_pos.y - my_pos.y));
                tele_event(now_tick, player_absolute_index, "radar", (long)(d * 100.0f), radar_dots);
            }
            if (minded) {
                brain.radar_seen_tick = now_tick;
                brain.radar_pos.x = radar_best_pos.x;
                brain.radar_pos.y = radar_best_pos.y;
                brain.radar_pos.z = my_pos.z;
            }
        }
    }
    if (brain.radar_player != NONE && now_tick - brain.radar_seen_tick > k_bot_radar_memory)
        brain.radar_player = NONE; // the dot went out a while ago
    if (radar_read && brain.radar_player != NONE) {
        float rdx = brain.radar_pos.x - my_pos.x, rdy = brain.radar_pos.y - my_pos.y;
        float rd = sqrtf(rdx * rdx + rdy * rdy);
        // Turning to face a dot is worth it when there is some open space that way, not with a wall in the bot's face.
        brain.radar_face = false;
        if (rd > 0.6f) {
            float look = rd < 2.0f ? rd : 2.0f;
            real_vector3d toward = { rdx / rd * look, rdy / rd * look, 0.0f };
            brain.radar_face = !bot_ray_static(my_eye, toward, 0);
        }
        bool was_level = (brain.radar_level == 0);
        if (brain.radar_level == 0) {
            // Looking straight at where the dot is, a clear view of the spot, and nobody on it: they are on another
            // floor. (Two glances running, so that it is not a matter of having only just turned.)
            real_point3d spot = { brain.radar_pos.x, brain.radar_pos.y, my_pos.z + 0.44f };
            bool looking = (rd <= 0.6f || fabsf(angle_diff(brain.yaw, atan2f(rdy, rdx))) < 0.45f);
            if (looking && (rd <= 0.6f || bot_has_los(my_eye, spot, me->unit_index, NONE))) {
                if (++brain.radar_clear_looks >= 2)
                    brain.radar_level = 1;
            } else {
                brain.radar_clear_looks = 0;
            }
        }
        // The waypoint to look from is kept until the dot has moved well away from it (or turned out to be on another
        // floor): picking the nearest one afresh at every glance sends the bot to and fro as the dot crosses a wall.
        bool node_ok = (was_level == (brain.radar_level == 0) && brain.radar_node >= 0 && brain.radar_node < g_nav.count &&
            vec_dist_2d(g_nav.nodes[brain.radar_node].pos, brain.radar_pos) < 3.2f);
        if (!node_ok)
            brain.radar_node = (g_nav.count > 0) ? bot_radar_node(brain.radar_pos, my_pos.z, brain.radar_level) : -1;
        bool at_node = (brain.radar_node >= 0 && vec_dist_2d(my_pos, g_nav.nodes[brain.radar_node].pos) < 1.3f &&
            fabsf(my_pos.z - g_nav.nodes[brain.radar_node].pos.z) < 1.0f);
        bool give_up = (now_tick - brain.radar_first_tick > 300);
        if (brain.radar_level == 0 && at_node && now_tick - brain.radar_first_tick > 20) {
            // Gone to where the dot is and nobody there either.
            brain.radar_level = 1;
            brain.radar_node = (g_nav.count > 0) ? bot_radar_node(brain.radar_pos, my_pos.z, 1) : -1;
            at_node = false;
        }
        if (was_level && brain.radar_level == 1)
            tele_event(now_tick, player_absolute_index, "rfloor", (long)(rd * 100.0f), brain.radar_node);
        if (brain.radar_level == 1 && (brain.radar_node < 0 || at_node))
            give_up = true; // nowhere else to look, or looked there too
        if (give_up) {
            tele_event(now_tick, player_absolute_index, "rgiveup", (long)(rd * 100.0f),
                (long)(now_tick - brain.radar_first_tick));
            // Left alone for five seconds; longer each time in a row it has come to nothing (up to half a minute).
            brain.radar_ignore_player = brain.radar_player;
            brain.radar_ignore_pos = brain.radar_pos;
            brain.radar_ignore_until_tick = now_tick + 150 * (long)(1 + (brain.radar_giveups < 5 ? brain.radar_giveups : 5));
            brain.radar_giveups++;
            brain.radar_player = NONE;
        }
    }
    if (best_enemy_unit)
        brain.radar_giveups = 0;

    // Synthesize 100% fair `has_enemy_area` / `enemy_area_pos` from legal perception only (used for gaze glances,
    // vehicle patrol/gunner look, and patrol bias — zero omniscient unseen-enemy leaks!).
    {
        if (best_enemy_unit) {
            real_point3d bp = best_enemy_unit->object.relative_position;
            if (best_enemy_unit->object.parent_object_index != NONE)
                object_get_origin(best_enemy_unit_index, &bp);
            sense_supposed((int)player_absolute_index, (int)(best_enemy_handle & 0xFFFF), now_tick, &bp, 0);
            has_enemy_area = true;
            enemy_area_pos = bp;
            enemy_area_dist = vec_dist(my_pos, bp);
        } else if (brain.has_last_known_enemy && now_tick - brain.target_lost_tick <= 300) {
            has_enemy_area = true;
            enemy_area_pos = brain.last_known_enemy_pos;
            enemy_area_dist = vec_dist(my_pos, enemy_area_pos);
        } else if (hurt_watch) {
            has_enemy_area = true;
            enemy_area_pos = brain.hurt_pos;
            enemy_area_dist = vec_dist(my_pos, enemy_area_pos);
        } else if (brain.radar_player != NONE && now_tick - brain.radar_seen_tick <= 90) {
            has_enemy_area = true;
            enemy_area_pos = brain.radar_pos;
            enemy_area_dist = vec_dist(my_pos, enemy_area_pos);
        } else {
            // Check fair teammate callouts (g_plan_seen <= 300 ticks old) first, then heard gunfire!
            int slot_ea = plan_side_slot(g_obj_players[player_absolute_index & 15].side);
            if (slot_ea >= 0) {
                for (int e = 0; e < 16; e++) {
                    const s_plan_sighting &s = g_plan_seen[slot_ea][e];
                    if (s.tick <= 0 || now_tick < s.tick || now_tick - s.tick > 300 || !plan_player_alive(e))
                        continue;
                    float de = vec_dist(my_pos, s.pos);
                    if (de < enemy_area_dist) {
                        enemy_area_dist = de;
                        enemy_area_pos = s.pos;
                        has_enemy_area = true;
                    }
                }
            }
            if (!has_enemy_area) {
                real_point3d heard_ea;
                if (find_nearest_action_spot(my_pos, player_absolute_index, now_tick, 32.0f, 0, &heard_ea)) {
                    has_enemy_area = true;
                    enemy_area_pos = heard_ea;
                    enemy_area_dist = vec_dist(my_pos, heard_ea);
                }
            }
        }
        // Nothing seen, heard or called out lately: where its picture says the enemy is likeliest to come into
        // view from here. (That is where a player's eyes rest while he waits or walks.)
        if (places_sense) {
            picture_refresh((int)(player_absolute_index & 15), now_tick, my_pos, my_place);
            pic_watch_count = picture_watch_list((int)(player_absolute_index & 15), my_place, my_pos, pic_watch_pos,
                pic_watch_weight, 3);
            if (!has_enemy_area && pic_watch_count > 0) {
                has_enemy_area = true;
                enemy_area_pos = pic_watch_pos[0];
                enemy_area_dist = vec_dist(my_pos, pic_watch_pos[0]);
            }
        }
    }

    // Committed to a target for the first two seconds: only losing sight of them changes it.
    // (Or being hit by someone else, when that is who the weighing came out for.)
    if (cur_target_unit && best_enemy_handle != brain.target_player_index &&
        now_tick - brain.target_commit_tick < 60 &&
        !(hit_by_other && best_enemy_handle != NONE && (best_enemy_handle & 0xFFFF) == hitter_abs))
    {
        best_enemy_handle = brain.target_player_index;
        best_enemy_unit_index = cur_target_unit_index;
        best_enemy_unit = cur_target_unit;
        best_enemy_dist = cur_target_dist;
        best_threat = cur_target_threat;
    }

    // The enemy being fought has just gone out of sight (ducked behind something, jumped down): a player goes
    // after them, more so when they are nearly dead, rather than turning at once to the next face in view. Someone
    // close, or whoever is shooting the bot, still gets its attention straight away.
    // (Simulation log: why a bot turned to someone new. 1 the hunt for the old one was over, 2 no hunt as the old
    // one was not weak or the bot was, 3 hunted a weak one for as long as it does, 4 the new one was shooting the
    // bot, 5 the new one was close, 7 the old one was still in view.)
    int switch_why = cur_target_unit ? 7 : 1;
    lost_target_now = false;
    {
        long lost_target = NONE;
        if (brain.target_player_index != NONE && !cur_target_unit)
            lost_target = brain.target_player_index;
        else if (brain.target_player_index == NONE && brain.has_last_known_enemy)
            lost_target = brain.recent_target_player_index;
        if (lost_target != NONE && best_enemy_handle != NONE && best_enemy_handle != lost_target &&
            !bot_ab_off(player_absolute_index, _bot_ab_pursuit))
        {
            // A nearly dead enemy is hunted down for a good few seconds by a bot that is in decent shape itself, or
            // in better shape than they are (both hurt, but they are the one a single shot from dead). Anyone else
            // who slips out of sight is still given a second and a half to show again before the bot turns to the
            // next face: players do not flit from target to target each time one passes behind a pillar.
            bool hunting_weak = (brain.last_known_enemy_weak &&
                (cur_shield > 0.40f - 0.12f * temper.bold || brain.last_known_enemy_shield < cur_shield - 0.10f));
            long grace = hunting_weak ? 120 : 45;
            float too_close = hunting_weak ? 3.5f : 6.0f;
            bool is_attacker = ((best_enemy_handle & 0xFFFF) == brain.last_attacker_abs &&
                now_tick - brain.last_damage_tick <= 30);
            player_datum *quarry = (player_datum *)datum_try_and_get_absolute(players, lost_target & 0xFFFF);
            bool quarry_alive = (quarry && quarry->unit_index != NONE);
            switch_why = is_attacker ? 4 : (best_enemy_dist <= too_close) ? 5 : hunting_weak ? 3 : 2;
            if (quarry_alive && now_tick - brain.target_lost_tick <= grace && !is_attacker && best_enemy_dist > too_close) {
                best_enemy_handle = NONE;
                best_enemy_unit_index = NONE;
                best_enemy_unit = 0;
                best_enemy_dist = 1e30f;
            }
        }
    }

    // Where the enemy is in the world and how they are moving. (Someone riding in a vehicle has a position measured
    // from their seat and no speed of their own: the vehicle's are what count.)
    enemy_pos = my_pos;
    enemy_vel = { 0.0f, 0.0f, 0.0f };
    enemy_vehicle_index = NONE;
    if (best_enemy_unit)
        bot_unit_world(best_enemy_unit_index, best_enemy_unit, &enemy_pos, &enemy_vel, &enemy_vehicle_index);
    if (best_enemy_unit)
        sense_supposed((int)player_absolute_index, (int)(best_enemy_handle & 0xFFFF), now_tick, &enemy_pos, &enemy_vel);
    // His shield, as the bot has seen it.
    foe_shield = best_enemy_unit ? g_obj_players[best_enemy_handle & 15].shield : 1.0f;

    if (best_enemy_handle != NONE && best_enemy_unit != 0) {
        if (brain.target_player_index != best_enemy_handle) {
            // A new face takes the full reaction time. Picking the same player back up just after they slipped
            // behind something, or turning onto whoever is shooting the bot, is quicker.
            bool same_as_before = (best_enemy_handle == brain.recent_target_player_index &&
                now_tick - brain.target_lost_tick <= 24);
            bool being_shot = (now_tick < brain.hurt_turn_until_tick);
            // Someone the tracker had already warned of is half expected.
            bool expected = (best_enemy_handle == brain.radar_player);
            if (expected)
                tele_event(now_tick, player_absolute_index, "rsight", (long)(best_enemy_dist * 100.0f),
                    (long)(now_tick - brain.radar_first_tick));
            long react = skill.reaction_ticks;
            long head_start = same_as_before ? (skill.reaction_ticks - 2)
                : ((being_shot || expected) ? react / 2 : 0);
            const s_sense_face &face = g_sense_faces[player_absolute_index & 15][best_enemy_handle & 15];
            if (bot_reflex_on(player_absolute_index)) {
                // Just come into view: that was the reaction. Turning to somebody it could see already is another.
                const long behind = g_view[player_absolute_index & 15].behind;
                const bool just_seen = (now_tick - face.since <= behind + 1);
                react = just_seen ? behind : sense_react((int)player_absolute_index, _bot_react_turn, now_tick);
                head_start = just_seen ? react : 0;
                // The first shot at a new face takes people a good deal longer than seeing him does.
                brain.open_tick = face.fresh
                    ? face.since + sense_react((int)player_absolute_index, _bot_react_sight, now_tick) : 0;
            }
            sense_late((int)player_absolute_index, _late_target, now_tick - face.since, now_tick);
            brain.react_ticks = react;
            if (brain.recent_target_player_index != NONE && best_enemy_handle != brain.recent_target_player_index &&
                now_tick - brain.target_lost_tick <= 90)
            {
                // For the simulation log: what state the enemy being dropped was in (shield %, +1000 when still
                // in view; -1 when dead).
                long old_state = -1;
                player_datum *old_pl = (player_datum *)datum_try_and_get_absolute(players,
                    brain.recent_target_player_index & 0xFFFF);
                unit_datum *old_unit = (old_pl && old_pl->unit_index != NONE)
                    ? (unit_datum *)object_try_and_get_unsafe_and_verify_type(old_pl->unit_index, _object_mask_unit) : 0;
                if (old_unit)
                    old_state = (long)(old_unit->object.shield_vitality * 100.0f) + (cur_target_unit ? 1000 : 0);
                tele_event(now_tick, player_absolute_index, "switch", (long)(best_enemy_dist * 100.0f), old_state);
                tele_event(now_tick, player_absolute_index, "swhy", switch_why,
                    (long)(cur_shield * 100.0f) + 1000 * (long)(now_tick - brain.target_lost_tick));
            }
            brain.target_player_index = best_enemy_handle;
            brain.recent_target_player_index = best_enemy_handle;
            brain.target_spotted_tick = now_tick - head_start;
            brain.target_commit_tick = now_tick;
            brain.track_count = 0;
            // (It has been watching him while it took him in: its read of him is as old as ever, not brand new.)
            if (bot_reflex_on(player_absolute_index)) {
                int known = 0;
                for (int k = 1; k < BOT_TRACK_HISTORY; k++, known++) {
                    const int slot = (brain.track_head + 1 - k + 2 * BOT_TRACK_HISTORY) % BOT_TRACK_HISTORY;
                    if (!sense_was((int)(best_enemy_handle & 15), best_enemy_unit_index, now_tick, k,
                            &brain.track_pos[slot], &brain.track_vel[slot]))
                        break;
                }
                brain.track_count = known;
            }
            brain.hand_settle_due = true;
            // (Simulation log: what it made of the one it turned to. a: 1000 x sort + danger x 100, b: 1000 x value x 10
            // + chance x 100; and how many were in view to choose from.)
            if (threat_sense) {
                tele_event(now_tick, player_absolute_index, "threat", (long)best_threat.kind * 1000 + (long)(best_threat.danger * 100.0f),
                    (long)(best_threat.value * 10.0f) * 1000 + (long)(best_threat.chance * 100.0f));
                tele_event(now_tick, player_absolute_index, "tfrom", enemies_visible_count, (long)(best_enemy_dist * 100.0f));
            }
        }
        brain.target_danger = threat_sense ? best_threat.danger : 1.0f;
        brain.target_value = threat_sense ? best_threat.value : 1.0f;
        brain.target_relevance = threat_sense ? best_threat.relevance : 1.0f;
        brain.track_head = (brain.track_head + 1) % BOT_TRACK_HISTORY;
        brain.track_pos[brain.track_head] = enemy_pos;
        brain.track_vel[brain.track_head] = enemy_vel;
        if (brain.track_count < BOT_TRACK_HISTORY)
            brain.track_count++;
        brain.last_known_enemy_pos = enemy_pos;
        brain.last_known_enemy_vel = enemy_vel;
        brain.last_known_enemy_weak = (foe_shield <= 0.35f);
        brain.last_known_enemy_shield = foe_shield;
        brain.has_last_known_enemy = true;
        brain.flushed_last_known = false;
                        brain.flush_decided = false;
        brain.target_lost_tick = now_tick;
        brain.threat_pos = enemy_pos;
        if (brain.radar_player == best_enemy_handle)
            brain.radar_player = NONE; // in plain sight now: no dot to mind
    } else {
        if (brain.target_player_index != NONE) {
            lost_target_now = true;
            if (g_obj_players[brain.target_player_index & 15].alive &&
                g_sense_faces[player_absolute_index & 15][brain.target_player_index & 15].last < now_tick) // (not back by now)
                sense_late((int)player_absolute_index, _late_lost,
                    now_tick - g_sense_faces[player_absolute_index & 15][brain.target_player_index & 15].last, now_tick);
            // Lost them: a look at the tracker is the first thing a player does.
            if (brain.radar_next_read_tick > now_tick + 5)
                brain.radar_next_read_tick = now_tick + 5;
            // Just lost sight of them: go after them, for longer when they were nearly dead.
            // (Longer for a bold bot, shorter for a careful one.)
            brain.chase_until_tick = now_tick + (long)((brain.last_known_enemy_weak ? 270.0f : 150.0f) *
                (1.0f + 0.35f * temper.bold) *
                (1.0f - 0.5f * bot_char_wary_of((int)player_absolute_index, (int)(brain.target_player_index & 0xFFFF))));
            brain.chase_stage = 0;
            brain.chase_pos = brain.last_known_enemy_pos;
        }
        brain.target_player_index = NONE;
        if (brain.has_last_known_enemy) {
            bool give_up = (now_tick >= brain.chase_until_tick);
            if (!give_up && brain.recent_target_player_index != NONE) {
                // Whoever the bot was after has died (to it or to someone else): nothing left to chase.
                player_datum *quarry = (player_datum *)datum_try_and_get_absolute(players,
                    brain.recent_target_player_index & 0xFFFF);
                if (!quarry || quarry->unit_index == NONE)
                    give_up = true;
            }
            if (give_up)
                brain.has_last_known_enemy = false;
        }
    }
    enemy_weak = (best_enemy_unit && foe_shield <= 0.25f);
    if (enemy_weak && !brain.enemy_was_weak)
        sense_late((int)player_absolute_index, _late_finish,
            sense_age((int)(best_enemy_handle & 15), 0.25f, now_tick), now_tick);
    brain.enemy_was_weak = enemy_weak;
    memset(&enemy_wep_use, 0, sizeof(enemy_wep_use));
    if (best_enemy_unit) {
        signed char eslot = best_enemy_unit->unit.current_weapon_set.weapon_indices[0];
        long ewi = (eslot >= 0 && eslot < 4) ? best_enemy_unit->unit.weapon_object_indices[eslot] : NONE;
        const object_datum *ew = (ewi != NONE)
            ? (const object_datum *)object_try_and_get_unsafe_and_verify_type(ewi, _object_mask_weapon) : 0;
        if (ew)
            bot_weapon_use(ew->definition_index, weapon_is_melee_only(ewi), &enemy_wep_use);
    }
    if (!best_enemy_unit && now_tick - brain.target_lost_tick > 60)
        brain.fight_spot_node = -1; // the fight is over: so is the plan to shoot from that spot
}
