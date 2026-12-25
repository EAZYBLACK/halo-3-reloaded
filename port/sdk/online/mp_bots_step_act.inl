// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). The trigger, melee, grenades, equipment, reloading, changing weapon and the action button.
void s_bot_now::act()
{
    // ---- 6. Firing, Shot-Melee Combos, Cover-Flush Grenades, Equipment, Reload & Pickups ----
    primary_trigger = 0.0f;

    // Helper check: make sure no teammate is right next to a grenade target before tossing.
    const int own_side = g_obj_players[player_absolute_index & 15].side;
    auto grenade_safe_from_allies = [&](const real_point3d &target_pt) -> bool {
        for (int p = 0; team_game && p < 16; p++) {
            const s_obj_player &o = g_obj_players[p];
            if (p != (int)player_absolute_index && o.present && o.alive && o.side == own_side && vec_dist(o.pos, target_pt) < 3.2f)
                return false;
        }
        return true;
    };
    // How many enemies are standing within a grenade's blast of a spot.
    auto enemies_near = [&](const real_point3d &spot, float radius) -> int {
        int count = 0;
        for (int p = 0; p < 16; p++) {
            const s_obj_player &o = g_obj_players[p];
            count += p != (int)player_absolute_index && o.present && o.alive && o.side != own_side && vec_dist(o.pos, spot) < radius;
        }
        return count;
    };
    // A teammate standing in the line of fire, in front of the enemy or right beside them: nobody shoots through
    // their own side. Checked only on the ticks the bot would otherwise pull the trigger.
    auto ally_in_line_of_fire = [&](float target_dist) -> bool {
        float cp = cosf(brain.pitch);
        real_vector3d dir = { cosf(brain.yaw) * cp, sinf(brain.yaw) * cp, sinf(brain.pitch) };
        for (int p = 0; team_game && p < 16; p++) {
            const s_obj_player &o = g_obj_players[p];
            if (p == (int)player_absolute_index || !o.present || !o.alive || o.side != own_side)
                continue;
            real_vector3d v = { o.pos.x - my_eye.x, o.pos.y - my_eye.y, o.pos.z + 0.40f - my_eye.z };
            float along = v.i * dir.i + v.j * dir.j + v.k * dir.k;
            if (along < 0.2f || along > target_dist + 0.8f)
                continue;
            float ox = v.i - dir.i * along, oy = v.j - dir.j * along, oz = v.k - dir.k * along;
            if (ox * ox + oy * oy < 0.42f * 0.42f && fabsf(oz) < 0.60f)
                return true;
        }
        return false;
    };

    // What the game says is in reach for this player (a weapon to take, a seat, someone to lunge at): the same
    // reading a person's button presses get.
    player_find_action_context(my_player_index, &action->action_context);

    if (best_enemy_unit) {
        // How far the crosshair is from where the bot is trying to put it. Until the bot has reacted to this
        // enemy it is not aiming at them at all.
        float aim_err = reaction_ready
            ? fabsf(angle_diff(brain.yaw, desired_yaw)) + fabsf(brain.pitch - desired_pitch)
            : 9.0f;

        // Melee / Sword lunge / Hammer swing / Back-smack / Classic Halo 3 Shot-Melee Beatdown!
        bool back_smack_ready = (!in_vehicle && best_threat.vehicle == NONE && best_threat.facing < -0.50f &&
            best_enemy_dist < 1.35f && aim_err < 0.45f);
        if (melee_sense) {
            // By a player's rules. The lunge is the game's to give: it carries a player onto someone within about
            // a world unit and roughly in front (further for Sword/Hammer), and the bot gets it on those terms or
            // swings at the air. What the bot decides is when to press, the way a person does: on its own reading
            // of the distance, a little long or short each time someone comes close, and a moment after seeing
            // them inside it, not on the tick they cross the line.
            if (brain.melee_judge <= 0.0f)
                brain.melee_judge = 1.0f;
            float base_strike = holding_melee_only
                ? (wep_use.melee_lunge > 1.0f ? wep_use.melee_lunge : 1.75f)
                : (back_smack_ready ? 1.35f : 1.08f);
            float strike = base_strike * brain.melee_judge;
            // Sword lunge-range discipline: wait for genuine lunge range (or game's own melee target lock).
            if (blade_sense) {
                // The crosshair goes red when the lunge is on, and that is what a player swings on: a swing from
                // further off is a swing at the air, and whoever it was meant for walks in and answers it. Without
                // the red, only at arm's length, where the blade reaches anyway.
                strike = (action->action_context.melee_target_unit_index == best_enemy_unit_index)
                    ? best_enemy_dist + 0.1f : 1.05f * brain.melee_judge;
            } else if (holding_melee_only && wep_use.melee_class == _bot_melee_sword &&
                action->action_context.melee_target_unit_index == best_enemy_unit_index && best_enemy_dist < 2.6f)
            {
                strike = best_enemy_dist + 0.1f;
            }
            bool gun_out = (primary_empty || needs_reload);
            // A hit that kills (back-smack, or their shield mostly gone), a gun with nothing in it, or arm's length.
            // (With the flag, the bomb or the ball in its hands, a swing is all it has.)
            bool want = holding_melee_only || back_smack_ready || gun_out || carried != 0 ||
                foe_shield <= 0.40f || best_enemy_dist < 0.75f;
            if (want && best_enemy_dist < strike && aim_err < 0.42f) {
                if (brain.melee_since_tick == 0) {
                    brain.melee_since_tick = now_tick;
                    // (Closing on someone with a sword, a player is already pulling the trigger again and again:
                    // the swing comes on the next pull after the game allows it, not a full reaction time later, and
                    // not on the very tick either.)
                    brain.melee_press_tick = now_tick + (back_smack_ready && !bot_reflex_on(player_absolute_index) ? 1
                        : blade_sense ? 2 + (long)(bot_rand() % 5u)
                        : bot_react_ticks(player_absolute_index, brain.skill_tier, _bot_react_melee,
                            skill.reaction_ticks / 2 + (long)(bot_rand() % 5u), now_tick));
                }
                brain.melee_seen_tick = now_tick;
                if (blade_sense && now_tick >= brain.melee_press_tick && now_tick < brain.melee_cooldown_tick) {
                    // Still pulling it while the last swing recovers, as people do, so the next one starts the moment
                    // the sword is ready.
                    flags |= (1UL << 6);
                    primary_trigger = 1.0f;
                    brain.melee_press_tick = now_tick + 3 + (long)(bot_rand() % 3u);
                } else if (now_tick >= brain.melee_press_tick && now_tick >= brain.melee_cooldown_tick) {
                    if (holding_melee_only) {
                        flags |= (1UL << 6);
                        primary_trigger = 1.0f;
                        long cd = (wep_use.melee_class == _bot_melee_hammer) ? 24 : 15;
                        brain.melee_cooldown_tick = now_tick + cd + (long)(bot_rand() % 6u);
                    } else {
                        flags |= (1UL << 5);
                        brain.melee_cooldown_tick = now_tick + 22 + (long)(bot_rand() % 8u);
                    }
                    brain.melee_press_tick = blade_sense ? now_tick + 3 + (long)(bot_rand() % 3u)
                        : brain.melee_cooldown_tick + (long)(bot_rand() % 4u);
                    tele_event(now_tick, player_absolute_index, "melee", (long)(best_enemy_dist * 100.0f),
                        back_smack_ready ? 3 : (action->action_context.melee_target_unit_index == best_enemy_unit_index ? 1 : 2));
                }
            } else if (brain.melee_since_tick != 0 && now_tick - brain.melee_seen_tick > 15) {
                // They got away, or it is over: the next time is judged afresh. The better the player, the
                // nearer the mark.
                brain.melee_since_tick = 0;
                brain.melee_judge = 1.0f + bot_rand_signed() * (0.20f - 0.03f * (float)brain.skill_tier);
            }
        } else if (holding_melee_only && best_enemy_dist < (wep_use.melee_lunge > 1.0f ? wep_use.melee_lunge : 1.65f) && aim_err < 0.45f) {
            if (now_tick >= brain.melee_cooldown_tick) {
                flags |= (1UL << 6); // Right-trigger melee / sword lunge
                primary_trigger = 1.0f;
                brain.melee_cooldown_tick = now_tick + 13;
            }
        } else if ((best_enemy_dist < skill.melee_range || back_smack_ready) && aim_err < 0.42f &&
                   (back_smack_ready || foe_shield <= 0.55f || best_enemy_dist < 0.80f))
        {
            if (now_tick >= brain.melee_cooldown_tick) {
                flags |= (1UL << 5); // Crisp Halo 3 beatdown / back-smack finish!
                brain.melee_cooldown_tick = now_tick + 20;
                tele_event(now_tick, player_absolute_index, "melee", (long)(best_enemy_dist * 100.0f), back_smack_ready ? 3 : 0);
            }
        }

        // Pull the trigger once the crosshair is about on the target as the bot sees it: a cone the size of a
        // player at that distance (wide up close, narrow far away), a little looser for the weaker tiers. The
        // misses come from the bot's read of the target being behind, not from firing wildly.
        float fire_cone = clampf(0.30f / (best_enemy_dist > 0.5f ? best_enemy_dist : 0.5f), 0.022f, 0.30f) *
            (1.25f - 0.08f * (float)brain.skill_tier);
        // Is a shot from here worth taking? Inside the weapon's full range, always. Toward the edge of an
        // automatic's range, in bursts, shorter and further apart the further off. Past its range, no: the bot
        // closes in, changes weapon or throws something instead. The exception is someone a shot or two from
        // dead and not much further off than that: worth a try.
        bool shot_worth = true;
        if (weapon_sense && !holding_melee_only && wep_use.valid) {
            bool finishing = (foe_shield <= 0.25f);
            if (best_enemy_dist > wep_use.reach) {
                shot_worth = finishing && best_enemy_dist < wep_use.reach * 1.5f;
            } else if (best_enemy_dist > wep_use.full && wep_use.automatic && !finishing) {
                if (now_tick >= brain.fire_pause_until_tick) {
                    float duty = bot_weapon_effect(wep_use, best_enemy_dist);
                    long burst = 10 + (long)(bot_rand() % 10u);
                    long pause = (long)((float)burst * (1.0f - duty) / duty * (0.7f + 0.6f * bot_rand_float()));
                    brain.fire_burst_until_tick = now_tick + burst;
                    brain.fire_pause_until_tick = now_tick + burst + pause;
                }
                shot_worth = (now_tick < brain.fire_burst_until_tick);
            } else if (best_enemy_dist > wep_use.full * 1.2f && !wep_use.automatic && !wep_use.explosive && !finishing &&
                       !wep_use.headshot_through_shields && wep_use.reach < 8.0f && wep_use.shots_a_second < 2.5f)
            {
                // A shotgun or a mauler in the far half of its range: a shell a second that takes a sliver off,
                // and tells them it is coming. A player keeps it until it is close enough to count.
                shot_worth = false;
            }
        }
        // Self-damage, doorframe, and friendly-splash guard for explosive weapons (Rocket Launcher, Brute Shot, Fuel Rod).
        bool explosive_unsafe = false;
        if (wep_use.explosive && !holding_melee_only) {
            float safe_d = clampf(wep_use.splash_radius * 1.15f + 0.7f, 2.6f, 5.2f);
            bool desperate = (cur_shield <= 0.05f && cur_body <= 0.35f && (other_wslot < 0 || !other_has_shots || other_use.explosive));
            if (best_enemy_dist < safe_d && !desperate)
                explosive_unsafe = true;
            if (!explosive_unsafe) {
                float cp_r = cosf(brain.pitch);
                float wall_d = clampf(wep_use.splash_radius * 0.95f, 1.8f, 3.6f);
                if (wall_d > best_enemy_dist - 0.35f)
                    wall_d = best_enemy_dist - 0.35f;
                if (wall_d > 0.4f) {
                    real_vector3d exp_ray = { cosf(brain.yaw) * cp_r * wall_d, sinf(brain.yaw) * cp_r * wall_d, sinf(brain.pitch) * wall_d };
                    if (bot_ray_solid(my_eye, exp_ray, me->unit_index, 0))
                        explosive_unsafe = true;
                }
            }
            if (!explosive_unsafe && !grenade_safe_from_allies(enemy_pos))
                explosive_unsafe = true;
        }
        // Closing quietly behind an unaware enemy for an instant back-smack: hold fire for the final step!
        bool stealth_backsmack = (!in_vehicle && best_threat.vehicle == NONE && best_threat.facing < -0.50f &&
            best_enemy_dist < 2.1f && (now_tick - brain.last_damage_tick) > 30 && !wep_use.headshot_through_shields);
        // (How far off fights are on this map: what to have in hand between them.)
        {
            float d = clampf(best_enemy_dist, 1.0f, 40.0f);
            brain.usual_fight_dist = (brain.usual_fight_dist <= 0.0f) ? d
                : brain.usual_fight_dist + (d - brain.usual_fight_dist) * 0.004f;
        }
        // Trigger control (weapon-aware: continuous hold for Spartan Laser & autos, charge-and-release for
        // Plasma Pistol EMP noob-combo, crisp latch cycling for BR/Sniper/Carbine/Magnum/Shotgun/Rocket).
        // (Not with the flag, the bomb or the ball in its hands: the trigger lets go of it.)
        if (reaction_ready && now_tick >= brain.open_tick && !holding_melee_only && !carried && !primary_empty && !needs_reload && !explosive_unsafe &&
            !stealth_backsmack && shot_worth)
        {
            char trig_state = primary_weapon ? primary_weapon->triggers[0].state : 0;
            bool ally_blocked = ally_in_line_of_fire(best_enemy_dist);

            if (wep_use.charge_kind == _bot_charge_auto_fire) {
                // Spartan Laser: hold continuously from charge start through full beam release!
                if (trig_state == 1) {
                    float cfrac = weapon_trigger_get_charged_fraction(primary_weapon_index, 0);
                    float max_err = (cfrac > 0.78f) ? (fire_cone * 2.0f + 0.06f) : 0.48f;
                    if (aim_err < max_err && !(cfrac > 0.72f && ally_blocked) && weapon_heat < 0.96f) {
                        primary_trigger = 1.0f;
                        flags |= (1UL << 18);
                    }
                } else if (trig_state == 0 && aim_err < fire_cone * 2.5f + 0.10f && !ally_blocked && weapon_heat < 0.88f) {
                    primary_trigger = 1.0f;
                    flags |= (1UL << 18);
                    brain.charge_start_tick = now_tick;
                }
            } else if (wep_use.charge_kind == _bot_charge_release) {
                // Plasma Pistol: hold to overcharge vs shielded foes / vehicles, release once charged & aimed!
                bool want_overcharge = ((foe_shield > 0.25f || best_threat.vehicle != NONE) &&
                    best_enemy_dist >= 1.8f && best_enemy_dist <= 15.0f && weapon_age < 0.85f && weapon_heat < 0.82f);
                if (trig_state == 2) {
                    // Fully charged! Release trigger cleanly to fire tracking EMP bolt once crosshair is on target.
                    bool on_target = (aim_err < fire_cone * 2.4f + 0.09f && !ally_blocked);
                    bool held_too_long = (now_tick - brain.charge_start_tick > 90);
                    if (on_target || held_too_long) {
                        primary_trigger = 0.0f;
                        brain.pp_overcharge_fired_tick = now_tick;
                    } else {
                        primary_trigger = 1.0f;
                        flags |= (1UL << 18);
                    }
                } else if (trig_state == 1) {
                    // Currently charging: keep holding continuously until state 2!
                    if (weapon_heat < 0.92f) {
                        primary_trigger = 1.0f;
                        flags |= (1UL << 18);
                    }
                } else if (want_overcharge && aim_err < fire_cone * 3.0f + 0.16f) {
                    primary_trigger = 1.0f;
                    flags |= (1UL << 18);
                    brain.charge_start_tick = now_tick;
                } else if (aim_err < fire_cone && !ally_blocked && weapon_heat < 0.85f) {
                    // Tap-fire primary bolt on unshielded targets (brief 1-on/2-off pulse avoids starting charge).
                    brain.burst_tick++;
                    if ((brain.burst_tick % 3) == 0) {
                        primary_trigger = 1.0f;
                        flags |= (1UL << 18);
                    }
                }
            } else if (weapon_heat < 0.88f && aim_err < fire_cone && !ally_blocked) {
                if (wep_use.automatic) {
                    // True automatic weapon (AR, SMG, PR, Spiker, Sentinel Beam): hold trigger smoothly!
                    primary_trigger = 1.0f;
                    flags |= (1UL << 18);
                } else {
                    // Semi-auto / burst latch weapon (BR, Carbine, Sniper, Magnum, Shotgun, Rocket):
                    // pull cleanly whenever trigger latch bit 0 is ready, release for 1 tick to reset latch!
                    bool trig_ready = (!primary_weapon || (primary_weapon->triggers[0].flags & 1) != 0);
                    if (trig_ready) {
                        primary_trigger = 1.0f;
                        flags |= (1UL << 18);
                    }
                }
            }
        }

        // Scope in at long range with zoomable weapons (including 2nd zoom level on Sniper / Beam Rifle!)
        // when not taking heavy fire.
        if (best_enemy_dist > (weapon_sense ? wep_use.unscoped_reach : 8.0f) && !took_damage && can_zoom_wep && scoped_wep &&
            (reaction_ready || !bot_reflex_on(player_absolute_index))) {
            short z1 = unit_rotate_zoom_level(me->unit_index, -1);
            if (z1 >= 0) {
                if (my_unit->unit.current_zoom_level < 0)
                    sense_late((int)player_absolute_index, _late_zoom,
                        now_tick - g_sense_faces[player_absolute_index & 15][best_enemy_handle & 15].since, now_tick);
                desired_zoom = z1;
                if (wep_use.zoom_levels >= 2) {
                    float z2_thresh = clampf(wep_use.unscoped_reach * wep_use.zoom_min * 0.72f, 20.0f, 34.0f);
                    if (best_enemy_dist > z2_thresh) {
                        short z2 = unit_rotate_zoom_level(me->unit_index, z1);
                        if (z2 >= 0)
                            desired_zoom = z2;
                    }
                }
            }
        }

        // Purposeful, tag-classified combat grenades with ballistic throw arcs!
        // Frag: bounce at feet / clusters / retreat. Plasma & Spike: stick enemies & vehicles. Firebomb: instant AoE.
        if (has_grenade && now_tick >= brain.grenade_cooldown_tick &&
            best_enemy_dist > 2.4f && best_enemy_dist < 13.5f && aim_err < 0.30f &&
            grenade_safe_from_allies(enemy_pos))
        {
            float chance = skill.grenade_chance * (enemies_visible_count >= 2 ? 0.14f : 0.055f);
            bool covering = (brain.cover_nade_pending && retreating && now_tick - brain.retreat_started_tick <= 45 &&
                best_enemy_dist < 8.5f);
            int why = 0;
            real_point3d land = enemy_pos;
            float throw_dist = best_enemy_dist;
            bool anti_veh_stick = (best_threat.vehicle != NONE && nade_info.sticky && best_enemy_dist < 10.5f);
            if (covering) {
                chance = skill.grenade_chance * (grenade_sense ? 0.25f : 0.5f);
                why = 3;
                if (grenade_sense) {
                    const real_vector3d &ev = enemy_vel;
                    float ahead = clampf(best_enemy_dist / nade_info.speed, 0.35f, 1.0f);
                    land.x += ev.i * ahead;
                    land.y += ev.j * ahead;
                    throw_dist = vec_dist(my_pos, land);
                    if (throw_dist < 2.6f)
                        chance = 0.0f;
                }
            } else if (anti_veh_stick) {
                // Iconic Halo 3 anti-vehicle Plasma/Spike stick!
                chance = skill.grenade_chance * 0.18f;
                why = 6;
                float ahead = clampf(best_enemy_dist / nade_info.speed, 0.15f, 0.85f);
                land.x += enemy_vel.i * ahead;
                land.y += enemy_vel.j * ahead;
                land.z += 0.45f;
                throw_dist = vec_dist(my_pos, land);
            } else if (grenade_sense) {
                const real_vector3d &ev = enemy_vel;
                const real_point3d &ep = enemy_pos;
                float inv = 1.0f / (best_enemy_dist > 0.5f ? best_enemy_dist : 0.5f);
                float closing = (ev.i * (my_pos.x - ep.x) + ev.j * (my_pos.y - ep.y)) * inv;
                bool gun_empty = (primary_empty || needs_reload);
                bool gun_good = (!gun_empty && wep_use.valid && best_enemy_dist <= wep_use.full);
                chance = 0.0f;
                if (enemies_visible_count >= 2 && enemies_near(ep, nade_info.radius) >= 2) {
                    chance = skill.grenade_chance * (nade_info.impact_detonate ? 0.20f : 0.14f);
                    why = 2;
                } else if (gun_empty) {
                    chance = skill.grenade_chance * 0.20f;
                    why = 4;
                } else if (nade_info.sticky && best_enemy_dist >= 2.8f && best_enemy_dist <= 7.5f &&
                           foe_shield > 0.50f && closing < 1.5f)
                {
                    // Mid-close direct Plasma/Spike stick opportunity!
                    chance = skill.grenade_chance * 0.055f;
                    why = 7;
                } else if (!gun_good && best_enemy_dist > 4.0f) {
                    chance = skill.grenade_chance * 0.045f;
                    why = 5;
                }
                if (!nade_info.sticky && !nade_info.impact_detonate && closing > 1.2f && best_enemy_dist < 8.5f)
                    chance = 0.0f;
                float ahead = clampf(best_enemy_dist / nade_info.speed, 0.20f, 0.95f) * (nade_info.sticky ? 0.85f : 1.0f);
                land.x += ev.i * ahead;
                land.y += ev.j * ahead;
                if (nade_info.sticky) {
                    land.z += 0.42f; // aim chest for a clean stick
                } else if (nade_info.kind == _bot_nade_frag) {
                    // Bounce Frag slightly in front of enemy feet so it pops right on them!
                    float ldx = land.x - my_pos.x, ldy = land.y - my_pos.y;
                    float ld = sqrtf(ldx * ldx + ldy * ldy);
                    if (ld > 2.5f) {
                        float pull = clampf(ld * 0.16f, 0.7f, 1.4f);
                        land.x -= ldx / ld * pull;
                        land.y -= ldy / ld * pull;
                    }
                    land.z += 0.05f;
                } else {
                    land.z += 0.06f; // Firebomb directly at feet for instant splash
                }
                throw_dist = vec_dist(my_pos, land);
                if (throw_dist < 2.6f || throw_dist > 13.5f)
                    chance = 0.0f;
            }
            if (chance > 0.0f && bot_rand_float() < chance) {
                // If we just switched grenade slot, give the unit 2 ticks to finish switching before throwing.
                if (my_unit->unit.current_grenade_index != desired_grenade && now_tick < brain.nade_switch_wait_tick) {
                    // wait for slot switch
                } else if (my_unit->unit.current_grenade_index != desired_grenade) {
                    brain.nade_switch_wait_tick = now_tick + 3;
                } else {
                    float gy = brain.yaw, gp = brain.pitch;
                    if (bot_solve_grenade_arc(nade_info, my_eye, land, &gy, &gp, 0)) {
                        real_vector3d throw_check = { cosf(gy) * 1.3f, sinf(gy) * 1.3f, sinf(gp) * 0.6f };
                        if (!bot_ray_solid(my_eye, throw_check, me->unit_index, 0)) {
                            brain.cover_nade_pending = false;
                            brain.yaw = gy;
                            brain.pitch = gp;
                            flags |= (1UL << 28); // Throw grenade (event 56)
                            brain.grenade_cooldown_tick = now_tick + (grenade_sense ? 105 : 65);
                            tele_event(now_tick, player_absolute_index, "nade", why * 10 + nade_info.kind, (long)(best_enemy_dist * 100.0f));
                        }
                    }
                }
            }
        }
    } else if (wants_cover_flush) {
        // Flush enemy hiding behind cover or around a corner with a ballistic grenade throw!
        float aim_err = fabsf(angle_diff(brain.yaw, desired_yaw)) + fabsf(brain.pitch - desired_pitch);
        if (aim_err < 0.24f && grenade_safe_from_allies(brain.last_known_enemy_pos)) {
            if (my_unit->unit.current_grenade_index != desired_grenade && now_tick < brain.nade_switch_wait_tick) {
                // wait for slot switch
            } else if (my_unit->unit.current_grenade_index != desired_grenade) {
                brain.nade_switch_wait_tick = now_tick + 3;
            } else {
                real_vector3d throw_check = { cosf(brain.yaw) * 1.3f, sinf(brain.yaw) * 1.3f, sinf(brain.pitch) * 0.5f + 0.1f };
                if (!bot_ray_solid(my_eye, throw_check, me->unit_index, 0)) {
                    flags |= (1UL << 28); // Flush grenade!
                    brain.grenade_cooldown_tick = now_tick + 70;
                    brain.flushed_last_known = true;
                    tele_event(now_tick, player_absolute_index, "nade", (flush_arc_ok ? 10 : 0) + nade_info.kind, (long)(last_known_dist * 100.0f));
                }
            }
        }
    }

    // Systematized, tag-classified equipment deployment (Bubble Shield, Regenerator, Power Drain, Trip Mine,
    // Radar Jammer, Flare, Grav Lift, Deployable Cover) — evaluated both in and out of direct LOS!
    if (my_unit->unit.equipment_object_index != NONE && !in_vehicle && now_tick >= brain.equip_cooldown_tick) {
        const object_datum *eq_obj = (const object_datum *)object_try_and_get_unsafe_and_verify_type(
            my_unit->unit.equipment_object_index, _object_mask_equipment);
        if (eq_obj) {
            s_bot_equip_info eq_info = bot_classify_equipment(eq_obj->definition_index);
            if (bot_tele_on()) {
                static long eq_logged[32];
                static int eq_logged_count;
                bool eq_seen = false;
                for (int i = 0; i < eq_logged_count && !eq_seen; i++)
                    eq_seen = (eq_logged[i] == eq_obj->definition_index);
                if (!eq_seen && eq_logged_count < 32) {
                    eq_logged[eq_logged_count++] = eq_obj->definition_index;
                    const equipment_definition *ed_log = (const equipment_definition *)tag_get(0, eq_obj->definition_index);
                    unsigned int tmask = 0;
                    if (ed_log) {
                        for (int ti = 0; ti < k_equipment_type_count; ti++)
                            if (ed_log->equipment_types[ti].count > 0) tmask |= (1u << ti);
                    }
                    char line[256];
                    csnzprintf(line, sizeof(line), "botsim EQ def=%ld kind=%d pwr=%d off=%d r=%d td=%d aif=%d tm=%x\n",
                        eq_obj->definition_index & 0xFFFF, eq_info.kind, eq_info.is_powerup ? 1 : 0,
                        eq_info.offensive_throw ? 1 : 0, (int)(eq_info.radius * 100.0f),
                        (int)(eq_info.throw_dist * 100.0f), ed_log ? (int)ed_log->ai_flags : -1, tmask);
                    bot_tele_out(line);
                }
            }
            s_bot_equip_ctx ec;
            memset(&ec, 0, sizeof(ec));
            ec.now_tick = now_tick;
            ec.my_pos = my_pos;
            ec.my_eye = my_eye;
            ec.cur_shield = cur_shield;
            ec.cur_body = cur_body;
            ec.has_enemy = (best_enemy_unit != 0);
            ec.enemy_pos = enemy_pos;
            ec.enemy_dist = best_enemy_dist;
            ec.enemy_shield = foe_shield;
            ec.enemy_in_vehicle = (best_enemy_unit != 0 && best_threat.vehicle != NONE);
            ec.enemy_melee_only = (enemy_wep_use.valid && enemy_wep_use.melee_only);
            ec.enemy_explosive = (enemy_wep_use.valid && enemy_wep_use.explosive);
            ec.enemies_visible = enemies_visible_count;
            ec.enemies_clustered = best_enemy_unit ? enemies_near(enemy_pos, eq_info.radius) : 0;
            ec.dodging_hazard = dodging;
            ec.retreating = retreating;
            ec.recently_hit = (now_tick - brain.last_damage_tick <= 25);
            ec.in_objective_area = task_inside;
            ec.carrying_objective = (carried != 0);
            ec.has_radar_contact = (brain.radar_player != NONE);
            ec.radar_dist = (brain.radar_player != NONE) ? vec_dist_2d(my_pos, brain.radar_pos) : 999.0f;
            ec.has_nav_target = has_nav_target;
            ec.nav_target = nav_target;
            ec.ignore_unit = me->unit_index;

            float eq_yaw = brain.yaw, eq_pitch = brain.pitch;
            bool adjust_aim = false;
            if (bot_eval_equipment_use(eq_info, ec, &eq_yaw, &eq_pitch, &adjust_aim)) {
                if (adjust_aim) {
                    brain.yaw = eq_yaw;
                    brain.pitch = eq_pitch;
                }
                flags |= (1UL << 4);
                brain.equip_cooldown_tick = now_tick + 35;
                tele_event(now_tick, player_absolute_index, "equip", eq_info.kind, (long)(cur_shield * 100.0f));
            }
        }
    }

    // A gun gone dry is answered a reaction time later, not on the tick (mp_bots_reflex.inl).
    bool dry = (needs_reload || primary_empty);
    if (!dry) {
        brain.empty_since_tick = 0;
    } else if (brain.empty_since_tick == 0) {
        brain.empty_since_tick = now_tick;
        brain.empty_ready_tick = now_tick + bot_react_ticks(player_absolute_index, brain.skill_tier, _bot_react_empty,
            0, now_tick);
    }
    const bool dry_seen = (!dry || now_tick >= brain.empty_ready_tick);

    // Reload when mag is empty (or low while out of combat).
    if ((needs_reload || (low_mag && !best_enemy_unit)) && dry_seen && now_tick >= brain.reload_cooldown_tick) {
        button_flags |= (1 << 2); // Tap reload
        flags |= (1UL << 29);
        brain.reload_cooldown_tick = now_tick + 55;
    }

    // Swap to secondary weapon if primary is completely empty (or needs reload mid-close-fight),
    // OR for Halo 3 noob-combo (Plasma Pistol overcharge -> headshot weapon), explosive point-blank safety,
    // or anti-vehicle EMP Plasma Pistol swap!
    bool swap_now = (primary_empty || (needs_reload && best_enemy_unit && best_enemy_dist < 4.5f));
    if (carried)
        swap_now = false; // (changing weapon would drop what it is carrying)
    long swap_rest = 45;
    if (weapon_sense && !swap_now && !carried && other_wslot >= 0 && other_has_shots && !in_vehicle && wep_use.valid && !wep_use.support) {
        bool noob_combo_finish = (wep_use.charge_kind == _bot_charge_release && other_use.headshot_capable && best_enemy_unit &&
            ((now_tick - brain.pp_overcharge_fired_tick >= (bot_reflex_on(player_absolute_index) ? 5 : 2) && now_tick - brain.pp_overcharge_fired_tick <= 25) ||
             foe_shield <= 0.15f));
        bool explosive_too_close = (wep_use.explosive && !other_use.explosive && best_enemy_unit &&
            best_enemy_dist < clampf(wep_use.splash_radius * 1.15f + 0.7f, 2.6f, 5.2f));
        bool anti_veh_emp = (other_use.charge_kind == _bot_charge_release && !wep_use.explosive &&
            wep_use.charge_kind != _bot_charge_auto_fire && best_enemy_unit && best_threat.vehicle != NONE &&
            best_enemy_dist < 14.0f);
        if (noob_combo_finish) {
            swap_now = true;
            swap_rest = 35;
        } else if (explosive_too_close) {
            swap_now = true;
            swap_rest = 45;
        } else if (anti_veh_emp) {
            swap_now = true;
            swap_rest = 60;
        } else if (want_pickup && !brain.pickup_is_equip && carried_count >= 2 && !best_enemy_unit) {
            // About to trade one in for something better: the worse of the two is the one that goes.
            swap_now = (other_value < held_value && vec_dist_2d(my_pos, pickup_pos) < 4.0f);
            swap_rest = 90;
        } else {
            // Whichever of the two does more at this distance: in a fight, how far off the enemy is; between
            // fights, how far off they have been on this map. Changing takes a second of not firing, so in a
            // fight only for a clear gain and not in someone's face.
            float d = best_enemy_unit ? best_enemy_dist : (brain.usual_fight_dist > 0.0f ? brain.usual_fight_dist : 7.0f);
            float mine = bot_weapon_effect(wep_use, d) * wep_use.power;
            float theirs = bot_weapon_effect(other_use, d) * other_use.power;
            swap_now = (theirs > mine * (best_enemy_unit ? 1.6f : 1.25f) &&
                (!best_enemy_unit || best_enemy_dist > 3.0f || mine < 0.1f));
            swap_rest = 90;
        }
    }
    if (swap_now && dry_seen && now_tick >= brain.swap_cooldown_tick) {
        short next_w = (weapon_sense && other_wslot >= 0) ? other_wslot
            : unit_weapon_next_index(me->unit_index, -1, cur_wslot, 1);
        if (next_w >= 0 && next_w != cur_wslot) {
            desired_weapons.weapon_indices[0] = (signed char)next_w;
            desired_weapons.weapon_indices[1] = -1;
            brain.swap_cooldown_tick = now_tick + swap_rest;
            if (swap_rest == 90)
                tele_event(now_tick, player_absolute_index, "swap",
                    (long)((best_enemy_unit ? best_enemy_dist : brain.usual_fight_dist) * 100.0f), other_def_index & 0xFFFF);
        }
    }

    // In a vehicle: get out. Bots do not know how to drive or crew one, and a bot left sitting in a seat does
    // nothing for the rest of the match. (The press is repeated until it is out.)
    if (in_vehicle && (now_tick % 15) == 0)
        button_flags |= (1 << 1);

    // (Without melee sense: a lunge at whoever the bot is fighting, whatever the game made of the distance.)
    if (!melee_sense && (flags & ((1UL << 5) | (1UL << 6))) != 0 && best_enemy_unit_index != NONE &&
        action->action_context.melee_target_unit_index == NONE)
    {
        action->action_context.melee_target_unit_index = best_enemy_unit_index;
    }
    // The action prompt in reach. A person reads it before pressing: nothing is pressed for it until the bot has
    // had a reaction time to take it in (mp_bots_reflex.inl).
    const long prompt_key = (action->action_context.interaction.object_index == NONE) ? NONE
        : (long)((unsigned long)action->action_context.interaction.object_index * 31u +
            (unsigned long)action->action_context.interaction.type * 8u +
            (unsigned long)(action->action_context.interaction.seat_index & 7));
    const bool prompt_seen = bot_prompt_ready(player_absolute_index, brain.skill_tier, brain.prompt, prompt_key,
        action->action_context.interaction.type == 8 ? _bot_react_board : _bot_react_prompt, now_tick);

    // (Only when what the action button would do is take a weapon or deployable equipment: next to a vehicle it would climb in.)
    // (And, trading a weapon in, only once the worse of the two is the one in hand.)
    if (want_pickup && !in_vehicle && action->action_context.interaction.object_index != NONE && prompt_seen &&
        now_tick >= brain.pickup_cooldown_tick)
    {
        int my_side_p = g_obj_players[player_absolute_index & 15].side;
        if (brain.pickup_is_equip) {
            const object_datum *eqo = (const object_datum *)object_try_and_get_unsafe_and_verify_type(
                action->action_context.interaction.object_index, _object_mask_equipment);
            if (!brain.pickup_is_powerup && my_unit->unit.equipment_object_index == NONE && eqo)
            {
                button_flags |= (1 << 1); // Hold Action to pick up deployable equipment
                brain.pickup_cooldown_tick = now_tick + 60;
                bot_control_note_pickup(my_side_p, eqo->relative_position, eqo->definition_index, now_tick);
            }
        } else {
            const object_datum *wpo = (const object_datum *)object_try_and_get_unsafe_and_verify_type(
                action->action_context.interaction.object_index, _object_mask_weapon);
            if ((!weapon_sense || carried_count < 2 || primary_empty || held_value <= other_value) && wpo)
            {
                button_flags |= (1 << 1); // Hold Action to swap/pick up nearby weapon
                brain.pickup_cooldown_tick = now_tick + 60;
                bot_control_note_pickup(my_side_p, wpo->relative_position, wpo->definition_index, now_tick);
            }
        }
    }

    if (bot_tele_on() && task.kind == _bot_task_take && task_dist < 2.5f && (now_tick % 15) == 0)
        tele_event(now_tick, player_absolute_index, "near", (long)action->action_context.interaction.type,
            (long)(task_dist * 100.0f));
    // The flag, the bomb or the ball, within reach: take it (immediate 1-tick re-grab for our own juggled flag!).
    bool juggle_regrab = (now_tick < brain.juggle_regrab_until && task.weight >= 3);
    if (task.kind == _bot_task_take && !in_vehicle && action->action_context.interaction.type == 9 &&
        action->action_context.interaction.object_index == task.object_index &&
        (juggle_regrab || (prompt_seen && now_tick >= brain.pickup_cooldown_tick)))
    {
        button_flags |= (1 << 1);
        brain.pickup_cooldown_tick = now_tick + (juggle_regrab ? 4 : 20);
        if (juggle_regrab)
            brain.juggle_regrab_until = 0;
        tele_event(now_tick, player_absolute_index, "take", task.weight, 0);
    }

    // The seat it came for, within reach: get in. (Types 4 and 5 are seats to get into, 8 one to board.)
    if (task.kind == _bot_task_board && !in_vehicle &&
        (action->action_context.interaction.type == 4 || action->action_context.interaction.type == 5) &&
        action->action_context.interaction.object_index == task.object_index &&
        (int)action->action_context.interaction.seat_index == task.key && prompt_seen &&
        now_tick >= brain.pickup_cooldown_tick)
    {
        button_flags |= (1 << 1);
        brain.pickup_cooldown_tick = now_tick + 10;
    }
    // A vehicle on its roof, within reach: turn it over (a press of the action button, not a hold).
    if (vehicles_on && !in_vehicle && action->action_context.interaction.type == 10 && !best_enemy_unit && prompt_seen &&
        ((now_tick >> 1) & 1) != 0)
    {
        button_flags |= (1 << 0) | (1 << 2);
    }
    // An enemy's vehicle slow enough and close enough to board: board it.
    if (vehicles_on && !in_vehicle && !carried && action->action_context.interaction.type == 8 && prompt_seen &&
        now_tick >= brain.pickup_cooldown_tick)
    {
        button_flags |= (1 << 1);
        brain.pickup_cooldown_tick = now_tick + 10;
        tele_event(now_tick, player_absolute_index, "vboard", 0, 0);
    }

    // Carrying the flag, the bomb or the ball: normally block trigger/grenade drops, EXCEPT when Halo 3
    // Objective Craft intentionally triggers a CTF Flag Juggle or an Oddball Drop-to-Fight!
    if (carried) {
        bool want_drop_carried = false;
        if (!spawn_exit && !in_vehicle && g_game.engine == _game_engine_type_ctf && task.kind == _bot_task_carry) {
            bool juggle_jump = false, juggle_drop = false;
            bool enemy_close_j = (best_enemy_unit != 0 && best_enemy_dist < 14.0f);
            bot_ctf_juggle_tick(brain, player_absolute_index, now_tick, me->unit_index, my_pos, task.pos,
                on_ground, in_vehicle, enemy_close_j, recently_hit, &juggle_jump, &juggle_drop);
            if (juggle_jump) {
                do_jump(_bot_jump_evade, 15);
                if ((flags & (1UL << 1)) == 0)
                    brain.juggle_drop_tick = 0; // jump was rejected by cliff safety: cancel drop!
            }
            if (juggle_drop)
                want_drop_carried = true;
        } else if (!in_vehicle && g_game.engine == _game_engine_type_oddball && best_enemy_unit != 0) {
            int my_side_ob = g_obj_players[player_absolute_index & 15].side;
            bool mate_closer = false;
            for (int mp = 0; mp < 16; mp++) {
                if (mp == player_absolute_index || !g_obj_players[mp].present || !g_obj_players[mp].alive ||
                    g_obj_players[mp].side != my_side_ob)
                    continue;
                if (vec_dist(g_obj_players[mp].pos, enemy_pos) + 1.5f < best_enemy_dist) {
                    mate_closer = true;
                    break;
                }
            }
            if (bot_oddball_should_drop(brain, player_absolute_index, now_tick, my_side_ob, true, best_enemy_dist,
                    (other_wslot >= 0 && other_has_shots), cur_shield, recently_hit, mate_closer))
            {
                want_drop_carried = true;
            }
        }
        if (want_drop_carried) {
            flags &= ~(1UL << 28);
            flags |= (1UL << 18); // triggers player_try_to_drop_weapon cleanly
            primary_trigger = 1.0f;
        } else {
            flags &= ~((1UL << 18) | (1UL << 28));
            if ((flags & (1UL << 6)) == 0)
                primary_trigger = 0.0f;
        }
    }

    if (primary_trigger > 0.0f && best_enemy_unit)
        sense_shot((int)player_absolute_index, (int)(best_enemy_handle & 0xFFFF), now_tick);

    // Clamp bit-packed fields to player_action_encode ranges so bitstream encoding & Theater films stay valid.
    if (desired_weapons.set_identifier < -1) desired_weapons.set_identifier = -1;
    if (desired_weapons.set_identifier > 30) desired_weapons.set_identifier = 30;
    for (int wi = 0; wi < 2; wi++) {
        if (desired_weapons.weapon_indices[wi] < -1) desired_weapons.weapon_indices[wi] = -1;
        if (desired_weapons.weapon_indices[wi] > 6) desired_weapons.weapon_indices[wi] = 6;
    }
    if (desired_grenade < -1) desired_grenade = -1;
    if (desired_grenade > 6) desired_grenade = 6;
    if (desired_zoom < -1) desired_zoom = -1;
    if (desired_zoom > 2) desired_zoom = 2;

    // The game's aim assist on whoever the bot is fighting, as a player aiming there would have it.
    if (best_enemy_unit && reaction_ready && !in_vehicle && !bot_ab_off(player_absolute_index, _bot_ab_aim_assist)) {
        real_euler_angles2d facing;
        facing.yaw = brain.yaw;
        facing.pitch = brain.pitch;
        bot_aim_assist(my_player_index, me, &facing, (short)my_unit->unit.current_zoom_level, best_enemy_unit_index,
            &action->aim_assist_data);
    }
}
