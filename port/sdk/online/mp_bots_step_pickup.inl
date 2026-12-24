// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). A weapon or equipment lying about that is worth going over to.
void s_bot_now::pickup()
{
    // ---- 3. Where to go ----
    pickup_pos = my_pos;
    want_pickup = false;
    pickup_detour = false;  // worth leaving the way for
    held_value = (wep_use.valid && !primary_empty) ? bot_weapon_value(wep_use) : 0.0f;
    other_value = (other_wslot >= 0 && other_has_shots) ? bot_weapon_value(other_use) : 0.0f;
    if (!weapon_sense) {
        if (!carried && !best_enemy_unit && !retreating && (primary_empty || bot_rand_float() < skill.pickup_desire * 0.06f)) {
            if (find_nearby_weapon_pickup(my_pos, primary_empty ? 15.0f : 5.5f, &pickup_pos))
                want_pickup = true;
        }
    } else if (carried) {
        brain.pickup_wanted = false; // (taking a weapon would drop what it is carrying)
    } else if (!retreating && !in_vehicle) {
        // Out of a fight (or with nothing left to fire), a look round once a second for a weapon lying about that
        // beats the worse of the two carried: anything at all with a hand free. What it is worth decides how far
        // the bot will go for it.
        bool calm = (!best_enemy_unit && now_tick - brain.last_damage_tick > 60);
        if (!calm && !primary_empty) {
            brain.pickup_wanted = false;
        } else if (now_tick >= brain.pickup_scan_tick) {
            brain.pickup_scan_tick = now_tick + 30;
            float bar = (carried_count < 2) ? 0.0f : (held_value < other_value ? held_value : other_value) * 1.25f + 0.05f;
            const real_point3d *ignore = (now_tick < brain.pickup_ignore_until_tick) ? &brain.pickup_ignore_spot : 0;
            real_point3d spot = my_pos;
            float value = 0.0f;
            // On the way somewhere with a plan: only what is near the way, unless there is nothing left to fire.
            bool on_plan = (!primary_empty && (brain.plan_kind != 0 || duty == _dir_search ||
                (game_objective_first() && task.kind != _bot_task_none && task.kind != _bot_task_guard &&
                 task.kind != _bot_task_escort)));
            float reach = on_plan ? 14.0f : 34.0f;
            if (brain.pickup_wanted) {
                float to_it = vec_dist(my_pos, brain.pickup_spot) + 1.0f; // (the one already set off for)
                if (to_it > reach)
                    reach = to_it;
            }
            int my_side_cur = g_obj_players[player_absolute_index & 15].side;
            bool got_wep = find_weapon_worth_taking((int)player_absolute_index, my_side_cur, my_pos, reach, bar,
                primary_def_index, other_def_index, ignore, &spot, &value);
            real_point3d eq_spot = my_pos;
            float eq_value = 0.0f;
            bool eq_powerup = false;
            bool got_eq = !primary_empty && find_equipment_worth_taking((int)player_absolute_index, my_side_cur, my_pos, reach,
                my_unit->unit.equipment_object_index != NONE, ignore, &eq_spot, &eq_value, &eq_powerup);
            bool pick_eq = false;
            if (got_eq) {
                float eq_score = eq_value / (vec_dist(my_pos, eq_spot) + 2.0f);
                float wep_score = got_wep ? (value / (vec_dist(my_pos, spot) + 2.0f)) : -1.0f;
                if (eq_score > wep_score) {
                    spot = eq_spot;
                    value = eq_value;
                    pick_eq = true;
                }
            }
            if (got_wep || got_eq) {
                // Already on the way to one: another has to be clearly better to turn round for.
                if (brain.pickup_wanted && vec_dist_sq(spot, brain.pickup_spot) > 1.0f && value < brain.pickup_value * 1.3f) {
                    spot = brain.pickup_spot;
                    value = brain.pickup_value;
                    pick_eq = brain.pickup_is_equip;
                    eq_powerup = brain.pickup_is_powerup;
                }
                if (!brain.pickup_wanted || vec_dist_sq(spot, brain.pickup_spot) > 1.0f) {
                    brain.pickup_since_tick = now_tick;
                    tele_event(now_tick, player_absolute_index, pick_eq ? (eq_powerup ? "wantpw" : "wanteq") : "want",
                        (long)(value * 100.0f), (long)(vec_dist(my_pos, spot) * 100.0f));
                }
                brain.pickup_wanted = true;
                brain.pickup_is_equip = pick_eq;
                brain.pickup_is_powerup = pick_eq && eq_powerup;
                brain.pickup_spot = spot;
                brain.pickup_value = value;
            } else {
                brain.pickup_wanted = false;
                brain.pickup_is_equip = false;
                brain.pickup_is_powerup = false;
            }
        }
        if (brain.pickup_wanted) {
            if (now_tick - brain.pickup_since_tick > 360) {
                // Twelve seconds and still not there: it cannot be got to from here. Leave it be for a while.
                brain.pickup_ignore_spot = brain.pickup_spot;
                brain.pickup_ignore_until_tick = now_tick + 900;
                brain.pickup_wanted = false;
            } else {
                want_pickup = true;
                pickup_detour = true;
                pickup_pos = brain.pickup_spot;
            }
        }
    }
}
