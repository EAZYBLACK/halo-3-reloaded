#include "items/weapon_part_index_types.h"
#if !defined(_XBOX) || defined(__clang__)
#if !defined(_XBOX) || defined(__clang__)
#include "tag_files/string_ids.h"
#include "networking/campaign_gameplay.h"
#endif
#include "main/port_diagnostics.h"
#endif
// blamlibxbox/players.obj: from the records 0x8b370 0x8b418 0x98870 0x993f0 0xa06a0 0xa06d0 0xa0738 0xa08c0 0xa0a58 0xa1970 0xa33d8 0xa3830 0xa70c0 0xa7970 0xa79f8 0xa8208 0xa82b8 0xa8458 0xa86b0 0xd5478 0xd5bc8 0xf68c0 0xfc278 0x111498 0x117850 0x117ff8 0x131c80 0x1d7568 0x1d7578 0x1d7628 0x1d7670 0x1d7760 0x1d77c8 0x1d7868 0x1d7ae0 0x1d7c38 0x1d7cc0 0x1d7fd8 0x1d8130 0x1d8198 0x1d82b8 0x1d87d8 0x1d8af0 0x1d8bc0 0x1d8e38 0x1d91d0 0x1d9370 0x1d9478 0x1d9960 0x1d9aa0 0x1d9b70 0x1d9bd8 0x1d9c98 0x1d9df8 0x1d9ec8 0x1da0b8 0x1da3e0 0x1da4a0 0x1da9a0 0x1dab48 0x1dabd0 0x1dad90 0x1dae10 0x1db0e0 0x1dc288 0x1dc410 0x1dc448 0x1dc610 0x1dc728 0x1dc878 0x1dcd40 0x1dd280 0x1dd388 0x1dd460 0x1dd5e0 0x1dd7d8 0x1dd8d8 0x1dd9d0 0x1ddbd8 0x1ddd78 0x1dddf8 0x1de068 0x1de180 0x1de270 0x1de3a0 0x1de918 0x1dead0 0x1debe8 0x1dee60 0x1def00 0x1df078 0x1df158 0x1df410 0x1df5d8 0x1df760 0x1df898 0x1dfaf0 0x1e0460 0x1e0650 0x1e0738 0x1e0818 0x1e08b8 0x1e0958 0x1e0978 0x1e0a18 0x1e0a30 0x1f71c8 0x1f71d8 0x1f7290 0x1f7370 0x1f7410 0x1f7478 0x1f74f0 0x1f7568 0x1f7648 0x1f7700 0x1f7750 0x1f7890 0x1f7930 0x1f7948 0x201440 0x282418 0x2824a0 0x2e11e0 0x380c30 0x380da8 0x3811e8 0x381688 0x381788 0x491908 0x50ab20
// @flags /TP /O2 /Oc
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "game/extended_player_colors.h"
#include "networking/network_utilities.h"
#include "game/player_control_types.h"
#include "motor/mover_action_state.h"
#include "game/player_control_deterministic_globals.h"
#include "game/campaign_bots_hooks.h"
#include "math/real_constant_pool_access.h"
#include "ai/ai_player_storage.h"
#include "cseries/global_real_argb_colors.h"
#include "interface/chud/chud_manager.h"
#include "game/player_control_globals.h"
#include "game/player_training_tls.h"
#include "memory/tls_globals.h"
#include "effects/player_effect_tls.h"
#include "effects/player_effect_globals_types.h"
#include "interface/chud/chud_user_data_types.h"
#include "units/weapon_addition_method_types.h"
#include "game/game_globals_storage.h"
#include "game/game_globals.h"
#include "game/game_time_types.h"
#include "math/real_math_globals.h"
#include "input/input_globals.h"
#include "units/unit_seat.h"
#include "math/matrix_math_types.h"
#include "memory/static_arrays.h"
#include "tag_files/tag_types.h"
#include "game/player_traits.h"
#include "game/player_types.h"
#include "objects/object_iterator.h"
#include "units/unit_types.h"
#include "units/vehicle_datum.h"
#include "items/item_types.h"
#include "units/unit_definitions.h"
#include "bink/bink_playback_types.h"
#include "cutscene/cinematic_globals_types.h"
#include "physics/havok_constants_types.h"
#include "units/unit_control.h"
#include "units/vehicle_types.h"
#include "units/action_request.h"
#include "units/unit_passenger_iterator.h"
#include "shell/shell.h"
#include "ai/ai_point3d.h"
#include "game/game_options.h"
#include "game/game_variant_inline.h"
#include "game/game_simulation_predicates.h"
#include "game/player_configuration.h"
#include "game/player_interaction.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "objects/object_types.h"
#include "simulation/player_action.h"
#include "units/motor_task.h"
#include "items/weapon_definitions.h"
#include "items/projectile_definitions.h"
#include "ai/weapon_datum_types.h"
#include "game/game_engine_scoring_globals.h"
#include "camera/observer_globals_types.h"
#include "cseries/cseries.h"
#include "game/player_mapping_inlines.h"
#include "units/unit_inventory_inline.h"
#include "math/integer_math.h"
#include "game/game_time_access.h"
#include "math/real_math_trigonometry.h"
#include "motor/mover_inline.h"
#include "cseries/bit_operations.h"
#include "cseries/crt_xdk.h"
#include <ppcintrinsics.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stddef.h>
#include "ai/actors.h"
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "game/players_globals.h"
#include "main/main_game_externs.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "scenario/scenario.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "simulation/simulation.h"
#include "sound/game_sound.h"
#include "units/units.h"
#include "ai/ai.h"
#include "ai/ai_player.h"
#include "ai/ai_reference_frame.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "camera/observer.h"
#include "devices/devices.h"
#include "game/game_engine_notifications.h"
#include "game/game_engine_player_traits.h"
#include "game/game_engine_sandbox.h"
#include "game/game_state_accessors.h"
#include "game/game_engine_spawn_influencer.h"
#include "game/game_engine_spawning.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/aim_assist.h"
#include "game/player_control.h"
#include "game/player_training.h"
#include "interface/chud/chud.h"
#include "interface/first_person_weapons.h"
#include "items/weapons.h"
#include "main/main.h"
#include "motor/motor_system.h"
#include "motor/mover.h"
#include "objects/damage.h"
#include "objects/damage_owner.h"
#include "objects/model_customization.h"
#include "objects/multiplayer_game_objects.h"
#include "objects/object_early_movers.h"
#include "physics/bsp3d.h"
#include "physics/havok.h"
#include "scenario/scenario_trigger_volumes.h"
#include "units/bipeds.h"
#include "units/vehicles.h"
#include "ai/actor_combat.h"
#include "effects/effects.h"
#include "interface/user_interface_controller.h"
#include "items/equipment.h"
#include "items/projectiles.h"
#include "motor/weapon_actions.h"
#include "memory/data.h"
#include "bink/bink_playback.h"
#include "cutscene/cinematics.h"
#include "camera/following_camera.h"
#include "structures/structure_bsp_definitions.h"
#include "interface/controller_types.h"
#include "memory/data_types.h"
#include "ai/ai_player_types.h"
#include "animations/animation_manager.h"
#include "game/game_engine_default.h"
#include "game/player_masks_types.h"
#include "simulation/simulation_queue_player_event_types.h"
#include "simulation/simulation_queue_events.h"
#include "game/game_types.h"
#include "cache/cache_files.h"
#include "game/game_allegiance.h"
#include "networking/network_configuration.h"
#include "simulation/game_interface/simulation_game_events.h"
#include "simulation/simulation_queue_global_events.h"
#include "game/player_mapping_types.h"
#include "cseries/data_mining_event_types.h"
#include "game/players_dependencies.h"
#include "interface/chud/chud_message_context_types.h"
#include "structures/cluster_bit_vectors.h"
#include "interface/chud/chud_navpoint_types.h"
#include "items/equipment_definitions.h"
#include "items/item_definitions.h"
#include "objects/objects.h"
#include "camera/director.h"
#include "math/real_math_functions.h"
#include "math/matrix_math_functions.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "game/game_engine_list.h"
#include "interface/chud/chud_messaging.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario_definitions.h"
#include "scenario/scenario_game_state.h"
#include "memory/data_absolute_index.h"
#include "memory/datum_index.h"
#include "cubemaps/cubemap_sample.h"
#include "scenario/cluster_reference_helpers.h"
#include "objects/object_reference_types.h"
#include "objects/object_header.h"
#include "objects/object_type_access.h"
#include "game/player_access.h"
#include "game/player_in_game_iterator.h"
#include "game/player_with_unit_iterator.h"
#include "objects/damage_globals.h"
#include "saved_games/saved_film_snippet_internals.h"
#include "camera/director_storage_types.h"
#include "units/unit_facing.h"
#include "scenario/scenario_light_types.h"
#include "objects/object_placement.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "units/vehicle_type_component_internals.h"
#include "units/biped_types.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "tag_files/tag_groups.h"
#include "game/player_iterator.h"
#include "ai/cs_scenario_definitions.h"
#include "simulation/simulation_queue_player_event_data_types.h"
#include "interface/user_interface_utilities.h"
#include "networking/network_configuration_types.h"
#include "interface/chud/chud_globals_definitions.h"
#include "game/player_training_types.h"
#include "units/unit_camera.h"
#include "units/unit_weapon_pickup_result.h"
#include "game/player_control_constants.h"
#include "simulation/simulation_update_types.h"
#include "game/player_information_definition.h"
#include "effects/rumble_globals_types.h"
#include <new>
#include "tag_files/tag_index.h"
#include "effects/effect_creation.h"
#include "units/vehicle_type_human_plane_exit.h"
#include "units/motor_request.h"
#include "units/unit_messages.h"
#include "units/vehicle_definitions.h"
#include "scenario/scenario_player_starting_location.h"
#include "scenario/scenario_starting_profile.h"
#include "game/game_globals_inline.h"
#include "game/game_state_procs_types.h"
#include "units/unit_seat_flags.h"
#include "game/game_skull_types.h"
#include "effects/effect_deterministic_types.h"
#include "motor/state_change_flag_bits_types.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "simulation/simulation_world_types.h"
#include "multithreading/registered_thread_types.h"


// @address 0xa91c8 ?player_build_aiming_vector_from_facing@@YAXJPBTreal_euler_angles2d@@PATreal_vector3d@@@Z
// @address 0x1e9c50 ?players_any_are_near_death@@YA_NPAJ@Z
// @address 0x1eabe8 ?next@c_player_with_unit_iterator@@QAA_NXZ
// @address 0x1eed70 ?players_build_persistent_player_options@@YAXPAUgame_options@@@Z
// @address 0x1eeee8 ?players_store_campaign_armamements_weapon@@YAXJPAUs_campaign_armaments_weapon@@@Z
// @address 0xb7750 ?next@c_player_in_game_iterator@@QAA_NXZ
// @address 0xb7fe8 ?players_joined_in_progress_and_waiting_to_respawn@@YA_NXZ
// @address 0xb8238 ?player_force_spawn@@YAXJ@Z
// @address 0xb8098 player_function_get_function_value
// @address 0x141bf0 player_profile_get_rgb_color
// @address 0x1e73c0 ?__tls_set_g_players_globals_allocator@@YAXPAX@Z
// @address 0x1e99c8 ?player_try_and_get_player_index_from_absolute_player_index@@YAJJ@Z
// @address 0x1ec268 players_zone_set_switch_trigger_active
// @address 0x1edbe0 ?player_interaction_exists@@YA_NJKPBUs_player_interaction@@@Z
// @address 0x1ee208 ?player_handle_interaction_held@@YA_NJPBUs_player_interaction@@@Z
// @address 0x1f0688 player_is_on_local_machine
// @address 0x1f0830 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x1f08d0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x1f08f0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_players_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x1e75b8 ?players_dispose_from_old_map@@YAXXZ
// @address 0x1ef448 ?players_arm_unit_from_persistent_campaign_data@@YA_NPBUs_campaign_armaments_player@@J@Z
// @address 0x207bc8 player_mapping_set_player_unit
// @address 0x207c40 player_mapping_input_user_set_unit
// @address 0x1e9028 ?player_set_unit_index@@YAXJJ@Z
// @address 0x1e7e30 ?player_set_configuration@@YAXJPBUs_player_configuration@@@Z
// @address 0x2938e0 saved_film_director_unit_is_film_recorder

template<typename datum_type> class c_player_data_iterator {
public:
    datum_type *datum;
    s_data_iterator iterator;
    __forceinline void begin(s_data_array *data)
    {
        iterator.absolute_index = NONE;
        iterator.index = NONE;
        iterator.data = data;
    }
    __forceinline bool next()
    {
        datum = (datum_type *)::data_iterator_next(&iterator);
        return datum != 0;
    }
    __forceinline datum_type *get_datum() const { return datum; }
};

struct s_remap_local_identity {
    long controller_index;
    s_machine_identifier machine_identifier;
    s_player_identifier player_identifier;
};

#pragma pack(push, 2)
struct s_remap_local_header {
    short user_index;
    s_remap_local_identity identity;
};
#pragma pack(pop)

struct s_remap_header_pointer {
    const s_remap_local_header *value;
    long user_index;
};

class c_output_user_iterator {
    long m_player_index;
    long m_user_index;
public:
    __forceinline c_output_user_iterator(long player_index)
        : m_player_index(player_index), m_user_index(NONE) {}
    __forceinline bool next()
    {
        if (m_player_index != NONE)
            m_user_index = player_mapping_get_next_output_user(m_player_index, m_user_index);
        return m_user_index != NONE;
    }
    __forceinline long get_index() const { return m_user_index; }
};

class c_players_iterator : public c_data_iterator<player_datum> {
public:
    __forceinline void begin()
    {
        m_iterator.data = player_data;
        m_iterator.absolute_index = NONE;
        m_iterator.index = NONE;
    }
};


struct s_weapon_swap_request : action_request {
    __forceinline s_weapon_swap_request() { memset(this, 0, sizeof(*this)); }
};

struct s_exit_vehicle_event {
    long seat_index;
    bool detach;
};


struct s_equipment_event {
    short type;
    long definition_index;
};

struct s_spawn_restore_context
{
    long unit_index;
};

typedef struct s_player_unit_index { unsigned long value; } s_player_unit_index;

struct s_leave_player_prefix
{
    short identifier;
    unsigned long flags;
    s_player_identifier player_identifier;
    long left_game_time;
    s_machine_identifier machine;
    short machine_index;
    short user_index;
    long controller_index;
    s_cluster_reference cluster_reference;
    long unit_index;
    long dead_unit_index;
};

enum e_director_perspective;


typedef char players_character_representation_size[(sizeof(s_game_globals_player_representation) == 0x54) ? 1 : -1];


/* ---- math ---- */


/* ---- data arrays ---- */
/* data.inl helpers (ground truth: src/d/sub_d4c50.cpp) */


namespace {
static __forceinline player_datum *player_try_and_get(const s_data_array *array, long player_index)
{
    player_datum *result = 0;
    if (player_index != NONE) {
        long absolute_index = (unsigned short)player_index;
        long identifier = player_index >> 16;
        if (absolute_index < array->count) {
            player_datum *player = (player_datum *)(array->data + absolute_index * array->size);
            if (player->identifier != 0 && player->identifier == identifier)
                result = player;
        }
    }
    return result;
}
}
// @address 0xa8620 ?players_get_active_and_in_game_count@@YAJ_N@Z
long players_get_active_and_in_game_count(bool include_joined_in_progress_players)
{
    long player_count = 0;
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        // TU2: flag 13 players are counted only when include_joined_in_progress_players is set
        if (!TEST_BIT(player->flags, _player_left_game_bit) && TEST_BIT(player->flags, _player_active_in_game_bit) && (include_joined_in_progress_players || !TEST_BIT(player->flags, _player_joined_in_progress_bit)))
            player_count++;
    }
    return player_count;
}

namespace {
static const real_vector3d k_forward3d = { 1.0f, 0.0f, 0.0f };



}

// @address 0xa91c8 ?player_build_aiming_vector_from_facing@@YAXJPBTreal_euler_angles2d@@PATreal_vector3d@@@Z
void player_build_aiming_vector_from_facing(long player_index, const real_euler_angles2d *desired_facing_angles, real_vector3d *aiming_vector)
{
    player_datum *player = player_get(player_index);
    if (player->unit_index != NONE && mover_has_variable_camera_up(player->unit_index)) {
        object_datum *object = object_get(player->unit_index);
        real_vector3d left;
        real_vector3d forward;
        cross_product3d(&object->up, &k_forward3d, &left);
        if (normalize3d(&left) == 0.0f)
            left = *global_up3d;
        cross_product3d(&left, &object->up, &forward);
        *aiming_vector = forward;
        rotate_vector_about_axis(aiming_vector, &left, sine(-desired_facing_angles->pitch), cosine(-desired_facing_angles->pitch));
        rotate_vector_about_axis(aiming_vector, &object->up, sine(desired_facing_angles->yaw), cosine(desired_facing_angles->yaw));
    } else {
        vector3d_from_euler_angles2d(aiming_vector, desired_facing_angles);
    }
    if (player->unit_index != NONE)
        ::unit_adjust_first_person_camera(player->unit_index, aiming_vector);
}

long player_index_from_user_index(long user_index)
{
    long player_index = NONE;
    if (user_index != NONE)
        player_index = player_mapping_globals->output_user_player_mapping[user_index];
    return player_index;
}

namespace {
static __forceinline void clear_interaction(s_player_interaction *interaction)
{
    memset(interaction, 0, sizeof(*interaction));
    interaction->object_index = NONE;
}
static __forceinline void clear_action_context(s_player_action_context *context)
{
    memset(context, 0, sizeof(*context));
    clear_interaction(&context->interaction);
    context->melee_target_unit_index = NONE;
}
}
void player_action_clear(player_action *action)
{
    s_aim_assist_targeting_result *targeting = &action->aim_assist_data;
    memset(action, 0, sizeof(*action));
    action->control_context_identifier = 255;
    action->desired_weapon_set.set_identifier = NONE;
    action->desired_weapon_set.weapon_indices[0] = NONE;
    action->desired_weapon_set.weapon_indices[1] = NONE;
    action->desired_grenade_index = NONE;
    action->desired_zoom_level = NONE;
    aim_assist_targeting_clear(targeting);
    clear_action_context(&action->action_context);
}

namespace {
static __forceinline long next_active_user(long user_index)
{
    long result = NONE;
    if (user_index == NONE)
        user_index = 0;
    else
        user_index++;
    for (long index = user_index; index < 4; index++) {
        if (player_mapping_globals->output_user_player_mapping[index] != NONE) {
            result = index;
            break;
        } else {
            continue;
        }
    }
    return result;
}
}

// @address 0xb04b0 ?player_control_set_facing@@YAXJPBTreal_vector3d@@@Z
void player_control_set_facing(long input_user_index, const real_vector3d *forward)
{
    s_player_control_input_state *user = &((s_player_control_globals *)player_control_globals)->input_state[input_user_index];
    euler_angles2d_from_vector3d(&user->state.desired_angles, forward);
    if (user->state.desired_angles.yaw < 0.0f)
        user->state.desired_angles.yaw += 6.2831855f;
    player_control_propagate_output(input_user_index);
}

// @address 0xb3610 aim_assist_targeting_valid
bool aim_assist_targeting_valid(s_aim_assist_targeting_result *record)
{
  bool valid = true;
  unsigned long flags = record->flags;
  if ((flags & FLAG(_aim_assist_targeting_result_only_lead_vector_valid_bit)) &&
      (record->primary_autoaim_level > real_constant_pool_zero() || record->secondary_autoaim_level > real_constant_pool_zero()))
    valid = false;
  valid = valid && record->primary_autoaim_level >= real_constant_pool_zero() && record->primary_autoaim_level <= real_constant_pool_one();
  valid = valid && record->secondary_autoaim_level >= real_constant_pool_zero() && record->secondary_autoaim_level <= real_constant_pool_one();
  if (record->primary_autoaim_level == real_constant_pool_zero() && record->secondary_autoaim_level == real_constant_pool_zero() && (flags & FLAG(_aim_assist_targeting_result_cached_bit)) == 0)
    return valid;
  return valid && record->object_index != -1;
}

bool c_player_in_game_iterator::next()
{
    m_player_iterator.m_datum = (player_datum *)::data_iterator_next(&m_player_iterator.m_iterator);
    while (m_player_iterator.m_datum && TEST_BIT(m_player_iterator.m_datum->flags, _player_left_game_bit))
        m_player_iterator.m_datum = (player_datum *)::data_iterator_next(&m_player_iterator.m_iterator);
    return m_player_iterator.m_datum != 0;
}
bool players_joined_in_progress_and_waiting_to_respawn(void)
{
    bool result = false;
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (!TEST_BIT(player->flags, _player_left_game_bit) && TEST_BIT(player->flags, _player_active_in_game_bit) && TEST_BIT(player->flags, _player_joined_in_progress_bit)) {
            result = true;
            break;
        }
    }
    return result;
}
void player_force_spawn(long player_index)
{
    player_datum *player = player_try_and_get(player_data, player_index);
    if (game_engine_player_is_out_of_lives(player_index)) {
        player->remaining_lives = 1;
        ::simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_lives_remaining_bit));
    }
    player->respawn_timer = 0;
    player->respawn_timer_seconds = 0;
    ::simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_respawn_timer_bit));
}
// @address 0xb8490 ?players_update_for_checkpoint@@YAXXZ
void players_update_for_checkpoint(void)
{
    c_player_in_game_iterator iterator;
    iterator.m_player_iterator.m_iterator.absolute_index = NONE;
    iterator.m_player_iterator.m_iterator.index = NONE;
    iterator.m_player_iterator.m_iterator.data = player_data;
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (TEST_BIT(player->flags, _player_joined_in_progress_bit))
            player->flags &= ~FLAG(_player_joined_in_progress_bit);
    }
}
long players_first_active_user(void)
{
    return next_active_user(NONE);
}

long players_next_active_user(long user_index)
{
    return next_active_user(user_index);
}


// @address 0x9b3a0 players_get_active_user_count
// A count clamped to 1..4, or 1 when the feature is not active.
int players_get_active_user_count(void)
{
  bool enabled = false;
  game_globals_storage *globals = game_globals;
  if (globals != 0 && globals->game_in_progress != 0 && globals->initializing == 0 && globals->map_active != 0)
    enabled = true;
  if (enabled) {
    bool in_progress = false;
    s_cinematic_globals_definition *cinematic = (s_cinematic_globals_definition *)cinematic_globals;
    if (cinematic != 0)
      in_progress = cinematic->cinematic_in_progress;
    if (!in_progress && players_globals->reading_terminal == 0) {
      short count = player_mapping_globals->active_output_user_count;
#if !defined(_XBOX) || defined(__clang__)
      // PC: Campaign bots are local players with no view (game/campaign_bots_hooks.h).
      count = (short)campaign_bot_view_count(count);
#endif
      if (count > 1) {
        if (count < 4)
          return count;
        return 4;
      }
    }
  }
  return 1;
}


// The user a controller drives (from the controllers' user mapping after the four controllers), or 4 (none) in the
// main menu, with no output users, or for no controller.
// @address 0x9b2f8 player_get_user_from_controller
long player_get_user_from_controller(long controller_index)
{
    long user_index = 4;
    if (game_globals->options.game_mode != _game_mode_ui_shell && player_mapping_globals->active_output_user_count > 0 && controller_index != NONE && controller_index != 255) {
        user_index = controller_globals().in_use_controller_game_window_indices[controller_index];
        if (user_index < 0 || user_index >= players_get_active_user_count())
            user_index = 4;
    }
    return user_index;
}

// The value of a player attribute (field - 0x274) for the player at player_index: a float, and whether the
// field is known. An unknown player or field stores 0 and false.
bool player_function_get_function_value(long player_index, long field, float *value, bool *active)
{
    bool found = false;
    float result = 0.0f;
    if (player_index != NONE) {
        player_datum *player = &((player_datum *)player_data->data)[(unsigned short)player_index];
        found = true;
        switch (field - 0x274) {
        case 0: result = game_globals->options.game_mode == _game_mode_multiplayer ? 1.0f : 0.0f; break;
        case 1: result = (float)player->configuration.client.appearance.emblem_info.foreground_emblem_index; break;
        case 2: result = (float)player->configuration.client.appearance.emblem_info.background_emblem_index; break;
        case 3: result = (player->configuration.client.appearance.emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_alternate_foreground_channel_off)) ? 0.0f : 1.0f; break;
        case 4: result = (player->configuration.client.appearance.emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_flip_foreground)) ? 1.0f : 0.0f; break;
        case 5: result = (player->configuration.client.appearance.emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_flip_background)) ? 1.0f : 0.0f; break;
        case 6: result = (float)player->configuration.client.appearance.emblem_info.primary_color_index; break;
        case 7: result = (float)player->configuration.client.appearance.emblem_info.secondary_color_index; break;
        case 8: result = (float)player->configuration.client.appearance.emblem_info.background_color_index; break;
        default: found = false;
        }
    }
    if (found) {
        *value = result;
        *active = true;
    } else {
        *value = 0.0f;
        *active = false;
    }
    return found;
}

// @address 0xe52c8 ?players_compute_combined_pvs@@YAXPAUs_game_cluster_bit_vectors@@_NPAV?$c_static_array@V?$c_static_array@J$0BAA@@@$0BA@@@@Z

void players_compute_combined_pvs(s_game_cluster_bit_vectors *combined_pvs, bool local_only, c_static_array<c_static_array<long, 256>, 16> *activation_reason)
{
    s_cluster_reference cluster_references[16];
    long cluster_reference_count = 0;
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (local_only) {
            long player_index = iterator.iterator.index;
            for (long user_index = player_get_first_output_user(player_index); user_index != NONE;
                user_index = player_mapping_get_next_output_user(player_index, user_index))
                cluster_references[cluster_reference_count++] = observer_get_globals()->observers[user_index].result.location.cluster_reference;
        } else {
            cluster_references[cluster_reference_count++] = player->cluster_reference;
        }
    }
    memset(combined_pvs, 0, sizeof(*combined_pvs));
    for (long i = 0; i < cluster_reference_count; i++) {
        if (cluster_reference_valid(&cluster_references[i])) {
            s_game_cluster_bit_vectors cluster_pvs;
            structure_bsp_compute_cluster_active_pvs(cluster_references[i], &cluster_pvs);
            game_clusters_or(combined_pvs, &cluster_pvs, combined_pvs);
        }
    }
}

// @address 0xe5a18 player_get_first_output_user
// The first bit (of four) set in the mask of a datum's absolute index, or -1.
long player_get_first_output_user(long index)
{
  long result = -1;
  unsigned char mask = player_mapping_globals->player_output_user_mapping.player_output_user_mapping[datum_index_to_absolute_index(index)];
  if (mask) {
    for (long i = 0; i < 4; i++) {
      if ((1 << i) & mask) {
        result = i;
        break;
      }
    }
  }
  return result;
}

// The globals' color at index (white when there is no scenario or the index
// is out of range). Read the scenario color before storing the default.
// match: 0x141bf0: __restrict lets the default-color copy complete before the scenario branch.
real_rgb_color *player_profile_get_rgb_color(real_rgb_color * __restrict color, long index)
{
  void *scenario = global_scenario;
  *color = global_real_argb_colors[_global_color_white].rgb;
  if (scenario) {
    s_game_globals *globals = ((s_game_globals *)global_game_globals);
#if !defined(_XBOX) || defined(__clang__)
    if (index == k_old_white) index = 2;
    if (player_color_needs_custom_tint(index)) {
      color->red = color->green = color->blue = 0.0f;
      if (index != k_player_black && global_game_globals) {
        // Forced colours 10..13 follow the eight playable teams. Read the map's
        // actual darkest and yellow-green entries rather than sampling a screenshot.
        float best = -100.0f;
        for (int i = 8; i < 12; ++i) {
          real_rgb_color candidate = network_get_team_color((e_game_team)i);
          float score = index == k_mode_black ? -(candidate.red + candidate.green + candidate.blue)
              : (candidate.red < candidate.green ? candidate.red : candidate.green) - candidate.blue;
          if (score > best) {
            best = score;
            *color = candidate;
          }
        }
      }
      return color;
    }
#endif
    if (index >= 0 && index < globals->profile_colors.count())
      *color = globals->profile_colors[index];
  }
  return color;
}

// @address 0x1201e60 player_data
__declspec(thread) s_data_array *player_data;
// @address 0x1201e7c players_globals
__declspec(thread) players_global_data *players_globals;

void __tls_set_g_players_globals_allocator(void *new_address)
{
    players_globals = (players_global_data *)new_address;
}

void players_dispose(void)
{
    if (player_mapping_globals)
        player_mapping_globals = 0;
    if (player_data)
        player_data = 0;
    if (players_globals)
        players_globals = 0;
}


// The players globals block (players_globals, 284 bytes), as the functions that reset it use it.


static __forceinline real_vector3d *players_set_vector3d(real_vector3d *v, float i, float j, float k)
{
    v->i = i; v->j = j; v->k = k; return v;
}

static __forceinline void players_copy_vector3d(real_vector3d *to, const real_vector3d *from)
{
    *to = *from;
}

// @address 0x1e74c8 ?players_initialize_for_new_map@@YAXXZ
void players_initialize_for_new_map(void)
{
    players_global_data *globals;
    if (main_game_globals.map_reset_in_progress) {
        globals = players_globals;
        memset(globals->disabled_zone_set_switch_trigger_volume_bytes, 0, sizeof(globals->disabled_zone_set_switch_trigger_volume_bytes));
        globals->terminals_read = 0;
        globals->scripted_dont_allow_respawning = false;
    } else {
        globals = players_globals;
        memset(globals, 0, sizeof(*globals));
        player_mapping_initialize();
        real_vector3d *forward = &globals->switching_player_facing_vector;
        players_set_vector3d(&globals->switching_player_position_vector, 3.4028234663852886e38f, 3.4028234663852886e38f, 3.4028234663852886e38f);
        players_copy_vector3d(forward, global_forward3d);
        globals->begin_zone_set_switch_trigger_volume_index = NONE;
        globals->commit_zone_set_switch_trigger_volume_index = NONE;
        globals->zone_set_switch_player_index = NONE;
        globals->zone_set_switch_previous_zone_set_index = NONE;
        globals->pseudo_killed_unit_index = NONE;
        globals->respawn_failure_reason = _player_respawn_failure_none;
        s_data_array *data = player_data;
        data->valid = true;
        data_delete_all(data);
        ::ai_players_reset();
        players_globals->local_machine_index = NONE;
    }
}

void players_dispose_from_old_map(void)
{
    if (!main_game_globals.map_reset_in_progress) {
        player_data->valid = false;
        ::ai_players_reset();
        players_globals->players_in_game_count = 0;
        player_mapping_initialize();
    }
}

// @address 0x1e7ff0 ?player_copy_object_appearance@@YAXJJ@Z
void player_copy_object_appearance(long player_index, long object_index)
{
    player_datum *player = player_get(player_index);
    object_datum *object = object_get(object_index);
    if (TEST_BIT(_object_mask_unit, object->type))
        ((unit_datum *)object)->unit.team_index = (e_game_team)player->configuration.host.team_index;
    long team = game_is_multiplayer() ? (game_engine_has_teams() ? player->configuration.host.team_index : NONE) : 0;
    real_rgb_color colors[4];
    bool valid;
    ::game_engine_get_change_colors(player_index, &player->configuration.client.appearance,
        (e_game_team)team, (real_rgb_color *)colors, (bool *)(&valid));
    if (valid) {
        object_set_base_change_color_by_index(object_index, _object_change_color_primary, &colors[0]);
        object_set_base_change_color_by_index(object_index, _object_change_color_secondary, &colors[1]);
        object_set_base_change_color_by_index(object_index, _object_change_color_tertiary, &colors[2]);
    } else {
        object_set_initial_change_colors(object_index, 0, 0);
    }
}

static __forceinline void players_director_notify_player_index_changed(long player_index)
{
    for (long user_index = 0; user_index < 4; user_index++)
    {
        g_director_globals->directors[user_index].get_director()->handle_deleted_player(player_index);
    }
}

// @address 0x1e8630 ?player_swap@@YAXJJ@Z
void player_swap(long absolute_player_index1, long absolute_player_index2)
{
    player_datum *player1 = (player_datum *)datum_try_and_get_absolute(player_data, absolute_player_index1);
    player_datum *player2 = (player_datum *)datum_try_and_get_absolute(player_data, absolute_player_index2);
    player_datum player1_copy;
    player_datum player2_copy;
    long player1_index = NONE;
    long player1_new_index = NONE;
    long player2_index = NONE;
    long player2_new_index = NONE;

    if (player1)
    {
        player1_index = datum_absolute_index_to_index(player_data, absolute_player_index1);
        memcpy(&player1_copy, player1, sizeof(player_datum));
        ::datum_delete(player_data, player1_index);
    }
    if (player2)
    {
        player2_index = datum_absolute_index_to_index(player_data, absolute_player_index2);
        memcpy(&player2_copy, player2, sizeof(player_datum));
        ::datum_delete(player_data, player2_index);
    }
    if (player1_index != NONE)
    {
        player1_new_index = datum_new_at_absolute_index(player_data, absolute_player_index2);
        player_datum *player = (player_datum *)player_get(player1_new_index);
        memcpy(player, &player1_copy, sizeof(player_datum));
        player->identifier = (unsigned short)(player1_new_index >> 16);
    }
    if (player2_index != NONE)
    {
        player2_new_index = datum_new_at_absolute_index(player_data, absolute_player_index1);
        player_datum *player = (player_datum *)player_get(player2_new_index);
        memcpy(player, &player2_copy, sizeof(player_datum));
        player->identifier = (unsigned short)(player2_new_index >> 16);
    }

    ::game_engine_player_indices_swapped(absolute_player_index1, absolute_player_index2);
    if (player1_index != NONE)
    {
        game_engine_player_changed_indices(player1_index, player1_new_index);
        objects_handle_deleted_player(player1_index);
        players_director_notify_player_index_changed(player1_index);
    }
    if (player2_index != NONE)
    {
        game_engine_player_changed_indices(player2_index, player2_new_index);
        objects_handle_deleted_player(player2_index);
        players_director_notify_player_index_changed(player2_index);
    }
}

long player_try_and_get_player_index_from_absolute_player_index(long absolute_player_index)
{
    long player_index = NONE;
    if (datum_try_and_get_absolute(player_data, absolute_player_index))
        player_index = datum_absolute_index_to_index(player_data, absolute_player_index);
    return player_index;
}

namespace {
static __forceinline bool players_campaign_death_disabled()
{
    unsigned long flags;
    if (game_globals->options.game_mode == _game_mode_campaign)
        flags = game_globals->options.campaign_active_primary_skulls;
    else
        flags = 0;
    return (bool)((flags >> _campaign_skull_primary_black_eye) & 1);
}
}
// @address 0x1e9a30 ?player_find_player_character_unit_and_variant_info@@YAXJPAJ0@Z
void player_find_player_character_unit_and_variant_info(long player_index, long * out_unit_definition_index, long * out_unit_variant_name)
{
    long definition = NONE;
    long variant = NONE;
    long character = player_get_character_type(player_index);
    if (character >= 0 && character < ((s_game_globals *)global_game_globals)->player_representation.count()) {
        s_game_globals_player_representation *element = &((s_game_globals_player_representation *)((s_game_globals *)global_game_globals)->player_representation.address)[character];
        definition = element->third_person_unit.index;
        variant = element->third_person_unit_variant;
        if (game_globals->options.game_mode == _game_mode_campaign && character == _player_character_type_elite_coop && player_get(player_index)->campaign_player_slot == 2)
            variant = 1;
    }
    if (out_unit_definition_index != 0)
        *out_unit_definition_index = definition;
    if (out_unit_variant_name != 0)
        *out_unit_variant_name = variant;
}
bool players_any_are_near_death(long *dangerous_object_index)
{
    bool result = false;
    if (!players_campaign_death_disabled()) {
        c_player_data_iterator<player_datum> iterator;
        iterator.begin(player_data);
        while (iterator.next()) {
            player_datum *player = iterator.get_datum();
            if (player->unit_index != NONE) {
                object_datum *unit = object_get(player->unit_index);
                if ((bool)((unit->damage_flags >> _object_shield_depleted_bit) & 1)) {
                    *dangerous_object_index = player->unit_index;
                    result = true;
                }
            }
        }
    }
    return result;
}
// @address 0x1e9f10 player_teleport_on_bsp_switch
extern "C" void player_teleport_on_bsp_switch(long player_index, long source_unit_index, const real_point3d *position, const real_vector3d *facing, bool can_bring_vehicle)
{
    player_datum *player = player_get(player_index);
    if (player->unit_index == NONE)
        return;
    bool updated = false;
    object_datum *unit_object = object_get(player->unit_index);
    if (unit_object->parent_object_index != NONE) {
        long child_index = unit_object->parent_object_index;
        long root_index;
        do {
            root_index = child_index;
            child_index = object_get(child_index)->parent_object_index;
        } while (child_index != NONE);
        long source_index = source_unit_index;
        long source_root_index = NONE;
        if (source_index != NONE) {
            do {
                source_root_index = source_index;
                source_index = object_get(source_index)->parent_object_index;
            } while (source_index != NONE);
        }
        if (root_index != source_root_index) {
            long unit_child_index = player->unit_index;
            long unit_root_index;
            do {
                unit_root_index = unit_child_index;
                unit_child_index = object_get(unit_child_index)->parent_object_index;
            } while (unit_child_index != NONE);
            if (can_bring_vehicle && TEST_BIT(1 << object_get_type(unit_root_index), _object_type_vehicle)) {
                bool usable = true;
                if (vehicle_get_type(unit_root_index) == _vehicle_type_turret)
                    usable = false;
                if (usable) {
                    object_set_position_direct(unit_root_index, 0, facing, global_up3d, 0, false);
                    if (player_teleport_internal(player_index, NONE, position, false, true))
                        updated = true;
                }
            }
            if (!updated)
                action_submit(player->unit_index, _action_vehicle_exit_immediate);
        }
    }
    bool result;
    if (!updated && unit_object->parent_object_index == NONE) {
        object_set_position_direct(player->unit_index, 0, facing, global_up3d, 0, false);
        unit_set_aiming_vectors(player->unit_index, facing, facing);
        result = player_teleport_internal(player_index, source_unit_index, position, true, true);
    }
    else {
        result = true;
    }
    if (!result) {
        long unit = player->unit_index;
        if (unit != NONE) {
            long other_index = source_unit_index;
            long other_root_index = NONE;
            if (other_index != NONE) {
                do {
                    other_root_index = other_index;
                    other_index = object_get(other_index)->parent_object_index;
                } while (other_index != NONE);
            }
            long child = unit;
            long parent_root;
            do {
                parent_root = child;
                child = object_get(child)->parent_object_index;
            } while (child != NONE);
            s_location location;
            real_point3d source_center;
            object_get_location(other_root_index, &location);
            object_get_center_of_mass(other_root_index, &source_center);
            real_vector3d offset;
            {
                real_point3d unit_center;
                real_point3d origin;
                object_get_center_of_mass(parent_root, &unit_center);
                object_get_origin(parent_root, &origin);
                offset.i = origin.x - unit_center.x;
                offset.j = origin.y - unit_center.y;
                offset.k = origin.z - unit_center.z;
            }
            {
                real_point3d new_position;
                new_position.x = source_center.x + offset.i;
                new_position.y = source_center.y + offset.j;
                new_position.z = source_center.z + offset.k;
                object_set_position_direct(parent_root, &new_position, 0, 0, &location, false);
            }
            player_teleport_internal_postprocess(player_index, source_unit_index, true);
            return;
        }
        player->single_player_respawn_timer = 0;
        player->respawn_in_progress = true;
        player->respawn_forced = true;
    }
}

// @address 0x1ea238 player_teleport
extern "C" bool player_teleport(long player_index, long source_unit_index, bool always_use_raytest, const real_point3d *position)
{
    player_datum *player = player_get(player_index);
    long unit = player->unit_index;
    if (object_get(unit)->parent_object_index != NONE)
        action_submit(unit, _action_vehicle_exit_immediate);
    real_point3d point;
    point.x = position->x + 0.0f * g_havok_constants.havok_collision_tolerance;
    point.y = position->y + 0.0f * g_havok_constants.havok_collision_tolerance;
    point.z = position->z + 1.0f * g_havok_constants.havok_collision_tolerance;
    return player_teleport_internal(player_index, source_unit_index, &point, always_use_raytest, false);
}
// @address 0x1ea9a0 player_increment_control_context
void player_increment_control_context(unsigned long player_index)
{
  player_datum *player = player_get(player_index);
  if (player->unit_index != -1) {
    unit_datum *object = (unit_datum *)object_get(player->unit_index);
    object->unit.control_context_identifier = player->next_spawn_control_context;
    ::simulation_action_object_update(player->unit_index, FLAG(_simulation_unit_update_control_context_bit));
  }
  player->next_spawn_control_context = (player->next_spawn_control_context + 1) & 15;
}

// @address 0x1eaa28 ?player_find_best_spawn_location@@YA_NJPATreal_point3d@@PAM1_N2@Z
// match: 0x1eaa28: pointer __restrict qualifier prevents alias reload
bool player_find_best_spawn_location(long player_index, real_point3d *location, float *__restrict facing, float *pitch, bool deterministic, bool predicted_spawn)
{
    bool result = false;
    if (game_is_multiplayer()) {
        long object_index = game_engine_find_best_player_respawn_object_index(player_index, false);
        if (object_index != NONE) {
            real_matrix4x3 matrix;
            long unit_definition_index;
            {
                real_vector3d forward;
                real_vector3d up;
                multiplayer_get_spawn_object_position_and_facing_vectors(object_index, location, &forward, &up);
                matrix4x3_rotation_from_vectors(&matrix, &forward, &up);
            }
            matrix.position = *location;
            {
                real_euler_angles3d angles;
                matrix4x3_rotation_to_angles(&matrix, &angles);
                *facing = angles.yaw;
            }
            *pitch = 0.0f;
            ::player_find_player_character_unit_and_variant_info(player_index, (long *)(&unit_definition_index), (long *)(0));
            if (unit_definition_index != NONE) {
                game_engine_spawning_get_spawn_location_for_biped(object_index, unit_definition_index, location);
                result = true;
            }
        }
    } else {
        player_datum *player = player_get(player_index);
        scenario *scenario = global_scenario;
        long starting_location_index = NONE;
        long unit_definition_index;
        ::player_find_player_character_unit_and_variant_info(player_index, (long *)(&unit_definition_index), (long *)(0));
        for (long i = 0; i < scenario->players.count; i++) {
            scenario_player *starting_location =
                (scenario_player *)((char *)scenario->players.address +
                    i * sizeof(scenario_player));
            if (game_engine_biped_can_spawn_at_location_unobstructed(unit_definition_index, &starting_location->position, false)) {
                starting_location_index = i;
                break;
            }
        }
        if (starting_location_index != NONE) {
            player->spawn_count++;
            scenario_player *starting_location =
                (scenario_player *)((char *)global_scenario->players.address +
                    starting_location_index * sizeof(scenario_player));
            *location = starting_location->position;
            *facing = starting_location->facing;
            *pitch = starting_location->pitch;
            result = true;
        }
    }
    return result;
}
bool c_player_with_unit_iterator::next()
{
    datum = (player_datum *)::data_iterator_next(&iterator);
    while (datum && datum->unit_index == NONE)
        datum = (player_datum *)::data_iterator_next(&iterator);
    return datum != 0;
}
// The globals block (players_globals): the network's machine identifier, valid flag and two more bytes.
bool players_zone_set_switch_trigger_active(void)
{
    players_global_data *globals = players_globals;
    return globals->begin_zone_set_switch_trigger_volume_index != NONE || globals->commit_zone_set_switch_trigger_volume_index != NONE;
}

bool player_interaction_exists(long player_index, unsigned long object_type_mask, struct s_player_interaction const * interaction)
{
  long object_index = interaction->object_index;
  return object_try_and_get_unsafe_and_verify_type(object_index, (unsigned long)-1)
      ? (((unsigned long)1 << ((object_header_datum *)object_header_data->data)[(unsigned short)object_index].type) & object_type_mask) != 0
      : false;
}

void players_build_persistent_player_options(game_options *options)
{
    players_global_data *globals = players_globals;
    options->machines.machine_valid_mask = globals->machine_valid_mask;
    memcpy(options->machines.machine_identifiers, globals->machine_identifiers, sizeof(options->machines.machine_identifiers));
    options->machines.local_machine_exists = globals->local_machine_exists;
    options->machines.local_machine_identifier = globals->local_machine_identifier;
    long player_count = 0;
    memset(options->players, 0, sizeof(options->players));
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        if ((unsigned long)player_count < 16) {
            player_datum *player = iterator.get_datum();
            game_player_options *player_options = &options->players[player_count];
            player_count++;
            player_options->valid = true;
            player_options->player_left_game = TEST_BIT(player->flags, _player_left_game_bit);
            player_options->player_identifier = player->player_identifier;
            player_options->machine_identifier = player->machine_identifier;
            player_options->user_index = player->machine_user_index;
            player_options->controller_index = player->machine_controller_index;
            player_options->configuration_data = player->configuration;
        } else {
            break;
        }
    }
}
namespace {
static __forceinline void *players_player_tag_block_get(const s_tag_block *block, long index, long size)
{
    return (char *)block->address + index * size;
}
}
void players_store_campaign_armamements_weapon(long weapon_index, s_campaign_armaments_weapon *campaign_weapon)
{
    weapon_datum *weapon = (weapon_datum *)object_get(weapon_index);
    weapon_definition *definition = (weapon_definition *)tag_get('weap', weapon->item.object.definition_index);
    long damage_reporting_type = 0;
    if (definition->barrel_count > 0) {
        weapon_barrel_definition *barrel = (weapon_barrel_definition *)players_player_tag_block_get((const s_tag_block
            *)&definition->barrel_count, 0, sizeof(weapon_barrel_definition));
        if (barrel->projectile_index != NONE) {
            projectile_definition *projectile = (projectile_definition *)tag_get('proj', barrel->projectile_index);
            damage_reporting_type = projectile->damage_reporting_type;
        } else if (barrel->damage_effect_index != NONE) {
            damage_reporting_type = barrel->damage_effect_reporting_type;
        }
    }
    if (damage_reporting_type == 0)
        damage_reporting_type = definition->melee_damage_reporting_type;
    campaign_weapon->damage_reporting_type = (short)damage_reporting_type;
    campaign_weapon->battery = (short)(long)((1.0f - weapon->age) * 100.0f + 0.5f);
    if (definition->magazines.s_tag_block::count > 0) {
        campaign_weapon->rounds_inventory = weapon->magazines[_weapon_magazine_primary].rounds_inventory;
        campaign_weapon->rounds_loaded = weapon->magazines[_weapon_magazine_primary].rounds_loaded;
    }
}
// @address 0x1ef280 ?players_build_weapon_from_campaign_armaments_data@@YAJPBUs_campaign_armaments_weapon@@JPA_N@Z
long players_build_weapon_from_campaign_armaments_data(const s_campaign_armaments_weapon *campaign_weapon, long unit_index, bool *invalid_weapon_found)
{
    const s_campaign_armaments_weapon * persistent_weapon_loc = campaign_weapon;
    long weapon_index = NONE;
    long type = persistent_weapon_loc->damage_reporting_type;
    if (type != 0) {
        scenario *scenario_view = global_scenario;
        long count = scenario_view->weapon_palette.count;
        long definition_index = NONE;
        for (long i = 0; i < count; i++) {
            long candidate = ((scenario_object_palette_entry *)scenario_view->weapon_palette.address)[i].reference.index;
            if (candidate != NONE) {
                weapon_definition *definition = (weapon_definition *)tag_get('weap', candidate);
                if (definition->barrel_count > 0) {
                    weapon_barrel_definition *barrel = (weapon_barrel_definition *)definition->barrels;
                    if (barrel->projectile_index != NONE) {
                        projectile_definition *projectile = (projectile_definition *)tag_get('proj', barrel->projectile_index);
                        if (type == projectile->damage_reporting_type) {
                            definition_index = candidate;
                            break;
                        }
                    } else if (barrel->damage_effect_index != NONE) {
                        if (type == barrel->damage_effect_reporting_type) {
                            definition_index = candidate;
                            break;
                        }
                    }
                }
                if (type == definition->melee_damage_reporting_type) {
                    definition_index = candidate;
                    break;
                }
            }
        }
        if (definition_index != NONE) {
            object_placement_data placement;
            object_placement_data_new(&placement, definition_index, unit_index, 0);
            weapon_index = object_new(&placement);
            if (weapon_index != NONE) {
                weapon_datum *object = (weapon_datum *)object_get(weapon_index);
                weapon_definition *definition = (weapon_definition *)tag_get('weap', object->item.object.definition_index);
                if (definition->magazines.s_tag_block::count > 0) {
                    object->magazines[_weapon_magazine_primary].rounds_loaded = persistent_weapon_loc->rounds_loaded;
                    object->magazines[_weapon_magazine_primary].rounds_inventory = persistent_weapon_loc->rounds_inventory;
                }
                object->age = (float)(100 - persistent_weapon_loc->battery) * 0.01f;
                if (object->age < 0.01f)
                    object->age = 0.0f;
                if (object->age > 0.99f)
                    object->age = 1.0f;
            } else {
                *invalid_weapon_found = true;
            }
        } else if (persistent_weapon_loc->damage_reporting_type != 0) {
            *invalid_weapon_found = true;
        }
    }
    return weapon_index;
}

// the input-driven target of a player; no edit-mode object or a weak stick clears it.
// @address 0x1f04c0 map_editor_process_player_control
void map_editor_process_player_control(long player_index, player_action *action)
{
    player_datum *player = player_get(player_index);
    long object_index = NONE;
    if (game_engine_is_player_in_edit_mode(player_index, &object_index, 0) && object_index != NONE && action->primary_trigger > 0.1f) {
        if (action->map_editor_data.rotation_valid)
            player->yaw_pitch_angles = action->map_editor_data.rotation_input;
        player->roll_distance_amount = action->target;
        player->player_locked_for_manipulation = 1;
        action->target.a = 0;
        action->target.b = 0;
    } else {
        player->player_locked_for_manipulation = 0;
    }
}


// 0x1e0738: every in-game player whose unit is attached (at any depth) under the object
// @address 0x1f05a8 players_force_detach_from_object
void players_force_detach_from_object(long object_index)
{
    if (object_index != NONE && object_get(object_index)->first_child_object_index != NONE) {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next()) {
            long unit_index = iterator.get_datum()->unit_index;
            if (unit_index != NONE) {
                for (long parent_index = object_get(unit_index)->parent_object_index; parent_index != NONE;
                    parent_index = object_get(parent_index)->parent_object_index)
                {
                    if (parent_index == object_index) {
                        unit_force_detach_from_parent_object(unit_index);
                        break;
                    }
                }
            }
        }
    }
}
static __forceinline bool players_get_machine_identifier(s_machine_identifier *machine)
{
    players_global_data *globals = players_globals;
    if (globals->local_machine_exists)
        memcpy(machine, &globals->local_machine_identifier, sizeof(*machine));
    return globals->local_machine_exists;
}
extern "C" bool player_is_on_local_machine(unsigned short player_index)
{
    bool result = false;
    s_machine_identifier machine;
    if (players_get_machine_identifier(&machine))
        result = memcmp(&((player_datum *)player_data->data)[player_index].machine_identifier, &machine, sizeof(machine)) == 0;
    return result;
}

// Registers a member of field layout 3 (see c_restricted_memory::add_member) and publishes its per-thread address. One of a family
// of identical allocators that differ only in the layout index, the update callback and the thread-local handle.


class c_restricted_memory;


template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_data_allocator>::allocate(unsigned int size, const char *name)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, "", size, 0, __tls_set_g_player_data_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  data_set_new_base_address(&player_data, (s_data_array *)(g_restricted_address[k_game_state_shared_region] + offset));
  m_member_index = member_index;
  m_thread_id = g_registered_thread_index;
  return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}


// @address 0x1f08d0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_data_allocator>::deallocate(void *memory)
{
    player_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_players_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long flags)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, 0, (field_proc_t)__tls_set_g_players_globals_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = g_restricted_address[k_game_state_shared_region] + offset;
  int owner = g_registered_thread_index;
  m_member_index = member_index;
  m_thread_id = owner;
  players_globals = (players_global_data *)address;
  return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// The reservation of field layout 3 under an unnamed type.
// @address 0x1f0990 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_players_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_players_globals_allocator>::allocate(unsigned int size, const char *name)
{
  return reserve_memory(name, "", size, 0);
}


// @address 0x211b88 player_get_team_index
int player_get_team_index(unsigned int index)
{
    int result = -1;
    if (!game_is_playback() && game_engine_has_teams() && index != 0xffffffff) {
        player_datum *base = (player_datum *)player_data->data;
        result = base[datum_index_to_absolute_index(index)].configuration.host.team_index;
    }
    return result;
}

// @address 0x1f09a8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_players_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_players_globals_allocator>::deallocate(void *memory)
{
    int value = m_member_index;
    players_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

#define FLAG_TEST(flags, bit) ((bool)(((flags) >> (bit)) & 1))
/* motor_system_in_contact_with_ground (bipeds only) */
static __forceinline bool motor_system_in_contact_with_ground(long object_index)
{
    bool result = false;
    object_datum *object = object_get(object_index);
    if (object->type == _object_type_biped)
        result = !TEST_BIT(((biped_datum *)object)->biped.physics.m_flags, c_character_physics_component::_no_contact_with_ground_bit);
    return result;
}
/* object_get_attachment_root: climb while the object is attached (flag 26) */
static __forceinline long object_get_attachment_root(long object_index)
{
    do {
        object_datum *object = object_get(object_index);
        if (!FLAG_TEST(object->flags, _object_created_with_parent_bit))
            break;
        object_index = object->parent_object_index;
    } while (object_index != NONE);
    return object_index;
}
// match: 0x1e9d20: aggregate load preserves the unit-index register allocation.
static __forceinline s_player_unit_index player_unit_index_get(player_datum *player)
{
    return *(s_player_unit_index *)&player->unit_index;
}
// @address 0x1e9d20 players_any_are_in_the_air
bool players_any_are_in_the_air(long *dangerous_object_index)
{
    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (player->unit_index != NONE) {
            unsigned long object_index = player_unit_index_get(player).value;
            long ultimate_parent_index = NONE;
            object_datum *unit = object_get(object_index);
            while (object_index != NONE) {
                ultimate_parent_index = object_index;
                object_index = object_get(object_index)->parent_object_index;
            }
            object_datum *ultimate_parent = object_get(ultimate_parent_index);
            if (FLAG_TEST(ultimate_parent->flags, _object_outside_of_map_bit)) {
                *dangerous_object_index = player->unit_index;
                return true;
            }
            if (unit->parent_object_index == NONE) {
                if (unit->type == _object_type_biped) {
                    if (motor_system_in_airborne_state(player->unit_index) || !motor_system_in_contact_with_ground(player->unit_index)) {
                        *dangerous_object_index = player->unit_index;
                        return true;
                    }
                } else if (unit->type == _object_type_vehicle && ((vehicle_datum *)unit)->vehicle.airborne_ticks) {
                    *dangerous_object_index = player->unit_index;
                    return true;
                }
            } else {
                long root_object_index = object_get_attachment_root(unit->parent_object_index);
                if (TEST_BIT(FLAG(_object_type_vehicle), object_get_type(root_object_index))) {
                    vehicle_datum *vehicle = (vehicle_datum *)object_get(root_object_index);
                    if (((c_vehicle_type_component *)vehicle->vehicle.type_state)
                            ->kills_riders_at_terminal_velocity(root_object_index) &&
                        vehicle->vehicle.airborne_ticks)
                    {
                        *dangerous_object_index = root_object_index;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// @address 0x1eac68 ?player_prepare_action@@YAXJPAUplayer_action@@@Z
void player_prepare_action(long player_index, struct player_action * action)
{
    player_datum *player = player_get(player_index);
    unsigned long original_buttons = action->control_flags;
    unsigned short original_triggers = action->action_flags;
    action->control_flags &= ~(player->latched_control_flags & 0x78400074);
    action->action_flags &= ~(player->latched_action_flags & FLAG(_player_action_skip_cinematic_bit));
#if !defined(_XBOX) || defined(__clang__)
    if (original_buttons != action->control_flags || original_triggers != action->action_flags)
        PD_EVENT(PD_REJECT, 2, player_index & 15, original_buttons ^ action->control_flags, original_triggers ^ action->action_flags);
#endif
    player->latched_control_flags = (player->latched_control_flags & ~0x78400074u) | (original_buttons & 0x78400074);
    player->latched_action_flags = (player->latched_action_flags & ~FLAG(_player_action_skip_cinematic_bit)) | (original_triggers & FLAG(_player_action_skip_cinematic_bit));
    bool primary = TEST_BIT(action->action_flags,_player_action_primary_press_bit);
    bool secondary = TEST_BIT(action->action_flags,_player_action_secondary_press_bit);
    bool tertiary = TEST_BIT(action->action_flags,_player_action_tertiary_press_bit);
    bool was_primary = TEST_BIT(player->latched_action_flags,_player_action_primary_press_bit);
    bool was_secondary = TEST_BIT(player->latched_action_flags,_player_action_secondary_press_bit);
    bool was_tertiary = TEST_BIT(player->latched_action_flags,_player_action_tertiary_press_bit);
    SET_BIT(action->action_flags,_player_action_primary_initiate_bit,primary && !was_primary);
    SET_BIT(action->action_flags,_player_action_primary_release_bit,!primary && was_primary);
    SET_BIT(player->latched_action_flags,_player_action_primary_press_bit,primary);
    SET_BIT(action->action_flags,_player_action_secondary_initiate_bit,secondary && !was_secondary);
    SET_BIT(action->action_flags,_player_action_secondary_release_bit,!secondary && was_secondary);
    SET_BIT(player->latched_action_flags,_player_action_secondary_press_bit,secondary);
    SET_BIT(action->action_flags,_player_action_tertiary_initiate_bit,tertiary && !was_tertiary);
    SET_BIT(action->action_flags,_player_action_tertiary_release_bit,!tertiary && was_tertiary);
    SET_BIT(player->latched_action_flags,_player_action_tertiary_press_bit,tertiary);
    if (player->flags & FLAG(_player_action_suppress_primary_bit)) {
        action->action_flags &= ~(FLAG(_player_action_primary_press_bit) | FLAG(_player_action_primary_held_bit) | FLAG(_player_action_primary_initiate_bit) | FLAG(_player_action_primary_release_bit));
        SET_BIT(player->flags,_player_action_suppress_primary_bit,primary);
    }
    if (player->flags & FLAG(_player_action_suppress_secondary_bit)) {
        action->action_flags &= ~(FLAG(_player_action_secondary_press_bit) | FLAG(_player_action_secondary_held_bit) | FLAG(_player_action_secondary_initiate_bit) | FLAG(_player_action_secondary_release_bit));
        SET_BIT(player->flags,_player_action_suppress_secondary_bit,secondary);
    }
    if (player->flags & FLAG(_player_action_suppress_tertiary_bit)) {
        action->action_flags &= ~(FLAG(_player_action_tertiary_press_bit) | FLAG(_player_action_tertiary_held_bit) | FLAG(_player_action_tertiary_initiate_bit) | FLAG(_player_action_tertiary_release_bit));
        SET_BIT(player->flags,_player_action_suppress_tertiary_bit,secondary);
    }
}

// @address 0x1eecd0 players_death_status_calculate
// match: 0x1eecd0: pointer __restrict qualifier prevents alias reload
void players_death_status_calculate(unsigned char * __restrict any_dead, unsigned char * __restrict all_dead)
{
    c_player_with_unit_iterator it;
    *all_dead = 1;
    it.iterator.absolute_index = -1;
    s_data_array *d = player_data;
    *any_dead = 0;
    it.iterator.data = d;
    it.iterator.index = -1;
    it.datum = (player_datum *)::data_iterator_next(&it.iterator);
    while (it.datum) {
        if (it.datum->unit_index != -1) {
            *all_dead = 0;
        } else if (it.datum->flags & FLAG(_player_initial_spawn_bit)) {
            *all_dead = 0;
        } else {
            *any_dead = 1;
        }
        it.datum = (player_datum *)::data_iterator_next(&it.iterator);
    }
}

// whether a player belongs to this machine.
static __forceinline const s_machine_identifier *players_local_machine_identifier()
{
    game_options *options = &game_globals->options;
    return &options->machines.local_machine_identifier;
}

// @address 0x293858 player_is_film_recorder
extern "C" bool player_is_film_recorder(long player_index)
{
    s_machine_identifier machine;
    memcpy(&machine, players_local_machine_identifier(), sizeof(machine));
    return memcmp(&player_get(player_index)->machine_identifier, &machine, sizeof(machine)) == 0;
}

// whether an object's player belongs to this machine.

bool saved_film_director_unit_is_film_recorder(long unit_index)
{
    long player_index = ((unit_datum *)object_get(unit_index))->unit.player_index;
    return player_index != NONE && player_is_film_recorder(player_index);
}

// @address 0x4a8b80 unit_is_arbiter
bool unit_is_arbiter(long unit_index)
{
    bool result = false;
    object_datum *object = object_get(unit_index);
    if (((unit_datum *)object)->unit.player_index == NONE && ((unit_datum *)object)->unit.actor_index != NONE &&
        !game_team_is_enemy((e_game_team)((unit_datum *)object)->unit.team_index, _campaign_team_player)) {
        s_game_globals *globals = ((s_game_globals *)global_game_globals);
        if (globals && globals->player_representation.count() > 1) {
            long reference_index = globals->player_representation[1].third_person_unit.index;
            if (reference_index != NONE) {
                _object_definition *reference = (_object_definition *)tag_get(0, reference_index);
                _object_definition *definition = (_object_definition *)tag_get(0, object->definition_index);
                if (reference->model.index != NONE && definition->model.index != NONE) {
                    if (((s_model_definition *)tag_get(0, definition->model.index))->render_model_index == ((s_model_definition *)tag_get(0,
                        reference->model.index))->render_model_index)
                        result = true;
                }
            }
        }
    }
    return result;
}

// cseries csmemset

// The thread-local handle of the player mapping globals' allocator: publishes the reserved address.
// @address 0x207918 ?__tls_set_g_player_mapping_globals_allocator@@YAXPAX@Z
void __tls_set_g_player_mapping_globals_allocator(void *new_address)
{
    player_mapping_globals = (s_player_mapping_globals *)new_address;
}

// players_globals: cleared to its no-user, no-controller state.
// @address 0x207928 player_mapping_initialize
void player_mapping_initialize(void)
{
    s_player_mapping_globals *player_mapping = player_mapping_globals;
    player_mapping->active_input_user_count = 0;
    player_mapping->active_input_controller_count = 0;
    for (long user_index = 0; user_index < 4; user_index++)
        player_mapping->input_user_player_mapping[user_index] = NONE;
    for (long user_index = 0; user_index < 4; user_index++)
        player_mapping->input_user_unit_mapping[user_index] = NONE;
    for (long controller_index = 0; controller_index < 4; controller_index++)
        player_mapping->input_controller_player_mapping[controller_index] = NONE;
    csmemset(player_mapping->player_input_controller_mapping, NONE, sizeof(player_mapping->player_input_controller_mapping));
    csmemset(player_mapping->player_input_user_mapping, NONE, sizeof(player_mapping->player_input_user_mapping));
    player_mapping->active_output_user_count = 0;
    for (long user_index = 0; user_index < 4; user_index++)
        player_mapping->output_user_player_mapping[user_index] = NONE;
    for (long user_index = 0; user_index < 4; user_index++)
        player_mapping->output_user_unit_mapping[user_index] = NONE;
    csmemset(&player_mapping->player_output_user_mapping, 0, sizeof(player_mapping->player_output_user_mapping));
}

// The next user index after user_index (the first when it is NONE) that has a player, or NONE.
// @address 0x207b60 players_get_next_user_with_player
long players_get_next_user_with_player(long user_index)
{
    long result = NONE;
    long first_user_index = user_index == NONE ? 0 : user_index + 1;
    for (long index = first_user_index; index < 4; index++) {
        if (player_mapping_globals->input_user_player_mapping[index] != NONE) {
            result = index;
            break;
        }
    }
    return result;
}


void player_mapping_set_player_unit(int player_index, int unit_index)
{
    int active_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (active_index != -1) {
        player_mapping_input_user_set_unit(active_index, unit_index);
    }

    int child_index = -1;
    while (true) {
        if (player_index != -1) {
            child_index = player_mapping_get_next_output_user(player_index, child_index);
        }
        if (child_index == -1)
            break;
        player_mapping_output_user_set_unit(child_index, unit_index);
    }
}


// @address 0x207d98 player_mapping_detach_output_users
void player_mapping_detach_output_users(long player_index)
{
    s_player_mapping_globals *globals = player_mapping_globals;
    if (globals->player_output_user_mapping.player_output_user_mapping[datum_index_to_absolute_index(player_index)] != 0) {
        long controller_index = -1;
        while (true) {
            if (player_index != -1)
                controller_index = player_mapping_get_next_output_user(player_index, controller_index);
            if (controller_index == -1)
                break;
            long occupant = globals->output_user_player_mapping[controller_index];
            if (occupant != -1) {
                player_mapping_output_user_set_unit(controller_index, -1);
                globals = player_mapping_globals;
                globals->player_output_user_mapping.player_output_user_mapping[datum_index_to_absolute_index(occupant)] &= ~(1 << controller_index);
                globals->output_user_player_mapping[controller_index] = -1;
                globals->active_output_user_count--;
            }
        }
    }
}

void player_mapping_input_user_set_unit(int input_user_index, int unit_index)
{
    if (unit_index == player_mapping_globals->input_user_unit_mapping[input_user_index])
        return;
    if (unit_index != -1) {
        player_mapping_input_user_set_unit(input_user_index, -1);
        player_mapping_globals->input_user_unit_mapping[input_user_index] = unit_index;
        player_control_input_set_unit_index(input_user_index, unit_index);
        return;
    }
    player_control_input_set_unit_index(input_user_index, -1);
    player_mapping_globals->input_user_unit_mapping[input_user_index] = -1;
}

static __forceinline long &players_controller_array_element(long *array, unsigned long byte_offset) { return *(long *)((unsigned char *)array + byte_offset); }
// @address 0x207cb8 player_mapping_attach_output_user
extern "C" void player_mapping_attach_output_user(long output_user_index, long player_index)
{
    unsigned long player_offset = (output_user_index + offsetof(s_player_mapping_globals, output_user_player_mapping) / sizeof(long)) * sizeof(long);
    s_player_mapping_globals *mapping = player_mapping_globals;
    long previous_player_index = players_controller_array_element(mapping->output_user_player_mapping, player_offset - offsetof(s_player_mapping_globals, output_user_player_mapping));
    if (previous_player_index != player_index) {
        if (player_index == NONE) {
            player_mapping_output_user_set_unit(output_user_index, NONE);
            mapping = player_mapping_globals;
            mapping->player_output_user_mapping.player_output_user_mapping[(unsigned short)previous_player_index] &= ~(1 << output_user_index);
            players_controller_array_element(mapping->output_user_player_mapping, player_offset - offsetof(s_player_mapping_globals, output_user_player_mapping)) = NONE;
            mapping->active_output_user_count--;
        } else {
            long absolute_player_index = datum_index_to_absolute_index(player_index);
            player_datum *player = &((player_datum *)player_data->data)[absolute_player_index];
            player_mapping_attach_output_user(output_user_index, NONE);
            mapping = player_mapping_globals;
            players_controller_array_element(mapping->output_user_player_mapping, player_offset - offsetof(s_player_mapping_globals, output_user_player_mapping)) = player_index;
            mapping->player_output_user_mapping.player_output_user_mapping[absolute_player_index] |= 1 << output_user_index;
            mapping->active_output_user_count++;
            player_mapping_output_user_set_unit(output_user_index, player->unit_index);
        }
    }
}


// @address 0x207e50 ?next@c_player_output_user_iterator@@QAA_NXZ
bool c_player_output_user_iterator::next()
{
    if (m_player_index != NONE) {
        m_output_user_index = player_mapping_get_next_output_user(m_player_index, m_output_user_index);
    }
    return m_output_user_index != NONE;
}

struct s_player_control_state;

static __forceinline void players_control_set_unit(long user_index, long unit_index)
{
    if (user_index != NONE) {
        s_player_control_globals *globals = (s_player_control_globals *)player_control_globals;
        s_player_control_output_state *state = &globals->output_state[user_index];
        if (!globals->initialized || state->unit_index != unit_index) {
            state->unit_index = unit_index;
            player_control_copy_state_from_unit(unit_index, &state->output);
        }
    }
}

// @address 0x207ea0 player_mapping_output_user_set_unit
void player_mapping_output_user_set_unit(int output_user_index, int unit_index)
{
    long previous_unit_index = player_mapping_globals->output_user_unit_mapping[output_user_index];
    if (unit_index != previous_unit_index) {
        if (unit_index != NONE) {
            player_mapping_output_user_set_unit(output_user_index, NONE);
            player_mapping_globals->output_user_unit_mapping[output_user_index] = unit_index;
            players_control_set_unit(output_user_index, unit_index);
            first_person_weapon_attach(output_user_index, unit_index, true);
            game_engine_user_has_new_unit_index(output_user_index, unit_index);
            effects_notify_unit_user_change(unit_index, output_user_index, true);
        } else {
            players_control_set_unit(output_user_index, NONE);
            first_person_weapon_attach(output_user_index, NONE, true);
            effects_notify_unit_user_change(previous_unit_index, output_user_index, false);
            player_mapping_globals->output_user_unit_mapping[output_user_index] = NONE;
        }
    }
}


// The reservation of players_globals in field layout 3.
// @address 0x207fe0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_mapping_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_mapping_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long flags)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, 0, __tls_set_g_player_mapping_globals_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = g_restricted_address[k_game_state_shared_region] + offset;
  int owner = g_registered_thread_index;
  m_member_index = member_index;
  m_thread_id = owner;
  player_mapping_globals = (s_player_mapping_globals *)address;
  return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// The allocate of player_mapping_globals' allocator (its vtable's slot): a reservation under no type.
// @address 0x208080 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_mapping_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_mapping_globals_allocator>::allocate(unsigned int size, const char *name)
{
  return reserve_memory(name, "", size, 0);
}

// The deallocate of player_mapping_globals' allocator: clears the thread's handle and frees the member.
// @address 0x208098 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_mapping_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_mapping_globals_allocator>::deallocate(void *object)
{
    // match: 0x208098: pointer __restrict qualifier prevents alias reload
    t_restricted_allocation_manager * __restrict self = this;
    player_mapping_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, self->m_member_index);
}


// @address 0x1e73d0 ?players_initialize@@YAXXZ
void players_initialize(void)
{
    player_data = data_new("players", 16, sizeof(player_datum), 0, (c_allocation_base *)&g_player_data_allocator);
    players_globals = (players_global_data *)g_players_globals_allocator.reserve_memory("players globals", 0, 284, 0);
    player_mapping_globals = (s_player_mapping_globals *)g_player_mapping_globals_allocator.reserve_memory("player mapping globals", 0, sizeof(s_player_mapping_globals), 0);
    player_mapping_initialize();
}


// The unit's facing vectors player_set_facing writes.
// @address 0x1e91c8 ?player_set_facing@@YAXJPBTreal_vector3d@@@Z
void player_set_facing(long player_index, const real_vector3d *forward)
{
    player_datum *player = player_get(player_index);
    if (!game_simulation::game_is_predicted()) {
        if (player->unit_index != NONE) {
            unit_datum *unit = (unit_datum *)object_get(player->unit_index);
            unit->unit.desired_facing_vector = *forward;
            unit->unit.desired_aiming_vector = *forward;
            unit->unit.desired_looking_vector = *forward;
            ::simulation_action_object_update(player->unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
        }
    }
    long user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (user_index != NONE)
        player_control_set_facing(user_index, forward);
}

// The zones a zone state has loaded.
static __forceinline bool players_mask_contains(unsigned long mask, unsigned long bits)
{
    return (mask & bits) == bits;
}

// Whether switching zone_state to the zone set zone_set_index has to load anything it does not have.
// @address 0x127ec0 players_is_zone_loading_required
bool players_is_zone_loading_required(const s_scenario_game_state *zone_state, long zone_set_index)
{
    const s_scenario_zone_set *zone_set = &((s_scenario_zone_set *)global_scenario->zone_sets.address)[zone_set_index];
    bool result = true;
    if (zone_state->zone_set_index == zone_set_index ||
        (players_mask_contains(zone_state->active_bsp_mask, zone_set->bsp_zone_flags) &&
        players_mask_contains(zone_state->designer_zone_mask, zone_state->designer_zone_mask & ~(zone_set_index != NONE ?
            zone_set->forbidden_designer_zone_flags : 0)) &&
        players_mask_contains(zone_state->touched_cinematic_zone_mask, zone_set->cinematic_zone_flags)))
        result = false;
    return result;
}


// chud.cpp's chud_submit_navpoint
static __forceinline void players_chud_submit_navpoint(long user_index, s_chud_navpoint *navpoint)
{
    if (user_index >= 0 && user_index < 4)
        c_chud_manager::x_persistent_user_data[user_index].m_navpoint_manager.submit_navpoint(navpoint);
}



// @address 0x2f6b18 ?submit_nav_points@c_game_engine@@UBAXJJ@Z
void c_game_engine::submit_nav_points(long user_index, long named_player_index) const
{
    long user_player_index = player_index_from_user_index_render(user_index);
    if (user_player_index != NONE) {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next()) {
            long player_index = iterator.get_index();
            bool should_draw = should_draw_nav_point(user_index, player_index);
            if (should_draw || player_index == named_player_index && named_player_index != user_player_index) {
                s_chud_navpoint navpoint;
                if (build_player_nav_point(user_index, player_index, named_player_index, !should_draw, &navpoint))
                    players_chud_submit_navpoint(user_index, &navpoint);
            }
        }
    }
}


static __forceinline short players_game_engine_index_get(void)
{
    short game_engine_index = _game_engine_type_none;
    const c_game_variant *variant = current_game_variant();
    if (variant)
        game_engine_index = (short)variant->m_game_engine_index;
    return game_engine_index;
}
static __forceinline long players_sandbox_editor_object_get(long player_index)
{
    long object_index = NONE;
    long editor_index = game_engine_globals->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
    if (editor_index != NONE)
        object_index = game_engine_globals->runtime_map_variant.m_variant_objects[editor_index].object_index;
    return object_index;
}

static __forceinline long players_input_user_get(long player_index)
{
    return player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
}
static __forceinline const c_game_engine *current_game_engine_inline(void)
{
    long game_engine_index = game_engine_globals->game_engine_index;
    if (game_engine_index < 1)
        return 0;
    if (game_engine_index > _game_engine_type_infection)
        return 0;
    return game_engines[game_engine_index];
}
// @address 0xb06a0 ?game_engine_is_player_in_edit_mode@@YA_NJPAJ0@Z
bool game_engine_is_player_in_edit_mode(long player_index, long *edited_object_index, long *object_under_cursor)
{
    bool result = false;
    if (player_index != NONE && current_game_engine_inline() && game_globals->options.game_mode == _game_mode_multiplayer &&
        !game_engine_player_is_awaiting_respawn(player_index) && players_game_engine_index_get() == _game_engine_type_sandbox)
    {
        result = player_in_edit_mode(player_index);
        if (result && edited_object_index)
            *edited_object_index = players_sandbox_editor_object_get(player_index);
        if (object_under_cursor && players_input_user_get(player_index) != NONE)
            *object_under_cursor = game_engine_globals->sandbox.object_under_cursor[datum_index_to_absolute_index(player_index)];
    }
    return result;
}

// The armaments a campaign player carries into the next level.

// moves a player onto another unit, releasing the unit it held before.
static __forceinline void players_set_point3d(real_point3d *p, float x, float y, float z) { p->x = x; p->y = y; p->z = z; }
void player_set_unit_index(long player_index, long unit_index)
{
    player_datum *player = (player_datum *)player_get(player_index);
    if (player->unit_index == unit_index)
        return;
    if (player->unit_index != NONE) {
        unit_datum *previous = ((unit_datum *)object_get(player->unit_index));
        player_mapping_set_player_unit(player_index, NONE);
        previous->unit.player_index = NONE;
        previous->unit.last_player_index = player_index;
        ::simulation_action_object_update(player->unit_index, FLAG(_simulation_unit_update_control_bit));
        ::unit_set_actively_controlled(player->unit_index, 0);
        player->unit_index = NONE;
    }
    float reset = 65536.0f;
    player->latched_control_flags = 0;
    player->latched_action_flags = 0;
    player->sprint_timer = 0;
    player->sprint_decay_timer = 0;
    players_set_point3d(&player->last_soft_ceiling_update_position, reset, reset, reset);
    if (unit_index == NONE)
        return;
    unit_datum *next = ((unit_datum *)object_get(unit_index));
    next->unit.player_index = player_index;
    next->unit.last_player_index = NONE;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_control_bit));
    ::unit_set_actively_controlled(unit_index, 1);
    long pending = player->dead_unit_index;
    player->unit_index = unit_index;
    if (pending != NONE && pending != unit_index) {
        unit_datum *pending_datum = ((unit_datum *)object_get(pending));
        if (pending_datum->object.recycling_flags & FLAG(_object_recycling_candidate))
            pending_datum->object.recycling_time = game_time_globals->time;
    }
    player->dead_unit_index = NONE;
    player_mapping_set_player_unit(player_index, unit_index);
    unit_dialogue_setup(unit_index, player->configuration.client.appearance.flags & FLAG(_female_voice_bit));
    if (current_game_engine() != 0)
        next->object.shield_vitality = player->player_traits.m_shield_vitality.get_maximum_shield_vitality();
    if (game_globals->options.game_mode == _game_mode_multiplayer) {
        player->melee_suppression_timer = 2;
        player->grenade_suppression_timer = 2;
    }
}

// @address 0x1eefc8 ?players_store_persistent_campaign_data_on_game_won@@YAXPAUs_campaign_armaments@@@Z
void players_store_persistent_campaign_data_on_game_won(s_campaign_armaments *armaments)
{
    long player_count = 0;
    memset(armaments, 0, sizeof(*armaments));
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        if (player_count >= 4)
            break;
        player_datum *player = iterator.get_datum();
        s_campaign_armaments_player *armaments_player = &armaments->player_armaments[player_count++];
        long unit_index = player->unit_index;
        if (unit_index != NONE && armaments_player) {
            unit_datum *unit = (unit_datum *)object_get(unit_index);
            long primary_weapon_index = NONE;
            long secondary_weapon_index = NONE;
            long backpack_weapon_index = NONE;
            if ((unsigned short)unit->unit.parent_seat_index != 0xffff) {
                for (long pass = 0; pass < 2; pass++) {
                    long game_time = game_time_get();
                    long best_age = 0x7fffffff;
                    long best_weapon_index = NONE;
                    for (long weapon_slot = 0; weapon_slot < 4; weapon_slot++) {
                        long age = game_time - unit->unit.weapon_last_used_at_game_time[weapon_slot];
                        if (unit->unit.weapon_object_indices[weapon_slot] != NONE &&
                            (pass == 0 || unit->unit.weapon_object_indices[weapon_slot] != primary_weapon_index) &&
                            age < best_age) {
                            best_age = age;
                            best_weapon_index = unit->unit.weapon_object_indices[weapon_slot];
                        }
                    }
                    if (pass == 0)
                        primary_weapon_index = best_weapon_index;
                    else
                        backpack_weapon_index = best_weapon_index;
                }
            } else {
                primary_weapon_index = unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_index);
                secondary_weapon_index = unit_inventory_get_weapon_or_none(unit_index, unit->unit.secondary_weapon_index);
                backpack_weapon_index = ::unit_get_current_backpack_weapon(unit_index);
            }
            if (primary_weapon_index != NONE)
                players_store_campaign_armamements_weapon(primary_weapon_index, &armaments_player->primary_weapon);
            else
                armaments_player->primary_weapon.damage_reporting_type = 0;
            if (secondary_weapon_index != NONE)
                players_store_campaign_armamements_weapon(secondary_weapon_index, &armaments_player->secondary_weapon);
            else
                armaments_player->secondary_weapon.damage_reporting_type = 0;
            if (backpack_weapon_index != NONE)
                players_store_campaign_armamements_weapon(backpack_weapon_index, &armaments_player->backpack_weapon);
            else
                armaments_player->backpack_weapon.damage_reporting_type = 0;
            for (long grenade_index = 0; grenade_index < 4; grenade_index++)
                armaments_player->grenade_counts[grenade_index] = unit->unit.grenade_counts[grenade_index];
            armaments_player->valid = true;
        } else {
            memset(armaments_player, 0, sizeof(*armaments_player));
        }
    }
}

bool players_arm_unit_from_persistent_campaign_data(struct s_campaign_armaments_player const * persistent_player, long unit_index)
{
  unit_datum *unit;
  unsigned int primary_weapon_index;
  unsigned int secondary_weapon_index;
  unsigned int backpack_weapon_index;
  unsigned char inventory_value;
  int grenade_index;
  bool success;
  unsigned char weapon_build_failed [8];

  success = false;
  if (*((unsigned char *)persistent_player) != '\0') {
    unit = (unit_datum *)object_get(unit_index);
    ::unit_delete_all_weapons(((unsigned int)unit_index));
    weapon_build_failed[0] = '\0';
    primary_weapon_index = (unsigned int)players_build_weapon_from_campaign_armaments_data(&persistent_player->primary_weapon, unit_index,
        (bool *)weapon_build_failed);
    secondary_weapon_index = (unsigned int)players_build_weapon_from_campaign_armaments_data(&persistent_player->secondary_weapon, unit_index,
        (bool *)weapon_build_failed);
    backpack_weapon_index = (unsigned int)players_build_weapon_from_campaign_armaments_data(&persistent_player->backpack_weapon, unit_index,
        (bool *)weapon_build_failed);
    grenade_index = 0;
    success = weapon_build_failed[0] == '\0';
    do {
      unit->unit.grenade_counts[grenade_index] = 0;
      inventory_value = ((unsigned char *)persistent_player)[grenade_index + 0x1a];
      unit->unit.grenade_counts[grenade_index] = inventory_value;
      if (((unsigned char)unit->unit.desired_grenade_index == 255) && ((signed char)inventory_value > 0)) {
        unit->unit.current_grenade_index = (signed char)grenade_index;
        unit->unit.desired_grenade_index = (signed char)grenade_index;
      }
      grenade_index = grenade_index + 1;
    } while (grenade_index < 4);
    if (((int)primary_weapon_index != -1) && (inventory_value = ::unit_add_weapon_to_inventory(((unsigned int)unit_index), primary_weapon_index,
        _unit_add_weapon_silently), inventory_value == '\0')) {
      ::object_delete(primary_weapon_index);
      success = false;
    }
    if (((int)backpack_weapon_index != -1) && (inventory_value = ::unit_add_weapon_to_inventory(((unsigned int)unit_index),
        backpack_weapon_index, _unit_add_weapon_silently), inventory_value == '\0')) {
      ::object_delete(backpack_weapon_index);
      success = false;
    }
    if (((int)secondary_weapon_index != -1) && (inventory_value = ::unit_add_weapon_to_inventory(((unsigned int)unit_index),
        secondary_weapon_index, _unit_add_weapon_as_secondary_weapon_silently), inventory_value == '\0')) {
      ::object_delete(secondary_weapon_index);
      success = false;
    }
  }
  return success;
}


static __forceinline bool players_color_index_valid(signed char color_index)
{
    return color_index >= NONE && color_index < k_profile_color_limit;
}

static __forceinline bool players_emblem_flags_valid(unsigned char flags)
{
    bool valid = true;
    valid = valid && (flags & ~7) == 0;
    return valid;
}

// @address 0x1f02d0 player_appearance_valid
bool player_appearance_valid(const s_player_appearance *player_appearance)
{
    bool valid = true;
    unsigned long color_index = 0;
    for (;;) {
        valid = valid && players_color_index_valid(player_appearance->change_color_index[color_index]);
        if (++color_index >= sizeof(player_appearance->change_color_index))
            break;
    }
    valid = valid && player_appearance->player_model_choice >= 0 && player_appearance->player_model_choice < k_player_model_choice_count;
    valid = valid && player_appearance->emblem_info.foreground_emblem_index < 80;
    valid = valid && player_appearance->emblem_info.background_emblem_index < 48;
    for (long model_index = 0; model_index < 2; model_index++) {
        long permutation_index = 0;
        for (;;) {
            valid = valid && player_appearance->model_permutations[model_index][permutation_index] < 32;
            if (++permutation_index >= 4)
                break;
        }
    }
    valid = valid && players_emblem_flags_valid(player_appearance->emblem_info.emblem_info_flags);
    valid = valid && player_appearance->emblem_info.primary_color_index >= 0 && player_appearance->emblem_info.primary_color_index < k_profile_color_limit;
    valid = valid && player_appearance->emblem_info.secondary_color_index >= 0 && player_appearance->emblem_info.secondary_color_index < k_profile_color_limit;
    valid = valid && player_appearance->emblem_info.background_color_index >= 0 && player_appearance->emblem_info.background_color_index < k_profile_color_limit;
    valid = valid && player_appearance->emblem_info.pad == 0;
    return valid;
}


static __forceinline float point_distance3d(const real_point3d *a, const real_point3d *b)
{
    real_vector3d v;
    vector_from_points3d(a, b, &v);
    return sqrtf(v.j * v.j + v.k * v.k + v.i * v.i);
}

// The distance from a scenario point to the nearest living player unit, in quarter units (0x7fff when none).
// @address 0x524960 point_distance
short point_distance(const cs_point *scenario_point)
{
    short closest_distance = 0x7fff;
    real_point3d position;
    ::ai_point_get_position(&scenario_point->position, &position);
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (TEST_BIT(player->flags, _player_active_in_game_bit) && !TEST_BIT(player->flags, _player_left_game_bit) && player->unit_index != NONE) {
            real_point3d origin;
            object_get_origin(player->unit_index, &origin);
            float distance = point_distance3d(&position, &origin) * 4.0f;
            if (distance < closest_distance)
                closest_distance = (short)distance;
        }
    }
    return closest_distance;
}

static __forceinline bool players_vector2d_valid(const real_vector2d *vector)
{
    return valid_real(vector->i) && valid_real(vector->j);
}
static __forceinline bool players_interaction_valid(const s_player_interaction *interaction)
{
    bool valid = true;
    valid = valid && interaction != 0;
    valid = valid && interaction->type < k_player_interaction_count;
    if (valid && interaction->type != _player_interaction_none)
        valid = valid && interaction->object_index != NONE;
    return valid;
}
static __forceinline bool players_action_context_valid(const s_player_action_context *context)
{
    bool valid = true;
    valid = valid && context != 0;
    valid = valid && players_interaction_valid(&context->interaction);
    return valid;
}

// Whether a player action (as it arrives from a client) holds only values in range.
// @address 0xb31b8 player_action_valid
bool player_action_valid(player_action *action)
{
    bool valid = true;
    valid = valid && action != 0;
    valid = valid && action->control_context >= 0 && action->control_context < k_player_action_control_context_count;
    if (action->control_context == _player_action_control_context_unit)
        valid = valid && action->control_context_identifier < 16;
    else
        valid = valid && action->control_context_identifier == 255;
    valid = valid && valid_real(action->desired_facing_angles.pitch);
    valid = valid && valid_real(action->desired_facing_angles.yaw);
    valid = valid && valid_real(action->primary_trigger);
    valid = valid && valid_real(action->secondary_trigger);
    valid = valid && action->primary_trigger >= 0.0f && action->primary_trigger <= 1.0f;
    valid = valid && players_vector2d_valid(&action->throttle);
    valid = valid && action->throttle.i >= -1.0f && action->throttle.i <= 1.0f;
    valid = valid && action->throttle.j >= -1.0f && action->throttle.j <= 1.0f;
    valid = valid && (action->desired_weapon_set.weapon_indices[0] == NONE || action->desired_weapon_set.weapon_indices[0] >= 0 && action->desired_weapon_set.weapon_indices[0] < 4);
    valid = valid && (action->desired_weapon_set.weapon_indices[1] == NONE || action->desired_weapon_set.weapon_indices[1] >= 0 && action->desired_weapon_set.weapon_indices[1] < 4);
    valid = valid && (action->desired_weapon_set.weapon_indices[0] == NONE || action->desired_weapon_set.weapon_indices[0] != action->desired_weapon_set.weapon_indices[1]);
    valid = valid && (action->desired_grenade_index == NONE || action->desired_grenade_index >= 0 && action->desired_grenade_index < 4);
    valid = valid && (action->desired_zoom_level == NONE || action->desired_zoom_level >= 0 && action->desired_zoom_level < 4);
    valid = valid && (action->action_flags & ~0x3fffUL) == 0;
    valid = valid && aim_assist_targeting_valid(&action->aim_assist_data);
    return valid && players_action_context_valid(&action->action_context);
}

// Whether a zone transition is possible without loading a different destination.
// @address 0x1ec468 zone_set_switches_compatible
bool zone_set_switches_compatible(long local_begin_zone_set_switch_trigger_volume_index, long local_commit_zone_set_switch_trigger_volume_index, long global_begin_zone_set_switch_trigger_volume_index, long global_commit_zone_set_switch_trigger_volume_index)
{
    bool result = false;
    scenario *scenario_definition = global_scenario;
    if (local_begin_zone_set_switch_trigger_volume_index != NONE) {
        short zone_set_index =
            ((s_scenario_zone_set_switch_trigger_volume *)scenario_definition->zone_set_switch_trigger_volumes.address)[local_begin_zone_set_switch_trigger_volume_index].begin_zone_set_index;
        s_scenario_game_state zone_state;
        zone_state.flags = FLAG(_scenario_using_designer_zones_bit);
        zone_state.zone_set_index = global_zone_set_index;
        zone_state.active_bsp_mask = g_active_structure_bsp_mask;
        zone_state.designer_zone_mask = g_active_designer_zone_mask;
        zone_state.touched_bsp_mask = g_touched_structure_bsp_mask;
        zone_state.cinematic_zone_mask = g_active_cinematic_zone_mask;
        zone_state.touched_cinematic_zone_mask = g_touched_cinematic_zone_mask;
        if (!players_is_zone_loading_required(&zone_state, zone_set_index))
            result = true;
    } else if (global_commit_zone_set_switch_trigger_volume_index != NONE) {
        if (((s_scenario_zone_set_switch_trigger_volume *)scenario_definition->zone_set_switch_trigger_volumes.address)[global_commit_zone_set_switch_trigger_volume_index].commit_zone_set_index ==
            ((s_scenario_zone_set_switch_trigger_volume *)scenario_definition->zone_set_switch_trigger_volumes.address)[local_commit_zone_set_switch_trigger_volume_index].commit_zone_set_index)
            result = true;
    } else {
        result = false;
    }
    return result;
}


// @address 0x1e97b8 ?players_update_activation@@YAXXZ
void players_update_activation(void)
{
    if (!game_simulation::game_is_predicted()) {
        c_player_data_iterator<player_datum> iterator;
        iterator.begin(player_data);
        while (iterator.next()) {
            unsigned long flags = iterator.get_datum()->flags;
            player_datum *p = iterator.get_datum();
            if (!(flags & FLAG(_player_left_game_bit))) {
                bool active = (flags & FLAG(_player_active_in_game_bit)) != 0;
                bool queue_event = false;
                if (game_is_distributed()) {
                    if (!game_is_playback()) {
                        active = simulation_get_machine_active_in_game(&p->machine_identifier);
                        queue_event = true;
                    }
                } else active = true;
                if (((flags & FLAG(_player_active_in_game_bit)) != 0) != active) {
                    if (queue_event) {
                        s_simulation_queue_player_event_data data;
                        memset(&data.respawn_target_absolute_player_index, 0, sizeof(data.respawn_target_absolute_player_index));
                        data.active_in_game = active;
                        simulation_queue_player_event_insert(_simulation_queue_player_event_activation_status, iterator.iterator.index, &data);
                    } else {
                        if (active) p->flags = flags | FLAG(_player_active_in_game_bit); else p->flags = flags & ~FLAG(_player_active_in_game_bit);
                        if (active) game_engine_player_activated(iterator.iterator.index);
                    }
                }
            }
        }
    }
}

// @address 0x1e7b18 players_rebuild_user_mapping
void players_rebuild_user_mapping(int force_rebuild)
{
    if (!game_is_playback())
        return;
    if ((unsigned char)force_rebuild != 0) {
        c_player_with_unit_iterator it;
        it.iterator.absolute_index = -1;
        it.iterator.index = -1;
        it.iterator.data = player_data;
        it.datum = (player_datum *)data_iterator_next(&it.iterator);
        if (it.datum != 0) {
            do {
                long player_index = it.iterator.index;
                player_mapping_set_input_user(player_index, -1);
                long absolute_player_index = datum_index_to_absolute_index(player_index);
                s_player_mapping_globals *globals = player_mapping_globals;
                long user_index = globals->player_input_controller_mapping[absolute_player_index];
                if (user_index != -1) {
                    globals->input_controller_player_mapping[user_index] = -1;
                    globals->player_input_controller_mapping[absolute_player_index] = -1;
                    globals->active_input_controller_count--;
                }
                it.datum = (player_datum *)data_iterator_next(&it.iterator);
            } while (it.datum != 0);
        }
        s_player_mapping_globals *globals = player_mapping_globals;
        for (long controller = 0; controller < 4; controller++) {
            long occupant = globals->output_user_player_mapping[controller];
            if (occupant != -1) {
                player_mapping_output_user_set_unit(controller, -1);
                globals = player_mapping_globals;
                globals->player_output_user_mapping.player_output_user_mapping[datum_index_to_absolute_index(occupant)] &= ~(1 << controller);
                globals->output_user_player_mapping[controller] = -1;
                globals->active_output_user_count--;
            }
        }
    }
    if (saved_film_manager_globals.reproduction_mode_enabled != 0) {
        long map[4];
        memset(map, -1, sizeof(map));
        c_player_with_unit_iterator it;
        it.iterator.absolute_index = -1;
        it.iterator.index = -1;
        it.iterator.data = player_data;
        it.datum = (player_datum *)data_iterator_next(&it.iterator);
        if (it.datum != 0) {
            players_global_data *globals = players_globals;
            do {
                if (it.datum->machine_index == globals->local_machine_index)
                    map[it.datum->machine_user_index] = it.iterator.index;
                it.datum = (player_datum *)data_iterator_next(&it.iterator);
            } while (it.datum != 0);
        }
        long user = 0;
        long *slot = map;
        do {
            player_mapping_attach_output_user(user, *slot);
            user++;
            slot++;
        } while (user < 4);
        return;
    }
    long fallback = -1;
    players_global_data *globals = players_globals;
    if (globals->local_machine_index != -1) {
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next()) {
            if (iterator.get_datum()->machine_index == globals->local_machine_index) {
                fallback = iterator.get_index();
                break;
            }
        }
    }
    if (fallback == -1) {
        c_player_in_game_iterator iterator;
        iterator.begin();
        if (iterator.next())
            fallback = iterator.get_index();
    }
    for (long user = 0; user < 4; user++) {
        if (controller_index_from_user_index(user) != -1) {
            if (player_index_from_user_index_render(user) == -1)
                player_mapping_attach_output_user(user, fallback);
        }
    }
    if ((unsigned short)player_mapping_globals->active_output_user_count == 0)
        player_mapping_attach_output_user(0, fallback);
}


// @address 0x1e7620 ?players_initialize_for_saved_game@@YAXJ@Z
void players_initialize_for_saved_game(long game_state_proc_flags)
{
    if (TEST_BIT(game_state_proc_flags, _rebuild_players_bit)) {
        s_machine_identifier local_machine_identifier;
        long local_player_count;
        game_player_options local_players[16];
        user_interface_build_local_machine_and_players(&local_machine_identifier, &local_player_count, local_players);
        players_remap_local_machine(&local_machine_identifier, local_players);
    }
    if (game_is_playback())
        players_rebuild_user_mapping(true);
}


void player_set_configuration(long player_index, const s_player_configuration *configuration_data)
{
    player_datum *player = player_get(player_index);
    s_player_configuration previous;
    previous = player->configuration;
    player->desired_configuration = *configuration_data;
    s_player_configuration configuration = *configuration_data;
    long game_mode = game_globals->options.game_mode;
    if (game_mode == 1)
        configuration.host.team_index = game_mode;
    signed char mode = configuration.client.appearance.player_model_choice;
    mode = (mode > _player_model_choice_spartan ? mode : _player_model_choice_spartan) < k_player_model_choice_count ? (mode > _player_model_choice_spartan ? mode : _player_model_choice_spartan) : 2;
    configuration.client.appearance.player_model_choice = mode;
    signed char model = configuration.client.campaign_difficulty_completed;
    if (model >= 0 && model < k_campaign_progress_complete_count)
        configuration.client.campaign_difficulty_completed = _campaign_progress_none;
    game_engine_player_prepare_to_change_team(player_index, configuration.host.team_index);
    player->configuration = configuration;
    wcsncmp(previous.host.name, player->configuration.host.name, 16);
    long previous_team = previous.host.team_index;
    if (previous_team != player->configuration.host.team_index)
        game_engine_player_changed_teams(player_index, (e_game_team)previous_team, (e_game_team)player->configuration.host.team_index);
    if (player->unit_index != -1)
        ::player_copy_object_appearance(player_index, player->unit_index);
}

// @address 0x1ee0d8 player_handle_interaction_press
unsigned char player_handle_interaction_press(long player_index, const s_player_interaction *interaction)
{
    unsigned char result = false;
    player_datum *player = player_get(player_index);
    if (interaction->type == _player_interaction_flip_vehicle && ::player_interaction_exists(player_index, _object_mask_vehicle, interaction)) {
        unsigned char predicted = false;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            predicted = true;
        if (predicted) {
            long unit_index = player->unit_index;
            if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion)) {
                long references[2];
                references[1] = unit_index;
                references[0] = interaction->object_index;
                simulation_event_generate(_simulation_event_type_vehicle_flip, 2, references, -1, 0, 0,
                    g_network_configuration.simulation_events[_simulation_event_type_vehicle_flip].cancel_timer_milliseconds);
            }
        } else {
            action_request request;
            memset(&request, 0, sizeof(request));
            request.type = _action_vehicle_flip;
            request.vehicle_flip.flipper_unit_index = player->unit_index;
            action_submit(interaction->object_index, &request);
        }
        result = true;
    }
    return result;
}
// @address 0x1ee208 ?player_handle_interaction_held@@YA_NJPBUs_player_interaction@@@Z
static __forceinline void players_training_device_touched(long device_index, long player_index)
{
    long input_user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (input_user_index != -1)
        ((s_player_training_user *)player_training_globals)[input_user_index].recently_touched_device_timer = game_time_globals->tick_rate;
}
static __forceinline int players_user_index_out_of_range(long user_index) { if (user_index < 0) return 1; if (user_index >= 4) return 1; return 0; }
bool player_handle_interaction_held(long player_index, const s_player_interaction *interaction)
{
    player_datum *player = player_get(player_index);
    bool result = false;
    // Function-scope requests: each switch arm's request keeps its own stack slot (112/176/240).
    action_request seat_request;
    action_request interact_request;
    action_request pickup_request;
    switch (interaction->type) {
    case _player_interaction_touch_device: {
        if (!::player_interaction_exists(player_index, _object_mask_device, interaction))
            break;
        bool predicted = result;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            predicted = true;
        if (predicted) {
            long unit_index = player->unit_index;
            if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion)) {
                long references[2];
                references[1] = unit_index;
                references[0] = interaction->object_index;
                simulation_event_generate(_simulation_event_type_device_touch, 2, references, -1, 0, 0,
                g_network_configuration.simulation_events[_simulation_event_type_device_touch].cancel_timer_milliseconds);
            }
            players_training_device_touched(interaction->object_index, player_index);
        } else {
            device_touched(interaction->object_index, player->unit_index);
            players_training_device_touched(interaction->object_index, player_index);
        }
        result = true;
        break;
    }
    case _player_interaction_evict_from_vehicle:
    case _player_interaction_enter_vehicle:
    case _player_interaction_board_vehicle: {
        if (!::player_interaction_exists(player_index, _object_mask_unit, interaction))
            break;
        short seat_index = interaction->seat_index;
        object_datum *object = object_get(interaction->object_index);
        unit_definition *definition =
            (unit_definition *)tag_get(NONE, object->definition_index);
        if (seat_index >= 0 && seat_index < definition->seats.count()) {
            bool can_enter; long evict_seat;
            { long out_seat_index = -1;
            bool flag_b = false;
            bool flag_a = false;
            can_enter = unit_can_enter_seat(player->unit_index, interaction->object_index, seat_index, &out_seat_index, &flag_b, &flag_a);
            evict_seat = out_seat_index;
            }
            if (can_enter) {
                bool predicted = result;
                if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                    predicted = true;
                if (predicted) {
                    long unit_index = player->unit_index;
                    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion)) {
                        long references[2];
                        references[0] = unit_index;
                        references[1] = interaction->object_index;
                        long seat_payload = seat_index;
                        simulation_event_generate(_simulation_event_type_unit_enter_vehicle, 2, references, -1, 4, &seat_payload,
                            g_network_configuration.simulation_events[_simulation_event_type_unit_enter_vehicle].cancel_timer_milliseconds);
                    }
                } else {
                    memset(&seat_request, 0, sizeof(seat_request));
                    seat_request.type = _action_vehicle_enter;
                    seat_request.vehicle_enter.vehicle_index = interaction->object_index;
                    seat_request.vehicle_enter.seat_index = seat_index;
                    seat_request.vehicle_enter.immediate = false;
                    seat_request.vehicle_enter.force_entry = false;
                    action_submit(player->unit_index, &seat_request);
                }
                result = true;
            } else if (evict_seat != -1) {
                object_datum *occupant = object_get(evict_seat);
                bool predicted = result;
                if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                    predicted = true;
                if (!predicted) {
                    if (((unit_datum *)occupant)->unit.actor_index != -1)
                        ai_try_vehicle_eviction(((unit_datum *)occupant)->unit.actor_index, player->unit_index, true);
                }
                result = true;
            }
        }
        break;
    }
    case _player_interaction_banned_vehicle_entrance: {
        long perspective = -1;
        s_chud_globals_definition *chud = ((s_chud_globals_definition *)chud_globals);
        for (;;) {
            if (player_index != NONE)
                perspective = player_mapping_get_next_output_user(player_index, perspective);
            if (perspective == -1)
                break;
            if (!players_user_index_out_of_range(perspective) && chud != 0) {
                long sound_index = chud->skins[chud_get_active_skin_index(perspective)].banned_vehicle_entrance_sound.index;
#if !defined(_XBOX) || defined(__clang__)
                if (campaign_bot_user(perspective))
                    sound_index = -1;
#endif
                if (sound_index != -1) {
                    unspatialized_impulse_sound_new(sound_index, 1.0f);
                    chud = ((s_chud_globals_definition *)chud_globals);
                }
            }
        }
        result = true;
        break;
    }
    case _player_interaction_trade_weapon: {
        if (!::player_interaction_exists(player_index, _object_mask_biped, interaction))
            break;
        bool predicted = result;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            predicted = true;
        if (predicted)
            break;
        memset(&interact_request, 0, sizeof(interact_request));
        interact_request.weapon_trade.player_index = player_index;
        interact_request.type = _action_weapon_trade;
        result = action_submit(interaction->object_index, &interact_request);
        break;
    }
    case _player_interaction_pick_up_equipment: {
        if (!::player_interaction_exists(player_index, _object_mask_equipment, interaction))
            break;
        long object_index = interaction->object_index;
        long unit_index = player->unit_index;
        if (!unit_can_pickup_equipment(unit_index, object_index))
            break;
        bool predicted = result;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            predicted = true;
        if (predicted) {
            if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon)) {
                long references[2];
                references[0] = unit_index;
                references[1] = object_index;
                unsigned short payload; memset(&payload, 0, sizeof(payload));
                simulation_event_generate(_simulation_event_type_unit_equipment_pickup, 2, references, -1, 2, &payload,
                    g_network_configuration.simulation_events[_simulation_event_type_unit_equipment_pickup].cancel_timer_milliseconds);
            }
            result = true;
        } else {
            memset(&pickup_request, 0, sizeof(pickup_request));
            pickup_request.equipment_pickup.equipment_index = object_index;
            pickup_request.type = _action_equipment_pickup;
            result = action_submit(player->unit_index, &pickup_request);
        }
        break;
    }
    }
    return result;
}


// @address 0x207ac0 player_mapping_set_input_controller
void player_mapping_set_input_controller(long player_index, long input_controller_index)
{
    unsigned long controller_offset = ((unsigned short)player_index + offsetof(s_player_mapping_globals, player_input_controller_mapping) / sizeof(long)) * sizeof(long);
    s_player_mapping_globals *mapping = player_mapping_globals;
    long previous_controller = players_controller_array_element(
        mapping->player_input_controller_mapping, controller_offset - offsetof(s_player_mapping_globals, player_input_controller_mapping));
    if (previous_controller != input_controller_index) {
        if (input_controller_index == NONE) {
            mapping->input_controller_player_mapping[previous_controller] = NONE;
            players_controller_array_element(mapping->player_input_controller_mapping,
                controller_offset - offsetof(s_player_mapping_globals, player_input_controller_mapping)) = NONE;
            mapping->active_input_controller_count--;
            return;
        }
        player_mapping_set_input_controller(player_index, NONE);
        mapping = player_mapping_globals;
        players_controller_array_element(mapping->player_input_controller_mapping,
            controller_offset - offsetof(s_player_mapping_globals, player_input_controller_mapping)) = input_controller_index;
        mapping->input_controller_player_mapping[input_controller_index] = player_index;
        mapping->active_input_controller_count++;
    }
}


// @address 0x1ed0d8 player_evaluate_interaction_compute_weight
static __forceinline real_point3d players_aim_camera_value(long unit_index)
{
  real_point3d position;
  unit_get_camera_position(unit_index, &position);
  return position;
}
float player_evaluate_interaction_compute_weight(long unit_index, long object_index)
{
  unit_datum *object = ((unit_datum *)object_get(unit_index));
  real_point3d head = players_aim_camera_value(unit_index);
  real_point3d position = ((unit_datum *)object_get(object_index))->object.bounding_sphere_center;
  real_vector3d direction;
  direction.i = position.x - head.x;
  direction.j = position.y - head.y;
  direction.k = position.z - head.z;
  float distance = normalize3d(&direction);
  float result = distance * distance;
  float dot = dot_product3d(&object->unit.aiming_vector, &direction);
  if (distance < real_constant_pool_one()) {
    if (dot > 0.93969262f) {
      result = (real_constant_pool_one() - (dot - 0.93969262f) * 16.5817184f) * result;
    }
  }
  return result;
}

// @address 0x1ed1e0 player_evaluate_interaction
extern "C" bool player_evaluate_interaction(long player_index, const s_player_interaction *interaction, s_player_action_context *current_interaction)
{
    player_datum *player = player_get(player_index);
    bool result;
    if (current_interaction->interaction.type < interaction->type) {
        result = true;
    } else if (current_interaction->interaction.type == interaction->type) {
        float current = player_evaluate_interaction_compute_weight(player->unit_index, current_interaction->interaction.object_index);
        result = player_evaluate_interaction_compute_weight(player->unit_index, interaction->object_index) < current;
    } else {
        result = false;
    }
    if (result) {
        current_interaction->interaction = *interaction;
        if (simulation_query_local_predictive_control(player->unit_index, _simulation_query_control_weapon))
            simulation_request_object_refresh(interaction->object_index);
    }
    return result;
}

enum
{
    _unit_nearby_seat_result_none = 0,
    _unit_nearby_seat_result_occupied_by_friend,
    _unit_nearby_seat_result_banned_entry,
    _unit_nearby_seat_result_empty,
    _unit_nearby_seat_result_boarding,
    k_unit_nearby_seat_results_count
};

// @address 0x1ed2b8 player_consider_unit_interaction
extern "C" bool player_consider_unit_interaction(long player_index, long unit_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    bool result = false;
    if (player->unit_index != unit_index
        && (unsigned char)((object_get(unit_index)->damage_flags >> _object_dead_bit) & 1) == 0
        && (object_get_type(unit_index) != _object_type_vehicle || !vehicle_is_flipped(unit_index))
        && !TEST_BIT(player->flags, _player_vehicle_entrance_ban_bit))
    {
        short seat_type = _unit_nearby_seat_result_none;
        long vehicle_index = NONE;
        short seat_index = NONE;
        {
            bool exit = false;
            float distance = 3.4028234663852886e38f;
            unit_consider_nearby_seats(player->unit_index, unit_index, &vehicle_index, &seat_index, &seat_type, &distance, &exit);
        }
        if (seat_type != _unit_nearby_seat_result_none)
        {
            s_player_interaction interaction;
            memset(&interaction, 0, sizeof(interaction));
            switch (seat_type)
            {
            case _unit_nearby_seat_result_empty: interaction.type = _player_interaction_enter_vehicle; break;
            case _unit_nearby_seat_result_occupied_by_friend: interaction.type = _player_interaction_evict_from_vehicle; break;
            case _unit_nearby_seat_result_boarding: interaction.type = _player_interaction_board_vehicle; break;
            case _unit_nearby_seat_result_banned_entry: interaction.type = _player_interaction_banned_vehicle_entrance; break;
            }
            interaction.object_index = vehicle_index;
            interaction.seat_index = seat_index;
            result = player_evaluate_interaction(player_index, &interaction, context);
        }
    }
    return result;
}

static __forceinline float players_flipped_vehicle_distance_squared(const real_point3d *a, const real_point3d *b)
{
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    float dx = b->x - a->x;
    float dz_squared = dz * dz;
    float dist_squared = dz_squared + dy * dy;
    dist_squared += dx * dx;
    return dist_squared;
}
// @address 0x1ed438 player_consider_vehicle_interaction
extern "C" bool player_consider_vehicle_interaction(long player_index, long vehicle_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    vehicle_datum *target = (vehicle_datum *)object_get(vehicle_index);
    bool result = false;
    if ((unsigned char)((target->object.damage_flags >> _object_dead_bit) & 1) == 0) {
        if (vehicle_is_flipped(vehicle_index)) {
            long unit_index = player->unit_index;
            vehicle_datum *unit = (vehicle_datum *)object_get(unit_index);
            if ((unsigned char)((target->vehicle.flags >> _vehicle_upending_bit) & 1) == 0 && target->unit.motion_control_unit_index == NONE) {
                float radius = unit->object.bounding_sphere_radius + target->object.bounding_sphere_radius;
                if (players_flipped_vehicle_distance_squared(&unit->object.bounding_sphere_center, &target->object.bounding_sphere_center) < radius * radius
                    && unit_can_access_object(unit_index, vehicle_index)) {
                    s_player_interaction interaction = {};
                    interaction.object_index = vehicle_index;
                    interaction.type = _player_interaction_flip_vehicle;
                    result = player_evaluate_interaction(player_index, &interaction, context);
                }
            }
        }
        if (TEST_BIT(1 << object_get_type(player->unit_index), _object_type_biped)) {
            c_multi_unit_passenger_iterator iterator;
            iterator.begin(vehicle_index);
            if (iterator.next()) {
                do {
                    long passenger_index = iterator.m_passenger_unit_index;
                    if (TEST_BIT(1 << object_get_type(passenger_index), _object_type_biped)
                        && game_team_is_enemy((e_game_team)player->configuration.host.team_index, (e_game_team)((unit_datum
                            *)object_get(passenger_index))->unit.team_index)) {
                        context->melee_target_unit_index = biped_calculate_better_melee_target(player->unit_index, passenger_index, context->melee_target_unit_index);
                    }
                } while (iterator.next());
            }
        }
    }
    return result;
}

// @address 0x1ed730 player_consider_device_interaction
extern "C" bool player_consider_device_interaction(long player_index, long device_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    object_datum *device = (object_datum *)object_get(device_index);
    unit_datum *unit = ((unit_datum *)object_get(player->unit_index));
    bool result = false;
    real_point3d camera_position;
    unit_get_camera_position(player->unit_index, &camera_position);
    if (fast_vector_intersects_sphere(&camera_position, &unit->unit.aiming_vector, &device->bounding_sphere_center, device->bounding_sphere_radius)
        && device_allow_interaction(device_index, &camera_position, &unit->unit.aiming_vector)
        && (device->owner_team_index == NONE || player->configuration.host.team_index == device->owner_team_index))
    {
        s_player_interaction interaction;
        memset(&interaction, 0, sizeof(interaction));
        interaction.type = _player_interaction_touch_device;
        interaction.object_index = device_index;
        result = player_evaluate_interaction(player_index, &interaction, context);
    }
    return result;
}

// @address 0xb0518 ?unit_get_camera_info@@YAXJPAUs_unit_camera_info@@@Z


static __forceinline unit_datum *players_camera_object_get(long index,long mask){return (unit_datum *)object_get(index);}
static __forceinline long players_camera_current_weapon(long index)
{
    unit_datum *u = players_camera_object_get(index, _object_mask_unit);
    long result = -1;
    if (u->unit.current_weapon_index != -1)
        result = u->unit.weapon_object_indices[u->unit.current_weapon_index];
    return result;
}
void unit_get_camera_info(long unit_index,s_unit_camera_info *camera_info){
 camera_info->unit_index=unit_index;camera_info->seat_index=-1;camera_info->unit_camera=0;camera_info->support_weapon_index=-1;
 if(unit_index!=-1){
  unit_datum *u=players_camera_object_get(unit_index,_object_mask_unit);
  unit_get_camera_position(unit_index,&camera_info->unit_origin);
  if(u->unit.parent_seat_index!=-1){
   unit_datum *parent=players_camera_object_get(u->object.parent_object_index,_object_mask_unit);
   unit_definition *definition=(unit_definition*)tag_get('unit',parent->object.definition_index);
   unit_seat *seat=&definition->seats[u->unit.parent_seat_index];
   camera_info->unit_index=u->object.parent_object_index;camera_info->unit_camera=&seat->camera;camera_info->seat_index=u->unit.parent_seat_index;
   if(((unsigned char)((seat->flags>>_unit_seat_has_third_person_camera_bit)&1)) && ((unsigned char)((seat->flags>>_unit_seat_is_driver_bit)&1)))object_get_center_of_mass(camera_info->unit_index,&camera_info->unit_origin);
  }else{unit_definition *definition=(unit_definition*)tag_get('unit',u->object.definition_index);camera_info->unit_camera=&definition->camera;}
  long weapon=players_camera_current_weapon(camera_info->unit_index);
  if (weapon != -1)
  {
      unit_datum *w = players_camera_object_get(weapon, _object_mask_weapon);
      weapon_definition *definition = (weapon_definition *)tag_get('weap', w->object.definition_index);
      if ((unsigned char)((definition->flags >> _weapon_support_bit) & 1))
          camera_info->support_weapon_index = weapon;
  }
 }
}


static __forceinline float players_normalize_facing(real_vector3d *vector, const real_matrix4x3 *identity)
{
    return normalize3d_with_default(vector, &identity->forward);
}


// @address 0x1ea7f8 player_teleport_internal_postprocess
extern "C" void player_teleport_internal_postprocess(long player_index, long source_unit_index, bool play_teleport_effect)
{
#if !defined(_XBOX) || defined(__clang__)
    PD_EVENT(PD_TELEPORT, player_index & 15, play_teleport_effect, source_unit_index == -1 ? -1 : source_unit_index & 0xffff, 0);
#endif
    player_datum *player = player_get(player_index);
    long root_index = NONE;
    long object_index = player->unit_index;
    while (object_index != NONE) {
        root_index = object_index;
        object_index = object_get(object_index)->parent_object_index;
    }
    object_set_velocities(root_index, global_zero_vector3d, global_zero_vector3d);
    c_output_user_iterator iterator(player_index); while(iterator.next()) chud_motion_sensor_invalidate(iterator.get_index());
    if (source_unit_index != NONE) {
        {
            real_vector3d facing = object_get(source_unit_index)->forward;
            player_set_facing(player_index, &facing);
        }
        if (TEST_BIT(1 << object_get_type(source_unit_index), _object_type_biped) && TEST_BIT(1 << object_get_type(player->unit_index), _object_type_biped)) {
            real_point3d position;
            object_get_center_of_mass(source_unit_index, &position);
            real_vector3d velocity, angular_velocity;
            if (object_get_early_mover_local_space_velocity(source_unit_index, &position, &velocity, &angular_velocity, false, false))
            {
                object_in_early_mover_join(source_unit_index, player->unit_index);
                object_set_velocities(player->unit_index, &velocity, 0);
            }
        }
    }
    if (play_teleport_effect) player->flags |= FLAG(_player_play_coop_spawn_effect_bit);
}


static __forceinline void players_control_vectors(
    long player_index, const real_vector3d *aiming, const real_vector2d *throttle, real_vector3d *out_aiming, real_vector3d *out_throttle)
{
    real_vector3d aiming_copy = *aiming;
    real_vector2d throttle_copy = *throttle;
    memcpy(out_aiming, &aiming_copy, sizeof(aiming_copy));
    out_throttle->i = throttle_copy.i;
    out_throttle->j = throttle_copy.j;
    out_throttle->k = 0.0f;
}
static __forceinline object_header_datum &players_control_header_element(object_header_datum *headers, unsigned long byte_offset)
{
    return *(object_header_datum *)((unsigned char *)headers + byte_offset);
}
// @address 0x1ec0e0 ?player_submit_control@@YAXJJPAUplayer_action@@@Z
void player_submit_control(long player_index, long unit_index, player_action *action)
{
    real_vector3d aiming;
    player_build_aiming_vector_from_facing(player_index, &action->desired_facing_angles, &aiming);
    real_vector3d facing, throttle;
    players_control_vectors(player_index, &aiming, &action->throttle, &facing, &throttle);
    unit_control_data control;
    unit_control_clear(&control);
    control.aiming_vector = aiming;
    control.looking_vector = aiming;
    control.facing_vector = aiming;
    control.control_flags = action->control_flags;
    control.throttle = throttle;
    if (action->map_editor_data.flags & FLAG(_player_action_map_editor_flag_moving_up)) control.throttle.k = 1.0f;
    if (action->map_editor_data.flags & FLAG(_player_action_map_editor_flag_moving_down)) control.throttle.k -= 1.0f;
    control.primary_trigger = action->primary_trigger;
    control.secondary_trigger = action->secondary_trigger;
    control.weapon_set = action->desired_weapon_set;
    control.grenade_index = action->desired_grenade_index;
    control.animation_seat = _string_id_global__combat;
    control.zoom_level = action->desired_zoom_level;
    control.aiming_speed = _unit_aiming_speed_alert;
    memcpy(&control.aim_assist_data, &action->aim_assist_data, sizeof(control.aim_assist_data));
    unsigned long unit_offset = ((unsigned long)unit_index << 4) & 0xffff0UL;
    control.control_flags |= FLAG(_unit_control_lock_facing_to_aiming_bit);
    unit_datum *unit = (unit_datum *)players_control_header_element((object_header_datum *)object_header_data->data, unit_offset).datum;
    SET_BIT(unit->unit.unit_flags, _unit_velocity_exceeds_motion_sensor_threshold_bit, action->player_velocity_exceeds_motion_sensor_threshold);
    unit_control(unit_index, &control);
}


static __forceinline bool players_transition_enabled(long index)
{
    bool enabled = false;
    if ((unsigned long)index <= 349)
        enabled = !TEST_BIT(players_globals->disabled_zone_set_switch_trigger_volume_flags[index >> 5], index & 31);
    return enabled;
}
// @address 0x1ec2a0 player_find_zone_set_switches
// match: 0x1ec2a0: pointer __restrict qualifier prevents alias reload
extern "C" bool player_find_zone_set_switches(long unit_index, long *__restrict out_begin_zone_set_switch_trigger_volume_index, long *__restrict out_commit_zone_set_switch_trigger_volume_index)
{
    bool result = false;
    if (unit_index != NONE)
    {
        long destination = NONE;
        long transition = NONE;
        scenario *definition = global_scenario;
        s_scenario_game_state zone_state;
        zone_state.flags = FLAG(_scenario_using_designer_zones_bit);
        long zone_set_index = global_zone_set_index;
        zone_state.zone_set_index = zone_set_index;
        zone_state.active_bsp_mask = g_active_structure_bsp_mask;
        zone_state.designer_zone_mask = g_active_designer_zone_mask;
        zone_state.touched_bsp_mask = g_touched_structure_bsp_mask;
        zone_state.cinematic_zone_mask = g_active_cinematic_zone_mask;
        zone_state.touched_cinematic_zone_mask = g_touched_cinematic_zone_mask;
        for (long index = 0; index < definition->zone_set_switch_trigger_volumes.count; index++) {
            if (players_transition_enabled(index)) {
                s_scenario_zone_set_switch_trigger_volume *entry =
                    &((s_scenario_zone_set_switch_trigger_volume *)definition->zone_set_switch_trigger_volumes.address)[index];
                const short &volume = entry->trigger_volume_index;
                if (volume != NONE) {
                    short destination_zone = entry->commit_zone_set_index;
                    if (destination_zone != NONE) {
                        if (destination_zone != zone_set_index || !scenario_zone_set_is_fully_active(destination_zone)) {
                            if (scenario_trigger_volume_test_object(volume, unit_index)) {
                                destination = index;
                                continue;
                            }
                        }
                    }
                    short next_zone = entry->begin_zone_set_index;
                    if (next_zone != NONE && players_is_zone_loading_required(&zone_state, next_zone) &&
                        scenario_trigger_volume_test_object(entry->trigger_volume_index, unit_index))
                        transition = index;
                }
            }
        }
        if (destination != NONE || transition != NONE) {
            *out_begin_zone_set_switch_trigger_volume_index = transition;
            *out_commit_zone_set_switch_trigger_volume_index = destination;
            result = true;
        }
    }
    return result;
}


static __forceinline void players_set_camo_maximum(long unit_index, float maximum)
{
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    unit->unit.active_camouflage_maximum = maximum <= 0.0f ? 0.0f : (maximum < 1.0f ? maximum : 1.0f);
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_active_camouflage_bit));
}

// @address 0x1eea50 ?player_update_invisibility@@YAXJ@Z
static __forceinline bool players_camo_active(long unit_index)
{
    unsigned long flags = ((unit_datum *)object_get(unit_index))->unit.unit_flags;
    return (bool)(_rotl(flags, 32 - _unit_active_camouflaged_bit) & 1) || (bool)(_rotl(flags, 32 - _unit_super_camouflaged_bit) & 1);
}
static __forceinline unsigned char players_camo_held(long unit_index)
{
    unsigned long flags = ((unit_datum *)object_get(unit_index))->unit.unit_flags;
    return (flags >> _unit_super_camouflaged_bit) & 1;
}
void player_update_invisibility(long player_index)
{
    player_datum *player = player_get(player_index);
    long unit_index = player->unit_index;
    bool active = players_camo_active(unit_index);
    unsigned char held = players_camo_held(unit_index);
    bool enable = false;
    bool disable = false;
    bool hold = false;
    float maximum = 1.0f;
    if (player->active_camo_activation_time > 0 && !((float)(game_time_globals->time - player->active_camo_activation_time) * game_time_globals->tick_length <
        player->active_camo_duration_seconds))
        disable = true;
    if (game_globals->options.game_mode == _game_mode_multiplayer && game_engine_running()) {
        player = player_get(player_index); switch (player->player_traits.m_appearance.m_active_camo_setting) {
        case _active_camo_off: disable |= active; break;
        case _active_camo_poor: enable = !active || held; maximum = 0.5f; disable = false; break;
        case _active_camo_good: enable = !active || held; maximum = 0.67f; disable = false; break;
        case _active_camo_invisible: hold = true; enable = !active || held != 1; disable = false; break;
        }
    }
    if (enable) {
        unit_active_camouflage_enable(unit_index, 4.0f, hold);
        players_set_camo_maximum(player->unit_index, maximum);
    } else if (disable) {
        unit_active_camouflage_disable(unit_index, 4.0f);
    }
}


static __forceinline unit_datum *players_pickup_outer_unit(unsigned long index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)index].datum;
}
static __forceinline unit_datum *players_pickup_get_unit(const long &index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)index].datum;
}
static __forceinline unsigned long players_pickup_weapon_flags(long index)
{
    unit_datum *weapon = players_pickup_get_unit(index);
    return ((weapon_definition *)tag_get(0, weapon->object.definition_index))->flags;
}
static __forceinline bool players_pickup_support_weapon(long index)
{
    return (bool)(_rotl(players_pickup_weapon_flags(index), 32 - _weapon_support_bit) & 1);
}
static __forceinline bool players_pickup_must_be_readied(long index)
{
    return (bool)(_rotl(players_pickup_weapon_flags(index), 32 - _weapon_must_be_readied_bit) & 1);
}
static __forceinline bool players_pickup_counts(long index)
{
    unit_datum *weapon = players_pickup_get_unit(index);
    weapon_definition *definition=(weapon_definition *)tag_get(0, weapon->object.definition_index);
    return !(bool)(_rotl(definition->flags,32 - _weapon_doesnt_count_toward_maximum_bit) & 1) && !(bool)(_rotl(definition->flags,32 - _weapon_support_bit) & 1);
}
static __forceinline long players_pickup_inventory_weapon(long unit_index, short slot)
{
    unit_datum *unit = players_pickup_get_unit(unit_index);
    long weapon = NONE;
    if (slot != NONE) weapon = unit->unit.weapon_object_indices[slot];
    return weapon;
}

// @address 0x1ef5d0 ?player_forge_cleanup_on_death@@YAXJ@Z
void player_forge_cleanup_on_death(long player_index)
{
    if (game_engine_is_sandbox()) {
        long object_index = NONE;
        if (game_engine_is_player_in_edit_mode(player_index, &object_index, 0)) {
            if (object_index != NONE) {
                object_datum *object = (object_datum *)object_get(object_index);
                if ((unsigned short)object->map_variant_index != 0xffff) {
                    bool b = !g_havok_memory_allocator_locked && g_registered_thread_index == k_thread_main && restricted_region_primary_locked_for_current_thread(k_game_state_shared_region);
                    bool nb = !b;
                    // match: 0x1ef5d0: volatile pointer cast preserves memory access order
                    game_engine_sandbox_stop_editing_object((short)*(volatile unsigned short *)&object->map_variant_index, 0.0f, nb);
                }
            }
            long x = game_engine_sandbox_get_player_chief_biped_unit_index(player_index);
            if (x != NONE) {
                bool v = false;
                if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                    v = true;
                if (!v)
                    object_delete(x);
            }
            game_engine_sandbox_toggle_player_mode(player_index);
        }
    }
}
static __forceinline long players12_engine_index_out_of_range(long game_engine_index)
{
    if (game_engine_index < _game_engine_type_ctf)
        return 1;
    if (game_engine_index > _game_engine_type_infection)
        return 1;
    return 0;
}
// @address 0x1e9af0 player_died
extern "C" void player_died(long player_index)
{
    unsigned char predicted;
    long zero;
    long perspective;
    zero = 0;
    long offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index) * 0x370;
    player_datum *player = (player_datum *)(player_data->data + offset);
    long unit_index = player->unit_index;
#if !defined(_XBOX) || defined(__clang__)
    PD_ADD(PM_DEATHS, 1);
    PD_EVENT(PD_DEATH, player_index & 0xffff, unit_index != -1, player->respawn_timer, 0);
#endif
    player->dead_timer = zero;
    player->dead_unit_index = unit_index;
    game_engine_spawn_influencer_record_player_death(player_index);
    player_forge_cleanup_on_death(player_index);
    player_set_unit_index(player_index, NONE);
    if (game_globals->options.game_mode == _game_mode_multiplayer)
    {
        player_datum *same_player = (player_datum *)(player_data->data + offset);
        same_player->powerup_pickup_time[0] = zero;
        same_player->powerup_pickup_time[1] = zero;
        same_player->powerup_pickup_time[2] = zero;
        long game_engine_index = game_engine_globals->game_engine_index;
        if (!players12_engine_index_out_of_range(game_engine_index) && game_engines[game_engine_index] != 0)
        {
            perspective = NONE;
            for (;;) {
                if (player_index != NONE)
                    perspective = player_mapping_get_next_output_user(player_index, perspective);
                if (perspective == NONE)
                    break;
                c_game_engine *engine = (c_game_engine *)current_game_engine();
                engine->player_hump(perspective);
            }
        }
    }
    game_globals_storage *globals = game_globals;
    memset(player->streak_damage_reporting_info, 0, sizeof(player->streak_damage_reporting_info));
    predicted = zero;
    player->last_evicted_vehicle_game_time = zero;
    player->last_evicted_vehicle_index = NONE;
    if (globals->options.game_simulation == _game_simulation_distributed_client)
        predicted = 1;
    if ((unsigned char)predicted == 0)
        return;
    const game_options *options = &globals->options;
    const c_game_variant *variant = 0;
    if (options->game_mode == _game_mode_multiplayer)
        variant = &options->multiplayer_variant;
#if !defined(_XBOX) || defined(__clang__)
    // A predicted campaign game (networking/campaign_netcode_setting.h) has no multiplayer variant,
    // and its respawns are the authority's (campaign co-op respawn).
    if (variant == 0)
        return;
#endif
    player->respawn_timer_seconds = variant->respawn_time_seconds;
}
// @address 0x121360 players_handle_deleted_object
extern "C" void players_handle_deleted_object(long object_index)
{
    object_datum *object = object_get(object_index);
    if (((1 << object->type) & _object_mask_unit) != 0) {
        c_player_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);
        while (player_iterator.next()) {
            player_datum *player = player_iterator.get_datum();
            if (player->unit_index == object_index)
                player_died(player_iterator.iterator.index);
            if (player->aim_assist_object_index == object_index)
                player->aim_assist_object_index = NONE;
            if (player->dead_unit_index == object_index)
                player->dead_unit_index = NONE;
            if (player->failed_teleport_unit_index == object_index)
                player->failed_teleport_unit_index = NONE;
        }
    }
    // Clear targeting information for the deleted object.
    s_player_control_globals *control_globals = player_control_globals;
    for (unsigned int user_index = 0; user_index < 4; user_index++) {
        if (control_globals->input_state[user_index].state.aim_assist_targeting.object_index == object_index)
            aim_assist_targeting_clear(&control_globals->input_state[user_index].state.aim_assist_targeting);
    }
    for (unsigned int state_index = 0; state_index < 4; state_index++) {
        if (control_globals->output_state[state_index].output.aim_assist_targeting.object_index == object_index)
            aim_assist_targeting_clear(&control_globals->output_state[state_index].output.aim_assist_targeting);
    }
}

static __forceinline int players14_invalid_controller(long controller_index)
{
    if (controller_index < 0) return 1;
    if (controller_index >= 4) return 1;
    return false;
}
static __forceinline bool players14_iterator_next(c_player_output_user_iterator *iterator)
{
    if (iterator->m_player_index != NONE)
        iterator->m_output_user_index = player_mapping_get_next_output_user(iterator->m_player_index, iterator->m_output_user_index);
    return iterator->m_output_user_index != NONE;
}
// @address 0x1ee938 player_pickup_equipment
extern "C" void player_pickup_equipment(long player_index, long equipment_index)
{
    player_datum *player = player_get(player_index);
    object_datum *equipment = object_get(equipment_index);
    action_request request;
    memset(&request, 0, sizeof(request));
    request.equipment_pickup.equipment_index = equipment_index;
    request.type = _action_equipment_pickup;
    action_submit(player->unit_index, &request);
    equipment_definition_handle_pickup(player_index, equipment->definition_index);
    c_player_output_user_iterator iterator;
    iterator.m_player_index = player_index;
    iterator.m_output_user_index = NONE;
    while (players14_iterator_next(&iterator)) {
        if (player_mapping_globals->active_output_user_count < 2 && !players14_invalid_controller(iterator.m_output_user_index)) {
            _item_definition *definition =
                (_item_definition *)tag_get(NONE, equipment->definition_index);
            chud_messaging_post(iterator.m_output_user_index, definition->picked_up_message, _chud_message_context_self);
        }
    }
    simulation_action_pickup_powerup(player->unit_index, equipment->definition_index);
}

static __forceinline equipment_definition *players_powerup_definition_get(const object_datum *object)
{
    return (equipment_definition *)tag_get(NONE, object->definition_index);
}

// @address 0x1ee780 player_use_multiplayer_powerup
extern "C" void player_use_multiplayer_powerup(long player_index, long equipment_index)
{
    player_datum *player = player_get(player_index);
    object_header_datum *header = object_header_get(equipment_index);
    object_datum *object = (object_datum *)header->datum;
    long *type = (long *)players_powerup_definition_get(object)->equipment_types[_equipment_type_multiplayer_powerup].address;
    if (TEST_BIT(header->flags, _object_header_being_deleted_bit))
        return;
    player->powerup_pickup_time[*type] = game_time_globals->time;
    s_event datamine;
    data_mining_event_initialize(&datamine, 0, "powerup picked up", 1, "game");
    c_player_output_user_iterator iterator;
    iterator.m_player_index = player_index;
    iterator.m_output_user_index = NONE;
    while (players14_iterator_next(&iterator)) {
        if (player_mapping_globals->active_output_user_count < 2 && !players14_invalid_controller(iterator.m_output_user_index))
            chud_messaging_post(iterator.m_output_user_index, players_powerup_definition_get(object)->item.picked_up_message, _chud_message_context_self);
    }
    equipment_definition_handle_pickup(player_index, object->definition_index);
    if (*type == 0 && !game_simulation::game_is_predicted()) {
        long unit = player->unit_index;
        if (unit != NONE)
            object_get(unit)->shield_stun_ticks = 0;
    }
    ::object_destroy_with_information(equipment_index, NONE, NONE, 0, 0);
    simulation_action_pickup_powerup(player->unit_index, object->definition_index);
}


// @address 0x2079e0 player_mapping_set_input_user
extern "C" void player_mapping_set_input_user(long player_index, long input_user_index)
{
    // match: 0x2079e0: value range assumption guides branch lowering
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index); __assume(index >= 0);
    player_datum *player = player_get(player_index);
    unsigned long user_offset = (index + offsetof(s_player_mapping_globals, player_input_user_mapping) / sizeof(long)) * sizeof(long);
    s_player_mapping_globals *mapping = player_mapping_globals;
    long previous_input_user_index = players_controller_array_element(
        mapping->player_input_user_mapping, user_offset - offsetof(s_player_mapping_globals, player_input_user_mapping));
    if (previous_input_user_index != input_user_index) {
        if (input_user_index == NONE) {
            if (mapping->input_user_unit_mapping[previous_input_user_index] != NONE) {
                player_control_input_set_unit_index(previous_input_user_index, NONE);
                mapping = player_mapping_globals;
                mapping->input_user_unit_mapping[previous_input_user_index] = NONE;
            }
            mapping->input_user_player_mapping[previous_input_user_index] = NONE;
            players_controller_array_element(mapping->player_input_user_mapping, user_offset - offsetof(s_player_mapping_globals, player_input_user_mapping)) = NONE;
            mapping->active_input_user_count--;
            return;
        }
        player_mapping_set_input_user(player_index, NONE);
        mapping = player_mapping_globals;
        players_controller_array_element(
            mapping->player_input_user_mapping, user_offset - offsetof(s_player_mapping_globals, player_input_user_mapping)) = input_user_index;
        mapping->input_user_player_mapping[input_user_index] = player_index;
        mapping->active_input_user_count++;
        player_mapping_input_user_set_unit(input_user_index, player->unit_index);
    }
}
static __forceinline players_global_data *players_global_data_get() { return players_globals; }
static __forceinline void players_globals_reset_bsp_switch(players_global_data *globals)
{
    real_vector3d *forward = &globals->switching_player_facing_vector;
    globals->switching_player_position.x = 3.4028234e+38f;
    globals->switching_player_position.y = 3.4028234e+38f;
    globals->switching_player_position.z = 3.4028234e+38f;
    *forward = *global_forward3d;
    globals->begin_zone_set_switch_trigger_volume_index = -1;
    globals->commit_zone_set_switch_trigger_volume_index = -1;
    globals->zone_set_switch_player_index = -1;
    globals->zone_set_switch_previous_zone_set_index = -1;
}
// @address 0x1e76c0 ?player_positions_initialize_for_new_structure_bsp@@YAXK@Z
void player_positions_initialize_for_new_structure_bsp(unsigned long)
{
    long zone_index = -1;
    if (players_global_data_get()->commit_zone_set_switch_trigger_volume_index != -1)
        zone_index = players_global_data_get()->commit_zone_set_switch_trigger_volume_index;
    else if (players_global_data_get()->begin_zone_set_switch_trigger_volume_index != -1)
        zone_index = players_global_data_get()->begin_zone_set_switch_trigger_volume_index;
    players_global_data_get()->force_player_positions_initialize = false;
    if (zone_index != -1) {
        player_datum *teleport_player = player_get(players_global_data_get()->zone_set_switch_player_index);
        if (players_global_data_get()->players_in_game_count > 1) {
            c_players_iterator iterator;
            iterator.begin();
            while (iterator.next()) {
                long player_index = iterator.get_index();
                player_datum *player = player_get(player_index);
                if (player->unit_index != -1 && teleport_player->unit_index != -1 && player_index != players_global_data_get()->zone_set_switch_player_index) {
                    long unit = player->unit_index;
                    long teleport_unit = teleport_player->unit_index;
                    bool teleport = true;
                    real_point3d center;
                    s_location player_location, teleport_location;
                    long transition_index, destination_index;
                    object_get_center_of_mass(unit, &center);
                    scenario_location_from_point(&player_location, &center);
                    object_get_location(teleport_unit, &teleport_location);
                    if ((unsigned char)player_location.cluster_reference.bsp_index != 255 &&
                        (unsigned char)teleport_location.cluster_reference.bsp_index != 255)
                    {
                        teleport = false;
                        if (player_find_zone_set_switches(unit, &transition_index, &destination_index) &&
                            !zone_set_switches_compatible(transition_index, destination_index, players_global_data_get()->begin_zone_set_switch_trigger_volume_index,
                                players_global_data_get()->commit_zone_set_switch_trigger_volume_index))
                            teleport = true;
                    }
#if !defined(_XBOX) || defined(__clang__)
                    // Recheck the source after streaming. A stale location or a trigger
                    // boundary alone need not move nearby players in the same active BSP.
                    if (teleport && game_globals->options.game_mode == _game_mode_campaign &&
                        game_simulation::game_simulation_get() == _game_simulation_distributed_server) {
                        unsigned long bsp = (unsigned char)player_location.cluster_reference.bsp_index;
                        real_point3d source_center;
                        object_get_center_of_mass(teleport_unit, &source_center);
                        scenario_location_from_point(&teleport_location, &source_center);
                        if (campaign_gameplay::nearby_in_loaded_section(g_active_structure_bsp_mask, bsp,
                                (unsigned char)teleport_location.cluster_reference.bsp_index,
                                distance_squared3d(&center, &source_center)))
                            teleport = false;
                    }
#endif
                    if (teleport) {
                        scenario *map = global_scenario;
                        bool special = false;
                        if (zone_index >= 0 && zone_index < map->zone_set_switch_trigger_volumes.count)
                            special = (((s_scenario_zone_set_switch_trigger_volume *)map->zone_set_switch_trigger_volumes.address)[zone_index].flags & FLAG(_scenario_zone_set_switch_trigger_volume_teleport_vehicles));
                        player_teleport_on_bsp_switch(player_index, teleport_player->unit_index, &players_global_data_get()->switching_player_position,
                            &players_global_data_get()->switching_player_facing_vector, special);
                    }
                }
            }
        }
        players_globals_reset_bsp_switch(players_global_data_get());
    }
    c_players_iterator iterator;
    iterator.begin();
    while (iterator.next())
        cluster_reference_invalidate(&iterator.get_datum()->cluster_reference);
}

// @address 0x233de8 ?players_initialize_for_new_structure_bsp@@YAXK@Z
void players_initialize_for_new_structure_bsp(unsigned long)
{
}

// @address 0x233de8 ?players_dispose_from_old_structure_bsp@@YAXK@Z
void players_dispose_from_old_structure_bsp(unsigned long)
{
}

// @address 0x233de8 ?player_positions_initialize@@YAXXZ
void player_positions_initialize(void)
{
}

// @address 0x233de8 ?player_positions_dispose@@YAXXZ
void player_positions_dispose(void)
{
}

// @address 0x233de8 ?player_positions_initialize_for_new_map@@YAXXZ
void player_positions_initialize_for_new_map(void)
{
}

// @address 0x233de8 ?player_positions_dispose_from_old_map@@YAXXZ
void player_positions_dispose_from_old_map(void)
{
}

// @address 0x233de8 ?player_positions_dispose_from_old_structure_bsp@@YAXK@Z
void player_positions_dispose_from_old_structure_bsp(unsigned long)
{
}

// @address 0x396b50 equipment_throw_move_to_hand
extern "C" void equipment_throw_move_to_hand(long unit_index, bool network_death_equipment)
{
    bool create_equipment = true;
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    s_action_state *action = (s_action_state *)((char *)unit + unit->unit.action_offset);
    if (action->throw_predicted == 0) {
        long equipment = unit->unit.equipment_object_index;
        if (equipment != -1) {
            equipment_datum *child = (equipment_datum *)object_get(equipment);
            equipment_definition *tag = (equipment_definition *)tag_get(NONE, child->item.object.definition_index);
            if (tag->charges == 0)
                create_equipment = false;
            else
                child->charges_used++;
        } else if (network_death_equipment) {
            long object_indices[32];
            long object_count = objects_in_sphere(3, _object_mask_equipment, &unit->object.location, &unit->object.bounding_sphere_center,
                unit->object.bounding_sphere_radius * 2.0f, object_indices, 32);
            long found_object_index = -1;
            for (long i = 0; i < object_count; i++) {
                equipment_datum *candidate =
                    (equipment_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_indices[i])].datum;
                if (candidate->item.object.definition_index == action->throw_type_index && candidate->item.last_inventory_unit_index == unit_index) {
                    found_object_index = object_indices[i];
                    break;
                }
            }
            if (found_object_index != -1) {
                object_delete(found_object_index);
                create_equipment = true;
            } else
                create_equipment = false;
        } else
            create_equipment = false;
    }
    if (create_equipment && action->throw_type_index != -1)
        throw_move_to_hand(unit_index, action->throw_type_index, 0);
}

static __forceinline bool game_initializing_or_map_active()
{
    game_globals_storage *globals = game_globals;
    return globals && (globals->initializing || globals->map_active);
}
typedef char players_game_playback_offset[(offsetof(game_globals_storage, options) + offsetof(game_options, game_playback) == 0x140) ? 1 : -1];
static __forceinline bool players_game_has_active_structure_bsp()
{
    return game_initializing_or_map_active() && (unsigned short)game_globals->options.game_playback != _game_playback_none;
}
// @address 0x1e8c90 ?players_set_local_machine@@YAXPBUs_machine_identifier@@@Z
void players_set_local_machine(const s_machine_identifier *local_machine_identifier)
{
    bool machine_valid = local_machine_identifier != 0;
    long local_machine_index = NONE;
    c_data_iterator<player_datum> iterator;
    if (local_machine_identifier != 0) {
        players_global_data *scan_globals = players_globals;
        for (long i = 0; i < 16; i++) {
            if ((1 << i) & scan_globals->machine_valid_mask) {
                if (memcmp(local_machine_identifier, &scan_globals->machine_identifiers[i], sizeof(s_machine_identifier)) == 0)
                    local_machine_index = i;
            }
        }
    }
    players_global_data *globals = players_globals;
    if (machine_valid != globals->local_machine_exists
        || (machine_valid && memcmp(local_machine_identifier, &globals->local_machine_identifier, sizeof(s_machine_identifier)) != 0)
        || local_machine_index != globals->local_machine_index) {
        if (!players_game_has_active_structure_bsp()) {
            iterator.begin(player_data);
            while (iterator.next()) {
                long player_index = iterator.get_index();
                unsigned long user_offset = (DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)
                    + offsetof(s_player_mapping_globals, player_input_user_mapping) / sizeof(long)) * sizeof(long);
                s_player_mapping_globals *mapping = player_mapping_globals;
                long input_user = players_controller_array_element(
                    mapping->player_input_user_mapping, user_offset - offsetof(s_player_mapping_globals, player_input_user_mapping));
                if (input_user != NONE) {
                    if (mapping->input_user_unit_mapping[input_user] != NONE) {
                        player_control_input_set_unit_index(input_user, NONE);
                        mapping = player_mapping_globals;
                        mapping->input_user_unit_mapping[input_user] = NONE;
                    }
                    mapping->input_user_player_mapping[input_user] = NONE;
                    players_controller_array_element(
                        mapping->player_input_user_mapping, user_offset - offsetof(s_player_mapping_globals, player_input_user_mapping)) = NONE;
                    mapping->active_input_user_count--;
                }
                long controller_index = mapping->player_input_controller_mapping[datum_index_to_absolute_index(player_index)];
                if (controller_index != NONE) {
                    mapping->input_controller_player_mapping[controller_index] = NONE;
                    mapping->player_input_controller_mapping[datum_index_to_absolute_index(player_index)] = NONE;
                    mapping->active_input_controller_count--;
                }
                player_mapping_detach_output_users(player_index);
            }
        }
        globals = players_globals;
        globals->local_machine_exists = machine_valid;
        globals->local_machine_index = local_machine_index;
        if (machine_valid) {
            memcpy(&globals->local_machine_identifier, local_machine_identifier, sizeof(s_machine_identifier));
        } else {
            csmemset(&globals->local_machine_identifier, 0, sizeof(globals->local_machine_identifier));
        }
        if (!players_game_has_active_structure_bsp() && globals->local_machine_index != NONE) {
            iterator.begin(player_data);
            while (iterator.next()) {
                player_datum *player = iterator.get_datum();
                if (player->machine_index == players_globals->local_machine_index) {
                    long player_index = iterator.get_index();
                    player_mapping_set_input_user(player_index, player->machine_user_index);
                    player_mapping_set_input_controller(player_index, player->machine_controller_index);
                    player_mapping_attach_output_user(player->machine_user_index, player_index);
                }
            }
        }
    }
}


static __forceinline e_controller_index players_remap_next_controller(e_controller_index controller_index)
{
    e_controller_index result = k_no_controller;
    if ((unsigned long)controller_index <= _controller2)
        result = (e_controller_index)(controller_index + 1);
    return result;
}

static __forceinline long players_remap_get_input_user(long player_index)
{
    unsigned long absolute_player_index = (unsigned short)player_index;
    s_player_mapping_globals *mapping = player_mapping_globals;
    return mapping->player_input_user_mapping[absolute_player_index];
}

static __forceinline long players_remap_get_input_controller(long player_index)
{
    s_player_mapping_globals *mapping = player_mapping_globals;
    return mapping->player_input_controller_mapping[(unsigned short)player_index];
}


static __forceinline void *players_remap_get_absolute(s_data_array *data, long absolute_index)
{
    return data->data + absolute_index * data->size;
}

static __forceinline long players_remap_absolute_index_to_index(s_data_array *data, long absolute_index)
{
    long result = NONE;
    if (absolute_index != NONE)
    {
        s_datum_header *datum = (s_datum_header *)players_remap_get_absolute(data, absolute_index);
        result = (datum->identifier << 16) | absolute_index;
    }
    return result;
}

static __forceinline player_datum *players_remap_try_player(long absolute_index)
{
    player_datum *player = 0;
    const s_data_array *data = player_data;
    if (absolute_index != NONE && absolute_index >= 0 && absolute_index < data->count)
    {
        player = (player_datum *)(data->data + absolute_index * data->size);
        if (player->identifier == 0)
            player = 0;
    }
    return player;
}

static __forceinline void players_remap_detach_player(long player_index)
{
    long absolute_player_index = (unsigned short)player_index;
    s_player_mapping_globals *mapping = player_mapping_globals;
    long input_user = mapping->player_input_user_mapping[absolute_player_index];
    if (input_user != NONE)
    {
        if (mapping->input_user_unit_mapping[input_user] != NONE)
        {
            player_control_input_set_unit_index(input_user, NONE);
            mapping = player_mapping_globals;
            mapping->input_user_unit_mapping[input_user] = NONE;
        }
        mapping->input_user_player_mapping[input_user] = NONE;
        mapping->player_input_user_mapping[absolute_player_index] = NONE;
        mapping->active_input_user_count--;
    }
    long controller_index = mapping->player_input_controller_mapping[absolute_player_index];
    if (controller_index != NONE)
    {
        mapping->input_controller_player_mapping[controller_index] = NONE;
        mapping->player_input_controller_mapping[absolute_player_index] = NONE;
        mapping->active_input_controller_count--;
    }
}


static __forceinline void players_remap_collect_fallback(long &machine_index, long *player_controllers, long *player_indices,
    s_player_identifier *player_identifiers, long &local_player_count, unsigned long &player_mask)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    if (!iterator.next())
        return;
    machine_index = iterator.get_datum()->machine_index;
    if (machine_index == NONE)
        return;
            for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
            {
                player_datum *player = players_remap_try_player(player_absolute_index);
                if (player && player->machine_index == machine_index)
                {
                    player_indices[player_absolute_index] = players_remap_absolute_index_to_index(player_data, player_absolute_index);
                    player_controllers[player_absolute_index] = player->machine_controller_index;
                    player_identifiers[player_absolute_index] = player->player_identifier;
                    local_player_count++;
                    SET_BIT(player_mask, player_absolute_index, true);
                }
            }
}

static __forceinline void players_remap_collect_local_options(const game_player_options *local_player, long *user_to_controller,
    s_player_identifier *user_identifiers, unsigned long &local_user_mask, unsigned long &local_controller_mask)
{
    if (!local_player->valid)
        return;
    if (local_player->player_left_game)
        return;
    long user_index = local_player->user_index;
    long controller_index = local_player->controller_index;
    user_to_controller[user_index] = controller_index;
    user_identifiers[user_index] = local_player->player_identifier;
    SET_BIT(local_user_mask, user_index, true);
    SET_BIT(local_controller_mask, controller_index, true);
}

// @address 0x1ef960 players_remap_local_machine
extern "C" void players_remap_local_machine(s_machine_identifier *local_machine_identifier, game_player_options *local_players)
{
    long local_machine_index = NONE;
    unsigned long local_user_mask = 0;
    unsigned long local_controller_mask = 0;
    long matched_player_count = 0;
    unsigned long player_used_mask = 0;
    long local_player_count = 0;
    unsigned long player_mask = 0;
    unsigned long matched_user_mask = 0;
    long user_to_player[4];
    long user_to_controller[4];
    s_player_identifier user_identifiers[4];
    long player_controllers[16];
    long player_indices[16];
    s_player_identifier player_identifiers[16];
    memset(user_identifiers, 0, sizeof(user_identifiers));
    for (long user_index = 0; user_index < 4; user_index++)
    {
        user_to_player[user_index] = NONE;
        user_to_controller[user_index] = NONE;
    }
    for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
    {
        player_datum *player = players_remap_try_player(player_absolute_index);
        if (player)
        {
            long player_index = players_remap_absolute_index_to_index(player_data, player_absolute_index);
            if (players_remap_get_input_user(player_index) != NONE)
            {
                player_indices[player_absolute_index] = player_index;
                player_controllers[player_absolute_index] = players_remap_get_input_controller(player_index);
                player_identifiers[player_absolute_index] = player->player_identifier;
                local_player_count++;
                SET_BIT(player_mask, player_absolute_index, true);
            }
            {
                long absolute_player_index = (unsigned short)player_index;
                s_player_mapping_globals *mapping = player_mapping_globals;
                long input_user = mapping->player_input_user_mapping[absolute_player_index];
                if (input_user != NONE)
                {
                    if (mapping->input_user_unit_mapping[input_user] != NONE)
                    {
                        player_control_input_set_unit_index(input_user, NONE);
                        mapping = player_mapping_globals;
                        mapping->input_user_unit_mapping[input_user] = NONE;
                    }
                    mapping->input_user_player_mapping[input_user] = NONE;
                    mapping->player_input_user_mapping[absolute_player_index] = NONE;
                    mapping->active_input_user_count--;
                }
                long controller_index = mapping->player_input_controller_mapping[absolute_player_index];
                if (controller_index != NONE)
                {
                    mapping->input_controller_player_mapping[controller_index] = NONE;
                    mapping->player_input_controller_mapping[absolute_player_index] = NONE;
                    mapping->active_input_controller_count--;
                }
            }
            player_mapping_detach_output_users(player_index);
        }
        else
        {
            player_indices[player_absolute_index] = NONE;
            player_controllers[player_absolute_index] = NONE;
            memset(&player_identifiers[player_absolute_index], 0, sizeof(s_player_identifier));
        }
    }
    if (local_player_count == 0)
    {
        players_remap_collect_fallback(local_machine_index, player_controllers, player_indices, player_identifiers, local_player_count, player_mask);
        // match: 0x1ef960: the zero offset keeps the nonzero player-count branch targeting the options loop at 0x1dfe3c.
        local_players = local_players + (long)_rotl(0, 0);
    }
    for (long local_player_index = 0; local_player_index < 16; local_player_index += 4)
    {
        players_remap_collect_local_options(&local_players[local_player_index], user_to_controller, user_identifiers, local_user_mask, local_controller_mask);
        const game_player_options *local_player = &local_players[local_player_index + 1];
        if (local_player->valid)
        {
            s_remap_header_pointer header;
            header.value = (const s_remap_local_header *)&local_player->user_index;
            // match: 0x1ef960: a pointer value folds the controller load at 0x1dfed4 into 2(r11) and sinks the identity address past left_game.
            const s_remap_local_identity *const &identity = &header.value->identity;
            if (!local_player->player_left_game)
            {
                header.user_index = local_player->user_index;
                const s_remap_local_identity *const &copy_identity = &header.value->identity;
                long user_index = header.user_index;
                long controller_index = identity->controller_index;
                user_to_controller[user_index] = controller_index;
                user_identifiers[user_index] = copy_identity->player_identifier;
                SET_BIT(local_user_mask, user_index, true);
                SET_BIT(local_controller_mask, controller_index, true);
            }
        }
        players_remap_collect_local_options(
            &local_players[local_player_index + 2], user_to_controller, user_identifiers, local_user_mask, local_controller_mask);
        players_remap_collect_local_options(
            &local_players[local_player_index + 3], user_to_controller, user_identifiers, local_user_mask, local_controller_mask);
    }
    for (long match_pass = 0; match_pass < 3; match_pass++)
    {
        for (long user_index = 0; user_index < 4; user_index++)
        {
            if (TEST_BIT(local_user_mask, user_index) && !TEST_BIT(matched_user_mask, user_index))
            {
                for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
                {
                    if (TEST_BIT(player_mask, player_absolute_index) && !TEST_BIT(player_used_mask, player_absolute_index))
                    {
                        bool matches;
                        switch (match_pass)
                        {
                        case 0:
                            matches = memcmp(&player_identifiers[player_absolute_index], &user_identifiers[user_index],
                                          sizeof(s_player_identifier)) == 0;
                            break;
                        case 1:
                            matches = player_controllers[player_absolute_index] == user_to_controller[user_index];
                            break;
                        default:
                            matches = true;
                            break;
                        }
                        if (matches)
                        {
                            user_to_player[user_index] = player_absolute_index;
                            user_identifiers[user_index] = player_identifiers[player_absolute_index];
                            matched_player_count++;
                            SET_BIT(matched_user_mask, user_index, true);
                            SET_BIT(player_used_mask, player_absolute_index, true);
                            break;
                        }
                    }
                }
            }
        }
    }
    if (matched_player_count < local_player_count)
    {
        for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
        {
            if (TEST_BIT(player_mask, player_absolute_index) && !TEST_BIT(player_used_mask, player_absolute_index))
            {
                for (long user_index = 0; user_index < 4; user_index++)
                {
                    if (!TEST_BIT(local_user_mask, user_index))
                    {
                    e_controller_index controller_index = k_no_controller;
                    for (long controller_pass = 0; controller_pass < 3 && controller_index == k_no_controller; controller_pass++)
                    {
                        for (e_controller_index candidate = _controller0; candidate != k_no_controller; candidate = players_remap_next_controller(candidate))
                        {
                            if (!TEST_BIT(local_controller_mask, candidate)
                                && (controller_pass >= 1 || candidate == player_controllers[player_absolute_index])
                                && (controller_pass >= 2 || input_globals.gamepad_connected[(short)candidate]))
                            {
                                controller_index = candidate;
                                break;
                            }
                        }
                    }
                    user_to_controller[user_index] = controller_index;
                    user_identifiers[user_index] = player_identifiers[player_absolute_index];
                    user_to_player[user_index] = player_absolute_index;
                    SET_BIT(player_used_mask, player_absolute_index, true);
                    SET_BIT(local_user_mask, user_index, true);
                    SET_BIT(matched_user_mask, user_index, true);
                    SET_BIT(local_controller_mask, controller_index, true);
                    break;
                    }
                }
            }
        }
    }
    if (local_machine_index != NONE)
    {
        players_global_data *globals = players_globals;
        globals->local_machine_index = local_machine_index;
        globals->local_machine_exists = true;
    }
    players_global_data *globals = players_globals;
    if (globals->local_machine_exists)
    {
        globals->local_machine_exists = true;
        globals->local_machine_identifier = *local_machine_identifier;
        if (globals->local_machine_index != NONE)
        {
            globals->machine_identifiers[globals->local_machine_index] = *local_machine_identifier;
            for (long player_absolute_index = 0; player_absolute_index < 16; player_absolute_index++)
            {
                player_datum *player = players_remap_try_player(player_absolute_index);
                if (player && player->machine_index == globals->local_machine_index)
                    player->machine_identifier = globals->local_machine_identifier;
            }
        }
    }
    for (long user_index = 0; user_index < 4; user_index++)
    {
        if (TEST_BIT(matched_user_mask, user_index))
        {
            long controller_index = user_to_controller[user_index];
            // match: 0x1ef960: const reference binding preserves temporary lifetime
            const unsigned __int64 &wide_player_index = (unsigned long)user_to_player[user_index];
            // match: 0x1ef960: const reference binding preserves temporary lifetime
            const unsigned long &absolute_player_index = (unsigned long)wide_player_index;
            long player_index = player_indices[absolute_player_index];
            player_datum *player = player_get(player_index);
            player->machine_user_index = (short)user_index;
            player->machine_controller_index = controller_index;
            player_mapping_set_input_user(player_index, user_index);
            player_mapping_set_input_controller(player_index, controller_index);
            player_mapping_attach_output_user(user_index, player_index);
        }
    }
}


// @address 0x1edfe8 ?player_try_to_drop_weapon@@YA_NJ_N@Z

bool player_try_to_drop_weapon(long player_index, bool primary_weapon)
{
    player_datum *player = player_get(player_index);
    bool success = false;
    if (player->unit_index != NONE)
    {
        long weapon_set_index = !primary_weapon;
        s_player_unit_index unit_index = player_unit_index_get(player);
        unit_datum *unit = (unit_datum *)object_get(unit_index.value);
        long weapon_index = unit_inventory_get_weapon_or_none(unit_index.value, (&unit->unit.current_weapon_index)[weapon_set_index]);
        if (weapon_index != NONE)
        {
            if (game_simulation::game_is_predicted())
            {
                simulation_request_drop_weapon(player->unit_index, (short)weapon_set_index);
                success = true;
            }
            else
            {
                success = action_submit(player->unit_index, primary_weapon ? _action_primary_weapon_drop : _action_secondary_weapon_drop);
            }
        }
    }
    return success;
}


// match: 0x1eded0: direct header lookup preserves the reference-parameter load.
static __forceinline unit_datum *players_put_away_unit_get(const long &unit_index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(unit_index)].datum;
}
static __forceinline long players_put_away_inventory_weapon(long unit_index, short inventory_index)
{
    unit_datum *unit = players_put_away_unit_get(unit_index);
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}

// @address 0x1eded0 ?player_try_to_put_away_weapon@@YA_NJ_N@Z
bool player_try_to_put_away_weapon(long player_index, bool primary_weapon)
{
    player_datum *player = player_get(player_index);
    bool success = false;
    if (player->unit_index != NONE)
    {
        long weapon_set_index = !primary_weapon;
        long weapon_index = players_put_away_inventory_weapon(
            player->unit_index, players_put_away_unit_get(player->unit_index)->unit.current_weapon_indices[weapon_set_index]);
        if (weapon_index != NONE)
        {
            unit_weapon_pickup_result pickup_result;
            if (unit_can_pickup_weapon(player->unit_index, weapon_index, _unit_add_weapon_unknown_method, &pickup_result)
                && pickup_result.can_pick_up[weapon_set_index])
            {
                if (game_simulation::game_is_predicted())
                {
                    simulation_request_put_away_weapon(player->unit_index, (short)weapon_set_index);
                    success = true;
                }
                else if (::unit_put_away_weapon(player->unit_index, (short)weapon_set_index, false))
                {
                    success = true;
                }
            }
        }
    }
    return success;
}
// @address 0x1e8a18 ?players_set_machines@@YAXKPBUs_machine_identifier@@@Z
void players_set_machines(unsigned long new_machine_valid_mask, const s_machine_identifier *new_machine_identifiers)
{
    unsigned long old_machine_valid_mask = players_globals->machine_valid_mask;
    s_machine_identifier old_machine_identifiers[16];
    memcpy(old_machine_identifiers, players_globals->machine_identifiers, sizeof(old_machine_identifiers));
    long new_machine_indices[16];
    memset(new_machine_indices, NONE, sizeof(new_machine_indices));
    for (long machine_index = 0; machine_index < 16; machine_index++) {
        if (TEST_BIT(old_machine_valid_mask, machine_index)) {
            for (long new_machine_index = 0; new_machine_index < 16; new_machine_index++) {
                if (TEST_BIT(new_machine_valid_mask, new_machine_index)
                    && memcmp(&new_machine_identifiers[new_machine_index], &old_machine_identifiers[machine_index], sizeof(s_machine_identifier)) == 0) {
                    new_machine_indices[machine_index] = new_machine_index;
                    break;
                }
            }
        }
    }
    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (player->machine_index != NONE) {
            if (new_machine_indices[player->machine_index] == NONE)
                player_leave_game_internal(iterator.get_index());
        }
    }
    players_global_data *globals = players_globals;
    globals->machine_valid_mask = new_machine_valid_mask;
    memcpy(globals->machine_identifiers, new_machine_identifiers, sizeof(globals->machine_identifiers));
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (player->machine_index != NONE) {
            long new_machine_index = new_machine_indices[player->machine_index];
            if (new_machine_index != NONE)
                player->machine_index = (short)new_machine_index;
        }
    }
    if (globals->local_machine_exists) {
        long local_machine_index = NONE;
        for (long machine_index = 0; machine_index < 16; machine_index++) {
            if (TEST_BIT(new_machine_valid_mask, machine_index)
                && memcmp(&new_machine_identifiers[machine_index], &globals->local_machine_identifier, sizeof(s_machine_identifier)) == 0) {
                local_machine_index = machine_index;
                break;
            }
        }
        if (local_machine_index != NONE) {
            if (globals->local_machine_index == NONE) {
                players_set_local_machine(&globals->local_machine_identifier);
                players_rebuild_user_mapping(true);
            } else {
                globals->local_machine_index = local_machine_index;
            }
        }
    }
}

// @address 0x1e8110 ?player_reset@@YAXJ_N0PBUgame_player_options@@@Z
void player_reset(long player_index, bool initial_creation, bool join_in_progress, const game_player_options *options)
{
    player_datum *player = player_get(player_index);
    long machine_index = NONE;
    if (!options->player_left_game) {
        players_global_data *globals = players_globals;
        for (long i = 0; i < 16; i++) {
            if ((globals->machine_valid_mask & (1 << i)) != 0 &&
                memcmp(&options->machine_identifier, &globals->machine_identifiers[i], sizeof(s_machine_identifier)) == 0) {
                machine_index = i;
                break;
            }
        }
    }
    {
        c_player_data_iterator<player_datum> iterator;
        iterator.iterator.data = player_data;
        iterator.iterator.absolute_index = NONE;
        iterator.iterator.index = NONE;
        if (iterator.next()) { do {} while (iterator.next()); }
    }
    player->flags = 0;
    if (initial_creation && !(game_globals->options.game_mode == _game_mode_campaign && join_in_progress))
        player->flags = FLAG(_player_initial_spawn_bit);
    else
        player->flags = 0;
    SET_BIT(player->flags, _player_joined_in_progress_bit, join_in_progress);
    player->left_game_time = NONE;
    player->player_identifier = options->player_identifier;
    player->machine_index = (short)machine_index;
    player->machine_identifier = options->machine_identifier;
    player->machine_user_index = options->user_index;
    player->machine_controller_index = options->controller_index;
    player->unit_index = NONE;
    player->dead_unit_index = NONE;
    player->failed_teleport_unit_index = NONE;
    player->next_spawn_control_context = false;
    player->illegal_position_timer = false;
    cluster_reference_invalidate(&player->cluster_reference);
    player->aim_assist_object_index = NONE;
    player->sprint_decay_timer = 0;
    player->sprint_timer = 0;
    player->grenade_recharge_timer = 0;
    player->recently_spawned_timer = 0;
    player->respawn_in_progress = false;
    player->respawn_forced = false;
    player->single_player_respawn_timer = 0;
    player->dead_timer = 0;
    player->cached_target_object_index = NONE;
    player->cached_target_model_target_index = NONE;
    player->cached_target_untargeted_ticks = 0;
    memset(&player->player_display_index, 0, offsetof(player_datum, needler_kill_count) - offsetof(player_datum, player_display_index));
    player->dead_camera_target_player_index = NONE;
    player->teleporter_index = NONE;
    player->player_display_index = NONE;
    player->last_betrayer_player_index = NONE;
    player->with_unit_timer = NONE;
    player->remaining_lives = NONE;
    player->time_of_death = NONE;
    {
        c_player_traits *traits = &player->player_traits;
        traits->m_shield_vitality.initialize();
        traits->m_weapons.initialize();
        traits->m_movement.initialize();
        traits->m_appearance.initialize();
        traits->m_sensors.initialize();
    }
    memset(player->powerup_pickup_time, 0, sizeof(player->powerup_pickup_time));
    if (initial_creation)
        player->spawn_count = 0;
    player->needler_kill_count = 0;
    player->headshot_kill_count = 0;
    memset(player->streak_damage_reporting_info, 0, sizeof(player->streak_damage_reporting_info));
    player->last_evicted_vehicle_index = NONE;
    player->last_evicted_vehicle_game_time = 0;
    for (unsigned long i = 0; i < sizeof(player->shot_info) / sizeof(player->shot_info[0]); ++i)
        player->shot_info[i].shot_id = NONE;
    player->campaign_player_slot = NONE;
    if (game_globals->options.game_mode == _game_mode_campaign) {
        unsigned long used_slots = 0;
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next()) {
            if (iterator.get_index() != player_index) {
                signed char slot = iterator.get_datum()->campaign_player_slot;
                if (slot >= 0 && slot < 4)
                    used_slots |= 1 << slot;
            }
        }
        for (long i = 0; i < 4; ++i) {
            if ((used_slots & (1 << i)) == 0) {
                player->campaign_player_slot = (char)i;
                break;
            }
        }
    }
    player_set_configuration(player_index, &options->configuration_data);
    if (player->machine_index != NONE) {
        players_global_data *globals = players_globals;
        if (player->machine_index == globals->local_machine_index) {
            if (players_game_has_active_structure_bsp()) {
                bool first_local_player = true;
                c_player_in_game_iterator iterator;
                iterator.begin();
                while (iterator.next()) {
                    if (iterator.get_index() != player_index && iterator.get_datum()->machine_index == globals->local_machine_index) {
                        first_local_player = false;
                        break;
                    }
                }
                if (first_local_player && !options->player_left_game)
                    players_rebuild_user_mapping(1);
            } else {
                player_mapping_set_input_user(player_index, options->user_index);
                player_mapping_set_input_controller(player_index, options->controller_index);
                player_mapping_attach_output_user(options->user_index, player_index);
            }
        }
    }
    if (options->player_left_game) {
        player->flags |= FLAG(_player_left_game_bit);
        player->left_game_time = game_time_globals->time;
    }
}

// @address 0x1e7a90 ?player_new@@YAJJPBUgame_player_options@@_N@Z
long player_new(long player_array_index, const game_player_options *options, bool join_in_progress)
{
    long player_index = datum_new_at_absolute_index(player_data, player_array_index);
    if (player_index != NONE) {
        player_reset(player_index, true, join_in_progress, options);
        if (!options->player_left_game) {
            players_globals->players_in_game_count++;
            simulation_player_joined_game(player_index);
            ai_player_state_create(player_index);
            game_engine_player_added(player_index);
        }
    }
    return player_index;
}

// @address 0x1e7f88 ?player_rejoined_game@@YAXJPBUgame_player_options@@_N@Z
void player_rejoined_game(long player_index, const game_player_options *options, bool join_in_progress)
{
    player_reset(player_index, false, join_in_progress, options);
    players_globals->players_in_game_count++;
    simulation_player_joined_game(player_index);
    game_engine_player_rejoined(player_index);
    ai_player_state_create(player_index);
}

// game_player_options as players_detach_from_map builds it on the stack: the configuration's
// client and host halves construct themselves before the whole block is cleared.
// @address 0x1e7938 ?players_detach_from_map@@YAXXZ
void players_detach_from_map()
{
    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (!TEST_BIT(player->flags, _player_left_game_bit)) {
            game_player_options options;
            memset(&options, 0, sizeof(options));
            options.valid = true;
            options.machine_identifier = player->machine_identifier;
            options.user_index = player->machine_user_index;
            options.controller_index = player->machine_controller_index;
            options.player_identifier = player->player_identifier;
            memcpy(&options.configuration_data, &player->desired_configuration, sizeof(options.configuration_data));
            long player_index = iterator.get_index();
            player_leave_game_internal(player_index);
            player_reset(player_index, false, false, (const game_player_options *)&options);
            players_globals->players_in_game_count++;
            simulation_player_joined_game(player_index);
            game_engine_player_rejoined(player_index);
            ai_player_state_create(player_index);
        }
        SET_BIT(player->flags, _player_initial_spawn_bit, true);
    }
}


// @address 0x3976a8 throw_equipment_interrupt
void throw_equipment_interrupt(long unit_index, e_action)
{
    object_header_datum *header = object_header_get(unit_index);
    unit_datum *datum = (unit_datum *)header->datum;
    short offset = datum->unit.action_offset;
    unsigned char *target = (unsigned char *)datum + offset;
    equipment_throw_release(unit_index, 1, 0, false);
    target[6] = 0;
}

// @address 0x3975a8 ?throw_equipment_update@@YA_NJJPBTreal_point3d@@@Z
bool throw_equipment_update(long unit_index, e_action)
{
    bool result = true;
    object_header_datum *header = object_header_get(unit_index);
    unit_datum *datum = (unit_datum *)header->datum;
    s_action_state *teleport = (s_action_state *)((char *)datum + datum->unit.action_offset);
    char state = teleport->throw_state;
    char counter = ++teleport->throw_ticks;
    switch (state)
    {
    case _throw_wind_up:
        if (counter >= 2)
            equipment_throw_move_to_hand(unit_index, 0);
        break;
    case _throw_in_hand:
        if (counter >= teleport->throw_full_power_ticks)
            equipment_throw_release(unit_index, 0, 0, false);
        break;
    case _throw_ending:
        if (!motor_animation_running(unit_index, _string_id_global__throw_equipment))
        {
            equipment_throw_release(unit_index, 1, 0, false);
            teleport->throw_state = _throw_idle;
            result = false;
        }
        break;
    }
    return result;
}

static __forceinline bool players_object_is_multiplayer_cinematic_object(long object_index)
{
    object_datum *object = object_get(object_index);
    return TEST_BIT(object->simulation_flags, _object_simulation_multiplayer_cinematic_object_bit);
}
// @address 0x1ecb98 player_examine_nearby_item
extern "C" void player_examine_nearby_item(long player_index, long item_index)
{
    player_datum *player = player_get(player_index);
    if (player->unit_index == NONE)
        return;
    if (players_object_is_multiplayer_cinematic_object(item_index))
        return;
    unit_datum *unit = (unit_datum *)object_get(player->unit_index);
    item_datum *item = (item_datum *)object_get(item_index);
    bool attached_usable = false;
    long game_mode = game_globals->options.game_mode;
    if (item->object.parent_object_index != NONE) {
        if ((unsigned char)((item->object.physics_flags >> _object_is_early_mover_child_bit) & 1) != 0 || ((1UL << object_get_type(item->object.parent_object_index)) & _object_mask_sightblocking) != 0)
            attached_usable = true;
    }
    if (item->object.parent_object_index != NONE && !attached_usable)
        return;
    if (item->ignore_object_index == player->unit_index)
        return;
    float radius_sum = unit->object.bounding_sphere_radius + 0.4f;
    if (distance_squared3d(&unit->object.bounding_sphere_center, &item->object.bounding_sphere_center) >= radius_sum * radius_sum)
        return;
    if (game_mode == _game_mode_multiplayer && !unit_can_access_object(player->unit_index, item_index))
        return;
    long last_weapon = NONE;
    for (long slot_offset = 0; slot_offset < 4; slot_offset++) {
        long weapon_slot = (long)unit->unit.current_weapon_indices[_unit_weapon_set_primary];
        if (weapon_slot < 0)
            weapon_slot = 0;
        long weapon_index = unit->unit.weapon_object_indices[(weapon_slot + slot_offset) % 4];
        if (weapon_index != NONE) {
            short rounds_picked_up;
            if (weapon_handle_potential_inventory_item(weapon_index, item_index, player->unit_index, player_index, &rounds_picked_up)
                && rounds_picked_up > 0) {
                c_player_output_user_iterator iterator;
                iterator.m_player_index = player_index;
                last_weapon = weapon_index;
                iterator.m_output_user_index = NONE;
                while (iterator.next())
                    chud_picked_up_ammunition(iterator.m_output_user_index, object_get(weapon_index)->definition_index, rounds_picked_up);
            }
            if (last_weapon != NONE && last_weapon != weapon_index
                && object_get(last_weapon)->definition_index == object_get(weapon_index)->definition_index)
                object_wake(weapon_index);
        }
    }
    item_datum *type_datum = (item_datum *)object_try_and_get_and_verify_type(item_index, _object_mask_equipment);
    if (type_datum != 0) {
        long definition_index = type_datum->object.definition_index;
        if (game_get_grenade_type_index_from_item_defintion(definition_index) != NONE) {
            bool can_pickup;
            if (game_globals->options.game_mode == _game_mode_multiplayer)
                can_pickup = player->player_traits.m_weapons.m_weapon_pickup_setting.get() != _weapon_pickup_disallowed;
            else
                can_pickup = true;
            if (can_pickup) {
                if (game_simulation::game_is_predicted()) {
                    simulation_request_object_refresh(item_index);
                } else if (unit_add_grenade_to_inventory(player->unit_index, item_index)) {
                    c_player_output_user_iterator iterator;
                    iterator.m_player_index = player_index;
                    iterator.m_output_user_index = NONE;
                    while (iterator.next())
                        chud_picked_up_grenade(iterator.m_output_user_index, type_datum->object.definition_index);
                }
            }
        } else {
            long unit_index = player->unit_index;
            if (unit_can_pickup_equipment(unit_index, item_index)) {
                long equipment_index = ((unit_datum *)object_get(unit_index))->unit.equipment_object_index;
                if (equipment_definition_get_type(definition_index, 0) == _equipment_type_multiplayer_powerup) {
                    if (game_simulation::game_is_predicted())
                        simulation_request_object_refresh(item_index);
                    else
                        player_use_multiplayer_powerup(player_index, item_index);
                } else if (equipment_index == NONE) {
                    if (game_simulation::game_is_predicted())
                        simulation_request_object_refresh(item_index);
                    else
                        player_pickup_equipment(player_index, item_index);
                }
            }
        }
    }
    if (TEST_BIT(1 << object_get_type(item_index), _object_type_weapon)) {
        unit_weapon_pickup_result pickup_result;
        if (unit_can_pickup_weapon(player->unit_index, item_index, _unit_add_weapon_unknown_method, &pickup_result)
            && pickup_result.can_pick_up[0]
            && player_should_auto_pickup_weapon(player_index, item_index)) {
            if (game_simulation::game_is_predicted()) {
                simulation_request_pickup_weapon(player->unit_index, item_index, _unit_add_weapon_as_primary_weapon);
            } else {
                s_weapon_swap_request swap_request;
                memset(&swap_request, 0, sizeof(swap_request));
                swap_request.type = _action_weapon_pickup;
                swap_request.weapon_pickup.weapon_index = item_index;
                swap_request.weapon_pickup.add_weapon_mode = _unit_add_weapon_as_primary_weapon;
                action_submit(player->unit_index, &swap_request);
            }
        }
    }
    game_engine_player_nearby_item(player_index, item_index);
}
// @address 0x1ec580 ?player_examine_nearby_objects@@YAXJ@Z
void player_examine_nearby_objects(long player_index)
{
    player_datum *player = player_get(player_index);
    if (player->unit_index != NONE)
    {
        object_datum *unit = object_get(player->unit_index);
        if (unit->parent_object_index == NONE)
        {
            long object_indices[64];
            long object_count = objects_in_sphere(0, _object_mask_vehicle | _object_mask_giant | _object_mask_item | _object_mask_scenery | _object_mask_machine | _object_mask_crate, &unit->location, &unit->bounding_sphere_center,
                unit->bounding_sphere_radius + 0.4f, object_indices, sizeof(object_indices) / sizeof(object_indices[0]));
            for (long index = 0; index < object_count; index++)
            {
                long object_index = object_indices[index];
                object_datum *object = object_get(object_index);
                long object_type = object->type;
                switch (object_type)
                {
                case _object_type_weapon:
                case _object_type_equipment:
                    player_examine_nearby_item(player_index, object_index);
                    break;
                }
                if ((1UL << object_type) & _object_mask_sightblocking)
                {
                    for (long child_index = object->first_child_object_index;
                         child_index != NONE && object_count < sizeof(object_indices) / sizeof(object_indices[0]);
                         child_index = object_get(child_index)->next_object_index)
                    {
                        object_indices[object_count++] = child_index;
                    }
                }
            }
        }
    }
}

// @address 0x1ed630 player_consider_biped_interaction
extern "C" bool player_consider_biped_interaction(long player_index, long biped_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    unit_datum *biped = (unit_datum *)object_get(biped_index);
    bool result = false;
    if (TEST_BIT(1 << object_get_type(player->unit_index), _object_type_biped) && (unsigned char)((biped->object.damage_flags >> _object_dead_bit) & 1) == 0)
    {
        if (game_team_is_enemy((e_game_team)player->configuration.host.team_index, (e_game_team)biped->unit.team_index))
        {
            context->melee_target_unit_index = biped_calculate_better_melee_target(player->unit_index, biped_index, context->melee_target_unit_index);
        }
        else if (biped_can_trade_weapon_with_player(player_index, biped_index))
        {
            s_player_interaction interaction;
            memset(&interaction, 0, sizeof(interaction));
            interaction.type = _player_interaction_trade_weapon;
            interaction.object_index = biped_index;
            result = player_evaluate_interaction(player_index, &interaction, context);
        }
    }
    return result;
}

// @address 0x1e98f8 players_calculate_safe_position
extern "C" void players_calculate_safe_position(long player_index, real_point3d *safe_point, real_vector3d *facing)
{
    float height_offset = 0.2f;
    player_datum *player = player_get(player_index);
    object_get_center_of_mass(player->unit_index, safe_point);
    object_get_orientation(player->unit_index, facing, NULL);
    facing->k = 0.0f;
    normalize3d_with_default(facing, &global_identity4x3->forward);
    if (TEST_BIT(1 << object_get_type(player->unit_index), _object_type_biped)) {
        float height;
        float radius;
        ::biped_get_physics_pill_from_definition(player->unit_index, safe_point, (float *)(&height), (float *)(&radius));
        height_offset = radius;
    }
    safe_point->z += height_offset;
}

#ifndef __cplusplus
typedef unsigned char bool;
#define true 1
#define false 0
#endif
// @address 0x1e8948 player_delete
extern "C" void player_delete(long player_index)
{
    player_set_unit_index(player_index, NONE);
    player_mapping_set_input_user(player_index, NONE);
    long absolute_player_index = datum_index_to_absolute_index(player_index);
    s_player_mapping_globals *mapping = player_mapping_globals;
    long controller_index = mapping->player_input_controller_mapping[absolute_player_index];
    if (controller_index != NONE) {
        mapping->input_controller_player_mapping[controller_index] = NONE;
        mapping->player_input_controller_mapping[absolute_player_index] = NONE;
        mapping->active_input_controller_count--;
    }
    player_mapping_detach_output_users(player_index);
    players_rebuild_user_mapping(0);
    datum_delete(player_data, player_index);
    game_engine_player_deleted(player_index);
    objects_handle_deleted_player(player_index);
    long offset = 0;
    do
    {
        s_director_storage *storage = (s_director_storage *)((char *)g_director_globals + offset);
        storage->get_director()->handle_deleted_player(player_index);
        offset += sizeof(s_director_storage);
    } while (offset < (long)sizeof(g_director_globals->directors));
}

// @address 0x1edc60 ?player_try_to_swap_weapons@@YA_NJ_NPBUs_player_interaction@@@Z
bool player_try_to_swap_weapons(long player_index, bool primary_weapon, const s_player_interaction *interaction)
{
    player_datum *player = player_get(player_index);
    bool result = false;
    if ((interaction->type == _player_interaction_pick_up_weapon || interaction->type == _player_interaction_pick_up_multiplayer_weapon) &&
        player_interaction_exists(player_index, _object_mask_weapon, interaction)) {
        long weapon_index = interaction->object_index;
        unit_weapon_pickup_result pickup;
        if (((unit_datum *)object_get(weapon_index))->unit.actor_index == NONE &&
            unit_can_pickup_weapon(player->unit_index, weapon_index, _unit_add_weapon_unknown_method, &pickup)) {
            if (!game_simulation::game_is_predicted()) {
                long weapon_set_index = !primary_weapon;
                unit_datum *unit = (unit_datum *)object_get(player->unit_index);
                long current_weapon = unit_inventory_get_weapon_or_none(player->unit_index, (&unit->unit.current_weapon_index)[weapon_set_index]);
                if (current_weapon != NONE && players_pickup_must_be_readied(current_weapon))
                    player_try_to_drop_weapon(player_index, primary_weapon);
            }
            long method = NONE;
            if (primary_weapon) {
                if (pickup.can_pick_up[0])
                    method = _unit_add_weapon_as_primary_weapon;
                else if (pickup.can_swap_for_current[0])
                    method = _unit_add_weapon_swap_for_primary_weapon;
            } else {
                if (pickup.can_pick_up[1])
                    method = _unit_add_weapon_as_secondary_weapon;
                else if (pickup.can_swap_for_current[1])
                    method = _unit_add_weapon_swap_for_secondary_weapon;
            }
            if (method != NONE) {
                if (game_simulation::game_is_predicted()) {
                    simulation_request_pickup_weapon(player->unit_index, weapon_index, method);
                    result = true;
                } else {
                    s_weapon_swap_request swap_request;
                    memset(&swap_request, 0, sizeof(swap_request));
                    swap_request.type = _action_weapon_pickup;
                    swap_request.weapon_pickup.weapon_index = weapon_index;
                    swap_request.weapon_pickup.add_weapon_mode = (e_weapon_addition_method)method;
                    if (action_submit(player->unit_index, &swap_request))
                        result = true;
                }
            }
        }
    }
    return result;
}

// match: 0x1eaf38: retain bool return; canonical unsigned char adds return normalization.


static __forceinline long players_submit_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}
static __forceinline weapon_definition *players_get_weapon_object_definition(long weapon_index)
{
    return (weapon_definition *)tag_get(0, ((unit_datum *)object_get(weapon_index))->object.definition_index);
}
static __forceinline bool players_submit_seat_flag(long vehicle_index, short seat_index, long bit)
{
    unit_definition *definition = (unit_definition *)tag_get(0, ((unit_datum *)object_get(vehicle_index))->object.definition_index);
    return FLAG_TEST(definition->seats[seat_index].flags, bit);
}
static __forceinline bool players_submit_weapon_flag(long weapon_index, long bit)
{
    return FLAG_TEST(players_get_weapon_object_definition(weapon_index)->flags, bit);
}
static __forceinline bool players_submit_weapon_allows_lunge(long weapon_index)
{
    bool result = false;
    if (weapon_index != NONE)
        result = players_get_weapon_object_definition(weapon_index)->melee_damage_parameters[5].damage_effect.index != NONE;
    return result;
}
static __forceinline bool players_submit_weapon_charges_melee(long weapon_index)
{
    bool result = false;
    if (weapon_index != NONE)
        result = players_submit_weapon_flag(weapon_index, _weapon_allows_unaimed_lunge_bit);
    return result;
}
static __forceinline float players_submit_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d vector;
    vector.i = b->x - a->x;
    vector.j = b->y - a->y;
    vector.k = b->z - a->z;
    return vector.i * vector.i + vector.j * vector.j + vector.k * vector.k;
}
// @rdata 0x820242c0
static const float k_player_tracking_target_timeout_seconds = 5.0f;
static __forceinline long players_submit_seconds_to_ticks(float seconds)
{
    return (long)(seconds * (float)game_time_globals->tick_rate + 0.5f);
}
enum e_player_suppress_action_type_enum
{
    _action_type_primary = 0,
    _action_type_secondary,
    _action_type_tertiary
};

static __forceinline void player_suppress_action(long player_index, long action_type)
{
    player_datum *player = player_get(player_index);
    switch (action_type) {
    case _action_type_primary:
        player->flags |= FLAG(_player_action_suppress_primary_bit);
        break;
    case _action_type_secondary: {
        long user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
        player->flags |= FLAG(_player_action_suppress_secondary_bit);
        if (user_index != NONE) {
            s_player_control_input_state *state = &((s_player_control_globals *)player_control_globals)->input_state[user_index];
            if (state->rotate_weapons_in_progress)
                state->rotate_weapons_suppress = true;
            state->state.desired_weapon_set.set_identifier = NONE;
        }
        break;
    }
    case _action_type_tertiary:
        player->flags |= FLAG(_player_action_suppress_tertiary_bit);
        break;
    }
}
static __forceinline void player_use_equipment(long player_index)
{
    player_datum *player = player_get(player_index);
    long unit_index = player->unit_index;
    long equipment_index = ((unit_datum *)object_get(unit_index))->unit.equipment_object_index;
    if (equipment_index != NONE)
        equipment_activate(equipment_index, unit_index, 0);
}
static __forceinline void simulation_request_unit_exit_vehicle(long unit_index, bool detach)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion)) {
        long object_indices[2];
        s_exit_vehicle_event event_data;
        object_indices[0] = unit_index;
        object_indices[1] = unit->object.parent_object_index;
        event_data.seat_index = unit->unit.parent_seat_index;
        event_data.detach = detach;
        simulation_event_generate(_simulation_event_type_unit_exit_vehicle, 2, object_indices, NONE, sizeof(event_data), &event_data,
            g_network_configuration.simulation_events[_simulation_event_type_unit_exit_vehicle].cancel_timer_milliseconds);
    }
}

static __forceinline float point_magnitude2d(const real_point2d *vector)
{
    return sqrtf(vector->x * vector->x + vector->y * vector->y);
}
// @address 0x1eaf38 ?player_submit_actions@@YAXJJPAUplayer_action@@@Z
void player_submit_actions(long player_index, long unit_index, player_action *action)
{
    player_datum *player = player_get(player_index);
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
#if !defined(_XBOX) || defined(__clang__)
    const bool motion_sample = port_diag_enabled() && game_time_get() % 6 == 0;
    const bool motion_local = motion_sample && player_get_first_output_user(player_index) != NONE;
    if (motion_sample && (motion_local ? port_diag_group(0, 175) :
            (game_time_get() % 96 == (player_index & 15) * 6 && port_diag_group(1, 175)))) {
        const real_point3d &p = unit->object.relative_position;
        const real_vector3d &v = unit->object.translational_velocity;
        const long slot = player_index & 15;
        PD_EVENT(PD_LOCAL_MOTION, slot, pd_scaled(p.x, 100), pd_scaled(p.y, 100), pd_scaled(p.z, 100));
        PD_EVENT(PD_SPEED, slot, pd_scaled(v.i, 100), pd_scaled(v.j, 100), pd_scaled(v.k, 100));
        PD_EVENT(PD_CONTROL, slot, pd_scaled(action->throttle.i, 1000), pd_scaled(action->throttle.j, 1000),
                 (unit_index & 0xffff) | (motion_local ? 0x10000 : 0x20000));
        PD_EVENT(PD_TRAIT, slot, pd_scaled(player->player_traits.m_movement.get_speed(), 1000),
                 pd_scaled(player->player_traits.m_movement.get_gravity(), 1000), unit->unit.parent_seat_index);
    }
#endif
#if !defined(_XBOX) || defined(__clang__)
    if (TEST_BIT(action->action_flags, _player_action_primary_initiate_bit))
        PD_EVENT(PD_INTERACTION, player_index & 15, action->action_context.interaction.type,
                 action->action_context.interaction.seat_index, unit->unit.parent_seat_index);
#endif

    if (TEST_BIT(action->action_flags, _player_action_primary_initiate_bit) && player_handle_interaction_press(player_index, &action->action_context.interaction)) {
        player_suppress_action(player_index, _action_type_primary);
        action->action_flags &= ~FLAG(_player_action_primary_initiate_bit);
    }
    if (TEST_BIT(action->action_flags, _player_action_primary_held_bit) && player_handle_interaction_held(player_index, &action->action_context.interaction)) {
        player_suppress_action(player_index, _action_type_primary);
        action->action_flags &= ~FLAG(_player_action_primary_held_bit);
    }
    if (TEST_BIT(action->action_flags, _player_action_primary_held_bit) && player_try_to_swap_weapons(player_index, true, &action->action_context.interaction)) {
        player_suppress_action(player_index, _action_type_primary);
        action->action_flags &= ~FLAG(_player_action_primary_held_bit);
    }
    if (TEST_BIT(action->action_flags, _player_action_secondary_held_bit) && player_try_to_swap_weapons(player_index, false, &action->action_context.interaction)) {
        player_suppress_action(player_index, _action_type_secondary);
        action->action_flags &= ~FLAG(_player_action_primary_held_bit);
    }

    if (TEST_BIT(action->action_flags, _player_action_tertiary_release_bit)) {
        unsigned long put_away_mask = 0;
        unsigned long drop_mask = 0;
        bool success = false;
        for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++) {
            long weapon_index = players_submit_unit_inventory_get_weapon(
                unit_index, ((unit_datum *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[weapon_set_index]);
            if (weapon_index != NONE) {
                if (weapon_is_support_weapon_or_must_be_readied(weapon_index)) {
                    drop_mask |= FLAG(weapon_set_index);
                } else if (weapon_set_index == 1) {
                    drop_mask |= FLAG(1);
                    put_away_mask |= FLAG(1);
                }
            }
        }
        if (TEST_BIT(put_away_mask, 0) && player_try_to_put_away_weapon(player_index, true))
            success = true;
        else if (TEST_BIT(drop_mask, 0) && player_try_to_drop_weapon(player_index, true))
            success = true;
        else if (TEST_BIT(put_away_mask, 1) && player_try_to_put_away_weapon(player_index, false))
            success = true;
        else if (TEST_BIT(drop_mask, 1) && player_try_to_drop_weapon(player_index, false))
            success = true;
        if (success) {
            player_suppress_action(player_index, _action_type_tertiary);
            action->action_flags &= ~FLAG(_player_action_tertiary_release_bit);
        }
    }

    if (TEST_BIT(action->action_flags, _player_action_primary_initiate_bit)
        && players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]) != NONE) {
        action->action_flags &= ~FLAG(_player_action_primary_initiate_bit);
        action->control_flags |= FLAG(_unit_control_reload_primary_bit);
    }
    if (TEST_BIT(action->action_flags, _player_action_secondary_initiate_bit)
        && players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[1]) != NONE) {
        action->action_flags &= ~FLAG(_player_action_secondary_initiate_bit);
        action->control_flags |= FLAG(_unit_control_reload_secondary_bit);
    }

    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE) {
#if !defined(_XBOX) || defined(__clang__)
        PD_ADD(PM_VEHICLE_TICKS, 1);
        if (port_diag_enabled() && game_time_get() % 30 == (player_index & 15))
            PD_EVENT(PD_VEHICLE, 3, unit_index & 0xffff, unit->unit.parent_seat_index, player_index & 15);
#endif
        if (players_submit_seat_flag(unit->object.parent_object_index, unit->unit.parent_seat_index, _unit_seat_boarding_bit) && !mover_is_in_entering_state(unit_index)) {
            bool exited = false;
            bool predicted = false;
            if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                predicted = true;
            if (!predicted)
                exited = action_submit(unit_index, _action_vehicle_board);
            if (!exited && TEST_BIT(action->control_flags, _unit_control_throw_grenade_bit))
                action_submit(unit_index, _action_grenade);
        }
        if (TEST_BIT(action->action_flags, _player_action_primary_initiate_bit) || TEST_BIT(action->action_flags, _player_action_primary_held_bit)) {
            bool can_exit = true;
            if (mover_is_in_entering_state(unit_index) && motor_animation_get_animation_time(unit_index, NULL) < 1.0f)
                can_exit = false;
            if (can_exit) {
                bool success;
                bool predicted = false;
                if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                    predicted = true;
                if (predicted) {
                    simulation_request_unit_exit_vehicle(unit_index, false);
                    success = true;
                } else {
                    success = action_submit(unit_index, _action_vehicle_exit);
                }
                if (success) {
                    player_suppress_action(player_index, _action_type_primary);
                    action->action_flags &= ~(FLAG(_player_action_primary_initiate_bit) | FLAG(_player_action_primary_held_bit));
                }
            }
        }
    }

    if (TEST_BIT(action->control_flags, _unit_control_use_equipment_bit))
        player_use_equipment(player_index);

    unsigned long buttons = action->control_flags;
    if (TEST_BIT(buttons, _unit_control_melee_attack_bit) || TEST_BIT(buttons, _unit_control_melee_lunge_bit)) {
        long weapon_index = players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum
            *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]);
        bool melee_weapon = weapon_index != NONE && players_submit_weapon_flag(weapon_index, _weapon_melee_only_bit);
        bool lunge_weapon = weapon_index != NONE && players_submit_weapon_allows_lunge(weapon_index);
        bool melee = false;
        bool charged = false;
        long target_index = NONE;
        bool lunge = false;
        bool set_recovery = false;
        bool melee_ready = true;
        if (melee_weapon) {
            bool weapon_ready = false;
            if (TEST_BIT(((weapon_datum *)((unit_datum *)object_get(weapon_index)))->flags_bytes[BIG_ENDIAN_VIEW_INDEX(0, 2)], _weapon_create_projectiles_bit))
                weapon_ready = true;
            melee_ready = weapon_ready && player->sword_exploit_timer == 0;
            if (!weapon_can_be_fired(weapon_index) && TEST_BIT(buttons, _unit_control_melee_lunge_bit))
                action->control_flags = (buttons & ~FLAG(_unit_control_melee_lunge_bit)) | FLAG(_unit_control_melee_attack_bit);
        }
        if (unit->unit.current_weapon_set.weapon_indices[0] == NONE
            || unit->unit.current_weapon_set.weapon_indices[0] == unit->unit.desired_weapon_set.weapon_indices[0]) {
            if (TEST_BIT(action->control_flags, _unit_control_melee_lunge_bit) && melee_weapon && melee_ready) {
                if (!weapon_uses_charging_melee(weapon_index)) {
                    long melee_target_index = unit_get_aim_assist_dash_target(unit_index);
                    melee = true;
                    if (players_submit_weapon_charges_melee(weapon_index))
                        charged = true;
                    if (melee_target_index != NONE) {
                        bool can_lunge = true;
                        if (weapon_is_depleted(weapon_index))
                            can_lunge = false;
                        if (can_lunge) {
                            real_point3d target_position;
                            real_point3d unit_position;
                            object_get_origin(melee_target_index, &target_position);
                            object_get_origin(unit_index, &unit_position);
                            if (lunge_weapon || players_submit_distance_squared(&target_position, &unit_position) > 0.9f * 0.9f) {
                                charged = false;
                                lunge = true;
                                set_recovery = true;
                                target_index = melee_target_index;
                            }
                        }
                    }
                }
            } else if (TEST_BIT(action->control_flags, _unit_control_melee_attack_bit) && melee_ready) {
                melee = true;
            }
        }
        if (melee) {
            action_request request;
            memset(&request, 0, sizeof(request));
            long request_target_index = NONE;
            if (lunge && target_index != NONE) {
                request_target_index = target_index;
            } else {
                long object_index = action->action_context.melee_target_unit_index;
                if (object_try_and_get_unsafe_and_verify_type(object_index, _object_mask_unit))
                    request_target_index = object_index;
            }
            memset(&request, 0, sizeof(request));
            request.type = _action_melee_player;
            if (lunge)
                request.melee_player.melee_player_type = _unit_melee_player_type_dash;
            else
                request.melee_player.melee_player_type = charged ? _unit_melee_player_type_lunge_unaimed : _unit_melee_player_type_strike;
            request.melee_player.target_unit_index = request_target_index;
            if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
                request.melee_player.melee_prediction_type = lunge ? _unit_melee_prediction_remote : _unit_melee_prediction_client;
            else
                request.melee_player.melee_prediction_type = _unit_melee_prediction_local;
            if (action_submit(unit_index, (const action_request *)&request) && set_recovery)
                player->sword_exploit_timer = (unsigned char)players_submit_seconds_to_ticks(1.1f);
        }
        if (TEST_BIT(action->control_flags, _unit_control_melee_attack_bit) && weapon_index != NONE && players_submit_weapon_flag(weapon_index, _weapon_support_bit))
            player_try_to_drop_weapon(player_index, true);
        if (TEST_BIT(action->control_flags, _unit_control_melee_attack_bit) && unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE
            && players_submit_seat_flag(unit->object.parent_object_index, unit->unit.parent_seat_index, _unit_seat_allows_exit_and_detach)) {
            bool predicted = false;
            if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                predicted = true;
            if (predicted)
                simulation_request_unit_exit_vehicle(unit_index, true);
            else
                action_submit(unit_index, _action_vehicle_exit_and_detach);
        }
    }

    if (players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]) != NONE) {
        long weapon_index = players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum
            *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]);
        unsigned long flags = players_get_weapon_object_definition(weapon_index)->flags;
        if (FLAG_TEST(flags, _weapon_secondary_trigger_overrides_grenades_bit) || FLAG_TEST(flags, _weapon_support_bit))
            action->control_flags &= ~FLAG(_unit_control_throw_grenade_bit);
    }
    if (TEST_BIT(action->control_flags, _unit_control_throw_grenade_bit))
        action_submit(unit_index, _action_grenade);

    long current_weapon_index = players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum
        *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]);
    if (current_weapon_index != NONE && players_submit_weapon_flag(current_weapon_index, _weapon_must_be_readied_bit)) {
        action->desired_weapon_set = unit->unit.desired_weapon_set;
        if (TEST_BIT(action->control_flags, _unit_control_primary_weapon_primary_trigger_bit) || TEST_BIT(action->control_flags, _unit_control_throw_grenade_bit))
            player_try_to_drop_weapon(player_index, true);
    }

    if (unit->object.parent_object_index == NONE && !game_is_multiplayer()) {
        bool sprinting = false;
        s_game_globals_player_control *information = (s_game_globals_player_control *)global_game_globals->player_control.address;
        float recovery_rate = information->sprint_decay_rate;
        long sprint_ticks = players_submit_seconds_to_ticks(information->sprint_seconds_to_start);
        long recovery_ticks = players_submit_seconds_to_ticks(information->sprint_seconds_to_full_speed);
        float throttle_angle = (float)atan2(action->throttle.j, action->throttle.i);
        if (magnitude2d(&action->throttle) > information->sprint_pegged_magnitude
            && throttle_angle > information->sprint_pegged_angular_threshold * -0.017453292f
            && throttle_angle < information->sprint_pegged_angular_threshold * 0.017453292f)
            sprinting = true;
        float recovered = (float)player->sprint_decay_timer * recovery_rate;
        if ((float)player->sprint_timer - recovered < 0.0f) {
            player->sprint_timer = 0;
            player->sprint_decay_timer = 0;
        } else if ((float)player->sprint_timer - recovered >= (float)(recovery_ticks + sprint_ticks)) {
            player->sprint_timer = (short)(recovery_ticks + sprint_ticks);
            player->sprint_decay_timer = 0;
        }
        unsigned long action_buttons = action->control_flags;
        bool soft_ping = unit_animation_is_running_damage_overlay(unit_index)
            | (action->desired_zoom_level != unit->unit.current_zoom_level)
            | FLAG_TEST(action_buttons, _unit_control_reload_secondary_bit) | FLAG_TEST(action_buttons, _unit_control_reload_primary_bit) | FLAG_TEST(action_buttons, _unit_control_crouch_modifier_bit);
        bool hard_ping = false;
        unit_datum *animation_unit = ((unit_datum *)object_get(unit_index));
        c_animation_manager *animation = (c_animation_manager *)((char *)animation_unit + animation_unit->object.animation.offset);
        if (FLAG_TEST(animation->m_flags, _animation_manager_valid_goals_underway) && animation->m_goal_settings.state == _string_id_global__h_ping)
            hard_ping = true;
        bool interrupted = FLAG_TEST(action_buttons, _unit_control_throw_grenade_bit) | FLAG_TEST(action_buttons, _unit_control_primary_weapon_secondary_trigger_bit) | FLAG_TEST(action_buttons, _unit_control_primary_weapon_primary_trigger_bit)
            | FLAG_TEST(action_buttons, _unit_control_melee_attack_bit) | FLAG_TEST(action_buttons, _unit_control_use_equipment_bit) | FLAG_TEST(action_buttons, _unit_control_crouch_modifier_bit) | hard_ping;
        if (soft_ping || interrupted) {
            player->sprint_timer = (short)MAX(0, player->sprint_timer - (long)((float)player->sprint_decay_timer * recovery_rate + 0.5f));
            player->sprint_decay_timer = 0;
        }
        if (soft_ping) {
            player->sprint_timer = (short)(player->sprint_timer > sprint_ticks ? sprint_ticks : player->sprint_timer);
        }
        if (interrupted)
            player->sprint_timer = 0;
        if (unit->object.type != _object_type_biped || !motor_system_in_airborne_state(unit_index)) {
            if (sprinting)
                player->sprint_timer++;
            else
                player->sprint_decay_timer++;
        }
    } else {
        player->sprint_timer = 0;
        player->sprint_decay_timer = 0;
    }

    long primary_weapon_index = players_submit_unit_inventory_get_weapon(unit_index, ((unit_datum
        *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[0]);
    long secondary_weapon_index = players_submit_unit_inventory_get_weapon(
        unit_index, ((unit_datum *)object_get(unit_index))->unit.current_weapon_set.weapon_indices[1]);
    if ((primary_weapon_index != NONE && weapon_is_tracking(primary_weapon_index))
        || (secondary_weapon_index != NONE && weapon_is_tracking(secondary_weapon_index))) {
        if (action->aim_assist_data.object_index != NONE && !TEST_BIT(action->aim_assist_data.flags, _aim_assist_targeting_result_cached_bit)) {
            player->cached_target_object_index = action->aim_assist_data.object_index;
            player->cached_target_model_target_index = (short)action->aim_assist_data.model_target_index;
            player->cached_target_untargeted_ticks = 0;
        } else if (player->cached_target_object_index != NONE) {
            player->cached_target_untargeted_ticks++;
            if ((float)player->cached_target_untargeted_ticks * game_time_globals->tick_length > k_player_tracking_target_timeout_seconds) {
                player->cached_target_object_index = NONE;
                player->cached_target_model_target_index = NONE;
                player->cached_target_untargeted_ticks = 0;
            }
        }
    } else {
        player->cached_target_object_index = NONE;
        player->cached_target_model_target_index = NONE;
        player->cached_target_untargeted_ticks = 0;
    }
}


// Unit-datum fields player_leave_game_internal touches.


// match: 0x1ef708: the direct machine member preserves the aligned word/halfword
// clear; the canonical anonymous-union alias makes c2 emit a six-byte loop.


// @address 0x1ef708 ?player_leave_game_internal@@YAXJ@Z
void player_leave_game_internal(long player_index)
{
    s_leave_player_prefix *player = (s_leave_player_prefix *)player_get(player_index);
    long lock = tag_resources_lock_game();
    player_forge_cleanup_on_death(player_index);
    if (player->unit_index != NONE) {
        long unit_index = player->unit_index;
        unit_datum *unit = ((unit_datum *)object_get(unit_index));
        unit->object.damage_flags |= FLAG(_object_die_act_of_god_no_statistics_bit);
        object_wake(unit_index);
    }
    if (game_simulation::game_is_predicted()) {
        c_object_iterator<unit_datum> iterator;
        iterator.begin(_object_mask_unit, 0);
        while (iterator.next()) {
            unit_datum *unit = iterator.get_datum();
            if (unit->unit.predicted_player_index == player_index)
                unit->unit.predicted_player_index = NONE;
        }
    }
    player_set_unit_index(player_index, NONE);
    if (player->dead_unit_index != NONE) {
        unit_datum *unit = ((unit_datum *)object_get(player->dead_unit_index));
        if (TEST_BIT(unit->object.recycling_flags, _object_recycling_candidate))
            unit->object.recycling_time = game_time_get();
    }
    player->dead_unit_index = NONE;
    simulation_player_left_game(player_index);
    player->machine_index = NONE;
    memset(&player->machine, 0, sizeof(player->machine));
    player->user_index = NONE;
    player->controller_index = NONE;
    player_mapping_set_input_user(player_index, NONE);
    long absolute_player_index = datum_index_to_absolute_index(player_index);
    s_player_mapping_globals *mapping = player_mapping_globals;
    long input_user_index = mapping->player_input_controller_mapping[absolute_player_index];
    if (input_user_index != NONE) {
        mapping->input_controller_player_mapping[input_user_index] = NONE;
        mapping->player_input_controller_mapping[absolute_player_index] = NONE;
        mapping->active_input_controller_count--;
    }
    player_mapping_detach_output_users(player_index);
    player->flags |= FLAG(_player_left_game_bit);
    player->left_game_time = game_time_get();
    player->flags &= ~FLAG(_player_active_in_game_bit);
    players_globals->players_in_game_count--;
    game_engine_player_left(player_index);
    if (game_globals->options.game_mode == _game_mode_campaign) {
        unsigned long ai_count = 4;
        ai_player_state *ai_player = tls_ai_player_states();
        do {
            if (ai_player->player_index == player_index)
                ai_player->player_index = NONE;
            ai_count--;
            ai_player++;
        } while (ai_count != 0);
    }
    players_rebuild_user_mapping(false);
    tag_resources_unlock_game(lock);
}


// @rdata 0x82024330
static const float k_players_coop_respawn_delay_seconds = 3.0f;
static __forceinline long players_update_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)game_time_globals->tick_rate + 0.5f);
}
static __forceinline bool players_update_bink_playing(void)
{
    return bink_globals.should_be_playing_deterministic_bink;
}
static __forceinline long players_update_respawn_time_seconds(long player_index)
{
    return current_game_variant()->respawn_time_seconds;
}
static __forceinline unit_datum *players_update_unit_get(long unit_index)
{
    return (unit_datum *)object_get(unit_index);
}
static __forceinline void players_update_unit_control_maintain(long unit_index)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    unit_control_data control;
    unit_control_clear(&control);
    control.facing_vector = unit->unit.desired_facing_vector;
    control.aiming_vector = unit->unit.desired_aiming_vector;
    control.looking_vector = unit->unit.desired_looking_vector;
    unit_control(unit_index, &control);
}
// @address 0xb6ea0 ?players_update_before_game@@YAXPBUsimulation_update@@@Z
void players_update_before_game(const simulation_update *update)
{
    if (players_globals->force_player_positions_initialize)
        player_positions_initialize_for_new_structure_bsp(0);

    players_update_activation();
    g_player_control_globals_deterministic->deterministic_action_test_flags = update->action_test_flags;

    if (game_is_playback()) {
        for (long user_index = 0; user_index < 4; user_index++) {
            long player_index = NONE;
            if (user_index != NONE)
                player_index = player_mapping_globals->output_user_player_mapping[user_index];
            if (player_index != NONE) {
                short absolute_index = (short)player_index;
                if ((1 << absolute_index) & update->valid_player_mask)
                    player_control_set_external_action(user_index, &update->player_actions[absolute_index]);
            }
        }
    }

    long multiplayer_player_indices[16];
    long multiplayer_player_indices_count = 0;
    c_player_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next()) {
        player_datum *player = player_iterator.get_datum();
        unsigned long player_flags = player->flags;
        if (!TEST_BIT(player_flags, _player_left_game_bit) && TEST_BIT(player_flags, _player_active_in_game_bit) && player->unit_index == NONE) {
            if (game_globals->options.game_mode == _game_mode_multiplayer) {
                long player_index = player_iterator.iterator.index;
                if (game_is_authoritative() && game_engine_should_spawn_player(player_index)) {
                    multiplayer_player_indices[multiplayer_player_indices_count] = player_index;
                    multiplayer_player_indices_count++;
                }
            } else if (game_globals->options.game_mode == _game_mode_campaign && !game_is_predicted() && !TEST_BIT(player_flags, _player_joined_in_progress_bit)) {
                if (TEST_BIT(player_flags, _player_initial_spawn_bit)) {
                    player_spawn(player_iterator.iterator.index, 0, 0);
                } else if (game_is_cooperative() && game_coop_allow_respawn()) {
                    player_datum *respawn_player = player_get(player_iterator.iterator.index);
                    if (!respawn_player->respawn_in_progress) {
                        respawn_player->respawn_in_progress = 1;
                        respawn_player->respawn_forced = 0;
                        respawn_player->single_player_respawn_timer = players_update_seconds_to_ticks_round(k_players_coop_respawn_delay_seconds);
                    }
                }
            }
        }
    }

    while (multiplayer_player_indices_count > 0) {
        long spawn_index = 0;
        if (multiplayer_player_indices_count > 1)
            spawn_index = _random(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__) % multiplayer_player_indices_count;
        if (game_engine_should_spawn_player(multiplayer_player_indices[spawn_index])) {
            bool teleport_valid = false;
            real_point3d teleport_point;
            if (current_game_engine() != 0)
                current_game_engine()->player_about_to_spawn(multiplayer_player_indices[spawn_index]);
            game_engine_assemble_player_traits(multiplayer_player_indices[spawn_index]);
            bool spawned = player_spawn(multiplayer_player_indices[spawn_index], teleport_valid ? &teleport_point : 0, 0);
            if (spawned && current_game_engine() != 0)
                current_game_engine()->player_just_spawned(multiplayer_player_indices[spawn_index]);
        } else {
            player_datum *respawn_player = player_get(multiplayer_player_indices[spawn_index]);
            if (TEST_BIT(respawn_player->flags, _player_initial_spawn_bit))
                respawn_player->respawn_timer = players_update_seconds_to_ticks_round(
                    (float)players_update_respawn_time_seconds(multiplayer_player_indices[spawn_index]));
        }
        if (spawn_index != multiplayer_player_indices_count - 1)
            multiplayer_player_indices[spawn_index] = multiplayer_player_indices[multiplayer_player_indices_count - 1];
        multiplayer_player_indices_count--;
    }

    game_engine_update_player_sitting_out();
    players_globals->respawn_failure_reason = _player_respawn_failure_none;
    player_iterator.begin(player_data);
    while (player_iterator.next())
        players_coop_update_respawn(player_iterator.iterator.index);

    player_iterator.begin(player_data);
    while (player_iterator.next()) {
        player_datum *player = player_iterator.get_datum();
        long object_index = player->unit_index;
        if (object_index == NONE)
            object_index = player->dead_unit_index;
        if (object_index != NONE) {
            long parent_index = NONE;
            while (object_index != NONE) {
                parent_index = object_index;
                object_index = object_get(object_index)->parent_object_index;
            }
            object_datum *parent = object_get(parent_index);
            if ((unsigned char)parent->location.cluster_reference.bsp_index != 255)
                player->cluster_reference = parent->location.cluster_reference;
        }
    }

#if !defined(_XBOX) || defined(__clang__)
    // A predicted campaign client's player asked to skip the cutscene.
    if (simulation_campaign_state_take_cutscene_skip() && !cinematic_globals->cinematic_fade_out_in_progress &&
        (cinematic_reverts_when_skipped() || players_update_bink_playing())) {
        simulation_campaign_state_record_cutscene_skip();
        cinematic_globals->cinematic_fade_out_in_progress = true;
        cinematic_globals->cinematic_fade_out_start_time = game_time_globals->time;
        cinematic_globals->cinematic_fade_out_stop_time = game_time_globals->time + 10;
    }
#endif
    player_iterator.begin(player_data);
    while (player_iterator.next()) {
        long player_index = player_iterator.iterator.index;
        player_datum *player = player_iterator.get_datum();
        player_action *action = 0;
        unsigned short absolute_index = (unsigned short)player_index;
        if (((1 << absolute_index) & update->valid_player_mask) && player_action_valid((player_action *)&update->player_actions[absolute_index]))
            action = (player_action *)&update->player_actions[absolute_index];
        if (action != 0 && player->unit_index != NONE) {
            unit_datum *unit = ((unit_datum *)object_get(player->unit_index));
            if (TEST_BIT(unit->unit.unit_flags, _unit_controllable_bit)) {
                if (TEST_BIT(action->action_flags, _player_action_skip_cinematic_bit) && (cinematic_reverts_when_skipped() || players_update_bink_playing())) {
                    s_cinematic_globals_definition *cinematic_globals = (s_cinematic_globals_definition *)::cinematic_globals;
                    if (!cinematic_globals->cinematic_fade_out_in_progress
#if !defined(_XBOX) || defined(__clang__)
                        && !simulation_campaign_state_send_cutscene_skip()
#endif
                        ) {
#if !defined(_XBOX) || defined(__clang__)
                        simulation_campaign_state_record_cutscene_skip();
#endif
                        cinematic_globals->cinematic_fade_out_in_progress = true;
                        cinematic_globals->cinematic_fade_out_start_time = game_time_globals->time;
                        cinematic_globals->cinematic_fade_out_stop_time = game_time_globals->time + 10;
                    }
                    s_event datamine;
                    data_mining_event_initialize(&datamine, 0, "cinematic skipped", 1, "cinematics");
                }
                if (players_globals->input_inhibited == 0) {
                    player_action local_action;
                    memcpy(&local_action, action, sizeof(local_action));
                    map_editor_process_player_control(player_index, &local_action);
                    if (players_globals->input_mostly_inhibited != 0) {
                        long context = local_action.control_context;
                        unsigned char mode = local_action.control_context_identifier;
                        real_euler_angles2d facing = local_action.desired_facing_angles;
                        player_action_clear(&local_action);
                        local_action.control_context = context;
                        local_action.control_context_identifier = mode;
                        local_action.desired_facing_angles = facing;
                    }
                    player_prepare_action(player_index, &local_action);
                    player_training_examine_action(player_index, &local_action);
                    if (!game_engine_is_player_in_edit_mode(player_index, 0, 0))
                        player_submit_actions(player_index, player->unit_index, &local_action);
                    if (local_action.control_context == _player_action_control_context_unit && local_action.control_context_identifier == unit->unit.control_context_identifier)
                        player_submit_control(player_index, player->unit_index, &local_action);
                } else if (unit->unit.actor_index == NONE) {
                    players_update_unit_control_maintain(player->unit_index);
                }
            }
        }
    }
}


struct effect_vector_field;
struct bsp3d;
static const float players_half_second = 0.5f;
static __forceinline long players_after_game_seconds_to_ticks_round(float seconds)
{
    float ticks = (float)game_time_globals->tick_rate * seconds;
    return (long)(ticks + players_half_second);
}
static __forceinline long object_get_topmost_parent(long object_index)
{
    long parent_index;
    do {
        parent_index = object_index;
        object_index = object_get(object_index)->parent_object_index;
    } while (object_index != NONE);
    return parent_index;
}
static __forceinline void unit_kill_direct(long unit_index)
{
    if (unit_index != NONE) {
        object_get(unit_index)->damage_flags |= FLAG(_object_die_act_of_god_bit);
        object_wake(unit_index);
    }
}
static __forceinline long players_first_active_bsp(void)
{
    return lowest_bit_set(g_active_structure_bsp_mask);
}
static __forceinline long players_next_active_bsp(long index)
{
    return lowest_bit_set(g_active_structure_bsp_mask & ~(unsigned long)((1i64 << (index + 1)) - 1));
}

// @address 0x127718 ?players_update_after_game@@YAXPBUsimulation_update@@@Z
void players_update_after_game(const struct simulation_update *)
{
    long transition = NONE;
    long destination = NONE;
    long teleport_player_index = NONE;

    player_training_update_players_from_profiles();


    c_player_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next()) {
        player_datum *player = player_iterator.get_datum();
        long player_index = player_iterator.iterator.index;

        if (TEST_BIT(player->flags, _player_play_coop_spawn_effect_bit)) {
            s_game_globals_player_information *respawn_effect =
                (s_game_globals_player_information *)global_game_globals->player_information.address;
            long effect_index = respawn_effect->coop_respawn_effect.index;
            if (player->unit_index != NONE && effect_index != NONE) {
                long tag_storage;
                c_tag_index *tag = new (&tag_storage) c_tag_index(effect_index);
                effect_new_from_object(*tag, NULL, 0, player->unit_index, 0.0f, 0.0f, NULL, NULL, _effect_deterministic);
            }
            player->flags &= ~FLAG(_player_play_coop_spawn_effect_bit);
        }

        if (player->unit_index != NONE && !game_is_predicted()) {
            long game_time = game_time_globals->time;
            bool outside_world = (game_time + (short)player_index) % 16 == 0 || player->illegal_position_timer != 0;
            player->illegal_position_timer = (unsigned char)((outside_world && (unsigned char)unit_calculate_is_in_illegal_position(player->unit_index) != 0) ?
                MIN(player->illegal_position_timer + 1, 254) : 0);
            if (player->illegal_position_timer > players_after_game_seconds_to_ticks_round(players_half_second))
                unit_kill_direct(player->unit_index);
        } else {
            player->illegal_position_timer = 0;
        }

        if (TEST_BIT(player->flags, _player_blocking_teleporter_bit) && player->unit_index != NONE) {
            if (!game_is_predicted())
                player->flags &= ~FLAG(_player_blocking_teleporter_bit);
        } else if (player->telefrag_timer > 0 && --player->telefrag_timer == 0) {
            simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit));
            long perspective = NONE;
            for (;;) {
                if (player_index != NONE)
                    perspective = player_mapping_get_next_output_user(player_index, perspective);
                if (perspective == NONE)
                    break;
                s_rumble_player *rumble = &g_rumble_globals->players[perspective];
                rumble->transient_rumble.x = 0.0f;
                rumble->transient_rumble.y = 0.0f;
            }
        }

        if (player->sword_exploit_timer > 0)
            player->sword_exploit_timer--;
        if (player->melee_suppression_timer > 0)
            player->melee_suppression_timer--;
        if (player->grenade_suppression_timer > 0)
            player->grenade_suppression_timer--;

        if (!game_is_predicted()) {
            if (player->vehicle_ban_timer > 0) {
                player->vehicle_ban_timer--;
                if (player->vehicle_ban_timer == 0) {
                    player->flags &= ~FLAG(_player_vehicle_entrance_ban_bit);
                    simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit));
                }
            }
        }

        if (player->unit_index != NONE)
            player_update_invisibility(player_index);

        if (player->unit_index == NONE)
            player->dead_timer++;
        else
            player->dead_timer = 0;

        if (!game_is_predicted()) {
            if (player->unit_index != NONE) {
                if (player->tracked_target_timer != 0) {
                    player->flags |= FLAG(_player_is_tracked_target_bit);
                    player->tracked_target_timer--;
                } else {
                    player->flags &= ~FLAG(_player_is_tracked_target_bit);
                }
                if (player->locked_target_timer != 0) {
                    player->flags |= FLAG(_player_is_locked_target_bit);
                    player->locked_target_timer--;
                } else {
                    player->flags &= ~FLAG(_player_is_locked_target_bit);
                }
                simulation_action_object_update(player->unit_index, FLAG(_simulation_unit_update_hud_info_bit));
            } else {
                player->tracked_target_timer = 0;
                player->locked_target_timer = 0;
                player->flags &= ~FLAG(_player_is_tracked_target_bit);
                player->flags &= ~FLAG(_player_is_locked_target_bit);
            }
        }

        if (player->unit_index != NONE) {
            bool no_flag = true;
            long parent_index = object_get_topmost_parent(player->unit_index);
            if ((bool)((object_get(parent_index)->flags >> _object_outside_of_map_bit) & 1))
                no_flag = false;
#if !defined(_XBOX) || defined(__clang__)
            if (simulation_campaign_state_is_client())
                no_flag = false;
#endif
            if (!players_zone_set_switch_trigger_active() && no_flag) {
                long new_transition_index = NONE;
                long new_destination_index = NONE;
                if (player_find_zone_set_switches(player->unit_index, &new_transition_index, &new_destination_index) &&
                    destination == NONE) {
                    if (new_destination_index != NONE) {
                        destination = new_destination_index;
                        transition = NONE;
                        teleport_player_index = player_index;
                    } else if (transition == NONE && new_transition_index != NONE) {
                        transition = new_transition_index;
                        destination = NONE;
                        teleport_player_index = player_index;
                    }
                }
            }
        }

        if (!game_engine_is_player_in_edit_mode(player_index, NULL, NULL))
            player_examine_nearby_objects(player_index);
        player_training_update_player(player_index);
    }

    scenario *scenario_definition = global_scenario;
    if (destination != NONE) {
        s_scenario_zone_set_switch_trigger_volume *zone_transition =
            &((s_scenario_zone_set_switch_trigger_volume *)scenario_definition->zone_set_switch_trigger_volumes.address)[destination];
        players_global_data_get()->commit_zone_set_switch_trigger_volume_index = (signed char)destination;
        players_global_data_get()->zone_set_switch_check_recursive_ticks = 0;
        players_global_data_get()->zone_set_switch_player_index = teleport_player_index;
        players_global_data_get()->zone_set_switch_previous_zone_set_index = global_zone_set_index;
        players_calculate_safe_position(teleport_player_index, &players_global_data_get()->switching_player_position, &players_global_data_get()->switching_player_facing_vector);
        main_switch_zone_set(zone_transition->commit_zone_set_index);
        players_global_data_get()->force_player_positions_initialize = true;
    } else if (transition != NONE) {
        s_scenario_zone_set_switch_trigger_volume *zone_transition =
            &((s_scenario_zone_set_switch_trigger_volume *)scenario_definition->zone_set_switch_trigger_volumes.address)[transition];
        players_global_data_get()->begin_zone_set_switch_trigger_volume_index = (signed char)transition;
        players_global_data_get()->zone_set_switch_check_recursive_ticks = 0;
        players_global_data_get()->zone_set_switch_player_index = teleport_player_index;
        players_global_data_get()->zone_set_switch_previous_zone_set_index = global_zone_set_index;
        players_calculate_safe_position(teleport_player_index, &players_global_data_get()->switching_player_position, &players_global_data_get()->switching_player_facing_vector);

        players_global_data *switch_globals = players_global_data_get();
        unsigned long bsp_mask = 0;
        long unit_index = player_get(switch_globals->zone_set_switch_player_index)->unit_index;
        real_point3d center = ((object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(unit_index)].datum)->bounding_sphere_center;
        for (long bsp_index = players_first_active_bsp(); bsp_index != NONE; bsp_index = players_next_active_bsp(bsp_index)) {
            if (bsp3d_test_point(global_bsp3d_get(bsp_index), 0, &center) != NONE)
                bsp_mask |= 1 << bsp_index;
        }
        long zone_set_index = zone_transition->begin_zone_set_index;
        unsigned long zone_set_mask = zone_set_index != NONE ? ((s_scenario_zone_set *)global_scenario->zone_sets.address)[zone_set_index].bsp_zone_flags : 0;
        if ((zone_set_mask & bsp_mask) != 0) {
            main_prepare_for_switch_zone_set(zone_set_index);
            switch_globals->force_player_positions_initialize = true;
        }
    }

    players_global_data *globals = players_global_data_get();
    if (globals->zone_set_switch_player_index != NONE) {
        short switch_count = globals->zone_set_switch_check_recursive_ticks + 1;
        globals->zone_set_switch_check_recursive_ticks = switch_count;
        if (switch_count > 12) {
            globals->begin_zone_set_switch_trigger_volume_index = NONE;
            globals->commit_zone_set_switch_trigger_volume_index = NONE;
            globals->zone_set_switch_player_index = NONE;
            globals->zone_set_switch_previous_zone_set_index = NONE;
            globals->zone_set_switch_check_recursive_ticks = 0;
        }
    }
}
// @rdata 0x820367a0..0x820397bc
static const real_vector3d players_spawn_random_directions[1026] = {
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -1.0f },
    { 0.0665189996f, 0.0f, 0.997784972f },
    { 0.141421005f, 0.0f, 0.989950001f },
    { 0.224859998f, 0.0f, 0.974390984f },
    { 0.316228002f, 0.0f, 0.948683023f },
    { 0.413803011f, 0.0f, 0.910365999f },
    { 0.514496028f, 0.0f, 0.857492983f },
    { 0.613941014f, 0.0f, 0.789352f },
    { 0.707107008f, 0.0f, 0.707107008f },
    { 0.789352f, 0.0f, 0.613941014f },
    { 0.857492983f, 0.0f, 0.514496028f },
    { 0.910365999f, 0.0f, 0.413803011f },
    { 0.948683023f, 0.0f, 0.316228002f },
    { 0.974390984f, 0.0f, 0.224859998f },
    { 0.989950001f, 0.0f, 0.141421005f },
    { 0.997784972f, 0.0f, 0.0665189996f },
    { 0.0f, 0.0665189996f, 0.997784972f },
    { 0.0f, 0.141421005f, 0.989950001f },
    { 0.0f, 0.224859998f, 0.974390984f },
    { 0.0f, 0.316228002f, 0.948683023f },
    { 0.0f, 0.413803011f, 0.910365999f },
    { 0.0f, 0.514496028f, 0.857492983f },
    { 0.0f, 0.613941014f, 0.789352f },
    { 0.0f, 0.707107008f, 0.707107008f },
    { 0.0f, 0.789352f, 0.613941014f },
    { 0.0f, 0.857492983f, 0.514496028f },
    { 0.0f, 0.910365999f, 0.413803011f },
    { 0.0f, 0.948683023f, 0.316228002f },
    { 0.0f, 0.974390984f, 0.224859998f },
    { 0.0f, 0.989950001f, 0.141421005f },
    { 0.0f, 0.997784972f, 0.0665189996f },
    { 0.0710669979f, 0.0710669979f, 0.994937003f },
    { 0.151620001f, 0.0758100003f, 0.985527992f },
    { 0.0758100003f, 0.151620001f, 0.985527992f },
    { 0.241747007f, 0.0805820003f, 0.966987014f },
    { 0.162221f, 0.162221f, 0.973327994f },
    { 0.0805820003f, 0.241747007f, 0.966987014f },
    { 0.340503007f, 0.0851259977f, 0.936381996f },
    { 0.259160995f, 0.172774002f, 0.950254977f },
    { 0.172774002f, 0.259160995f, 0.950254977f },
    { 0.0851259977f, 0.340503007f, 0.936381996f },
    { 0.445434988f, 0.089087002f, 0.890870988f },
    { 0.365148008f, 0.182574004f, 0.912871003f },
    { 0.276172012f, 0.276172012f, 0.920575023f },
    { 0.182574004f, 0.365148008f, 0.912871003f },
    { 0.089087002f, 0.445434988f, 0.890870988f },
    { 0.552344978f, 0.0920569971f, 0.82851702f },
    { 0.476731002f, 0.190693006f, 0.858115971f },
    { 0.388514012f, 0.291386008f, 0.874157012f },
    { 0.291386008f, 0.388514012f, 0.874157012f },
    { 0.190691993f, 0.476731002f, 0.858115971f },
    { 0.0920569971f, 0.552344978f, 0.82851702f },
    { 0.655610025f, 0.0936589986f, 0.749269009f },
    { 0.588347971f, 0.196116f, 0.784465015f },
    { 0.505075991f, 0.303045988f, 0.808121979f },
    { 0.408248007f, 0.408248007f, 0.816497028f },
    { 0.303045988f, 0.505075991f, 0.808121979f },
    { 0.196116f, 0.588347971f, 0.784465015f },
    { 0.0936589986f, 0.655610025f, 0.749269009f },
    { 0.749269009f, 0.0936589986f, 0.655610025f },
    { 0.693103015f, 0.198029995f, 0.693103015f },
    { 0.618852973f, 0.30942601f, 0.721994996f },
    { 0.527046025f, 0.421636999f, 0.737864971f },
    { 0.421636999f, 0.527046025f, 0.737864971f },
    { 0.30942601f, 0.618852973f, 0.721994996f },
    { 0.198028997f, 0.693103015f, 0.693103015f },
    { 0.0936589986f, 0.749269009f, 0.655610025f },
    { 0.82851702f, 0.0920569971f, 0.552344978f },
    { 0.784465015f, 0.196116f, 0.588347971f },
    { 0.721994996f, 0.30942601f, 0.618852973f },
    { 0.639602005f, 0.426400989f, 0.639602005f },
    { 0.539164007f, 0.539164007f, 0.646996975f },
    { 0.426400989f, 0.639602005f, 0.639602005f },
    { 0.30942601f, 0.721994996f, 0.618852973f },
    { 0.196116f, 0.784465015f, 0.588347971f },
    { 0.0920569971f, 0.82851702f, 0.552344978f },
    { 0.890870988f, 0.089087002f, 0.445434988f },
    { 0.858115971f, 0.190693006f, 0.476731002f },
    { 0.808121979f, 0.303045988f, 0.505075991f },
    { 0.737864971f, 0.421636999f, 0.527046025f },
    { 0.646996975f, 0.539164007f, 0.539164007f },
    { 0.539164007f, 0.646996975f, 0.539164007f },
    { 0.421636999f, 0.737864971f, 0.527046025f },
    { 0.303045988f, 0.808121979f, 0.505075991f },
    { 0.190693006f, 0.858115971f, 0.476731002f },
    { 0.089087002f, 0.890870988f, 0.445434988f },
    { 0.936381996f, 0.0851259977f, 0.340503007f },
    { 0.912871003f, 0.182574004f, 0.365148008f },
    { 0.874157012f, 0.291386008f, 0.388514012f },
    { 0.816497028f, 0.408248007f, 0.408248007f },
    { 0.737864971f, 0.527046025f, 0.421636999f },
    { 0.639602005f, 0.639602005f, 0.426400989f },
    { 0.527046025f, 0.737864971f, 0.421636999f },
    { 0.408248007f, 0.816497028f, 0.408248007f },
    { 0.291386008f, 0.874157012f, 0.388514012f },
    { 0.182574004f, 0.912871003f, 0.365148008f },
    { 0.0851259977f, 0.936381996f, 0.340503007f },
    { 0.966988027f, 0.0805820003f, 0.241747007f },
    { 0.950254977f, 0.172774002f, 0.259160995f },
    { 0.920575023f, 0.276172012f, 0.276172012f },
    { 0.874157012f, 0.388514012f, 0.291386008f },
    { 0.808121979f, 0.505075991f, 0.303045988f },
    { 0.721994996f, 0.618852973f, 0.30942601f },
    { 0.618852973f, 0.721994996f, 0.30942601f },
    { 0.505075991f, 0.808121979f, 0.303045988f },
    { 0.388514012f, 0.874157012f, 0.291386008f },
    { 0.276172012f, 0.920575023f, 0.276172012f },
    { 0.172774002f, 0.950254977f, 0.259160995f },
    { 0.0805820003f, 0.966988027f, 0.241747007f },
    { 0.985526979f, 0.0758100003f, 0.151620001f },
    { 0.973329008f, 0.162221f, 0.162221f },
    { 0.950254977f, 0.259160995f, 0.172774002f },
    { 0.912871003f, 0.365148008f, 0.182574004f },
    { 0.858115971f, 0.476731002f, 0.190693006f },
    { 0.784465015f, 0.588347971f, 0.196116f },
    { 0.693103015f, 0.693103015f, 0.198029995f },
    { 0.588347971f, 0.784465015f, 0.196116f },
    { 0.476731002f, 0.858115971f, 0.190693006f },
    { 0.365148008f, 0.912871003f, 0.182574004f },
    { 0.259160995f, 0.950254977f, 0.172774002f },
    { 0.162221f, 0.973329008f, 0.162221f },
    { 0.0758100003f, 0.985526979f, 0.151620001f },
    { 0.994937003f, 0.0710669979f, 0.0710669979f },
    { 0.985526979f, 0.151620001f, 0.0758100003f },
    { 0.966988027f, 0.241747007f, 0.0805820003f },
    { 0.936381996f, 0.340503007f, 0.0851259977f },
    { 0.890870988f, 0.445434988f, 0.089087002f },
    { 0.82851702f, 0.552344978f, 0.0920569971f },
    { 0.749269009f, 0.655610025f, 0.0936589986f },
    { 0.655610025f, 0.749269009f, 0.0936589986f },
    { 0.552344978f, 0.82851702f, 0.0920569971f },
    { 0.445434988f, 0.890870988f, 0.089087002f },
    { 0.340503007f, 0.936381996f, 0.0851259977f },
    { 0.241747007f, 0.966988027f, 0.0805820003f },
    { 0.151620001f, 0.985526979f, 0.0758100003f },
    { 0.0710669979f, 0.994937003f, 0.0710669979f },
    { 0.0665189996f, 0.997784972f, 0.0f },
    { 0.141421005f, 0.989950001f, 0.0f },
    { 0.224859998f, 0.974390984f, 0.0f },
    { 0.316228002f, 0.948683023f, 0.0f },
    { 0.413803011f, 0.910365999f, 0.0f },
    { 0.514496028f, 0.857492983f, 0.0f },
    { 0.613941014f, 0.789352f, 0.0f },
    { 0.707107008f, 0.707107008f, 0.0f },
    { 0.789352f, 0.613941014f, 0.0f },
    { 0.857492983f, 0.514496028f, 0.0f },
    { 0.910365999f, 0.413803011f, 0.0f },
    { 0.948683023f, 0.316228002f, 0.0f },
    { 0.974390984f, 0.224859998f, 0.0f },
    { 0.989950001f, 0.141421005f, 0.0f },
    { 0.997784972f, 0.0665189996f, 0.0f },
    { 0.0f, -0.0665189996f, 0.997784972f },
    { 0.0f, -0.141421005f, 0.989950001f },
    { 0.0f, -0.224859998f, 0.974390984f },
    { 0.0f, -0.316228002f, 0.948683023f },
    { 0.0f, -0.413803011f, 0.910365999f },
    { 0.0f, -0.514496028f, 0.857492983f },
    { 0.0f, -0.613941014f, 0.789352f },
    { 0.0f, -0.707107008f, 0.707107008f },
    { 0.0f, -0.789352f, 0.613941014f },
    { 0.0f, -0.857492983f, 0.514496028f },
    { 0.0f, -0.910365999f, 0.413803011f },
    { 0.0f, -0.948683023f, 0.316228002f },
    { 0.0f, -0.974390984f, 0.224859998f },
    { 0.0f, -0.989950001f, 0.141421005f },
    { 0.0f, -0.997784972f, 0.0665189996f },
    { 0.0710669979f, -0.0710669979f, 0.994937003f },
    { 0.0758100003f, -0.151620001f, 0.985527992f },
    { 0.151620001f, -0.0758100003f, 0.985527992f },
    { 0.0805820003f, -0.241747007f, 0.966987014f },
    { 0.162221f, -0.162221f, 0.973327994f },
    { 0.241747007f, -0.0805820003f, 0.966987014f },
    { 0.0851259977f, -0.340503007f, 0.936381996f },
    { 0.172774002f, -0.259160995f, 0.950254977f },
    { 0.259160995f, -0.172774002f, 0.950254977f },
    { 0.340503007f, -0.0851259977f, 0.936381996f },
    { 0.089087002f, -0.445434988f, 0.890870988f },
    { 0.182574004f, -0.365148008f, 0.912871003f },
    { 0.276172012f, -0.276172012f, 0.920575023f },
    { 0.365148008f, -0.182574004f, 0.912871003f },
    { 0.445434988f, -0.089087002f, 0.890870988f },
    { 0.0920569971f, -0.552344978f, 0.82851702f },
    { 0.190693006f, -0.476731002f, 0.858115971f },
    { 0.291386008f, -0.388514012f, 0.874157012f },
    { 0.388514012f, -0.291386008f, 0.874157012f },
    { 0.476731002f, -0.190691993f, 0.858115971f },
    { 0.552344978f, -0.0920569971f, 0.82851702f },
    { 0.0936589986f, -0.655610025f, 0.749269009f },
    { 0.196116f, -0.588347971f, 0.784465015f },
    { 0.303045988f, -0.505075991f, 0.808121979f },
    { 0.408248007f, -0.408248007f, 0.816497028f },
    { 0.505075991f, -0.303045988f, 0.808121979f },
    { 0.588347971f, -0.196116f, 0.784465015f },
    { 0.655610025f, -0.0936589986f, 0.749269009f },
    { 0.0936589986f, -0.749269009f, 0.655610025f },
    { 0.198029995f, -0.693103015f, 0.693103015f },
    { 0.30942601f, -0.618852973f, 0.721994996f },
    { 0.421636999f, -0.527046025f, 0.737864971f },
    { 0.527046025f, -0.421636999f, 0.737864971f },
    { 0.618852973f, -0.30942601f, 0.721994996f },
    { 0.693103015f, -0.198028997f, 0.693103015f },
    { 0.749269009f, -0.0936589986f, 0.655610025f },
    { 0.0920569971f, -0.82851702f, 0.552344978f },
    { 0.196116f, -0.784465015f, 0.588347971f },
    { 0.30942601f, -0.721994996f, 0.618852973f },
    { 0.426400989f, -0.639602005f, 0.639602005f },
    { 0.539164007f, -0.539164007f, 0.646996975f },
    { 0.639602005f, -0.426400989f, 0.639602005f },
    { 0.721994996f, -0.30942601f, 0.618852973f },
    { 0.784465015f, -0.196116f, 0.588347971f },
    { 0.82851702f, -0.0920569971f, 0.552344978f },
    { 0.089087002f, -0.890870988f, 0.445434988f },
    { 0.190693006f, -0.858115971f, 0.476731002f },
    { 0.303045988f, -0.808121979f, 0.505075991f },
    { 0.421636999f, -0.737864971f, 0.527046025f },
    { 0.539164007f, -0.646996975f, 0.539164007f },
    { 0.646996975f, -0.539164007f, 0.539164007f },
    { 0.737864971f, -0.421636999f, 0.527046025f },
    { 0.808121979f, -0.303045988f, 0.505075991f },
    { 0.858115971f, -0.190693006f, 0.476731002f },
    { 0.890870988f, -0.089087002f, 0.445434988f },
    { 0.0851259977f, -0.936381996f, 0.340503007f },
    { 0.182574004f, -0.912871003f, 0.365148008f },
    { 0.291386008f, -0.874157012f, 0.388514012f },
    { 0.408248007f, -0.816497028f, 0.408248007f },
    { 0.527046025f, -0.737864971f, 0.421636999f },
    { 0.639602005f, -0.639602005f, 0.426400989f },
    { 0.737864971f, -0.527046025f, 0.421636999f },
    { 0.816497028f, -0.408248007f, 0.408248007f },
    { 0.874157012f, -0.291386008f, 0.388514012f },
    { 0.912871003f, -0.182574004f, 0.365148008f },
    { 0.936381996f, -0.0851259977f, 0.340503007f },
    { 0.0805820003f, -0.966988027f, 0.241747007f },
    { 0.172774002f, -0.950254977f, 0.259160995f },
    { 0.276172012f, -0.920575023f, 0.276172012f },
    { 0.388514012f, -0.874157012f, 0.291386008f },
    { 0.505075991f, -0.808121979f, 0.303045988f },
    { 0.618852973f, -0.721994996f, 0.30942601f },
    { 0.721994996f, -0.618852973f, 0.30942601f },
    { 0.808121979f, -0.505075991f, 0.303045988f },
    { 0.874157012f, -0.388514012f, 0.291386008f },
    { 0.920575023f, -0.276172012f, 0.276172012f },
    { 0.950254977f, -0.172774002f, 0.259160995f },
    { 0.966988027f, -0.0805820003f, 0.241747007f },
    { 0.0758100003f, -0.985526979f, 0.151620001f },
    { 0.162221f, -0.973329008f, 0.162221f },
    { 0.259160995f, -0.950254977f, 0.172774002f },
    { 0.365148008f, -0.912871003f, 0.182574004f },
    { 0.476731002f, -0.858115971f, 0.190693006f },
    { 0.588347971f, -0.784465015f, 0.196116f },
    { 0.693103015f, -0.693103015f, 0.198029995f },
    { 0.784465015f, -0.588347971f, 0.196116f },
    { 0.858115971f, -0.476731002f, 0.190693006f },
    { 0.912871003f, -0.365148008f, 0.182574004f },
    { 0.950254977f, -0.259160995f, 0.172774002f },
    { 0.973329008f, -0.162221f, 0.162221f },
    { 0.985526979f, -0.0758100003f, 0.151620001f },
    { 0.0710669979f, -0.994937003f, 0.0710669979f },
    { 0.151620001f, -0.985526979f, 0.0758100003f },
    { 0.241747007f, -0.966988027f, 0.0805820003f },
    { 0.340503007f, -0.936381996f, 0.0851259977f },
    { 0.445434988f, -0.890870988f, 0.089087002f },
    { 0.552344978f, -0.82851702f, 0.0920569971f },
    { 0.655610025f, -0.749269009f, 0.0936589986f },
    { 0.749269009f, -0.655610025f, 0.0936589986f },
    { 0.82851702f, -0.552344978f, 0.0920569971f },
    { 0.890870988f, -0.445434988f, 0.089087002f },
    { 0.936381996f, -0.340503007f, 0.0851259977f },
    { 0.966988027f, -0.241747007f, 0.0805820003f },
    { 0.985526979f, -0.151620001f, 0.0758100003f },
    { 0.994937003f, -0.0710669979f, 0.0710669979f },
    { 0.997784972f, -0.0665189996f, 0.0f },
    { 0.989950001f, -0.141421005f, 0.0f },
    { 0.974390984f, -0.224859998f, 0.0f },
    { 0.948683023f, -0.316228002f, 0.0f },
    { 0.910365999f, -0.413803011f, 0.0f },
    { 0.857492983f, -0.514496028f, 0.0f },
    { 0.789352f, -0.613941014f, 0.0f },
    { 0.707107008f, -0.707107008f, 0.0f },
    { 0.613941014f, -0.789352f, 0.0f },
    { 0.514496028f, -0.857492983f, 0.0f },
    { 0.413803011f, -0.910365999f, 0.0f },
    { 0.316228002f, -0.948683023f, 0.0f },
    { 0.224859998f, -0.974390984f, 0.0f },
    { 0.141421005f, -0.989950001f, 0.0f },
    { 0.0665189996f, -0.997784972f, 0.0f },
    { -0.0665189996f, 0.0f, 0.997784972f },
    { -0.141421005f, 0.0f, 0.989950001f },
    { -0.224859998f, 0.0f, 0.974390984f },
    { -0.316228002f, 0.0f, 0.948683023f },
    { -0.413803011f, 0.0f, 0.910365999f },
    { -0.514496028f, 0.0f, 0.857492983f },
    { -0.613941014f, 0.0f, 0.789352f },
    { -0.707107008f, 0.0f, 0.707107008f },
    { -0.789352f, 0.0f, 0.613941014f },
    { -0.857492983f, 0.0f, 0.514496028f },
    { -0.910365999f, 0.0f, 0.413803011f },
    { -0.948683023f, 0.0f, 0.316228002f },
    { -0.974390984f, 0.0f, 0.224859998f },
    { -0.989950001f, 0.0f, 0.141421005f },
    { -0.997784972f, 0.0f, 0.0665189996f },
    { -0.0710669979f, -0.0710669979f, 0.994937003f },
    { -0.151620001f, -0.0758100003f, 0.985527992f },
    { -0.0758100003f, -0.151620001f, 0.985527992f },
    { -0.241747007f, -0.0805820003f, 0.966987014f },
    { -0.162221f, -0.162221f, 0.973327994f },
    { -0.0805820003f, -0.241747007f, 0.966987014f },
    { -0.340503007f, -0.0851259977f, 0.936381996f },
    { -0.259160995f, -0.172774002f, 0.950254977f },
    { -0.172774002f, -0.259160995f, 0.950254977f },
    { -0.0851259977f, -0.340503007f, 0.936381996f },
    { -0.445434988f, -0.089087002f, 0.890870988f },
    { -0.365148008f, -0.182574004f, 0.912871003f },
    { -0.276172012f, -0.276172012f, 0.920575023f },
    { -0.182574004f, -0.365148008f, 0.912871003f },
    { -0.089087002f, -0.445434988f, 0.890870988f },
    { -0.552344978f, -0.0920569971f, 0.82851702f },
    { -0.476731002f, -0.190693006f, 0.858115971f },
    { -0.388514012f, -0.291386008f, 0.874157012f },
    { -0.291386008f, -0.388514012f, 0.874157012f },
    { -0.190691993f, -0.476731002f, 0.858115971f },
    { -0.0920569971f, -0.552344978f, 0.82851702f },
    { -0.655610025f, -0.0936589986f, 0.749269009f },
    { -0.588347971f, -0.196116f, 0.784465015f },
    { -0.505075991f, -0.303045988f, 0.808121979f },
    { -0.408248007f, -0.408248007f, 0.816497028f },
    { -0.303045988f, -0.505075991f, 0.808121979f },
    { -0.196116f, -0.588347971f, 0.784465015f },
    { -0.0936589986f, -0.655610025f, 0.749269009f },
    { -0.749269009f, -0.0936589986f, 0.655610025f },
    { -0.693103015f, -0.198029995f, 0.693103015f },
    { -0.618852973f, -0.30942601f, 0.721994996f },
    { -0.527046025f, -0.421636999f, 0.737864971f },
    { -0.421636999f, -0.527046025f, 0.737864971f },
    { -0.30942601f, -0.618852973f, 0.721994996f },
    { -0.198028997f, -0.693103015f, 0.693103015f },
    { -0.0936589986f, -0.749269009f, 0.655610025f },
    { -0.82851702f, -0.0920569971f, 0.552344978f },
    { -0.784465015f, -0.196116f, 0.588347971f },
    { -0.721994996f, -0.30942601f, 0.618852973f },
    { -0.639602005f, -0.426400989f, 0.639602005f },
    { -0.539164007f, -0.539164007f, 0.646996975f },
    { -0.426400989f, -0.639602005f, 0.639602005f },
    { -0.30942601f, -0.721994996f, 0.618852973f },
    { -0.196116f, -0.784465015f, 0.588347971f },
    { -0.0920569971f, -0.82851702f, 0.552344978f },
    { -0.890870988f, -0.089087002f, 0.445434988f },
    { -0.858115971f, -0.190693006f, 0.476731002f },
    { -0.808121979f, -0.303045988f, 0.505075991f },
    { -0.737864971f, -0.421636999f, 0.527046025f },
    { -0.646996975f, -0.539164007f, 0.539164007f },
    { -0.539164007f, -0.646996975f, 0.539164007f },
    { -0.421636999f, -0.737864971f, 0.527046025f },
    { -0.303045988f, -0.808121979f, 0.505075991f },
    { -0.190693006f, -0.858115971f, 0.476731002f },
    { -0.089087002f, -0.890870988f, 0.445434988f },
    { -0.936381996f, -0.0851259977f, 0.340503007f },
    { -0.912871003f, -0.182574004f, 0.365148008f },
    { -0.874157012f, -0.291386008f, 0.388514012f },
    { -0.816497028f, -0.408248007f, 0.408248007f },
    { -0.737864971f, -0.527046025f, 0.421636999f },
    { -0.639602005f, -0.639602005f, 0.426400989f },
    { -0.527046025f, -0.737864971f, 0.421636999f },
    { -0.408248007f, -0.816497028f, 0.408248007f },
    { -0.291386008f, -0.874157012f, 0.388514012f },
    { -0.182574004f, -0.912871003f, 0.365148008f },
    { -0.0851259977f, -0.936381996f, 0.340503007f },
    { -0.966988027f, -0.0805820003f, 0.241747007f },
    { -0.950254977f, -0.172774002f, 0.259160995f },
    { -0.920575023f, -0.276172012f, 0.276172012f },
    { -0.874157012f, -0.388514012f, 0.291386008f },
    { -0.808121979f, -0.505075991f, 0.303045988f },
    { -0.721994996f, -0.618852973f, 0.30942601f },
    { -0.618852973f, -0.721994996f, 0.30942601f },
    { -0.505075991f, -0.808121979f, 0.303045988f },
    { -0.388514012f, -0.874157012f, 0.291386008f },
    { -0.276172012f, -0.920575023f, 0.276172012f },
    { -0.172774002f, -0.950254977f, 0.259160995f },
    { -0.0805820003f, -0.966988027f, 0.241747007f },
    { -0.985526979f, -0.0758100003f, 0.151620001f },
    { -0.973329008f, -0.162221f, 0.162221f },
    { -0.950254977f, -0.259160995f, 0.172774002f },
    { -0.912871003f, -0.365148008f, 0.182574004f },
    { -0.858115971f, -0.476731002f, 0.190693006f },
    { -0.784465015f, -0.588347971f, 0.196116f },
    { -0.693103015f, -0.693103015f, 0.198029995f },
    { -0.588347971f, -0.784465015f, 0.196116f },
    { -0.476731002f, -0.858115971f, 0.190693006f },
    { -0.365148008f, -0.912871003f, 0.182574004f },
    { -0.259160995f, -0.950254977f, 0.172774002f },
    { -0.162221f, -0.973329008f, 0.162221f },
    { -0.0758100003f, -0.985526979f, 0.151620001f },
    { -0.994937003f, -0.0710669979f, 0.0710669979f },
    { -0.985526979f, -0.151620001f, 0.0758100003f },
    { -0.966988027f, -0.241747007f, 0.0805820003f },
    { -0.936381996f, -0.340503007f, 0.0851259977f },
    { -0.890870988f, -0.445434988f, 0.089087002f },
    { -0.82851702f, -0.552344978f, 0.0920569971f },
    { -0.749269009f, -0.655610025f, 0.0936589986f },
    { -0.655610025f, -0.749269009f, 0.0936589986f },
    { -0.552344978f, -0.82851702f, 0.0920569971f },
    { -0.445434988f, -0.890870988f, 0.089087002f },
    { -0.340503007f, -0.936381996f, 0.0851259977f },
    { -0.241747007f, -0.966988027f, 0.0805820003f },
    { -0.151620001f, -0.985526979f, 0.0758100003f },
    { -0.0710669979f, -0.994937003f, 0.0710669979f },
    { -0.0665189996f, -0.997784972f, 0.0f },
    { -0.141421005f, -0.989950001f, 0.0f },
    { -0.224859998f, -0.974390984f, 0.0f },
    { -0.316228002f, -0.948683023f, 0.0f },
    { -0.413803011f, -0.910365999f, 0.0f },
    { -0.514496028f, -0.857492983f, 0.0f },
    { -0.613941014f, -0.789352f, 0.0f },
    { -0.707107008f, -0.707107008f, 0.0f },
    { -0.789352f, -0.613941014f, 0.0f },
    { -0.857492983f, -0.514496028f, 0.0f },
    { -0.910365999f, -0.413803011f, 0.0f },
    { -0.948683023f, -0.316228002f, 0.0f },
    { -0.974390984f, -0.224859998f, 0.0f },
    { -0.989950001f, -0.141421005f, 0.0f },
    { -0.997784972f, -0.0665189996f, 0.0f },
    { -0.0710669979f, 0.0710669979f, 0.994937003f },
    { -0.0758100003f, 0.151620001f, 0.985527992f },
    { -0.151620001f, 0.0758100003f, 0.985527992f },
    { -0.0805820003f, 0.241747007f, 0.966987014f },
    { -0.162221f, 0.162221f, 0.973327994f },
    { -0.241747007f, 0.0805820003f, 0.966987014f },
    { -0.0851259977f, 0.340503007f, 0.936381996f },
    { -0.172774002f, 0.259160995f, 0.950254977f },
    { -0.259160995f, 0.172774002f, 0.950254977f },
    { -0.340503007f, 0.0851259977f, 0.936381996f },
    { -0.089087002f, 0.445434988f, 0.890870988f },
    { -0.182574004f, 0.365148008f, 0.912871003f },
    { -0.276172012f, 0.276172012f, 0.920575023f },
    { -0.365148008f, 0.182574004f, 0.912871003f },
    { -0.445434988f, 0.089087002f, 0.890870988f },
    { -0.0920569971f, 0.552344978f, 0.82851702f },
    { -0.190693006f, 0.476731002f, 0.858115971f },
    { -0.291386008f, 0.388514012f, 0.874157012f },
    { -0.388514012f, 0.291386008f, 0.874157012f },
    { -0.476731002f, 0.190691993f, 0.858115971f },
    { -0.552344978f, 0.0920569971f, 0.82851702f },
    { -0.0936589986f, 0.655610025f, 0.749269009f },
    { -0.196116f, 0.588347971f, 0.784465015f },
    { -0.303045988f, 0.505075991f, 0.808121979f },
    { -0.408248007f, 0.408248007f, 0.816497028f },
    { -0.505075991f, 0.303045988f, 0.808121979f },
    { -0.588347971f, 0.196116f, 0.784465015f },
    { -0.655610025f, 0.0936589986f, 0.749269009f },
    { -0.0936589986f, 0.749269009f, 0.655610025f },
    { -0.198029995f, 0.693103015f, 0.693103015f },
    { -0.30942601f, 0.618852973f, 0.721994996f },
    { -0.421636999f, 0.527046025f, 0.737864971f },
    { -0.527046025f, 0.421636999f, 0.737864971f },
    { -0.618852973f, 0.30942601f, 0.721994996f },
    { -0.693103015f, 0.198028997f, 0.693103015f },
    { -0.749269009f, 0.0936589986f, 0.655610025f },
    { -0.0920569971f, 0.82851702f, 0.552344978f },
    { -0.196116f, 0.784465015f, 0.588347971f },
    { -0.30942601f, 0.721994996f, 0.618852973f },
    { -0.426400989f, 0.639602005f, 0.639602005f },
    { -0.539164007f, 0.539164007f, 0.646996975f },
    { -0.639602005f, 0.426400989f, 0.639602005f },
    { -0.721994996f, 0.30942601f, 0.618852973f },
    { -0.784465015f, 0.196116f, 0.588347971f },
    { -0.82851702f, 0.0920569971f, 0.552344978f },
    { -0.089087002f, 0.890870988f, 0.445434988f },
    { -0.190693006f, 0.858115971f, 0.476731002f },
    { -0.303045988f, 0.808121979f, 0.505075991f },
    { -0.421636999f, 0.737864971f, 0.527046025f },
    { -0.539164007f, 0.646996975f, 0.539164007f },
    { -0.646996975f, 0.539164007f, 0.539164007f },
    { -0.737864971f, 0.421636999f, 0.527046025f },
    { -0.808121979f, 0.303045988f, 0.505075991f },
    { -0.858115971f, 0.190693006f, 0.476731002f },
    { -0.890870988f, 0.089087002f, 0.445434988f },
    { -0.0851259977f, 0.936381996f, 0.340503007f },
    { -0.182574004f, 0.912871003f, 0.365148008f },
    { -0.291386008f, 0.874157012f, 0.388514012f },
    { -0.408248007f, 0.816497028f, 0.408248007f },
    { -0.527046025f, 0.737864971f, 0.421636999f },
    { -0.639602005f, 0.639602005f, 0.426400989f },
    { -0.737864971f, 0.527046025f, 0.421636999f },
    { -0.816497028f, 0.408248007f, 0.408248007f },
    { -0.874157012f, 0.291386008f, 0.388514012f },
    { -0.912871003f, 0.182574004f, 0.365148008f },
    { -0.936381996f, 0.0851259977f, 0.340503007f },
    { -0.0805820003f, 0.966988027f, 0.241747007f },
    { -0.172774002f, 0.950254977f, 0.259160995f },
    { -0.276172012f, 0.920575023f, 0.276172012f },
    { -0.388514012f, 0.874157012f, 0.291386008f },
    { -0.505075991f, 0.808121979f, 0.303045988f },
    { -0.618852973f, 0.721994996f, 0.30942601f },
    { -0.721994996f, 0.618852973f, 0.30942601f },
    { -0.808121979f, 0.505075991f, 0.303045988f },
    { -0.874157012f, 0.388514012f, 0.291386008f },
    { -0.920575023f, 0.276172012f, 0.276172012f },
    { -0.950254977f, 0.172774002f, 0.259160995f },
    { -0.966988027f, 0.0805820003f, 0.241747007f },
    { -0.0758100003f, 0.985526979f, 0.151620001f },
    { -0.162221f, 0.973329008f, 0.162221f },
    { -0.259160995f, 0.950254977f, 0.172774002f },
    { -0.365148008f, 0.912871003f, 0.182574004f },
    { -0.476731002f, 0.858115971f, 0.190693006f },
    { -0.588347971f, 0.784465015f, 0.196116f },
    { -0.693103015f, 0.693103015f, 0.198029995f },
    { -0.784465015f, 0.588347971f, 0.196116f },
    { -0.858115971f, 0.476731002f, 0.190693006f },
    { -0.912871003f, 0.365148008f, 0.182574004f },
    { -0.950254977f, 0.259160995f, 0.172774002f },
    { -0.973329008f, 0.162221f, 0.162221f },
    { -0.985526979f, 0.0758100003f, 0.151620001f },
    { -0.0710669979f, 0.994937003f, 0.0710669979f },
    { -0.151620001f, 0.985526979f, 0.0758100003f },
    { -0.241747007f, 0.966988027f, 0.0805820003f },
    { -0.340503007f, 0.936381996f, 0.0851259977f },
    { -0.445434988f, 0.890870988f, 0.089087002f },
    { -0.552344978f, 0.82851702f, 0.0920569971f },
    { -0.655610025f, 0.749269009f, 0.0936589986f },
    { -0.749269009f, 0.655610025f, 0.0936589986f },
    { -0.82851702f, 0.552344978f, 0.0920569971f },
    { -0.890870988f, 0.445434988f, 0.089087002f },
    { -0.936381996f, 0.340503007f, 0.0851259977f },
    { -0.966988027f, 0.241747007f, 0.0805820003f },
    { -0.985526979f, 0.151620001f, 0.0758100003f },
    { -0.994937003f, 0.0710669979f, 0.0710669979f },
    { -0.0665189996f, 0.997784972f, 0.0f },
    { -0.141421005f, 0.989950001f, 0.0f },
    { -0.224859998f, 0.974390984f, 0.0f },
    { -0.316228002f, 0.948683023f, 0.0f },
    { -0.413803011f, 0.910365999f, 0.0f },
    { -0.514496028f, 0.857492983f, 0.0f },
    { -0.613941014f, 0.789352f, 0.0f },
    { -0.707107008f, 0.707107008f, 0.0f },
    { -0.789352f, 0.613941014f, 0.0f },
    { -0.857492983f, 0.514496028f, 0.0f },
    { -0.910365999f, 0.413803011f, 0.0f },
    { -0.948683023f, 0.316228002f, 0.0f },
    { -0.974390984f, 0.224859998f, 0.0f },
    { -0.989950001f, 0.141421005f, 0.0f },
    { -0.997784972f, 0.0665189996f, 0.0f },
    { -0.997784972f, 0.0f, -0.0665189996f },
    { -0.989950001f, 0.0f, -0.141421005f },
    { -0.974390984f, 0.0f, -0.224859998f },
    { -0.948683023f, 0.0f, -0.316228002f },
    { -0.910365999f, 0.0f, -0.413803011f },
    { -0.857492983f, 0.0f, -0.514496028f },
    { -0.789352f, 0.0f, -0.613941014f },
    { -0.707107008f, 0.0f, -0.707107008f },
    { -0.613941014f, 0.0f, -0.789352f },
    { -0.514496028f, 0.0f, -0.857492983f },
    { -0.413803011f, 0.0f, -0.910365999f },
    { -0.316228002f, 0.0f, -0.948683023f },
    { -0.224859998f, 0.0f, -0.974390984f },
    { -0.141421005f, 0.0f, -0.989950001f },
    { -0.0665189996f, 0.0f, -0.997784972f },
    { 0.0f, 0.997784972f, -0.0665189996f },
    { 0.0f, 0.989950001f, -0.141421005f },
    { 0.0f, 0.974390984f, -0.224859998f },
    { 0.0f, 0.948683023f, -0.316228002f },
    { 0.0f, 0.910365999f, -0.413803011f },
    { 0.0f, 0.857492983f, -0.514496028f },
    { 0.0f, 0.789352f, -0.613941014f },
    { 0.0f, 0.707107008f, -0.707107008f },
    { 0.0f, 0.613941014f, -0.789352f },
    { 0.0f, 0.514496028f, -0.857492983f },
    { 0.0f, 0.413803011f, -0.910365999f },
    { 0.0f, 0.316228002f, -0.948683023f },
    { 0.0f, 0.224859998f, -0.974390984f },
    { 0.0f, 0.141421005f, -0.989950001f },
    { 0.0f, 0.0665189996f, -0.997784972f },
    { -0.0710669979f, 0.0710669979f, -0.994937003f },
    { -0.151620001f, 0.0758100003f, -0.985527992f },
    { -0.0758100003f, 0.151620001f, -0.985527992f },
    { -0.241747007f, 0.0805820003f, -0.966987014f },
    { -0.162221f, 0.162221f, -0.973327994f },
    { -0.0805820003f, 0.241747007f, -0.966987014f },
    { -0.340503007f, 0.0851259977f, -0.936381996f },
    { -0.259160995f, 0.172774002f, -0.950254977f },
    { -0.172774002f, 0.259160995f, -0.950254977f },
    { -0.0851259977f, 0.340503007f, -0.936381996f },
    { -0.445434988f, 0.089087002f, -0.890870988f },
    { -0.365148008f, 0.182574004f, -0.912871003f },
    { -0.276172012f, 0.276172012f, -0.920575023f },
    { -0.182574004f, 0.365148008f, -0.912871003f },
    { -0.089087002f, 0.445434988f, -0.890870988f },
    { -0.552344978f, 0.0920569971f, -0.82851702f },
    { -0.476731002f, 0.190693006f, -0.858115971f },
    { -0.388514012f, 0.291386008f, -0.874157012f },
    { -0.291386008f, 0.388514012f, -0.874157012f },
    { -0.190691993f, 0.476731002f, -0.858115971f },
    { -0.0920569971f, 0.552344978f, -0.82851702f },
    { -0.655610025f, 0.0936589986f, -0.749269009f },
    { -0.588347971f, 0.196116f, -0.784465015f },
    { -0.505075991f, 0.303045988f, -0.808121979f },
    { -0.408248007f, 0.408248007f, -0.816497028f },
    { -0.303045988f, 0.505075991f, -0.808121979f },
    { -0.196116f, 0.588347971f, -0.784465015f },
    { -0.0936589986f, 0.655610025f, -0.749269009f },
    { -0.749269009f, 0.0936589986f, -0.655610025f },
    { -0.693103015f, 0.198029995f, -0.693103015f },
    { -0.618852973f, 0.30942601f, -0.721994996f },
    { -0.527046025f, 0.421636999f, -0.737864971f },
    { -0.421636999f, 0.527046025f, -0.737864971f },
    { -0.30942601f, 0.618852973f, -0.721994996f },
    { -0.198028997f, 0.693103015f, -0.693103015f },
    { -0.0936589986f, 0.749269009f, -0.655610025f },
    { -0.82851702f, 0.0920569971f, -0.552344978f },
    { -0.784465015f, 0.196116f, -0.588347971f },
    { -0.721994996f, 0.30942601f, -0.618852973f },
    { -0.639602005f, 0.426400989f, -0.639602005f },
    { -0.539164007f, 0.539164007f, -0.646996975f },
    { -0.426400989f, 0.639602005f, -0.639602005f },
    { -0.30942601f, 0.721994996f, -0.618852973f },
    { -0.196116f, 0.784465015f, -0.588347971f },
    { -0.0920569971f, 0.82851702f, -0.552344978f },
    { -0.890870988f, 0.089087002f, -0.445434988f },
    { -0.858115971f, 0.190693006f, -0.476731002f },
    { -0.808121979f, 0.303045988f, -0.505075991f },
    { -0.737864971f, 0.421636999f, -0.527046025f },
    { -0.646996975f, 0.539164007f, -0.539164007f },
    { -0.539164007f, 0.646996975f, -0.539164007f },
    { -0.421636999f, 0.737864971f, -0.527046025f },
    { -0.303045988f, 0.808121979f, -0.505075991f },
    { -0.190693006f, 0.858115971f, -0.476731002f },
    { -0.089087002f, 0.890870988f, -0.445434988f },
    { -0.936381996f, 0.0851259977f, -0.340503007f },
    { -0.912871003f, 0.182574004f, -0.365148008f },
    { -0.874157012f, 0.291386008f, -0.388514012f },
    { -0.816497028f, 0.408248007f, -0.408248007f },
    { -0.737864971f, 0.527046025f, -0.421636999f },
    { -0.639602005f, 0.639602005f, -0.426400989f },
    { -0.527046025f, 0.737864971f, -0.421636999f },
    { -0.408248007f, 0.816497028f, -0.408248007f },
    { -0.291386008f, 0.874157012f, -0.388514012f },
    { -0.182574004f, 0.912871003f, -0.365148008f },
    { -0.0851259977f, 0.936381996f, -0.340503007f },
    { -0.966988027f, 0.0805820003f, -0.241747007f },
    { -0.950254977f, 0.172774002f, -0.259160995f },
    { -0.920575023f, 0.276172012f, -0.276172012f },
    { -0.874157012f, 0.388514012f, -0.291386008f },
    { -0.808121979f, 0.505075991f, -0.303045988f },
    { -0.721994996f, 0.618852973f, -0.30942601f },
    { -0.618852973f, 0.721994996f, -0.30942601f },
    { -0.505075991f, 0.808121979f, -0.303045988f },
    { -0.388514012f, 0.874157012f, -0.291386008f },
    { -0.276172012f, 0.920575023f, -0.276172012f },
    { -0.172774002f, 0.950254977f, -0.259160995f },
    { -0.0805820003f, 0.966988027f, -0.241747007f },
    { -0.985526979f, 0.0758100003f, -0.151620001f },
    { -0.973329008f, 0.162221f, -0.162221f },
    { -0.950254977f, 0.259160995f, -0.172774002f },
    { -0.912871003f, 0.365148008f, -0.182574004f },
    { -0.858115971f, 0.476731002f, -0.190693006f },
    { -0.784465015f, 0.588347971f, -0.196116f },
    { -0.693103015f, 0.693103015f, -0.198029995f },
    { -0.588347971f, 0.784465015f, -0.196116f },
    { -0.476731002f, 0.858115971f, -0.190693006f },
    { -0.365148008f, 0.912871003f, -0.182574004f },
    { -0.259160995f, 0.950254977f, -0.172774002f },
    { -0.162221f, 0.973329008f, -0.162221f },
    { -0.0758100003f, 0.985526979f, -0.151620001f },
    { -0.994937003f, 0.0710669979f, -0.0710669979f },
    { -0.985526979f, 0.151620001f, -0.0758100003f },
    { -0.966988027f, 0.241747007f, -0.0805820003f },
    { -0.936381996f, 0.340503007f, -0.0851259977f },
    { -0.890870988f, 0.445434988f, -0.089087002f },
    { -0.82851702f, 0.552344978f, -0.0920569971f },
    { -0.749269009f, 0.655610025f, -0.0936589986f },
    { -0.655610025f, 0.749269009f, -0.0936589986f },
    { -0.552344978f, 0.82851702f, -0.0920569971f },
    { -0.445434988f, 0.890870988f, -0.089087002f },
    { -0.340503007f, 0.936381996f, -0.0851259977f },
    { -0.241747007f, 0.966988027f, -0.0805820003f },
    { -0.151620001f, 0.985526979f, -0.0758100003f },
    { -0.0710669979f, 0.994937003f, -0.0710669979f },
    { 0.0f, -0.997784972f, -0.0665189996f },
    { 0.0f, -0.989950001f, -0.141421005f },
    { 0.0f, -0.974390984f, -0.224859998f },
    { 0.0f, -0.948683023f, -0.316228002f },
    { 0.0f, -0.910365999f, -0.413803011f },
    { 0.0f, -0.857492983f, -0.514496028f },
    { 0.0f, -0.789352f, -0.613941014f },
    { 0.0f, -0.707107008f, -0.707107008f },
    { 0.0f, -0.613941014f, -0.789352f },
    { 0.0f, -0.514496028f, -0.857492983f },
    { 0.0f, -0.413803011f, -0.910365999f },
    { 0.0f, -0.316228002f, -0.948683023f },
    { 0.0f, -0.224859998f, -0.974390984f },
    { 0.0f, -0.141421005f, -0.989950001f },
    { 0.0f, -0.0665189996f, -0.997784972f },
    { -0.0710669979f, -0.0710669979f, -0.994937003f },
    { -0.0758100003f, -0.151620001f, -0.985527992f },
    { -0.151620001f, -0.0758100003f, -0.985527992f },
    { -0.0805820003f, -0.241747007f, -0.966987014f },
    { -0.162221f, -0.162221f, -0.973327994f },
    { -0.241747007f, -0.0805820003f, -0.966987014f },
    { -0.0851259977f, -0.340503007f, -0.936381996f },
    { -0.172774002f, -0.259160995f, -0.950254977f },
    { -0.259160995f, -0.172774002f, -0.950254977f },
    { -0.340503007f, -0.0851259977f, -0.936381996f },
    { -0.089087002f, -0.445434988f, -0.890870988f },
    { -0.182574004f, -0.365148008f, -0.912871003f },
    { -0.276172012f, -0.276172012f, -0.920575023f },
    { -0.365148008f, -0.182574004f, -0.912871003f },
    { -0.445434988f, -0.089087002f, -0.890870988f },
    { -0.0920569971f, -0.552344978f, -0.82851702f },
    { -0.190693006f, -0.476731002f, -0.858115971f },
    { -0.291386008f, -0.388514012f, -0.874157012f },
    { -0.388514012f, -0.291386008f, -0.874157012f },
    { -0.476731002f, -0.190691993f, -0.858115971f },
    { -0.552344978f, -0.0920569971f, -0.82851702f },
    { -0.0936589986f, -0.655610025f, -0.749269009f },
    { -0.196116f, -0.588347971f, -0.784465015f },
    { -0.303045988f, -0.505075991f, -0.808121979f },
    { -0.408248007f, -0.408248007f, -0.816497028f },
    { -0.505075991f, -0.303045988f, -0.808121979f },
    { -0.588347971f, -0.196116f, -0.784465015f },
    { -0.655610025f, -0.0936589986f, -0.749269009f },
    { -0.0936589986f, -0.749269009f, -0.655610025f },
    { -0.198029995f, -0.693103015f, -0.693103015f },
    { -0.30942601f, -0.618852973f, -0.721994996f },
    { -0.421636999f, -0.527046025f, -0.737864971f },
    { -0.527046025f, -0.421636999f, -0.737864971f },
    { -0.618852973f, -0.30942601f, -0.721994996f },
    { -0.693103015f, -0.198028997f, -0.693103015f },
    { -0.749269009f, -0.0936589986f, -0.655610025f },
    { -0.0920569971f, -0.82851702f, -0.552344978f },
    { -0.196116f, -0.784465015f, -0.588347971f },
    { -0.30942601f, -0.721994996f, -0.618852973f },
    { -0.426400989f, -0.639602005f, -0.639602005f },
    { -0.539164007f, -0.539164007f, -0.646996975f },
    { -0.639602005f, -0.426400989f, -0.639602005f },
    { -0.721994996f, -0.30942601f, -0.618852973f },
    { -0.784465015f, -0.196116f, -0.588347971f },
    { -0.82851702f, -0.0920569971f, -0.552344978f },
    { -0.089087002f, -0.890870988f, -0.445434988f },
    { -0.190693006f, -0.858115971f, -0.476731002f },
    { -0.303045988f, -0.808121979f, -0.505075991f },
    { -0.421636999f, -0.737864971f, -0.527046025f },
    { -0.539164007f, -0.646996975f, -0.539164007f },
    { -0.646996975f, -0.539164007f, -0.539164007f },
    { -0.737864971f, -0.421636999f, -0.527046025f },
    { -0.808121979f, -0.303045988f, -0.505075991f },
    { -0.858115971f, -0.190693006f, -0.476731002f },
    { -0.890870988f, -0.089087002f, -0.445434988f },
    { -0.0851259977f, -0.936381996f, -0.340503007f },
    { -0.182574004f, -0.912871003f, -0.365148008f },
    { -0.291386008f, -0.874157012f, -0.388514012f },
    { -0.408248007f, -0.816497028f, -0.408248007f },
    { -0.527046025f, -0.737864971f, -0.421636999f },
    { -0.639602005f, -0.639602005f, -0.426400989f },
    { -0.737864971f, -0.527046025f, -0.421636999f },
    { -0.816497028f, -0.408248007f, -0.408248007f },
    { -0.874157012f, -0.291386008f, -0.388514012f },
    { -0.912871003f, -0.182574004f, -0.365148008f },
    { -0.936381996f, -0.0851259977f, -0.340503007f },
    { -0.0805820003f, -0.966988027f, -0.241747007f },
    { -0.172774002f, -0.950254977f, -0.259160995f },
    { -0.276172012f, -0.920575023f, -0.276172012f },
    { -0.388514012f, -0.874157012f, -0.291386008f },
    { -0.505075991f, -0.808121979f, -0.303045988f },
    { -0.618852973f, -0.721994996f, -0.30942601f },
    { -0.721994996f, -0.618852973f, -0.30942601f },
    { -0.808121979f, -0.505075991f, -0.303045988f },
    { -0.874157012f, -0.388514012f, -0.291386008f },
    { -0.920575023f, -0.276172012f, -0.276172012f },
    { -0.950254977f, -0.172774002f, -0.259160995f },
    { -0.966988027f, -0.0805820003f, -0.241747007f },
    { -0.0758100003f, -0.985526979f, -0.151620001f },
    { -0.162221f, -0.973329008f, -0.162221f },
    { -0.259160995f, -0.950254977f, -0.172774002f },
    { -0.365148008f, -0.912871003f, -0.182574004f },
    { -0.476731002f, -0.858115971f, -0.190693006f },
    { -0.588347971f, -0.784465015f, -0.196116f },
    { -0.693103015f, -0.693103015f, -0.198029995f },
    { -0.784465015f, -0.588347971f, -0.196116f },
    { -0.858115971f, -0.476731002f, -0.190693006f },
    { -0.912871003f, -0.365148008f, -0.182574004f },
    { -0.950254977f, -0.259160995f, -0.172774002f },
    { -0.973329008f, -0.162221f, -0.162221f },
    { -0.985526979f, -0.0758100003f, -0.151620001f },
    { -0.0710669979f, -0.994937003f, -0.0710669979f },
    { -0.151620001f, -0.985526979f, -0.0758100003f },
    { -0.241747007f, -0.966988027f, -0.0805820003f },
    { -0.340503007f, -0.936381996f, -0.0851259977f },
    { -0.445434988f, -0.890870988f, -0.089087002f },
    { -0.552344978f, -0.82851702f, -0.0920569971f },
    { -0.655610025f, -0.749269009f, -0.0936589986f },
    { -0.749269009f, -0.655610025f, -0.0936589986f },
    { -0.82851702f, -0.552344978f, -0.0920569971f },
    { -0.890870988f, -0.445434988f, -0.089087002f },
    { -0.936381996f, -0.340503007f, -0.0851259977f },
    { -0.966988027f, -0.241747007f, -0.0805820003f },
    { -0.985526979f, -0.151620001f, -0.0758100003f },
    { -0.994937003f, -0.0710669979f, -0.0710669979f },
    { 0.997784972f, 0.0f, -0.0665189996f },
    { 0.989950001f, 0.0f, -0.141421005f },
    { 0.974390984f, 0.0f, -0.224859998f },
    { 0.948683023f, 0.0f, -0.316228002f },
    { 0.910365999f, 0.0f, -0.413803011f },
    { 0.857492983f, 0.0f, -0.514496028f },
    { 0.789352f, 0.0f, -0.613941014f },
    { 0.707107008f, 0.0f, -0.707107008f },
    { 0.613941014f, 0.0f, -0.789352f },
    { 0.514496028f, 0.0f, -0.857492983f },
    { 0.413803011f, 0.0f, -0.910365999f },
    { 0.316228002f, 0.0f, -0.948683023f },
    { 0.224859998f, 0.0f, -0.974390984f },
    { 0.141421005f, 0.0f, -0.989950001f },
    { 0.0665189996f, 0.0f, -0.997784972f },
    { 0.0710669979f, -0.0710669979f, -0.994937003f },
    { 0.151620001f, -0.0758100003f, -0.985527992f },
    { 0.0758100003f, -0.151620001f, -0.985527992f },
    { 0.241747007f, -0.0805820003f, -0.966987014f },
    { 0.162221f, -0.162221f, -0.973327994f },
    { 0.0805820003f, -0.241747007f, -0.966987014f },
    { 0.340503007f, -0.0851259977f, -0.936381996f },
    { 0.259160995f, -0.172774002f, -0.950254977f },
    { 0.172774002f, -0.259160995f, -0.950254977f },
    { 0.0851259977f, -0.340503007f, -0.936381996f },
    { 0.445434988f, -0.089087002f, -0.890870988f },
    { 0.365148008f, -0.182574004f, -0.912871003f },
    { 0.276172012f, -0.276172012f, -0.920575023f },
    { 0.182574004f, -0.365148008f, -0.912871003f },
    { 0.089087002f, -0.445434988f, -0.890870988f },
    { 0.552344978f, -0.0920569971f, -0.82851702f },
    { 0.476731002f, -0.190693006f, -0.858115971f },
    { 0.388514012f, -0.291386008f, -0.874157012f },
    { 0.291386008f, -0.388514012f, -0.874157012f },
    { 0.190691993f, -0.476731002f, -0.858115971f },
    { 0.0920569971f, -0.552344978f, -0.82851702f },
    { 0.655610025f, -0.0936589986f, -0.749269009f },
    { 0.588347971f, -0.196116f, -0.784465015f },
    { 0.505075991f, -0.303045988f, -0.808121979f },
    { 0.408248007f, -0.408248007f, -0.816497028f },
    { 0.303045988f, -0.505075991f, -0.808121979f },
    { 0.196116f, -0.588347971f, -0.784465015f },
    { 0.0936589986f, -0.655610025f, -0.749269009f },
    { 0.749269009f, -0.0936589986f, -0.655610025f },
    { 0.693103015f, -0.198029995f, -0.693103015f },
    { 0.618852973f, -0.30942601f, -0.721994996f },
    { 0.527046025f, -0.421636999f, -0.737864971f },
    { 0.421636999f, -0.527046025f, -0.737864971f },
    { 0.30942601f, -0.618852973f, -0.721994996f },
    { 0.198028997f, -0.693103015f, -0.693103015f },
    { 0.0936589986f, -0.749269009f, -0.655610025f },
    { 0.82851702f, -0.0920569971f, -0.552344978f },
    { 0.784465015f, -0.196116f, -0.588347971f },
    { 0.721994996f, -0.30942601f, -0.618852973f },
    { 0.639602005f, -0.426400989f, -0.639602005f },
    { 0.539164007f, -0.539164007f, -0.646996975f },
    { 0.426400989f, -0.639602005f, -0.639602005f },
    { 0.30942601f, -0.721994996f, -0.618852973f },
    { 0.196116f, -0.784465015f, -0.588347971f },
    { 0.0920569971f, -0.82851702f, -0.552344978f },
    { 0.890870988f, -0.089087002f, -0.445434988f },
    { 0.858115971f, -0.190693006f, -0.476731002f },
    { 0.808121979f, -0.303045988f, -0.505075991f },
    { 0.737864971f, -0.421636999f, -0.527046025f },
    { 0.646996975f, -0.539164007f, -0.539164007f },
    { 0.539164007f, -0.646996975f, -0.539164007f },
    { 0.421636999f, -0.737864971f, -0.527046025f },
    { 0.303045988f, -0.808121979f, -0.505075991f },
    { 0.190693006f, -0.858115971f, -0.476731002f },
    { 0.089087002f, -0.890870988f, -0.445434988f },
    { 0.936381996f, -0.0851259977f, -0.340503007f },
    { 0.912871003f, -0.182574004f, -0.365148008f },
    { 0.874157012f, -0.291386008f, -0.388514012f },
    { 0.816497028f, -0.408248007f, -0.408248007f },
    { 0.737864971f, -0.527046025f, -0.421636999f },
    { 0.639602005f, -0.639602005f, -0.426400989f },
    { 0.527046025f, -0.737864971f, -0.421636999f },
    { 0.408248007f, -0.816497028f, -0.408248007f },
    { 0.291386008f, -0.874157012f, -0.388514012f },
    { 0.182574004f, -0.912871003f, -0.365148008f },
    { 0.0851259977f, -0.936381996f, -0.340503007f },
    { 0.966988027f, -0.0805820003f, -0.241747007f },
    { 0.950254977f, -0.172774002f, -0.259160995f },
    { 0.920575023f, -0.276172012f, -0.276172012f },
    { 0.874157012f, -0.388514012f, -0.291386008f },
    { 0.808121979f, -0.505075991f, -0.303045988f },
    { 0.721994996f, -0.618852973f, -0.30942601f },
    { 0.618852973f, -0.721994996f, -0.30942601f },
    { 0.505075991f, -0.808121979f, -0.303045988f },
    { 0.388514012f, -0.874157012f, -0.291386008f },
    { 0.276172012f, -0.920575023f, -0.276172012f },
    { 0.172774002f, -0.950254977f, -0.259160995f },
    { 0.0805820003f, -0.966988027f, -0.241747007f },
    { 0.985526979f, -0.0758100003f, -0.151620001f },
    { 0.973329008f, -0.162221f, -0.162221f },
    { 0.950254977f, -0.259160995f, -0.172774002f },
    { 0.912871003f, -0.365148008f, -0.182574004f },
    { 0.858115971f, -0.476731002f, -0.190693006f },
    { 0.784465015f, -0.588347971f, -0.196116f },
    { 0.693103015f, -0.693103015f, -0.198029995f },
    { 0.588347971f, -0.784465015f, -0.196116f },
    { 0.476731002f, -0.858115971f, -0.190693006f },
    { 0.365148008f, -0.912871003f, -0.182574004f },
    { 0.259160995f, -0.950254977f, -0.172774002f },
    { 0.162221f, -0.973329008f, -0.162221f },
    { 0.0758100003f, -0.985526979f, -0.151620001f },
    { 0.994937003f, -0.0710669979f, -0.0710669979f },
    { 0.985526979f, -0.151620001f, -0.0758100003f },
    { 0.966988027f, -0.241747007f, -0.0805820003f },
    { 0.936381996f, -0.340503007f, -0.0851259977f },
    { 0.890870988f, -0.445434988f, -0.089087002f },
    { 0.82851702f, -0.552344978f, -0.0920569971f },
    { 0.749269009f, -0.655610025f, -0.0936589986f },
    { 0.655610025f, -0.749269009f, -0.0936589986f },
    { 0.552344978f, -0.82851702f, -0.0920569971f },
    { 0.445434988f, -0.890870988f, -0.089087002f },
    { 0.340503007f, -0.936381996f, -0.0851259977f },
    { 0.241747007f, -0.966988027f, -0.0805820003f },
    { 0.151620001f, -0.985526979f, -0.0758100003f },
    { 0.0710669979f, -0.994937003f, -0.0710669979f },
    { 0.0710669979f, 0.0710669979f, -0.994937003f },
    { 0.0758100003f, 0.151620001f, -0.985527992f },
    { 0.151620001f, 0.0758100003f, -0.985527992f },
    { 0.0805820003f, 0.241747007f, -0.966987014f },
    { 0.162221f, 0.162221f, -0.973327994f },
    { 0.241747007f, 0.0805820003f, -0.966987014f },
    { 0.0851259977f, 0.340503007f, -0.936381996f },
    { 0.172774002f, 0.259160995f, -0.950254977f },
    { 0.259160995f, 0.172774002f, -0.950254977f },
    { 0.340503007f, 0.0851259977f, -0.936381996f },
    { 0.089087002f, 0.445434988f, -0.890870988f },
    { 0.182574004f, 0.365148008f, -0.912871003f },
    { 0.276172012f, 0.276172012f, -0.920575023f },
    { 0.365148008f, 0.182574004f, -0.912871003f },
    { 0.445434988f, 0.089087002f, -0.890870988f },
    { 0.0920569971f, 0.552344978f, -0.82851702f },
    { 0.190693006f, 0.476731002f, -0.858115971f },
    { 0.291386008f, 0.388514012f, -0.874157012f },
    { 0.388514012f, 0.291386008f, -0.874157012f },
    { 0.476731002f, 0.190691993f, -0.858115971f },
    { 0.552344978f, 0.0920569971f, -0.82851702f },
    { 0.0936589986f, 0.655610025f, -0.749269009f },
    { 0.196116f, 0.588347971f, -0.784465015f },
    { 0.303045988f, 0.505075991f, -0.808121979f },
    { 0.408248007f, 0.408248007f, -0.816497028f },
    { 0.505075991f, 0.303045988f, -0.808121979f },
    { 0.588347971f, 0.196116f, -0.784465015f },
    { 0.655610025f, 0.0936589986f, -0.749269009f },
    { 0.0936589986f, 0.749269009f, -0.655610025f },
    { 0.198029995f, 0.693103015f, -0.693103015f },
    { 0.30942601f, 0.618852973f, -0.721994996f },
    { 0.421636999f, 0.527046025f, -0.737864971f },
    { 0.527046025f, 0.421636999f, -0.737864971f },
    { 0.618852973f, 0.30942601f, -0.721994996f },
    { 0.693103015f, 0.198028997f, -0.693103015f },
    { 0.749269009f, 0.0936589986f, -0.655610025f },
    { 0.0920569971f, 0.82851702f, -0.552344978f },
    { 0.196116f, 0.784465015f, -0.588347971f },
    { 0.30942601f, 0.721994996f, -0.618852973f },
    { 0.426400989f, 0.639602005f, -0.639602005f },
    { 0.539164007f, 0.539164007f, -0.646996975f },
    { 0.639602005f, 0.426400989f, -0.639602005f },
    { 0.721994996f, 0.30942601f, -0.618852973f },
    { 0.784465015f, 0.196116f, -0.588347971f },
    { 0.82851702f, 0.0920569971f, -0.552344978f },
    { 0.089087002f, 0.890870988f, -0.445434988f },
    { 0.190693006f, 0.858115971f, -0.476731002f },
    { 0.303045988f, 0.808121979f, -0.505075991f },
    { 0.421636999f, 0.737864971f, -0.527046025f },
    { 0.539164007f, 0.646996975f, -0.539164007f },
    { 0.646996975f, 0.539164007f, -0.539164007f },
    { 0.737864971f, 0.421636999f, -0.527046025f },
    { 0.808121979f, 0.303045988f, -0.505075991f },
    { 0.858115971f, 0.190693006f, -0.476731002f },
    { 0.890870988f, 0.089087002f, -0.445434988f },
    { 0.0851259977f, 0.936381996f, -0.340503007f },
    { 0.182574004f, 0.912871003f, -0.365148008f },
    { 0.291386008f, 0.874157012f, -0.388514012f },
    { 0.408248007f, 0.816497028f, -0.408248007f },
    { 0.527046025f, 0.737864971f, -0.421636999f },
    { 0.639602005f, 0.639602005f, -0.426400989f },
    { 0.737864971f, 0.527046025f, -0.421636999f },
    { 0.816497028f, 0.408248007f, -0.408248007f },
    { 0.874157012f, 0.291386008f, -0.388514012f },
    { 0.912871003f, 0.182574004f, -0.365148008f },
    { 0.936381996f, 0.0851259977f, -0.340503007f },
    { 0.0805820003f, 0.966988027f, -0.241747007f },
    { 0.172774002f, 0.950254977f, -0.259160995f },
    { 0.276172012f, 0.920575023f, -0.276172012f },
    { 0.388514012f, 0.874157012f, -0.291386008f },
    { 0.505075991f, 0.808121979f, -0.303045988f },
    { 0.618852973f, 0.721994996f, -0.30942601f },
    { 0.721994996f, 0.618852973f, -0.30942601f },
    { 0.808121979f, 0.505075991f, -0.303045988f },
    { 0.874157012f, 0.388514012f, -0.291386008f },
    { 0.920575023f, 0.276172012f, -0.276172012f },
    { 0.950254977f, 0.172774002f, -0.259160995f },
    { 0.966988027f, 0.0805820003f, -0.241747007f },
    { 0.0758100003f, 0.985526979f, -0.151620001f },
    { 0.162221f, 0.973329008f, -0.162221f },
    { 0.259160995f, 0.950254977f, -0.172774002f },
    { 0.365148008f, 0.912871003f, -0.182574004f },
    { 0.476731002f, 0.858115971f, -0.190693006f },
    { 0.588347971f, 0.784465015f, -0.196116f },
    { 0.693103015f, 0.693103015f, -0.198029995f },
    { 0.784465015f, 0.588347971f, -0.196116f },
    { 0.858115971f, 0.476731002f, -0.190693006f },
    { 0.912871003f, 0.365148008f, -0.182574004f },
    { 0.950254977f, 0.259160995f, -0.172774002f },
    { 0.973329008f, 0.162221f, -0.162221f },
    { 0.985526979f, 0.0758100003f, -0.151620001f },
    { 0.0710669979f, 0.994937003f, -0.0710669979f },
    { 0.151620001f, 0.985526979f, -0.0758100003f },
    { 0.241747007f, 0.966988027f, -0.0805820003f },
    { 0.340503007f, 0.936381996f, -0.0851259977f },
    { 0.445434988f, 0.890870988f, -0.089087002f },
    { 0.552344978f, 0.82851702f, -0.0920569971f },
    { 0.655610025f, 0.749269009f, -0.0936589986f },
    { 0.749269009f, 0.655610025f, -0.0936589986f },
    { 0.82851702f, 0.552344978f, -0.0920569971f },
    { 0.890870988f, 0.445434988f, -0.089087002f },
    { 0.936381996f, 0.340503007f, -0.0851259977f },
    { 0.966988027f, 0.241747007f, -0.0805820003f },
    { 0.985526979f, 0.151620001f, -0.0758100003f },
    { 0.994937003f, 0.0710669979f, -0.0710669979f },
};
// @rdata-end
__declspec(selectany) const real_vector3d *const global_random_directions = players_spawn_random_directions;
static __forceinline float players_spawn_get_random_scale() { return 0.2f; }
// @address 0x3d2c0 adjustment_weights
#if !defined(_XBOX) || defined(__clang__)
const real_vector3d adjustment_weights[9] =
{
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f },
    { 0.70710677f, -0.70710677f, 0.0f },
    { 0.70710677f, 0.70710677f, 0.0f },
    { 0.57735026f, 0.57735026f, 0.57735026f },
    { 0.57735026f, 0.57735026f, -0.57735026f },
    { 0.57735026f, -0.57735026f, 0.57735026f },
    { 0.57735026f, -0.57735026f, -0.57735026f },
};
#endif
// @address 0x1ea2f8 player_teleport_internal
extern "C" bool player_teleport_internal(long player_index, long source_unit_index, const real_point3d *position, bool always_use_raytest, bool play_teleport_effect)
{
    bool result = false;
    player_datum *player = player_get(player_index);
    long player_unit_index = player->unit_index;
    object_datum *player_unit_object = object_get(player_unit_index);
    long child_index = player_unit_index;
    long root_index = NONE;
    if (child_index != NONE) {
        do {
            root_index = child_index;
            child_index = object_get(child_index)->parent_object_index;
        } while (child_index != NONE);
    }
    object_set_position_direct(root_index, position, 0, 0, 0, false);
    if (player_unit_object->havok_component_index == NONE)
        havok_component_aquire(player_unit_index, true, true);
    do {
    if (source_unit_index != NONE) {
        long target_child_index = source_unit_index;
        long target_root_index;
        do {
            target_root_index = target_child_index;
            target_child_index = object_get(target_child_index)->parent_object_index;
        } while (target_child_index != NONE);
        if (target_root_index != source_unit_index) {
            long parent_child_index = player_unit_index;
            long parent_root_index = NONE;
            if (parent_child_index != NONE) {
                do {
                    parent_root_index = parent_child_index;
                    parent_child_index = object_get(parent_child_index)->parent_object_index;
                } while (parent_child_index != NONE);
            }
            long spawn_child_index = source_unit_index;
            do {
                source_unit_index = spawn_child_index;
                spawn_child_index = object_get(spawn_child_index)->parent_object_index;
            } while (spawn_child_index != NONE);
            object_datum *unit_object = object_get(source_unit_index);
            float clearance;
            bool is_vehicle = TEST_BIT(1 << object_get_type(parent_root_index), _object_type_vehicle);
            if (is_vehicle)
                clearance = 2.0f;
            else
                clearance = 0.35f;
            real_vector3d facing = unit_object->translational_velocity;
            if (!(facing.i * facing.i + facing.j * facing.j > 0.0f)) {
                if (unit_object->forward.k < 0.70710677f)
                    facing = unit_object->forward;
                else
                    facing = unit_object->up;
            }
            float height = unit_object->bounding_sphere_radius + 0.6f;
            facing.i = -facing.i;
            facing.j = -facing.j;
            facing.k = -0.0f;
            normalize3d(&facing);
            real_matrix4x3 matrix;
            matrix4x3_rotation_from_vectors(&matrix, &facing, global_up3d);
            float placement_scale = 1.0f;
            float random_scale = players_spawn_get_random_scale();
            matrix.position = unit_object->bounding_sphere_center;
            long which = source_unit_index == NONE;
            while (which < 2) {
                long target_unit_index = which == 0 ? source_unit_index : NONE;
                unsigned long table_offset = 0;
                const real_vector3d *direction = adjustment_weights;
                do {
                    if (result)
                        break;
                    float x = direction->i * height;
                    float y = direction->j * height;
                    float z = direction->k * height;
                    real_point3d spawn_point;
                    spawn_point.x = matrix.forward.i * x + (matrix.left.i * y + matrix.up.i * z) + matrix.position.x;
                    spawn_point.y = matrix.forward.j * x + (matrix.left.j * y + matrix.up.j * z) + matrix.position.y;
                    spawn_point.z = matrix.forward.k * x + (matrix.left.k * y + matrix.up.k * z) + matrix.position.z;
                    result = unit_fix_position(parent_root_index, target_unit_index, 0, &spawn_point, 0, clearance, placement_scale, false);
                    if (!result) {
                        float saved_z = spawn_point.z;
                        float saved_y = spawn_point.y;
                        float saved_x = spawn_point.x;
                        long attempt = 0;
                        do {
                            if (result)
                                break;
                            // match: 0x1ea2f8: advancing the TLS seed directly swaps the z-direction fmuls operands.
                            unsigned long next = *tls_random_seed();
                            random_seed_next(&next);
                            *tls_random_seed() = next;
                            short index = (short)(((next >> 16) * 1026) >> 16);
                            real_vector3d random_direction = players_spawn_random_directions[index];
                            real_point3d candidate_point;
                            candidate_point.x = random_direction.i * random_scale + saved_x;
                            candidate_point.y = random_direction.j * random_scale + saved_y;
                            candidate_point.z = random_direction.k * random_scale + saved_z;
                            result = unit_fix_position(parent_root_index, target_unit_index, 0, &candidate_point, 0, clearance, placement_scale, false);
                            attempt++;
                        } while (attempt < 8);
                    }
                    table_offset += 12;
                    direction++;
                } while (table_offset < 108);
                if (always_use_raytest)
                    break;
                which++;
                if (!result)
                    continue;
                break;
            }
            break;
        }
    }
    {
        long fallback_child_index = player_unit_index;
        long fallback_root_index = NONE;
        if (fallback_child_index != NONE) {
            do {
                fallback_root_index = fallback_child_index;
                fallback_child_index = object_get(fallback_child_index)->parent_object_index;
            } while (fallback_child_index != NONE);
        }
        result = unit_fix_position(fallback_root_index, source_unit_index, 0, position, 0, 0.0f, 1.0f, false);
    }
    } while (0);
    cluster_reference_invalidate(&player->cluster_reference);
    if (result)
        player_teleport_internal_postprocess(player_index, source_unit_index, play_teleport_effect);
    return result;
}

static __forceinline short weapon_definition_multiplayer_type(long weapon_index)
{
    item_datum *weapon = (item_datum *)object_get(weapon_index);
    const weapon_definition *definition =
        (const weapon_definition *)tag_get(NONE, weapon->object.definition_index);
    return definition->multiplayer_weapon_type;
}

static const float k_player_weapon_pickup_radius = 0.4f;
static __forceinline float players_weapon_distance_squared(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return (dx * dx + dy * dy) + dz * dz;
}
// TU2: an oddball that is only visible in the map editor cannot be picked up outside Forge
// (multiplayer, determinism version 4 and later)
// @address 0x1f0728 weapon_can_be_picked_up_check_for_achievement_oddball_hack (name guessed)
static bool weapon_can_be_picked_up_check_for_achievement_oddball_hack(long weapon_index)
{
    game_globals_storage *globals = tls_game_globals();
    if (!game_in_progress_inline(globals) || globals->options.game_mode != _game_mode_multiplayer || globals->options.determinism_version < 4)
        return true;
    if (game_engine_is_sandbox())
        return true;
    object_datum *object = object_get(weapon_index);
    if (weapon_definition_multiplayer_type(weapon_index) != _weapon_multiplayer_type_oddball_ball || (unsigned short)object->multiplayer_data_offset == 0xffff)
        return true;
    return !(*(unsigned short *)((char *)object + (short)object->multiplayer_data_offset) & FLAG(_only_visible_in_editor_bit));
}

// @address 0x1ed828 ?player_consider_weapon_interaction@@YA_NJJPAUs_player_action_context@@@Z
bool player_consider_weapon_interaction(long player_index, long weapon_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    unit_datum *unit = (unit_datum *)object_get(player->unit_index);
    item_datum *weapon = (item_datum *)object_get(weapon_index);
    bool multiplayer_weapon = weapon_definition_multiplayer_type(weapon_index) != _weapon_multiplayer_type_none;
    float radius = unit->object.bounding_sphere_radius + (multiplayer_weapon ? 0.1f : 0.0f) + k_player_weapon_pickup_radius;
    bool result = false;
    if (weapon->inventory_state == _item_inventory_state_free
        && weapon->ignore_object_index != player->unit_index
        && players_weapon_distance_squared(&unit->object.bounding_sphere_center, &weapon->object.bounding_sphere_center) < radius * radius
        && !players_object_is_multiplayer_cinematic_object(weapon_index)
        && weapon_can_be_picked_up_check_for_achievement_oddball_hack(weapon_index))
    {
        unit_weapon_pickup_result pickup_result;
        if (unit_can_pickup_weapon(player->unit_index, weapon_index, _unit_add_weapon_unknown_method, &pickup_result))
        {
            s_player_interaction saved_interaction = context->interaction;
            unsigned long flags = 0;
            if (pickup_result.can_pick_up[0])
                SET_BIT(flags, _player_pick_up_weapon_primary_add_bit, true);
            else if (pickup_result.can_swap_for_current[0])
                SET_BIT(flags, _player_pick_up_weapon_primary_swap_bit, true);
            if (pickup_result.can_pick_up[1])
                SET_BIT(flags, _player_pick_up_weapon_secondary_add_bit, true);
            else if (pickup_result.can_swap_for_current[1])
                SET_BIT(flags, _player_pick_up_weapon_secondary_swap_bit, true);
            s_player_interaction interaction;
            memset(&interaction, 0, sizeof(interaction));
            interaction.type = multiplayer_weapon ? _player_interaction_pick_up_multiplayer_weapon : _player_interaction_pick_up_weapon;
            interaction.object_index = weapon_index;
            interaction.pick_up_flags = (unsigned char)flags;
            result = player_evaluate_interaction(player_index, &interaction, context);
            if (result && !unit_can_access_object(player->unit_index, weapon_index))
            {
                result = false;
                context->interaction = saved_interaction;
            }
        }
    }
    return result;
}


static __forceinline float players_equipment_distance_squared(const real_point3d *a, const real_point3d *b)
{
    float dz = 0.0f;
    float dy = 0.0f;
    float dx = 0.0f;
    dy = b->y - a->y;
    dz = b->z - a->z;
    dx = b->x - a->x;
    return dx * dx + (dy * dy + dz * dz);
}

static __forceinline item_datum *players_equipment_object_get(s_data_array *const &data, long index)
{
    return (item_datum *)((object_header_datum *)data->data)[(unsigned short)index].datum;
}

static __forceinline bool players_consider_equipment_interaction(const long &player_index, const long &equipment_index, s_player_action_context *context)
{
    player_datum *player = player_get(player_index);
    unit_datum *unit = (unit_datum *)object_get(player->unit_index);
    item_datum *equipment = (item_datum *)players_equipment_object_get(object_header_data, equipment_index);
    float radius = unit->object.bounding_sphere_radius + 0.4f;
    bool result = false;
    if (equipment->inventory_state == _item_inventory_state_free
        && equipment->ignore_object_index != player->unit_index
        && players_equipment_distance_squared(&unit->object.bounding_sphere_center, &equipment->object.bounding_sphere_center) < radius * radius
        && unit->unit.equipment_object_index != NONE)
    {
        long unit_index = player->unit_index;
        if (unit_can_pickup_equipment(unit_index, equipment_index))
        {
            long weapon_index = unit_get_active_primary_weapon(unit_index, 0);
            if (weapon_index == NONE || !players_pickup_support_weapon(weapon_index))
            {
                s_player_interaction saved_interaction = context->interaction;
                s_player_interaction interaction;
                memset(&interaction, 0, sizeof(interaction));
                interaction.object_index = equipment_index;
                interaction.type = _player_interaction_pick_up_equipment;
                result = player_evaluate_interaction(player_index, &interaction, context);
                if (result && !unit_can_access_object(player->unit_index, equipment_index))
                {
                    result = false;
                    context->interaction = saved_interaction;
                }
            }
        }
    }
    return result;
}

// @address 0x1eda40 ?player_consider_equipment_interaction@@YA_NJJPAUs_player_action_context@@@Z
bool player_consider_equipment_interaction(long player_index, long equipment_index, s_player_action_context *result)
{
    return players_consider_equipment_interaction(player_index, equipment_index, result);
}

static __forceinline players_global_data *players_pickup_game_state_get(void)
{
    return players_globals;
}
// match: 0x1ec6d0: direct header lookup preserves separate unit-index reloads.
static __forceinline unit_datum *players_approve_unit_get(const long &unit_index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(unit_index)].datum;
}
static __forceinline long players_approve_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    unit_datum *unit = players_approve_unit_get(unit_index);
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}
// @address 0x1ec6d0 ?player_approve_pickup_weapon@@YAXJJPAUunit_weapon_pickup_result@@@Z
// match: 0x1ec6d0: pointer __restrict qualifier prevents alias reload
void player_approve_pickup_weapon(long player_index, long weapon_index, unit_weapon_pickup_result *__restrict pickup_result)
{
    player_datum *player = player_get(player_index);
    unit_datum *unit = players_pickup_outer_unit(player->unit_index);
    long counted_weapons = 0;
    long primary_weapons[2];
    long secondary_weapons[2];
    for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
    {
        primary_weapons[weapon_set_index] = players_approve_unit_inventory_get_weapon(
            player->unit_index, players_approve_unit_get(player->unit_index)->unit.current_weapon_indices[weapon_set_index]);
        secondary_weapons[weapon_set_index] = players_approve_unit_inventory_get_weapon(
            player->unit_index, players_approve_unit_get(player->unit_index)->unit.desired_weapon_indices[weapon_set_index]);
        if (primary_weapons[weapon_set_index] != NONE && players_pickup_support_weapon(primary_weapons[weapon_set_index]))
        {
            if (players_pickup_support_weapon(weapon_index) || players_pickup_must_be_readied(weapon_index))
            {
                pickup_result->can_pick_up[weapon_set_index] = false;
            }
            else
            {
                pickup_result->can_pick_up[weapon_set_index] = false;
                pickup_result->can_swap_for_current[weapon_set_index] = false;
            }
        }
    }
    if (unit->object.parent_object_index != NONE || (players_globals && players_pickup_game_state_get()->weapon_pickup_inhibited))
    {
        for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
        {
            pickup_result->can_pick_up[weapon_set_index] = false;
            pickup_result->can_swap_for_current[weapon_set_index] = false;
        }
    }
    for (long inventory_index = 0; inventory_index < 4; inventory_index++)
    {
        long inventory_weapon = unit->unit.weapon_object_indices[inventory_index];
        if (inventory_weapon != NONE && players_pickup_counts(inventory_weapon))
        {
            bool counts = true;
            if (weapon_can_be_dual_wielded(weapon_index)
                && inventory_weapon == primary_weapons[1]
                && inventory_weapon == secondary_weapons[1])
            {
                counts = false;
            }
            if (counts)
                counted_weapons++;
        }
    }
    if (counted_weapons >= 2)
    {
        for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
        {
            if (weapon_set_index == 1)
            {
                if (primary_weapons[weapon_set_index] != NONE && players_pickup_counts(primary_weapons[weapon_set_index]))
                    pickup_result->can_pick_up[weapon_set_index] = false;
            }
            else if (weapon_counts_towards_inventory_limit(weapon_index))
            {
                pickup_result->can_pick_up[weapon_set_index] = false;
                if (primary_weapons[weapon_set_index] != NONE
                    && !players_pickup_must_be_readied(primary_weapons[weapon_set_index])
                    && !players_pickup_counts(primary_weapons[weapon_set_index]))
                {
                    pickup_result->can_swap_for_current[weapon_set_index] = false;
                }
            }
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    PD_EVENT(PD_EQUIPMENT, player_index & 15, weapon_index & 0xffff,
             pickup_result->can_pick_up[0] | (pickup_result->can_pick_up[1] << 1),
             pickup_result->can_swap_for_current[0] | (pickup_result->can_swap_for_current[1] << 1));
#endif
}

// @address 0xb0838 ?player_find_action_context@@YAXJPAUs_player_action_context@@@Z
void player_find_action_context(long player_index, s_player_action_context *out_action_context)
{
    player_datum *player = player_get(player_index);
    clear_action_context(out_action_context);
    if (player->unit_index != NONE)
    {
        object_datum *unit = object_get(player->unit_index);
        if (unit->parent_object_index == NONE)
        {
            float radius = unit->bounding_sphere_radius + 0.5f;
            long object_indices[64];
            long object_count = objects_in_sphere(0, _object_mask_unit | _object_mask_item | _object_mask_device | _object_mask_scenery | _object_mask_crate, &unit->location, &unit->bounding_sphere_center,
                radius, object_indices, sizeof(object_indices) / sizeof(object_indices[0]));
            for (long index = 0; index < object_count; index++)
            {
                object_datum *object = object_get(object_indices[index]);
                long object_type = object->type;
                bool consider_children = false;
                unsigned long ignore_child_mask = 0xa20;
                if ((1 << object_type) & ignore_child_mask)
                    continue;
                if (((1 << object_type) & (_object_mask_weapon | _object_mask_machine | _object_mask_control)) != 0
                    && !point_in_sphere(&unit->bounding_sphere_center, &object->bounding_sphere_center, object->bounding_sphere_radius + radius))
                    continue;
                switch (object_type)
                {
                case _object_type_weapon:
                    player_consider_weapon_interaction(player_index, object_indices[index], out_action_context);
                    break;
                case _object_type_equipment:
                    player_consider_equipment_interaction(player_index, object_indices[index], out_action_context);
                    break;
                case _object_type_terminal:
                case _object_type_control:
                    player_consider_device_interaction(player_index, object_indices[index], out_action_context);
                    break;
                case _object_type_vehicle:
                    player_consider_vehicle_interaction(player_index, object_indices[index], out_action_context);
                    ignore_child_mask |= 2;
                    consider_children = true;
                    break;
                case _object_type_biped:
                    player_consider_biped_interaction(player_index, object_indices[index], out_action_context);
                    break;
                default:
                    consider_children = true;
                    break;
                }
                if (consider_children)
                {
                    for (long child_index = object->first_child_object_index;
                         child_index != NONE && object_count < sizeof(object_indices) / sizeof(object_indices[0]);)
                    {
                        object_datum *child = object_get(child_index);
                        bool add_child;
                        if ((1 << child->type) & ignore_child_mask)
                            add_child = false;
                        else if (((1 << object_type) & (_object_mask_weapon | _object_mask_machine | _object_mask_control)) != 0)
                            add_child = point_in_sphere(
                                &unit->bounding_sphere_center, &child->bounding_sphere_center, child->bounding_sphere_radius + radius);
                        else
                            add_child = true;
                        if (add_child)
                            object_indices[object_count++] = child_index;
                        child_index = child->next_object_index;
                    }
                }
                if (((1 << object_type) & _object_mask_unit) != 0)
                    player_consider_unit_interaction(player_index, object_indices[index], out_action_context);
            }
        }
    }
}


static __forceinline void players_teleport_get_position(long unit_index, long source_unit_index,
    const s_equipment_type_spawner *seat, real_point3d *position);


static __forceinline void players_teleport_get_position(long unit_index, long source_unit_index,
    const s_equipment_type_spawner *seat, real_point3d *position)
{
    // match: 0x396cc8: the zero offset preserves the second seat test in r25 at 0x380f0c after the position calls.
    if (seat + (long)_rotl(0, 0))
        equipment_calculate_spawn_location(unit_index, seat->spawn_radius_offset, seat->spawn_z_offset, seat->spawn_area_radius, seat->spawn_type, position, false);
    else
        object_get_origin(source_unit_index, position);
}

// @address 0x396cc8 equipment_throw_release
extern "C" void equipment_throw_release(long unit_handle, long premature, const real_point3d *predicted_aiming_origin, const real_vector3d *predicted_aiming_vector)
{
    real_vector3d aiming;
    real_vector3d velocity;
    real_vector3d horizontal_aiming;
    real_point3d position;
    real_point3d local_origin;

    unit_datum *unit_object = ((unit_datum *)object_get(unit_handle));
    s_action_state *action =
        (s_action_state *)((char *)unit_object + unit_object->unit.action_offset);

    long source_unit_index = action->throw_object_index;
    if (source_unit_index != NONE && !object_try_and_get_and_verify_type(source_unit_index, _object_mask_all))
        action->throw_object_index = NONE;
    long unit_index = action->throw_object_index;
    if (unit_index == NONE)
        return;

    unit_datum *aiming_unit = ((unit_datum *)object_get(unit_handle));
    const real_vector3d *forward = &aiming_unit->unit.aiming_vector;
    aiming = *forward;
    velocity = *forward;
    horizontal_aiming = *forward;
    horizontal_aiming.k = 0.0f;
    if (normalize3d(&horizontal_aiming) == -1.0f)
        return;

    long definition_index = action->throw_type_index;
    equipment_definition *definition = 0;
    s_equipment_type_spawner *seat = 0;
    if (definition_index != NONE) {
        definition = (equipment_definition *)
            tag_get(NONE, definition_index);
        if (definition->equipment_types[_equipment_type_spawner].count > 0)
            seat = (s_equipment_type_spawner *)definition->equipment_types[_equipment_type_spawner].address;
    }

    players_teleport_get_position(unit_handle, unit_index, seat, &position);

    if (seat && !simulation_query_local_predictive_control(unit_handle, _simulation_query_control_weapon) && action->throw_predicted == 0) {
        long previous_unit_index = action->throw_object_index;
        if (throw_move_to_hand(unit_handle, seat->spawned_object_definition.index, 0) &&
            previous_unit_index != action->throw_object_index)
            object_delete(previous_unit_index);
    }

    long actor_index = unit_object->unit.actor_index;
    if (actor_index != NONE && actor_aim_equipment(actor_index, action->throw_object_index, &velocity)) {
        real_vector3d planar_velocity = velocity;
        planar_velocity.k = 0.0f;
        if (normalize3d(&planar_velocity) > 0.0f) {
            aiming = velocity;
            horizontal_aiming = planar_velocity;
            normalize3d(&aiming);
        }
    }

    else if (seat != 0) {
        real_vector3d inherited_velocity;
        const real_point3d *origin = predicted_aiming_origin;
        if (predicted_aiming_origin == 0)
            origin = object_get_origin(unit_handle, &local_origin);
        unit_get_inherited_velocity(unit_handle, true, origin, &aiming, &inherited_velocity);
        float scale = seat->spawn_velocity;
        velocity.i = aiming.i * scale + inherited_velocity.i;
        velocity.j = aiming.j * scale + inherited_velocity.j;
        velocity.k = aiming.k * scale + inherited_velocity.k;
    }

    long new_object_index = throw_release(unit_handle, predicted_aiming_origin, predicted_aiming_vector, &position, &horizontal_aiming,
        &global_identity4x3->up, &velocity, false, false);
    if (new_object_index != NONE) {
        s_damage_owner owner;
        object_in_early_mover_join(unit_handle, new_object_index);
        damage_compute_damage_owner_from_object_index(unit_handle, &owner);
        object_set_damage_owner(new_object_index, &owner, true);
        if (TEST_BIT(1 << object_get_type(new_object_index), _object_type_equipment)) {
            ((equipment_datum *)((unit_datum *)object_get(new_object_index)))->creator_damage_owner = owner;
            unit_datum *new_unit = ((unit_datum *)object_get(new_object_index));
            unsigned short animation_offset = (unsigned short)new_unit->object.animation.offset;
            if (animation_offset != 0xffff)
                ((c_animation_manager *)((char *)new_unit + (short)animation_offset))->set_goal(
                    _string_id_global__current, _string_id_global__current, _string_id_global__current, _string_id_global__deploy, FLAG(_allow_default_state) | FLAG(_ignore_weapon), k_animation_playback_once_flags);
        }
        ai_handle_equipment_release(new_object_index, unit_handle);
    }

    if (seat != 0) {
        long effect_index = seat->spawned_effect_definition.index;
        if (effect_index != NONE) {
            c_tag_index effect;
            c_tag_index *effect_pointer = &effect;
            new (effect_pointer) c_tag_index(effect_index);
            effect_new_from_point_vector(*effect_pointer, &position, &aiming, &global_identity4x3->up,
                _match_all_markers, _effect_deterministic, 0, 0);
        }
        if (definition != 0) {
            long sound_index = definition->activate_sound_index;
            if (sound_index != NONE) {
                long player_index = unit_object->unit.player_index;
                if (player_index != NONE &&
                    player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)] != NONE
#if !defined(_XBOX) || defined(__clang__)
                    && !campaign_bot_user(
                        player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)])
#endif
                    )
                    unspatialized_impulse_sound_new(sound_index, 1.0f);
            }
        }
    }
}


static __forceinline long players_equipment_weapon_get(long unit_index)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    long weapon_index = NONE;
    short inventory_index = unit->unit.current_weapon_set.weapon_indices[0];
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}
static __forceinline bool players_equipment_weapon_busy(const weapon_datum *weapon)
{
    return (unsigned long)(weapon->state - 5) <= 5;
}

// @address 0x397108 throw_equipment_submit
bool throw_equipment_submit(long unit_index, const action_request *request)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    s_action_state *state = (s_action_state *)((char *)unit + unit->unit.action_offset);
    long weapon_index = players_equipment_weapon_get(unit_index);
    bool result = false;
    bool allowed = false;
    if (unit->object.type == _object_type_biped) {
        bool weapon_blocks = false;
        if (weapon_index != NONE) {
            weapon_datum *weapon = (weapon_datum *)object_get(weapon_index);
            weapon_definition *definition =
                (weapon_definition *)tag_get(0, weapon->item.object.definition_index);
            bool prevents_equipment;
            if (FLAG_TEST(definition->secondary_flags, _weapon_force_allow_equipment_throwing_bit))
                prevents_equipment = false;
            else
                prevents_equipment = FLAG_TEST(definition->flags, _weapon_prevents_grenade_throwing_bit);
            const bool &prevents_equipment_value = prevents_equipment;
            const bool &weapon_busy = players_equipment_weapon_busy(weapon);
            weapon_blocks = weapon_busy | prevents_equipment_value;
        }
        if (!weapon_blocks) {
            if (!TEST_BIT((unit->unit.unit_flags >> 24), _unit_controllable_bit) || request->equipment.network_throw_immediate)
                allowed = true;
        }
    }
    if (allowed && action_executing(unit_index, _action_grenade))
        allowed = false;
    if (allowed && unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE) {
        unit_definition *definition =
            (unit_definition *)tag_get(0, ((unit_datum *)object_get(unit->object.parent_object_index))->object.definition_index);
        unsigned long flags = definition->seats[unit->unit.parent_seat_index].flags;
        if (!FLAG_TEST(flags, _unit_seat_allows_weapons_bit) || FLAG_TEST(flags, _unit_seat_boarding_bit))
            allowed = false;
    }
    if (allowed) {
        if (!request->equipment.network_throw_immediate && request->equipment.network_predicted && action_executing(unit_index, _action_equipment)) {
            c_motor_task *task = motor_task_find_by_action(unit_index, _action_equipment);
            if (task)
                motor_system_interrupted(unit_index, task, true);
        }
        if (request->equipment.network_throw_immediate) {
            action_submit(unit_index, _action_secondary_weapon_drop);
            if (action_executing(unit_index, _action_equipment))
                equipment_throw_release(unit_index, 1, 0, 0);
            state->throw_state = true;
            state->throw_ticks = false;
            state->throw_predicted = false;
            state->throw_type_index = request->equipment.spawner_object_definition_index;
            equipment_throw_move_to_hand(unit_index, request->equipment.network_death_equipment);
            equipment_throw_release(unit_index, 0, &request->equipment.network_aiming_origin, &request->equipment.network_aiming_vector);
        } else if (!action_executing(unit_index, _action_equipment)) {
            c_motor_request motor_request;
            action_submit(unit_index, _action_secondary_weapon_drop);
            motor_request.m_initialized = true;
            motor_request.m_action = (e_action)request->type;
            motor_request.m_task = _motor_task_equipment;
            if (motor_system_submit(unit_index, &motor_request) != _motor_failed) {
                c_animation_channel *channel = motor_animation_task_get_channel(unit_index,
                    motor_task_find_by_action(unit_index, (e_action)request->type));
                float duration = channel->get_playback_duration();
                float primary_key_time = channel->get_authored_primary_key_time();
                state->throw_type_index = request->equipment.spawner_object_definition_index;
                state->throw_state = true;
                state->throw_ticks = false;
                state->throw_predicted = request->equipment.network_predicted;
                state->throw_completion_ticks = (long)((float)game_time_globals->tick_rate * duration + 0.5f);
                if (primary_key_time >= 0.0f)
                    state->throw_full_power_ticks = (long)((float)game_time_globals->tick_rate * primary_key_time + 0.5f);
                else
                    state->throw_full_power_ticks = 0;
                if (unit->object.parent_object_index == NONE) {
                    unit_unzoom(unit_index, false);
                    first_person_weapon_handle_message(unit_index, players_equipment_weapon_get(unit_index),
                        _unit_message_throw_equipment, 0);
                }
                long definition_index = state->throw_type_index;
                long references[1] = { unit_index };
                bool predicted = false;
                if ((unsigned long)((signed char)game_globals->options.game_simulation - 4) <= 1)
                    predicted = true;
                if (predicted && !game_is_playback() && definition_index != NONE) {
                    long controlling_player_index;
                    if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &controlling_player_index)) {
                        s_equipment_event event;
                        event.type = 1;
                        event.definition_index = definition_index;
                        simulation_event_generate(_simulation_event_type_unit_throw_initiate, 1, references,
                            controlling_player_index, sizeof(event), &event,
                g_network_configuration.simulation_events[_simulation_event_type_unit_throw_initiate].cancel_timer_milliseconds);
                    }
                }
                result = true;
            }
        }
    }
    return result;
}


struct s_observer;

static __forceinline void players_spawn_stop_screen_effect(long user_index)
{
    player_effect_datum *effect = &g_player_effect_globals->player_effects[user_index];
    memset(&effect->screen_flash, 0, sizeof(effect->screen_flash));
    effect->screen_flash_time_left = 0;
    effect->flags &= ~FLAG(_screen_flash_just_started_bit);
    s_damage_response_motion_blur_definition *values = &effect->motion_blur;
    memset(values, 0, sizeof(effect->motion_blur));
    effect->motion_blur_time_left = 0;
    effect->flags &= ~FLAG(_motion_blur_just_started_bit);
}

template<long k_depth>
static __forceinline unsigned long players_spawn_word_value(unsigned long value)
{
    // match: 0xb77d8: rotate+reference temporary preserves player_spawn register allocation.
    const unsigned long &normalized = _rotl(players_spawn_word_value<k_depth - 1>(value), 0);
    return normalized;
}
template<>
__forceinline unsigned long players_spawn_word_value<0>(unsigned long value)
{
    return value;
}
static __forceinline bool players_spawn_in_limbo(long object_index)
{
    return TEST_BIT(players_spawn_word_value<4>(object_get(object_index)->flags), _object_in_limbo_bit);
}
static __forceinline bool players_spawn_unit_is_dead(long object_index)
{
    return TEST_BIT(object_get(object_index)->damage_flags, _object_dead_bit);
}
static __forceinline long players_spawn_grace_period_seconds()
{
    if (current_game_variant()) {
        long seconds = current_game_variant()->respawn_player_traits_duration_seconds;
        if (seconds > 1)
            return seconds;
    }
    return 1;
}
static __forceinline void players_spawn_set_angles(real_euler_angles2d *angles, float yaw, float pitch)
{
    angles->yaw = yaw;
    angles->pitch = pitch;
}
static __forceinline long players_spawn_seconds_as_ticks(long seconds)
{
    return game_time_globals->tick_rate * seconds;
}
// @address 0xb77d8 ?player_spawn@@YA_NJPBTreal_point3d@@PBM@Z
bool player_spawn(long player_index, const real_point3d *optional_desired_spawn_location, const float *optional_desired_facing)
{
    player_datum *player = player_get(player_index);
    bool result = false;
    do {
        switch (game_globals->options.game_mode) {
        case _game_mode_campaign: {
            long previous_unit = (long)players_spawn_word_value<2>((unsigned long)player->failed_teleport_unit_index);
            player->failed_teleport_unit_index = NONE;
            if (previous_unit != NONE) {
                if (players_spawn_in_limbo(previous_unit))
                    object_set_in_limbo(previous_unit, false);
                if (players_spawn_unit_is_dead(previous_unit)) {
                    object_delete(previous_unit);
                } else {
                    object_activate(previous_unit);
                    object_set_hidden(previous_unit, false);
                    s_spawn_restore_context context = { previous_unit };
                    // match: 0xb77d8: const reference binding preserves temporary lifetime
                    const long &restored_unit = (long)_rotl((unsigned long)context.unit_index, 0);
                    player_set_unit_index(player_index, restored_unit);
                    break;
                }
            }
        }
        // Fall through when there is no surviving campaign unit to restore.
        default: {
            if (game_simulation::game_is_predicted())
                break;
            real_point3d spawn_position;
            float facing_angle;
            real_vector3d facing;
            real_euler_angles2d angles;
            if (!player_find_best_spawn_location(player_index, &spawn_position, &facing_angle, &angles.yaw, true, false))
                continue;
            long unit_definition_index;
            long model_variant_index;
            player_find_player_character_unit_and_variant_info(player_index, &unit_definition_index, &model_variant_index);
            if (unit_definition_index == NONE)
                continue;
            object_placement_data placement;
            bool reused = false;
            long unit_index;
            if (players_globals->pseudo_killed_unit_index != NONE &&
                object_try_and_get_and_verify_type(players_globals->pseudo_killed_unit_index, _object_mask_unit)) {
                if (optional_desired_spawn_location)
                    spawn_position = *optional_desired_spawn_location;
                vector3d_from_angle(&facing, facing_angle);
                object_set_position_direct(players_globals->pseudo_killed_unit_index, &spawn_position, &facing, global_up3d, 0, false);
                object_set_hidden(players_globals->pseudo_killed_unit_index, false);
                object_activate(players_globals->pseudo_killed_unit_index);
                reused = true;
                unit_index = players_globals->pseudo_killed_unit_index;
                players_globals->pseudo_killed_unit_index = NONE;
            } else {
                object_placement_data_new(&placement, unit_definition_index, NONE, 0);
                float spawn_angle = facing_angle;
                placement.variant_name = model_variant_index;
                placement.position = spawn_position;
                vector3d_from_angle(&placement.forward, spawn_angle);
                placement.up = *global_up3d;
                placement.creator_player_index = player_index;
                placement.creator_team_index = player->configuration.host.team_index;
                e_game_team team;
                game_globals_storage *globals = game_globals;
                if (globals->options.game_mode == _game_mode_multiplayer)
                    team = (e_game_team)(game_engine_has_teams() ? player->configuration.host.team_index : NONE);
                else
                    team = _campaign_team_default;
                real_rgb_color colors[4];
                bool valid;
                const s_player_appearance *appearance = &player->configuration.client.appearance;
                game_engine_get_change_colors(player_index, appearance, team, colors, &valid);
                if (valid) {
                    placement.change_color_override_mask |= 7;
                    memcpy(placement.change_color_overrides, colors, sizeof(colors));
                }
                if (globals->options.game_mode != _game_mode_campaign)
                    model_customization_get_overrides_for_placement(appearance, &placement);
                if (optional_desired_spawn_location)
                    placement.position = *optional_desired_spawn_location;
                facing = placement.forward;
                unit_index = object_new(&placement);
                if (unit_index == NONE)
                    continue;
                if (angles.yaw != 0.0f) {
                    players_spawn_set_angles(&angles, spawn_angle, angles.yaw);
                    unit_datum *unit = (unit_datum *)object_get(unit_index);
                    vector3d_from_euler_angles2d(&unit->unit.desired_aiming_vector, &angles);
                    facing = unit->unit.desired_aiming_vector;
                }
            }
            if (unit_index == NONE)
                continue;

            player_set_unit_index(player_index, unit_index);
            simulation_action_object_create(unit_index);
            simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_control_bit));
            player_set_facing(player_index, &facing);
            player_increment_control_context(player_index);
            long game_mode = game_globals->options.game_mode;
            if (game_mode == _game_mode_multiplayer) {
                game_engine_add_starting_equipment(unit_index);
            } else if (!reused) {
                scenario *scenario_definition = global_scenario;
                bool initial_spawn = !TEST_BIT(player->flags, _player_initial_spawn_bit);
                unsigned char initial_spawn_flag = initial_spawn;
                bool alternate_model = (player->campaign_player_slot) >= 0 && (player->campaign_player_slot) < 4 && (player->campaign_player_slot) != 0;
                const long &alternate_profile = alternate_model ? 2 : 0;
                const long &initial_profile = initial_spawn_flag != 0;
                long profile_index = initial_profile + alternate_profile;
                bool armed = false;
                if (initial_spawn_flag && !alternate_model && game_mode == _game_mode_campaign &&
                    players_get_active_and_in_game_count(true) > 1) {
                    for (long index = 0; index < scenario_definition->starting_profiles.count; ++index) {
                        const scenario_starting_profile *profiles =
                            (const scenario_starting_profile *)scenario_definition->starting_profiles.address;
                        if (strncmp(profiles[index].name, "chief_coop_respawn", sizeof(profiles[index].name)) == 0) {
                            profile_index = index;
                            break;
                        }
                    }
                }
                long last_profile = scenario_definition->starting_profiles.count - 1;
                if (profile_index > last_profile)
                    profile_index = last_profile;
                if (!initial_spawn_flag && TEST_BIT(scenario_definition->flags, _scenario_characters_use_weapons_from_previous_mission_bit)) {
                    long ordinal = 0;
                    c_player_data_iterator<player_datum> iterator;
                    iterator.begin(player_data);
                    while (iterator.next() && ordinal < 4) {
                        if (iterator.iterator.index == player_index) {
                            const s_campaign_armaments_player *persistent = &game_globals->options.campaign_armaments.player_armaments[ordinal];
                            if (persistent && players_arm_unit_from_persistent_campaign_data(persistent, unit_index))
                                armed = true;
                            break;
                        }
                        ++ordinal;
                    }
                }
                if (!armed && profile_index >= 0 && profile_index < scenario_definition->starting_profiles.count)
                    unit_add_starting_profile_equipment(unit_index, (short)profile_index, true, initial_spawn);
            }
            break;
        }
        }
        result = true;
    } while (false);
    if (result) {
        player->active_camo_duration_seconds = 0.0f;
        player->active_camo_activation_time = 0;
        player->sprint_timer = 0;
        player->sprint_decay_timer = 0;
        player->flags &= ~(FLAG(_player_is_tracked_target_bit) | FLAG(_player_is_locked_target_bit));
        {
            long user_index = NONE;
            for (;;) {
                if (player_index != NONE)
                    user_index = player_mapping_get_next_output_user(player_index, user_index);
                if (user_index == NONE)
                    break;
                chud_motion_sensor_invalidate(user_index);
                players_spawn_stop_screen_effect(user_index);
                observer_clear((s_observer *)&observer_get_globals()->observers[user_index]);
            }
            long grace_seconds = players_spawn_grace_period_seconds();
            player->recently_spawned_timer = (short)players_spawn_seconds_as_ticks(grace_seconds);
            player->dead_camera_target_player_index = NONE;
            player->recently_spawned_timer_is_initial_spawn = (char)((player->flags >> _player_initial_spawn_bit) & 1);
            if (game_globals->options.game_mode == _game_mode_campaign && TEST_BIT(player->flags, _player_initial_spawn_bit) &&
                player->campaign_player_slot != 0 && player->campaign_player_slot != 1) {
                c_player_data_iterator<player_datum> iterator;
                iterator.begin(player_data);
                while (iterator.next()) {
                    player_datum *other = iterator.get_datum();
                    long other_unit_index = other->unit_index;
                    if (other_unit_index != NONE && !TEST_BIT(other->flags, _player_initial_spawn_bit)) {
                        real_point3d other_position;
                        object_get_origin(other_unit_index, &other_position);
                        player_teleport_internal(player_index, other_unit_index, &other_position, true, true);
                        break;
                    }
                }
            }
            if (game_globals->options.game_mode == _game_mode_campaign && game_is_cooperative())
                player->flags |= FLAG(_player_play_coop_spawn_effect_bit);
            player->flags &= ~FLAG(_player_initial_spawn_bit);
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    if (result) PD_ADD(PM_SPAWNS, 1);
    PD_EVENT(PD_SPAWN, player_index & 0xffff, result, optional_desired_spawn_location != 0, optional_desired_facing != 0);
#endif
    return result;
}

static __forceinline bool players_coop_cinematic_in_progress()
{
    bool result = false;
    s_cinematic_globals_definition *cinematic = (s_cinematic_globals_definition *)cinematic_globals;
    if (cinematic)
        result = cinematic->cinematic_in_progress;
    return result;
}
static __forceinline e_vehicle_type players_coop_vehicle_get_type(long object_index)
{
    object_datum *object = object_get(object_index);
    vehicle_definition *definition = (vehicle_definition *)tag_get(0, object->definition_index);
    long result = _vehicle_type_none;
    for (long i = 0; i < k_vehicle_type_count; i++) {
        if (definition->physics_types[i].count != 0) {
            result = i;
            break;
        }
    }
    return (e_vehicle_type)result;
}
static __forceinline bool players_coop_all_players_endangered(unsigned long mask)
{
    bool result = true;
    c_player_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next()) {
        player_datum *player = iterator.get_datum();
        if (player->unit_index != NONE && !TEST_BIT(mask, (short)iterator.iterator.index)) {
            result = false;
            break;
        }
    }
    return result;
}
static __forceinline players_global_data *players_coop_globals_get()
{
    return players_globals;
}
// @address 0x1e92d0 players_coop_update_respawn
extern "C" void players_coop_update_respawn(long player_index)
{
    player_datum *player = player_get(player_index);
    if (player->single_player_respawn_timer > 0 && !players_coop_cinematic_in_progress())
        player->single_player_respawn_timer--;
    long ticks_per_second = game_time_globals->tick_rate;
    if (player->single_player_respawn_timer == 3 * ticks_per_second || player->single_player_respawn_timer == 2 * ticks_per_second ||
        player->single_player_respawn_timer == ticks_per_second)
        unspatialized_impulse_sound_new(((s_game_globals_player_information
            *)global_game_globals->player_information.address)->coop_countdown_sound.index, 1.0f);
    else if (player->single_player_respawn_timer == 1)
        unspatialized_impulse_sound_new(((s_game_globals_player_information *)global_game_globals->player_information.address)->coop_respawn_sound.index, 1.0f);
    long dangerous_unit_index = NONE;
    if (player->respawn_in_progress) {
        unsigned long endangered_players = 0;
        if (players_coop_cinematic_in_progress())
            players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_cinematic;
        else if (players_coop_globals_get()->scripted_dont_allow_respawning)
            players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_scripting;
        else if (!player->respawn_forced) {
            if (player->single_player_respawn_timer > 0)
                players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_waiting;
            else if (game_globals->game_lost)
                players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_game_lost;
            else if (any_unit_is_dangerous(&dangerous_unit_index))
                players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_combat;
            else {
                actor_endangering_player(true, true, &endangered_players);
                if (endangered_players && players_coop_all_players_endangered(endangered_players))
                    players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_enemies;
            }
        }
        if (players_coop_globals_get()->respawn_failure_reason == _player_respawn_failure_none) {
            long unit_index = NONE;
            real_point3d position;
            c_player_data_iterator<player_datum> iterator;
            iterator.begin(player_data);
            while (iterator.next()) {
                player_datum *other_player = iterator.get_datum();
                if (other_player->unit_index != NONE &&
                    !TEST_BIT(endangered_players, (short)iterator.iterator.index)) {
                    long ultimate_parent_index = other_player->unit_index;
                    long parent_index;
                    do {
                        parent_index = ultimate_parent_index;
                        ultimate_parent_index = object_get(ultimate_parent_index)->parent_object_index;
                    } while (ultimate_parent_index != NONE);
                    ultimate_parent_index = parent_index;
                    bool in_air = false;
                    if (ultimate_parent_index == other_player->unit_index) {
                        if (TEST_BIT(_object_mask_biped, object_get_type(other_player->unit_index)))
                            in_air = motor_system_in_airborne_state(other_player->unit_index);
                    } else if (TEST_BIT(_object_mask_vehicle, object_get_type(ultimate_parent_index))) {
                        vehicle_datum *vehicle = (vehicle_datum *)object_get(ultimate_parent_index);
                        if (players_coop_vehicle_get_type(ultimate_parent_index) != _vehicle_type_turret)
                            in_air = vehicle->vehicle.airborne_ticks > 0;
                    }
                    if (!in_air) {
                        unit_index = other_player->unit_index;
                        object_get_center_of_mass(unit_index, &position);
                    } else
                        players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_moving;
                }
            }
            if (unit_index != NONE && !TEST_BIT(player->flags, _player_left_game_bit) && TEST_BIT(player->flags, _player_active_in_game_bit) &&
                player->unit_index == NONE) {
                bool success = player_spawn(player_index, 0, 0);
                success = success && player_teleport(player_index, unit_index, true, &position);
                player->flags |= FLAG(_player_play_coop_spawn_effect_bit);
                if (!success) {
                    players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_can_not_find_valid_location;
                    if (player->unit_index != NONE) {
                        if (!(bool)((object_get(player->unit_index)->flags >> _object_in_limbo_bit) & 1))
                            object_set_in_limbo(player->unit_index, true);
                        player->failed_teleport_unit_index = player->unit_index;
                        player_set_unit_index(player_index, NONE);
                    }
                }
                player->respawn_in_progress = !success;
            }
        }
    } else if (game_globals->options.game_mode == _game_mode_campaign && players_joined_in_progress_and_waiting_to_respawn())
        players_coop_globals_get()->respawn_failure_reason = _player_respawn_failure_waiting_for_checkpoint;
}

t_player_data_allocation g_player_data_allocator;
t_players_globals_allocation g_players_globals_allocator;
t_player_mapping_globals_allocation g_player_mapping_globals_allocator;

