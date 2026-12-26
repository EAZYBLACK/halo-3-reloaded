// blamlibxbox/game_engine_oddball.obj: from the records 0x2e1120 0x2e7998 0x2e7a28 0x2e7a38 0x2e7a48 0x2e7ad0 0x2e7b40 0x2e7b78 0x2e7cb8 0x2e7de0 0x2e7ee8 0x2e8008 0x2e8090 0x2e8178 0x2e81d0 0x2e8260 0x2e8428 0x2e8478 0x2e8518 0x2e8590 0x2e8818 0x2e8a28 0x2e8b40 0x2e8c10 0x2e8ef0 0x2e90a0 0x2e9190 0x2e9370
// @flags /TP /O2 /Oc
#include "memory/datum_index.h"
#include "math/random_math_range.h"
#include "memory/tls_globals.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/simulation_entity_types.h"
#include "tag_files/tag_groups.h"
#include "game/game_engine_kill_flags_types.h"
#include "math/real_math_globals.h"
#include "game/game_time_inline.h"
#include "math/real_math_types.h"
#include "memory/data_types.h"
#include "memory/static_arrays.h"
#include "cseries/cseries_wrapped.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "game/player_traits.h"
#include "objects/object_iterator.h"
#include "objects/object_placement.h"
#include "objects/object_header.h"
#include "items/multiplayer_weapon_tracker.h"
#include "game/game_engine.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_engine_notifications.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "units/units.h"
#include "units/unit_types.h"
#include "ai/weapon_datum_types.h"
#include "items/weapon_definitions.h"
#include "items/item_types.h"
#include "objects/object_definitions.h"
#include "game/player_absolute_index.h"
#include "game/game_engine_spawn_influencer.h"
#include "game/player_types.h"
#include "game/game_engine_event_data.h"
#include "cache/cache_files.h"
#include "game/game_engine_oddball.h"
#include "game/game_engine_interface_state_types.h"
#include "interface/chud/chud_user_data_types.h"
#include "game/game_results_event_carry_types.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_globals_storage.h"
#include "interface/chud/chud_navpoint_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"
#include "objects/object_types.h"
#include "game/game_engine_default.h"
#include <math.h>
#include <string.h>
#include "game/game_engine_oddball_variant.h"
#include "game/game_results_types.h"
#include "game/game_results.h"
#include "game/game_engine_slayer_events.h"
#include "game/player_in_game_iterator.h"
#include "simulation/game_interface/simulation_game_engine_oddball.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"

// @address 0x8e6420 ?oddball_variant@@3PAVc_game_engine_oddball_variant@@A
#if !defined(_XBOX) || defined(__clang__)
// The shared .bss pool that holds the game-engine variant pointers cannot take a native definition on the
// Xbox link (wpl: shared BSS range), so this unit owns the one external definition for the port.
c_game_engine_oddball_variant *oddball_variant;
#endif
// @address 0x2fddc8 ?assemble_spawn_influencers_for_player@c_oddball_engine@@UBAXJPAUs_netgame_goal_influencer@@PAJ@Z
// @address 0x2fd398 ?emit_game_start_event@c_oddball_engine@@UBAXJ@Z
// @address 0x2fdbb0 ?player_killed_player@c_oddball_engine@@UBAXJJJ_NV?$c_flags@W4e_game_engine_kill_flags@@J$0BI@@@J@Z

class c_oddball_object_iterator : public c_object_iterator_base {
public:
    void begin(unsigned long type_mask, unsigned long header_mask, unsigned long match_flags)
    {
        object_iterator_begin_internal(type_mask, header_mask, match_flags);
    }
    bool next() { return object_iterator_next_with_match_flags_internal(); }
};

// @address 0x421e0 ??_7c_oddball_engine@@6B@
// @address 0x7bd474 ?internal_oddball_engine@@3Vc_oddball_engine@@A
c_oddball_engine internal_oddball_engine;

// @address 0x55abc8 ?get_type@c_oddball_engine@@UBAJXZ
long c_oddball_engine::get_type() const
{
    return _game_engine_type_oddball;
}

// @address 0x55abc8 ?get_simulation_entity_type@c_oddball_engine@@UBA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_oddball_engine::get_simulation_entity_type() const
{
    return _simulation_entity_type_oddball_engine_globals;
}

// @address 0x1c3400 ?enable_tied_leader_messages@c_oddball_engine@@UBA_NXZ
bool c_oddball_engine::enable_tied_leader_messages() const
{
    return false;
}

namespace {
static __forceinline bool player_has_ball(long player_index)
{
    return game_engine_get_carried_multiplayer_weapon_index(player_index, _weapon_multiplayer_type_oddball_ball) != -1;
}
}

// @address 0x2fd2d0 ?get_score_string@c_oddball_engine@@UBAXJPAV?$c_static_wchar_string@$0BAA@@@@Z
void c_oddball_engine::get_score_string(long score, c_static_wchar_string<256> *score_string) const
{
    score_string->print(L"%d", score);
}

// @address 0x2fd2e8 ?initialize_for_new_map@c_oddball_engine@@UBA_NXZ
bool c_oddball_engine::initialize_for_new_map() const
{
    game_options *options = &((game_globals_storage *)tls_game_globals())->options;
    c_game_variant *variant = (options->game_mode == _game_mode_multiplayer) ? &options->multiplayer_variant : 0;
    variant->get_active_variant()->can_be_cast_to(_game_engine_type_oddball, (const void **)&oddball_variant);
    memset(get_oddball_globals(), 0, sizeof(s_oddball_globals));
    oddball_reset_all();
    return 1;
}

// @address 0x2fd9e0 ?get_hud_interface_state@c_oddball_engine@@UBAXJPAUgame_engine_interface_state@@@Z
void c_oddball_engine::get_hud_interface_state(long player_index, game_engine_interface_state *interface_state) const
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        long index = iterator.m_player_iterator.m_iterator.index;
        if (!player_has_ball(index))
            continue;
        long team_index = iterator.m_player_iterator.m_datum->configuration.host.team_index;
        if (team_index == ((player_datum *)tls_player_data()->data)[datum_index_to_absolute_index(player_index)].configuration.host.team_index)
        {
            interface_state->friendly_has_possession_marker = true;
            continue;
        }
        if (game_engine_has_teams() && team_index == interface_state->enemy_team_or_player_index)
        {
            interface_state->enemy_has_possession_marker = true;
            continue;
        }
        if (game_engine_has_teams())
            continue;
        if (index != interface_state->enemy_team_or_player_index)
            continue;
        interface_state->enemy_has_possession_marker = true;
    }
}

// @address 0x2fdac8 ?apply_game_engine_traits_for_player@c_oddball_engine@@UBAXJPAVc_player_traits@@@Z
void c_oddball_engine::apply_game_engine_traits_for_player(long player_index, c_player_traits *player_traits) const
{
    if (game_engine_get_carried_multiplayer_weapon_index(player_index, _weapon_multiplayer_type_oddball_ball) != -1)
        player_traits->set((const c_player_traits *)oddball_variant->get_carrier_traits(), false);
}

void c_oddball_engine::dispose_from_old_map() const
{
    oddball_variant = 0;
}

// @address 0x2fd388 ?prepare_for_new_state@c_oddball_engine@@UBAXJ@Z
void c_oddball_engine::prepare_for_new_state(long new_state) const
{
    if ((new_state != _game_engine_state_in_round)) return;
    oddball_reset_all();
    return;
}

bool c_oddball_engine::should_auto_pickup_weapon(long player_index, long weapon_index) const
{
    bool result = false;
    if (oddball_variant->get_auto_ball_pickup())
    {
        if (weapon_index != -1)
        {
            weapon_datum *weapon = OBJECT_GET(weapon_index, weapon_datum, _object_mask_weapon);
            result = TAG_GET('weap', weapon_definition, weapon->definition_index)->multiplayer_weapon_type == _weapon_multiplayer_type_oddball_ball;
        }
    }
    return result;
}

// unnamed vtable slot (allow_weapon_pickup on c_oddball_engine): calls the base engine's method when the weapon has no multiplayer identifier
// @address 0x2fd490 ?allow_weapon_pickup@c_oddball_engine@@UBA_NJJ@Z
bool c_oddball_engine::allow_weapon_pickup(long player_index, long weapon_index) const
{
    bool result = true;
    if (OBJECT_GET(weapon_index, weapon_datum, _object_mask_weapon)->multiplayer_weapon_identifier == -1)
        result = c_game_engine::allow_weapon_pickup(player_index, weapon_index);
    return result;
}

namespace {
static __forceinline unsigned char oddball_object_get_type(long object_index)
{
    return object_header_get(object_index)->object_type;
}
static __forceinline float oddball_game_ticks_to_seconds(float ticks)
{
    return ticks * game_tick_length();
}
}

float c_oddball_engine::compute_object_function(long object_index, long function_name) const
{
    float result = 0.0f;
    if (oddball_variant->get_ball_effect_enabled() && function_name == _string_id_global__oddball_effect
        && oddball_object_get_type(object_index) == _object_type_weapon)
    {
        weapon_datum *weapon = OBJECT_GET(object_index, weapon_datum, _object_mask_weapon);
        long ball_index = weapon->multiplayer_weapon_identifier;
        if (ball_index != -1)
        {
            const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)ball_index);
            long drop_ticks = get_oddball_globals()->ball_last_held_time[ball_index];
            if (tracker->owner_player_index != -1)
                result = 1.0f;
            else if (drop_ticks == -1)
                result = 0.0f;
            else
            {
                float elapsed = oddball_game_ticks_to_seconds((float)(game_time_get() - drop_ticks));
                result = 1.0f - elapsed / 2.0f;
                result = (result > 0.0f ? result : 0.0f) < 1.0f ? (result > 0.0f ? result : 0.0f) : 1.0f;
            }
        }
    }
    return result;
}

void c_oddball_engine::emit_game_start_event(long player_index) const
{
    bool predicted = false;
    if ((((game_globals_storage *)tls_game_globals())->options.game_simulation == _game_simulation_distributed_client))
        predicted = true;
    if (predicted == 0)
    {
        s_game_engine_event_data e;
        e.event = _game_engine_oddball_event_game_start;
        e.event_quantity = 0;
        e.audience_player_index = player_index;
        e.event_type = _game_engine_event_type_oddball;
        e.event_identifier = -1;
        e.cause_player_index = -1;
        e.cause_team_index = -1;
        e.effect_player_index = -1;
        e.effect_team_index = -1;
        e.territory_index = -1;
        game_engine_send_event(&e);
    }
}
// @address 0x2fd608 ?multiplayer_weapon_picked_up@c_oddball_engine@@UBAXJJ@Z
void c_oddball_engine::multiplayer_weapon_picked_up(long picked_weapon_index, long unit_index) const
{
    int ball_slot;
    unit_datum *picker_unit;
    int cause_player;
    unsigned char is_predicted;
    s_game_engine_event_data e;
    is_predicted = 0;
    ball_slot = OBJECT_GET(picked_weapon_index, weapon_datum, _object_mask_weapon)->multiplayer_weapon_identifier;
    if (((game_globals_storage *)tls_game_globals())->options.game_simulation == _game_simulation_distributed_client)
        is_predicted = true;
    if (is_predicted) return;
    if (((unsigned int)ball_slot > 4)) return;
    get_oddball_globals()->ball_second_timer[ball_slot] = game_tick_rate();
    if ((unit_index == -1)) return;
    picker_unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if ((picker_unit->unit.player_index == -1)) return;
    e.event_type = _game_engine_event_type_oddball; e.event = _game_engine_oddball_event_ball_picked_up;
    e.event_identifier = -1;
    e.audience_player_index = -1;
    e.cause_player_index = -1;
    e.cause_team_index = -1;
    e.effect_player_index = -1;
    e.effect_team_index = -1;
    e.event_quantity = 0;
    e.territory_index = -1;
    cause_player = picker_unit->unit.player_index;
    e.cause_player_index = cause_player;
    e.cause_team_index = ((player_datum
        *)tls_player_data()->data)[datum_index_to_absolute_index(cause_player)].configuration.host.team_index;
    game_engine_send_event(&e);
    return;
}
// @address 0x2fd730 ?multiplayer_weapon_dropped@c_oddball_engine@@UBAXJJ@Z
void c_oddball_engine::multiplayer_weapon_dropped(long dropped_weapon_index, long unit_index) const
{
    int ball_slot;
    unit_datum *unit_object;
    int cause_player;
    int index;
    unsigned char is_predicted;
    s_game_engine_event_data drop_event;
    is_predicted = 0;
    ball_slot = OBJECT_GET(dropped_weapon_index, weapon_datum, _object_mask_weapon)->multiplayer_weapon_identifier;
    if (((game_globals_storage *)tls_game_globals())->options.game_simulation == _game_simulation_distributed_client)
        is_predicted = true;
    if (is_predicted) return;
    if (((unsigned int)ball_slot > 4)) return;
    if (unit_index != -1)
    {
        unit_object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
        if (unit_object->unit.player_index != -1)
        {
    drop_event.cause_player_index = -1;
    drop_event.cause_team_index = -1;
    drop_event.event_identifier = -1;
    drop_event.audience_player_index = -1;
    drop_event.effect_player_index = -1;
    drop_event.event_type = _game_engine_event_type_oddball;
    drop_event.effect_team_index = -1;
    drop_event.territory_index = -1;
    drop_event.event = _game_engine_oddball_event_ball_dropped;
    drop_event.event_quantity = 0;
    cause_player = unit_object->unit.player_index;
    index = datum_index_to_absolute_index(cause_player);
    drop_event.cause_player_index = cause_player;
    drop_event.cause_team_index = ((player_datum *)tls_player_data()->data)[index].configuration.host.team_index;
    game_engine_send_event(&drop_event);
        }
    }
    get_oddball_globals()->ball_second_timer[ball_slot] = -1;
    return;
}
static __forceinline item_datum *oddball_nav_object_get(long index)
{
    return OBJECT_GET(index, item_datum, _object_mask_all);
}
// @address 0x2fd838 ?submit_nav_points@c_oddball_engine@@UBAXJJ@Z
void c_oddball_engine::submit_nav_points(long user_index, long named_player_index) const
{
    for (long ball_index = 0; ball_index < 5; ++ball_index) {
        const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)ball_index);
        if (tracker && tracker->weapon_index != -1 && tracker->owner_player_index == -1) {
            s_chud_navpoint navpoint;
            long index = tracker->weapon_index;
            navpoint.navpoint_identifier = index;
            navpoint.alpha = 1.0f;
            navpoint.flags = (FLAG(_chud_navpoint_draw_offscreen_bit) | FLAG(_chud_navpoint_show_on_motion_sensor_bit));
            navpoint.arrow_type = _chud_navpoint_arrow_type_objective;
            navpoint.icon_type = _chud_navpoint_icon_type_skull;
            navpoint.color_type = _chud_navpoint_color_type_neutral;
            navpoint.navpoint_text[0] = 0;
            item_datum *object = oddball_nav_object_get(index);
            if (object->inventory_state) unit_get_head_position(object->inventory_unit_index, &navpoint.position_worldspace);
            else
            {
                const long *src = (const long *)&object->object.bounding_sphere_center;
                long *dst = (long *)&navpoint.position_worldspace;
                *dst++ = *src++;
                long y = *src++;
                long z = *src;
                *(dst + 1) = z;
                *dst = y;
            }
            if ((unsigned long)user_index <= 3)
                chud_persistent_user_data()[user_index].m_navpoint_manager.submit_navpoint(&navpoint);
        }
    }
    c_game_engine::submit_nav_points(user_index, named_player_index);
}

bool c_oddball_engine::build_player_nav_point(long user_index, long target_player_index, long named_player_index, bool name_only,
    s_chud_navpoint *navpoint) const
{
    bool result = c_game_engine::build_player_nav_point(user_index, target_player_index, named_player_index, name_only, navpoint);
    if (result && game_engine_get_carried_multiplayer_weapon_index(target_player_index, _weapon_multiplayer_type_oddball_ball) != -1)
    {
        navpoint->icon_type = _chud_navpoint_icon_type_skull;
        if (navpoint->arrow_type == -1)
            navpoint->arrow_type = _chud_navpoint_arrow_type_enemy;
        navpoint->flags |= FLAG(_chud_navpoint_draw_offscreen_bit);
    }
    return result;
}

long c_oddball_engine::get_player_state_index(long player_index, bool *state_is_overridable) const
{
    long result = -1;
    *state_is_overridable = true;
    if (player_has_ball(player_index))
        result = 15;
    return result;
}

void c_oddball_engine::assemble_spawn_influencers_for_player(long player_index,
    s_netgame_goal_influencer *influencers, long *in_out_count) const
{
    int weapon_id = 0;
    *in_out_count = 0;
    while (true) {
        const s_multiplayer_weapon_tracker *weapon = game_engine_multiplayer_weapon_get((short)weapon_id);
        long *count = in_out_count;
        if (weapon != 0 && weapon->weapon_index != -1) {
            influencers[*count].type = _spawn_influencer_type_oddball;
            influencers[*count].object_index = weapon->weapon_index;
            *count = *count + 1;
        }
        if (*count == 0x10)
            break;
        weapon_id = weapon_id + 1;
        if (5 <= weapon_id)
            return;
    }
}

void c_oddball_engine::build_simulation_baseline(long state_data_size, void *state_data) const
{
    s_oddball_engine_state_data *state = (s_oddball_engine_state_data *)state_data;
    memset(state, 0, sizeof(*state));
    build_global_baseline((s_game_engine_state_data *)state);
    short no_player = -1;
    state->ball_owner_player_absolute_index.set_all(no_player);
}

void c_oddball_engine::build_simulation_update(unsigned long *update_mask, long state_data_size, void *state_data) const
{
    s_oddball_engine_state_data *state = (s_oddball_engine_state_data *)state_data;
    unsigned long changed = 0;
    unsigned long base_mask = *update_mask & k_simulation_game_engine_update_mask;
    if (base_mask)
        build_global_update(base_mask, &changed, (s_game_engine_state_data *)state);
    if (*update_mask & FLAG(_simulation_oddball_update_spawn_timers_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
        {
            if (state->ball_spawn_timer[ball_index] != get_oddball_globals()->ball_spawn_timer[ball_index])
            {
                state->ball_spawn_timer[ball_index] = get_oddball_globals()->ball_spawn_timer[ball_index];
                changed |= FLAG(_simulation_oddball_update_spawn_timers_bit);
            }
        }
    }
    if (*update_mask & FLAG(_simulation_oddball_update_spawn_positions_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
        {
            if (!(fabs(state->ball_spawn_position[ball_index].x - get_oddball_globals()->ball_spawn_position[ball_index].x) < 0.0001f &&
                  fabs(state->ball_spawn_position[ball_index].y - get_oddball_globals()->ball_spawn_position[ball_index].y) < 0.0001f &&
                  fabs(state->ball_spawn_position[ball_index].z - get_oddball_globals()->ball_spawn_position[ball_index].z) < 0.0001f))
            {
                state->ball_spawn_position[ball_index] = get_oddball_globals()->ball_spawn_position[ball_index];
                changed |= FLAG(_simulation_oddball_update_spawn_positions_bit);
            }
        }
    }
    if (*update_mask & FLAG(_simulation_oddball_update_reset_timers_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
        {
            if (state->ball_reset_timer[ball_index] != get_oddball_globals()->ball_reset_timer[ball_index])
            {
                state->ball_reset_timer[ball_index] = get_oddball_globals()->ball_reset_timer[ball_index];
                changed |= FLAG(_simulation_oddball_update_reset_timers_bit);
            }
        }
    }
    if (*update_mask & FLAG(_simulation_oddball_update_ownership_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
        {
            long player_index = get_oddball_globals()->ball_owner_player_index[ball_index] == -1 ? -1 :
                (unsigned short)get_oddball_globals()->ball_owner_player_index[ball_index];
            if (state->ball_owner_player_absolute_index[ball_index] != player_index)
            {
                state->ball_owner_player_absolute_index[ball_index] = (short)player_index;
                changed |= FLAG(_simulation_oddball_update_ownership_bit);
            }
            if (state->ball_second_count[ball_index] != get_oddball_globals()->ball_second_count[ball_index])
            {
                state->ball_second_count[ball_index] = get_oddball_globals()->ball_second_count[ball_index];
                changed |= FLAG(_simulation_oddball_update_ownership_bit);
            }
        }
    }
    *update_mask = changed;
}

bool c_oddball_engine::apply_simulation_update(unsigned long update_mask, long state_data_size, const void *state_data) const
{
    const s_oddball_engine_state_data *state = (const s_oddball_engine_state_data *)state_data;
    bool success = true;
    unsigned long base_mask = update_mask & k_simulation_game_engine_update_mask;
    if (base_mask)
    {
        bool base_success = apply_global_update(base_mask, (const s_game_engine_state_data *)state);
        success = success && base_success;
    }
    if (update_mask & FLAG(_simulation_oddball_update_spawn_timers_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
            get_oddball_globals()->ball_spawn_timer[ball_index] = state->ball_spawn_timer[ball_index];
    }
    if (update_mask & FLAG(_simulation_oddball_update_spawn_positions_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
            get_oddball_globals()->ball_spawn_position[ball_index] = state->ball_spawn_position[ball_index];
    }
    if (update_mask & FLAG(_simulation_oddball_update_reset_timers_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
            get_oddball_globals()->ball_reset_timer[ball_index] = state->ball_reset_timer[ball_index];
    }
    if (update_mask & FLAG(_simulation_oddball_update_ownership_bit))
    {
        for (long ball_index = 0; ball_index < 5; ++ball_index)
        {
            void *player = datum_try_and_get_absolute(tls_player_data(), state->ball_owner_player_absolute_index[ball_index]);
            long player_index = -1;
            if (player)
                player_index = player_index_from_absolute_player_index(state->ball_owner_player_absolute_index[ball_index]);
            get_oddball_globals()->ball_owner_player_index[ball_index] = player_index;
            get_oddball_globals()->ball_second_count[ball_index] = state->ball_second_count[ball_index];
        }
    }
    return success;
}

// @address 0x2fe490 ?oddball_ball_is_away_from_spawn_position@@YA_NJ@Z
bool oddball_ball_is_away_from_spawn_position(long ball_index)
{
    const s_multiplayer_weapon_tracker *entry = game_engine_multiplayer_weapon_get((short)ball_index);
    bool result = false;
    if (entry != 0 && entry->weapon_index != -1 && entry->owner_unit_index == -1) {
        real_point3d pos;
        object_get_origin(entry->weapon_index, &pos);
        real_point3d *ref = &get_oddball_globals()->ball_spawn_position[ball_index];
        float dx = ref->x - pos.x;
        float dz = ref->z - pos.z;
        float dy = ref->y - pos.y;
        float d = dx * dx;
        d = d + dz * dz;
        d = d + dy * dy;
        if (d > 0.25f)
            result = true;
    }
    return result;
}

// @address 0x2fe9f0 ?oddball_reset_ball@@YA_NJ@Z
bool oddball_reset_ball(long ball_index)
{
    const s_multiplayer_weapon_tracker *weapon = game_engine_multiplayer_weapon_get((short)ball_index);
    bool result = false;
    if (weapon && weapon->weapon_index != -1) {
        real_point3d position;
        long spawn_index;
        long parent_index;
        if (oddball_find_ball_spawn_position(ball_index, &position, &spawn_index, &parent_index)) {
            game_engine_multiplayer_weapon_reset(weapon->weapon_index, &position);
            object_attach_to_marker(parent_index, _string_id_game_engine__spawn, weapon->weapon_index, _string_id_game_engine__spawn);
            ::simulation_action_object_update(weapon->weapon_index, FLAG(_simulation_object_update_parent_bit));
            s_game_engine_globals *globals = tls_game_engine_globals();
            globals->oddball.ball_reset_timer[ball_index] = 0;
            globals->oddball.ball_spawn_position[ball_index] = position;
            simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_spawn_positions_bit) | FLAG(_simulation_oddball_update_reset_timers_bit));
            result = true;
        }
    }
    return result;
}

void c_oddball_engine::player_killed_player(
    long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire, c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count) const
{
    long absolute_index = datum_index_to_absolute_index(killing_player_index);
    long kill_points = oddball_variant->m_kill_points;
    long ball_kill_points = oddball_variant->m_ball_kill_points;
    long carrier_kill_points = oddball_variant->m_carrier_kill_points;
    game_engine_player_killed_player((void *)this, killing_player_index, killing_object_index, dead_player_index, friendly_fire, special_kill_flags, consecutive_kill_count);
    if (kill_points && !friendly_fire && killing_player_index != -1 && killing_player_index != dead_player_index)
        game_engine_adjust_player_score(killing_player_index, kill_points);
    if (game_engine_get_carried_multiplayer_weapon_index(dead_player_index, _weapon_multiplayer_type_oddball_ball) != -1 && !friendly_fire && killing_player_index != -1 && killing_player_index != dead_player_index)
    {
        long team = game_engine_has_teams() ? ((player_datum *)tls_player_data()->data)[absolute_index].configuration.host.team_index : -1;
        game_results_statistic_increment(absolute_index, (e_game_team)team, _game_results_statistic_oddball_ball_carrier_kills, 1);
        if (carrier_kill_points)
            game_engine_adjust_player_score(killing_player_index, carrier_kill_points);
    }
    if (killing_player_index != -1 && !friendly_fire && killing_player_index != dead_player_index && game_engine_get_carried_multiplayer_weapon_index(killing_player_index, _weapon_multiplayer_type_oddball_ball) != -1 &&
        ((((unsigned long)special_kill_flags & 1) != 0) || (unsigned char)(((unsigned long)special_kill_flags >> _game_engine_special_kill_assassination_bit) & 1) != 0))
    {
        long team = game_engine_has_teams() ? ((player_datum *)tls_player_data()->data)[absolute_index].configuration.host.team_index : -1;
        game_results_statistic_increment(absolute_index, (e_game_team)team, _game_results_statistic_oddball_kills_with_ball, 1);
        int event = 0;
        ::game_engine_award_medal(_game_results_medal_oddball_carrier_kill_player, absolute_index, killing_player_index, dead_player_index, (int *)(&event));
        if (ball_kill_points)
            game_engine_adjust_player_score(killing_player_index, ball_kill_points);
    }
}

// @address 0x2fe378 oddball_update_score
extern "C" void oddball_update_score(long carrying_player_index)
{
    short points = oddball_variant->m_carrying_points;
    if (points == 0 || carrying_player_index == -1)
        return;
    long old_score = player_get_composite_score(carrying_player_index);
    game_engine_adjust_player_score(carrying_player_index, points);
    long new_score = player_get_composite_score(carrying_player_index);
    if (old_score == new_score)
        return;
    long score_to_win = game_engine_get_score_to_win_round();
    long event_index = -1;
    if (score_to_win > 10 && score_to_win - new_score == 10)
        event_index = _game_engine_oddball_event_10_points_remaining;
    if (score_to_win > 25 && score_to_win - new_score == 25)
        event_index = _game_engine_oddball_event_25_points_remaining;
    if (score_to_win > 50 && score_to_win - new_score == 50)
        event_index = _game_engine_oddball_event_50_points_remaining;
    else if (event_index == -1)
        return;
    s_game_engine_event_data event;
    event.event_type = _game_engine_event_type_oddball;
    event.event = event_index;
    event.event_identifier = -1;
    event.audience_player_index = -1;
    event.cause_team_index = -1;
    event.effect_player_index = -1;
    event.effect_team_index = -1;
    event.event_quantity = 0;
    event.cause_player_index = carrying_player_index;
    event.territory_index = -1;
    event.cause_team_index = ((player_datum
        *)tls_player_data()->data)[datum_index_to_absolute_index(carrying_player_index)].configuration.host.team_index;
    game_engine_send_event(&event);
}

void oddball_update_ball(long ball_index)
{
    const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)ball_index);
    long carrier_player_index = -1;
    if (tracker && tracker->weapon_index != -1)
    {
        carrier_player_index = tracker->owner_player_index;
        weapon_datum *ball = OBJECT_GET(tracker->weapon_index, weapon_datum, _object_mask_all);
        get_oddball_globals()->ball_spawn_timer[ball_index] = 0;
        simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_spawn_timers_bit));
        if (carrier_player_index == -1 && oddball_ball_is_away_from_spawn_position(ball_index))
        {
            long return_ticks = game_tick_rate() * oddball_variant->m_ball_inactive_respawn_delay;
            short *timer = &get_oddball_globals()->ball_reset_timer[ball_index];
            long ticks = *timer + 1;
            if (ticks > return_ticks)
                ticks = return_ticks;
            *timer = (short)ticks;
            simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_reset_timers_bit));
            if (get_oddball_globals()->ball_reset_timer[ball_index] >= return_ticks &&
                ball->item.object.parent_object_index == -1 &&
                (unsigned char)((ball->item.object.flags >> _object_connected_to_map_bit) & 1) &&
                oddball_reset_ball(ball_index))
            {
                s_game_engine_event_data event;
                event.event_identifier = -1;
                event.audience_player_index = -1;
                event.cause_player_index = -1;
                event.cause_team_index = -1;
                event.effect_player_index = -1;
                event.event_type = _game_engine_event_type_oddball;
                event.event = _game_engine_oddball_event_ball_reset;
                event.effect_team_index = -1;
                event.event_quantity = 0;
                event.territory_index = -1;
                game_engine_send_event(&event);
            }
        }
        else
        {
            get_oddball_globals()->ball_reset_timer[ball_index] = 0;
            simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_reset_timers_bit));
        }

        if (carrier_player_index == -1)
        {
            if (game_engine_game_object_has_fallen_too_far(tracker->weapon_index))
                object_delete(tracker->weapon_index);
        }
        else
        {
            get_oddball_globals()->ball_last_held_time[ball_index] = game_time_get();
        }
    }

    if (get_oddball_globals()->ball_owner_player_index[ball_index] != carrier_player_index)
    {
        get_oddball_globals()->ball_owner_player_index[ball_index] = carrier_player_index;
        get_oddball_globals()->ball_second_count[ball_index] = 0;
        get_oddball_globals()->ball_second_timer[ball_index] = (signed char)game_tick_rate();
        simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_ownership_bit));
    }

    get_oddball_globals()->ball_second_timer[ball_index]--;
    if (get_oddball_globals()->ball_second_timer[ball_index] <= 0)
    {
        get_oddball_globals()->ball_second_timer[ball_index] = (signed char)game_tick_rate();
        get_oddball_globals()->ball_second_count[ball_index] = (get_oddball_globals()->ball_second_count[ball_index] + 1) % 120;
        simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_ownership_bit));
        if (carrier_player_index != -1)
        {
            game_results_insert_carry_event(carrier_player_index, _game_results_event_carry_type_ball, tracker->multiplayer_weapon_identifier);
            long absolute_player_index = datum_index_to_absolute_index(carrier_player_index);
            long team_index = game_engine_has_teams() ? ((player_datum
                *)tls_player_data()->data)[absolute_player_index].configuration.host.team_index : -1;
            game_results_statistic_increment(absolute_player_index, (e_game_team)team_index,
                _game_results_statistic_oddball_time_with_ball, 1);
        }
        if (game_engine_in_round())
            oddball_update_score(carrier_player_index);
    }
}
static __forceinline float oddball_spawn_distance_squared(const real_point3d &a, const real_point3d &b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + (z * z + y * y);
}
// @address 0x2fe560 ?oddball_find_ball_spawn_position@@YA_NJPATreal_point3d@@PAJ1@Z
bool oddball_find_ball_spawn_position(long ball_index, real_point3d *point, long *weapon_definition_index, long *spawn_point_object_index)
{
    bool result = false;
    long candidates[8];
    long count = 0, priority = 0x7fffffff;
    c_oddball_object_iterator iterator;
    iterator.begin(_object_mask_oddball_spawn_location, 0, FLAG(_multiplayer_object_oddball_spawn_location_bit));
    while (iterator.next()) {
        long index = iterator.get_index();
        object_datum *object = (object_datum *)object_try_and_get_and_verify_type(index, _object_mask_all);
        if (!object || object->multiplayer.offset == -1) continue;
        s_multiplayer_object_properties *properties = (s_multiplayer_object_properties *)((char *)object +
            object->multiplayer.offset);
        if (!properties || properties->type.get() != _oddball_spawn_location) continue;
        long object_priority = properties->spawn_order;
        if (object_priority > priority) continue;
        bool available = true;
        real_point3d position;
        object_get_origin(index, &position);
        for (long ball = 0; ball < 5; ball++) {
            const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)ball);
            if (tracker && tracker->weapon_index != -1 && tracker->owner_unit_index == -1) {
                const real_point3d *spawn = &get_oddball_globals()->ball_spawn_position[ball];
                real_point3d ball_origin;
                object_get_origin(tracker->weapon_index, &ball_origin);
                if (oddball_spawn_distance_squared(*spawn, ball_origin) < 0.25f && oddball_spawn_distance_squared(*spawn,
                    position) < 0.010000001f) {
                    available = false;
                    break;
                }
            }
        }
        if (available) {
            if (object_priority < priority) { count = 0; priority = object_priority; }
            else if (count >= sizeof(candidates) / sizeof(candidates[0])) break;
            candidates[count++] = index;
        }
    }
    if (count > 0) {
        short selected = (short)(((random_seed_next(tls_random_seed()) >> 16) * (short)count) >> 16);
        long index = candidates[selected];
        object_datum *object = OBJECT_GET(candidates[selected], object_datum, _object_mask_all);
        s_multiplayer_object_properties_definition *attachment = (s_multiplayer_object_properties_definition *)TAG_GET('obje',
            _object_definition, object->definition_index)->multiplayer_object.address;
        if (attachment->spawned_object_reference.index != -1 && attachment->spawned_object_reference.group_tag == 0x77656170) {
            object_get_origin(index, point);
            *weapon_definition_index = attachment->spawned_object_reference.index;
            if (spawn_point_object_index) *spawn_point_object_index = index;
            result = true;
        }
    }
    return result;
}

// @address 0x2fe840 ?oddball_reset_all@@YAXXZ
void oddball_reset_all(void)
{
    bool predicted = false;
    if (((game_globals_storage *)tls_game_globals())->options.game_simulation == _game_simulation_distributed_client)
        predicted = true;
    if (predicted == 0) {
        game_engine_multiplayer_weapons_delete_all();
        get_oddball_globals()->ball_spawn_timer.set_all(0);
        get_oddball_globals()->ball_spawn_position.set_all(*global_origin3d);
        get_oddball_globals()->ball_reset_timer.set_all(0);
        get_oddball_globals()->ball_owner_player_index.set_all(-1);
        get_oddball_globals()->ball_second_timer.set_all(0);
        get_oddball_globals()->ball_second_count.set_all(0);
    }
    get_oddball_globals()->ball_last_held_time.set_all(-1);
}

static __forceinline bool oddball_game_is_predicted()
{
    bool result = false;
    if (((game_globals_storage *)tls_game_globals())->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

// @address 0x2fdb20 ?update@c_oddball_engine@@UBAXXZ
void c_oddball_engine::update() const
{
    if (!oddball_game_is_predicted()) {
        long ball_count = oddball_variant->get_ball_count();
        for (long ball_index = 0; ball_index < ball_count; ball_index++) {
            oddball_create_ball(ball_index);
            oddball_update_ball(ball_index);
        }
    }
}

static __forceinline void game_engine_oddball_initialize_event(long type, long index, s_game_engine_event_data *event)
{
    event->event_type = type; event->event = index;
    event->event_identifier = -1; event->audience_player_index = -1; event->cause_player_index = -1; event->cause_team_index = -1;
    event->effect_player_index = -1; event->effect_team_index = -1; event->event_quantity = 0; event->territory_index = -1;
}
static __forceinline long oddball_game_seconds_integer_to_ticks(long seconds)
{
    return seconds * game_tick_rate();
}
// @address 0x2feae0 ?oddball_create_ball@@YAXJ@Z
void oddball_create_ball(long ball_index)
{
    const s_multiplayer_weapon_tracker *weapon = game_engine_multiplayer_weapon_get((short)ball_index);
    if (weapon != 0 && weapon->weapon_index != -1) {
        get_oddball_globals()->ball_spawn_timer[ball_index] = 0;
        simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_spawn_timers_bit));
        return;
    }
    long respawn_ticks = oddball_game_seconds_integer_to_ticks(oddball_variant->get_ball_spawn_delay());
    long timer = get_oddball_globals()->ball_spawn_timer[ball_index] + 1;
    if (timer > respawn_ticks)
        timer = respawn_ticks;
    get_oddball_globals()->ball_spawn_timer[ball_index] = timer;
    simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_spawn_timers_bit));
    if (get_oddball_globals()->ball_spawn_timer[ball_index] >= respawn_ticks) {
        long weapon_definition;
        real_point3d position;
        long parent_index;
        if (oddball_find_ball_spawn_position(ball_index, &position, &weapon_definition, &parent_index)) {
            object_placement_data placement;
            object_placement_data_new(&placement, weapon_definition, -1, 0);
            placement.position = position;
            long object_index = object_new(&placement);
            if (object_index != -1) {
                get_oddball_globals()->ball_reset_timer[ball_index] = 0;
                get_oddball_globals()->ball_spawn_position[ball_index] = position;
                simulation_action_game_engine_globals_update(FLAG(_simulation_oddball_update_spawn_positions_bit) | FLAG(_simulation_oddball_update_reset_timers_bit));
                game_engine_multiplayer_weapon_register(object_index, (short)ball_index);
                object_attach_to_marker(parent_index, _string_id_game_engine__spawn, object_index, _string_id_game_engine__spawn);
                s_game_engine_event_data event;
                event.event_type = _game_engine_event_type_oddball; event.event = _game_engine_oddball_event_ball_spawned;
                event.event_identifier = -1; event.audience_player_index = -1; event.cause_player_index = -1; event.cause_team_index = -1;
                event.effect_player_index = -1; event.effect_team_index = -1; event.event_quantity = 0; event.territory_index = -1;
                game_engine_send_event(&event);
                simulation_action_object_create(object_index);
            }
        }
    }
}
