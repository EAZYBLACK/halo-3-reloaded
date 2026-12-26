#include "game/weapon_set_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// objectslibxbox/weapons.obj: from the records 0x98b50 0x99200 0x9a030 0x9a130 0x9a228 0xa05d8 0xc0500 0xc0898 0xc88e0 0xd8248 0xdf848 0xefcb8 0xfe428 0x100748 0x100858 0x1009f0 0x101498 0x110800 0x12bb80 0x12fd70 0x1301a8 0x1302f0 0x130378 0x3497f8 0x349888 0x349958 0x349a08 0x349bd8 0x349e00 0x34a1d8 0x34a308 0x34a6d8 0x34a880 0x34a978 0x34a9d8 0x34aa38 0x34ac10 0x34acb0 0x34ad70 0x34adc8 0x34ae28 0x34ae98 0x34b050 0x34b158 0x34b1b8 0x34b318 0x34b418 0x34b4c8 0x34b628 0x34b6b0 0x34b7d8 0x34b8c0 0x34b940 0x34ba40 0x34bac8 0x34bb00 0x34bc18 0x34bcf0 0x34bf00 0x34c250 0x34c410 0x34c730 0x34c9f8 0x34cbd0 0x34cd38 0x34cdf0 0x34cf10 0x34cfa8 0x34d090 0x34d358 0x34d3b8 0x34d410 0x34e188 0x34e2f8 0x34e3d8 0x34e498 0x34e510 0x34e608 0x34e700 0x34e840 0x34e8b8 0x34e9d8 0x34ea98 0x34eba0 0x350250 0x350348 0x3503e8 0x350678 0x3508a0 0x350958 0x350b88 0x350e30 0x351028 0x351120 0x3511e8 0x351268 0x3512d0 0x3513e8 0x351508 0x351588 0x3516c0 0x43a638
// @flags /TP /O2 /Oc
#include "game/game_simulation_types.h"
#include "math/matrix_math_types.h"
#include "objects/object_header.h"

#include "cseries/cseries_wrapped.h"
#include "items/weapon_definition_flags.h"
#include "items/weapon_definitions.h"
#include "math/power.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "animations/animation_id.h"
#include "objects/object_iterator.h"
#include "objects/object_datum.h"
#include "ai/weapon_datum_types.h"
#include "animations/animation_search_path_iterator.h"
#include "objects/object_placement.h"
#include "units/unit_control.h"
#include "units/unit_definitions.h"
#include "units/unit_types.h"
#include "units/action_request.h"
#include "math/real_math.h"
#include "math/point_math.h"
#include "animations/animation_manager_storage.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "units/motor_enums.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "game/game_globals_storage.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/game_engine_simulation_externs.h"

#include "motor/action_system.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "sound/game_sound.h"
#include "units/units.h"
#include "ai/actor_combat.h"
#include "effects/effects.h"
#include "game/aim_assist.h"
#include "game/game_engine_assault.h"
#include "game/game_engine_notifications.h"
#include "game/player_control.h"
#include "interface/first_person_weapons.h"
#include "items/items.h"
#include "models/model_types.h"
#include "effects/player_effects.h"
#include "game/player_machine.h"
#include "items/projectiles.h"
#include "items/weapons.h"
#if !defined(_XBOX) || defined(__clang__)
#include "items/hit_registration_trace.h"
#include "items/shot_delivery_trace.h"
#include "camera/camera_motion_setting.h"
#endif
#include "math/periodic_functions.h"
#include "math/random_math.h"
#include "motor/motor_system.h"
#include "units/motor_task.h"
#include "math/real_math_types.h"
#include "memory/tls_data_arrays.h"
#include "objects/damage.h"
#include "objects/damage_owner.h"
#include "physics/collisions.h"
#include "sound/sound_manager.h"
#include "game/game_globals.h"
#include "math/matrix_math.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "animations/animation_manager.h"
#include "game/players.h"
#include "objects/object_early_movers.h"
#include "motor/motor_animation.h"
#include "networking/network_configuration_types.h"
#include "ai/ai_sound_volume_types.h"
#include "ai/sound_types.h"
#include "items/weapon_interface_magazine_state_types.h"
#include "objects/weapon_first_person_interface_definition_types.h"
#include "ai/ai.h"
#include "cache/cache_file_globals.h"
#include "networking/network_configuration.h"
#include "physics/havok_component.h"
#include "physics/havok_component_class.h"
#include "physics/havok_component_datum_access.h"
#include "objects/object_header_access.h"
#include "tag_files/tag_groups.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "items/weapon_definition_access.h"
#include "math/real_constant_pool.h"
#include "ai/ai_math_constants.h"
#include "tag_files/tag_index.h"
#include "effects/effect_creation.h"
#include "camera/director.h"
#include "game/player_in_game_iterator.h"
#include "memory/static_arrays.h"
#include "math/random_math_range.h"
#include "cseries/bit_operations.h"
#include "objects/object_markers_inline.h"
#include "game/game_globals_inline.h"
#include "game/game_time_inline.h"
#include "cseries/bit_test.h"
#include "objects/object_type_access.h"
#include "math/real_math_trigonometry.h"
#include "game/game_variant_inline.h"
#include "tag_files/string_ids.h"

#include <new>
class c_tag_index;
struct effect_vector_field;
// @address 0xab050 ?rotate_vector_about_axis@@YAPATreal_vector3d@@PAT1@PBT1@MM@Z
// @address 0x1b3580 ?sound_stop_impulse@@YAXJ@Z
// @address 0x163950 ?weapon_get_deterministic_first_person_animation_duration_ticks@@YAFJJF@Z
// @address 0x366550 ?weapon_magazine_set_state@@YAXJFF@Z
// @address 0x451548 simulation_weapon_prepare_for_interruption
// @address 0xb03b8 ?weapon_reloading@@YA_NJJPAF@Z
// @address 0x3642b0 ?weapon_trigger_can_begin_charging@@YA_NJF@Z
// @address 0xaa000 ?weapon_is_tracking@@YA_NJ@Z
// @address 0xef6a0 ?playing@c_animation_channel@@QBA_NXZ
// @address 0x110610 ?weapon_is_dual_wielded@@YA_NJ@Z
// @address 0x140118 ?weapons_aim_assist_targeting_is_valid_for_plasma_pistol_lock@@YA_NPBUs_aim_assist_targeting_result@@@Z
// @address 0x1402e8 ?weapon_get_rounds_inventory@@YAJJJ_N@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0x332608 ?object_try_and_get_unsafe_and_verify_type@@YAPAXJK@Z
// @address 0xd8700 ?weapon_estimate_time_to_target@@YAMJFM@Z
// @address 0x110720 ?weapon_barrel_recover@@YAXJF_N@Z
// @address 0x361798 ?weapon_is_age_based@@YA_NJ@Z
// @address 0x364790 ?weapon_barrel_finish_recover@@YAXJF@Z
// @address 0x366220 ?weapon_barrel_start_ejection_port@@YAXJF_N@Z
// @address 0x366d08 ?weapon_update_first_person_emulation@@YA_NJ@Z
// @address 0x8298b0 ?g_network_configuration@@3Us_network_configuration@@A
// @address 0x3672c0 ?weapon_can_be_stowed@@YA_NJJ@Z
// @address 0x3673e0 ?weapon_stow@@YAXJJ@Z
// @address 0x3671a8 ?weapon_is_depleted@@YA_NJ@Z
// @address 0x361dd8 ?weapon_barrel_can_fire_this_tick@@YA_NJFPIA_N00@Z
// @address 0x35f6d0 ??1c_animation_manager@@QAA@XZ
// @address 0x360c48 ?weapon_is_zoomable@@YA_NJ@Z
// @address 0xa8fd8 ?weapon_compute_movement_penalty@@YAMJ_N0@Z
// @address 0x13baf0 ?weapon_rotate_zoom_level@@YAFJF@Z
// @address 0x140260 ?weapon_send_message_to_unit@@YAXJW4e_unit_messages@@@Z
// @address 0x360f28 weapon_stop_reload
// @address 0x362c10 ?weapon_magazine_finish_reload@@YAXJF_N@Z
// @address 0xf2a78 ?object_wake@@YAXJ@Z
// @address 0x366128 ?projectile_distribute@@YAXPATreal_vector3d@@0FMFF@Z
// @address 0x2a13c0 ?set_goal@c_animation_manager@@QAA_NJJJJJK@Z
// @address 0x33b840 ?unit_handle_weapon_state_change@@YAXJJJ@Z
// @address 0x3662c0 ?weapon_set_state@@YA_NJJ_N@Z
// @address 0x366830 ?weapon_setup_first_person_emulation@@YA_NJJ@Z
// @address 0x29fd70 ?find_impulse_or_state_animation_id@c_animation_manager@@QBA?AVc_animation_id@@JJJ@Z
// @address 0x129ec8 ?weapon_definition_get_first_person_interface_by_character@@YAPBUweapon_first_person_interface_definition@@PBUweapon_definition@@J@Z
// @address 0x3c0d40 ?simulation_action_weapon_state_update@@YAXJ@Z
// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z
// @address 0x362aa8 ?weapon_magazine_execute_reload@@YAXJF@Z
// @address 0x120960 ?object_detach@@YAXJ@Z
// @address 0x361588 ?weapon_get_trigger_position@@YA_NJFPATreal_point3d@@@Z
// @address 0xd0328 ?weapon_set_initial_rounds_from_scenario_weapon@@YAXJPBUs_scenario_weapon@@@Z
// @address 0x1206c8 ?weapons_fire_barrels@@YAXXZ
// @address 0x35f8e0 ?weapon_new@@YA_NJPAUobject_placement_data@@PA_N@Z
// @address 0x3600b0 ?weapon_barrel_add_fire_error@@YAXJJ@Z
// @address 0x3605b0 ?weapon_ready@@YAXJ_N0@Z
// @address 0x360758 ?weapon_put_away@@YA_NJ_N0@Z
// @address 0x360b88 ?weapon_can_be_fired@@YA_NJ@Z
// @address 0x360d70 ?weapon_reload@@YA_NJJ@Z
// @address 0x361090 ?weapon_steal_goodies@@YAXJJ@Z
// @address 0x3611f0 ?weapon_set_total_rounds@@YAXJPAF@Z
// @address 0x3613a0 ?weapon_set_current_amount@@YAXJM@Z
// @address 0x3616b0 ?weapon_report_kill@@YAXJJ@Z
// @address 0x362128 ?weapon_barrel_check_for_reload@@YA_NJJ@Z
// @address 0x3628d0 ?weapon_magazine_start_or_continue_reload@@YA_NJF@Z
// @address 0x362e80 ?weapon_trigger_fully_charged@@YAXJF@Z
// @address 0x3641d0 ?weapon_trigger_recover@@YAXJF_N@Z
// @address 0x364370 ?weapon_trigger_begin_tracking@@YAXJF@Z
// @address 0x3645d8 ?weapon_trigger_begin_charging@@YAXJF@Z
// @address 0x364970 ?weapon_reset@@YAXJ@Z
// @address 0x367460 ?weapon_should_set_targeting_data@@YA_NJPAUs_projectile_targeting_data@@@Z
// @address 0xeb2b8 ??0c_animation_channel@@QAA@XZ
// @address 0x29f528 ??0c_animation_manager@@QAA@XZ
// @address 0x29f658 ?reset_graph@c_animation_manager@@QAA_NJJ_N@Z
// @address 0xfd590 ?setup_animation_channel_by_index@c_animation_manager@@QBA_NPAVc_animation_channel@@Vc_animation_id@@K@Z
// @address 0xef630 ?update_animation_channel@c_animation_manager@@QBA_NPAVc_animation_channel@@P6AXPBUs_animation_event_data@@J@ZJ@Z
// @address 0x2451d0 ?effect_stop@@YAXJ_N@Z
// @address 0xe8210 ?unit_get_weapon_dual_error_theta@@YAMJJ@Z
// @address 0x3643e8 ?weapon_trigger_begin_locked@@YAXJF@Z
// @address 0x3644e0 ?weapon_trigger_begin_locking@@YAXJF@Z
#include "cseries/crt_xdk.h"
#include <math.h>
#include <string.h>
/* object headers and the object header array (object_header_data): as tu/objectslibxbox/motor_animation.cpp declares them */

#include "math/real_math_constants.h"
// @address 0x3b08c k_real_math_origin3d


/* tag instances: the definition pointer is at +4 (each use casts it to its definition type) */


/* the object datum: the fields these functions use; tu/objectslibxbox/units.cpp's unit_datum names the same offsets 0x10, 0x9a, 0x25a and 0x260 */




/* one ammunition item a magazine accepts (its rounds and the item's definition) */
typedef char weapons_magazine_tag_stride[(sizeof(void *) != 4 || sizeof(weapon_magazine_definition) == 0x80) ? 1 : -1];
typedef char weapons_trigger_tag_stride[(sizeof(void *) != 4 || sizeof(weapon_trigger_definition) == 0x90) ? 1 : -1];
typedef char weapons_barrel_tag_stride[(sizeof(void *) != 4 || sizeof(weapon_barrel_definition) == 0x134) ? 1 : -1];
typedef char weapons_ready_damage_index[(sizeof(void *) != 4 || offsetof(weapon_definition, ready_damage_effect) == 0x1e0) ? 1 : -1];
typedef char weapons_aged_effect_index[(sizeof(void *) != 4 || offsetof(weapon_definition, aged_effect) == 0x4ac) ? 1 : -1];


#include "objects/object_definitions.h"

#include "units/biped_definitions.h"

/* the owner unit: its player, seat, and weapons, as tu/objectslibxbox/units.cpp's unit_datum places them */


#include "animations/animation_event_data.h"


#include "scenario/scenario_weapon_types.h"

#include "units/unit_messages.h"


/* the interface (hud) state of one weapon */
#include "items/weapon_interface_state_types.h"

/* the timer definitions and the game-time globals weapon_trigger_get_charged_fraction reads */


/* the slot array of an object datum weapon_magazine_is_reloading reads: 0x18-byte slots at 0x234 */

/* the aim targeting and the game-time reads weapon_owner_autoaimed_on_lockable_target and weapon_tracked_on_something_trackable use */
#include "models/model_target_types.h"

#include "camera/director_globals_types.h"



#include "simulation/game_interface/simulation_game_projectiles.h"


/* object globals (tls object_header_data sibling slot): warthog chaingun light state at +0x24a */
#include "objects/object_runtime_globals_types.h"
#include "objects/object_runtime_tls.h"


/* ---- weapon_barrel_fire: callees and the inlined helpers it expands ---- */


#include "game/game_engine_scoring_globals.h"

#include "interface/chud/chud_persistent_global_data.h"

#include "items/weapon_fire_types.h"

#include "items/projectile_definitions.h"

#include "units/vehicle_definitions.h"

#include "ai/actor_datum.h"

#include "items/projectile_types.h"

// match: 0x364a78: spelling these accesses through projectile_datum::projectile flips the error-axis rotate FP load order (lfs 240/244/248(r1), 27 words)
struct weapons_create_projectile : public object_datum, public _projectile_datum
{
    using _projectile_datum::flags;
};
typedef char weapons_create_projectile_size[(sizeof(weapons_create_projectile) == sizeof(projectile_datum)) ? 1 : -1];
typedef char weapons_create_projectile_flags_offset[(sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, flags) == 0x160))) ? 1 : -1];
typedef char weapons_create_projectile_parent_offset[(sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, ignore_object_index) == 0x174))) ? 1 : -1];
typedef char weapons_create_projectile_weapon_offset[(sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, weapon_index) == 0x184))) ? 1 : -1];
typedef char weapons_create_projectile_collision_object_offset[
    (sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, simulation_collision_object_index) == 0x188))) ? 1 : -1];
typedef char weapons_create_projectile_collision_node_offset[
    (sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, simulation_collision_object_node_index) == 0x18c))) ? 1 : -1];
typedef char weapons_create_projectile_collision_position_offset[
    (sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, simulation_collision_object_position) == 0x190))) ? 1 : -1];
typedef char weapons_create_projectile_damage_offset[(sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, damage_scale) == 0x1d8))) ? 1 : -1];
typedef char weapons_create_projectile_shot_offset[(sizeof(void *) != 4 || ((offsetof(weapons_create_projectile, shot_id) == 0x1f4))) ? 1 : -1];


#include "objects/damage_data.h"
#include "items/weapon_control_flags.h"
#include "units/unit_seat_flags.h"
#include "motor/state_change_flag_bits_types.h"
#include "effects/effect_deterministic_types.h"
#include "game/director_perspective_types.h"
#include "items/weapon_part_index_types.h"

// match: 0x364a78: the owner player/actor/targeting reads before the gunner walk and the primary-weapon
// lookup read through this view; spelling all of them through unit_datum::unit recolors fr0/fr10-fr13 in the
// error-axis rotate (27 words); the primary-weapon lookup through owner->unit drops 28 bytes of reloads.
struct weapons_unit_datum_flat_view : public object_datum, public _unit_datum {};
typedef char weapons_flat_view_size[(sizeof(weapons_unit_datum_flat_view) == sizeof(unit_datum)) ? 1 : -1];








// @address 0x22578 k_weapon_pitch_throttling_constants
// @address 0x22578 k_real_zero_storage

/* game time (tls game_time_globals) and game globals (tls tls_game_globals()): the fields these functions use */


/* Initialize the base fields of an animation channel. */
static __forceinline void weapons_initialize_base(c_channel_base *channel)
{
    channel->m_parent_slider_index = -1;
    channel->m_parent_slider_type = _mixing_board_parent_slider_unused;
    channel->m_initialized = true;
    channel->clear();
}
/* Set a channel frame position from authored time. */
// match: 0x10e2f0: c_channel_base::get_animation with an unsigned index test; valid()'s signed test swaps two adds in weapon_update.
static __forceinline const c_model_animation *channel_animation_lookup(const c_channel_base *channel)
{
    const c_model_animation *animation = 0;
    if ((unsigned short)channel->m_animation_id.m_index < 0x8000) {
        const c_model_animation_graph *graph = TAG_GET('jmad', const c_model_animation_graph, channel->m_graph_index);
        animation = graph->get_animation(channel->m_animation_id);
    }
    return animation;
}
static __forceinline void weapons_set_frame_position_from_authored_time(c_animation_channel *channel, float authored_time)
{
    (channel)->set_frame_position(authored_time * channel->get_authored_rate());
}
/* initialization followed by disabling the channel,
   which this unit expands into the manager destructor and calls out of line
   in weapon_update_first_person_emulation */
static __forceinline void weapons_inl_channel_destroy(c_animation_channel *channel)
{
    (channel)->initialize();
    weapons_initialize_base(channel);
    channel->m_initialized = false;
}
static __forceinline bool entry_valid(const c_animation_channel *entry)
{
    return entry->m_initialized != 0 && entry->m_graph_index != -1 && (unsigned short)entry->m_animation_id.m_index < 0x8000;
}


static __forceinline weapon_datum *weapon_get(long object_index)
{
    return (weapon_datum *)object_header_get(object_index)->datum;
}
static __forceinline long seat_object(long unit_index, long seat)
{
  weapon_datum *unit = weapon_get(unit_index);
  long seat_index = ((unit_datum *)unit)->unit.current_weapon_indices[seat];
  long result = -1;
  if (seat_index != -1)
    result = ((unit_datum *)unit)->unit.weapon_object_indices[seat_index];
  return result;
}


static __forceinline weapon_magazine_definition *magazine_definition_get(weapon_definition *definition, long magazine_index)
{
    return &((weapon_magazine_definition *)definition->magazines.address)[magazine_index];
}
static __forceinline weapon_barrel *weapon_barrel_get(weapon_datum *weapon, long barrel_index)
{
    return &weapon->barrels[barrel_index];
}
static __forceinline weapon_trigger_definition *trigger_definition_get(weapon_definition *definition, long trigger_index)
{
    return &definition->triggers[trigger_index];
}

static __forceinline long weapon_owner_unit_index_get(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    long result = -1;
    if (weapon->item.inventory_state)
        result = weapon->item.inventory_unit_index;
    return result;
}
static __forceinline float real_floor(float value)
{
    return (float)floor((double)value);
}
static __forceinline bool campaign_skull_available(long flavor)
{
    unsigned long skulls = game_is_campaign() ? tls_game_globals()->options.campaign_active_primary_skulls : 0;
    return ((skulls >> flavor) & 1) != 0;
}


static __forceinline long weapons_pitch_active_barrel_index(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    long barrel_index;
    for (barrel_index = definition->barrel_count - 1; barrel_index >= 0; barrel_index--) {
        if (weapon_barrel_get(weapon, barrel_index)->state == _barrel_state_firing)
            break;
    }
    if (barrel_index == -1)
        barrel_index = _weapon_barrel_primary;
    return barrel_index;
}

static __forceinline long weapons_pitch_throttling_active_barrel_index(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    long barrel_index = definition->barrel_count - 1;
    if (barrel_index >= 0) {
        unsigned char *active = (unsigned char *)&weapon->barrels[barrel_index].state;
        do {
            if (*active == 1)
                break;
            barrel_index--;
            active -= sizeof(weapon_barrel);
        } while (barrel_index >= 0);
    }
    if (barrel_index == -1)
        barrel_index = _weapon_barrel_primary;
    return barrel_index;
}

// @address 0xa8928 ?weapon_get_pitch_throttling@@YAMJ@Z
float weapon_get_pitch_throttling(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    long barrel_index = weapons_pitch_throttling_active_barrel_index(weapon_index);
#if defined(_XBOX) && !defined(__clang__)
    // match: 0xa8928: 130.0f and 0.0f are read off one k_weapon_pitch_throttling_constants base held in r30;
    // plain literals load a base per constant and the function grows by 12 bytes
    float result = k_weapon_pitch_throttling_constants[7594];
#else
    float result = 130.0f;
#endif
    if (definition->barrel_count > barrel_index) {
        weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
#if defined(_XBOX) && !defined(__clang__)
        float zero = k_weapon_pitch_throttling_constants[0];
#else
        float zero = 0.0f;
#endif
        double exponent = barrel_definition->pitch_error_power;
        if (exponent == zero)
            exponent = 1.0;
        float t = (float)pow(barrel->current_error, (float)exponent);
        float pitch_min = barrel_definition->min_error_pitch_rate;
        if (pitch_min == zero)
#if defined(_XBOX) && !defined(__clang__)
            pitch_min = k_weapon_pitch_throttling_constants[7594];
#else
            pitch_min = 130.0f;
#endif
        float pitch_max = barrel_definition->full_error_pitch_rate;
        if (pitch_max == zero)
#if defined(_XBOX) && !defined(__clang__)
            pitch_max = k_weapon_pitch_throttling_constants[7594];
#else
            pitch_max = 130.0f;
#endif
        result = pitch_min + (pitch_max - pitch_min) * t;
    }
    return result;
}

float weapon_compute_movement_penalty(long weapon_index, bool forward, bool zoomed)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    float penalty = forward ? definition->forward_movement_penalty : definition->sideways_movement_penalty;
    long penalty_type = definition->movement_penalty_mode;
    if (penalty_type != _weapon_movement_penalty_when_zoomed) {
        if (penalty_type == _weapon_movement_penalty_when_zoomed_or_reloading && weapon_reloading(weapon_index, -1, 0) && !zoomed)
            penalty = 0.0f;
    } else if (!zoomed) {
        penalty = 0.0f;
    }
    return penalty;
}

bool weapon_is_melee_only(long weapon_index)
{
    bool result = false;
    if (weapon_index != -1) {
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        result = definition->m_flags.test(_weapon_melee_only_bit);
    }
    return result;
}

float weapon_get_zoom_magnification(long weapon_index, short zoom_level)
{
    float magnification = 1.0f;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (zoom_level >= 0 && zoom_level < definition->zoom_level_count) {
        float zoom_fraction = definition->zoom_level_count > 1 ? (float)zoom_level / (float)(definition->zoom_level_count - 1) : 0.0f;
        float minimum = definition->zoom_magnification_minimum > 0.0f ? definition->zoom_magnification_minimum : 1.0f;
        float maximum = definition->zoom_magnification_maximum > 0.0f ? definition->zoom_magnification_maximum : 1.0f;
        magnification = minimum * power(maximum / minimum, zoom_fraction);
    }
    return magnification;
}

bool weapon_is_tracking(long weapon_index)
{
  bool result = false;
  weapon_datum *object = (weapon_datum *)object_header_get(weapon_index)->datum;
  weapon_definition *definition = weapon_definition_get(object->definition_index);
  for (long i = 0; i < definition->trigger_count; i++) {
    char state = object->triggers[i].state;
    if (state == _trigger_state_tracking || state == _trigger_state_safe_tracking || state == _trigger_state_locking || state == _trigger_state_locked || state == _trigger_state_charged && definition->weapon_tracking_type)
      result = true;
  }
  return result;
}


bool weapon_reloading(long weapon_index, long magazine_index, short *out_reload_timer)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;
    short rounds = -1;
    for (long index = 0; index < definition->magazines.s_tag_block::count; index++)
    {
        if ((magazine_index == -1 || magazine_index == index) &&
            weapon_magazine_is_reloading(weapon_index, (short)index, &rounds))
        {
            result = true;
            break;
        }
    }
    if (out_reload_timer)
        *out_reload_timer = rounds;
    return result;
}

float weapon_estimate_time_to_target(long weapon_index, short barrel_index, float target_distance)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    float result = 0.0f;
    if (barrel_index >= 0 && barrel_index < definition->barrel_count) {
        weapon_barrel_definition *barrel = &definition->barrels[barrel_index];
        if (barrel->projectile_index != -1)
            result = projectile_estimate_time_to_target(barrel->projectile_index, target_distance);
    }
    return result;
}

// 0xd8248

static __forceinline weapon_trigger *weapon_get_trigger(weapon_datum *weapon, short trigger_index)
{
    return &weapon->triggers[trigger_index];
}

void weapon_owner_update(long weapon_index, c_flags<e_weapon_control_flags, unsigned short, 8> control_flags, float primary_trigger)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon->control_flags = control_flags.get_unsafe();
    weapon->primary_trigger = (unsigned char)(primary_trigger * 255.0f);
    if (definition->trigger_count > 0) {
        weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, 0);
        weapon_trigger *trigger = weapon_get_trigger(weapon, 0);
        if (trigger_definition->behavior == _weapon_trigger_behavior_latch_rocket_launcher && trigger->state != _trigger_state_locked) {
            long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
            if (owner_unit_index != -1) {
                unit_datum *unit = (unit_datum *)weapon_get(owner_unit_index);
                long target_index;
                char model_target_index;
                if (unit->unit.player_index != -1 &&
                    ::weapon_owner_autoaimed_on_lockable_target(owner_unit_index, (long *)(&target_index), (char *)(&model_target_index)))
                {
                    weapon->tracked_object_index = target_index;
                    weapon->tracked_model_target_index = model_target_index;
                    weapon->tracked_object_last_target_acquisition_time = game_time_globals->time;
                }
            }
        }
        if (definition->weapon_tracking_type == _weapon_tracking_type_human && trigger_definition->behavior == _weapon_trigger_behavior_latch) {
            long projectile_owner_index = ::weapon_get_projectile_owner_unit_index(weapon_index);
            if (projectile_owner_index != -1 && ((unit_datum *)weapon_get(projectile_owner_index))->unit.player_index != -1)
                object_wake(weapon_index);
        }
    }
    if (control_flags.get_unsafe() & (FLAG(_weapon_control_power_toggle_bit) | FLAG(_weapon_control_primary_trigger_bit) | FLAG(_weapon_control_secondary_trigger_bit) |
            FLAG(_weapon_control_primary_predicted_trigger_bit) | FLAG(_weapon_control_secondary_predicted_trigger_bit) | FLAG(_weapon_control_zoomed_bit) |
            FLAG(_weapon_control_tertiary_weapon_bit)))
        object_wake(weapon_index);
}

inline bool c_animation_channel::playing() const
{
    bool result = entry_valid(this) && (m_playback_flags.get_unsafe() & FLAG(_animation_playback_autoplay_bit)) != 0 && (m_state_flags.get_unsafe() & FLAG(_animation_state_paused_bit)) == 0 &&
        (m_state_flags.get_unsafe() & FLAG(_animation_state_playback_complete_bit)) == 0;
    return result;
}

bool weapon_is_support_weapon_or_must_be_readied(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    return definition->m_flags.test(_weapon_support_bit) || definition->m_flags.test(_weapon_must_be_readied_bit);
}






#define WEAPONS_UPDATE_TRIGGER_SET_STATE(weapon_index, trigger_index, state_val, timer_val) \
    do { \
        weapon_datum *weapon = (weapon_datum *)object_get(weapon_index); \
        weapon->triggers[trigger_index].state_timer = (timer_val); \
        weapon->triggers[trigger_index].state = (signed char)(state_val); \
    } while (0)

#define WEAPONS_UPDATE_TRIGGER_SET_STATE_H(weapon_index, trigger_index, state_val, timer_val) \
    do { \
        object_header_datum *header = object_header_get(weapon_index); \
        weapon_datum *weapon = (weapon_datum *)header->datum; \
        weapon_datum *weapon2 = (weapon_datum *)header->datum; \
        weapon->triggers[trigger_index].state_timer = (timer_val); \
        weapon2->triggers[trigger_index].state = (signed char)(state_val); \
    } while (0)

static __forceinline void weapons_update_trigger_overcharged(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    switch (trigger_definition->overcharged_action) {
    case _weapon_trigger_overcharged_action_explodes:
        weapon_detonate(weapon_index);
        break;
    case _weapon_trigger_overcharged_action_fire:
        weapon_trigger_release_charge(weapon_index, trigger_index);
        break;
    }
}


static __forceinline void weapons_inl_reload_clear_empty_click_bit(long weapon_index, short barrel_index)
{
    if (barrel_index < 0)
        return;
    if (barrel_index >= k_weapon_barrel_count)
        return;
    weapon_barrel *barrel = weapon_barrel_get(weapon_get(weapon_index), barrel_index);
    if (barrel->state == _barrel_state_firing)
        return;
    barrel->flags &= ~FLAG(_weapon_barrel_did_empty_click_bit);
}

static __forceinline void weapons_inl_reload_set_fire_bit(long weapon_index, short barrel_index, bool set)
{
    if (barrel_index == -1)
        return;
    weapon_barrel *barrel = weapon_barrel_get(weapon_get(weapon_index), barrel_index);
    if (set)
        barrel->flags |= FLAG(_weapon_barrel_fire_bit);
    else
        barrel->flags &= ~FLAG(_weapon_barrel_fire_bit);
}


static __forceinline void weapons_barrel_idle(long weapon_index, short barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    weapon_barrel *barrel = &weapon->barrels[barrel_index];
    barrel->firing_idle_ticks = 0;
    barrel->fire_count = 0;
    barrel->state = _barrel_state_idle;
    if (!test_bit(barrel_definition->flags, _weapon_barrel_dont_clear_fire_after_recovering_bit)) {
        if (barrel_index != -1) {
            weapon_barrel *fire_barrel = weapon_barrel_get(weapon_get(weapon_index), barrel_index);
            fire_barrel->flags &= ~FLAG(_weapon_barrel_fire_bit);
        }
    }
}

static void weapon_handle_primary_frame_event(long weapon_index);
static void weapon_handle_state_finished(long weapon_index, bool looping);

// @address 0x10e2f0 ?weapon_update@@YA_NJ@Z
bool weapon_update(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool dual_wielded = weapon_is_dual_wielded(weapon_index);
    float dual_error_theta = unit_get_weapon_dual_error_theta(weapon_owner_unit_index_get(weapon_index), weapon_index);
    bool weapon_disabled = false;
    long player_index = -1;
    bool result = false;

    if (bit_test(weapon->item.object.physics_flags, _object_has_havok_shape_phantoms_bit) && weapon->item.object.havok_component_index != -1) {
        c_havok_component *havok_component = havok_component_get(weapon->item.object.havok_component_index);
        havok_component_update_phantoms(havok_component, true);
        result = true;
    }

    if (definition->m_flags.test(_weapon_uses_old_dual_weapon_error_bit))
        dual_error_theta = dual_wielded ? 1.0f : 0.0f;

    long projectile_owner_unit_index = weapon_get_projectile_owner_unit_index(weapon_index);
    if (projectile_owner_unit_index != -1) {
        unit_datum *owner_unit = (unit_datum *)weapon_get(projectile_owner_unit_index);
        if (owner_unit->unit.player_index != -1)
            player_index = owner_unit->unit.player_index;
    }

    if (weapon->tracked_object_index != -1) {
        object_datum *target = (object_datum *)object_try_and_get_and_verify_type(weapon->tracked_object_index, _object_mask_all);
        if (!target || bit_test(target->damage_flags, _object_dead_bit))
            weapon->tracked_object_index = -1;
    }

    result |= weapon_update_first_person_emulation(weapon_index);

    if ((unsigned short)weapon_get(weapon_index)->item.object.animation.offset != 0xffff) {
        c_animation_manager *animation_manager = (c_animation_manager *)((char *)weapon + (short)weapon->item.object.animation.offset);
        const c_model_animation *state_animation = channel_animation_lookup(&animation_manager->m_state_channel);
        const c_animation_channel *state_channel = animation_manager->get_state_channel();
        animation_manager->update_state_animation(object_animation_callback, weapon_index, 0, 0, 0);
        const c_flags<e_animation_frame_event_types, unsigned short, 13> &event_flags = state_channel->get_event_flags();
        if (event_flags.test(_animation_frame_event_primary_key_frame_bit)) {
            weapon_handle_primary_frame_event(weapon_index);
        } else {
            bool reached_end = state_channel->reached_last_frame();
            bool looping = state_animation && state_animation->frame_count > 1;
            if (reached_end || !looping)
                weapon_handle_state_finished(weapon_index, looping);
        }
        if (state_channel->valid() && state_channel->playing() && state_animation->frame_count > 1)
            result = true;
    }

    if (!weapon->weapon_flags.test(_weapon_turned_on_bit)) {
        if (weapon->turn_on_timer != 0)
            weapon->turn_on_timer--;
        else
            weapon->weapon_flags.set(_weapon_turned_on_bit, true);
        result = true;
    }

    if (!weapon->weapon_flags.test(_weapon_ready_for_use_bit)) {
        if (weapon->ready_for_use_timer != 0)
            weapon->ready_for_use_timer--;
        else
            weapon->weapon_flags.set(_weapon_ready_for_use_bit, true);
        result = true;
    }

    // match: 0x10e2f0: volatile parent read keeps the parent load in place in the caller.
    const volatile datum_index &parent_object_index = weapon->item.object.parent_object_index;
    if (definition->m_flags.test(_weapon_detonates_when_dropped_bit) && parent_object_index == -1
        && bit_test(weapon->item.object.flags, _object_connected_to_map_bit))
        item_detonate(weapon_index);

    if ((weapon->control_flags & FLAG(_weapon_control_power_toggle_bit)) != 0) {
        SET_BIT(weapon->flags, _weapon_power_changing_bit, false);
        if (weapon->desired_power == 0.0f)
            weapon->desired_power = 1.0f;
        else
            weapon->desired_power = 0.0f;
    }

    if (weapon->current_power != weapon->desired_power) {
        bool turning_on = weapon->current_power < weapon->desired_power;
        if (!weapon->weapon_flags.test(_weapon_power_changing_bit)) {
            long effect_index = turning_on ? definition->weapon_power_on_effect : definition->weapon_power_off_effect;
            if (effect_index != -1)
                weapon_effect_new(weapon_index, -1, effect_index, 0.0f, 0.0f);
            weapon->weapon_flags.set(_weapon_power_changing_bit, true);
        }
        if (turning_on) {
            weapon->current_power += definition->runtime_weapon_power_on_velocity * game_tick_length();
            weapon->current_power = weapon->current_power > weapon->desired_power ? weapon->desired_power : weapon->current_power;
        } else {
            weapon->current_power -= definition->runtime_weapon_power_off_velocity * game_tick_length();
            weapon->current_power = MAX(weapon->current_power, weapon->desired_power);
        }
        result = true;
    }

    if (weapon->heat > 0.0f) {
        bool barrel_active = false;
        bool barrel_heats = false;
        bool block_heat_loss = false;
        for (short barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
            weapon_barrel *barrel = &weapon->barrels[barrel_index];
            weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
            if (barrel->state == _barrel_state_firing || barrel->fire_count != 0) {
                barrel_active = true;
                if (barrel_definition->heat_generated_per_round > 0.0f)
                    barrel_heats = true;
            }
        }
        if (weapon->heat >= definition->heat_overheated_threshold) {
            if ((unsigned short)definition->weapon_type == _weapon_type_spartan_laser && barrel_active && barrel_heats) {
                block_heat_loss = true;
            } else if (!weapon->weapon_flags.test(_weapon_overheated_bit)) {
                weapon->weapon_flags.set(_weapon_overheated_bit, true);
                long owner_index = weapon_owner_unit_index_get(weapon_index);
                if (owner_index != -1)
                    unit_unzoom(owner_index, false);
                if ((short)(unsigned short)definition->weapon_type == _weapon_type_plasma_pistol || (short)(unsigned short)definition->weapon_type == _weapon_type_spartan_laser) {
                    if (weapon->weapon_flags.test(_weapon_overheat_recoil_bit))
                        weapon->weapon_flags.set(_weapon_overheat_recoil_bit, false);
                }
                weapon_send_message_to_unit(weapon_index, _unit_message_weapon_overheating);
                damage_effect_new_on_weapon(weapon_index, definition->overheated_damage_effect);
            }
        }
        if (!block_heat_loss && weapon->overcharged <= 0.0f) {
            float loss_rate = (weapon->weapon_flags.test(_weapon_overheated_bit) && definition->overheated_heat_loss_per_second > 0.0f)
                ? definition->overheated_heat_loss_per_second
                : definition->heat_loss_per_second;
            float heat_delta = loss_rate * game_tick_length();
            if (definition->age_heat_recovery_penalty > 0.0f)
                heat_delta *= 1.0f - weapon_get_age(weapon_index) * definition->age_heat_recovery_penalty;
            weapon->heat -= heat_delta;
            if (weapon->heat < 0.0f)
                weapon->heat = 0.0f;
            if (weapon->weapon_flags.test(_weapon_overheated_bit) && !weapon->weapon_flags.test(_weapon_overheated_exit_bit)) {
                short exit_ticks = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, _string_id_global__o_h_exit, 1);
                exit_ticks = MAX(exit_ticks, 1);
                if (weapon->heat - (float)exit_ticks * heat_delta <= definition->heat_recovery_threshold) {
                    weapon->weapon_flags.set(_weapon_overheated_exit_bit, true);
                    weapon_send_message_to_unit(weapon_index, _unit_message_weapon_overheated_exit);
                }
            }
        }
        if (weapon->weapon_flags.test(_weapon_overheated_bit) && weapon->heat < definition->heat_recovery_threshold) {
            weapon->weapon_flags.set(_weapon_overheated_bit, false);
            weapon->weapon_flags.set(_weapon_overheated_exit_bit, false);
        }
        result = true;
    }

    if (definition->overheated_effect != -1) {
        bool want_effect = weapon->weapon_flags.test(_weapon_overheated_bit) && weapon->item.inventory_state != _item_inventory_state_hidden;
        bool has_effect = weapon->overheated_effect_index != -1;
        if (want_effect != has_effect) {
            if (want_effect) {
                weapon->overheated_effect_index = weapon_effect_new(weapon_index, -1, definition->overheated_effect, 0.0f, 0.0f);
            } else {
                effect_delete_internal(weapon->overheated_effect_index, true);
                weapon->overheated_effect_index = -1;
            }
        }
    }

    weapon->overcharged = 0.0f;

    if (weapon->weapon_disabled_by_reload_timer > 0) {
        weapon->weapon_disabled_by_reload_timer--;
        result = true;
    }

    if (weapon->state_timer > 0) {
        weapon->state_timer--;
        result = true;
    }

    if (weapon->predicted_delay_timer != 0) {
        weapon->predicted_delay_timer--;
        if (weapon->predicted_delay_timer == 0) {
            weapon_datum *w = weapon_get(weapon_index);
            weapon_definition *def = weapon_definition_get(w->definition_index);
            w->age = w->delayed_age;
            for (short magazine_index = 0; magazine_index < def->magazines.s_tag_block::count; magazine_index++) {
                weapon_magazine *magazine = &w->magazines[magazine_index];
                magazine->rounds_loaded = magazine->rounds_loaded_delayed;
                magazine->rounds_inventory = magazine->rounds_inventory_delayed;
            }
            w->predicted_delay_timer = 0;
        } else {
            result = true;
        }
    }

    bool trigger_held[3] = {
        (bool)((weapon->control_flags >> _weapon_control_primary_predicted_trigger_bit) & 1),
        (bool)((weapon->control_flags >> _weapon_control_secondary_predicted_trigger_bit) & 1),
        false
    };
    bool trigger_down[3] = {
        (bool)((weapon->control_flags >> _weapon_control_primary_trigger_bit) & 1),
        (bool)((weapon->control_flags >> _weapon_control_secondary_trigger_bit) & 1),
        bit_test(weapon->control_flags, _weapon_control_tertiary_weapon_bit)
    };

    weapon_datum *busy_weapon = weapon_get(weapon_index);
    bool is_busy = false;
    if (bit_test(busy_weapon->control_flags, _weapon_control_user_busy_bit) ||
        busy_weapon->state_timer > 0 ||
        busy_weapon->weapon_disabled_by_reload_timer > 0 ||
        weapon_get(weapon_index)->weapon_flags.test(_weapon_overheated_bit))
    {
        is_busy = true;
    }
    if (is_busy) {
        weapon->primary_trigger_down_ticks = 0;
        weapon_disabled = true;
        result = true;
    }

    for (short magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++)
        result |= weapon_magazine_update(weapon_index, magazine_index);

    for (short trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++) {
        weapon_trigger_definition *trigger_definition = &definition->triggers[trigger_index];
        weapon_trigger *trigger = &weapon->triggers[trigger_index];
        bool trigger_is_down = false;
        bool trigger_is_held = false;

        if (trigger->state_timer > 0) {
            trigger->state_timer--;
            result = true;
        }
        if (trigger->recent_spew_timer != 0) {
            trigger->recent_spew_timer--;
            result = true;
        }
        if (definition->weapon_tracking_type == _weapon_tracking_type_human && trigger_definition->behavior == _weapon_trigger_behavior_latch && player_index != -1)
            result = true;

        if (!weapon_disabled) {
            trigger_is_down = trigger_down[trigger_definition->input];
            trigger_is_held = trigger_held[trigger_definition->input];
            if ((trigger->flags & FLAG(_weapon_trigger_held_from_script_bit)) != 0)
                trigger_is_down = true;
        }

        switch (trigger->state) {
        case _trigger_state_idle:
            switch (trigger_definition->behavior) {
            case _weapon_trigger_behavior_spew:
                if ((trigger_is_down || trigger_is_held) && trigger_definition->primary_barrel_index != -1 &&
                    weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                {
                    if ((trigger->flags & FLAG(_weapon_trigger_spewing_bit)) == 0) {
                        long mispredict_ticks = game_seconds_to_ticks_round(g_network_configuration.weapon_trigger_recent_spew_time);
                        SET_BIT(trigger->flags, _weapon_trigger_spewing_bit, true);
                        trigger->recent_spew_timer = (unsigned char)MIN(mispredict_ticks, 255);
                    }
                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                } else {
                    SET_BIT(trigger->flags, _weapon_trigger_spewing_bit, false);
                }
                if (!trigger_is_down || trigger_is_held)
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                break;

            case _weapon_trigger_behavior_latch:
                if (trigger_is_down && (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0) {
                    if (trigger_definition->primary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false)) {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                        SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                    }
                } else if (!trigger_is_down) {
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                }
                if (definition->weapon_tracking_type == _weapon_tracking_type_human && player_index != -1) {
                    long target_index;
                    char model_target_index;
                    if (weapon_owner_autoaimed_on_lockable_target(weapon_get_projectile_owner_unit_index(weapon_index), &target_index, &model_target_index)) {
                        weapon->tracked_object_index = target_index;
                        weapon->tracked_model_target_index = model_target_index;
                        weapon_trigger_begin_locked(weapon_index, trigger_index);
                    }
                }
                break;

            case _weapon_trigger_behavior_latch_zoom:
                if (trigger_is_down && (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0) {
                    bool use_secondary = bit_test(weapon->control_flags, _weapon_control_zoomed_bit);
                    if (!use_secondary && trigger_definition->primary_barrel_index != -1 &&
                        weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                    {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                        SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                    }
                    if (use_secondary && trigger_definition->secondary_barrel_index != -1 &&
                        weapon_barrel_can_fire(weapon_index, trigger_definition->secondary_barrel_index, false))
                    {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                        SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                    }
                } else if (!trigger_down[trigger_definition->input]) {
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->secondary_barrel_index);
                }
                break;

            case _weapon_trigger_behavior_latch_rocket_launcher:
                if (trigger_is_down && (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0 && weapon_barrel_can_fire(weapon_index, _weapon_barrel_primary, false)) {
                    if ((trigger->flags & FLAG(_weapon_trigger_began_tracking_cycle)) == 0) {
                        long tracking_ticks = game_seconds_to_ticks_round(trigger_definition->lock_on_grace_period);
                        trigger->utility_timer = (unsigned char)MIN(tracking_ticks, 255);
                        SET_BIT(trigger->flags, _weapon_trigger_began_tracking_cycle, true);
                    } else if (trigger->utility_timer != 0) {
                        trigger->utility_timer--;
                    }
                    SET_BIT(trigger->flags, _weapon_trigger_trying_to_track, true);
                    if (player_index != -1) {
                        long target_index;
                        char model_target_index;
                        if (weapon_tracked_on_something_trackable(weapon_index, &target_index, &model_target_index)) {
                            weapon_trigger_begin_locking(weapon_index, trigger_index);
                            SET_BIT(trigger->flags, _weapon_trigger_trying_to_track, false);
                        }
                    } else if (trigger_definition->secondary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->secondary_barrel_index, false)) {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                        SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                    }
                } else if (!trigger_is_down) {
                    if ((trigger->flags & FLAG(_weapon_trigger_trying_to_track)) != 0 && trigger->utility_timer > 0 && player_index != -1 &&
                        trigger_definition->primary_barrel_index != -1 &&
                        weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    SET_BIT(trigger->flags, _weapon_trigger_trying_to_track, false);
                    SET_BIT(trigger->flags, _weapon_trigger_began_tracking_cycle, false);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->secondary_barrel_index);
                }
                break;

            case _weapon_trigger_behavior_latch_autofire:
                if (!weapon_disabled) {
                    if (weapon->primary_trigger > 0 || weapon->last_primary_trigger > 0) {
                        bool fire;
                        bool alt;
                        bool clear;
                        weapon_trigger_determine_analog_autofire_behavior(weapon_index, trigger_index, &fire, &alt, &clear);
                        if (fire) {
                            SET_BIT(trigger->flags, _weapon_trigger_did_primary_autofire_action_bit, true);
                            switch (trigger_definition->primary_action) {
                            case _weapon_trigger_autofire_action_fire:
                                if (trigger_definition->primary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                                break;
                            case _weapon_trigger_autofire_action_fire_other:
                                if (trigger_definition->secondary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->secondary_barrel_index, false))
                                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                                break;
                            case _weapon_trigger_autofire_action_charge:
                                if (weapon_trigger_can_begin_charging(weapon_index, trigger_index))
                                    weapon_trigger_begin_charging(weapon_index, trigger_index);
                                break;
                            case _weapon_trigger_autofire_action_track:
                                weapon_trigger_begin_tracking(weapon_index, trigger_index);
                                break;
                            }
                        }
                        if (alt) {
                            SET_BIT(trigger->flags, _weapon_trigger_did_secondary_autofire_action_bit, true);
                            switch (trigger_definition->secondary_action) {
                            case _weapon_trigger_autofire_action_fire:
                                if (trigger_definition->secondary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->secondary_barrel_index, false))
                                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                                break;
                            case _weapon_trigger_autofire_action_fire_other:
                                if (trigger_definition->primary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                                break;
                            case _weapon_trigger_autofire_action_charge:
                                if (weapon_trigger_can_begin_charging(weapon_index, trigger_index))
                                    weapon_trigger_begin_charging(weapon_index, trigger_index);
                                break;
                            case _weapon_trigger_autofire_action_track:
                                if (player_index != -1)
                                    weapon_trigger_begin_tracking(weapon_index, trigger_index);
                                else
                                    weapon_trigger_begin_locked(weapon_index, trigger_index);
                                break;
                            }
                        }
                        if (clear) {
                            SET_BIT(trigger->flags, _weapon_trigger_did_primary_autofire_action_bit, false);
                            SET_BIT(trigger->flags, _weapon_trigger_did_secondary_autofire_action_bit, false);
                            weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                            weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->secondary_barrel_index);
                        }
                    } else if (trigger_is_held) {
                        if (trigger_definition->secondary_action == _weapon_trigger_autofire_action_charge && weapon_trigger_can_begin_charging(weapon_index, trigger_index)) {
                            weapon_trigger_begin_charging(weapon_index, trigger_index);
                            SET_BIT(trigger->flags, _weapon_trigger_charge_from_predicted_trigger, true);
                        }
                    } else {
                        SET_BIT(trigger->flags, _weapon_trigger_did_primary_autofire_action_bit, false);
                        SET_BIT(trigger->flags, _weapon_trigger_did_secondary_autofire_action_bit, false);
                        weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                        weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->secondary_barrel_index);
                    }
                } else {
                    weapon->last_primary_trigger = 0;
                    weapon->primary_trigger = 0;
                    weapon->primary_trigger_direction = _weapon_trigger_primary;
                }
                break;

            case _weapon_trigger_behavior_charge:
            case _weapon_trigger_behavior_sword_charge:
                if ((trigger_is_down || trigger_is_held) && weapon_trigger_can_begin_charging(weapon_index, trigger_index)) {
                    if (trigger_is_held)
                        SET_BIT(trigger->flags, _weapon_trigger_charge_from_predicted_trigger, true);
                    weapon_trigger_begin_charging(weapon_index, trigger_index);
                } else {
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                }
                break;

            case _weapon_trigger_behavior_spew_charge:
                if ((trigger_is_down || trigger_is_held) && weapon_trigger_can_begin_charging(weapon_index, trigger_index) &&
                    (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0) {
                    if (trigger_is_held)
                        SET_BIT(trigger->flags, _weapon_trigger_charge_from_predicted_trigger, true);
                    weapon_trigger_begin_charging(weapon_index, trigger_index);
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                } else if ((trigger_is_down || trigger_is_held) && (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0) {
                    if (weapon_is_depleted(weapon_index) && trigger_definition->secondary_barrel_index != -1)
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                } else if (!trigger_is_down && !trigger_is_held) {
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                    if (trigger_definition->secondary_barrel_index != -1)
                        weapon_barrel_clear_empty_click_bit(weapon_index, trigger_definition->secondary_barrel_index);
                }
                break;
            }
            break;

        case _trigger_state_charging:
            if (trigger->state_timer != 0) {
                if (trigger_definition->charging_continuous_damage_effect_index != -1 && player_index != -1) {
                    float charged_fraction = weapon_trigger_get_charged_fraction(weapon_index, trigger_index);
                    long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
                    player_effect_start(owner_unit_index, -1, trigger_definition->charging_continuous_damage_effect_index, damage_owner_unknown(),
                        global_up3d, 0.0f, charged_fraction, 0, false);
                }
                if (trigger_is_down || trigger_is_held) {
                    if (trigger_definition->behavior == _weapon_trigger_behavior_spew_charge)
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                } else {
                    if ((trigger->flags & FLAG(_weapon_trigger_charge_from_predicted_trigger)) != 0) {
                        SET_BIT(trigger->flags, _weapon_trigger_charge_from_predicted_trigger, false);
                    } else if (trigger_definition->primary_barrel_index != -1) {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                    }
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    weapon_trigger_recover(weapon_index, trigger_index, false);
                }
            } else {
                weapon_trigger_fully_charged(weapon_index, trigger_index);
            }
            break;

        case _trigger_state_charged:
            if (trigger_definition->charged_drain_rate > 0.0f && !::weapon_has_infinite_ammo(weapon_index)) {
                weapon->age += trigger_definition->charged_drain_rate / (float)game_tick_rate();
                // match: 0x10e2f0: written out; PIN() here swaps two adds in the barrel loop.
                weapon->age = (weapon->age > 0.0f ? weapon->age : 0.0f) < 1.0f ? (weapon->age > 0.0f ? weapon->age : 0.0f) : 1.0f;
                if (weapon_is_depleted(weapon_index) && (trigger->flags & FLAG(_weapon_trigger_charge_from_predicted_trigger)) == 0) {
                    weapon->age = 1.0f;
                    weapon_trigger_release_charge(weapon_index, trigger_index);
                }
                weapon_delay_predicted_state(weapon_index);
                simulation_action_weapon_state_update(weapon_index);
                result = true;
            }
            if (trigger_definition->charging_continuous_damage_effect_index != -1 && player_index != -1) {
                float charged_fraction = weapon_trigger_get_charged_fraction(weapon_index, trigger_index);
                long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
                player_effect_start(owner_unit_index, -1, trigger_definition->charging_continuous_damage_effect_index, damage_owner_unknown(), global_up3d,
                    0.0f, charged_fraction, 0, false);
            }
            if ((trigger->flags & FLAG(_weapon_trigger_charge_from_predicted_trigger)) == 0) {
                if (!trigger_is_down && !weapon_disabled) {
                    long min_delta = trigger_definition->cancel_trigger_throw_cutoff;
                    long delta = weapon->last_primary_trigger - weapon->primary_trigger;
                    if (delta > min_delta || (delta == 0 && weapon->primary_trigger == 0) || trigger_definition->behavior != _weapon_trigger_behavior_latch_autofire) {
                        weapon_trigger_release_charge(weapon_index, trigger_index);
                        weapon->last_primary_trigger = 0;
                        weapon->primary_trigger = 0;
                    } else {
                        weapon_trigger_recover(weapon_index, trigger_index, true);
                        weapon_send_message_to_unit(weapon_index, _unit_message_weapon_idle);
                        weapon->primary_trigger_direction = -1;
                    }
                }
                if (trigger->state_timer == 0)
                    weapons_update_trigger_overcharged(weapon_index, trigger_index);
            } else {
                bool release = !trigger_is_held && !weapon_disabled;
                if ((unsigned short)definition->weapon_type == _weapon_type_plasma_pistol)
                    release = weapon->weapon_flags.test(_weapon_overheated_bit) | release;
                if (release) {
                    weapon_trigger_recover(weapon_index, trigger_index, false);
                    SET_BIT(trigger->flags, _weapon_trigger_charge_from_predicted_trigger, false);
                }
            }
            if (trigger_definition->behavior == _weapon_trigger_behavior_latch_autofire) {
                weapon->last_primary_trigger = weapon->primary_trigger;
                result = true;
            }
            break;

        case _trigger_state_tracking:
        case _trigger_state_safe_tracking:
            if (!trigger_is_down && !weapon_disabled) {
                if (trigger->state != _trigger_state_safe_tracking && (trigger_definition->behavior == _weapon_trigger_behavior_latch_rocket_launcher || trigger->utility_timer > 0) &&
                    trigger_definition->primary_barrel_index != -1 &&
                    weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                {
                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                }
                weapon_trigger_recover(weapon_index, trigger_index, false);
            } else {
                if (trigger->utility_timer != 0)
                    trigger->utility_timer--;
                long target_index;
                char model_target_index;
                if (weapon_tracked_on_something_trackable(weapon_index, &target_index, &model_target_index))
                    weapon_trigger_begin_locking(weapon_index, trigger_index);
            }
            break;

        case _trigger_state_locking:
            if (!trigger_is_down && !weapon_disabled) {
                if (trigger_definition->primary_barrel_index != -1 && (trigger_definition->behavior == _weapon_trigger_behavior_latch_rocket_launcher || trigger->utility_timer > 0) &&
                    weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false))
                {
                    weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                }
                weapon_trigger_recover(weapon_index, trigger_index, false);
            } else {
                if (trigger->utility_timer != 0)
                    trigger->utility_timer--;
                long target_index;
                char model_target_index;
                if (weapon_tracked_on_something_trackable(weapon_index, &target_index, &model_target_index)) {
                    if (weapon->tracked_object_index == target_index) {
                        weapon->tracked_model_target_index = model_target_index;
                        if (trigger->state_timer == 0)
                            weapon_trigger_begin_locked(weapon_index, trigger_index);
                    } else {
                        weapon_trigger_begin_locking(weapon_index, trigger_index);
                        weapon->tracked_object_index = target_index;
                        weapon->tracked_model_target_index = model_target_index;
                    }
                    if (weapon->tracked_object_index != -1) {
                        long pad0 = weapon_index, pad1 = weapon_index, pad2 = weapon_index, pad3 = weapon_index, pad4 = weapon_index, pad5 = weapon_index;
                        long pad6 = weapon_index, pad7 = weapon_index, pad8 = weapon_index, pad9 = weapon_index, pad10 = weapon_index,
                             pad11 = weapon_index, pad12 = weapon_index, pad13 = weapon_index, pad14 = weapon_index, pad15 = weapon_index,
                             pad16 = weapon_index, pad17 = weapon_index;
                        object_datum *target = (object_datum *)object_try_and_get_and_verify_type(weapon->tracked_object_index, _object_mask_all);
                        if (target && ((1 << target->type) & _object_mask_unit) != 0)
                            unit_notify_of_tracking_or_locking(weapon->tracked_object_index, -1, FLAG(_unit_tracking_locking_bit));
                    }
                } else {
                    WEAPONS_UPDATE_TRIGGER_SET_STATE(weapon_index, trigger_index, 0, 0);
                }
            }
            break;

        case _trigger_state_locked:
        {
            bool continue_locked = false;
            if (trigger_definition->behavior == _weapon_trigger_behavior_latch) {
                if (trigger_is_down && (trigger->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)) != 0) {
                    if (trigger_definition->primary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->primary_barrel_index, false)) {
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->primary_barrel_index, true);
                        SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, false);
                    }
                    continue_locked = true;
                } else if (!trigger_is_down) {
                    SET_BIT(trigger->flags, _weapon_trigger_released_since_last_shot_bit, true);
                    weapons_inl_reload_clear_empty_click_bit(weapon_index, trigger_definition->primary_barrel_index);
                    continue_locked = true;
                } else {
                    continue_locked = true;
                }
            } else {
                if (!trigger_is_down && !weapon_disabled) {
                    if (trigger_definition->secondary_barrel_index != -1 && weapon_barrel_can_fire(weapon_index, trigger_definition->secondary_barrel_index, false))
                        weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
                    weapon_trigger_recover(weapon_index, trigger_index, false);
                } else {
                    continue_locked = true;
                }
            }
            if (continue_locked) {
                long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
                if (trigger->utility_timer != 0)
                    trigger->utility_timer--;
                long target_index;
                char model_target_index;
                if (weapon_owner_autoaimed_on_lockable_target(owner_unit_index, &target_index, &model_target_index)) {
                    weapon->tracked_object_index = target_index;
                    weapon->tracked_model_target_index = model_target_index;
                    weapon_trigger_begin_locked(weapon_index, trigger_index);
                }
                if (weapon->tracked_object_index != -1) {
                    object_datum *target = (object_datum *)object_try_and_get_and_verify_type(weapon->tracked_object_index, _object_mask_all);
                    if (target) {
                        if (((1 << target->type) & _object_mask_unit) != 0)
                            unit_notify_of_tracking_or_locking(weapon->tracked_object_index, -1, FLAG(_unit_tracking_locked_bit));
                        if (bit_test(target->damage_flags, _object_dead_bit))
                            WEAPONS_UPDATE_TRIGGER_SET_STATE_H(weapon_index, trigger_index, 0, 0);
                    }
                } else {
                    WEAPONS_UPDATE_TRIGGER_SET_STATE_H(weapon_index, trigger_index, 0, 0);
                }
                if (trigger->state_timer == 0 && player_index != -1) {
                    weapon->tracked_object_index = -1;
                    WEAPONS_UPDATE_TRIGGER_SET_STATE(weapon_index, trigger_index, 0, 0);
                }
            }
            break;
        }
        }

        if (trigger->state != _trigger_state_idle || trigger_is_down || trigger_is_held)
            result = true;

        if (trigger->charging_effect_index != -1) {
            float charged_fraction = weapon_trigger_get_charged_fraction(weapon_index, trigger_index);
            effect_ping(trigger->charging_effect_index, trigger_definition->charging_effect_index, charged_fraction, 0.0f, false);
        }
    }

    for (short barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
        weapon_barrel *barrel = &weapon->barrels[barrel_index];
        weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
        bool barrel_firing = false;

        if (barrel->ejection_port_position > 0.0f) {
            barrel->ejection_port_position -= barrel_definition->runtime_ejection_port_recovery_rate * game_tick_length();
            if (barrel->ejection_port_position <= 0.0f)
                barrel->ejection_port_position = 0.0f;
            result = true;
        }

        if (barrel->illumination > 0.0f) {
            barrel->illumination -= barrel_definition->runtime_illumination_recovery_rate * game_tick_length();
            if (barrel->illumination <= 0.0f)
                barrel->illumination = 0.0f;
            result = true;
        }

        if (barrel->state_timer > 0) {
            barrel->state_timer--;
            result = true;
        }

        if (barrel->state == _barrel_state_idle && barrel->predicted_recovery_timer != 0) {
            barrel->predicted_recovery_timer--;
            result = true;
            if (barrel->predicted_recovery_timer == 0)
                weapon_barrel_recover(weapon_index, barrel_index, false);
        }

        switch (barrel->state) {
        case _barrel_state_idle:
            SET_BIT(barrel->flags, _weapon_barrel_did_firing_effect_this_burst_bit, false);
            if (weapon_disabled) {
                SET_BIT(barrel->flags, _weapon_barrel_fire_bit, false);
            } else if ((barrel->flags & FLAG(_weapon_barrel_fire_bit)) != 0) {
                bool blocked = false;
                if (bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_firing_bit) || bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_recovering_bit)) {
                    if (definition->barrel_count > 1) {
                        short other_barrel_index = barrel_index == _weapon_barrel_primary;
                        weapon_barrel *other_barrel = &weapon->barrels[other_barrel_index];
                        if (other_barrel->state == _barrel_state_firing && bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_firing_bit))
                            blocked = true;
                        if (other_barrel->state == _barrel_state_recovering && bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_recovering_bit))
                            blocked = true;
                    }
                }
                if (!blocked)
                    barrel->state = _barrel_state_firing;
                result = true;
            } else if (weapon_barrel_check_for_reload(weapon_index, barrel_index)) {
                result = true;
            }
            if (barrel->state != _barrel_state_firing)
                break;

        case _barrel_state_firing:
        {
            bool recover = false;
            bool exhausted = false;
            bool flag = false;
            if (weapon_disabled) {
                weapon_barrel_recover(weapon_index, barrel_index, flag);
            } else if (weapon_barrel_can_fire_this_tick(weapon_index, barrel_index, &recover, &exhausted, &flag)) {
                if (recover && (barrel->flags & FLAG(_weapon_barrel_fire_bit)) == 0) {
                    weapon_barrel_recover(weapon_index, barrel_index, flag);
                } else {
                    barrel_firing = true;
                    SET_BIT(barrel->flags, _weapon_barrel_fire_bit, false);
                    weapon_barrel_fire(weapon_index, barrel_index, false);
                }
            } else if (exhausted) {
                weapon_barrel_recover(weapon_index, barrel_index, flag);
            } else if (recover && (barrel->flags & FLAG(_weapon_barrel_fire_bit)) == 0) {
                weapon_barrel_recover(weapon_index, barrel_index, flag);
            } else {
                barrel_firing = true;
                barrel->firing_idle_ticks = (char)(barrel->firing_idle_ticks + 1 > 127 ? 127 : barrel->firing_idle_ticks + 1);
            }
            break;
        }

        case _barrel_state_locked_recovering_empty:
            if (weapon_barrel_check_for_reload(weapon_index, barrel_index))
                result = true;

        case _barrel_state_locked_recovering:
            if (barrel->state_timer == 0)
                weapon_barrel_finish_recover(weapon_index, barrel_index);
            break;

        case _barrel_state_recovering:
            if (barrel->state_timer == 0)
                weapons_barrel_idle(weapon_index, barrel_index);
            break;
        }

        if (barrel->state != _barrel_state_idle || barrel->state_timer > 0)
            result = true;

        if (barrel_firing) {
            barrel->rate_of_fire += barrel_definition->runtime_rate_of_fire_acceleration_rate * game_tick_length();
            if (barrel->rate_of_fire > 1.0f)
                barrel->rate_of_fire = 1.0f;
            if (barrel_definition->blurred_rate_of_fire != 0.0f && (barrel->flags & FLAG(_weapon_barrel_blurred_bit)) == 0 &&
                barrel->rate_of_fire > barrel_definition->blurred_rate_of_fire)
            {
                long effect_object_index = weapon_get_effect_object_index(weapon_index);
                object_set_model_state_property_per_region(effect_object_index, -1, _model_state_property_blurred_bit, -1, false);
                SET_BIT(barrel->flags, _weapon_barrel_blurred_bit, true);
            }
        } else {
            if (barrel->rate_of_fire > 0.0f) {
                barrel->rate_of_fire -= barrel_definition->runtime_rate_of_fire_deceleration_rate * game_tick_length();
                if (barrel->rate_of_fire < 0.0f)
                    barrel->rate_of_fire = 0.0f;
                result = true;
            }
            if ((barrel->flags & FLAG(_weapon_barrel_blurred_bit)) != 0 && barrel->rate_of_fire < barrel_definition->blurred_rate_of_fire) {
                long effect_object_index = weapon_get_effect_object_index(weapon_index);
                object_set_model_state_property_per_region(effect_object_index, -1, _model_state_property_blurred_bit, 0, false);
                SET_BIT(barrel->flags, _weapon_barrel_blurred_bit, false);
            }
        }

        if (barrel->rate_of_fire > 0.0f) {
            float current_noise = (float)weapon->barrel_spin / 255.0f;
            float barrel_noise = barrel->rate_of_fire / 7.0f;
            if (barrel_definition->barrel_spin_scale > 0.0f)
                barrel_noise = barrel_definition->barrel_spin_scale * barrel_noise;
            current_noise += barrel_noise;
            weapon->barrel_spin = (unsigned char)(unsigned long)(current_noise * 255.0f);
        }

        if (barrel_firing) {
            weapon_barrel_add_fire_error(weapon_index, barrel_index);
            result = true;
        } else if (barrel->current_error > 0.0f) {
            float decay_rate = dual_error_theta * barrel_definition->runtime_dual_error_deceleration_rate + (1.0f - dual_error_theta) * barrel_definition->runtime_error_deceleration_rate;
            barrel->current_error -= decay_rate * game_tick_length();
            barrel->current_error = MAX(barrel->current_error, 0.0f);
            result = true;
        }

        if (!barrel_firing && barrel->angle_change_scale > 0.0f) {
            barrel->angle_change_scale -= barrel_definition->runtime_angle_change_deceleration_rate * game_tick_length();
            barrel->angle_change_scale = MAX(barrel->angle_change_scale, 0.0);
            result = true;
        }
    }

    return result;
}

bool weapon_is_dual_wielded(long weapon_index)
{
  bool result = false;
  weapon_datum *object = weapon_get(weapon_index);
  // match: 0x110610: volatile parent reads keep the two seat lookups from sharing one parent load.
  const volatile datum_index &parent_object_index = object->item.object.parent_object_index;
  long parent_index = parent_object_index;
  if (parent_index != -1) {
    weapon_datum *parent = weapon_get(parent_index);
    if ((1 << parent->item.object.type) & _object_mask_unit) {
      bool has_seats = false;
      if ((unsigned char)((unit_datum *)parent)->unit.current_weapon_indices[_unit_weapon_set_primary] != 0xff
          && (unsigned char)((unit_datum *)parent)->unit.current_weapon_indices[_unit_weapon_set_secondary] != 0xff)
        has_seats = true;
      result = has_seats && (weapon_index == seat_object(parent_object_index, 0)
          || weapon_index == seat_object(parent_object_index, 1));
    }
  }
  return result;
}

void weapon_barrel_recover(long weapon_index, short barrel_index, bool recovering_empty)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    float recovery_ticks = game_seconds_to_ticks_real(barrel_definition->fire_recovery_time);
    float unrecovered_ticks = (1.0f - barrel_definition->soft_recovery_fraction) * recovery_ticks;
    long whole_ticks = (long)real_floor(recovery_ticks);
    long ticks = (long)real_floor(unrecovered_ticks);
    barrel->recovery_overflow += recovery_ticks - (float)whole_ticks;
    if (barrel->recovery_overflow >= 1.0f) {
        float carry = real_floor(barrel->recovery_overflow);
        barrel->recovery_overflow -= carry;
        ticks += (long)carry;
    }
    barrel->state = (recovering_empty != 0) + 2;
    barrel->state_timer = (unsigned short)ticks;
    barrel->predicted_recovery_timer = 0;
}

long weapon_get_owner_unit_inventory_index(long weapon_index)
{
    long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
    long owner_unit_inventory_index = -1;
    if (owner_unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get(owner_unit_index);
        for (long inventory_index = 0; inventory_index < 4; ++inventory_index) {
            if (unit->unit.weapon_object_indices[inventory_index] == weapon_index) {
                owner_unit_inventory_index = inventory_index;
                break;
            }
        }
    }
    return owner_unit_inventory_index;
}

// 0x12bb80
short weapon_rotate_zoom_level(long weapon_index, short zoom_level)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (!weapon_reloading(weapon_index, -1, 0)) {
        if (zoom_level >= 0 && zoom_level < definition->zoom_level_count - 1)
            zoom_level++;
        else if (zoom_level == definition->zoom_level_count - 1)
            zoom_level = -1;
        else
            zoom_level = 0;
    }
    return zoom_level;
}

static const float weapons_interface_infinite_age = 3.402823466e38f;

static __forceinline weapon_magazine *weapons_interface_get_magazine(weapon_datum *weapon, short magazine_index)
{
    return &weapon->magazines[magazine_index];
}
static __forceinline bool weapons_interface_magazine_is_busy(long weapon_index, short magazine_index)
{
    weapon_magazine *magazine = weapons_interface_get_magazine(weapon_get(weapon_index), magazine_index);
    bool result = false;
    switch (magazine->state) {
    case _magazine_reloading_single:
    case _magazine_reloading_continuous_starting:
    case _magazine_reloading_continuous_underway:
    case _magazine_reloading_continuous_ending:
        result = true;
        break;
    case _magazine_unchambered:
    case _magazine_chambering:
        result = true;
    }
    return result;
}
static __forceinline long weapons_interface_get_rounds_loaded(long weapon_index, short magazine_index)
{
    return weapons_interface_get_magazine(weapon_get(weapon_index), magazine_index)->rounds_loaded;
}

// 0x12fd70
// @address 0x13fce0 ?weapon_build_weapon_interface_state@@YAXJPAUweapon_interface_state@@@Z
// match: 0x13fce0: without __restrict values are re-read after the stores through state (48 bytes longer, frame 0x170 -> 0x160)
void weapon_build_weapon_interface_state(long weapon_index, weapon_interface_state *__restrict state)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    memset(state, 0, sizeof(weapon_interface_state));
    state->heat = weapon->heat;
    state->battery = 1.0f - weapon_get_age(weapon_index);
    state->charge = 0.0f;
    state->barrel_spin = (float)weapon->barrel_spin * 0.003921569f;
    state->overheated = weapon->weapon_flags.test(_weapon_overheated_bit);
    state->fired = ((weapon->control_flags >> _weapon_control_primary_trigger_bit) & 1) != 0;
    if (definition->trigger_count > 0)
        state->charge = ::weapon_trigger_get_charged_fraction(weapon_index, 0);
    state->magazine_count = (short)definition->magazines.s_tag_block::count;
    for (short magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++) {
        weapon_magazine *magazine = weapons_interface_get_magazine(weapon, magazine_index);
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
        state->magazines[magazine_index].reloading = weapons_interface_magazine_is_busy(weapon_index, magazine_index);
        state->magazines[magazine_index].can_fire = magazine->state == _magazine_idle;
        state->magazines[magazine_index].rounds_loaded = (short)weapons_interface_get_rounds_loaded(weapon_index, magazine_index);
        state->magazines[magazine_index].rounds_loaded_maximum = magazine_definition->rounds_loaded_maximum;
        state->magazines[magazine_index].rounds_inventory = (short)weapon_get_rounds_inventory(weapon_index, magazine_index, false);
        state->magazines[magazine_index].rounds_inventory_maximum = magazine_definition->rounds_inventory_maximum;
    }
    if (definition->trigger_count > 0) {
        weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, 0);
        weapon_trigger *trigger = weapon_get_trigger(weapon, 0);
        bool lock_on = trigger_definition->behavior == _weapon_trigger_behavior_latch_rocket_launcher;
        bool charged_lock_on = trigger_definition->behavior == _weapon_trigger_behavior_latch && definition->weapon_tracking_type == _weapon_tracking_type_human;
        if (weapon->magazines[_weapon_magazine_primary].rounds_loaded > 0 && (lock_on || charged_lock_on)) {
            if (lock_on && trigger->state == _trigger_state_idle) {
                long target_index;
                unsigned char model_target_index;
                if (::weapon_tracked_on_something_trackable(weapon_index, (long *)(&target_index), (char *)(&model_target_index)))
                    state->lock_available = true;
            }
            else if (trigger->state == _trigger_state_locking || trigger->state == _trigger_state_locked) {
                if (weapon->tracked_object_index != -1) {
                    object_datum *target = (object_datum *)object_try_and_get_and_verify_type(weapon->tracked_object_index, _object_mask_all);
                    if (target && weapon->tracked_model_target_index != -1) {
                        _object_definition *target_definition =
                            TAG_GET('obje', _object_definition, target->definition_index);
                        long model_index = target_definition->model.index;
                        if (model_index != -1) {
                            s_model_definition *model =
                                TAG_GET('hlmt', s_model_definition, model_index);
                            if (weapon->tracked_model_target_index >= 0 && weapon->tracked_model_target_index < model->targets.count) {
                                object_marker marker;
                                if (object_get_markers_by_string_id(
                                        weapon->tracked_object_index,
                                            ((s_model_target *)model->targets.address)[weapon->tracked_model_target_index].marker_name, &marker, 1) == 1)
                                    state->lock_point = marker.matrix.position;
                            }
                        }
                    }
                }
                if (trigger->state == _trigger_state_locking) {
                    long lock_ticks = game_seconds_to_ticks_round(trigger_definition->lock_on_acquire_time);
                    state->locking = true;
                    if (lock_ticks != 0)
                        state->locking_theta = 1.0f - (float)trigger->state_timer / (float)lock_ticks;
                    else
                        state->locking_theta = 0.0f;
                }
                else {
                    state->locked = true;
                }
            }
        }
    }
    if (weapon_is_charged_plasma_pistol(weapon_index, false))
        state->charged_plasma_pistol = true;
    if (::weapon_has_infinite_ammo(weapon_index)) {
        state->battery = weapons_interface_infinite_age;
        state->magazines[_weapon_magazine_primary].rounds_inventory = -1;
    }
}

bool weapons_aim_assist_targeting_is_valid_for_plasma_pistol_lock(const s_aim_assist_targeting_result *aim_assist_targeting)
{
    bool result = false;
    if (aim_assist_targeting->object_index != -1) {
        weapon_datum *object = (weapon_datum *)object_try_and_get_and_verify_type(aim_assist_targeting->object_index, _object_mask_all);
        if (object) {
            bool alive = object->item.object.shield_vitality > k_real_zero_storage && object->item.object.maximum_shield_vitality > k_real_zero_storage;
            _object_definition *definition =
                TAG_GET('obje', _object_definition, object->definition_index);
            if ((1 << object->item.object.type) & _object_mask_biped) {
                long flags = ((biped_definition *)definition)->autoaim_flags;
                if ((flags & FLAG(_model_target_lock_on_plasma_bit)) && alive || (flags & FLAG(_model_target_headshot_bit)))
                    result = true;
            }
            long child_index = definition->model.index;
            if (child_index != -1) {
                long entry_index = aim_assist_targeting->model_target_index;
                if (entry_index != -1) {
                    s_model_definition *child = TAG_GET('hlmt', s_model_definition, child_index);
                    if (entry_index < child->targets.count) {
                        long flags = ((s_model_target *)child->targets.address)[aim_assist_targeting->model_target_index].flags;
                        if ((flags & FLAG(_model_target_lock_on_plasma_bit)) && alive || (flags & FLAG(_model_target_lock_on_plasma_always_bit)))
                            return true;
                    }
                }
            }
        }
    }
    return result;
}

static __forceinline long weapons_message_get_owner_unit_index(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    long result = -1;
    if (weapon->item.inventory_state)
        result = weapon->item.inventory_unit_index;
    return result;
}

static __forceinline long weapons_message_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    weapon_datum *unit = weapon_get(unit_index);
    long result = -1;
    signed char weapon_slot = ((unit_datum *)unit)->unit.current_weapon_indices[inventory_index];
    if (weapon_slot != -1)
        result = ((unit_datum *)unit)->unit.weapon_object_indices[weapon_slot];
    return result;
}

// 0x1302f0
void weapon_send_message_to_unit(long weapon_index, e_unit_messages unit_message)
{
    long unit_index = weapons_message_get_owner_unit_index(weapon_index);
    if (unit_index != -1) {
        long parameter = weapon_index - weapons_message_unit_inventory_get_weapon(unit_index, 0) != 0;
        unit_handle_message_from_weapon(unit_index, weapon_index, unit_message, parameter);
    }
}

long weapon_get_rounds_inventory(long weapon_index, long magazine_index, bool this_weapon_only)
{
    weapon_datum *self = (weapon_datum *)object_get(weapon_index);
    long total = self->magazines[magazine_index].rounds_inventory;
    long parent = self->item.inventory_unit_index;
    if (parent != -1 && this_weapon_only == 0) {
        unsigned int count = 4;
        long *children = ((unit_datum *)object_get(parent))->unit.weapon_object_indices;
        do {
            long child = *children;
            if (child != -1 && child != weapon_index) {
                weapon_datum *other = (weapon_datum *)object_get(child);
                if (other->definition_index == self->definition_index) {
                    total = other->magazines[magazine_index].rounds_inventory + total;
                }
            }
            count = count - 1;
            children = children + 1;
        } while (count != 0);
    }
    return total;
}


// 0x3497f8: the animation manager weapon_setup_first_person_emulation keeps on its stack
c_animation_manager::~c_animation_manager()
{
    weapons_inl_channel_destroy(&m_transition_channel);
    weapons_inl_channel_destroy(&m_state_channel);
}

bool weapon_destroy_barrel(long weapon_index, long barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;
    if (definition->barrel_count > barrel_index) {
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        barrel->flags |= FLAG(_weapon_barrel_destroyed_bit);
        result = true;
    }
    return result;
}

bool weapon_damage_barrel(long weapon_index, long barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;
    if (definition->barrel_count > barrel_index) {
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        barrel->flags |= FLAG(_weapon_barrel_damaged_bit);
        result = true;
    }
    return result;
}

// 0x34aa38

bool weapon_take_inventory_rounds(long weapon_index, long magazine_index, long round_count)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    long rounds_available = weapon_get_rounds_inventory(weapon_index, magazine_index, false);
    bool result = false;
    if (rounds_available >= round_count) {
        long total_rounds_taken = 0;
        long weapon_indices[4];
        long weapon_rounds[4];
        memset(weapon_indices, -1, sizeof(weapon_indices));
        memset(weapon_rounds, 0, sizeof(weapon_rounds));
        if (!::weapon_has_infinite_ammo(weapon_index)) {
            weapon_definition *definition = weapon_definition_get(weapon->definition_index);
            if (magazine_index >= 0 && magazine_index < definition->magazines.s_tag_block::count) {
                weapon_magazine *magazine = &weapon->magazines[magazine_index];
                long rounds_taken = round_count > magazine->rounds_inventory ? magazine->rounds_inventory : round_count;
                magazine->rounds_inventory -= rounds_taken;
                total_rounds_taken += rounds_taken;
                simulation_action_weapon_state_update(weapon_index);
            }
        }
        if (total_rounds_taken > 0)
            object_wake(weapon_index);
        if (weapon->item.inventory_unit_index != -1 && total_rounds_taken < round_count) {
            unit_datum *unit = (unit_datum *)weapon_get(weapon->item.inventory_unit_index);
            for (long weapon_slot = 0; weapon_slot < 4; weapon_slot++) {
                long other_weapon_index = unit->unit.weapon_object_indices[weapon_slot];
                if (other_weapon_index != -1 && other_weapon_index != weapon_index) {
                    weapon_datum *other_weapon = weapon_get(other_weapon_index);
                    if (other_weapon->definition_index == weapon->definition_index) {
                        weapon_magazine *magazine = &other_weapon->magazines[magazine_index];
                        long rounds_taken = round_count - total_rounds_taken > magazine->rounds_inventory
                            ? magazine->rounds_inventory
                            : round_count - total_rounds_taken;
                        if (rounds_taken > 0) {
                            magazine->rounds_inventory -= rounds_taken;
                            total_rounds_taken += rounds_taken;
                            weapon_indices[weapon_slot] = other_weapon_index;
                            weapon_rounds[weapon_slot] = rounds_taken;
                            simulation_action_weapon_state_update(other_weapon_index);
                        }
                    }
                }
            }
        }
        result = true;
    }
    return result;
}


static __forceinline bool game_simulation_predicted(void)
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

// @address 0x360ae8 weapon_delay_predicted_state
void weapon_delay_predicted_state(long weapon_index)
{
    if (game_simulation_predicted()) {
        weapon_datum *weapon = weapon_get(weapon_index);
        long ticks = (long)((float)game_time_globals->tick_rate * g_network_configuration.weapon_prediction_delay_timer + 0.5f);
        if (ticks >= 255)
            ticks = 255;
        weapon->predicted_delay_timer = (unsigned char)ticks;
    }
}

bool weapon_is_zoomable(long weapon_index)
{
  object_header_datum *header = object_header_get(weapon_index);
  weapon_datum *object = (weapon_datum *)header->datum;
  long handle = object->definition_index;
  weapon_definition *definition = weapon_definition_get(handle);
  return definition->zoom_level_count > 0;
}

bool weapon_counts_towards_inventory_limit(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    return !definition->m_flags.test(_weapon_doesnt_count_toward_maximum_bit) && !definition->m_flags.test(_weapon_support_bit);
}

bool weapon_uses_charging_melee(long weapon_index)
{
    bool result = false;
    if (weapon_index != -1) {
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        if (definition->trigger_count > 0) {
            weapon_trigger_definition *trigger = trigger_definition_get(definition, 0);
            result = trigger->behavior == _weapon_trigger_behavior_sword_charge;
        }
    }
    return result;
}

// 0x34b050 (no dev name)
extern "C" void weapon_stop_reload(long weapon_index, bool force_complete_reload)
{
    if (weapon_reloading(weapon_index, -1, 0)) {
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        if (force_complete_reload) {
            for (short magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++) {
                weapon_magazine *magazine = &weapon->magazines[magazine_index];
                if (magazine->state == _magazine_reloading_single && magazine->reload_timer >= 0) {
                    weapon_magazine_execute_reload(weapon_index, magazine_index);
                    weapon_magazine_finish_reload(weapon_index, magazine_index, true);
                }
            }
        }
        emulated_first_person_handle_sound_interruptions(weapon_index, _string_id_global__idle, true);
        weapon_reset(weapon_index);
        weapon_send_message_to_unit(weapon_index, _unit_message_weapon_idle);
    }
}

bool weapon_can_be_dual_wielded(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = definition->m_flags.test(_weapon_can_be_dual_wielded_bit) || definition->m_flags.test(_weapon_can_only_be_dual_wielded_bit);
    return result;
}

void weapon_set_initial_rounds(long weapon_index, short magazine_index, short rounds_loaded, short rounds_total)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (definition->magazines.s_tag_block::count > 0) {
        weapon_magazine_definition *magazine = magazine_definition_get(definition, _weapon_magazine_primary);
        short loaded = rounds_loaded < 0 ? 0 : rounds_loaded;
        short inventory = rounds_total - loaded < 0 ? 0 : rounds_total - loaded;
        weapon->magazines[_weapon_magazine_primary].rounds_loaded = loaded > magazine->rounds_loaded_maximum ? magazine->rounds_loaded_maximum : loaded;
        weapon->magazines[_weapon_magazine_primary].rounds_inventory = inventory > magazine->rounds_inventory_maximum ? magazine->rounds_inventory_maximum : inventory;
    }
}

long weapon_get_owner_unit_index(long weapon_index)
{
    return weapon_owner_unit_index_get(weapon_index);
}

long weapon_barrel_get_marker_name(long weapon_index, long barrel_index)
{
    long result = 0;
    if ((unsigned long)barrel_index <= 1) {
        result = 202 + (barrel_index != _weapon_barrel_primary);
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        if (barrel_index < definition->barrel_count) {
            weapon_barrel_definition *barrel = &definition->barrels[barrel_index];
            if (barrel->barrel_marker_name != 0 && barrel->barrel_marker_name != -1)
                result = barrel->barrel_marker_name;
        }
    }
    return result;
}

bool weapon_get_trigger_position(long weapon_index, short barrel_index, real_point3d *gun_position)
{
    bool result = false;
    object_marker markers[64];
    long object_index = weapon_get_effect_object_index(weapon_index);
    long marker_name = weapon_barrel_get_marker_name(weapon_index, barrel_index);
    short marker_count = object_get_markers_by_string_id(object_index, marker_name, markers, 64);
    if (marker_count > 0)
    {
        *gun_position = *global_origin3d;
        for (short marker_index = 0; marker_index < marker_count; marker_index++)
        {
            const real_point3d *marker_position = &markers[marker_index].matrix.position;
            gun_position->x = marker_position->x + gun_position->x;
            gun_position->y = marker_position->y + gun_position->y;
            gun_position->z = marker_position->z + gun_position->z;
        }
        float scale = 1.0f / (float)marker_count;
        gun_position->x = scale * gun_position->x;
        gun_position->y = scale * gun_position->y;
        gun_position->z = scale * gun_position->z;
        result = true;
    }
    return result;
}

bool weapon_is_age_based(long weapon_index)
{
    bool result = false;
    weapon_definition *definition = weapon_definition_get(weapon_index);
    if (definition->magazines.s_tag_block::count == 0) {
        result = true;
    } else {
        for (short barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
            weapon_barrel_definition *barrel = &definition->barrels[barrel_index];
            if (barrel->age_generated_per_round > 0.0f || barrel->age_generated_per_round_campaign > 0.0f) {
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x361818 ?weapon_age@@YAXJM@Z
void weapon_age(long weapon_index, float delta_age)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool infinite_ammo;
    if (::weapon_has_infinite_ammo(weapon_index))
        infinite_ammo = true;
    else
        infinite_ammo = false;
    if ((weapon->item.inventory_flags & FLAG(_item_belongs_to_player_bit)) != 0 && weapon->age < 1.0f && !infinite_ammo)
    {
        weapon->age += delta_age;
        if (!(weapon->age + 0.0001f < 1.0f))
        {
            weapon->age = 1.0f;
            weapon_effect_new(weapon_index, -1, definition->aged_effect, 0.0f, 0.0f);
            long effect_object_index = weapon_get_effect_object_index(weapon_index);
            object_set_model_state_property_per_region(effect_object_index, -1, _model_state_property_battery_depleted_bit, -1, false);
        }
        weapon_delay_predicted_state(weapon_index);
        simulation_action_weapon_state_update(weapon_index);
    }
}

long weapon_get_effect_object_index(long weapon_index)
{
    object_header_datum *header = object_header_get(weapon_index);
    weapon_datum *object = (weapon_datum *)header->datum;
    _object_definition *definition = TAG_GET('obje', _object_definition, object->definition_index);
    long result = weapon_index;
    bool hidden = (header->flags & FLAG(_object_header_being_deleted_bit)) != 0 || (object->item.object.flags & FLAG(_object_hidden_bit)) != 0;
    if (hidden || definition->model.index == -1) {
        // match: 0x361918: volatile parent read preserves the inlined effect-owner load.
        const volatile datum_index &parent_object_index = object->item.object.parent_object_index;
        long parent = parent_object_index;
        if (parent != -1)
            result = parent;
    }
    return result;
}

void weapon_barrel_set_fire_bit(long weapon_index, short barrel_index, bool fire)
{
    if (barrel_index != -1) {
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        if (fire)
            barrel->flags |= FLAG(_weapon_barrel_fire_bit);
        else
            barrel->flags &= ~FLAG(_weapon_barrel_fire_bit);
    }
}

void weapon_barrel_clear_empty_click_bit(long weapon_index, short barrel_index)
{
    if (barrel_index >= 0 && barrel_index < k_weapon_barrel_count) {
        weapon_datum *weapon = weapon_get(weapon_index);
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        if (barrel->state != _barrel_state_firing)
            barrel->flags &= ~FLAG(_weapon_barrel_did_empty_click_bit);
    }
}


// @address 0x3619d8 ?weapon_get_projectile_owner_unit_index@@YAJJ@Z
long weapon_get_projectile_owner_unit_index(long weapon_index)
{
    object_header_datum *object_headers = (object_header_datum *)object_header_data->data;
    weapon_datum *weapon = (weapon_datum *)object_headers[datum_index_to_absolute_index(weapon_index)].datum;
    int result = -1;
    // match: 0x10e2f0: volatile owner read (with the weapon_state read) keeps weapon_update's add at 0x820feec4 as r27,r10,r29 (r27,r29,r10 without it).
    const volatile datum_index &parent_object_index = weapon->item.object.parent_object_index;
    int owner_index = parent_object_index;
    if (owner_index != -1) {
        unit_datum *owner = (unit_datum *)object_try_and_get_and_verify_type(owner_index, _object_mask_unit);
        if (owner) {
            unit_definition *definition = TAG_GET('unit', unit_definition, owner->object.definition_index);
            if (bit_test(definition->flags, _unit_turret_receives_parent_gunner_bit) &&
                owner->object.parent_object_index != -1 &&
                (1 << object_headers[datum_index_to_absolute_index(owner->object.parent_object_index)].type & _object_mask_unit) != 0) {
                unit_datum *parent = (unit_datum *)object_headers[datum_index_to_absolute_index(owner->object.parent_object_index)].datum;
                result = owner->object.parent_object_index;
                if (parent->unit.weapon_control_unit_index != -1)
                    result = parent->unit.weapon_control_unit_index;
            } else {
                result = owner_index;
                if (owner->unit.weapon_control_unit_index != -1)
                    result = owner->unit.weapon_control_unit_index;
            }
        }
    }
    return result;
}

const float weapons_timer_real_one = 1.0f;
const float weapons_timer_real_zero = 0.0f;


// @address 0x361af0 ?weapon_trigger_get_charged_fraction@@YAMJF@Z
float weapon_trigger_get_charged_fraction(long weapon_index, short trigger_index)
{
  weapon_datum *object = weapon_get(weapon_index);
  weapon_definition *definition = weapon_definition_get(object->definition_index);
  float result = weapons_timer_real_zero;
  if (definition->trigger_count > trigger_index) {
    weapon_trigger *timer = &object->triggers[trigger_index];
    weapon_trigger_definition *timer_definitions = definition->triggers;
    switch (timer->state) {
    case _trigger_state_charging:
      result = weapons_timer_real_one - (game_time_globals->tick_length * (float)timer->state_timer) / timer_definitions[trigger_index].charging_time;
      break;
    case _trigger_state_charged:
      result = weapons_timer_real_one;
      break;
    }
  }
  return result;
}


static __forceinline bool weapons_barrel_is_busy(long weapon_index, short barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    bool result = barrel->state == _barrel_state_recovering || barrel->state == _barrel_state_locked_recovering || barrel->state == _barrel_state_locked_recovering_empty;
    return result;
}

// match: 0x361dd8: without __restrict the bool stores re-read the weapon datum (extra lwz 0x44/0xc) and save one more GPR (r21)
bool weapon_barrel_can_fire_this_tick(long weapon_index, short barrel_index, bool *__restrict can_start_recovering, bool *__restrict must_start_recovering, bool *__restrict recovering_empty)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    bool can_fire = false;
    bool waiting = false;
    float rate_fraction = barrel->rate_of_fire;
    float rounds_per_second = barrel_definition->initial_rate_of_fire +
        rate_fraction * (barrel_definition->final_rate_of_fire - barrel_definition->initial_rate_of_fire);
    float ticks_per_round = rounds_per_second > 0.0001f ? (float)game_time_globals->tick_rate / rounds_per_second : 0.0f;
    if (definition->age_rate_of_fire_penalty > 0.0f)
        ticks_per_round = (1.0f + weapon->age * definition->age_rate_of_fire_penalty) * ticks_per_round;
    if ((bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_firing_bit) || bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_recovering_bit)) && definition->barrel_count > 1) {
        short other_barrel_index = barrel_index == _weapon_barrel_primary;
        weapon_barrel *other_barrel = weapon_barrel_get(weapon, other_barrel_index);
        if (other_barrel->state == _barrel_state_firing && bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_firing_bit))
            waiting = true;
        if (weapons_barrel_is_busy(weapon_index, other_barrel_index) && bit_test(barrel_definition->flags, _weapon_barrel_cannot_fire_while_others_recovering_bit))
            waiting = true;
    }
    if (!waiting && (barrel->fire_count == 0 || (float)barrel->firing_idle_ticks + 1.0f >= ticks_per_round))
        can_fire = true;
    if (barrel_definition->minimum_shots_per_fire != 0 && barrel->fire_count < barrel_definition->minimum_shots_per_fire) {
        *can_start_recovering = false;
        *must_start_recovering = false;
    } else if (barrel_definition->maximum_shots_per_fire != 0 && barrel->fire_count >= barrel_definition->maximum_shots_per_fire) {
        *can_start_recovering = false;
        *must_start_recovering = true;
        can_fire = false;
    } else {
        *can_start_recovering = true;
        *must_start_recovering = false;
    }
    if (barrel->flags & FLAG(_weapon_barrel_did_empty_click_bit)) {
        can_fire = false;
        *must_start_recovering = true;
        *recovering_empty = true;
    }
    if (can_fire && bit_test(weapon->control_flags, _weapon_control_user_suppress_events_bit)) {
        can_fire = false;
        *can_start_recovering = true;
        *must_start_recovering = false;
    }
    if (can_fire) {
        long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
        if (owner_unit_index != -1) {
            long primary_weapon_index = seat_object(owner_unit_index, 0);
            long secondary_weapon_index = seat_object(owner_unit_index, 1);
            long partner_weapon_index = -1;
            if (weapon_index == primary_weapon_index)
                partner_weapon_index = secondary_weapon_index;
            if (weapon_index == secondary_weapon_index)
                partner_weapon_index = primary_weapon_index;
            if (partner_weapon_index != -1) {
                weapon_datum *partner = weapon_get(partner_weapon_index);
                if (partner->definition_index == weapon->definition_index) {
                    weapon_barrel *partner_barrel = weapon_barrel_get(partner, barrel_index);
                    if (partner_barrel->state == _barrel_state_firing && partner_barrel->firing_idle_ticks == 0)
                        can_fire = false;
                }
            }
        }
    }
    if (can_fire && ticks_per_round < 1.0f && ticks_per_round > 0.0001f)
        barrel->bonus_shot_fraction = barrel->bonus_shot_fraction + 1.0f / ticks_per_round;
    return can_fire;
}

static __forceinline weapon_magazine *weapons_message_get_magazine(weapon_datum *weapon, short magazine_index)
{
    return &weapon->magazines[magazine_index];
}

// 0x34cd38
void weapon_magazine_finish_reload(long weapon_index, short magazine_index, bool interrupted)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_magazine *magazine = weapons_message_get_magazine(weapon, magazine_index);
    if (!interrupted && magazine->state == _magazine_reloading_continuous_underway)
        weapon_send_message_to_unit(weapon_index, _unit_message_weapon_reload_continuous_exit);
    else if (interrupted || magazine->state != _magazine_reloading_continuous_ending)
        weapon_send_message_to_unit(weapon_index, _unit_message_weapon_idle);
    ::weapon_magazine_set_state(weapon_index, magazine_index, _magazine_unchambered);
}

// @address 0x362de8 weapon_magazine_is_reloading
bool weapon_magazine_is_reloading(long object_index, short slot_index, short *value)
{
    bool result = false;
    short slot_value = -1;
    weapon_datum *object = (weapon_datum *)weapon_get(object_index);
    weapon_magazine *slot = &object->magazines[slot_index];
    switch (slot->state) {
    case _magazine_reloading_single:
    case _magazine_reloading_continuous_starting:
    case _magazine_reloading_continuous_underway:
        slot_value = slot->reload_timer;
    case _magazine_reloading_continuous_ending:
    case _magazine_unchambered:
    case _magazine_chambering:
        result = true;
    }
    if (value != 0)
        *value = slot_value;
    return result;
}


// @address 0x366f00 ?weapon_owner_autoaimed_on_lockable_target@@YA_NJPAJPAD@Z
// match: 0x366f00: without __restrict the function grows 8 bytes and the header-lookup rlwinm moves ahead of li -1
bool weapon_owner_autoaimed_on_lockable_target(long owner_unit_index, long * __restrict lockable_object_index, char * __restrict lockable_model_target_index)
{
    unit_datum *unit = (unit_datum *)object_get(owner_unit_index);
    const s_aim_assist_targeting_result *aim = &unit->unit.aim_assist_data;
    bool result = false;
    *lockable_object_index = -1;
    *lockable_model_target_index = -1;
    if (aim->object_index != -1 && aim->primary_autoaim_level >= 1.0f) {
        unit_datum *object = (unit_datum *)object_try_and_get_unsafe_and_verify_type(aim->object_index, ~0UL);
        if (object && aim->model_target_index != -1) {
            const _object_definition *def = TAG_GET('obje', const _object_definition, object->object.definition_index);
            long model_index = def->model.index;
            if (model_index != -1) {
                const s_model_definition *m = TAG_GET('hlmt', const s_model_definition, model_index);
                if (aim->model_target_index >= 0 && aim->model_target_index < m->targets.count) {
                    const s_model_target *t = &((s_model_target *)m->targets.address)[aim->model_target_index];
                    if (t->flags & FLAG(_model_target_lock_on_human_bit)) {
                        result = true;
                        *lockable_object_index = aim->object_index;
                        *lockable_model_target_index = (char)aim->model_target_index;
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x366ff8 ?weapon_tracked_on_something_trackable@@YA_NJPAJPAD@Z
// match: 0x10e2f0: inlined into weapon_update; without __restrict its frame shrinks 0x190 -> 0x180 and 52 stack-slot offsets move
bool weapon_tracked_on_something_trackable(long weapon_index, long * __restrict lockable_object_index, char * __restrict lockable_model_target_index)
{
    bool result = false;
    game_time_globals_definition *globals = game_time_globals;
    weapon_datum *object = weapon_get(weapon_index);
    if (globals->time - object->tracked_object_last_target_acquisition_time < (long)((float)globals->tick_rate + 0.5f)) {
        long target_index = object->tracked_object_index;
        if (target_index != -1 && object_try_and_get_unsafe_and_verify_type(target_index, ~0UL) != 0) {
            unsigned char state = object->tracked_model_target_index;
            *lockable_object_index = target_index;
            *((unsigned char *)lockable_model_target_index) = state;
            result = true;
        }
    }
    return result;
}

bool weapon_is_charged_plasma_pistol(long weapon_index, bool ignore_state)
{
    bool result = false;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (definition->trigger_count > 0) {
        weapon_trigger_definition *trigger = trigger_definition_get(definition, 0);
        if ((ignore_state || weapon->triggers[_weapon_trigger_primary].state == _trigger_state_charged) && trigger->behavior == _weapon_trigger_behavior_latch_autofire && trigger->secondary_action == _weapon_trigger_autofire_action_charge)
            result = true;
    }
    return result;
}


/* natural 0x351268: the object's value at 0x190, or 0 when weapon_has_infinite_ammo holds for it */
// @address 0x367140 ?weapon_get_age@@YAMJ@Z
float weapon_get_age(long weapon_index)
{
    if (!::weapon_has_infinite_ammo(weapon_index))
        return weapon_get(weapon_index)->age;
    return 0.0f;
}



struct effect_vector_field;

// @address 0x364060 ?weapon_effect_new@@YAJJJJMM@Z
long weapon_effect_new(long weapon_index, long old_effect_index, long effect_definition_index, float effect_scale, float effect_error)
{
    long effect_index = -1;
    if (effect_definition_index != -1)
    {
        long effect_object_index = weapon_get_effect_object_index(weapon_index);
        long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
        switch (tag_get_group_tag(effect_definition_index))
        {
        case 'effe':
            effect_index = old_effect_index;
            if (!effect_ping(old_effect_index, effect_definition_index, effect_scale, effect_error, true))
            {
                long effect_storage;
                c_tag_index *effect = new (&effect_storage) c_tag_index(effect_definition_index);
                effect_index = effect_new_from_object(*effect, 0, 0, effect_object_index, effect_scale, effect_error, 0, 0, _effect_deterministic);
            }
            break;
        case 'snd!':
            object_impulse_sound_new(owner_unit_index, effect_definition_index, -1, global_origin3d, global_forward3d, effect_scale);
            break;
        }
    }
    return effect_index;
}


bool weapon_trigger_can_begin_charging(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    bool result = true;
    if (trigger_definition->secondary_barrel_index != -1 && trigger_definition->secondary_barrel_index < definition->barrel_count)
    {
        weapon_barrel *barrel = weapon_barrel_get(weapon, trigger_definition->secondary_barrel_index);
        if (barrel->state != _barrel_state_idle)
            result = false;
    }
    if (weapon_is_depleted(weapon_index))
        result = false;
    return result;
}

// @address 0x364718 ?weapon_barrel_idle@@YAXJF@Z
void weapon_barrel_idle(long weapon_index, short barrel_index)
{
    weapon_datum *object = (weapon_datum *)object_header_get(weapon_index)->datum;
    weapon_barrel_definition *definitions = weapon_definition_get(object->definition_index)->barrels;
    weapon_barrel *slot = &object->barrels[barrel_index];
    weapon_barrel_definition *sd = &definitions[barrel_index];
    slot->firing_idle_ticks = 0;
    slot->fire_count = 0;
    slot->state = _barrel_state_idle;
    if (!(unsigned char)((sd->flags >> _weapon_barrel_dont_clear_fire_after_recovering_bit) & 1))
        weapon_barrel_set_fire_bit(weapon_index, barrel_index, false);
}

static __forceinline float weapons_inl_seconds_to_ticks(float seconds)
{
    return (float)game_time_globals->tick_rate * seconds;
}

void weapon_barrel_finish_recover(long weapon_index, short barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    float recovery_ticks_real = weapons_inl_seconds_to_ticks(barrel_definition->fire_recovery_time);
    long recovery_time = (long)floor(recovery_ticks_real);
    float idle_ticks = weapons_inl_seconds_to_ticks(barrel_definition->fire_recovery_time * (1.0f - barrel_definition->soft_recovery_fraction));
    long idle_time = (long)floor(idle_ticks);
    long remaining_time = recovery_time - idle_time;
    barrel->state = _barrel_state_recovering;
    barrel->state_timer = (short)remaining_time;
    if (remaining_time == 0)
        weapon_barrel_idle(weapon_index, barrel_index);
}




enum
{
    _weapon_barrel_distribution_point = 0,
    _weapon_barrel_distribution_horizontal_fan,
    k_weapon_barrel_distribution_count
};

void projectile_distribute(real_vector3d *forward, real_vector3d *axis, short distribution_function, float distribution_angle,
    short projectile_index, short projectile_count)
{
    float offset;
    if (projectile_count & 1) {
        if (projectile_index == 0) {
            offset = 0.0f;
        } else {
            short index = projectile_index - 1;
            short step = (index & 1) ? (index >> 1) : -(index >> 1);
            offset = (float)step;
        }
    } else {
        short step = projectile_index >> 1;
        offset = (float)step - 0.5f;
        if (projectile_index & 1)
            offset = -offset;
    }
    float angle = offset * distribution_angle;
    float angle_cosine = cosine(angle);
    float angle_sine = sine(angle);
    if (distribution_function == _weapon_barrel_distribution_horizontal_fan)
        rotate_vector_about_axis(forward, axis, angle_sine, angle_cosine);
}

void weapon_barrel_start_ejection_port(long weapon_index, short barrel_index, bool chamber)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    if (barrel_definition->ejection_port_recovery_time > 0.0f
        && (bit_test(barrel_definition->flags, _weapon_barrel_ejection_port_during_chamber_animation_bit) && chamber
            || !bit_test(barrel_definition->flags, _weapon_barrel_ejection_port_during_chamber_animation_bit) && !chamber))
        barrel->ejection_port_position = 1.0f;
}


static __forceinline long weapons_stowed_marker_name_get(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    return definition->unit_stow_anchor_name;
}

bool weapon_can_be_stowed(long weapon_index, long parent_unit_index)
{
    bool result = false;
    weapon_datum *weapon = weapon_get(weapon_index);
    object_marker marker;
    if (internal_object_get_markers_by_string_id(weapon_index, _string_id_global__weapon_stow_anchor, &marker, 1, false) == 1)
    {
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        if (definition->unit_stow_anchor_name != -1 && definition->unit_stow_anchor_name != 0 &&
            internal_object_get_markers_by_string_id(parent_unit_index, definition->unit_stow_anchor_name, &marker, 1, false) == 1)
        {
            result = true;
        }
    }
    if (result)
    {
        unit_datum *unit = (unit_datum *)weapon_get(parent_unit_index);
        if (unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1)
        {
            weapon_datum *parent = weapon_get(unit->object.parent_object_index);
            unit_definition *parent_definition =
                TAG_GET('unit', unit_definition, parent->definition_index);
            if (bit_test(parent_definition->seats[unit->unit.parent_seat_index].flags, _unit_seat_prevents_stowing_bit))
                return false;
        }
    }
    return result;
}

void weapon_stow(long weapon_index, long parent_unit_index)
{
    long marker_name = weapons_stowed_marker_name_get(weapon_index);
    weapon_datum *weapon = weapon_get(weapon_index);
    if (weapon->item.object.parent_object_index != -1)
        object_detach(weapon_index);
    weapon->item.inventory_state = _item_inventory_state_stowed;
    object_attach_to_marker(parent_unit_index, marker_name, weapon_index, _string_id_global__weapon_stow_anchor);
}

bool weapon_is_depleted(long weapon_index)
{
    bool result = false;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (weapon_get_age(weapon_index) >= 1.0f) {
        result = true;
        if ((unsigned short)definition->weapon_type == _weapon_type_spartan_laser) {
            bool barrel_active = false;
            bool barrel_heats = false;
            for (short barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
                if (weapon->barrels[barrel_index].fire_count != 0) {
                    barrel_active = true;
                    if (definition->barrels[barrel_index].heat_generated_per_round > 0.0f)
                        barrel_heats = true;
                }
            }
            if (barrel_active && barrel_heats)
                result = false;
        }
    }
    return result;
}


// @address 0x362608 ?weapon_trigger_determine_analog_autofire_behavior@@YAXJJPA_N00@Z
void weapon_trigger_determine_analog_autofire_behavior(
    // match: 0x362608: without __restrict the function grows 12 bytes and saves one fewer GPR (frame 0xc0 -> 0xb0)
    long weapon_index, long trigger_index, bool *__restrict fire, bool *__restrict alternate_effect, bool *__restrict clear)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger *trigger = &weapon->triggers[trigger_index];
    weapon_trigger_definition *trigger_definition = &definition->triggers[trigger_index];
    long autofire_ticks = (long)(trigger_definition->autofire_time * (float)game_time_globals->tick_rate + 0.5f);
    long autofire_threshold = (unsigned char)(255.0f * trigger_definition->autofire_throw);
    *fire = false;
    *alternate_effect = false;
    *clear = false;
    if (weapon->primary_trigger < weapon->last_primary_trigger)
    {
        if (weapon->primary_trigger_direction == _weapon_trigger_secondary)
        {
            long delta = weapon->last_primary_trigger - weapon->last_hill_or_valley;
            if (delta > 20)
                *fire = true;
            weapon->primary_trigger_direction = -1;
            weapon->last_hill_or_valley = weapon->last_primary_trigger;
            weapon->primary_trigger_down_ticks = 0;
        }
    }
    else if (weapon->primary_trigger == weapon->last_primary_trigger)
    {
        if (weapon->primary_trigger_direction == _weapon_trigger_secondary)
        {
            long delta = weapon->primary_trigger - weapon->last_hill_or_valley;
            weapon->primary_trigger_down_ticks = (signed char)(weapon->primary_trigger_down_ticks + 1 > 255 ? 255 : weapon->primary_trigger_down_ticks + 1);
            if (weapon->primary_trigger_down_ticks >= autofire_ticks)
            {
                if (delta < autofire_threshold && weapon->primary_trigger < 250)
                    *fire = true;
                else
                    *alternate_effect = true;
            }
        }
    }
    else
    {
        if (weapon->primary_trigger_direction == -1)
        {
            long delta = weapon->last_hill_or_valley - weapon->last_primary_trigger;
            if (delta > 20)
                *clear = true;
            weapon->last_hill_or_valley = weapon->last_primary_trigger;
            weapon->primary_trigger_direction = _weapon_trigger_secondary;
            weapon->primary_trigger_down_ticks = 0;
        }
        else if (weapon->primary_trigger_direction == _weapon_trigger_primary)
        {
            weapon->last_hill_or_valley = 0;
            weapon->primary_trigger_direction = _weapon_trigger_secondary;
            weapon->primary_trigger_down_ticks = 0;
        }
        else
        {
            long delta = weapon->primary_trigger - weapon->last_hill_or_valley;
            weapon->primary_trigger_down_ticks = (signed char)(weapon->primary_trigger_down_ticks + 1 > 255 ? 255 : weapon->primary_trigger_down_ticks + 1);
            if (weapon->primary_trigger_down_ticks >= autofire_ticks)
            {
                if (delta < autofire_threshold && weapon->primary_trigger < 250)
                    *fire = true;
                else
                    *alternate_effect = true;
            }
        }
    }
    bool useful = true;
    if (weapon_is_depleted(weapon_index))
        useful = false;
    if (!useful && *alternate_effect)
    {
        *alternate_effect = false;
        *fire = true;
    }
    if (weapon->primary_trigger == 0 && !*fire && !*alternate_effect)
        *clear = true;
    if (!*clear && *fire && ((trigger->flags & FLAG(_weapon_trigger_did_primary_autofire_action_bit)) != 0 || (trigger->flags & FLAG(_weapon_trigger_did_secondary_autofire_action_bit)) != 0))
        *fire = false;
    if (!*clear && *alternate_effect && ((trigger->flags & FLAG(_weapon_trigger_did_secondary_autofire_action_bit)) != 0 ||
        ((trigger_definition->flags & FLAG(_weapon_trigger_autofire_single_action_bit)) != 0 &&
        (trigger->flags & FLAG(_weapon_trigger_did_primary_autofire_action_bit)) != 0)))
        *alternate_effect = false;
    weapon->last_primary_trigger = weapon->primary_trigger;
    weapon->primary_trigger = 0;
}

void weapon_magazine_execute_reload(long weapon_index, short magazine_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_magazine *magazine = &weapon->magazines[magazine_index];
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
    if (magazine_definition->flags & FLAG(_weapon_magazine_wastes_rounds_when_reloaded_bit))
        magazine->rounds_loaded = 0;
    bool infinite = ::weapon_has_infinite_ammo(weapon_index);
    short rounds;
    if (infinite)
        rounds = (short)(magazine->rounds_loaded + magazine_definition->rounds_reloaded);
    else
    {
        long inventory = weapon_get_rounds_inventory(weapon_index, magazine_index, false);
        rounds = (short)(magazine->rounds_loaded + (magazine_definition->rounds_reloaded > inventory ? inventory : magazine_definition->rounds_reloaded));
    }
    rounds = rounds > magazine_definition->rounds_loaded_maximum ? magazine_definition->rounds_loaded_maximum : rounds;
    if (!infinite && (weapon->item.inventory_flags & FLAG(_item_belongs_to_player_bit)))
        weapon_take_inventory_rounds(weapon_index, magazine_index, rounds - magazine->rounds_loaded);
    magazine->rounds_loaded = rounds;
    weapon_delay_predicted_state(weapon_index);
    weapon->weapon_disabled_by_reload_timer = weapon->weapon_disabled_by_reload_timer > magazine->reload_weapon_disable_duration ? weapon->weapon_disabled_by_reload_timer : magazine->reload_weapon_disable_duration;
    magazine->reload_timer = -1;
    magazine->reload_duration = -1;
    simulation_action_weapon_state_update(weapon_index);
}


static __forceinline long unit_current_weapon_object_get(unit_datum *unit)
{
    long weapon_index = -1;
    if (unit->unit.current_weapon_index != -1)
        weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
    return weapon_index;
}

bool weapon_setup_first_person_emulation(long weapon_index, long state_name)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;

    weapon->first_person_emulation.animation_id.clear();
    weapon->first_person_emulation.animation_time = 0.0f;
    weapon->first_person_emulation.graph_index = -1;
    weapon->first_person_emulation.state_name = -1;
    weapon->first_person_emulation.weapon_slot = 0;
    emulated_first_person_handle_sound_interruptions(weapon_index, state_name, false);
    if (weapon->item.inventory_unit_index != -1) {
        unit_datum *unit = (unit_datum *)weapon_get(weapon->item.inventory_unit_index);
        if (unit->unit.player_index != -1) {
            const weapon_first_person_interface_definition *interface_definition =
                weapon_definition_get_first_person_interface_by_character(
                    (const weapon_definition *)definition, player_get_character_type(unit->unit.player_index));
            if (interface_definition && interface_definition->animations.index != -1) {
                c_animation_manager manager;
                if (manager.reset_graph(interface_definition->animations.index, -1, true)) {
                    long impulse = _string_id_global__current;
                    unit_datum *owner = (unit_datum *)weapon_get(weapon->item.inventory_unit_index);
                    bool dual_wielding = false;
                    if ((unsigned char)owner->unit.current_weapon_index != 255 && (unsigned char)owner->unit.secondary_weapon_index != 255)
                        dual_wielding = true;
                    if (dual_wielding)
                        impulse = _string_id_global__dual;
                    c_animation_id animation_id = manager.find_impulse_or_state_animation_id(impulse, _string_id_global__current, state_name);
                    if (animation_id.m_index >= 0) {
                        weapon->first_person_emulation.graph_index = interface_definition->animations.index;
                        weapon->first_person_emulation.animation_id = animation_id;
                        weapon->first_person_emulation.animation_time = 0.0f;
                        weapon->first_person_emulation.state_name = state_name;
                        weapon->first_person_emulation.weapon_slot = unit_current_weapon_object_get((unit_datum *)weapon_get(
                                                                       weapon->item.inventory_unit_index)) != weapon_index;
                        object_wake(weapon_index);
                        if (first_person_weapon_state_makes_weapon_busy(state_name)) {
                            long ticks = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, state_name, 1);
                            weapon->state_timer = weapon->state_timer > ticks ? weapon->state_timer : ticks;
                        }
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

enum e_director_perspective;

// @address 0x366a60 ?emulated_first_person_animation_callback@@YAXPBUs_animation_event_data@@J@Z
void emulated_first_person_animation_callback(const s_animation_event_data *event_data, long user_param)
{
    if (user_param == -1)
        return;
    object_header_datum *headers = (object_header_datum *)object_header_data->data;
    weapon_datum *weapon = (weapon_datum *)headers[datum_index_to_absolute_index(user_param)].datum;
    if (!weapon->item.inventory_state)
        return;
    long owner_unit_index = weapon->item.inventory_unit_index;
    if (owner_unit_index == -1)
        return;
    unit_datum *unit = (unit_datum *)headers[datum_index_to_absolute_index(owner_unit_index)].datum;
    long player_index = unit->unit.player_index;
    bool in_first_person = false;
    long perspective = -1;
    do {
        if (player_index != -1)
            perspective = player_mapping_get_next_output_user(player_index, perspective);
        if (perspective == -1)
            break;
        if (tls_director_globals()->director_info[perspective].perspective == _director_perspective_first_person) {
            in_first_person = true;
            break;
        }
    } while (tls_director_globals()->director_info[perspective].perspective != _director_perspective_first_person);
    if (in_first_person)
        return;
    if (event_data->event_type == _animation_event_sound_trigger && event_data->event_tag_index != -1) {
        if (((event_data->event_flags) & (1 << _key_event_first_person_only)) != 0)
            return;
        long marker_name = event_data->marker_name;
        object_marker marker;
        if (marker_name == -1 || marker_name == _string_id_global__unused
            || internal_object_get_markers_by_string_id(user_param, marker_name, &marker, 1, false) < 1) {
            marker.node_index = 0;
            marker.node_matrix.position = *global_origin3d;
            marker.node_matrix.forward = *global_forward3d;
        }
        bool play_sound = true;
        if (((event_data->event_flags) & (1 << _key_event_fp_no_aged_weapons)) != 0
            && weapon_is_age_based(weapon_get(user_param)->definition_index)
            && weapon_is_depleted(user_param))
            play_sound = false;
        if (!play_sound)
            return;
        weapon->current_sound_index = object_impulse_sound_new(user_param, event_data->event_tag_index, marker.node_index,
            &marker.node_matrix.position, &marker.node_matrix.forward, 1.0f);
        weapon->current_sound_state = weapon->first_person_emulation.state_name;
        return;
    }
    if (event_data->event_type == _animation_event_effect_trigger) {
        if (event_data->event_tag_index == -1)
            return;
        s_damage_owner damage_owner;
        damage_compute_damage_owner_from_object_index(user_param, &damage_owner);
        long marker_name = event_data->marker_name;
        if (marker_name != -1 && marker_name != _string_id_empty_string) {
            ::effect_new_attached_from_marker_name(event_data->event_tag_index, &damage_owner, _string_id_global__reload_empty,
                user_param, (unsigned short)-1, marker_name, 0.0f, 0.0f, 0,
                0, 0, _effect_not_deterministic);
            return;
        }
        effect_new_from_object(event_data->event_tag_index, &damage_owner, 104, user_param, 0.0f, 0.0f, 0, 0, _effect_not_deterministic);
    }
}

static __forceinline void weapons_inl_clear_first_person_emulation(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    float authored_time = k_real_zero_storage;
    weapon->first_person_emulation.animation_id.clear();
    weapon->first_person_emulation.animation_time = authored_time;
    weapon->first_person_emulation.graph_index = -1;
    weapon->first_person_emulation.state_name = -1;
    weapon->first_person_emulation.weapon_slot = 0;
}

// @address 0x366778 emulated_first_person_handle_sound_interruptions
extern "C" void emulated_first_person_handle_sound_interruptions(long weapon_index, long new_state, bool force_interruption)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    long sound_index = weapon->current_sound_index;
    bool stop = sound_index != -1;
    if (!force_interruption) {
        long animation = weapon->current_sound_state;
        if (animation == weapon->first_person_emulation.state_name)
            stop = false;
        if (animation == _string_id_global__reload_continue_empty || animation == _string_id_global__reload_continue_full || animation == _string_id_global__reload_exit || animation == _string_id_global__overheating)
            stop = false;
    }
    if (stop) {
        sound_stop_impulse(sound_index);
        weapon->current_sound_index = -1;
        weapon->current_sound_state = -1;
    }
}

bool weapon_update_first_person_emulation(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    bool result = false;
    if (weapon->first_person_emulation.graph_index != -1
        && weapon->first_person_emulation.animation_id.valid())
    {
        c_animation_manager animation_manager;
        if (animation_manager.reset_graph(weapon->first_person_emulation.graph_index, -1, true))
        {
            c_animation_channel animation_channel;
            if (animation_manager.setup_animation_channel_by_index(&animation_channel,
                    weapon->first_person_emulation.animation_id,
                    weapon->first_person_emulation.weapon_slot
                        ? ((1 << _animation_playback_autoplay_bit) | (1 << _animation_playback_ignore_effect_events) | (1 << _animation_playback_left_arm_sounds_allowed) | (1 << _animation_playback_custom_animation_bit))
                        : ((1 << _animation_playback_autoplay_bit) | (1 << _animation_playback_ignore_effect_events) | (1 << _animation_playback_right_arm_sounds_allowed) | (1 << _animation_playback_custom_animation_bit))))
            {
                weapons_set_frame_position_from_authored_time(&animation_channel, weapon->first_person_emulation.animation_time);
                animation_manager.update_animation_channel(&animation_channel, emulated_first_person_animation_callback, weapon_index);
                result = !animation_channel.playback_complete();
                weapon->first_person_emulation.animation_time = animation_channel.get_authored_time();
            }
            animation_channel_initialize_and_disable(&animation_channel);
        }
        if (!result)
            weapons_inl_clear_first_person_emulation(weapon_index);
    }
    return result;
}

/* natural-source functions added for the new records */
struct s_predicted_weapon_fire_data;


void weapon_set_initial_rounds_from_scenario_weapon(long weapon_index, const s_scenario_weapon *scenario_weapon)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (definition->magazines.s_tag_block::count > 0) {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, _weapon_magazine_primary);
        short rounds_loaded = scenario_weapon->rounds_loaded > 0 ? scenario_weapon->rounds_loaded
            : (magazine_definition->rounds_loaded_maximum > magazine_definition->rounds_total_initial
                ? magazine_definition->rounds_total_initial : magazine_definition->rounds_loaded_maximum);
        short rounds_total = scenario_weapon->rounds_total > 0 ? scenario_weapon->rounds_total
            : magazine_definition->rounds_total_initial;
        if (campaign_skull_available(5)) {
            rounds_loaded /= 2;
            rounds_total /= 2;
        }
        weapon_set_initial_rounds(weapon_index, 0, rounds_loaded, rounds_total);
    }
}

void weapons_fire_barrels()
{
    c_object_iterator<weapon_datum> iterator;
    iterator.begin(_object_mask_weapon, FLAG(_object_header_awake_bit));
    while (iterator.next()) {
        weapon_datum *weapon = iterator.get_datum();
        if ((weapon->flags & FLAG(_weapon_create_projectiles_bit)) != 0)
            weapon_fire_barrels(iterator.get_index(), 0, 0, false, -1);
    }
}

// 0x349888

// @address 0x35f760 ?weapon_fire_barrels@@YAXJPBUs_predicted_weapon_fire_data@@J_NJ@Z
void weapon_fire_barrels(long weapon_index, const s_predicted_weapon_fire_data *predicted_weapon_fire_data, long predicted_weapon_fire_data_count, bool fired_from_networking,
    long force_fire_barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    for (long barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        if (barrel_index == force_fire_barrel_index || (barrel->flags & FLAG(_weapon_barrel_create_projectiles_bit)) != 0) {
            weapon_barrel_create_projectiles(weapon_index, (short)barrel_index, predicted_weapon_fire_data, predicted_weapon_fire_data_count, fired_from_networking);
            barrel->flags &= ~FLAG(_weapon_barrel_create_projectiles_bit);
        }
    }
    weapon->weapon_flags.set(_weapon_create_projectiles_bit, false);
}

static __forceinline void weapons_inl_reset_first_person_emulation(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon->first_person_emulation.animation_id.clear();
    weapon->first_person_emulation.animation_time = 0.0f;
    weapon->first_person_emulation.graph_index = -1;
    weapon->first_person_emulation.state_name = -1;
    weapon->first_person_emulation.weapon_slot = 0;
}

// @address 0x35f830 ?weapon_place@@YAJJPBUs_scenario_weapon@@@Z
void weapon_place(long weapon_index, const s_scenario_weapon *scenario_weapon)
{
    weapon_datum *weapon = (weapon_datum *)object_get_and_verify_type(weapon_index, _object_mask_weapon);
    weapon_set_initial_rounds_from_scenario_weapon(weapon_index, scenario_weapon);
    object_set_at_rest(weapon_index, (scenario_weapon->flags & FLAG(_weapon_created_at_rest_bit)) != 0);
    object_set_invalid_for_recycling(weapon_index, true);
    if (!((unsigned char)((scenario_weapon->flags >> _weapon_does_accelerate_bit) & 1)))
        weapon->item.inventory_flags = weapon->item.inventory_flags | FLAG(_item_does_not_accelerate_bit);
    else
        weapon->item.inventory_flags = weapon->item.inventory_flags & 251;
    if (!(scenario_weapon->flags & FLAG(_weapon_created_at_rest_bit)))
        weapon->item.object.relative_position.z = weapon->item.object.relative_position.z + 0.05f;
    item_multiplayer_at_rest_state_initialize(weapon_index);
}

bool weapon_new(long weapon_index, object_placement_data *placement, bool *out_of_memory)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    short i;

    weapon->state = _weapon_state_idle;
    weapon->overheated_effect_index = -1;
    weapon->desired_power = 0.0f;
    weapon->current_power = 0.0f;
    weapon_set_state(weapon_index, _weapon_state_idle, true);
    weapon->tracked_object_index = -1;
    weapon->tracked_model_target_index = -1;
    weapon->tracked_object_last_target_acquisition_time = 0;
    weapon->primary_trigger_direction = _weapon_trigger_primary;
    weapon->primary_trigger_down_ticks = 0;
    weapon->last_hill_or_valley = 0;
    weapon->last_primary_trigger = 0;
    for (i = 0; i < definition->magazines.s_tag_block::count; i++) {
        weapon_magazine *magazine = &weapon->magazines[i];
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, i);
        magazine->rounds_loaded = magazine_definition->rounds_total_initial > magazine_definition->rounds_loaded_maximum
            ? magazine_definition->rounds_loaded_maximum : magazine_definition->rounds_total_initial;
        magazine->rounds_inventory = magazine_definition->rounds_total_initial - magazine->rounds_loaded > magazine_definition->rounds_inventory_maximum
            ? magazine_definition->rounds_inventory_maximum : magazine_definition->rounds_total_initial - magazine->rounds_loaded;
    }
    for (i = 0; i < definition->trigger_count; i++)
        weapon->triggers[i].charging_effect_index = -1;
    for (i = 0; i < definition->barrel_count; i++) {
        weapon_barrel *barrel = &weapon->barrels[i];
        barrel->firing_idle_ticks = 127;
        barrel->effect_index = -1;
    }
    weapon->multiplayer_weapon_identifier = -1;
    weapon->simulation_weapon_identifier = (short)weapon_index;
    weapons_inl_reset_first_person_emulation(weapon_index);
    weapon->current_sound_index = -1;
    weapon->current_sound_state = -1;
    return true;
}

void weapon_barrel_add_fire_error(long weapon_index, long barrel_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);

    if (definition->barrel_count > barrel_index) {
        weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
        weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
        bool dual_wielded = weapon_is_dual_wielded(weapon_index);
        long owner_unit_index = -1;
        if (weapon->item.inventory_state)
            owner_unit_index = weapon->item.inventory_unit_index;
        float theta = unit_get_weapon_dual_error_theta(owner_unit_index, weapon_index);
        if (definition->m_flags.test(_weapon_uses_old_dual_weapon_error_bit))
            theta = dual_wielded ? 1.0f : 0.0f;
        barrel->angle_change_scale = barrel->angle_change_scale + barrel_definition->runtime_angle_change_acceleration_rate * game_tick_length();
        barrel->angle_change_scale = barrel->angle_change_scale > 1.0f ? 1.0 : barrel->angle_change_scale;
        float rate = theta * barrel_definition->runtime_dual_error_acceleration_rate + (1.0f - theta) * barrel_definition->runtime_error_acceleration_rate;
        barrel->current_error = barrel->current_error + rate * game_tick_length();
        barrel->current_error = barrel->current_error > 1.0f ? 1.0f : barrel->current_error;
    }
}

struct s_projectile_targeting_data;


// 0x34a308

// @address 0x3601e0 ?weapon_handle_potential_inventory_item@@YA_NJJJJPAF@Z
// match: 0x3601e0: without __restrict rounds_picked_up moves to r24 and the prologue gains a li r8,0 (19 words)
bool weapon_handle_potential_inventory_item(long weapon_index, long item_index, long unit_index, long player_index, short *__restrict rounds_picked_up)
{
    bool item_has_rounds = false;
    bool result = false;
    *rounds_picked_up = 0;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_datum *item = weapon_get(item_index);
    _object_definition *item_definition = TAG_GET('obje', _object_definition, item->definition_index);
    for (short magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++) {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
        weapon_magazine *magazine = &weapon->magazines[magazine_index];
        short rounds_available = magazine_definition->rounds_inventory_maximum - magazine->rounds_inventory;
        if (rounds_available > 0) {
            weapon_magazine *item_magazine = 0;
            short rounds = 0;
            if (weapon->definition_index == item->definition_index) {
                item_magazine = &item->magazines[magazine_index];
                if (((1 << item_definition->type) & _object_mask_weapon) && weapon_can_be_dual_wielded(item_index))
                    rounds = item_magazine->rounds_inventory > rounds_available ? rounds_available : item_magazine->rounds_inventory;
                else
                    rounds = item_magazine->rounds_inventory + item_magazine->rounds_loaded > rounds_available
                        ? rounds_available
                        : item_magazine->rounds_inventory + item_magazine->rounds_loaded;
                result = rounds > 0;
            }
            else {
                for (short ammunition_index = 0; ammunition_index < magazine_definition->ammunition_objects_count; ammunition_index++) {
                    s_magazine_ammunition *ammunition = &magazine_definition->ammunition_objects[ammunition_index];
                    if (ammunition->definition_index == item->definition_index) {
                        rounds = ammunition->rounds > rounds_available ? rounds_available : ammunition->rounds;
                        result = true;
                        break;
                    }
                }
            }
            if (rounds > 0 && !game_is_predicted()) {
                if (item_magazine) {
                    short inventory_rounds = item_magazine->rounds_inventory > rounds ? rounds : item_magazine->rounds_inventory;
                    short loaded_rounds = item_magazine->rounds_loaded > rounds - inventory_rounds ? rounds - inventory_rounds : item_magazine->rounds_loaded;
                    item_magazine->rounds_inventory -= inventory_rounds;
                    item_magazine->rounds_loaded -= loaded_rounds;
                    if (item_magazine->rounds_inventory > 0 || item_magazine->rounds_loaded > 0)
                        item_has_rounds = true;
                }
                magazine->rounds_inventory += rounds;
                *rounds_picked_up += rounds;
                weapon_delay_predicted_state(weapon_index);
            }
        }
    }
    if (result) {
        object_wake(weapon_index);
        object_wake(item_index);
        if (game_simulation_predicted()) {
            simulation_request_object_refresh(item_index);
            result = false;
        }
        else {
            bool item_is_weapon = ((1 << item_definition->type) & _object_mask_weapon) != 0;
            bool dual_wielded = item_is_weapon ? weapon_can_be_dual_wielded(item_index) : false;
            if (!item_has_rounds && !dual_wielded)
                object_delete(item_index);
            if ((1 << item_definition->type) & _object_mask_weapon) {
                if (player_get_first_output_user(player_index) != -1 && definition->pickup_sound != -1)
                    unspatialized_impulse_sound_new(definition->pickup_sound, 1.0f);
            }
            else {
                equipment_definition_handle_pickup(player_index, item->definition_index);
            }
            simulation_action_pickup_ammo(unit_index, item->definition_index, weapon->definition_index, *rounds_picked_up);
            simulation_action_weapon_state_update(weapon_index);
            if ((1 << item_definition->type) & _object_mask_weapon)
                simulation_action_object_update(item_index, FLAG(_simulation_weapon_update_ammo_bit));
        }
    }
    return result;
}

#if !defined(_XBOX) || defined(__clang__)
void weapon_redraw_lowered_sword(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    const weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (definition->weapon_class_name != _string_id_global__sword || weapon->item.inventory_state != _item_inventory_state_readied ||
        !weapon->weapon_flags.test(_weapon_turned_on_bit) || weapon_get_age(weapon_index) >= 1.0f)
        return;

    // Normal equip wakes the object through weapon_set_state. A lowered sword can
    // be asleep, which skips both the turn-on countdown and attachment updates.
    object_wake(weapon_index);
    weapon->weapon_flags.set(_weapon_turned_on_bit, false);
    weapon->turn_on_timer = (unsigned char)PIN(game_seconds_to_ticks_round(definition->turn_on_time), 0, 255);
}
#endif

void weapon_ready(long weapon_index, bool silent, bool immediate)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);

    weapon_reset(weapon_index);
    weapon_set_state(weapon_index, _weapon_state_ready, true);
    if (!silent) {
        weapon_effect_new(weapon_index, -1, definition->ready_effect, 0.0f, 0.0f);
        damage_effect_new_on_weapon(weapon_index, definition->ready_damage_effect);
    }
    if (immediate) {
        weapon->state_timer = 0;
    } else {
        weapon->weapon_flags.set(_weapon_turned_on_bit, false);
        weapon->turn_on_timer = (unsigned char)(game_seconds_to_ticks_round(definition->turn_on_time) < 255
            ? game_seconds_to_ticks_round(definition->turn_on_time) : 255);
        weapon->weapon_flags.set(_weapon_ready_for_use_bit, false);
        weapon->ready_for_use_timer = (unsigned char)(game_seconds_to_ticks_round(definition->weapon_ready_for_use_time_seconds) < 255
            ? game_seconds_to_ticks_round(definition->weapon_ready_for_use_time_seconds) : 255);
        weapon->state_timer = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, _string_id_global__ready, 1);
    }
}

bool weapon_put_away(long weapon_index, bool silent, bool immediate)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;
    long trigger_index;
    long barrel_index;

    for (trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++)
        weapon_trigger_recover(weapon_index, (short)trigger_index, false);
    for (barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++)
        weapon_barrel_recover(weapon_index, (short)barrel_index, false);
    if (weapon_set_state(weapon_index, _weapon_state_put_away, immediate)) {
        weapon->state_timer = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, _string_id_global__put_away, 1);
        result = true;
    }
    return result;
}

bool weapon_can_be_fired(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = true;
    if (weapon_is_depleted(weapon_index)) {
        result = false;
    } else if (definition->magazines.s_tag_block::count > 0) {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, _weapon_magazine_primary);
        if (magazine_definition->rounds_loaded_maximum > 0 &&
            weapon->magazines[_weapon_magazine_primary].rounds_loaded == 0 &&
            weapon->magazines[_weapon_magazine_primary].rounds_inventory == 0 &&
            !::weapon_has_infinite_ammo(weapon_index))
            result = false;
    }
    return result;
}

bool weapon_reload(long weapon_index, long magazine_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;

    if (magazine_index >= 0 && magazine_index < definition->magazines.s_tag_block::count &&
        weapon_magazine_start_or_continue_reload(weapon_index, (short)magazine_index))
        result = true;
    if (result) {
        long trigger_index;
        long barrel_index;
        object_wake(weapon_index);
        for (trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++)
            weapon_trigger_recover(weapon_index, (short)trigger_index, false);
        for (barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
            weapons_inl_reload_clear_empty_click_bit(weapon_index, (short)barrel_index);
            if ((unsigned short)definition->weapon_type != _weapon_type_shotgun)
                weapons_barrel_idle(weapon_index, (short)barrel_index);
        }
    }
    return result;
}

void weapon_steal_goodies(long weapon_index, long victim_weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_datum *victim = weapon_get(victim_weapon_index);

    object_wake(weapon_index);
    object_wake(victim_weapon_index);
    if (weapon->definition_index == victim->definition_index) {
        weapon_definition *definition = weapon_definition_get(weapon->definition_index);
        long magazine_index;
        for (magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++) {
            weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
            weapon_magazine *magazine = &weapon->magazines[magazine_index];
            weapon_magazine *victim_magazine = &victim->magazines[magazine_index];
            if (magazine->rounds_inventory < magazine_definition->rounds_inventory_maximum && victim_magazine->rounds_inventory > 0) {
                long room = magazine_definition->rounds_inventory_maximum - magazine->rounds_inventory;
                long taken = victim_magazine->rounds_inventory > room ? room : victim_magazine->rounds_inventory;
                magazine->rounds_inventory = magazine->rounds_inventory + taken;
                victim_magazine->rounds_inventory = victim_magazine->rounds_inventory - taken;
            }
            if (magazine->rounds_inventory < magazine_definition->rounds_inventory_maximum && victim_magazine->rounds_loaded > 0) {
                long room = magazine_definition->rounds_inventory_maximum - magazine->rounds_inventory;
                long taken = victim_magazine->rounds_loaded > room ? room : victim_magazine->rounds_loaded;
                magazine->rounds_inventory = magazine->rounds_inventory + taken;
                victim_magazine->rounds_loaded = victim_magazine->rounds_loaded - taken;
            }
        }
        if (weapon->age > victim->age) {
            float age = weapon->age;
            weapon->age = victim->age;
            victim->age = age;
        }
    }
}

void weapon_set_total_rounds(long weapon_index, short *rounds_array)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    for (short magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++) {
        weapon_magazine *magazine = &weapon->magazines[magazine_index];
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
        short rounds = rounds_array[magazine_index];
        magazine->rounds_loaded = magazine->rounds_loaded > rounds ? rounds : magazine->rounds_loaded;
        magazine->rounds_inventory = rounds - magazine->rounds_loaded > magazine_definition->rounds_inventory_maximum
            ? magazine_definition->rounds_inventory_maximum : rounds - magazine->rounds_loaded;
    }
    simulation_action_weapon_state_update(weapon_index);
    object_wake(weapon_index);
}

void weapon_set_current_amount(long weapon_index, float current_amount)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool age_based = weapon_is_age_based(weapon_get(weapon_index)->definition_index);
    current_amount = MIN(MAX(current_amount, 0.0f), 1.0f);
    if (age_based) {
        weapon->age = 1.0f - current_amount;
    } else if (definition->magazines.s_tag_block::count > 0) {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, _weapon_magazine_primary);
        weapon_magazine *magazine = &weapon->magazines[_weapon_magazine_primary];
        short rounds_loaded = (short)(long)(magazine_definition->rounds_loaded_maximum * current_amount + 0.5f);
        short rounds_inventory = magazine->rounds_inventory + (magazine->rounds_loaded - rounds_loaded);
        magazine->rounds_inventory = MIN(MAX(rounds_inventory, 0), magazine_definition->rounds_inventory_maximum);
        magazine->rounds_loaded = rounds_loaded;
    }
    object_wake(weapon_index);
    simulation_action_weapon_state_update(weapon_index);
}

void weapon_report_kill(long weapon_index, long object_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);

    if (definition->m_flags.test(_weapon_ages_with_each_kill_bit)) {
        unsigned long *victim = (unsigned long *)object_try_and_get_and_verify_type(object_index, _object_mask_unit);
        if (victim) {
            float scale = 1.0f;
            if (tls_game_globals()->options.game_mode == _game_mode_campaign) {
                switch ((TAG_GET('unit', unit_definition, *victim))->default_team) {
                case _campaign_team_flood:
                case _campaign_team_sentinel:
                    scale = 0.25f;
                    break;
                }
            }
            weapon_age(weapon_index, scale * 0.1f);
            simulation_action_weapon_state_update(weapon_index);
        }
    }
}


bool weapon_barrel_check_for_reload(long weapon_index, long barrel_index)
{
    weapon_datum *object = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(object->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    bool result = false;
    short magazine_index = barrel_definition->magazine_index;
    long magazine_index_int = magazine_index;

    if (magazine_index_int != -1) {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, barrel_definition->magazine_index);
        weapon_magazine *magazine = &object->magazines[barrel_definition->magazine_index];
        short rounds_loaded = magazine->rounds_loaded;
        if ((rounds_loaded < barrel_definition->rounds_per_shot && !test_bit(barrel_definition->flags, _weapon_barrel_can_fire_with_partial_ammunition_bit)) ||
            rounds_loaded < barrel_definition->minimum_rounds_loaded_per_shot || rounds_loaded == 0) {
            long rounds = weapon_get_rounds_inventory(weapon_index, magazine_index_int, false);
            if ((rounds > 0 || ::weapon_has_infinite_ammo(weapon_index)) &&
                rounds_loaded < magazine_definition->rounds_loaded_maximum) {
                if (!test_bit(object->control_flags, _weapon_control_user_busy_bit) && object->item.object.parent_object_index != -1)
                    weapon_owner_submit_reload_action(weapon_index, magazine_index, false);
                result = true;
            } else {
                long trigger_index;
                long barrel;
                for (trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++)
                    weapon_trigger_recover(weapon_index, (short)trigger_index, false);
                for (barrel = 0; barrel < definition->barrel_count; barrel++) {
                    weapon_barrel *barrel_state = &object->barrels[barrel];
                    if (barrel_state->state == _barrel_state_firing)
                        weapon_barrel_recover(weapon_index, (short)barrel, true);
                }
            }
        }
    }
    return result;
}

static __forceinline bool weapons_magazine_state_compatible(short current, short target)
{
    bool result = false;
    switch (current) {
    case _magazine_idle:
    case _magazine_unchambered:
        result = true;
        break;
    case _magazine_reloading_continuous_ending:
        if (target == _magazine_reloading_continuous_underway)
            result = true;
        break;
    }
    return result;
}

static __forceinline bool weapons_weapon_can_start_reload(long weapon_index)
{
    weapon_datum *object = weapon_get(weapon_index);
    return !object->triggers[_weapon_trigger_primary].state && !object->triggers[_weapon_trigger_secondary].state && (short)object->state <= _weapon_state_secondary_recoil;
}

bool weapon_magazine_start_or_continue_reload(long weapon_index, short magazine_index)
{
    weapon_datum *object = weapon_get(weapon_index);
    weapon_magazine *state = &object->magazines[magazine_index];
    weapon_definition *definition = weapon_definition_get(object->definition_index);
    weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
    bool result = false;
    long target_state;

    if ((short)(unsigned short)definition->weapon_type == _weapon_type_shotgun) {
        if (state->state == _magazine_reloading_continuous_underway || state->state == _magazine_reloading_continuous_ending)
            target_state = _magazine_reloading_continuous_underway;
        else
            target_state = _magazine_reloading_continuous_starting;
    } else {
        target_state = _magazine_reloading_single;
    }
    if (((short)(unsigned short)definition->weapon_type != _weapon_type_shotgun || state->shotgun_chambered_timer <= 0) &&
        weapons_magazine_state_compatible(state->state, (short)target_state) &&
        weapons_weapon_can_start_reload(weapon_index)) {
        long inventory = weapon_get_rounds_inventory(weapon_index, magazine_index, false);
        if (inventory > 0 || ::weapon_has_infinite_ammo(weapon_index)) {
            if (state->rounds_loaded < magazine_definition->rounds_loaded_maximum) {
                weapon_set_state(weapon_index, magazine_index + 5, false);
                ::weapon_magazine_set_state(weapon_index, magazine_index, (short)target_state);
                weapon_effect_new(weapon_index, -1, magazine_definition->reloading_effect_index, 0.0f, 0.0f);
                result = true;
            }
        }
    }
    return result;
}

// @address 0x362cc8 ?weapon_magazine_start_chamber@@YAXJF@Z
void weapon_magazine_start_chamber(long weapon_index, short magazine_index)
{
    weapon_datum *object = weapon_get(weapon_index);
    weapon_magazine *state = &object->magazines[magazine_index];

    if (weapons_magazine_state_compatible(state->state, _magazine_chambering) && weapons_weapon_can_start_reload(weapon_index)) {
        weapon_definition *definition = weapon_definition_get(object->definition_index);
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
        weapon_effect_new(weapon_index, -1, magazine_definition->chambering_effect_index, 0.0f, 0.0f);
        weapon_set_state(weapon_index, magazine_index + 3, false);
        ::weapon_magazine_set_state(weapon_index, magazine_index, _magazine_chambering);
    }
}

static __forceinline void weapons_trigger_set_state(long weapon_index, short trigger_index, short state, short timer)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon->triggers[trigger_index].state = (signed char)state;
    weapon->triggers[trigger_index].state_timer = timer;
}

void weapon_trigger_fully_charged(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);

    weapons_trigger_set_state(weapon_index, trigger_index, _trigger_state_charged, (short)game_seconds_to_ticks_round(trigger_definition->charged_time));
    weapon_set_state(weapon_index, trigger_index + 7, true);
    weapon_send_message_to_unit(weapon_index, _unit_message_weapon_charged);
}


// @address 0x362f68
void weapon_trigger_release_charge(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    if (trigger_definition->discharge_effect_index != -1)
        weapon_effect_new(weapon_index, -1, trigger_definition->discharge_effect_index, 0.0f, 0.0f);
    if (trigger_definition->discharge_damage_effect_index != -1)
        damage_effect_new_on_weapon(weapon_index, trigger_definition->discharge_damage_effect_index);
    if (trigger_definition->spew_time > 0.0f)
        weapons_trigger_set_state(weapon_index, trigger_index, _trigger_state_spewing, (short)game_seconds_to_ticks_round(trigger_definition->spew_time));
    else
    {
        if (trigger_definition->secondary_barrel_index != -1)
            weapon_barrel_set_fire_bit(weapon_index, trigger_definition->secondary_barrel_index, true);
        if (trigger_definition->behavior == _weapon_trigger_behavior_sword_charge)
        {
            float minimum_distance = 0.9f;
            object_header_datum *entries = (object_header_datum *)object_header_data->data;
            weapon_datum *weapon_data = (weapon_datum *)entries[datum_index_to_absolute_index(weapon_index)].datum;
            if (weapon_data->item.inventory_state)
            {
            if (weapon_data->item.inventory_unit_index != -1)
            {
                long unit_index = weapon_data->item.inventory_unit_index;
                unit_datum *unit = (unit_datum *)entries[datum_index_to_absolute_index(unit_index)].datum;
                s_aim_assist_targeting_result *targeting = &unit->unit.aim_assist_data;
                bool lunge = false;
                long target_index = -1;
                if (targeting->primary_autoaim_level > 0.0f && object_try_and_get_unsafe_and_verify_type(targeting->object_index, _object_mask_unit))
                {
                    target_index = targeting->object_index;
                    real_point3d target_origin;
                    real_point3d unit_origin;
                    object_get_origin(targeting->object_index, &target_origin);
                    object_get_origin(unit_index, &unit_origin);
                    if (distance_squared3d(&target_origin, &unit_origin) > minimum_distance * minimum_distance)
                        lunge = true;
                }
                action_request request = {};
                memset(&request, 0, sizeof(request));
                request.type = _action_melee_player;
                request.melee_player.melee_player_type = (lunge != false) + 1;
                request.melee_player.target_unit_index = target_index;
                if (lunge && simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
                    request.melee_player.melee_prediction_type = _unit_melee_prediction_remote;
                else
                    request.melee_player.melee_prediction_type = _unit_melee_prediction_local;
                action_submit(unit_index, &request);
            }
            }
        }
        weapon_trigger_recover(weapon_index, trigger_index, true);
    }
}

static __forceinline void weapons_trigger_idle(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon->triggers[trigger_index].state_timer = 0;
    weapon->triggers[trigger_index].state = _trigger_state_idle;
    if ((unsigned short)definition->weapon_type == _weapon_type_spartan_laser)
        weapon_send_message_to_unit(weapon_index, _unit_message_weapon_idle);
}

void weapon_trigger_recover(long weapon_index, short trigger_index, bool clear_firing_flags)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_trigger *state = &weapon->triggers[trigger_index];

    weapons_trigger_idle(weapon_index, trigger_index);
    if (clear_firing_flags) {
        state->flags &= ~FLAG(_weapon_trigger_did_primary_autofire_action_bit);
        state->flags &= ~FLAG(_weapon_trigger_did_secondary_autofire_action_bit);
    }
    if (state->charging_effect_index != -1) {
        effect_stop(state->charging_effect_index, true);
        state->charging_effect_index = -1;
    }
}

void weapon_trigger_begin_tracking(long weapon_index, short trigger_index)
{
    long node = -1;
    weapon_datum *object = weapon_get(weapon_index);

    if (object->item.inventory_state)
        node = object->item.inventory_unit_index;
    object->triggers[trigger_index].state = _trigger_state_tracking;
    object->triggers[trigger_index].state_timer = 0;
    if (node != -1)
        ::unit_unzoom(node, 1);
}

void weapon_trigger_begin_locked(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
    long ticks = game_seconds_to_ticks_round(trigger_definition->lock_on_hold_time);

    weapons_trigger_set_state(weapon_index, trigger_index, _trigger_state_locked, (short)ticks);
    if (owner_unit_index != -1)
        ::unit_unzoom(owner_unit_index, true);
}

void weapon_trigger_begin_locking(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
    long ticks = game_seconds_to_ticks_round(trigger_definition->lock_on_acquire_time);

    weapons_trigger_set_state(weapon_index, trigger_index, _trigger_state_locking, (short)ticks);
    if (owner_unit_index != -1)
        ::unit_unzoom(owner_unit_index, true);
}

void weapon_trigger_begin_charging(long weapon_index, short trigger_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_trigger_definition *trigger_definition = trigger_definition_get(definition, trigger_index);
    weapon_trigger *state = &weapon->triggers[trigger_index];
    long owner = weapon_owner_unit_index_get(weapon_index);

    state->charging_effect_index = weapon_effect_new(weapon_index, -1, trigger_definition->charging_effect_index, 0.0f, 0.0f);
    damage_effect_new_on_weapon(weapon_index, trigger_definition->charging_damage_effect_index);
    weapons_trigger_set_state(weapon_index, trigger_index, _trigger_state_charging, (short)game_seconds_to_ticks_round(trigger_definition->charging_time));
    if (owner != -1)
        ::unit_unzoom(owner, true);
}

void weapon_reset(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    short trigger_index;
    short magazine_index;

    for (trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++) {
        weapon_trigger *trigger = &weapon->triggers[trigger_index];
        trigger->state = _trigger_state_idle;
        trigger->state_timer = 0;
    }
    for (magazine_index = 0; magazine_index < definition->magazines.s_tag_block::count; magazine_index++)
        ::weapon_magazine_set_state(weapon_index, magazine_index, _magazine_idle);

    weapon_datum *reset_weapon = weapon_get(weapon_index);
    reset_weapon->first_person_emulation.animation_id.clear();
    reset_weapon->first_person_emulation.animation_time = 0.0f;
    reset_weapon->first_person_emulation.graph_index = -1;
    reset_weapon->first_person_emulation.state_name = -1;
    reset_weapon->first_person_emulation.weapon_slot = 0;
    object_wake(weapon_index);
}

bool weapon_should_set_targeting_data(long weapon_index, s_projectile_targeting_data *targeting_data)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = true;
    short mode = (short)definition->weapon_tracking_type;

    if (mode != _weapon_tracking_type_none && targeting_data->object_index != -1) {
        object_datum *object = (object_datum *)object_try_and_get_and_verify_type(targeting_data->object_index, _object_mask_all);
        if (object && targeting_data->model_target_index != -1) {
            long model = TAG_GET('obje', _object_definition, object->definition_index)->model.index;
            if (model != -1) {
                s_model_definition *model_definition = TAG_GET('hlmt', s_model_definition, model);
                if (targeting_data->model_target_index >= 0 && targeting_data->model_target_index < model_definition->targets.count) {
                    s_model_target *node = &((s_model_target *)model_definition->targets.address)[targeting_data->model_target_index];
                    switch (mode) {
                    case _weapon_tracking_type_human:
                        result = (node->flags & FLAG(_model_target_lock_on_human_bit)) != 0;
                        break;
                    case _weapon_tracking_type_plasma:
                        result = (node->flags & FLAG(_model_target_lock_on_plasma_bit)) != 0 || (node->flags & FLAG(_model_target_lock_on_plasma_always_bit)) != 0;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

static void weapon_handle_primary_frame_event(long weapon_index)
{
    switch ((short)weapon_get(weapon_index)->state) {
    case _weapon_state_primary_chamber:
        weapon_barrel_start_ejection_port(weapon_index, _weapon_barrel_primary, true);
        break;
    case _weapon_state_secondary_chamber:
        weapon_barrel_start_ejection_port(weapon_index, _weapon_barrel_secondary, true);
        break;
    }
}

static void weapon_handle_state_finished(long weapon_index, bool looping)
{
    weapon_datum *w = weapon_get(weapon_index);
    bool restart = looping;
    long next_state = (short)w->state;
    switch ((short)w->state) {
    case _weapon_state_primary_charged:
    case _weapon_state_secondary_charged:
    {
        bool trigger_busy = w->triggers[_weapon_trigger_primary].state == _trigger_state_charging || w->triggers[_weapon_trigger_primary].state == _trigger_state_charged;
        if (trigger_busy) {
            restart = false;
            next_state = _weapon_state_idle;
        }
        break;
    }
    case _weapon_state_put_away:
        restart = false;
        break;
    default:
        next_state = _weapon_state_idle;
        break;
    }
    // match: 0x10e2f0: volatile state read (with the owner read) keeps weapon_update's add at 0x820feec4 as r27,r10,r29 (r27,r29,r10 without it).
    const volatile short &current_state = w->state;
    if (restart || next_state != current_state)
        weapon_set_state(weapon_index, next_state, true);
}

static __forceinline bool weapons_state_change_allowed(long current_state, long state)
{
    bool result = false;
    if ((unsigned long)current_state >= _weapon_state_primary_recoil) {
        if ((unsigned long)current_state < _weapon_state_primary_chamber)
            result = state >= current_state;
    } else {
        result = true;
    }
    return result;
}

static __forceinline bool weapons_is_stowed(long weapon_index)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    bool result = false;
    if (weapon->item.inventory_state == _item_inventory_state_stowed)
        result = true;
    return result;
}

static __forceinline bool weapons_unit_is_dual_wielding(long unit_index)
{
    weapon_datum *unit = weapon_get(unit_index);
    bool result = false;
    if ((unsigned char)((unit_datum *)unit)->unit.current_weapon_indices[_unit_weapon_set_primary] != 255
        && (unsigned char)((unit_datum *)unit)->unit.current_weapon_indices[_unit_weapon_set_secondary] != 255)
        result = true;
    return result;
}

bool weapon_set_state(long weapon_index, long new_state, bool immediate)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    bool result = false;
    object_wake(weapon_index);
    if (immediate || weapons_state_change_allowed((short)weapon->state, new_state)) {
        weapon_datum *object = weapon_get(weapon_index);
        if ((unsigned short)object->item.object.animation.offset != 0xffff) {
            c_animation_manager *manager = (c_animation_manager *)((char *)weapon + (short)weapon->item.object.animation.offset);
            long playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
                FLAG(_animation_playback_allow_random_variation));
            long animation_state;
            switch (new_state) {
            case _weapon_state_idle:
                animation_state = _string_id_global__idle;
                playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_loop_bit) | FLAG(_animation_playback_allow_random_start) |
                    FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
                break;
            case _weapon_state_primary_recoil:
                animation_state = _string_id_global__fire_1;
                break;
            case _weapon_state_secondary_recoil:
                animation_state = _string_id_global__fire_2;
                break;
            case _weapon_state_primary_chamber:
                animation_state = _string_id_global__chamber_1;
                break;
            case _weapon_state_secondary_chamber:
                animation_state = _string_id_global__chamber_2;
                break;
            case _weapon_state_primary_reload:
            case _weapon_state_secondary_reload:
                animation_state = _string_id_global__reload_1;
                break;
            case _weapon_state_primary_charged:
            case _weapon_state_secondary_charged:
                animation_state = _string_id_global__charged_2;
                break;
            case _weapon_state_ready:
                animation_state = _string_id_global__ready;
                break;
            case _weapon_state_put_away:
                animation_state = _string_id_global__put_away;
                break;
            default:
                // match: 0x3662c0: without it the switch gains a cmplwi 10/bgt bound check and animation_state spills (frame 0xb0 -> 0xc0)
                __assume(0);
            }
            long flags = FLAG(_allow_default_state) | FLAG(_ignore_weapon);
            if (animation_state == _string_id_global__idle) {
                flags = (FLAG(_allow_default_state) | FLAG(_animation_not_required) | FLAG(_stop_current_animation) | FLAG(_ignore_weapon));
                long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
                if (owner_unit_index == -1 || weapons_is_stowed(weapon_index))
                    animation_state = _string_id_global__disabled;
            }
            long weapon_class = _string_id_global__default;
            long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
            if (owner_unit_index != -1 && weapons_unit_is_dual_wielding(owner_unit_index))
                weapon_class = _string_id_global__dual;
            if (manager->set_goal(_string_id_global__current, weapon_class, _string_id_global__default, animation_state, flags, playback_flags)) {
                weapon->state = (unsigned short)new_state;
            } else if (weapon_class == _string_id_global__dual &&
                manager->set_goal(_string_id_global__current, _string_id_global__default, _string_id_global__default, animation_state, flags, playback_flags)) {
                weapon->state = (unsigned short)new_state;
            }
        }
        long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
        if (owner_unit_index != -1)
            unit_handle_weapon_state_change(owner_unit_index, weapon_index, new_state);
        result = true;
    }
    return result;
}

// 0x350678: magazine state change and its unit message

static __forceinline long weapons_magazine_message(short state, bool empty)
{
    long result = -1;
    switch (state) {
    case _magazine_reloading_single:
        result = empty ? _unit_message_weapon_reload_while_empty : _unit_message_weapon_reload_while_full;
        break;
    case _magazine_reloading_continuous_starting:
        result = _unit_message_weapon_reload_continuous_enter;
        break;
    case _magazine_reloading_continuous_underway:
        result = empty ? _unit_message_weapon_reload_continuous_while_empty : _unit_message_weapon_reload_continuous_while_full;
        break;
    case _magazine_reloading_continuous_ending:
        break;
    default:
        // match: 0x366550: without it the inlined state switch compiles to a cmpwi/beq chain instead of the bctr jump table
        __assume(0);
    }
    return result;
}

void weapon_magazine_set_state(long weapon_index, short magazine_index, short magazine_state)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_magazine *magazine = &weapon->magazines[magazine_index];
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
    bool empty = magazine->rounds_loaded == 0;
    short reload = -1;
    short ticks = -1;
    short remaining = -1;
    long message = -1;

    switch (magazine_state) {
    case _magazine_idle:
    case _magazine_unchambered:
        break;
    case _magazine_chambering:
        ticks = (short)game_seconds_to_ticks_round(magazine_definition->chamber_time);
        break;
    case _magazine_reloading_single:
    case _magazine_reloading_continuous_starting:
    case _magazine_reloading_continuous_underway:
    case _magazine_reloading_continuous_ending:
        message = weapons_magazine_message(magazine_state, empty);
        if (message != -1) {
            long animation = ::first_person_weapon_state_from_message((short)message);
            ticks = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, animation, 0);
            if (magazine_state == _magazine_reloading_continuous_starting) {
                reload = -1;
            } else {
                reload = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, animation, 3);
                remaining = weapon_get_deterministic_first_person_animation_duration_ticks(weapon_index, animation, 1);
                if (remaining > 0)
                    remaining = (short)((remaining - reload) > 0 ? remaining - reload : 0);
            }
        }
        break;
    default:
        // match: 0x366550: without it the state switch compiles to a cmpwi/ble chain instead of the bctr jump table
        __assume(0);
    }
    magazine->state = magazine_state;
    magazine->state_timer = ticks;
    magazine->reload_timer = reload;
    magazine->reload_duration = reload;
    magazine->reload_weapon_disable_duration = remaining > 0 ? remaining : 0;
    if (message != -1)
        weapon_send_message_to_unit(weapon_index, (e_unit_messages)message);
}

extern "C" void simulation_weapon_prepare_for_interruption(long weapon_index, long prepare_to_interrupt_reload, bool prepare_to_fire)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    short ticks_per_second = game_time_globals->tick_rate;
    long threshold = (long)((float)ticks_per_second * 0.1f + 0.5f);
    short rounds_reloaded;
    if (weapon_reloading(weapon_index, -1, &rounds_reloaded)) {
        bool reload_magazines = false;
        if (rounds_reloaded >= 0 && rounds_reloaded <= threshold)
            reload_magazines = true;
        weapon_stop_reload(weapon_index, reload_magazines);
    }
    if (prepare_to_fire) {
        if (weapon->weapon_disabled_by_reload_timer > 0 && weapon->weapon_disabled_by_reload_timer <= threshold)
            weapon->weapon_disabled_by_reload_timer = 0;
    }
}


// @address 0xd06c0 ?weapon_aim@@YA_NJFPBTreal_point3d@@0PAM_NPATreal_vector3d@@111PA_N@Z
bool weapon_aim(long weapon_index, short barrel_index, const real_point3d *origin, const real_point3d *target_point, float *ballistic_arcing_fraction,
    bool lob, real_vector3d *result_aim_vector, float *result_ticks, float *result_distance, float *result_velocity, bool *result_linear)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    bool result = false;
    if (barrel_index >= 0 && barrel_index < definition->barrel_count) {
        long projectile_index = definition->barrels[barrel_index].projectile_index;
        if (projectile_index != -1) {
            projectile_aim(projectile_index, origin, target_point, NULL, NULL, ballistic_arcing_fraction, NULL, lob, result_aim_vector, result_velocity, NULL,
                result_distance, result_linear);
            return true;
        }
        result = projectile_aim_linear(1.0f, origin, target_point, result_aim_vector, result_velocity, NULL, result_distance);
        if (result_linear)
            *result_linear = true;
    }
    return result;
}

static __forceinline bool weapons_reload_is_distributed(long simulation_type)
{
    bool result = false;
    switch (simulation_type) {
    case _game_simulation_distributed_client:
    case _game_simulation_distributed_server:
        result = true;
        break;
    }
    return result;
}
static __forceinline bool weapons_reload_is_local(object_header_datum *entries, weapon_datum *object)
{
    bool result = false;
    if (weapons_reload_is_distributed(tls_game_globals()->options.game_simulation)) {
        long type_mask = 1L << object->item.object.type;
        long player_index = -1;
        if (type_mask & _object_mask_unit) {
            unit_datum *unit = (unit_datum *)object;
            player_index = unit->unit.player_index;
            if (player_index == -1 && unit->unit.weapon_control_unit_index != -1)
                player_index = ((unit_datum *)entries[datum_index_to_absolute_index(unit->unit.weapon_control_unit_index)].datum)->unit.player_index;
        } else if (type_mask & _object_mask_item) {
            if (object->item.inventory_unit_index != -1)
                player_index = ((unit_datum *)entries[datum_index_to_absolute_index(object->item.inventory_unit_index)].datum)->unit.player_index;
        }
        if (player_index != -1)
            result = player_is_on_local_machine(player_index);
    }
    return result;
}
static __forceinline long weapons_reload_get_weapon(unit_datum *unit, short inventory_index)
{
    long result = -1;
    if (inventory_index != -1)
        result = unit->unit.weapon_object_indices[inventory_index];
    return result;
}
// @address 0x35fab0 weapon_owner_submit_reload_action
extern "C" bool weapon_owner_submit_reload_action(long weapon_index, short magazine_index, bool continuation)
{
    object_header_datum *entries = (object_header_datum *)object_header_data->data;
    weapon_datum *weapon = (weapon_datum *)entries[datum_index_to_absolute_index(weapon_index)].datum;
    long unit_index = -1;
    if (weapon->item.inventory_state)
        unit_index = weapon->item.inventory_unit_index;
    bool allowed = true;
    bool result = false;
    if (weapons_reload_is_distributed(tls_game_globals()->options.game_simulation) && !continuation)
        allowed = weapons_reload_is_local(entries, weapon);
    if (allowed && unit_index != -1) {
        unit_datum *unit = (unit_datum *)entries[datum_index_to_absolute_index(unit_index)].datum;
        bool primary = weapon_index == unit_current_weapon_object_get(unit);
        bool secondary = weapon_index == weapons_reload_get_weapon(unit, unit->unit.secondary_weapon_index);
        if (primary || secondary) {
            bool submitted = false;
            if (magazine_index == _weapon_magazine_primary)
                submitted = action_submit(unit_index, primary ? _action_primary_weapon_primary_reload : _action_secondary_weapon_primary_reload);
            else if (magazine_index == _weapon_magazine_secondary)
                submitted = action_submit(unit_index, primary ? _action_primary_weapon_secondary_reload : _action_secondary_weapon_secondary_reload);
            if (submitted) {
                simulation_action_unit_reload(unit_index, primary, secondary);
                result = true;
            }
        }
    }
    return result;
}



// match: 0x35fcd8: calling weapon_owner_submit_reload_action directly swaps r24/r25 between the reload result and the weapon index (5 words)
static __forceinline bool weapons_owner_submit_reload_action(long weapon_index, short magazine_index, bool forced)
{
    return weapon_owner_submit_reload_action(weapon_index, magazine_index, forced);
}
// @address 0x35fcd8 ?weapon_magazine_update@@YA_NJJ@Z
bool weapon_magazine_update(long weapon_index, long magazine_index)
{
    bool result = false;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_magazine *magazine = &weapon->magazines[magazine_index];
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, magazine_index);
    if (magazine_definition->rounds_recharged_per_second > 0 && magazine->rounds_loaded < magazine_definition->rounds_loaded_maximum) {
        short rounds = (short)(magazine_definition->rounds_recharged_per_second / game_tick_rate());
        magazine->rounds_fractional_recharged += magazine_definition->rounds_recharged_per_second % game_tick_rate();
        if (magazine->rounds_fractional_recharged >= game_tick_rate()) {
            rounds++;
            magazine->rounds_fractional_recharged -= game_tick_rate();
        }
        if (rounds > 0) {
            magazine->rounds_loaded += rounds;
            if (magazine->rounds_loaded > magazine_definition->rounds_loaded_maximum)
                magazine->rounds_loaded = magazine_definition->rounds_loaded_maximum;
            weapon_delay_predicted_state(weapon_index);
            simulation_action_weapon_state_update(weapon_index);
        }
        result = true;
    }
    if (magazine->state_timer > 0) {
        magazine->state_timer--;
        result = true;
    }
    if (magazine->shotgun_chambered_timer > 0) {
        magazine->shotgun_chambered_timer--;
        result = true;
    }
    if (magazine->reload_timer > 0) {
        magazine->reload_timer--;
        result = true;
    }
    if (magazine->state != _magazine_idle)
        result = true;
    switch (magazine->state) {
    case _magazine_reloading_single:
    case _magazine_reloading_continuous_starting:
    case _magazine_reloading_continuous_underway:
        if (magazine->reload_timer > magazine->state_timer)
            magazine->reload_timer = magazine->state_timer;
        if (magazine->reload_timer == 0)
            weapon_magazine_execute_reload(weapon_index, (short)magazine_index);
        if (magazine->state_timer == 0) {
            bool infinite_ammo = ::weapon_has_infinite_ammo(weapon_index);
            long rounds_inventory = weapon_get_rounds_inventory(weapon_index, magazine_index, false);
            bool reloading = false;
            bool finished = false;
            if (magazine->state == _magazine_reloading_single) {
                ::weapon_magazine_set_state(weapon_index, (short)magazine_index, _magazine_idle);
                finished = true;
            } else {
                ::weapon_magazine_set_state(weapon_index, (short)magazine_index, _magazine_reloading_continuous_ending);
            }
            bool barrel0_firing = test_bit(weapon->control_flags, _weapon_control_primary_trigger_bit) && weapon_barrel_can_fire(weapon_index, _weapon_barrel_primary, true);
            bool barrel1_firing = test_bit(weapon->control_flags, _weapon_control_secondary_trigger_bit) && weapon_barrel_can_fire(weapon_index, _weapon_barrel_secondary, true);
            if (!finished && (rounds_inventory > 0 || infinite_ammo) &&
                magazine->rounds_loaded < magazine_definition->rounds_loaded_maximum &&
                !test_bit(magazine_definition->flags, _weapon_magazine_wastes_rounds_when_reloaded_bit) && !barrel0_firing && !barrel1_firing)
                reloading = weapons_owner_submit_reload_action(weapon_index, (short)magazine_index, magazine->state == _magazine_reloading_continuous_ending);
            if (!reloading)
                weapon_magazine_finish_reload(weapon_index, (short)magazine_index, barrel0_firing | barrel1_firing);
        }
        break;
    case _magazine_unchambered:
        weapon_magazine_start_chamber(weapon_index, (short)magazine_index);
        break;
    case _magazine_chambering:
        if (magazine->state_timer == 0)
            ::weapon_magazine_set_state(weapon_index, (short)magazine_index, _magazine_idle);
        break;
    }
    return result;
}

// @address 0x3648b0 ?weapon_detonate@@YAXJ@Z
void weapon_detonate(long weapon_index)
{
    if (!game_simulation_predicted())
    {
        weapon_definition *definition = weapon_definition_get(object_get(weapon_index)->definition_index);
        weapon_effect_new(weapon_index, -1, definition->detonation_effect.index, 0.0f, 0.0f);
        damage_effect_new_on_weapon(weapon_index, definition->detonation_damage_effect.index);
        object_delete(weapon_index);
    }
}

static __forceinline bool weapons_item_in_hand(long object_index)
{
    bool result = false;
    if (weapon_get(object_index)->item.inventory_state == _item_inventory_state_readied)
        result = true;
    return result;
}
static __forceinline bool weapons_weapon_is_stowed(long object_index)
{
    bool result = false;
    if (weapon_get(object_index)->item.inventory_state == _item_inventory_state_stowed)
        result = true;
    return result;
}



static __forceinline float game_engine_bomb_get_arming_theta(long weapon_index)
{
    if (current_game_variant()->m_game_engine_index == _game_engine_type_assault)
        return assault_bomb_get_arming_theta(weapon_index);
    return 0.0f;
}

// @address 0x1108b8 ?weapon_compute_function_value@@YA_NJJJPAMPA_N1@Z
bool weapon_compute_function_value(long weapon_index, long function_name, long function_owner_definition_index, float *value, bool *active, bool *deterministic)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    float function_value = 0.0f;
    bool result = true;
    switch (function_name) {
    case _string_id_global__ready:
        if (weapons_item_in_hand(weapon_index))
            function_value = 1.0f;
        break;
    case _string_id_global__active_camouflage:
    {
        long owner_index = weapon_owner_unit_index_get(weapon_index);
        if (owner_index != -1)
            unit_compute_function_value(owner_index, _string_id_global__active_camouflage, function_owner_definition_index, &function_value, active, deterministic);
        break;
    }
    case _string_id_global__turned_on:
        if (!weapons_weapon_is_stowed(weapon_index)
            && (!weapons_item_in_hand(weapon_index) || weapon->weapon_flags.test(_weapon_turned_on_bit))
            && weapon_get_age(weapon_index) < 1.0f)
            function_value = 1.0f;
        break;
    case _string_id_global__turning_on:
        if (weapons_item_in_hand(weapon_index) && !weapon->weapon_flags.test(_weapon_turned_on_bit) && weapon_get_age(weapon_index) < 1.0f)
            function_value = 1.0f;
        break;
    case _string_id_global__heat:
        function_value = weapon->heat;
        break;
    case _string_id_global__overheated:
        if (weapon->weapon_flags.test(_weapon_overheated_bit) && definition->heat_recovery_threshold != 1.0f)
            function_value = (weapon->heat - definition->heat_recovery_threshold) / (1.0f - definition->heat_recovery_threshold);
        break;
    case _string_id_global__illumination:
    {
        long barrel_index;
        for (barrel_index = 0; barrel_index < definition->barrel_count; barrel_index++) {
            float barrel_value = weapon->barrels[barrel_index].illumination;
            if (function_value <= barrel_value)
                function_value = barrel_value;
        }
        long trigger_index;
        for (trigger_index = 0; trigger_index < definition->trigger_count; trigger_index++) {
            weapon_trigger_definition *trigger_definition = &definition->triggers[trigger_index];
            if (trigger_definition->charging_time > 0.0f) {
                float charged_value = weapon_trigger_get_charged_fraction(weapon_index, (short)trigger_index) * trigger_definition->charged_illumination;
                if (function_value <= charged_value)
                    function_value = charged_value;
            }
            if (weapon->triggers[trigger_index].state == _trigger_state_charged) {
                float active_value = trigger_definition->charged_illumination + (1.0f - trigger_definition->charged_illumination) * weapon->overcharged;
                if (function_value <= active_value)
                    function_value = active_value;
            }
        }
        float heat_value = definition->heat_illumination * weapon->heat;
        if (function_value <= heat_value)
            function_value = heat_value;
        break;
    }
    case _string_id_global__warthog_chaingun_illumination:
        if (!tls_object_runtime_globals()->warthog_chaingun_light_disabled)
            return weapon_compute_function_value(weapon_index, _string_id_global__illumination, function_owner_definition_index, value, active, deterministic);
        function_value = 0.0f;
        break;
    case _string_id_global__primary_ammunition:
    case _string_id_global__secondary_ammunition:
    {
        long magazine_index = (function_name != _string_id_global__primary_ammunition);
        if (magazine_index >= definition->magazines.s_tag_block::count)
            break;
        short maximum_rounds = definition->magazines[magazine_index].rounds_loaded_maximum;
        if (maximum_rounds == 0)
            break;
        function_value = (float)weapon->magazines[magazine_index].rounds_loaded / (float)maximum_rounds;
        break;
    }
    case _string_id_global__primary_ammunition_ones:
        if (definition->magazines.s_tag_block::count > 0) {
            short rounds = weapon->magazines[_weapon_magazine_primary].rounds_loaded;
            function_value = (float)(rounds % 10) * 0.1f;
        }
        break;
    case _string_id_global__primary_ammunition_tens:
        if (definition->magazines.s_tag_block::count > 0) {
            short rounds = weapon->magazines[_weapon_magazine_primary].rounds_loaded;
            function_value = (float)((rounds / 10) % 10) * 0.1f;
        }
        break;
    case _string_id_global__primary_ejection_port:
    case _string_id_global__secondary_ejection_port:
    {
        long barrel_index = (function_name != _string_id_global__primary_ejection_port);
        if (barrel_index < definition->barrel_count)
            function_value = weapon->barrels[barrel_index].ejection_port_position;
        break;
    }
    case _string_id_global__primary_rate_of_fire:
    case _string_id_global__secondary_rate_of_fire:
    {
        long barrel_index = (function_name != _string_id_global__primary_rate_of_fire);
        if (barrel_index < definition->barrel_count)
            function_value = weapon->barrels[barrel_index].rate_of_fire;
        break;
    }
    case _string_id_global__primary_barrel_firing:
    case _string_id_global__secondary_barrel_firing:
    case _string_id_global__primary_barrel_firing_single:
    case _string_id_global__primary_barrel_firing_dual_left:
    case _string_id_global__primary_barrel_firing_dual_right:
    {
        long barrel_index = (function_name == _string_id_global__secondary_barrel_firing);
        bool barrel_active = true;
        if (function_name == _string_id_global__primary_barrel_firing_single || function_name == _string_id_global__primary_barrel_firing_dual_left ||
            function_name == _string_id_global__primary_barrel_firing_dual_right) {
            long owner_index = weapon_owner_unit_index_get(weapon_index);
            if (owner_index != -1) {
                long primary_weapon = seat_object(owner_index, 0);
                long secondary_weapon = seat_object(owner_index, 1);
                switch (function_name) {
                case _string_id_global__primary_barrel_firing_single:
                    barrel_active = secondary_weapon == -1 && primary_weapon == weapon_index;
                    break;
                case _string_id_global__primary_barrel_firing_dual_left:
                    barrel_active = secondary_weapon == weapon_index && primary_weapon != -1;
                    break;
                case _string_id_global__primary_barrel_firing_dual_right:
                    barrel_active = secondary_weapon != -1 && primary_weapon == weapon_index;
                    break;
                }
            }
        }
        if (barrel_index < definition->barrel_count) {
            if (barrel_active && weapon->barrels[barrel_index].state == _barrel_state_firing)
                function_value = 1.0f;
            else
                function_value = 0.0f;
        }
        break;
    }
    case _string_id_global__primary_firing:
    case _string_id_global__secondary_firing:
    {
        long barrel_index = (function_name != _string_id_global__primary_firing);
        if (barrel_index < definition->barrel_count) {
            function_value = weapon->barrels[barrel_index].rate_of_fire;
            if (game_time_globals->time - weapon->game_time_last_fired > 1)
                function_value = 0.0f;
        }
        break;
    }
    case _string_id_global__primary_charged:
    case _string_id_global__secondary_charged:
    {
        long trigger_index = (function_name != _string_id_global__primary_charged);
        if (trigger_index < definition->trigger_count)
            function_value = weapon_trigger_get_charged_fraction(weapon_index, (short)trigger_index);
        break;
    }
    case _string_id_global__power:
        function_value = weapon->current_power;
        break;
    case _string_id_global__age:
        function_value = weapon_get_age(weapon_index);
        break;
    case _string_id_global__primary_trigger_down:
        if (test_bit(weapon->control_flags, _weapon_control_primary_trigger_bit) && weapon_barrel_can_fire(weapon_index, _weapon_barrel_primary, false))
            function_value = 1.0f;
        break;
    case _string_id_global__secondary_trigger_down:
        if (test_bit(weapon->control_flags, _weapon_control_secondary_trigger_bit))
            function_value = 1.0f;
        break;
    case _string_id_global__barrel_spin:
        function_value = (float)weapon->barrel_spin * 0.003921569f;
        break;
    case _string_id_global__barrel_spin_rate:
        if (definition->barrel_count > 0)
            function_value = weapon->barrels[_weapon_barrel_primary].rate_of_fire;
        break;
    case _string_id_global__weapon_battery_empty:
        function_value = weapon_get_age(weapon_index) >= 1.0f ? 1.0f : 0.0f;
        break;
    case _string_id_global__bomb_arming_amount:
        function_value = 0.0f;
        if (game_is_multiplayer() && weapon->multiplayer_weapon_identifier != -1 && game_engine_weapon_is_bomb(weapon_index))
            function_value = game_engine_bomb_get_arming_theta(weapon_index);
        break;
    case _string_id_global__bomb_is_unarmed:
    case _string_id_global__bomb_is_arming:
    case _string_id_global__bomb_is_armed:
        function_value = 0.0f;
        if (game_is_multiplayer() && weapon->multiplayer_weapon_identifier != -1 && game_engine_weapon_is_bomb(weapon_index)) {
            float arming_theta = game_engine_bomb_get_arming_theta(weapon_index);
            if (function_name == _string_id_global__bomb_is_unarmed && arming_theta == 0.0f)
                function_value = 1.0f;
            else if (function_name == _string_id_global__bomb_is_arming && arming_theta > 0.0f && arming_theta < 1.0f)
                function_value = 1.0f;
            else if (function_name == _string_id_global__bomb_is_armed && arming_theta == 1.0f)
                function_value = 1.0f;
        }
        break;
    case _string_id_global__flashlight_intensity:
    {
        function_value = 0.0f;
        long owner_index = weapon_owner_unit_index_get(weapon_index);
        if (owner_index != -1 && !weapons_weapon_is_stowed(weapon_index)) {
            weapon_datum *owner = weapon_get(owner_index);
            unit_definition *owner_definition =
                TAG_GET('unit', unit_definition, owner->definition_index);
            if (test_bit(~owner_definition->flags, _unit_doesnt_transfer_flashlight_function_bit)) {
                bool function_active;
                function_value = object_get_function_value(owner_index, _string_id_global__integrated_light_power, function_owner_definition_index, &function_value, &function_active);
            }
        }
        break;
    }
    case _string_id_global__stowed:
        function_value = weapons_weapon_is_stowed(weapon_index) ? 1.0f : 0.0f;
        break;
    default:
        result = false;
        break;
    }
    if (result) {
        function_value = PIN(function_value, 0.0f, 1.0f);
        *value = function_value;
        *active = function_value > 0.0f;
    }
    return result;
}

// Unplaced ODR use: /GL emits the `inline` COMDAT (f i) body of playing() only when referenced in this TU.
typedef bool (c_animation_channel::*weapons_animation_channel_playing_member)() const;
weapons_animation_channel_playing_member weapons_animation_channel_playing_odr_use() { return &c_animation_channel::playing; }
static __forceinline const weapon_barrel *weapons_can_fire_barrel_get(const weapon_datum *weapon, short barrel_index)
{
    return &weapon->barrels[barrel_index];
}
static __forceinline bool weapons_barrel_is_recovering(long weapon_index,short barrel_index)
{
    weapon_datum *weapon=weapon_get(weapon_index);
    const weapon_barrel *barrel=weapons_can_fire_barrel_get(weapon,barrel_index);
    bool result=barrel->state==_barrel_state_locked_recovering || barrel->state==_barrel_state_locked_recovering_empty;
    return result;
}

static __forceinline weapon_barrel_definition *weapons_can_fire_barrel_definition_get(const weapon_definition *definition,long barrel_index)
{
 return &definition->barrels[barrel_index];
}
static __forceinline bool weapons_can_fire_unit_is_boosting(long unit_index)
{
 bool boosting=false;
 if(unit_compute_boost_fraction(unit_index)>0.0f) boosting=true;
 return boosting;
}
static __forceinline const weapon_magazine *weapons_can_fire_magazine_get(const weapon_datum *weapon,short magazine_index)
{
 return &weapon->magazines[magazine_index];
}
static __forceinline short weapons_can_fire_rounds_loaded(const weapon_datum *weapon,short magazine_index)
{
 return weapon->magazines[magazine_index].rounds_loaded;
}
static __forceinline const weapon_trigger *weapons_can_fire_trigger_get(const weapon_datum *weapon,long trigger_index)
{
 return &weapon->triggers[trigger_index];
}
// @address 0x3622e8 ?weapon_barrel_can_fire@@YA_NJF_N@Z
bool weapon_barrel_can_fire(long weapon_index, short barrel_index, bool fire_during_reloading)
{
    bool result = false;
    const weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (barrel_index >= 0 && barrel_index < definition->barrel_count)
    {
        const weapon_barrel *barrel = weapons_can_fire_barrel_get(weapon, barrel_index);
        weapon_barrel_definition *barrel_definition = weapons_can_fire_barrel_definition_get(definition,barrel_index);
        long owner_index = weapon_owner_unit_index_get(weapon_index);
        long parent_index;
        if (!((definition->m_flags.test(_weapon_cannot_fire_at_maximum_age_bit) && weapon_is_depleted(weapon_index) && (barrel->flags & FLAG(_weapon_barrel_did_empty_click_bit))) ||
              (definition->m_flags.test(_weapon_cannot_fire_if_parent_dead_bit) &&
               (parent_index=weapon->item.object.parent_object_index)!=-1 &&
               bit_test(((object_datum *)object_header_get(parent_index)->datum)->damage_flags,_object_dead_bit))) &&
            !(barrel->flags & FLAG(_weapon_barrel_destroyed_bit)) && !weapons_barrel_is_recovering(weapon_index,barrel_index))
        {
            do {
                if (definition->m_flags.test(_weapon_cannot_fire_while_boosting_bit) && owner_index != -1 &&
                    ((1 << object_header_get(owner_index)->type) & _object_mask_vehicle))
                {
                    if (weapons_can_fire_unit_is_boosting(owner_index)) break;
                }
                if (!weapon->weapon_flags.test(_weapon_overheated_bit))
                {
                    if (definition->trigger_count == 1 && definition->barrel_count == 2 &&
                        trigger_definition_get(definition, 0)->behavior == _weapon_trigger_behavior_latch_rocket_launcher && weapons_barrel_is_recovering(weapon_index, !barrel_index))
                        break;
                    if (definition->trigger_count == 1 && trigger_definition_get(definition, 0)->behavior == _weapon_trigger_behavior_latch &&
                        !(weapons_can_fire_trigger_get(weapon, 0)->flags & FLAG(_weapon_trigger_released_since_last_shot_bit)))
                        break;
                    short magazine_index = barrel_definition->magazine_index;
                    if (magazine_index != -1)
                    {
                        const weapon_magazine *magazine = weapons_can_fire_magazine_get(weapon,magazine_index);
                        bool enough_rounds = magazine->rounds_loaded >= barrel_definition->minimum_rounds_loaded_per_shot &&
                            (magazine->rounds_loaded >= barrel_definition->rounds_per_shot || bit_test(barrel_definition->flags,_weapon_barrel_can_fire_with_partial_ammunition_bit));
                        if (!enough_rounds && (fire_during_reloading || (barrel->flags & FLAG(_weapon_barrel_did_empty_click_bit))))
                            break;
                        if ((weapon->weapon_disabled_by_reload_timer > 0 || magazine->reload_timer > 0) && !fire_during_reloading)
                        {
                            if ((unsigned short)definition->weapon_type == _weapon_type_shotgun && enough_rounds)
                            {
                                if (magazine->state != _magazine_idle)
                                    weapon_magazine_finish_reload(weapon_index, magazine_index, true);
                                result = true;
                            }
                        }
                        else
                            result = true;
                    }
                    else
                        result = true;
                }
            } while (0);
        }
    }
    return result;
}

static __forceinline float weapons_bcf0_firing_duration(long weapon_index, short barrel_index, float ticks_per_second)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    float rate = barrel_definition->initial_rate_of_fire +
        (barrel_definition->final_rate_of_fire - barrel_definition->initial_rate_of_fire) * barrel->rate_of_fire;
    float duration = !(rate <= 0.0001f) ? ticks_per_second / rate : 0.0f;
    if (!(definition->age_rate_of_fire_penalty <= 0.0f))
        duration = (weapon->age * definition->age_rate_of_fire_penalty + 1.0f) * duration;
    return duration;
}

static __forceinline bool weapons_bcf0_barrel_is_recovering(weapon_barrel const *barrel)
{
    bool result = barrel->state == _barrel_state_locked_recovering || barrel->state == _barrel_state_locked_recovering_empty;
    return result;
}
// @address 0x361bc8 weapon_barrel_can_fire_this_tick_predicted
// match: 0x361bc8: without __restrict on shots and the recovery pointers the function grows 16 bytes (extsh barrel_index hoists, GPRs shift)
extern "C" bool weapon_barrel_can_fire_this_tick_predicted(long weapon_index, short barrel_index, long *__restrict out_fire_count,
    // match: 0x361bc8: see above; out_recovery_timer/out_recovery_ticks are part of the same 16-byte change
    long *__restrict out_recovery_timer, long *__restrict out_recovery_ticks, long *out_firing_idle_timer, long *out_firing_idle_per_round)
{
    bool result = true;
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon_get(weapon_index), barrel_index);
    float rate_threshold = g_network_configuration.weapon_predicted_fire_allow_ratio;
    float ticks_per_second = (float)game_time_globals->tick_rate;
    float minimum = game_seconds_to_ticks_real(g_network_configuration.weapon_predicted_fire_always_allow_threshold);
    if (out_fire_count) *out_fire_count = barrel->fire_count;
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    float recovery = (1.0f - barrel_definition->soft_recovery_fraction) * (barrel_definition->fire_recovery_time * ticks_per_second);
    if (weapons_bcf0_barrel_is_recovering(weapon_barrel_get(weapon, barrel_index)) && !(recovery - minimum < 0.0001f))
    {
        if (!((float)(short)barrel->state_timer < (1.0f - rate_threshold) * recovery))
        {
            result = false;
            if (out_recovery_timer) *out_recovery_timer = (short)barrel->state_timer;
            if (out_recovery_ticks) *out_recovery_ticks = (long)recovery;
        }
    }
    float duration = weapons_bcf0_firing_duration(weapon_index, barrel_index, ticks_per_second);
    if (barrel->fire_count != 0 && !(duration - minimum < 0.0001f) && !((float)barrel->firing_idle_ticks + 1.0f >= duration * rate_threshold))
    {
        result = false;
        if (out_firing_idle_timer) *out_firing_idle_timer = barrel->firing_idle_ticks;
        if (out_firing_idle_per_round) *out_firing_idle_per_round = (long)duration;
    }
    return result;
}


static __forceinline long weapons_unit_get_ultimate_weapon_control_unit_index(long unit_index)
{
    long result = ((unit_datum *)weapon_get(unit_index))->unit.weapon_control_unit_index;
    if (result != -1)
    {
        long control_unit_index;
        do
        {
            control_unit_index = result;
            result = ((unit_datum *)weapon_get(control_unit_index))->unit.weapon_control_unit_index;
        } while (result != -1);
        result = control_unit_index;
    }
    return result;
}
static __forceinline long object_ultimate_parent_get(long object_index)
{
    long result = -1;
    while (object_index != -1)
    {
        result = object_index;
        object_index = ((unit_datum *)weapon_get(object_index))->object.parent_object_index;
    }
    return result;
}
static __forceinline void weapons_unit_interrupt_motor_task(long unit_index, e_action action)
{
    c_motor_task *task = motor_task_find_by_action(unit_index, action);
    if (task)
        motor_system_interrupted(unit_index, task, true);
}
static __forceinline void weapons_campaign_player_fired_weapon(long player_index)
{
    if (game_is_campaign() && game_is_cooperative())
    {
        c_player_in_game_iterator iterator;
        iterator.begin();
        long waypoint_index = 0;
        while (iterator.next())
        {
            if (iterator.get_index() == player_index)
                player_navpoint_data_set_action(&c_chud_manager::x_persistent_global_data->m_campaign_player_navpoint_data[waypoint_index], _player_navpoint_action_firing);
            waypoint_index++;
        }
    }
}
static __forceinline long weapons_fire_weapon_type(const weapon_definition *definition)
{
    return (short)(unsigned short)definition->weapon_type;
}
static __forceinline weapon_magazine *weapons_fire_magazine_get(weapon_datum *weapon, short magazine_index)
{
    return &weapon->magazines[magazine_index];
}
static __forceinline void weapons_player_control_permanent_impulse(long user_index, const real_euler_angles2d *impulse)
{
    player_control_modify_desired_angles(user_index, impulse->yaw, impulse->pitch, 0.0f, 0.0f);
    player_control_propagate_output(user_index);
}

// @address 0x3632e8 ?weapon_barrel_fire@@YAXJF_N@Z
void weapon_barrel_fire(long weapon_index, short barrel_index, bool simulated)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
    long damage_effect_index = -1;
    long rider_damage_effect_index = -1;
    long firing_effect_index = -1;
    float scale_b = 0.0f;
    float scale_a = 0.0f;
    bool fired = false;
    bool misfire = false;
    bool first_shot = barrel->fire_count == 0;
    long rounds = barrel_definition->rounds_per_shot;
    long extra_shots = 0;

    object_wake(weapon_index);
    if (barrel->bonus_shot_fraction >= 1.0f)
    {
        extra_shots = (long)real_floor(barrel->bonus_shot_fraction);
        rounds = rounds * (extra_shots + 1);
    }

    if (barrel_definition->magazine_index != -1)
    {
        weapon_magazine_definition *magazine_definition = magazine_definition_get(definition, barrel_definition->magazine_index);
        weapon_magazine *magazine = weapons_fire_magazine_get(weapon, barrel_definition->magazine_index);
        short rounds_loaded = magazine->rounds_loaded;
        if (rounds_loaded < rounds && rounds_loaded >= barrel_definition->rounds_per_shot && !simulated)
        {
            extra_shots = 0;
            rounds = barrel_definition->rounds_per_shot;
        }
        if ((rounds_loaded >= rounds || bit_test(barrel_definition->flags, _weapon_barrel_can_fire_with_partial_ammunition_bit) || simulated) &&
            !(definition->m_flags.test(_weapon_cannot_fire_at_maximum_age_bit) && !bit_test(barrel_definition->flags, _weapon_barrel_can_fire_at_maximum_age_bit) &&
              weapon_is_depleted(weapon_index) && !simulated) &&
            (rounds_loaded >= barrel_definition->minimum_rounds_loaded_per_shot || simulated) &&
            !(definition->m_flags.test(_weapon_cannot_fire_while_boosting_bit) && owner_unit_index != -1 &&
              ((1 << object_get_type(owner_unit_index)) & _object_mask_vehicle) && weapons_can_fire_unit_is_boosting(owner_unit_index)) &&
            !(barrel->flags & FLAG(_weapon_barrel_destroyed_bit)))
        {
            if (rounds > 0 && (weapon->item.inventory_flags & FLAG(_item_belongs_to_player_bit)))
            {
                magazine->rounds_loaded = rounds_loaded - (short)rounds;
                weapon_delay_predicted_state(weapon_index);
            }
            if (magazine->rounds_loaded <= 0)
                magazine->rounds_loaded = 0;
            else if (magazine_definition->flags & FLAG(_weapon_magazine_must_be_chambered_every_shot_bit))
                weapon_magazine_set_state(weapon_index, barrel_definition->magazine_index, _magazine_unchambered);
            if ((unsigned short)definition->weapon_type == _weapon_type_shotgun)
                magazine->shotgun_chambered_timer = (short)game_seconds_to_ticks_round(1.0f);
            fired = true;
        }
#if !defined(_XBOX) || defined(__clang__)
        else shot_delivery::unfired(barrel_index, rounds_loaded);
#endif
    }
    else
    {
        if (!(definition->m_flags.test(_weapon_cannot_fire_at_maximum_age_bit) && !bit_test(barrel_definition->flags, _weapon_barrel_can_fire_at_maximum_age_bit) &&
              weapon_is_depleted(weapon_index) && !simulated))
            fired = true;
    }
    if (fired)
        simulation_action_weapon_state_update(weapon_index);

    if (barrel_definition->firing_effects_count > 0)
    {
        if (barrel->firing_effect_shots_remaining <= 0)
        {
            short last_firing_effect = barrel->firing_effect_index;
            short firing_effect_block_index = bit_test(barrel_definition->flags, _weapon_barrel_random_firing_effects_bit) ?
                _random(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__) % barrel_definition->firing_effects_count : last_firing_effect;
            do
            {
                if (barrel->firing_effects_used_flags == (1 << barrel_definition->firing_effects_count) - 1)
                    barrel->firing_effects_used_flags = 0;
                do
                {
                    firing_effect_block_index++;
                    if (firing_effect_block_index >= barrel_definition->firing_effects_count)
                        firing_effect_block_index = 0;
                } while (barrel->firing_effects_used_flags & (1 << firing_effect_block_index));
                barrel_firing_effect *firing_effect = &barrel_definition->firing_effects[firing_effect_block_index];
                barrel->firing_effect_index = firing_effect_block_index;
                barrel->firing_effects_used_flags |= 1 << firing_effect_block_index;
                if (firing_effect->shots_lower_bound == firing_effect->shots_upper_bound)
                    barrel->firing_effect_shots_remaining = firing_effect->shots_lower_bound;
                else
                    barrel->firing_effect_shots_remaining = random_range(
                        tls_random_seed(), firing_effect->shots_lower_bound, firing_effect->shots_upper_bound);
            } while (barrel->firing_effect_shots_remaining <= 0 && firing_effect_block_index != last_firing_effect);
        }
        barrel->firing_effect_shots_remaining--;
        barrel_firing_effect *firing_effect = &barrel_definition->firing_effects[barrel->firing_effect_index];
        if (definition->age_misfire_start > 0.0f && definition->age_misfire_start < 1.0f)
        {
            float heat = weapon_get_age(weapon_index);
            if (heat > definition->age_misfire_start && !bit_test(barrel_definition->flags, _weapon_barrel_can_fire_at_maximum_age_bit))
            {
                float misfire_probability = definition->age_misfire_chance * (heat - definition->age_misfire_start) / (1.0f - definition->age_misfire_start);
                if (_real_random(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__) < misfire_probability)
                    misfire = true;
            }
        }
        short effect_type;
        if (!fired)
        {
            effect_type = _weapon_barrel_effect_empty_effect;
            scale_a = 1.0f;
            scale_b = 0.0f;
            barrel->flags |= FLAG(_weapon_barrel_did_empty_click_bit);
            if (barrel_definition->barrel_prediction_type != _barrel_prediction_type_continuous)
                simulation_action_weapon_empty_click(weapon_index);
        }
        else
        {
            scale_a = barrel->rate_of_fire;
            if (misfire)
            {
                effect_type = _weapon_barrel_effect_overheated_effect;
                scale_b = 0.0f;
            }
            else
            {
                effect_type = _weapon_barrel_effect_firing_effect;
                scale_b = definition->heat_overheated_threshold == 0.0f ? 0.0f : weapon->heat / definition->heat_overheated_threshold;
                if (!first_shot && firing_effect->effects[3].index != -1)
                    effect_type = _weapon_barrel_effect_optional_secondary_firing_effect;
            }
        }
        firing_effect_index = firing_effect->effects[effect_type].index;
        damage_effect_index = firing_effect->damage_effects[effect_type].index;
        rider_damage_effect_index = firing_effect->rider_damage_effects[effect_type].index;
    }

    if (fired)
    {
        if (extra_shots != 0)
            barrel->bonus_shot_fraction -= (float)extra_shots;
        barrel->fire_count = barrel->fire_count + 1 + (short)extra_shots;
        barrel->bonus_shot_count = (short)extra_shots;
        barrel->staggered_marker_offset++;
        weapon->game_time_last_fired = game_time_globals->time;
        if ((unsigned short)definition->weapon_type == _weapon_type_shotgun && owner_unit_index != -1)
        {
            weapons_unit_interrupt_motor_task(owner_unit_index, _action_primary_weapon_primary_reload);
            weapons_unit_interrupt_motor_task(owner_unit_index, _action_primary_weapon_secondary_reload);
            weapons_unit_interrupt_motor_task(owner_unit_index, _action_secondary_weapon_primary_reload);
            weapons_unit_interrupt_motor_task(owner_unit_index, _action_secondary_weapon_secondary_reload);
        }
        e_unit_messages message;
        if (misfire)
            message = (e_unit_messages)((barrel_index != _weapon_barrel_primary) + 3);
        else
            message = (e_unit_messages)((barrel_index != _weapon_barrel_primary) + 1);
        weapon_send_message_to_unit(weapon_index, message);
        weapon_barrel_start_ejection_port(weapon_index, barrel_index, false);
        if (barrel_definition->illumination_recovery_time > 0.0f)
            barrel->illumination = 1.0f;
        long projectile_owner_index = weapon_get_projectile_owner_unit_index(weapon_index);
        if (projectile_owner_index != -1)
        {
            unit_datum *projectile_owner = (unit_datum *)weapon_get(projectile_owner_index);
            if (projectile_owner->unit.player_index != -1)
            {
                if (game_is_multiplayer())
                    game_engine_set_player_waypoint_action(projectile_owner->unit.player_index, _player_navpoint_action_firing);
                else if (game_is_cooperative())
                    weapons_campaign_player_fired_weapon(projectile_owner->unit.player_index);
            }
        }
        if (owner_unit_index != -1 && ((unit_datum *)weapon_get(owner_unit_index))->unit.player_index != -1)
            unit_active_camouflage_ding(owner_unit_index, definition->active_camo_ding, definition->active_camo_regrowth_rate);
        weapon->heat += barrel_definition->heat_generated_per_round;
        if (!(weapon->item.inventory_flags & FLAG(_item_belongs_to_player_bit)) && weapon->heat > definition->heat_overheated_threshold)
            weapon->heat = definition->heat_overheated_threshold;
        else if (weapon->heat > 1.0f)
            weapon->heat = 1.0f;
        if (!definition->m_flags.test(_weapon_ages_with_each_kill_bit))
        {
            float age = barrel_definition->age_generated_per_round_campaign;
            if (game_is_multiplayer() || age == 0.0f)
                age = barrel_definition->age_generated_per_round;
            if (age > 0.0f)
            {
                if (bit_test(barrel_definition->flags, _weapon_barrel_use_one_firing_effect_per_burst_bit))
                    age = first_shot ? (float)barrel_definition->minimum_shots_per_fire * age : 0.0f;
                weapon_age(weapon_index, age);
            }
        }
        weapon_set_state(weapon_index, barrel_index ? _weapon_state_secondary_recoil : _weapon_state_primary_recoil, false);
        if (!misfire)
        {
            barrel->flags |= FLAG(_weapon_barrel_create_projectiles_bit);
            weapon->weapon_flags.set(_weapon_create_projectiles_bit, true);
            long firing_noise = barrel_definition->firing_noise;
            if (owner_unit_index != -1 && ((1 << object_get_type(owner_unit_index)) & _object_mask_unit))
                ai_handle_unit_effect(owner_unit_index, _sound_type_shooting, (e_ai_sound_volume)firing_noise);
            if (firing_noise == _ai_sound_volume_loud)
                tls_object_runtime_globals()->last_loud_noise_time = game_time_globals->time;
        }
        if (owner_unit_index != -1 && damage_effect_index != -1)
        {
            long ultimate_control_unit_index = weapons_unit_get_ultimate_weapon_control_unit_index(owner_unit_index);
            long control_unit_index;
            if (ultimate_control_unit_index == -1)
                control_unit_index = owner_unit_index;
            else
                control_unit_index = ultimate_control_unit_index;
            unit_create_reflexive_damage(control_unit_index, damage_effect_index, 1.0f);
            long parent_index;
            if (rider_damage_effect_index != -1 && (parent_index = object_ultimate_parent_get(control_unit_index)) != -1 &&
                object_get_type(parent_index) == _object_type_vehicle)
            {
                c_multi_unit_passenger_iterator iterator;
                iterator.begin(parent_index);
                while (iterator.next())
                {
                    if (iterator.m_passenger_unit_index != control_unit_index &&
                        ((unit_datum *)weapon_get(iterator.m_passenger_unit_index))->unit.player_index != -1)
                        unit_create_reflexive_damage(iterator.m_passenger_unit_index, rider_damage_effect_index, 1.0f);
                }
            }
        }
        if ((weapons_fire_weapon_type(definition) == _weapon_type_plasma_pistol || weapons_fire_weapon_type(definition) == _weapon_type_spartan_laser) && barrel_index == _weapon_barrel_secondary)
            weapon->weapon_flags.set(_weapon_overheat_recoil_bit, true);
        if (owner_unit_index != -1)
        {
            long player_index = ((unit_datum *)weapon_get(owner_unit_index))->unit.player_index;
            long user_index = -1;
            while (true)
            {
                if (player_index != -1)
                    user_index = player_mapping_get_next_output_user(player_index, user_index);
                if (user_index == -1)
                    break;
                float recoil = barrel_definition->initial_angle_change_per_shot +
                    transition_function_evaluate(barrel_definition->angle_change_function, barrel->angle_change_scale) *
                    (barrel_definition->final_angle_change_per_shot - barrel_definition->initial_angle_change_per_shot);
                real_euler_angles2d impulse;
                impulse.yaw = 0.0f;
                impulse.pitch = recoil;
                weapons_player_control_permanent_impulse(user_index, &impulse);
            }
            unit_unzoom(owner_unit_index, true);
        }
    }

    if (weapon->heat > definition->heat_detonation_threshold)
    {
        if (_real_random(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__) < definition->overheated_explosion_fraction)
            weapon_detonate(weapon_index);
    }
    barrel->firing_idle_ticks = 0;
    if (!bit_test(barrel_definition->flags, _weapon_barrel_use_one_firing_effect_per_burst_bit) || !(barrel->flags & FLAG(_weapon_barrel_did_firing_effect_this_burst_bit)))
    {
        if (bit_test(barrel_definition->flags, _weapon_barrel_stagger_across_multiple_markers_bit))
        {
            c_tag_index effect_index;
            c_tag_index *effect_index_address = &effect_index;
            new (effect_index_address) c_tag_index(firing_effect_index);
            long marker_index = barrel->staggered_marker_offset;
            effect_new_from_object_explicit(*effect_index_address, 0, weapon_get_effect_object_index(weapon_index), scale_a, scale_b, 0, 0, 1, marker_index);
        }
        else
            barrel->effect_index = weapon_effect_new(weapon_index, barrel->effect_index, firing_effect_index, scale_a, scale_b);
    }
    barrel->flags |= FLAG(_weapon_barrel_did_firing_effect_this_burst_bit);
}


// @address 0x367598 weapon_respond_to_drop
extern "C" long weapon_respond_to_drop(long weapon_index)
{
    long result_index = weapon_index;
    unsigned long absolute_index = (unsigned short)weapon_index;
    object_datum *weapon = (object_datum *)((object_header_datum *)object_header_data->data)[absolute_index].datum;
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    if (!game_simulation_predicted() && definition->tossed_weapon_index != NONE)
    {
        object_placement_data placement;
        object_placement_data_new(&placement, definition->tossed_weapon_index, NONE, 0);
        placement.position = weapon->relative_position;
        placement.forward = weapon->forward;
        placement.up = weapon->up;
        placement.translational_velocity = weapon->translational_velocity;
        placement.angular_velocity = weapon->angular_velocity;
        weapon_index = object_new(&placement);
        if (weapon_index != NONE)
        {
            object_delete(result_index);
            result_index = weapon_index;
        }
    }
    return result_index;
}



static __forceinline bool weapons_create_game_is_distributed()
{
    bool distributed = false;
    if ((unsigned long)(game_globals->options.game_simulation - 4) <= 1)
        distributed = true;
    return distributed;
}

static __forceinline bool weapons_create_unit_is_dual_wielding(long unit_index)
{
    unit_datum *unit = (unit_datum *)weapon_get(unit_index);
    bool result = false;
    if (unit->unit.current_weapon_set.indices[0] != 0xff && unit->unit.current_weapon_set.indices[1] != 0xff)
        result = true;
    return result;
}

static __forceinline unsigned char weapons_create_reporting_info(unsigned char type, unsigned char modifiers)
{
    unsigned char reporting_info;
    reporting_info = (reporting_info & 3) | (type << 2);
    reporting_info = (reporting_info & ~3) | modifiers;
    return reporting_info;
}

static __forceinline bool weapons_create_early_mover_velocity(long unit_index, real_vector3d *velocity, real_vector3d *axis)
{
    real_point3d center_of_mass;
    object_get_center_of_mass(unit_index, &center_of_mass);
    return object_get_early_mover_local_space_velocity(unit_index, &center_of_mass, velocity, axis, true, false);
}


// @rdata 0x82025034
static const float weapons_create_degrees_to_radians = 0.017453292f;
// @rdata 0x8202496c
static const float weapons_create_epsilon = 0.0001f;

static inline s_simulation_action_projectile_fire_result &weapons_create_result_at(
    c_static_array<s_simulation_action_projectile_fire_result, 16> *results, long index)
{
    return (*results)[index];
}

static __forceinline float weapons_create_dot_jk(const real_vector3d *a, const real_vector3d *b)
{
    float forward_k = b->k;
    float velocity_k = a->k;
    float forward_j = b->j;
    float velocity_j = a->j;
    float j_product = velocity_j * forward_j;
    float result = velocity_k * forward_k + j_product;
    return result;

}

static __forceinline void weapons_create_scale_jk(const real_vector3d *vector, float scale, real_vector3d *result)
{
    result->j = vector->j * scale;
    result->k = vector->k * scale;
}

static __forceinline float weapons_create_projection_jk(const real_vector3d *a, const real_vector3d *b)
{
    float forward_k = b->k;
    float velocity_k = a->k;
    float forward_j = b->j;
    float velocity_j = a->j;
    float k_product = velocity_k * forward_k;
    float result = velocity_j * forward_j + k_product;
    return result;
}

static __forceinline float weapons_create_projection_scale(float forward_i, float velocity_i, const real_vector3d *forward, const real_vector3d *velocity)
{
    return forward_i * velocity_i + weapons_create_projection_jk(forward, velocity);
}

static __forceinline real_vector3d *weapons_create_perpendicular3d(const real_vector3d *vector, real_vector3d *result)
{
    real_vector3d *(*const make_perpendicular)(const real_vector3d *, real_vector3d *) = perpendicular3d;
    return make_perpendicular(vector, result);
}

static inline float weapons_create_normalize3d(real_vector3d *vector)
{
    float length = magnitude3d(vector);
    const float &difference = fabs(length - 0.0f);
    if (!(difference < k_real_epsilon))
        scale_vector3d(vector, 1.0f / length, vector);
    else
        length = 0.0f;
    return length;
}

static __forceinline float weapons_create_rotation_cross_j(const real_vector3d *vector, const real_vector3d *axis)
{
    return vector->k * axis->i - vector->i * axis->k;
}

static __forceinline real_vector3d *weapons_create_rotate_vector(
    real_vector3d *vector, const real_vector3d *axis, float sine, float cosine, float scale, float cross_j)
{
    float cross_i = vector->j * axis->k - vector->k * axis->j;
    float cross_k = vector->i * axis->j - vector->j * axis->i;
    vector->i = scale * axis->i + vector->i * cosine - cross_i * sine;
    vector->j = axis->j * scale + vector->j * cosine - cross_j * sine;
    vector->k = axis->k * scale + vector->k * cosine - cross_k * sine;
    return vector;
}


static __forceinline void weapons_create_mark_result(bool *flag);
static __forceinline unsigned long weapons_create_fire_event_value(bool generate_fire_event);
static __forceinline bool weapons_create_vehicle_inherits_parent(const vehicle_definition *definition);
static __forceinline void weapons_create_rotate_error(
    real_vector3d *vector, const real_vector3d *axis, float sine, float cosine, float cosine_complement, float cross_j);


typedef char weapons_flat_view_physics_flags[(offsetof(weapons_unit_datum_flat_view, physics_flags) ==
                                                 offsetof(unit_datum, object.physics_flags))
        ? 1
        : -1];
typedef char weapons_flat_view_actor_index[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, actor_index) == offsetof(unit_datum, unit.actor_index)) ? 1 : -1];
typedef char weapons_flat_view_player_index[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, player_index) == offsetof(unit_datum, unit.player_index)) ? 1 : -1];
typedef char weapons_flat_view_targeting[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, aim_assist_data) == offsetof(unit_datum, unit.aim_assist_data)) ? 1 : -1];
typedef char weapons_flat_view_weapon_set[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, current_weapon_set) == offsetof(unit_datum, unit.current_weapon_set)) ? 1 : -1];
typedef char weapons_flat_view_weapons[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, weapon_object_indices) == offsetof(unit_datum, unit.weapon_object_indices)) ? 1 : -1];
typedef char weapons_flat_view_gunner[
    (sizeof(void *) != 4 || offsetof(weapons_unit_datum_flat_view, weapon_control_unit_index) == offsetof(unit_datum, unit.weapon_control_unit_index)) ? 1 : -1];

// @address 0x364a78
void weapon_barrel_create_projectiles(
    long weapon_index, short barrel_index, const s_predicted_weapon_fire_data *predicted_weapon_fire_data, long predicted_weapon_fire_data_count, bool fired_from_networking)
{
    weapon_datum *weapon = weapon_get(weapon_index);
    weapon_barrel *barrel = weapon_barrel_get(weapon, barrel_index);
    long first_person_offset_index = 0;
    weapon_definition *definition = weapon_definition_get(weapon->definition_index);
    weapon_barrel_definition *barrel_definition = &definition->barrels[barrel_index];
    long owner_unit_index = weapon_owner_unit_index_get(weapon_index);
    long projectile_owner_unit_index = weapon_get_projectile_owner_unit_index(weapon_index);
    unsigned long random_seed = weapon_index;
    long random_marker_index = NONE;
    bool create_projectiles = true;
    bool replicate_projectiles = false;
    bool generate_fire_event = false;
    short shot_id = NONE;
    bool dual_wielded = weapon_is_dual_wielded(weapon_index);
    float dual_error = unit_get_weapon_dual_error_theta(owner_unit_index, weapon_index);
    long result_count = 0;
    c_static_array<s_simulation_action_projectile_fire_result, 16> results;
    memset(&results, 0, sizeof(results));
    if (owner_unit_index != NONE)
    {
        unit_datum *owner = (unit_datum *)weapon_get(owner_unit_index);
        if (weapons_create_unit_is_dual_wielding(owner_unit_index))
        {
            long other_weapon_index = NONE;
            short inventory_index = owner->unit.current_weapon_set.weapon_indices[1];
            if (inventory_index != NONE)
                other_weapon_index = owner->unit.weapon_object_indices[inventory_index];
            first_person_offset_index = (weapon_index == other_weapon_index) + 1;
        }
    }
    if (definition->m_flags.test(_weapon_uses_old_dual_weapon_error_bit))
        dual_error = dual_wielded ? 1.0f : 0.0f;
    if (weapons_create_game_is_distributed())
    {
        switch (barrel_definition->barrel_prediction_type)
        {
        default:
            generate_fire_event = true;
            replicate_projectiles = true;
            create_projectiles = fired_from_networking && !game_simulation_predicted();
            break;
        case _barrel_prediction_type_continuous:
            break;
        case _barrel_prediction_type_instant:
            generate_fire_event = true;
            break;
        }
        if (generate_fire_event && !game_simulation_predicted() && !fired_from_networking)
            create_projectiles = false;
    }
    long marker_name = weapon_barrel_get_marker_name(weapon_index, barrel_index);
    object_marker markers[64];
    short marker_count = object_get_markers_by_string_id(weapon_get_effect_object_index(weapon_index), marker_name, markers, 64);
    if (marker_count == 0)
        marker_count = 1;
    if (!bit_test(barrel_definition->flags, _weapon_barrel_uses_weapon_origin_bit))
        marker_count = 1;
    real_point3d center;
    if (marker_count > 1)
    {
        center = *global_origin3d;
        for (short marker_index = 0; marker_index < marker_count; marker_index++)
            add_points3d(&markers[marker_index].matrix.position, &center, &center);
        scale_point3d(&center, 1.0f / marker_count, &center);
    }
    else if (marker_count > 0)
        center = markers[0].matrix.position;
    if (TEST_BIT(barrel->flags, _weapon_barrel_damaged_bit))
        random_marker_index = _random(&random_seed, __FILE__, __FUNCTION__, __LINE__) % marker_count;
    if (barrel_definition->projectile_index != NONE && projectile_owner_unit_index != NONE && create_projectiles)
    {
        unit_datum *owner = (unit_datum *)weapon_get(projectile_owner_unit_index);
        if (owner->unit.player_index != NONE)
        {
            ::projectile_definition *projectile_definition = (::projectile_definition *)weapon_definition_get(
                barrel_definition->projectile_index);
            unsigned char reporting_info = weapons_create_reporting_info(projectile_definition->damage_reporting_type, 0);
            shot_id = game_engine_notify_shot_fired(owner->unit.player_index, reporting_info);
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    const unsigned char trace_report = barrel_definition->damage_effect_reporting_type;
    PD_ADD(PM_TRIGGER_EVENTS, 1);
    PD_EVENT(PD_TRIGGER, trace_report, barrel_index, create_projectiles, fired_from_networking);
    PD_EVENT(PD_BURST, trace_report, shot_id, pd_scaled(barrel->current_error, 10000),
             pd_scaled(barrel_definition->projectile_distribution_angle, 1000000));
    const bool trace_round = hit_registration::tracing(trace_report) && game_globals->options.game_mode == _game_mode_multiplayer;
    long trace_user = NONE;
    int evidence_slot = -1;
    if (trace_round || (game_globals->options.game_mode == _game_mode_multiplayer && hit_registration::precision_round(trace_report)))
    {
        if (projectile_owner_unit_index != NONE)
        {
            const long player = ((const unit_datum *)weapon_get(projectile_owner_unit_index))->unit.player_index;
            if (hit_registration::precision_round(trace_report) && hit_evidence::port_hit_player(player))
                evidence_slot = player & 65535;
            if (player != NONE && (trace_round || evidence_slot >= 0))
                trace_user = player_get_first_output_user(player);
        }
        if (evidence_slot >= 0)
            hit_evidence::record(1, game_time_globals->time, shot_id, -1, hit_evidence::fire{
                (int)weapon_index, (int)owner_unit_index, (int)trace_user, evidence_slot, barrel_index, trace_report,
                (int)create_projectiles, (int)fired_from_networking, (int)game_simulation_predicted(), barrel->current_error});
    }
    if (trace_round)
        HITREG_TRACE("fire tick=%ld weapon=%ld owner=%ld user=%ld barrel=%d kind=%d shot=%d create=%d forced=%d predicted=%d error=%.7f\n",
            game_time_globals->time, weapon_index, owner_unit_index, trace_user, (int)barrel_index, (int)trace_report, (int)shot_id,
            (int)create_projectiles, (int)fired_from_networking, (int)game_simulation_predicted(), barrel->current_error);
#endif
    for (short marker_index = 0; marker_index < marker_count; marker_index++)
    {
        barrel = weapon_barrel_get(weapon, barrel_index);
        real_vector3d velocity = *global_zero_vector3d;
        bool early_mover_velocity = false;
        float forward_velocity = 0.0f;
        float error = 0.0f;
        float projectile_velocity = 0.0f;
        long crate_index = NONE;
        bool player_fired = false;
        bool fire = true;
        if (marker_count > 1 && bit_test(barrel_definition->flags, _weapon_barrel_stagger_across_multiple_markers_bit))
            fire = barrel->staggered_marker_offset % marker_count == marker_index;
        if (fire)
        {
        s_projectile_targeting_data targeting;
        targeting.object_index = NONE;
        targeting.model_target_index = NONE;
        real_point3d position = markers[marker_index].matrix.position;
        real_vector3d forward = markers[marker_index].matrix.forward;
        real_vector3d early_velocity;
        real_vector3d early_axis;
        long projectile_definition_index;
        long secondary_projectile_index;
        short projectile_count;
        if (barrel_index == _weapon_barrel_primary && weapon->alternate_shots_loaded > 0)
        {
            weapon_barrel_definition *other_barrel = &definition->barrels[_weapon_barrel_secondary];
            projectile_definition_index = other_barrel->projectile_index;
            crate_index = other_barrel->crate_projectile_index;
            projectile_count = weapon->alternate_shots_loaded;
            projectile_count *= barrel_definition->projectiles_per_shot;
            weapon->alternate_shots_loaded = 0;
            secondary_projectile_index = other_barrel->optional_secondary_projectile_index;
            if (secondary_projectile_index != NONE && barrel->fire_count > 1)
                projectile_definition_index = secondary_projectile_index;
        }
        else
        {
            projectile_definition_index = barrel_definition->projectile_index;
            secondary_projectile_index = barrel_definition->optional_secondary_projectile_index;
            crate_index = barrel_definition->crate_projectile_index;
            projectile_count = barrel_definition->projectiles_per_shot;
            if (secondary_projectile_index != NONE && barrel->fire_count > 1)
                projectile_definition_index = secondary_projectile_index;
        }
        if (!bit_test(barrel_definition->flags, _weapon_barrel_projectiles_cannot_be_aimed_bit) && owner_unit_index != NONE)
        {
            // match: 0x364a78: without the const-ref header temp the owner lookup add swaps to r6,r25 and the error-axis FP block recolors (28 words)
            object_header_datum *const &object_headers = (object_header_datum *)object_header_data->data;
            unit_datum *owner = (unit_datum *)object_headers[datum_index_to_absolute_index(owner_unit_index)].datum;
            long control_unit_index = owner_unit_index;
            unit_definition *owner_definition = (unit_definition *)tag_get('unit', owner->object.definition_index);
            if (!bit_test(owner->object.damage_flags, _object_dead_bit))
            {
                long player_index = ((weapons_unit_datum_flat_view *)owner)->player_index;
                long actor_index = ((weapons_unit_datum_flat_view *)owner)->actor_index;
                const s_aim_assist_targeting_result *aim_assist = &((weapons_unit_datum_flat_view *)owner)->aim_assist_data;
                bool snap_to_aim_line = bit_test(owner_definition->flags, _unit_fires_from_camera_bit);
                bool use_aiming_vector = true;
                real_point3d *offset = 0;
                if (player_index != NONE && VALID_INDEX(first_person_offset_index, barrel_definition->first_person_weapon_offset_block_count))
                    offset = &barrel_definition->first_person_weapon_offset_block[first_person_offset_index];
                if (player_index != NONE)
                    player_fired = true;
                unit_datum *control_unit = owner;
                while (control_unit->unit.weapon_control_unit_index !=
                    NONE)
                {
                    const long &next_control_index =
                        +control_unit->unit.weapon_control_unit_index;
                    control_unit = (unit_datum *)weapon_get(next_control_index);
                    control_unit_index = next_control_index;
                    player_index = control_unit->unit.player_index;
                    actor_index = control_unit->unit.actor_index;
                    aim_assist = &control_unit->unit.aim_assist_data;
                }
                if (actor_index != NONE && datum_get<actor_datum>(actor_data, actor_index)->fire_state == _actor_fire_state_wild)
                    use_aiming_vector = false;
                if (owner->unit.weapon_control_unit_index !=
                    NONE)
                    use_aiming_vector = false;
                unit_adjust_projectile_ray(control_unit_index, &position, &forward, &velocity, offset, snap_to_aim_line, use_aiming_vector, true);
                early_mover_velocity = bit_test(owner->object.physics_flags,
                    _object_accepted_local_physics_bit) &&
                    weapons_create_early_mover_velocity(control_unit_index, &early_velocity, &early_axis);
                forward_velocity = velocity.i * forward.i + weapons_create_dot_jk(&velocity, &forward);
                if (forward_velocity < 0.0f)
                    forward_velocity = 0.0f;
                if (bit_test(barrel_definition->flags, _weapon_barrel_uses_weapon_origin_bit) ||
                    owner->unit.player_index !=
                        NONE)
                {
                    if (bit_test(barrel_definition->flags, _weapon_barrel_uses_weapon_origin_bit))
                        position = markers[marker_index].matrix.position;
                    real_point3d camera_position;
                    real_point3d projectile_position;
                    unit_get_camera_position(owner_unit_index, &camera_position);
                    if (collision_find_good_projectile_point(&camera_position, &position, &projectile_position, object_get_root_object(owner_unit_index), NONE))
                        position = projectile_position;
                }
                if (marker_count == 1)
                    center = position;
                if (player_index != NONE)
                {
                    long primary_weapon_index = NONE;
                    short inventory_index =
                        ((weapons_unit_datum_flat_view *)weapon_get(owner_unit_index))->current_weapon_set
                            .weapon_indices[0];
                    if (inventory_index != NONE)
                        primary_weapon_index =
                            ((weapons_unit_datum_flat_view *)weapon_get(owner_unit_index))->weapon_object_indices
                                    [inventory_index];
                    bool primary = primary_weapon_index == weapon_index;
                    if (bit_test(barrel_definition->flags, _weapon_barrel_tracks_projectile_bit) && definition->weapon_tracking_type != _weapon_tracking_type_human &&
                        aim_assist->object_index != NONE && aim_assist->primary_autoaim_level > 0.0f)
                    {
                        bool allow_tracking = true;
                        if (weapon_is_charged_plasma_pistol(weapon_index, true) && barrel_index == _weapon_barrel_secondary &&
                            !weapons_aim_assist_targeting_is_valid_for_plasma_pistol_lock(aim_assist))
                            allow_tracking = false;
                        if (allow_tracking)
                        {
                            targeting.object_index = aim_assist->object_index;
                            targeting.model_target_index = (short)aim_assist->model_target_index;
                        }
                    }
                    else if (weapon->tracked_object_index != NONE && !bit_test(barrel_definition->flags, _weapon_barrel_ignore_tracked_object_bit))
                    {
                        if (bit_test(barrel_definition->flags, _weapon_barrel_fires_locked_projectiles_bit) || definition->weapon_tracking_type == _weapon_tracking_type_human)
                        {
                            targeting.object_index = weapon->tracked_object_index;
                            targeting.model_target_index = weapon->tracked_model_target_index;
                        }
                    }
                    else
                        player_aim_projectile(player_index, aim_assist, projectile_definition_index, primary, &position, &center, &forward);
                }
                else if (actor_index != NONE)
                {
                    bool aimed;
                    if (bit_test(barrel_definition->flags, _weapon_barrel_projectiles_fire_parallel_bit))
                        aimed = actor_aim_projectile(actor_index, &center, &forward, &projectile_velocity, &error, &targeting.object_index);
                    else
                        aimed = actor_aim_projectile(actor_index, &position, &forward, &projectile_velocity, &error, &targeting.object_index);
                    if (bit_test(barrel_definition->flags, _weapon_barrel_fires_locked_projectiles_bit) && targeting.object_index != NONE)
                    {
                        object_header_datum *target_header = object_header_get(targeting.object_index);
                        e_object_type type = (e_object_type)target_header->type;
                        bool remove_tracking = false;
                        if (type == _object_type_biped)
                        {
                            if ((unsigned short)((unit_datum *)target_header->datum)->unit.parent_seat_index == 0xffff)
                                remove_tracking = true;
                        }
                        else if (type != _object_type_vehicle)
                            remove_tracking = true;
                        if (remove_tracking)
                        {
                            targeting.object_index = NONE;
                            targeting.model_target_index = NONE;
                        }
                    }
                    if (!aimed)
                        continue;
                }
            }
        }
        if (TEST_BIT(barrel->flags, _weapon_barrel_damaged_bit) && marker_index == random_marker_index)
        {
            float minimum_error = barrel_definition->damage_error_lower_bound * weapons_create_degrees_to_radians;
            float maximum_error = barrel_definition->damage_error_upper_bound * weapons_create_degrees_to_radians;
            real_vector3d error_axis = markers[marker_index].matrix.up;
            float error_angle = _real_random_range(&random_seed, minimum_error, maximum_error);
            float rotation_angle = _real_random_range(&random_seed, 0.0f, 6.2831855f);
            float rotation_cosine = (float)cos(rotation_angle);
            float rotation_sine = (float)sin(rotation_angle);
            float error_cosine;
            float error_sine;
            float rotation_cross_j = weapons_create_rotation_cross_j(&error_axis, &forward);
            float rotation_scale = dot_product3d(&forward, &error_axis) * (1.0f - rotation_cosine);
            weapons_create_rotate_vector(&error_axis, &forward, rotation_sine, rotation_cosine, rotation_scale, rotation_cross_j);
            error_cosine = (float)cos(error_angle);
            error_sine = (float)sin(error_angle);
            float error_cross_j = weapons_create_rotation_cross_j(&forward, &error_axis);
            weapons_create_rotate_error(&forward, &error_axis, error_sine, error_cosine, 1.0f - error_cosine, error_cross_j);
        }
        if ((unsigned short)barrel->bonus_shot_count != 0)
        {
            projectile_count *= barrel->bonus_shot_count + 1;
            barrel->bonus_shot_count = 0;
        }
        real_vector3d first_projectile_direction;
        if (projectile_definition_index != NONE || crate_index != NONE)
        {
            for (short projectile_number = 0; projectile_number < projectile_count; projectile_number++)
            {
                float projection_scale = 0.0f;
                object_placement_data placement;
                bool tracer = false;
                s_damage_owner damage_owner;
                if (projectile_owner_unit_index != NONE)
                    damage_compute_damage_owner_from_object_index(projectile_owner_unit_index, &damage_owner);
                else
                    damage_owner = *damage_owner_unknown();
                object_placement_data_new(&placement, crate_index != NONE ? crate_index : projectile_definition_index,
                    projectile_owner_unit_index, &damage_owner);
                placement.position = position;
                placement.forward = forward;
                if (player_fired)
                    placement.flags |= FLAG(_new_object_disable_automatic_deletion_outside_map_bit);
                if (barrel->rate_of_fire == 0.0f || barrel->sequential_non_tracer_rounds++ >= barrel_definition->rounds_between_tracers)
                {
                    tracer = true;
                    barrel->sequential_non_tracer_rounds = 0;
                }
                if (error == 0.0f)
                {
                    float error_fraction = barrel->current_error;
                    float dual_lower = barrel_definition->projectile_dual_error_angle_lower_bound == 0.0f ? barrel_definition->projectile_error_angle_lower_bound : barrel_definition->projectile_dual_error_angle_lower_bound;
                    float dual_upper = barrel_definition->projectile_dual_error_angle_upper_bound == 0.0f ? barrel_definition->projectile_error_angle_upper_bound : barrel_definition->projectile_dual_error_angle_upper_bound;
                    float lower = dual_error * dual_lower + (1.0f - dual_error) * barrel_definition->projectile_error_angle_lower_bound;
                    float upper = dual_error * dual_upper + (1.0f - dual_error) * barrel_definition->projectile_error_angle_upper_bound;
                    error = lower + (upper - lower) * error_fraction;
                }
#if !defined(_XBOX) || defined(__clang__)
                const real_vector3d trace_aim = placement.forward;
                const bool trace_zoom = bit_test(weapon->control_flags, _weapon_control_zoomed_bit);
#endif
                if (!(bit_test(barrel_definition->flags, _weapon_barrel_use_error_when_unzoomed_bit) && bit_test(weapon->control_flags, _weapon_control_zoomed_bit)))
                {
                    float minimum = dual_error * barrel_definition->projectile_dual_error_inner_cone_angle + (1.0f - dual_error) * barrel_definition->projectile_error_inner_cone_angle;
                    _random_vector_in_cone3d(TLS_RANDOM_SEED, "weapon-random-error", "..\\items\\weapons.cpp", 0x1c85, &placement.forward,
                        minimum, error, &placement.forward);
                }
                if (bit_test(barrel_definition->flags, _weapon_barrel_projectiles_have_identical_error_bit))
                {
                    if (projectile_number == 0)
                        first_projectile_direction = placement.forward;
                    else
                        placement.forward = first_projectile_direction;
                }
                weapons_create_normalize3d(weapons_create_perpendicular3d(&placement.forward, &placement.up));
                projectile_distribute(&placement.forward, &placement.up, barrel_definition->projectile_distribution_function,
                    barrel_definition->projectile_distribution_angle, projectile_number, projectile_count);
                scale_vector3d(&placement.forward, forward_velocity, &placement.translational_velocity);
                if (early_mover_velocity)
                {
                    real_vector3d projection;
                    real_vector3d inherited_velocity;
                    projection_scale = weapons_create_projection_scale(placement.forward.i, early_velocity.i, &placement.forward, &early_velocity);
                    scale_vector3d(&placement.forward, projection_scale, &projection);
                    subtract_vectors3d(&early_velocity, &projection, &inherited_velocity);
                    add_vectors3d(&placement.translational_velocity, &inherited_velocity, &placement.translational_velocity);
                }
                if (projectile_velocity > 0.0f)
                {
                    ::projectile_definition *projectile_definition =
                        (::projectile_definition *)weapon_definition_get(barrel_definition->projectile_index);
                    if (projectile_velocity < projectile_definition->initial_velocity)
                    {
                        float multiplier = 1.0f;
                        if (projectile_owner_unit_index != NONE)
                        {
                            if (((unit_datum *)weapon_get(projectile_owner_unit_index))->unit.player_index == NONE)
                                multiplier = projectile_definition_get_velocity_multiplier(barrel_definition->projectile_index);
                            else
                                multiplier = 1.0f;
                        }
                        point_from_line3d(&placement.translational_velocity, &placement.forward,
                            projectile_velocity - projectile_definition->initial_velocity * multiplier, &placement.translational_velocity);
                    }
                }
                if (create_projectiles)
                {
                    long projectile_index = NONE;
                    long prediction_index = 0;
                    if (predicted_weapon_fire_data_count > 0)
                    {
                      const s_predicted_weapon_fire_data *prediction = predicted_weapon_fire_data;
                      do
                      {
                        if (prediction->impact_position_valid && prediction->projectile_creation_id == projectile_number)
                        {
                            vector_from_points3d(&placement.position, &prediction->impact_position, &placement.forward);
                            weapons_create_normalize3d(&placement.forward);
                            real_vector3d *up = weapons_create_perpendicular3d(&placement.forward, &placement.up);
                            float up_length = magnitude3d(up);
                            const float &up_difference = fabs(up_length - 0.0f);
                            if (!(up_difference < k_real_epsilon))
                            {
                                up_length = 1.0f / up_length;
                                scale_vector3d(up, up_length, up);
                            }
                            break;
                        }
                        prediction_index++;
                        prediction++;
                      } while (prediction_index < predicted_weapon_fire_data_count);
                    }
                    if (crate_index != NONE)
                    {
                        point_from_line3d(&placement.translational_velocity, &placement.forward, barrel_definition->crate_projectile_speed, &placement.translational_velocity);
                        if (simulation_query_object_placement(&placement))
                        {
                            long crate_object_index = object_new(&placement);
                            if (crate_object_index != NONE)
                                simulation_action_object_create(crate_object_index);
                        }
                    }
                    else
                    {
                        projectile_index = object_new(&placement);
#if !defined(_XBOX) || defined(__clang__)
                        PD_EVENT(PD_AIM, trace_report, trace_zoom, targeting.object_index != NONE,
                                 pd_scaled(error, 1000000));
                        if (evidence_slot >= 0)
                            hit_evidence::record(2, game_time_globals->time, shot_id, projectile_index, hit_evidence::launch{
                                (int)weapon_index, (int)owner_unit_index, (int)trace_user, evidence_slot, trace_report, trace_zoom,
                                port_config_current_multiplayer_motion(), bit_test(barrel_definition->flags, _weapon_barrel_use_error_when_unzoomed_bit) && trace_zoom,
                                (int)targeting.object_index,
                                {placement.position.x, placement.position.y, placement.position.z},
                                {trace_aim.i, trace_aim.j, trace_aim.k}, {placement.forward.i, placement.forward.j, placement.forward.k},
                                {placement.translational_velocity.i, placement.translational_velocity.j, placement.translational_velocity.k},
                                error, barrel_definition->projectile_distribution_angle,
                                barrel_definition->dual_weapon_damage_scale * dual_error + (1.0f - dual_error)});
#ifdef ITEMS_SHOT_DELIVERY_TRACE_H
                        if (trace_round && game_globals->options.game_simulation == _game_simulation_distributed_server)
                            shot_delivery::launched(game_time_globals->time, shot_id, projectile_index, weapon_index);
#endif
                        if (trace_round)
                            HITREG_TRACE("launch tick=%ld weapon=%ld owner=%ld user=%ld kind=%d shot=%d projectile=%ld zoom=%d "
                                "barrel=%d route=%d host=%d origin=%.7f,%.7f,%.7f aim=%.8f,%.8f,%.8f ray=%.8f,%.8f,%.8f velocity=%.6f,%.6f,%.6f\n",
                                game_time_globals->time, weapon_index, owner_unit_index, trace_user, (int)trace_report, (int)shot_id,
                                projectile_index, (int)trace_zoom, (int)barrel_index, (int)barrel_definition->barrel_prediction_type,
                                (int)(game_globals->options.game_simulation == _game_simulation_distributed_server),
                                placement.position.x, placement.position.y, placement.position.z,
                                trace_aim.i, trace_aim.j, trace_aim.k, placement.forward.i, placement.forward.j, placement.forward.k,
                                placement.translational_velocity.i, placement.translational_velocity.j, placement.translational_velocity.k);
#endif
                    }
                    if (projectile_index != NONE)
                    {
                            object_header_datum *projectile_header = object_header_get(projectile_index);
                            weapons_create_projectile *projectile;
                            float damage_scale = barrel_definition->dual_weapon_damage_scale * dual_error + (1.0f - dual_error);
                            if (((object_datum *)weapon)->parent_object_index != NONE)
                            {
                              long parent_index = ((object_datum *)weapon)->parent_object_index;
                              long child_index = weapon_index;
                              const cache_file_tag_instance *parent_tag_instances = global_tag_instances;
#if defined(_XBOX) && !defined(__clang__)
                              // match: 0x364a78: without the rotate the following lis/lwz pair takes r10 instead of r6
                              projectile = (weapons_create_projectile *)((object_header_datum *)_rotl((unsigned long)projectile_header, 0))->datum;
#else
                              projectile = (weapons_create_projectile *)projectile_header->datum;
#endif
                              // match: 0x364a78: without the rotate the parent test reuses r11 and drops a mr r9 (4 bytes shorter)
                              if ((long)_rotl((unsigned long)((object_datum *)weapon)->parent_object_index, 0) != NONE)
                              while (parent_index != NONE)
                              {
                                object_header_datum *parent_header = object_header_get(parent_index);
                                const unsigned long &type = parent_header->type;
                                long type_mask = 1 << type;
                                if (!(type_mask & _object_mask_unit))
                                    break;
                                // match: 0x364a78: without the rotate the header add/lbz/slw that build type_mask swap r10 and r11
                                type_mask = (long)_rotl((unsigned long)type_mask, 0);
                                object_datum *parent = (object_datum *)parent_header->datum;
                                if (type_mask & _object_mask_vehicle)
                                {
                                    if (weapons_create_vehicle_inherits_parent(
                                            (vehicle_definition *)parent_tag_instances[datum_index_to_absolute_index(parent->definition_index)].definition))
                                    {
                                        projectile->ignore_object_index = child_index;
                                        break;
                                    }
                                }
                                else if (type_mask & _object_mask_giant)
                                {
                                    projectile->ignore_object_index = child_index;
                                    break;
                                }
                                child_index = parent_index;
                                parent_index = parent->parent_object_index;
                                // match: 0x364a78: without the rotate the loop exit becomes bne back-edge + b exit instead of beq exit + b back-edge
                                if ((long)_rotl((unsigned long)parent_index, 0) == NONE)
                                    break;
                              }
                            }
                            else
                                projectile = (weapons_create_projectile *)projectile_header->datum;
                            if (bit_test(barrel_definition->flags, _weapon_barrel_has_beam_attachments_bit))
                                projectile->weapon_index = weapon_index;
                            projectile->damage_scale = damage_scale;
                            projectile->shot_id = shot_id;
                            if (projectile_velocity > 0.0f)
                                projectile->flags.m_storage |= FLAG(_projectile_disable_deceleration_bit);
                            if (weapon_should_set_targeting_data(weapon_index, &targeting))
                                ((weapons_create_projectile *)weapon_get(projectile_index))->targeting_data = targeting;
                            if (!tracer)
                                ((weapons_create_projectile *)weapon_get(projectile_index))->flags.m_storage &= ~FLAG(_projectile_tracer_bit);
                            if (replicate_projectiles)
                                simulation_action_object_create(projectile_index);
                            bool initial_seed_valid = false;
                            unsigned short initial_seed = 0;
                            for (long prediction_index = 0; prediction_index < predicted_weapon_fire_data_count; prediction_index++)
                            {
                                const s_predicted_weapon_fire_data *prediction = &predicted_weapon_fire_data[prediction_index];
                                if (prediction->conical_random_seed_valid && prediction->projectile_creation_id == projectile_number)
                                {
                                    initial_seed = prediction->conical_random_seed;
                                    initial_seed_valid = true;
                                    break;
                                }
                            }
                            bool actual_seed_valid = false;
                            unsigned short actual_seed = 0;
                            projectile_initial_update(projectile_index, initial_seed_valid, initial_seed, &actual_seed_valid, &actual_seed);
                            s_simulation_action_projectile_fire_result result;
                            s_simulation_action_projectile_fire_result *valid_result;
                            if (!weapons_create_fire_event_value(generate_fire_event))
                                valid_result = NULL;
                            else
                            {
                                memset(&result.impact_data_valid, 0, sizeof(result) - sizeof(result.projectile_creation_id));
                                result.projectile_creation_id = projectile_number;
                                if (actual_seed_valid)
                                {
                                    weapons_create_mark_result(&result.conical_data_valid);
                                    result.conical_random_seed = actual_seed;
                                }
                                if (barrel_definition->barrel_prediction_type == _barrel_prediction_type_instant)
                                {
                                    ::projectile_definition *projectile_definition =
                                        (::projectile_definition *)weapon_definition_get(projectile->definition_index);
                                    if (bit_test(projectile_definition->targeting_flags, _projectile_instantaneous_update_bit) &&
                                        projectile_definition->conical_projection.count == 0 &&
                                        bit_test(projectile->flags.m_storage, _projectile_collided_once_anywhere_bit) && bit_test(projectile->flags.m_storage, _projectile_collided_with_simulation_object_bit))
                                    {
                                        long hit_object_index = projectile->simulation_collision_object_index;
                                        object_datum *hit_object = (object_datum *)weapon_get(hit_object_index);
                                        if (hit_object->gamestate_index != NONE)
                                        {
                                          long node_index = projectile->simulation_collision_object_node_index;
                                          long node_count = hit_object->node_matrices.size / sizeof(real_matrix4x3);
                                          if (VALID_INDEX(node_index, node_count))
                                          {
                                            const real_matrix4x3 *node_matrices =
                                                (const real_matrix4x3 *)((unsigned char *)hit_object + hit_object->node_matrices.offset);
                                            real_matrix4x3 inverse;
                                            matrix4x3_inverse(&node_matrices[node_index], &inverse);
                                            matrix4x3_transform_point(&inverse, &projectile->simulation_collision_object_position, &result.impact_position);
                                            result.impact_node_index = node_index;
                                            result.impact_object_index = hit_object_index;
                                            weapons_create_mark_result(&result.impact_data_valid);
                                          }
                                        }
                                    }
                                }
                                valid_result = result.impact_data_valid || result.conical_data_valid ? &result : NULL;
                            }
                            if (valid_result)
                            {
                                // match: 0x364a78: without it the stack reloads of 156/172/152(r1) reorder ahead of the result check
                                const long &result_index = (long)_rotl((unsigned long)result_count, 0);
                                if (result_index < results.get_count())
                                {
                                    weapons_create_result_at(&results, result_index) = result;
                                    result_count = result_index + 1;
                                }
                            }
                    }
                }
            }
        }
        if (!game_is_distributed() || (fired_from_networking && !game_is_predicted()))
        {
            if (barrel_definition->damage_effect_index != NONE)
            {
                s_damage_data damage;
                damage_data_new(&damage, barrel_definition->damage_effect_index);
                damage.flags |= FLAG(_damage_from_weapon_bit);
                damage.origin = position;
                damage.epicenter = position;
                damage.damage_creating_object_index = owner_unit_index;
                damage.scales[0] = 1.0f;
                damage.area_of_effect_forward = forward;
                damage.damage_reporting_info = (unsigned char)(barrel_definition->damage_effect_reporting_type << 2);
                object_get_location(weapon_index, &damage.location);
                if (owner_unit_index != NONE)
                    damage_compute_damage_owner_from_object_index(owner_unit_index, &damage.damage_owner);
                area_of_effect_cause_damage(&damage, NONE, owner_unit_index);
            }
        }
        }
    }
    if (generate_fire_event)
    {
        bool simulation_queue = !game_simulation_predicted() && !fired_from_networking;
        bool fire = false;
        bool exhausted = false;
        bool blocked = false;
        weapon_barrel_can_fire_this_tick(weapon_index, barrel_index, &fire, &exhausted, &blocked);
        bool secondary = fire || exhausted;
#ifdef ITEMS_SHOT_DELIVERY_TRACE_H
        shot_delivery::source_scope delivery(trace_round && game_simulation_predicted(),
            game_time_globals->time, shot_id, weapon_index, trace_report, barrel_index);
#endif
        simulation_action_weapon_fire(weapon_index, barrel_index, secondary, results.get_elements(), result_count, simulation_queue);
    }
}


static __forceinline unsigned long weapons_create_fire_event_value(bool generate_fire_event)
{
    // match: 0x364a78: the const-ref temporary fixes the spill-slot order (r18 at 188(r1), r24 at 152(r1)); a plain return grows the function 4 bytes
    const unsigned long &value = (unsigned char)generate_fire_event;
    return value;
}

static __forceinline bool weapons_create_vehicle_inherits_parent(const vehicle_definition *definition)
{
    return bit_test(definition->flags, _vehicle_in_huge_vehicle_physics_group_bit);
}

static __forceinline void weapons_create_mark_result(bool *flag)
{
    // match: 0x364a78: without the rotate the constant 1 stays live in r22 across the result stores instead of li 1 before each stb
    const unsigned long &valid = _rotl(1, 0);
    *(unsigned char *)flag = (unsigned char)valid;
}

static __forceinline void weapons_create_rotate_error(
    real_vector3d *vector, const real_vector3d *axis, float sine, float cosine, float cosine_complement, float cross_j)
{
    float scale = dot_product3d(axis, vector) * cosine_complement;
    float cross_i = vector->j * axis->k - vector->k * axis->j;
    float cross_k = vector->i * axis->j - vector->j * axis->i;
    vector->i = scale * axis->i + (vector->i * cosine) - cross_i * sine;
    vector->j = (axis->j * scale) + vector->j * cosine - cross_j * sine;
    vector->k = (axis->k * scale) + vector->k * cosine - cross_k * sine;
}
