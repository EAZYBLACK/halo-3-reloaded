// Run complete object_cause_damage and object_damage_update bodies on two synthetic players.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <new>
#include "objects/damage_response_data.h"
#include "objects/object_damage_flags.h"

#ifndef __forceinline
#define __forceinline inline
#endif
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
#define PIN(x,a,b) MIN(MAX(x,a),b)
#define TEST_BIT(x,i) (((x) >> (i)) & 1u)
#define FLAG(i) (1u << (i))
#define VALID_INDEX(i,n) ((i)>=0 && (i)<(n))
#define BIG_ENDIAN_VIEW_INDEX(i,n) ((n)-1-(i))
constexpr int NONE = -1;
union real_vector3d { float values[3]; };
struct real_point3d { float x,y,z; };
real_vector3d up_axis{{0,0,1}}, *global_up3d = &up_axis;
struct s_location { int index; };
struct c_global_material_type {
    short m_index;
    bool operator==(c_global_material_type b) const { return m_index == b.m_index; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wlogical-op-parentheses"
#include "decisions.inc"
#pragma clang diagnostic pop

auto &victim = objects[0];
auto &attacker = objects[1];
auto &defence = players[0].player_traits.m_shield_vitality;
auto &offence = players[1].player_traits.weapons;
auto &benefit = players[1].player_traits.m_shield_vitality;
s_damage_data shot;
s_tag_block tables[2];
bool near(float a,float b) { return std::fabs(a-b) < 0.00001f; }

void reset(int rate = 30) {
    game = {};
    game.options.game_mode = 2;
    game.options.game_simulation = 5;
    game.options.determinism_version = 2;
    engine_state = {};
    engine_state.game_engine_index = 2;
    engine_state.flags = 8;
    game_engines[2] = &normal;
    game_engines[7] = &juggernaut;
    game_engines[10] = &infection;
    jug_variant.allied = true;
    infected = {};
    allegiance = {};
    players[2].configuration.host.team = 2;
    passengers = editing = false;
    time_data = {rate,1.0f/rate,300};
    stats.m_track_stats = true;
    seen = {};
    unit_def = {};
    info = {};
    section = {};
    region = {};
    for (auto &r : responses) {
        r = {};
        r.response_delay_effect.index = r.region_a = r.secondary_region_runtime_index = NONE;
    }
    hit_material = {0,{0}};
    model.materials = {1,&hit_material};
    model.damage_info = {1,&info};
    info.maximum_shield_vitality = 40;
    info.maximum_body_vitality = 100;
    info.damage_sections = {1,&section};
    info.runtime_global_shield_material_type = {1};
    info.runtime_global_indirect_material_type = {0};
    info.shield_stun_time = 2;
    info.body_stun_time = 1;
    info.runtime_shield_recharge_velocity = 0.5f;
    info.runtime_body_recharge_velocity = 0.25f;
    info.body_recharge_fraction = 0.75f;
    tables[0] = tables[1] = {};
    materials = {};
    materials.damage_table = {2,tables};
    effect = {};
    for (int i = 0; i < 2; ++i) {
        auto &o = objects[i];
        o = {};
        o.parent = o.first_child_object_index = o.component_index = NONE;
        o.unit = {i,NONE,i,NONE,NONE,0,NONE,{NONE,NONE},0};
        o.damage_sections = {sizeof(o.state),offsetof(s_damage_object_datum,state)};
        o.damage_owner = unknown;
        headers[i] = {0,&o};
        object_initialize_vitality(i,nullptr,nullptr);
        players[i] = {};
        players[i].unit_index = i;
        players[i].configuration.host.team = i;
    }
    damage_data_new(&shot,0);
    shot.damage_owner.set(1,1,1);
    shot.flags = 8; // projectile collision path sets mask 8, distinct from bit 8
    shot.shot_id = 7;
}

// Keep the roster, active unit and event owner on the same side.
void set_shooter_team(int team) {
    players[1].configuration.host.team=team;
    attacker.unit.team_index=team;
    shot.damage_owner.set(1,1,team);
}

void campaign() {
    game.options.game_mode = 1;
    engine_state.game_engine_index = 0;
}

void fire(float amount) {
    effect.damage.damage_upper_bound = {amount,amount};
    object_cause_damage(&shot,0,NONE,NONE,0,nullptr);
}

void basic() {
    reset();
    fire(10);
    assert(near(victim.shield_vitality,0.75f) && victim.body_vitality == 1);
    assert(seen.shots == 1 && shot.shot_id == NONE && seen.updates[0] == 128);
    assert(near(seen.aftermath.shield_damage,0.25f));
    fire(30);
    assert(seen.shots == 1 && victim.shield_vitality == 0 && victim.body_vitality == 1);
    assert(victim.m_damage_flags.test(_object_shield_depleted_bit) && seen.model_changes == 1);
    fire(10);
    assert(near(victim.body_vitality,0.9f) && seen.model_changes == 1);
    reset();
    fire(50);
    assert(victim.shield_vitality == 0 && near(victim.body_vitality,0.9f));
    assert(near(seen.aftermath.shield_damage,1.25f) && near(seen.aftermath.body_damage,0.1f));
    assert(victim.current_shield_damage == 1 && near(victim.current_body_damage,0.1f));
    assert(victim.unit.last_damaged_tick == 300);
    assert(seen.updates[0] == (64|128));
}

bool dead() { return victim.m_damage_flags.test(_object_dead_bit); }
void aim_at_head() {
    section.flags = FLAG(7);
    effect.damage.flags |= FLAG(1);
}

void absorption_matrix() {
    // Independent expectation in absolute vitality units, over a range of trait pairs.
    struct choice { int setting; float factor; };
    const choice outgoing[] = {{_damage_modifier_0_percent,0}, {_damage_modifier_50_percent,0.5f},
                               {_e_damage_modifier_percentage_setting_default,1}, {_damage_modifier_200_percent,2}};
    const choice incoming[] = {{_damage_resistance_50_percent,0.5f},
                               {_e_damage_resistance_percentage_setting_default,1},
                               {_damage_resistance_200_percent,2}};
    int count = 0;
    for (auto out : outgoing) for (auto in : incoming) {
        for (float shield : {0.0f,0.25f,0.5f,1.0f}) {
            for (float amount : {0.0f,1.0f,9.0f,10.0f,20.0f,39.0f,40.0f,41.0f,50.0f,90.0f,140.0f,160.0f}) {
                reset();
                offence.m_damage_modifier_percentage_setting = out.setting;
                defence.m_damage_resistance_percentage_setting = in.setting;
                victim.shield_vitality = shield;
                if (!shield) victim.m_damage_flags.set(_object_shield_depleted_bit,true);
                fire(amount);
                float effective = amount * out.factor / in.factor;
                float remaining = 40*shield - effective;
                float body = 100 + std::fmin(0.0f,remaining);
                assert(near(victim.shield_vitality,std::fmax(0.0f,remaining)/40));
                assert(near(victim.body_vitality,std::fmax(0.0f,body)/100));
                assert(seen.stat_requests == int(dead()));
                assert(dead() == (body <= 0));
                ++count;
            }
        }
    }
    assert(count == 576);
}

void screen_shake_is_not_a_hit() {
    // A blast also calls this for players it only shakes. Beyond the damage radius their multiplier is zero.
    reset();
    shot.scale = 0;
    shot.multiplier = 0;
    shot.shake_scale = 0.4f;
    effect.damage.damage_minimum = 80;
    fire(240);
    assert(victim.shield_vitality == 1 && victim.body_vitality == 1);
    assert(!seen.shots && shot.shot_id == 7);
    // The number is still there for the next player, who is close enough to be hurt.
    shot.scale = 0.25f;
    shot.multiplier = 1;
    fire(20);
    assert(victim.shield_vitality < 1);
    assert(seen.shots == 1 && seen.shot_identifier == 7 && shot.shot_id == NONE);
    effect.damage.damage_minimum = 0;
}

void precision() {
    reset();
    aim_at_head();
    fire(40);
    assert(!dead() && seen.kills == 0 && !(seen.aftermath.flags & FLAG(6)));
    assert(victim.shield_vitality == 0 && victim.body_vitality == 1);
    fire(1);
    assert(dead() && seen.kills == 1 && victim.body_vitality == 0);
    assert((seen.aftermath.flags & (FLAG(0)|FLAG(6))) == (FLAG(0)|FLAG(6)));
    assert((shot.damage_reporting_info & 3) == 1 && seen.aftermath.special_death_type == 1);
    reset();
    aim_at_head();
    fire(std::nextafter(40.0f,41.0f));
    assert(dead() && seen.kills == 1);
    reset();
    aim_at_head();
    defence.m_headshot_immunity_setting.m_value = 1;
    fire(41);
    assert(!dead() && near(victim.body_vitality,0.99f));
    reset();
    aim_at_head();
    campaign();
    fire(41);
    assert(!dead() && near(victim.body_vitality,0.99f));
    reset();
    aim_at_head();
    campaign();
    victim.unit.player_index = NONE;
    fire(41);
    assert(dead() && seen.shots == 0);
    reset();
    section.flags = FLAG(7);
    fire(41);
    assert(!dead() && near(victim.body_vitality,0.99f));
    reset();
    effect.damage.flags = FLAG(1);
    fire(41);
    assert(!dead() && near(victim.body_vitality,0.99f));
}

void trait_settings() {
    reset();
    const float resistance[] = {1,0.1f,0.5f,0.9f,1,1.1f,1.5f,2,3,5,10,20,1000};
    const float modifier[] = {1,0,0.25f,0.5f,0.75f,0.9f,1,1.1f,1.25f,1.5f,2,3,1000};
    const float rate[] = {1,-0.25f,-0.1f,-0.05f,0,0.5f,0.9f,1,1.1f,2};
    const float capacity[] = {1,0,1,2,3,4};
    for (int i=0; i<=12; ++i) {
        defence.m_damage_resistance_percentage_setting = offence.m_damage_modifier_percentage_setting = i;
        assert(near(defence.get_damage_resistance_percentage(),resistance[i]));
        assert(near(offence.get_damage_modifier_percentage(),modifier[i]));
    }
    for (int i=0; i<=9; ++i) {
        defence.m_shield_recharge_rate_percentage_setting = i;
        assert(near(defence.get_shield_recharge_rate_percentage(),rate[i]));
    }
    for (int i=0; i<=5; ++i) {
        defence.m_shield_multiplier_setting = i;
        assert(near(defence.get_maximum_shield_vitality(),capacity[i]));
    }
}

void vehicle_body() {
    // Isolate shield and hull. Event bit 8 keeps passenger damage transfer out of this case.
    for (bool protected_vehicle : {false,true}) {
        reset();
        victim.object_type = headers[0].object_type = 1;
        victim.unit.player_index = NONE;
        game.options.multiplayer_variant.variant_flags = protected_vehicle ? 2 : 0;
        shot.flags |= FLAG(8);
        fire(50);
        assert(victim.shield_vitality == 0 && seen.shots == 0);
        assert(near(victim.body_vitality,protected_vehicle ? 1 : 0.9f));
        effect.damage.flags = FLAG(20);
        fire(10);
        assert(near(victim.body_vitality,protected_vehicle ? 0.9f : 0.8f));
    }
}

void protection() {
    reset();
    offence.m_damage_modifier_percentage_setting = _damage_modifier_200_percent;
    defence.m_damage_resistance_percentage_setting = _damage_resistance_200_percent;
    fire(50);
    assert(near(victim.body_vitality,0.9f) && victim.shield_vitality == 0);
    reset();
    defence.m_damage_resistance_percentage_setting = _damage_resistance_invulnerable;
    fire(150);
    assert(seen.shots == 1 && victim.shield_vitality == 1 && victim.body_vitality == 1);
    effect.damage.flags = FLAG(20);
    fire(150);
    assert(dead());
    reset();
    set_shooter_team(0);
    offence.m_damage_modifier_percentage_setting = _damage_modifier_200_percent;
    shot.area_of_effect_emp = 1;
    fire(10);
    assert(seen.shots == 1 && !shot.area_of_effect_emp && victim.shield_vitality == 1);
    // A blocked hit still reaches unit aftermath with zero damage.
    assert(seen.unit_requests==1 && seen.unit_request.owner_team==0);
    assert(seen.unit_request.shield_damage==0 && seen.unit_request.body_damage==0);
    game.options.multiplayer_variant.social_options_flags = 1;
    fire(10);
    assert(seen.shots == 1 && near(victim.shield_vitality,0.5f));
    assert(seen.unit_requests==2 && (seen.unit_request.flags & FLAG(4)));
    assert(near(seen.unit_request.shield_damage,.5f) && seen.unit_request.body_damage==0);
    reset();
    shot.damage_owner.set(0,0,0);
    players[0].player_traits.weapons.m_damage_modifier_percentage_setting = _damage_modifier_200_percent;
    fire(10);
    assert(near(victim.shield_vitality,0.75f));
    reset();
    editing = true;
    fire(90);
    assert(seen.shots == 1 && shot.shot_id == NONE && victim.shield_vitality == 1);
    reset();
    shot.flags = FLAG(8);
    set_shooter_team(0);
    offence.m_damage_modifier_percentage_setting = _damage_modifier_200_percent;
    fire(10);
    assert(near(victim.shield_vitality,0.75f));
}

void teams_and_roles() {
    reset();
    assert(game_engine_has_teams() && game_engine_get_statborg() == &stats);
    assert(game_team_is_ally(1,1) && game_team_is_enemy(0,1));
    assert(game_team_is_enemy(NONE,NONE));
    engine_state.flags = 0;
    assert(!game_engine_has_teams() && game_engine_team_is_enemy(0,1));
    for (int invalid : {-1,0,3,11}) { // 3 is deliberately unpopulated in this fixture.
        engine_state.game_engine_index = invalid;
        assert(!game_engine_running() && !game_engine_get_statborg());
        assert(!game_engine_team_is_enemy(0,1));
    }
    reset();
    engine_state.game_engine_index = 10;
    for (unsigned mask=0; mask<256; ++mask) {
        infected.zombie_team_bitvector = mask;
        for (int a=0; a<8; ++a) for (int b=0; b<8; ++b) {
            bool different = ((mask >> a) & 1) != ((mask >> b) & 1);
            assert(game_team_is_enemy(a,b) == different);
            assert(game_team_is_friendly(a,b) == !different);
        }
    }
    infected.zombie_team_bitvector = 3;
    fire(10);
    assert(victim.shield_vitality == 1 && seen.shots == 1 && (seen.aftermath.flags & 16));
    infected.zombie_team_bitvector = 2;
    fire(10);
    assert(near(victim.shield_vitality,0.75f) && !(seen.aftermath.flags & 16));
    reset();
    engine_state.game_engine_index = 7;
    engine_state.jug.juggernaut_player_index = 2;
    juggernaut_update_active_player_index();
    assert(!game_engine_team_is_enemy(0,1) && game_engine_team_is_enemy(0,2));
    engine_state.jug.juggernaut_player_index = 1;
    fire(10);
    assert(victim.shield_vitality == 1);
    game.options.determinism_version = 1;
    assert(game_engine_team_is_enemy(0,1));
    game.options.determinism_version = 2;
    juggernaut_update_active_player_index();
    fire(10);
    assert(near(victim.shield_vitality,0.75f));
    engine_state.jug.juggernaut_delay_ticks = 1;
    juggernaut_update_active_player_index();
    assert(engine_state.jug.juggernaut_player_index_at_game_update_start == NONE && !game_engine_team_is_enemy(0,1));
    engine_state.jug.juggernaut_player_index_at_game_update_start = 9; // absent player
    engine_state.jug.juggernaut_delay_ticks = 0;
    assert(game_engine_team_is_enemy(0,1));
    reset();
    campaign();
    assert(!game_team_is_enemy(1,1) && game_team_is_enemy(1,2));
    allegiance.ally_bitvector[0] = FLAG(18);
    assert(game_team_is_enemy(1,2) && game_team_is_ally(1,2) && game_team_is_friendly(1,2));
    allegiance.ally_bitvector[0] = 0;
    allegiance.friendly_bitvector[0] = FLAG(18);
    assert(!game_team_is_enemy(1,2) && !game_team_is_ally(1,2) && game_team_is_friendly(1,2));
    assert(game_team_is_enemy(2,1));
}

void shield_routes() {
    reset();
    section.flags = FLAG(8);
    fire(10);
    assert(near(victim.body_vitality,0.9f) && victim.shield_vitality == 1);
    reset();
    shot.area_of_effect_emp = 1;
    fire(10);
    assert(near(victim.body_vitality,0.9f) && near(victim.shield_vitality,0.75f));
    assert(seen.aftermath.flags & FLAG(10));
    reset();
    victim.m_damage_flags.set(_object_shield_over_charging_bit,true);
    fire(150);
    assert(!dead() && victim.body_vitality == 1 && victim.shield_vitality == 1);
    reset();
    victim.shield_vitality = 0.25f;
    attacker.shield_vitality = 0.5f;
    benefit.m_vampirism_percentage_setting = 4;
    fire(20);
    assert(near(attacker.shield_vitality,0.625f) && seen.updates[1] == 128);
    assert(near(victim.body_vitality,0.9f));
    reset();
    attacker.shield_vitality = 0.95f;
    benefit.m_vampirism_percentage_setting = 5;
    fire(10);
    assert(attacker.shield_vitality == 1);
    reset();
    attacker.shield_vitality = 0.5f;
    benefit.m_vampirism_percentage_setting = 5;
    set_shooter_team(0);
    game.options.multiplayer_variant.social_options_flags = 1;
    fire(10);
    assert(near(victim.shield_vitality,0.75f) && attacker.shield_vitality == 0.5f);
}

void materials_and_sections() {
    s_global_material_definition definitions[] = {{10,20},{30,40}};
    s_armor_modifier_definition armor[] = {{10,2},{20,0.5f},{30,2},{40,1}};
    s_damage_material_modifiers modifiers[] = {{3,4,armor},{4,1,armor}};
    reset();
    materials.global_materials = {2,definitions};
    materials.material_count = 2;
    tables[0] = {2,modifiers};
    assert(damage_armor_table_lookup(3,4,10,20) == 2);
    assert(damage_armor_table_lookup(3,4,30,40) == 2);
    assert(damage_armor_table_lookup(1,9,10,20) == 1);
    effect.damage.general_damage = 3;
    effect.damage.specific_damage = 4;
    fire(30);
    assert(victim.shield_vitality == 0 && near(victim.body_vitality,0.8f));
    campaign();
    game.options.campaign_active_primary_skulls = FLAG(7);
    assert(damage_armor_table_lookup(3,4,10,20) == 1);
    reset();
    section.flags = FLAG(0);
    section.vitality = 0.5f;
    fire(50);
    // The single-precision reciprocal of 100 yields 50.999996 before truncation.
    assert(victim.state.current_damage == 50 && victim.body_vitality == 1);
    assert(near(seen.aftermath.body_damage,0) && near(seen.aftermath.shield_damage,1.25f));
    fire(10);
    assert(victim.body_vitality == 1 && near(seen.aftermath.body_damage,0.1f));
}

void lethal() {
    reset();
    fire(140);
    assert(dead() && seen.kills == 1 && (seen.aftermath.flags & 1));
    assert(seen.stat_requests == 1 && seen.stat_player == 1 && seen.unit_requests == 1);
    assert(near(seen.stat_damage,4.5f));
    assert(victim.shield_vitality == 0 && victim.body_vitality == 0);
    s_damage_response_data repeat{};
    object_deplete_body_internal(0,&shot,&shot.damage_owner,&repeat,true,0);
    assert(seen.kills == 1 && repeat.being_damaged_flags == 0);
    reset();
    game.options.game_simulation = 4;
    fire(140);
    assert(dead() && seen.kills == 1 && !(seen.aftermath.flags & 1));
    assert(seen.stat_requests == 0 && seen.unit_requests == 1);
    reset();
    stats.m_track_stats = false;
    fire(140);
    assert(dead() && seen.stat_requests == 0 && seen.unit_requests == 1);
    reset();
    shot.flags = FLAG(7);
    fire(140);
    assert(dead() && seen.stat_requests == 0 && seen.unit_requests == 1);
    reset();
    shot.flags = FLAG(15);
    fire(140);
    assert(!dead() && seen.kills == 0 && victim.body_vitality == 0);
    reset();
    victim.m_damage_flags.set(_object_cannot_die_from_damage_bit,true);
    fire(160);
    assert(!dead() && near(victim.body_vitality,0.0001f));
    reset();
    shot.flags = FLAG(2);
    fire(1);
    assert(dead() && seen.kills == 1 && victim.shield_vitality == 0);
    reset();
    passengers = true;
    fire(140);
    assert(!dead() && victim.m_damage_flags.test(_object_hanging_on_to_life_bit));
}

void advance(int ticks) {
    for (int i=0; i<ticks; ++i) {
        ++time_data.time;
        object_damage_update(0);
    }
}
void section_responses(int rate) {
    reset(rate);
    section.vitality = 1;
    section.flags = FLAG(0);
    section.instantaneous_health_responses = {3,responses};
    responses[0].damage_threshold = responses[1].damage_threshold = 0.5f;
    fire(90);
    assert(victim.state.response_flags == 3 && seen.response_count == 2 && seen.response_mask == 3);
    assert(victim.state.current_damage == 0 && victim.body_vitality == 1);
    fire(50);
    assert(victim.state.response_flags == 7 && seen.response_count == 3 && seen.response_mask == 7);

    reset(rate);
    section.vitality = 1;
    section.flags = FLAG(0);
    section.instantaneous_health_responses = {1,responses};
    responses[0].response_delay_seconds = 0.5f;
    victim.damage_owner.set(1,1,1);
    fire(140);
    assert(victim.state.delayed_response == rate/2 && seen.response_count == 0);
    advance(rate/2-1);
    assert(victim.state.delayed_response == 1 && seen.response_count == 0);
    advance(1);
    assert(victim.state.response_flags == 1 && seen.response_count == 1 && seen.response_owner == 1);

    reset(rate);
    section.vitality = 1;
    section.flags = FLAG(0);
    section.instantaneous_health_responses = {1,responses};
    responses[0].response_delay_seconds = 0.5f;
    responses[0].region_a = 0;
    responses[0].transition_region_new_state = 1;
    fire(140);
    assert(victim.state.delayed_response == rate/2);
    region.region_state = 1;
    advance(rate/2);
    assert(victim.state.delayed_response == 0 && seen.response_count == 0);

    reset(rate);
    section.vitality = 1;
    section.flags = FLAG(0) | FLAG(2);
    passengers = true;
    fire(140);
    assert(victim.state.current_damage == 254 && victim.body_vitality == 1);
    reset(rate);
    section.vitality = 1;
    section.flags = FLAG(0);
    section.runtime_recharge_velocity = 0.5f;
    section.stun_time = 0.5f;
    fire(90);
    assert(victim.state.current_damage == 127);
    advance(rate/2);
    assert(victim.state.current_damage == 127 && victim.state.damage_section_recharge_ticks == 0);
    advance(1);
    assert(victim.state.current_damage == (rate == 30 ? 123 : 125));
}

void recovery(int rate) {
    reset(rate);
    fire(90);
    assert(victim.shield_stun_ticks == 2*rate && victim.body_stun_ticks == rate);
    assert(near(victim.body_vitality,0.5f));
    advance(rate);
    assert(victim.body_stun_ticks == 0 && near(victim.body_vitality,0.5f));
    advance(rate);
    assert(victim.shield_vitality == 0 && victim.shield_stun_ticks == 0);
    assert(near(victim.body_vitality,0.75f));
    advance(1);
    assert(near(victim.shield_vitality,0.5f/rate));
    assert(!victim.m_damage_flags.test(_object_shield_depleted_bit));
    advance(2*rate);
    assert(near(victim.shield_vitality,1) && near(victim.body_vitality,0.75f));
    reset(rate);
    defence.m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_200_percent;
    fire(40);
    assert(victim.shield_stun_ticks == rate);
    advance(rate + rate/2);
    assert(near(victim.shield_vitality,0.5f));
    reset(rate);
    defence.m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_0_percent;
    fire(40);
    advance(3*rate);
    assert(victim.shield_vitality == 0 && victim.shield_stun_ticks == 0);
    reset(rate);
    defence.m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_negative_25_percent;
    advance(rate);
    assert(near(victim.shield_vitality,0.875f));
    reset(rate);
    game.options.game_simulation = 4;
    fire(90);
    advance(rate);
    assert(victim.shield_stun_ticks == 2*rate && victim.body_stun_ticks == rate);
    reset(rate);
    victim.shield_stun_ticks = 0x7fff;
    fire(10);
    advance(rate);
    assert(victim.shield_stun_ticks == 0x7fff && near(victim.shield_vitality,0.75f));
    reset(rate);
    fire(20);
    advance(rate);
    assert(near(victim.current_shield_damage,0) && near(victim.recent_shield_damage,0.5f));
    assert(near(victim.shield_vitality,0.5f));
    advance(rate);
    assert(near(victim.recent_shield_damage,0.5f-1.0f/(2*rate)));
    assert(near(victim.shield_vitality,0.5f));
    advance(rate);
    assert(near(victim.recent_shield_damage,0) && near(victim.shield_vitality,1));
}

void seated_target() {
    // Reuse object 1 as a parent vehicle. The incoming event has no owning player.
    auto setup = [] {
        reset();
        shot.damage_owner = unknown;
        victim.parent = 1;
        victim.unit.parent_seat_index = 0;
        auto &vehicle = objects[1];
        vehicle.object_type = headers[1].object_type = 1;
        vehicle.unit.player_index = NONE;
        vehicle.definition_index = 1;
        unit_def.seats = {1,&seat};
        info.damage_seat_infos = {1,&seat_info};
        seat.label = 7;
        seat_transfer = {0,0,{0.5f,0,0},{0.75f,0,0},{1,0,0}};
        seat_info = {7,1,0.25f,0,0,&seat_transfer};
        effect.damage.rider_direct_damage_scale = 0.5f;
    };
    for (int state=0; state<4; ++state) {
        setup();
        region.region_state = state;
        fire(40);
        assert(near(victim.shield_vitality,1-(state+1)*0.125f));
        assert(objects[1].shield_vitality == 1);
    }
    setup();
    seat.label = 8; // No matching damage entry.
    fire(40);
    assert(victim.shield_vitality == 0);
    setup();
    effect.damage.flags = FLAG(13);
    fire(40);
    assert(victim.shield_vitality == 0);
    setup();
    info.flags = FLAG(0); // Parent shield consumes forty first.
    fire(60);
    assert(objects[1].shield_vitality == 0 && near(victim.shield_vitality,0.9375f));
    setup();
    info.flags = FLAG(0) | FLAG(6);
    fire(60);
    assert(objects[1].shield_vitality == 1 && near(victim.shield_vitality,0.8125f));
    setup();
    shot.flags |= FLAG(8); // Select only the hit object and bypass the seat lookup.
    fire(60);
    assert(objects[1].shield_vitality == 1 && near(victim.body_vitality,0.8f));
}

void script_vitality() {
    reset();
    script::args[0].long_value = 0;
    script::args[1].real_value = 25;
    script::args[2].real_value = 20;
    script::returns = 0;
    script::ready = false;
    script::unit_scripting_set_current_vitality_evaluate(0,1,true);
    assert(script::returns == 0 && victim.body_vitality == 1);
    script::ready = true;
    script::unit_scripting_set_current_vitality_evaluate(0,1,false);
    assert(script::returns == 1 && near(victim.body_vitality,0.25f));
    assert(near(victim.shield_vitality,0.5f));
    script::unit_scripting_set_maximum_vitality_evaluate(0,1,false);
    assert(script::returns == 2 && victim.body_vitality == 1 && victim.shield_vitality == 1);
    assert(victim.maximum_body_vitality == 25 && victim.maximum_shield_vitality == 20);
    fire(25);
    assert(near(victim.body_vitality,0.8f) && victim.shield_vitality == 0);
    script::unit_scripting_set_current_vitality(0,75,30);
    assert(victim.body_vitality == 1 && victim.shield_vitality == 1);
    assert(!victim.m_damage_flags.test(_object_shield_depleted_bit));
    script::unit_scripting_set_current_vitality(0,0,10);
    assert(dead() && seen.kills == 1 && victim.shield_vitality == 0);
    assert(seen.stat_requests == 0);
    script::units_scripting_set_maximum_vitality_evaluate(0,1,true);
    assert(dead() && victim.body_vitality == 0 && attacker.maximum_body_vitality == 25);
    script::args[1].real_value = 5;
    script::args[2].real_value = 0;
    script::units_scripting_set_current_vitality_evaluate(0,1,true);
    assert(dead() && victim.body_vitality == 0 && near(attacker.body_vitality,0.2f));
    assert(attacker.shield_vitality == 0 && script::returns == 4);
    reset();
    script::unit_scripting_set_maximum_vitality(0,50,0);
    script::unit_scripting_set_current_vitality(0,20,100);
    assert(near(victim.body_vitality,0.4f) && victim.shield_vitality == 0);
}

#if defined(VITALITY_TSV)
// Compare the observed event fields and the state left by a single synthetic shot.
void sample(const char *scenario,float amount) {
    float shield = victim.shield_vitality;
    float body = victim.body_vitality;
    fire(amount);
    std::printf("%s\t%.9g\t%d\t%.9g\t%.9g\t%.9g\t%.9g\t%.9g\t%.9g\t%d\t%d\t%d\t%d\n",
                scenario,amount,seen.shots,shield,victim.shield_vitality,body,victim.body_vitality,
                seen.aftermath.shield_damage,seen.aftermath.body_damage,dead(),
                int(seen.aftermath.flags & 1),seen.stat_requests,seen.stat_requests ? seen.stat_player : -1);
}
void report() {
    std::puts("case\tbase_damage\tlanded_hook_calls\tshield_before\tshield_after\tbody_before\tbody_after"
              "\tshield_response\tbody_response\tlocal_death_bit\taftermath_death_bit\tkill_stat_calls\tstat_player");
    reset();
    sample("shield only",10);
    reset();
    sample("spillover",50);
    reset();
    aim_at_head();
    sample("precision at shield boundary",40);
    reset();
    aim_at_head();
    sample("precision just over boundary",std::nextafter(40.0f,41.0f));
    reset();
    aim_at_head();
    defence.m_headshot_immunity_setting.m_value = 1;
    sample("precision with immunity",41);
    reset();
    set_shooter_team(0);
    sample("friendly fire disabled",140);
    reset();
    editing = true;
    sample("edited target",140);
    reset();
    defence.m_damage_resistance_percentage_setting = _damage_resistance_200_percent;
    sample("double resistance",140);
    reset();
    sample("ordinary lethal hit",140);
    reset();
    stats.m_track_stats = false;
    sample("statistics stopped",140);
    reset();
    game.options.game_simulation = 4;
    sample("forced predicted dispatch",140);
    reset();
    shot.flags |= FLAG(15);
    sample("event bit 15",140);
}
#endif

#if defined(EXPORT_DEATHS)
#include "death_requests.h"
#elif defined(IMPORT_CONTACTS)
#include "projectile_receipts.h"
#endif

#ifndef TRIGGER_TO_SCORE
int main() {
    basic();
    absorption_matrix();
    screen_shake_is_not_a_hit();
    precision();
    trait_settings();
    vehicle_body();
    protection();
    teams_and_roles();
    shield_routes();
    materials_and_sections();
    lethal();
    seated_target();
    script_vitality();
    for (int rate : {30,60}) {
        section_responses(rate);
        recovery(rate);
    }
#if defined(EXPORT_DEATHS)
    export_deaths();
#elif defined(IMPORT_CONTACTS)
    replay_contacts();
#elif defined(VITALITY_TSV)
    report();
#else
    std::puts("Team rules, shields, precision, death, recovery, section and script checks passed");
#endif
}
#endif
