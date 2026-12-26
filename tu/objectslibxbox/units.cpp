// objectslibxbox/units.obj: from the records 0x99650 0x99d70 0x9a2c8 0x9a6a8 0xa02a0 0xa0328 0xa1a18 0xa1cb8 0xa1d78 0xa1fd8 0xa8730 0xa8828 0xadef0 0xadf48 0xb5d30 0xbf368 0xc04a8 0xc17e8 0xd7830 0xd8058 0xd8120 0xd83c0 0xd84b0 0xd8688 0xd9170 0xd9308 0xd9470 0xd9970 0xd9cc8 0xda138 0xda2e8 0xda370 0xda660 0xe83c0 0xf52c8 0x1031d8 0x110d00 0x11e598 0x122b60 0x12ba38 0x12f438 0x12f520 0x130598 0x1dcbf0 0x20d080 0x321558 0x3216a8 0x3216e8 0x321898 0x3220e0 0x322150 0x322390 0x322500 0x322f40 0x3231b0 0x323978 0x323bc8 0x323d58 0x323f00 0x323fd8 0x324270 0x3243d8 0x3244b8 0x324588 0x324878 0x324a88 0x324c20 0x324f70 0x325000 0x325178 0x325260 0x325780 0x325898 0x3259f0 0x325ba8 0x325f28 0x3269b8 0x326df8 0x327258 0x3272c8 0x3273c0 0x327440 0x327610 0x327738 0x327838 0x3278a0 0x327ab0 0x327b38 0x327bb0 0x327e80 0x327fa0 0x328108 0x328220 0x3282f0 0x328378 0x328558 0x328738 0x3287f0 0x328908 0x329008 0x329148 0x3291b0 0x329390 0x329a20 0x329b30 0x329bf8 0x32a060 0x32a180 0x32a300 0x32a6b0 0x32a728 0x32a7f8 0x32a908 0x32a940 0x32abd8 0x32b010 0x32b298 0x32b440 0x32b820 0x32b890 0x32b900 0x32c598 0x32c7b0 0x32cb90 0x32ccc8 0x32cfe0 0x32d1d8 0x32d330 0x32d370 0x32d620 0x32d770 0x32d940 0x32dae0 0x32db50 0x32dbb8 0x32dc58 0x32dda8 0x32dfe0 0x32e0e0 0x32e1e0 0x32e278 0x32e350 0x32e440 0x32e608 0x32e728 0x32e838 0x32e920 0x32ead0 0x348600 0x353218 0x35be58 0x566488
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "game/weapon_set_types.h"
#include "game/players_global_data.h"
#include "math/real_math_constant_pool.h"
// @address 0x32f30 k_real_constants_minus_one
#include "physics/havok.h"
#include "ai/character_behavior_properties.h"
// @flags /TP /O2 /Oc
#include "game/player_control_globals.h"
#include "game/player_training_tls.h"
#include "objects/damage.h"
#include "objects/damage_reporting_types.h"
#include "objects/object_soft_ceiling.h"
#include "physics/havok_constants_types.h"
#include "physics/havok_group_types.h"
#include "units/weapon_addition_method_types.h"
#include "game/game_engine_list.h"
#include "math/matrix_math_functions.h"
#include "math/matrix_math.h"
#include "simulation/simulation_queue_event_types.h"
#include "memory/data_types.h"
#include "memory/datum_index.h"
#include "physics/collision_types.h"
#include "math/real_math.h"
#include "math/real_math_trigonometry.h"
#include "math/real_constant_pool_access.h"
#include "math/matrix_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "memory/static_arrays.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "animations/animation_id.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "objects/object_iterator.h"
#include "objects/object_placement.h"
#include "units/unit_seat.h"
#include "units/unit_control.h"
#include "units/unit_types.h"
#include "networking/simulation_campaign_state.h"
#include "units/unit_animation_types.h"
#include "units/unit_definitions.h"
#include "items/weapon_definition_access.h"
#include "units/biped_types.h"
#include "units/unit_passenger_iterator.h"
#include "units/motor_enums.h"
#include "units/action_request.h"
#include "units/motor_program_state.h"
#include "units/motor_task.h"
#include "ai/actor_globals.h"
#include "ai/actor_datum.h"
#include "game/game_time_types.h"
#include "ai/actors.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "motor/action_system.h"
#include "units/vehicle_auto_control.h"
#include "units/unit_animation_key_frame_status_types.h"
#include "scenario/scenario_tag.h"
#include "ai/sector_ref.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "sound/game_sound.h"
#include "units/units.h"
// @address 0x75d51c unit_vehicle_enter_animation_names
// @address 0x76b940 g_havok_globals
#include "interface/first_person_weapon_tls.h"
#include "ai/actor_stimulus.h"
#include "ai/ai.h"
#include "ai/ai_vehicles.h"
#include "camera/first_person_camera.h"
#include "devices/devices.h"
#include "devices/machine_datum.h"
#include "game/game_engine_notifications.h"
#include "interface/first_person_weapons.h"
#include "items/equipment.h"
#include "items/items.h"
#include "items/weapons.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "models/models.h"
#include "motor/motor_system.h"
#include "motor/mover.h"
#include "objects/damage_owner.h"
#include "objects/object_early_movers.h"
#include "physics/breakable_surfaces.h"
#include "physics/collisions.h"
#include "physics/havok_utilities.h"
#include "units/bipeds.h"
#include "units/unit_animation.h"
#include "units/unit_dialogue.h"
#include "units/vehicles.h"
#include "interface/chud/chud.h"
#include "items/projectiles.h"
#include "units/vehicle_type_component.h"
#include "objects/object_datum.h"
#include "ai/character_definitions.h"
#include "game/game_allegiance.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"
#include "objects/object_header.h"
#include "ai/unit_dialogue_types.h"
#include "motor/mover_action_state.h"
#include "game/game_engine_default.h"
#include "networking/network_configuration_types.h"
#include "simulation/simulation_world_types.h"
#include "simulation/simulation_globals.h"
#include "units/unit_seat_source.h"
#include "game/player_masks_types.h"
#include "game/materials_definitions.h"
#include "units/unit_interface_state_types.h"
#include "units/scenario_unit_datum_types.h"
#include "cache/cache_files.h"
#include "game/game_globals.h"
#include "networking/network_configuration.h"
#include "simulation/game_interface/simulation_game_events.h"
#include "physics/havok_component.h"
#include "game/player_mapping_types.h"
#include "cache/cache_file_globals.h"
#include "units/vehicle_type_turret.h"
#include "items/equipment_definitions.h"
#include "items/weapon_definition_flags.h"
#include "physics/havok_ray_test_types.h"
#include "units/unit_seat_flags.h"
#include "ai/behavior_posture_info_types.h"
#include "game/player_in_game_iterator.h"
#include "objects/damage_data.h"
#include "objects/damage_aftermath_types.h"
#include "motor/mixing_board_component_types.h"
#include "units/unit_inventory_types.h"
#include "effects/material_effect_types.h"
#include "effects/player_effects.h"
#include "effects/effect_creation.h"
#include "effects/effects.h"
#include "interface/first_person_weapons_externs.h"
#include "text/unicode_inline.h"
#include "tag_files/tag_groups.h"
#include "memory/tls_globals.h"
#include "game/game_engine_scoring_globals.h"
#include "ai/character_weapon_properties.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/character_physics_mode_melee.h"
#include "physics/physics_model_definition_types.h"
#include "units/biped_definitions.h"

#include "camera/observer_globals_types.h"
#include "memory/data.h"
#include "ai/weapon_datum_types.h"
#include "items/item_types.h"
#include "units/vehicle_datum.h"
#include "camera/director.h"
#include "physics/havok_component_class.h"
#include "animations/animation_manager.h"
#include "animations/mixing_board/mixing_board_definition.h"
#if !defined(_XBOX) || defined(__clang__)
#include "animations/animation_manager_mixing_board_inline.h"
#endif
template<long k_bits> class t_short_fixed;
struct unit_passenger_iterator;
struct euler_axis_plan;
struct s_game_sound_deterministic_permutation;
#include "sound/game_sound_impulse.h"
// @address 0xbe458 ?normalize2d@@YAMPATreal_vector2d@@@Z
// @address 0xb03b8 ?weapon_reloading@@YA_NJJPAF@Z
// @address 0x360b88 ?weapon_can_be_fired@@YA_NJ@Z
// @address 0x3671a8 ?weapon_is_depleted@@YA_NJ@Z
// @address 0xf2a78 ?object_wake@@YAXJ@Z
// @address 0x3397c0 ?unit_update_damage@@YA_NJ@Z
// @address 0x33b840 ?unit_handle_weapon_state_change@@YAXJJJ@Z
// @address 0x343cf0 unit_correct_dual_wield_state
// @address 0x361030 ?weapon_can_be_dual_wielded@@YA_NJ@Z
// @address 0x33b5d0 ?unit_check_ping_thresholds@@YAXJMMPAJ@Z
// @address 0x33b6e8 ?unit_compute_ping_type@@YAJJ_N00000MM@Z
// @address 0x343c58 unit_get_open_amount
// @address 0xe92c0 ?unit_weapon_next_index@@YAFJJFF@Z
// @address 0x342608 ?unit_start_running_blindly@@YAXJ@Z
// @address 0x33f000 ?unit_can_use_weapon_in_seat@@YA_NJJJ@Z
// @address 0x33e1c8 ?unit_can_pickup_equipment@@YA_NJJ@Z
// @address 0xbdcd0 ?unit_get_head_position@@YAXJPATreal_point3d@@@Z
// @address 0xbdd28 ?unit_get_body_position@@YA_NJPATreal_point3d@@@Z
// @address 0xb0080 ?unit_inventory_get_must_be_readied_weapon@@YAFJ@Z
// @address 0xb17f8 ?unit_inventory_next_grenade@@YAFJFF@Z
// @address 0xb1a98 ?begin@c_multi_unit_passenger_iterator@@QAAXJ@Z
// @address 0xb1b58 ?next@c_multi_unit_passenger_iterator@@QAA_NXZ
// @address 0xc5b18 ?unit_seat_get_occupant@@YAJJF@Z
// @address 0xea138 ?unit_compute_boost_fraction@@YAMJ@Z
// @address 0xea1c0 unit_vehicle_is_flying
// @address 0xf8218 ?limit3d@@YA_NPATreal_vector3d@@M@Z
// @address 0x105190 ?unit_override_damage_info_material_type@@YA?AVc_global_material_type@@JV1@@Z
// @address 0x1130a0 ?unit_passenger_iterator_next@@YAPAUunit_datum@@PAUunit_passenger_iterator@@@Z
// @address 0x13f3a8 ?unit_build_unit_interface_state@@YAXJPAUunit_interface_state@@@Z
// @address 0x13f490 ?scripting_class_is_active@c_chud_scripting@@QAA_NFJ@Z
// @address 0x140508 ?unit_get_current_backpack_weapon@@YAJJ@Z
// @address 0x33d688 ?unit_is_dying@@YA_NJ@Z
// @address 0x33d900 ?unit_get_driver_seat@@YAFJ@Z
// @address 0x33f870 ?unit_test_pickup_with_mode@@YA_NJPBUunit_weapon_pickup_result@@W4e_weapon_addition_method@@PAF@Z
// @address 0x344398 ?unit_get_all_seats_internal@@YAXJPAUunit_seat_source@@PAFFE@Z
// @address 0x33d988 ?unit_seat_test_flag@@YA_NJFW4e_unit_seat_flags@@@Z
// @address 0x3690f0 unit_dialogue_setup
// @address 0xaa0a0 ?unit_get_active_primary_weapon@@YAJJPAJ@Z
// @address 0x21d7d0 ?set_wchar@?$c_static_string@$0CA@@@QAAXPB_W@Z
// @address 0x33adc0 ?unit_get_current_seat@@YAPAUunit_seat@@J@Z
// @address 0x33ef98 ?unit_has_weapon_definition_index@@YA_NJJ@Z
// @address 0x340760 ?unit_handle_deleted_player@@YAXJJ@Z
// @address 0x342da8 ?unit_detach_simulation_entity@@YAXJ@Z
// @address 0x33c808 ?unit_record_damage@@YAXJMF_NJW4e_game_team@@JE@Z
// @address 0x33a308 ?unit_has_seat_animation@@YA_NJJF@Z
// @address 0x343630 ?unit_active_camouflage_ding@@YAXJMM@Z
// @address 0x343b58 ?unit_seat_try_closing@@YAXJJ_N00@Z
// @address 0x13b9a8 ?unit_get_zoom_magnification@@YAMJF@Z
// @address 0x33ee58 ?unit_put_away_weapon@@YA_NJF_N@Z
// @address 0x343eb8 ?data_mine_add_player_death_with_killer_data@@YAXPAVc_datamine@@JPBUs_damage_aftermath_result_data@@@Z
// @address 0x344080 ?data_mine_insert_sp_actor_death@@YAXJPBUs_damage_aftermath_result_data@@@Z
#include <ppcintrinsics.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define FLAG_TEST(field, bit) ((bool)(((field) >> (bit)) & 1))


/* ---- math ---- */


/* ---- tag instances and definitions ---- */
#include "game/player_information_definition.h"
#include "game/campaign_metagame_definitions.h"
// This unit reads the shield-stun value following the 0x44-byte scoring definition.
struct s_emp_stun_globals
{
    s_campaign_metagame_globals scoring;
    float shield_stun_time;
};
typedef char emp_stun_shield_stun_offset[(offsetof(s_emp_stun_globals, shield_stun_time) == 0x44) ? 1 : -1];
/* 20 bytes; the seat and definition blocks both hold one */



/* ---- object headers: the data array at object_header_data ---- */

/* ---- other game data ---- */
#include "units/unit_passenger_iterator_types.h"
#include "interface/chud/chud_persistent_global_data.h"
#include "units/unit_weapon_pickup_result.h"


#include "math/real_constant_pool.h"


/* functions outside this unit */



#include "game/player_control_types.h"



#include "units/unit_inventory_inline.h"
#include "motor/motor_animation_state.h"
#include "game/game_time_inline.h"
#include "game/game_time_conversion.h"
#include "units/unit_facing.h"
#include "units/vehicle_definitions.h"
#include <new>
#include "tag_files/tag_index.h"
#include "game/players_globals_types.h"
#include "objects/light_globals.h"
#include "game/player_training_types.h"
#include "game/player_training_globals.h"
#include "objects/object_definitions.h"
#include "objects/damage_effect_definitions.h"
#include "effects/material_effects.h"
#include "objects/damage_response_types.h"
#include "cseries/data_mining_event_types.h"
#include "models/model_types.h"
#include "units/dialogue_definitions.h"
#include "units/unit_player_melee.h"
#include "math/real_math_constants.h"
#include "units/motor_request.h"
#include "cseries/crt_xdk.h"
#include "objects/damage_inline.h"
#include "items/item_definitions.h"
#include "interface/chud/chud_globals_definitions.h"
#include "units/units_runtime_dependencies.h"
#include "scenario/scenario_starting_profile.h"
#include "items/weapon_control_flags.h"
#include "interface/first_person_weapon_runtime_types.h"
#include "ai/actor_posture.h"
#include "physics/collision_vector_query.h"
#include "objects/object_broadphase_globals.h"
#include "units/vehicle_type_component_internals.h"
#include "models/model_damage_info.h"
#include "objects/object_acceleration.h"
#include "game/game_globals_inline.h"
#include "game/aim_assist.h"
#include "game/player_access.h"
#include "game/game_engine_get_inline.h"
#include "scenario/cluster_reference_helpers.h"
#include "objects/object_hierarchy.h"
#include "networking/simulation/simulation_accessors.h"
#include "memory/data_inline.h"
#include "game/game_simulation_predicates.h"
#include "objects/object_type_access.h"
#include "objects/object_animation_manager_inline.h"
#include "ai/actor_perception.h"
#include "effects/effect_deterministic_types.h"
#include "physics/collision_result_types.h"
#include "motor/state_change_flag_bits_types.h"
#include "physics/collision_surface_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "ai/actor_types.h"
#include "interface/chud/chud_definitions.h"
#include "items/weapon_part_index_types.h"

struct s_seat_acceleration_entry { float seconds; float scale; };

struct euler_axis_plan
{
    bool stopped;
    float initial_p;
    float initial_v;
    float accel_a;
    float accel_t;
    float coast_t;
    float decel_a;
    float decel_t;
};


struct s_units_dialogue_state {
    long tag;
    long value;
    long other;
};





struct s_units_new_animation_state
{
    char prefix[0x30];
    long last_animation_index;
};

struct s_units_new_dialogue_state
{
    long tag;
    char prefix[0x48 - 4];
    long last_sound_index;
};


struct s_unit_died_dialogue_state {
    char prefix[14];
    signed char value;
};

// The dialogue block at unit->unit.speech_storage_offset carries the live tag/value/variant triple while the unit
// speaks and exposes the death-gating value at byte 14 once it dies (unit_died reads ->died.value).
union u_unit_dialogue_state
{
    s_units_dialogue_state live;
    s_unit_died_dialogue_state died;
};

union s_melee_damage_reporting_info
{
    // type is the high six bits and modifier the low two (damage_reporting_info_get_type: reporting_info >> 2;
    // damage.cpp: reporting_info & ~3 | 1); MSB-first on the console, LSB-first on x86.
    struct
    {
#if defined(_XBOX) && !defined(__clang__)
        unsigned char type : 6;
        unsigned char modifier : 2;
#else
        unsigned char modifier : 2;
        unsigned char type : 6;
#endif
    } fields;
    unsigned char value;
};

struct s_pickup_weapon_event
{
    short type;
    struct s_weapon
    {
        long definition_index;
        long unknown;
        __forceinline s_weapon() { memset(this, 0, sizeof(*this)); }
    } weapon;
};

enum {
    _units_pickup_weapon_tag = 0x77656170   /* 'weap' */
};




static __forceinline void units_player_handle_weapon_put_away(long player_index, short weapon_set_index)
{
    long control_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (control_index != NONE) {
        s_player_control_input_state *control = &((s_player_control_globals *)player_control_globals)->input_state[control_index];
        if (control->rotate_weapons_in_progress)
            control->rotate_weapons_suppress = true;
        control->state.desired_weapon_set.set_identifier = NONE;
    }
}

#define units_action_request_new(request, request_type) (memset((request), 0, sizeof(*(request))), (request)->type = (request_type))



/* ---- helpers ---- */
static __forceinline unit_datum *unit_get(long unit_index)
{
    return (unit_datum *)((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(unit_index)].datum;
}
static __forceinline c_animation_manager *object_get_motor(long object_index)
{
    unit_datum *object = unit_get(object_index);
    return (c_animation_manager *)((char *)object + object->object.animation.offset);
}


static __forceinline void *unit_damage_datum_try_and_get(const s_data_array *data, long index)
{
    void *result = 0;
    if (index != NONE) {
        long absolute_index = (unsigned short)index;
        long identifier = index >> 16;
        if (absolute_index < data->count) {
            char *datum = data->data + absolute_index * data->size;
            short datum_identifier = *(short *)datum;
            if (datum_identifier != 0 && datum_identifier == identifier)
                result = datum;
        }
    }
    return result;
}
static __forceinline unit_datum *unit_damage_try_get(long object_index, unsigned long type_mask)
{
    unit_datum *result = 0;
    s_object_header *header = (s_object_header *)unit_damage_datum_try_and_get((s_data_array *)object_header_data, object_index);
    if (header && (type_mask & (1 << header->object_type)) != 0)
        result = (unit_datum *)header->datum;
    return result;
}

static __forceinline bool unit_damage_ai_handle_killing_spree(long unit_index, short count)
{
    bool result = false;
    if (ai_globals->ai_initialized_for_map) {
        unit_datum *unit = unit_get(unit_index);
        short threshold = (short)(unit->unit.player_index != NONE ? 5 : 3);
        if (count >= threshold)
            result = true;
    }
    return result;
}

/* ---- game globals and action requests (shared by the functions below) ---- */

/* Declarations shared by the natural additions. */
// @address 0xfd088 ?mover_is_in_entering_state@@YA_NJ@Z

static __forceinline bool units_object_is_being_deleted(long index)
{
    return (object_header_get(index)->flags & FLAG(_object_header_being_deleted_bit)) != 0;
}


// @address 0xfdec0 ?action_submit@@YA_NJPBUaction_request@@@Z
// @address 0xf98e8 ?character_definition_vitality_properties_get@@YAPAUcharacter_vitality_properties@@J@Z
// @address 0x120960 ?object_detach@@YAXJ@Z
// @address 0xac960 ?object_get_velocities@@YAXJPATreal_vector3d@@0@Z
// @address 0x33fa48 ?unit_seat_acceleration_update@@YAXJ@Z
// @address 0x360c48 ?weapon_is_zoomable@@YA_NJ@Z

// @address 0x361588 ?weapon_get_trigger_position@@YA_NJFPATreal_point3d@@@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x338348 ?unit_update_weapons@@YA_NJ@Z
// @address 0xe9488 ?unit_dialogue_update@@YAXJ@Z
// @address 0xafe90 ?angle_between_normals3d@@YAMPBTreal_vector3d@@0@Z
// @address 0xb7640 ?game_is_predicted@@YA_NXZ
// @address 0x330aa0 ?object_disconnect_from_physics@@YAXJ@Z

// 0x99650 natural source



bool unit_adjust_first_person_camera(long unit_index, real_vector3d *aiming_vector)
{
    unit_datum *unit = unit_get(unit_index);
    bool result = false;
    if (unit->unit.player_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
        unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
        if (!FLAG_TEST(seat->flags, _unit_seat_has_third_person_camera_bit))
        {
            real_vector3d forward;
            real_vector3d up;
            real_matrix4x3 matrix;
            real_vector3d right = { 0.0f, -1.0f, 0.0f };
            real_vector3d down = { 0.0f, 0.0f, -1.0f };
            ::object_get_orientation(unit->object.parent_object_index, &forward, &up);
            cross_product3d(&up, &right, &matrix.forward);
            if (normalize3d(&matrix.forward) == 0.0f)
            {
                cross_product3d(&up, &down, &matrix.forward);
                normalize3d(&matrix.forward);
            }
            matrix4x3_rotation_from_vectors(&matrix, &matrix.forward, &up);
            matrix4x3_transform_normal(&matrix, aiming_vector, aiming_vector);
            result = true;
        }
    }
    return result;
}

// 0x99d70 natural source
// @address 0xa9b48 ?unit_get_aiming_unit_index@@YAJJ@Z
long unit_get_aiming_unit_index(long unit_index)
{
    if (unit_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
        {
            unit_datum *parent = unit_get(unit->object.parent_object_index);
            unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
            if (FLAG_TEST(seat->flags, _unit_seat_is_invisible_bit) || FLAG_TEST(seat->flags, _unit_seat_is_gunner_bit))
                unit_index = unit->object.parent_object_index;
            long child_index = parent->object.first_child_object_index;
            while (child_index != NONE)
            {
                unit_datum *child = (unit_datum *)object_try_and_get_and_verify_type(child_index, _object_mask_unit);
                if (child)
                {
                    unit_definition *child_definition = (unit_definition *)tag_get(0, child->object.definition_index);
                    if (FLAG_TEST(child_definition->flags, _unit_turret_is_primary_gun_bit) && FLAG_TEST(child->object.object_flags, _object_created_with_parent_bit))
                    {
                        unit_index = child_index;
                        break;
                    }
                }
                child_index = unit_get(child_index)->object.next_object_index;
            }
        }
    }
    return unit_index;
}

// 0x9a2c8 natural source
long unit_get_active_primary_weapon(long unit_index, long *gunner_unit_index_ref)
{
    long result = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    if (result != NONE) {
        if (gunner_unit_index_ref)
            *gunner_unit_index_ref = unit_index;
    } else {
        unit_datum *unit = unit_get(unit_index);
        long child_index = unit->object.first_child_object_index;
        while (child_index != NONE) {
            unit_datum *child = unit_get(child_index);
            if (((1 << child->object.object_type) & _object_mask_unit) != 0) {
                unit_datum *child_unit = child;
                unit_definition *definition = (unit_definition *)tag_get(0, child_unit->object.definition_index);
                if (FLAG_TEST(definition->flags, _unit_turret_is_primary_gun_bit)) {
                    result = unit_get_active_primary_weapon(child_index, gunner_unit_index_ref);
                    if (result != NONE)
                        break;
                }
            }
            child_index = child->object.next_object_index;
        }
    }
    return result;
}

// 0x9a6a8 natural source
// @address 0xaa480 ?unit_get_camera_position@@YAXJPATreal_point3d@@@Z
static __forceinline long units_camera_motor_animation_get_state(long object_index)
{
    unit_datum *unit = unit_get(object_index);
    c_animation_manager *motor = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
    long state = motor->get_state_name();
    return state;
}
void unit_get_camera_position(long unit_index, real_point3d *camera_position)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool success = true;
    if (unit->object.parent_object_index == NONE && !(bool)(_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1) && unit->object.object_type == _object_type_biped)
    {
        biped_get_sight_position(unit_index, _unit_estimate_none, 1, 0, 0, 0, 0, camera_position);
    }
    else if (unit->object.parent_object_index == NONE)
    {
        bool found = false;
        if (unit->unit.weapon_control_unit_index != NONE)
        {
            unit_datum *gunner = unit_get(unit->unit.weapon_control_unit_index);
            if (gunner->unit.parent_seat_index != NONE)
            {
                unit_seat *seat = &definition->seats[gunner->unit.parent_seat_index];
                object_marker marker;
                internal_object_get_markers_by_string_id(unit_index, seat->marker, &marker, 1, false);
                *camera_position = marker.matrix.position;
                found = true;
            }
        }
        if (!found)
        {
            object_marker marker;
            internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false);
            *camera_position = marker.matrix.position;
        }
    }
    else
    {
        object_get_center_of_mass(unit->object.parent_object_index, camera_position);
        if (unit->unit.parent_seat_index != NONE)
        {
            unit_datum *parent = unit_get(unit->object.parent_object_index);
            unit_definition *parent_definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            unit_seat *seat = &parent_definition->seats[unit->unit.parent_seat_index];
            if (parent->object.object_type != _object_type_vehicle || seat->camera_marker_name != 0)
            {
                object_marker marker;
                internal_object_get_markers_by_string_id(unit->object.parent_object_index, seat->camera_marker_name, &marker, 1, false);
                *camera_position = marker.matrix.position;
            }
            if (unit->object.object_type == _object_type_biped && !FLAG_TEST(seat->flags, _unit_seat_has_third_person_camera_bit))
            {
                bool use_head = mover_is_in_entering_state(unit_index);
                if (!use_head)
                {
                    long state = units_camera_motor_animation_get_state(unit_index);
                    if (state == _string_id_global__ejection || state == _string_id_global__exit || state == _string_id_global__exit_and_detach || state == _string_id_global__board)
                        use_head = true;
                }
                if (use_head)
                {
                    object_marker marker;
                    if (internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false) > 0)
                        *camera_position = marker.matrix.position;
                }
            }
        }
    }
}

short unit_inventory_get_must_be_readied_weapon(long unit_index)
{
  short result = -1;
  unit_datum *object = unit_get(unit_index);
  for (long i = 0; i < 4; i++) {
    long attachment_index = object->unit.weapon_object_indices[i];
    if (attachment_index != -1) {
      unit_datum *attachment = unit_get(attachment_index);
      bool flag =
          (((weapon_definition *)tag_get(0, attachment->object.definition_index))
                  ->flags >>
              _weapon_must_be_readied_bit) &
          1;
      if (flag) {
        result = (short)i;
        break;
      }
    }
  }
  return result;
}

// 0xa0328 natural source: unit_can_zoom

static __forceinline bool unit_seat_allows_zoom(const unit_seat *seat)
{
    bool result = (seat->flags & (1 << _unit_seat_is_gunner_bit)) != 0;
    return result;
}

bool unit_can_zoom(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    bool can_zoom = true;
    if (unit->unit.player_index == NONE)
        can_zoom = false;
    else if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
        unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
        if (!unit_seat_allows_zoom(seat))
            can_zoom = false;
    }
    else if (action_executing(unit_index, _action_melee_ai) || action_executing(unit_index, _action_melee_player))
        can_zoom = false;
    else if (action_executing(unit_index, _action_grenade) || action_executing(unit_index, _action_equipment))
        can_zoom = false;
    else if (action_executing(unit_index, _action_primary_weapon_switch) || action_executing(unit_index, _action_secondary_weapon_switch))
        can_zoom = false;
    else if (action_executing(unit_index, _action_primary_weapon_primary_reload) || action_executing(unit_index, _action_primary_weapon_secondary_reload) ||
             action_executing(unit_index, _action_secondary_weapon_primary_reload) || action_executing(unit_index, _action_secondary_weapon_secondary_reload))
        can_zoom = false;
    if (can_zoom)
    {
        for (long hand_index = 0; hand_index < 2; hand_index++)
        {
            long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_indices[hand_index]);
            if (weapon_index != NONE && weapon_reloading(weapon_index, NONE, 0))
            {
                can_zoom = false;
                break;
            }
        }
    }
    return can_zoom;
}

short unit_inventory_next_grenade(long unit_index, short current_index, short delta)
{
  unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
  short result = -1;
  if (current_index == -1)
    current_index = 0;
  short index = current_index;
  do {
    if (unit->unit.grenade_counts[index] > 0) {
      result = index;
      if (index != current_index || delta == 0)
        break;
    }
    if (delta < 0)
      index = index == 0 ? 3 : index - 1;
    else
      index = index == 3 ? 0 : index + 1;
  } while (index != current_index);
  return result;
}

void c_multi_unit_passenger_iterator::begin(long unit_index)
{
    c_multi_unit_passenger_iterator *iterator = this;
    unit_datum *unit = unit_get(unit_index);
    bool again;
    do {
        again = false;
        if (unit->object.parent_object_index != NONE
            && (bool)((unit->object.object_flags >> _object_created_with_parent_bit) & 1)
            && !(bool)((((unit_definition *)tag_get(0, unit->object.definition_index))->flags >> _unit_top_level_for_aoe_damage_bit) & 1)
            && ((1 << unit_get(unit->object.parent_object_index)->object.object_type) & _object_mask_unit)) {
            unit_index = unit->object.parent_object_index;
            unit = unit_get(unit_index);
            again = true;
        }
    } while (again);
    long next_object_index = unit->object.first_child_object_index;
    iterator->m_primary_unit_index = unit_index;
    iterator->m_current_unit_index = iterator->m_primary_unit_index;
    iterator->m_next_child_index = next_object_index;
}

bool c_multi_unit_passenger_iterator::next()
{
    c_multi_unit_passenger_iterator *iterator = this;
    bool result = false;
    if (iterator->m_primary_unit_index == iterator->m_current_unit_index) {
        if (iterator->m_next_child_index != NONE) {
            // match: 0xb1b58: restrict prevents alias reloads across iterator writes
            s_object_header *__restrict headers = (s_object_header *)object_header_data->data;
            while (iterator->m_next_child_index != NONE) {
                long object_index = iterator->m_next_child_index;
                // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                unit_datum *__restrict object = (unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
                signed char type = object->object.object_type;
                iterator->m_next_child_index = object->object.next_object_index;
                if ((1 << type) & _object_mask_unit) {
                    // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                    unit_datum *__restrict unit = object;
                    result = true;
                    iterator->m_passenger_unit_index = object_index;
                    iterator->m_passenger_seat_index = unit->unit.parent_seat_index;
                    iterator->m_passenger_parent_unit_index = object->object.parent_object_index;
                    break;
                }
            }
        }
        if (!result) {
            // match: 0xb1b58: restrict prevents alias reloads across iterator writes
            s_object_header *__restrict headers = (s_object_header *)object_header_data->data;
            long object_index = ((unit_datum *)headers[datum_index_to_absolute_index(iterator->m_primary_unit_index)].datum)->object.first_child_object_index;
            while (object_index != NONE) {
                // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                unit_datum *__restrict object = (unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
                if (((1 << object->object.object_type) & _object_mask_unit) && FLAG_TEST(object->object.object_flags, _object_created_with_parent_bit))
                    break;
                object_index = object->object.next_object_index;
            }
            iterator->m_current_unit_index = object_index;
            if (iterator->m_current_unit_index != NONE)
                iterator->m_next_child_index = ((unit_datum *)headers[datum_index_to_absolute_index(iterator->m_current_unit_index)].datum)
                    ->object.first_child_object_index;
        }
    }
    if (iterator->m_primary_unit_index != iterator->m_current_unit_index) {
        while (iterator->m_current_unit_index != NONE) {
            if (iterator->m_next_child_index != NONE) {
                // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                s_object_header *__restrict headers = (s_object_header *)object_header_data->data;
                while (iterator->m_next_child_index != NONE) {
                    long object_index = iterator->m_next_child_index;
                    // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                    unit_datum *__restrict object = (unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
                    signed char type = object->object.object_type;
                    iterator->m_next_child_index = object->object.next_object_index;
                    if ((1 << type) & _object_mask_unit) {
                        // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                        unit_datum *__restrict unit = object;
                        result = true;
                        iterator->m_passenger_unit_index = object_index;
                        iterator->m_passenger_seat_index = unit->unit.parent_seat_index;
                        iterator->m_passenger_parent_unit_index = object->object.parent_object_index;
                        break;
                    }
                }
            }
            if (result)
                break;
            {
                // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                s_object_header *__restrict headers = (s_object_header *)object_header_data->data;
                long object_index = ((unit_datum *)headers[datum_index_to_absolute_index(iterator->m_current_unit_index)].datum)->object.next_object_index;
                while (object_index != NONE) {
                    // match: 0xb1b58: restrict prevents alias reloads across iterator writes
                    unit_datum *__restrict object = (unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
                    if (((1 << object->object.object_type) & _object_mask_unit) && FLAG_TEST(object->object.object_flags, _object_created_with_parent_bit))
                        break;
                    object_index = object->object.next_object_index;
                }
                iterator->m_current_unit_index = object_index;
                if (iterator->m_current_unit_index != NONE)
                    iterator->m_next_child_index = ((unit_datum *)headers[datum_index_to_absolute_index(iterator->m_current_unit_index)].datum)
                        ->object.first_child_object_index;
            }
        }
    }
    return result;
}

// 0xa8730 natural source
// @address 0xb8510 ?unit_control_clear@@YAXPAUunit_control_data@@@Z
void unit_control_clear(unit_control_data *control)
{
    memset(control, 0, sizeof(*control));
    control->animation_seat = _string_id_global__combat;
    control->aiming_speed = _unit_aiming_speed_alert;
    control->weapon_set.set_identifier = NONE;
    control->weapon_set.weapon_indices[0] = NONE;
    control->weapon_set.weapon_indices[1] = NONE;
    control->grenade_index = NONE;
    control->zoom_level = NONE;
    control->facing_vector = k_real_math_identity_matrix_storage.forward;
    control->aiming_vector = k_real_math_identity_matrix_storage.forward;
    control->looking_vector = k_real_math_identity_matrix_storage.forward;
    aim_assist_targeting_clear(&control->aim_assist_data);
}

// 0xa8828 natural source
// @address 0xb8608 ?unit_control@@YAXJPBUunit_control_data@@@Z
void unit_control(long unit_index, const unit_control_data *control_data)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.throttle = control_data->throttle;
    unit->unit.primary_trigger = control_data->primary_trigger;
    unit->unit.secondary_trigger = control_data->secondary_trigger;
    unit->unit.aiming_speed = (signed char)control_data->aiming_speed;
    if (control_data->weapon_set.set_identifier == unit->unit.desired_weapon_set_identifier)
        *(s_unit_weapon_set *)&unit->unit.desired_weapon_set_identifier = control_data->weapon_set;
    if (control_data->grenade_index != NONE)
        unit->unit.desired_grenade_index = (signed char)control_data->grenade_index;
    unit->unit.desired_zoom_level = (signed char)control_data->zoom_level;
    unit->unit.control_flags = control_data->control_flags;
    unit->unit.desired_looking_vector = control_data->looking_vector;
    unit->unit.desired_aiming_vector = control_data->aiming_vector;
    unit->unit.facing_vector = control_data->facing_vector;
    unit->unit.desired_animation_seat = control_data->animation_seat;
    unit->unit.gaze_position = control_data->gaze_position;
    memcpy(&unit->unit.aim_assist_data, &control_data->aim_assist_data, sizeof(control_data->aim_assist_data));
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit) | FLAG(_simulation_unit_update_desired_weapon_bit));
}

// 0xadef0 natural source
void unit_get_head_position(long unit_index, real_point3d *head_position)
{
    object_marker marker;
    internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false);
    *head_position = marker.matrix.position;
}

// 0xadf48 natural source
bool unit_get_body_position(long unit_index, real_point3d *body_position)
{
    object_marker marker;
    bool found = internal_object_get_markers_by_string_id(unit_index, _string_id_global__body, &marker, 1, false) > 0;
    *body_position = marker.matrix.position;
    return found;
}

// the unit attached to the parent in the given seat, or -1
long unit_seat_get_occupant(long unit_index, short seat_index)
{
    long child_index = ((unit_datum *)object_get(unit_index))->object.first_child_object_index;
    while (child_index != -1) {
        unit_datum *child = (unit_datum *)object_get(child_index);
        if (((1 << child->object.object_type) & _object_mask_unit) != 0 && child->unit.parent_seat_index == seat_index)
            break;
        child_index = child->object.next_object_index;
    }
    return child_index;
}


// 0xbf368 natural source
// @address 0xcf158 ?unit_get_aim_position@@YA_NJPATreal_point3d@@@Z
bool unit_get_aim_position(long unit_index, real_point3d *aim_position)
{
    object_marker marker;
    if (internal_object_get_markers_by_string_id(unit_index, _string_id_global__aim, &marker, 1, false) == 1)
    {
        *aim_position = marker.matrix.position;
        return true;
    }
    else if (unit_get_body_position(unit_index, aim_position))
        return true;
    else if (unit_get_gun_position(unit_index, true, aim_position))
        return true;
    else
    {
        object_get_origin(unit_index, aim_position);
        return true;
    }
}

// 0xc04a8 natural source
// @address 0xd02d0 ?unit_get_gun_position@@YA_NJ_NPATreal_point3d@@@Z
bool unit_get_gun_position(long unit_index, bool primary_trigger, real_point3d *gun_position)
{
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    bool result = false;
    if (weapon_index != NONE)
        result = weapon_get_trigger_position(weapon_index, _weapon_barrel_primary, gun_position);
    return result;
}


// @address 0xea4b0 ?unit_post_update@@YA_NJ@Z
bool unit_post_update(long unit_index)
{
    unit_animation_update_mixing_board(unit_index);
    return false;
}

// 0xd7830 natural source
// @address 0xe7680 ?unit_update@@YA_NJ@Z
bool unit_update(long unit_index)
{
    bool changed = false;
    changed |= unit_update_control(unit_index);
    changed |= unit_update_weapons(unit_index);
    {
        long equipment_index = unit_get(unit_index)->unit.equipment_object_index;
        if (equipment_index != NONE)
        {
            if (equipment_remaining_charges(equipment_index) == 0 && equipment_active_fraction(equipment_index) == 0.0f)
                unit_delete_current_equipment(unit_index);
            else
                equipment_update(equipment_index, unit_index);
        }
    }
    changed |= unit_update_aiming(unit_index);
    changed |= unit_update_seats(unit_index);
    changed |= unit_update_damage(unit_index);
    unit_dialogue_update(unit_index);
    unit_update_team_index(unit_index);
    unit_update_active_camouflage(unit_index);
    unit_update_vision_mode(unit_index);
    return changed;
}

// @address 0xe7ea8 unit_set_aiming_vectors

void unit_set_aiming_vectors(long unit_index, const real_vector3d *aiming_vector, const real_vector3d *looking_vector)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.desired_aiming_vector = *aiming_vector;
    unit->unit.desired_looking_vector = *looking_vector;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
}

// @address 0xe7f70 ?unit_delete@@YAXJ@Z
void unit_delete(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = NONE;
    unit->unit.desired_weapon_indices[_unit_weapon_set_secondary] = NONE;
    unit->unit.current_weapon_index = NONE;
    unit->unit.desired_weapon_index = NONE;
    unit_delete_all_weapons_internal(unit_index);
    unit_delete_current_equipment(unit_index);
}

// A 0..1 ratio of the object's +0x3e0 value: 0 when it is not positive; against its +0x3e4 limit, or the definition's
// 0xd83c0 natural source
// @address 0xe8210 ?unit_get_weapon_dual_error_theta@@YAMJJ@Z
float unit_get_weapon_dual_error_theta(long unit_index, long weapon_index)
{
    float theta = 1.0f;
    if (unit_index != NONE && weapon_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index) == weapon_index)
        {
            if (unit->unit.secondary_fire_timer > 0)
            {
                float seconds = game_ticks_to_seconds((float)unit->unit.secondary_fire_timer);
                theta = seconds / 0.3f;
                theta = PIN(theta, 0.0f, 1.0f);
            }
            else
                theta = 0.0f;
        }
        else if (unit->unit.primary_fire_timer > 0)
        {
            float seconds = game_ticks_to_seconds((float)unit->unit.primary_fire_timer);
            theta = seconds / 0.3f;
            theta = PIN(theta, 0.0f, 1.0f);
        }
        else
            theta = 0.0f;
    }
    return theta;
}

// 0xd9308 natural source
// @address 0xe9158 ?unit_has_seat_entrance_animation@@YA_NJJF@Z
static __forceinline bool units_motor_animation_test_mode_and_state(long unit_index, long mode, long state)
{
    const c_animation_manager *manager = (const c_animation_manager *)object_get_motor(unit_index);
    c_animation_id animation_id = manager->find_goal_animation_id(mode, _string_id_global__current, _string_id_global__current, state, 0);
    return animation_id.valid();
}
bool unit_has_seat_entrance_animation(long unit_index, long parent_unit_index, short seat_index)
{
    unit_datum *parent = unit_get(parent_unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
    unit_seat *seats = definition->seats.begin();
    bool found = false;
    for (long index = 0; index < 5; index++)
    {
        if (units_motor_animation_test_mode_and_state(unit_index, seats[seat_index].label, unit_vehicle_enter_animation_names[index]))
        {
            found = true;
            break;
        }
    }
    return found;
}

float unit_compute_boost_fraction(long unit_index)
{
  float result = real_constant_pool_zero();
  unit_datum *object = unit_get(unit_index);
  float value = object->unit.boost_time;
  if (!(value <= real_constant_pool_zero())) {
    float limit = object->unit.boost_dead_time;
    unit_definition *definition = (unit_definition *)tag_get(0, object->object.definition_index);
    if (limit == real_constant_pool_zero()) {
      limit = definition->boost_rise_time;
      if (value >= limit)
        result = real_constant_pool_one();
      else
        result = value / limit;
    }
    else if (!(value <= limit)) {
      result = (value - limit) / definition->boost_fall_time;
    }
  }
  return result;
}

unsigned char unit_vehicle_is_flying(long object_index)
{
    bool result = false;
    if (object_index != NONE)
    {
        s_object_header *header = object_header_get(object_index);
        if (((1 << header->object_type) & _object_mask_vehicle) != 0)
        {
            vehicle_definition *definition =
                (vehicle_definition *)tag_get(0, ((unit_datum *)header->datum)->object.definition_index);
            result = (definition->flags >> _vehicle_in_huge_vehicle_physics_group_bit) & 1;
        }
    }
    return result;
}

inline bool limit3d(real_vector3d *vector, float maximum)
{
  float magnitude_squared = magnitude_squared3d(vector);
  if (magnitude_squared > maximum * maximum) {
    float scale = maximum / sqrtf(magnitude_squared);
    scale_vector3d(vector, scale, vector);
    return true;
  }
  return false;
}

typedef bool (*units_limit_function)(real_vector3d *, float);
units_limit_function units_limit_odr_use() { return &limit3d; }

typedef char units_equipment_invincibility_offset[(offsetof(equipment_definition,
    equipment_types) + 7 * sizeof(s_tag_block) == 0x218) ? 1 : -1];

c_global_material_type unit_override_damage_info_material_type(long object_index, c_global_material_type material_type)
{
 if (object_index != -1) {
  s_object_header *header = object_header_get(object_index);
  if (((1 << header->object_type) & _object_mask_unit) != 0) {
   long equipment_index = ((unit_datum *)header->datum)->unit.equipment_object_index;
   if (equipment_index != -1) {
    short override_index = -1;
    bool overridden = false;
    equipment_definition *definition = (equipment_definition *)tag_get(0, unit_get(equipment_index)->object.definition_index);
    if (definition->equipment_types[_equipment_type_invincibility].count != 0 && !(equipment_active_fraction(equipment_index) == 0.0f)) {
     overridden = true;
     override_index = ((s_equipment_type_invincibility *)definition->equipment_types[_equipment_type_invincibility].address)->invincibility_material_type.m_index;
    }
    if (overridden)
     material_type.m_index = override_index;
   }
  }
 }
 return material_type;
}

// the next object on the iterator's list whose type is 0, 1 or 12
// match: 0x1130a0: restrict on the iterator prevents alias reloads across list writes
struct unit_datum * unit_passenger_iterator_next(struct unit_passenger_iterator * __restrict iterator)
{
    unit_datum *result = 0;
    if (iterator->next_child_index != -1) {
        while (iterator->next_child_index != -1) {
            int object_index = iterator->next_child_index;
            unit_datum *object = (unit_datum *)object_get(object_index);
            char type = object->object.object_type;
            iterator->next_child_index = object->object.next_object_index;
            if ((1 << type) & _object_mask_unit) {
                iterator->passenger_seat_index = object->unit.parent_seat_index;
                iterator->passenger_unit_index = object_index;
                result = object;
                break;
            }
    }
    }
    return result;
}

float unit_get_zoom_magnification(long unit_index, short zoom_level)
{
    float magnification = 1.0f;
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    if (weapon_index != NONE && weapon_rotate_zoom_level(weapon_index, NONE) != NONE) {
        magnification = ::weapon_get_zoom_magnification(weapon_index, zoom_level);
    } else {
        bool weapon_flag = false;
        if (weapon_index != NONE) {
            weapon_definition *definition = (weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index);
            weapon_flag = FLAG_TEST(definition->flags, _weapon_forces_no_binoculars_bit);
        }
        if (!weapon_flag) {
            s_game_globals_player_information *information = (s_game_globals_player_information *)tag_block_get_element_with_size(
                &((s_game_globals *)global_game_globals)->player_information, 0, sizeof(s_game_globals_player_information));
            if (zoom_level != NONE) {
                float fraction;
                if (information->binoculars_zoom_level_count == 1)
                    fraction = 1.0f;
                else
                    fraction = (float)zoom_level / (float)(information->binoculars_zoom_level_count - 1);
                magnification = information->binoculars_zoom_level_min + fraction * (information->binoculars_zoom_level_max - information->binoculars_zoom_level_min);
            }
        }
    }
    return magnification;
}

// match: 0x13f3a8: restrict on the state out-pointer prevents alias reloads across the fill
void unit_build_unit_interface_state(long unit_index, struct unit_interface_state * __restrict state)
{
    unit_datum *unit = unit_get(unit_index);
    memset(state, 0, sizeof(*state));
    if (unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index) != NONE) {
        if (unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.desired_weapon_index) != NONE)
            state->is_dual_wielding = true;
        else
            state->is_single_wielding = true;
    }
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE) {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
        unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
        state->grenades_disabled = !FLAG_TEST(seat->flags, _unit_seat_allows_weapons_bit);
    }
}

bool c_chud_scripting::scripting_class_is_active(short scripting_class, long user_index)
{
  bool result = m_show_all;
  switch (scripting_class) {
  case _chud_scripting_class_weapon_stats:
    result = m_show_all && m_show_weapon_stats;
    break;
  case _chud_scripting_class_crosshair:
    result = m_show_all && m_show_crosshair;
    break;
  case _chud_scripting_class_shield:
    result = m_show_all && m_show_shield;
    break;
  case _chud_scripting_class_grenades:
    result = m_show_all && m_show_grenades;
    break;
  case _chud_scripting_class_messages:
    result = m_show_all && m_show_messages;
    break;
  case _chud_scripting_class_motion_sensor:
    result = m_show_all && m_show_motion_sensor;
    break;
  case _chud_scripting_class_grenade_spike:
    result = m_show_all && m_show_spike_grenades;
    break;
  case _chud_scripting_class_grenade_fire:
    result = m_show_all && m_show_fire_grenades;
    break;
  }
  return result;
}

long unit_get_current_backpack_weapon(long unit_index)
{
  long result = -1;
  unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
  for (long i = 0; i < 4; i++) {
    if (i != unit->unit.current_weapon_index && i != unit->unit.desired_weapon_index && unit->unit.weapon_object_indices[i] != -1) {
      result = unit->unit.weapon_object_indices[i];
      break;
    }
  }
  return result;
}

// 0x20d080 natural source
template<>
void c_static_string<32>::set_wchar(const wchar_t *string)
{
    wchar_string_to_ascii_string(string, m_string, 32, 0);
}

// 0x3216a8 natural source
// @address 0x3374d0 ?unit_create_children@@YAXJ@Z
void unit_create_children(long unit_index)
{
    unit_add_initial_weapons(unit_index);
    action_submit(unit_index, _action_primary_weapon_switch);
    unit_update_driver_and_gunner(unit_index);
}

struct effect_vector_field;

// @address 0x337510 unit_respond_to_emp
extern "C" void unit_respond_to_emp(long unit_index, bool applied_new_damage)
{
    s_emp_stun_globals *emp_globals = NULL;
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    if (global_game_globals && ((s_game_globals *)global_game_globals)->campaign_metagame_block.count() == 1)
        emp_globals = (s_emp_stun_globals *)((s_game_globals *)global_game_globals)->campaign_metagame_block.address;
    long stun_ticks = game_seconds_to_ticks_round(definition->emp_disabled_time);
    if (emp_globals && unit->object.maximum_shield_vitality != 0.0f && unit->object.shield_vitality == 0.0f && applied_new_damage)
        unit->unit.emp_campaign_metagame_timer = (short)game_seconds_to_ticks_round(emp_globals->shield_stun_time);
    if (stun_ticks > 0)
    {
        long old_stun_ticks = unit->unit.emp_timer;
        unit->unit.emp_timer = (short)stun_ticks;
        if (unit->object.object_type == _object_type_vehicle)
            simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
        for (long index = 0; index < definition->powered_seats.count; index++)
            unit->unit.seat_power[index] = 0.0f;
        if (old_stun_ticks == 0 && definition->emp_disabled_effect.index != NONE)
        {
            long effect_storage;
            c_tag_index *effect = new (&effect_storage) c_tag_index(definition->emp_disabled_effect.index);
            effect_new_from_object(*effect, damage_owner_unknown(), 0, unit_index, 0.0f, 0.0f, NULL, NULL, _effect_deterministic);
        }
        object_wake(unit_index);
    }
}

// 0x321898 natural source
static __forceinline float game_tick_length();
static __forceinline s_object_header *units_control_datum_get(s_data_array *array, long index)
{
    long absolute_index = (unsigned short)index;
    s_object_header *data = (s_object_header *)array->data;
    return data + absolute_index;
}
static __forceinline unit_definition *units_control_definition_get(long definition_index)
{
    return (unit_definition *)((cache_file_tag_instance *)global_tag_instances)[(unsigned short)definition_index].definition;
}
static __forceinline unit_datum *units_control_get(long unit_index)
{
    return (unit_datum *)units_control_datum_get(object_header_data, unit_index)->datum;
}
static __forceinline long units_control_motor_animation_get_state(long unit_index)
{
    unit_datum *unit = units_control_get(unit_index);
    c_animation_manager *motor = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
    long state = NONE;
    if (motor->valid_goals())
        state = motor->get_state_name();
    return state;
}
static __forceinline bool units_control_player_input_enabled()
{
    return !players_globals->input_inhibited;
}
static __forceinline bool units_control_vehicle_auto_control(long vehicle_index)
{
    bool result = false;
    vehicle_datum *vehicle = (vehicle_datum *)units_control_get(vehicle_index);
    c_vehicle_auto_turret *auto_turret = vehicle->vehicle.type_component.get_auto_turret(vehicle_index);
    if (auto_turret)
        result = auto_turret->control(vehicle_index);
    return result;
}
static __forceinline bool units_control_driven_by_ai(long unit_index)
{
    unit_datum *unit = (unit_datum *)((s_object_header *)object_header_data->data)[(unsigned short)unit_index].datum;
    if (unit->unit.motion_control_unit_index != NONE)
        unit = (unit_datum *)((s_object_header *)object_header_data->data)[(unsigned short)unit->unit.motion_control_unit_index].datum;
    return unit->unit.actor_index != NONE;
}

// @address 0x3376c0 ?unit_update_control@@YA_NJ@Z
bool unit_update_control(long unit_index)
{
    bool result = false;
    unit_datum *unit = units_control_get(unit_index);
    unit_definition *definition = units_control_definition_get(unit->object.definition_index);
    bool driver_updated = false;
    bool gunner_updated = false;
    unit_update_predicted_controller(unit_index);
    if (unit->unit.m_unit_flags.test(_unit_running_blindly_bit)) {
        unit_running_blind(unit_index, &unit->unit.facing_vector);
        unit->unit.desired_aiming_vector = unit->unit.facing_vector;
        unit->unit.desired_looking_vector = unit->unit.desired_aiming_vector;
        simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
        unit->unit.throttle = *global_forward3d;
        unit->unit.control_flags = 0;
        result = true;
        driver_updated = true;
    } else if (unit->unit.m_unit_flags.test(_unit_actively_controlled_bit)) {
        result = true;
        driver_updated = true;
        gunner_updated = true;
    } else {
        real_vector3d forward;
        object_get_orientation(unit_index, &forward, 0);
        unit->unit.desired_looking_vector = forward;
        unit->unit.desired_aiming_vector = forward;
        unit->unit.facing_vector = forward;
        simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
        unit->unit.throttle = *global_zero_vector3d;
        unit->unit.control_flags = 0;
    }
#if !defined(_XBOX) || defined(__clang__)
    simulation_campaign_state_apply_pose(unit);
#endif
    if (!FLAG_TEST(definition->flags, _unit_simple_creature_bit)) {
        bool suppress_control = unit->unit.m_unit_flags.test(_unit_possessed_by_recording_bit);
        if (unit->unit.persistent_control_timer > 0) {
            unsigned long forced_flags = unit->unit.persistent_control_flags;
            unsigned long control_flags = unit->unit.control_flags;
            unit->unit.control_flags = forced_flags | control_flags;
            if (unit->unit.persistent_control_flags & FLAG(_unit_control_primary_weapon_primary_trigger_bit)) {
                long pulse_ticks = (long)((float)game_time_globals->tick_rate * 0.25f + 0.5f);
                if (unit->unit.persistent_control_timer % pulse_ticks == 0)
                    unit->unit.control_flags |= FLAG(_unit_control_primary_weapon_primary_trigger_bit);
                else
                    unit->unit.control_flags &= ~FLAG(_unit_control_primary_weapon_primary_trigger_bit);
                unit->unit.primary_trigger = 1.0f;
            } else {
                unit->unit.primary_trigger = 0.0f;
            }
            if (--unit->unit.persistent_control_timer == 0)
                unit->unit.persistent_control_flags = 0;
            result = true;
            gunner_updated = true;
        }
        if (!suppress_control) {
            bool auto_control = false;
            if ((unsigned char)unit->object.object_type == _object_type_vehicle)
                auto_control = units_control_vehicle_auto_control(unit_index);
            if (unit->unit.motion_control_unit_index != NONE && !FLAG_TEST(unit->object.damage_flags, _object_dead_bit) && !auto_control) {
                unit_datum *driver = units_control_get(unit->unit.motion_control_unit_index);
                long state = units_control_motor_animation_get_state(unit->unit.motion_control_unit_index);
                bool copy_control = true;
                if (mover_is_in_entering_state(unit->unit.motion_control_unit_index)) {
                    e_unit_animation_key_frame_status key_frame = unit_animation_get_key_frame_status(unit->unit.motion_control_unit_index, true);
                    if (driver->unit.player_index != NONE && units_control_player_input_enabled())
                        copy_control = key_frame != _unit_animation_key_frame_status_future;
                    else
                        copy_control = key_frame == _unit_animation_key_frame_status_past;
                } else if (state == _string_id_global__exit || state == _string_id_global__ejection || state == _string_id_global__exit_and_detach) {
                    e_unit_animation_key_frame_status key_frame = unit_animation_get_key_frame_status(unit->unit.motion_control_unit_index, true);
                    copy_control = key_frame == _unit_animation_key_frame_status_future;
                }
                if (copy_control) {
                    unit->unit.control_flags |= driver->unit.control_flags & 0x3ffff;
                    unit->unit.facing_vector = driver->unit.facing_vector;
                    unit->unit.throttle = driver->unit.throttle;
                }
                driver_updated = true;
            }
            if (unit->unit.weapon_control_unit_index != NONE && !FLAG_TEST(unit->object.damage_flags, _object_dead_bit) && !auto_control &&
                unit_animation_allows_gunner_control(unit_index))
            {
                bool copy_aiming;
                unit_datum *gunner = units_control_get(unit->unit.weapon_control_unit_index);
                long state = units_control_motor_animation_get_state(unit->unit.weapon_control_unit_index);
                bool entering = false;
                bool exiting = false;
                bool copy_control;
                if (mover_is_in_entering_state(unit->unit.weapon_control_unit_index)) {
                    e_unit_animation_key_frame_status key_frame = unit_animation_get_key_frame_status(unit->unit.weapon_control_unit_index, true);
                    entering = key_frame == _unit_animation_key_frame_status_future || key_frame == _unit_animation_key_frame_status_none;
                } else if (state == _string_id_global__exit || state == _string_id_global__ejection || state == _string_id_global__exit_and_detach) {
                    e_unit_animation_key_frame_status key_frame = unit_animation_get_key_frame_status(unit->unit.weapon_control_unit_index, true);
                    exiting = key_frame == _unit_animation_key_frame_status_past || key_frame == _unit_animation_key_frame_status_none;
                }
                if (gunner->unit.player_index != NONE && units_control_player_input_enabled()) {
                    copy_aiming = !exiting;
                    copy_control = !exiting && !entering;
                } else {
                    copy_aiming = !exiting && !entering;
                    copy_control = !exiting && !entering;
                }
                if (copy_aiming) {
                    unit->unit.desired_aiming_vector = gunner->unit.desired_aiming_vector;
                    unit->unit.desired_looking_vector = unit->unit.desired_aiming_vector;
                    simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
                }
                if (copy_control) {
                    unit->unit.control_flags |= gunner->unit.control_flags & 0xfffc0000;
                    unit->unit.control_flags |= gunner->unit.control_flags & FLAG(_unit_control_melee_attack_bit);
                    unit->unit.primary_trigger = gunner->unit.primary_trigger;
                }
                gunner_updated = true;
            }
            if (unit->unit.control_flags & 0xfffc0000) {
                unit->unit.weapon_control_last_active_time = game_time_get();
                result = true;
            }
            if (driver_updated || gunner_updated) {
                for (long child_index = unit->object.first_child_object_index; child_index != NONE;) {
                    s_object_header *header = object_header_get(child_index);
                    unit_datum *child = (unit_datum *)header->datum;
                    if (((1 << child->object.object_type) & _object_mask_unit) &&
                        ((driver_updated && child->unit.motion_control_unit_index == unit_index) ||
                         (gunner_updated && child->unit.weapon_control_unit_index == unit_index)))
                        header->flags |= FLAG(_object_header_awake_bit);
                    child_index = child->object.next_object_index;
                }
            }
        }
    }
    bool trick = (unsigned char)unit->object.object_type == _object_type_vehicle && vehicle_is_running_trick(unit_index);
    unsigned char boost = trick || (unit->unit.control_flags & FLAG(_unit_control_boost_bit)) != 0;
    if (FLAG_TEST(definition->flags, _unit_has_boost_bit) && (boost || unit->unit.boost_time > 0.0f)) {
        if (unit->unit.boost_dead_time == 0.0f) {
            float peak_time = definition->boost_rise_time + definition->boost_peak_time;
            if (!boost || (unit->unit.boost_time += game_tick_length()) >= peak_time) {
                float decay_time;
                float fraction;
                if (unit->unit.boost_time < peak_time) {
                    decay_time = unit->unit.boost_time < definition->boost_rise_time ?
                        definition->boost_fall_time * unit->unit.boost_time / definition->boost_rise_time : definition->boost_fall_time;
                    fraction = definition->boost_dead_time * (unit->unit.boost_time + decay_time) / (peak_time + definition->boost_fall_time);
                } else {
                    decay_time = definition->boost_fall_time;
                    fraction = definition->boost_dead_time;
                }
                if (units_control_driven_by_ai(unit_index))
                    fraction = 0.0001f;
                unit->unit.boost_time = decay_time + fraction;
                unit->unit.boost_dead_time = fraction;
            }
        } else {
            unit->unit.boost_time -= game_tick_length();
            if (unit->unit.boost_time <= 0.0f) {
                unit->unit.boost_time = 0.0f;
                unit->unit.boost_dead_time = 0.0f;
            }
        }
        result = true;
    }
    return result;
}

// 0x322150 natural source
// @address 0x337f78 ?unit_update_vision_mode@@YAXJ@Z
void unit_update_vision_mode(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    if ((unit->unit.player_index != NONE || unit->unit.actor_index != NONE) && game_globals->options.game_mode == _game_mode_campaign)
    {
        if (unit->unit.control_flags & FLAG(_unit_control_vision_mode_bit))
        {
            if (unit->unit.m_unit_flags.test(_unit_integrated_light_on_bit))
            {
                play_unit_sound(unit_index, 1);
                unit->unit.m_unit_flags.set(_unit_integrated_light_on_bit, false);
            }
            else
            {
                play_unit_sound(unit_index, 0);
                unit->unit.m_unit_flags.set(_unit_integrated_light_on_bit, true);
                unit->unit.integrated_light_battery = 4.0f;
            }
        }
        if (unit->unit.m_unit_flags.test(_unit_integrated_light_on_bit))
        {
            if (unit->unit.integrated_light_battery > 0.0f)
            {
                unit->unit.integrated_light_battery -= game_time_globals->tick_length;
                if (unit->unit.integrated_light_battery <= 0.0f)
                    unit->unit.integrated_light_battery = 0.0f;
            }
            if (unit->object.parent_object_index != NONE || (bool)(_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1) ||
                (lights_game_globals->can_use_flashlight == 0 && unit->unit.integrated_light_battery == 0.0f))
                unit->unit.m_unit_flags.set(_unit_integrated_light_on_bit, false);
            if (unit->unit.integrated_light_power != 1.0f)
            {
                unit->unit.integrated_light_power += 1.0f / (float)game_seconds_to_ticks_round(0.2f);
                if (unit->unit.integrated_light_power > 1.0f)
                    unit->unit.integrated_light_power = 1.0f;
            }
        }
        else if (unit->unit.integrated_light_power != 0.0f)
        {
            unit->unit.integrated_light_power -= 1.0f / (float)game_seconds_to_ticks_round(0.8f);
            if (unit->unit.integrated_light_power < 0.0f)
                unit->unit.integrated_light_power = 0.0f;
        }
    }
}

// 0x322f40 natural source
// @address 0x338d88 ?unit_update_seats@@YA_NJ@Z
bool unit_update_seats(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool success = true;
    bool changed = false;
    if (!FLAG_TEST(definition->flags, _unit_simple_creature_bit))
    {
        unit_update_predicted_vehicle(unit_index);
        unit_seat_acceleration_update(unit_index);
        if (unit->unit.m_unit_flags.test(_unit_acceleration_detach_unit_bit) && !game_simulation::game_is_predicted()
            && unit->object.parent_object_index != NONE &&
            unit->unit.parent_seat_index != NONE)
        {
            unit->unit.m_unit_flags.set(_unit_acceleration_detach_unit_bit, false);
            action_submit(unit_index, _action_vehicle_exit_immediate);
        }
        for (long index = 0; index < definition->powered_seats.count; index++)
        {
            s_seat_acceleration_entry *acceleration = (s_seat_acceleration_entry *)tag_block_get_element_with_size(
                &definition->powered_seats, index, sizeof(s_seat_acceleration_entry));
            bool active = false;
            switch (index)
            {
            case 0: active = unit->unit.motion_control_unit_index != NONE || FLAG_TEST(unit->unit.unit_flags, _unit_actively_controlled_bit); break;
            case 1: active = unit->unit.weapon_control_unit_index != NONE && unit->unit.weapon_control_unit_index != unit->unit.motion_control_unit_index; break;
            }
            if (FLAG_TEST(unit->object.damage_flags, _object_dead_bit))
                active = false;
            if (unit->unit.emp_timer > 0)
                active = false;
            if (active)
            {
                if (unit->unit.seat_power[index] != 1.0f)
                {
                    if (acceleration->seconds > 0.0f)
                        unit->unit.seat_power[index] += 1.0f / game_seconds_to_ticks_real(acceleration->seconds);
                    else
                        unit->unit.seat_power[index] = 1.0f;
                    if (unit->unit.seat_power[index] > 1.0f)
                        unit->unit.seat_power[index] = 1.0f;
                    changed = true;
                }
            }
            else if (unit->unit.seat_power[index] != 0.0f)
            {
                if (acceleration->seconds > 0.0f)
                    unit->unit.seat_power[index] -= 1.0f / game_seconds_to_ticks_real(acceleration->seconds);
                else
                    unit->unit.seat_power[index] = 0.0f;
                if (unit->unit.seat_power[index] < 0.0f)
                    unit->unit.seat_power[index] = 0.0f;
                changed = true;
            }
        }
    }
    return changed;
}

// 0x323f00 natural source
// @address 0x339d48 ?unit_test_seat_entrance_markers@@YA_NJJF@Z
bool unit_test_seat_entrance_markers(long unit_index, long parent_unit_index, short seat_index)
{
    bool found = false;
    unit_datum *target = unit_get(parent_unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, target->object.definition_index);
    unit_seat *seat = &definition->seats[seat_index];
    object_marker markers[4];
    long count = internal_object_get_markers_by_string_id(parent_unit_index, seat->entry_marker, markers, 4, false);
    for (long index = 0; !found && index < count; index++)
    {
        if (unit_can_use_seat_entry_marker(unit_index, parent_unit_index, seat_index, &markers[index].matrix.position,
            &markers[index].matrix.forward))
            found = true;
    }
    return found;
}

// 0x3244b8 natural source

bool unit_has_seat_animation(long unit_index, long vehicle_index, short seat_index)
{
    unit_datum *parent = unit_get(vehicle_index);
    unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
    bool result = false;
    if (seat_index >= 0 && seat_index < definition->seats.count()) {
        if ((unsigned char)unit_get(unit_index)->object.object_type == _object_type_vehicle)
            result = true;
        else if (motor_animation_test_mode(unit_index, definition->seats[seat_index].label))
            result = true;
    }
    return result;
}

// 0x324a88 natural source
// @address 0x33a8d8 ?unit_rotate_zoom_level@@YAFJF@Z
short unit_rotate_zoom_level(long unit_index, short zoom_level)
{
    unit_datum *unit = unit_get(unit_index);
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index);
    bool weapon_flag = false;
    short result = NONE;
    if (weapon_index != NONE)
    {
        weapon_definition *definition = (weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index);
        weapon_flag = FLAG_TEST(definition->flags, _weapon_forces_no_binoculars_bit);
    }
    else
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
        {
            unit_datum *parent = unit_get(unit->object.parent_object_index);
            unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
            if (FLAG_TEST(seat->flags, _unit_seat_is_gunner_bit))
                {
                long parent_index = unit_get(unit_index)->object.parent_object_index;
                weapon_index = unit_inventory_try_get_weapon(parent_index, unit_get(parent_index)->unit.current_weapon_index);
            }
        }
    }
    if (weapon_index != NONE && weapon_is_zoomable(weapon_index))
        result = weapon_rotate_zoom_level(weapon_index, zoom_level);
    else if (!weapon_flag)
    {
        s_game_globals_player_information *information = (s_game_globals_player_information *)tag_block_get_element_with_size(
            &((s_game_globals *)global_game_globals)->player_information, 0, sizeof(s_game_globals_player_information));
        if (information->binoculars_zoom_level_count > 0 && zoom_level + 1 < information->binoculars_zoom_level_count)
            result = (short)(zoom_level + 1);
    }
    return result;
}

// 0x324f70 natural source
unit_seat *unit_get_current_seat(long unit_index)
{
    unit_seat *result = 0;
    unit_datum *unit = unit_get(unit_index);
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE) {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        if (((1 << parent->object.object_type) & _object_mask_unit) != 0) {
            unit_datum *parent_unit = parent;
            unit_definition *definition = (unit_definition *)tag_get(0, parent_unit->object.definition_index);
            result = &definition->seats[unit->unit.parent_seat_index];
        }
    }
    return result;
}
static __forceinline unit_seat *units_seat_element_get(unit_definition *definition, short seat_index)
{
    return (unit_seat *)((char *)definition->seats.begin() + seat_index * sizeof(unit_seat));
}

// 0x325000 natural source
// @address 0x33ae50 ?unit_can_use_seat_entry_marker@@YA_NJJFPBTreal_point3d@@PBTreal_vector3d@@@Z
bool unit_can_use_seat_entry_marker(long unit_index, long parent_unit_index, short seat_index, const real_point3d *entry_marker_position,
    const real_vector3d *entry_marker_forward)
{
    bool result = false;
    unit_datum *unit = unit_get(unit_index);
    unit_datum *target = unit_get(parent_unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, target->object.definition_index);
    unit_seat *seat = &definition->seats[seat_index];
    union { real_vector3d direction; real_vector3d unit_velocity; } scratch;
    real_point3d camera;
    unit_get_camera_position(unit_index, &camera);
    vector_from_points3d(&camera, entry_marker_position, &scratch.direction);
    float distance = normalize3d(&scratch.direction);
    if (distance < seat->entry_radius)
    {
        float unit_angle = angle_between_normals3d(&unit->unit.aiming_vector, &scratch.direction);
        float marker_angle = 3.1415927f - angle_between_normals3d(entry_marker_forward, &scratch.direction);
        if (unit_angle <= seat->entry_marker_facing_angle && marker_angle <= seat->entry_marker_cone_angle)
        {
            object_get_velocities(unit_index, &scratch.unit_velocity, 0);
            real_vector3d target_velocity;
            object_get_velocities(parent_unit_index, &target_velocity, 0);
            real_vector3d relative_velocity;
            subtract_vectors3d(&scratch.unit_velocity, &target_velocity, &relative_velocity);
            float speed = magnitude3d(&relative_velocity);
            if (speed <= seat->entry_maximum_relative_velocity)
                result = true;
        }
    }
    return result;
}

// 0x325178 natural source
bool unit_seat_is_being_boarded(long unit_index, short destination_seat_index)
{
    bool result = false;
    unit_definition *definition = (unit_definition *)tag_get(0, unit_get(unit_index)->object.definition_index);
    c_multi_unit_passenger_iterator iterator;
    iterator.begin(unit_index);
    while (iterator.next() && !result)
    {
        if (iterator.m_passenger_parent_unit_index == unit_index && iterator.m_passenger_seat_index != NONE)
        {
            unit_seat *seat = units_seat_element_get(definition, iterator.m_passenger_seat_index);
            if (FLAG_TEST(seat->flags, _unit_seat_boarding_bit) && (short)seat->boarding_seat == destination_seat_index)
                result = true;
        }
    }
    return result;
}

// 0x325780 natural source
// match: 0x33b6e8: restrict on the output formal keeps the output writes in place.
__declspec(noalias) void unit_check_ping_thresholds(long unit_index, float shield_damage, float body_damage, long *__restrict ping_type)
{
    unit_datum *unit = unit_get(unit_index);
    bool done = false;
    *ping_type = _unit_ping_none;
    if (unit->unit.actor_index != NONE) {
        actor_datum *actor = datum_get<actor_datum>(actor_data, unit->unit.actor_index);
        character_vitality_properties *thresholds = character_definition_vitality_properties_get(actor->character_index);
        if (thresholds) {
            done = true;
            if (shield_damage > thresholds->hard_ping_with_shields_threshold || body_damage > thresholds->hard_ping_no_shields_threshold)
                *ping_type = _unit_ping_hard;
            else if (shield_damage > thresholds->soft_ping_with_shields_threshold || body_damage > thresholds->soft_ping_no_shields_threshold)
                *ping_type = _unit_ping_soft;
        }
    }
    if (!done) {
        unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
        if (body_damage > definition->hard_ping_threshold)
            *ping_type = _unit_ping_hard;
        else if (body_damage > definition->soft_ping_threshold || shield_damage > definition->soft_ping_threshold)
            *ping_type = _unit_ping_soft;
    }
}


// 0x325898 natural source
long unit_compute_ping_type(long unit_index, bool died, bool died_flying, bool died_airborne, bool ignore_hard_pings, bool force_hard_pings, bool ignore_hard_death, float shield_damage, float body_damage)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool success = true;
    long result = _unit_ping_none;
    if (died)
    {
        if (died_flying)
            result = _unit_ping_death_flying;
        else if (died_airborne)
            result = _unit_ping_death_airborne;
        else if (!ignore_hard_death && definition->hard_death_threshold > 0.0f && unit->object.current_body_damage + body_damage > definition->hard_death_threshold)
            result = _unit_ping_death_hard;
        else
            result = _unit_ping_death_soft;
    }
    else if (!FLAG_TEST(unit->object.damage_flags, _object_dead_bit))
    {
        unit_check_ping_thresholds(unit_index, shield_damage, body_damage, &result);
        if (force_hard_pings)
            result = _unit_ping_hard;
        else if (ignore_hard_pings)
            result = result > _unit_ping_soft ? _unit_ping_soft : result;
        if (FLAG_TEST(unit->unit.unit_flags, _unit_ignore_hard_pings_bit) || unit->unit.player_index != NONE)
            result = result > _unit_ping_soft ? _unit_ping_soft : result;
    }
    return result;
}

// 0x3259f0 natural source
void unit_handle_weapon_state_change(long unit_index, long weapon_index, long new_weapon_state)
{
    if (new_weapon_state == _weapon_state_idle)
        return;

    e_action action = _action_none;
    unit_datum *unit = unit_get(unit_index);
    bool current_match = (unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index) - weapon_index == 0);
    bool desired_match = (unit_inventory_try_get_weapon(unit_index, unit->unit.desired_weapon_index) - weapon_index == 0);
    if (current_match) {
        switch (new_weapon_state - 1) {
        case 2: action = _action_primary_weapon_primary_chamber; break;
        case 3: action = _action_primary_weapon_secondary_chamber; break;
        case 0: action = _action_primary_weapon_primary_recoil; break;
        case 1: action = _action_primary_weapon_secondary_recoil; break;
        case 6: action = _action_primary_weapon_primary_charged; break;
        case 7: action = _action_primary_weapon_secondary_charged; break;
        default: return;
        }
    } else {
        if (!desired_match)
            return;
        switch (new_weapon_state - 1) {
        case 2: action = _action_secondary_weapon_primary_chamber; break;
        case 3: action = _action_secondary_weapon_secondary_chamber; break;
        case 0: action = _action_secondary_weapon_primary_recoil; break;
        case 1: action = _action_secondary_weapon_secondary_recoil; break;
        case 6: action = _action_secondary_weapon_primary_charged; break;
        case 7: action = _action_secondary_weapon_secondary_charged; break;
        default: return;
        }
    }
    action_submit(unit_index, action);
    unit_datum *target = unit_get(unit_index);
    if (target->unit.weapon_control_unit_index != NONE) {
        action_submit(target->unit.weapon_control_unit_index, action);
    }
}

// 0x3269b8 natural source


static __forceinline bool unit_damage_flag_test(unsigned long flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}
void unit_record_damage(long unit_index, float damage, short damage_category, bool died, long damage_owner_player_index, e_game_team damage_owner_team_index,
    long damage_owner_object_index, unsigned char damage_reporting_info)
{
    unit_datum *unit = unit_get(unit_index);
    bool found = false;
    unsigned long time = game_time_get();
    for (long i = 0; i < 4; i++) {
        unit_attacker *record = &unit->unit.attackers[i];
        if ((damage_owner_player_index != NONE && record->damage_owner_player_index == damage_owner_player_index) ||
            (damage_owner_object_index != NONE && record->damage_owner_object_index == damage_owner_object_index)) {
            float damage_amount = damage;
            record->damage_inflicted = damage_amount + record->damage_inflicted;
            record->game_time_stamp = time;
            unit->unit.attacker_damage_reporting_infos[i] = damage_reporting_info;
            found = true;
        }
    }
    if (!found) {
        short record_index = NONE;
        for (long i = 0; i < 4; i++) {
            if (unit->unit.attackers[i].game_time_stamp == NONE) {
                record_index = (short)i;
                break;
            }
        }
        if (record_index == NONE) {
            short maximum_damage_index = 0;
            for (long i = 1; i < 4; i++) {
                if (unit->unit.attackers[i].damage_inflicted > unit->unit.attackers[maximum_damage_index].damage_inflicted)
                    maximum_damage_index = (short)i;
            }
            record_index = NONE;
            for (long i = 0; i < 4; i++) {
                if (i != maximum_damage_index && (record_index == NONE ||
                    (unsigned long)unit->unit.attackers[i].game_time_stamp < (unsigned long)unit->unit.attackers[record_index].game_time_stamp))
                    record_index = (short)i;
            }
        }
        unit->unit.attackers[record_index].damage_owner_object_index = damage_owner_object_index;
        unit->unit.attackers[record_index].damage_owner_player_index = damage_owner_player_index;
        unit->unit.attackers[record_index].damage_inflicted = damage;
        unit->unit.attackers[record_index].game_time_stamp = time;
        unit->unit.attacker_damage_reporting_infos[record_index] = damage_reporting_info;
    }
    if (!died || damage_owner_team_index == _game_team_none)
        return;
    const e_game_team victim_team = unit->unit.team_index;
    if (game_team_is_enemy(victim_team, damage_owner_team_index)) {
        unit_datum *attacker = 0;
        long attacker_index = NONE;
        if (damage_owner_player_index != NONE) {
            player_datum *player = (player_datum *)unit_damage_datum_try_and_get(player_data, damage_owner_player_index);
            if (player && player->unit_index != NONE) {
                attacker = unit_get(player->unit_index);
                attacker_index = player->unit_index;
            }
        }
        if (!attacker) {
            attacker_index = damage_owner_object_index;
            attacker = unit_damage_try_get(damage_owner_object_index, _object_mask_unit);
        }
        if (attacker) {
            long seat_unit_index = damage_category == _damage_category_vehicle ? attacker->unit.motion_control_unit_index : attacker->unit.weapon_control_unit_index;
            if (seat_unit_index != NONE) {
                attacker_index = seat_unit_index;
                attacker = unit_get(seat_unit_index);
            }
            if (!unit_damage_flag_test(attacker->object.damage_flags, _object_dead_bit)) {
                long now = game_time_get();
                if (attacker->unit.killing_spree_last_time == NONE || game_ticks_to_seconds((float)(now - attacker->unit.killing_spree_last_time)) > 4.0f)
                    attacker->unit.killing_spree_count = 0;
                attacker->unit.killing_spree_count++;
                attacker->unit.killing_spree_last_time = now;
                if (unit_damage_ai_handle_killing_spree(attacker_index, attacker->unit.killing_spree_count))
                    attacker->unit.killing_spree_count = 0;
            }
        }
    }
}

// @address 0x33d0a8 unit_get_aim_assist_dash_target
extern "C" long unit_get_aim_assist_dash_target(long unit_index)
{
    long result = NONE;
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.aim_assist_data.primary_autoaim_level >= 1.0f)
    {
        long object_index = unit->unit.aim_assist_data.object_index;
        if (object_try_and_get_unsafe_and_verify_type(object_index, _object_mask_unit) != NULL)
            result = object_index;
    }
    return result;
}

// 0x327610 natural source
// @address 0x33d460 ?any_unit_is_dangerous@@YA_NPAJ@Z
bool any_unit_is_dangerous(long *dangerous_object_index)
{
    c_object_iterator<unit_datum> iterator;
    iterator.begin(_object_mask_unit, FLAG(_object_header_active_bit));
    while (iterator.next())
    {
        long index = iterator.get_index();
        unit_datum *unit = iterator.get_datum();
        if (!FLAG_TEST(unit->object.object_flags, _object_outside_of_map_bit) && !FLAG_TEST(unit->object.object_flags, _object_in_limbo_bit))
        {
            if (action_executing(index, _action_grenade) || action_executing(index, _action_equipment) || action_executing(index, _action_melee_ai) ||
                action_executing(index, _action_melee_player))
            {
                *dangerous_object_index = iterator.get_index();
                return true;
            }
        }
    }
    return false;
}

bool unit_is_dying(long unit_index)
{
    long state = motor_animation_get_state(unit_index);
    return state == _string_id_global__airborne_dead || state == _string_id_global__landing_dead;
}

// The index of the first element of the object's definition with flag bit 2 set, or -1. The bit is a
// and the result a variable preset to -1.
short unit_get_driver_seat(long unit_index)
{
  unit_datum *object = (unit_datum *)object_header_get(unit_index)->datum;
  unit_definition *definition = (unit_definition *)tag_get(0, object->object.definition_index);
  short result = -1;
  for (short i = 0; i < definition->seats.count(); i++) {
    bool set = ((definition->seats[i].flags >> _unit_seat_is_driver_bit) & 1);
    if (set) {
      result = i;
      break;
    }
  }
  return result;
}

// 0x327bb0 natural source
// @address 0x33da00 ?unit_update_driver_and_gunner@@YAXJ@Z
void unit_update_driver_and_gunner(long parent_object_index)
{
    unit_datum *unit = unit_get(parent_object_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool success = true;
    long old_driver = unit->unit.motion_control_unit_index;
    unit->unit.motion_control_unit_index = NONE;
    unit->unit.weapon_control_unit_index = NONE;
    if ((bool)(_rotl(definition->flags, 32 - _unit_turret_receives_parent_gunner_bit) & 1) && unit->object.parent_object_index != NONE && unit->unit.actor_index == NONE &&
        ((1 << object_get_type(unit->object.parent_object_index)) & _object_mask_unit) != 0 &&
        !units_object_is_being_deleted(unit->object.parent_object_index))
        unit->unit.weapon_control_unit_index = unit->object.parent_object_index;
    for (long pass = 0; pass < 2; pass++)
    {
        long child_index = unit->object.first_child_object_index;
        while (child_index != NONE)
        {
            unit_datum *object = unit_get(child_index);
            if (!units_object_is_being_deleted(child_index) && ((1 << object->object.object_type) & _object_mask_unit) != 0)
            {
                unit_datum *child = object;
                if (child->unit.parent_seat_index != NONE)
                {
                    unit_seat *seat = &definition->seats[child->unit.parent_seat_index];
                    bool boarding = (bool)(_rotl(seat->flags, 32 - _unit_seat_boarding_bit) & 1);
                    if (!boarding || (bool)(_rotl(seat->flags, 32 - _unit_seat_boarding_enter_seat_bit) & 1))
                    {
                        bool driver = (bool)(_rotl(seat->flags, 32 - _unit_seat_is_driver_bit) & 1);
                        bool gunner = (bool)(_rotl(seat->flags, 32 - _unit_seat_is_gunner_bit) & 1);
                        if ((bool)(_rotl(seat->flags, 32 - _unit_seat_is_player_only_gunner_bit) & 1) && child->unit.player_index != NONE)
                            gunner = true;
                        bool active;
                        if (pass == 0)
                            active = !boarding && !action_executing(child_index, _action_vehicle_ejection);
                        else
                            active = boarding && action_executing(child_index, _action_vehicle_board);
                        if (boarding && (short)seat->boarding_seat != NONE)
                        {
                            unit_seat *boarded_seat = &definition->seats[(short)seat->boarding_seat];
                            if ((bool)(_rotl(boarded_seat->flags, 32 - _unit_seat_is_driver_bit) & 1))
                                driver = true;
                            if ((bool)(_rotl(boarded_seat->flags, 32 - _unit_seat_is_gunner_bit) & 1))
                                gunner = true;
                        }
                        if (active)
                        {
                            if (driver && !(bool)(_rotl(unit->unit.unit_flags, 32 - _unit_actively_controlled_bit) & 1) && unit->unit.motion_control_unit_index == NONE)
                            {
                                unit->unit.motion_control_unit_index = child_index;
                                if (gunner && unit->unit.weapon_control_unit_index == NONE)
                                    unit->unit.weapon_control_unit_index = child_index;
                            }
                            else if (gunner && (unit->unit.weapon_control_unit_index == NONE
                                || unit->unit.weapon_control_unit_index == unit->unit.motion_control_unit_index))
                                unit->unit.weapon_control_unit_index = child_index;
                        }
                    }
                }
                else
                {
                    unit_definition *child_definition = (unit_definition *)tag_get(0, child->object.definition_index);
                    if ((bool)(_rotl(child_definition->flags, 32 - _unit_turret_controls_parent_gunner_bit) & 1) &&
                        (unit->unit.weapon_control_unit_index == NONE || unit->unit.weapon_control_unit_index == unit->unit.motion_control_unit_index))
                        unit->unit.weapon_control_unit_index = child_index;
                }
                unit_update_driver_and_gunner(child_index);
            }
            child_index = object->object.next_object_index;
        }
    }
    if (old_driver != unit->unit.motion_control_unit_index)
        ::ai_handle_driver_change(parent_object_index);
}

// 0x328108 natural source
// @address 0x33df58 ?unit_add_equipment_to_inventory@@YAXJJ@Z
static __forceinline void units_player_notify_equipment_pickup(long player_index)
{
    long user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (user_index != NONE)
        ((s_player_training_user *)player_training_globals)[user_index].recent_equipment_pickup_timer = (signed char)game_time_globals->tick_rate;
}
void unit_add_equipment_to_inventory(long unit_index, long equipment_index)
{
    unit_datum *unit = unit_get(unit_index);
    object_datum *equipment = object_get(equipment_index);
    if (unit->unit.player_index != NONE)
        units_player_notify_equipment_pickup(unit->unit.player_index);
    bool connected = FLAG_TEST(equipment->physics_flags, _object_connected_to_physics_bit);
    if (connected)
        object_disconnect_from_physics(equipment_index);
    if (equipment->parent_object_index != NONE)
        object_detach(equipment_index);
    ::item_in_unit_inventory(equipment_index, unit_index);
    ::item_hide_inventory(equipment_index);
    unit->unit.equipment_object_index = equipment_index;
    unit->unit.equipment_pickup_time = game_time_globals->time;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_equipment_bit));
    if (unit->unit.player_index != NONE)
        equipment_definition_handle_pickup(unit->unit.player_index, unit_get(equipment_index)->object.definition_index);
}

// 0x329148 natural source
bool unit_has_weapon_definition_index(long unit_index, long weapon_definition_index)
{
    unit_datum *unit = unit_get(unit_index);
    bool result = false;
    for (long i = 0; i < 4; i++) {
        long weapon_index = unit->unit.weapon_object_indices[i];
        if (weapon_index != NONE && unit_get(weapon_index)->object.definition_index == weapon_definition_index) {
            result = true;
            break;
        }
    }
    return result;
}

bool unit_test_pickup_with_mode(long unit_index, struct unit_weapon_pickup_result const *pickup_result,
    enum e_weapon_addition_method _sym_p2, short *motor_resource_mask)
{
    short mask = 0;
    bool result = false;
    switch (((long)_sym_p2)) {
    case _unit_add_weapon_normally:
    case _unit_add_weapon_silently:
        result = pickup_result->can_pick_up[0] && unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index) == NONE;
        mask = 4;
        break;
    case _unit_add_weapon_as_primary_weapon:
        result = pickup_result->can_pick_up[0];
        mask = 4;
        break;
    case _unit_add_weapon_swap_for_primary_weapon:
        result = pickup_result->can_swap_for_current[0];
        mask = 4;
        break;
    case _unit_add_weapon_as_secondary_weapon:
        result = pickup_result->can_pick_up[1];
        mask = 8;
        break;
    case _unit_add_weapon_swap_for_secondary_weapon:
        result = pickup_result->can_swap_for_current[1];
        mask = 8;
        break;
    }
    *motor_resource_mask = mask;
    return result;
}

// @address 0x33f980 unit_seat_acceleration_clear
extern "C" void unit_seat_acceleration_clear(long unit_index, const real_point3d *position)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.seat_acceleration_memory[0] = *position;
    unit->unit.seat_acceleration_memory[1] = *position;
    unit->unit.seat_acceleration_memory[2] = *position;
    unit->unit.seat_acceleration_memory[3] = *position;
    unit->unit.seat_acceleration_memory[4] = *position;
    unit->unit.seat_acceleration_memory[5] = *position;
}



void unit_get_all_seats_internal(long object_index, unit_seat_source *seat_array, short *count, short max_number_of_seats, unsigned char allow_dead_vehicles)
{
    s_object_header *header = object_header_get(object_index);
    unit_datum *object = (unit_datum *)header->datum;
    if (*count >= max_number_of_seats)
        return;
    if (((1 << header->object_type) & _object_mask_unit) != 0) {
        if (allow_dead_vehicles != 0 || (unsigned char)((object->object.damage_flags >> _object_dead_bit) & 1) == 0) {
            int index = 0;
            unit_definition *definition =
                (unit_definition *)tag_get(0, object->object.definition_index);
            if (definition->seats.count() > 0) {
                for (; index < definition->seats.count(); index++) {
                    if (*count >= max_number_of_seats)
                        break;
                    seat_array[*count].seat_index = index;
                    seat_array[*count].unit_index = object_index;
                    seat_array[*count].seat = &definition->seats[index];
                    (*count)++;
                }
            }
        }
    }
    if (*count >= max_number_of_seats)
        return;
    int child = object->object.first_child_object_index;
    if (child == -1)
        return;
    do {
        unit_datum *child_object = (unit_datum *)object_header_get(child)->datum;
        if (((1 << child_object->object.object_type) & _object_mask_unit) != 0 && (unsigned char)((child_object->object.object_flags >> _object_created_with_parent_bit) & 1) != 0)
            ::unit_get_all_seats_internal(child, seat_array, count, max_number_of_seats, allow_dead_vehicles);
        child = child_object->object.next_object_index;
    } while (child != -1);
}
// @address 0x340508 ?unit_inventory_cycle_weapon_set_identifier@@YAXJ@Z
void unit_inventory_cycle_weapon_set_identifier(long unit_index)
{
    bool skip = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        skip = true;
    if (skip)
        return;
    unit_datum *object = (unit_datum *)object_header_get(unit_index)->datum;
    short next = (object->unit.weapon_set_identifier + 1) & 15;
    if ((unsigned short)next == 0xffff)
        next = 0;
    object->unit.weapon_set_identifier = next;
    object->unit.desired_weapon_set_identifier = next;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_weapon_bit));
}

// 0x32a7f8 natural source
// @address 0x340650 ?unit_drop_grenades@@YAXJ@Z
static __forceinline void units_add_item_to_inventory(long unit_index, long item_index)
{
    ::item_in_unit_inventory(item_index, unit_index);
    ::item_hide_inventory(item_index);
}
void unit_drop_grenades(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    for (long grenade_index = 0; grenade_index < 4; grenade_index++)
    {
        s_game_globals_grenade *definition = ((s_game_globals *)global_game_globals)->grenades.count()
            ? &((s_game_globals *)global_game_globals)->grenades[grenade_index]
            : 0;
        if (definition)
        {
            while (unit->unit.grenade_counts[grenade_index] > 0)
            {
                if (!game_is_predicted())
                {
                    object_placement_data placement;
                    object_placement_data_new(&placement, definition->item.index, unit_index, 0);
                    long item_index = ::object_new(&placement);
                    if (item_index != NONE)
                    {
                        units_add_item_to_inventory(unit_index, item_index);
                        unit_drop_item(unit_index, item_index, _unit_drop_type_default);
                    }
                }
                unit->unit.grenade_counts[grenade_index]--;
            }
        }
    }
}

// 0x327e80 natural source
// @address 0x33dcd0 ?unit_add_initial_weapons@@YAXJ@Z
void unit_add_initial_weapons(long unit_index)
{
    unit_definition *definition = (unit_definition *)tag_get(0, unit_get(unit_index)->object.definition_index);
    for (long i = 0; i < definition->initial_weapons.count; i++)
    {
        s_tag_reference *reference = &((s_tag_reference *)definition->initial_weapons.address)[i];
        if (reference->index == NONE)
            continue;
        object_placement_data placement;
        object_placement_data_new(&placement, reference->index, unit_index, 0);
        long object_index = object_new(&placement);
        if (object_index != NONE
            && ((game_globals->options.game_mode == _game_mode_multiplayer
                    && unit_has_weapon_definition_index(unit_index, unit_get(object_index)->object.definition_index))
                || !unit_add_weapon_to_inventory(unit_index, object_index, _unit_add_weapon_silently)))
        {
            object_delete(object_index);
        }
    }
}

// 0x32a908 natural source
void unit_handle_deleted_player(long unit_index, long deleted_player_index)
{
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.predicted_player_index == deleted_player_index)
        unit->unit.predicted_player_index = NONE;
}

static __forceinline s_global_material_definition *units_melee_get_material(c_global_material_type material)
{
    s_global_material_definition *result = 0;
    if (material.m_index != NONE && material.m_index >= 0 && material.m_index < ((s_game_globals *)global_game_globals)->material_count)
        result = &((s_global_material_definition *)((s_game_globals *)global_game_globals)->global_materials.address)[material.m_index];
    return result;
}

// @address 0x340798 unit_melee_effects
extern "C" void unit_melee_effects(long unit_index, long damage_definition_index, long collision_object_index,
    e_sweetener_size sweetener_size, c_global_material_type global_material_type, const real_vector3d *melee_aiming_vector,
    const real_point3d *melee_collision_point, const real_vector3d *melee_collision_normal)
{
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    bool sound_played = false;
    long effects[7];
    if (weapon_index != NONE)
    {
        weapon_datum *weapon = (weapon_datum *)unit_get(weapon_index);
        struct weapon_definition *weapon_definition = (struct weapon_definition *)tag_get(0, weapon->definition_index);
        long material_effects = weapon_definition->item.object.material_effects.index;
        if (weapon_is_melee_only(weapon_index) && weapon_definition->aged_material_effects != NONE && !(weapon->age < 1.0f))
            material_effects = weapon_definition->aged_material_effects;
        if (material_effects != NONE)
        {
            long root_index = weapon_index;
            long parent_index;
            do
            {
                parent_index = root_index;
                root_index = unit_get(root_index)->object.parent_object_index;
            } while (root_index != NONE);
            unit_datum *root = unit_get(parent_index);
            material_effect_find_effects(false, melee_collision_point, material_effects, k_global_material_type_invalid, global_material_type, true,
                _material_effect_melee_impact, sweetener_size, effects);
            material_effect_create_effects(effects, melee_collision_point, melee_aiming_vector, melee_collision_normal, &root->object.location, 0);
            if (weapon_is_melee_only(weapon_index))
                sound_played = material_effect_create_sounds(
                    effects, melee_collision_point, melee_aiming_vector, melee_collision_normal, (const long *)&root->object.location, unit_index, 1.0f);
        }
    }
    if (!sound_played)
    {
        long sound_index = units_melee_get_material(global_material_type)->sound_sweetener_melee[sweetener_size].index;
        if (collision_object_index != NONE)
        {
            _object_definition *target_definition = (_object_definition *)tag_get(0, unit_get(collision_object_index)->object.definition_index);
            if (target_definition->melee_sound_reference.index != NONE)
                sound_index = target_definition->melee_sound_reference.index;
        }
        if (sound_index != NONE)
            object_impulse_sound_new(unit_index, sound_index, NONE, global_origin3d, global_forward3d, 1.0f);
        if (damage_definition_index != NONE)
        {
            s_damage_effect_definition *definition = (s_damage_effect_definition *)tag_get(0, damage_definition_index);
            if (definition->sound.index != NONE)
                object_impulse_sound_new(unit_index, definition->sound.index, NONE, global_origin3d, global_forward3d, 1.0f);
        }
    }
}

// 0x32b010 natural source
// @address 0x340e68 unit_determine_melee_damage
// match: 0x340e68: pointer __restrict qualifier prevents alias reload
extern "C" void unit_determine_melee_damage(long unit_index, long unit_action, long *__restrict damage_definition_index, long *__restrict damage_response_definition_index, long *__restrict clang_damage_definition_index,
    // match: 0x340e68: output pointers do not alias.
    long *__restrict clang_damage_response_definition_index)
{
    long parent_index = NONE;
    s_melee_damage_effects *first;
    s_melee_damage_effects *second;
    unit_datum *object = (unit_datum *)object_get(unit_index);
    signed char weapon_slot = object->unit.current_weapon_index;
    unit_definition *definition = (unit_definition *)tag_get(0, object->object.definition_index);
    if (weapon_slot != NONE)
        parent_index = object->unit.weapon_object_indices[weapon_slot];
    *damage_definition_index = NONE;
    *damage_response_definition_index = NONE;
    *clang_damage_definition_index = NONE;
    *clang_damage_response_definition_index = NONE;
    if (parent_index != NONE)
    {
        first = 0;
        second = 0;
        weapon_datum *parent = (weapon_datum *)object_get(parent_index);
        struct weapon_definition *parent_definition = (struct weapon_definition *)tag_get(0, parent->definition_index);
        bool full = FLAG_TEST(parent_definition->flags, _weapon_use_empty_melee_when_empty) && parent->age >= real_constant_pool_one();
        if (full)
        {
            first = &parent_definition->melee_damage_parameters[4];
        }
        else
        {
            switch (unit_action)
            {
            case _string_id_global__melee_2ndhit:
                first = &parent_definition->melee_damage_parameters[1];
                break;
            case _string_id_global__melee_3rdhit:
                first = &parent_definition->melee_damage_parameters[2];
                break;
            case _string_id_global__melee_lunge:
            case _string_id_global__melee_lunge_airborne:
            case _string_id_global__melee_lunge_unaimed:
                first = &parent_definition->melee_damage_parameters[3];
                break;
            case _string_id_global__melee:
            case _string_id_global__melee_1sthit:
            case _string_id_global__melee_strike_1:
            case _string_id_global__melee_strike_2:
            case _string_id_global__melee_strike_3:
            case _string_id_global__melee_strike_4:
                first = &parent_definition->melee_damage_parameters[0];
                break;
            }
            second = &parent_definition->melee_damage_parameters[5];
        }
        if (first)
        {
            *damage_definition_index = first->damage_effect.index;
            *damage_response_definition_index = first->response_effect.index;
        }
        if (second)
        {
            *clang_damage_definition_index = second->damage_effect.index;
            *clang_damage_response_definition_index = second->response_effect.index;
        }
        if (*damage_definition_index == NONE)
            *damage_definition_index = parent_definition->melee_attack_damage;
        if (*damage_response_definition_index == NONE)
            *damage_response_definition_index = parent_definition->melee_attack_response;
        if (*damage_definition_index == NONE)
            *damage_definition_index = definition->melee_damage.index;
    }
}

// @address 0x341298 unit_set_melee_attack_resolved
extern "C" void unit_set_melee_attack_resolved(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    s_action_state *action = (s_action_state *)((char *)unit + unit->unit.action_offset);
    if (action_executing(unit_index, _action_melee_player))
        action->player_melee_resolved = 1;
    action->last_player_melee_resolved_time = game_time_get();
}

// 0x32b890 natural source
static __forceinline signed char units_char_max(signed char a, signed char b)
{
    return a > b ? a : b;
}
// @address 0x341308 unit_set_player_melee_suppression
extern "C" void unit_set_player_melee_suppression(long unit_index, long value)
{
    long player_index = unit_get(unit_index)->unit.player_index;
    if (player_index == NONE)
        return;
    player_datum *player = (player_datum *)(player_data->data + (player_index & 0xffff) * sizeof(player_datum));
    if (value > 127)
        value = 127;
    player->melee_suppression_timer = units_char_max(player->melee_suppression_timer, (signed char)value);
}

// 0x32d1d8 natural source
// @address 0x342c50 ?unit_show_weapon_from_inventory@@YAXJJW4e_unit_hand@@@Z
void unit_show_weapon_from_inventory(long weapon_index, long unit_index, e_unit_hand hand)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    item_datum *weapon = (item_datum *)object_get(weapon_index);
    struct weapon_definition *weapon_definition = (struct weapon_definition *)tag_get(0, weapon->object.definition_index);
    long parent_marker;
    if (hand == _unit_hand_primary)
        parent_marker = definition->hand_nodes[0];
    else
        parent_marker = definition->hand_nodes[1];
    long child_marker = definition->preferred_gun_node;
    object_marker marker;
    if (child_marker == NONE || child_marker == 0 || internal_object_get_markers_by_string_id(weapon_index, child_marker, &marker, 1, true) == 0)
        child_marker = weapon_definition->weapon_handle_node;
    if (weapon->inventory_state == _item_inventory_state_stowed)
    {
        ::item_unstow_inventory(weapon_index, unit_index, parent_marker, child_marker);
        return;
    }
    ::item_show_inventory_unattached(weapon_index, unit_index);
    ((item_datum *)object_get(weapon_index))->inventory_state = _item_inventory_state_readied;
    object_attach_to_marker(unit_index, parent_marker, weapon_index, child_marker);
    if (FLAG_TEST(((unit_definition *)tag_get(0, unit_get(unit_index)->object.definition_index))->flags, _unit_does_not_show_readied_weapon_bit))
        ::object_set_hidden(weapon_index, true);
}

// 0x32d330 natural source
void unit_detach_simulation_entity(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.predicted_vehicle_index = NONE;
    unit->unit.predicted_seat_index = NONE;
    unit->unit.predicted_player_index = NONE;
    unit->unit.predicted_simulation_actor_index = NONE;
    unit->unit.predicted_simulation_actor_squad_index = NONE;
    unit->unit.predicted_simulation_actor_fire_team_index = NONE;
    unit->unit.predicted_simulation_actor_starting_location_index = NONE;
}

#define units_min(a, b) ((a) < (b) ? (a) : (b))
#define units_max(a, b) ((a) > (b) ? (a) : (b))

static __forceinline void units_weapon_set_age(long weapon_index, float age)
{
    weapon_datum *weapon = (weapon_datum *)unit_get(weapon_index);
    weapon->delayed_age = age;
    if (!weapon->predicted)
        weapon->age = age;
}
static __forceinline void units_weapon_set_magazine_rounds(long weapon_index, short rounds_loaded, short rounds_inventory)
{
    weapon_datum *weapon = (weapon_datum *)unit_get(weapon_index);
    struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, weapon->definition_index);
    weapon_magazine_definition *magazine = &definition->magazines[_weapon_magazine_primary];
    short loaded = units_min(units_max(rounds_loaded, 0), magazine->rounds_loaded_maximum);
    short inventory = units_min(units_max(rounds_inventory, 0), magazine->rounds_inventory_maximum);
    weapon_magazine *magazine_state = &weapon->magazines[_weapon_magazine_primary];
    magazine_state->rounds_loaded_delayed = loaded;
    magazine_state->rounds_inventory_delayed = inventory;
    if (!weapon->predicted)
    {
        magazine_state->rounds_loaded = loaded;
        magazine_state->rounds_inventory = inventory;
    }
}

// @address 0x343098 ?unit_apply_predicted_weapon_state@@YAXJJ@Z
void unit_apply_predicted_weapon_state(long unit_index, long inventory_index)
{
    unit_datum *unit = unit_get(unit_index);
    long weapon_index = unit->unit.weapon_object_indices[inventory_index];
    if (weapon_index != NONE)
    {
        weapon_datum *weapon = (weapon_datum *)unit_get(weapon_index);
        struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, weapon->definition_index);
        units_weapon_set_age(weapon_index, unit->unit.predicted_weapon_state[inventory_index].age);
        if (definition->magazines.count() > 0)
            units_weapon_set_magazine_rounds(weapon_index, unit->unit.predicted_weapon_state[inventory_index].rounds_loaded,
                unit->unit.predicted_weapon_state[inventory_index].rounds_inventory);
    }
}


// 0x32d770 natural source
// @address 0x3431e8 ?unit_update_predicted_vehicle@@YAXJ@Z
void unit_update_predicted_vehicle(long unit_index)
{
    if (!game_simulation::game_is_predicted())
        return;
    unit_datum *unit = unit_get(unit_index);
#if !defined(_XBOX) || defined(__clang__)
    // Made again after a campaign checkpoint was loaded, a unit comes fixed to its vehicle and in no seat, and so could
    // neither ride nor get out. Let go of it, and it takes the seat it is told below.
    if (simulation_campaign_state_is_client() && unit->object.parent_object_index != NONE && unit->unit.parent_seat_index == NONE
        && unit->object.parent_object_index == unit->unit.predicted_vehicle_index)
        object_detach(unit_index);
#endif
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        if (unit->object.parent_object_index != unit->unit.predicted_vehicle_index
            || unit->unit.parent_seat_index != unit->unit.predicted_vehicle_seat_index)
        {
            if (action_executing(unit_index, _action_vehicle_board) && unit->unit.predicted_vehicle_index == NONE)
            {
                c_motor_task *task = motor_task_find_by_action(unit_index, _action_vehicle_board);
                if (task != 0)
                    motor_system_interrupted(unit_index, task, true);
            }
            if (!action_executing(unit_index, _action_vehicle_exit) && !action_executing(unit_index, _action_vehicle_exit_immediate)
                && !action_executing(unit_index, _action_vehicle_ejection))
            {
                action_submit(unit_index, _action_vehicle_exit_immediate);
                game_engine_unit_exited_vehicle(unit_index, unit->object.parent_object_index);
            }
        }
    }
    if (unit->object.parent_object_index == NONE && unit->unit.predicted_vehicle_index != NONE)
    {
        // match: 0x3431e8: pointer __restrict qualifier prevents alias reload
        const unit_datum * __restrict predicted_unit = unit;
        action_request request;
        units_action_request_new(&request, _action_vehicle_enter);
        request.vehicle_enter.vehicle_index = predicted_unit->unit.predicted_vehicle_index;
        request.vehicle_enter.seat_index = predicted_unit->unit.predicted_vehicle_seat_index;
        unsigned char executing = (unsigned char)action_executing(unit_index, _action_vehicle_board);
        request.vehicle_enter.immediate = executing != 0;
        request.vehicle_enter.force_entry = true;
        action_submit(unit_index, &request);
    }
}

// 0x32d940 natural source

static __forceinline void units_simulation_request_player_detach(long unit_index)
{
    player_died(unit_get(unit_index)->unit.player_index);
}
static __forceinline void units_simulation_request_actor_delete(const unit_datum *unit, long unit_index)
{
    if (unit->unit.simulation_actor_index != NONE)
        simulation_action_actor_died(unit_index);
}
static __forceinline void units_simulation_request_player_attach(long unit_index, long player_index)
{
    player_datum *player = player_get(player_index);
    if (!((player->flags >> _player_left_game_bit) & 1) && player->unit_index == NONE)
    {
        units_simulation_request_actor_delete(unit_get(unit_index), unit_index);
        player_set_unit_index(player_index, unit_index);
        player_spawn(player_index, 0, 0);
    }
}
static __forceinline void units_simulation_request_actor_create(long unit_index, long actor_index)
{
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.player_index == NONE)
    {
        if (((c_simulation_world *)simulation_get_world())->m_actors[actor_index].m_simulation_actor_index == NONE)
        {
            unit->unit.simulation_actor_index = simulation_get_world()->create_actor(actor_index, unit_index);
            unit_set_actively_controlled(unit_index, true);
        }
    }
}
// @address 0x3433b8 ?unit_update_predicted_controller@@YAXJ@Z
void unit_update_predicted_controller(long unit_index)
{
    if (game_simulation::game_is_predicted())
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->unit.player_index != unit->unit.predicted_player_index)
        {
            if (unit->unit.player_index != NONE)
                units_simulation_request_player_detach(unit_index);
            long player_index = unit->unit.predicted_player_index;
            if (player_index != NONE && datum_try_and_get(player_data, player_index))
                units_simulation_request_player_attach(unit_index, player_index);
        }
        if (unit->unit.simulation_actor_index != unit->unit.predicted_simulation_actor_index)
        {
            units_simulation_request_actor_delete(unit, unit_index);
            long actor_index = unit->unit.predicted_simulation_actor_index;
            if (actor_index != NONE)
                units_simulation_request_actor_create(unit_index, actor_index);
        }
    }
}

// @address 0x343558 unit_active_camouflage_enable
extern "C" void unit_active_camouflage_enable(long unit_index, float transition_time, bool super_camouflage)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.m_unit_flags.set(_unit_active_camouflaged_bit, true);
    if (super_camouflage)
        unit->unit.m_unit_flags.set(_unit_super_camouflaged_bit, true);
    float tick_length = game_tick_length();
    transition_time = transition_time > tick_length ? transition_time : tick_length;
    unit->unit.active_camouflage_regrowth = 1.0f / transition_time;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_active_camouflage_bit));
}

// @address 0x3435c8 ?unit_active_camouflage_disable@@YAXJM@Z
void unit_active_camouflage_disable(long unit_index, float transition_time)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.m_unit_flags.set(_unit_active_camouflaged_bit, false);
    unit->unit.m_unit_flags.set(_unit_super_camouflaged_bit, false);
    float tick_length = game_tick_length();
    transition_time = transition_time > tick_length ? transition_time : tick_length;
    unit->unit.active_camouflage_regrowth = 1.0f / transition_time;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_active_camouflage_bit));
}

// 0x32dbb8 natural source

void unit_active_camouflage_ding(long unit_index, float ding_amount, float transition_time)
{
    unit_datum *unit = unit_get(unit_index);
    if (transition_time == 0.0f)
        transition_time = 4.0f;
    if (transition_time <= game_time_globals->tick_length)
        transition_time = game_time_globals->tick_length;
    unit->unit.active_camouflage_regrowth =
        (1.0f / transition_time > unit->unit.active_camouflage_regrowth) ? unit->unit.active_camouflage_regrowth : 1.0f / transition_time;
    unit->unit.active_camouflage -= ding_amount;
    if ((bool)((unit->unit.unit_flags >> _unit_active_camouflaged_bit) & 1) && unit->unit.active_camouflage < 0.05f)
        unit->unit.active_camouflage = 0.05f;
    ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_active_camouflage_bit));
}

// 0x32dc58 natural source
// @address 0x3436d0 ?unit_evict_parent_seat_occupant@@YA_NJ_N0@Z
bool unit_evict_parent_seat_occupant(long unit_index, bool kill_occupant, bool immediate)
{
    unit_datum *unit = unit_get(unit_index);
    bool handled = false;
    if (unit->object.parent_object_index != NONE)
    {
        unit_datum *parent_object = unit_get(unit->object.parent_object_index);
        if (((1 << parent_object->object.object_type) & _object_mask_unit) != 0)
        {
            long parent_index = unit->object.parent_object_index;
            unit_datum *parent = parent_object;
            unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            if (unit->unit.parent_seat_index != NONE)
            {
                unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
                if (seat->boarding_seat != NONE)
                {
                    long occupant_index = unit_seat_get_occupant(unit->object.parent_object_index, seat->boarding_seat);
                    if (occupant_index != NONE && occupant_index != unit_index)
                    {
                        action_request request;
                        units_action_request_new(&request, _action_vehicle_ejection);
                        request.vehicle_ejection.kill = false;
                        request.vehicle_ejection.immediate = immediate;
                        if (action_submit(occupant_index, &request))
                        {
                            unit_cause_player_melee_attack(unit_index, _string_id_global__ejection, _unit_melee_prediction_local, 1.0f);
                            game_engine_unit_exited_vehicle(occupant_index, unit->object.parent_object_index);
                            handled = true;
                        }
                    }
                }
            }
            if (handled)
                unit_update_driver_and_gunner(parent_index);
        }
    }
    return false;
}

// 0x32dda8 natural source
// @address 0x343820 ?unit_get_acceleration_origin_and_data@@YA_NJPAUreal_matrix4x3@@PAUunit_seat_acceleration@@@Z
bool unit_get_acceleration_origin_and_data(long unit_index, real_matrix4x3 *matrix, unit_seat_acceleration *acceleration_data)
{
    bool result = false;
    unit_datum *unit = unit_get(unit_index);
    if (unit->object.parent_object_index != NONE)
    {
        if (unit->unit.parent_seat_index != NONE)
        {
            // match: 0x343820: unit_get() here moves the parent-index load below the seat-index test
            unit_datum *parent = (unit_datum *)((s_object_header *)object_header_data->data)
                [DATUM_INDEX_TO_ABSOLUTE_INDEX(unit->object.parent_object_index)].datum;
            unit_definition *parent_definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            unit_seat *seat = units_seat_element_get(parent_definition, unit->unit.parent_seat_index);
            object_marker marker;
            int parent_index_value = unit->object.parent_object_index;
            int marker_name_value = seat->marker;
            if (internal_object_get_markers_by_string_id((unit->object.parent_object_index), marker_name_value, &marker, 1, false) != 0)
            {
                *matrix = marker.matrix;
                object_get_origin(unit->object.parent_object_index, &matrix->position);
                *acceleration_data = seat->acceleration;
                result = true;
            }
        }
        else
        {
            unit_datum *parent = unit_get(unit->object.parent_object_index);
            unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
            real_matrix4x3 *node_matrix = (real_matrix4x3 *)((char *)parent + parent->object.node_matrices_offset + unit->object.parent_node_index * 52);
            real_vector3d forward, up;
            matrix4x3_transform_vector(node_matrix, &unit->object.forward, &forward);
            matrix4x3_transform_vector(node_matrix, &unit->object.up, &up);
            real_point3d origin;
            object_get_origin(unit->object.parent_object_index, &origin);
            matrix4x3_rotation_from_vectors(matrix, &forward, &up);
            matrix->position = origin;
            *acceleration_data = definition->acceleration;
            result = true;
        }
    }
    else
    {
        unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
        matrix4x3_rotation_from_vectors(matrix, &unit->object.forward, &unit->object.up);
        matrix->position = unit->object.relative_position;
        *acceleration_data = definition->acceleration;
        result = true;
    }
    return result;
}

// 0x32dfe0 natural source
// @address 0x343a58 ?unit_seat_try_opening@@YAXJJ_N00@Z
void unit_seat_try_opening(long unit_index, long seat_index, bool immediate, bool start_only, bool testing_late)
{
    if (unit_index != NONE && seat_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
        unit_seat *seat = &definition->seats[seat_index];
        if (FLAG_TEST(seat->flags, _unit_seat_occupant_causes_open_close_bit))
        {
            bool open = FLAG_TEST(seat->flags, _unit_seat_close_early_open_late_bit) || FLAG_TEST(seat->flags, _unit_seat_close_late_open_late_bit);
            if (open == testing_late)
            {
                action_request request;
                memset(&request, 0, sizeof(request));
                units_action_request_new(&request, _action_open);
                request.vehicle_open_or_close.immediate = false;
                request.vehicle_open_or_close.startup_only = false;
                action_submit(unit_index, &request);
            }
        }
    }
}

// 0x32e0e0 natural source

void unit_seat_try_closing(long unit_index, long seat_index, bool immediate, bool start_only, bool testing_early)
{
    if (unit_index != NONE && seat_index != NONE) {
        unit_datum *unit = unit_get(unit_index);
        unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
        unit_seat *seat = &definition->seats[seat_index];
        if (FLAG_TEST(seat->flags, _unit_seat_occupant_causes_open_close_bit)) {
            bool seat_open = FLAG_TEST(seat->flags, _unit_seat_close_early_open_late_bit) || FLAG_TEST(seat->flags, _unit_seat_close_early_open_early_bit);
            if (seat_open == testing_early) {
                action_request request;
                memset(&request, 0, sizeof(request));
                memset(&request, 0, sizeof(request));
                request.type = _action_close;
                request.vehicle_open_or_close.immediate = false;
                request.vehicle_open_or_close.startup_only = false;
                ::action_submit(unit_index, &request);
            }
        }
    }
}


// 0x32e278 natural source
static __forceinline bool units_has_two_weapons(long unit_index)
{
    bool result = false;
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.current_weapon_index != NONE && unit->unit.desired_weapon_index != NONE)
        result = true;
    return result;
}

extern "C" void unit_correct_dual_wield_state(long unit_index)
{
    bool has_two = false;
    unit_datum *unit = unit_get(unit_index);
    has_two = units_has_two_weapons(unit_index);
    if (has_two) {
        long primary_weapon = unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index);
        long secondary_weapon = unit_inventory_try_get_weapon(unit_index, unit->unit.desired_weapon_index);
        if (!weapon_can_be_dual_wielded(primary_weapon) || !weapon_can_be_dual_wielded(secondary_weapon)) {
            action_submit(unit_index, _action_secondary_weapon_drop);
        }
    }
}

// 0x32e440 natural source
class c_datamine;
static __forceinline const char *data_mine_get_tag_name(long tag_index) { return "unknown"; }

void data_mine_add_player_death_with_killer_data(c_datamine *datamine, long unit_index, const s_damage_aftermath_result_data *result_data)
{
    c_static_string<32> killer("unknown");
    real_point3d position;
    position.x = 0.0f;
    memset(&position.y, 0, sizeof(position.y) + sizeof(position.z));
    c_static_string<32> weapon("unknown");
    c_static_string<32> vehicle("unknown");
    long killer_unit = result_data->damage_owner_object_index;
    if (killer_unit != NONE) {
        unit_datum *u = (unit_datum *)object_try_and_get_and_verify_type(killer_unit, _object_mask_unit);
        if (u) unit_get_body_position(killer_unit, &position);
        if (killer_unit == unit_index) killer.set("suicide");
        else if (game_globals->options.game_mode == _game_mode_multiplayer) {
            if (result_data->owner_player_index != NONE) {
                player_datum *p = (player_datum *)datum_try_and_get(player_data, result_data->owner_player_index);
                if (p) killer.set_wchar(p->configuration.host.name);
            }
        } else if (u && u->unit.actor_index != NONE) {
            unit_definition *d = (unit_definition *)tag_get(0, u->object.definition_index);
            if (d && d->model.index != NONE) killer.set(data_mine_get_tag_name(d->model.index));
        }
        if (u) {
            vehicle.set("none");
            if ((unsigned short)u->unit.parent_seat_index != 0xffff && u->object.parent_object_index != NONE)
                vehicle.set(data_mine_get_tag_name(u->object.parent_object_index));
        }
        if (result_data->damage_definition_index != NONE) weapon.set(data_mine_get_tag_name(result_data->damage_definition_index));
    }
}

// 0x32e608 natural source
void data_mine_insert_sp_actor_death(long victim_unit_index, const s_damage_aftermath_result_data *damage_aftermath_result_data)
{
    if (victim_unit_index != NONE && damage_aftermath_result_data != NULL) {
        unit_datum *victim = (unit_datum *)object_try_and_get_and_verify_type(victim_unit_index, _object_mask_unit);
        if (victim && victim->unit.actor_index != NONE) {
            long killer_index = damage_aftermath_result_data->damage_owner_object_index;
            if (killer_index != NONE) {
                unit_datum *killer = (unit_datum *)object_try_and_get_and_verify_type(killer_index, _object_mask_unit);
                if (killer) {
                    real_point3d killer_position = {0.0f}, victim_position = {0.0f};
                    unit_get_body_position(killer_index, &killer_position);
                    unit_get_body_position(victim_unit_index, &victim_position);
                    if (killer->unit.player_index != NONE) {
                        c_datamine mine(0, "actor death by player", 2, "units", "campaign");
                    } else if (killer->unit.actor_index != 0) {
                        c_datamine mine(0, "actor death by actor", 2, "units", "campaign");
                    }
                }
            }
        }
    }
}


// 0x323978 natural source
bool unit_update_damage(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    bool changed = false;
    c_multi_unit_passenger_iterator iterator;

    if (unit->unit.movement_stun_ticks > 0) {
        if (--unit->unit.movement_stun_ticks == 0)
            unit->unit.movement_stun = 0.0f;
        changed = 1;
    }

    if (unit->unit.delayed_damage_timer > 0) {
        if (--unit->unit.delayed_damage_timer == 0) {
            ai_handle_damage(unit_index, unit->unit.delayed_damage_owner_object_index, unit->unit.delayed_damage_category, 0, unit->unit.delayed_damage_peak, 0, 1);
            unit->unit.delayed_damage_peak = 0.0f;
            unit->unit.delayed_damage_category = _damage_category_none;
            unit->unit.delayed_damage_owner_object_index = NONE;
        }
        changed = 1;
    }

    if (unit->unit.emp_timer > 0) {
        bool skip = false;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            skip = true;
        if (skip == 0) {
            unit->unit.emp_timer--;
            if (unit->object.object_type == _object_type_vehicle)
                ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_desired_aiming_vector_bit));
            changed = 1;
        }
    }

    if (unit->unit.emp_campaign_metagame_timer > 0)
        unit->unit.emp_campaign_metagame_timer--;

    if ((bool)(_rotl(unit->unit.ai_flags, 32 - _unit_ai_destroyed_when_no_driver_bit) & 1) &&
        unit->unit.actor_index == NONE &&
        unit->unit.motion_control_unit_index == NONE &&
        !(bool)(_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1))
    {
        iterator.begin(unit_index);
        if (iterator.next()) {
            do {
                if (iterator.m_passenger_seat_index != NONE && iterator.m_passenger_parent_unit_index != NONE) {
                    unit_datum *parent = unit_get(iterator.m_passenger_parent_unit_index);
                    unit_definition *parent_definition = (unit_definition *)tag_get(0, parent->object.definition_index);
                    unit_seat *seat = units_seat_element_get(parent_definition, iterator.m_passenger_seat_index);
                    if ((bool)(_rotl(seat->flags, 32 - _unit_seat_boarding_bit) & 1)) {
                        action_submit(iterator.m_passenger_unit_index, _action_vehicle_exit_immediate);
                    }
                }
            } while (iterator.next());
        }
        if (unit_index != NONE) {
            unit_datum *target = unit_get(unit_index);
            target->object.damage_flags |= FLAG(_object_die_act_of_god_bit);
            object_wake(unit_index);
        }
    }

    return changed;
}

// moves the unit's active camouflage toward its target at the regrowth rate, and the second fade toward 0 or 1
// @address 0x339a10 unit_update_active_camouflage
extern "C" void unit_update_active_camouflage(long unit_index)
{
    bool changed = false;
    unit_datum *unit = unit_get(unit_index);
    if (FLAG_TEST(unit->unit.unit_flags, _unit_active_camouflaged_bit)) {
        bool rising = unit->unit.active_camouflage < unit->unit.active_camouflage_maximum;
        float target = unit->unit.active_camouflage_maximum;
        unit->unit.active_camouflage += game_tick_length() * unit->unit.active_camouflage_regrowth * (rising ? 1.0f : -1.0f);
        if ((rising && unit->unit.active_camouflage > target) || (!rising && unit->unit.active_camouflage < target)) {
            unit->unit.active_camouflage = target;
            changed = true;
        }
    } else {
        unit->unit.active_camouflage -= game_tick_length() * unit->unit.active_camouflage_regrowth;
        if (unit->unit.active_camouflage < 0.0f) {
            unit->unit.active_camouflage = 0.0f;
            changed = true;
        }
    }
    if (changed)
        ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_active_camouflage_bit));
    if (FLAG_TEST(unit->unit.unit_flags, _unit_super_camouflaged_bit)) {
        unit->unit.active_camouflage_super_amount += game_tick_length() * 0.33333334f;
        if (unit->unit.active_camouflage_super_amount > 1.0f)
            unit->unit.active_camouflage_super_amount = 1.0f;
    } else {
        unit->unit.active_camouflage_super_amount -= game_tick_length() * 0.33333334f;
        if (unit->unit.active_camouflage_super_amount < 0.0f)
            unit->unit.active_camouflage_super_amount = 0.0f;
    }
}


// @address 0x339ba0 ?unit_update_team_index@@YAXJ@Z
void unit_update_team_index(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    if (flag_test(unit->object.damage_flags, (long)_object_dead_bit) == 0)
    {
        long player = unit->unit.player_index;
        if (player != NONE)
        {
            unit->unit.team_index = (e_game_team)datum_get<player_datum>(player_data, player)->configuration.host.team_index;
            return;
        }
        long object = unit->unit.actor_index;
        if (object != NONE)
        {
            unit->unit.team_index = (e_game_team)datum_get<actor_datum>(actor_data, object)->team_index;
            return;
        }
        else if (unit->object.object_type == _object_type_vehicle)
        {
            long tr28 = NONE;
            long tr27 = NONE;
            c_multi_unit_passenger_iterator iterator;
            iterator.begin(unit_index);
            if (iterator.next())
            {
                while (tr28 == NONE || tr27 == NONE)
                {
                    short seat = (short)iterator.m_passenger_seat_index;
                    unit_datum *passenger = unit_get(iterator.m_passenger_unit_index);
                    if (seat != NONE)
                    {
                        long parent = iterator.m_passenger_parent_unit_index;
                        if (parent != NONE)
                        {
                            unit_definition *definition = (unit_definition *)tag_get(0, unit_get(parent)->object.definition_index);
                            if (flag_test(definition->seats[seat].flags, (long)_unit_seat_boarding_bit))
                                tr27 = passenger->unit.team_index;
                            else
                                tr28 = passenger->unit.team_index;
                        }
                    }
                    if (!iterator.next())
                        break;
                }
            }
            if (tr28 == NONE && tr27 == NONE)
                unit->unit.team_index = (e_game_team)NONE;
            else if (tr28 != tr27 && tr27 != NONE)
                unit->unit.team_index = (e_game_team)NONE;
            else
                unit->unit.team_index = (e_game_team)tr28;
            return;
        }
        else
        {
            return;
        }
    }
}

// 0x324270 natural source

// @address 0x33a0c0 ?unit_euler_axis_couple@@YAXPAUeuler_axis_plan@@0MM@Z
void unit_euler_axis_couple(struct euler_axis_plan * plan1, struct euler_axis_plan * plan2, float velocity_limit, float acceleration_limit)
{
    euler_axis_plan *adjust_plan = NULL;
    float t_extension;

    if (!plan1->stopped && !plan2->stopped)
    {
        float t1 = plan1->accel_t + plan1->coast_t + plan1->decel_t;
        float t2 = plan2->accel_t + plan2->coast_t + plan2->decel_t;
        if (plan1->accel_t > 0.0f && t1 < t2)
        {
            adjust_plan = plan1;
            t_extension = t2 - t1;
        }
        else if (plan2->accel_t > 0.0f && t2 < t1)
        {
            adjust_plan = plan2;
            t_extension = t1 - t2;
        }
    }

    if (adjust_plan)
    {
        float a = acceleration_limit;
        float b = acceleration_limit * (adjust_plan->coast_t + t_extension);
        float c = -t_extension * (float)fabs(adjust_plan->initial_v + adjust_plan->accel_a * adjust_plan->accel_t);
        float disc = b * b - 4.0f * a * c;
        float new_accel_t = (-b + square_root(disc)) / (2.0f * a);
        new_accel_t = new_accel_t > (adjust_plan->accel_t > adjust_plan->decel_t ? adjust_plan->decel_t : adjust_plan->accel_t)
            ? (adjust_plan->accel_t > adjust_plan->decel_t ? adjust_plan->decel_t : adjust_plan->accel_t)
            : new_accel_t;
        if (new_accel_t > 0.0f)
        {
            float v = adjust_plan->initial_v + adjust_plan->accel_a * (adjust_plan->accel_t - new_accel_t);
            if ((float)fabs(v) < 0.0001f)
            {
                adjust_plan->stopped = true;
                adjust_plan->accel_t = 0.0f;
                adjust_plan->decel_t = 0.0f;
                adjust_plan->coast_t = 0.0f;
            }
            else
            {
                float distance = 2.0f * v * new_accel_t + adjust_plan->accel_a * new_accel_t * new_accel_t;
                float coast_t = distance / v;
                adjust_plan->accel_t -= new_accel_t;
                adjust_plan->decel_t -= new_accel_t;
                adjust_plan->coast_t = coast_t;
            }
        }
    }
}

// 0x3243d8 natural source
bool unit_euler_axis_doplan(euler_axis_plan *plan, float delta_t, float current_location, float *out_location, float current_velocity, float *out_velocity)
{
    bool done = plan->stopped;
    float new_position = current_location;
    float new_velocity = current_velocity;

    if (!done)
    {
        float remaining = delta_t;
        if (remaining > 0.0f && plan->accel_t > 0.0f)
        {
            float t = remaining > plan->accel_t ? plan->accel_t : remaining;
            new_position = new_position + (new_velocity * t + plan->accel_a * t * t / 2.0f);
            new_velocity = new_velocity + plan->accel_a * t;
            remaining = remaining - t;
        }
        if (remaining > 0.0f && plan->coast_t > 0.0f)
        {
            float t = remaining > plan->coast_t ? plan->coast_t : remaining;
            new_position = new_position + new_velocity * t;
            remaining = remaining - t;
        }
        if (remaining > 0.0f && plan->decel_t > 0.0f)
        {
            float t = remaining > plan->decel_t ? plan->decel_t : remaining;
            new_position = new_position + (new_velocity * t + plan->decel_a * t * t / 2.0f);
            new_velocity = new_velocity + plan->decel_a * t;
            remaining = remaining - t;
        }
        if (remaining > 0.0f)
            done = true;
    }
    *out_location = new_position;
    *out_velocity = new_velocity;
    return done;
}

bool unit_seat_test_flag(long vehicle_index, short seat_index, e_unit_seat_flags flag)
{
    bool result = false;
    unit_definition *definition = (unit_definition *)tag_get(0, unit_get(vehicle_index)->object.definition_index);
    if (seat_index >= 0 && (int)seat_index < definition->seats.count())
        result = (definition->seats[seat_index].flags & 1 << (unsigned int)flag) != 0;
    return result;
}

// 0x3282f0 natural source
void unit_delete_current_equipment(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    long equipment_index = unit->unit.equipment_object_index;
    if (equipment_index != NONE)
    {
        unit_drop_item(unit_index, equipment_index, _unit_drop_type_delete);
        unit->unit.equipment_object_index = NONE;
        unit->unit.equipment_pickup_time = NONE;
        ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_equipment_bit));
        long datum_index = unit->unit.actor_index;
        if (datum_index != NONE)
            datum_get<actor_datum>(actor_data, datum_index)->character_equipment_definition_index = NONE;
    }
}

// 0x3272c8 natural source
void unit_set_actively_controlled(long unit_index, bool actively_controlled)
{
    unit_datum *unit = unit_get(unit_index);
    if (!(unit->unit.actor_index == NONE && unit->unit.simulation_actor_index == NONE && unit->unit.player_index == NONE))
        actively_controlled = true;
    if (flag_test(unit->object.damage_flags, (long)_object_dead_bit))
        actively_controlled = false;
    unit->unit.m_unit_flags.set(_unit_actively_controlled_bit, actively_controlled);
    if (actively_controlled)
        unit->unit.unit_flags |= FLAG(_unit_controllable_bit);
    else
        unit->unit.unit_flags &= ~FLAG(_unit_controllable_bit);
    long *weapon_index = unit->unit.weapon_object_indices;
    unsigned int remaining = 4;
    do
    {
        if (*weapon_index != NONE)
            item_update_player_inventory(*weapon_index);
        remaining = remaining - 1;
        weapon_index = weapon_index + 1;
    } while (remaining != 0);
    ::unit_update_driver_and_gunner(unit_index);
}

// @address 0x33d210 unit_is_player_controlled
extern "C" bool unit_is_player_controlled(long unit_index)
{
    bool result = false;
    if (unit_index != NONE) {
        unit_datum *unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE && FLAG_TEST(unit->unit.unit_flags, _unit_actively_controlled_bit))
            result = true;
        else {
            long driver_index = unit->unit.motion_control_unit_index;
            if (driver_index != NONE)
                result = unit_get(driver_index)->unit.player_index != NONE;
        }
    }
    return result;
}

// 0x328220 natural source
void unit_drop_current_equipment(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    long equipment_index = unit->unit.equipment_object_index;
    if (equipment_index != NONE)
    {
        bool skip = false;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            skip = true;
        if (!skip)
        {
            if (equipment_remaining_charges(equipment_index) == 0)
            {
                unit_delete_current_equipment(unit_index);
                return;
            }
            object_datum *equipment = object_get(equipment_index);
            unit_drop_item(unit_index, equipment_index, _unit_drop_type_default);
            if (!flag_test(equipment->physics_flags, (long)_object_connected_to_physics_bit))
                ::object_reconnect_to_physics(equipment_index);
            unit->unit.equipment_object_index = NONE;
            unit->unit.equipment_pickup_time = NONE;
            ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_equipment_bit));
        }
    }
}

// 0x328738 natural source
void unit_delete_all_weapons_internal(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    for (int weapon_index = 0; weapon_index < 4; weapon_index++)
    {
        if (unit->unit.weapon_object_indices[weapon_index] != NONE)
        {
            short index = (short)weapon_index;
            unit_datum *datum = unit_get(unit_index);
            long object_index = datum->unit.weapon_object_indices[index];
            datum->unit.weapon_object_indices[index] = NONE;
            unit_drop_item(unit_index, object_index, _unit_drop_type_delete);
            ::simulation_action_object_update(unit_index, (1 << (index + 22)) | (1 << (index + 18)));
            unit_inventory_cycle_weapon_set_identifier(unit_index);
        }
    }
}

// @address 0x33e640 ?unit_delete_all_weapons@@YAXJ@Z
void unit_delete_all_weapons(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    action_request drop_request;
    action_request stow_request;
    unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = NONE;
    if (unit->unit.current_weapon_index != NONE)
    {
        memset(&drop_request, 0, sizeof(drop_request));
        units_action_request_new(&drop_request, _action_primary_weapon_switch);
        drop_request.weapon_switch.force_immediate_switch = true;
        action_submit(unit_index, &drop_request);
    }
    unit->unit.desired_weapon_indices[_unit_weapon_set_secondary] = NONE;
    if (unit->unit.desired_weapon_index != NONE)
    {
        memset(&stow_request, 0, sizeof(stow_request));
        units_action_request_new(&stow_request, _action_secondary_weapon_switch);
        stow_request.weapon_switch.force_immediate_switch = true;
        action_submit(unit_index, &stow_request);
    }
    unit_delete_all_weapons_internal(unit_index);
}


bool unit_put_away_weapon(long unit_index, short weapon_set_index, bool immediate)
{
    unit_datum *unit = unit_get(unit_index);
    bool result = false;
    if (unit->unit.current_weapon_indices[weapon_set_index] != NONE && unit->unit.desired_weapon_indices[weapon_set_index] != NONE) {
        action_request request;
        memset(&request, 0, sizeof(request));
        unit->unit.desired_weapon_indices[weapon_set_index] = NONE;
        units_action_request_new(&request, (e_action)((weapon_set_index != 0) + _action_primary_weapon_switch));
        request.weapon_switch.force_immediate_switch = immediate;
        if (::action_submit(unit_index, &request)) {
            if (weapon_set_index != 0)
                unit_inventory_cycle_weapon_set_identifier(unit_index);
            if (unit->unit.player_index != NONE)
                units_player_handle_weapon_put_away(unit->unit.player_index, weapon_set_index);
            result = true;
        }
    }
    return result;
}

// 0x32a060 natural source
void unit_drop_item(long unit_index, long item_index, e_unit_drop_type drop_type)
{
    unit_datum *unit = unit_get(unit_index);
    item_datum *item = (item_datum *)object_get(item_index);
    _item_definition *definition = (_item_definition *)tag_get(0, item->object.definition_index);
    if (FLAG_TEST(unit->unit.unit_flags, _unit_doesnt_drop_items_bit))
        drop_type = _unit_drop_type_delete;
    if (definition->object.model.index == NONE)
        drop_type = _unit_drop_type_delete;
    if (item->inventory_state == _item_inventory_state_stowed)
        ::item_unstow_inventory(item_index, unit_index, 0, 0);
    else if (item->inventory_state == _item_inventory_state_hidden)
        ::item_show_inventory_unattached(item_index, unit_index);
    ::item_in_unit_inventory(item_index, NONE);
    if ((int)drop_type == _unit_drop_type_delete)
    {
        object_delete(item_index);
        return;
    }
    int value = 0;
    bool flag = true;
    switch ((int)drop_type)
    {
    case _unit_drop_type_dual_primary:
        value = 583;
        flag = false;
        break;
    case _unit_drop_type_dual_secondary:
        value = 464;
        flag = false;
        break;
    }
    unit_toss_item(unit_index, item_index, value, 1.0f, flag);
}

// 0x32a728 natural source
void unit_inventory_set_weapon_index(long unit_index, short inventory_index, long weapon_index, e_unit_drop_type unit_drop_type)
{
    unit_datum *unit = unit_get(unit_index);
    if (weapon_index != NONE)
    {
        ::item_in_unit_inventory(weapon_index, unit_index);
        ::item_hide_inventory(weapon_index);
        unit->unit.weapon_object_indices[inventory_index] = weapon_index;
        unit->unit.weapon_last_used_at_game_time[inventory_index] = 0;
    }
    else
    {
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
        unit->unit.weapon_object_indices[inventory_index] = NONE;
        if ((int)unit_drop_type != _unit_drop_type_response_to_deletion)
            unit_drop_item(unit_index, weapon_index, unit_drop_type);
    }
    ::simulation_action_object_update(unit_index, (1 << (inventory_index + 22)) | (1 << (inventory_index + 18)));
    unit_inventory_cycle_weapon_set_identifier(unit_index);
}

// 0x32e728 natural source
// @address 0x3441a0 ?unit_placement_try_to_put_unit_in_seat_using_marker_name@@YA_NJJJ@Z
bool unit_placement_try_to_put_unit_in_seat_using_marker_name(long unit_index, long parent_index, long seat_marker_name)
{
    bool success = false;
    long seat_index = NONE;
    long seat_parent_index = NONE;
    unit_seat_source sources[64];
    short seat_count = 0;
    ::unit_get_all_seats_internal(parent_index, sources, &seat_count, 64, false);
    for (short index = 0; seat_index == NONE && index < seat_count; index++)
    {
        unit_seat_source *source = &sources[index];
        if (source->seat->marker == seat_marker_name)
        {
            seat_index = source->seat_index;
            seat_parent_index = source->unit_index;
        }
    }
    if (seat_index != NONE && seat_parent_index != NONE)
    {
        action_request request;
        units_action_request_new(&request, _action_vehicle_enter);
        request.vehicle_enter.vehicle_index = seat_parent_index;
        request.vehicle_enter.seat_index = (short)seat_index;
        request.vehicle_enter.immediate = true;
        request.vehicle_enter.force_entry = false;
        if (action_submit(unit_index, &request))
            success = true;
    }
    return success;
}

static __forceinline u_unit_dialogue_state *units_get_dialogue_state(unit_datum *unit)
{
    return (u_unit_dialogue_state *)((char *)unit + unit->unit.speech_storage_offset);
}

void unit_dialogue_setup(long object_index, unsigned char alternate)
{
    unit_datum *unit = unit_get(object_index);
    u_unit_dialogue_state *entry = units_get_dialogue_state(unit);
    unit_definition *unit_def = (unit_definition *)tag_get(0, unit->object.definition_index);
    s_model_definition *definition = (s_model_definition *)tag_get(0, unit_def->model.index);
    long tag;
    if (alternate != 0) {
        tag = definition->default_dialogue_female.index;
        if (tag == -1)
            tag = definition->default_dialogue.index;
    } else {
        tag = definition->default_dialogue.index;
    }
    if (tag == -1)
        return;
    u_unit_dialogue_state *target = units_get_dialogue_state(unit_get(object_index));
    s_dialogue_definition *val_def = (s_dialogue_definition *)tag_get(0, tag);
    long value = val_def->designator;
    target->live.tag = tag;
    target->live.value = value;
    entry->live.other = definition->default_dialogue_sound_effect_id;
}


// ---- NEW ----
float unit_get_open_amount(long unit_index)
{
    float result = real_constant_pool_one();
    if (unit_index != NONE) {
        c_animation_manager *motor = object_get_motor(unit_index);
        if (motor->get_state_name() == _string_id_global__opening)
            result = animation_channel_get_playback_ratio((const c_animation_channel *)motor);
        else if (motor->get_state_name() == _string_id_global__closing)
            result = real_constant_pool_one() - animation_channel_get_playback_ratio((const c_animation_channel *)motor);
    }
    return result;
}

// 0x328378 natural source

static __forceinline bool units_player_weapon_pickup_allowed(long player_index)
{
    player_datum *player = (player_datum *)(player_data->data + (player_index & 0xffff) * sizeof(player_datum));
    return player->player_traits.get_weapons_traits()->get_weapon_pickup_allowed();
}

static __forceinline bool units_equipment_should_replace(long definition_index, long equipment_index, long current_equipment_index)
{
    item_datum *current = (item_datum *)unit_get(current_equipment_index);
    if (definition_index == current->object.definition_index) {
        if (equipment_remaining_charges(equipment_index) <= equipment_remaining_charges(current_equipment_index))
            return false;
    }
    return true;
}

bool unit_can_pickup_equipment(long unit_index, long equipment_index)
{
    s_object_header *headers = (s_object_header *)object_header_data->data;
    item_datum *equipment = (item_datum *)object_get(equipment_index);
    long definition_index = equipment->object.definition_index;
    long equipment_type = equipment_definition_get_type(definition_index, 0);
    unit_datum *unit = (unit_datum *)headers[datum_index_to_absolute_index(unit_index)].datum;
    long current_equipment_index = unit->unit.equipment_object_index;
    bool result = equipment_type == _equipment_type_multiplayer_powerup || (equipment_type >= 0 && equipment_type < k_equipment_type_count && equipment_remaining_charges(equipment_index) != 0);
    result = result && equipment->inventory_state == _item_inventory_state_free;
    result = result && !action_executing(unit_index, _action_equipment);
    if (result) {
        long player_index = unit->unit.player_index;
        if (equipment_type == _equipment_type_multiplayer_powerup) {
            result = game_globals->options.game_mode == _game_mode_multiplayer && game_engine_running();
        } else {
            if (current_equipment_index != NONE) {
                item_datum *current_equipment = (item_datum *)headers[datum_index_to_absolute_index(current_equipment_index)].datum;
                __int64 decision;
                if (definition_index != current_equipment->object.definition_index ||
                    equipment_remaining_charges(equipment_index) > equipment_remaining_charges(current_equipment_index))
                    decision = 1;
                else
                    decision = 0;
                bool better = (bool)decision;
                result = better && equipment_active_fraction(current_equipment_index) == 0.0f;
            }
            if (result && player_index != NONE)
                result = units_player_weapon_pickup_allowed(player_index);
        }
    }
    return result;
}

// 0x3291b0 natural source

static bool units_weapon_must_be_readied(long weapon_index)
{
    object_datum *weapon = (object_datum *)unit_get(weapon_index);
    struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, weapon->definition_index);
    return FLAG_TEST(definition->flags, _weapon_must_be_readied_bit);
}


bool unit_can_use_weapon_in_seat(long unit_index, long desired_seat, long weapon_index)
{
    unit_datum *unit = unit_get(unit_index);
    object_datum *weapon = (object_datum *)unit_get(weapon_index);
    struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, weapon->definition_index);
    bool readied_or_support = units_weapon_must_be_readied(weapon_index) || weapon_is_support_weapon(weapon_index);
    bool must_be_readied = false;
    bool seat_blocks_weapon;
    bool seat_is_gunner;
    long default_label;
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE) {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        unit_definition *parent_definition = (unit_definition *)tag_get(0, parent->object.definition_index);
        unit_seat *seat = &parent_definition->seats[unit->unit.parent_seat_index];
        default_label = seat->label;
        seat_blocks_weapon = !FLAG_TEST(seat->flags, _unit_seat_allows_weapons_bit);
        seat_is_gunner = FLAG_TEST(seat->flags, _unit_seat_is_driver_bit) || FLAG_TEST(seat->flags, _unit_seat_is_gunner_bit);
    } else {
        default_label = _string_id_global__current;
        seat_blocks_weapon = false;
        seat_is_gunner = false;
        must_be_readied = readied_or_support;
    }
    if (desired_seat == NONE || desired_seat == _string_id_global__current)
        desired_seat = default_label;
    bool result;
    if (((1 << unit->object.object_type) & _object_mask_vehicle) != 0) {
        result = true;
    } else if (weapon_is_support_weapon(weapon_index) && seat_is_gunner) {
        result = false;
    } else if (seat_blocks_weapon) {
        result = false;
    } else {
        result = unit_animation_test_weapon(unit_index, desired_seat, definition->weapon_class_name,
            definition->weapon_name, must_be_readied);
    }
    if (unit->unit.player_index != NONE && FLAG_TEST(definition->flags, _weapon_cannot_be_used_by_player_bit))
        result = false;
    if (result && weapon->owner_team_index != NONE)
        result = unit->unit.team_index - weapon->owner_team_index == 0;
    return result;
}

// 0x32cb90 natural source




void unit_start_running_blindly(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    if (!unit->unit.m_unit_flags.test(_unit_running_blindly_bit)) {
        unit->unit.m_unit_flags.set(_unit_running_blindly_bit, true);
        union { real_vector3d vector; real_euler_angles2d angles; } scratch;
        float maximum;
        if (unit->unit.actor_index != NONE && actor_get_running_blind_vector(unit->unit.actor_index, &scratch.vector)) {
            unit->unit.run_blindly_angle = 0.0f;
            maximum = 25.0f * 0.017453292f;
        } else {
            euler_angles2d_from_vector3d(&scratch.angles, &unit->object.forward);
            float yaw = scratch.angles.yaw;
            if (yaw > 3.1415927f)
                yaw -= 6.2831855f;
            unit->unit.run_blindly_angle = yaw;
            maximum = 100.0f * 0.017453292f;
        }
        float random = _real_random_range(TLS_RANDOM_SEED, -maximum, maximum);
        unit->unit.run_blindly_angle += random;
    }
}

static const real_vector3d k_units_up3d = { 0.0f, 0.0f, 1.0f };



// @address 0x342740 ?unit_running_blind@@YAXJPATreal_vector3d@@@Z
void unit_running_blind(long unit_index, real_vector3d *run_vector)
{
    unit_datum *unit = unit_get(unit_index);
    bool actor_vector = false;
    if (unit->unit.actor_index != NONE && actor_get_running_blind_vector(unit->unit.actor_index, run_vector))
        actor_vector = true;
    else
        *run_vector = *global_forward3d;

    float positive_scale = 1.0f;
    float negative_scale = 1.0f;
    if (actor_vector)
    {
        float angle_left = 0.7853982f - unit->unit.run_blindly_angle;
        float angle_right = 0.7853982f + unit->unit.run_blindly_angle;
        positive_scale = positive_scale > (angle_left / (0.7853982f * 0.3f)) ? (angle_left / (0.7853982f * 0.3f)) : positive_scale;
        negative_scale = negative_scale > (angle_right / (0.7853982f * 0.3f)) ? (angle_right / (0.7853982f * 0.3f)) : negative_scale;
    }
    float rate_left = 6.2831855f - unit->unit.run_blindly_angular_velocity;
    float rate_right = 6.2831855f + unit->unit.run_blindly_angular_velocity;
    positive_scale = positive_scale > (rate_left / (6.2831855f * 0.3f)) ? (rate_left / (6.2831855f * 0.3f)) : positive_scale;
    negative_scale = negative_scale > (rate_right / (6.2831855f * 0.3f)) ? (rate_right / (6.2831855f * 0.3f)) : negative_scale;

    float change;
    if (positive_scale < negative_scale)
    {
        if (positive_scale < -1.0f)
            change = -(6.2831855f / 10.0f);
        else
            change = _real_random_range(TLS_RANDOM_SEED, -(6.2831855f / 10.0f), (6.2831855f / 10.0f) * units_min(positive_scale, 1.0f));
    }
    else
    {
        if (negative_scale < -1.0f)
            change = 6.2831855f / 10.0f;
        else
            change = _real_random_range(TLS_RANDOM_SEED, -(6.2831855f / 10.0f) * units_min(negative_scale, 1.0f), 6.2831855f / 10.0f);
    }

    unit->unit.run_blindly_angular_velocity += change;
    unit->unit.run_blindly_angle += game_tick_length() * unit->unit.run_blindly_angular_velocity;
    if (unit->unit.run_blindly_angle < -3.1415927f)
        unit->unit.run_blindly_angle += 6.2831855f;
    else if (unit->unit.run_blindly_angle > 3.1415927f)
        unit->unit.run_blindly_angle -= 6.2831855f;

    rotate_vector_about_axis(run_vector, &k_units_up3d, (float)sin(unit->unit.run_blindly_angle),
        (float)cos(unit->unit.run_blindly_angle));
}

// 0xd9470 natural source

short unit_weapon_next_index(long unit_index, long desired_seat, short current_index, short delta)
{
    unit_datum *unit = unit_get(unit_index);
    short result = NONE;
    bool best_readied = false;
    long best_age = 0;
    if (current_index == NONE)
        current_index = 0;
    else
        current_index = (current_index + delta + 4) % 4;
    short index = current_index;
    do {
        if (unit->unit.weapon_object_indices[index] != NONE &&
            unit_can_use_weapon_in_seat(unit_index, desired_seat, unit->unit.weapon_object_indices[index]) &&
            index != unit->unit.desired_weapon_index)
        {
            long age = unit->unit.weapon_last_used_at_game_time[index];
            bool readied = units_weapon_must_be_readied(unit->unit.weapon_object_indices[index]) ||
                weapon_is_support_weapon(unit->unit.weapon_object_indices[index]);
            bool take = false;
            if (result == NONE) {
                take = true;
            } else if (!best_readied) {
                if (readied)
                    take = true;
                else if (delta == 0)
                    take = age > best_age;
            }
            if (take) {
                result = index;
                best_age = age;
                best_readied = readied;
            }
        }
        if (delta < 0)
            index = (index + 3) % 4;
        else
            index = (index + 1) % 4;
    } while (index != current_index);
    return result;
}

static __forceinline float dot_product3d(const real_vector3d *a, const real_vector3d *b);
static __forceinline real_point3d *point_from_line3d(const real_point3d *point, const real_vector3d *vector, float scale, real_point3d *result);







// @address 0x33a3d8 ?unit_adjust_projectile_ray@@YAXJPATreal_point3d@@PATreal_vector3d@@10_N22@Z
void unit_adjust_projectile_ray(long unit_index, real_point3d *origin, real_vector3d *forward, real_vector3d *inherited_velocity,
    real_point3d *first_person_weapon_offset, bool offset_origin, bool offset_aim, bool verify_origin)
{
    unit_datum *unit = unit_get(unit_index);
    real_point3d aim_origin;
    if (*(long *)((char *)unit + unit->unit.motor_offset) == 6)
        unit_get_head_position(unit_index, &aim_origin);
    else
        unit_get_camera_position(unit_index, &aim_origin);

    if (offset_aim)
        *forward = unit->unit.aiming_vector;

    if (offset_origin)
    {
        real_vector3d to_origin;
        vector_from_points3d(&aim_origin, origin, &to_origin);
        point_from_line3d(&aim_origin, forward, to_origin.i * forward->i + (to_origin.j * forward->j + to_origin.k * forward->k), origin);
    }

    if (first_person_weapon_offset)
    {
        real_vector3d left;
        real_vector3d up;
        cross_product3d(global_up3d, forward, &left);
        if (normalize3d(&left) == 0.0f)
            left = *global_left3d;
        cross_product3d(forward, &left, &up);
        normalize3d(&up);
        point_from_line3d(origin, forward, first_person_weapon_offset->x, origin);
        point_from_line3d(origin, &left, first_person_weapon_offset->y, origin);
        point_from_line3d(origin, &up, first_person_weapon_offset->z, origin);
    }

    real_point3d good_point;
    if (collision_find_good_projectile_point(&aim_origin, origin, &good_point, object_get_root_object(unit_index), NONE))
        *origin = good_point;

    object_get_velocities(inl_object_get_ultimate_parent(unit_index), inherited_velocity, 0);
}



// @address 0x33a6c8 ?unit_unzoom@@YAXJ_N@Z
void unit_unzoom(long unit_index, bool unzoom_binoculars_only)
{
    unit_datum *unit = unit_get(unit_index);
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index);
    bool can_zoom;
    if (weapon_index == NONE)
        can_zoom = false;
    else
        can_zoom = weapon_rotate_zoom_level(weapon_index, NONE) != NONE;
    bool any_user = false;
    bool was_zoomed = false;
    if (!unzoom_binoculars_only || !can_zoom) {
        unit_datum *zoom = unit;
        long user_index = NONE;
        long player_index;
        was_zoomed = zoom->unit.current_zoom_level != NONE;
        zoom->unit.integrated_night_vision_power = real_constant_pool_zero();
        zoom->unit.current_zoom_level = NONE;
        zoom->unit.desired_zoom_level = NONE;
        player_index = unit_get(unit_index)->unit.player_index;
        for (;;) {
            if (player_index != NONE)
                user_index = player_mapping_get_next_output_user(player_index, user_index);
            if (user_index == NONE)
                break;
            s_player_control_input_state *state = &((s_player_control_globals *)player_control_globals)->input_state[user_index];
            any_user = true;
            state->state.desired_zoom_level = NONE;
            state->tracking_temporary_zoom = false;
        }
    }
    if (was_zoomed && any_user) {
        long sound = NONE;
        if (can_zoom && !unzoom_binoculars_only) {
            if (weapon_index == NONE)
                return;
            sound = ((struct weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index))->zoom_out_sound;
        } else {
            long index;
            s_game_globals *globals;
            index = unit->unit.player_index != NONE ? player_get_character_type(unit->unit.player_index) : 0;
            if (index < 0)
                return;
            globals = (s_game_globals *)global_game_globals;
            if (index >= globals->player_representation.count())
                return;
            sound = globals->player_representation[index].binoculars_zoom_out_sound.index;
        }
        if (sound != NONE) {
            c_game_sound_impulse_parameters request(sound, real_constant_pool_one());
            request.submit_unattached_object_sound(unit_index, _string_id_global__head);
        }
    }
}


// 0x3220e0 natural source
// @address 0x337f08 ?play_unit_sound@@YAXJF@Z
void play_unit_sound(long unit_index, short sound_index)
{
    long definition_index =
        ((s_game_globals_player_information *)((s_game_globals *)global_game_globals)->player_information.address)->unit_sounds[sound_index].index;
    if (definition_index != NONE) {
        c_game_sound_impulse_parameters request(definition_index, 1.0f);
        request.submit_unattached_object_sound(unit_index, _string_id_global__head);
    }
}

static __forceinline float units_physics_offset_component(float origin, const float &offset)
{
    return offset + origin;
}
// @address 0x132a38 unit_calculate_is_in_illegal_position
extern "C" int unit_calculate_is_in_illegal_position(int unit_index)
{
    long parent_index = inl_object_get_ultimate_parent(unit_index);
    s_object_header *header = object_header_get(parent_index);
    object_datum *object = header->datum;
    int result = 0;
    if (cluster_reference_valid(&header->cluster_reference)
        && (header->flags & FLAG(_object_header_active_bit)) != 0
        && (header->flags & FLAG(_object_header_connected_to_map_bit)) != 0
        && object->m_physics_flags.test(_object_connected_to_physics_bit)
        && object->havok_component_index != NONE)
    {
        c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, object->havok_component_index);
        long rigid_body_index = component->get_object_postion_controlling_rigid_body_index();
        if (rigid_body_index != NONE
            && !component->get_rigid_body_is_fixed(rigid_body_index)
            && !component->get_rigid_body_is_keyframed(rigid_body_index))
        {
            s_collision_test_flags flags;
            flags.object_flags = 0;
            flags.collision_flags = (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit) |
                    FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_allow_early_out_bit));
            real_point3d center_of_mass;
            component->get_rigid_body_center_of_mass(rigid_body_index, &center_of_mass);
            if (collision_test_point(flags, &center_of_mass, parent_index, unit_index, 0))
            {
                center_of_mass.z += 0.2f;
                if (collision_test_point(flags, &center_of_mass, parent_index, unit_index, 0))
                    result = 1;
            }
        }
    }
    return result;
}

// whether the player should take the weapon automatically: an unarmed player always does, multiplayer asks the
// game engine, otherwise only a player without a backpack weapon who is not already dual wielding
// @address 0x1eca48 ?player_should_auto_pickup_weapon@@YA_NJJ@Z
bool player_should_auto_pickup_weapon(long player_index, long weapon_index)
{
    player_datum *player = player_get(player_index);
    if (unit_weapon_next_index(player->unit_index, NONE, NONE, 0) == NONE && !weapon_is_support_weapon_or_must_be_readied(weapon_index))
        return true;
    if (game_globals->options.game_mode == _game_mode_multiplayer)
    {
        bool result = false;
        c_game_engine *engine = game_engine_get();
        if (engine)
            result = engine->should_auto_pickup_weapon(player_index, weapon_index);
        return result;
    }
    long unit_index = player->unit_index;
    if (unit_get_current_backpack_weapon(unit_index) == NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        bool dual_wielding = false;
        if (unit->unit.current_weapon_set.indices[0] != 0xff && unit->unit.current_weapon_set.indices[1] != 0xff)
            dual_wielding = true;
        if (!dual_wielding)
            return true;
    }
    return false;
}

// Clears every reference the unit holds to an object being deleted: its driver and gunner, its
// inventory weapons (cycling the weapon set), equipment, predicted vehicle, dialogue subject and
// its action's object and target (with unit_dialogue_handle_object_deleted and
// unit_action_handle_deleted_object inlined).
// @address 0x120bc8 ?unit_handle_deleted_object@@YAXJJ@Z
void unit_handle_deleted_object(long unit_index, long deleted_object_index)
{
    unit_datum *unit = unit_get(unit_index);
    bool current_weapon_deleted = false;
    if (unit->unit.motion_control_unit_index == deleted_object_index)
        unit->unit.motion_control_unit_index = NONE;
    if (unit->unit.weapon_control_unit_index == deleted_object_index)
        unit->unit.weapon_control_unit_index = NONE;
    for (long slot = 0; slot < 4; slot++)
    {
        if (unit->unit.weapon_object_indices[slot] == deleted_object_index)
        {
            if (slot == unit->unit.current_weapon_set.weapon_indices[0])
            {
                current_weapon_deleted = true;
                unit->unit.current_weapon_set.weapon_indices[0] = NONE;
            }
            if (slot == unit->unit.current_weapon_set.weapon_indices[1])
                unit->unit.current_weapon_set.weapon_indices[1] = NONE;
            short inventory_index = (short)slot;
            // match: 0x120bc8: volatile header reload makes the slot-clearing stwx take the slot offset first
            unit_datum *inventory_unit = (unit_datum *)((s_object_header *)*(char *volatile *)&object_header_data->data)
                [DATUM_INDEX_TO_ABSOLUTE_INDEX(unit_index)].datum;
            inventory_unit->unit.weapon_object_indices[inventory_index] = NONE;
            ::simulation_action_object_update(unit_index,
                (1 << (inventory_index + 22)) | (1 << (inventory_index + 18)));
            unit_inventory_cycle_weapon_set_identifier(unit_index);
        }
    }
    if (current_weapon_deleted && unit->unit.current_weapon_set.indices[0] == 0xff)
        unit->unit.desired_weapon_set.indices[0] =
            unit_weapon_next_index(unit_index, NONE, (signed char)unit->unit.current_weapon_set.indices[0], 0);
    if (unit->unit.equipment_object_index == deleted_object_index)
    {
        unit->unit.equipment_object_index = NONE;
        unit->unit.equipment_pickup_time = NONE;
    }
    if (unit->unit.predicted_vehicle_index == deleted_object_index)
    {
        unit->unit.predicted_vehicle_index = NONE;
        unit->unit.predicted_vehicle_seat_index = NONE;
    }
    unit_datum *dialogue_unit = unit_get(unit_index);
    s_unit_speech *dialogue =
        (s_unit_speech *)object_header_block_get(dialogue_unit, &dialogue_unit->unit.speech_storage);
    if (dialogue->current.priority > _dialogue_priority_none)
    {
        if (dialogue->current.ai.listener_object_index == deleted_object_index)
            dialogue->current.ai.listener_object_index = NONE;
        if (dialogue->current.ai.information_data.information_type == _ai_information_target_knowledge
            && dialogue->current.ai.information_data.target_knowledge.object_index == deleted_object_index)
            dialogue->current.ai.information_data.target_knowledge.object_index = NONE;
    }
    unit_datum *action_unit = unit_get(unit_index);
    s_action_state *action = (s_action_state *)object_header_block_get(action_unit, &action_unit->unit.action);
    if (action->throw_object_index == deleted_object_index)
    {
        action->throw_object_index = NONE;
        action->throw_type_index = NONE;
    }
    if (action->smash_object_index == deleted_object_index)
        action->smash_object_index = NONE;
}

// 0xd84b0 natural source
// @address 0xe8300 ?unit_inventory_drop_weapon@@YAXJFW4e_unit_drop_type@@_N@Z
void unit_inventory_drop_weapon(long unit_index, short inventory_index, e_unit_drop_type drop_type, bool desire_new_weapon)
{
    unit_datum *unit = unit_get(unit_index);
    long weapon_index = unit->unit.weapon_object_indices[inventory_index];
    if (weapon_index != NONE)
    {
        if (game_simulation::game_is_predicted())
        {
            drop_type = _unit_drop_type_delete;
        }
        else
        {
            bool useful = true;
            if (weapon_is_depleted(weapon_index))
                useful = false;
            if (!useful)
            {
                drop_type = _unit_drop_type_delete;
            }
            else if (game_globals->options.game_mode == _game_mode_multiplayer && !weapon_can_be_fired(weapon_index) && !weapon_can_be_dual_wielded(weapon_index))
            {
                drop_type = _unit_drop_type_delete;
            }
        }
        unit_inventory_set_weapon_index(unit_index, inventory_index, NONE, drop_type);
        for (long i = 0; i < 2; i++)
        {
            if (inventory_index == unit->unit.desired_weapon_indices[i])
            {
                if (desire_new_weapon)
                    unit->unit.desired_weapon_indices[i] = (signed char)unit_weapon_next_index(unit_index, -1,
                        unit->unit.current_weapon_indices[i], 0);
                else
                    unit->unit.desired_weapon_indices[i] = NONE;
            }
        }
    }
}

// 0x322390 natural source
// @address 0x3381d8 ?unit_notify_of_tracking_or_locking@@YAXJJF@Z
static __forceinline void units_player_notify_of_tracking_or_locking(long player_index, short flags)
{
    if (game_simulation::game_is_predicted())
        return;
    if ((flags & FLAG(_unit_tracking_silent_bit)))
        return;
    player_datum *player = player_get(player_index);
    int ticks = (int)game_seconds_to_ticks_round(0.666f);
    if (((flags >> _unit_tracking_locked_bit) & 1))
    {
        player->locked_target_timer = ticks;
        return;
    }
    if (!((flags >> _unit_tracking_locking_bit) & 1))
        return;
    player->tracked_target_timer = ticks;
}
void unit_notify_of_tracking_or_locking(long unit_index, long tracking_object_index, short flags)
{
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.player_index != NONE)
    {
        units_player_notify_of_tracking_or_locking(unit->unit.player_index, flags);
    }
    else
    {
        long actor_index = unit->unit.actor_index;
        if (actor_index != NONE)
            actor_stimulus_tracking_or_locking(actor_index, tracking_object_index, flags);
    }
    long child_index = unit->object.first_child_object_index;
    while (child_index != NONE)
    {
        unit_datum *child = unit_get(child_index);
        if (((1 << child->object.object_type) & _object_mask_unit) != 0)
            unit_notify_of_tracking_or_locking(child_index, tracking_object_index, flags);
        child_index = child->object.next_object_index;
    }
}

/* ---- 0x327440: is the unit unaware of a stimulus from the given direction? ---- */
// @address 0x7bdb18 k_unit_unsuspecting_angle
float k_unit_unsuspecting_angle = 1.30899692f;

static __forceinline bool units_actor_is_unsuspecting(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor->state_mode == _actor_mode_asleep)
    {
        result = true;
    }
    else if (actor->not_sleeping_ticks >= 0)
    {
        if (actor->not_sleeping_ticks < game_seconds_to_ticks_round(0.2f))
        {
            result = true;
        }
    }
    return result;
}
// @address 0x33d290 unit_unsuspecting
bool unit_unsuspecting(long unit_index, const real_point3d *attacker_position, const real_vector3d *attacker_direction)
{
    unit_datum *unit = (unit_datum *)object_try_and_get_and_verify_type(unit_index, _object_mask_unit);
    bool result = false;
    if (unit != 0 && unit->object.object_type == _object_type_biped)
    {
        unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
        if ((definition->flags_high & 1) == 0)
        {
            if (unit->unit.actor_index != NONE && units_actor_is_unsuspecting(unit->unit.actor_index))
            {
                result = true;
            }
            else
            {
                real_point3d body_position;
                unit_get_body_position(unit_index, &body_position);
                real_vector2d to_point;
                vector_from_points2d(&body_position.xy, &attacker_position->xy, &to_point);
                real_vector2d facing = unit->unit.facing;
                if (normalize2d(&to_point) != 0.0f)
                {
                    if (normalize2d(&facing) != 0.0f)
                    {
                        float dot = facing.i * to_point.i + to_point.j * facing.j;
                        float limit = (float)cos(k_unit_unsuspecting_angle);
                        result = dot < -limit;
                    }
                }
            }
        }
    }
    return result;
}

// 0x327738 natural source
// @address 0x33d588 ?unit_can_see_point@@YA_NJPBTreal_point3d@@M@Z
// @address 0xaa368 ?first_person_camera_deterministic@@YAXJPATreal_point3d@@PATreal_vector3d@@@Z
bool unit_can_see_point(long unit_index, const real_point3d *point, float theta)
{
    bool result = false;
    if (unit_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        real_point3d position;
        real_vector3d forward;
        real_vector3d direction;
        if (unit->unit.player_index != NONE)
            first_person_camera_deterministic(unit_index, &position, &forward);
        else
        {
            unit_get_head_position(unit_index, &position);
            forward = unit->unit.looking_vector;
        }
        // match: 0x33d588: restrict on the target pointer preserves the direction schedule
        const real_point3d *__restrict target = point;
        vector_from_points3d(&position, target, &direction);
        normalize3d(&direction);
        float dot = dot_product3d(&forward, &direction);
        if (dot > (float)cos(theta))
            result = true;
    }
    return result;
}

// @address 0x343dc8 unit_correct_backpack_weapon_state
extern "C" void unit_correct_backpack_weapon_state(long unit_index)
{
    if (!game_simulation::game_is_predicted())
    {
        unit_datum *unit = unit_get(unit_index);
        for (long i = 0; i < 4; i++)
        {
            long weapon_index = unit->unit.weapon_object_indices[i];
            if (weapon_index != NONE
                && unit->unit.current_weapon_indices[_unit_weapon_set_primary] != NONE
                && i != unit->unit.current_weapon_indices[_unit_weapon_set_primary]
                && i != unit->unit.current_weapon_indices[_unit_weapon_set_secondary]
                && i != unit->unit.desired_weapon_indices[_unit_weapon_set_primary]
                && i != unit->unit.desired_weapon_indices[_unit_weapon_set_secondary]
                && ::weapon_is_support_weapon_or_must_be_readied(weapon_index))
                unit_inventory_drop_weapon(unit_index, (short)i, _unit_drop_type_default, false);
        }
    }
}

// @address 0xe8fc0 ?unit_get_best_seat_entrance_animation@@YAJJJFPATreal_point3d@@0@Z
// match: 0xe8fc0: time-favoring optimization preserves the entrance-animation frame layout
#pragma optimize("t", on)
long unit_get_best_seat_entrance_animation(long unit_index, long parent_unit_index, short seat_index, real_point3d *seat_marker_pos, real_point3d *animation_start_pos)
{
    float best_distance = 3.4028234e+38f;
    s_object_header *headers = (s_object_header *)object_header_data->data;
    long seat_offset = (long)seat_index * 228L;
    unit_definition *definition = (unit_definition *)tag_get(0,
        ((unit_datum *)headers[datum_index_to_absolute_index(parent_unit_index)].datum)->object.definition_index);
    unit_seat *seats = definition->seats.begin();
    unit_seat *seat = (unit_seat *)((char *)seats + seat_offset);
    unit_datum *actor_unit = (unit_datum *)headers[datum_index_to_absolute_index(unit_index)].datum;
    // match: 0xe8fc0: value range assumption guides branch lowering
    __assume(unit_index != NONE);
    bool flag = !FLAG_TEST(seat->flags, _unit_seat_allows_weapons_bit);
    object_marker marker;
    long best = NONE;
    if (internal_object_get_markers_by_string_id(parent_unit_index, seat->marker, &marker, 1, false) != 0)
    {
        if (seat_marker_pos)
            *seat_marker_pos = marker.matrix.position;
        for (long state_index = 0; state_index < 5; state_index++)
        {
            real_matrix4x3 seat_matrix;
            if (unit_animation_build_root_matrix_by_seat_and_state(unit_index, seat->label,
                    unit_vehicle_enter_animation_names[state_index], flag, 1, &seat_matrix))
            {
                real_matrix4x3 result;
                matrix4x3_multiply(&marker.matrix, &seat_matrix, &result);
                float distance = distance_squared3d(&actor_unit->object.bounding_sphere_center, &result.position);
                if (distance < best_distance || best == NONE)
                {
                    best = unit_vehicle_enter_animation_names[state_index];
                    best_distance = distance;
                    if (animation_start_pos)
                        *animation_start_pos = result.position;
                }
            }
        }
    }
    return best;
}



// @address 0x3410f0 unit_determine_melee_contest
extern "C" void unit_determine_melee_contest(long attacker_unit_index, long damage_definition_index, long clang_damage_definition_index,
    const s_damage_owner *damage_owner, const s_unit_player_melee_damage_target *melee_damage_target, bool *out_contest,
    bool *out_clang_contest)
{
    int unit_data_index;
    s_object_header *header_entry;
    unit_datum *datum;
    s_action_state *seat_base;
    unsigned char synchronized_valid;
    unsigned char clang_valid;
    int defender_effect_index[1];
    int defender_clang_index[1];
    int defender_clang_response[1];
    int defender_response_index[1];
    real_vector3d separation_direction;
    real_point3d attacker_center;
    real_point3d target_head_position;
    unit_data_index = melee_damage_target->object_index;
    synchronized_valid = 0;
    clang_valid = 0;
    if (unit_data_index != NONE)
    {
        header_entry = object_header_get(unit_data_index);
        if (((1 << header_entry->object_type) & _object_mask_biped) != 0)
        {
            if ((unsigned char)action_executing(unit_data_index, _action_melee_player) != 0)
            {
                datum = (unit_datum *)header_entry->datum;
                seat_base = (s_action_state *)((char *)datum + datum->unit.action_offset);
                if (!((unsigned int)seat_base->player_melee_resolved != 0))
                {
                    if (datum->unit.player_index != NONE)
                    {
                        if (!(((biped_datum *)datum)->biped.physics.get_mode() != c_character_physics_component::_mode_melee))
                        {
                            if (((biped_datum *)datum)->biped.physics.get_mode_melee()->get_target_unit_index() == attacker_unit_index)
                                synchronized_valid = 1;
                        }
                        else
                        {
                            object_get_center_of_mass(attacker_unit_index, &attacker_center);
                            unit_get_head_position(unit_data_index, &target_head_position);
                            separation_direction.i = attacker_center.i - target_head_position.x;
                            separation_direction.j = attacker_center.j - target_head_position.y;
                            separation_direction.k = attacker_center.k - target_head_position.z;
                            normalize3d(&separation_direction);
                            if (dot_product3d(&datum->unit.aiming_vector, &separation_direction) > k_real_seven_tenths_storage)
                                synchronized_valid = 1;
                        }
                    }
                }
                if ((unsigned char)synchronized_valid != 0)
                {
                    if (clang_damage_definition_index != NONE)
                    {
                        unit_determine_melee_damage(unit_data_index, seat_base->player_melee_state, (long *)defender_effect_index,
                            (long *)defender_response_index, (long *)defender_clang_index, (long *)defender_clang_response);
                        if (*(int *)defender_effect_index == damage_definition_index
                            && *(int *)defender_clang_index == clang_damage_definition_index)
                            clang_valid = 1;
                    }
                }
            }
        }
    }
    *(unsigned char *)out_contest = synchronized_valid;
    *(unsigned char *)out_clang_contest = clang_valid;
}

// @address 0x33ddf0 ?unit_add_grenade_to_inventory@@YA_NJJ@Z
static __forceinline void units_player_notify_grenade_pickup(long player_index)
{
    long user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (user_index != NONE)
        ((s_player_training_user *)player_training_globals)[user_index].recent_grenade_pickup_timer = (signed char)game_time_globals->tick_rate;
}
bool unit_add_grenade_to_inventory(long unit_index, long equipment_index)
{
    object_datum *equipment = object_get(equipment_index);
    long grenade_index = game_get_grenade_type_index_from_item_defintion(equipment->definition_index);
    unit_datum *unit = unit_get(unit_index);
    bool result = false;
    if (grenade_index != NONE)
    {
        s_game_globals_grenade *definition = ((s_game_globals *)global_game_globals)->grenades.count()
            ? &((s_game_globals *)global_game_globals)->grenades[grenade_index]
            : 0;
        if (unit->unit.grenade_counts[grenade_index] < definition->maximum_count)
        {
            if (unit->unit.player_index != NONE)
                units_player_notify_grenade_pickup(unit->unit.player_index);
            if (!game_simulation::game_is_predicted())
            {
                unit->unit.grenade_counts[grenade_index]++;
                ::simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_grenade_counts_bit));
                simulation_action_pickup_equipment(unit_index, equipment->definition_index);
                if (unit->unit.player_index != NONE)
                    equipment_definition_handle_pickup(unit->unit.player_index, unit_get(equipment_index)->object.definition_index);
                object_delete(equipment_index);
                result = true;
            }
        }
    }
    return result;
}

// @address 0x371d38 unit_play_random_ping
extern "C" void unit_play_random_ping(long unit_index)
{
    if (unit_index == NONE)
        return;
    if ((unsigned char)action_executing(unit_index, _action_custom_animation))
        return;
    if ((unsigned char)unit_is_player_controlled(unit_index))
        return;
    unit_datum *unit = unit_get(unit_index);
    if ((_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1) != 0)
        return;
    if (unit->object.parent_object_index != NONE)
        return;
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    action_request request;
    memset(&request, 0, sizeof(request));
    request.type = _action_ping;
    unsigned long random = random_seed_next(TLS_RANDOM_SEED);
    unsigned long variant_base = random >> 16;
    unsigned short variant = (unsigned short)((variant_base * 10) >> 16);
    request.ping.damage_part = (signed char)variant;
    real_vector3d *direction = &request.ping.incoming_direction;
    *direction = unit->object.forward;
    request.ping.incoming_direction_valid = 1;
    float one = 1.0f;
    if ((_rotl(definition->flags, 32 - _unit_does_not_reorient_during_pings_bit) & 1) == 0) {
        unsigned long sign_random = random_seed_next(TLS_RANDOM_SEED);
        float sign;
        if ((sign_random & 0x80000000) != 0)
            sign = one;
        else
            sign = k_real_constants_minus_one[0];
        direction->i = sign * unit->object.forward.i;
        direction->j = sign * unit->object.forward.j;
        direction->k = sign * unit->object.forward.k;
    } else {
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x371d38: the direction table (0x820361a8) is addressed at +0x3870 off the k_real_constants_minus_one
        // base register held for the -1.0 sign; naming the table loads its own base and swaps r26/r27
        const real_vector3d *table = (const real_vector3d *)&k_real_constants_minus_one[3612];
#else
        const real_vector3d *table = k_random_direction_table;
#endif
        unsigned long index_random = random_seed_next(TLS_RANDOM_SEED);
        short index = (short)(((index_random >> 16) * 1026) >> 16);
        *direction = table[index];
    }
    request.ping.ping_type = _unit_ping_hard;
    if (!action_submit(unit_index, &request))
        return;
    short type_offset = unit->object.animation.offset;
    long animation_offset = unit->unit.animation_storage.offset;
    c_mixing_board_definition *board = 0;
    char *manager = (char *)unit + type_offset;
    unsigned long manager_type = ((c_animation_manager *)manager)->m_mixing_board_definition_index;
    if (manager_type <= 2)
        board = &((c_mixing_board_definition *)g_mixing_board_definition_list)[manager_type];
    c_animation_channel *channel = (c_animation_channel *)(((g_mixing_board_component_sizes[_mixing_board_animation_channel] + 88) << 1) + board->m_component_data[_mixing_board_animation_channel].offset + manager);
    unsigned char valid = (unsigned char)(channel->m_initialized != 0 && channel->m_graph_index != NONE
        && (unsigned short)channel->m_animation_id.m_index < 0x8000);
    if (valid == 0)
        return;
    if ((unsigned char)((const c_animation_channel *)channel)->playing() == 0)
        return;
    unsigned char flag = (unsigned char)((*(unsigned short *)((char *)unit + animation_offset) >> _unit_animation_playing_soft_ping) & 1);
    if (flag == 0)
        return;
    unsigned long rate_random = random_seed_next(TLS_RANDOM_SEED);
    float value = ((float)(rate_random >> 16) * 1.5259022e-05f + one) * 0.5f;
    if (!(value > 0.0001f))
        value = 0.0001f;
    channel->m_playback_speed = value;
}

// 0xc17e8 natural source



// @address 0xd1610 ?unit_clip_vector_to_aiming_screen_bounds@@YA_NJPATreal_vector3d@@_N@Z
bool unit_clip_vector_to_aiming_screen_bounds(long unit_index, real_vector3d *vector, bool use_looking_screen)
{
    bool clipped = false;
    unit_datum *unit = unit_get(unit_index);
    s_unit_animation *animation = (s_unit_animation *)((char *)unit + unit->unit.animation_storage.offset);
    const unit_aiming_screen_bounds *bounds;
    bool enabled;
    if (use_looking_screen)
    {
        bounds = &animation->looking_screen_bounds;
        enabled = animation->flags.test(_unit_animation_looking_with_euler_screen_bit);
    }
    else
    {
        bounds = &animation->aiming_screen_bounds;
        enabled = animation->flags.test(_unit_animation_aiming_with_euler_screen_bit);
    }
    if (enabled)
    {
        real_vector3d relative_forward;
        real_vector3d relative_up;
        ::object_get_orientation(unit_index, &relative_forward, &relative_up);
        if (use_looking_screen)
        {
            real_vector3d relative_left;
            relative_forward = unit->unit.aiming_vector;
            normalize3d(&relative_forward);
            cross_product3d(&relative_up, &relative_forward, &relative_left);
            normalize3d(&relative_left);
            cross_product3d(&relative_forward, &relative_left, &relative_up);
            if (normalize3d(&relative_up) == 0.0f)
            {
                perpendicular3d(&relative_forward, &relative_up);
                normalize3d(&relative_up);
            }
        }
        real_matrix4x3 matrix;
        matrix4x3_from_point_and_vectors(&matrix, &k_real_math_origin3d, &relative_forward, &relative_up);
        normalize3d(&matrix.left);
        real_vector3d relative_vector;
        matrix4x3_inverse_transform_normal(&matrix, vector, &relative_vector);
        real_euler_angles2d relative_aiming_angles;
        euler_angles2d_from_vector3d(&relative_aiming_angles, &relative_vector);
        if (relative_aiming_angles.yaw < bounds->yaw.lower)
        {
            relative_aiming_angles.yaw = bounds->yaw.lower;
            clipped = true;
        }
        else if (relative_aiming_angles.yaw > bounds->yaw.upper)
        {
            relative_aiming_angles.yaw = bounds->yaw.upper;
            clipped = true;
        }
        if (relative_aiming_angles.pitch < bounds->pitch.lower)
        {
            relative_aiming_angles.pitch = bounds->pitch.lower;
            clipped = true;
        }
        else if (relative_aiming_angles.pitch > bounds->pitch.upper)
        {
            relative_aiming_angles.pitch = bounds->pitch.upper;
            clipped = true;
        }
        if (clipped)
        {
            real_vector3d relative_vector;
            vector3d_from_euler_angles2d(&relative_vector, &relative_aiming_angles);
            matrix4x3_transform_normal(&matrix, &relative_vector, vector);
        }
    }
    return clipped;
}

// @address 0x33d6f0 ?unit_detach_from_parent@@YAXJ@Z
void unit_detach_from_parent(long object_index)
{
    unit_datum *unit = unit_get(object_index);
    if (unit->object.parent_object_index != -1) {
        if (unit->unit.parent_seat_index != -1) {
            c_motor_request request;
            request.setup_exit(_action_none, false, false, false, true);
            request.set_force(true);
            e_motor_result motor_result = motor_system_submit(object_index, &request);
            // March units.cpp:6864 asserts motor_result == _motor_immediate.
        } else {
            real_point3d parent_origin, unit_origin;
            object_get_origin(unit->object.parent_object_index, &parent_origin);
            object_get_origin(object_index, &unit_origin);
            real_vector3d direction = {unit_origin.x - parent_origin.x, unit_origin.y - parent_origin.y, unit_origin.z - parent_origin.z};
            if (normalize3d(&direction) == 0.0f) direction = unit->object.forward;
            real_vector3d separation = {direction.i * 0.6f, direction.j * 0.6f, direction.k * 0.6f};
            object_detach_immediate(object_index);
            real_point3d position = unit->object.relative_position;
            s_location location;
            for (short i = 0; i < 150; ++i) {
                scenario_location_from_point(&location, &position);
                if (location.cluster_reference.bsp_index != -1) break;
                position.z += 0.05f;
            }
            const real_vector3d *old_velocity = &unit->object.translational_velocity;
            real_vector3d velocity = {old_velocity->i + separation.i, old_velocity->j + separation.j, old_velocity->k + separation.k};
            object_set_position_direct(object_index, &position, 0, 0, 0, false);
            object_set_velocities(object_index, &velocity, global_zero_vector3d);
            object_set_hidden(object_index, false);
        }
    }
}


// @address 0x344548 unit_force_detach_from_parent_object
extern "C" void unit_force_detach_from_parent_object(long unit_index)
{
    if (unit_index != -1)
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->object.parent_object_index != -1)
        {
            motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
            if (unit->unit.parent_seat_index != -1)
                motor_animation_exit_seat_immediate(unit_index, 0, 0, false, 0, 0);
            if (unit->object.parent_object_index != -1)
                object_detach(unit_index);

            s_object_header *header = object_header_get(unit_index);
            if (((1 << header->object_type) & _object_mask_biped) != 0)
            {
                unit_datum *biped = (unit_datum *)header->datum;
                c_motor_program_state *motor = (c_motor_program_state *)((char *)biped + biped->unit.motor_offset);
                if (motor->m_program_type != _motor_program_biped_airborne)
                    motor->set_program(unit_index, _motor_program_biped_airborne);
            }
        }
    }
}



static __forceinline void units_object_flags_set(unsigned long *flags, long bit, bool value)
{
    if (value)
        *flags |= 1UL << bit;
    else
        *flags &= ~(1UL << bit);
}


// @address 0xb1db8 ?unit_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool unit_new(long unit_index, object_placement_data *placement, bool *out_of_memory)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool success = true;
    unit->unit.equipment_object_index = NONE;
    unit->unit.equipment_pickup_time = NONE;
    memset(unit->unit.weapon_object_indices, NONE, sizeof(unit->unit.weapon_object_indices));
    unit->unit.desired_weapon_set_identifier = 0;
    unit->unit.weapon_set_identifier = 0;
    unit->unit.desired_weapon_index = -1;
    unit->unit.current_weapon_index = -1;
    unit->unit.desired_weapon_indices[_unit_weapon_set_secondary] = -1;
    unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = -1;
    unit->unit.current_grenade_index = -1;
    unit->unit.desired_grenade_index = -1;
    unit->unit.current_zoom_level = -1;
    unit->unit.desired_zoom_level = -1;
    unit->unit.player_index = NONE;
    unit->unit.last_player_index = NONE;
    unit->unit.actor_index = NONE;
    unit->unit.simulation_actor_index = NONE;
    unit->unit.parent_seat_index = -1;
    unit->unit.motion_control_unit_index = NONE;
    unit->unit.weapon_control_unit_index = NONE;
    unit->unit.predicted_vehicle_index = NONE;
    unit->unit.predicted_seat_index = -1;
    unit->unit.predicted_player_index = NONE;
    unit->unit.predicted_simulation_actor_index = NONE;
    unit->unit.predicted_simulation_actor_squad_index = NONE;
    unit->unit.predicted_simulation_actor_fire_team_index = NONE;
    unit->unit.predicted_simulation_actor_starting_location_index = NONE;
    unit->unit.control_context_identifier = 0;
    unit->unit.persistent_control_timer = 0;
    unit->unit.delayed_damage_category = _damage_category_none;
    unit->unit.delayed_damage_timer = 0;
    unit->unit.delayed_damage_peak = 0.0f;
    unit->unit.delayed_damage_owner_object_index = NONE;
    unit->unit.time_of_death = NONE;
    unit->unit.last_vehicle_index = NONE;
    unit->unit.game_time_at_last_vehicle_exit = NONE;
    unit->unit.impulse_vehicle_from_seat_ticks = 0;
    unit->unit.fake_squad_index = -1;
    unit->unit.flaming_death_attacker_object_index = NONE;
    unit->unit.killing_spree_count = 0;
    unit->unit.killing_spree_last_time = NONE;
    unit->unit.left_eye_node = -1;
    unit->unit.right_eye_node = -1;
    unit->unit.boost_time = 0.0f;
    unit->unit.boost_dead_time = 0.0f;
    unit->unit.last_enemies_moving_nearby_tick = NONE;
    unit->unit.last_damaged_tick = NONE;
    unit->unit.last_in_soft_kill_volume_time = NONE;
    unit->unit.last_in_phantom_volume_time = NONE;
    unit->unit.active_camouflage_maximum = 1.0f;
    unit->unit.last_seat_acceleration_reset_from_warping_time = NONE;
    aim_assist_targeting_clear(&unit->unit.aim_assist_data);
    for (unsigned long i = 0; i < 4; ++i)
    {
        unit->unit.attackers[i].game_time_stamp = NONE;
        unit->unit.attackers[i].damage_inflicted = 0.0f;
        unit->unit.attackers[i].damage_owner_object_index = NONE;
        unit->unit.attackers[i].damage_owner_player_index = NONE;
        unit->unit.attacker_damage_reporting_infos[i] = 0;
    }
    success = success && object_has_animation_manager(unit_index);
    if (success)
    {
        success = success && ::object_header_block_allocate(unit_index, 0x3f8, 68, 2);
        success = success && ::object_header_block_allocate(unit_index, 0x3fc, 92, 2);
        if (success)
        {
            unit = unit_get(unit_index);
            s_units_new_animation_state *animation = (s_units_new_animation_state *)((char *)unit + unit->unit.animation_storage.offset);
            animation->last_animation_index = NONE;
            unit_animation_reset(unit_index);
            s_units_new_dialogue_state *dialogue = (s_units_new_dialogue_state *)((char *)unit + unit->unit.speech_storage_offset);
            dialogue->tag = NONE;
            dialogue->last_sound_index = NONE;
            unit_dialogue_setup(unit_index, 0);
            unit->unit.looking_vector = unit->object.forward;
            unit->unit.desired_looking_vector = unit->unit.looking_vector;
            unit->unit.aiming_vector = unit->object.forward;
            unit->unit.desired_aiming_vector = unit->unit.aiming_vector;
            unit->unit.facing_vector = unit->object.forward;
            unit->unit.desired_animation_seat = _string_id_global__combat;
            if (definition->grenade_type >= 0 && definition->grenade_type < k_unit_grenade_types_count && definition->grenade_count >= 0)
                unit->unit.grenade_counts[definition->grenade_type] = (signed char)definition->grenade_count;
            units_object_flags_set(&unit->object.object_flags, _object_static_lighting_recompute_bit, true);
            unit->unit.team_index = (e_game_team)placement->creator_team_index;
            if (game_is_campaign() && (unit->unit.team_index == _campaign_team_default || unit->unit.team_index == NONE))
                unit->unit.team_index = (e_game_team)definition->default_team;
            motor_animation_set_mode_weapons_and_state(unit_index, _string_id_global__default, _string_id_global__current, _string_id_global__current, _string_id_global__default, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false);
            unit->unit.left_eye_node = (signed char)model_find_node(definition->model.index, _string_id_global__eye_left);
            unit->unit.right_eye_node = (signed char)model_find_node(definition->model.index, _string_id_global__eye_right);
            unit->unit.ai_flags = 0;
            unit->unit.seat_power_valid_flags = 0;
            if (definition->powered_seats.count > 0)
                unit->unit.seat_power_valid_flags = (signed char)((1 << definition->powered_seats.count) - 1);
            if (placement->parent_object_index != NONE)
            {
                long marker = placement->parent_marker;
                if (marker != NONE && marker != _string_id_empty_string
                    && ((1 << object_header_get(placement->parent_object_index)->object_type) & _object_mask_unit) != 0)
                    unit_placement_try_to_put_unit_in_seat_using_marker_name(unit_index, placement->parent_object_index, marker);
            }
        }
        else
            *out_of_memory = true;
    }
    return success;
}
// match: noalias declaration preserves caller live registers

static const float k_melee_impulse_scale = 1.6f;
static const float k_uber_dash_minimum_speed = 4.0f;


static __forceinline bool units_object_damage_flags_test(const unit_datum *object, long bit)
{
    return ((object->object.damage_flags >> bit) & 1) != 0;
}

static __forceinline void machine_try_to_open_with_damage(long machine_index)
{
    _machine_datum *machine = (_machine_datum *)unit_get(machine_index);
    if (((machine->machine_flags.m_storage >> _machine_opened_by_melee_attack_bit) & 1))
        device_set_actual_position(machine_index, 1.0f);
}





static __forceinline void units_set_death_node_acceleration(unit_datum *biped, long node_index, const real_vector3d *acceleration)
{
    c_character_physics_mode_dead_datum *dead = ((biped_datum *)biped)->biped.physics.get_mode_dead();
    dead->m_death_node_index = node_index;
    dead->m_time_of_death_node_acceleration = game_time_get();
    dead->m_death_node_acceleration = *acceleration;
}

/* ---- 0x325f28 unit_damage_aftermath_apply support ---- */
struct effect_vector_field;
// @address 0x3db44 k_units_datamine_multiplayer
// @rdata 0x8203db44..0x8203db50
const char k_units_datamine_multiplayer[] = "multiplayer";
// @rdata-end

static __forceinline bool unit_secondary_skull_test(long flavor)
{
    unsigned long skulls = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_active_secondary_skulls : 0;
    return ((skulls >> flavor) & 1) != 0;
}
static __forceinline void units_object_get_damage_owner(long object_index, s_damage_owner *owner)
{
    *owner = unit_get(object_index)->object.damage_owner;
}

// @address 0x33bd78 ?unit_damage_aftermath_apply@@YAXJPBUs_damage_aftermath_result_data@@@Z
void unit_damage_aftermath_apply(long unit_index, const s_damage_aftermath_result_data *result_data)
{
    unit_datum *unit = unit_get(unit_index);
    s_damage_effect_definition *definition = (s_damage_effect_definition *)tag_get(0, result_data->damage_definition_index);

    bool killed = (result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0;
    float total_damage = result_data->shield_damage + result_data->body_damage;
    if (result_data->special_death_type != _object_damage_aftermath_special_damage_type_headshot || !unit_secondary_skull_test(3)) {
    }
    else {
        long actor_index = unit->unit.actor_index;
        if (actor_index != NONE && datum_get<actor_datum>(actor_data, actor_index)->type == _actor_grunt) {
            s_game_globals *globals = (s_game_globals *)global_game_globals;
            s_game_globals_grenade *grenade;
            if (globals->grenades.count() != 0)
                grenade = &globals->grenades[1];
            else
                grenade = 0;
            _item_definition *item = (_item_definition *)tag_get(0, grenade->item.index);
            s_damage_owner owner;
            units_object_get_damage_owner(unit_index, &owner);
            if (item->detonation_damage_effect.index != NONE) {
                s_damage_data damage_data;
                real_point3d origin;
                object_get_origin(unit_index, &origin);
                damage_data_new(&damage_data, item->detonation_damage_effect.index);
                damage_data.scales[0] = 1.0f;
                damage_data.damage_owner = owner;
                damage_data.damage_reporting_info = _damage_reporting_type_explosion << 2;
                object_get_location(unit_index, &damage_data.location);
                damage_data.epicenter = origin;
                damage_data.origin = origin;
                area_of_effect_cause_damage(&damage_data, NONE, NONE);
            }
            if (chud_globals != NULL && chud_globals->grunt_birthday_party_effect.index != NONE)
                effect_new_from_object(chud_globals->grunt_birthday_party_effect.index, &owner, 0, unit_index, 0.0f, 0.0f, NULL, NULL, _effect_deterministic);
            else
                effect_new_from_object(item->detonation_effect.index, &owner, 0, unit_index, 0.0f, 0.0f, NULL, NULL, _effect_deterministic);
        }
    }
    long flags = (result_data->flags >> _object_damage_aftermath_any_damage_dealt_bit) & 1;
    long player_index = unit_get(unit_index)->unit.player_index;
    long user_index = NONE;
    while (true) {
        if (player_index != NONE)
            user_index = player_mapping_get_next_output_user(player_index, user_index);
        if (user_index == NONE)
            break;
        real_vector3d direction = result_data->direction;
        if (!((result_data->flags >> _object_damage_aftermath_area_of_effect_bit) & 1)) {
            long owner_object = result_data->damage_owner_object_index;
            if (owner_object != NONE && owner_object != unit_index) {
                real_point3d gun_position;
                void *object = object_try_and_get_and_verify_type(owner_object, NONE);
                if (object != NULL && (((1 << ((unit_datum *)object)->object.object_type) & _object_mask_unit) != 0)
                    && unit_get_gun_position(owner_object, true, &gun_position)) {
                    vector_from_points3d(&gun_position, &observer_get_globals()->observers[user_index].result.position, &direction);
                    normalize3d(&direction);
                }
            }
        }
        player_effect_start(unit_index, user_index, result_data->damage_definition_index, (const s_damage_owner *)&result_data->owner_player_index,
            &direction, result_data->scale, result_data->shake_scale, flags, false);
    }
    float health = unit->object.recent_body_damage + unit->object.recent_shield_damage;
    if (health > 0.0f) {
        unit->unit.delayed_damage_category = definition->damage.category;
        long timer_ticks = (long)((float)game_time_globals->tick_rate * 1.5f + 0.5f);
        unit->unit.delayed_damage_timer = (short)timer_ticks;
        if (unit->unit.delayed_damage_peak > health)
            health = unit->unit.delayed_damage_peak;
        unit->unit.delayed_damage_peak = health;
        if (result_data->damage_owner_object_index != NONE)
            unit->unit.delayed_damage_owner_object_index = result_data->damage_owner_object_index;
    }
    if (result_data->body_damage > 0.0f || result_data->shield_damage > 0.0f)
        unit_active_camouflage_ding(unit_index, definition->damage.active_camouflage_damage, 0.0f);
    bool submitted = false;
    if (result_data->ping_type > _unit_ping_none) {
        action_request request;
        memset(&request, 0, sizeof(request));
        request.type = _action_ping;
        request.ping.damage_part = (signed char)result_data->body_part;
        request.ping.incoming_direction = result_data->direction;
        request.ping.incoming_direction_valid = 1;
        request.ping.ping_type = (signed char)result_data->ping_type;
        submitted = action_submit(unit_index, &request);
    }
    if (!submitted && killed)
        motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
    long owner_player = result_data->owner_player_index;
    long damage_owner_object = result_data->damage_owner_object_index;
    long unit_player = unit->unit.player_index;
    bool has_player = unit_player != NONE;
    bool valid_owner = owner_player != NONE && unit_player != NONE;
    if (valid_owner && result_data->shield_damage + result_data->body_damage > 0.0001f)
        game_engine_player_damaged_player(owner_player, damage_owner_object, unit_player, (result_data->flags >> _object_damage_aftermath_damaged_by_friendly_bit) & 1);
    if (game_globals->options.game_mode == _game_mode_campaign && has_player && game_is_cooperative()) {
        c_player_in_game_iterator iterator;
        iterator.begin();
        long waypoint_index = 0;
        while (iterator.next()) {
            if (iterator.get_index() == unit_player)
                player_navpoint_data_set_action(&c_chud_manager::x_persistent_global_data->m_campaign_player_navpoint_data[waypoint_index], _player_navpoint_action_taking_damage);
            waypoint_index++;
        }
    }
    if (result_data->owner_player_index != NONE || result_data->damage_owner_object_index != NONE)
        unit_record_damage(unit_index, total_damage, definition->damage.category, killed, result_data->owner_player_index,
            (e_game_team)result_data->owner_team, result_data->damage_owner_object_index, result_data->damage_reporting_info);
    if (!((result_data->flags >> _object_damage_aftermath_silent_bit) & 1) &&
        ((result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) || result_data->body_damage > 0.0f || result_data->shield_damage > 0.0f))
        unit_make_damage_sound(unit_index, result_data->damage_definition_index, killed, ((result_data->flags >> _object_damage_aftermath_killed_instantly_bit) & 1) != 0,
            unit->object.current_body_damage, unit->object.current_shield_damage);
    if (result_data->body_damage > 0.0f || result_data->shield_damage > 0.0f)
        unit_unzoom(unit_index, false);
    long owner_object = result_data->damage_owner_object_index;
    void *try_object = object_try_and_get_and_verify_type(owner_object, _object_mask_unit);
    if (unit->unit.actor_index != NONE || unit->unit.player_index != NONE
        || (try_object != NULL && ((unit_datum *)try_object)->unit.actor_index != NONE)) {
        short material = definition->damage.category;
        switch ((result_data->damage_reporting_info >> 2) - _damage_reporting_type_banshee) {
        case _damage_reporting_type_banshee - _damage_reporting_type_banshee:
        case _damage_reporting_type_ghost - _damage_reporting_type_banshee:
        case _damage_reporting_type_mongoose - _damage_reporting_type_banshee:
        case _damage_reporting_type_scorpion - _damage_reporting_type_banshee:
        case _damage_reporting_type_spectre_driver - _damage_reporting_type_banshee:
        case _damage_reporting_type_warthog_driver - _damage_reporting_type_banshee:
        case _damage_reporting_type_wraith - _damage_reporting_type_banshee:
        case _damage_reporting_type_wraith_antiinfantry - _damage_reporting_type_banshee:
        case _damage_reporting_type_tank - _damage_reporting_type_banshee:
            if ((result_data->damage_reporting_info & 3) == _damage_reporting_modifier_collision_damage)
                material = _damage_category_vehicle;
            break;
        default:
            break;
        }
        if (killed) {
            if (ai_globals->ai_initialized_for_map)
                ((void (*)(long, long, short))ai_handle_death)(unit_index, owner_object, material);
        }
        else if (!(bool)(_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1)) {
            ai_handle_damage(unit_index, owner_object, material, result_data->flags, total_damage, &result_data->direction, false);
        }
    }
    bool simulated = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        simulated = true;
    if (!simulated && unit->unit.actor_index != NONE && ((result_data->flags >> _object_damage_aftermath_area_of_effect_bit) & 1) && result_data->area_of_effect_distance < definition->ai_stun_radius) {
        float radius = definition->ai_stun_radius;
        float stun = (radius - result_data->area_of_effect_distance) / radius
            * (definition->ai_stun_bounds.upper - definition->ai_stun_bounds.lower) + definition->ai_stun_bounds.lower;
        ai_handle_stun(unit_index, stun, &result_data->direction);
    }
    if (unit->unit.player_index != NONE) {
        float response = definition->damage.stun;
        if (response > 0.0f && game_globals->options.game_mode == _game_mode_multiplayer) {
            s_game_globals_player_information *info = (s_game_globals_player_information *)tag_block_get_element_with_size(
                &((s_game_globals *)global_game_globals)->player_information, 0, sizeof(s_game_globals_player_information));
            float scale = result_data->scale;
            float stun_increment = scale * response;
            float maximum_stun = definition->damage.maximum_stun * scale;
            if (stun_increment < 0.0f)
                stun_increment = 0.0f;
            if (maximum_stun < 0.0f)
                maximum_stun = 0.0f;
            if (maximum_stun >= 1.0f)
                maximum_stun = 1.0f;
            if (unit->unit.movement_stun < maximum_stun) {
                unit->unit.movement_stun += stun_increment;
                if (unit->unit.movement_stun > maximum_stun)
                    unit->unit.movement_stun = maximum_stun;
            }
            short a = (short)game_seconds_to_ticks_round(definition->damage.stun_time);
            short b = (short)game_seconds_to_ticks_round(info->minimum_stun_time);
            short c = (short)game_seconds_to_ticks_round(info->maximum_stun_time);
            if (unit->unit.movement_stun_ticks < b)
                unit->unit.movement_stun_ticks = b;
            unit->unit.movement_stun_ticks += a;
            if (unit->unit.movement_stun_ticks > c)
                unit->unit.movement_stun_ticks = c;
        }
    }
    if (((result_data->flags >> _object_damage_aftermath_emp_bit) & 1)) {
        bool shielded = true;
        if (result_data->shield_damage == 0.0f)
            shielded = false;
        unit_respond_to_emp(unit_index, shielded);
    }
    if (killed) {
        if (game_globals->options.game_mode == _game_mode_multiplayer) {
            bool authoritative = false;
            if (game_globals->options.game_simulation == _game_simulation_distributed_client)
                authoritative = true;
            if (!authoritative) {
                long player = unit->unit.player_index;
                if (player != NONE) {
                    player_datum *p = (player_datum *)datum_try_and_get(player_data, player);
                    if (p != NULL && p->unit_index != NONE) {
                        c_datamine mine(0, "death", 2, "units", k_units_datamine_multiplayer);
                        data_mine_add_player_death_with_killer_data(&mine, p->unit_index, result_data);
                    }
                }
            }
        }
        if (game_globals->options.game_mode == _game_mode_campaign) {
            if (unit->unit.actor_index != NONE)
                data_mine_insert_sp_actor_death(unit_index, result_data);
            if (unit->unit.player_index != NONE && unit_index != NONE) {
                c_datamine mine(0, "death", 2, "units", "campaign");
                data_mine_add_player_death_with_killer_data(&mine, unit_index, result_data);
            }
        }
        unit_died(unit_index, (short)result_data->node_index, &result_data->direction, false, (result_data->flags >> _object_damage_aftermath_object_destroyed_bit) & 1);
    }
}

// @address 0x3442b0 ?unit_perform_detach_and_damage@@YAXJJ@Z
void unit_perform_detach_and_damage(long unit_index, long vehicle_index)
{
    unit_definition *definition = (unit_definition *)tag_get(0, unit_get(vehicle_index)->object.definition_index);
    if (definition->exit_and_detach_weapon.index != NONE)
    {
        object_placement_data placement;
        object_placement_data_new(&placement, definition->exit_and_detach_weapon.index, unit_index, 0);
        long weapon_index = object_new(&placement);
        if (weapon_index != NONE)
            unit_add_weapon_to_inventory(unit_index, weapon_index, _unit_add_weapon_silently);
    }
    if (definition->exit_and_detach_damage.index != NONE)
    {
        s_damage_data damage_data;
        damage_data_new(&damage_data, definition->exit_and_detach_damage.index);
        damage_compute_damage_owner_from_object_index(unit_index, &damage_data.damage_owner);
        object_cause_damage_simple(&damage_data, vehicle_index);
    }
}

// @address 0x342228 ?unit_cause_player_melee_damage@@YAXJJPBUs_damage_owner@@PBUs_unit_player_melee_damage_target@@@Z
void unit_cause_player_melee_damage(
    long unit_index, long damage_definition_index, const s_damage_owner *damage_owner, const s_unit_player_melee_damage_target *damage_target)
{
    unit_datum *unit = unit_get(unit_index);
    s_damage_data damage_data;
    damage_data_new(&damage_data, damage_definition_index);
    damage_data.damage_reporting_info = damage_target->damage_reporting_info;
    damage_data.damage_creating_object_index = unit_index;
    if (damage_target->disable_death)
        damage_data.flags |= FLAG(_damage_suppress_death_bit);
    else
        damage_data.flags &= ~FLAG(_damage_suppress_death_bit);
    damage_data.flags |= (FLAG(_damage_area_effect_damage_targets_bit) | FLAG(_damage_is_player_melee_damage_bit));
    damage_data.flags |= FLAG(_damage_area_of_effect_bit);
    damage_data.location = unit->object.location;
    damage_data.damage_owner = *damage_owner;
    damage_data.origin = damage_target->impact_point;
    damage_data.epicenter = unit->object.bounding_sphere_center;
    damage_data.direction = unit->unit.aiming_vector;
    damage_data.aoe_force_direction = unit->unit.aiming_vector;
    damage_data.scales[0] = damage_target->scale;
    damage_data.global_material_type = damage_target->global_material_type;
    damage_data.secret_melee_material_index = damage_target->object_material_index;
    if (damage_target->object_index != NONE)
    {
        unit_datum *target = unit_get(damage_target->object_index);
        bool was_dead = units_object_damage_flags_test(target, _object_dead_bit);
        if (target->object.object_type == _object_type_machine)
            machine_try_to_open_with_damage(damage_target->object_index);
        object_cause_damage_simple(&damage_data, damage_target->object_index);
        if (!was_dead && !damage_target->disable_death && units_object_damage_flags_test(target, _object_dead_bit) &&
            ((1 << object_header_get(damage_target->object_index)->object_type) & _object_mask_biped))
        {
            target = unit_get(damage_target->object_index);
            bool uber_dash = false;
            if (((1 << object_header_get(unit_index)->object_type) & _object_mask_biped))
            {
                unit_datum *attacker = unit_get(unit_index);
                uber_dash = ((biped_datum *)attacker)->biped.physics.m_mode == c_character_physics_component::_mode_melee
                    && (*(unsigned long *)((biped_datum *)attacker)->biped.physics.m_character_physics_mode_datum_buffer & 1);
            }
            if (((biped_datum *)target)->biped.physics.m_mode == c_character_physics_component::_mode_dead)
            {
                real_vector3d velocity;
                object_get_velocities(unit_index, &velocity, 0);
                real_vector3d direction = velocity;
                real_vector3d impulse;
                if (dot_product3d(&velocity, &unit->unit.aiming_vector) > 0.0001f && normalize3d(&direction) != 0.0f)
                {
                    impulse = velocity;
                    point_from_line3d(&impulse, &direction, k_melee_impulse_scale, &impulse);
                }
                else
                {
                    scale_vector3d(&unit->unit.aiming_vector, k_melee_impulse_scale, &impulse);
                }
                // match: 0x342228: measuring the copy starts the squared length with j*j at 0x32cac0 and adds i*i last.
                const real_vector3d unnormalized_impulse = impulse;
                if (uber_dash && magnitude_squared3d(&unnormalized_impulse) < k_uber_dash_minimum_speed * k_uber_dash_minimum_speed)
                {
                    normalize3d(&impulse);
                    scale_vector3d(&impulse, k_uber_dash_minimum_speed, &impulse);
                }
                target->unit.special_death_type = _object_damage_aftermath_special_damage_type_melee;
                units_set_death_node_acceleration(target, 0, &impulse);
            }
        }
    }
    else if (damage_target->breakable_surface_set_index != NONE)
    {
        breakable_surface_damage(damage_target->structure_bsp_index, damage_target->instanced_geometry_instance_index,
            damage_target->breakable_surface_set_index, damage_target->breakable_surface_index, &damage_data,
            damage_target->surface_index);
    }
}

// @address 0x344628 unit_resolve_melee_attack
extern "C" void unit_resolve_melee_attack(long unit_index, long damage_definition_index, long clang_damage_definition_index,
    const s_damage_owner *damage_owner, const s_unit_player_melee_damage_target *input_damage_target, bool melee_contest, bool clang_contest)
{
    s_object_header *headers = (s_object_header *)object_header_data->data;
    unit_datum *unit = (unit_datum *)headers[datum_index_to_absolute_index(unit_index)].datum;
    if (melee_contest && !game_simulation::game_is_predicted())
    {
        s_unit_player_melee_damage_target target = *input_damage_target;
        long target_index = target.object_index;
        bool damage_resolved = false;
        unit_datum *target_unit = unit_get(target_index);
        s_action_state *action = (s_action_state *)((char *)target_unit + target_unit->unit.action_offset);
        action->player_melee_resolved = 1;
        action->last_player_melee_resolved_time = game_time_get();
        long melee_type = action->player_melee_state;
        unit_set_player_melee_suppression(target_index, units_max(0, action->player_melee_end_tick - action->player_melee_tick));
        long target_damage_effect_index;
        long target_unknown;
        long target_clang_effect_index;
        long target_clang_unknown;
        unit_determine_melee_damage(target_index, melee_type, &target_damage_effect_index, &target_unknown, &target_clang_effect_index,
            &target_clang_unknown);
        s_damage_owner target_damage_owner;
        damage_compute_damage_owner_from_object_index(target_index, &target_damage_owner);
        long effect_index = clang_contest ? clang_damage_definition_index : damage_definition_index;
        long target_effect_index = clang_contest ? target_clang_effect_index : target_damage_effect_index;
        if (effect_index != NONE)
        {
            target.disable_death = true;
            unit_cause_player_melee_damage(unit_index, effect_index, damage_owner, &target);
        }
        if (target_effect_index != NONE)
        {
            target.disable_death = true;
            target.object_index = unit_index;
            unit_cause_player_melee_damage(target_index, target_effect_index, &target_damage_owner, &target);
        }
        if (target_unit->object.body_vitality <= 0.0f || unit->object.body_vitality <= 0.0f)
        {
            bool unit_survives = false;
            bool target_attacks = false;
            bool target_survives = false;
            bool unit_attacks = false;
            if (target_unit->object.body_vitality > 0.0f || unit->object.body_vitality > 0.0f)
            {
                if (target_unit->object.body_vitality <= 0.0f)
                    unit_attacks = true;
                else
                    target_attacks = true;
            }
            else if (clang_contest)
            {
                unit_survives = true;
                target_survives = true;
            }
            else
            {
                // TU2: from determinism version 2 on, two near-equal melees (vitality within 0.59) trade: both attack,
                // neither survives. Version 1 (and 3) keep the retail rule; the higher vitality wins.
                long determinism_version = game_globals->options.determinism_version;
                bool compare_vitality = false;
                if (determinism_version == 1 || determinism_version == 3)
                {
                    compare_vitality = true;
                }
                else if (determinism_version == 2 || determinism_version > 3)
                {
                    real vitality_difference = unit->object.body_vitality - target_unit->object.body_vitality;
                    if (fabsf(vitality_difference) >= 0.59f)
                    {
                        compare_vitality = true;
                    }
                    else
                    {
                        unit_attacks = true;
                        target_attacks = true;
                    }
                }
                if (compare_vitality)
                {
                    bool unit_wins = unit->object.body_vitality >= target_unit->object.body_vitality;
                    if (unit_wins)
                    {
                        unit_survives = true;
                        unit_attacks = true;
                    }
                    else
                    {
                        target_survives = true;
                        target_attacks = true;
                    }
                }
            }
            if (unit_survives)
                unit->object.body_vitality = 0.0001f;
            if (target_survives)
                target_unit->object.body_vitality = 0.0001f;
            if (target_attacks && target_effect_index != NONE)
            {
                target.object_index = unit_index;
                target.disable_death = false;
                unit_cause_player_melee_damage(target_index, target_effect_index, &target_damage_owner, &target);
                damage_resolved = true;
            }
            if (unit_attacks && effect_index != NONE)
            {
                target.object_index = target_index;
                target.disable_death = false;
                unit_cause_player_melee_damage(unit_index, effect_index, damage_owner, &target);
                damage_resolved = true;
            }
        }
        if (clang_contest && !damage_resolved)
        {
            long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
            if (weapon_index != NONE)
            {
                struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, 
                    unit_get(weapon_index)->object.definition_index);
                if (definition->melee_clang_effect != NONE)
                {
                    real_point3d unit_camera;
                    real_point3d target_camera;
                    real_point3d midpoint;
                    unit_get_camera_position(unit_index, &unit_camera);
                    unit_get_camera_position(target_index, &target_camera);
                    midpoint.x = (unit_camera.x + target_camera.x) * 0.5f;
                    midpoint.y = (unit_camera.y + target_camera.y) * 0.5f;
                    midpoint.z = (unit_camera.z + target_camera.z) * 0.5f;
                    effect_new_from_point_vector(definition->melee_clang_effect, &midpoint, &unit->unit.aiming_vector,
                        &k_real_math_identity_matrix_storage.up, _match_all_markers, _effect_deterministic, NULL, NULL);
                    simulation_action_unit_melee_clang(definition->melee_clang_effect, &midpoint, &unit->unit.aiming_vector);
                }
            }
        }
    }
    else
    {
        unit_cause_player_melee_damage(unit_index, damage_definition_index, damage_owner, input_damage_target);
    }
}

static __forceinline bool units_seat_predicted(const game_globals_storage *game)
{
    bool result = false;
    if (game->options.game_simulation == _game_simulation_distributed_client) result = true;
    return result;
}
static __forceinline bool units_seat_in_air(long index)
{
    bool result = false;
    if (unit_get(index)->object.object_type == _object_type_biped)
        result = motor_system_in_airborne_state(index);
    return result;
}
static __forceinline float units_seat_pin(float value)
{
    return (value > -1.0f ? value : -1.0f) < 1.0f ? (value > -1.0f ? value : -1.0f) : 1.0f;
}
static __forceinline void units_seat_line(const real_vector3d *p, const real_vector3d *v, float t, real_vector3d *out)
{
    out->i = p->i + v->i * t;
    out->j = p->j + v->j * t;
    out->k = p->k + v->k * t;
}
static __forceinline void units_seat_add(const real_vector3d *a, const real_vector3d *b, real_vector3d *out)
{
    out->i = a->i + b->i; out->j = a->j + b->j; out->k = a->k + b->k;
}
static __forceinline void units_seat_line(const real_vector3d *p, const real_point3d *v, float t, real_vector3d *out)
{
    out->i = p->i + v->x * t;
    out->j = p->j + v->y * t;
    out->k = p->k + v->z * t;
}
static __forceinline void units_seat_add(const real_vector3d *a, const real_point3d *b, real_vector3d *out)
{
    out->i = a->i + b->x; out->j = a->j + b->y; out->k = a->k + b->z;
}
static __forceinline void units_seat_scale(const real_vector3d *a, float scale, real_vector3d *out)
{
    out->i = a->i * scale; out->j = a->j * scale; out->k = a->k * scale;
}
static __forceinline float units_seat_dot(const real_vector3d *a, const real_vector3d *b)
{
    return a->i*b->i + a->j*b->j + a->k*b->k;
}
static __forceinline void units_seat_cross(const real_vector3d *a, const real_vector3d *b, real_vector3d *out)
{
float k = a->i*b->j-a->j*b->i;
float i = a->j*b->k-a->k*b->j;
float j = a->k*b->i-a->i*b->k;
out->i=i; out->j=j; out->k=k;
}
// @address 0x33fa48 ?unit_seat_acceleration_update@@YAXJ@Z
void unit_seat_acceleration_update(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit->unit.m_unit_flags.set(_unit_acceleration_detach_unit_bit, false);
    unit->unit.m_unit_flags.set(_unit_acceleration_prevent_actions_bit, false);
    bool disabled = (bool)((unit->object.damage_flags >> _object_dead_bit) & 1) && !units_seat_in_air(unit_index);
    real_matrix4x3 matrix;
    unit_seat_acceleration parameters;
    real_vector3d value;
    if (unit_get_acceleration_origin_and_data(unit_index, &matrix, &parameters) && !disabled) {
        unit_seat_acceleration *p = (unit_seat_acceleration *)&parameters;
        long cursor = unit->unit.seat_acceleration_memory_index;
        if (unit->unit.m_unit_flags.test(_unit_acceleration_clear_bit)) {
            unit_seat_acceleration_clear(unit_index, &matrix.position);
            unit->unit.m_unit_flags.set(_unit_acceleration_clear_bit, false);
        }
        game_globals_storage *game = game_globals;
        if (game->options.game_mode == _game_mode_multiplayer && unit->unit.last_seat_acceleration_reset_from_warping_time != -1
            && game_time_globals->time-unit->unit.last_seat_acceleration_reset_from_warping_time <= 30)
            unit_seat_acceleration_clear(unit_index, &matrix.position);
        const real_point3d *old = &unit->unit.seat_acceleration_memory[cursor];
        const real_point3d *middle = &unit->unit.seat_acceleration_memory[(cursor+3)%6];
        const real_point3d *current = &matrix.position;
        float period = game_time_globals->tick_length * 3.0f;
        real_vector3d acceleration;
        memcpy(&acceleration, old, sizeof(acceleration));
        units_seat_line(&acceleration, middle, -2.0f, &acceleration);
        units_seat_add(&acceleration, current, &acceleration);
        units_seat_scale(&acceleration, (1.0f/period)*(1.0f/period), &acceleration);
        unit->unit.seat_acceleration_memory[cursor] = matrix.position;
        unit->unit.seat_acceleration_memory_index = (short)((cursor+1)%6);
        real_vector3d left;
        units_seat_cross(&matrix.up, &matrix.forward, &left);
        value.i = units_seat_dot(&acceleration, &matrix.forward) * p->forward_scale;
        value.j = units_seat_dot(&acceleration, &left) * p->side_scale;
        value.k = units_seat_dot(&acceleration, &matrix.up) * p->up_scale;
        float x = fabsf(value.i), y = fabsf(value.j), z = fabsf(value.k);
        float largest = x > (y > z ? y : z) ? x : (y > z ? y : z);
        if (p->action_limit > 0.0f && largest > p->action_limit)
            unit->unit.m_unit_flags.set(_unit_acceleration_prevent_actions_bit, true);
        if (p->attachment_limit > 0.0f && largest > p->attachment_limit && unit->object.parent_object_index != -1
            && unit->unit.parent_seat_index != -1 && units_seat_predicted(game))
            unit->unit.m_unit_flags.set(_unit_acceleration_detach_unit_bit, true);
        value.i = units_seat_pin(value.i); value.j = units_seat_pin(value.j); value.k = units_seat_pin(value.k);
    } else {
        value = *global_zero_vector3d;
    }
    real_vector3d delta;
    subtract_vectors3d(&value, &unit->unit.seat_acceleration, &delta);
    units_seat_line(&unit->unit.seat_acceleration, &delta, 0.2f, &unit->unit.seat_acceleration);
}

// @address 0x33e3a8 ?unit_add_starting_profile_equipment@@YAXJF_N0@Z
void unit_add_starting_profile_equipment(long unit_index, short starting_profile_index, bool reset, bool infinite_supply)
{
    if (unit_index != NONE)
    {
        if (starting_profile_index != NONE)
        {
            scenario_starting_profile *profile = (scenario_starting_profile *)global_scenario->starting_profiles.address + starting_profile_index;
            unit_datum *unit = unit_get(unit_index);
            if (reset)
            {
                unit_delete_all_weapons(unit_index);
                unit->object.shield_vitality = 1.0f;
                unit->object.body_vitality = 1.0f;
                for (long i = 0; i < 4; i++)
                {
                    unit->unit.grenade_counts[i] = 0;
                }
            }
            for (long i = 0; i < 2; i++)
            {
                starting_weapon_info *weapon = &profile->starting_weapons[i];
                if (weapon->weapon.index != NONE)
                {
                    object_placement_data placement;
                    object_placement_data_new(&placement, weapon->weapon.index, unit_index, 0);
                    long placed = ::object_new(&placement);
                    if (placed != NONE)
                    {
                        weapon_datum *placed_datum = (weapon_datum *)object_header_get(placed)->datum;
                        struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, placed_datum->definition_index);
                        if (definition->magazines.count() > 0)
                        {
                            weapon_set_initial_rounds(placed, 0, weapon->rounds_loaded, weapon->rounds_total);
                        }
                        if (infinite_supply)
                        {
                            placed_datum->item.inventory_flags = placed_datum->item.inventory_flags | FLAG(_item_infinite_supply_bit);
                        }
                        if (!unit_add_weapon_to_inventory(unit_index, placed, _unit_add_weapon_silently))
                        {
                            object_delete(placed);
                        }
                    }
                }
            }
            unit->object.shield_vitality = unit->object.shield_vitality - profile->starting_shield_damage;
            unit->object.body_vitality = unit->object.body_vitality - profile->starting_health_damage;
            for (long i = 0; i < 4; i++)
            {
                signed char count = (signed char)(profile->starting_grenade_counts[i] + unit->unit.grenade_counts[i]);
                unit->unit.grenade_counts[i] = (unsigned char)count;
                if (unit->unit.current_grenade_index == NONE && count > 0)
                {
                    unit->unit.current_grenade_index = (signed char)i;
                    unit->unit.desired_grenade_index = (signed char)i;
                }
            }
        }
    }
}


// @address 0x339e20 ?unit_euler_axis_buildplan@@YAXMMMMPAUeuler_axis_plan@@@Z
// match: 0x339e20: pointer __restrict qualifier prevents alias reload
void unit_euler_axis_buildplan(float current_location, float current_velocity, float velocity_limit, float acceleration_limit, euler_axis_plan *__restrict plan)
{
    plan->initial_p = current_location;
    plan->initial_v = current_velocity;
    plan->stopped = fabs(plan->initial_p) < 0.001f && fabs(plan->initial_v) < 0.001f;
    if (plan->stopped)
    {
        plan->accel_a = 0.0f;
        plan->accel_t = 0.0f;
        plan->coast_t = 0.0f;
        plan->decel_a = 0.0f;
        plan->decel_t = 0.0f;
        return;
    }
    float stop_time = fabs(plan->initial_v) / acceleration_limit;
    bool positive_velocity = plan->initial_v > 0.0f;
    if (plan->initial_p + (stop_time / 2.0f) * plan->initial_v / 2.0f < 0.0f)
    {
        unit_euler_axis_buildplan(-current_location, -current_velocity, velocity_limit, acceleration_limit, plan);
        plan->initial_p *= -1.0f;
        plan->initial_v *= -1.0f;
        plan->accel_a *= -1.0f;
        plan->decel_a *= -1.0f;
        return;
    }
    float distance = plan->initial_p + stop_time * (plan->initial_v / 2.0f);
    if (distance < 0.0f)
    {
        plan->accel_a = 0.0f;
        plan->accel_t = 0.0f;
        plan->decel_a = plan->initial_v * plan->initial_v / (2.0f * plan->initial_p);
        plan->decel_t = -plan->initial_v / plan->decel_a;
    }
    else
    {
        float time;
        if (positive_velocity)
            time = square_root(distance / acceleration_limit);
        else
        {
            float negative_acceleration = -acceleration_limit;
            float b = 2.0f * plan->initial_v;
            float c = distance;
            float discriminant = b * b - 4.0f * negative_acceleration * c;
            float first_root = (-b - square_root(discriminant)) / (2.0f * negative_acceleration);
            float second_root = (-b + square_root(discriminant)) / (2.0f * negative_acceleration);
            if (!(first_root >= 0.0f && (second_root < 0.0f || first_root < second_root)))
            {
                time = 0.0f > second_root ? 0.0f : second_root;
            }
            else time = first_root;
        }
        float limited_time;
        if (velocity_limit > 0.0f)
        {
            if (positive_velocity)
                limited_time = velocity_limit / acceleration_limit;
            else limited_time = (velocity_limit + plan->initial_v) / acceleration_limit;
            limited_time = 0.0f > limited_time ? 0.0f : limited_time;
            if (time <= limited_time) limited_time = time;
        }
        else limited_time = time;
        float initial_acceleration = -acceleration_limit;
        plan->decel_a = acceleration_limit;
        plan->accel_a = initial_acceleration;
        if (positive_velocity)
        {
            plan->accel_t = limited_time + stop_time;
            plan->decel_t = limited_time;
        }
        else
        {
            plan->accel_t = limited_time;
            plan->decel_t = limited_time + stop_time;
        }
        if (limited_time < time)
        {
            float coasting_velocity = plan->initial_v + plan->accel_a * plan->accel_t;
            float coasting_distance = 2.0f * coasting_velocity * (time - limited_time) - acceleration_limit * (time - limited_time) * (time - limited_time);
            plan->coast_t = coasting_distance / coasting_velocity;
            return;
        }
    }
    plan->coast_t = 0.0f;
}

// @address 0x33ffd0 unit_force_drop_weapon
extern "C" void unit_force_drop_weapon(long unit_index, long weapon_index, bool desire_new_weapon, long suppress_network_event)
{
    unit_datum *unit = unit_get(unit_index);
    long inventory_index = -1;
    action_request current_request;
    action_request desired_request;
    for (long i = 0; i < 4; i++)
    {
        if (unit->unit.weapon_object_indices[i] == weapon_index)
        {
            inventory_index = i;
            break;
        }
    }
    if (inventory_index == unit->unit.current_weapon_index)
    {
        memset(&current_request, 0, sizeof(current_request));
        memset(&current_request, 0, sizeof(current_request));
        current_request.type = _action_primary_weapon_drop;
        current_request.weapon_drop.dont_ready_next_weapon = (desire_new_weapon == 0);
        current_request.weapon_drop.suppress_network_event = (unsigned char)suppress_network_event;
        action_submit(unit_index, &current_request);
        return;
    }
    if (inventory_index == unit->unit.desired_weapon_index)
    {
        memset(&desired_request, 0, sizeof(desired_request));
        memset(&desired_request, 0, sizeof(desired_request));
        desired_request.type = _action_secondary_weapon_drop;
        desired_request.weapon_drop.dont_ready_next_weapon = (desire_new_weapon == 0);
        desired_request.weapon_drop.suppress_network_event = (unsigned char)suppress_network_event;
        action_submit(unit_index, &desired_request);
        return;
    }
    unit_inventory_drop_weapon(unit_index, (short)inventory_index, _unit_drop_type_default, desire_new_weapon);
}


// @address 0x342de8 ?unit_set_weapon_type@@YAXJJJFFPBUs_unit_weapon_set@@@Z
void unit_set_weapon_type(long unit_index, long inventory_index, long definition_index, short multiplayer_weapon_identifier, short simulation_weapon_identifier,
    const s_unit_weapon_set *desired_weapon_set)
{
    long unit_index_loc = unit_index;
    unit_datum *unit = unit_get(unit_index_loc);
    long weapon_index = NONE;
    long weapon_definition_index = NONE;
    short weapon_multiplayer_identifier = NONE;
    short weapon_simulation_identifier = NONE;
    int weapon_count = 0;

    if (unit_index_loc != NONE)
    {
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
        if (weapon_index != NONE)
        {
            weapon_datum *weapon = (weapon_datum *)unit_get(weapon_index);
            weapon_definition_index = weapon->definition_index;
            weapon_multiplayer_identifier = weapon->multiplayer_weapon_identifier;
            weapon_simulation_identifier = weapon->simulation_weapon_identifier;
        }
        if (unit->unit.weapon_object_indices[0] != NONE)
            weapon_count++;
        if (unit->unit.weapon_object_indices[1] != NONE)
            weapon_count++;
        if (unit->unit.weapon_object_indices[2] != NONE)
            weapon_count++;
        if (unit->unit.weapon_object_indices[3] != NONE)
            weapon_count++;
        if (weapon_definition_index == definition_index && (short)weapon_multiplayer_identifier == multiplayer_weapon_identifier
            && (short)weapon_simulation_identifier == simulation_weapon_identifier)
            return;
        if (weapon_index != NONE)
        {
            unit_force_drop_weapon(unit_index_loc, weapon_index, false, 1);
            weapon_index = NONE;
        }
        if (definition_index != NONE)
        {
            object_placement_data placement;
            object_placement_data_new(&placement, definition_index, unit_index_loc, 0);
            weapon_index = ::object_new(&placement);
            if (weapon_index != NONE)
            {
                ((weapon_datum *)unit_get(weapon_index))->simulation_weapon_identifier = simulation_weapon_identifier;
                if (multiplayer_weapon_identifier != NONE)
                    game_engine_multiplayer_weapon_register(weapon_index, multiplayer_weapon_identifier);
                unit_inventory_set_weapon_index(unit_index_loc, (short)inventory_index, weapon_index, (e_unit_drop_type)NONE);
                item_show_inventory_unattached(weapon_index, unit_index_loc);
                weapon_stow(weapon_index, unit_index_loc);
                unit_apply_predicted_weapon_state(unit_index_loc, inventory_index);
                long player_index = unit->unit.player_index;
                if (player_index != NONE)
                    units_player_handle_weapon_put_away(player_index, NONE);
            }
        }
        unit_datum *desired_unit = unit_get(unit_index_loc);
        desired_unit->unit.desired_weapon_set_identifier = desired_weapon_set->set_identifier;
        short set_identifier = desired_unit->unit.desired_weapon_set_identifier;
        *(short *)desired_unit->unit.desired_weapon_indices = *(short *)desired_weapon_set->weapon_indices;
        desired_unit->unit.weapon_set_identifier = set_identifier;
        if (weapon_count == 0 && weapon_index != NONE && unit->unit.desired_weapon_indices[_unit_weapon_set_primary] == inventory_index)
        {
            action_request request;
            memset(&request, 0, sizeof(request));
            memset(&request, 0, sizeof(request));
            request.weapon_switch.force_immediate_switch = true;
            request.weapon_switch.switch_silently = true;
            request.type = _action_primary_weapon_switch;
            action_submit(unit_index_loc, &request);
        }
    }
}









// @address 0xe84d8 ?unit_euler_aiming_update@@YAXPBUreal_matrix4x3@@MPATreal_vector3d@@PBT2@M1PBTreal_rectangle2d@@MMPAM@Z
void unit_euler_aiming_update(const real_matrix4x3 *orientation, float future_yaw, real_vector3d *aiming_vector, const real_vector3d *desired_aiming_vector,
    float dt, real_vector3d *aiming_velocity, const real_rectangle2d *input_aiming_bounds, float angular_velocity_limit,
    float angular_acceleration_limit, float *out_unclipped_yaw)
{
    real_rectangle2d aiming_bounds = *input_aiming_bounds;
    real_vector3d initial_aiming = *aiming_vector;
    aiming_bounds.x0 = PIN(aiming_bounds.x0, -6.2831855f, 0.0f);
    aiming_bounds.x1 = PIN(aiming_bounds.x1, 0.0f, 6.2831855f);
    float yaw_span = (aiming_bounds.x1 - aiming_bounds.x0);
    bool full_circle = yaw_span >= 6.2830853f;
    if (full_circle)
    {
        aiming_bounds.x0 = PIN((aiming_bounds.x1 - 6.2831855f), -6.2831855f, 0.0f);
        yaw_span = 6.2831855f;
    }
    real_vector3d local_aiming;
    real_vector3d local_target;
    if (orientation)
    {
        matrix4x3_inverse_transform_normal(orientation, aiming_vector, &local_aiming);
        matrix4x3_inverse_transform_normal(orientation, desired_aiming_vector, &local_target);
    }
    else
    {
        local_aiming = *aiming_vector;
        local_target = *desired_aiming_vector;
    }
    real_euler_angles2d current_angles;
    real_euler_angles2d desired_angles;
    euler_angles2d_from_vector3d(&current_angles, &local_aiming);
    euler_angles2d_from_vector3d(&desired_angles, &local_target);
    bool unclamped = true;
    if (full_circle)
    {
        if (desired_angles.yaw < aiming_bounds.x0)
            desired_angles.yaw += 6.2831855f;
        else if (desired_angles.yaw > aiming_bounds.x1)
            desired_angles.yaw -= 6.2831855f;
        if (out_unclipped_yaw)
            *out_unclipped_yaw = desired_angles.yaw;
    }
    else
    {
        float high_yaw;
        float low_yaw;
        if (desired_angles.yaw > 0.0f)
        {
            high_yaw = desired_angles.yaw;
            low_yaw = desired_angles.yaw - 6.2831855f;
        }
        else
        {
            high_yaw = desired_angles.yaw + 6.2831855f;
            low_yaw = desired_angles.yaw;
        }
        float high_error = fabs(high_yaw - future_yaw);
        float low_error = fabs(low_yaw - future_yaw);
        if (high_error < low_error)
            desired_angles.yaw = high_yaw;
        else
            desired_angles.yaw = low_yaw;
        if (out_unclipped_yaw)
            *out_unclipped_yaw = desired_angles.yaw;
        if (desired_angles.yaw < aiming_bounds.x0)
        {
            desired_angles.yaw = aiming_bounds.x0;
            unclamped = false;
        }
        else if (desired_angles.yaw > aiming_bounds.x1)
        {
            desired_angles.yaw = aiming_bounds.x1;
            unclamped = false;
        }
    }
    if (desired_angles.pitch < aiming_bounds.y0)
    {
        desired_angles.pitch = aiming_bounds.y0;
        unclamped = false;
    }
    else if (desired_angles.pitch > aiming_bounds.y1)
    {
        desired_angles.pitch = aiming_bounds.y1;
        unclamped = false;
    }
    real_vector3d desired_vector;
    if (unclamped)
    {
        desired_vector = *desired_aiming_vector;
    }
    else
    {
        vector3d_from_euler_angles2d(&desired_vector, &desired_angles);
        if (orientation)
        {
            matrix4x3_transform_normal(orientation, &desired_vector, &desired_vector);
            normalize3d(&desired_vector);
        }
    }
    real_vector3d rotation_axis = *aiming_velocity;
    float axis_length = normalize3d(&rotation_axis);
    real_euler_angles2d velocity;
    if (axis_length != 0.0f)
    {
        real_vector3d rotated_vector = local_aiming;
        // match: 0xe84d8: binding the float product by reference keeps dt in f16 through both trig calls.
        const float &scaled_angle = axis_length * dt;
        rotate_vector_about_axis(&rotated_vector, &rotation_axis, sine(scaled_angle), cosine(scaled_angle));
        real_euler_angles2d rotated_angles;
        euler_angles2d_from_vector3d(&rotated_angles, &rotated_vector);
        velocity.yaw = (rotated_angles.yaw - current_angles.yaw) / dt;
        velocity.pitch = (rotated_angles.pitch - current_angles.pitch) / dt;
    }
    else
    {
        velocity.yaw = 0.0f;
        velocity.pitch = 0.0f;
    }
    real_euler_angles2d angle_error;
    angle_error.yaw = (current_angles.yaw - desired_angles.yaw);
    angle_error.pitch = (current_angles.pitch - desired_angles.pitch);
    if (full_circle)
    {
        if (angle_error.yaw > 3.1415927f)
            angle_error.yaw -= 6.2831855f;
        else if (angle_error.yaw < -3.1415927f)
            angle_error.yaw += 6.2831855f;
    }
    euler_axis_plan yaw_plan;
    euler_axis_plan pitch_plan;
    unit_euler_axis_buildplan(angle_error.yaw, velocity.yaw, angular_velocity_limit, angular_acceleration_limit, &yaw_plan);
    unit_euler_axis_buildplan(angle_error.pitch, velocity.pitch, angular_velocity_limit, angular_acceleration_limit, &pitch_plan);
    unit_euler_axis_couple(&yaw_plan, &pitch_plan, angular_velocity_limit, angular_acceleration_limit);
    real_euler_angles2d new_velocity;
    bool yaw_done = unit_euler_axis_doplan(&yaw_plan, dt, angle_error.yaw, &angle_error.yaw, velocity.yaw, &new_velocity.yaw);
    bool pitch_done = unit_euler_axis_doplan(&pitch_plan, dt, angle_error.pitch, &angle_error.pitch, velocity.pitch, &new_velocity.pitch);
    bool done = yaw_done && pitch_done;
    if (done)
    {
        *aiming_vector = desired_vector;
        *aiming_velocity = *global_zero_vector3d;
    }
    else
    {
        real_euler_angles2d new_angles;
        new_angles.yaw = (desired_angles.yaw + angle_error.yaw);
        new_angles.pitch = (desired_angles.pitch + angle_error.pitch);
        if (full_circle)
        {
            if (new_angles.yaw < aiming_bounds.x0)
            {
                float wrapped_yaw = (aiming_bounds.x0 - new_angles.yaw);
                wrapped_yaw = fmod(wrapped_yaw, 6.2831855f);
                new_angles.yaw = aiming_bounds.x1 - wrapped_yaw;
            }
            else if (new_angles.yaw > aiming_bounds.x1)
            {
                float wrapped_yaw = (new_angles.yaw - aiming_bounds.x1);
                wrapped_yaw = fmod(wrapped_yaw, 6.2831855f);
                new_angles.yaw = aiming_bounds.x0 + wrapped_yaw;
            }
        }
        new_angles.yaw = PIN(new_angles.yaw, aiming_bounds.x0, aiming_bounds.x1);
        new_angles.pitch = PIN(new_angles.pitch, aiming_bounds.y0, aiming_bounds.y1);
        real_vector3d new_vector;
        vector3d_from_euler_angles2d(&new_vector, &new_angles);
        real_euler_angles2d predicted_angles;
        predicted_angles.yaw = (new_angles.yaw + dt * new_velocity.yaw);
        predicted_angles.pitch = (new_angles.pitch + dt * new_velocity.pitch);
        real_vector3d predicted_vector;
        vector3d_from_euler_angles2d(&predicted_vector, &predicted_angles);
        float alignment = ((dot_product3d(&new_vector, &predicted_vector)));
        alignment = PIN(alignment, -1.0f, 1.0f);
        cross_product3d(&new_vector, &predicted_vector, aiming_velocity);
        normalize3d(aiming_velocity);
        float rotation_angle = arccosine(alignment) / dt;
        if (rotation_angle > angular_velocity_limit)
            rotation_angle = angular_velocity_limit;
        scale_vector3d(aiming_velocity, rotation_angle, aiming_velocity);
        if (orientation)
        {
            matrix4x3_transform_normal(orientation, &new_vector, aiming_vector);
            normalize3d(aiming_vector);
        }
        else
        {
            *aiming_vector = new_vector;
        }
    }
    if (full_circle)
    {
        real_vector3d relative_aiming;
        real_vector3d relative_target;
        real_vector3d relative_initial;
        if (orientation)
        {
            matrix4x3_inverse_transform_normal(orientation, aiming_vector, &relative_aiming);
            matrix4x3_inverse_transform_normal(orientation, desired_aiming_vector, &relative_target);
            matrix4x3_inverse_transform_normal(orientation, &initial_aiming, &relative_initial);
            normalize3d(&relative_aiming);
            normalize3d(&relative_target);
            normalize3d(&relative_initial);
        }
        else
        {
            relative_initial = initial_aiming;
            relative_aiming = *aiming_vector;
            relative_target = *desired_aiming_vector;
        }
        real_euler_angles2d initial_angles;
        real_euler_angles2d aiming_angles;
        real_euler_angles2d target_angles;
        euler_angles2d_from_vector3d(&initial_angles, &relative_initial);
        euler_angles2d_from_vector3d(&aiming_angles, &relative_aiming);
        euler_angles2d_from_vector3d(&target_angles, &relative_target);
        float target_delta = target_angles.yaw - initial_angles.yaw;
        if (target_delta > 3.1415927f)
            target_delta -= 6.2831855f;
        else if (target_delta < -3.1415927f)
            target_delta += 6.2831855f;
        float remaining_delta = target_angles.yaw - aiming_angles.yaw;
        if (remaining_delta > 3.1415927f)
            remaining_delta -= 6.2831855f;
        else if (remaining_delta < -3.1415927f)
            remaining_delta += 6.2831855f;
        float travelled_delta = aiming_angles.yaw - initial_angles.yaw;
        if (travelled_delta > 3.1415927f)
            travelled_delta -= 6.2831855f;
        else if (travelled_delta < -3.1415927f)
            travelled_delta += 6.2831855f;
        bool target_positive = target_delta >= 0.0f;
        bool remaining_positive = remaining_delta >= 0.0f;
        bool travelled_positive = travelled_delta >= 0.0f;
        bool adjusted = false;
        if (target_positive != travelled_positive)
        {
            aiming_angles.yaw = initial_angles.yaw;
            adjusted = true;
        }
        else if (target_positive != remaining_positive)
        {
            aiming_angles.yaw = target_angles.yaw;
            adjusted = true;
        }
        if (adjusted)
        {
            vector3d_from_euler_angles2d(&relative_aiming, &aiming_angles);
            normalize3d(&relative_aiming);
            if (orientation)
            {
                matrix4x3_transform_normal(orientation, &relative_aiming, aiming_vector);
                normalize3d(aiming_vector);
            }
            else
            {
                *aiming_vector = relative_aiming;
            }
        }
    }
}



static __forceinline long units_weapon_update_find_user(long unit_index)
{
    for (long user_index = 0; user_index < 4; user_index++)
        if (tls_first_person_weapon_data()[user_index].unit_index == unit_index)
            return user_index;
    return NONE;
}
static __forceinline bool units_weapon_update_get_machine(s_machine_identifier *identifier)
{
    bool valid = players_globals->local_machine_exists;
    if (valid)
        memcpy(identifier, &players_globals->local_machine_identifier, sizeof(*identifier));
    return valid;
}
static __forceinline bool units_weapon_update_is_remote(long player_index)
{
    bool remote = true;
    if (player_index != NONE)
    {
        s_machine_identifier machine;
        if (units_weapon_update_get_machine(&machine))
        {
            player_datum *player = player_get(player_index);
            if (!memcmp(&player->machine, &machine, sizeof(machine)))
                remote = false;
        }
    }
    return remote;
}
static __forceinline bool units_weapon_update_can_interrupt_reload(long weapon_index)
{
    struct weapon_definition *definition = (struct weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index);
    bool result = false;
    if (definition->weapon_type == _weapon_type_shotgun)
        result = true;
    return result;
}
static __forceinline long units_weapon_update_grenade_sound_index(s_chud_globals_definition *chud, long user_index, long grenade_index)
{
    if (user_index < 0)
        return NONE;
    if (user_index >= 4)
        return NONE;
    if ((unsigned long)grenade_index > 3 || !chud)
        return NONE;
    s_chud_skin_info *skin = &chud->skins[chud_get_active_skin_index(user_index)];
    return skin->grenade_switch_sounds[grenade_index].index;
}
static __forceinline bool units_weapon_update_positive(signed char ticks)
{
    return ticks > 0;
}
static __forceinline long units_weapon_update_representation_index(long player_index)
{
    if (player_index != NONE)
        return player_get_character_type(player_index);
    return 0;
}
static __forceinline long units_weapon_update_get_zoom_level(long unit_index, const unit_datum *unit)
{
    if (unit->unit.desired_zoom_level != NONE && unit_can_zoom(unit_index))
        return unit->unit.desired_zoom_level;
    return NONE;
}
static __forceinline void units_weapon_update_zoom_sound(long unit_index, unit_datum *unit)
{
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    long sound_index;
    long zoom_level_count;
    if (weapon_index != NONE && weapon_is_zoomable(weapon_index))
    {
        struct weapon_definition *weapon_definition = (struct weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index);
        sound_index = unit->unit.current_zoom_level == NONE ? weapon_definition->zoom_out_sound : weapon_definition->zoom_in_sound;
        zoom_level_count = weapon_definition->zoom_level_count;
    }
    else
    {
        long representation = units_weapon_update_representation_index(unit->unit.player_index);
        if (representation < 0)
            return;
        s_game_globals *globals = (s_game_globals *)global_game_globals;
        if (representation < globals->player_representation.count())
        {
            s_game_globals_player_representation *player_representation = &globals->player_representation[representation];
            s_game_globals_player_information *information = (s_game_globals_player_information *)globals->player_information.address;
            if (unit->unit.current_zoom_level == NONE)
                sound_index = player_representation->binoculars_zoom_out_sound.index;
            else
                sound_index = player_representation->binoculars_zoom_in_sound.index;
            zoom_level_count = information->binoculars_zoom_level_count;
        }
        else
            return;
    }
    if (sound_index != NONE)
    {
        float scale = 1.0f;
        if (unit->unit.current_zoom_level != NONE && zoom_level_count > 1)
            scale = (float)unit->unit.current_zoom_level / (float)(zoom_level_count - 1);
        c_game_sound_impulse_parameters parameters(sound_index, scale);
        parameters.submit_unattached_object_sound(unit_index, _string_id_global__head);
    }
}
bool unit_update_weapons(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool changed = false;
    if (!FLAG_TEST(definition->flags, _unit_simple_creature_bit))
    {
        if (unit->unit.weapon_drop_delay_ticks > 0)
        {
            if (--unit->unit.weapon_drop_delay_ticks == 0)
            {
                action_submit(unit_index, _action_secondary_weapon_drop);
                action_submit(unit_index, _action_primary_weapon_drop);
            }
            changed = true;
        }
        if (unit->unit.primary_fire_timer)
        {
            unit->unit.primary_fire_timer--;
            changed = true;
        }
        if (unit->unit.secondary_fire_timer)
        {
            unit->unit.secondary_fire_timer--;
            changed = true;
        }
        if (FLAG_TEST(unit->unit.unit_flags, _unit_actively_controlled_bit))
        {
            if (unit->object.parent_object_index == NONE && (unit->unit.control_flags & (1 << _unit_control_lower_weapon_bit)) != 0)
            {
                unit_datum *animated_unit = unit_get(unit_index);
                c_animation_manager *manager = (c_animation_manager *)((char *)animated_unit + animated_unit->object.animation.offset);
                t_short_fixed<13> lowered = manager->get_slider_value_from_chain(_unit_slider_lower_weapon, _mixing_board_parent_slider_regular);
                if (lowered.m_value != 8192)
                {
                    unit_animation_lower_weapon(unit_index, 0.5f);
                    long user_index = units_weapon_update_find_user(unit_index);
                    if (user_index >= 0 && user_index < 4)
                    {
                        first_person_handle_lowering_weapon_on_unit(user_index, 0);
                        tls_first_person_weapon_data()[user_index].flags |= FLAG(_first_person_waiting_for_claw_bit);
                    }
                    changed = true;
                }
            }
            else if (!unit_animation_weapon_raised(unit_index))
            {
#if !defined(_XBOX) || defined(__clang__)
                // The slider takes several ticks to rise. Use the change of target, before
                // raise_weapon moves it, so playback is independent of the local camera.
                if (unit->unit.player_index != NONE && unit->object.parent_object_index == NONE)
                {
                    c_animation_manager *manager = (c_animation_manager *)object_header_block_get(
                        object_get(unit_index), &unit->object.animation);
                    if (manager->get_mixing_board_slider(_unit_slider_lower_weapon)->get_target() != _slider_target_off)
                    {
                        long held = unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index);
                        if (held != NONE)
                            weapon_redraw_lowered_sword(held);
                    }
                }
#endif
                unit_animation_raise_weapon(unit_index, 0.5f);
                long user_index = units_weapon_update_find_user(unit_index);
                if (user_index >= 0 && user_index < 4)
                {
                    tls_first_person_weapon_data()[user_index].flags &= ~FLAG(_first_person_waiting_for_claw_bit);
                    first_person_handle_raising_weapon(user_index, 0);
                }
                changed = true;
            }
        }
    }
    if (!FLAG_TEST(definition->flags, _unit_has_no_aiming_bit) && !FLAG_TEST(unit->object.damage_flags, _object_dead_bit))
    {
        if ((unit->object.inhibited_flags & FLAG(_object_hold_weapon_inhibited_bit)) != 0)
        {
            action_submit(unit_index, _action_secondary_weapon_drop);
            action_submit(unit_index, _action_primary_weapon_drop);
        }
        else
        {
            for (long weapon_number = 0; weapon_number < 2; weapon_number++)
            {
                long current = unit->unit.current_weapon_indices[weapon_number];
                long desired = unit->unit.desired_weapon_indices[weapon_number];
                if (current != NONE)
                    unit->unit.weapon_last_used_at_game_time[current] = game_time_get();
                if (desired != current)
                {
                    action_request request = {};
                    memset(&request, 0, sizeof(request));
#if !defined(_XBOX) || defined(__clang__)
                    if ((game_globals->options.game_mode == _game_mode_multiplayer || simulation_campaign_state_is_client()) && game_is_predicted())
#else
                    if (game_globals->options.game_mode == 2 && game_is_predicted())
#endif
                    {
                        if (units_weapon_update_is_remote(unit->unit.player_index))
                        {
                            request.weapon_switch.force_immediate_switch = true;
                            request.weapon_switch.force_immediate_interrupt = true;
                        }
                    }
                    /* a select on weapon_number would make it a strength-reduced induction variable */
                    if (weapon_number == 0)
                        request.type = _action_primary_weapon_switch;
                    else
                        request.type = _action_secondary_weapon_switch;
                    action_submit(unit_index, &request);
                }
            }
        }
        if (((unit->unit.control_flags & (1 << _unit_control_reload_primary_bit)) != 0) || ((unit->unit.control_flags & (1 << _unit_control_reload_secondary_bit)) != 0))
        {
            bool primary = ((unit->unit.control_flags & (1 << _unit_control_reload_primary_bit)) != 0) ? action_submit(unit_index, _action_primary_weapon_primary_reload) : false;
            bool secondary = ((unit->unit.control_flags & (1 << _unit_control_reload_secondary_bit)) != 0) ? action_submit(unit_index, _action_secondary_weapon_primary_reload) : false;
            if (unit->unit.player_index != NONE && (primary || secondary))
                simulation_action_unit_reload(unit_index, primary, secondary);
        }
        if (unit->unit.desired_grenade_index != unit->unit.current_grenade_index)
        {
            short grenade_index = unit_inventory_next_grenade(unit_index, unit->unit.desired_grenade_index, 0);
            if (grenade_index != NONE && grenade_index != unit->unit.current_grenade_index)
            {
                long user_index = NONE;
                long player_index = unit_get(unit_index)->unit.player_index;
                for (;;)
                {
                    s_chud_globals_definition *chud = ((s_chud_globals_definition *)chud_globals);
                    for (;;)
                    {
                        if (player_index != NONE)
                            user_index = player_mapping_get_next_output_user(player_index, user_index);
                        if (user_index == NONE)
                            break;
                        long sound_index = units_weapon_update_grenade_sound_index(chud, user_index, grenade_index);
                        if (sound_index != NONE)
                        {
                            unspatialized_impulse_sound_new(sound_index, 1.0f);
                            break;
                        }
                    }
                    if (user_index == NONE)
                        break;
                }
                unit->unit.current_grenade_index = (signed char)grenade_index;
            }
        }
        short zoom_level = units_weapon_update_get_zoom_level(unit_index, unit);
        if (unit->unit.current_zoom_level != zoom_level)
        {
            unit->unit.current_zoom_level = (signed char)zoom_level;
            if (unit->unit.current_zoom_level == NONE)
                unit->unit.integrated_night_vision_power = 0.0f;
            units_weapon_update_zoom_sound(unit_index, unit);
        }
    }
    if (!FLAG_TEST(definition->flags, _unit_simple_creature_bit))
    {
        /* both locals are referenced ahead of weapon_number: c2 orders the indexed adds by symbol number */
        unit_datum *inventory_unit = unit;
        const signed char *current_indices = 0;
        long weapon_number = 0;
        current_indices = unit->unit.current_weapon_indices;
        for (; weapon_number < 2; weapon_number++)
        {
            bool primary = weapon_number == 0;
            if (current_indices[weapon_number] != NONE)
            {
                inventory_unit = (unit_datum *)object_header_get(unit_index)->datum;
                long weapon_index = NONE;
                if (inventory_unit->unit.current_weapon_indices[weapon_number] != NONE)
                    weapon_index = inventory_unit->unit.weapon_object_indices[inventory_unit->unit.current_weapon_indices[weapon_number]];
                e_motor_resource resource = primary ? _motor_resource_primary_impulse : _motor_resource_secondary_impulse;
                bool busy = motor_animation_resource_busy(unit_index, resource);
                bool autofire = false;
                if (unit->unit.persistent_control_timer > 0)
                    busy = false;
                if (unit->unit.player_index != NONE)
                {
                    player_datum *player = player_get(unit->unit.player_index);
                    bool primary_fire = units_weapon_update_positive(player->melee_suppression_timer);
                    bool secondary_fire = units_weapon_update_positive(player->grenade_suppression_timer);
                    autofire = primary_fire | secondary_fire;
                }
                if (busy)
                {
                    c_motor_task *owner = motor_animation_get_resource_owner(unit_index, resource);
                    if (owner && owner->action == _action_primary_weapon_primary_reload && units_weapon_update_can_interrupt_reload(weapon_index))
                        busy = false;
                }
                c_flags<e_weapon_control_flags, unsigned short, 8> flags;
                flags.clear();
                unsigned long control_flags = unit->unit.control_flags;
                if (primary)
                {
                    flags.set(_weapon_control_primary_trigger_bit, FLAG_TEST(control_flags, _unit_control_primary_weapon_primary_trigger_bit));
                    flags.set(_weapon_control_secondary_trigger_bit, FLAG_TEST(control_flags, _unit_control_primary_weapon_secondary_trigger_bit));
                    flags.set(_weapon_control_primary_predicted_trigger_bit, FLAG_TEST(control_flags, _unit_control_primary_weapon_predicted_primary_trigger_bit));
                    flags.set(_weapon_control_secondary_predicted_trigger_bit, FLAG_TEST(control_flags, _unit_control_primary_weapon_predicted_secondary_trigger_bit));
                    flags.set(_weapon_control_power_toggle_bit, FLAG_TEST(control_flags, _unit_control_primary_weapon_power_toggle_bit));
                }
                else
                {
                    flags.set(_weapon_control_primary_trigger_bit, FLAG_TEST(control_flags, _unit_control_secondary_weapon_primary_trigger_bit));
                    flags.set(_weapon_control_secondary_trigger_bit, FLAG_TEST(control_flags, _unit_control_secondary_weapon_secondary_trigger_bit));
                    flags.set(_weapon_control_primary_predicted_trigger_bit, FLAG_TEST(control_flags, _unit_control_secondary_weapon_predicted_primary_trigger_bit));
                    flags.set(_weapon_control_secondary_predicted_trigger_bit, FLAG_TEST(control_flags, _unit_control_secondary_weapon_predicted_secondary_trigger_bit));
                    flags.set(_weapon_control_power_toggle_bit, FLAG_TEST(control_flags, _unit_control_secondary_weapon_power_toggle_bit));
                }
                flags.set(_weapon_control_tertiary_weapon_bit, FLAG_TEST(control_flags, _unit_control_tertiary_weapon_bit));
                flags.set(_weapon_control_user_busy_bit, busy);
                flags.set(_weapon_control_user_suppress_events_bit, autofire);
                flags.set(_weapon_control_zoomed_bit, unit->unit.current_zoom_level != NONE);
                weapon_owner_update(weapon_index, flags, primary ? unit->unit.primary_trigger : unit->unit.secondary_trigger);
            }
        }
        unit_correct_dual_wield_state(unit_index);
        unit_correct_backpack_weapon_state(unit_index);
    }
    return changed;
}

/* ---- 0x3231b0 unit_update_aiming (appended after the accepted bodies so their symbol order is untouched) ---- */
// @address 0x23a38 k_behavior_posture_info

static __forceinline bool units_parent_seat_blocks_aiming_clip(long unit_index)
{
    bool result = false;
    if (unit_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->object.parent_object_index != NONE)
        {
            unit_datum *parent = unit_get(unit->object.parent_object_index);
            if (((1 << parent->object.object_type) & _object_mask_unit) != 0 && unit->unit.parent_seat_index != NONE)
            {
                unit_definition *parent_definition = (unit_definition *)tag_get(0, parent->object.definition_index);
                result = FLAG_TEST(parent_definition->seats[unit->unit.parent_seat_index].flags, _unit_seat_third_person_on_enter_bit);
            }
        }
    }
    return result;
}

static __forceinline bool units_should_clip_aiming(long unit_index)
{
    bool result = true;
    unit_datum *unit = unit_get(unit_index);
    if (unit->unit.player_index != NONE)
    {
        if (unit->object.parent_object_index == NONE || units_parent_seat_blocks_aiming_clip(unit_index))
            result = false;
    }
    return result;
}


// @address 0x338ff8 ?unit_update_aiming@@YA_NJ@Z
bool unit_update_aiming(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    bool result = false;
    if (!FLAG_TEST(definition->flags, _unit_has_no_aiming_bit) && !FLAG_TEST(unit->object.damage_flags, _object_dead_bit))
    {
        real_vector3d old_aiming = unit->unit.aiming_vector;
        real_vector3d old_looking = unit->unit.looking_vector;
        float scale = unit->unit.aiming_speed == _unit_aiming_speed_casual ? definition->casual_aiming_modifier : 1.0f;
        s_unit_animation *animation = (s_unit_animation *)((char *)unit + unit->unit.animation_storage.offset);
        float aim_angle = 0.0f;
        float aim_max_velocity = definition->aiming_velocity_maximum * scale;
        float aim_max_acceleration = definition->aiming_acceleration_maximum * scale;
        if (aim_max_velocity == 0.0f && aim_max_acceleration == 0.0f)
        {
            unit->unit.aiming_vector = unit->unit.desired_aiming_vector;
            if (units_should_clip_aiming(unit_index))
                unit_clip_vector_to_aiming_screen_bounds(unit_index, &unit->unit.aiming_vector, false);
            unit->unit.aiming_velocity = *global_zero_vector3d;
        }
        else if (animation->flags.test(_unit_animation_has_euler_aiming_screen_bit))
        {
            if (animation->flags.test(_unit_animation_aiming_with_euler_screen_bit))
            {
                real_matrix4x3 matrix;
                object_get_orientation(unit_index, &matrix.forward, &matrix.up);
                if (unit->unit.actor_index != NONE)
                {
                    long posture = actor_get_posture(unit->unit.actor_index);
                    if (posture != _ai_posture_none && k_behavior_posture_info[posture].category == _posture_category_closed)
                        negate_vector3d(&matrix.forward, &matrix.forward);
                }
                matrix.scale = 1.0f;
                cross_product3d(&matrix.up, &matrix.forward, &matrix.left);
                matrix.position = *global_origin3d;
                real_vector3d direction;
                if ((unit->unit.control_flags & FLAG(_unit_control_lock_facing_to_aiming_bit)) != 0)
                {
                    direction = unit->unit.desired_aiming_vector;
                    direction.k = 0.0f;
                    if (normalize3d(&direction) == 0.0f)
                        direction = matrix.forward;
                }
                else
                {
                    direction = unit->unit.facing_vector;
                }
                float angle = signed_angle_between_normals3d(&matrix.forward, &direction, &matrix.up);
                unit_euler_aiming_update(&matrix, angle, &unit->unit.aiming_vector, &unit->unit.desired_aiming_vector,
                    game_time_globals->tick_length, &unit->unit.aiming_velocity,
                    (const real_rectangle2d *)&animation->aiming_screen_bounds,
                    aim_max_velocity, aim_max_acceleration, &aim_angle);
            }
            else
            {
                object_get_orientation(unit_index, &unit->unit.aiming_vector, NULL);
                unit->unit.aiming_velocity = *global_zero_vector3d;
            }
        }
        else
        {
            angular_accelerate_to_position(&unit->unit.aiming_vector, &unit->unit.desired_aiming_vector,
                game_time_globals->tick_length, &unit->unit.aiming_velocity, aim_max_velocity, aim_max_acceleration);
        }

        float aim_change;
        float look_change;
        if (definition->aiming_velocity_maximum == 0.0f)
        {
            aim_change = 0.0f;
            look_change = 0.0f;
        }
        else
        {
            float aim_tick_length = game_tick_length();
            aim_change = angle_between_vectors3d(&unit->unit.aiming_vector, &old_aiming) /
                (definition->aiming_velocity_maximum * aim_tick_length);
            aim_change = PIN(aim_change, 0.0f, 1.0f);
            real_vector3d old_horizontal = old_aiming;
            real_vector3d new_horizontal = unit->unit.aiming_vector;
            old_horizontal.k = 0.0f;
            new_horizontal.k = 0.0f;
            normalize3d_with_default(&old_horizontal, global_up3d);
            normalize3d_with_default(&new_horizontal, global_up3d);
            float look_tick_length = game_tick_length();
            look_change = angle_between_vectors3d(&old_horizontal, &new_horizontal) /
                (definition->aiming_velocity_maximum * look_tick_length);
            look_change = PIN(look_change, 0.0f, 1.0f);
        }
        unit->unit.aiming_change = (unsigned char)(aim_change * 255.0f);
        unit->unit.horizontal_aiming_change = (unsigned char)(look_change * 255.0f);

        float look_max_velocity = definition->looking_velocity_maximum * scale;
        float look_max_acceleration = definition->looking_acceleration_maximum * scale;
        if (look_max_velocity == 0.0f && look_max_acceleration == 0.0f)
        {
            unit->unit.looking_vector = unit->unit.desired_looking_vector;
            unit_clip_vector_to_aiming_screen_bounds(unit_index, &unit->unit.looking_vector, true);
            unit->unit.looking_velocity = *global_zero_vector3d;
        }
        else if (animation->flags.test(_unit_animation_has_euler_looking_screen_bit))
        {
            if (animation->flags.test(_unit_animation_looking_with_euler_screen_bit))
            {
                real_matrix4x3 matrix;
                matrix.scale = 1.0f;
                object_get_orientation(unit_index, &matrix.forward, &matrix.up);
                matrix.forward = unit->unit.aiming_vector;
                cross_product3d(&matrix.up, &matrix.forward, &matrix.left);
                cross_product3d(&matrix.forward, &matrix.left, &matrix.up);
                matrix.position = *global_origin3d;
                unit_euler_aiming_update(&matrix, aim_angle, &unit->unit.looking_vector, &unit->unit.desired_looking_vector,
                    game_time_globals->tick_length, &unit->unit.looking_velocity,
                    (const real_rectangle2d *)&animation->looking_screen_bounds,
                    look_max_velocity, look_max_acceleration, NULL);
            }
            else
            {
                unit->unit.looking_vector = unit->unit.aiming_vector;
                unit->unit.looking_velocity = *global_zero_vector3d;
            }
        }
        else
        {
            angular_accelerate_to_position(&unit->unit.looking_vector, &unit->unit.desired_looking_vector,
                game_time_globals->tick_length, &unit->unit.looking_velocity, look_max_velocity, look_max_acceleration);
        }

        if (fabs(old_aiming.i - unit->unit.aiming_vector.i) >= k_real_epsilon ||
            fabs(old_aiming.j - unit->unit.aiming_vector.j) >= k_real_epsilon ||
            fabs(old_aiming.k - unit->unit.aiming_vector.k) >= k_real_epsilon ||
            fabs(old_looking.i - unit->unit.looking_vector.i) >= k_real_epsilon ||
            fabs(old_looking.j - unit->unit.looking_vector.j) >= k_real_epsilon ||
            fabs(old_looking.k - unit->unit.looking_vector.k) >= k_real_epsilon)
        {
            result = true;
            object_set_requires_motion(unit_index);
        }
    }
    return result;
}

// ---- unit_can_enter_seat (0x325260) support types ----

typedef char units_player_vehicle_usage_offset[(offsetof(player_datum, player_traits.m_movement.m_vehicle_usage_setting) == 0x2e2) ? 1 : -1];

// @address 0x33b0b0 ?unit_can_enter_seat@@YA_NJJFPAJPA_N1@Z
bool unit_can_enter_seat(long unit_index, long parent_unit_index, short seat_index, long *occupant_unit_index_reference, bool *boarding_seat_reference, bool *banned_seat_reference)
{
    unit_datum *parent = unit_get(parent_unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
    unit_seat *seat = units_seat_element_get(definition, seat_index);
    unit_datum *unit = unit_get(unit_index);
    unit_datum *target = parent;
    long top_index = parent_unit_index;
    while (top_index != NONE)
    {
        unit_datum *current = unit_get(top_index);
        if (!FLAG_TEST(current->object.object_flags, _object_created_with_parent_bit))
            break;
        top_index = current->object.parent_object_index;
    }
    if (((1 << object_header_get(top_index)->object_type) & _object_mask_unit) != 0)
        target = unit_get(top_index);
    bool occupied = false;
    long occupant = NONE;
    bool can_enter = true;
    bool linked = FLAG_TEST(seat->flags, _unit_seat_boarding_bit);
    long linked_seat_index = linked ? (short)seat->boarding_seat : NONE;
    bool enemy_in_linked = false;
    bool linked_action = false;
    bool linked_boarding = false;
    bool enemy_present = false;
    if (unit_index == parent_unit_index)
        can_enter = false;
    else if (unit->object.parent_object_index != NONE)
        can_enter = false;
    else if (unit->unit.player_index != NONE && FLAG_TEST(target->unit.unit_flags, _unit_not_enterable_by_player_bit))
        can_enter = false;
    else if (unit->unit.player_index == NONE && FLAG_TEST(seat->flags, _unit_seat_not_for_non_player_bit))
        can_enter = false;
    else if (unit->unit.player_index != NONE && FLAG_TEST(seat->flags, _unit_seat_not_for_player_bit))
        can_enter = false;
    else if (linked && parent->object.shield_vitality > 0.0f)
        can_enter = false;
    else if (action_executing(parent_unit_index, _action_phase))
        can_enter = false;
    {
    c_multi_unit_passenger_iterator iterator;
    iterator.begin(parent_unit_index);
    while (iterator.next())
    {
        long passenger_index = iterator.m_passenger_unit_index;
        unit_datum *passenger = unit_get(passenger_index);
        if (iterator.m_passenger_seat_index == seat_index && iterator.m_passenger_parent_unit_index == parent_unit_index)
        {
            occupied = true;
            occupant = passenger_index;
        }
        else if (linked && passenger->unit.parent_seat_index == linked_seat_index && iterator.m_passenger_parent_unit_index == parent_unit_index)
        {
            enemy_in_linked = linked && game_team_is_enemy(unit->unit.team_index, passenger->unit.team_index);
            if (enemy_in_linked)
            {
                linked_boarding = unit->unit.actor_index == NONE && unit_seat_is_being_boarded(parent_unit_index, (short)linked_seat_index);
                linked_action = action_executing(passenger_index, _action_vehicle_exit);
            }
        }
        else if ((unsigned short)passenger->unit.parent_seat_index != 0xffff && unit->unit.team_index != NONE &&
            game_team_is_enemy(unit->unit.team_index, passenger->unit.team_index))
            enemy_present = true;
    }
    }
    if (can_enter)
    {
        if (!linked)
        {
            if (occupied)
                can_enter = false;
            else if (enemy_present && !(game_globals->options.game_mode == _game_mode_multiplayer))
                can_enter = false;
        }
        else if (occupied)
            can_enter = false;
        else if (linked_seat_index == NONE)
        {
            if (FLAG_TEST(seat->flags, _unit_seat_boarding_must_have_passenger) && !enemy_present)
                can_enter = false;
        }
        else if (!enemy_in_linked || linked_action || linked_boarding)
            can_enter = false;
    }
    if (occupant_unit_index_reference)
        *occupant_unit_index_reference = occupant;
    if (boarding_seat_reference)
        *boarding_seat_reference = linked;
    if (can_enter && unit->unit.player_index != NONE)
    {
        long ultimate_index = inl_object_get_ultimate_parent(parent_unit_index);
        collision_result collision;
        collision.global_material_type.m_index = NONE;
        real_point3d unit_center;
        real_point3d parent_center;
        real_vector3d direction;
        object_get_center_of_mass(unit_index, &unit_center);
        object_get_center_of_mass(ultimate_index, &parent_center);
        vector_from_points3d(&unit_center, &parent_center, &direction);
        if (collision_test_vector(_collision_test_unit_enter_seat_flags, false, &unit_center, &direction, unit_index, parent_unit_index, NONE,
            &collision))
            can_enter = false;
    }
    if (can_enter && unit->unit.player_index != NONE && game_globals->options.game_mode == _game_mode_multiplayer)
    {
        player_datum *player = (player_datum *)(player_data->data +
            (unit->unit.player_index & 0xffff) * sizeof(player_datum));
        switch ((long)player->player_traits.m_movement.m_vehicle_usage_setting)
        {
        case _vehicle_use_none:
            can_enter = false;
            break;
        case _vehicle_use_passenger_only:
            can_enter = !FLAG_TEST(seat->flags, _unit_seat_is_driver_bit) && !FLAG_TEST(seat->flags, _unit_seat_is_gunner_bit);
            break;
        }
        if (!can_enter && banned_seat_reference)
            *banned_seat_reference = true;
    }
    return can_enter;
}


// @address 0x12e468 ?unit_estimate_position@@YAXJFPBTreal_point3d@@PBTreal_vector3d@@11PAT1@@Z
void unit_estimate_position(long unit_index, short estimate_mode, const real_point3d *body_position, const real_vector3d *body_normal,
    const real_vector3d *desired_facing_vector, const real_vector3d *desired_gun_offset, real_point3d *estimated_position)
{
    unit_datum *unit = unit_get(unit_index);
    if (unit->object.parent_object_index == NONE && !(bool)(_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1) && unit->object.object_type == _object_type_biped)
    {
        biped_get_sight_position(unit_index, estimate_mode, body_normal == NULL, body_position, body_normal, desired_facing_vector, desired_gun_offset,
            estimated_position);
        return;
    }

    bool found = false;
    long pathfinding_index;
    real_point3d origin;
    if (unit->object.object_type == _object_type_biped && unit->object.parent_object_index != NONE)
    {
        unit_datum *parent = unit_get(unit->object.parent_object_index);
        if (parent->object.object_type == _object_type_vehicle)
        {
            vehicle_find_pathfinding_location(unit->object.parent_object_index, NULL, &pathfinding_index, NULL, &origin, NULL, NULL);
            if (pathfinding_index != NONE)
                found = true;
        }
    }
    if (!found)
        object_get_origin(unit_index, &origin);

    switch (estimate_mode)
    {
    case 3:
        if (unit_get_gun_position(unit_index, true, estimated_position))
            break;
        // fall through
    case 1:
    case 2:
        unit_get_head_position(unit_index, estimated_position);
        break;
    default:
        unit_get_camera_position(unit_index, estimated_position);
        break;
    }

    real_vector3d body_to_estimated;
    vector_from_points3d(&origin, body_position, &body_to_estimated);
    point_from_line3d(estimated_position, &body_to_estimated, 1.0f, estimated_position);
}


// @rdata 0x82021784
static const float units_seat_maximum_distance = 3.4028234663852886e+38f;

// @address 0x33aa70 ?unit_consider_nearby_seats@@YAXJJPAJPAF1PAMPA_N@Z
void unit_consider_nearby_seats(long unit_index, long parent_unit_index, long *best_unit_index, short *best_seat_index, short *best_seat_type,
    float *best_seat_distance, bool *best_seat_driver)
{
    unit_seat_source sources[64];
    unit_datum *unit = unit_get(unit_index);
    unit_datum *target = unit_get(parent_unit_index);
    long seat_limit;
    {
        short seat_count = 0;
        ::unit_get_all_seats_internal(parent_unit_index, sources, &seat_count, 64, false);
        if (unit->unit.player_index != NONE && flag_test(target->unit.unit_flags, (long)_unit_not_enterable_by_player_bit))
            return;
        seat_limit = seat_count;
    }
    if (seat_limit <= 0)
        return;
    float one = 1.0f;
    float one_and_half = 1.5f;
    for (short i = 0; i < seat_limit; i++)
    {
        long seat_unit = sources[i].unit_index;
        const unit_seat *seat = sources[i].seat;
        short seat_idx = sources[i].seat_index;
        unit_datum *seat_unit_datum = unit_get(seat_unit);
        if (seat->label == NONE)
            continue;
        if (!unit_test_seat_entrance_markers(unit_index, seat_unit, seat_idx))
            continue;
        long eviction_unit = NONE;
        bool enter_flag = false;
        bool direct_flag = false;
        short priority = 0;
        if (unit_can_enter_seat(unit_index, seat_unit, seat_idx, &eviction_unit, &enter_flag, &direct_flag))
            priority = (short)(3 + (enter_flag != 0));
        else if (direct_flag)
            priority = 2;
        else if (eviction_unit != NONE)
        {
            long occupant = unit_get(eviction_unit)->unit.actor_index;
            if (occupant != NONE && ai_try_vehicle_eviction(occupant, unit_index, false))
                priority = 1;
        }
        if (priority > 1)
        {
            if (flag_test(seat->flags, (long)_unit_seat_not_valid_without_driver_bit) && seat_unit_datum->unit.motion_control_unit_index == NONE)
                priority = 0;
            else if (!motor_animation_test_mode(unit_index, seat->label))
                priority = 0;
        }
        if (priority <= 0)
            continue;
        float scale = one;
        float best = units_seat_maximum_distance;
        bool seat_flag = ((seat->flags >> _unit_seat_is_driver_bit) & 1) != 0;
        bool take = false;
        real_point3d entry_a;
        real_point3d entry_b;
        if (unit_get_best_seat_entrance_animation(unit_index, seat_unit, seat_idx, &entry_a, &entry_b) != NONE)
        {
            float dx = unit->object.bounding_sphere_center.x - entry_b.x;
            float dz = unit->object.bounding_sphere_center.z - entry_b.z;
            float dy = unit->object.bounding_sphere_center.y - entry_b.y;
            best = sqrtf(dy * dy + (dz * dz + dx * dx));
        }
        float dy = unit->object.bounding_sphere_center.y - entry_a.y;
        float dz = unit->object.bounding_sphere_center.z - entry_a.z;
        float dx = unit->object.bounding_sphere_center.x - entry_a.x;
        float distance = sqrtf(dx * dx + (dz * dz + dy * dy));
        if (best > distance)
            best = distance;
        if (*best_seat_driver && !seat_flag)
            scale = one_and_half;
        if (*(unsigned short *)best_seat_index == 0xffff)
            take = true;
        else if (priority > *best_seat_type)
            take = true;
        else if (best * scale < *best_seat_distance)
            take = true;
        if (take)
        {
            *best_seat_distance = best;
            *best_unit_index = seat_unit;
            *best_seat_index = seat_idx;
            *best_seat_type = priority;
            *best_seat_driver = seat_flag;
        }
    }
}


// @address 0x337380 ?unit_place@@YAXJPAUs_scenario_unit_datum@@@Z
void unit_place(long unit_index, s_scenario_unit_datum *scenario_unit)
{
    unit_datum *unit = unit_get(unit_index);
    if (scenario_unit->body_vitality > 0.0f)
        unit->object.body_vitality = scenario_unit->body_vitality;
    if ((scenario_unit->flags & FLAG(_scenario_unit_not_enterable_by_player_bit)) != 0)
        unit->unit.m_unit_flags.set(_unit_not_enterable_by_player_bit, true);
    object_set_invalid_for_recycling(unit_index, true);
    unit->object.in_water_ticks = -0x8000;
    if ((scenario_unit->flags & FLAG(_scenario_unit_dead_bit)) != 0)
    {
        unit->unit.m_unit_flags.set(_unit_placed_here_dead_bit, true);
        s_damage_response_data response;
        memset(&response, 0, sizeof(response));
        response.suppress_damage_effects = true;
        object_deplete_body_internal(unit_index, 0, damage_owner_unknown(), &response, true, 0);
        unit_delete_all_weapons(unit_index);
        unit_delete_current_equipment(unit_index);
        memset(unit->unit.grenade_counts, 0, sizeof(unit->unit.grenade_counts));
        unit_died(unit_index, NONE, NULL, true, false);
        object_compute_node_matrices(unit_index);
        if ((bool)(_rotl(unit->object.physics_flags, 32 - _object_at_rest_bit) & 1) && unit->object.parent_object_index == NONE)
            object_header_get(unit_index)->flags &= ~FLAG(_object_header_awake_bit);
    }
}

static void units_physics_get_center(const c_havok_component *component, real_point3d *center)
{
    const phys_rigid_body *body = component->m_rigid_bodies[0].m_rigid_body;
    center->x = body->get_contact_position()(0);
    center->y = body->get_contact_position()(1);
    center->z = body->get_contact_position()(2);
}

// @address 0x35e4d8 biped_fix_position_to_pill
extern "C" void biped_fix_position_to_pill(long biped_index, real_point3d *position, float epsilon)
{
    unit_datum *unit = unit_get(biped_index);
    biped_definition *definition = (biped_definition *)tag_get(0, unit->object.definition_index);
    long component_index = unit->object.havok_component_index;
    s_character_physics_definition *physics = &definition->physics;
    // match: 0x35e4d8: value range assumption guides branch lowering
    __assume(physics != 0);
    if (component_index == NONE || unit->object.parent_object_index != NONE || !flag_test(unit->object.physics_flags, (long)_object_connected_to_physics_bit) ||
        flag_test(physics->flags, (long)s_character_physics_definition::_centered_at_origin_bit))
        return;
    c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, component_index);
    if (flag_test(component->m_flags, (long)c_havok_component::_is_physics_model_havok_component_bit) || component->m_rigid_bodies.getSize() <= 0 ||
        !(component->m_rigid_bodies[0].m_flags & FLAG(c_havok_component::c_rigid_body::_has_infinite_inertia_tensor_bit)))
        return;
    const void *first_shape = physics->pills.count ? (const void *)&TAG_BLOCK_GET_ELEMENT(&physics->pills, 0,
        s_physics_model_pill)->pill_shape : (const void *)&TAG_BLOCK_GET_ELEMENT(&physics->spheres, 0, s_physics_model_sphere)->convex_translate_shape;
    const void *second_shape = physics->pills.count ? (const void *)&TAG_BLOCK_GET_ELEMENT(&physics->pills, 1,
        s_physics_model_pill)->pill_shape : (const void *)&TAG_BLOCK_GET_ELEMENT(&physics->spheres, 1, s_physics_model_sphere)->convex_translate_shape;
    float radius = physics->collision_radius;
    float upper = 3.4028234663852886e38f;
    float lower = -3.4028234663852886e38f;
    if (!(epsilon < radius))
        epsilon = radius;
    real_point3d pivot;
    pivot.z = 0.0f;
    union {
        real_point3d center;
        real_vector3d direction;
    } offset;
    units_physics_get_center(component, &offset.center);
    if (component->m_rigid_bodies[0].m_rigid_body->get_collider()->get_shape() == first_shape) {
        upper = physics->collision_height_standing + offset.center.z - physics->collision_radius;
        lower = physics->collision_radius + offset.center.z;
    } else if (component->m_rigid_bodies[0].m_rigid_body->get_collider()->get_shape() == second_shape) {
        upper = physics->collision_height_crouching + offset.center.z - physics->collision_radius;
        lower = physics->collision_radius + offset.center.z;
    }
    pivot = offset.center;
    pivot.z = PIN(position->z, lower, upper);
    vector_from_points3d(&pivot, position, &offset.direction);
    if (limit3d(&offset.direction, radius - epsilon)) {
        position->x = units_physics_offset_component(pivot.x, offset.direction.i);
        position->y = units_physics_offset_component(pivot.y, offset.direction.j);
        position->z = units_physics_offset_component(pivot.z, offset.direction.k);
    }
}


// @rdata 0x8202a6fc
static const float k_unit_died_camouflage_duration = 4.0f;
static __forceinline long unit_died_seconds_to_ticks(long seconds)
{
    return game_time_globals->tick_rate * seconds;
}

// @address 0x33cc48 ?unit_died@@YAXJJPBTreal_vector3d@@_N1@Z
void unit_died(long unit_index, long death_acceleration_node_index, const real_vector3d *death_acceleration, bool created_dead, bool about_to_be_destroyed)
{
    unit_datum *unit = unit_get(unit_index);
    if (((1 << unit->object.object_type) & _object_mask_biped))
        biped_died(unit_index, death_acceleration_node_index, death_acceleration, created_dead, false);
    unit_animation_raise_weapon(unit_index, 0.0f);
    fpw_first_person *fp_entries = tls_first_person_weapon_data();
    long user_index = units_weapon_update_find_user(unit_index);
    if (user_index >= 0) {
        if (user_index < 4) {
            fpw_first_person *entry = &fp_entries[user_index];
            if ((unsigned char)first_person_custom_animation_running_on_unit(unit_index))
                first_person_end_custom_animation_on_unit(unit_index);
            entry->flags &= ~(FLAG(_first_person_lowering_weapon_bit) | FLAG(_first_person_raising_weapon_bit) | FLAG(_first_person_waiting_for_custom_animation_bit) | FLAG(_first_person_waiting_for_scripting_bit) | FLAG(_first_person_waiting_for_claw_bit));
            first_person_handle_raising_weapon((unsigned long)user_index, -1);
        }
    }
    if (unit->unit.player_index != -1) {
        unit->unit.m_unit_flags.set(_unit_integrated_light_on_bit, false);
        unit->unit.integrated_light_power = 0.0f;
    }
    if (unit->unit.player_index != -1)
        object_set_garbage(unit_index, true, unit_died_seconds_to_ticks(35));
    else
        object_set_garbage(unit_index, true, unit_died_seconds_to_ticks(10));
    if (unit->unit.player_index != -1)
        player_died(unit->unit.player_index);
    if (unit->unit.simulation_actor_index != -1)
        simulation_action_actor_died(unit_index);
    if (unit->unit.actor_index != -1) {
        actor_datum *actors = (actor_datum *)actor_data->data;
        unit->unit.fake_squad_index = actors[datum_index_to_absolute_index(unit->unit.actor_index)].squad_index;
        actor_died(unit->unit.actor_index);
        unit->unit.actor_index = -1;
    }
    unit->unit.time_of_death = game_time_get();
    unit->unit.m_unit_flags.set(_unit_actively_controlled_bit, false);
    unit_active_camouflage_disable(unit_index, k_unit_died_camouflage_duration);
    unit->unit.control_flags = 0;
    unit_datum *dialogue_unit = unit_get(unit_index);
    signed char dialogue_value = units_get_dialogue_state(dialogue_unit)->died.value;
    if (dialogue_value > 0 && dialogue_value < 15)
        unit_dialogue_interrupt(unit_index);
    for (long i = 0; i < 2; i++) {
        if (unit->unit.current_weapon_indices[i] != -1) {
            c_flags<e_weapon_control_flags, unsigned short, 8> no_control;
            no_control.clear();
            long weapon_index = -1;
            unit_datum *weapon_unit = unit_get(unit_index);
            signed char weapon_slot = weapon_unit->unit.current_weapon_indices[i];
            if (weapon_slot != -1)
                weapon_index = weapon_unit->unit.weapon_object_indices[weapon_slot];
            weapon_owner_update(weapon_index, no_control, 0.0f);
        }
    }
    unit_datum *flag_unit = unit_get(unit_index);
    flag_unit->unit.unit_flags &= ~FLAG(_unit_running_blindly_bit);
    if (unit->object.parent_object_index != -1)
        object_detach(unit_index);
    unit_datum *drop_unit = unit_get(unit_index);
    for (long i = 0; i < 4; i++) {
        if (i != drop_unit->unit.current_weapon_indices[_unit_weapon_set_primary] && i != drop_unit->unit.current_weapon_indices[_unit_weapon_set_secondary])
            unit_inventory_drop_weapon(unit_index, (short)i, _unit_drop_type_default, false);
    }
    unit_drop_current_equipment(unit_index);
    unit_drop_grenades(unit_index);
    if (unit->unit.weapon_drop_delay_ticks == 0 || about_to_be_destroyed) {
        action_request request;
        memset(&request, 0, sizeof(request));
        memset(&request, 0, sizeof(request));
        request.type = _action_secondary_weapon_drop;
        action_submit(unit_index, &request);
        action_request request2;
        memset(&request2, 0, sizeof(request2));
        memset(&request2, 0, sizeof(request2));
        request2.type = _action_primary_weapon_drop;
        action_submit(unit_index, &request2);
    }
    c_motor_task *task;
    task = motor_task_find_by_action(unit_index, _action_melee_ai);
    if (task != 0)
        motor_system_interrupted(unit_index, task, true);
    task = motor_task_find_by_action(unit_index, _action_melee_player);
    if (task != 0)
        motor_system_interrupted(unit_index, task, true);
    task = motor_task_find_by_action(unit_index, _action_grenade);
    if (task != 0)
        motor_system_interrupted(unit_index, task, true);
    task = motor_task_find_by_action(unit_index, _action_equipment);
    if (task != 0)
        motor_system_interrupted(unit_index, task, true);
}

static __forceinline bool units_aftermath_flag_test(unsigned long value, long bit)
{
    c_flags_no_init<e_unit_flags, unsigned long, 31> flags;
    flags.m_storage = value;
    return flags.test((e_unit_flags)bit);
}

static __forceinline c_animation_manager *units_aftermath_get_animation_manager(biped_datum *object)
{
    long offset = object->object.animation.offset;
    return (c_animation_manager *)((char *)object + offset);
}
static __forceinline bool units_aftermath_test_mode_and_state(biped_datum *object, long mode, long state)
{
    return units_aftermath_get_animation_manager(object)->find_goal(mode, mode, mode, state, 0);
}
// @address 0x33b9f8 ?unit_damage_aftermath_compute@@YAXJJPBUs_damage_data@@PAUs_damage_aftermath_result_data@@@Z
void unit_damage_aftermath_compute(long unit_index, long being_damaged_flags, const s_damage_data *damage_data, s_damage_aftermath_result_data *result_data)
{
    biped_datum *object = (biped_datum *)object_header_get(unit_index)->datum;
    unit_definition *definition = (unit_definition *)tag_get(0,
        ((biped_datum *)object_header_get(unit_index)->datum)->object.definition_index);
    bool biped_mask = units_aftermath_flag_test(1 << object_header_get(unit_index)->object_type, _object_type_biped);
    long *model_damage = 0;
    s_damage_effect_definition *damage_definition = (s_damage_effect_definition *)tag_get(0, result_data->damage_definition_index);
    struct damage_definition *damage_info = &damage_definition->damage;
    bool killed = (result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0;
    bool heavy = false;
    bool airborne = false;
    if (definition->model.index != -1) {
        s_model_definition *model = (s_model_definition *)tag_get(0, definition->model.index);
        if (model->damage_info.count > 0) model_damage = (long *)model->damage_info.address;
    }
    heavy = killed && damage_info->instantaneous_acceleration >= 10.0f;
    if (killed) {
        airborne = units_aftermath_test_mode_and_state(object, _string_id_global__current, _string_id_global__airborne_dead);
        airborne = airborne && biped_mask != 0 && motor_system_in_airborne_state(unit_index);
    }
    if (damage_info->side_effect == _damage_side_effect_emp && biped_mask != 0 &&
        units_aftermath_flag_test(((biped_definition *)tag_get(0, object->object.definition_index))->flags, _biped_dead_physics_when_stunned_bit))
    {
        c_motor_request request;
        request.setup_stun(_action_none);
        motor_system_submit(unit_index, &request);
    }
    unsigned long ignore_ping = damage_data->flags & FLAG(_damage_silent_bit);
    bool no_ping = false;
    bool blocked = false;
    bool reaction = false;
    bool special = false;
    result_data->ping_type = _unit_ping_none;
    if (ignore_ping || (damage_info->flags & FLAG(_damage_does_not_ping_units_bit)) || units_aftermath_flag_test(object->unit.unit_flags, _unit_impervious_bit)) no_ping = true;
    long type_mask = 1 << object_header_get(unit_index)->object_type;
    if (((type_mask & _object_mask_biped) && ((biped_datum *)object_header_get(unit_index)->datum)->biped.physics.get_mode() == c_character_physics_component::_mode_flying)
        || (type_mask & _object_mask_vehicle)) blocked = true;
    else if ((being_damaged_flags & FLAG(_object_being_damaged_region_destroyed_bit)) ||
        (being_damaged_flags & FLAG(_object_being_damaged_force_hard_ping_bit)) ||
        ((being_damaged_flags & FLAG(_object_being_damaged_shield_depleted_bit)) && model_damage && (*model_damage & 0x400))) reaction = true;
    else {
        if (object->unit.player_index != -1) blocked = true;
        if (units_aftermath_flag_test(definition->flags, _unit_resists_pings_bit) && !(damage_info->flags & FLAG(_damage_pings_resistant_units_bit))) blocked = true;
        if (units_aftermath_flag_test(object->unit.unit_flags, _unit_ignore_hard_pings_bit)) blocked = true;
    }
    if ((damage_info->flags & FLAG(_damage_forces_hard_ping_if_body_damaged_bit)) && result_data->body_damage > 0.0f) reaction = true;
    bool ping_reaction = reaction;
    if (killed && !heavy && !airborne && (damage_info->flags & FLAG(_damage_force_soft_kill_on_death_bit)) && !ignore_ping
        && !units_aftermath_flag_test(object->unit.unit_flags, _unit_impervious_bit)) {
        no_ping = false; ping_reaction = false; blocked = true; special = true;
    }
    if (!no_ping) {
        result_data->ping_type = unit_compute_ping_type(unit_index, killed, heavy, airborne, blocked, ping_reaction, special,
            object->object.current_shield_damage + result_data->shield_damage, object->object.current_body_damage + result_data->body_damage);
    }
}


static __forceinline long units_access_get_ultimate_parent(long object_index)
{
    long parent_index = object_index;
    if (object_index != NONE) {
        do {
            object_index = parent_index;
            parent_index = ((unit_datum *)object_header_get(object_index)->datum)->object.parent_object_index;
        } while (parent_index != NONE);
    }
    return object_index;
}

// @address 0xe9b18 ?unit_can_access_object@@YA_NJJ@Z
bool unit_can_access_object(long unit_index, long object_index)
{
    bool can_access = true;
    if (((1 << object_get_type(unit_index)) & _object_mask_biped) && ((1 << object_get_type(object_index)) & _object_mask_item) != 0) {
        float sink_depth = ((scenario *)global_scenario)->soft_surfaces_block[0].maximum_sink_depth[4];
        collision_result collision;
        collision.global_material_type.m_index = NONE;
        real_point3d pill_points[3];
        float pill_height;
        float pill_radius;
        biped_get_physics_pill_from_definition(unit_index, &pill_points[0], &pill_height, &pill_radius);
        real_point3d top_points[3];
        top_points[0] = pill_points[0];
        top_points[0].z = pill_points[0].z + pill_height;
        real_point3d object_points[3];
        bool object_attached;
        if (units_access_get_ultimate_parent(object_index) != object_index) {
            object_get_origin(object_index, &object_points[0]);
            object_attached = true;
        } else {
            object_get_center_of_mass(object_index, &object_points[0]);
            object_attached = false;
        }
        real_point3d raised_point = object_points[0];
        raised_point.z = object_points[0].z + sink_depth;
        if (collision_test_line(_collision_test_for_unit_access_obstruction_flags, &top_points[0], &object_points[0], unit_index, object_index, &collision) &&
            collision_test_line(_collision_test_for_unit_access_obstruction_flags, &pill_points[0], &object_points[0], unit_index, object_index, &collision) &&
            (sink_depth == 0.0f || object_attached ||
             collision_test_line(_collision_test_for_unit_access_obstruction_flags, &top_points[0], &raised_point, unit_index, object_index, &collision))) {
            real_vector3d direction;
            real_vector3d perpendicular;
            vector_from_points3d(&pill_points[0], &object_points[0], &direction);
            cross_product3d(&direction, global_up3d, &perpendicular);
            if (normalize3d(&perpendicular) == 0.0f)
                perpendicular = *global_right3d;
            float pill_offset = 0.075f;
            point_from_line3d(&pill_points[0], &perpendicular, pill_offset, &pill_points[1]);
            point_from_line3d(&pill_points[0], &perpendicular, -pill_offset, &pill_points[2]);
            point_from_line3d(&top_points[0], &perpendicular, pill_offset, &top_points[1]);
            point_from_line3d(&top_points[0], &perpendicular, -pill_offset, &top_points[2]);
            collision_result object_collision;
            object_collision.global_material_type.m_index = NONE;
            float object_offset = 0.05f;
            s_collision_test_flags object_flags = { 0x24801, 0 };
            point_from_line3d(&object_points[0], &perpendicular, object_offset, &object_points[1]);
            point_from_line3d(&object_points[0], &perpendicular, -object_offset, &object_points[2]);
            if (collision_test_line(object_flags, &object_points[0], &object_points[1], unit_index, object_index, &object_collision))
                object_points[1] = object_collision.point;
            if (collision_test_line(object_flags, &object_points[0], &object_points[2], unit_index, object_index, &object_collision))
                object_points[2] = object_collision.point;
            if (collision_test_line(_collision_test_for_unit_access_obstruction_flags, &top_points[1], &object_points[1], unit_index, object_index, &collision) &&
                collision_test_line(_collision_test_for_unit_access_obstruction_flags, &top_points[2], &object_points[2], unit_index, object_index, &collision) &&
                collision_test_line(_collision_test_for_unit_access_obstruction_flags, &pill_points[1], &object_points[1], unit_index, object_index, &collision) &&
                collision_test_line(_collision_test_for_unit_access_obstruction_flags, &pill_points[2], &object_points[2], unit_index, object_index, &collision))
                can_access = false;
        }
    }
    return can_access;
}



// @address 0xe97c0 ?unit_fix_position@@YA_NJJPBTreal_point3d@@0PAT1@MM_N@Z
bool unit_fix_position(long unit_index, long line_of_site_object_index, real_point3d const *known_safe_location, real_point3d const *new_position, real_point3d *final_position,
    float minimum_xy_radius, float max_radius_fudge_factor, bool fix_below_new_position)
{
    bool result = false;
    s_object_header *header = object_header_get(unit_index);
    unit_datum *unit = (unit_datum *)header->datum;
    if (g_havok_globals.rigid_bodies_active)
    {
        if (unit->object.parent_object_index == NONE)
        {
            bool reset_on_exit = false;
            if (unit->object.havok_component_index == NONE)
            {
                havok_object_activate(unit_index);
                reset_on_exit = true;
            }
            if (unit->object.havok_component_index != NONE)
            {
                long component_index = unit->object.havok_component_index;
                int component_slot = component_index & 0xffff;
                c_havok_component *component =
                    &((c_havok_component *)g_havok_component_data->data)[component_slot];
                long body_slot = component->m_object_postion_controlling_rigid_body_index;
                if (body_slot < 0 || body_slot >= component->get_rigid_body_count())
                    body_slot = -1;
                short rigid_body_index = (short)body_slot;
                if (rigid_body_index != NONE)
                {
                    real_point3d origin;
                    real_point3d center;
                    real_vector3d velocity;
                    real_point3d raycast_center;
                    s_location location;
                    const real_point3d *override_point = 0;
                    float search_radius = max_radius_fudge_factor;
                    object_get_origin(unit_index, &origin);
                    object_get_center_of_mass(unit_index, &center);
                    velocity.i = center.x - origin.x;
                    velocity.j = center.y - origin.y;
                    velocity.k = center.z - origin.z;
                    const real_point3d *desired_point = new_position ? new_position : &origin;
                    center = *desired_point;
                    if (known_safe_location != 0)
                        override_point = known_safe_location;
                    else if (unit->unit.player_index != NONE && line_of_site_object_index != NONE)
                    {
                        long root = line_of_site_object_index;
                        long leaf = line_of_site_object_index;
                        do
                        {
                            leaf = root;
                            root = unit_get(root)->object.parent_object_index;
                        } while (root != NONE);
                        if (line_of_site_object_index == leaf)
                        {
                            s_object_header *parent_header = object_header_get(line_of_site_object_index);
                            unit_datum *parent_unit = (unit_datum *)parent_header->datum;
                            if (flag_test(parent_unit->object.physics_flags, (long)_object_connected_to_physics_bit) && ((1 << parent_header->object_type) & _object_mask_unit) != 0)
                                override_point = object_get_center_of_mass(line_of_site_object_index, &raycast_center);
                        }
                    }
                    for (short tries = 0; tries < 3; tries++)
                    {
                        if (component->rigid_body_calculate_fixed_position(rigid_body_index,
                            (header->object_type ? _havok_group_vehicles : _havok_group_bipeds),
                                &center, &velocity, &origin, &location, minimum_xy_radius, search_radius, fix_below_new_position,
                                override_point, line_of_site_object_index))
                        {
                            if (final_position != 0)
                            {
                                *final_position = origin;
                            }
                            result = true;
                            break;
                        }
                        search_radius = search_radius * 2.0f;
                    }
                    if (result)
                    {
                        object_set_position_direct(unit_index, &origin, 0, 0, &location, false);
                        object_set_at_rest(unit_index, false);
                    }
                }
            }
            if (reset_on_exit && (header->flags & FLAG(_object_header_active_bit)) == 0)
                havok_object_deactivate(unit_index);
        }
    }
    else if (new_position != 0)
    {
        object_set_position_direct(unit_index, new_position, 0, 0, 0, false);
        if (final_position != 0)
        {
            *final_position = *new_position;
        }
    }
    return result;
}

 

static __forceinline bool units_game_simulation_is_predicted()
{
    bool predicted = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        predicted = true;
    return predicted;
}



// @rdata 0x82033e58
static const float k_units_melee_attack_ray_offset = 0.2f;
static __forceinline bool units_melee_attack_seat_allows_damage(const unit_seat *seat)
{
    return (seat->flags >> _unit_seat_boarding_bit) & 1;
}
struct s_model_damage_info;
static __forceinline c_global_material_type units_melee_attack_material(short index)
{
    c_global_material_type material;
    material.m_index = index;
    return material;
}
static __forceinline void units_melee_attack_material_initialize(c_global_material_type *material)
{
    material->m_index = NONE;
}
static __forceinline void units_melee_attack_target_initialize(s_unit_player_melee_damage_target *target)
{
    units_melee_attack_material_initialize(&target->global_material_type);
    memset(target, 0, sizeof(*target));
}
static __forceinline long units_melee_attack_abs(long value)
{
    return value >= 0 ? value : -value;
}
static __forceinline float units_melee_attack_aiming_i_get(const unit_datum *unit)
{
    const unit_datum *const *unit_reference = &unit;
    return (*unit_reference)->unit.aiming_vector.i;
}
static __forceinline const float &units_melee_attack_bounds_k_get(const real_vector3d *bounds)
{
    const real_vector3d *const *bounds_reference = &bounds;
    return (*bounds_reference)->k;
}
static __forceinline void units_melee_attack_copy_point(const real_point3d *source, real_point3d *destination)
{
    *destination = *source;
}
static __forceinline void units_melee_attack_copy_vector(const real_vector3d *source, real_vector3d *destination)
{
    *destination = *source;
}
static __forceinline float units_melee_attack_dot_normal_point(const real_vector3d *normal, const real_point3d *point)
{
    return normal->i * point->x + (normal->j * point->y + normal->k * point->z);
}
static __forceinline unsigned char units_melee_attack_damage_reporting_info_build(unsigned char type, unsigned char modifier)
{
    s_melee_damage_reporting_info info;
    info.fields.type = type;
    info.fields.modifier = modifier;
    return info.value;
}


// @address 0x341378 ?unit_cause_player_melee_attack@@YAXJJFM@Z
void unit_cause_player_melee_attack(long unit_index, long unit_action, short melee_prediction_type, float scale)
{
    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    const real_vector3d *up_vector = global_up3d;
    long weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
    long target_index = NONE;
    short target_type = NONE;
    unsigned char reporting_info = units_melee_attack_damage_reporting_info_build(_damage_reporting_type_melee, _damage_reporting_modifier_none);
    long effect_index = NONE;
    long response_effect_index = NONE;
    long clang_effect_index = NONE;
    long breakable_surface_set_index = NONE;
    long clang_response_effect_index = NONE;
    long breakable_surface_index = NONE;
    long breakable_surface_instance_index = NONE;
    long model_region_index = NONE;
    c_global_material_type material = k_global_material_type_invalid;
    long breakable_surface_bsp_index = NONE;
    long breakable_surface_cluster_index = NONE;
    real_point3d position;
    units_melee_attack_copy_point(&unit->object.relative_position, &position);
    real_vector3d normal;
    units_melee_attack_copy_vector(up_vector, &normal);
    long best_distance = 0x7fffffff;
    float best_fraction;
    bool allied = false;
    bool synchronized = false;
    bool clang = false;
    bool play_response = true;
    if (weapon_index != NONE)
    {
        struct weapon_definition *weapon_definition = (struct weapon_definition *)tag_get(0, 
            unit_get(weapon_index)->object.definition_index);
        reporting_info = units_melee_attack_damage_reporting_info_build(weapon_definition->melee_damage_reporting_type, _damage_reporting_modifier_none);
        real_point3d camera_position;
        unit_get_camera_position(unit_index, &camera_position);
        const real_vector3d *bounds = &weapon_definition->melee_bounds;
        real_vector3d left;
        real_vector3d up;
        normalize3d(perpendicular3d(&unit->unit.aiming_vector, &left));
        cross_product3d(&unit->unit.aiming_vector, &left, &up);
        scale_vector3d(&left, bounds->i / 2.0f, &left);
        scale_vector3d(&up, bounds->j / 2.0f, &up);
        for (long horizontal = -2; horizontal <= 2; horizontal++)
        {
            for (long vertical = -2; vertical <= 2; vertical++)
            {
                collision_result collision;
                collision.global_material_type.m_index = NONE;
                real_point3d start = camera_position;
                const float *aiming_j = &unit->unit.aiming_vector.j;
                real_vector3d vector;
                const float &left_k = +left.k;
                vector.i = units_melee_attack_bounds_k_get(bounds) * units_melee_attack_aiming_i_get(unit) +
                    (left.i * (float)horizontal + up.i * (float)vertical);
                vector.j = bounds->k * *aiming_j + (left.j * (float)horizontal + up.j * (float)vertical);
                vector.k = bounds->k * unit->unit.aiming_vector.k + (left_k * (float)horizontal + up.k * (float)vertical);
                if (bounds->k > 0.001f)
                {
                    point_from_line3d(&start, &unit->unit.aiming_vector, -k_units_melee_attack_ray_offset, &start);
                    point_from_line3d(&start, &vector, k_units_melee_attack_ray_offset / bounds->k, &start);
                }
                if (unit->object.parent_object_index == NONE && ((1 << definition->type) & _object_mask_biped))
                    biped_fix_position_to_pill(unit_index, &start, (g_havok_constants.havok_collision_tolerance));
                if (collision_test_vector(_collision_test_for_projectiles_flags, true, &start, &vector, unit_index, NONE, NONE, &collision))
                {
                    long original_hit_index = NONE;
                    long hit_index = NONE;
                    unit_datum *hit_object = 0;
                    long distance = units_melee_attack_abs(horizontal) + units_melee_attack_abs(vertical);
                    if (collision.type == _collision_result_object)
                    {
                        original_hit_index = collision.object_index;
                        hit_index = original_hit_index;
                        hit_object = unit_get(hit_index);
                        if (hit_object->object.object_type == _object_type_weapon && hit_object->object.parent_object_index != NONE)
                        {
                            hit_index = hit_object->object.parent_object_index;
                            hit_object = unit_get(hit_index);
                        }
                    }
                    if (hit_index == NONE || !((1 << object_header_get(hit_index)->object_type) & _object_mask_unit))
                    {
                        s_havok_ray_test ray;
                        ray.start_point = start;
                        ray.vector = vector;
                        if (havok_ray_cast(&ray, _havok_group_bipeds, unit->object.havok_component_index, NONE)
                            && ray.object_index != NONE && ((1 << object_header_get(ray.object_index)->object_type) & _object_mask_unit))
                        {
                            hit_index = ray.object_index;
                            collision.object_index = ray.object_index;
                            collision.type = _collision_result_object;
                            collision.fraction = ray.t;
                            float normal_j = ray.collision_normal.j;
                            float normal_k = ray.collision_normal.k;
                            collision.plane.n = ray.collision_normal;
                            point_from_line3d(&ray.start_point, &ray.vector, ray.t, &collision.point);
                            collision.plane.d = ray.collision_normal.i * collision.point.x + (normal_j * collision.point.y + normal_k * collision.point.z);
                            hit_object = unit_get(hit_index);
                        }
                    }
                    switch (collision.type)
                    {
                    case _collision_result_structure:
                    case _collision_result_instanced_geometry:
                        if (target_index == NONE && distance == 0)
                        {
                            best_distance = 0;
                            breakable_surface_set_index = collision.structure_bsp_index;
                            memcpy(&position, &collision.point, sizeof(position));
                            normal = collision.plane.n;
                            material = units_melee_attack_material(collision.global_material_type.m_index);
                            if (collision.flags & FLAG(_collision_surface_breakable_bit))
                            {
                                breakable_surface_index = collision.breakable_surface_set_index;
                                breakable_surface_instance_index = collision.breakable_surface_index;
                                breakable_surface_bsp_index = collision.instanced_geometry_instance_index;
                                breakable_surface_cluster_index = collision.surface_index;
                            }
                        }
                        break;
                    case _collision_result_object:
                    {
                        bool ignore = false;
                        bool hit_allied = false;
                        if ((1 << object_header_get(hit_index)->object_type) & _object_mask_unit)
                        {
                            hit_allied = game_team_is_ally((e_game_team)hit_object->unit.team_index, (e_game_team)unit->unit.team_index);
                            if (hit_allied && (unit->unit.actor_index != NONE || horizontal != 0 || vertical != 0))
                                ignore = true;
                        }
                        else
                            ignore = distance > 0;
                        if (!ignore)
                        {
                            short hit_type = hit_object->object.object_type;
                            bool hit_biped = hit_type == _object_type_biped;
                            bool target_biped = target_type == _object_type_biped;
                            bool better;
                            if (target_index == NONE)
                                better = true;
                            else if (hit_biped != target_biped)
                                better = hit_biped > target_biped;
                            else
                            {
                                if (distance == best_distance)
                                    better = collision.fraction < best_fraction;
                                else
                                    better = distance < best_distance;
                            }
                            if (better)
                            {
                                breakable_surface_set_index = collision.structure_bsp_index;
                                target_type = hit_type;
                                memcpy(&position, &collision.point, sizeof(position));
                                normal = collision.plane.n;
                                material = units_melee_attack_material(collision.global_material_type.m_index);
                                target_index = hit_index;
                                model_region_index = hit_index == original_hit_index ? (short)collision.material_index : NONE;
                                best_fraction = collision.fraction;
                                allied = hit_allied;
                                best_distance = distance;
                            }
                        }
                        break;
                    }
                    }
                }
            }
        }
        material = global_material_resolve_underwater_material_proxy(material, &position);
        unit_determine_melee_damage(unit_index, unit_action, &effect_index, &response_effect_index, &clang_effect_index,
            &clang_response_effect_index);
    }
    else if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_seat *seat = units_seat_element_get(
            (unit_definition *)tag_get(0, unit_get(unit->object.parent_object_index)->object.definition_index), unit->unit.parent_seat_index);
        if (units_melee_attack_seat_allows_damage(seat))
        {
            if (unit_action == _string_id_global__ejection)
            {
                effect_index = definition->eviction_melee_damage.index;
                response_effect_index = definition->eviction_melee_response.index;
                if (seat->boarding_seat != NONE)
                    target_index = unit_seat_get_occupant(unit->object.parent_object_index, seat->boarding_seat);
            }
            else
            {
                effect_index = definition->boarding_melee_damage.index;
                response_effect_index = definition->boarding_melee_response.index;
                target_index = unit->object.parent_object_index;
            }
            if (target_index != NONE)
            {
                unit_definition *target_definition = (unit_definition *)tag_get(0, unit_get(target_index)->object.definition_index);
                if (target_definition->model.index != NONE)
                {
                    s_model_definition *model = (s_model_definition *)tag_get(0, target_definition->model.index);
                    if (model->damage_info.count != 0)
                        material = unit_override_damage_info_material_type(unit->object.parent_object_index,
                            ((s_model_damage_info *)model->damage_info.address)->runtime_global_indirect_material_type);
                }
            }
        }
    }
    if (effect_index != NONE && (target_index != NONE || breakable_surface_instance_index != NONE))
    {
        s_unit_player_melee_damage_target target;
        units_melee_attack_target_initialize(&target);
        bool cause_damage = true;
        s_damage_owner owner;
        damage_compute_damage_owner_from_object_index(unit_index, &owner);
        if (target_index != NONE && ((1 << unit_get(target_index)->object.object_type) & _object_mask_unit))
        {
            float shield = unit_get(target_index)->object.shield_vitality;
            if (shield > 0.0f)
            {
                const s_model_damage_info *info = object_get_damage_info(target_index);
                if (info)
                {
                    material = ((const s_model_damage_info *)info)->runtime_global_shield_material_type;
                    scale = shield;
                }
                material = unit_override_damage_info_material_type(target_index, material);
            }
        }
        target.impact_point = position;
        target.impact_normal = normal;
        target.structure_bsp_index = breakable_surface_set_index;
        target.object_index = target_index;
        target.breakable_surface_set_index = (short)breakable_surface_index;
        target.breakable_surface_index = (short)breakable_surface_instance_index;
        target.instanced_geometry_instance_index = breakable_surface_bsp_index;
        target.surface_index = breakable_surface_cluster_index;
        target.object_material_index = model_region_index;
        target.global_material_type = material;
        target.damage_reporting_info = reporting_info;
        target.scale = PIN(scale, 0.0f, 1.0f);
        long parent_index = unit->object.parent_object_index;
        target.disable_death = false;
        if (parent_index != NONE && unit->unit.parent_seat_index != NONE && allied)
        {
            unit_seat *seat = units_seat_element_get((unit_definition *)tag_get(0, unit_get(parent_index)->object.definition_index),
                unit->unit.parent_seat_index);
            if (!units_melee_attack_seat_allows_damage(seat))
                cause_damage = false;
        }
        unit_determine_melee_contest(unit_index, effect_index, clang_effect_index, &owner, &target, &synchronized, &clang);
        if (cause_damage)
        {
            if (melee_prediction_type == _unit_melee_prediction_remote)
            {
                if (!units_game_simulation_is_predicted())
                    play_response = false;
            }
            else if (melee_prediction_type == _unit_melee_prediction_client)
                simulation_request_unit_melee_damage(unit_index, effect_index, clang_effect_index, &target, false);
            else if (!units_game_simulation_is_predicted() && !(unit_get(unit_index)->object.simulation_flags & FLAG(_object_simulation_multiplayer_cinematic_object_bit)))
                unit_resolve_melee_attack(unit_index, effect_index, clang_effect_index, &owner, &target, synchronized, clang);
        }
    }
    else if (melee_prediction_type == _unit_melee_prediction_client)
        simulation_request_unit_melee_damage(unit_index, NONE, NONE, 0, false);
    if (melee_prediction_type != _unit_melee_prediction_remote)
        unit_set_melee_attack_resolved(unit_index);
    if (units_melee_get_material(material) && play_response)
        unit_cause_melee_damage_response(unit_index, clang ? clang_effect_index : effect_index,
            clang ? clang_response_effect_index : response_effect_index, target_index, material, &position, &normal);
}

// @address 0x342010 ?unit_cause_melee_damage_response@@YAXJJJJVc_global_material_type@@PBTreal_point3d@@PBTreal_vector3d@@@Z
void unit_cause_melee_damage_response(long unit_index, long damage_definition_index, long damage_response_index, long target_object_index,
    c_global_material_type target_global_material_type, const real_point3d *collision_point, const real_vector3d *collision_normal)
{
    unit_datum *unit = unit_get(unit_index);
    real_point3d melee_position;
    real_vector3d melee_direction;
    if (collision_point)
    {
        melee_position = *collision_point;
        // match: 0x342010: without this rotate the supplied x coordinate loads into r27 instead of r28.
        damage_definition_index = (int)_rotl(damage_definition_index, 32);
    }
    else
    {
        melee_position = unit->object.bounding_sphere_center;
        // match: 0x342010: without this rotate the TLS base takes r28 and bounding_center.z moves to r25.
        target_object_index = (int)_rotl(target_object_index, 32);
    }
    if (collision_normal)
        melee_direction = *collision_normal;
    else
        negate_vector3d(&unit->unit.aiming_vector, &melee_direction);
    e_sweetener_size sweetener_size = _medium_sweetener;
    if (target_object_index != NONE)
        sweetener_size = (e_sweetener_size)(unsigned char)((unit_definition *)tag_get(0, unit_get(target_object_index)->object.definition_index))->sweetener_size;
    unit_melee_effects(unit_index, damage_definition_index, target_object_index, sweetener_size, target_global_material_type, &unit->unit.aiming_vector,
        &melee_position, &melee_direction);
    if (damage_response_index != NONE)
    {
        s_damage_data damage_data;
        if (tag_get_group_tag(damage_response_index) == 'jpt!' && !units_game_simulation_is_predicted())
        {
            damage_data_new(&damage_data, damage_response_index);
            damage_data.flags |= FLAG(_damage_from_weapon_bit);
            damage_data.direction = melee_direction;
            damage_data.epicenter = melee_position;
            damage_data.origin = damage_data.epicenter;
            object_cause_damage_simple(&damage_data, unit_index);
        }
        else
        {
            player_effect_start(unit_index, NONE, damage_response_index, damage_owner_unknown(), &melee_direction, 1.0f, 1.0f, 0, false);
        }
    }
}

// @address 0x342a58 unit_create_reflexive_damage
extern "C" void unit_create_reflexive_damage(long unit_index, long damage_effect_or_response_index, float scale)
{
    unit_datum *unit = unit_get(unit_index);
    unsigned long group_tag = tag_get_group_tag(damage_effect_or_response_index);
    if (units_game_simulation_is_predicted() || group_tag == 'drdf')
    {
        s_damage_owner owner = { NONE, NONE, NONE };
        real_vector3d direction = { 0.0f };
        negate_vector3d(&unit->unit.aiming_vector, &direction);
        player_effect_start(unit_index, NONE, damage_effect_or_response_index, &owner, &direction, scale, scale, 0, false);
    }
    else if (!units_game_simulation_is_predicted() && group_tag == 'jpt!')
    {
        s_damage_data damage_data;
        damage_data_new(&damage_data, damage_effect_or_response_index);
        damage_data.flags |= FLAG(_damage_from_weapon_bit);
        negate_vector3d(&unit->unit.aiming_vector, &damage_data.direction);
        damage_data.epicenter = unit->object.bounding_sphere_center;
        damage_data.origin = damage_data.epicenter;
        damage_data.scales[0] = scale;
        object_cause_damage_simple(&damage_data, unit_index);
    }
}
// @address 0xe9f88 ?vehicle_update@@YA_NJ@Z
bool vehicle_update(long vehicle_index)
{
    vehicle_datum *unit = (vehicle_datum *)unit_get(vehicle_index);
    vehicle_definition *definition = (vehicle_definition *)tag_get(0, unit->object.definition_index);
    float boost = unit_compute_boost_fraction(vehicle_index);
    bool physics_disabled = vehicle_physics_disabled(vehicle_index);
    if (unit->object.parent_object_index == NONE && unit_vehicle_is_flying(vehicle_index) != 0)
        object_update_soft_ceiling(vehicle_index, &unit->vehicle.last_soft_ceiling_update_position);
    if (physics_disabled)
        ((c_vehicle_type_component *)((vehicle_datum *)unit_get(vehicle_index))->vehicle.type_state)->deplete_function_variables(vehicle_index);
    real_point3d *center_of_mass = &unit->vehicle.pathfinding_point;
    unit->vehicle.pathfinding_structure_index = NONE;
    unit->vehicle.pathfinding_surface_index = NONE;
    unit->vehicle.pathfinding_instanced_geometry_index = NONE;
    unit->vehicle.pathfinding_object_index = NONE;
    unit->vehicle.pathfinding_bsp_reference = 0xffffffff;
    unit->vehicle.pathfinding_sector.m_bsp_index = NONE;
    unit->vehicle.pathfinding_sector.sector_index = 0xffff;
    object_get_center_of_mass(vehicle_index, center_of_mass);
    if (FLAG_TEST(unit->object.flags, _object_connected_to_map_bit))
        object_in_early_mover_physics_update(vehicle_index);
    if (boost != 0.0f)
    {
        c_multi_unit_passenger_iterator iterator;
        iterator.begin(vehicle_index);
        if (iterator.next())
        {
            do
            {
                long passenger_index = iterator.m_passenger_unit_index;
                vehicle_datum *passenger = (vehicle_datum *)unit_get(passenger_index);
                if (passenger->unit.player_index != NONE)
                {
                    long damage_index;
                    if (unit_seat_test_flag(passenger_index, passenger->unit.parent_seat_index, _unit_seat_is_driver_bit))
                        damage_index = definition->driver_boost_damage_effect_or_response.index;
                    else
                        damage_index = definition->rider_boost_damage_effect_or_response.index;
                    if (damage_index != NONE)
                        unit_create_reflexive_damage(passenger_index, damage_index, boost);
                }
            } while (iterator.next());
        }
    }
    return false;
}


static __forceinline unsigned char unit_use_current_equipment(long unit_index)
{
    long equipment_index = unit_get(unit_index)->unit.equipment_object_index;
    unsigned char result = false;
    if (equipment_index != NONE)
        result = equipment_activate(equipment_index, unit_index, 0);
    return result;
}

// @address 0x580318 unit_actor_try_use_equipment
extern "C" unsigned char unit_actor_try_use_equipment(long actor_index, long unit_index)
{
    unsigned char result = false;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->unit_index == unit_index && actor->unit_index != NONE) {
        result = unit_use_current_equipment(actor->unit_index);
    }
    return result;
}

// @address 0x340a30 ?unit_cause_ai_melee_attack@@YAXJF@Z
void unit_cause_ai_melee_attack(long unit_index, short melee_type)
{
    if (game_simulation::game_is_predicted())
        return;

    unit_datum *unit = unit_get(unit_index);
    unit_definition *definition = (unit_definition *)tag_get(0, unit->object.definition_index);
    long damage_definition_index;
    switch (melee_type)
    {
    case _unit_melee_landing:
        damage_definition_index = definition->landing_melee_damage.index;
        break;
    case _unit_melee_flurry:
        damage_definition_index = definition->flurry_melee_damage.index;
        break;
    default:
        damage_definition_index = definition->melee_damage.index;
        if (unit->unit.actor_index != NONE)
        {
            character_weapon_properties *properties = actor_weapon_properties_get(unit->unit.actor_index);
            if (properties && properties->melee_damage.index != NONE)
                damage_definition_index = properties->melee_damage.index;
        }
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
        {
            unit_definition *parent_definition = (unit_definition *)tag_get(0,
                unit_get(unit->object.parent_object_index)->object.definition_index);
            if (FLAG_TEST(parent_definition->seats[unit->unit.parent_seat_index].flags, _unit_seat_boarding_bit))
                damage_definition_index = definition->boarding_melee_damage.index;
        }
        else
        {
            long weapon_index = unit_inventory_try_get_weapon(unit_index, unit->unit.current_weapon_index);
            if (weapon_index != NONE)
            {
                struct weapon_definition *weapon_definition =
                    (struct weapon_definition *)tag_get(0, unit_get(weapon_index)->object.definition_index);
                if (FLAG_TEST(weapon_definition->flags, _weapon_non_players_use_melee_damage_bit))
                    damage_definition_index = weapon_definition->melee_attack_damage;
            }
        }
        break;
    }
    if (damage_definition_index == NONE)
        return;

    real_vector3d forward = unit->object.forward;
    real_vector3d backward;
    negate_vector3d(&forward, &backward);
    real_point3d position;
    switch (melee_type)
    {
    case _unit_melee_landing:
        object_get_origin(unit_index, &position);
        point_from_line3d(&position, global_up3d, 0.1f, &position);
        break;
    case _unit_melee_default:
    {
        object_marker marker;
        if (internal_object_get_markers_by_string_id(unit_index, _string_id_global__melee, &marker, 1, false) == 1)
        {
            collision_result collision;
            collision.global_material_type.m_index = NONE;
            position = marker.matrix.position;
            forward = marker.matrix.forward;
            if (collision_test_line(_collision_test_for_melee_obstruction_flags, &unit->object.bounding_sphere_center, &position, unit_index, NONE, &collision))
                position = unit->object.bounding_sphere_center;
            break;
        }
    }
    default:
        position = unit->object.bounding_sphere_center;
        break;
    }

    c_animation_channel *channel = motor_animation_resource_get_channel(unit_index, _motor_resource_state);
    long attack_time = game_time_get() - game_seconds_to_ticks_round(channel->get_authored_time());

    s_damage_data damage;
    damage_data_new(&damage, damage_definition_index);
    object_get_location(unit_index, &damage.location);
    damage.damage_reporting_info = _damage_reporting_type_melee << 2;
    damage_compute_damage_owner_from_object_index(unit_index, &damage.damage_owner);
    damage.origin = position;
    damage.epicenter = unit->object.bounding_sphere_center;
    damage.damage_creating_object_index = unit_index;
    damage.area_of_effect_forward = forward;
    damage.melee_damage_unique_identifier = (attack_time & 0xffff) | (unit_index & 0xffff0000);
    damage.flags |= FLAG(_damage_area_effect_damage_targets_bit);
    long object_index = area_of_effect_cause_damage(&damage, NONE, unit_index);
    if (object_index != NONE)
        damage.global_material_type = object_get_default_material(object_index);
    if (units_melee_get_material(damage.global_material_type))
        unit_melee_effects(unit_index, damage_definition_index, NONE, _small_sweetener, damage.global_material_type, &forward,
            &position, &backward);
}

// 0x329390 natural source

static __forceinline void *units_pickup_object_get_and_verify_type(long object_index, unsigned long type_mask)
{
    (void)type_mask;
    return unit_get(object_index);
}
static __forceinline void *units_pickup_tag_get(unsigned long group_tag, long tag_index)
{
    (void)group_tag;
    return tag_get(0, tag_index);
}
static __forceinline struct weapon_definition *units_pickup_weapon_get_definition(long weapon_index)
{
    weapon_datum *weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(weapon_index, _object_mask_weapon);
    return (struct weapon_definition *)units_pickup_tag_get(_units_pickup_weapon_tag, weapon->definition_index);
}
static __forceinline bool units_pickup_weapon_must_be_readied(long weapon_index)
{
    struct weapon_definition *definition = units_pickup_weapon_get_definition(weapon_index);
    bool result = definition->m_flags.test(_weapon_must_be_readied_bit);
    return result;
}
static __forceinline bool units_pickup_weapon_can_be_dual_wielded(long weapon_index)
{
    struct weapon_definition *definition = units_pickup_weapon_get_definition(weapon_index);
    bool result = definition->m_flags.test(_weapon_can_be_dual_wielded_bit)
        || definition->m_flags.test(_weapon_can_only_be_dual_wielded_bit);
    return result;
}
static __forceinline bool units_pickup_weapon_can_only_be_dual_wielded(long weapon_index)
{
    struct weapon_definition *definition = units_pickup_weapon_get_definition(weapon_index);
    bool result = definition->m_flags.test(_weapon_can_only_be_dual_wielded_bit);
    return result;
}
static __forceinline bool units_pickup_weapon_is_age_based(long weapon_index)
{
    weapon_datum *weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(weapon_index, _object_mask_weapon);
    return weapon_is_age_based(weapon->definition_index);
}
static __forceinline float units_pickup_weapon_get_age(long weapon_index)
{
    weapon_datum *weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(weapon_index, _object_mask_weapon);
    return weapon->age;
}
static __forceinline bool units_pickup_game_is_multiplayer()
{
    bool result = game_globals->options.game_mode == _game_mode_multiplayer;
    return result;
}
static __forceinline c_game_engine *units_pickup_current_game_engine()
{
    s_game_engine_globals *globals = game_engine_globals;
    if (globals->game_engine_index >= _game_engine_type_ctf && globals->game_engine_index <= _game_engine_type_infection)
        return game_engines[globals->game_engine_index];
    return 0;
}
static __forceinline bool units_pickup_game_engine_allow_weapon_pickup(long player_index, long weapon_index)
{
    bool result = true;
    c_game_engine *engine = units_pickup_current_game_engine();
    if (engine)
        result = engine->allow_weapon_pickup(player_index, weapon_index);
    return result;
}

// @address 0x33f1e0 ?unit_can_pickup_weapon@@YA_NJJW4e_weapon_addition_method@@PAUunit_weapon_pickup_result@@@Z
// match: 0x33f1e0: pointer __restrict qualifier prevents alias reload
bool unit_can_pickup_weapon(long unit_index, long weapon_index, e_weapon_addition_method mode, unit_weapon_pickup_result *__restrict result)
{
    bool can_pickup = false;
    if (unit_can_use_weapon_in_seat(unit_index, NONE, weapon_index))
    {
        unit_datum *unit = (unit_datum *)units_pickup_object_get_and_verify_type(unit_index, _object_mask_unit);
        weapon_datum *weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(
            weapon_index, _object_mask_weapon);
        struct weapon_definition *weapon_definition = (struct weapon_definition *)units_pickup_tag_get(
            _units_pickup_weapon_tag, weapon->definition_index);
        long matching_inventory_index = NONE;
        bool weapon_is_empty = false;
        bool has_matching_rounds = false;
        long matching_rounds = 0;
        bool can_be_dual_wielded = false;
        bool can_only_be_dual_wielded = false;
        bool magazine_is_empty = false;
        bool magazine_has_rounds = false;
        bool infinite_ammo = unit->unit.player_index != NONE && units_pickup_game_is_multiplayer()
            ? game_engine_player_has_infinite_ammo(unit->unit.player_index)
            : false;
        for (long magazine_index = 0; magazine_index < weapon_definition->magazines.count(); magazine_index++)
        {
            weapon_magazine_definition *magazine = (weapon_magazine_definition *)tag_block_get_element_with_size(
                &weapon_definition->magazines, magazine_index, sizeof(weapon_magazine_definition));
            if (magazine->rounds_total_maximum > 0)
            {
                if (!infinite_ammo && weapon->magazines[magazine_index].rounds_loaded == 0
                    && weapon->magazines[magazine_index].rounds_inventory == 0)
                    magazine_is_empty = true;
                else
                    magazine_has_rounds = true;
            }
        }
        if (magazine_is_empty && !magazine_has_rounds)
            weapon_is_empty = true;
        can_be_dual_wielded = units_pickup_weapon_can_be_dual_wielded(weapon_index);
        can_only_be_dual_wielded = units_pickup_weapon_can_only_be_dual_wielded(weapon_index);
        for (long inventory_index = 0; inventory_index < 4; inventory_index++)
        {
            if (unit->unit.weapon_object_indices[inventory_index] != NONE)
            {
                weapon_datum *inventory_weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(
                    unit->unit.weapon_object_indices[inventory_index], _object_mask_weapon);
                if (weapon->definition_index == inventory_weapon->definition_index ||
                    weapon_definition->aged_weapon_index == inventory_weapon->definition_index)
                {
                    if (matching_inventory_index == NONE)
                        matching_inventory_index = inventory_index;
                    for (long magazine_index = 0; magazine_index < weapon_definition->magazines.count(); magazine_index++)
                    {
                        long rounds = weapon_get_rounds_inventory(unit->unit.weapon_object_indices[inventory_index], magazine_index, true);
                        if (rounds > 0)
                        {
                            has_matching_rounds = true;
                            matching_rounds += rounds;
                        }
                    }
                }
            }
        }

        memset(result, 0, sizeof(*result));
        long current_weapon_indices[2];
        for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
        {
            result->can_pick_up[weapon_set_index] = true;
            result->can_swap_for_current[weapon_set_index] = true;
            current_weapon_indices[weapon_set_index] = unit_inventory_try_get_weapon(unit_index,
                ((unit_datum *)units_pickup_object_get_and_verify_type(unit_index, _object_mask_unit))
                    ->unit.current_weapon_indices[weapon_set_index]);
            if (current_weapon_indices[weapon_set_index] != NONE)
                (void)units_pickup_weapon_must_be_readied(current_weapon_indices[weapon_set_index]);
            else
                result->can_swap_for_current[weapon_set_index] = false;
        }

        bool other_hand_occupied[2];
        memset(other_hand_occupied, 0, sizeof(other_hand_occupied));
        if (can_be_dual_wielded)
        {
            if (current_weapon_indices[_unit_weapon_set_primary] == NONE || !units_pickup_weapon_can_be_dual_wielded(current_weapon_indices[_unit_weapon_set_primary]))
            {
                result->can_pick_up[1] = false;
                result->can_swap_for_current[1] = false;
            }
            if (can_only_be_dual_wielded)
            {
                result->can_pick_up[0] = false;
                result->can_swap_for_current[0] = false;
            }
            other_hand_occupied[0] = current_weapon_indices[_unit_weapon_set_secondary] != NONE;
            other_hand_occupied[1] = current_weapon_indices[_unit_weapon_set_primary] != NONE;
        }
        else
        {
            result->can_pick_up[1] = false;
            result->can_swap_for_current[1] = false;
        }

        if (matching_inventory_index != NONE)
        {
            for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
            {
                if (!other_hand_occupied[weapon_set_index])
                    result->can_pick_up[weapon_set_index] = false;
                if (result->can_swap_for_current[weapon_set_index])
                {
                    weapon_datum *current_weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(
                        current_weapon_indices[weapon_set_index], _object_mask_weapon);
                    if ((weapon->definition_index != current_weapon->definition_index
                        && weapon_definition->aged_weapon_index != current_weapon->definition_index
                        || weapon->age >= current_weapon->age) &&
                        (weapon->definition_index == current_weapon->definition_index
                            || weapon_definition->aged_weapon_index == current_weapon->definition_index
                            || !other_hand_occupied[weapon_set_index]))
                    {
                        result->can_swap_for_current[weapon_set_index] = false;
                        result->can_pick_up[weapon_set_index] = false;
                    }
                }
            }
        }

        if (weapon_is_empty)
        {
            for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
            {
                if (!has_matching_rounds)
                {
                    other_hand_occupied[weapon_set_index] = false;
                }
                else if (other_hand_occupied[weapon_set_index] && current_weapon_indices[weapon_set_index] != NONE)
                {
                    weapon_datum *current_weapon = (weapon_datum *)units_pickup_object_get_and_verify_type(
                        current_weapon_indices[weapon_set_index], _object_mask_weapon);
                    struct weapon_definition *current_definition = (struct weapon_definition *)units_pickup_tag_get(
                        _units_pickup_weapon_tag, current_weapon->definition_index);
                    if (current_weapon->definition_index == weapon->definition_index)
                    {
                        long rounds = 0;
                        for (long magazine_index = 0; magazine_index < current_definition->magazines.count(); magazine_index++)
                            rounds += weapon_get_rounds_inventory(current_weapon_indices[weapon_set_index], magazine_index, true);
                        if (rounds == matching_rounds)
                            other_hand_occupied[weapon_set_index] = false;
                    }
                }
                if (!other_hand_occupied[weapon_set_index])
                {
                    result->can_pick_up[weapon_set_index] = false;
                    result->can_swap_for_current[weapon_set_index] = false;
                }
            }
        }

        if (unit->unit.actor_index != NONE)
        {
            if (units_pickup_weapon_is_age_based(weapon_index) && units_pickup_weapon_get_age(weapon_index) == 1.0f || weapon_is_empty)
            {
                result->can_pick_up[0] = false;
                result->can_pick_up[1] = false;
                result->can_swap_for_current[0] = false;
                result->can_swap_for_current[1] = false;
            }
        }

        if (units_pickup_weapon_must_be_readied(weapon_index) && !units_pickup_weapon_can_be_dual_wielded(weapon_index) &&
            unit_get_current_backpack_weapon(unit_index) == NONE)
        {
            result->can_swap_for_current[0] = false;
            result->can_swap_for_current[1] = false;
        }

        if (unit->unit.player_index != NONE)
            player_approve_pickup_weapon(unit->unit.player_index, weapon_index, result);

        for (long weapon_set_index = 0; weapon_set_index < 2; weapon_set_index++)
        {
            if (result->can_pick_up[weapon_set_index] || result->can_swap_for_current[weapon_set_index])
            {
                can_pickup = true;
                break;
            }
        }

        if (can_pickup && unit->unit.player_index != NONE && mode != _unit_add_weapon_silently)
            can_pickup = units_pickup_game_engine_allow_weapon_pickup(unit->unit.player_index, weapon_index);
    }
    return can_pickup;
}


static __forceinline void units_swap_weapons_begin(long unit_index)
{
    if (unit_index != NONE)
        first_person_weapon_suspend_weapon_attachment(unit_index, true);
}
static __forceinline void units_swap_weapons_end(long unit_index)
{
    if (unit_index != NONE)
        first_person_weapon_suspend_weapon_attachment(unit_index, false);
}
static __forceinline short units_inventory_get_free_index(long unit_index)
{
    unit_datum *unit = unit_get(unit_index);
    short inventory_index = NONE;
    for (long index = 0; index < 4; index++)
    {
        long weapon_index = unit->unit.weapon_object_indices[index];
        if (weapon_index == NONE)
        {
            inventory_index = (short)index;
            break;
        }
    }
    return inventory_index;
}
static __forceinline void unit_generate_pickup_weapon_event(long unit_index, long weapon_definition_index)
{
    if (unit_index != NONE && weapon_definition_index != NONE)
    {
        unit_datum *unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            long references[1];
            references[0] = unit_index;
            s_pickup_weapon_event event_data;
            event_data.type = 0;
            event_data.weapon.definition_index = weapon_definition_index;
            event_data.type = 0;
            simulation_event_generate_exclusive(_simulation_event_type_unit_pickup, 1, references, unit->unit.player_index, sizeof(event_data),
                &event_data, g_network_configuration.simulation_events[_simulation_event_type_unit_pickup].cancel_timer_milliseconds);
        }
    }
}

// @address 0x33e758 ?unit_add_weapon_to_inventory@@YA_NJJW4e_weapon_addition_method@@@Z
bool unit_add_weapon_to_inventory(long unit_index, long weapon_index, e_weapon_addition_method addition_method)
{
    item_datum *weapon = (item_datum *)unit_get(weapon_index);
    unit_datum *unit = unit_get(unit_index);
    bool result = false;
    action_request backpack_request;
    action_request dual_wield_request;
    action_request primary_request;
    action_request secondary_request;
    if (!FLAG_TEST(weapon->object.object_flags, _object_in_limbo_bit) && weapon->inventory_state == _item_inventory_state_free && unit_can_use_weapon_in_seat(unit_index, NONE, weapon_index))
    {
        bool success = true;
        units_swap_weapons_begin(unit_index);
        if (addition_method == _unit_add_weapon_as_only_weapon)
        {
            unit_delete_all_weapons(unit_index);
        }
        else if (addition_method == _unit_add_weapon_as_primary_weapon || addition_method == _unit_add_weapon_swap_for_primary_weapon)
        {
            long secondary_weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.desired_weapon_index);
            if (secondary_weapon_index != NONE && (!weapon_can_be_dual_wielded(weapon_index)
                || !weapon_can_be_dual_wielded(secondary_weapon_index)))
            {
                bool put_away = false;
                unit_weapon_pickup_result pickup_result;
                if (unit_can_pickup_weapon(unit_index, secondary_weapon_index, addition_method, &pickup_result) && pickup_result.can_pick_up[1])
                    put_away = unit_put_away_weapon(unit_index, 1, true);
                if (!put_away)
                    action_submit(unit_index, _action_secondary_weapon_drop);
            }
            if (success && addition_method == _unit_add_weapon_swap_for_primary_weapon)
            {
                if (unit_get_current_backpack_weapon(unit_index) != NONE)
                {
                    memset(&backpack_request, 0, sizeof(backpack_request));
                    units_action_request_new(&backpack_request, _action_primary_weapon_drop);
                    backpack_request.weapon_drop.dont_ready_next_weapon = true;
                    success = action_submit(unit_index, &backpack_request);
                }
                else if (secondary_weapon_index != NONE)
                {
                    success = unit_put_away_weapon(unit_index, 0, true);
                }
                else
                {
                    success = action_submit(unit_index, _action_primary_weapon_drop);
                }
            }
        }
        else if (addition_method == _unit_add_weapon_as_secondary_weapon || addition_method == _unit_add_weapon_swap_for_secondary_weapon || addition_method == _unit_add_weapon_as_secondary_weapon_silently)
        {
            long primary_weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
            success = primary_weapon_index != NONE && weapon_can_be_dual_wielded(primary_weapon_index)
                && weapon_can_be_dual_wielded(weapon_index);
            if (success && addition_method == _unit_add_weapon_swap_for_secondary_weapon)
            {
                memset(&dual_wield_request, 0, sizeof(dual_wield_request));
                units_action_request_new(&dual_wield_request, _action_secondary_weapon_drop);
                dual_wield_request.weapon_drop.dont_ready_next_weapon = true;
                success = action_submit(unit_index, &dual_wield_request);
            }
        }
        if (success && addition_method == _unit_add_weapon_as_primary_weapon)
        {
            long primary_weapon_index = unit_inventory_try_get_weapon(unit_index, unit_get(unit_index)->unit.current_weapon_index);
            if (primary_weapon_index != NONE && weapon_is_support_weapon(primary_weapon_index))
                success = action_submit(unit_index, _action_primary_weapon_drop);
        }
        if (success)
        {
            short weapon_set_index = 0;
            if (addition_method == _unit_add_weapon_as_secondary_weapon || addition_method == _unit_add_weapon_swap_for_secondary_weapon || addition_method == _unit_add_weapon_as_secondary_weapon_silently)
                weapon_set_index = 1;
            else
                weapon_set_index = 0;
            unit_weapon_pickup_result pickup_result;
            success = success && unit_can_pickup_weapon(unit_index, weapon_index, addition_method, &pickup_result);
            success = success && pickup_result.can_pick_up[weapon_set_index];
        }
        short inventory_index;
        if (success)
        {
            inventory_index = units_inventory_get_free_index(unit_index);
            success = success && inventory_index != NONE;
        }
        if (success)
        {
            if (weapon->object.parent_object_index != NONE)
                object_detach(weapon_index);
            unit_inventory_set_weapon_index(unit_index, inventory_index, weapon_index, (e_unit_drop_type)NONE);
            switch (addition_method)
            {
            case _unit_add_weapon_normally:
            case _unit_add_weapon_silently:
                unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (signed char)unit_weapon_next_index(unit_index, NONE, unit->unit.current_weapon_index, 0);
                if (addition_method == _unit_add_weapon_silently && unit->unit.desired_weapon_indices[_unit_weapon_set_primary] == inventory_index)
                {
                    memset(&primary_request, 0, sizeof(primary_request));
                    units_action_request_new(&primary_request, _action_primary_weapon_switch);
                    primary_request.weapon_switch.force_immediate_switch = true;
                    primary_request.weapon_switch.switch_silently = true;
                    action_submit(unit_index, &primary_request);
                }
                else if (addition_method == _unit_add_weapon_silently)
                {
                    item_show_inventory_unattached(weapon_index, unit_index);
                    weapon_stow(weapon_index, unit_index);
                }
                break;
            case _unit_add_weapon_as_only_weapon:
            case _unit_add_weapon_as_primary_weapon:
            case _unit_add_weapon_swap_for_primary_weapon:
                unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (signed char)inventory_index;
                action_submit(unit_index, _action_primary_weapon_switch);
                break;
            case _unit_add_weapon_as_secondary_weapon:
            case _unit_add_weapon_swap_for_secondary_weapon:
                unit->unit.desired_weapon_indices[_unit_weapon_set_secondary] = (signed char)inventory_index;
                action_submit(unit_index, _action_secondary_weapon_switch);
                break;
            case _unit_add_weapon_as_secondary_weapon_silently:
            {
                unit->unit.desired_weapon_indices[_unit_weapon_set_secondary] = (signed char)inventory_index;
                memset(&secondary_request, 0, sizeof(secondary_request));
                units_action_request_new(&secondary_request, _action_secondary_weapon_switch);
                secondary_request.weapon_switch.force_immediate_switch = true;
                secondary_request.weapon_switch.switch_silently = true;
                action_submit(unit_index, &secondary_request);
                break;
            }
            default:
                // match: 0x33e758: unreachable hint omits dead branch check
                __assume(0);
            }
            if (unit->unit.player_index != NONE)
                units_player_handle_weapon_put_away(unit->unit.player_index, inventory_index);
            if (addition_method != _unit_add_weapon_silently && addition_method != _unit_add_weapon_as_secondary_weapon_silently)
                unit_generate_pickup_weapon_event(unit_index, weapon->object.definition_index);
            result = true;
        }
        units_swap_weapons_end(unit_index);
    }
    return result;
}


// match: noalias declaration preserves caller live registers

// @rdata 0x8202a6fc
static const float units_toss_maximum_speed = 4.0f;

static __forceinline long units_toss_accepted_physics_object(long object_index)
{
    long result = NONE;
    unit_datum *object = unit_get(object_index);
    unsigned long flags = object->object.physics_flags;
    if ((bool)((flags >> _object_accepted_local_physics_bit) & 1) && ((bool)((flags >> _object_was_in_local_physics_bit) & 1) || (bool)((flags >> _object_in_local_physics_bit) & 1)))
        result = object->object.local_physics_space_object_index;
    return result;
}

static __forceinline void units_toss_clear_early_mover_flag(unsigned long *flags)
{
    *flags &= ~FLAG(_object_in_water_bit);
}

// @address 0x340150
void unit_toss_item(long unit_index, long item_index, long drop_marker, float toss_scale, bool toss_randomly)
{
    unit_datum *unit = unit_get(unit_index);
    item_datum *item = (item_datum *)unit_get(item_index);
    object_marker marker;
    if (drop_marker == NONE || drop_marker == 0)
        drop_marker = internal_object_get_markers_by_string_id(unit_index, _string_id_global__drop, &marker, 1, false) ? _string_id_global__drop : _string_id_global__right_hand;
    object_attach_to_marker(unit_index, drop_marker, item_index, _string_id_empty_string);
    object_detach(item_index);
    if (toss_randomly && (bool)((unit->object.damage_flags >> _object_dead_bit) & 1) && ((1 << item->object.object_type) & _object_mask_weapon))
        item_index = weapon_respond_to_drop(item_index);
    item_maintain_z_up(item_index);
    real_vector3d unit_velocity;
    real_point3d center_of_mass;
    real_vector3d early_mover_velocity;
    real_vector3d early_mover_angular_velocity;
    object_get_velocities(unit_index, &unit_velocity, 0);
    object_get_center_of_mass(item_index, &center_of_mass);
    bool early_mover = object_get_early_mover_local_space_velocity(
        item_index, &center_of_mass, &early_mover_velocity, &early_mover_angular_velocity, true, false);
    if (early_mover)
        subtract_vectors3d(&unit_velocity, &early_mover_velocity, &unit_velocity);
    // match: 0x340150: removing this calculation swaps f9 and f28 in the fmadds at 0x32a564.
    float velocity_squared = magnitude_squared3d(&unit_velocity);
    real_vector3d toss_velocity;
    float random_magnitude;
    if (toss_randomly)
    {
        random_magnitude = _real_random_range(TLS_RANDOM_SEED, 0.8f, 1.2f);
        _random_vector_in_cone3d(TLS_RANDOM_SEED, "item-toss-vector", "..\\units\\units.cpp", 9648, &unit->unit.aiming_vector, 0.0f,
            0.3926991f, &toss_velocity);
        scale_vector3d(&toss_velocity, random_magnitude, &toss_velocity);
    }
    else
    {
        random_magnitude = 1.0f;
        scale_vector3d(&unit->unit.aiming_vector, random_magnitude, &toss_velocity);
    }
    scale_vector3d(&unit->unit.aiming_vector, dot_product3d(&unit_velocity, &unit->unit.aiming_vector), &unit_velocity);
    add_vectors3d(&toss_velocity, &unit_velocity, &toss_velocity);
    if (units_toss_accepted_physics_object(unit_index) == NONE)
        limit3d(&toss_velocity, units_toss_maximum_speed);
    item->ignore_object_index = unit_index;
    units_toss_clear_early_mover_flag(&item->object.physics_flags);
    if (early_mover)
        add_vectors3d(&toss_velocity, &early_mover_velocity, &toss_velocity);
    object_set_velocities(item_index, global_zero_vector3d, global_zero_vector3d);
    if (!((((item_datum *)unit_get(item_index))->inventory_flags >> _item_does_not_accelerate_bit) & 1))
        object_apply_acceleration(item_index, NONE, 0, &toss_velocity, 0);
    if (!simple_fix_havok_object_position(item_index, unit_index, 0.0f, _havok_group_item) &&
        !simulation_query_object_is_predicted(item_index) && game_globals->options.game_mode == _game_mode_campaign)
        object_delete(item_index);
}
