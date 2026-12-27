// ---- Local geometric cover & shield-economy disengagement ----
// (Included by mp_bots.cpp; not compiled on its own.)
//
// Waypoints are deliberately placed where there is the most open room (maximum clearance), so searching only
// waypoints for cover makes bots sprint 6-9 world units across open ground to another room's center instead of
// stepping 1-3 world units behind the nearest pillar, doorway, crate, or corner.
//
// This module probes the bot's immediate surroundings for real cover geometry first (1.2-4.2 wu away, verified
// walkable on the same floor and breaking LOS from the threat), strongly preferring spots near the objective and
// just behind a corner so the bot can recharge and re-peek naturally. Only when caught in wide-open ground with
// no nearby geometry does the caller fall back to waypoint-graph cover.

// A stand's hiding spot can be just 0.9 units from where it fires. A waypoint's arrival
// tolerance would call that retreat finished before the bot had even moved.
static const float k_local_cover_stop = 0.16f;

static bool bot_cover_arrived(int node, float distance)
{
    return distance <= (node < 0 ? k_local_cover_stop : 1.0f);
}

// The opponent may still be in the bot's picture from before the step. Give
// it one look from behind the corner, even if it drifts across the stop radius.
static bool bot_cover_wait_for_view(int node, float distance, long now, long viewed, long &arrival)
{
    if (node >= 0 || !bot_cover_arrived(node, distance))
        return false;
    if (arrival < 0)
        arrival = now;
    return viewed < arrival;
}

// One chance per shield loss to take a short step before a losing trade becomes
// desperate. Leave close fights, even trades and objective decisions alone.
static bool bot_try_short_cover(float before, float shield, float theirs, float distance)
{
    return distance >= 4.0f && before > 0.70f && shield <= 0.70f && shield > 0.38f &&
        theirs >= 0.85f && theirs - shield >= 0.20f;
}

// Probes local geometry around `my_pos` for an immediate spot (1.2..4.2 wu) that breaks line-of-sight from
// `threat_pos` (and penalizes/avoids exposure to additional visible threats `extra_threats[0..extra_count-1]`).
// Slope-aware (follows ramps/steps) and crouch-aware (low half-walls/crates are accepted as valid crouch cover
// via `*out_needs_crouch`). Returns true and fills *out_pos when found.
static bool bot_find_local_cover(const real_point3d &my_pos, const real_point3d &threat_pos, long ignore_unit,
    const real_point3d *keep_near, real_point3d *out_pos,
    const real_point3d *extra_threats = 0, int extra_count = 0, bool *out_needs_crouch = 0)
{
    if (out_needs_crouch)
        *out_needs_crouch = false;
    real_point3d threat_eye = { threat_pos.x, threat_pos.y, threat_pos.z + 0.55f };
    float tx = threat_pos.x - my_pos.x, ty = threat_pos.y - my_pos.y;
    float tlen = sqrtf(tx * tx + ty * ty);
    if (tlen < 0.2f)
        return false;
    tx /= tlen;
    ty /= tlen;
    float threat_yaw = atan2f(ty, tx);

    static const float k_rel_angles[9] = {
        1.57f, -1.57f, 2.09f, -2.09f, 1.15f, -1.15f, 2.62f, -2.62f, 3.14f
    };
    static const float k_radii[3] = { 1.4f, 2.5f, 3.8f };

    real_point3d peek_l = { threat_eye.x - ty * 1.5f, threat_eye.y + tx * 1.5f, threat_eye.z };
    real_point3d peek_r = { threat_eye.x + ty * 1.5f, threat_eye.y - tx * 1.5f, threat_eye.z };
    real_vector3d to_pl = { peek_l.x - threat_eye.x, peek_l.y - threat_eye.y, 0.0f };
    real_vector3d to_pr = { peek_r.x - threat_eye.x, peek_r.y - threat_eye.y, 0.0f };
    bool pl_ok = !bot_ray_static(threat_eye, to_pl, 0);
    bool pr_ok = !bot_ray_static(threat_eye, to_pr, 0);

    float walk_k = (g_phys.walk_k > 0.3f) ? g_phys.walk_k : k_bot_steep;
    float best_score = 1e30f;
    bool found = false;
    bool best_crouch = false;
    real_point3d best_pt = my_pos;

    real_point3d my_chest = { my_pos.x, my_pos.y, my_pos.z + 0.56f };

    for (int a = 0; a < 9; a++) {
        float ang = threat_yaw + k_rel_angles[a];
        float ca = cosf(ang), sa = sinf(ang);
        // Slope-aware clearance ray: test both horizontal and slightly uphill (+0.45 wu) so ramps/stairs aren't rejected!
        real_vector3d horiz_ray = { ca * 4.2f, sa * 4.2f, 0.0f };
        real_vector3d slope_ray = { ca * 4.2f, sa * 4.2f, 0.55f };
        float hit_h = 1.0f, hit_s = 1.0f;
        float clear_h = bot_ray_solid(my_chest, horiz_ray, ignore_unit, &hit_h) ? (hit_h * 4.2f - 0.38f) : 4.2f;
        float clear_s = bot_ray_solid(my_chest, slope_ray, ignore_unit, &hit_s) ? (hit_s * 4.2f - 0.38f) : 4.2f;
        float clear_dist = (clear_s > clear_h) ? clear_s : clear_h;
        if (clear_dist < 1.1f)
            continue;

        for (int ri = 0; ri < 3; ri++) {
            float r = k_radii[ri];
            if (r > clear_dist) {
                if (ri > 0 && clear_dist >= k_radii[ri - 1] + 0.4f)
                    r = clear_dist;
                else
                    break;
            }
            real_point3d probe = { my_pos.x + ca * r, my_pos.y + sa * r, my_pos.z + 1.05f };
            real_vector3d down = { 0.0f, 0.0f, -2.5f };
            float ft = 1.0f, flvl = 1.0f;
            if (!bot_ray_solid(probe, down, ignore_unit, &ft, &flvl) || flvl < walk_k)
                continue;
            real_point3d cand = { probe.x, probe.y, probe.z - ft * 2.5f };
            if (fabsf(cand.z - my_pos.z) > 1.05f || bot_out_of_bounds(cand))
                continue;
            if (g_surf.ready && surf_find(cand, 1, 0.9f) < 0)
                continue;
            // Verify ground continuity halfway AND actual path clearance at candidate's slope height!
            real_point3d mid = { my_pos.x + ca * (r * 0.5f), my_pos.y + sa * (r * 0.5f), my_pos.z + 1.05f };
            float mt = 1.0f, mlvl = 1.0f;
            if (!bot_ray_solid(mid, down, ignore_unit, &mt, &mlvl) || mlvl < walk_k)
                continue;
            float mid_z = mid.z - mt * 2.5f;
            if (fabsf(mid_z - my_pos.z) > 0.85f || fabsf(cand.z - mid_z) > 0.85f)
                continue;
            real_vector3d to_cand_body = { cand.x - my_chest.x, cand.y - my_chest.y, (cand.z + 0.52f) - my_chest.z };
            if (bot_ray_solid(my_chest, to_cand_body, ignore_unit, 0))
                continue;

            // Crouch-aware cover check: standing cover blocks both low (+0.34) and high (+0.65);
            // low half-walls/crates that block crouch height (+0.38) are valid crouch cover!
            real_vector3d to_low = { cand.x - threat_eye.x, cand.y - threat_eye.y, (cand.z + 0.36f) - threat_eye.z };
            real_vector3d to_hi = { cand.x - threat_eye.x, cand.y - threat_eye.y, (cand.z + 0.65f) - threat_eye.z };
            bool blk_low = bot_ray_solid(threat_eye, to_low, ignore_unit, 0);
            if (!blk_low)
                continue;
            bool blk_hi = bot_ray_solid(threat_eye, to_hi, ignore_unit, 0);
            bool crouch_only = !blk_hi;

            float score = r * 1.1f + (crouch_only ? 0.65f : 0.0f);
            float check_h = crouch_only ? 0.36f : 0.62f;
            if (pl_ok) {
                real_vector3d to_c = { cand.x - peek_l.x, cand.y - peek_l.y, (cand.z + check_h) - peek_l.z };
                if (!bot_ray_solid(peek_l, to_c, ignore_unit, 0))
                    score += 1.4f;
            }
            if (pr_ok) {
                real_vector3d to_c = { cand.x - peek_r.x, cand.y - peek_r.y, (cand.z + check_h) - peek_r.z };
                if (!bot_ray_solid(peek_r, to_c, ignore_unit, 0))
                    score += 1.4f;
            }
            // Multi-threat awareness: heavily penalize spots exposed to a 2nd/3rd visible enemy!
            for (int ei = 0; ei < extra_count; ei++) {
                real_point3d ee = { extra_threats[ei].x, extra_threats[ei].y, extra_threats[ei].z + 0.55f };
                real_vector3d to_e = { cand.x - ee.x, cand.y - ee.y, (cand.z + check_h) - ee.z };
                if (!bot_ray_solid(ee, to_e, ignore_unit, 0))
                    score += 4.5f;
            }
            if (keep_near) {
                float lost = vec_dist_2d(cand, *keep_near) - vec_dist_2d(my_pos, *keep_near);
                if (lost > 0.0f)
                    score += lost * 0.85f;
            }
            if (score < best_score) {
                best_score = score;
                best_pt = cand;
                best_crouch = crouch_only;
                found = true;
            }
            break;
        }
    }

    if (found) {
        *out_pos = best_pt;
        if (out_needs_crouch)
            *out_needs_crouch = best_crouch;
        return true;
    }
    return false;
}

// Halo shield-economy disengagement check: should this bot break off to nearby cover to recharge, or stay in the
// fight? Stops bots from turning their backs and sprinting away at 65% shields, at point-blank range, or when
// contesting a hill with comparable shields.
static bool bot_should_disengage_for_cover(float cur_shield, bool has_enemy, float enemy_shield, float enemy_dist,
    bool holding_melee_only, bool in_objective_area, bool objective_push, bool recently_hit, int nearby_enemies,
    bool break_early, float bold)
{
    // (`bold`, -1 to 1, is the bot's own leaning: mp_bots_character.inl. A bold one stays in a little longer and
    // a careful one leaves a little sooner. The plain cases further down are the same for everyone.)
    if (holding_melee_only) {
        // Inside close melee/footsies range, stay in the fight; caught in the open against distant fire with low
        // shields, duck behind cover to recharge and force an ambush instead of W-keying to death.
        if (has_enemy && enemy_dist < 4.8f)
            return false;
        return cur_shield <= 0.35f && (recently_hit || (has_enemy && enemy_dist >= 4.8f));
    }
    // Behind in the trade, with shield still to spare. Waiting for the shield to go before backing off is waiting
    // until one more shot ends it, and that was the bots' way: most of them were dead within five seconds of
    // getting low, where people mostly were not. A player who has taken two bursts and given next to nothing back
    // does not stand there for the other two: he puts something between them and starts again on better terms. So
    // does one being hit from somewhere he cannot see, or with two of them in front of him. (Not point blank, where
    // turning away is the end of it; not from a hill or on the way to a flag, which are worth more than a shield.)
    if (break_early && !holding_melee_only && recently_hit && !in_objective_area && !objective_push && cur_shield > 0.38f) {
        // (Hit from somewhere it cannot see: the first burst is enough. Standing in the open to look for him is how
        // the second, third and fourth arrive.)
        if (!has_enemy)
            return cur_shield <= 0.80f - 0.10f * bold;
        if (cur_shield > 0.62f - 0.08f * bold || enemy_dist < 3.0f)
            return false;
        return nearby_enemies >= 2 || enemy_shield >= cur_shield + 0.35f + 0.10f * bold;
    }
    // Healthy shields: keep fighting.
    if (cur_shield > 0.38f)
        return false;
    // Don't turn our back on a point-blank enemy or an enemy who is also one-shot — finish the duel!
    if (has_enemy && enemy_dist < 2.4f)
        return false;
    if (has_enemy && enemy_shield <= 0.15f && cur_shield > 0.02f && enemy_dist < 14.0f)
        return false;
    // Taking fire from someone we can't even see while shields are low: duck behind cover immediately.
    if (!has_enemy)
        return recently_hit && cur_shield <= (in_objective_area ? 0.25f : 0.38f);
    // Outnumbered while low: break LOS behind nearby cover.
    if (nearby_enemies >= 2 && cur_shield <= (in_objective_area ? 0.25f : 0.38f))
        return true;
    // Inside a hill/territory with comparable shields: fight for the hill instead of abandoning it.
    if (in_objective_area)
        return (cur_shield <= 0.12f) || (cur_shield <= 0.22f && enemy_shield >= cur_shield + 0.30f);
    if (objective_push)
        return (cur_shield <= 0.18f) || (cur_shield <= 0.30f && enemy_shield >= cur_shield + 0.28f);
    // Standard duel: disengage behind nearby corner when shields are popped or clearly behind.
    return (cur_shield <= 0.22f - 0.05f * bold) || (cur_shield <= 0.35f && enemy_shield >= cur_shield + 0.25f + 0.08f * bold);
}
