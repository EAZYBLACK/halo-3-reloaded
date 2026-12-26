// objectslibxbox/damage.obj: from the records 0xc1dc8 0xdd9e0 0xde6a0 0xf4318 0xf43c8 0xf4ee8 0xf5460 0xf56d8 0xf5770 0xf5930 0xf5a58 0xf5af0 0x120488 0x1d1d38 0x2503e8 0x250408 0x3362d8 0x336398 0x336708 0x3367c0 0x336950 0x336ba0 0x336bc0 0x337350 0x337520 0x337638 0x337698 0x3376a8 0x337798 0x337c40 0x337df0 0x337f80 0x3387d0 0x338d48 0x338e98 0x339050 0x3394d0 0x3396b8 0x339c80 0x339f48 0x339fb0 0x33a1f0 0x33a4e0 0x33a668 0x33a760 0x33a980 0x33b3a8 0x33b5c8 0x33b630 0x33bc50 0x33bfa8 0x33c260 0x33c5d0 0x33c698 0x33c760 0x33c850 0x33c980 0x33ccd8 0x33ce18 0x33d180 0x33d2a8 0x33d3f0 0x33d538 0x33d9d8 0x33dc00 0x33e310
// @flags /TP /O2 /Oc
#include "game/game_simulation_types.h"
#include "math/real_math_constants.h"
#include "physics/physics_model_types.h"
#include "effects/effect_creation.h"
#include "objects/damage.h"
#include "objects/damage_reporting_types.h"
#include "models/model_types.h"
#include "game/materials_definitions.h"
#include "objects/object_header.h"
#include "objects/damage_section_response_types.h"
#include "objects/damage_globals.h"
#include "objects/object_reference_types.h"
#include "physics/physics_model_constraint_types.h"
#include "game/game_achievements_types.h"
#include "physics/collision_types.h"
#include "math/real_math.h"
#include "math/random_math_range.h"
#include "memory/data_types.h"
#include "math/matrix_math_types.h"
#include "cseries/cseries.h"
#include "cseries/cseries_wrapped.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "objects/object_types.h"
#include "game/game_types.h"
#include "game/game_globals_storage.h"
#include "game/game_skulls.h"
#include "game/player_traits.h"
#include "game/player_types.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "units/unit_passenger_iterator.h"
#include "units/motor_task.h"
#include "units/unit_seat.h"
#include "units/action_request.h"
#include "units/unit_types.h"
#if !defined(_XBOX) || defined(__clang__)
extern "C" void port_bot_shot_landed(long owner_player_index, long victim_player_index, short shot_id);
#endif
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x7a331c ?k_global_material_type_invalid@@3Vc_global_material_type@@B
// @address 0x105770 ?bsearch_elements@@YAJPBX0JJP6AJ000@Z0@Z
// @address 0x22ab90 ?game_difficulty_get_value_by_difficulty@@YAMFF@Z
// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z
// @address 0x2743b0 ?model_find_region_by_name@@YAJJJ@Z
// @address 0x274c60 ?model_find_region_by_physics_region_index@@YAJJJ@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xee4f0 ?object_get_damage_info@@YAPBUs_model_damage_info@@J@Z
// @address 0x261848 ?get_rigid_body_index@c_runtime_node_to_physics_model_rigid_body_index_mapping@@QBAJJJ@Z
// @address 0x351498 ?damage_section_damage_all_constraints@@YAXPBUs_model_damage_info@@PBUs_instantaneous_damage_response@@GPAG@Z
#include <stdlib.h>
#include "units/unit_seat_flags.h"
#include "physics/collision_bsp_types.h"
#include "objects/object_type_definition.h"
#include "math/real_math_types.h"
#include "objects/damage_aftermath_types.h"
#include <string.h>
#include <float.h>
#include <ppcintrinsics.h>
#include <new>
#include "game/game.h"
#include "game/game_engine.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "ai/ai.h"
#include "creatures/creatures.h"
#include "creatures/creature_definitions.h"
#include "effects/effects.h"
#include "game/game_engine_sandbox.h"
#include "game/game_engine_team.h"
#include "game/player_training.h"
#include "hs/object_lists.h"
#include "items/equipment.h"
#include "items/items.h"
#include "items/projectiles.h"
#include "items/weapons.h"
#include "math/integer_math.h"
#include "models/models.h"
#include "objects/damage_owner.h"
#include "physics/havok.h"
#include "physics/havok_utilities.h"
#include "render/render_objects_static_lighting.h"
#include "game/game_allegiance.h"
#include "game/game_engine_spawn_influencer.h"
#include "physics/physics_model_definitions.h"
#include "units/vehicle_utilities.h"
#include "ai/character_definitions.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "cseries/sort.h"
#include "game/game_globals.h"
#include "game/game_globals_inline.h"
#include "objects/object_list_header_types.h"
#include "objects/scenery.h"
#include "physics/runtime_node_rigid_body_indices_types.h"
#include "objects/list_reference_types.h"
#include "objects/damage_acceleration_types.h"
#include "cache/cache_file_globals.h"
#include "scenario/scenario.h"
#include "physics/collisions.h"
#include "physics/havok_component.h"
#include "effects/effect_vector_types.h"
#include "models/model_damage_info.h"

#include "memory/tls_data_arrays.h"
#include "items/item_types.h"
#include "units/unit_definitions.h"
#include "models/model_target_types.h"
#include "models/model_material.h"
#include "physics/runtime_node_to_physics_model_rigid_body_index_mapping.h"
#include "physics/havok_component_class.h"
#include "objects/damage_data.h"
#include "objects/damage_effect_definitions.h"
#include <math.h>
#include "effects/effect_damage_batch_types.h"
#include "objects/damage_response_data.h"
#include "objects/damage_dependencies.h"
#include "units/biped_definitions.h"
#include "ai/character_behavior_properties.h"
#include "physics/physics_model_constraint_reference.h"
#include "physics/physics_model_constraint_bodies_iterator.h"
#include "objects/object_markers_inline.h"
#include "game/falling_damage_types.h"
#include "physics/havok_contact_point_iterator.h"
#include "physics/havok_rigid_body_state.h"
#include "units/vehicle_datum.h"
#include "effects/player_effects.h"
#include "game/game_engine_scoring_globals.h"
#include "objects/damage_inline.h"
#include "physics/breakable_surface_globals.h"
#include "tag_files/tag_index.h"
#include "ai/actor_datum.h"
#include "units/unit_passenger_iterator_types.h"
#include "objects/damage_section_response.h"
#include "units/giant_datum.h"
#include "render/render_cameras.h"
#include "physics/havok_constants_types.h"
#include "physics/collision_vector_query.h"
#include "items/equipment_definitions.h"
#include "game/player_training_externs.h"
#include "hs/object_list_inlines.h"
#include "game/game_engine_base_variant.h"
#include "effects/effect_deterministic_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_skull_types.h"
#include "units/motor_request.h"
#if !defined(_XBOX) || defined(__clang__)
#include "objects/blast_trace.h"
#endif

struct s_damage_data;
struct s_model_damage_info;
struct s_instantaneous_damage_response;
struct s_damage_seat_info;
struct s_damage_seat_region_state_setting;


struct s_damage_constraint_info {
    long physics_model_constraint_name;
    long constraint_name;
    long constraint_group_name;
    float group_probability_scale;
    short runtime_constraint_type;
    short runtime_constraint_index;
};
struct s_damage_seat_info;


struct s_damage_object_datum : object_datum {
    union {
        _unit_datum unit;
        long projectile_flags;
    };
};


struct s_armor_modifier_definition {
    long name;
    float adjustment;
};
struct s_damage_material_modifiers {
    long material_type;
    long count;
    TAG_POINTER(s_armor_modifier_definition) modifiers;
    long definition;
};
struct s_damage_seat_region_state_setting{float direct_damage_scale,maximum_transfer_scale,minimum_transfer_scale;};
struct transfer {long name;short region;short pad;s_damage_seat_region_state_setting damaged,destroyed,dead;};
struct s_damage_seat_info{long seat_label;float direct_damage_to_rider_scale;union {long pad;float damage_transfer_fall_off_radius;};
    float maximum_transfer_damage_scale,minimum_transfer_damage_scale;long count;TAG_POINTER(transfer) settings;long definition;};
struct s_damage_decay_settings { float current_delay, current_time, recent_delay, recent_time; };
struct s_damage_best_choice { long object_index; float weight; };
enum { MAXIMUM_MODEL_TARGETS_PER_MODEL = 32 };
struct s_area_of_effect_object { float distance_squared; long object_index; bool is_non_critical; };

c_global_material_type object_get_material(long object_index, long collision_material_index)
{
    c_global_material_type material = k_global_material_type_invalid;
    if (object_index != -1) {
        s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        unit_definition *definition = (unit_definition *)tag_get('obje', object->definition_index);
        if (definition->model.index != 0xffffffff) {
            s_model_definition *model = (s_model_definition *)tag_get('hlmt', definition->model.index);
            s_model_material *model_material = TAG_BLOCK_GET_ELEMENT(&model->materials, collision_material_index, s_model_material);
            material = model_material->runtime_material_type;
        }
    }
    return material;
}

const s_model_damage_info *object_get_damage_info(long object_index)
{
    const s_model_damage_info *result = 0;
    if (object_index != -1) {
        const s_damage_object_datum *object =
            (const s_damage_object_datum *)object_header_get(object_index)->datum;
        const unit_definition *definition =
            (const unit_definition *)tag_get('obje', object->definition_index);
        unsigned long model_index = definition->model.index;
        if (model_index != 0xffffffff) {
            const s_model_definition *model =
                (const s_model_definition *)tag_get('hlmt', model_index);
            if (model->damage_info.count > 0)
                result = (const s_model_damage_info *)model->damage_info.address;
        }
    }
    return result;
}


namespace {
static __forceinline bool damage_game_skull_is_active_primary(long skull)
{
    unsigned long active_skulls = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_active_primary_skulls : 0;
    bool result = ((active_skulls >> skull) & 1) && true;
    return result;
}
}

// @address 0x105638 ?damage_armor_table_lookup@@YAMJJJJ@Z
float damage_armor_table_lookup(long default_damage_type, long specific_damage_type, long default_armor_type, long specific_armor_type)
{
    float scale = 1.0f;
    s_tag_block *table = TAG_BLOCK_GET_ELEMENT(
        &global_game_globals->damage_table, damage_game_skull_is_active_primary(_campaign_skull_primary_tilt) ? 1 : 0, s_tag_block);
    long material_types[2] = { default_damage_type, specific_damage_type };
    long armor_types[2] = { default_armor_type, specific_armor_type };
    for (unsigned long material_index = 0; material_index < 2; material_index++) {
        long material_type = material_types[material_index];
        long element_index = bsearch_elements(&material_type, table->address, table->count, sizeof(s_damage_material_modifiers),
            armor_modifier_bsearch_proc, 0);
        if (element_index != -1) {
            s_damage_material_modifiers *material = TAG_BLOCK_GET_ELEMENT(table, element_index, s_damage_material_modifiers);
            for (unsigned long armor_index = 0; armor_index < 2; armor_index++) {
                long armor_type = armor_types[armor_index];
                long modifier_index = bsearch_elements(&armor_type, material->modifiers, material->count, sizeof(s_armor_modifier_definition),
                    armor_modifier_bsearch_proc, 0);
                if (modifier_index != -1)
                    scale *= material->modifiers[modifier_index].adjustment;
            }
        }
    }
    return scale;
}

// @address 0x104db0 ?object_scripting_vitality_pinned@@YA_NJ@Z
namespace {
static __forceinline bool object_damage_vitality_pinned(const s_damage_object_datum *object)
{
    return (object->damage_flags_words[BIG_ENDIAN_VIEW_INDEX(0, 2)] & 1) != 0;
}
}
bool object_scripting_vitality_pinned(long object_index)
{
    bool result = false;
    if (object_index != -1) {
        const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        const s_model_damage_info *damage_info = object_get_damage_info(object_index);
        if ((object_damage_vitality_pinned(object) ||
             damage_info && (damage_info->flags & FLAG(_damage_info_cannot_die_from_damage_bit)) != 0) &&
            object->body_vitality <= 0.0002f)
            result = true;
    }
    return result;
}


// @address 0x1055a0 ?object_get_maximum_shield_vitality@@YAMJ_N@Z
float object_get_maximum_shield_vitality(long object_index, bool ignore_difficulty)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    float maximum_shield_vitality = object->maximum_shield_vitality;
    if (!ignore_difficulty && ((1 << object->object_type) & _object_mask_unit))
        return ::game_difficulty_get_team_value(_game_difficulty_enemy_shield_scale, (e_game_team)object->unit.team_index) * maximum_shield_vitality;
    return maximum_shield_vitality;
}

// @address 0x105920 ?object_get_maximum_body_vitality@@YAMJ_N@Z
float object_get_maximum_body_vitality(long object_index, bool ignore_difficulty)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    float maximum_body_vitality = object->maximum_body_vitality;
    if (!ignore_difficulty && ((1 << object->object_type) & _object_mask_unit))
        return ::game_difficulty_get_team_value(_game_difficulty_enemy_vitality_scale, (e_game_team)object->unit.team_index) * maximum_body_vitality;
    return maximum_body_vitality;
}


inline long c_runtime_node_to_physics_model_rigid_body_index_mapping::get_rigid_body_count(long node_index) const
{
    long result;
    if (node_index == -1)
        result = entries[256].rigid_body_count;
    else
        result = entries[node_index].rigid_body_count;
    return result;
}

inline long c_runtime_node_to_physics_model_rigid_body_index_mapping::get_rigid_body_index(long node_index, long node_rigid_body_index) const
{
    if (node_index == -1) {
        return entries[256].rigid_body_indices[node_rigid_body_index];
    }
    return entries[node_index].rigid_body_indices[node_rigid_body_index];
}

// @address 0x34c1a8 ?object_initialize_vitality@@YAXJPAM0@Z
void object_initialize_vitality(long object_index, float *custom_body_vitality, float *custom_shield_vitality)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    float body_vitality = 0.0f;
    float shield_vitality = 0.0f;
    if (damage_info) {
        body_vitality = damage_info->maximum_body_vitality;
        shield_vitality = damage_info->maximum_shield_vitality;
    }
    if (custom_body_vitality)
        body_vitality = *custom_body_vitality;
    if (custom_shield_vitality)
        shield_vitality = *custom_shield_vitality;
    object->maximum_body_vitality = body_vitality;
    object->maximum_shield_vitality = shield_vitality;
    object->body_vitality = body_vitality > 0.0f ? 1.0f : 0.0f;
    object->shield_vitality = shield_vitality > 0.0f ? 1.0f : 0.0f;
}

namespace {
}
// @address 0x3524a0 ?object_constraint_is_broken@@YA_NJW4e_physics_model_constraint_type@@J@Z
bool object_constraint_is_broken(long object_index, e_physics_model_constraint_type constraint_type, long constraint_index)
{
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    bool result = false;
    if (damage_info) {
        for (long index = 0; index < damage_info->damage_constraint_infos.count; index++) {
            const s_damage_constraint_info *constraint = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_constraint_infos, index, s_damage_constraint_info);
            if (constraint->runtime_constraint_index == constraint_index && constraint->runtime_constraint_type == constraint_type) {
                result = (object->destroyed_constraints & (1 << index)) != 0;
                break;
            }
        }
    }
    return result;
}

// @address 0x352568 ?object_constraint_is_loosened@@YA_NJW4e_physics_model_constraint_type@@J@Z
bool object_constraint_is_loosened(long object_index, e_physics_model_constraint_type constraint_type, long constraint_index)
{
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    bool result = false;
    if (damage_info) {
        for (long index = 0; index < damage_info->damage_constraint_infos.count; index++) {
            const s_damage_constraint_info *constraint = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_constraint_infos, index, s_damage_constraint_info);
            if (constraint->runtime_constraint_index == constraint_index && constraint->runtime_constraint_type == constraint_type) {
                result = (object->loosened_constraints & (1 << index)) != 0;
                break;
            }
        }
    }
    return result;
}

static __forceinline bool game_uses_predicted_simulation()
{
    bool result = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

// @address 0x352630 ?object_damage_handle_resurrection@@YAXJ@Z
void object_damage_handle_resurrection(long object_index)
{
    if (!game_uses_predicted_simulation()) {
        s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        const s_model_damage_info *damage_info = object_get_damage_info(object_index);
        object->damage_flags = 0;
        if (damage_info) {
            object_damage_section *states = (object_damage_section *)((char *)object + object->damage_sections.offset);
            for (long section_index = 0; section_index < damage_info->damage_sections.count; section_index++) {
                const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, section_index, s_model_damage_section);
                if (section->flags & FLAG(_damage_section_restored_on_resurrection)) {
                    states[section_index].response_flags = 0;
                    if (section->runtime_resurrection_restored_region_index != -1)
                        ::object_set_model_state(object_index, section->runtime_resurrection_restored_region_index, _model_state_default, true);
                }
            }
        }
    }
}

// @address 0x352720 ?damage_handle_vehicle_exit@@YAXJJ@Z
void damage_handle_vehicle_exit(long unit_index, long parent_unit_index)
{
    s_object_header *headers = ((s_object_header *)object_header_data->data);
    s_damage_object_datum *object = (s_damage_object_datum *)headers[datum_index_to_absolute_index(unit_index)].datum;
    if (!((unsigned char)((object->damage_flags >> _object_dead_bit) & 1))) {
        bool empty = true;
        c_multi_unit_passenger_iterator iterator;
        iterator.begin(parent_unit_index);
        while (iterator.next()) {
            s_damage_object_datum *passenger = (s_damage_object_datum *)headers[datum_index_to_absolute_index(iterator.m_passenger_unit_index)].datum;
            if ((1 << passenger->object_type) & _object_mask_biped)
                empty = false;
        }
        if (empty) {
            s_damage_object_datum *vehicle = (s_damage_object_datum *)headers[datum_index_to_absolute_index(parent_unit_index)].datum;
            vehicle->m_damage_flags.set(_object_hanging_on_to_life_bit, false);
            if (vehicle->body_vitality < 0.25f)
                vehicle->body_vitality = 0.25f;
            long count = (unsigned int)(short)object->damage_sections.size / 8;
            object_damage_section *states = (object_damage_section *)((char *)object + object->damage_sections.offset);
            for (long i = 0; i < count; ++i) {
                if (states[i].current_damage > 0) {
                    states[i].current_damage = 0;
                    states[i].damage_section_recharge_ticks = 0;
                }
            }
        }
    }
}




// match: 0x351278: external storage preserves damage_section_damage_one_constraint code; owner: __real@37800080
// @address 0xb34 k_random_word_normalization

// @address 0x351278 ?damage_section_damage_one_constraint@@YAXPBUs_model_damage_info@@PBUs_instantaneous_damage_response@@GPAG@Z
void damage_section_damage_one_constraint(struct s_model_damage_info const *damage_info, struct s_instantaneous_damage_response const *response,
    unsigned short object_constraint_damage_flags, unsigned short *damage_response_constraint_damage_flags)
{
    float opfix_c;
    float total = 0.0f;
    long i;
    for (i = 0; i < damage_info->damage_constraint_infos.count; i++) {
        s_damage_constraint_info *choice = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_constraint_infos, i, s_damage_constraint_info);
        if (((1 << i) & object_constraint_damage_flags) == 0 && choice->constraint_group_name == response->constraint_name_or_group_name)
            total += choice->group_probability_scale;
    }
    float sum = 0.0f;
    opfix_c = total;
    float threshold = (float)(random_seed_next(TLS_RANDOM_SEED) >> 16) * k_random_word_normalization * opfix_c;
    for (i = 0; i < damage_info->damage_constraint_infos.count; i++) {
        s_damage_constraint_info *choice = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_constraint_infos, i, s_damage_constraint_info);
        if (((1 << i) & object_constraint_damage_flags) == 0 && choice->constraint_group_name == response->constraint_name_or_group_name) {
            sum += choice->group_probability_scale;
            if (sum >= threshold) {
                *damage_response_constraint_damage_flags |= 1 << i;
                return;
            }
        }
    }
}

// @address 0x34ca70 area_of_effect_object_comparison_function
extern "C" long area_of_effect_object_comparison_function(const float *a, const float *b)
{
    if (*a > *b)
        return 1;
    return -1;
}



// @address 0x34d3f0 ?object_model_targets_destroyed@@YAFJJ@Z
short object_model_targets_destroyed(long object_index, long model_target_name_id)
{
    short targets_destroyed = 0;
    long current_object_index = object_index;

    if (object_index != -1) {
        const cache_file_tag_instance *tag_instances = global_tag_instances;
        object_marker marker;

        do {
            s_damage_object_datum *object = (s_damage_object_datum *)object_try_and_get_and_verify_type(current_object_index, _object_mask_all);
            if (object != 0) {
                if (object_index == current_object_index || object->m_object_flags.test(_object_created_with_parent_bit)) {
                    long model_index =
                        ((const unit_definition *)tag_instances[datum_index_to_absolute_index(object->definition_index)].definition)->model.index;
                    if (model_index != -1) {
                        const s_model_definition *model =
                            (const s_model_definition *)tag_instances[datum_index_to_absolute_index(model_index)].definition;
                        long target_count = model->targets.count;
                        for (long target_index = 0; target_index < target_count; target_index++) {
                                long target_marker_name = TAG_BLOCK_GET_ELEMENT(&model->targets, target_index, s_model_target)->marker_name;
                                if (target_marker_name == model_target_name_id) {
                                    if (internal_object_get_markers_by_string_id(current_object_index, target_marker_name, &marker, 1, false) == 0) {
                                        targets_destroyed = (short)(targets_destroyed + 1);
                                    }
                                }
                        }
                    }
                }
            }
            if (current_object_index != -1) {
                if (current_object_index == object_index) {
                    current_object_index = object->first_child_object_index;
                } else {
                    current_object_index = object->next_object_index;
                }
            }
        } while (current_object_index != -1);
    }

    return targets_destroyed;
}

// @address 0x34d568 ?armor_modifier_bsearch_proc@@YAJPBX00@Z
long armor_modifier_bsearch_proc(const void *inA, const void *inB, const void *compare_data)
{
    return *(const long *)inA - *(const long *)inB;
}

namespace {
static __forceinline bool damage_object_flag2_set(unsigned long object_index)
{
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    return (_rotl(object->damage_flags, 32 - _object_dead_bit) & 1) != 0;
}
}
// @address 0x34d508 object_scripting_cannot_die
extern "C" void object_scripting_cannot_die(unsigned long object_index, bool cannot_die)
{
    if (object_index == 0xffffffff)
        return;
    if (damage_object_flag2_set(object_index))
        return;
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    if (cannot_die)
        object->damage_flags |= FLAG(_object_cannot_die_from_damage_bit);
    else
        object->damage_flags &= ~FLAG(_object_cannot_die_from_damage_bit);
}

namespace {
static __forceinline bool damage_object_type_handle_parent_destroyed(long object_index)
{
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    const object_type_definition *definition = object_type_definitions[object->object_type];
    bool result = false;
    for (short index = 0; definition->part_definitions[index]; index++) {
        if (definition->part_definitions[index]->handle_parent_destroyed &&
            definition->part_definitions[index]->handle_parent_destroyed(object_index))
            result = true;
    }
    return result;
}
}
// @address 0x34d578 ?object_destroy_notify_children@@YAXJ@Z
void object_destroy_notify_children(long object_index)
{
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    long child_index = object->first_child_object_index;
    while (child_index != -1) {
        const s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
        long next_sibling = child->next_object_index;
        if (!damage_object_type_handle_parent_destroyed(child_index))
            object_destroy_notify_children(child_index);
        child_index = next_sibling;
    }
}


// @address 0x350630 ?damage_section_response_is_valid@@YA_NPBUs_model_damage_info@@JPBUs_damage_owner@@JJ@Z
bool damage_section_response_is_valid(const s_model_damage_info *model_damage_info, long object_index, const s_damage_owner *damage_owner,
    long damage_section_index, long response_index)
{
    const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&model_damage_info->damage_sections, damage_section_index, s_model_damage_section);
    const s_instantaneous_damage_response *response = TAG_BLOCK_GET_ELEMENT(&section->instantaneous_health_responses, response_index, s_instantaneous_damage_response);
    bool valid = true;
    long region_count;
    char *region_a;
    char *region_b;
    object_region_information *regions;
    ::object_get_region_information(object_index, &region_count, &region_a, &region_b,
        &regions);
    if (response->region_a >= 0 && response->region_a < region_count &&
        regions[response->region_a].region_state >= response->transition_region_new_state)
        valid = false;
    if (response->secondary_region_runtime_index >= 0 && response->secondary_region_runtime_index < region_count &&
        regions[response->secondary_region_runtime_index].region_state >= response->secondary_region_new_state)
        valid = false;
    return valid;
}



void damage_section_damage_all_constraints(const s_model_damage_info *model_damage_info,
    const s_instantaneous_damage_response *instantaneous_damage_response, unsigned short object_constraint_damage_flags, unsigned short *damage_response_constraint_damage_flags)
{
    for (long index = 0; index < model_damage_info->damage_constraint_infos.count; index++) {
        const s_damage_constraint_info *constraint = TAG_BLOCK_GET_ELEMENT(&model_damage_info->damage_constraint_infos, index, s_damage_constraint_info);
        if (constraint->constraint_group_name == instantaneous_damage_response->constraint_name_or_group_name) {
            long bit = 1 << index;
            if (((unsigned short)object_constraint_damage_flags & bit) == 0)
                *damage_response_constraint_damage_flags = (unsigned short)(*damage_response_constraint_damage_flags | bit);
        }
    }
}





extern "C" {
// object_list_header_data

// list_object_data

}

// @address 0x130448 ?object_list_get_first@@YAJJPAJ@Z

static __forceinline long list_iterator_next(long *iterator)
{
    long result;
    s_data_array *array = object_list_data;
    if (*iterator != -1) {
        s_list_reference *reference = (s_list_reference *)(array->data + (unsigned short)*iterator * array->size);
        long next_index = reference->next_index;
        if (next_index != -1)
            __dcbt(0, array->data + (unsigned short)next_index * array->size);
        result = reference->value;
        *iterator = next_index;
    } else {
        result = -1;
    }
    return result;
}

// @address 0x130360 hs_object_list_get_element
long hs_object_list_get_element(long object_list_index, short element_index)
{
    long iterator;
    long first = -1;
    if (object_list_index != -1) {
        long absolute = object_list_index & 0xffff;
        object_list_header_datum *header = &((object_list_header_datum *)g_object_list_header_data->data)[absolute];
        iterator = header->first_reference_index;
        first = object_list_get_first(object_list_index, &iterator);
    }
    long result = first;
    while (element_index > 0) {
        if (result == -1)
            break;
        result = list_iterator_next(&iterator);
        element_index--;
    }
    return result;
}




static __forceinline c_havok_component *damage_component_get(long component_index)
{
    return datum_get<c_havok_component>(g_havok_component_data, component_index);
}
// @address 0x352ba8 ?object_find_constraint_search_initial_region@@YAJJ@Z
long object_find_constraint_search_initial_region(long object_index) {
 s_damage_object_datum *o=OBJECT_GET(object_index, s_damage_object_datum, ~0u);
 unit_definition *def=(unit_definition*)tag_get('obje',o->definition_index);
 long initial_region=0x7fffffff; long minimum_node=0x7fffffff;
 if(o->component_index!=-1 && def->model.index!=-1) {
   c_havok_component *c=damage_component_get(o->component_index);
  if(c->is_physics_model_havok_component()) {
   s_model_definition *m=(s_model_definition*)tag_get('hlmt',def->model.index);
   if(m->physics_model_index!=-1) {
    s_physics_model_definition *physics=(s_physics_model_definition*)tag_get('phmo',m->physics_model_index);
    for(long i=0;i<c->get_rigid_body_count();i++) {
     long index_count=c->get_physics_model_rigid_body_index_count(i);
     for(long j=0;j<index_count;j++) {
      long physics_index=c->get_physics_model_rigid_body_index(i,j);
      s_physics_model_rigid_body *body=&((s_physics_model_rigid_body *)physics->rigid_bodies.address)[physics_index];
      if(body->node_index<minimum_node) { minimum_node=body->node_index; initial_region=model_find_region_by_physics_region_index(def->model.index,body->region_index); }
     }
    }
   }
  }
 }
 return initial_region;
}

// @address 0x353408 ?damage_seat_get_transfer_info@@YAXJPAUs_damage_seat_info@@PAUs_damage_seat_region_state_setting@@@Z
// match: 0x353408: pointer __restrict qualifier prevents alias reload
void damage_seat_get_transfer_info(long object_index, struct s_damage_seat_info * seat_info, struct s_damage_seat_region_state_setting * __restrict out_setting){
 out_setting->direct_damage_scale=seat_info->direct_damage_to_rider_scale;out_setting->minimum_transfer_scale=seat_info->minimum_transfer_damage_scale;out_setting->maximum_transfer_scale=seat_info->maximum_transfer_damage_scale;
 if(seat_info->count>0){
  transfer *setting=&seat_info->settings[0];
  long state=-1;
  long count;char *a,*b;object_region_information *regions;
  ::object_get_region_information(
      object_index, &count, &a, &b, &regions);
  if(setting->region>=0 && setting->region<count)state=regions[setting->region].region_state;
  else if(setting->region==-1 && setting->name!=0){
   s_damage_object_datum *object=OBJECT_GET(object_index, s_damage_object_datum, -1);
   if(object->parent!=-1){
    s_damage_object_datum *parent=OBJECT_GET(object->parent, s_damage_object_datum, -1);
    unit_definition *definition=(unit_definition *)tag_get(0x6f626a65,parent->definition_index);
    if(definition->model.index!=-1){
     long region=model_find_region_by_name(definition->model.index,setting->name);
     object_region_information *parent_regions;char *parent_a,*parent_b;long parent_count;
     ::object_get_region_information(object->parent, &parent_count, &parent_a,
         &parent_b, &parent_regions);
     if(region>=0 && region<parent_count)state=parent_regions[region].region_state;
    }
   }
  }
  if(state!=-1){switch(state){case _model_state_minor_damage:*out_setting=setting->damaged;break;case _model_state_medium_damage:*out_setting=setting->destroyed;break;case _model_state_major_damage:*out_setting=setting->dead;break;}}
 }
}

// @address 0x3532c0 ?object_determine_rider_damage_scale@@YAMPAUs_damage_data@@JJ@Z
float object_determine_rider_damage_scale(struct s_damage_data * damage_data, long object_index, long parent_object_index)
{
    float result = 1.0f;
    s_damage_effect_definition *effect = (s_damage_effect_definition *)tag_get(0, damage_data->definition_index);
    s_damage_object_datum *rider = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    s_damage_object_datum *vehicle = OBJECT_GET(parent_object_index, s_damage_object_datum, ~0u);
    const s_model_damage_info *info = object_get_damage_info(parent_object_index);
    if (info && ((1 << rider->object_type) & _object_mask_unit) != 0 &&
        ((1 << vehicle->object_type) & _object_mask_unit) != 0 && !(effect->damage.flags & (1 << _damage_ignores_seat_scales_for_direct_damage_bit)))
    {
        long seat_index = rider->unit.parent_seat_index;
        if (seat_index != -1)
        {
            unit_definition *definition = (unit_definition *)tag_get(0, vehicle->definition_index);
            unit_seat *seat = &((unit_seat *)definition->seats.address)[seat_index];
            for (long i = 0; i < info->damage_seat_infos.count; ++i)
            {
                s_damage_seat_info *damage_seat_info = TAG_BLOCK_GET_ELEMENT(&info->damage_seat_infos, i, s_damage_seat_info);
                if (damage_seat_info->seat_label == seat->label)
                {
                    s_damage_seat_region_state_setting settings;
                    ::damage_seat_get_transfer_info(
                        object_index, damage_seat_info, &settings);
                    result = settings.direct_damage_scale * effect->damage.rider_direct_damage_scale;
                    break;
                }
            }
        }
    }
    return result;
}


static __forceinline long damage_game_difficulty_get() {
    if (game_globals->options.game_mode == _game_mode_campaign) return game_globals->options.campaign_difficulty;
    return _campaign_difficulty_level_normal;
}
// @address 0x34dcc0 ?area_effect_infection_form_damage@@YA_NJPAUs_damage_data@@PA_N@Z
// match: 0x34dcc0: pointer __restrict qualifier prevents alias reload
bool area_effect_infection_form_damage(long object_index, struct s_damage_data * damage_data, bool * __restrict damage_object) {
    s_damage_object_datum *datum = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    bool result = false;
    s_damage_effect_definition *def = (s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    if (*damage_object && (def->damage.flags & FLAG(_damage_infection_form_pop_bit))) {
        *damage_object = false;
        if ((1 << datum->object_type) & _object_mask_creature) {
            _creature_definition *creature = (_creature_definition *)tag_get('crea', datum->definition_index);
            if ((bool)((creature->flags >> _creature_definition_headcrab_bit) & 1) && object_index != damage_data->damage_owner.damage_owner_object_index) {
                float chance = game_difficulty_get_value_by_difficulty(_game_difficulty_infection_form_toughness, (short)damage_game_difficulty_get());
                *damage_object = true;
                if ((def->damage.flags & FLAG(_damage_does_not_hurt_infection_forms_bit)) && (damage_data->flags & FLAG(_damage_damaged_one_object_bit))) *damage_object = false;
                if (chance > 0.0f) {
                    if ((float)(random_seed_next(TLS_RANDOM_SEED) >> 16) * k_random_word_normalization < chance / 2.0f) *damage_object = false;
                }
                if (*damage_object) result = true;
            }
        }
    }
    return result;
}





static __forceinline float damage_proximity_saturate(float value) {
    return ((value > 0.0f ? value : 0.0f) < 1.0f) ? (value > 0.0f ? value : 0.0f) : 1.0f;
}

// @address 0x3541e0 ?get_closest_instance@c_aoe_damage_batchifier@@QAA_NPBTreal_point3d@@PAT2@PAM@Z
bool c_aoe_damage_batchifier::get_closest_instance(const real_point3d *bounding_sphere_center, real_point3d *out_epicenter, float *out_composite_scale) {
    bool result = false;
    if (m_flush_batch_index >= 0 && m_flush_batch_index < m_batch_count) {
        float nearest_distance = 1000.0f;
        float total_weight = 0.0f;
        for (long i = 0; i < m_instance_count; i++) {
            if (m_instances[i].batch_index == m_flush_batch_index) {
                float dx = bounding_sphere_center->x - m_instances[i].origin.x;
                float dy = bounding_sphere_center->y - m_instances[i].origin.y;
                float dz = bounding_sphere_center->z - m_instances[i].origin.z;
                float squared = dx * dx;
                squared = dz * dz + squared;
                squared = dy * dy + squared;
                float distance = sqrtf(squared);
                if (distance < m_flush_batch_cutoff) {
                    if (distance < nearest_distance) {
                        nearest_distance = distance;
                        *out_epicenter = m_instances[i].origin;
                    }
                    float range = m_flush_batch_cutoff - m_flush_batch_falloff;
                    float weight;
                    if (range > 0.0f) {
                        weight = 1.0f - (distance - m_flush_batch_falloff) / range;
                        weight = damage_proximity_saturate(weight);
                    } else {
                        weight = 1.0f;
                    }
                    total_weight += weight;
                }
            }
        }
        total_weight = damage_proximity_saturate(total_weight);
        *out_composite_scale = total_weight;
        result = total_weight > 0.0f;
    }
    return result;
}


// @address 0xbc5a0 ?datum_try_and_get@@YAPAXPBUs_data_array@@J@Z
// @address 0x277148 ?get_damage_resistance_percentage@c_player_trait_shield_vitality@@QBAMXZ

static __forceinline bool damage_game_engine_vehicles_indestructible() {
    return ((game_globals->options.multiplayer_variant.variant_flags >> c_game_engine_map_override_options::_indestructible_vehicles_bit) & 1) != 0;
}
static __forceinline float damage_magnitude_squared3d(const real_vector3d *const &v) {
    return v->i * v->i + (v->j * v->j + v->k * v->k);
}
static __forceinline s_variant_object_datum *damage_variant_object_get(long index) {
    s_variant_object_datum *result = 0;
    if ((unsigned long)index <= 639) result = &game_engine_globals->runtime_map_variant.m_variant_objects[index];
    return result;
}


// @address 0x34ec18 ?object_set_damage_taking_internal@@YAXJE@Z
// 0x338d48: matched with its callee tree (ltcg_component record)
void object_set_damage_taking_internal(long object_list_index, unsigned char can_take_damage) {
    if (object_list_index == -1) return;
    long iterator = datum_get<object_list_header_datum>(g_object_list_header_data, object_list_index)->first_reference_index;
    for (long object_index = object_list_get_first(object_list_index, &iterator); object_index != -1; object_index = object_list_get_next(object_list_index, &iterator)) {
        s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        if (can_take_damage == 0) object->damage_flags |= FLAG(_object_cannot_take_damage_bit); else object->damage_flags &= ~FLAG(_object_cannot_take_damage_bit);
        long child_index = object->first_child_object_index;
        while (child_index != -1) {
            s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
            if (_rotl(child->m_object_flags.m_storage, 32 - _object_created_with_parent_bit) & 1) {
                unsigned long child_flags = child->damage_flags;
                if (can_take_damage == 0) child_flags |= FLAG(_object_cannot_take_damage_bit); else child_flags &= ~FLAG(_object_cannot_take_damage_bit);
                child->damage_flags = child_flags;
            }
            child_index = child->next_object_index;
        }
    }
}

// @address 0x34fe18 object_acceleration_scale_get
float object_acceleration_scale_get(int object_index)
{
    object_datum *object = object_header_get(object_index)->datum;
    int definition_index = object->definition_index;
    int flags = object->physics_flags;
    float scale = ((const unit_definition *)global_tag_instances[(unsigned short)definition_index].definition)->acceleration_scale;
    if ((_rotl(flags, 32 - _object_connected_to_physics_bit) & 1) != 0)
        return scale;
    if ((_rotl(flags, 32 - _object_is_early_mover_child_bit) & 1) != 0)
        return scale;
    object_index = object->parent_object_index;
    if (object_index == -1)
        return scale;
    scale = object_acceleration_scale_get(object_index);
    return scale;
}

// @address 0x75d32c minimum_havok_object_acceleration
float minimum_havok_object_acceleration = 0.05f;
// @address 0x75d424 minimum_havok_biped_object_acceleration
float minimum_havok_biped_object_acceleration = 0.3f;

// @address 0x34fe80 object_apply_damage_acceleration
extern "C" void object_apply_damage_acceleration(long object_index, long damage_definition_index, long node_index, const s_damage_owner *damage_owner, float damage_scale,
    const real_vector3d *direction, const real_point3d *epicenter, bool primary_recipient, bool outside_aoe_damage_range, bool damage_aftermath_area_of_effect)
{
    s_damage_effect_definition *effect = (s_damage_effect_definition *)tag_get('jpt!', damage_definition_index);
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    float object_scale = object_acceleration_scale_get(object_index);
    if (object_scale > 0.001f && primary_recipient)
    {
        real_vector3d acceleration_direction = *direction;
        float acceleration_scale = effect->damage.instantaneous_acceleration * object_scale;
        if (!outside_aoe_damage_range && acceleration_scale > 0.001f)
        {
            long object_type = object->object_type;
            bool accelerate = true;
            object_set_damage_owner(object_index, damage_owner, false);
            long object_type_mask = 1 << object_type;
            if ((object_type_mask & _object_mask_unit) != 0)
                accelerate = !(object->unit.unit_flags & (1 << _unit_impervious_bit));
            if (accelerate)
            {
                bool unused = damage_scale > 0.5f && (effect->damage.flags & (1 << _damage_detonates_explosives_bit)) != 0;
                bool set_biped_flag = (effect->damage.flags & (1 << _damage_cause_biped_magic_deceleration_bit)) != 0;
                if (game_secondary_skull_is_active(_campaign_skull_secondary_superman))
                {
                    bool apply_skull = true;
                    if ((object_type_mask & _object_mask_unit) != 0 &&
                        (object->unit.player_index != -1 || object_is_vehicle_occupied_by_object_or_player(object_index, true, true, -1, 0, 0)))
                        apply_skull = false;
                    if (apply_skull)
                        acceleration_scale *= 2.0f;
                }
                real_vector3d acceleration;
                acceleration.i = acceleration_direction.i * acceleration_scale;
                acceleration.j = acceleration_direction.j * acceleration_scale;
                acceleration.k = acceleration_direction.k * acceleration_scale;
                if ((object_type_mask & _object_mask_physically_simulated) != 0)
                {
                    float threshold = (object_type_mask & _object_mask_biped) ? minimum_havok_biped_object_acceleration : minimum_havok_object_acceleration;
                    if (acceleration_scale <= threshold)
                        return;
                }
                damage_acceleration_queue(object_index, damage_aftermath_area_of_effect, node_index, unused, set_biped_flag, epicenter, &acceleration);
            }
        }
    }
}


static __forceinline s_global_material_definition *damage_global_get_material(short index)
{
    s_global_material_definition *result = 0;
    if (index != -1 && index >= 0 && index < global_game_globals->material_count)
        result = TAG_BLOCK_GET_ELEMENT(&global_game_globals->global_materials, index, s_global_material_definition);
    return result;
}

static __forceinline bool damage_vehicles_indestructible_variant()
{
    game_options *options = &game_globals->options;
    const c_game_variant *variant = options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
    return ((variant->variant_flags >> c_game_engine_map_override_options::_indestructible_vehicles_bit) & 1) != 0;
}

// @address 0x34f3a0 ?compute_adjusted_body_damage@@YAMJPBUdamage_definition@@PBUs_damage_data@@PAUs_damage_response_data@@@Z
float compute_adjusted_body_damage(long object_index, const damage_definition *damage, const s_damage_data *damage_data, s_damage_response_data *response_data)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);

    float body_damage = response_data->available_damage;
    float resistance_multiplier = 1.0f;
    unsigned long damage_flags = damage->flags;
    short material_index = damage_data->global_material_type.m_index;
    if (!(damage_flags & FLAG(_damage_ignores_damage_resistance_bit)) && game_is_multiplayer()) {
        if (object->object_type == _object_type_biped && object->unit.player_index != -1) {
            player_datum *player = (player_datum *)datum_try_and_get(player_data, object->unit.player_index);
            if (player) {
                float resistance = player->player_traits.m_shield_vitality.get_damage_resistance_percentage();
                if (resistance > 0.0001f) {
                    if (resistance >= 1000.0f)
                        resistance_multiplier = 0.0f;
                    else
                        resistance_multiplier = resistance_multiplier / resistance;
                }
            }
        } else if (object->object_type == _object_type_vehicle && damage_vehicles_indestructible_variant()) {
            body_damage = 0.0f;
        }
    }
    if ((unsigned char)((object->damage_flags >> _object_cannot_take_damage_bit) & 1))
        body_damage = 0.0f;
    if (((long)(response_data->damage_info->flags & FLAG(_damage_info_only_hurt_by_explosives_bit))) && !(damage_flags & FLAG(_damage_detonates_explosives_bit)))
        body_damage = 0.0f;
    if (material_index == -1 && response_data->damage_info)
        material_index = response_data->damage_info->runtime_global_indirect_material_type.m_index;
    if (!(damage_data->flags & FLAG(_damage_collision_bit)) && damage_global_get_material(material_index)) {
        s_global_material_definition *material = damage_global_get_material(material_index);
        body_damage *= damage_armor_table_lookup(damage->general_damage, damage->specific_damage, material->general_armor, material->specific_armor);
    }
    body_damage *= resistance_multiplier;
    return body_damage;
}

extern "C" {
// @address 0x34c268 object_deplete_body_internal

// @address 0x51a0f8 actor_spawn_death_character
// @address 0x3468a8 object_activation_regions_add_region
}
// @address 0x10c428 ?object_delete@@YAXJ@Z
namespace {
static __forceinline void damage_destroy_unit_grenades(long object_index)
{
    s_damage_object_datum *unit = OBJECT_GET(object_index, s_damage_object_datum, _object_mask_unit);
    if (unit->unit.weapon_drop_delay_ticks > 0) {
        action_submit(object_index, _action_secondary_weapon_drop);
        action_submit(object_index, _action_primary_weapon_drop);
        unit->unit.weapon_drop_delay_ticks = 0;
    }
}
static __forceinline void damage_destroy_biped_children(long object_index)
{
    biped_definition *definition = (biped_definition *)tag_get(
        'bipd', OBJECT_GET(object_index, s_damage_object_datum, _object_mask_biped)->definition_index);
    long effect = definition->death_spawn_character.index;
    if (effect != -1 && (unsigned char)((definition->flags >> _biped_spawn_children_on_destroy_bit) & 1)) {
        real_point3d origin;
        object_get_origin(object_index, &origin);
        actor_spawn_death_character(object_index, -1, effect, definition->death_spawn_count, true, &origin);
    }
}
}

// @address 0x34c268 object_deplete_body_internal
extern "C" void object_deplete_body_internal(long object_index, const s_damage_data *damage_data, const s_damage_owner *depleter, s_damage_response_data *response_data,
    bool can_euthanize_parents, unsigned char damage_reporting_info)
{
    s_damage_response_data * response_loc = response_data;
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    if (!((unsigned char)((object->damage_flags >> _object_dead_bit) & 1))) {
        if (damage_data) {
            if (damage_data->flags & (1 << _damage_is_player_melee_damage_bit)) {
                response_loc->node_index = 0;
                response_loc->special_death_type = _object_damage_aftermath_special_damage_type_melee;
            }
            if (damage_data->flags & (1 << _damage_collision_bit)) {
                response_loc->node_index = 0;
                response_loc->special_death_type = _object_damage_aftermath_special_damage_type_collision;
            }
        }
        object->body_vitality = 0.0f;
        response_loc->being_damaged_flags |= FLAG(_object_being_damaged_body_depleted_bit);
        object_deplete_shield_internal(object_index, depleter, (s_damage_response_data *)response_loc);
        object->damage_flags |= FLAG(_object_dead_bit);
        simulation_action_object_update(object_index, FLAG(_simulation_object_update_dead_bit));
        object_update_collision_culling(object_index);
        if (!game_uses_predicted_simulation()) {
            const s_model_damage_info *info = object_get_damage_info(object_index);
            if (info) {
                for (long section_index = 0; section_index < info->damage_sections.count; section_index++) {
                    if (TAG_BLOCK_GET_ELEMENT(&info->damage_sections, section_index, s_model_damage_section)->flags & FLAG(_damage_section_takes_full_damage_when_parent_dies_bit))
                        damage_section_deplete(info, object_index, depleter, damage_reporting_info, section_index, (s_damage_response_data *)response_loc);
                }
            }
        }
        if (!game_uses_predicted_simulation() && object->object_type == _object_type_vehicle) {
            long child_index = object->first_child_object_index;
            while (child_index != -1) {
                s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
                if (child->object_type == _object_type_biped) {
                    unsigned short seat_index = child->unit.parent_seat_index;
                    if (seat_index != 0xffff && !unit_seat_test_flag(child->parent, seat_index, _unit_seat_boarding_bit))
                        object_kill_instantly(child_index, 0, 0, 0, depleter, damage_reporting_info);
                }
                child_index = child->next_object_index;
            }
        }
        if (!game_uses_predicted_simulation()) {
            long parent_index = object->parent;
            if (parent_index != -1 && can_euthanize_parents) {
                s_damage_object_datum *parent = OBJECT_GET(parent_index, s_damage_object_datum, ~0u);
                if (parent->m_damage_flags.test(_object_hanging_on_to_life_bit) && ((1 << parent->object_type) & _object_mask_vehicle)) {
                    bool all_passengers_dead = true;
                    c_multi_unit_passenger_iterator iterator;
                    iterator.begin(parent_index);
                    while (iterator.next()) {
                        if ((unsigned short)iterator.m_passenger_seat_index != 0xffff && iterator.m_passenger_unit_index != object_index)
                            all_passengers_dead = false;
                    }
                    if (all_passengers_dead) {
                        parent->m_damage_flags.set(_object_die_from_no_riders_bit, true);
                        object_wake(object->parent);
                    }
                }
            }
        }
        if (response_loc->destroyed_constraints || response_loc->loosened_constraints)
            object_damage_constraints(object_index, response_loc->destroyed_constraints, response_loc->loosened_constraints);
        if ((response_loc->being_damaged_flags & FLAG(_object_being_damaged_body_destroyed_bit)) && !game_uses_predicted_simulation())
            object_delete(object_index);
    }
}

// @address 0x34c5d8 object_deplete_shield
extern "C" void object_deplete_shield(long object_index, bool depleted)
{
    if (depleted)
    {
        s_damage_response_data response;
        memset(&response, 0, sizeof(response));
        object_deplete_shield_internal(object_index, &k_damage_owner_unknown, &response);
    }
    else
    {
        s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        bool shield_depleted = (object->damage_flags >> _object_shield_depleted_bit) & 1;
        if (shield_depleted)
        {
            object->m_damage_flags.set(_object_shield_depleted_bit, false);
            object_set_model_state_property_per_region(object_index, -1, _model_state_property_shield_inactive_bit, 0, true);
        }
    }
}
// @address 0x34c820 ?object_destroy_with_information@@YAXJJJEE@Z
void object_destroy_with_information(long object_index, long damage_owner_player_index, long damage_owner_object_index, unsigned char damage_reporting_info, unsigned char skip_delayed_effects)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    s_damage_response_data damage_response;
    memset(&damage_response, 0, sizeof(damage_response));
    if (skip_delayed_effects)
        damage_response.being_damaged_flags |= FLAG(_object_being_damaged_skip_delayed_effects);
    else
        damage_response.being_damaged_flags &= ~FLAG(_object_being_damaged_skip_delayed_effects);
    object_deplete_body_internal(object_index, 0, &k_damage_owner_unknown, &damage_response, true, damage_reporting_info);
    const s_model_damage_info *info = object_get_damage_info(object_index);
    memset(&damage_response, 0, sizeof(damage_response));
    if (skip_delayed_effects)
        damage_response.being_damaged_flags |= FLAG(_object_being_damaged_skip_delayed_effects);
    else
        damage_response.being_damaged_flags &= ~FLAG(_object_being_damaged_skip_delayed_effects);
    if (info) {
        for (long section_index = 0; section_index < info->damage_sections.count; section_index++) {
            const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&info->damage_sections, section_index, s_model_damage_section);
            if (section->flags & FLAG(_damage_section_takes_full_damage_when_parent_destroyed_bit))
                damage_section_deplete(info, object_index, &k_damage_owner_unknown, 0, section_index, (s_damage_response_data *)&damage_response);
        }
    }
    if ((1 << object->object_type) & _object_mask_unit) {
        damage_destroy_unit_grenades(object_index);
        if ((1 << object->object_type) & _object_mask_biped)
            damage_destroy_biped_children(object_index);
    }
    object_destroy_notify_children(object_index);
    if ((unsigned char)((object->physics_flags >> _object_at_rest_bit) & 1))
        object_activation_regions_add_region(object_index, false);
    object_delete(object_index);
}

// @address 0x1e1b90 update_helper_position
extern "C" void update_helper_position(long map_variant_index) {
 s_variant_object_datum *object=damage_variant_object_get(map_variant_index);
 if(object->helper_object_index!=-1) {
  real_point3d position=object->position;
  real_vector3d forward=object->forward;
  real_vector3d up=object->up;
  map_variant_get_variant_object_spawn_location(&game_engine_globals->runtime_map_variant,map_variant_index,&position,&forward,&up);
  if(object->object_index!=-1) {
   if(!game_uses_predicted_simulation() && ::game_engine_is_object_being_edited(object->object_index, (long *)(0))) {
    long object_index = object->object_index;
    object_get_origin(object_index,&position);
    ::object_get_orientation(object_index, &forward, &up);
   } else {
    real_vector3d object_forward,object_up;
    ::object_get_orientation(object->object_index, &object_forward, &object_up);
    if(damage_magnitude_squared3d(&forward)<k_real_math_epsilon_storage) forward=object_forward;
    if(damage_magnitude_squared3d(&up)<k_real_math_epsilon_storage) up=object_up;
   }
   ::object_set_position_direct(object->helper_object_index, &position, &forward,
       &up, 0, false);
  }
 }
}


// @address 0x3538a8 damage_acceleration_queue
extern "C" void damage_acceleration_queue(
    long object_index, bool damage_aftermath_area_of_effect, long node_index, bool detonate_explosives, bool biped_magic_deceleration, const real_point3d *epicenter, const real_vector3d *acceleration)
{
    s_damage_acceleration info;
    memset(&info, 0, sizeof(info));
    bool queued = false;
    info.object_index = object_index;
    info.node_index = node_index;
    memcpy(&info.epicenter, epicenter, sizeof(info.epicenter));
    memcpy(&info.acceleration, acceleration, sizeof(info.acceleration));
    bool valid_type = ((1 << object_header_get(object_index)->object_type) & _object_mask_unit) != 0;
    if (damage_aftermath_area_of_effect)
        info.flags |= FLAG(_damage_acceleration_damage_aftermath_area_of_effect_bit);
    else
        info.flags &= ~FLAG(_damage_acceleration_damage_aftermath_area_of_effect_bit);
    if (detonate_explosives)
        info.flags |= FLAG(_damage_acceleration_detonate_explosives_bit);
    else
        info.flags &= ~FLAG(_damage_acceleration_detonate_explosives_bit);
    if (biped_magic_deceleration)
        info.flags |= FLAG(_damage_acceleration_biped_magic_deceleration_bit);
    else
        info.flags &= ~FLAG(_damage_acceleration_biped_magic_deceleration_bit);
    s_damage_globals *globals = damage_globals;
    if (globals->damage_acceleration_queue_active) {
        if (globals->damage_acceleration_count < 64) {
            unsigned long *changed_flags = globals->damage_accelerations_evictable.m_storage;
            if (!valid_type)
                changed_flags[globals->damage_acceleration_count >> 5] |= 1 << (globals->damage_acceleration_count & 31);
            else
                changed_flags[globals->damage_acceleration_count >> 5] &= ~(1 << (globals->damage_acceleration_count & 31));
            memcpy(&globals->damage_accelerations[globals->damage_acceleration_count], &info, sizeof(info));
            globals->damage_acceleration_count++;
            queued = true;
        }
        if (!queued && valid_type) {
            long index = bit_vector_lowest_bit_set(globals->damage_accelerations_evictable.m_storage, 64);
            if (index != -1) {
                damage_acceleration_apply(&globals->damage_accelerations[index]);
                s_damage_globals *restored = damage_globals;
                memcpy(&restored->damage_accelerations[index], &info, sizeof(info));
                queued = true;
                unsigned long *restored_flags = restored->damage_accelerations_evictable.m_storage;
                restored_flags[index >> 5] &= ~(1 << (index & 31));
            }
        }
    }
    if (!queued)
        damage_acceleration_apply(&info);
}

// @address 0x353ad0 damage_record_player_kill_for_achievement
extern "C" void damage_record_player_kill_for_achievement(int object_index, int player_index, int other_team, unsigned char damage_type, unsigned char friendly)
{
    int team;
    team = -1;
    s_damage_object_datum *object;
    object = (s_damage_object_datum *)object_header_get(object_index)->datum;
    int value;
    int result;
    int source_index;
    if (object_index != -1) {
        value = game_globals->options.game_mode;
        if (value == 1) {
            team = object->unit.team_index;
        } else if (value == 2) {
            source_index = object->unit.player_index;
            if (source_index != -1) {
                const player_datum *source_player = DATUM_TRY_AND_GET_CONST(player_data, player_datum, source_index);
                if (source_player != 0) {
                    team = source_player->configuration.host.team_index;
                }
            }
        }
    }
    int datum_index;
    datum_index = player_index & 65535;
    s_data_array *players = player_data;
    if (datum_index < players->count) {
        player_datum *player;
        player = (player_datum *)(players->data + players->size * datum_index);
        value = player->identifier;
        if (value != 0) {
            if (value == player_index >> 16) {
                if ((unsigned char)game_team_is_enemy((e_game_team)team, (e_game_team)other_team) != 0) {
                    memmove(player->streak_damage_reporting_info + 1, player->streak_damage_reporting_info,
            sizeof(player->streak_damage_reporting_info) - sizeof(player->streak_damage_reporting_info[0]));
                    player->streak_damage_reporting_info[0] = damage_type;
                    int detail;
                    detail = damage_type & 3;
                    value = (damage_type >> 2) - 7;
                    int parent_index;
                    switch (value) {
                    case 0:
                        value = player->needler_kill_count + 1;
                        if (value >= 255) {
                            value = 255;
                        }
                        value = value & 255;
                        player->needler_kill_count = (unsigned char)value;
                        if ((unsigned int)value >= 5) {
                            game_grant_achievement_to_player(player_index, _achievement_needler_kill_x5);
                            return;
                        } else {
                            return;
                        }
                        break;
                    case _damage_reporting_type_missile_launcher - 7:
                    case _damage_reporting_type_rocket_launcher - 7:
                    case _damage_reporting_type_spartan_laser - 7:
                        if (object != 0) {
                            short seat_index = object->unit.parent_seat_index;
                            if (seat_index != -1) {
                                parent_index = object->parent_object_index;
                                if (parent_index != -1) {
                                    if (!::unit_seat_test_flag(parent_index, seat_index, _unit_seat_boarding_bit)) {
                                        value = parent_index;
                                        do {
                                            result = value;
                                            value = object_header_get(value)->datum->parent_object_index;
                                        } while (value != -1);
                                        if ((unsigned char)vehicle_is_type(result, _string_id_global__banshee) != 0) {
                                            game_grant_achievement_to_player(player_index, _achievement_laser_or_missile_kill_banshee);
                                            return;
                                        } else {
                                            return;
                                        }
                                    } else {
                                        return;
                                    }
                                } else {
                                    return;
                                }
                            } else {
                                return;
                            }
                        } else {
                            return;
                        }
                        break;
                    case _damage_reporting_type_sniper_rifle - 7:
                    case _damage_reporting_type_beam_rifle - 7:
                        if (detail == 1) {
                            value = player->headshot_kill_count + 1;
                            if (value >= 255) {
                                value = 255;
                            }
                            value = value & 255;
                            player->headshot_kill_count = (unsigned char)value;
                            if ((unsigned int)value >= 10) {
                                game_grant_achievement_to_player(player_index, _achievement_headshot_kill_x10);
                                return;
                            }
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 9:
                    default:
                        return;
                    }
                } else {
                    if (friendly == 0) {
                        if ((unsigned char)game_team_is_friendly((e_game_team)team, (e_game_team)other_team) != 0) {
                            memset(player->streak_damage_reporting_info, 0, sizeof(player->streak_damage_reporting_info));
                        }
                    }
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

static __forceinline bool object_has_hidden_flag(long object_index)
{
    const s_object_header *header = object_header_get(object_index);
    bool hidden = (header->flags & FLAG(_object_header_being_deleted_bit)) || (unsigned char)(header->datum->m_object_flags.m_storage & FLAG(_object_hidden_bit));
    return hidden;
}

static __forceinline long damage_player_index_from_unit(long object_index)
{
    const s_damage_object_datum *unit = (const s_damage_object_datum *)object_try_and_get_and_verify_type(object_index, _object_mask_unit);
    long player_index = -1;
    if (unit)
        player_index = unit->unit.player_index;
    return player_index;
}



static __forceinline long damage_seconds_to_ticks_round(float seconds, float half)
{
    return (long)((float)game_time_globals->tick_rate * seconds + half);
}
static __forceinline float damage_tick_rate()
{
    return (float)game_time_globals->tick_rate;
}
static __forceinline void damage_decay_amount(float delay, float duration, signed char *timer, float *amount, float zero, float one, float half, float epsilon)
{
    if (*amount > zero && *timer >= damage_seconds_to_ticks_round(delay, half)) {
        if (duration > epsilon) {
            *amount -= one / (damage_tick_rate() * duration);
            *amount = *amount < zero ? zero : *amount;
        } else
            *amount = zero;
    }
}




static __forceinline e_game_team damage_object_team(long object_index)
{
    e_game_team team = _game_team_none;
    if (object_index != -1) {
        const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        if (game_globals->options.game_mode == _game_mode_campaign)
            team = (e_game_team)object->unit.team_index;
        else if (game_globals->options.game_mode == _game_mode_multiplayer) {
            if (object->unit.player_index != -1)
                team = (e_game_team)game_get_player_team(object->unit.player_index);
            else
                team = _game_team_none;
        }
    }
    return team;
}
static __forceinline bool damage_teams_are_enemies(e_game_team first, e_game_team second)
{
    bool enemies;
    if ((unsigned long)first <= 15 && (unsigned long)second <= 15)
        enemies = game_team_is_enemy(first, second);
    else
        enemies = false;
    return enemies;
}

// @address 0x351e78 object_is_vehicle_occupied_by_object_or_player
extern "C" bool object_is_vehicle_occupied_by_object_or_player(long object_index, bool players_only, bool include_boarding_units, long damaging_player_index,
    bool *driver_was_enemy, long *enemy_occupant_count)
{
    const long object_type = object_header_get(object_index)->object_type;
    long enemy_count = 0;
    e_game_team team;
    if (damaging_player_index != -1)
        team = (e_game_team)game_get_player_team(damaging_player_index);
    else
        team = _game_team_none;
    bool has_passenger = false;
    if (driver_was_enemy) {
        *driver_was_enemy = false;
        if ((1 << object_type) & _object_mask_vehicle) {
            long seat_index = ::unit_get_driver_seat(object_index);
            if (seat_index != -1) {
                long driver_index = ::unit_seat_get_occupant(object_index, (short)seat_index);
                if (driver_index != -1)
                    *driver_was_enemy = damage_teams_are_enemies(team, damage_object_team(driver_index));
            }
        }
    }
    if ((1 << object_type) & _object_mask_vehicle) {
        c_multi_unit_passenger_iterator iterator;
        iterator.begin(object_index);
        while (iterator.next()) {
            if (iterator.m_passenger_seat_index != -1) {
                const s_damage_object_datum *parent = OBJECT_GET(iterator.m_passenger_parent_unit_index, s_damage_object_datum, ~0u);
                const unit_definition *definition =
                    (const unit_definition *)tag_get('obje', parent->definition_index);
                if (include_boarding_units || !((unsigned char)((((unit_seat *)definition->seats.address)[iterator.m_passenger_seat_index].flags >> _unit_seat_boarding_bit) & 1))) {
                    long passenger_index = iterator.m_passenger_unit_index;
                    if (!players_only || damage_player_index_from_unit(passenger_index) != -1) {
                        has_passenger = true;
                        if (!enemy_occupant_count)
                                break;
                        if (passenger_index != -1) {
                            e_game_team passenger_team = damage_object_team(passenger_index);
                            if ((unsigned long)team <= 15 && (unsigned long)passenger_team <= 15 && game_team_is_enemy(team, passenger_team))
                                ++enemy_count;
                        }
                    }
                }
            }
        }
    }
    if (enemy_occupant_count)
        *enemy_occupant_count = enemy_count;
    return has_passenger;
}



static __forceinline long damage_model_find_physics_region(long model_index, long physics_region)
{
    const s_model_definition *model = (const s_model_definition *)tag_get('hlmt', model_index);
    long result = -1;
    for (long i = 0; i < model->runtime_regions.count; ++i) {
        if (((const s_model_region *)model->runtime_regions.address)[i].physics_region_index == physics_region) {
            result = i;
            break;
        }
    }
    return result;
}
static __forceinline bool damage_region_mask_test(unsigned long mask, long region)
{
    return (mask & (1 << region)) != 0;
}


static __forceinline long damage_mapping_body_count(const c_runtime_node_to_physics_model_rigid_body_index_mapping *, const long &);
static __forceinline long damage_mapping_body_index(const c_runtime_node_to_physics_model_rigid_body_index_mapping *, const long &, long);
static __forceinline const s_physics_model_rigid_body *damage_physics_get_rigid_body(const s_tag_block *bodies, long body_index, long size)
{
    return &((const s_physics_model_rigid_body *)bodies->address)[body_index];
}
// @address 0x352850 object_find_constraint_connected_regions
// match: 0x352850: noalias declaration preserves caller live registers
extern "C" __declspec(noalias) long object_find_constraint_connected_regions(long object_index, long region_index, long *__restrict not_physical_regions)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    unit_definition *definition = (unit_definition *)tag_get('obje', object->definition_index);
    long connected = 1 << region_index;
    *not_physical_regions = 0;
    if (definition->model.index != -1)
    {
    s_model_definition *model = (s_model_definition *)tag_get('hlmt', definition->model.index);
    if (model->physics_model_index != -1)
    {
    c_runtime_node_to_physics_model_rigid_body_index_mapping mapping(object_index, true);
    s_physics_model_definition *physics = (s_physics_model_definition *)tag_get('phmo', model->physics_model_index);
    connected |= 1 << region_index;
    long region_count = model->runtime_regions.count;
    *not_physical_regions = 0;
    bool done = false;
    for (long index = 0; index < region_count; index++)
    {
        if ((unsigned char)((const s_model_region *)model->runtime_regions.address)[index].physics_region_index == 255)
            *not_physical_regions |= 1 << index;
        else
            *not_physical_regions &= ~(1 << index);
    }
    do
    {
        bool changed = false;
        c_physics_model_constraint_bodies_iterator iterator((s_physics_model_definition *)tag_get('phmo', model->physics_model_index));
        s_physics_model_constraint_bodies *bodies = iterator.get();
        while (bodies)
        {
            if (!object_constraint_is_broken(object_index, iterator.get_constraint_type(), iterator.get_constraint_type_index()))
            {
                if (bodies->node_index_a != -1)
                {
                    if (bodies->node_index_b != -1)
                    {
                        for (long i = 0; i < damage_mapping_body_count(&mapping, bodies->node_index_a); i++)
                        {
                            for (long j = 0; j < damage_mapping_body_count(&mapping, bodies->node_index_b); j++)
                            {
                                long body_a = damage_mapping_body_index(&mapping, bodies->node_index_a, i);
                                long body_b = damage_mapping_body_index(&mapping, bodies->node_index_b, j);
                                if (body_a != -1)
                                {
                                    if (body_b != -1)
                                    {
                                        const s_physics_model_rigid_body *rigid_body_a = damage_physics_get_rigid_body(
                                            &physics->rigid_bodies, body_a, sizeof(s_physics_model_rigid_body));
                                        const s_physics_model_rigid_body *rigid_body_b = damage_physics_get_rigid_body(
                                            &physics->rigid_bodies, body_b, sizeof(s_physics_model_rigid_body));
                                        long region_a = damage_model_find_physics_region(definition->model.index, rigid_body_a->region_index);
                                        long region_b = damage_model_find_physics_region(definition->model.index, rigid_body_b->region_index);
                                        if (region_a != -1 && region_b != -1)
                                        {
                                            long bit_b = 1 << region_b;
                                            long bit_a = 1 << region_a;
                                            if (((bit_a & connected) != 0) ^ ((bit_b & connected) != 0))
                                            {
                                                changed = true;
                                                connected |= bit_a | bit_b;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            iterator.next();
            bodies = iterator.get();
        }
        if (!changed)
            done = true;
    } while (!done);
    return connected;
    }
    }
    return connected;
}

const float damage_real_one = 1.0f;


static __forceinline long damage_mapping_body_count(const c_runtime_node_to_physics_model_rigid_body_index_mapping *mapping, const long &node)
{
    long count;
    if (node == -1)
        count = mapping->entries[256].rigid_body_count;
    else
        count = mapping->entries[node].rigid_body_count;
    return count;
}
static __forceinline long damage_mapping_body_index(const c_runtime_node_to_physics_model_rigid_body_index_mapping *mapping, const long &node, long index)
{
    signed char body;
    if (node == -1)
        body = mapping->entries[256].rigid_body_indices[index];
    else
        body = mapping->entries[node].rigid_body_indices[index];
    return body;
}


// @address 0x34ed68 ?object_damage_update_decay@@YA_NPBUcharacter_vitality_properties@@_NPAM2PAD@Z
bool object_damage_update_decay(const character_vitality_properties *ai_vitality_properties, bool depleted, float *current_damage, float *recent_damage, char *decay_timer)
{
    bool result = false;
    if (*decay_timer != -1) {
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x34ed68: 0.0f, 2.0f, 0.0001f, 0.5f and 1.0f load off one 0x820221fc base register
        const float zero = k_real_constant_pool[200];
        float current_time = k_real_constant_pool[2103];
        float recent_delay = k_real_constant_pool[2103];
#else
        const float zero = 0.0f;
        float current_time = 2.0f;
        float recent_delay = 2.0f;
#endif
        float recent_time = current_time;
        float current_delay = zero;
        if (ai_vitality_properties) {
            current_delay = ai_vitality_properties->current_damage_decay_delay;
            current_time = ai_vitality_properties->current_damage_decay_time;
            recent_delay = ai_vitality_properties->recent_damage_decay_delay;
            recent_time = ai_vitality_properties->recent_damage_decay_time;
        }
        long timer = *decay_timer + 1;
        if (timer > 127)
            timer = 127;
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x34ed68: shared constant-pool base register (spelled literals reload a base per constant)
        const float epsilon = k_real_constant_pool[2500];
        const float half = k_real_constant_pool[753];
        const float one = k_real_constant_pool[0];
#else
        const float epsilon = 0.0001f;
        const float half = 0.5f;
        const float one = 1.0f;
#endif
        *decay_timer = (char)timer;
        if (*current_damage > zero && *decay_timer >= damage_seconds_to_ticks_round(current_delay, half)) {
            if (current_time > epsilon) {
                *current_damage -= one / (damage_tick_rate() * current_time);
                *current_damage = *current_damage >= zero ? *current_damage : zero;
            } else
                *current_damage = zero;
        }
        if (*recent_damage > zero && *decay_timer >= damage_seconds_to_ticks_round(recent_delay, half)) {
            if (recent_time > epsilon) {
                *recent_damage -= one / (damage_tick_rate() * recent_time);
                *recent_damage = *recent_damage >= zero ? *recent_damage : zero;
            } else
                *recent_damage = zero;
        }
        if (depleted) {
            *current_damage = zero;
            if (*recent_damage == zero)
                *decay_timer = -1;
        } else if (*current_damage == zero && *recent_damage == zero)
            *decay_timer = -1;
        result = true;
    }
    return result;
}
// @address 0x34db10 ?area_effect_damage_consider_object@@YA_NJPBUs_damage_data@@@Z
bool area_effect_damage_consider_object(long object_index, const s_damage_data *damage_data)
{
    const s_damage_effect_definition *effect = (const s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    bool result = false;
    if ((!damage_data->melee_damage_unique_identifier || damage_data->melee_damage_unique_identifier != object->melee_damage_unique_identifier) && !object_has_hidden_flag(object_index)) {
        if (effect->flags & FLAG(_damage_can_cause_headshots_bit)) {
            result = damage_player_index_from_unit(object_index) != -1;
        } else {
            const s_object_header *header = object_header_get(object_index);
            if ((!(effect->damage.flags & FLAG(_damage_does_not_hurt_owner_bit)) || object_index != damage_data->damage_owner.damage_owner_object_index) &&
                (!((1 << header->object_type) & _object_mask_scenery) || !(((const _scenery_datum *)header->datum)->flags & FLAG(_scenery_sky_visibility_bit))) &&
                (!((1 << object->object_type) & _object_mask_unit) ||
                 ((!(effect->damage.flags & FLAG(_damage_does_not_hurt_players_bit)) || game_globals->options.game_mode != _game_mode_campaign || object->unit.player_index == -1) &&
                  (!(effect->damage.flags & FLAG(_damage_does_not_hurt_friends_bit)) ||
                      game_team_is_enemy((e_game_team)object->unit.team_index, (e_game_team)damage_data->damage_owner.damage_owner_team_index)))))
                result = true;
        }
    }
    return result;
}


static __forceinline long damage_unit_get_player_index(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_try_and_get_and_verify_type(unit_index, _object_mask_unit);
    long player_index = -1;
    if (unit)
        player_index = unit->unit.player_index;
    return player_index;
}
// @address 0x3500c0 compute_total_damage
extern "C" float compute_total_damage(s_damage_data *damage_data, const s_damage_effect_definition *damage_effect_definition, const damage_definition *bounds,
    long object_index, bool *damage_adjusted_for_difficulty)
{
    float minimum = bounds->damage_upper_bound.lower;
    float maximum = bounds->damage_upper_bound.upper;
    *damage_adjusted_for_difficulty = false;
    float value;
    if (minimum == maximum)
        value = minimum;
    else {
        float fraction = (float)(random_seed_next(TLS_RANDOM_SEED) >> 16) * 1.5259022e-5f;
        value = minimum + fraction * (maximum - minimum);
    }
    float damage = damage_data->scale * value + (1.0f - damage_data->scale) * bounds->damage_minimum;
    if (damage_data->area_of_effect_spike) damage += damage_effect_definition->aoe_spike_damage_bump;
    damage *= damage_data->multiplier;
    if (!(damage_data->flags & FLAG(_damage_collision_bit)))
    {
        ai_adjust_damage(damage_data->damage_owner.damage_owner_object_index, object_index, (s_damage_data *)damage_data, &damage);
        if (damage > 0.0f && damage_data->damage_owner.damage_owner_object_index != -1 && game_globals->options.game_mode == _game_mode_campaign)
        {
            unit_datum *owner = (unit_datum *)object_try_and_get_and_verify_type(damage_data->damage_owner.damage_owner_object_index, _object_mask_unit);
            if (owner)
            {
                s_damage_object_datum *object = (s_damage_object_datum *)object_header_get(object_index)->datum;
                if (owner->unit.weapon_control_unit_index != -1) owner = (unit_datum *)object_header_get(owner->unit.weapon_control_unit_index)->datum;
                unit_datum *unit = (unit_datum *)object;
                if (((1 << object->object_type) & _object_mask_unit) && (bool)((unit->unit.unit_flags >> _unit_only_takes_damage_from_players_team_bit) & 1) && owner->unit.team_index != _campaign_team_player)
                    damage = 0.0f;
            }
        }
        if (game_engine_running())
        {
            long player_index = -1;
            for (long current = object_index; current != -1; current = object_header_get(current)->datum->parent)
            {
                if (object_try_and_get_and_verify_type(current, _object_mask_unit))
                {
                    player_index = damage_unit_get_player_index(current);
                    break;
                }
            }
            float multiplier = game_engine_get_damage_multiplier(damage_data->damage_owner.damage_owner_player_index, player_index);
            damage *= multiplier;
            if (multiplier == 0.0f) damage_data->area_of_effect_emp = 0;
        }
        else if (damage_data->damage_owner.damage_owner_team_index != -1 && game_globals->options.game_mode == _game_mode_campaign && game_team_is_enemy((e_game_team)damage_data->damage_owner.damage_owner_team_index, _campaign_team_player))
        {
            short difficulty = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_difficulty : _campaign_difficulty_level_normal;
            damage *= game_difficulty_get_value_by_difficulty(_game_difficulty_enemy_damage_scale, difficulty);
            *damage_adjusted_for_difficulty = true;
        }
    }
    if (::game_engine_is_object_being_edited(object_index, (long *)(0))) damage = 0.0f;
    return damage;
}

// @address 0x1041e0 ?damage_data_new@@YAXPAUs_damage_data@@J@Z
void damage_data_new(s_damage_data *damage_data, long definition_index)
{
    memset(damage_data, 0, sizeof(*damage_data));
    const s_damage_owner *owner = damage_owner_unknown();
    damage_data->definition_index = definition_index;
    damage_data->global_material_type = k_global_material_type_invalid;
    damage_data->secret_melee_material_index = -1;
    damage_data->damage_owner = *owner;
    damage_data->collision_damage_object_index = -1;
    location_invalidate(&damage_data->location);
    (damage_data->scales)[0] = 1.0f;
    (damage_data->scales)[1] = 1.0f;
    damage_data->damage_creating_object_index = -1;
    (damage_data->scales)[2] = 1.0f;
    damage_data->area_of_effect_spike_object = -1;
    damage_data->shot_id = -1;
    damage_data->damage_reporting_info = 0;
}

typedef long (c_runtime_node_to_physics_model_rigid_body_index_mapping::*damage_mapping_count_member)(long) const;
typedef long (c_runtime_node_to_physics_model_rigid_body_index_mapping::*damage_mapping_index_member)(long, long) const;
damage_mapping_count_member damage_mapping_count_odr_use() { return &c_runtime_node_to_physics_model_rigid_body_index_mapping::get_rigid_body_count; }
damage_mapping_index_member damage_mapping_index_odr_use() { return &c_runtime_node_to_physics_model_rigid_body_index_mapping::get_rigid_body_index; }

// @address 0x350538 ?damage_spawn_damage_effect_from_marker_name@@YAXJJPBUs_damage_owner@@JE@Z
void damage_spawn_damage_effect_from_marker_name(
    long definition_index, long object_index, const s_damage_owner *damage_owner, long marker_name, unsigned char damage_reporting_info)
{
    object_marker marker;
    long marker_count = internal_object_get_markers_by_string_id(object_index, marker_name, &marker, 1, false);
    if (marker_name == -1 || marker_name == 0 || marker_count != 0)
    {
        s_damage_data damage_data;
        damage_data_new(&damage_data, definition_index);
        damage_data.damage_owner = *damage_owner;
        damage_data.scales[0] = 1.0f;
        damage_data.damage_reporting_info = damage_reporting_info;
        object_get_location(object_index, &damage_data.location);
        damage_data.epicenter = marker.matrix.position;
        damage_data.origin = damage_data.epicenter;
        damage_data.direction = marker.matrix.forward;
        damage_data.damage_creating_object_index = object_index;
        area_of_effect_cause_damage(&damage_data, -1, -1);
    }
}

// @address 0x353050 object_kill_instantly
extern "C" void object_kill_instantly(
    long object_index, unsigned char silent, unsigned char no_statistics, unsigned char bypass_cheats, const s_damage_owner *damage_owner, unsigned char damage_reporting_info)
{
    if ((unsigned char)((OBJECT_GET(object_index, s_damage_object_datum, ~0u)->damage_flags >> _object_dead_bit) & 1))
        return;

    s_game_globals_falling_damage *options = (s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
    if (options->falling_damage.index == -1)
        return;

    s_damage_data damage_data;
    damage_data_new(&damage_data, options->falling_damage.index);
    damage_data.damage_reporting_info = damage_reporting_info;
    damage_data.scales[0] = 1.0f;
    if (damage_owner)
        damage_data.damage_owner = *damage_owner;
    damage_data.flags |= FLAG(_damage_kill_instantly_bit);
    if (silent)
        damage_data.flags |= FLAG(_damage_silent_bit);
    else
        damage_data.flags &= ~FLAG(_damage_silent_bit);
    if (no_statistics)
        damage_data.flags |= FLAG(_damage_no_statistics_bit);
    else
        damage_data.flags &= ~FLAG(_damage_no_statistics_bit);
    if (bypass_cheats)
        damage_data.flags |= FLAG(_damage_bypass_cheats_bit);
    else
        damage_data.flags &= ~FLAG(_damage_bypass_cheats_bit);
    object_cause_damage(&damage_data, object_index, -1, -1, -1, 0);
}


// match: noalias declaration preserves caller live registers
static __forceinline void damage_placement_data_set_location(object_placement_data *placement, const s_location *location)
{
    placement->location = *location;
    placement->location_valid = true;
}

// @address 0x352ce8 ?object_damage_constraints@@YAXJGG@Z
void object_damage_constraints(long object_index, unsigned short broken_constraints, unsigned short loosened_constraints)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    unit_definition *definition = (unit_definition *)tag_get('obje', object->definition_index);
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    object_set_at_rest(object_index, false);
    if (damage_info) {
        long constraint_count = damage_info->damage_constraint_infos.count;
        for (long index = 0; index < constraint_count; index++) {
            long bit = 1 << index;
            if ((broken_constraints & bit) != 0)
                object->destroyed_constraints = (unsigned short)(object->destroyed_constraints | bit);
            if ((loosened_constraints & bit) != 0)
                object->loosened_constraints = (unsigned short)(object->loosened_constraints | bit);
        }
    }
    long initial_region = object_find_constraint_search_initial_region(object_index);
    long unattached_regions;
    long connected_regions = object_find_constraint_connected_regions(object_index, initial_region, &unattached_regions);
    if (definition->model.index != 0xffffffff && object->component_index != -1) {
        long component_index = object->component_index;
        c_havok_component *havok_component = (c_havok_component *)damage_component_get(component_index);
        s_havok_component_rigid_body_state rigid_body_state;
        havok_component->save_rigid_body_state(&rigid_body_state);
        if (broken_constraints != 0) {
            char *region_a;
            object_region_information *regions;
            long region_count;
            long disconnected_regions = 0;
            object_get_region_information(object_index, &region_count, &region_a, 0, &regions);
            long count = region_count;
            object_region_information *region = regions;
            for (long index = 0; index < count; index++) {
                if (region_a[index] != -1) {
                    long bit = 1 << index;
                    if ((bit & connected_regions) == 0 && (bit & unattached_regions) == 0) {
                        region_a[index] = -1;
                        disconnected_regions |= bit;
                        region->variant_permutation_index = -1;
                        region->region_state = _model_state_default;
                        region->region_state_properties = 0;
                        region->looping_effect_index = -1;
                    }
                }
                region++;
            }
            if (disconnected_regions != 0 && definition->crate_object_reference.index != -1) {
                do {
                    long unconnected_region = -1;
                    for (long index = 0; index < count; index++) {
                        if (((1 << index) & disconnected_regions) != 0) {
                            unconnected_region = index;
                                break;
                        }
                    }
                    long unattached;
                    long remaining = object_find_constraint_connected_regions(object_index, unconnected_region, &unattached);
                    disconnected_regions &= ~remaining;
                    if (game_globals->options.game_mode != _game_mode_multiplayer) {
                        object_placement_data placement;
                        object_placement_data_new(&placement, definition->crate_object_reference.index, object_index, 0);
                        damage_placement_data_set_location(&placement, &((object_datum *)object)->location);
                        object_get_origin(object_index, &placement.position);
                        placement.up = ((object_datum *)object)->up;
                        placement.forward = ((object_datum *)object)->forward;
                        object_get_velocities(object_index, &placement.translational_velocity, &placement.angular_velocity);
                        placement.disabled_regions = ~remaining;
                        placement.destroyed_constraints = object->destroyed_constraints;
                        placement.loosened_constraints = object->loosened_constraints;
                        long new_object = object_new(&placement);
                        if (new_object != -1) {
                            s_damage_object_datum *new_object_datum = OBJECT_GET(new_object, s_damage_object_datum, ~0u);
                            if (new_object_datum->component_index != -1) {
                                long new_component_index = new_object_datum->component_index;
                                ((c_havok_component *)damage_component_get(new_component_index))->restore_rigid_body_state(&rigid_body_state);
                            }
                            long rate = game_time_globals->tick_rate;
                            object_set_garbage(new_object, true, (rate + (rate << 2)) << 1);
                        }
                    }
                } while (disconnected_regions != 0);
            }
        }
        havok_object_rebuild(object_index, 0);
        havok_component->restore_rigid_body_state(&rigid_body_state);
    }
}

// @address 0x34d220 ?damage_effect_new_on_weapon@@YAXJJ@Z
void damage_effect_new_on_weapon(long weapon_index, long damage_response_or_effect_index)
{
    item_datum *weapon = OBJECT_GET(weapon_index, item_datum, _object_mask_weapon);
    long unit_index = -1;
    if (weapon->inventory_state)
        unit_index = weapon->inventory_unit_index;
    if (damage_response_or_effect_index != -1 && unit_index != -1)
    {
        s_damage_object_datum *unit = OBJECT_GET(unit_index, s_damage_object_datum, _object_mask_unit);
        unsigned long group_tag = tag_get_group_tag(damage_response_or_effect_index);
        real_vector3d direction;
        negate_vector3d(&unit->unit.aiming_vector, &direction);
        if (group_tag == 'jpt!' && !game_uses_predicted_simulation())
        {
            s_damage_data damage_data;
            damage_data_new(&damage_data, damage_response_or_effect_index);
            damage_data.flags |= FLAG(_damage_from_weapon_bit);
            damage_data.direction = direction;
            damage_data.epicenter = unit->bounding_sphere_center;
            damage_data.origin = damage_data.epicenter;
            object_cause_damage(&damage_data, unit_index, -1, -1, -1, 0);
        }
        else
        {
            s_damage_owner owner;
            owner.damage_owner_player_index = -1;
            owner.damage_owner_object_index = -1;
            owner.damage_owner_team_index = -1;
            unsigned char *owner_bytes = reinterpret_cast<unsigned char *>(&owner);
            memset(owner_bytes + offsetof(s_damage_owner, reporting_info), 0, sizeof(owner) - offsetof(s_damage_owner, reporting_info));
            player_effect_start(unit_index, -1, damage_response_or_effect_index, &owner, &direction, 1.0f, 1.0f, 0, false);
        }
    }
}
#ifndef PIN
#endif
static const float k_damage_cone_epsilon = 0.0001f;

// @address 0x34de50 area_of_effect_cause_damage_to_object
extern "C" void area_of_effect_cause_damage_to_object(s_damage_data *damage_data, long object_index, long collision_object_index, bool child_object, s_damage_best_choice *best)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    bool consider = area_effect_damage_consider_object(object_index, damage_data);
    bool infected = area_effect_infection_form_damage(object_index, damage_data, &consider);
    if (consider) {
#ifdef OBJECTS_BLAST_TRACE_H
        blast_trace::victim traced(object_index, damage_data);
#endif
        const s_model_damage_info *damage_info = object_get_damage_info(object_index);
        float proximity_weight = 1.0f;
        bool in_cone = false;
        bool discard = false;
        const s_damage_effect_definition *effect_definition = (const s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
        bool overlapping = (object->physics_flags >> _object_at_rest_bit) & 1;
        real_point3d position;
        float bounding_radius;
        object_get_bounding_sphere(object_index, &position, &bounding_radius);
        real_point3d center;
        object_get_center_of_mass(object_index, &center);
        real_point3d original_center = center;
        float radius = bounding_radius;
        if (object->component_index != -1) {
            real_rectangle3d bounds;
            if (((c_havok_component *)damage_component_get(object->component_index))->calculate_physics_bounding_box(&bounds))
                radius = (bounds.z1 - bounds.z0) * 0.5f;
            c_havok_contact_point_iterator iterator(object_index, false);
            overlapping |= iterator.valid();
        }
        const s_object_header *header = object_header_get(object_index);
        if (((1 << header->object_type) & _object_mask_vehicle) != 0)
            overlapping |= ((const vehicle_datum *)header->datum)->vehicle.on_ground_ticks != 0;
        float height;
        if ((((object->physics_flags >> _object_is_early_mover_child_bit) & 1) | overlapping) != 0)
            height = radius * 0.75f;
        else
            height = radius * 0.05f;
        original_center.z = center.z + height;
        if (collision_object_index != object_index)
            normalize3d_with_default(vector_from_points3d(&damage_data->epicenter, &original_center, &damage_data->direction), global_up3d);
        damage_data->aoe_force_direction = damage_data->direction;
        c_aoe_damage_batchifier *proximity = damage_data->optional_batchifier;
        if (proximity != 0) {
            real_point3d origin;
            object_get_origin(object_index, &origin);
            if (!proximity->get_closest_instance(&origin, &damage_data->epicenter, &proximity_weight)) {
                discard = true;
                proximity_weight = 0.0f;
            }
        }
        float dist;
        real_point3d closest;
        real_vector3d normal;
        if (object->component_index != -1 &&
            calculate_closest_point_and_normal_on_havok_component(object->component_index, &damage_data->epicenter, &closest, &normal))
        {
            dist = sqrtf(distance_squared3d(&damage_data->epicenter, &closest));
            damage_data->area_of_effect_distance = dist;
            if (!(dist > 0.0f))
                dist = 0.0f;
            damage_data->epicenter = closest;
        }
        else {
            dist = sqrtf(distance_squared3d(&damage_data->epicenter, &position)) - bounding_radius;
            damage_data->area_of_effect_distance = dist;
            if (!(dist > 0.0f))
                dist = 0.0f;
        }
        damage_data->area_of_effect_distance = dist;
        if (damage_data->optional_batchifier == 0) {
            if (effect_definition->damage.area_of_effect_outer_cone_angle != 0.0f) {
                if (fabsf(1.0f - magnitude_squared3d(&damage_data->area_of_effect_forward)) > k_damage_cone_epsilon) {
                    in_cone = true;
                }
                else {
                    float angle = arccosine(dot_product3d(&damage_data->area_of_effect_forward, &damage_data->direction));
                    if (angle < effect_definition->damage.area_of_effect_inner_cone_angle + k_damage_cone_epsilon) {
                        in_cone = true;
                    }
                    else if (angle < effect_definition->damage.area_of_effect_outer_cone_angle) {
                        in_cone = true;
                        float t = 1.0f -
                            (angle - effect_definition->damage.area_of_effect_inner_cone_angle) /
                                (effect_definition->damage.area_of_effect_outer_cone_angle - effect_definition->damage.area_of_effect_inner_cone_angle);
                        damage_data->multiplier = PIN(t, 0.0f, 1.0f);
                    }
                    else {
                        discard = true;
                        proximity_weight = 0.0f;
                    }
                }
            }
            else {
                in_cone = true;
            }
        }
        if (in_cone) {
            float falloff = 1.0f;
            float range = effect_definition->radius.upper - effect_definition->radius.lower;
            if (object_index == damage_data->area_of_effect_spike_object)
                damage_data->area_of_effect_distance = 0.0f;
            if (range > 0.0f) {
                falloff = 1.0f - (damage_data->area_of_effect_distance - effect_definition->radius.lower) / range;
                if (!(falloff >= 0.0f))
                    discard = true;
                falloff = PIN(falloff, 0.0f, 1.0f);
            }
            proximity_weight = falloff * proximity_weight;
            if (!(damage_data->area_of_effect_distance >= effect_definition->aoe_spike_radius))
                damage_data->area_of_effect_spike = 1;
        }
        damage_data->area_of_effect_intensity = proximity_weight;
        damage_data->shake_scale = proximity_weight;
        if (discard) {
            damage_data->multiplier = 0.0f;
            damage_data->flags |= FLAG(_damage_outside_aoe_damage_range_bit);
        }
        if ((effect_definition->flags & FLAG(_damage_does_not_hurt_owner_bit)) == 0)
            damage_data->scale = proximity_weight;
        if (effect_definition->shake_radius > 0.0f) {
            s_damage_object_datum *unit = (s_damage_object_datum *)object_try_and_get_and_verify_type(object_index, _object_mask_unit);
            if ((unit == 0 || unit->unit.player_index == -1) && !object_is_vehicle_occupied_by_object_or_player(object_index, true, true, -1, 0, 0))
                damage_data->shake_scale = 0.0f;
            else {
                float t = damage_data->area_of_effect_distance / effect_definition->shake_radius;
                damage_data->shake_scale = 1.0f - PIN(t, 0.0f, 1.0f);
            }
        }
        bool in_range = damage_data->area_of_effect_distance < effect_definition->emp_radius;
        damage_data->area_of_effect_emp = in_range;
        if (damage_data->area_of_effect_intensity > 0.0f || in_range || damage_data->shake_scale > 0.0f) {
            bool blocked = false;
            if (!child_object)
                blocked = area_effect_damage_test_obstruction(object_index, &center, damage_data);
#ifdef OBJECTS_BLAST_TRACE_H
            traced.blocked = blocked;
#endif
            if (!blocked) {
                long owner_index = damage_data->damage_creating_object_index;
                bool cinematic_owner = false;
                if (owner_index != -1 && object_try_and_get_and_verify_type(owner_index, ~0u) != 0) {
                    const s_damage_object_datum *owner = (const s_damage_object_datum *)object_header_get(owner_index)->datum;
                    cinematic_owner = (owner->simulation_flags >> _object_simulation_multiplayer_cinematic_object_bit) & 1;
                }
                float final_weight = damage_data->area_of_effect_intensity;
                if (final_weight > 0.0f) {
                    if (final_weight > best[0].weight) {
                        best[0].weight = final_weight;
                        best[0].object_index = object_index;
                    }
                    if (((1 << object_header_get(object_index)->object_type) & _object_mask_unit) != 0) {
                        if (final_weight > best[1].weight) {
                            best[1].weight = final_weight;
                            best[1].object_index = object_index;
                        }
                        s_damage_object_datum *unit = (s_damage_object_datum *)object_try_and_get_and_verify_type(object_index, _object_mask_unit);
                        if (unit != 0 && unit->unit.player_index != -1 && final_weight > best[2].weight) {
                            best[2].weight = final_weight;
                            best[2].object_index = object_index;
                        }
                    }
                }
                bool in_editor = game_uses_predicted_simulation();
                if (!in_editor && !cinematic_owner) {
                    if ((effect_definition->flags & FLAG(_damage_does_not_overcombine_bit)) == 0) {
                        object_cause_damage(damage_data, object_index, -1, -1, -1, 0);
                        if (damage_data->melee_damage_unique_identifier != 0)
                            object->melee_damage_unique_identifier = damage_data->melee_damage_unique_identifier;
                    }
                    if (infected)
                        damage_data->flags |= FLAG(_damage_damaged_one_object_bit);
                    if (damage_info != 0 && (damage_info->flags & FLAG(_damage_info_children_take_area_damage_bit)) != 0) {
                        long child_index = object->first_child_object_index;
                        if (child_index != -1)
                            area_of_effect_cause_damage_to_object(damage_data, child_index, collision_object_index, true, best);
                    }
                }
                else {
                    if (((1 << object->object_type) & _object_mask_unit) != 0 && damage_data->definition_index != -1)
                        player_effect_start(object_index, -1, damage_data->definition_index, damage_owner_unknown(), &damage_data->direction, 1.0f, 1.0f, 0, false);
                }
            }
        }
    }
    if (child_object) {
        long sibling_index = object->next_object_index;
        if (sibling_index != -1)
            area_of_effect_cause_damage_to_object(damage_data, sibling_index, collision_object_index, true, best);
    }
}

// @rdata 0x82021784
static const float damage_fatal_maximum_body_damage = FLT_MAX;

// @address 0x353178 ?object_cause_fatal_damage_aftermath@@YAXJ@Z
void object_cause_fatal_damage_aftermath(long object_index)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    if ((unsigned char)((object->damage_flags >> _object_dead_bit) & 1))
        return;

    const s_game_globals_falling_damage *options = (s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
    if (options->falling_damage.index == -1)
        return;

    long damage_effect_index = options->falling_damage.index;
    bool unit_was_dying = ((1 << object->object_type) & _object_mask_unit) ? unit_is_dying(object_index) : false;
    s_damage_data damage_data;
    damage_data_new(&damage_data, damage_effect_index);
    damage_data.scales[0] = 1.0f;
    damage_data.flags |= FLAG(_damage_kill_instantly_bit);

    s_damage_response_data response;
    memset(&response, 0, sizeof(response));
    response.shield_damage = 1.0f;
    response.body_damage = 1.0f;
    response.body_part = -1;
    response.total_damage = damage_fatal_maximum_body_damage;
    response.being_damaged_flags |= FLAG(_object_being_damaged_killed_instantly_bit);
    object_deplete_body_internal(object_index, &damage_data, damage_owner_unknown(),
        (s_damage_response_data *)&response, true, 0);

    s_damage_aftermath_result_data aftermath;
    object_compute_damage_aftermath(object_index, &damage_data, &response, &aftermath);
    if (unit_was_dying)
        aftermath.ping_type = _unit_ping_none;
    object_apply_damage_aftermath(object_index, &aftermath);
}



static __forceinline bool damage_game_primary_skull_test(long skull)
{
    unsigned long active_skulls = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_active_primary_skulls : 0;
    bool result = (unsigned char)((active_skulls >> skull) & 1);
    return result;
}

static __forceinline void creature_damage_aftermath_apply(long creature_index, const s_damage_aftermath_result_data *result_data)
{
    if ((result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0)
    {
        s_damage_object_datum *object = OBJECT_GET(creature_index, s_damage_object_datum, ~0u);
        c_motor_task *motor_task = (c_motor_task *)((char *)object + object->unit.motor_tasks.offset);
        if (motor_task && motor_task->valid() && !motor_task->program_default())
            motor_task_interrupt(creature_index, _motor_resource_mask_all, 0);
    }
}

// @address 0x1059b8 ?object_apply_damage_aftermath@@YAXJPBUs_damage_aftermath_result_data@@@Z
void object_apply_damage_aftermath(long object_index, const s_damage_aftermath_result_data *result_data)
{
    long damage_definition_index = result_data->damage_definition_index;
    s_damage_effect_definition *definition = (s_damage_effect_definition *)tag_get('jpt!', damage_definition_index);
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    unsigned long flags = result_data->flags;
    float body_damage = result_data->body_damage;

    if ((flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0)
        body_damage = MAX(body_damage, 1.0f);

    if (body_damage > k_damage_cone_epsilon)
    {
        object->recent_body_damage = (object->recent_body_damage + body_damage > 1.0f) ? 1.0f : object->recent_body_damage + body_damage;
        object->current_body_damage = (object->current_body_damage + body_damage > 1.0f) ? 1.0f : object->current_body_damage + body_damage;
        object->body_damage_decay_timer = 0;
    }

    if (game_uses_predicted_simulation())
    {
        object_apply_damage_acceleration(object_index, damage_definition_index, (short)result_data->node_index, &result_data->damage_owner, result_data->scale,
            &result_data->direction, &result_data->epicenter, (flags & (1UL << _object_damage_aftermath_primary_recipient_bit)) != 0, (flags & (1UL << _object_damage_aftermath_outside_aoe_damage_range_bit)) != 0,
            (flags & (1UL << _object_damage_aftermath_area_of_effect_bit)) != 0);
    }

    long damage_owner_object_index = result_data->damage_owner_object_index;
    if (damage_owner_object_index != -1)
    {
        s_damage_object_datum *damage_owner = (s_damage_object_datum *)object_try_and_get_and_verify_type(damage_owner_object_index, _object_mask_unit);
        if (damage_owner)
        {
            if ((result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0)
            {
                s_damage_object_datum *owner_object = OBJECT_GET(damage_owner_object_index, s_damage_object_datum, ~0u);
                signed char weapon_slot = owner_object->unit.current_weapon_index;
                if (weapon_slot != -1)
                {
                    long weapon_index = owner_object->unit.weapon_object_indices[weapon_slot];
                    if (weapon_index != -1 && damage_reporting_info_get_type(result_data->damage_reporting_info) == _damage_reporting_type_energy_blade)
                        weapon_report_kill(weapon_index, object_index);
                }
            }
            if (damage_owner->unit.player_index != -1)
            {
                if (damage_game_primary_skull_test(_campaign_skull_primary_black_eye))
                {
                    unsigned long reporting_type = damage_reporting_info_get_type(result_data->damage_reporting_info);
                    if (reporting_type == _damage_reporting_type_melee || reporting_type == _damage_reporting_type_energy_blade || reporting_type == _damage_reporting_type_gravity_hammer)
                    {
                        bool is_enemy = false;
                        int object_type = object_header_get(object_index)->object_type;
                        if (object_type == _object_type_biped || object_type == _object_type_vehicle)
                        {
                            if (object->unit.actor_index != -1)
                            {
                                long team = object->unit.team_index;
                                if (team != -1 && game_team_is_enemy((e_game_team)team, _campaign_team_player))
                                    is_enemy = true;
                            }
                        }
                        if (is_enemy)
                            damage_owner->shield_stun_ticks_unsigned = 0;
                    }
                }
            }
        }
    }

    float shield_damage = result_data->shield_damage;
    float shield_damage_value = result_data->shield_damage;
    if ((unsigned char)((object->damage_flags >> _object_shield_damage_scripted_bit) & 1))
        shield_damage_value = 0.0f;
    else if ((result_data->flags & FLAG(_object_damage_aftermath_shield_depleted_bit)) != 0)
        shield_damage_value = MAX(shield_damage_value, 1.0f);

    if (shield_damage_value > k_damage_cone_epsilon)
    {
        object->recent_shield_damage = (object->recent_shield_damage + shield_damage_value > 1.0f) ? 1.0f : object->recent_shield_damage + shield_damage_value;
        object->current_shield_damage =
            (object->current_shield_damage + shield_damage_value > 1.0f) ? 1.0f : object->current_shield_damage + shield_damage_value;
        object->shield_damage_decay_timer = 0;
    }

    if (!game_uses_predicted_simulation() && (result_data->flags & (1UL << _object_damage_aftermath_no_statistics_bit)) == 0)
    {
        float total_damage = result_data->body_damage + shield_damage;
        bool friendly_fire = ((definition->damage.flags >> _damage_cannot_cause_betrayals_bit) & 1) != 0;
        if (((1 << object->object_type) & _object_mask_unit) != 0 && (result_data->flags & FLAG(_object_damage_aftermath_body_depleted_bit)) != 0)
        {
            if (result_data->owner_player_index != -1)
                damage_record_player_kill_for_achievement(object_index, result_data->owner_player_index, result_data->damage_owner.damage_owner_team_index, result_data->damage_reporting_info, friendly_fire);
            if (game_globals->options.game_mode == _game_mode_campaign)
                campaign_metagame_process_kill(object_index, result_data->owner_player_index, result_data->damage_owner_object_index,
                    result_data->damage_owner.damage_owner_team_index, result_data->damage_reporting_info, total_damage, friendly_fire);
            c_game_statborg *statborg = game_engine_get_statborg();
            if (statborg && statborg->m_track_stats)
                statborg->record_kill(object_index, result_data->owner_player_index, (e_game_team)result_data->damage_owner.damage_owner_team_index, result_data->damage_reporting_info,
                    total_damage, friendly_fire);
            long owner_player_index = result_data->owner_player_index;
            if (owner_player_index != -1 && datum_try_and_get(player_data, owner_player_index) != 0)
                player_training_notify_kill(owner_player_index, object_index, result_data->damage_reporting_info);
        }
    }

    long object_type_mask = 1 << object->object_type;
    if ((object_type_mask & _object_mask_unit) != 0)
        unit_damage_aftermath_apply(object_index, result_data);
    else if ((object_type_mask & (1 << _object_type_creature)) != 0)
        creature_damage_aftermath_apply(object_index, result_data);

    if ((result_data->flags & (1UL << _object_damage_aftermath_object_destroyed_bit)) != 0)
        object_destroy_with_information(object_index, result_data->owner_player_index, result_data->damage_owner_object_index, result_data->damage_reporting_info, 0);

    if (((1 << object->object_type) & _object_mask_unit) != 0)
    {
        if (result_data->shield_damage > 0.0f || result_data->body_damage > 0.0f)
            OBJECT_GET(object_index, s_damage_object_datum, ~0u)->unit.last_damaged_tick = game_time_globals->time;
    }

    simulation_action_damage_aftermath(object_index, result_data);
}

// @address 0x34e6a0 ?area_of_effect_cause_damage_to_object_targets@@YAXPAUs_damage_data@@MJPAUs_damage_response_data@@@Z
void area_of_effect_cause_damage_to_object_targets(s_damage_data *damage_data, float attributable_damage, long object_index, s_damage_response_data *damage_response_data)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    unit_definition *object_definition = (unit_definition *)tag_get('obje', object->definition_index);
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    s_damage_effect_definition *effect = (s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    damage_definition *damage = &effect->damage;

    if ((unsigned char)((object->damage_flags >> _object_cannot_take_damage_bit) & 1)) {
        damage_data->scales[2] = 0.0f;
        attributable_damage = 0.0f;
    }

    if (damage_info && object_definition->model.index != -1)
    {
        const s_model_definition *model = (const s_model_definition *)tag_get('hlmt', object_definition->model.index);
        long affected_target_count = 0;
        bool difficulty_scaled;
        real_vector3d offset;
        unsigned char target_indices[MAXIMUM_MODEL_TARGETS_PER_MODEL];
        object_marker marker;
        float target_weights[MAXIMUM_MODEL_TARGETS_PER_MODEL];
        for (long target_index = 0; target_index < model->targets.count; target_index++)
        {
            const s_model_target *target = &((const s_model_target *)model->targets.address)[target_index];
            s_model_damage_section *damage_section = 0;
            if (target->damage_section_index >= 0 && target->damage_section_index < damage_info->damage_sections.count)
                damage_section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, target->damage_section_index, s_model_damage_section);
            if (damage_section && damage_section->vitality <= 0.0f)
                continue;

            if (object_get_markers_by_string_id(object_index, target->marker_name, &marker, 1) != 1)
                continue;

            vector_from_points3d(&marker.matrix.position, &damage_data->origin, &offset);
            float distance = normalize3d(&offset) - target->radius_or_width;
            if (!(distance > 0.0f))
                distance = 0.0f;
            if (target->aoe_exclusion_radius != 0.0f && target->aoe_exclusion_radius < target->radius_or_width + distance)
                continue;
            if (distance > effect->radius.upper)
                continue;

            float angle = arccosine(dot_product3d(&offset, &marker.matrix.forward));
            if (angle >= target->cone_angle)
                continue;

            float range = effect->radius.upper - effect->radius.lower;
            float falloff;
            if (range > 0.0f)
            {
                falloff = 1.0f - (distance - effect->radius.lower) / range;
                falloff = PIN(falloff, 0.0f, 1.0f);
            }
            else
                falloff = 1.0f;

            // match: 0x34e6a0: value range assumption guides branch lowering
            __assume(affected_target_count < MAXIMUM_MODEL_TARGETS_PER_MODEL);
            target_indices[affected_target_count] = (unsigned char)target_index;
            target_weights[affected_target_count] = falloff;
            affected_target_count++;
        }

        if (affected_target_count > 0)
        {
            difficulty_scaled = false;
            float damage_amount = compute_total_damage((s_damage_data *)damage_data, (const s_damage_effect_definition *)effect,
                (const damage_definition *)damage, object_index, &difficulty_scaled);
            if (damage_global_get_material(damage_data->global_material_type.m_index))
            {
                damage_amount = damage_armor_table_lookup(damage->general_damage, damage->specific_damage,
                                    damage_global_get_material(damage_data->global_material_type.m_index)->general_armor,
                                    damage_global_get_material(damage_data->global_material_type.m_index)->specific_armor) *
                    damage_amount;
            }

            if (damage_amount > 0.0f)
            {
                float total_weight = 0.0f;
                float maximum_body_vitality = object_get_maximum_body_vitality(object_index, difficulty_scaled);
                float inverse_vitality = maximum_body_vitality > 0.0f ? 1.0f / maximum_body_vitality : 0.0f;
                float scaled_damage = inverse_vitality * damage_amount;
                long index;
                for (unsigned long weight_index = 0; (long)weight_index < affected_target_count; ++weight_index)
                    total_weight += target_weights[weight_index];

                for (index = 0; index < affected_target_count; index++)
                {
                    const s_model_target *target = &((const s_model_target *)model->targets.address)[target_indices[index]];
                    float target_damage = 0.0f;
                    if (total_weight > k_damage_cone_epsilon)
                        target_damage = target_weights[index] / total_weight * scaled_damage;
                    if (target->damage_section_index >= 0 && target->damage_section_index < damage_info->damage_sections.count)
                    {
                        s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, target->damage_section_index, s_model_damage_section);
                        damage_section_respond_to_damage(damage_info, object_index, &damage_data->damage_owner, damage_data->damage_reporting_info,
                            target->damage_section_index, target_damage / section->vitality, damage->custom_response_label, damage_response_data);
                    }
                }
            }
        }
    }

    long child_index = object->first_child_object_index;
    while (child_index != -1)
    {
        s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
        if (child->m_object_flags.test(_object_created_with_parent_bit) && !(unsigned char)((child->damage_flags >> _object_cannot_take_damage_bit) & 1))
        {
            s_damage_response_data response;
            memset(&response, 0, sizeof(response));
            area_of_effect_cause_damage_to_object_targets(damage_data, attributable_damage, child_index, &response);

            s_damage_aftermath_result_data aftermath;
            object_compute_damage_aftermath(child_index, damage_data, &response, &aftermath);
            if (game_is_predicted())
                aftermath.flags &= ~FLAG(_object_damage_aftermath_body_depleted_bit);
            object_apply_damage_aftermath(child_index, &aftermath);
            if ((response.being_damaged_flags >> _object_being_damaged_body_destroyed_bit) & 1)
            {
                if (!game_is_predicted())
                    object_delete(child_index);
            }
        }
        child_index = child->next_object_index;
    }
}



// @rdata 0x820240d4
static const float damage_section_maximum_damage = 100000.0f;

static __forceinline float damage_section_get_maximum_damage()
{
    return damage_section_maximum_damage;
}

// @address 0x1057f8 ?object_damage_damage_section@@YAXJJM@Z
void object_damage_damage_section(long object_index, long damage_section_string_id, float damage)
{
    if (object_index == -1)
        return;
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    const s_damage_owner *owner = damage_owner_unknown();
    float maximum_damage = damage_section_get_maximum_damage();
    if (damage > maximum_damage)
        damage = maximum_damage;
    if (!damage_info || damage_section_string_id == 0 || damage_section_string_id == -1)
        return;
    long section_index = 0;
    if (damage_info->damage_sections.count > 0) {
        const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, 0, s_model_damage_section);
        do {
            if (section->name == damage_section_string_id)
                break;
            section_index++;
            section++;
        } while (section_index < damage_info->damage_sections.count);
    }
    if (section_index == damage_info->damage_sections.count)
        return;
    s_damage_response_data response;
    memset(&response, 0, sizeof(response));
    damage_section_respond_to_damage(damage_info, object_index, owner, 0, section_index, damage, 0, &response);
    if (response.destroyed_constraints != 0 || response.loosened_constraints != 0)
        object_damage_constraints(object_index, response.destroyed_constraints, response.loosened_constraints);
    if ((response.being_damaged_flags & FLAG(_object_being_damaged_body_destroyed_bit)) != 0)
        object_destroy_with_information(object_index, -1, -1, 0, 0);
}


// Squared distance between two points.
static __forceinline float damage_area_distance_squared3d(const real_point3d *a, const real_point3d *b)
{
    float j = 0.0f, k = 0.0f, i = 0.0f;
    i = b->x - a->x;
    j = b->y - a->y;
    k = b->z - a->z;
    return i * i + j * j + k * k;
}
static __forceinline bool damage_area_point_in_sphere(const real_point3d *point, const real_point3d *center, float radius)
{
    return damage_area_distance_squared3d(point, center) <= radius * radius;
}
static __forceinline void *try_get_object_of_type(long object_index, unsigned long type_mask)
{
    s_data_array *data = object_header_data;
    void *result = 0;
    if (object_index != -1) {
        long absolute_index = object_index & 0xffff;
        if (absolute_index < data->count) {
            s_object_header *header = (s_object_header *)(data->data + data->size * absolute_index);
            long identifier = header->identifier;
            if (identifier != 0 && identifier == (object_index >> 16) && ((1 << header->object_type) & type_mask) != 0)
                result = header->datum;
        }
    }
    return result;
}
static __forceinline long damage_player_index_from_unit_index(long unit_index)
{
    const s_damage_object_datum *unit = (const s_damage_object_datum *)try_get_object_of_type(unit_index, _object_mask_unit);
    long player_index = -1;
    if (unit)
        player_index = unit->unit.player_index;
    return player_index;
}

// @address 0x34ca90 ?area_of_effect_cause_damage@@YAJPAUs_damage_data@@JJ@Z
long area_of_effect_cause_damage(s_damage_data *damage_data, long collision_object_index, long ignore_object_index)
{
    long low_priority_damaged = 0;
    long high_priority_count = 0;
    const s_damage_effect_definition *definition = (const s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    const long maximum_object_count = 64;
#ifdef OBJECTS_BLAST_TRACE_H
    blast_trace::explosion(damage_data, definition);
#endif
    float radius = MAX(definition->radius.upper, MAX(definition->ai_stun_radius, definition->emp_radius));
    unsigned long type_mask = (definition->flags & FLAG(_damage_can_cause_headshots_bit)) ? _object_mask_unit : 0;
    if (damage_data->optional_batchifier)
        radius = damage_data->optional_batchifier->m_flush_batch_search_radius;
    long object_indices[maximum_object_count];
    s_damage_best_choice best[3];
    long object_count = objects_in_sphere(0, type_mask, &damage_data->location, &damage_data->origin, radius, object_indices, maximum_object_count);
    memset(best, 0, sizeof(best));
    damage_data->flags |= FLAG(_damage_area_effect_damage_targets_bit);
    damage_data->flags |= FLAG(_damage_area_of_effect_bit);
    best[0].object_index = -1;
    best[1].object_index = -1;
    best[2].object_index = -1;
    if (definition->shake_radius > radius) {
        c_data_iterator<player_datum> iterator;
        long initial_count = object_count;
        iterator.begin(player_data);
        while (iterator.next()) {
            player_datum *player = iterator.get_datum();
            if (player->unit_index != -1) {
                long object_index = inl_object_get_ultimate_parent(player->unit_index);
                s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
                if (object_count < maximum_object_count) {
                    float bounding_radius = object->bounding_sphere_radius;
                    if (!damage_area_point_in_sphere(&damage_data->origin, &object->bounding_sphere_center, bounding_radius + radius)
                        && damage_area_point_in_sphere(&damage_data->origin, &object->bounding_sphere_center, definition->shake_radius + bounding_radius)) {
                        long i;
                        for (i = initial_count; i < object_count; i++) {
                            if (object_indices[i] == object_index)
                                break;
                        }
                        if (i == object_count)
                            object_indices[object_count++] = object_index;
                    }
                }
            }
        }
    }
    s_area_of_effect_object objects[maximum_object_count];
    for (long i = 0; i < object_count; i++) {
        long object_index = object_indices[i];
        real_point3d center;
        float bounding_radius;
        object_get_bounding_sphere(object_index, &center, &bounding_radius);
        objects[i].object_index = object_index;
        objects[i].distance_squared = damage_area_distance_squared3d(&center, &damage_data->origin);
        const s_object_header *header = object_header_get(object_index);
        const s_damage_object_datum *object = (const s_damage_object_datum *)header->datum;
        bool low_priority = (unsigned char)((object->damage_flags >> _object_dead_bit) & 1)
            | (unsigned char)(((unsigned long)(1 << header->object_type) >> _object_type_weapon) & 1)
            | (unsigned char)((object->recycling_flags >> _object_recycling_candidate) & 1);
        if (((1 << header->object_type) & _object_mask_equipment) != 0) {
            low_priority = (unsigned char)(low_priority | (equipment_active_fraction(object_index) == 0.0f));
        }
        objects[i].is_non_critical = low_priority;
        if (!low_priority)
            high_priority_count++;
    }
    long low_priority_maximum = PIN(20 - high_priority_count, 5, 20);
    qsort(objects, object_count, sizeof(s_area_of_effect_object), (int (__cdecl *)(const void *, const void *))area_of_effect_object_comparison_function);
    for (long i = 0; i < object_count; i++) {
        long object_index = objects[i].object_index;
        bool low_priority = objects[i].is_non_critical;
        if ((definition->flags & FLAG(_damage_can_cause_headshots_bit)) != 0 && damage_player_index_from_unit_index(object_index) == -1)
            continue;
        if (object_index == ignore_object_index)
            continue;
        if (low_priority && low_priority_damaged >= low_priority_maximum)
            continue;
        const s_object_header *header = object_header_get(object_index);
        s_damage_data object_damage = *damage_data;
        area_of_effect_cause_damage_to_object(&object_damage, object_index, collision_object_index, false, best);
        if (low_priority)
            low_priority_damaged++;
        long child_index = header->datum->first_child_object_index;
        while (child_index != -1) {
            s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
            long next_child_index = child->next_object_index;
            if ((unsigned char)((child->physics_flags >> _object_is_early_mover_child_bit) & 1)) {
                real_point3d center;
                float bounding_radius;
                object_get_bounding_sphere(child_index, &center, &bounding_radius);
                if (damage_area_point_in_sphere(&damage_data->origin, &center, bounding_radius + radius)) {
                    s_damage_data child_damage = *damage_data;
                    area_of_effect_cause_damage_to_object(&child_damage, child_index, collision_object_index, false, best);
                }
            }
            if (((1 << child->object_type) & _object_mask_unit) != 0
                && (unsigned char)((((const unit_definition *)tag_get('unit', child->definition_index))->flags >> _unit_top_level_for_aoe_damage_bit) & 1)) {
                real_point3d center;
                float bounding_radius;
                object_get_bounding_sphere(child_index, &center, &bounding_radius);
                if (point_in_sphere(&damage_data->origin, &center, bounding_radius + radius)) {
                    s_damage_data child_damage = *damage_data;
                    area_of_effect_cause_damage_to_object(&child_damage, child_index, collision_object_index, false, best);
                }
            }
            child_index = next_child_index;
        }
    }
    if (!game_uses_predicted_simulation() && *(unsigned char *)g_breakable_surface_globals) {
        const s_damage_effect_definition *breakable_definition = (const s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
        if (breakable_definition->damage.damage_upper_bound.lower != 0.0f || breakable_definition->damage.damage_upper_bound.upper != 0.0f)
            breakable_surface_damage_area_of_effect(&damage_data->location, &damage_data->epicenter, breakable_definition->radius.upper);
    }
    long result = best[2].object_index;
    if (result == -1) {
        result = best[1].object_index;
        if (result == -1)
            result = best[0].object_index;
    }
    return result;
}

struct effect_vector_field;

// @address 0x34c690 ?object_deplete_shield_internal@@YAXJPBUs_damage_owner@@PAUs_damage_response_data@@@Z
void object_deplete_shield_internal(long object_index, const s_damage_owner *depleter, s_damage_response_data *response_data)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    if (!((unsigned char)((object->damage_flags >> _object_shield_depleted_bit) & 1))) {
        const s_model_damage_info *info = object_get_damage_info(object_index);
        float zero = 0.0f;
        object->shield_vitality = zero;
        object->current_shield_damage = zero;
        object->m_damage_flags.set(_object_shield_depleted_bit, true);
        response_data->being_damaged_flags |= FLAG(_object_being_damaged_shield_depleted_bit);
        if (info) {
            if (object->maximum_shield_vitality > zero && !response_data->suppress_damage_effects)
                effect_new_from_object(info->shield_depleted_effect.index, damage_owner_unknown(), 0, object_index, zero, zero, 0, 0, _effect_deterministic);
            if (info->flags & (1 << _damage_info_shield_depletion_is_permanent_bit))
                object->m_damage_flags.set(_object_shield_depleted_permanently_bit, true);
            if (!game_uses_predicted_simulation()) {
                for (long section_index = 0; section_index < info->damage_sections.count; section_index++) {
                    if (TAG_BLOCK_GET_ELEMENT(&info->damage_sections, section_index, s_model_damage_section)->flags & (1 << _damage_section_takes_full_damage_when_parent_shield_depleted_bit))
                        damage_section_deplete(info, object_index, depleter, 0, section_index, response_data);
                }
            }
        }
        object_set_model_state_property_per_region(object_index, -1, _model_state_property_shield_inactive_bit, -1, false);
    }
}





static __forceinline float damage_object_get_actual_body_vitality(long object_index)
{
    float body_vitality = OBJECT_GET(object_index, s_damage_object_datum, ~0u)->body_vitality;
    return object_get_maximum_body_vitality(object_index, false) * body_vitality;
}

static __forceinline bool damage_player_is_immune_to_headshot(long player_index)
{
    bool immune = false;
    if (game_globals->options.game_mode == _game_mode_campaign)
        immune = true;
    else if (game_globals->options.game_mode == _game_mode_multiplayer)
        immune = datum_get<player_datum>(player_data, player_index)->player_traits.m_shield_vitality.m_headshot_immunity_setting.m_value == _headshot_immunity_on;
    return immune;
}

static __forceinline float apply_body_damage_to_damage_section(const s_model_damage_info *damage_info,
    const s_model_material *model_material, long object_index, const s_damage_owner *damage_owner, unsigned char damage_reporting_info,
    float body_damage, float one_over_maximum_body_vitality, long custom_response_label, s_damage_response_data *damage_response_data)
{
    float scaled_damage = one_over_maximum_body_vitality * body_damage;
    long section_index = damage_info->indirect_damage_section_index;
    if (model_material)
        section_index = model_material->damage_section_index;
    if (section_index >= 0 && section_index < damage_info->damage_sections.count)
    {
        s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, section_index, s_model_damage_section);
        if (section->vitality > 0.0f)
            damage_section_respond_to_damage(damage_info, object_index, damage_owner, damage_reporting_info, section_index, scaled_damage / section->vitality,
                custom_response_label, damage_response_data);
        if (((section->flags) & (1 << _damage_section_cosmetic_damage_bit)))
            body_damage = 0.0f;
    }
    damage_response_data->section_damage = scaled_damage;
    return body_damage;
}

// @address 0x34ef20 ?object_damage_body@@YAXJPBUdamage_definition@@PAUs_damage_data@@PAUs_damage_response_data@@@Z
void object_damage_body(long object_index, const damage_definition *damage, s_damage_data *damage_data, s_damage_response_data *damage_response_data)
{
    const s_model_damage_info *info = (const s_model_damage_info *)damage_response_data->damage_info;
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    float body_damage = compute_adjusted_body_damage(object_index, damage, damage_data, damage_response_data);

    if (body_damage > 0.0f)
    {
        float maximum_body_vitality = object_get_maximum_body_vitality(object_index, damage->category == _damage_category_falling);
        float inverse_vitality = maximum_body_vitality > 0.0f ? 1.0f / maximum_body_vitality : 0.0f;

        const s_model_material *material = damage_response_data->model_material;
        bool headshot = false;
        if (info && material)
        {
            short section_index = material->damage_section_index;
            if (section_index >= 0 && section_index < info->damage_sections.count &&
                ((TAG_BLOCK_GET_ELEMENT(&info->damage_sections, section_index, s_model_damage_section)->flags) & (1 << _damage_section_headshottable_bit)))
                headshot = true;
        }
        if (headshot && ((damage->flags) & (1 << _damage_can_cause_headshots_bit)))
        {
            bool immune = false;
            if (object->object_type == _object_type_biped && object->unit.player_index != -1)
                immune = damage_player_is_immune_to_headshot(object->unit.player_index);
            if (!immune)
            {
                damage_data->damage_reporting_info = (damage_data->damage_reporting_info & ~3) | _damage_reporting_modifier_headshot;
                object->body_vitality = 0.0f;
                damage_response_data->special_death_type = _object_damage_aftermath_special_damage_type_headshot;
                damage_response_data->being_damaged_flags |= (FLAG(_object_being_damaged_killed_instantly_bit) | FLAG(_object_being_damaged_force_hard_ping_bit));
            }
        }

        body_damage = apply_body_damage_to_damage_section(info, damage_response_data->model_material, object_index, &damage_data->damage_owner,
            damage_data->damage_reporting_info, body_damage, inverse_vitality, damage->custom_response_label, damage_response_data);
        float body_damage_scale = body_damage * inverse_vitality;
        object->body_vitality -= body_damage_scale;
        if (((info->flags) & (1 << _damage_info_cannot_die_from_damage_bit)) || ((object->damage_flags_words[BIG_ENDIAN_VIEW_INDEX(0, 2)]) & (1 << 0)))
        {
            if (!(object->body_vitality >= 0.0001f))
                object->body_vitality = 0.0001f;
        }
        simulation_action_object_update(object_index, FLAG(_simulation_object_update_body_vitality_bit));
        damage_response_data->body_damage = body_damage_scale;
    }

    if (!((damage_data->flags) & (1 << _damage_suppress_death_bit)) &&
        !(damage_object_get_actual_body_vitality(object_index) > 0.0f))
    {
        if (!((damage_data->flags) & (1 << _damage_collision_bit)) && object_is_vehicle_occupied_by_object_or_player(object_index, false, false, -1, NULL, NULL))
            object->damage_flags |= FLAG(_object_hanging_on_to_life_bit);
        else
            object_deplete_body_internal(object_index, damage_data, &damage_data->damage_owner, (s_damage_response_data *)damage_response_data, true,
                damage_data->damage_reporting_info);
    }

    info = (const s_model_damage_info *)damage_response_data->damage_info;
    if (!(info->minimum_body_stun_damage >= body_damage))
    {
        float stun_time = info->body_stun_time;
        if (((1 << object->object_type) & _object_mask_unit) != 0 && object->unit.actor_index != -1)
        {
            character_vitality_properties *properties = character_definition_vitality_properties_get(
                datum_get<actor_datum>(actor_data, object->unit.actor_index)->character_index);
            if (properties)
                stun_time = properties->body_stun_time;
        }
        object->body_stun_ticks = (short)damage_seconds_to_ticks_round(stun_time, 0.5f);
    }

    if (((damage_data->flags) & (1 << _damage_area_of_effect_bit)) && object->object_type == _object_type_biped && !damage_response_data->suppress_damage_effects)
    {
        const biped_definition *definition = (const biped_definition *)tag_get('bipd', object->definition_index);
        if (definition->area_damage_effect.index != -1 &&
            (!(unsigned char)((object->damage_flags >> _object_dead_bit) & 1) && body_damage > 10.0f ||
             ((damage_response_data->being_damaged_flags) & (1 << _object_being_damaged_body_depleted_bit)) || ((damage_response_data->being_damaged_flags) & (1 << _object_being_damaged_killed_instantly_bit))))
        {
            effect_new_from_object(definition->area_damage_effect.index, &damage_data->damage_owner, 0, object_index, 0.0f, 0.0f, 0, 0, _effect_deterministic);
        }
    }

    damage_response_data->available_damage -= body_damage;
}

// @address 0x3503b0 ?damage_spawn_effect_from_marker_name@@YAXJJPBUs_damage_owner@@J_N1@Z
void damage_spawn_effect_from_marker_name(long definition_index, long object_index, const s_damage_owner *damage_owner, long marker_name, bool unattached, bool ignore_sounds)
{
    c_tag_index tag_storage;
    if (!unattached) {
        c_tag_index *tag = new (&tag_storage) c_tag_index(definition_index);
        effect_new_attached_from_marker_name(*tag, damage_owner, _string_id_empty_string, object_index, -1, marker_name, 1.0f, 1.0f, 0, 0, ignore_sounds != 0, _effect_deterministic);
    } else {
        object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        if (marker_name == _string_id_empty_string)
            marker_name = _string_id_global__root;
        object_marker marker;
        internal_object_get_markers_by_string_id(object_index, marker_name, &marker, 1, false);
        real_vector3d velocity;
        object_get_velocities(object_index, &velocity, 0);
        s_effect_vector vectors[3];
        build_gravity_effect_vectors(&marker.matrix.position, vectors);
        vectors[2].name = marker_name;
        vectors[2].position = marker.matrix.position;
        vectors[2].forward = marker.matrix.forward;
        c_tag_index *tag = new (&tag_storage) c_tag_index(definition_index);
        effect_new_unattached_from_markers_ex(*tag, damage_owner, marker_name, &velocity, 3, vectors, 0, &object->location, 1.0f, 1.0f, 0, 0, ignore_sounds != 0, _effect_deterministic);
    }
}



static __forceinline void damage_transfer_iterator_new(long unit_index, unit_passenger_iterator *iterator)
{
    s_damage_object_datum *unit = OBJECT_GET(unit_index, s_damage_object_datum, _object_mask_unit);
    iterator->unit_index = unit_index;
    iterator->passenger_unit_index = -1;
    iterator->passenger_seat_index = -1;
    iterator->next_child_index = unit->first_child_object_index;
}

static __forceinline const s_model_damage_info *damage_transfer_get_damage_info(long object_index)
{
    const s_model_damage_info *result = 0;
    if (object_index != -1) {
        const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
        const unit_definition *definition = (const unit_definition *)tag_get('obje', object->definition_index);
        unsigned long model_index = definition->model.index;
        if (model_index != 0xffffffff) {
            const s_model_definition *model = (const s_model_definition *)tag_get('hlmt', model_index);
            if (model->damage_info.count > 0)
                result = (const s_model_damage_info *)model->damage_info.address;
        }
    }
    return result;
}

static __forceinline const unit_definition *damage_transfer_get_definition(c_tag_index index)
{
    return (const unit_definition *)tag_get('vehi', index);
}

// @address 0x352130 ?handle_vehicle_damage_transfer@@YAXPAUs_damage_data@@J@Z
void handle_vehicle_damage_transfer(s_damage_data *damage_data, long vehicle_index)
{
    const cache_file_tag_instance *instances = global_tag_instances;
    const s_damage_effect_definition *effect =
        (const s_damage_effect_definition *)instances[datum_index_to_absolute_index(damage_data->definition_index)].definition;
    s_damage_object_datum *vehicle = OBJECT_GET(vehicle_index, s_damage_object_datum, _object_mask_vehicle);
    const unit_definition *definition =
        (const unit_definition *)instances[datum_index_to_absolute_index(vehicle->definition_index)].definition;
    const s_model_damage_info *info = object_get_damage_info(vehicle_index);
    s_damage_data transferred = *damage_data;
    unit_passenger_iterator iterator;
    damage_transfer_iterator_new(vehicle_index, &iterator);
    transferred.flags |= FLAG(_damage_transferred_bit);
    transferred.damage_reporting_info = damage_data->damage_reporting_info & ~3;
    while (unit_passenger_iterator_next(&iterator)) {
        long passenger_index = iterator.passenger_unit_index;
        s_damage_object_datum *passenger = OBJECT_GET(passenger_index, s_damage_object_datum, _object_mask_unit);
        float distance_squared = distance_squared3d(&damage_data->epicenter, &passenger->bounding_sphere_center);
        if ((unsigned short)passenger->unit.parent_seat_index != 0xffff && passenger_index != damage_data->damage_creating_object_index
            && (!(effect->damage.flags & FLAG(_damage_does_not_hurt_owner_bit)) || passenger_index != damage_data->damage_owner.damage_owner_object_index)
            && (!(effect->damage.flags & FLAG(_damage_does_not_hurt_friends_bit)) ||
                game_team_is_enemy((e_game_team)passenger->unit.team_index, (e_game_team)damage_data->damage_owner.damage_owner_team_index))) {
            const unit_seat *seat = &((unit_seat *)definition->seats.address)[passenger->unit.parent_seat_index];
            for (long seat_index = 0; seat_index < info->damage_seat_infos.count; seat_index++) {
                s_damage_seat_info *damage_seat = TAG_BLOCK_GET_ELEMENT(&info->damage_seat_infos, seat_index, s_damage_seat_info);
                if (damage_seat->seat_label == seat->label) {
                    s_damage_seat_region_state_setting settings;
                    damage_seat_get_transfer_info(vehicle_index, damage_seat, &settings);
                    if (damage_data->optional_batchifier) {
                        real_point3d nearest_point;
                        damage_data->optional_batchifier->get_closest_instance(&passenger->bounding_sphere_center, &nearest_point, &transferred.multiplier);
                    } else {
                        float multiplier;
                        if (!(effect->damage.flags & (1 << _damage_transfer_apply_minimum_always_bit)) || (info->flags & (1 << _damage_info_ignore_force_minimum_transfer_bit))) {
                            float close_scale = effect->damage.rider_maximum_transfer_damage_scale;
                            if (info->flags & (1 << _damage_info_ignore_force_minimum_transfer_bit))
                                close_scale = 1.0f;
                            if (!(damage_seat->damage_transfer_fall_off_radius * damage_seat->damage_transfer_fall_off_radius <= distance_squared)) {
                                multiplier = settings.maximum_transfer_scale * close_scale;
                            } else {
                                multiplier = settings.minimum_transfer_scale * effect->damage.rider_minimum_transfer_damage_scale;
                            }
                        } else {
                            multiplier = settings.minimum_transfer_scale * effect->damage.rider_minimum_transfer_damage_scale;
                        }
                        transferred.multiplier *= multiplier;
                    }
                    object_cause_damage(&transferred, passenger_index, -1, -1, -1, 0);
                    break;
                }
            }
        }
    }
    long child_index = vehicle->first_child_object_index;
    while (child_index != -1) {
        s_damage_object_datum *child = OBJECT_GET(child_index, s_damage_object_datum, ~0u);
        if (((1 << child->object_type) & _object_mask_vehicle)
            && !((unsigned char)((damage_transfer_get_definition(child->definition_index)->flags >> _unit_top_level_for_aoe_damage_bit) & 1))
            && !(damage_data->flags & (1 << _damage_suppress_transfer_damage_bit)) && damage_transfer_get_damage_info(child_index))
            handle_vehicle_damage_transfer(&transferred, child_index);
        child_index = child->next_object_index;
    }
}


// match: the simulation caller has a different C-linkage signature.


static __forceinline unsigned long damage_response_simulation_get()
{
    return (unsigned char)game_globals->options.game_simulation;
}

static __forceinline bool damage_response_is_predicted()
{
    bool result = false;
    unsigned long simulation_type = damage_response_simulation_get();
    if (simulation_type == _game_simulation_distributed_client)
        result = true;
    return result;
}

static __forceinline void damage_response_set_flag(unsigned long *flags, long bit, bool enable)
{
    if (enable)
        *flags |= FLAG(bit);
    else
        *flags &= ~FLAG(bit);
}

static __forceinline long damage_response_get_weapon(long object_index)
{
    s_damage_object_datum *unit = OBJECT_GET(object_index, s_damage_object_datum, _object_mask_unit);
    short weapon_slot = unit->unit.current_weapon_index;
    return weapon_slot == NONE ? NONE : unit->unit.weapon_object_indices[weapon_slot];
}

static __forceinline char *damage_response_header_block_get(long object_index, const object_header_block_reference *reference)
{
    object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    return (char *)object + reference->offset;
}

static __forceinline char *damage_response_header_block_get_with_count(
    long object_index, const object_header_block_reference *reference, unsigned long element_size, long *count)
{
    *count = reference->size / element_size;
    return damage_response_header_block_get(object_index, reference);
}

static __forceinline bool damage_response_get_active_instances(long object_index, unsigned long **instances)
{
    object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    const unsigned long has_instances = (unsigned char)((object->flags >> _object_render_model_has_instances_bit) & 1);
    if (has_instances) {
        long count;
        char *block = damage_response_header_block_get_with_count(object_index, &object->regions, 1, &count);
        *instances = (unsigned long *)(block + (count - 16));
        return true;
    }
    return false;
}

static __forceinline void damage_response_destroy_instance_group(long object_index, long group_index)
{
    unsigned long *active_instances;
    if (damage_response_get_active_instances(object_index, &active_instances)) {
        const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
        const unit_definition *definition = (const unit_definition *)tag_get('obje', object->definition_index);
        unsigned long instances[2];
        memset(instances, 0, sizeof(instances));
        model_instance_group_calculate_all_possible_instances(definition->model.index, group_index, instances);
        for (long i = 0; i < 2; ++i)
            instances[i] = ~instances[i];
        for (long i = 0; i < 2; ++i)
            active_instances[i] &= instances[i];
        object_compute_instance_bitfield_visible(object_index);
    }
}

// @address 0x350850 damage_section_response_fire
extern "C" void damage_section_response_fire(const s_model_damage_info *model_damage_info, long object_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long damage_section_index, long response_index, s_damage_response_data *response_data)
{
    s_damage_response_data child_response;
    object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&model_damage_info->damage_sections, damage_section_index, s_model_damage_section);
    const s_instantaneous_damage_response *instantaneous_response = TAG_BLOCK_GET_ELEMENT(&section->instantaneous_health_responses, response_index, s_instantaneous_damage_response);
    if (!damage_response_is_predicted() && object->gamestate_index != NONE) {
        simulation_action_damage_section_response(object_index, damage_section_index, response_index, _damage_section_response_fire);
        simulation_action_object_update(object_index, FLAG(_simulation_object_update_region_state_bit));
        simulation_action_object_update(object_index, FLAG(_simulation_object_update_constraints_bit));
    }
    for (long index = 0; index < 2; ++index) {
        const s_region_transition *state = index ? &instantaneous_response->region_states[1] : &instantaneous_response->region_states[0];
        if (state->runtime_region_index != NONE && state->new_state != NONE) {
            if (!response_data->suppress_damage_effects)
                object_set_at_rest(object_index, false);
            object_set_model_state(object_index, state->runtime_region_index, state->new_state, false);
            if ((FLAG(object->object_type) & _object_mask_unit) && state->new_state >= _model_state_major_damage) {
                const unit_definition *definition = (const unit_definition *)tag_get('unit', object->definition_index);
                unit_passenger_iterator iterator;
                damage_transfer_iterator_new(object_index, &iterator);
                while (unit_passenger_iterator_next(&iterator)) {
                    if (iterator.passenger_seat_index != NONE) {
                        const unit_seat *seat = &((unit_seat *)definition->seats.address)[iterator.passenger_seat_index];
                        if ((bool)((seat->flags >> _unit_seat_is_invisible_under_major_damage_bit) & 1) && seat->invisible_seat_runtime_region_index == state->runtime_region_index)
                            object_set_hidden(iterator.passenger_unit_index, false);
                    }
                }
            }
        }
    }
    if (instantaneous_response->destroy_instance_group_index != NONE)
        damage_response_destroy_instance_group(object_index, instantaneous_response->destroy_instance_group_index);
    if (instantaneous_response->transition_effect_generic.index != NONE) {
        const bool effect_flag = (bool)(((unsigned long)instantaneous_response->response_flags >> _damage_response_skip_sounds_on_generic_effect_bit) & 1);
        const bool detached = (bool)(((unsigned long)instantaneous_response->response_flags >> _damage_response_force_unattached_effects_bit) & 1);
        damage_spawn_effect_from_marker_name(
            instantaneous_response->transition_effect_generic.index, object_index, damage_owner, instantaneous_response->transition_effect_marker_name, detached, effect_flag);
    }
    if (instantaneous_response->transition_effect_specific.index != NONE)
        damage_spawn_effect_from_marker_name(instantaneous_response->transition_effect_specific.index, object_index, damage_owner,
            instantaneous_response->transition_effect_marker_name, (bool)(((unsigned long)instantaneous_response->response_flags >> _damage_response_force_unattached_effects_bit) & 1), false);
    if (!damage_response_is_predicted() && instantaneous_response->transition_damage_effect.index != NONE)
        damage_spawn_damage_effect_from_marker_name(instantaneous_response->transition_damage_effect.index, object_index, damage_owner,
            instantaneous_response->transition_damage_effect_marker_name, (unsigned char)(model_damage_info->response_damage_reporting_type << 2));
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_inhibits_melee_attack_bit)) object->inhibited_flags |= FLAG(_object_melee_attack_inhibited_bit);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_inhibits_ranged_attack_bit)) object->inhibited_flags |= FLAG(_object_ranged_attack_inhibited_bit);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_inhibits_walking_bit)) object->inhibited_flags |= FLAG(_object_walking_inhibited_bit);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_forces_drop_weapon_bit)) object->inhibited_flags |= FLAG(_object_hold_weapon_inhibited_bit);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_triggers_special_death_bit)) response_data->being_damaged_flags |= FLAG(_object_being_damaged_special_death_bit);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_destroys_weapon_primary_trigger_bit) || TEST_BIT(instantaneous_response->response_flags, _damage_response_destroys_weapon_secondary_trigger_bit)) {
        long barrel = !TEST_BIT(instantaneous_response->response_flags, _damage_response_destroys_weapon_primary_trigger_bit);
        const unsigned long object_type = (unsigned char)((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type;
        if (FLAG(object_type) & _object_mask_unit) {
            long weapon_index = damage_response_get_weapon(object_index);
            if (weapon_index != NONE)
                weapon_destroy_barrel(weapon_index, barrel);
        } else if (TEST_BIT(FLAG(object_type), _object_type_weapon)) {
            weapon_destroy_barrel(object_index, barrel);
        }
    }
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_damages_weapon_primary_trigger_bit) || TEST_BIT(instantaneous_response->response_flags, _damage_response_damages_weapon_secondary_trigger_bit)) {
        long barrel = !TEST_BIT(instantaneous_response->response_flags, _damage_response_damages_weapon_primary_trigger_bit);
        if (FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type) & _object_mask_unit) {
            long weapon_index = damage_response_get_weapon(object_index);
            if (weapon_index != NONE)
                weapon_damage_barrel(weapon_index, barrel);
        } else if (TEST_BIT(FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type), _object_type_weapon)) {
            weapon_damage_barrel(object_index, barrel);
        }
    }
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_causes_detonation_bit) || (TEST_BIT(instantaneous_response->response_flags, _damage_response_causes_campaign_detonation_bit) && game_globals->options.game_mode == _game_mode_campaign)) {
        if (FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type) & _object_mask_item)
            item_detonate(object_index);
        else if (TEST_BIT(FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type), _object_type_projectile))
            projectile_detonate(object_index, NONE, false, 0.0f);
    }
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_forces_object_to_die_bit)) {
        if (!damage_response_is_predicted() && (!TEST_BIT(section->flags, _damage_section_cannot_die_with_riders_bit) || !object_is_vehicle_occupied_by_object_or_player(object_index, false, false, NONE, 0, 0)))
            object_deplete_body_internal(object_index, 0, damage_owner, (s_damage_response_data *)response_data, true, damage_reporting_info);
    } else if (TEST_BIT(instantaneous_response->response_flags, _damage_response_forces_object_to_die_no_player_solo_bit)) {
        if (!game_uses_predicted_simulation() && (game_globals->options.game_mode != _game_mode_campaign || !object_is_vehicle_occupied_by_object_or_player(object_index, true, false, NONE, 0, 0)))
            object_deplete_body_internal(object_index, 0, damage_owner, (s_damage_response_data *)response_data, true, damage_reporting_info);
    }
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_destroys_object_bit)) {
        if (damage_response_is_predicted())
            object_set_hidden(object_index, true);
        else
            response_data->being_damaged_flags |= FLAG(_object_being_damaged_body_destroyed_bit);
    }
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_variant_objects_die_bit)) {
        for (long child_index = object->first_child_object_index; child_index != NONE;) {
            object_datum *child = (object_datum *)OBJECT_GET(child_index, s_damage_object_datum, ~0UL);
            if ((bool)((child->flags >> _object_created_with_parent_bit) & 1)) {
                memset(&child_response, 0, sizeof(child_response));
                object_deplete_body_internal(child_index, 0, damage_owner, (s_damage_response_data *)&child_response, true, damage_reporting_info);
            }
            child_index = child->next_object_index;
        }
    }
    if (instantaneous_response->constraint_name_or_group_name != 0 && instantaneous_response->constraint_name_or_group_name != NONE) {
        const s_tag_block &constraints = model_damage_info->damage_constraint_infos;
        long constraint_index = NONE;
        for (long i = 0; i < constraints.count; ++i) {
            const s_damage_constraint_info *constraint = TAG_BLOCK_GET_ELEMENT(&constraints, i, s_damage_constraint_info);
            if (constraint->constraint_name == instantaneous_response->constraint_name_or_group_name) {
                constraint_index = i;
                break;
            }
        }
        if (constraint_index != NONE) {
            switch (instantaneous_response->constraint_damage_type) {
            case _damage_response_constraint_damage_type_none: break;
            case _damage_response_constraint_damage_type_destroy_one: case _damage_response_constraint_damage_type_destroy_all: response_data->destroyed_constraints |= FLAG(constraint_index); break;
            case _damage_response_constraint_damage_type_loosen_one: case _damage_response_constraint_damage_type_loosen_all: response_data->loosened_constraints |= FLAG(constraint_index); break;
            // match: 0x350850: unreachable hint omits dead branch check
            default: __assume(0);
            }
        } else {
            switch (instantaneous_response->constraint_damage_type) {
            case _damage_response_constraint_damage_type_none: break;
            case _damage_response_constraint_damage_type_destroy_all:
            damage_section_damage_all_constraints(model_damage_info, (const s_instantaneous_damage_response *)instantaneous_response,
                object->destroyed_constraints, &response_data->destroyed_constraints);
            break;
            case _damage_response_constraint_damage_type_loosen_all:
            damage_section_damage_all_constraints(model_damage_info, (const s_instantaneous_damage_response *)instantaneous_response,
                object->loosened_constraints, &response_data->loosened_constraints);
            break;
            case _damage_response_constraint_damage_type_destroy_one:
            damage_section_damage_one_constraint(model_damage_info, (const s_instantaneous_damage_response *)instantaneous_response,
                object->destroyed_constraints, &response_data->destroyed_constraints);
            break;
            case _damage_response_constraint_damage_type_loosen_one:
            damage_section_damage_one_constraint(model_damage_info, (const s_instantaneous_damage_response *)instantaneous_response,
                object->loosened_constraints, &response_data->loosened_constraints);
            break;
            // match: 0x350850: unreachable hint omits dead branch check
            default: __assume(0);
            }
        }
    }
    if (instantaneous_response->ejecting_seat_name != 0 && instantaneous_response->ejecting_seat_name != NONE && (FLAG(object->object_type) & _object_mask_unit)) {
        const unit_definition *definition = (const unit_definition *)tag_get('unit', object->definition_index);
        long seat_index;
        for (seat_index = 0; seat_index < definition->seats.s_tag_block::count; ++seat_index) {
            const unit_seat *seat = &((unit_seat *)definition->seats.address)[seat_index];
            if (seat->label == instantaneous_response->ejecting_seat_name)
                break;
        }
        if (seat_index != definition->seats.s_tag_block::count) {
            unit_passenger_iterator iterator;
            damage_transfer_iterator_new(object_index, &iterator);
            while (unit_passenger_iterator_next(&iterator)) {
                if (iterator.passenger_seat_index == seat_index) {
                    action_request request;
                    memset(&request, 0, sizeof(request));
                    memset(&request, 0, sizeof(request));
                    request.type = _action_vehicle_exit_immediate;
                    action_submit(iterator.passenger_unit_index, &request);
                }
            }
        }
    }
    if (instantaneous_response->destroyed_child_object_marker_name != NONE && instantaneous_response->destroyed_child_object_marker_name != 0)
        destroy_child_objects_from_marker_name(object_index, instantaneous_response->destroyed_child_object_marker_name);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_causes_giants_to_buckle)
        && TEST_BIT(FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type), _object_type_giant))
        giant_set_buckle_desire(object_index, true);
    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_causes_giants_to_die)
        && TEST_BIT(FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(object_index)].object_type), _object_type_giant)) {
        giant_datum *giant = (giant_datum *)OBJECT_GET(object_index, s_damage_object_datum, FLAG(_object_type_giant));
        damage_response_set_flag(&giant->flags, k_giant_waiting_to_buckle, true);
        damage_response_set_flag(&giant->flags, k_giant_buckle_crouch_bit, false);
        damage_response_set_flag(&giant->flags, k_giant_buckle_death_bit, true);
    }
}

// @address 0x351500 damage_section_respond_to_damage
extern "C" void damage_section_respond_to_damage(const s_model_damage_info *damage_info, long object_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long damage_section_index, float section_relative_damage, long custom_response_label, s_damage_response_data *damage_response_data)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, damage_section_index, s_model_damage_section);
    bool section_depleted = false;
    long section_count = (unsigned long)(short)object->damage_sections.size / sizeof(object_damage_section);
    object_damage_section *states = (object_damage_section *)((char *)object + object->damage_sections.offset);
    if (VALID_INDEX(damage_section_index, section_count)) {
        object_damage_section *state = &states[damage_section_index];
        const float minimum_interval = 1.0f / 255.0f;
        float previous_threshold = 1.0f;
        float next_threshold = 0.0f;
        long index;
        for (index = 0; index < section->instantaneous_health_responses.count; ++index) {
            const s_instantaneous_damage_response *instantaneous_response = TAG_BLOCK_GET_ELEMENT(
                    &section->instantaneous_health_responses, index, s_instantaneous_damage_response);
            if (!(state->response_flags & FLAG(index))) {
                next_threshold = instantaneous_response->damage_threshold;
                break;
            } else {
                previous_threshold = instantaneous_response->damage_threshold;
            }
        }
        section_depleted = next_threshold == 0.0f;
        float interval = MAX(previous_threshold - next_threshold, minimum_interval);
        float scaled_damage = section_relative_damage / interval;
        if (scaled_damage > 0.0f) {
            long new_damage = (long)((float)state->current_damage + 255.0f * scaled_damage);
            state->current_damage = (unsigned char)PIN(new_damage, 0, 255);
            state->damage_section_recharge_ticks = (short)damage_seconds_to_ticks_round(section->stun_time, 0.5f);
        }
        if (state->current_damage == 255 && TEST_BIT(section->flags, _damage_section_cannot_die_with_riders_bit) && object_is_vehicle_occupied_by_object_or_player(object_index, false, false, NONE, 0, 0))
            state->current_damage = 254;
        if (state->current_damage == 255) {
            bool found_threshold = false;
            float response_threshold = 0.0f;
            unsigned long responses_to_fire = 0;
            state->current_damage = 0;
            for (index = 0; index < section->instantaneous_health_responses.count; ++index) {
                long response_bit = FLAG(index);
                if (state->response_flags & response_bit)
                    continue;
                const s_instantaneous_damage_response *instantaneous_response = TAG_BLOCK_GET_ELEMENT(
                    &section->instantaneous_health_responses, index, s_instantaneous_damage_response);
                bool fire_response = false;
                bool skip_response = false;
                if (!found_threshold) {
                    found_threshold = true;
                    response_threshold = instantaneous_response->damage_threshold;
                    fire_response = true;
                } else if (instantaneous_response->damage_threshold == response_threshold) {
                    fire_response = true;
                } else {
                    break;
                }
                if (section_depleted && TEST_BIT(section->flags, _damage_section_cannot_die_with_riders_bit) && object_is_vehicle_occupied_by_object_or_player(object_index, false, false, NONE, 0, 0))
                    fire_response = false;
                if (!damage_section_response_is_valid(damage_info, object_index, damage_owner, damage_section_index, index)) {
                    fire_response = false;
                    skip_response = true;
                }
                if (section_relative_damage > instantaneous_response->total_damage_threshold) {
                    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_fire_only_under_threshold_bit)) {
                        fire_response = false;
                        skip_response = true;
                    }
                } else if (!TEST_BIT(instantaneous_response->response_flags, _damage_response_fire_only_under_threshold_bit)) {
                    fire_response = false;
                    skip_response = true;
                }
                if (TEST_BIT(damage_response_data->being_damaged_flags, _object_being_damaged_special_death_bit)) {
                    if (TEST_BIT(instantaneous_response->response_flags, _damage_response_fires_on_non_special_death_bit)) {
                        fire_response = false;
                        skip_response = true;
                    }
                } else if (TEST_BIT(instantaneous_response->response_flags, _damage_response_fires_on_special_death_bit)) {
                    fire_response = false;
                    skip_response = true;
                }
                switch (instantaneous_response->custom_response_behavior) {
                case _damage_response_custom_response_behavior_plays_on_match:
                    if (custom_response_label != instantaneous_response->custom_response_label) {
                        fire_response = false;
                        skip_response = true;
                    }
                    break;
                case _damage_response_custom_response_behavior_plays_on_no_match:
                    if (custom_response_label == instantaneous_response->custom_response_label) {
                        fire_response = false;
                        skip_response = true;
                    }
                    break;
                case _damage_response_custom_response_behavior_plays_on_match_or_empty_string:
                    if (custom_response_label != instantaneous_response->custom_response_label && custom_response_label != 0) {
                        fire_response = false;
                        skip_response = true;
                    }
                    break;
                }
                if (instantaneous_response->skip_fraction != 0.0f) {
                    float random_fraction = (float)(random_seed_next(TLS_RANDOM_SEED) >> 16) * 1.5259022e-5f;
                    if (random_fraction < instantaneous_response->skip_fraction) {
                        fire_response = false;
                        skip_response = true;
                    }
                }
                if (fire_response) {
                    if (instantaneous_response->response_delay_seconds > 0.0f) {
                        if (state->delayed_response & 0xfff) {
                            long delayed_index = state->delayed_response >> 12;
                            if (delayed_index != index && !(state->response_flags & FLAG(delayed_index)))
                                damage_section_response_fire(
                                    damage_info, object_index, damage_owner, state->timed_response_damage_info, damage_section_index, delayed_index, damage_response_data);
                        }
                        state->timed_response_damage_info = damage_reporting_info;
                        state->delayed_response = (state->delayed_response & 0xfff) | (index << 12);
                        object_wake(object_index);
                        if (!(state->delayed_response & 0xfff)) {
                            long ticks = damage_seconds_to_ticks_round(instantaneous_response->response_delay_seconds, 0.5f);
                            state->delayed_response = (ticks & 0xfff) | (state->delayed_response & 0xf000);
                            if (instantaneous_response->response_delay_effect.index != NONE) {
                                damage_spawn_effect_from_marker_name(instantaneous_response->response_delay_effect.index, object_index, damage_owner,
                                    instantaneous_response->response_delay_effect_effect_marker_name, TEST_BIT(instantaneous_response->response_flags, _damage_response_force_unattached_effects_bit), false);
                                simulation_action_damage_section_response(object_index, damage_section_index, index, _damage_section_response_effect_only);
                            }
                        }
                    } else {
                        state->response_flags |= response_bit;
                        responses_to_fire |= response_bit;
                    }
                } else if (skip_response) {
                    state->response_flags |= response_bit;
                    if ((state->delayed_response & 0xfff) && (state->delayed_response >> 12) == index &&
                        !TEST_BIT(instantaneous_response->response_flags, _damage_response_forces_object_to_die_bit) && !TEST_BIT(instantaneous_response->response_flags, _damage_response_forces_object_to_die_no_player_solo_bit))
                        state->delayed_response = 0;
                }
            }
            for (index = 0; index < section->instantaneous_health_responses.count; ++index) {
                if (TEST_BIT(responses_to_fire, index)) {
                    damage_section_response_fire(damage_info, object_index, damage_owner, damage_reporting_info, damage_section_index, index, damage_response_data);
                }
            }
        }
    }
}

// @address 0x351b20 ?damage_section_deplete@@YAXPBUs_model_damage_info@@JPBUs_damage_owner@@EJPAUs_damage_response_data@@@Z
void damage_section_deplete(const s_model_damage_info *model_damage_info, long object_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long damage_section_index, s_damage_response_data *response_data)
{
    const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&model_damage_info->damage_sections, damage_section_index, s_model_damage_section);
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    object_damage_section *state = &((object_damage_section *)((char *)object + object->damage_sections.offset))[damage_section_index];
    for (long index = 0; index < section->instantaneous_health_responses.count; ++index) {
        long response_bit = 1 << index;
        if (state->response_flags & response_bit)
            continue;
        const s_instantaneous_damage_response *instantaneous_response = TAG_BLOCK_GET_ELEMENT(
                    &section->instantaneous_health_responses, index, s_instantaneous_damage_response);
        if (instantaneous_response->damage_threshold != 0.0f)
            continue;
        bool matches_condition = true;
        switch (instantaneous_response->custom_response_behavior) {
        case _damage_response_custom_response_behavior_plays_on_match: matches_condition = 0 == instantaneous_response->custom_response_label; break;
        case _damage_response_custom_response_behavior_plays_on_no_match: matches_condition = 0 != instantaneous_response->custom_response_label; break;
        case _damage_response_custom_response_behavior_plays_on_match_or_empty_string: matches_condition = true; break;
        default: break;
        }
        if (!matches_condition)
            continue;
        if (instantaneous_response->skip_fraction != 0.0f) {
            float random_fraction = (float)(random_seed_next(TLS_RANDOM_SEED) >> 16) * 1.5259022e-5f;
            if (random_fraction < instantaneous_response->skip_fraction)
                continue;
        }
        float vitality = instantaneous_response->total_damage_threshold;
        if (!(vitality >= 1.0f) && (instantaneous_response->response_flags & (1 << _damage_response_fire_only_under_threshold_bit)))
            continue;
        if (!(vitality <= 1.0f) && !(instantaneous_response->response_flags & (1 << _damage_response_fire_only_under_threshold_bit)))
            continue;
        if ((response_data->being_damaged_flags & (1 << _object_being_damaged_special_death_bit)) && (instantaneous_response->response_flags & (1 << _damage_response_fires_on_non_special_death_bit)))
            continue;
        if (!(response_data->being_damaged_flags & (1 << _object_being_damaged_special_death_bit)) && (instantaneous_response->response_flags & (1 << _damage_response_fires_on_special_death_bit))) {
            continue;
        }
        if (!(instantaneous_response->response_delay_seconds <= 0.0f) && !(response_data->being_damaged_flags & (1 << _object_being_damaged_skip_delayed_effects))) {
            if (state->delayed_response & 0xfff) {
                long delayed_index = state->delayed_response >> 12;
                if (delayed_index != index && !(state->response_flags & (1 << delayed_index))) {
                    state->response_flags |= response_bit;
                    damage_section_response_fire(model_damage_info, object_index, damage_owner, state->timed_response_damage_info, damage_section_index, delayed_index, response_data);
                }
            }
            state->timed_response_damage_info = (unsigned char)damage_reporting_info;
            state->delayed_response = (state->delayed_response & 0xfff) | (index << 12);
            object_wake(object_index);
            if (!(state->delayed_response & 0xfff)) {
                long ticks = (long)((float)game_time_globals->tick_rate * instantaneous_response->response_delay_seconds + 0.5f);
                state->delayed_response = (ticks & 0xfff) | (state->delayed_response & 0xf000);
                if (instantaneous_response->response_delay_effect.index != -1) {
                    damage_spawn_effect_from_marker_name(instantaneous_response->response_delay_effect.index, object_index, damage_owner,
                        instantaneous_response->response_delay_effect_effect_marker_name, (((unsigned long)instantaneous_response->response_flags >> _damage_response_force_unattached_effects_bit) & 1) != 0,
                        false);
                    simulation_action_damage_section_response(object_index, damage_section_index, index, _damage_section_response_effect_only);
                }
            }
        } else {
            state->response_flags |= response_bit;
            damage_section_response_fire(model_damage_info, object_index, damage_owner, damage_reporting_info, damage_section_index, index, response_data);
        }
    }
    state->current_damage = 255;
}

static const float damage_shield_max_resistance = 1000.0f; // @rdata 0x82033cec
static const float damage_shield_quarter = 0.25f; // @rdata 0x820341bc
// @address 0x34f588 ?object_damage_shield@@YAXJPBUdamage_definition@@PBUs_damage_data@@PAUs_damage_response_data@@@Z
void object_damage_shield(long object_index, const damage_definition *damage_definition_param, const s_damage_data *damage_data,
    s_damage_response_data *damage_response_data)
{
    const struct damage_definition *damage_definition = damage_definition_param;
    float body_damage = damage_response_data->available_damage;
    s_damage_object_datum *object = (s_damage_object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    float clamped;
    float shield;
    float clamped_shield;
    unsigned long obj_flags;
    float max_shield;
    s_global_material_definition *material_definition;
    float factor;
    float high;
    float scaled = 0.0f;
    float inv_high;
    float transferred;
    float post;
    if (body_damage > 0.0f)
        clamped = body_damage;
    else
        clamped = 0.0f;
    shield = object->shield_vitality;
    if (shield > 0.0f)
        clamped_shield = shield;
    else
        clamped_shield = 0.0f;
    object->shield_vitality = clamped_shield;
    if (clamped_shield == 0.0f)
        clamped = 0.0f;
    obj_flags = object->damage_flags;
    if ((unsigned char)((obj_flags >> _object_shield_over_charging_bit) & 1)) {
        body_damage = 0.0f;
    } else if (!(unsigned char)((obj_flags >> _object_cannot_take_damage_bit) & 1)) {
        max_shield = object_get_maximum_shield_vitality(object_index, damage_definition->category == _damage_category_falling);
        c_global_material_type material = unit_override_damage_info_material_type(
            object_index, ((const s_model_damage_info *)damage_response_data->damage_info)->runtime_global_shield_material_type);
        material_definition = damage_global_get_material(material.m_index);
        factor = 1.0f;
        if (game_is_multiplayer() && object->object_type == _object_type_biped) {
            long player_index = OBJECT_GET(object_index, s_damage_object_datum, _object_mask_unit)->unit.player_index;
            if (player_index != -1) {
                const player_datum *player = (const player_datum *)datum_try_and_get(player_data, player_index);
                float resist;
                if (player != 0)
                    resist = player->player_traits.m_shield_vitality.get_damage_resistance_percentage();
                else
                    resist = 0.0f;
                if (!(damage_definition->flags & FLAG(_damage_ignores_damage_resistance_bit)) && !(resist <= k_damage_cone_epsilon)) {
                    if (!(resist < damage_shield_max_resistance))
                        factor = 0.0f;
                    else
                        factor = 1.0f / resist;
                }
            }
        }
        if (clamped_shield > max_shield)
            high = clamped_shield;
        else
            high = max_shield;
        if (high > 0.0f)
            inv_high = 1.0f / high;
        else
            inv_high = 0.0f;
        if (damage_data->area_of_effect_emp == 0)
            body_damage = body_damage - clamped;
        if (!(clamped <= 0.0f) && material_definition != 0) {
            long material_armor_b = material_definition->specific_armor;
            factor = damage_armor_table_lookup(damage_definition->general_damage, damage_definition->specific_damage,
                material_definition->general_armor, material_armor_b) * factor;
        }
        scaled = factor * clamped;
        transferred = inv_high * scaled;
        damage_response_data->shield_damage = transferred;
        post = object->shield_vitality;
        object->shield_vitality = post - transferred;
        if (game_is_multiplayer() != 0) {
        {
            long owner_index = damage_data->damage_owner.damage_owner_player_index;
            const void *ally_player;
            const player_datum *ally;
            long ally_object;
            s_damage_object_datum *ally_datum;
            long ally_player_index;
            const void *damaged_player;
            float transfer;
            float ally_max;
            if (owner_index != -1) {
            ally_player = datum_try_and_get(player_data, owner_index);
            if (ally_player != 0) {
            ally = (const player_datum *)ally_player;
            ally_object = ally->unit_index;
            if (ally_object != -1 && ally_object != object_index) {
            ally_datum = (s_damage_object_datum *)OBJECT_GET(ally_object, s_damage_object_datum, ~0u);
            if (object_header_get(object_index)->object_type == _object_type_biped && object->unit.player_index != -1) {
                ally_player_index = object->unit.player_index;
                damaged_player = datum_try_and_get(player_data, ally_player_index);
            } else
                damaged_player = 0;
            switch ((long)ally->player_traits.m_shield_vitality.m_vampirism_percentage_setting - 1) {
            case 0:
                transfer = 0.0f;
                break;
            case 1:
                transfer = 0.1f;
                break;
            case 2:
                transfer = damage_shield_quarter;
                break;
            case 3:
                transfer = 0.5f;
                break;
            case 4:
                transfer = 1.0f;
                break;
            default:
                transfer = 0.0f;
                break;
            }
            ally_max = ally->player_traits.m_shield_vitality.get_maximum_shield_vitality();
            if (damaged_player != 0) {
            if ((unsigned char)game_engine_has_teams() == 0 ||
                (unsigned char)game_engine_team_is_enemy((e_game_team)ally->configuration.host.team_index,
                    (e_game_team)((const player_datum *)damaged_player)->configuration.host.team_index) != 0) {
            {
                float scaled_transfer = transfer;
                float ally_shield = ally_datum->shield_vitality;
                if (ally_shield < ally_max && !(transfer <= k_damage_cone_epsilon)) {
                    float updated_shield = object->shield_vitality;
                    float selected = (updated_shield < 0.0f) ? post : transferred;
                    scaled_transfer *= selected;
                    float new_ally = (ally_shield + scaled_transfer > ally_max) ? ally_max : ally_shield + scaled_transfer;
                    ally_datum->shield_vitality = new_ally;
                    simulation_action_object_update(ally->unit_index, FLAG(_simulation_object_update_shield_vitality_bit));
                }
            }
            }
            }
            }
            }
            }
        }
        }
        {
            float tail_shield = object->shield_vitality;
            if (!(tail_shield > 0.0f)) {
                if (!(tail_shield >= 0.0f)) {
                    float negative_shield = -tail_shield;
                    float back = negative_shield * max_shield;
                    if (!(back <= 0.0f) && !(factor <= k_damage_cone_epsilon)) {
                        float inverse_factor = 1.0f / factor;
                        body_damage = inverse_factor * back + body_damage;
                    }
                    object->shield_vitality = 0.0f;
                }
                if (!(unsigned char)((object->damage_flags >> _object_shield_depleted_bit) & 1))
                    object_deplete_shield_internal(object_index, &damage_data->damage_owner, damage_response_data);
            }
        }
        if (!(unsigned char)((object->damage_flags >> _object_passed_shield_damage_threshold_bit) & 1)) {
            const s_model_damage_info *def = (const s_model_damage_info *)damage_response_data->damage_info;
            if (!(def->shield_damaged_effect_threshold <= object->shield_vitality) && damage_response_data->suppress_damage_effects == 0) {
                c_tag_index tag_storage;
                c_tag_index *tag = new (&tag_storage) c_tag_index(def->shield_damaged_effect.index);
                effect_new_from_object(*tag, &damage_data->damage_owner, 0, object_index, 0.0f, 0.0f, (const real_rgb_color *)0, (const effect_vector_field *)0, _effect_deterministic);
                object->damage_flags = object->damage_flags | FLAG(_object_passed_shield_damage_threshold_bit);
            }
        }
        {
            const s_model_damage_info *def = (const s_model_damage_info *)damage_response_data->damage_info;
            if (def->minimum_shield_stun_damage < scaled
                || (object->shield_vitality == 0.0f && !(body_damage <= k_damage_cone_epsilon))
                || (damage_definition->side_effect == _damage_side_effect_emp && damage_data->area_of_effect_emp != 0)) {
            {
                float fv12 = def->shield_stun_time;
                if (((1 << (long)object->object_type) & _object_mask_unit) != 0) {
                    long actor_index = ((const unit_datum *)object)->unit.actor_index;
                    if (actor_index != -1) {
                        character_vitality_properties *vit = character_definition_vitality_properties_get(
                            datum_get<actor_datum>(actor_data, actor_index)->character_index);
                        if (vit != 0)
                            fv12 = vit->shield_stun_time;
                    }
                    {
                        long player_index = object->unit.player_index;
                        if (player_index != -1) {
                            const player_datum *player = (const player_datum *)datum_try_and_get(player_data, player_index);
                            if (player != 0) {
                                float rate = player->player_traits.m_shield_vitality.get_shield_recharge_rate_percentage();
                                if (!(rate <= 0.0f))
                                    fv12 = fv12 / rate;
                            }
                        }
                    }
                }
                if (object->shield_stun_ticks_unsigned != 0x7fff)
                    object->shield_stun_ticks_unsigned = (long)(game_time_globals->tick_rate * fv12 + 0.5f);
            }
            }
        }
    }
    simulation_action_object_update(object_index, FLAG(_simulation_object_update_shield_vitality_bit));
    damage_response_data->available_damage = body_damage;
}

// @address 0x34fb50 ?object_compute_damage_aftermath@@YAXJPBUs_damage_data@@PBUs_damage_response_data@@PAUs_damage_aftermath_result_data@@@Z
void object_compute_damage_aftermath(long object_index, const s_damage_data *damage_data, const s_damage_response_data *response_data,
    // match: 0x34fb50: pointer __restrict qualifier prevents alias reload
    s_damage_aftermath_result_data *__restrict result_data)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    result_data->flags = 0;
    result_data->damage_definition_index = damage_data->definition_index;
    result_data->body_damage = response_data->body_damage;
    result_data->shield_damage = response_data->shield_damage;
    result_data->epicenter = damage_data->epicenter;
    result_data->damage_owner = damage_data->damage_owner;
    result_data->scale = damage_data->scale * damage_data->multiplier;
    result_data->shake_scale = damage_data->shake_scale;
    result_data->body_part = response_data->body_part;
    result_data->node_index = (unsigned short)response_data->node_index;
    result_data->area_of_effect_distance = damage_data->area_of_effect_distance;
    result_data->ping_type = _unit_ping_none;
    result_data->special_death_type = response_data->special_death_type;
    float zero = 0.0f;
    if (result_data->body_damage == zero && result_data->shield_damage == zero && response_data->section_damage > zero)
        result_data->body_damage = response_data->section_damage;
    unsigned long damage_flags = damage_data->flags;
    unsigned long direct_damage = damage_flags & FLAG(_damage_area_of_effect_bit);
    if (direct_damage != 0 && !TEST_BIT(damage_flags, _damage_collision_bit))
        result_data->direction = damage_data->aoe_force_direction;
    else
        result_data->direction = damage_data->direction;
    result_data->damage_reporting_info = damage_data->damage_reporting_info;
    if (damage_data->area_of_effect_emp ||
        (damage_data->definition_index != -1 && ((s_damage_effect_definition *)tag_get(0x6a707421, damage_data->definition_index))->damage.side_effect == _damage_side_effect_emp))
        result_data->flags |= FLAG(_object_damage_aftermath_emp_bit);
    unsigned long response_flags = response_data->being_damaged_flags;
    if (TEST_BIT(response_flags, _object_being_damaged_body_depleted_bit)) result_data->flags |= FLAG(_object_damage_aftermath_body_depleted_bit);
    if (TEST_BIT(response_flags, _object_being_damaged_body_destroyed_bit)) result_data->flags |= FLAG(_object_damage_aftermath_object_destroyed_bit);
    if (TEST_BIT(response_flags, _object_being_damaged_shield_depleted_bit)) result_data->flags |= FLAG(_object_damage_aftermath_shield_depleted_bit);
    if (TEST_BIT(damage_flags, _damage_no_statistics_bit)) result_data->flags |= FLAG(_object_damage_aftermath_no_statistics_bit);
    if (direct_damage != 0) result_data->flags |= FLAG(_object_damage_aftermath_area_of_effect_bit);
    if (TEST_BIT(response_flags, _object_being_damaged_by_friendly_bit)) result_data->flags |= FLAG(_object_damage_aftermath_damaged_by_friendly_bit);
    if (TEST_BIT(damage_flags, _damage_silent_bit)) result_data->flags |= FLAG(_object_damage_aftermath_silent_bit);
    if (TEST_BIT(response_flags, _object_being_damaged_killed_instantly_bit)) result_data->flags |= FLAG(_object_damage_aftermath_killed_instantly_bit);
    if (TEST_BIT(damage_flags, _damage_outside_aoe_damage_range_bit)) result_data->flags |= FLAG(_object_damage_aftermath_outside_aoe_damage_range_bit);
    if (TEST_BIT(response_flags, _object_being_damaged_primary_recipient_bit)) result_data->flags |= FLAG(_object_damage_aftermath_primary_recipient_bit);
    if (response_data->total_damage > zero) result_data->flags |= FLAG(_object_damage_aftermath_any_damage_dealt_bit);
    if ((FLAG(object->object_type) & _object_mask_unit) != 0)
        unit_damage_aftermath_compute(object_index, response_flags, damage_data, result_data);
    else if ((FLAG(object->object_type) & _object_mask_creature) != 0)
        creature_damage_aftermath_compute(object_index, response_flags, damage_data, result_data);
}


// @address 0x34d668 ?area_effect_damage_test_obstruction@@YA_NJPBTreal_point3d@@PBUs_damage_data@@@Z
bool area_effect_damage_test_obstruction(long object_index, const real_point3d *closest_point, const s_damage_data *damage_data)
{
    const s_damage_effect_definition *effect = (const s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    const s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0u);
    const unit_definition *definition = (const unit_definition *)tag_get('obje', object->definition_index);
    bool obstructed = true;

    if ((FLAG(object->object_type) & _object_mask_unit) != 0 && !(unsigned char)((object->damage_flags >> _object_dead_bit) & 1) &&
        effect->damage.area_of_effect_core_radius > 0.0001f && damage_data->optional_batchifier == 0)
    {
        real_vector3d direction;
        real_vector3d perpendicular;
        real_vector3d cross;
        vector_from_points3d(&damage_data->origin, closest_point, &direction);
        normalize3d(perpendicular3d(&direction, &perpendicular));
        normalize3d(cross_product3d(&direction, &perpendicular, &cross));

        for (long test_index = 0; test_index < 4; test_index++)
        {
            collision_result collision;
            real_vector3d vector;
            switch (test_index)
            {
            case 0:
                scale_vector3d(&perpendicular, effect->damage.area_of_effect_core_radius, &vector);
                break;
            case 1:
                scale_vector3d(&perpendicular, -effect->damage.area_of_effect_core_radius, &vector);
                break;
            case 2:
                scale_vector3d(&cross, effect->damage.area_of_effect_core_radius, &vector);
                break;
            case 3:
                scale_vector3d(&cross, -effect->damage.area_of_effect_core_radius, &vector);
                break;
            }

            collision_test_vector(_collision_test_for_damage_obstruction_flags, false, &damage_data->origin, &vector, object_get_ultimate_parent(object_index),
                damage_data->damage_creating_object_index, NONE, &collision);
            real_point3d test_point = collision.point;
            obstructed = collision_test_line(_collision_test_for_damage_obstruction_flags, &test_point, closest_point, object_get_ultimate_parent(object_index),
                damage_data->damage_creating_object_index, &collision);
            if (!obstructed)
            {
                long child_index = OBJECT_GET(object_index, s_damage_object_datum, ~0u)->first_child_object_index;
                while (child_index != -1)
                {
                    const s_object_header *header = object_header_get(child_index);
                    const s_damage_object_datum *child = (const s_damage_object_datum *)header->datum;
                    if (TEST_BIT(FLAG(header->object_type), _object_type_equipment) &&
                        TEST_BIT(((const equipment_definition *)tag_get('eqip', child->definition_index))->flags, _equipment_protects_parent_object_from_aoe_damage_bit))
                    {
                        real_vector3d test_vector;
                        vector_from_points3d(&test_point, closest_point, &test_vector);
                        const s_collision_test_flags *base_flags = &_collision_test_for_damage_obstruction_flags;
                        s_collision_test_flags flags = *base_flags;
                        flags.collision_flags &= ~FLAG(_collision_test_try_to_keep_location_valid_bit);
                        if (object_test_vector(child_index, flags, &test_point, &test_vector, -1, -1, &collision))
                        {
                            obstructed = true;
                            break;
                        }
                    }
                    child_index = child->next_object_index;
                }
            }
            if (!obstructed)
                break;
        }
    }
    else
    {
        if ((unsigned char)((definition->_object_definition::flags >> _object_damage_not_blocked_by_obstructions_bit) & 1))
            return false;

        float radius = g_havok_constants.havok_collision_tolerance * 2.0f;
        collision_result collision;
        real_point3d center;
        object_get_center_of_mass(object_index, &center);
        real_vector3d vector;
        vector_from_points3d(closest_point, &center, &vector);
        real_point3d test_point;
        if (normalize3d(&vector) > radius)
            point_from_line3d(closest_point, &vector, radius, &test_point);
        else
            test_point = *closest_point;
        return collision_test_line(_collision_test_for_damage_flags, &damage_data->origin, &test_point,
            inl_object_get_ultimate_parent(object_index), damage_data->damage_creating_object_index, &collision);
    }
    return obstructed;
}

namespace {
static __forceinline bool damage_unit_seat_allows_assassination(long unit_index)
{
    bool result = false;
    if (TEST_BIT(FLAG(object_header_get(unit_index)->object_type), _object_type_biped))
    {
        unit_seat *seat = unit_get_current_seat(unit_index);
        result = !seat || (bool)((seat->flags >> _unit_seat_rider_can_be_melee_instant_killed_bit) & 1);
    }
    return result;
}
static __forceinline const s_model_damage_info *find_object_damage_info(long object_index)
{
    const s_model_damage_info *result = 0;
    if (object_index != -1) {
        const s_damage_object_datum *object =
            (const s_damage_object_datum *)object_header_get(object_index)->datum;
        const unit_definition *definition =
            (const unit_definition *)tag_get('obje', object->definition_index);
        unsigned long model_index = definition->model.index;
        if (model_index != 0xffffffff) {
            const s_model_definition *model =
                (const s_model_definition *)tag_get('hlmt', model_index);
            if (model->damage_info.count > 0)
                result = (const s_model_damage_info *)model->damage_info.address;
        }
    }
    return result;
}
}

// @address 0x104290
void object_cause_damage(s_damage_data *damage_data, long object_index, short node_index, short region_index, short material_index,
    const real_vector3d *object_normal)
{
    bool difficulty_scaled = false;
    bool parent_takes_body_damage = true;
    bool parent_takes_shield_damage = true;
    s_damage_effect_definition *effect = (s_damage_effect_definition *)tag_get('jpt!', damage_data->definition_index);
    damage_definition *damage = &effect->damage;
    long enemy_passenger_count = 0;
    bool driver_is_enemy = false;
    bool enemy_vehicle = object_is_vehicle_occupied_by_object_or_player(
        object_index, game_is_multiplayer(), false, damage_data->damage_owner.damage_owner_player_index, &driver_is_enemy, &enemy_passenger_count);
    float total_damage = compute_total_damage((s_damage_data *)damage_data, (const s_damage_effect_definition *)effect,
        (const damage_definition *)damage, object_index, &difficulty_scaled);
    float current_damage = total_damage;
    long damaged_object_count = 0;
    long damaged_object_indices[16];
    bool material_updated = false;

    if (TEST_BIT(damage_data->flags, _damage_area_of_effect_bit) || TEST_BIT(damage_data->flags, _damage_kill_instantly_bit) || TEST_BIT(damage_data->flags, _damage_transferred_bit) || TEST_BIT(damage_data->flags, _damage_collision_bit))
    {
        damaged_object_indices[damaged_object_count++] = object_index;
    }
    else if (TEST_BIT(damage_data->flags, _damage_attached_damage_bit))
    {
        const s_model_damage_info *object_damage_info = object_get_damage_info(object_index);
        long parent_index = OBJECT_GET(object_index, s_damage_object_datum, ~0u)->parent;
        if (!object_damage_info && parent_index != NONE)
            damaged_object_indices[damaged_object_count++] = parent_index;
        else
            damaged_object_indices[damaged_object_count++] = object_index;
    }
    else
    {
        for (long index = object_index; index != NONE; index = OBJECT_GET(index, s_damage_object_datum, ~0u)->parent)
            damaged_object_indices[damaged_object_count++] = index;
    }

    const s_model_damage_info *object_damage_info = object_get_damage_info(object_index);
    if (object_damage_info)
    {
        parent_takes_body_damage = !TEST_BIT(object_damage_info->flags, _damage_info_parent_never_takes_body_damage_for_us_bit);
        parent_takes_shield_damage = !TEST_BIT(object_damage_info->flags, _damage_info_parent_never_takes_shield_damage_for_us_bit);
    }

    for (long i = damaged_object_count - 1; i >= 0; i--)
    {
        long damaged_object_index = damaged_object_indices[i];
        s_damage_object_datum *object = OBJECT_GET(damaged_object_index, s_damage_object_datum, ~0u);
        const s_model_damage_info *damage_info = find_object_damage_info(damaged_object_index);
        unit_definition *object_definition = (unit_definition *)tag_get('obje', object->definition_index);
        s_damage_response_data response;
        memset(&response, 0, sizeof(response));
        response.total_damage = total_damage;
        response.available_damage = current_damage;
        response.body_part = NONE;
        if (i == 0)
            response.being_damaged_flags |= FLAG(_object_being_damaged_primary_recipient_bit);

        if (damage_data->shot_id != NONE && damage_data->damage_owner.damage_owner_player_index != NONE &&
            ((1 << object->object_type) & _object_mask_unit) != 0 && object->unit.player_index != NONE)
        {
#if !defined(_XBOX) || defined(__clang__)
            // The port's count of shots fired and landed (port/sdk/online/mp_bots_shots.inl). Reads only.
            // A blast also comes here for players it only shakes, with a multiplier of zero. Those are not hits.
            if (damage_data->multiplier > 0.0f)
            {
                port_bot_shot_landed(damage_data->damage_owner.damage_owner_player_index, object->unit.player_index, damage_data->shot_id);
                damage_data->shot_id = NONE;
            }
#else
            damage_data->shot_id = NONE;
#endif
        }

        if (damage_info && object_definition->model.index != NONE)
        {
            s_model_definition *model = (s_model_definition *)tag_get('hlmt', object_definition->model.index);
            bool ignores_shields = false;
            response.damage_info = (const s_model_damage_info *)damage_info;
            if (VALID_INDEX(node_index, damage_info->runtime_nodes.count))
                response.body_part = TAG_BLOCK_GET_ELEMENT(&damage_info->runtime_nodes, node_index, s_damage_node)->damage_part;

            if (damaged_object_index == object_index && material_index != NONE)
            {
                const s_model_material *material = TAG_BLOCK_GET_ELEMENT(&model->materials, material_index, s_model_material);
                damage_data->global_material_type = material->runtime_material_type;
                response.model_material = material;
            }
            else if (damaged_object_index == object_index && !TEST_BIT(damage_data->flags, _damage_area_of_effect_bit))
            {
                damage_data->global_material_type = damage_info->runtime_global_indirect_material_type;
            }
            else if (TEST_BIT(damage_data->flags, _damage_area_of_effect_bit))
            {
                if (damage_data->secret_melee_material_index != NONE &&
                    VALID_INDEX(damage_data->secret_melee_material_index, model->materials.count) &&
                    damage_data->global_material_type == TAG_BLOCK_GET_ELEMENT(&model->materials, damage_data->secret_melee_material_index, s_model_material)->runtime_material_type)
                {
                    response.model_material = TAG_BLOCK_GET_ELEMENT(&model->materials, damage_data->secret_melee_material_index, s_model_material);
                    material_index = (short)damage_data->secret_melee_material_index;
                }
                else
                {
                    damage_data->global_material_type = damage_info->runtime_global_indirect_material_type;
                }
            }
            damage_data->global_material_type = unit_override_damage_info_material_type(damaged_object_index, damage_data->global_material_type);

            if (i == 0)
            {
                response.region_index = region_index;
                response.node_index = node_index;
                response.object_normal = object_normal;
            }
            else
            {
                response.region_index = NONE;
                response.node_index = NONE;
                response.object_normal = 0;
            }

            long section_index = response.model_material ? response.model_material->damage_section_index : damage_info->indirect_damage_section_index;
            if (VALID_INDEX(section_index, damage_info->damage_sections.count) &&
                TEST_BIT(TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, section_index, s_model_damage_section)->flags, _damage_section_ignores_shield_bit))
                ignores_shields = true;

            if (current_damage == 0.0f && i == 0)
            {
                if (object->shield_vitality > 0.0f && !ignores_shields)
                {
                    damage_data->global_material_type = damage_info->runtime_global_shield_material_type;
                    damage_data->material_effect_scale = object->shield_vitality;
                }
                damage_data->global_material_type = unit_override_damage_info_material_type(damaged_object_index, damage_data->global_material_type);
            }

            if (current_damage > 0.0f || damage_data->area_of_effect_emp || damage_data->shake_scale > 0.0f)
            {
                bool killed_instantly = TEST_BIT(damage_data->flags, _damage_kill_instantly_bit);
                object_set_damage_owner(damaged_object_index, &damage_data->damage_owner, false);
                object_apply_damage_acceleration(damaged_object_index, damage_data->definition_index, response.node_index, &damage_data->damage_owner,
                    damage_data->multiplier * damage_data->scale, &damage_data->direction, &damage_data->epicenter,
                    TEST_BIT(response.being_damaged_flags, _object_being_damaged_primary_recipient_bit), TEST_BIT(damage_data->flags, _damage_outside_aoe_damage_range_bit), TEST_BIT(damage_data->flags, _damage_area_of_effect_bit));
                if (difficulty_scaled)
                    response.being_damaged_flags |= FLAG(_object_being_damaged_multiplied_by_difficulty_bit);
                if (damage_data->damage_owner.damage_owner_team_index != NONE && ((1 << object->object_type) & _object_mask_unit) != 0 &&
                    game_team_is_friendly((e_game_team)object->unit.team_index, (e_game_team)damage_data->damage_owner.damage_owner_team_index))
                {
                    response.being_damaged_flags |= FLAG(_object_being_damaged_by_friendly_bit);
                }
                if (TEST_BIT(damage->flags, _damage_enables_special_death_bit))
                    response.being_damaged_flags |= FLAG(_object_being_damaged_special_death_bit);

                if (i == 0 && damage_unit_seat_allows_assassination(damaged_object_index) &&
                    !TEST_BIT(damage_data->flags, _damage_transferred_bit) && damage->side_effect == _damage_side_effect_lethal_to_the_unsuspecting &&
                    unit_unsuspecting(damaged_object_index, &damage_data->epicenter, &damage_data->direction) &&
                    !(unsigned char)((object->damage_flags >> _object_cannot_take_damage_bit) & 1))
                {
                    const s_object_header *header = object_header_get(damaged_object_index);
                    if (!(((1 << header->object_type) & _object_mask_unit) != 0 &&
                          game_team_is_friendly((e_game_team)damage_data->damage_owner.damage_owner_team_index,
                              (e_game_team)((const unit_datum *)header->datum)->unit.team_index)))
                    {
                        killed_instantly = true;
                        damage_data->damage_reporting_info = (damage_data->damage_reporting_info & ~3) | _damage_reporting_modifier_silent_melee_or_attached_damage;
                    }
                }

                if (i + 1 < damaged_object_count)
                    response.available_damage *= object_determine_rider_damage_scale(damage_data, damaged_object_index, damaged_object_indices[i + 1]);

                if (TEST_BIT(damage_info->flags, _damage_info_cannot_die_from_damage_bit) || object_damage_vitality_pinned(object))
                    killed_instantly = false;

                if (killed_instantly && !(unsigned char)((object->damage_flags >> _object_dead_bit) & 1))
                {
                    response.being_damaged_flags |= FLAG(_object_being_damaged_killed_instantly_bit);
                    object_deplete_body_internal(damaged_object_index, damage_data, &damage_data->damage_owner, (s_damage_response_data *)&response,
                        !TEST_BIT(damage_data->flags, _damage_no_statistics_bit), damage_data->damage_reporting_info);
                }

                if (!TEST_BIT(damage_data->flags, _damage_bypasses_shields_bit) && !TEST_BIT(damage->flags, _damage_skips_shields_bit) &&
                    (!ignores_shields || damage_data->area_of_effect_emp || damage->side_effect == _damage_side_effect_emp) &&
                    object->maximum_shield_vitality > 0.0f &&
                    (i == 0 || parent_takes_shield_damage && TEST_BIT(((const s_model_damage_info *)response.damage_info)->flags, _damage_info_takes_shield_damage_for_children_bit)))
                {
                    object_damage_shield(damaged_object_index, damage, damage_data, &response);
                }

                if (!game_is_predicted() && !TEST_BIT(damage_data->flags, _damage_collision_bit) &&
                    TEST_BIT(FLAG(object_header_get(damaged_object_index)->object_type), _object_type_vehicle) &&
                    !TEST_BIT(damage_data->flags, _damage_suppress_transfer_damage_bit) && i == 0 && response.damage_info &&
                    (!TEST_BIT(damage_data->flags, _damage_attached_damage_bit) || TEST_BIT(damage_info->flags, _damage_info_passes_attached_damage_to_riders_bit)))
                {
                    handle_vehicle_damage_transfer(damage_data, damaged_object_index);
                }

                if (!TEST_BIT(damage->flags, _damage_only_hurts_shields_bit) &&
                    (i == 0 || parent_takes_body_damage && TEST_BIT(((const s_model_damage_info *)response.damage_info)->flags, _damage_info_takes_body_damage_for_children_bit)))
                {
                    if (TEST_BIT(damage_data->flags, _damage_area_effect_damage_targets_bit))
                        area_of_effect_cause_damage_to_object_targets(damage_data, response.available_damage, damaged_object_index, &response);
                    object_damage_body(damaged_object_index, damage, damage_data, &response);
                }

                if (!material_updated)
                {
                    float shield_damage = response.shield_damage;
                    float body_damage = response.body_damage;
                    float other_damage = response.section_damage;
                    if (shield_damage > k_damage_cone_epsilon || other_damage > k_damage_cone_epsilon || body_damage > k_damage_cone_epsilon)
                    {
                        if (shield_damage > MAX(body_damage, other_damage))
                        {
                            damage_data->global_material_type = ((const s_model_damage_info *)response.damage_info)->runtime_global_shield_material_type;
                            damage_data->material_effect_scale = object->shield_vitality;
                        }
                        else
                        {
                            damage_data->material_effect_scale = PIN(object->body_vitality, 0.0f, 1.0f);
                        }
                        damage_data->global_material_type = unit_override_damage_info_material_type(damaged_object_index, damage_data->global_material_type);
                        object_wake(damaged_object_index);
                        material_updated = true;
                    }
                }
            }
        }
        else
        {
            object_apply_damage_acceleration(damaged_object_index, damage_data->definition_index, response.node_index, &damage_data->damage_owner,
                damage_data->multiplier * damage_data->scale, &damage_data->direction, &damage_data->epicenter,
                TEST_BIT(response.being_damaged_flags, _object_being_damaged_primary_recipient_bit), TEST_BIT(damage_data->flags, _damage_outside_aoe_damage_range_bit), TEST_BIT(damage_data->flags, _damage_area_of_effect_bit));
        }

        if (object->component_index != NONE && (response.destroyed_constraints != 0 || response.loosened_constraints != 0))
            object_damage_constraints(object_index, response.destroyed_constraints, response.loosened_constraints);

        s_damage_aftermath_result_data result;
        object_compute_damage_aftermath(damaged_object_index, damage_data, &response, &result);
        if (TEST_BIT(result.flags, _object_damage_aftermath_body_depleted_bit) && enemy_vehicle)
        {
            long player_index = damage_data->damage_owner.damage_owner_player_index;
            if (player_index != NONE)
            {
                if (damage_reporting_info_get_type(damage_data->damage_reporting_info) == _damage_reporting_type_proximity_mine && driver_is_enemy)
                    game_grant_achievement_to_player(player_index, _achievement_tripmine_vehicle_kill);
                if (enemy_passenger_count >= 3)
                    game_grant_achievement_to_player(player_index, _achievement_full_vehicle_kill);
            }
        }
        if (game_is_predicted())
            result.flags &= ~FLAG(_object_damage_aftermath_body_depleted_bit);
        object_apply_damage_aftermath(damaged_object_index, &result);
        if (TEST_BIT(response.being_damaged_flags, _object_being_damaged_body_destroyed_bit) && !game_is_predicted())
            object_delete(damaged_object_index);
        current_damage = response.available_damage;
    }
}


// @address 0x105328
void object_damage_new(long object_index)
{
    if (!game_uses_predicted_simulation())
    {
        object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
        const s_model_damage_info *damage_info = object_get_damage_info(object_index);
        s_damage_response_data damage_response;
        memset(&damage_response, 0, sizeof(damage_response));
        s_damage_owner damage_owner;
        damage_compute_damage_owner_from_object_index(object_index, &damage_owner);
        long section_count = (unsigned long)object->damage_section_bytes / sizeof(object_damage_section);
        object_damage_section *states = (object_damage_section *)((char *)object + object->damage_section_offset);
        for (long section_index = 0; section_index < section_count; ++section_index)
        {
            object_damage_section *state = &states[section_index];
            const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, section_index, s_model_damage_section);
            for (long response_index = 0; response_index < section->instantaneous_health_responses.count; ++response_index)
            {
                const s_instantaneous_damage_response *response = TAG_BLOCK_GET_ELEMENT(&section->instantaneous_health_responses, response_index, s_instantaneous_damage_response);
                if (!TEST_BIT(state->response_flags, response_index) && TEST_BIT(response->response_flags, _damage_response_fires_on_creation_bit))
                {
                    if (!(response->response_delay_seconds <= 0.0f))
                    {
                        if (state->delayed_response & 0xfff)
                        {
                            long delayed_index = state->delayed_response >> 12;
                            if (delayed_index != response_index && !TEST_BIT(state->response_flags, delayed_index))
                            {
                                state->response_flags |= FLAG(response_index);
                                damage_section_response_fire(damage_info, object_index, &damage_owner, state->timed_response_damage_info,
                                    section_index, delayed_index, &damage_response);
                            }
                        }
                        state->delayed_response = (state->delayed_response & 0xfff) | (response_index << 12);
                        state->timed_response_damage_info = 0;
                        long ticks = damage_seconds_to_ticks_round(response->response_delay_seconds, 0.5f);
                        state->delayed_response = (ticks & 0xfff) | (state->delayed_response & 0xf000);
                        object_wake(object_index);
                        if (response->response_delay_effect.index != NONE)
                        {
                            damage_spawn_effect_from_marker_name(response->response_delay_effect.index, object_index, &damage_owner,
                                response->response_delay_effect_effect_marker_name, TEST_BIT(response->response_flags, _damage_response_force_unattached_effects_bit), false);
                            simulation_action_damage_section_response(object_index, section_index, response_index, _damage_section_response_effect_only);
                        }
                    }
                    else
                    {
                        state->response_flags |= FLAG(response_index);
                        damage_section_response_fire(damage_info, object_index, &damage_owner, 0, section_index, response_index, &damage_response);
                    }
                }
            }
        }
    }
}

namespace {
static const float k_damage_update_one = 1.0f;

static __forceinline game_time_globals_definition *damage_update_get_game_time()
{
    return game_time_globals;
}

static __forceinline void damage_update_get_owner(long object_index, s_damage_owner *owner)
{
    object_datum *object = (object_datum *)OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    *owner = object->damage_owner;
}

static __forceinline void damage_update_get_inherited_owner(long object_index, const s_damage_object_datum *object, s_damage_owner *owner)
{
    damage_update_get_owner(object_index, owner);
    if (owner->damage_owner_object_index == NONE && object->m_object_flags.test(_object_created_with_parent_bit))
    {
        if (object->parent != NONE)
            damage_update_get_owner(object->parent, owner);
    }
}

static __forceinline void damage_update_kill_instantly(long object_index, unsigned long flags, const s_damage_object_datum *object)
{
    s_damage_owner owner;
    damage_update_get_owner(object_index, &owner);
    if (game_globals->options.game_mode == _game_mode_campaign && owner.damage_owner_player_index == NONE && (FLAG(object->object_type) & _object_mask_unit))
    {
        long player_index = NONE;
        unsigned long best_age = 1024;
        const unit_datum *unit = (const unit_datum *)object;
        const unit_attacker *record = unit->unit.attackers;
        for (long i = 0; i < 4; ++i, ++record)
        {
            if (record->damage_owner_player_index != NONE)
            {
                unsigned long age = game_time_globals->time - record->game_time_stamp;
                if (age < best_age)
                {
                    player_index = record->damage_owner_player_index;
                    best_age = age;
                }
            }
        }
        owner.damage_owner_player_index = player_index;
    }
    object_kill_instantly(object_index, TEST_BIT(flags, _object_die_act_of_god_silent_bit), TEST_BIT(flags, _object_die_act_of_god_no_statistics_bit), false, &owner, 0);
}

static __forceinline void damage_update_restore_shield(long object_index)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    if (object->m_damage_flags.test(_object_shield_depleted_bit))
    {
        object->m_damage_flags.set(_object_shield_depleted_bit, false);
        object_set_model_state_property_per_region(object_index, NONE, _model_state_property_shield_inactive_bit, 0, true);
    }
}
}

// @address 0xed830
bool object_damage_update(long object_index)
{
    s_damage_object_datum *object = OBJECT_GET(object_index, s_damage_object_datum, ~0UL);
    const s_model_damage_info *damage_info = object_get_damage_info(object_index);
    bool update = false;
    if ((FLAG(object->object_type) & _object_mask_unit) && damage_game_skull_is_active_primary(_campaign_skull_primary_black_eye)
        && object->unit.player_index != NONE && object->shield_stun_ticks > 1)
        object->shield_stun_ticks = 10;
    if (damage_info)
    {
        const character_vitality_properties *vitality = 0;
        s_damage_owner deplete_owner;
        if (damage_info->damage_sections.count > 0 && !game_uses_predicted_simulation())
        {
            long section_count = (unsigned long)(short)object->damage_sections.size / sizeof(object_damage_section);
            object_damage_section *states = (object_damage_section *)((char *)object + object->damage_sections.offset);
            for (long section_index = 0; section_index < section_count; ++section_index)
            {
                if ((states[section_index].delayed_response & 0xfff) != 0)
                {
                    update = true;
                    states[section_index].delayed_response = (states[section_index].delayed_response & 0xf000)
                        | ((states[section_index].delayed_response - 1) & 0xfff);
                    if ((states[section_index].delayed_response & 0xfff) == 0)
                    {
                        s_damage_owner owner;
                        (void)&owner.damage_owner_team_index;
                        damage_update_get_inherited_owner(object_index, object, &owner);
                        long response_index = states[section_index].delayed_response >> 12;
                        if (damage_section_response_is_valid(damage_info, object_index, &owner, section_index, response_index))
                        {
                            unsigned char reporting_info = states[section_index].timed_response_damage_info;
                            s_damage_response_data response;
                            memset(&response, 0, sizeof(response));
                            states[section_index].response_flags |= FLAG(response_index);
                            damage_section_response_fire(damage_info, object_index, &owner, reporting_info, section_index, response_index, &response);
                            if (response.destroyed_constraints || response.loosened_constraints)
                                object_damage_constraints(object_index, response.destroyed_constraints, response.loosened_constraints);
                            if (game_is_authoritative() && TEST_BIT(response.being_damaged_flags, _object_being_damaged_body_depleted_bit) && (FLAG(object->object_type) & _object_mask_unit))
                            {
                                const s_game_globals_falling_damage *options = (const s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
                                s_damage_aftermath_result_data aftermath;
                                memset(&aftermath, 0, sizeof(aftermath));
                                aftermath.flags |= FLAG(_object_damage_aftermath_body_depleted_bit);
                                if (TEST_BIT(response.being_damaged_flags, _object_being_damaged_body_destroyed_bit))
                                    aftermath.flags |= FLAG(_object_damage_aftermath_object_destroyed_bit);
                                else
                                    aftermath.flags &= ~FLAG(_object_damage_aftermath_object_destroyed_bit);
                                aftermath.body_damage = k_damage_update_one;
                                aftermath.body_part = NONE;
                                aftermath.damage_definition_index = options->falling_damage.index;
                                aftermath.damage_owner = owner;
                                aftermath.damage_reporting_info = reporting_info;
                                aftermath.direction = *global_up3d;
                                object_apply_damage_aftermath(object_index, &aftermath);
                            }
                            if (TEST_BIT(response.being_damaged_flags, _object_being_damaged_body_destroyed_bit))
                                object_destroy_with_information(object_index, owner.damage_owner_player_index, owner.damage_owner_object_index, reporting_info, false);
                        }
                    }
                }
            }
        }
        if ((FLAG(object->object_type) & _object_mask_unit) && object->unit.actor_index != NONE)
            vitality = character_definition_vitality_properties_get(datum_get<actor_datum>(actor_data, object->unit.actor_index)->character_index);
        if (object->m_damage_flags.test(_object_die_from_no_riders_bit))
        {
            damage_compute_damage_owner_from_object_index(object_index, &deplete_owner);
            s_damage_response_data response;
            memset(&response, 0, sizeof(response));
            object_deplete_body_internal(object_index, 0, &deplete_owner, (s_damage_response_data *)&response, true, 0);
            object->m_damage_flags.set(_object_die_from_no_riders_bit, false);
        }
        if (object->m_damage_flags.test(_object_die_act_of_god_bit) || object->m_damage_flags.test(_object_die_act_of_god_silent_bit) ||
            object->m_damage_flags.test(_object_die_act_of_god_no_statistics_bit))
        {
            if (!game_uses_predicted_simulation())
                damage_update_kill_instantly(object_index, object->damage_flags, object);
            object->m_damage_flags.set(_object_die_act_of_god_bit, false);
            object->m_damage_flags.set(_object_die_act_of_god_silent_bit, false);
            object->m_damage_flags.set(_object_die_act_of_god_no_statistics_bit, false);
        }
        float maximum_shield = 1.0f;
        float overshield = 2.0f;
        float recharge_scale = 1.0f;
        if (game_is_multiplayer() && (FLAG(object->object_type) & _object_mask_unit) && object->unit.player_index != NONE)
        {
            const player_datum *player = datum_get<const player_datum>(player_data, object->unit.player_index);
            maximum_shield = player->player_traits.m_shield_vitality.get_maximum_shield_vitality();
            overshield = 2.0f * maximum_shield;
            recharge_scale = player->player_traits.m_shield_vitality.get_shield_recharge_rate_percentage();
        }
        if (!object->m_damage_flags.test(_object_dead_bit) && !object->m_damage_flags.test(_object_shield_depleted_permanently_bit) &&
            object->maximum_shield_vitality > 0.0f)
        {
            bool decay_shield = false;
            if (game_is_multiplayer() && (FLAG(object->object_type) & _object_mask_unit) && object->unit.player_index != NONE)
            {
                const player_datum *player = datum_get<const player_datum>(player_data, object->unit.player_index);
                if (player->player_traits.m_shield_vitality.get_shield_recharge_rate_percentage() < 0.0f)
                    decay_shield = true;
            }
            if (object->m_damage_flags.test(_object_shield_over_charging_bit))
            {
                object->shield_vitality += overshield / (damage_tick_rate() * 2.0f);
                if (object->shield_vitality >= overshield + 1.0f)
                {
                    object->shield_vitality = overshield + 1.0f;
                    object->m_damage_flags.set(_object_shield_over_charging_bit, false);
                    object->m_damage_flags.set(_object_shield_charging_bit, false);
                }
                else
                {
                    update = true;
                    object->m_damage_flags.set(_object_shield_charging_bit, true);
                }
            }
            else if (object->shield_vitality > maximum_shield && game_is_multiplayer())
            {
                float excess_shield = object->shield_vitality - 1.0f;
                float decay = overshield / (damage_tick_rate() * 90.0f);
                object->m_damage_flags.set(_object_shield_charging_bit, false);
                if (decay > excess_shield)
                    object->shield_vitality = maximum_shield;
                else
                    object->shield_vitality -= decay;
                simulation_action_object_update(object_index, FLAG(_simulation_object_update_shield_vitality_bit));
                update = true;
            }
            else if (object->m_damage_flags.test(_object_shield_charging_bit) || object->shield_vitality < maximum_shield || decay_shield)
            {
                if (object->shield_stun_ticks == 0)
                {
                    float recharge_rate = vitality ? vitality->runtime_shield_recharge_velocity : damage_info->runtime_shield_recharge_velocity;
                    recharge_rate *= recharge_scale;
                    const long &object_type = object->object_type;
                    game_time_globals_definition *const &time_globals = damage_update_get_game_time();
                    float recharge = recharge_rate * time_globals->tick_length;
                    if (FLAG(object_type) & _object_mask_unit)
                        recharge *= game_difficulty_get_team_value(_game_difficulty_enemy_recharge_scale, (e_game_team)object->unit.team_index);
                    if (recharge > 0.0f)
                    {
                        damage_update_restore_shield(object_index);
                        if (!object->m_damage_flags.test(_object_shield_charging_bit)
                            && (object->shield_vitality == 0.0f || !TEST_BIT(damage_info->flags, _damage_info_play_shield_recharge_only_when_empty_bit)))
                        {
                            s_damage_owner owner;
                            damage_compute_damage_owner_from_object_index(object_index, &owner);
                            effect_new_from_object(damage_info->shield_recharging_effect.index, &owner, 0, object_index, 0.0f, 0.0f, 0, 0, _effect_deterministic);
                        }
                    }
                    object->shield_vitality += recharge;
                    if (object->shield_vitality >= maximum_shield)
                    {
                        bool continue_recharge = false;
                        if (game_uses_predicted_simulation())
                        {
                            update = true;
                            continue_recharge = object->m_damage_flags.test(_object_shield_charging_networked_bit);
                        }
                        object->shield_vitality = maximum_shield;
                        object->m_damage_flags.set(_object_shield_charging_bit, continue_recharge);
                        object->m_damage_flags.set(_object_passed_shield_damage_threshold_bit, false);
                    }
                    else if (recharge <= 0.0f)
                    {
                        if (object->shield_vitality < 0.0f)
                            object->shield_vitality = 0.0f;
                        else
                            update = true;
                        object->m_damage_flags.set(_object_shield_charging_bit, false);
                        object->m_damage_flags.set(_object_passed_shield_damage_threshold_bit, false);
                    }
                    else
                    {
                        update = true;
                        object->m_damage_flags.set(_object_shield_charging_bit, true);
                    }
                }
                else
                {
                    if (!game_uses_predicted_simulation() && object->shield_stun_ticks != 0x7fff)
                    {
                        update = true;
                        --object->shield_stun_ticks;
                    }
                    object->m_damage_flags.set(_object_shield_charging_bit, false);
                }
                simulation_action_object_update(object_index, FLAG(_simulation_object_update_shield_vitality_bit));
            }
            else
                object->m_damage_flags.set(_object_shield_charging_bit, false);
        }
        if (object->maximum_body_vitality > 0.0f && (!object->m_damage_flags.test(_object_dead_bit) || TEST_BIT(damage_info->flags, _damage_info_health_regrows_while_dead_bit)))
        {
            float recharge_rate;
            float maximum_body;
            if (vitality)
            {
                recharge_rate = vitality->runtime_body_recharge_velocity;
                maximum_body = vitality->body_recharge_fraction;
            }
            else
            {
                recharge_rate = damage_info->runtime_body_recharge_velocity;
                maximum_body = damage_info->body_recharge_fraction;
            }
            if (object->body_vitality < maximum_body && recharge_rate > 0.0f)
            {
                if (object->body_stun_ticks == 0)
                {
                    float recharge = game_time_globals->tick_length * recharge_rate;
                    if (FLAG(object->object_type) & _object_mask_unit)
                    {
                        e_game_team team = (e_game_team)object->unit.team_index;
                        recharge *= game_difficulty_get_team_value(_game_difficulty_enemy_recharge_scale, team);
                    }
                    object->m_damage_flags.set(_object_body_charging_bit, true);
                    const float &previous_body_vitality = +object->body_vitality;
                    object->body_vitality = recharge + previous_body_vitality;
                    if (object->body_vitality > maximum_body)
                    {
                        object->body_vitality = maximum_body;
                        object->m_damage_flags.set(_object_body_charging_bit, false);
                    }
                    else
                        update = true;
                }
                else if (!game_uses_predicted_simulation())
                {
                    --object->body_stun_ticks;
                    update = true;
                }
                simulation_action_object_update(object_index, FLAG(_simulation_object_update_body_vitality_bit));
            }
        }
        if (object->maximum_body_vitality > 0.0f && !object->m_damage_flags.test(_object_dead_bit))
        {
            long section_count = (unsigned long)(short)object->damage_sections.size / sizeof(object_damage_section);
            object_damage_section *states = (object_damage_section *)((char *)object + object->damage_sections.offset);
            for (long section_index = 0; section_index < section_count; ++section_index)
            {
                if (states[section_index].current_damage)
                {
                    if (states[section_index].damage_section_recharge_ticks == 0 && damage_info->damage_sections.count > section_index)
                    {
                        const s_model_damage_section *section = TAG_BLOCK_GET_ELEMENT(&damage_info->damage_sections, section_index, s_model_damage_section);
                        if (section->runtime_recharge_velocity > 0.0f)
                        {
                            long recharge = (long)(game_time_globals->tick_length * section->runtime_recharge_velocity * 255.0f + 0.5f);
                            if (states[section_index].current_damage > recharge)
                            {
                                states[section_index].current_damage -= recharge;
                                update = true;
                            }
                            else
                                states[section_index].current_damage = 0;
                        }
                    }
                    else
                    {
                        --states[section_index].damage_section_recharge_ticks;
                        update = true;
                    }
                }
            }
        }
        update |= object_damage_update_decay(vitality, object->m_damage_flags.test(_object_dead_bit), &object->current_body_damage,
            &object->recent_body_damage, (char *)&object->body_damage_decay_timer);
        if (object->m_damage_flags.test(_object_shield_damage_scripted_bit))
        {
            if (object->shield_decay_timer > 0)
            {
                object->current_shield_damage += object->recent_shield_damage;
                --object->shield_decay_timer;
            }
            update = true;
        }
        else
            update |= object_damage_update_decay(vitality, object->m_damage_flags.test(_object_shield_depleted_bit),
                &object->current_shield_damage, &object->recent_shield_damage, (char *)&object->shield_damage_decay_timer);
    }
    return update;
}
