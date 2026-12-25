// ---- Map Control Economy & Teamplay: Power-Item Timers, Regrouping, Lane Spreading & Anchor Spacing ----
// (Included by mp_bots.cpp inside its anonymous namespace; not compiled on its own.)
//
// Gives bots true Halo 3 map-control awareness and team coordination, 100% fairly & tag-driven:
//   1. Power-Item Spawn Pads & Fair Respawn Timers:
//      Discovers high-value power weapon, powerup (Overshield/Camo), and strong equipment pads from the
//      map variant (`c_map_variant`) and round-start placements. Never reads hidden engine countdowns
//      (`reuse_timeout`); each side fairly observes pads within LOS/proximity, learns respawn intervals
//      from observed pickups/respawns, and rotates/contests pads up to ~12s before respawn.
//   2. Anti-Trickle Regrouping:
//      When a bot spawns or starts an attack push alone with zero teammates ahead and respawning/trailing
//      teammates 6..20 wu behind, it stages briefly (<= 3.5s) so 2-3 teammates hit the fight/objective
//      together instead of feeding 1v4.
//   3. Wide Left / Mid / Right Lane Spreading:
//      Assigns attacking teammates distinct lateral lanes (even on flat coverless courts like Grifball)
//      via snapped intermediate nav waypoints so teams fan out into a 3-lane front instead of conga-lining.
//   4. Defensive Line / Spawn-Anchor Spacing:
//      Spreads guards into distinct angular sectors around defended objectives and respects live positions
//      of human and bot teammates alike.

#define BOT_MAX_POWER_PADS 40
#define BOT_CONTROL_SIDES  18

enum e_bot_pad_kind {
    _bot_pad_none = 0,
    _bot_pad_weapon = 1,
    _bot_pad_powerup = 2,
    _bot_pad_equip = 3,
};

struct s_bot_pad_side_mem {
    bool known_empty;       // this side observed the pad empty (or picked it up)
    long empty_since_tick;  // when the side first saw it empty
    long next_spawn_tick;   // side's fair estimate of respawn tick (0 = assumed available)
    long learned_interval;  // observed respawn interval in ticks (0 = use nominal)
    long last_seen_present; // last tick a player on this side saw the item on the pad
};

struct s_bot_power_pad {
    bool valid;
    int kind;               // e_bot_pad_kind
    long def_index;         // weapon or equipment definition tag index
    real_point3d pos;       // pad location
    short nav_node;         // nearest nav waypoint (-1 unknown)
    float value;            // 0.70..1.60 strategic worth
    long nominal_interval;  // ticks: from map_variant spawn_rate or Halo 3 class default
    s_bot_pad_side_mem side[BOT_CONTROL_SIDES];
};

static s_bot_power_pad g_pads[BOT_MAX_POWER_PADS];
static int g_pad_count = 0;
static long g_pad_round_tick = -1;
static long g_pad_last_tick = -1;
static bool g_pad_logged = false;

static int bot_control_side_slot(int side)
{
    if (side >= 0 && side < 16)
        return side;
    if (side == 100 || side == 101)
        return 16 + (side - 100);
    return -1;
}

// Classify whether a tag definition is a strategic power weapon, powerup, or strong deployable equipment.
static bool bot_classify_power_pad(long def_index, unsigned char spawn_rate_sec, int *out_kind,
    float *out_value, long *out_interval_ticks)
{
    if (def_index == NONE)
        return false;
    const _object_definition *od = (const _object_definition *)tag_get(0, def_index);
    if (!od)
        return false;

    if (od->type == _object_type_weapon) {
        const weapon_definition *wd = (const weapon_definition *)od;
        if (wd->multiplayer_weapon_type != 0)
            return false; // objective items (flag/bomb/ball) are handled by objective tasks
        bool melee_only = wd->m_flags.test(_weapon_definition_melee_only);
        s_bot_weapon_use use;
        if (!bot_weapon_use(def_index, melee_only, &use) || !use.valid || use.support)
            return false;
        float val = bot_weapon_value(use);
        float strat_val = 0.0f;
        long def_sec = 120;
        if (use.charge_kind == _bot_charge_auto_fire) {
            strat_val = 1.55f; // Spartan Laser
            def_sec = 150;
        } else if (use.explosive && use.splash_radius >= 1.5f) {
            strat_val = 1.55f; // Rocket Launcher / Fuel Rod
            def_sec = 150;
        } else if (use.headshot_through_shields) {
            strat_val = 1.50f; // Sniper Rifle / Beam Rifle
            def_sec = 150;
        } else if (use.melee_only && (use.melee_class == _bot_melee_sword || use.melee_class == _bot_melee_hammer)) {
            strat_val = 1.32f; // Energy Sword / Gravity Hammer
            def_sec = 120;
        } else if (use.explosive) {
            strat_val = 1.05f; // Brute Shot
            def_sec = 90;
        } else if (val >= 0.68f) {
            strat_val = clampf(val + 0.25f, 0.90f, 1.20f); // Shotgun, Mauler-class high-power weapons
            def_sec = 120;
        } else {
            return false; // ordinary rifle/pistol/SMG: handled by local opportunistic pickups
        }
        *out_kind = _bot_pad_weapon;
        *out_value = strat_val;
        *out_interval_ticks = (spawn_rate_sec > 0) ? ((long)spawn_rate_sec * 30L) : (def_sec * 30L);
        return true;
    }

    if (od->type == _object_type_equipment) {
        s_bot_equip_info ei = bot_classify_equipment(def_index);
        if (!ei.valid || ei.is_grenade)
            return false;
        if (ei.is_powerup) {
            *out_kind = _bot_pad_powerup;
            *out_value = (ei.kind == _bot_equip_powerup_os) ? 1.55f
                : ((ei.kind == _bot_equip_powerup_camo) ? 1.45f : 1.30f);
            *out_interval_ticks = (spawn_rate_sec > 0) ? ((long)spawn_rate_sec * 30L) : (120L * 30L);
            return true;
        }
        if (ei.kind == _bot_equip_bubble_shield || ei.kind == _bot_equip_regenerator ||
            ei.kind == _bot_equip_power_drain)
        {
            *out_kind = _bot_pad_equip;
            *out_value = ei.pickup_value; // 0.85..0.92
            *out_interval_ticks = (spawn_rate_sec > 0) ? ((long)spawn_rate_sec * 30L) : (60L * 30L);
            return true;
        }
    }
    return false;
}

static void bot_control_add_pad(long def_index, const real_point3d &pos, int kind, float value, long interval_ticks)
{
    if (g_pad_count >= BOT_MAX_POWER_PADS)
        return;
    // Deduplicate nearby identical pads (e.g. map_variant + initial ground scan).
    for (int i = 0; i < g_pad_count; i++) {
        if (g_pads[i].def_index == def_index && vec_dist(g_pads[i].pos, pos) < 2.8f)
            return;
    }
    s_bot_power_pad &pad = g_pads[g_pad_count++];
    memset(&pad, 0, sizeof(pad));
    pad.valid = true;
    pad.kind = kind;
    pad.def_index = def_index;
    pad.pos = pos;
    pad.nav_node = (short)((g_nav.count > 0) ? nav_find_nearest(pos) : -1);
    pad.value = value;
    pad.nominal_interval = clampf((float)interval_ticks, 900.0f, 9000.0f) > 0.0f ? interval_ticks : 3600L;
    if (pad.nominal_interval < 600L)
        pad.nominal_interval = 600L;
    if (pad.nominal_interval > 9000L)
        pad.nominal_interval = 9000L;
}

static void bot_control_discover_pads(long now_tick)
{
    s_game_engine_globals *ge = game_engine_globals;
    if (ge) {
        const c_map_variant *mv = &ge->runtime_map_variant;
        int n_obj = mv->m_number_of_variant_objects;
        if (n_obj > 640) n_obj = 640;
        int n_q = mv->m_number_of_placeable_object_quotas;
        if (n_q > 256) n_q = 256;
        for (int i = 0; i < n_obj; i++) {
            const s_variant_object_datum &o = mv->m_variant_objects[i];
            if (!o.flags.test(_variant_object_placement_occupied_slot_bit) ||
                o.flags.test(_variant_object_placement_scenario_object_removed_bit))
                continue;
            if (o.definition_index < 0 || o.definition_index >= n_q)
                continue;
            long def = mv->quotas[o.definition_index].object_definition_index;
            int kind = _bot_pad_none;
            float val = 0.0f;
            long interval = 3600L;
            if (bot_classify_power_pad(def, o.multiplayer_game_object_properties.spawn_time_in_seconds, &kind, &val, &interval))
                bot_control_add_pad(def, o.position, kind, val, interval);
        }
    }

    // Supplement with live unparented ground items at round start (catches scenario-placed items not in quotas).
    if (now_tick - g_world.round_start_tick < 120) {
        s_data_array *objs = tls_object_header_data();
        if (objs && objs->data) {
            long limit = objs->first_unallocated;
            if (limit > 2048) limit = 2048;
            for (long i = 0; i < limit; i++) {
                const s_object_header *hdr = (const s_object_header *)((const unsigned char *)objs->data + i * objs->size);
                if (!hdr || hdr->identifier == 0 || !hdr->datum)
                    continue;
                if (hdr->object_type != _object_type_weapon && hdr->object_type != _object_type_equipment)
                    continue;
                const object_datum *obj = (const object_datum *)hdr->datum;
                if (obj->parent_object_index != NONE)
                    continue;
                int kind = _bot_pad_none;
                float val = 0.0f;
                long interval = 3600L;
                if (bot_classify_power_pad(obj->definition_index, 0, &kind, &val, &interval))
                    bot_control_add_pad(obj->definition_index, obj->relative_position, kind, val, interval);
            }
        }
    }

    if (bot_tele_on() && !g_pad_logged && g_pad_count > 0) {
        g_pad_logged = true;
        for (int i = 0; i < g_pad_count; i++) {
            const s_bot_power_pad &p = g_pads[i];
            char line[224];
            csnzprintf(line, sizeof(line), "botsim PAD idx=%d kind=%d def=%ld val=%d int=%ld x=%ld y=%ld z=%ld\n",
                i, p.kind, p.def_index & 0xFFFF, (int)(p.value * 100.0f), p.nominal_interval / 30L,
                (long)(p.pos.x * 100.0f), (long)(p.pos.y * 100.0f), (long)(p.pos.z * 100.0f));
            bot_tele_out(line);
        }
    }
}

// Check if a live unparented item matching `pad` is currently sitting at the pad.
static bool bot_pad_item_present(const s_bot_power_pad &pad)
{
    s_data_array *objs = tls_object_header_data();
    if (!objs || !objs->data)
        return false;
    long limit = objs->first_unallocated;
    if (limit > 2048) limit = 2048;
    for (long i = 0; i < limit; i++) {
        const s_object_header *hdr = (const s_object_header *)((const unsigned char *)objs->data + i * objs->size);
        if (!hdr || hdr->identifier == 0 || !hdr->datum)
            continue;
        if (pad.kind == _bot_pad_weapon && hdr->object_type != _object_type_weapon)
            continue;
        if (pad.kind != _bot_pad_weapon && hdr->object_type != _object_type_equipment)
            continue;
        const object_datum *obj = (const object_datum *)hdr->datum;
        if (obj->parent_object_index != NONE || obj->definition_index != pad.def_index)
            continue;
        if (vec_dist(obj->relative_position, pad.pos) > 2.4f)
            continue;
        if (pad.kind == _bot_pad_weapon) {
            if (!bot_weapon_has_shots((const weapon_datum *)obj))
                continue;
        } else {
            const equipment_datum *eq = (const equipment_datum *)obj;
            if (eq->last_use_time != -1 || eq->charges_used > 0)
                continue;
        }
        return true;
    }
    return false;
}

// Shared 2 Hz update: discover pads on round start, refresh nav nodes, and update fair per-side observations.
static void bot_control_tick(long now_tick)
{
    if (now_tick < g_pad_last_tick || g_world.round_start_tick != g_pad_round_tick) {
        memset(g_pads, 0, sizeof(g_pads));
        g_pad_count = 0;
        g_pad_round_tick = g_world.round_start_tick;
        g_pad_last_tick = -1;
        g_pad_logged = false;
    }
    if (g_pad_last_tick >= 0 && now_tick - g_pad_last_tick < 15)
        return;
    g_pad_last_tick = now_tick;

    if (g_pad_count == 0 || now_tick - g_world.round_start_tick < 120)
        bot_control_discover_pads(now_tick);

    for (int pi = 0; pi < g_pad_count; pi++) {
        s_bot_power_pad &pad = g_pads[pi];
        if (!pad.valid)
            continue;
        if (pad.nav_node < 0 && g_nav.count > 0)
            pad.nav_node = (short)nav_find_nearest(pad.pos);

        // Fairly check which sides have a live player within 16 wu and clear static LOS to this pad.
        bool side_sees[BOT_CONTROL_SIDES];
        memset(side_sees, 0, sizeof(side_sees));
        bool any_observer = false;
        for (int p = 0; p < 16; p++) {
            const s_obj_player &pl = g_obj_players[p];
            if (!pl.present || !pl.alive)
                continue;
            int s = bot_control_side_slot(pl.side);
            if (s < 0 || side_sees[s])
                continue;
            float d = vec_dist(pl.pos, pad.pos);
            if (d > 16.5f)
                continue;
            real_point3d eye = { pl.pos.x, pl.pos.y, pl.pos.z + 0.55f };
            real_vector3d to = { pad.pos.x - eye.x, pad.pos.y - eye.y, (pad.pos.z + 0.35f) - eye.z };
            if (d < 3.0f || !bot_ray_static(eye, to, 0)) {
                side_sees[s] = true;
                any_observer = true;
            }
        }
        if (!any_observer)
            continue;

        bool present = bot_pad_item_present(pad);
        for (int s = 0; s < BOT_CONTROL_SIDES; s++) {
            if (!side_sees[s])
                continue;
            s_bot_pad_side_mem &mem = pad.side[s];
            long interval = (mem.learned_interval > 0) ? mem.learned_interval : pad.nominal_interval;
            if (present) {
                if (mem.known_empty && mem.empty_since_tick > 0 && now_tick > mem.empty_since_tick + 300) {
                    long obs = now_tick - mem.empty_since_tick;
                    if (obs >= 900 && obs <= 7200)
                        mem.learned_interval = obs;
                }
                mem.known_empty = false;
                mem.next_spawn_tick = 0;
                mem.last_seen_present = now_tick;
            } else {
                if (!mem.known_empty) {
                    // Just noticed empty: exact timer if we saw it present moments ago (we/ally took it),
                    // otherwise conservative 65% remaining estimate (taken earlier by unseen enemy).
                    bool fresh_take = (mem.last_seen_present > 0 && now_tick - mem.last_seen_present <= 180);
                    mem.known_empty = true;
                    mem.empty_since_tick = now_tick;
                    mem.next_spawn_tick = now_tick + (fresh_take ? interval : (interval * 65L) / 100L);
                } else if (mem.next_spawn_tick > 0 && now_tick > mem.next_spawn_tick + 90) {
                    // We rotated on timer and it's still not there: push estimate forward one partial cycle.
                    mem.empty_since_tick = now_tick;
                    mem.next_spawn_tick = now_tick + (interval * 50L) / 100L;
                }
            }
        }
    }
}

// Called when a bot picks up a weapon/powerup near a pad so its side starts an exact respawn timer.
static void bot_control_note_pickup(int side, const real_point3d &pos, long def_index, long now_tick)
{
    int s = bot_control_side_slot(side);
    if (s < 0)
        return;
    for (int pi = 0; pi < g_pad_count; pi++) {
        s_bot_power_pad &pad = g_pads[pi];
        if (!pad.valid || vec_dist(pad.pos, pos) > 3.2f)
            continue;
        if (def_index != NONE && pad.def_index != def_index)
            continue;
        s_bot_pad_side_mem &mem = pad.side[s];
        long interval = (mem.learned_interval > 0) ? mem.learned_interval : pad.nominal_interval;
        mem.known_empty = true;
        mem.empty_since_tick = now_tick;
        mem.next_spawn_tick = now_tick + interval;
        break;
    }
}

// Pick the highest-value power weapon / powerup / equipment pad worth rotating to right now (up or spawning
// within 12s). Returns pad index >= 0 and fills *out_score & *out_pos, or -1 if none worth contesting.
static int bot_control_best_pad(int self_abs, int side, const real_point3d &my_pos, long now_tick,
    long primary_def, long other_def, float held_value, float other_value, bool has_equipment,
    bool objective_first, float *out_score, real_point3d *out_pos, int *out_node)
{
    if (g_pad_count <= 0)
        return -1;
    int s = bot_control_side_slot(side);
    int best_idx = -1;
    float best_score = 0.0f;
    bool opening = (now_tick - g_world.round_start_tick < 480); // first 16s opening breakout

    // Team-wide cap on simultaneous `_plan_control` runners so at least half the squad stays on lanes,
    // high-ground holds, and teammate fight support (max 2 normally, up to 3 on opening breakout).
    if (game_engine_has_teams()) {
        int team_ctrl = 0;
        for (int b = 0; b < 16; b++) {
            if (b == self_abs || !g_brains[b].alive || g_obj_players[b].side != side)
                continue;
            if (g_brains[b].control_pad_idx >= 0)
                team_ctrl++;
        }
        int team_cap = opening ? 3 : 2;
        if (team_ctrl >= team_cap)
            return -1;
    }

    for (int pi = 0; pi < g_pad_count; pi++) {
        const s_bot_power_pad &pad = g_pads[pi];
        if (!pad.valid)
            continue;
        // Skip if unreachable from nav graph.
        if (pad.nav_node < 0 || pad.nav_node >= g_nav.count ||
            vec_dist(pad.pos, g_nav.nodes[pad.nav_node].pos) > 5.0f)
            continue;
        // Skip if bot already carries this exact weapon, or already holds equipment for an equip pad.
        if (pad.kind == _bot_pad_weapon) {
            if (pad.def_index == primary_def || pad.def_index == other_def)
                continue;
            // If bot already has two top-tier weapons, leave power pads for teammates!
            if (held_value >= pad.value * 0.85f && other_value >= pad.value * 0.75f)
                continue;
        } else if (pad.kind == _bot_pad_equip && has_equipment) {
            continue;
        }

        // Check fair per-side timer: up now, or spawning within 12 seconds (360 ticks)!
        long time_until = 0;
        bool known_empty = false;
        if (s >= 0) {
            const s_bot_pad_side_mem &mem = pad.side[s];
            known_empty = mem.known_empty;
            if (known_empty) {
                time_until = mem.next_spawn_tick - now_tick;
                if (time_until > 360)
                    continue; // > 12s away: don't rotate yet
                if (time_until < 0)
                    time_until = 0;
            }
        }

        float d2d = vec_dist_2d(my_pos, pad.pos);
        float dz = fabsf(pad.pos.z - my_pos.z);
        float eff_d = d2d + dz * 1.35f;
        float max_d = (pad.value >= 1.30f) ? (objective_first ? 24.0f : 42.0f)
                                           : (objective_first ? 12.0f : 20.0f);
        if (eff_d > max_d)
            continue;

        // Deduplicate teammates heading to the same pad (bots and humans alike): 1 grabber for normal pads, up to 2 for top-tier contested pads.
        int mates_on = 0;
        bool closer_mate = false;
        for (int b = 0; b < 16; b++) {
            if (b == self_abs || !g_obj_players[b].present || !g_obj_players[b].alive || g_obj_players[b].side != side)
                continue;
            bool heading_there = (g_brains[b].alive && g_brains[b].control_pad_idx == pi);
            float md = vec_dist(g_obj_players[b].pos, pad.pos);
            if (heading_there || md < 3.5f) {
                mates_on++;
                if (md + 2.0f < eff_d)
                    closer_mate = true;
            }
        }
        int cap = (pad.value >= 1.35f) ? 2 : 1;
        if (mates_on >= cap)
            continue;

        // Pre-spawn arrival timing: ideal to arrive 0..6s before spawn, never stand waiting > 10s.
        float eta_ticks = (eff_d / 2.1f) * 30.0f;
        if (known_empty && time_until > (long)eta_ticks + 240)
            continue;

        // Calibrated to compete fairly with _plan_support (1.2..2.5), _plan_push (1.0..1.4), and vantage holds (1.9):
        // top-tier Sniper/Rocket/Laser/OS/Camo score ~2.1 (+0.65 opening, +0.35 pre-spawn), while mid-tier/equip pads
        // only pull nearby roamers and leave positional anchors holding their high ground.
        float score = 0.65f + pad.value * 0.95f;
        if (opening && !known_empty && pad.value >= 1.25f)
            score += 0.65f; // opening breakout sprint for Rockets/Sniper/Laser/OS/Camo/Sword!
        if (known_empty && time_until <= (long)eta_ticks + 150)
            score += 0.35f; // timed pre-spawn rotation!
        if (pad.value < 1.25f && self_abs >= 0 && self_abs < 16)
            score -= 0.35f * g_brains[self_abs].positional;
        if (mates_on > 0)
            score -= closer_mate ? 0.90f : 0.45f;
        score -= eff_d * 0.035f;
        if (objective_first)
            score -= 0.40f;

        if (score > best_score) {
            best_score = score;
            best_idx = pi;
        }
    }

    if (best_idx >= 0) {
        if (out_score) *out_score = best_score;
        if (out_pos) *out_pos = g_pads[best_idx].pos;
        if (out_node) *out_node = g_pads[best_idx].nav_node;
    }
    return best_idx;
}

// ============================================================================
// 2. Anti-Trickle Regrouping (Stop 1v4 Solo Feeding)
// ============================================================================

// Returns true when this bot should briefly stage/regroup (2..3.5s) for a nearby trailing teammate instead of
// running solo into the enemy side. Sets *out_stage_pos to a safe offset staging spot.
static bool bot_should_regroup(int self_abs, int side, long now_tick, s_bot_brain &brain,
    const real_point3d &my_pos, const real_point3d &push_goal, bool urgent_obj, bool has_enemy,
    bool carrying, real_point3d *out_stage_pos)
{
    if (!game_engine_has_teams() || has_enemy || carrying || urgent_obj) {
        brain.regroup_until_tick = 0;
        return false;
    }
    float dist_to_goal = vec_dist_2d(my_pos, push_goal);
    // Already close to the fight/objective: push in!
    if (dist_to_goal < 11.0f) {
        brain.regroup_until_tick = 0;
        return false;
    }

    int mates_ahead = 0;
    int mates_beside = 0;
    int mates_trailing = 0;
    float gx = push_goal.x - my_pos.x, gy = push_goal.y - my_pos.y;
    float gl = sqrtf(gx * gx + gy * gy);
    if (gl < 1.0f)
        return false;
    gx /= gl;
    gy /= gl;

    for (int p = 0; p < 16; p++) {
        const s_obj_player &o = g_obj_players[p];
        if (p == self_abs || !o.present || !o.alive || o.side != side)
            continue;
        float d_me = vec_dist_2d(my_pos, o.pos);
        float d_goal = vec_dist_2d(o.pos, push_goal);
        if (d_goal + 2.5f < dist_to_goal) {
            mates_ahead++;
        } else if (d_me <= 8.5f && fabsf(o.pos.z - my_pos.z) < 2.5f) {
            mates_beside++;
        } else if (d_me > 8.5f && d_me <= 24.0f) {
            // Trailing teammate behind us (especially one who recently spawned and is catching up!)
            float along = (o.pos.x - my_pos.x) * gx + (o.pos.y - my_pos.y) * gy;
            if (along < 4.0f)
                mates_trailing++;
        }
    }

    // Already have a teammate beside us or ahead of us: push together NOW!
    if (mates_beside >= 1 || mates_ahead >= 1) {
        brain.regroup_until_tick = 0;
        return false;
    }

    // Active regroup window: stay staged until timer ends or teammate catches up.
    if (now_tick < brain.regroup_until_tick) {
        *out_stage_pos = brain.regroup_pos;
        return true;
    }

    // Start a brief regroup only when truly alone with trailing teammates catching up (and off cooldown).
    if (mates_trailing >= 1 && now_tick >= brain.regroup_cd_tick) {
        brain.regroup_until_tick = now_tick + 60 + (long)(bot_rand() % 30u); // 2.0..3.0s max
        brain.regroup_cd_tick = now_tick + 360; // at most once every 12s
        brain.regroup_pos = my_pos;
        // Pick a slight lateral staging node 2..5 wu off the center line if available so we don't block doorways.
        if (g_nav.count > 0) {
            float side_sign = (self_abs & 1) ? 1.0f : -1.0f;
            real_point3d want = { my_pos.x - gy * side_sign * 3.0f, my_pos.y + gx * side_sign * 3.0f, my_pos.z };
            int n = nav_find_nearest(want);
            if (n >= 0 && vec_dist_2d(g_nav.nodes[n].pos, my_pos) < 5.0f &&
                fabsf(g_nav.nodes[n].pos.z - my_pos.z) < 1.2f)
            {
                brain.regroup_pos = g_nav.nodes[n].pos;
            }
        }
        tele_event(now_tick, self_abs, "regroup", mates_trailing, (long)(dist_to_goal * 100.0f));
        *out_stage_pos = brain.regroup_pos;
        return true;
    }
    return false;
}

// ============================================================================
// 3. Wide Left / Mid / Right Lane Spreading (Works Even on Flat Open Courts)
// ============================================================================

// Assigns a bot a distinct lateral lane (-1 left, 0 center, +1 right) among attacking teammates and returns
// an intermediate lane waypoint when > 10 wu from `goal`, preventing single-file center conga-lines!
static bool bot_pick_lane_waypoint(int self_abs, int side, long now_tick, s_bot_brain &brain,
    const real_point3d &my_pos, const real_point3d &goal, real_point3d *out_lane_pos)
{
    if (!game_engine_has_teams() || g_nav.count <= 0) {
        brain.lane_node = -1;
        return false;
    }
    float dist = vec_dist_2d(my_pos, goal);
    // Converge onto the real goal once inside 13.0 wu (prevents late wing snaps / reversals near objectives!).
    if (dist < 13.0f) {
        brain.lane_node = -1;
        return false;
    }

    // Keep current lane waypoint briefly until reached or expired (no oscillating between left/right!).
    if (brain.lane_node >= 0 && brain.lane_node < g_nav.count && now_tick < brain.lane_until_tick) {
        const real_point3d &lp = g_nav.nodes[brain.lane_node].pos;
        if (vec_dist_2d(my_pos, lp) > 4.0f && vec_dist_2d(lp, goal) < dist + 2.0f) {
            *out_lane_pos = lp;
            return true;
        }
        brain.lane_node = -1;
    }

    // Determine our lane index among living teammates on this side (Left / Mid / Right spread).
    int rank = 0;
    int total = 0;
    for (int p = 0; p < 16; p++) {
        const s_obj_player &o = g_obj_players[p];
        if (!o.present || !o.alive || o.side != side)
            continue;
        if (p < self_abs)
            rank++;
        total++;
    }
    if (total < 2)
        return false;

    // Pattern across 4-man squad: rank 0 -> -1 (left), rank 1 -> +1 (right), rank 2 -> 0 (mid), rank 3 -> -1 (wide left)...
    static const int k_lane_pattern[4] = { -1, 1, 0, -1 };
    int lane = k_lane_pattern[rank & 3];
    if (lane == 0)
        return false; // center player takes the direct route

    float gx = goal.x - my_pos.x, gy = goal.y - my_pos.y;
    float gl = sqrtf(gx * gx + gy * gy);
    if (gl < 1.0f)
        return false;
    gx /= gl;
    gy /= gl;
    // Perpendicular vector (left = (-gy, gx), right = (gy, -gx))
    float px = -gy * (float)lane;
    float py = gx * (float)lane;

    // Mid-point along path shifted laterally 4.5..10.5 wu onto the wing!
    float fwd_frac = 0.48f;
    float lateral = clampf(dist * 0.30f, 4.5f, 10.5f);
    real_point3d ideal = {
        my_pos.x + gx * (dist * fwd_frac) + px * lateral,
        my_pos.y + gy * (dist * fwd_frac) + py * lateral,
        my_pos.z + (goal.z - my_pos.z) * fwd_frac
    };

    // Snap to best valid waypoint near `ideal` that isn't claimed by a teammate and is reachable on a reasonable floor.
    int best = -1;
    float best_score = -1e9f;
    for (int i = 0; i < g_nav.count; i++) {
        const s_bot_waypoint &wp = g_nav.nodes[i];
        if (wp.kind == 5 || wp.neighbor_count < 2)
            continue;
        if (fabsf(wp.pos.z - ideal.z) > 3.5f)
            continue;
        float d_ideal = vec_dist_2d(wp.pos, ideal);
        if (d_ideal > 8.0f)
            continue;
        float d_goal = vec_dist_2d(wp.pos, goal);
        if (d_goal >= dist - 1.5f)
            continue; // must make forward progress toward goal
        float score = -d_ideal * 1.2f - 4.0f * bot_spot_claimed(i, self_abs, now_tick, 5.0f);
        if (g_nav.vantage_ready)
            score += clampf(wp.vantage, -1.0f, 3.0f) * 0.3f;
        if (score > best_score) {
            best_score = score;
            best = i;
        }
    }
    if (best < 0)
        return false;

    brain.lane_node = (short)best;
    brain.lane_until_tick = now_tick + 120; // commit up to 4s until reaching the wing
    *out_lane_pos = g_nav.nodes[best].pos;
    return true;
}
