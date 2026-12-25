// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). What happens on the way there: pressure, a wing to go by, waiting for the others.
void s_bot_now::travel()
{
    // Keep the destination while responding to what is happening on the way.
    const bool advancing = has_nav_target && !holding && !in_vehicle && !running_to_cover && !rush_big &&
        !task_inside && intent_kind != _intent_none && intent_kind != _intent_engage &&
        task.kind != _bot_task_board;
    delivery = advancing && carried && !task.shy && intent_kind == _intent_objective &&
        (task.kind == _bot_task_stand || task.kind == _bot_task_carry);
    hurry = close_clock || (task.weight >= 2 && world_time_left_ticks() >= 0 && world_time_left_ticks() < 360);
    if (!on_runway && advancing && best_enemy_unit && best_enemy_dist < 32.0f) {
        const auto &aim = best_enemy_unit->unit.aiming_vector;
        float facing = (my_pos.x - enemy_pos.x) * aim.i + (my_pos.y - enemy_pos.y) * aim.j;
        float closing = (my_pos.x - enemy_pos.x) * enemy_vel.i + (my_pos.y - enemy_pos.y) * enemy_vel.j;
        if (carried || recently_hit || facing > 0.72f * best_enemy_dist ||
            (best_enemy_dist < 9.0f && closing > 1.4f * best_enemy_dist))
            travel_pressure(brain, (int)player_absolute_index, now_tick, my_pos, nav_target,
                enemy_pos, team_game, recently_hit);
    } else if (!on_runway && advancing && recently_hit && brain.has_last_known_enemy &&
        now_tick - brain.target_lost_tick < 45 && now_tick - brain.last_damage_tick < 12) {
        travel_pressure(brain, (int)player_absolute_index, now_tick, my_pos, nav_target,
            brain.last_known_enemy_pos, team_game, true);
    }
    under_pressure = advancing && now_tick < response.exposed_until;
    if (delivery && !hurry)
    {
        // Bomb / Flag carrier: route around enemy stacks via the clearest wing!
        real_point3d ev_pos = my_pos;
        if (bot_obj_pick_evasive_lane((int)player_absolute_index, g_obj_players[player_absolute_index & 15].side,
                now_tick, brain, my_pos, nav_target, &ev_pos))
        {
            nav_target = ev_pos;
        }
        brain.regroup_until_tick = 0;
    } else if (!best_enemy_unit && !retreating && !holding && !in_vehicle && !carried && has_nav_target && game_engine_has_teams()) {
        int my_side_t = g_obj_players[player_absolute_index & 15].side;
        bool urgent_push = duty != _dir_free || (task.kind == _bot_task_escort && task.has_dest) ||
            (intent_kind == _intent_objective && task.weight >= 2 && task_dist < 16.0f) ||
            (task.kind == _bot_task_board) || (intent_kind == _intent_pickup) ||
            (intent_kind == _intent_plan && brain.plan_kind == _plan_control);
        bool pushing_forward = (intent_kind == _intent_objective && (task.kind == _bot_task_take ||
                task.kind == _bot_task_hunt || task.kind == _bot_task_stand || task.kind == _bot_task_escort)) ||
            (intent_kind == _intent_plan && (brain.plan_kind == _plan_push || brain.plan_kind == _plan_support)) ||
            (intent_kind == _intent_action);
        real_point3d stage_pos = my_pos;
        if (pushing_forward && bot_should_regroup((int)player_absolute_index, my_side_t, now_tick, brain,
                my_pos, nav_target, urgent_push, best_enemy_unit != 0, carried != 0, &stage_pos))
        {
            nav_target = stage_pos;
            holding = (vec_dist_2d(my_pos, stage_pos) < 1.8f);
            mode = holding ? _bot_mode_hold : _bot_mode_roam;
        } else if (pushing_forward && !urgent_push) {
            real_point3d lane_pos = my_pos;
            if (bot_pick_lane_waypoint((int)player_absolute_index, my_side_t, now_tick, brain,
                    my_pos, nav_target, &lane_pos))
            {
                nav_target = lane_pos;
            }
        }
    } else {
        brain.regroup_until_tick = 0;
        brain.lane_node = -1;
    }

    // Carrying, a bot looks where it is running, not at an enemy it can do nothing to from there.
    look_where_going = (carried != 0 && task_through && best_enemy_dist > 3.0f);
    // At a vehicle it means to board, and whoever it is shooting at is somewhere else: the game lets on a player who
    // is looking at it.
    rush_look = (rush_big && brain.big_dist < 6.0f && enemy_vehicle_index != brain.big_vehicle);
}
