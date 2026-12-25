// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). What goes with a choice: where to fight an enemy from, where to
// stand, a round of its post, and what each thing it could do is worth.
void s_bot_now::fight_where()
{
    // How far off it means to fight this one. The weapon says what is best; the kind of player it is says whether
    // to go and get that. Someone holding a piece of ground, or patient by nature, with the enemy already inside
    // the distance the weapon is good at, fights from where he stands and lets the enemy do the walking: closing in
    // is giving up the ground he chose and whatever he chose it for. (Not from so far off that the shots are
    // wasted, not to finish a man nearly down, and not with a hill or a flag to get to.)
    stand_ideal = wep_ideal;
    stands_ground = false;
    if (places_sense && best_enemy_unit && !holding_melee_only && !in_vehicle && !enemy_weak && !objective_focus &&
        task.kind == _bot_task_none)
    {
        bool on_its_ground = (now_tick < brain.hold_until_tick && brain.hold_node >= 0 && brain.hold_node < g_nav.count &&
            vec_dist_2d(my_pos, g_nav.nodes[brain.hold_node].pos) < 6.0f);
        float patient_up = temper.patient > 0.0f ? temper.patient : 0.0f;
        if ((on_its_ground || patient_up > 0.35f) &&
            best_enemy_dist > wep_ideal && best_enemy_dist < wep_ideal * (1.45f + 0.75f * patient_up) &&
            best_enemy_dist < wep_reach * 0.9f)
        {
            stand_ideal = best_enemy_dist;
            stands_ground = true;
        }
    }
    engage_target = best_enemy_unit ? enemy_pos : my_pos;
    engage_to_fight_spot = false;
    engage_approach_route = false;
    if (best_enemy_unit && !running_to_cover && !rush_big) {
        if (stand.set && !retreating && !enemy_weak) {
            brain.fight_spot_node = -1;
            if (!stand.reached || vec_dist_2d(my_pos, stand.fire) > 1.8f) {
                engage_target = stand.fire;
                engage_to_fight_spot = true;
            } else {
                stand_ideal = best_enemy_dist; // (from here, whatever the distance)
            }
        }
        bool want_spot = (!stand.set && !retreating && !objective_focus && !holding_melee_only && !in_vehicle && g_nav.vantage_ready &&
            likes_high_ground && best_enemy_dist > 4.5f && !enemy_weak && now_tick >= brain.hold_until_tick &&
            !(task_inside && task.kind == _bot_task_stand));
        if (!want_spot) {
            brain.fight_spot_node = -1;
        } else if (now_tick >= brain.fight_spot_check_tick) {
            brain.fight_spot_check_tick = now_tick + 30;
            int prev_spot = brain.fight_spot_node;
            bool on_the_way = (prev_spot >= 0 && prev_spot < g_nav.count &&
                g_nav.nodes[prev_spot].pos.z > enemy_pos.z + 0.4f);
            if (on_the_way && now_tick - brain.fight_spot_since_tick >= 210) {
                brain.fight_spot_node = -1;
                brain.fight_spot_check_tick = now_tick + 120;
            } else if (!on_the_way) {
                brain.fight_spot_node = -1;
                if (brain.hold_on_arrival && brain.goal_node >= 0 && brain.goal_node < g_nav.count &&
                    vec_dist_2d(my_pos, g_nav.nodes[brain.goal_node].pos) < 8.0f &&
                    g_nav.nodes[brain.goal_node].pos.z > enemy_pos.z + 0.5f)
                {
                    brain.fight_spot_node = brain.goal_node;
                    brain.route_tick = 0;
                } else if (bot_rand_float() < 0.35f + 0.65f * brain.positional + 0.20f * temper.flank) {
                    brain.fight_spot_node = find_fight_spot(my_pos, enemy_pos,
                        nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick), player_absolute_index, now_tick);
                    brain.route_tick = 0;
                }
                if (brain.fight_spot_node >= 0)
                    brain.fight_spot_since_tick = now_tick;
            }
        }
        if (brain.fight_spot_node >= 0 && brain.fight_spot_node < g_nav.count) {
            const real_point3d &fp = g_nav.nodes[brain.fight_spot_node].pos;
            if (vec_dist_2d(my_pos, fp) < 1.0f && fabsf(my_pos.z - fp.z) < 0.8f) {
                brain.hold_node = brain.fight_spot_node;
                brain.hold_until_tick = now_tick + 300 + (long)(bot_rand() % 240u);
                brain.hold_spot = fp;
                brain.hold_shift_tick = now_tick + 60;
                brain.watch_next_tick = 0;
                tele_event(now_tick, player_absolute_index, "perch", brain.fight_spot_node,
                    (long)((fp.z - enemy_pos.z) * 100.0f));
                brain.fight_spot_node = -1;
            } else {
                engage_target = fp;
                engage_to_fight_spot = true;
            }
        }
        if (!engage_to_fight_spot && !stand.set && !retreating && !in_vehicle && g_nav.count > 0 &&
            !(task_inside && task.kind == _bot_task_stand) && now_tick >= brain.approach_blocked_until_tick)
        {
            float reach = wep_reach;
            float dz = my_pos.z - enemy_pos.z;
            bool keeping_height = (dz > 0.7f && best_enemy_dist < reach);
            bool keeping_spot = (now_tick < brain.hold_until_tick && brain.hold_node >= 0 && best_enemy_dist < reach);
            float ideal = stand_ideal;
            bool wants_closer = holding_melee_only || (!unsupported && (
                (enemy_weak && cur_shield > 0.35f && best_enemy_dist < 14.0f) ||
                (best_enemy_dist > ideal + 1.8f && !keeping_height && !keeping_spot)));
            if (wants_closer && (now_tick - brain.approach_check_tick >= 45 || now_tick < brain.approach_check_tick)) {
                if (now_tick - brain.approach_check_tick < 60 && best_enemy_dist > 5.0f &&
                    best_enemy_dist > brain.approach_check_dist - 0.6f)
                {
                    brain.approach_route_until_tick = now_tick + 150;
                }
                brain.approach_check_tick = now_tick;
                brain.approach_check_dist = best_enemy_dist;
            }
            engage_approach_route = wants_closer && (fabsf(dz) > 1.2f || now_tick < brain.approach_route_until_tick);
        }
    }
}

void s_bot_now::shift_spot()
{
    // Update inside-hill / stand-area shifting spot when standing in an objective area.
    if (task.kind == _bot_task_stand && task_inside) {
        bool spot_ok = (now_tick < brain.task_spot_tick &&
            (task.area ? obj_in_area(task.area, brain.task_spot) : vec_dist_2d(brain.task_spot, task.pos) < task.radius));
        if (!spot_ok) {
            brain.task_spot_tick = now_tick + 50 + (long)(bot_rand() % 70u);
            brain.task_spot = task.pos;
            if (task.area) {
                float r = clampf(task.area->get_radius(), 0.5f, 6.0f) * 0.75f;
                for (int tries = 0; tries < 6; tries++) {
                    real_point3d cand = { task.pos.x + bot_rand_signed() * r, task.pos.y + bot_rand_signed() * r, my_pos.z };
                    real_point3d above = { cand.x, cand.y, cand.z + 0.40f };
                    real_vector3d down = { 0.0f, 0.0f, -0.90f };
                    real_point3d from = { my_pos.x, my_pos.y, my_pos.z + 0.45f };
                    real_vector3d across = { cand.x - from.x, cand.y - from.y, 0.0f };
                    if (obj_in_area(task.area, cand) && !bot_ray_static(from, across, 0) && bot_ray_static(above, down, 0)) {
                        brain.task_spot = cand;
                        break;
                    }
                }
            }
        }
    }
}

void s_bot_now::patrol()
{
    // Update patrol / guard / vantage-hold candidate when on the nav graph (out of direct cover/board/fight).
    roam_ready = false;
    roam_is_hold = false;
    roam_target = my_pos;
    if (!running_to_cover && !rush_big && !best_enemy_unit && g_nav.count > 0) {
        static short roam_pool[768];
        int roam_pool_count = 0;
        real_point3d alert_pos = task.pos;
        bool alert = (task.kind == _bot_task_guard && !task.shy &&
            plan_side_threat_near(g_obj_players[player_absolute_index & 15].side, task.pos, task.radius + 30.0f, now_tick,
                240, &alert_pos));
        if (alert && (!brain.guard_alert || vec_dist_2d(alert_pos, brain.guard_alert_pos) > 7.0f)) {
            brain.guard_alert = true;
            brain.guard_alert_pos = alert_pos;
            brain.hold_until_tick = 0;
            brain.goal_node = -1;
            tele_event(now_tick, player_absolute_index, "galert", (long)(vec_dist_2d(alert_pos, task.pos) * 100.0f), 0);
        } else if (!alert) {
            brain.guard_alert = false;
        }
        const float alert_out = alert ? (team_post(duty) ? 2.0f : 8.0f) : 0.0f;
        if (task_roam) {
            const float post_to_threat = alert ? vec_dist_2d(task.pos, alert_pos) : 0.0f;
            for (int i = 0; i < g_nav.count && roam_pool_count < 768; i++) {
                const s_bot_waypoint &wp = g_nav.nodes[i];
                if (wp.kind == 5 || wp.neighbor_count == 0 || fabsf(wp.pos.z - task.pos.z) >= (duty ? 1.8f : 4.0f))
                    continue;
                float d = vec_dist_2d(wp.pos, task.pos);
                bool in_post = (d <= task.radius);
                bool out_toward = (alert && d <= task.radius + alert_out && vec_dist_2d(wp.pos, alert_pos) < post_to_threat);
                if (!in_post && !out_toward) continue;
                if (duties && d > 0.5f) {
                    // A patrol should not walk back onto a teammate's exact
                    // interaction or take a neighbouring bot's firing angle.
                    bool claimed = false;
                    for (int j = 0; j < 16 && !claimed; ++j) {
                        if (j == squad_slot) continue;
                        const auto &other = duties->jobs[j].order;
                        if (!other.role || other.role == _dir_carry) continue;
                        const float dd = vec_dist_sq(wp.pos, other.target);
                        claimed = dd < (team_primary(other.role) ? 4.0f : 2.25f) && dd < d*d;
                    }
                    if (claimed) continue;
                }
                roam_pool[roam_pool_count++] = (short)i;
            }
            float leash = duty ? task.radius + 1.0f + alert_out : task.radius * 1.5f + 2.0f + alert_out;
            if (brain.hold_node >= 0 && brain.hold_node < g_nav.count && now_tick < brain.hold_until_tick &&
                vec_dist_2d(g_nav.nodes[brain.hold_node].pos, task.pos) > leash)
                brain.hold_until_tick = 0;
            if (brain.goal_node >= 0 && brain.goal_node < g_nav.count &&
                vec_dist_2d(g_nav.nodes[brain.goal_node].pos, task.pos) > leash)
                brain.goal_node = -1;
        }
        // Once a quiet watch ends, move on. An assigned post or a recharge has its own release condition.
        if (task.kind == _bot_task_none && !brain.settle_recharge && !recently_hit &&
            now_tick < brain.hold_until_tick && brain.hold_node >= 0 &&
            (!brain.has_last_known_enemy || now_tick - brain.target_lost_tick > 90)) {
            long quiet_limit = now_tick + 60 + (long)(45.0f * clampf(temper.patient, 0.0f, 1.0f));
            if (brain.hold_until_tick > quiet_limit)
                brain.hold_until_tick = quiet_limit;
        }
        if (now_tick < brain.hold_until_tick && brain.hold_node >= 0 && brain.hold_node < g_nav.count) {
            roam_is_hold = true;
            if (now_tick >= brain.hold_shift_tick) {
                brain.hold_shift_tick = now_tick + 60 + (long)(bot_rand() % 90u);
                const real_point3d &hp = g_nav.nodes[brain.hold_node].pos;
                real_point3d cand = { hp.x + bot_rand_signed() * 0.9f, hp.y + bot_rand_signed() * 0.9f, hp.z };
                real_point3d from = { hp.x, hp.y, hp.z + 0.45f };
                real_vector3d across = { cand.x - hp.x, cand.y - hp.y, 0.0f };
                real_point3d above = { cand.x, cand.y, cand.z + 0.40f };
                real_vector3d down = { 0.0f, 0.0f, -0.90f };
                brain.hold_spot = (!bot_ray_static(from, across, 0) && bot_ray_static(above, down, 0)) ? cand : hp;
            }
            roam_target = brain.hold_spot;
            roam_ready = true;
        } else {
            bool arrived = (brain.goal_node >= 0 && brain.goal_node < g_nav.count &&
                vec_dist_2d(my_pos, g_nav.nodes[brain.goal_node].pos) < 1.8f &&
                fabsf(my_pos.z - g_nav.nodes[brain.goal_node].pos.z) < 1.0f);
            if (arrived && brain.hold_on_arrival) {
                brain.hold_on_arrival = false;
                brain.hold_node = brain.goal_node;
                // 7..15 seconds, half as long again for the most patient and half as long for the least
                brain.hold_until_tick = now_tick + (long)((210.0f + (float)(bot_rand() % 240u)) * (1.0f + 0.25f * temper.patient));
                // (Somewhere chosen to watch from by its picture of the match is worth a patient player's while
                // for longer: up to about twice that. When the time is up it looks again, and may well stay.)
                if (places_sense && temper.patient > 0.0f && task.kind == _bot_task_none)
                    brain.hold_until_tick = now_tick + (long)((210.0f + (float)(bot_rand() % 240u)) * (1.0f + 0.9f * temper.patient));
                else if (places_sense && task.kind == _bot_task_none)
                    brain.hold_until_tick = now_tick + (long)((120.0f + (float)(bot_rand() % 150u)) * (1.0f + 0.5f * temper.patient));
                if (task.kind == _bot_task_escort || task.shy)
                    brain.hold_until_tick = now_tick + 60 + (long)(bot_rand() % 60u);
                else if (task.kind == _bot_task_guard)
                    brain.hold_until_tick = now_tick + (alert ? 150 + (long)(bot_rand() % 120u) : 120 + (long)(bot_rand() % 150u));
                brain.hold_spot = g_nav.nodes[brain.hold_node].pos;
                brain.hold_shift_tick = now_tick + 45;
                brain.watch_next_tick = 0;
                roam_is_hold = true;
                roam_target = brain.hold_spot;
                roam_ready = true;
                tele_event(now_tick, player_absolute_index, "hold", brain.hold_node,
                    (long)(g_nav.nodes[brain.hold_node].vantage * 100.0f));
            } else {
                s_pic_choice pick;
                memset(&pick, 0, sizeof(pick));
                bool repick = (brain.goal_node < 0 || brain.goal_node >= g_nav.count || arrived ||
                    g_nav.nodes[brain.goal_node].kind == 5 || now_tick - brain.path_recalc_tick > 600);
                // With nothing the game asks of it: by its picture of the match and the kind of player it is
                // (mp_bots_picture.inl). Otherwise, and until the map's places are made, as before.
                if (repick && places_sense)
                    picture_pick_over((int)(player_absolute_index & 15), now_tick, arrived);
                const bool at_ledge = (now_tick - brain.edge_stop_tick <= 45 && now_tick >= brain.edge_stop_tick);
                if (repick && places_sense && !task_roam && task.kind == _bot_task_none && !in_vehicle && !at_ledge &&
                    picture_choose((int)(player_absolute_index & 15), now_tick,
                        nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick), temper, brain.positional,
                        wep_ideal, team_game, &pick))
                {
                    brain.goal_node = pick.node;
                    if (pick.play != _pat_none)
                        tele_event(now_tick, player_absolute_index, "opening", pick.play, pick.place);
                    brain.path_recalc_tick = now_tick;
                    brain.route_tick = 0;
                    // (Chose to be where it already is: then it stays a while, and does not choose again next tick.)
                    brain.hold_on_arrival = pick.hold || (vec_dist_2d(my_pos, g_nav.nodes[pick.node].pos) < 1.8f &&
                        fabsf(my_pos.z - g_nav.nodes[pick.node].pos.z) < 1.0f);
                    tele_event(now_tick, player_absolute_index, pick.kept ? "keep" : "goto", (long)pick.place * 10 + (pick.hold ? 1 : 0),
                        (long)(pick.shoot * 100.0f) * 1000 + (long)(clampf(pick.near, 0.0f, 9.0f) * 100.0f));
                } else if (repick) {
                    int best_pick = -1;
                    if (task_roam && roam_pool_count == 0) {
                        int near_post = nav_find_nearest(task.pos);
                        if (near_post >= 0)
                            best_pick = near_post;
                    }
                    float best_patrol_score = -1e9f;
                    for (int tries = 0; tries < 40; tries++) {
                        if (task_roam && roam_pool_count == 0)
                            break;
                        int cand = task_roam ? (int)roam_pool[bot_rand() % (unsigned int)roam_pool_count]
                                             : (int)(bot_rand() % (unsigned int)g_nav.count);
                        if (g_nav.nodes[cand].kind == 5 || !g_nav.nodes[cand].neighbor_count ||
                            bot_node_unreachable(&brain, cand, now_tick))
                            continue;
                        const real_point3d &cpos = g_nav.nodes[cand].pos;
                        float d = vec_dist_2d(my_pos, cpos);
                        int deg = (int)g_nav.nodes[cand].neighbor_count;
                        float pscore = (float)(deg > 6 ? 6 : deg) * 1.5f + (g_nav.nodes[cand].kind == 1 ? 2.5f : 0.0f);
                        if (d < 4.5f && !task_roam) pscore -= 8.0f;
                        if (deg <= 1) pscore -= 10.0f;
                        pscore -= d * 0.08f;
                        if (task.kind == _bot_task_none)
                            pscore -= 4.0f * motion_recent_visit(player_absolute_index, place_of_node(cand), now_tick);
                        if (g_nav.vantage_ready && likes_high_ground)
                            pscore += g_nav.nodes[cand].vantage * (0.6f + 2.0f * brain.positional);
                        if (task.kind == _bot_task_guard && !task.shy && tries < 16) {
                            real_point3d eye = { cpos.x, cpos.y, cpos.z + 0.55f };
                            real_vector3d to_post = { task.pos.x - eye.x, task.pos.y - eye.y, task.pos.z + 0.5f - eye.z };
                            if (!bot_ray_static(eye, to_post, 0))
                                pscore += 4.0f;
                            if (alert) {
                                pscore += clampf((vec_dist_2d(task.pos, alert_pos) - vec_dist_2d(cpos, alert_pos)) * 0.7f, -6.0f, 8.0f);
                                real_vector3d to_threat = { alert_pos.x - eye.x, alert_pos.y - eye.y, alert_pos.z + 0.5f - eye.z };
                                if (!bot_ray_static(eye, to_threat, 0))
                                    pscore += 5.0f;
                            }
                            float c_ang = atan2f(cpos.y - task.pos.y, cpos.x - task.pos.x);
                            int my_side_g = g_obj_players[player_absolute_index & 15].side;
                            for (int mp = 0; mp < 16; mp++) {
                                if (mp == player_absolute_index || !g_obj_players[mp].present || !g_obj_players[mp].alive ||
                                    g_obj_players[mp].side != my_side_g)
                                    continue;
                                if (vec_dist_2d(g_obj_players[mp].pos, task.pos) > task.radius + 8.0f)
                                    continue;
                                float m_ang = atan2f(g_obj_players[mp].pos.y - task.pos.y, g_obj_players[mp].pos.x - task.pos.x);
                                if (fabsf(wrap_yaw(c_ang - m_ang)) < 0.65f)
                                    pscore -= 5.5f;
                            }
                        } else if (task.kind == _bot_task_none && game_engine_has_teams() && brain.positional > 0.55f &&
                                   g_nav.vantage_ready && g_nav.nodes[cand].vantage >= g_nav.vantage_good * 0.75f)
                        {
                            bool clear_anchor = true;
                            int my_side_s = g_obj_players[player_absolute_index & 15].side;
                            for (int mp = 0; mp < 16; mp++) {
                                if (mp == player_absolute_index || !g_obj_players[mp].present || !g_obj_players[mp].alive ||
                                    g_obj_players[mp].side != my_side_s)
                                    continue;
                                if (vec_dist_2d(g_obj_players[mp].pos, cpos) < 9.0f) {
                                    clear_anchor = false;
                                    break;
                                }
                            }
                            if (clear_anchor)
                                pscore += 3.0f;
                        }
                        if (task.shy) {
                            if (has_enemy_area)
                                pscore += clampf((vec_dist_2d(enemy_area_pos, cpos) - enemy_area_dist) * 0.8f, -10.0f, 10.0f);
                        } else if (has_enemy_area) {
                            float de = vec_dist_2d(enemy_area_pos, cpos);
                            // (How near to where the enemy is it wants to be: nearer for the bold and the brawlers,
                            // further off for those who like their distance.)
                            float stand_off = clampf(5.0f + 5.0f * brain.positional + 2.0f * temper.reach - 2.0f * temper.bold,
                                3.0f, 12.0f);
                            if (de < stand_off) de = stand_off;
                            pscore += clampf((enemy_area_dist - de) * 0.8f, -10.0f, 10.0f);
                        } else if (d > 20.0f) {
                            pscore -= 2.0f;
                        }
                        if (g_training.link_count > 0)
                            pscore += 2.0f * (float)(g_training.visits[cand] > 8 ? 8 : g_training.visits[cand]) / 8.0f;
                        if (task.kind == _bot_task_none && team_game && fabsf(temper.team) > 0.15f) {
                            // With its side, or on its own: a team player picks somewhere a teammate is near (a
                            // person on the side before a bot), one who goes alone somewhere they are not.
                            int my_side_t = g_obj_players[player_absolute_index & 15].side;
                            float near_mate = 1e30f;
                            for (int mp = 0; mp < 16; mp++) {
                                if (mp == player_absolute_index || !g_obj_players[mp].present || !g_obj_players[mp].alive ||
                                    g_obj_players[mp].side != my_side_t)
                                    continue;
                                float dm = vec_dist_2d(g_obj_players[mp].pos, cpos) * (g_obj_players[mp].bot ? 1.0f : 0.7f);
                                if (dm < near_mate)
                                    near_mate = dm;
                            }
                            if (near_mate < 1e29f)
                                pscore += temper.team * clampf((14.0f - near_mate) * 0.35f, -3.5f, 3.5f);
                        }
                        pscore -= 9.0f * bot_spot_claimed(cand, player_absolute_index, now_tick, 7.0f);
                        pscore += bot_rand_float() * 3.0f;
                        if (pscore > best_patrol_score) {
                            best_patrol_score = pscore;
                            best_pick = cand;
                        }
                    }
                    if (best_pick < 0)
                        best_pick = nav_find_nearest_reachable(my_pos, me->unit_index, &brain, now_tick);
                    brain.goal_node = best_pick;
                    brain.path_recalc_tick = now_tick;
                    brain.route_tick = 0;
                    brain.hold_on_arrival = task_roam || (best_pick >= 0 && g_nav.vantage_ready && likes_high_ground &&
                        g_nav.nodes[best_pick].vantage >= g_nav.vantage_good * (0.75f - 0.15f * (temper.patient > 0.0f ? temper.patient : 0.0f)) &&
                        bot_rand_float() < 0.30f + 0.60f * brain.positional);
                    // (Only a few steps back from a ledge: in three seconds it looks again, and goes on to where
                    // it meant to go.)
                    if (at_ledge && places_sense && !task_roam && task.kind == _bot_task_none) {
                        brain.path_recalc_tick = now_tick - 510;
                        brain.hold_on_arrival = false;
                    }
                }
                if (brain.goal_node >= 0 && brain.goal_node < g_nav.count) {
                    roam_target = g_nav.nodes[brain.goal_node].pos;
                    roam_ready = true;
                }
            }
        }
    }
}

// Somebody in view while it is on its way to something else: is he worth stopping for?
void s_bot_now::weigh_contact()
{
    const float deal_with_within = (threat_sense && brain.target_danger >= 1.5f) ? 8.0f : 5.0f;
    not_worth_it = (threat_sense && best_enemy_unit != 0 && brain.target_danger < 0.45f &&
        brain.target_value < 1.5f && best_enemy_dist > 12.0f && !recently_hit);
    if (threat_sense && best_enemy_unit != 0 && game_objective_first() && brain.target_relevance < 0.5f &&
        best_enemy_dist > 5.0f)
        not_worth_it = true;
    const bool stay_on_approach=reasoning==2 && !recently_hit && !primary_empty && !retreating &&
        (horizon.method==mt_flank || horizon.method==mt_intercept || horizon.method==mt_advance) &&
        best_enemy_unit && best_enemy_dist>12.f && fight_odds>=0.4f && !horizon.failures &&
        (!threat_sense || brain.target_danger<1.5f);
    const bool through_by_rule = (task.weight >= 2 || not_worth_it || stay_on_approach) &&
        !(task.kind == _bot_task_hunt && (best_enemy_handle & 0xFFFF) == task.player_abs) &&
        (carried != 0 || best_enemy_dist > deal_with_within || task_dist < 4.0f);
    // A distant rival does not get to cancel the last few strides of a
    // deliberate objective jump. Shooting, emergency dodges and cover stay live.
    const auto &entering_tx = *motion_tx_get((int)player_absolute_index);
    const auto &prior_goal = g_bot_intent[player_absolute_index & 15];
    on_runway = !retreating && !running_to_cover && !rush_big && !in_vehicle &&
        !primary_empty && (!recently_hit || (can_recharge ? cur_shield : cur_body) > .45f) &&
        dt > .001f && motion_tx_runup(entering_tx, me->unit_index, now_tick, my_pos,
            (my_pos.x-brain.last_pos.x)/dt, (my_pos.y-brain.last_pos.y)/dt) &&
        (!best_enemy_unit || journey_runup_clear(my_pos, entering_tx.land, enemy_pos, best_enemy_dist,
            threat_sense ? brain.target_danger : 0.f));
    finish_runup = on_runway && task_goto && prior_goal.unit_index == me->unit_index &&
        prior_goal.cur_kind == _intent_objective && prior_goal.cur_sub_id == task.kind &&
        vec_dist_sq(prior_goal.cur_pos, task.pos) < 6.25f;
    if (finish_runup)
        pass_contact = true;
    want_task_through = (best_enemy_unit != 0 && !running_to_cover && !rush_big && task_goto && task_dist > 0.5f &&
        (finish_runup || (focus == _focus_free ? through_by_rule : objective_focus)));
}

float s_bot_now::task_worth()
{
    int my_ws = g_obj_players[player_absolute_index & 15].side;
    float oscore = 4.6f + (float)task.weight * 1.35f + world_urgency(my_ws) * 0.7f;
    if (close_clock) oscore += 1.6f;
    if (carried) oscore += 2.2f;
    if (objective_focus || want_task_through) oscore += 1.6f;
    // A settled ball holder outbids side trips. Cover, boarding, an empty gun and a close fight still come first.
    if (task.kind == _bot_task_hunt && !running_to_cover && !rush_big && !retreating && !primary_empty &&
        (!best_enemy_unit || pass_contact))
        oscore += 1.2f * pursuit_drive;
    if (task.weight >= 3) oscore += 2.5f; // immediate juggle self-regrab!
    // Assault clear-before-arm: when approaching a defended plant site with time on the clock, don't blindly ignore a close defender.
    if (carried && g_game.engine == _game_engine_type_assault && task.kind == _bot_task_stand &&
        task_dist < 10.0f && best_enemy_unit && best_enemy_dist < 8.0f &&
        (g_world.time_left < 0 || g_world.time_left > 900))
        oscore -= 2.4f;
    return oscore;
}

bool s_bot_now::job_splits_hunt()
{
    return !finish_runup && can_coach && advice.shared && job.role == _dir_exit &&
        task.kind == _bot_task_hunt && task.player_abs == advice.subject && task_dist > 6.0f &&
        (!best_enemy_unit || (best_enemy_handle & 0xffff) != advice.subject);
}

bool s_bot_now::job_posts()
{
    return !finish_runup && can_coach && advice.shared && job.role == _dir_watch && g_game.engine == _game_engine_type_oddball &&
        ((task.kind == _bot_task_take && advice.subject < 0 && task_dist > 5.0f) ||
         (task.kind == _bot_task_escort && advice.subject >= 0 && !task.directed));
}

float s_bot_now::job_worth()
{
    float score = job.role == _dir_sweep ? 4.0f : job.role == _dir_watch ? 5.5f :
        g_game.engine == _game_engine_type_slayer ? 5.2f : 6.6f;
    // Out of touch with a holder who had settled: where they were is worth a proper look.
    if (job.role == _dir_check && g_game.engine == _game_engine_type_oddball && !advice.shared && !best_enemy_unit &&
        !primary_empty && !retreating && advice.subject >= 0 && advice.subject < 16 &&
        !bot_ab_off(player_absolute_index, _bot_ab_pursuit))
        score += 0.8f * journey_drive(settled, g_obj_players[advice.subject].unit, now_tick, temper.objective, temper.bold);
    return score;
}

s_plan_ctx s_bot_now::plan_view(bool heard, const real_point3d &heard_pos)
{
    s_plan_ctx pc;
    pc.now_tick = now_tick;
    pc.abs = (int)player_absolute_index;
    pc.side = g_obj_players[player_absolute_index & 15].side;
    pc.my_pos = my_pos;
    pc.cur_shield = can_recharge ? cur_shield : cur_body;
    pc.task = &task;
    pc.task_roam = task_roam;
    pc.objective_first = (carried != 0) || (task_goto && task.weight >= 2) || task.kind == _bot_task_board ||
        (duty && task_roam && task_dist > task.radius + 1.0f) ||
        task_inside || (task_goto && game_objective_first()) || objective_focus;
    pc.fighting = (best_enemy_unit != 0);
    pc.retreating = retreating;
    pc.holding_spot =
        (brain.hold_on_arrival && brain.goal_node >= 0 && now_tick - brain.path_recalc_tick < 450) ||
        (now_tick < brain.hold_until_tick && brain.hold_node >= 0);
    pc.lost_target_now = lost_target_now;
    pc.action_heard = heard;
    pc.action_pos = heard_pos;
    pc.primary_def = primary_def_index;
    pc.other_def = other_def_index;
    pc.held_value = held_value;
    pc.other_value = other_value;
    pc.has_equipment = (my_unit->unit.equipment_object_index != NONE);
    pc.game_obj_first = game_objective_first();
    return pc;
}

// Near the pad it is making for: whatever lies on it is to be picked up.
void s_bot_now::pad_in_reach()
{
    // Approaching a power-weapon/equipment pad under `_plan_control`: enable swap/Action pickup seamlessly!
    if (brain.plan_kind == _plan_control && brain.control_pad_idx >= 0 && brain.control_pad_idx < g_pad_count) {
        const s_bot_power_pad &cpad = g_pads[brain.control_pad_idx];
        if (cpad.valid && vec_dist(my_pos, cpad.pos) < 5.0f) {
            want_pickup = true;
            pickup_pos = cpad.pos;
            brain.pickup_is_equip = (cpad.kind != _bot_pad_weapon);
            brain.pickup_is_powerup = (cpad.kind == _bot_pad_powerup);
        }
    }
}

void s_bot_now::start_record()
{
    record=nullptr;
    if (bot_play_log_on() && !g_record_stopped) {
        record=&g_record_current[player_absolute_index & 15];
        *record={};
        record->epoch=g_record_epoch;
        record->map=g_map_memory.map_id;
        record->engine=g_map_memory.engine;
        record->layout=(int)g_map_memory.layout;
        record->terrain=(int)g_map_memory.terrain;
        record->tick=now_tick;
        record->slot=player_absolute_index;
        record->unit=me->unit_index;
        record->eye=my_eye;
        record->view_yaw=sensing_yaw;
        record->view_pitch=sensing_pitch;
        for (int i=0;i<16;++i) {
            const auto &k=g_pic_know[player_absolute_index & 15][i];
            if (k.tick<=0 || k.tick>now_tick || now_tick-k.tick>600 || k.how<_pic_seen || k.how>_pic_tracker)
                continue;
            record->contacts[i]={k.pos,(unsigned short)(now_tick-k.tick),k.how,0};
        }
        record->event_from=brain.route_from_node;
        record->event_to=brain.route_step_node;
        if (now_tick==g_record_mark_tick) record->bookmark=g_record_mark;
    }
}
