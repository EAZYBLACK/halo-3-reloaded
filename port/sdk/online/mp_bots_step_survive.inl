// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Somewhere to fight from, breaking off a losing fight, and getting away from (or into) a vehicle it cannot hurt.
void s_bot_now::survive()
{
    // ---- 1c. Somewhere to fight from: a shot at him, and cover a step away (mp_bots_stand.inl) ----
    memset(&stand_view, 0, sizeof(stand_view));
    real_point3d stand_others[4], stand_taken[16];
    {
        s_stand_view &v = stand_view;
        const int self = (int)(player_absolute_index & 15);
        const bool in_view = (best_enemy_unit != 0);
        v.self = (int)player_absolute_index;
        v.unit = me->unit_index;
        v.enemy_unit = in_view ? best_enemy_unit_index : NONE;
        v.now = now_tick;
        v.pos = my_pos;
        v.enemy = in_view ? enemy_pos : stand.enemy_at;
        v.ideal = wep_ideal;
        v.reach = wep_reach;
        v.bold = temper.bold;
        v.patient = temper.patient > 0.0f ? temper.patient : 0.0f;
        v.others = stand_others;
        v.taken = stand_taken;
        const bool wanted = in_view && !movement_only && !bot_ab_off(player_absolute_index, _bot_ab_stand) &&
            now_tick >= brain.retreat_until_tick && !in_vehicle && !carried && !objective_focus && !holding_melee_only &&
            !primary_empty && !wep_use.support && best_threat.vehicle == NONE && !enemy_weak && brain.fight_spot_node < 0 &&
            !task_inside && !(task_goto && task.weight >= 2) && best_enemy_dist > 4.0f &&
            best_enemy_dist < stand_far(wep_ideal, wep_reach) + 4.0f &&
            now_tick - brain.target_spotted_tick >= (brain.react_ticks > 0 ? brain.react_ticks : skill.reaction_ticks);
        if (wanted && !stand.set && now_tick >= stand.think_tick) {
            // The others it knows of from the last few seconds, and where its own side is standing.
            for (int e = 0; e < 16 && v.other_count < 4; e++) {
                const s_pic_know &k = g_pic_know[self][e];
                if (e != self && e != (int)(best_enemy_handle & 0xFFFF) && k.tick > 0 && now_tick >= k.tick &&
                    now_tick - k.tick <= 90 && g_obj_players[e].side != g_obj_players[self].side && plan_player_alive(e))
                    stand_others[v.other_count++] = k.pos;
            }
            for (int m = 0; m < 16 && team_game; m++) {
                const s_obj_player &mate = g_obj_players[m];
                if (m == self || !mate.present || !mate.alive || mate.side != g_obj_players[self].side ||
                    vec_dist_sq(mate.pos, my_pos) > 64.0f)
                    continue;
                stand_taken[v.taken_count++] = (g_bot_stand[m].set && g_bot_stand[m].unit == mate.unit)
                    ? g_bot_stand[m].fire : mate.pos;
            }
            v.place_threat = places_sense ? g_pic_threat[self] : 0;
            if (task.kind == _bot_task_guard) {
                v.leash = &task.pos;
                v.leash_radius = task.radius + 2.0f;
            } else if (now_tick < brain.hold_until_tick && brain.hold_node >= 0 && brain.hold_node < g_nav.count) {
                v.leash = &g_nav.nodes[brain.hold_node].pos;
                v.leash_radius = 4.0f;
            }
        }
        if (in_vehicle || carried || objective_focus)
            stand_drop(stand, v.self, now_tick, _stand_left, 0);
        stand_update(stand, v, in_view ? (best_enemy_handle & 0xFFFF) : NONE, wanted, in_view);
    }

    // ---- 2. Staying alive: break off a losing fight and get behind cover ----
    retreating = (now_tick < brain.retreat_until_tick);
    know_threat = (brain.threat_pos.x != 0.0f || brain.threat_pos.y != 0.0f);
    // (Carrying a flag or the bomb, the way out of a fight is the way home. With the ball, or as the VIP, a bot
    // breaks off from anyone who is not right on top of it, whatever state it is in.)
    if (!retreating && (!holding_melee_only || task.shy) && !(carried && !task.shy) && !in_vehicle && know_threat &&
        now_tick >= brain.cover_check_tick &&
        now_tick - brain.retreat_started_tick > (task.shy ? 90 : stand.set ? 120 : 240) &&
        !bot_ab_off(player_absolute_index, _bot_ab_retreat) &&
        bot_intent_allow_cover_enter((int)player_absolute_index, me->unit_index, now_tick, can_recharge ? cur_shield : cur_body, task.shy))
    {
        bool threatened = (best_enemy_unit != 0 || recently_hit);
        float enemy_shield = foe_shield;
        // Both players one shot from dead and close: backing off just hands over the kill, so finish it.
        bool finish_it = (best_enemy_unit && enemy_shield <= 0.20f + 0.06f * temper.bold &&
            best_enemy_dist < 7.0f + 2.0f * temper.bold);
        // Losing: shield mostly gone while theirs is well ahead, or more than one enemy on the bot, or being hit by
        // someone it cannot see.
        // (On the objective, or on the way to it, in a game won there: a player stays on it longer and only gives
        // way when nearly dead.)
        // (Holding the objective with it put first: only when all but dead. A player in the hill stays in the hill.)
        const bool holding_objective = (objective_focus && task_inside);
        const bool objective_push = ((objective_focus || game_objective_first()) && task.kind != _bot_task_hunt &&
            (task_inside || task_goto));
        // Ahead in a one-on-one (their shield is the lower): see it through.
        // (Someone hitting it from where it cannot see is a second enemy all the same.)
        const bool unseen_hitter = (hitter_abs != NONE && !hitter_in_view && best_enemy_unit != 0);
        bool winning = (!unsupported && best_enemy_unit != 0 && enemies_visible_count <= 1 && !unseen_hitter &&
            enemy_shield < cur_shield - 0.05f + 0.08f * temper.bold);
        bool keep_away = (task.shy && best_enemy_unit != 0 && best_enemy_dist > 4.0f);
        // Without regeneration, use short breaks only for actual pressure.
        bool break_contact = !can_recharge && !holding_objective && !finish_it &&
            (recently_hit || enemies_visible_count > 1);
        // Prefer holding a supported angle in comfortable range. Require
        // nearby help on the same mapped floor, not just similar XY.
        float trade_bias = 0.0f;
        if (answer_sense && best_enemy_unit && recently_hit && cur_shield > 0.38f &&
            !objective_push && !finish_it && !winning) {
            if (best_enemy_dist > wep_ideal * 1.6f)
                trade_bias = -0.35f;
            else if (team_game && enemies_visible_count == 1 && !unseen_hitter) {
                int here = bot_surface_place(my_pos);
                for (int ally = 0; here >= 0 && ally < 16; ++ally) {
                    const auto &mate = g_obj_players[ally];
                    if (ally != player_absolute_index && mate.alive && mate.present &&
                        mate.side == g_obj_players[player_absolute_index].side &&
                        vec_dist_sq(my_pos, mate.pos) < 36.0f && bot_surface_place(mate.pos) == here) {
                        trade_bias = 0.30f;
                        break;
                    }
                }
            }
        }
        if (team_sense && answer_sense && !objective_push)
            trade_bias += clampf((fight_odds - 0.5f)*2.0f, -0.5f, 0.4f);
        // (Cover a step away costs next to nothing to use, so it is used sooner.)
        if (stand.set && vec_dist_2d(my_pos, stand.hide) < 2.6f)
            trade_bias -= 0.6f;
        bool wants_cover = keep_away || break_contact || (can_recharge && threatened && !finish_it && !winning &&
            bot_should_disengage_for_cover(cur_shield, best_enemy_unit != 0, enemy_shield,
                best_enemy_dist, holding_melee_only, holding_objective, objective_push, recently_hit,
                enemies_visible_count + (unseen_hitter ? 1 : 0),
                answer_sense && (best_enemy_unit != 0 || hitter_abs != NONE),
                // (Less bold against someone who has had the better of it all match.)
                temper.bold + trade_bias - 0.6f * bot_char_wary_of((int)player_absolute_index,
                    best_enemy_unit ? (int)(best_enemy_handle & 0xFFFF) : (hitter_abs != NONE ? (int)hitter_abs : -1))));
        // A burst down while the other shield is still full: try a step out of
        // sight now. Missing that step must not start the normal cover cooldown.
        // For a hit from out of view, use only the estimated direction of the
        // shot, and only if the bot had already decided to break contact.
        const bool short_break = answer_sense && can_recharge && took_damage && !holding_melee_only &&
            !carried && !task.shy && !holding_objective && !objective_push && !task_inside &&
            (best_enemy_unit ? best_threat.vehicle == NONE &&
                bot_try_short_cover(previous_shield, cur_shield, enemy_shield, best_enemy_dist) :
                wants_cover && hitter_abs != NONE && cur_shield > 0.38f);
        // An empty gun and a corner beside it: loaded round the corner, not in front of him.
        const bool load_only = (!wants_cover && stand.set && needs_reload && best_enemy_unit && !enemy_weak &&
            !holding_objective && best_enemy_dist > 4.5f);
        // (With shield to spare it is only worth it for cover close by: a long run across the open with its back
        // turned is worse than fighting on.)
        const bool early_break = (wants_cover && !keep_away && cur_shield > 0.38f);
        // (Simulation, with early breaks switched off for this bot: mark where it would have made one, so the two
        // ways can be compared on what happened next.)
        if (!answer_sense && !wants_cover && threatened && !finish_it && !winning && cur_shield > 0.38f &&
            now_tick - brain.would_break_tick > 240 &&
            bot_should_disengage_for_cover(cur_shield, best_enemy_unit != 0, enemy_shield, best_enemy_dist,
                holding_melee_only, holding_objective, objective_push, recently_hit,
                enemies_visible_count + (unseen_hitter ? 1 : 0), best_enemy_unit != 0 || hitter_abs != NONE, 0.0f))
        {
            brain.would_break_tick = now_tick;
            tele_event(now_tick, player_absolute_index, "wouldbreak", (long)(cur_shield * 100.0f),
                best_enemy_unit ? (long)(foe_shield * 100.0f) : -1);
        }
        if (wants_cover || load_only || short_break) {
            // Try immediate nearby geometry first (1.2..4.2 wu behind the closest wall, pillar, or crate) so bots
            // duck cleanly behind local cover instead of sprinting across open rooms to distant waypoints.
            const real_point3d *keep_near = (objective_focus && (task_goto || task_inside)) ? &task.pos : 0;
            real_point3d cover_pos = my_pos;
            int cover_node = -1;
            bool need_crouch = false;
            real_point3d extra_t[2];
            int extra_n = 0;
            if (unseen_hitter && (brain.hurt_pos.x != 0.0f || brain.hurt_pos.y != 0.0f))
                extra_t[extra_n++] = brain.hurt_pos; // (out of his sight too, as near as the bot can tell where he is)
            for (int vi = 0; vi < vis_enemy_cnt && extra_n < 2; vi++) {
                if (vec_dist_sq(vis_enemy_pos[vi], brain.threat_pos) > 2.25f)
                    extra_t[extra_n++] = vis_enemy_pos[vi];
            }
            // (The spot it already has beside where it is fighting, if that is still out of his sight.)
            const bool short_exit = short_break &&
                stand_short_exit(stand, stand_view, brain.threat_pos, extra_t, extra_n, &cover_pos, &need_crouch);
            const bool stepped_in = !short_exit && (wants_cover || load_only) &&
                stand_way_out(stand, stand_view, brain.threat_pos, &cover_pos, &need_crouch);
            bool got_cover = stepped_in || short_exit || (wants_cover && bot_find_local_cover(my_pos,
                brain.threat_pos, me->unit_index, keep_near, &cover_pos, extra_t, extra_n, &need_crouch));
            if (!got_cover && wants_cover) {
                need_crouch = false;
                int from_node = nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick);
                got_cover = find_cover_position(my_pos, brain.threat_pos, from_node, -1, &cover_pos, &cover_node, 0,
                    keep_near, places_sense ? g_pic_threat[player_absolute_index & 15] : 0);
            }
            if (got_cover && early_break && !short_exit &&
                bot_approach_cost(bot_surface_place(my_pos), cover_pos, vec_dist(my_pos, cover_pos)) > 7.0f)
                got_cover = false;
            if (got_cover) {
                if (early_break)
                    tele_event(now_tick, player_absolute_index, "break", (long)(cur_shield * 100.0f),
                        best_enemy_unit ? (long)(best_enemy_unit->object.shield_vitality * 100.0f) : -1);
                if (stepped_in)
                    tele_event(now_tick, player_absolute_index, "stepin", load_only ? 1 : 0, (long)(cur_shield * 100.0f));
                if (short_exit)
                    tele_event(now_tick, player_absolute_index, "stepback", (long)(cur_shield * 100.0f),
                        (long)(vec_dist_2d(my_pos, cover_pos) * 100.0f));
                brain.retreat_until_tick = now_tick + (load_only ? 110 : (can_recharge || keep_away) ? 300 : 75);
                brain.retreat_started_tick = now_tick;
                // Against a visible opponent who still has a full shield, wait for
                // recharge. The quick look back out is for a shot from out of view.
                brain.retreat_early = early_break && !best_enemy_unit;
                brain.retreat_load = load_only;
                // (One burst down and out of sight is not a reason to wait for a full shield: see below.)
                brain.retreat_exit_shield = (brain.retreat_early && cur_shield > 0.62f) ? 2.0f : 0.75f;
                brain.cover_repicks = 0;
                brain.cover_tried[0] = brain.cover_tried[1] = brain.cover_tried[2] = brain.cover_tried[3] = 0;
                brain.cover_pos = cover_pos;
                brain.cover_node = cover_node;
                brain.cover_arrival_tick = -1;
                brain.has_cover = true;
                brain.cover_crouch = need_crouch;
                brain.cover_check_tick = now_tick + 15;
                brain.route_tick = 0;
                brain.hold_until_tick = 0;
                brain.hold_on_arrival = false;
                brain.cover_nade_pending = !load_only;
                retreating = true;
                bot_intent_on_cover_enter((int)player_absolute_index, me->unit_index, now_tick);
                if (recently_hit)
                    sense_late((int)player_absolute_index, _late_cover,
                        sense_age((int)(player_absolute_index & 15), cur_shield, now_tick), now_tick);
                tele_event(now_tick, player_absolute_index, "retreat", (long)(cur_shield * 100.0f),
                    (long)(vec_dist_2d(my_pos, cover_pos) * 100.0f));
            } else if (wants_cover || load_only) {
                brain.cover_check_tick = now_tick + 20;
            }
        }
    }
    // ---- 2b. An enemy vehicle the bot can do little to, and that can do plenty to it ----
    // Standing off and plinking at it is how a whole team gets cut down. A player gets on it when it is near and
    // slow enough to board, and otherwise gets out of its sight until it has gone or turned away. (A bot carrying
    // something, or with a job that will not wait, gets on with that instead; one with a weapon that can hurt it
    // never comes here: it shoots.)
    rush_big = false;
    if (threat_sense && !in_vehicle && !carried && brain.big_vehicle != NONE && now_tick - brain.big_tick <= 30 &&
        brain.big_danger >= 2.4f && !(task_goto && task.weight >= 2) && !(objective_focus && brain.big_dist > 8.0f))
    {
        const bool hiding = (retreating && now_tick < brain.hide_until_tick);
        const bool was_rushing = (now_tick - brain.rush_tick <= 15);
        // (Once in cover it stays there unless the vehicle comes right up to it: no darting out and back as the
        // vehicle speeds up and slows down.)
        const bool can_board = (vehicles_on && brain.big_kind != _threat_air && cur_shield > 0.25f && (!retreating || hiding) &&
            brain.big_dist < (was_rushing ? 28.0f : hiding ? 12.0f : 22.0f) &&
            brain.big_speed < (was_rushing ? 7.0f : hiding ? 3.0f : 4.0f) && fabsf(brain.big_pos.z - my_pos.z) < 5.0f);
        if (can_board) {
            if (!was_rushing)
                tele_event(now_tick, player_absolute_index, "vrush", (long)(brain.big_dist * 100.0f), brain.big_kind);
            brain.rush_tick = now_tick;
            rush_big = true;
            if (retreating) {
                brain.retreat_until_tick = now_tick;
                brain.hide_until_tick = now_tick;
                retreating = false;
                bot_intent_on_cover_exit((int)player_absolute_index, me->unit_index, now_tick, false);
            }
        } else if (hiding) {
            if (brain.big_tick == now_tick)
                brain.threat_pos = brain.big_pos; // (what the cover has to block)
        } else if (!retreating && now_tick >= brain.cover_check_tick && !bot_ab_off(player_absolute_index, _bot_ab_retreat)) {
            int from_node = nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick);
            real_point3d cover_pos = my_pos;
            int cover_node = -1;
            if (find_cover_position(my_pos, brain.big_pos, from_node, -1, &cover_pos, &cover_node)) {
                brain.retreat_until_tick = now_tick + 300;
                brain.hide_until_tick = now_tick + 300;
                brain.retreat_started_tick = now_tick;
                brain.retreat_early = false;
                brain.retreat_load = false;
                brain.retreat_exit_shield = 0.75f;
                brain.cover_repicks = 0;
                brain.cover_tried[0] = brain.cover_tried[1] = brain.cover_tried[2] = brain.cover_tried[3] = 0;
                brain.cover_pos = cover_pos;
                brain.cover_node = cover_node;
                brain.cover_arrival_tick = -1;
                brain.has_cover = true;
                brain.cover_crouch = false;
                brain.cover_check_tick = now_tick + 15;
                brain.route_tick = 0;
                brain.hold_until_tick = 0;
                brain.hold_on_arrival = false;
                brain.cover_nade_pending = false;
                brain.threat_pos = brain.big_pos;
                retreating = true;
                bot_intent_on_cover_enter((int)player_absolute_index, me->unit_index, now_tick);
                tele_event(now_tick, player_absolute_index, "vhide", (long)(brain.big_dist * 100.0f),
                    brain.big_kind * 1000 + (long)(brain.big_danger * 100.0f));
            } else {
                brain.cover_check_tick = now_tick + 30;
            }
        }
    }
    const bool in_melee_range = best_enemy_unit && best_enemy_dist < skill.melee_range;
    bool waiting_for_view = false;
    if (retreating) {
        const float to_cover = vec_dist_2d(my_pos, brain.cover_pos);
        waiting_for_view = brain.has_cover && !in_melee_range && bot_cover_wait_for_view(brain.cover_node,
            to_cover, now_tick, g_view[player_absolute_index & 15].tick, brain.cover_arrival_tick);
        // (Hiding from a vehicle is not over when the shield is back.)
        // In cover from a vehicle for three seconds, shield up: time to move on somewhere it cannot see (the plan
        // to relocate takes it from there) rather than sit there waiting to be found.
        bool hid_long_enough = (now_tick < brain.hide_until_tick && brain.has_cover &&
            vec_dist_2d(my_pos, brain.cover_pos) < 1.5f && now_tick - brain.retreat_started_tick > 90 &&
            !bot_ab_off(player_absolute_index, _bot_ab_plan));
        if (hid_long_enough) {
            brain.hide_until_tick = now_tick;
            brain.plan_think_tick = now_tick;
        }
        // Stepped out of sight after a hit from somewhere it could not see, nothing since, and most of a shield
        // left: that was the point of it. Out again, this time looking the way the shot came from.
        bool stepped_out = (brain.retreat_early && cur_shield > 0.62f && !best_enemy_unit && brain.has_cover &&
            vec_dist_2d(my_pos, brain.cover_pos) < 1.5f && now_tick - brain.last_damage_tick > 45);
        if (stepped_out) {
            brain.hurt_yaw = wrap_yaw(atan2f(brain.hurt_pos.y - my_pos.y, brain.hurt_pos.x - my_pos.x));
            brain.hurt_react_tick = now_tick;
            brain.hurt_turn_until_tick = now_tick + 45;
        }
        float exit_shield = brain.retreat_exit_shield > 0.0f ? brain.retreat_exit_shield : 0.75f;
        bool clear_of_pressure = !can_recharge && !task.shy &&
            ((!best_enemy_unit && now_tick - brain.last_damage_tick > 15) ||
                now_tick - brain.retreat_started_tick >= 75);
        // In there to load: out again when the gun is, unless the shield has gone meanwhile.
        const bool loading = (brain.retreat_load && needs_reload);
        const bool loaded = (brain.retreat_load && !needs_reload && (!can_recharge || cur_shield > 0.45f));
        if (brain.retreat_load && !needs_reload && !loaded) {
            brain.retreat_load = false;
            brain.retreat_until_tick = now_tick + 240;
        }
        if (!loading && (loaded || clear_of_pressure || cur_shield >= exit_shield || stepped_out) &&
            now_tick >= brain.hide_until_tick &&
            !(task.shy && now_tick - brain.target_lost_tick < 60))
        {
            brain.retreat_until_tick = now_tick;
            retreating = false;
            bot_intent_on_cover_exit((int)player_absolute_index, me->unit_index, now_tick, false);
            tele_event(now_tick, player_absolute_index, clear_of_pressure ? "clear" : "recovered", now_tick - brain.retreat_started_tick, 0);
        } else if (!waiting_for_view && now_tick >= brain.cover_check_tick) {
            brain.cover_check_tick = now_tick + 15;
            // Standing in the chosen cover and still being looked at: it is not cover.
            // Give a short step time to finish. Still caught just short of it a second
            // later (e.g. blocked by another player), allow the usual repick.
            bool exposed = (brain.has_cover && to_cover < 1.3f &&
                (brain.cover_node >= 0 || bot_cover_arrived(brain.cover_node, to_cover) ||
                    now_tick - brain.retreat_started_tick >= 30) &&
                (best_enemy_unit != 0 || (now_tick < brain.hide_until_tick && now_tick - brain.big_tick <= 2)));
            if (!brain.has_cover || exposed) {
                bool give_up_cover = false;
                bool allow_repick = bot_intent_allow_cover_repick((int)player_absolute_index, me->unit_index, now_tick,
                    brain.has_cover, exposed, &give_up_cover);
                if (give_up_cover) {
                    brain.retreat_until_tick = now_tick;
                    retreating = false;
                    bot_intent_on_cover_exit((int)player_absolute_index, me->unit_index, now_tick, true);
                    tele_event(now_tick, player_absolute_index, "no_cover", 0, 0);
                } else if (allow_repick) {
                    int from_node = nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick);
                    real_point3d cover_pos = my_pos;
                    int cover_node = -1;
                    // Spots that did not work out are excluded so the bot stops running from one to the next.
                    if (brain.cover_node >= 0)
                        brain.cover_tried[brain.cover_repicks & 3] = (short)(brain.cover_node + 1);
                    const real_point3d *keep_near = (objective_focus && (task_goto || task_inside)) ? &task.pos : 0;
                    bool repicked = false;
                    bool repick_crouch = false;
                    if (++brain.cover_repicks <= 4) {
                        if (!exposed) {
                            real_point3d extra_t[2];
                            int extra_n = 0;
                            for (int vi = 0; vi < vis_enemy_cnt && extra_n < 2; vi++) {
                                if (vec_dist_sq(vis_enemy_pos[vi], brain.threat_pos) > 2.25f)
                                    extra_t[extra_n++] = vis_enemy_pos[vi];
                            }
                            repicked = bot_find_local_cover(my_pos, brain.threat_pos, me->unit_index, keep_near,
                                &cover_pos, extra_t, extra_n, &repick_crouch);
                        }
                        if (!repicked) {
                            repick_crouch = false;
                            repicked = find_cover_position(my_pos, brain.threat_pos, from_node, exposed ? brain.cover_node : -1,
                                &cover_pos, &cover_node, brain.cover_tried, keep_near,
                                places_sense ? g_pic_threat[player_absolute_index & 15] : 0);
                        }
                    }
                    if (repicked) {
                        brain.cover_pos = cover_pos;
                        brain.cover_node = cover_node;
                        brain.cover_arrival_tick = -1;
                        brain.has_cover = true;
                        brain.cover_crouch = repick_crouch;
                        brain.route_tick = 0;
                    } else {
                        // Nowhere left to hide: stand and fight.
                        brain.retreat_until_tick = now_tick;
                        retreating = false;
                        bot_intent_on_cover_exit((int)player_absolute_index, me->unit_index, now_tick, true);
                        tele_event(now_tick, player_absolute_index, "no_cover", 0, 0);
                    }
                }
            }
        }
    }
    // If the bot is still exposed after arriving, fight. At a low wall give the
    // crouch until the next cover check, unless someone is in melee range.
    const bool hold_cover = waiting_for_view || (brain.cover_crouch && !in_melee_range);
    running_to_cover = (retreating && brain.has_cover &&
        (!best_enemy_unit || hold_cover || !bot_cover_arrived(brain.cover_node, vec_dist_2d(my_pos, brain.cover_pos))));
    reasoning_answer={};
    if (reasoning) {
        s_brain_view view={};
        view.now=now_tick; view.unit=me->unit_index; view.self=squad_slot; view.side=team_side;
        view.position=my_pos; view.destination=task.pos; view.task=task.kind;
        view.contact=best_enemy_unit!=0; view.weak=enemy_weak; view.armed=!primary_empty && !holding_melee_only;
        view.escaping=running_to_cover; view.vitality=can_recharge?cur_shield:cur_body;
        view.odds=fight_odds; view.team=temper.team; view.bold=temper.bold;
        view.urgency=world_urgency(g_obj_players[squad_slot].side);
        // team_bind uses escort movement even for a spare attacker on a wing.
        // Only a real carrier screen needs relief before leaving that lane.
        bool wing=duty==_dir_flank || duty==_dir_advance;
        bool screen=task.kind==_bot_task_escort && (!wing || (duties && duties->last_runner &&
            duties->jobs[squad_slot].subject==duties->last_runner-1 && now_tick-duties->held_at<30));
        bool fixed=carried || interaction || task_inside || team_primary(duty) || task.weight>=3;
        view.protected_job=fixed || screen || duty==_dir_anchor;
        view.local_guard=!fixed && duty==_dir_anchor && !screen;
        view.flexible=!fixed && (duty==_dir_anchor || duty==_dir_cover || screen);
        view.duty_object=task.object_index;
        if (view.flexible && task.directed && duties)
            view.duty_object=screen?duties->jobs[squad_slot].subject:duties->jobs[squad_slot].object;
        view.blocked=now_tick<brain.no_route_until_tick;
        view.busy=best_enemy_unit && (best_enemy_dist<6.f || recently_hit);
        view.need=team_sense && best_enemy_unit && (unsupported || enemies_visible_count>1 ||
            view.vitality<0.35f || carried);
        float speed=g_phys.run_speed>0.5f?g_phys.run_speed:2.25f;
        view.cover_seconds=running_to_cover?reason_distance(squad_slot,my_pos,brain.cover_pos,now_tick)/speed:0.f;
        for (int i=0;i<16;i++) {
            const auto &mate=g_reason_read[i];
            view.distance[i]=team_sense && team_side>=0 && i!=squad_slot && mate.unit &&
                mate.side==team_side && vec_dist_sq(my_pos,mate.position)<24.f*24.f ?
                reason_distance(squad_slot,my_pos,mate.position,now_tick):-1.f;
        }
        reasoning_answer=reason_decide(view,g_reason_read);
        if (running_to_cover && (now_tick%15==squad_slot%15 || !g_reason_read[squad_slot].unit))
            tele_event(now_tick,squad_slot,"exposure",(long)(view.cover_seconds*30),
                (long)(100*reasoning_answer.cover_delta));
    }
}
