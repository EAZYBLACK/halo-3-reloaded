// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Who is in view, and which of them matters most.
void s_bot_now::look()
{
    // ---- 1. Target Acquisition & Teammate Awareness ----
    team_game = game_engine_has_teams();
    brain.side = team_game ? (int)me->configuration.host.team_index : -1;
    best_enemy_handle = NONE;
    best_enemy_unit_index = NONE;
    best_enemy_unit = 0;
    float best_enemy_score = 1e30f;
    best_enemy_dist = 1e30f;
    const bool using_low_cover = !in_vehicle && now_tick < brain.retreat_until_tick &&
        brain.has_cover && brain.cover_crouch;
    const real_point3d sight_from = using_low_cover ?
        stand_cover_eye(my_eye, my_pos.z, my_unit->unit.crouch_amount) : my_eye;
    // The target the bot already has, if still in view this tick (to hold onto it rather than flit between enemies).
    cur_target_unit_index = NONE;
    cur_target_unit = 0;
    cur_target_dist = 1e30f;
    enemies_visible_count = 0;
    vis_enemy_cnt = 0;
    // Fairly perceived enemy activity area (built strictly from sight, memory, legal radar, shared team sightings,
    // or heard gunfire — NEVER omniscient live positions of unseen enemies!).
    has_enemy_area = false;
    enemy_area_pos = my_pos;
    // The ways an enemy is likeliest to come into view from where the bot stands, by its picture of the match
    // (mp_bots_picture.inl): what its eyes go between while it waits or walks.
    pic_watch_count = 0;
    enemy_area_dist = 1e30f;
    // The motion tracker. Nobody watches theirs all the time: the bot glances at it a few times a second, less
    // often in the middle of a fight, and goes by what it showed then.
    bool radar_always = false;
    float radar_range = bot_ab_off(player_absolute_index, _bot_ab_radar) ? 0.0f : bot_radar_range(me, &radar_always);
    radar_read = (radar_range > 0.0f && now_tick >= brain.radar_next_read_tick);
    if (radar_read && bot_radar_jammed(my_eye)) {
        radar_read = false;
        brain.radar_next_read_tick = now_tick + 15;
    }
    if (!brain.radar_logged) {
        brain.radar_logged = true;
        tele_event(now_tick, player_absolute_index, "rrange", (long)(radar_range * 100.0f), radar_always ? 1 : 0);
    }
    radar_dots = 0;
    radar_best_handle = NONE;
    float radar_best_d2 = 1e30f;
    radar_best_pos = my_pos;

    threat_sense = !bot_ab_off(player_absolute_index, _bot_ab_threat);
    const bool spread_sense = !bot_ab_off(player_absolute_index, _bot_ab_spread);
    // The map as places, and a picture of where the enemy is, to decide by (mp_bots_places.inl, mp_bots_picture.inl).
    places_sense = !bot_ab_off(player_absolute_index, _bot_ab_places) && places_ready();
    my_place = places_sense ? (int)g_pic_player_place[player_absolute_index & 15] : -1;
    // Whoever has just hit the bot, and whether that is someone other than the one it is fighting. (Bots shot from
    // the side while busy with someone else used to carry on as if nothing had happened, and die of it.)
    answer_sense = !bot_ab_off(player_absolute_index, _bot_ab_break);
    hitter_abs = (answer_sense && brain.last_attacker_abs != NONE && now_tick - brain.last_damage_tick <= 45)
        ? brain.last_attacker_abs : NONE;
    hit_by_other = (hitter_abs != NONE && brain.target_player_index != NONE &&
        hitter_abs != (brain.target_player_index & 0xFFFF));
    hitter_in_view = false;
    s_bot_threat big;
    memset(&best_threat, 0, sizeof(best_threat));
    memset(&cur_target_threat, 0, sizeof(cur_target_threat));
    memset(&big, 0, sizeof(big));
    big.vehicle = NONE;
    real_point3d big_pos = my_pos;
    float big_dist = 0.0f;

    test_journey = sim_journey_enabled();
    movement_only = test_journey && !g_sim_journey.combat;
    c_data_iterator<player_datum> pit;
    pit.begin(players);
    while (!movement_only && pit.next()) {
        player_datum *other = pit.get_datum();
        long other_handle = pit.get_index();
        if (!other || other == me || (other->flags & 2) != 0)
            continue;
        // (By what the bot knows of him: whoever has just gone down is still there for it.)
        const s_obj_player &foe = g_obj_players[other_handle & 15];
        const long foe_unit = (foe.present && foe.alive) ? foe.unit : NONE;
        if (foe_unit == NONE)
            continue;
        unit_datum *eu = (unit_datum *)object_try_and_get_unsafe_and_verify_type(foe_unit, _object_mask_unit);
        if (!eu)
            continue;

        real_point3d epos = eu->object.relative_position;
        if (eu->object.parent_object_index != NONE)
            object_get_origin(foe_unit, &epos); // (riding in something)
        float dist = vec_dist(my_pos, epos);

        if (foe.side == g_obj_players[player_absolute_index & 15].side)
            continue; // a teammate's fight is heard like any other (the action spots below)
        // What the motion tracker shows of them, on the ticks the bot glances at it.
        real_point3d dot = epos;
        bool on_tracker = (radar_read && bot_radar_shows(foe_unit, my_pos, radar_range, radar_always, &dot));

        // Seeing them: near enough, in front of the bot, and nothing in between.
        bool in_view = false;
        do {
            // ~115m max visual acquisition. (Someone in a vehicle is made out from about twice as far, and so is
            // whoever has just shot the bot: it knows where to look.)
            float sight = (threat_sense && !in_vehicle && eu->object.parent_object_index != NONE) ? 75.0f : 38.0f;
            if (threat_sense && (other_handle & 0xFFFF) == brain.last_attacker_abs && now_tick - brain.last_damage_tick <= 90 &&
                sight < 65.0f)
            {
                sight = 65.0f;
            }
            if (dist > sight)
                break;
            // Respect active camouflage beyond close range unless they're firing.
            bool cloaked = (eu->unit.unit_flags & (1UL << _unit_active_camouflaged_bit)) != 0;
            if (cloaked && dist > 3.5f && eu->unit.primary_trigger < 0.1f)
                break;
            // About 165 degrees of view. The one exception is whoever the bot is fighting at close quarters: when
            // they jump over it or run round its back it knows where they went and follows them round.
            float to_yaw = wrap_yaw(atan2f(epos.y - my_pos.y, epos.x - my_pos.x));
            float yaw_err = fabsf(angle_diff(brain.yaw, to_yaw));
            bool keeps_track = (dist <= 6.2f && (other_handle == brain.target_player_index ||
                (other_handle == brain.recent_target_player_index && now_tick - brain.target_lost_tick <= 30)));
            // (And whoever has just hit it: the screen shows which way that came from, and a moment later a player
            // has turned his head that way. The turn itself still takes the time it takes.)
            bool knows_where = (hitter_abs != NONE && (other_handle & 0xFFFF) == hitter_abs &&
                now_tick >= brain.hurt_react_tick + 6);
            if (!keeps_track && !knows_where && yaw_err > 1.45f)
                break;
            real_point3d e_chest = epos;
            e_chest.z += 0.44f;
            // (What they are riding in does not hide them.)
            long e_ignore = (eu->object.parent_object_index != NONE)
                ? object_get_ultimate_parent(foe_unit) : foe_unit;
            if (!bot_has_los(sight_from, e_chest, me->unit_index, e_ignore))
                break;
            in_view = true;
        } while (0);
        // In view is not yet seen, and out of view is not yet missed (mp_bots_senses.inl).
        real_point3d seen_at = epos;
        const int sensed = sense_see((int)player_absolute_index, (int)(other_handle & 0xFFFF), foe_unit, in_view,
            now_tick, &seen_at);
        in_view = (sensed != _sense_unseen);
        if (sensed == _sense_supposed) {
            epos = seen_at;
            dist = vec_dist(my_pos, epos);
        }
        if (!in_view) {
            // Not seen, but a dot on the tracker: the nearest such is the one the bot minds (and it keeps to the
            // dot it is already minding unless another is a good deal nearer).
            bool given_up_on = (now_tick < brain.radar_ignore_until_tick &&
                (other_handle == brain.radar_ignore_player ||
                    (dot.x - brain.radar_ignore_pos.x) * (dot.x - brain.radar_ignore_pos.x) +
                    (dot.y - brain.radar_ignore_pos.y) * (dot.y - brain.radar_ignore_pos.y) < 5.0f * 5.0f));
            if (on_tracker && !given_up_on) {
                radar_dots++;
                float d2 = (dot.x - my_pos.x) * (dot.x - my_pos.x) + (dot.y - my_pos.y) * (dot.y - my_pos.y);
                float rank = (other_handle == brain.radar_player) ? d2 * 0.6f : d2;
                if (rank < radar_best_d2) {
                    radar_best_d2 = rank;
                    radar_best_handle = other_handle;
                    radar_best_pos = dot;
                }
            }
            continue;
        }

        // Who to shoot at, lower score first. The enemy already being fought counts for a good deal more than a
        // new face, more so when their shield is nearly gone, so a bot finishes what it started instead of turning
        // to each one who shows.
        if (hitter_abs != NONE && (other_handle & 0xFFFF) == hitter_abs)
            hitter_in_view = true;
        if ((other_handle & 0xFFFF) == brain.hurt_by)
            brain.hurt_by = NONE; // (there he is)
        float score = dist;
        bool is_current = (other_handle == brain.target_player_index);
        bool weak = (foe.shield <= 0.30f);
        // What it sees, its side knows (mp_bots_plan.inl), and it goes into its own picture (mp_bots_picture.inl).
        if (sensed == _sense_seen)
            plan_note_sighting(g_obj_players[player_absolute_index & 15].side, (int)(other_handle & 0xFFFF), epos, now_tick, weak);
        if (sensed == _sense_seen && !bot_ab_off(player_absolute_index, _bot_ab_places))
            picture_note((int)(player_absolute_index & 15), (int)(other_handle & 0xFFFF), epos, now_tick, _pic_seen);
        s_bot_threat th;
        memset(&th, 0, sizeof(th));
        if (threat_sense) {
            // Sized up (mp_bots_threat.inl): what he can do to the bot, what stopping him is worth, and what the bot
            // can do to him. Riding a vehicle's gun, what the bot can do is the gun's business, not its rifle's.
            bot_assess_threat(now_tick, brain, my_pos, wep_use, primary_empty, other_handle, foe_unit, eu, epos,
                dist, weak, &th);
            if (!spread_sense)
                th.attention = bot_threat_attention(th.danger, th.value, th.chance, dist, false);
            if (in_vehicle) {
                th.chance = (dist < 45.0f ? 0.9f : 0.4f) * (th.kind == _threat_heavy ? 0.7f : 1.0f);
                th.attention = bot_threat_attention(th.danger, th.value, th.chance, dist, spread_sense);
            } else if (th.vehicle != NONE && th.danger > big.danger &&
                       (th.kind == _threat_light ? th.chance < 0.08f : th.chance < 0.2f)) {
                // (A Warthog or a Ghost has a driver who can be shot: only one the bot can do nothing at all to
                // counts. A tank or an aircraft is another matter.)
                // A vehicle it can do next to nothing to: the worst of those is the one to mind (see below).
                big = th;
                big_pos = epos;
                big_dist = dist;
            }
            // Seen a long way off and nothing to be done about him from here: minded, not shot at.
            if (dist > 38.0f && th.chance < 0.25f)
                continue;
            // What fighting him does for winning (mp_bots_game.inl): in a game won some other way than by killing,
            // the one on the objective or in the way to it comes before an easy kill off to the side.
            bool hurting_me = ((other_handle & 0xFFFF) == brain.last_attacker_abs && now_tick - brain.last_damage_tick <= 90);
            th.relevance = game_enemy_relevance(brain, my_pos, (int)(other_handle & 0xFFFF), epos, dist, hurting_me, th.value);
            th.attention *= 0.3f + 0.7f * th.relevance;
            // Two on one is how a side wins its fights. A third and a fourth on the same man is a crowd, and leaves
            // the rest of his side a free hand: someone two of the side are already shooting at counts for less as
            // a new target, unless he is nearly down, carrying something, or the one hitting this bot. (The target
            // in hand is kept: this is about who to turn to, not about leaving a fight half-way.)
            if (spread_sense && !is_current && !weak && !hurting_me && th.value < 1.5f) {
                int on_him = plan_mates_shooting((int)(player_absolute_index & 15),
                    g_obj_players[player_absolute_index & 15].side, (int)(other_handle & 0xFFFF), now_tick);
                if (on_him >= 2)
                    th.attention *= (on_him >= 3) ? 0.6f : 0.75f;
            }
            // (Holding on to the one in hand is for finishing what was started. When someone else is hitting the bot
            // and the one in hand is neither nearly down nor even looking its way, there is nothing to hold on for:
            // the two are weighed as they stand, and the one doing the hitting usually wins.)
            float hold = !is_current ? 1.0f : weak ? 2.2f : (hit_by_other && th.facing <= 0.85f) ? 1.0f : 1.6f;
            score = 10.0f / (th.attention * hold + 0.01f);
        } else {
            // (The old way: the nearest.)
            if (is_current)
                score *= weak ? 0.28f : 0.45f;
            else if (weak)
                score *= 0.80f;
            if ((other_handle & 0xFFFF) == brain.last_attacker_abs && now_tick - brain.last_damage_tick <= 60)
                score *= 0.75f;
            if (brain.task.kind == _bot_task_hunt && (other_handle & 0xFFFF) == brain.task.player_abs)
                score *= 0.55f;
        }
        enemies_visible_count++;
        if (vis_enemy_cnt < 3)
            vis_enemy_pos[vis_enemy_cnt++] = epos;
        if (is_current) {
            cur_target_unit_index = foe_unit;
            cur_target_unit = eu;
            cur_target_dist = dist;
            cur_target_threat = th;
        }
        if (score < best_enemy_score) {
            best_enemy_score = score;
            best_enemy_handle = other_handle;
            best_enemy_unit_index = foe_unit;
            best_enemy_unit = eu;
            best_enemy_dist = dist;
            best_threat = th;
        }
    }
    // Hit by somebody it cannot see: kept in mind, and once the bot has taken it in, part of its picture of the match
    // like anything else it has heard or been told (mp_bots_hurt.inl).
    if (took_damage && hurt_sense && brain.last_attacker_abs != NONE && !hitter_in_view) {
        if (brain.hurt_by != brain.last_attacker_abs || now_tick - brain.hurt_by_tick > 20)
            brain.hurt_untold = true;
        brain.hurt_by = brain.last_attacker_abs;
        brain.hurt_by_tick = now_tick;
    }
    if (brain.hurt_by != NONE && (now_tick - brain.hurt_by_tick > k_hurt_memory || !plan_player_alive((int)brain.hurt_by)))
        brain.hurt_by = NONE;
    if (brain.hurt_by == NONE) {
        brain.hurt_untold = false;
    } else if (brain.hurt_untold && now_tick >= brain.hurt_react_tick) {
        brain.hurt_untold = false;
        const s_pic_know &known = g_pic_know[player_absolute_index & 15][brain.hurt_by & 15];
        const bool knows_better = (known.tick > 0 && now_tick - known.tick <= (known.how <= _pic_told ? 60 : 20));
        if (!knows_better && !bot_ab_off(player_absolute_index, _bot_ab_places))
            picture_note((int)(player_absolute_index & 15), (int)(brain.hurt_by & 15), brain.hurt_pos, now_tick, _pic_heard);
        tele_event(now_tick, player_absolute_index, "hurtfrom", (long)(vec_dist_2d(my_pos, brain.hurt_pos) * 100.0f),
            knows_better ? 1 : 0);
    }
    hurt_watch = (brain.hurt_by != NONE && now_tick >= brain.hurt_react_tick);
    // An enemy vehicle in view that the bot can do little to: kept in mind for a second after it was last seen.
    if (big.vehicle != NONE) {
        brain.big_tick = now_tick;
        brain.big_vehicle = big.vehicle;
        brain.big_kind = big.kind;
        brain.big_danger = big.danger;
        brain.big_speed = big.vehicle_speed;
        brain.big_dist = big_dist;
        brain.big_pos = big_pos;
    }
}
