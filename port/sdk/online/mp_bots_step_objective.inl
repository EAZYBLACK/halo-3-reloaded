// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). What the game, the team or a teammate asks of it, and whether that or the fight comes first. In a vehicle the turn ends here.
bool s_bot_now::objective()
{
    // ---- 1b. The objective: what the game type asks of this bot right now ----
    // Thought about again every second or so, and at once when the bot picks up or loses a flag, bomb or ball.
    carried = bot_carried_objective(my_player_index);
    reasoning = !test_journey && !in_vehicle ? reason_mode() : 0;
    one_mind = reasoning == 2 && !bot_ab_off(player_absolute_index, _bot_ab_choice);
    if (reasoning==2) {
        const int p=player_absolute_index & 15;
        s_strategy_input context={};
        context.owner=my_player_index; context.unit=me->unit_index; context.now=now_tick;
        context.side=g_obj_players[p].side;
        int score_slot=world_side_slot(context.side);
        context.score=score_slot>=0?(int)g_world.side_score[score_slot]:0;
        context.objective=g_game.objective && !bot_ab_off(p,_bot_ab_objective);
        context.carrying=carried!=nullptr;
        if (!carried && g_game.engine==_game_engine_type_ctf && now_tick<brain.juggle_regrab_until &&
            game_engine_globals && horizon.goal==lg_deliver) {
            const auto *ge=game_engine_globals;
            for (int i=0;i<ge->multiplayer_weapon_count && i<8;i++) {
                const auto &item=ge->multiplayer_weapons[i];
                real_point3d pos;
                if (item.weapon_index==horizon.carried_object && item.owner_player_index==NONE &&
                    obj_reported_position(p,now_tick,item,&pos) && vec_dist_sq(my_pos,pos)<100.f)
                    context.regrab=true;
            }
        }
        context.late=g_world.time_left>=0 && g_world.time_left<=450;
        context.urgency=world_urgency(context.side);
        context.team=temper.team; context.bold=temper.bold; context.patient=temper.patient;
        if (team_game && context.side>=0 && context.side<16 && !(bot_sim_ab_mask()&_bot_ab_team)) {
            const auto &group=g_director.strategy[context.side].plan;
            int role=g_director.order[p].role;
            context.phase=group.active?group.phase:0;
            context.home_risk=context.phase!=_team_quiet;
            context.urgent=context.phase==_team_armed || (context.home_risk && context.late);
            context.defending=role==_dir_anchor || role==_dir_cover || role==_dir_return ||
                role==_dir_defuse || role==_dir_intercept || role==_dir_search;
            context.teammate_carrying=group.active && group.last_runner && group.last_runner!=p+1;
        }
        int revision=horizon_strategy(horizon,context);
        if (carried) horizon.carried_object=carried->weapon_index;
        if (revision && revision!=rv_review) brain.task_tick=now_tick;
    }
    // How set it is on an Oddball holder who has settled somewhere (mp_bots_journey.inl): its own reports only.
    pursuit_drive = 0.0f;
    {
    s_bot_task &task = brain.task;
    if (bot_ab_off(player_absolute_index, _bot_ab_objective)) {
        task.kind = _bot_task_none;
        task.shy = false;
    } else if (now_tick >= brain.task_tick || (carried != 0) != brain.task_carrying) {
        s_bot_task chosen;
        long &told = g_sense_self[player_absolute_index & 15].told;
        if (told != 0)
            sense_late((int)player_absolute_index, _late_order, now_tick - told, now_tick);
        told = 0;
        if (reasoning==2 && !carried && team_game && !(bot_sim_ab_mask() & _bot_ab_team)) {
            int p=(int)player_absolute_index & 15;
            bot_choose_task(p,my_player_index,my_pos,now_tick,&chosen);
            auto offer=chosen;
            bool offered=director_team_task(p,offer);
            if (!offered) {
                director_task(p,offer);
                offered=offer.kind!=chosen.kind || offer.key!=chosen.key;
            }
            if (offered && reason_take_advice(p,chosen,offer,my_pos,now_tick,temper.team))
                chosen=offer;
        } else if (carried || !director_team_task((int)player_absolute_index, chosen)) {
            bot_choose_task((int)player_absolute_index, my_player_index, my_pos, now_tick, &chosen);
            if (!carried)
                director_task((int)player_absolute_index, chosen);
        }
        if (one_mind && (carried != 0) == brain.task_carrying && keeps_task(chosen))
            chosen = task;
        if (chosen.kind != task.kind || chosen.key != task.key || chosen.player_abs != task.player_abs) {
            if (reasoning==2) {
                brain.route_tick=brain.hold_until_tick=brain.regroup_until_tick=0;
                brain.focus_until_tick=brain.task_spot_tick=0;
                brain.lane_node=-1;
                brain.hold_on_arrival=false;
            }
            tele_event(now_tick, player_absolute_index, "task", (long)(chosen.kind * 10 + chosen.weight),
                chosen.kind == _bot_task_hunt ? chosen.player_abs : (long)chosen.key);
            tele_event(now_tick, player_absolute_index, "taskat", (long)(chosen.pos.x * 100.0f),
                (long)(chosen.pos.y * 100.0f));
            tele_event(now_tick, player_absolute_index, "taskz", (long)(chosen.pos.z * 100.0f), 0);
        }
        if (brain.task_carrying != (carried != 0)) {
            brain.lane_node = -1;
            brain.motion.response.move_until = brain.motion.response.wait_until = 0;
            brain.motion.response.next_move = 0;
            brain.route_tick = 0;
        }
        if (chosen.kind == _bot_task_escort)
            brain.motion.response.escort_check = now_tick;
        task = chosen;
        brain.task_tick = now_tick + 20 + (long)(bot_rand() % 12u);
        brain.task_carrying = (carried != 0);
    }
    // Something that moves is followed from tick to tick.
    if (task.kind == _bot_task_hunt) {
        // A moving opponent's live origin and velocity are private. Pursue
        // only the last reported point or an intercept on its known route.
        real_point3d at;
        if (!director_reported_player((int)player_absolute_index, (int)task.player_abs, now_tick, &at)) {
            task.kind = _bot_task_none;
            brain.task_tick = now_tick;
            brain.hunt_cutting_off = false;
        } else {
            task.pos = at;
            brain.hunt_cutting_off = task.has_dest && vec_dist_2d(at, task.dest) > 8.0f &&
                vec_dist_2d(my_pos, task.dest) < vec_dist_2d(at, task.dest);
            if (brain.hunt_cutting_off) {
                task.pos.x += (task.dest.x - at.x) * 0.35f;
                task.pos.y += (task.dest.y - at.y) * 0.35f;
                task.pos.z += (task.dest.z - at.z) * 0.35f;
            }
            if (g_game.engine == _game_engine_type_oddball && !carried && !in_vehicle &&
                !bot_ab_off(player_absolute_index, _bot_ab_pursuit)) {
                const auto report = director_contact((int)player_absolute_index, (int)task.player_abs, now_tick, false);
                journey_observe(settled, task.object_index, at, report.tick,
                    report.source != _pic_heard && report.source != _pic_tracker);
                // (Where it cannot find a way to them there is nothing to gain by insisting.)
                const bool no_way = now_tick < brain.hunt_blocked_until && brain.hunt_blocked_unit == task.object_index &&
                    vec_dist_sq(at, brain.hunt_blocked_at) < 4.0f;
                if (!no_way)
                    pursuit_drive = journey_drive(settled, task.object_index, now_tick, temper.objective, temper.bold);
                if (pursuit_drive > 0.0f) {
                    task.pos = journey_aim(settled, at, vec_dist(my_pos, at));
                    if (!settled.noted) {
                        settled.noted = true;
                        tele_event(now_tick, player_absolute_index, "pursuit", task.player_abs, settled.held);
                    }
                }
            }
        }
    } else if (!task.directed && task.kind == _bot_task_escort) {
        if (task.object_index != NONE && object_try_and_get_unsafe_and_verify_type(task.object_index, _object_mask_unit)) {
            if (task.kind == _bot_task_escort && task.has_dest) {
                // Reproject the screen as the carrier moves. Following the unit
                // origin here used to erase the chosen lead on the very same tick.
                if (now_tick >= brain.motion.response.escort_check) {
                    real_point3d at;
                    object_get_origin(task.object_index, &at);
                    task.pos = travel_escort((int)player_absolute_index, task, at, now_tick);
                    brain.motion.response.escort_check = now_tick + 6;
                }
            } else {
                object_get_origin(task.object_index, &task.pos);
            }
        } else {
            task.kind = _bot_task_none;
            brain.task_tick = now_tick;
        }
    } else if (task.kind == _bot_task_take) {
        // (A flag at home is fixed to its stand, so whether somebody has it is asked of the game, not of the object.)
        const s_multiplayer_weapon_tracker *tr = bot_objective_tracker(task.object_index);
        if (tr && tr->owner_player_index == NONE &&
            object_try_and_get_unsafe_and_verify_type(task.object_index, _object_mask_all))
        {
            object_get_origin(task.object_index, &task.pos);
            sense_gone((int)player_absolute_index, false, now_tick);
        } else if (sense_gone((int)player_absolute_index, true, now_tick)) {
            task.kind = _bot_task_none; // gone, or someone has it now
            brain.task_tick = now_tick;
        }
    }
    }
    // What a teammate told it to do comes before its own choice (mp_bots_orders.inl).
    bot_order_apply((int)player_absolute_index, now_tick, me->unit_index, my_pos, in_vehicle, carried != 0, brain);
    task = brain.task;
    if (test_journey) {
        obj_task(&task, _bot_task_hunt, 2,
            sim_journey_goal((int)player_absolute_index & 15, me->unit_index, now_tick, my_pos, bot_motor_airborne(my_unit)));
        task.directed = true;
    }

    // ---- 1c. Vehicles: in one, everything from here on is the vehicle's (mp_bots_vehicles.inl). On foot, a
    // vehicle worth getting into becomes what the bot is doing until it is in it. ----
    vehicles_on = !bot_ab_off(player_absolute_index, _bot_ab_vehicles);
    if (in_vehicle && vehicles_on) {
        s_veh_ctx vc;
        memset(&vc, 0, sizeof(vc));
        vc.now_tick = now_tick;
        vc.abs = player_absolute_index;
        vc.me = me;
        vc.my_unit = my_unit;
        vc.brain = &brain;
        vc.skill = &skill;
        vc.dt = dt;
        vc.my_pos = my_pos;
        vc.my_eye = my_eye;
        vc.enemy_unit = best_enemy_unit;
        vc.enemy_pos = enemy_pos;
        vc.enemy_vel = enemy_vel;
        vc.enemy_dist = best_enemy_dist;
        vc.enemy_vehicle_index = enemy_vehicle_index;
        vc.has_enemy_area = has_enemy_area;
        vc.enemy_area_pos = enemy_area_pos;
        vc.task = &task;
        vc.carrying = (carried != 0);
        vc.cur_shield = cur_shield;
        vc.recently_hit = recently_hit;
        vc.action = action;
        return over(bot_vehicle_act(vc));
    }
    board_look = my_pos;
    squad_slot = (int)player_absolute_index & 15;
    team_sense = team_game && !test_journey && !in_vehicle &&
        !(bot_sim_ab_mask() & _bot_ab_team) && g_director.units[squad_slot] == me->unit_index;
    const int directive = team_sense && task.directed && task.key == team_task_key(order) ? order.role : _dir_free;
    // Permit a long wing move by vehicle. A nearby vehicle cannot replace a
    // returner, escort or other time-sensitive assignment.
    const bool transport = (directive == _dir_advance || directive == _dir_flank) &&
        vec_dist_sq(my_pos, task.pos) > 18.0f*18.0f;
    if (!in_vehicle && vehicles_on && !carried && (!task.directed || transport) &&
        !(task.kind == _bot_task_take && g_director.order[player_absolute_index & 15].role == _dir_recover)) {
        float trip = (task.kind == _bot_task_take || task.kind == _bot_task_carry || task.kind == _bot_task_hunt ||
            task.kind == _bot_task_stand || transport) ? vec_dist(my_pos, task.pos)
            : (has_enemy_area ? enemy_area_dist : 0.0f);
        bool enemy_near = (best_enemy_unit != 0 && best_enemy_dist < 20.0f) || recently_hit;
        bool posted = !transport && (task.kind == _bot_task_guard || task.kind == _bot_task_escort);
        veh_on_foot(now_tick, (int)player_absolute_index, my_pos, carried != 0, enemy_near, trip, posted, &task, &board_look);
    }
    // Only the real target or its scoring area can satisfy the task.
    task_dist = vec_dist(my_pos, task.pos);
    duty = task.directed ? directive : _dir_free;
    interaction = duty == _dir_defuse || duty == _dir_return;
    team_side = g_director.sides[squad_slot];
    duties = duty && team_side >= 0 && team_side < 16 ? &g_director.strategy[team_side].plan : nullptr;
    close_clock = interaction && duties && duties->deadline >= 0 &&
        duties->deadline - duties->work < duties->jobs[squad_slot].eta + 60;
    task_inside = (task.kind == _bot_task_stand) &&
        (task.area ? obj_in_area(task.area, my_pos) : duty == _dir_return ? task_dist < task.radius
                   : (vec_dist_2d(my_pos, task.pos) < task.radius && fabsf(my_pos.z - task.pos.z) < 1.2f));
    task_goto = (task.kind == _bot_task_take || task.kind == _bot_task_carry || task.kind == _bot_task_hunt ||
        task.kind == _bot_task_board || (task.kind == _bot_task_stand && !task_inside));
    task_roam = (task.kind == _bot_task_guard || task.kind == _bot_task_escort);
    fight_odds = !team_sense || !best_enemy_unit ? 0.5f :
        team_fight_odds(g_director.view[squad_slot], g_director.players, squad_slot, my_pos, enemy_pos, now_tick,
            enemies_visible_count, can_recharge ? cur_shield : cur_body, foe_shield,
            threat_sense ? brain.target_danger : 1.0f, wep_reach, best_enemy_dist, primary_empty, temper.bold);
    unsupported = fight_odds < k_team_underdog && !holding_melee_only && best_enemy_dist > 5.0f &&
        !carried && !task_inside && !team_primary(duty);

    // ---- 1c. Focus: the objective or the fight, for the next while (mp_bots_game.inl) ----
    focus = _focus_free;
    pass_contact = false;
    {
        s_focus_input fi;
        memset(&fi, 0, sizeof(fi));
        fi.now = now_tick;
        fi.inside = task_inside;
        fi.going = task_goto;
        fi.carried = (carried != 0);
        fi.enemy = (best_enemy_unit != 0);
        fi.enemy_is_quarry = (best_enemy_unit != 0 && task.kind == _bot_task_hunt &&
            (best_enemy_handle & 0xFFFF) == task.player_abs);
        fi.enemy_dist = best_enemy_unit ? best_enemy_dist : 1e30f;
        fi.relevance = threat_sense ? brain.target_relevance : 1.0f;
        fi.danger = threat_sense ? brain.target_danger : 1.0f;
        fi.hurt_by_him = (best_enemy_unit != 0 && (best_enemy_handle & 0xFFFF) == brain.last_attacker_abs &&
            now_tick - brain.last_damage_tick <= 60);
        fi.last_damage_tick = brain.last_damage_tick;
        if (g_game.engine == _game_engine_type_oddball && task.kind == _bot_task_hunt &&
            fi.enemy && !fi.enemy_is_quarry && !carried && !in_vehicle)
            pass_contact = journey_pass_contact(my_pos, task.pos, enemy_pos, fi.hurt_by_him,
                best_enemy_dist < 2.5f || (recently_hit && cur_shield < 0.35f));
        if (pursuit_drive > 0.0f && task.kind == _bot_task_hunt && fi.enemy && !fi.enemy_is_quarry) {
            // Being shot at from across the map by somebody else is how a settled holder gets left alone.
            const bool was = settled.pressing;
            const bool press = journey_press(settled, pursuit_drive, now_tick, best_enemy_dist,
                can_recharge ? cur_shield : cur_body, recently_hit,
                !journey_pass_contact(my_pos, task.pos, enemy_pos, false, false),
                (recently_hit && (can_recharge ? cur_shield : cur_body) < 0.35f) || (threat_sense && brain.target_danger >= 2.4f),
                temper.bold);
            if (press != was)
                tele_event(now_tick, player_absolute_index, "press", press ? 1 : 0, (long)(best_enemy_dist * 100.0f));
            pass_contact = pass_contact || press;
        }
        fi.pursuit = pursuit_drive;
        fi.pass_contact = pass_contact;
        focus = game_decide_focus(brain, player_absolute_index, task, fi);
    }
    objective_focus = (focus == _focus_objective);
    if (objective_focus && (task_goto || task_inside)) {
        // No perch to keep and no position to hold for its own sake: the objective is the position.
        brain.hold_until_tick = 0;
        brain.hold_on_arrival = false;
        brain.fight_spot_node = -1;
    }
    return true;
}
