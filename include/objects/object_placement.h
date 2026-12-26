#ifndef OBJECTS_OBJECT_PLACEMENT_H
#define OBJECTS_OBJECT_PLACEMENT_H

#include <stddef.h>

extern "C" signed char g_skies_delete_on_zone_set_switch_enable;

struct s_simulation_object_creation_data;
extern "C" long simulation_object_entity_definition_object_create_object_by_scenario_datum_index(const s_simulation_object_creation_data *creation);

union real_point3d;
struct surface_identifier;
extern "C" unsigned char object_placement_find_initial_location(
    unsigned long active_bsp_mask, const real_point3d *center, float radius, surface_identifier *out_location);

void object_placement_initialize(void);
void object_placement_dispose(void);
void object_placement_initialize_for_new_map(void);
void object_placement_dispose_from_old_map(void);
void object_placement_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void object_placement_dispose_from_old_structure_bsp(unsigned long);
void object_placement_prepare_for_new_zone_set(unsigned long old_active_structure_bsp_mask, unsigned long new_active_structure_bsp_mask);

class c_scenario_resource_registry;
struct s_game_non_bsp_zone_set;
void object_placement_prepare_for_non_bsp_zone_set_switch(
    const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set, c_scenario_resource_registry *pending_zone_registry);

void object_activation_regions_initialize(void);
void object_activation_regions_initialize_for_new_map(void);
extern "C" void object_activation_regions_dispose_from_old_map(void);
extern "C" void object_activation_regions_dispose(void);

#include "math/matrix_math_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "objects/multiplayer_object_types.h"
#include "models/model_variant_types.h"

struct object_marker {
    short node_index;
    short padding;
    real_matrix4x3 node_matrix;
    real_matrix4x3 matrix;
    union {
        float radius;
        long marker_name;
        long region;
    };
};
typedef object_marker s_object_marker;


// bits of object_placement_data::flags
enum
{
    _new_object_mirrored_bit = 0,
    _new_object_disable_automatic_deletion_bit,
    _new_object_disable_automatic_deletion_outside_map_bit,
    _new_object_at_rest_bit,
    _new_object_exact_placement_bit,
    _new_object_in_local_physics_bit,
    _new_object_sky_visibility_bit,
    _new_object_editor_sync_bit
};

// Initial state used when creating an object.
struct object_placement_data {
    long definition_index;
    c_object_identifier object_identifier;
    long variant_name;
    long scenario_datum_index;
    char bsp_placement_policy;
    unsigned long flags;
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    real_vector3d translational_velocity;
    real_vector3d angular_velocity;
    float scale;
    long creator_player_index;
    long creator_object_index;
    long creator_team_index;
    s_damage_owner damage_owner;
    unsigned long change_color_override_mask;
    real_rgb_color change_color_overrides[4];
    long model_customization_override_count;
    s_model_customization_region model_customization_overrides[16];
    unsigned long disabled_regions;
    unsigned short destroyed_constraints;
    unsigned short loosened_constraints;
    short ai_state_type;
    short ai_state_size;
    short ai_state_alignment_bits;
    bool location_valid;
    s_location location;
    bool multiplayer_cinematic_object;
    long parent_object_index;
    long parent_marker;
    long child_marker;
    s_scenario_multiplayer_object_properties multiplayer_placement_data;
};
typedef object_placement_data s_object_placement_data;

typedef char obj_place_size_marker[(sizeof(object_marker) == 0x70) ? 1 : -1];
typedef char obj_place_size_placement[(sizeof(object_placement_data) == 0x184) ? 1 : -1];
typedef char obj_place_variant_name_offset[(offsetof(object_placement_data, variant_name) == 0xc) ? 1 : -1];
typedef char obj_place_multiplayer_cinematic_object_offset[(offsetof(object_placement_data, multiplayer_cinematic_object) == 0x140) ? 1 : -1];
typedef char obj_place_multiplayer_placement_data_offset[(offsetof(object_placement_data, multiplayer_placement_data) == 0x150) ? 1 : -1];

// Datum of the object activation regions array (128 entries of 40 bytes).
struct s_object_activation_region
{
    short identifier;
    long creation_time;
    real_rectangle3d bounds;
    unsigned long havok_group;
    s_location location;
};
typedef char object_placement_activation_region_size[(sizeof(s_object_activation_region) == 40) ? 1 : -1];
typedef char object_placement_activation_region_time_offset[(offsetof(s_object_activation_region, creation_time) == 4) ? 1 : -1];


// Functions defined in tu/objectslibxbox/object_placement.cpp that other units call.

struct s_scenario_object_datum;
struct scenario;
struct scenario_object_palette_entry;

scenario_object_palette_entry *scenario_object_get_palette_entry(scenario *scenario_data, const s_scenario_object_datum *scenario_object);
void destroy_child_objects_from_marker_name(long object_index, long marker_name);
void object_placement_create_global_objects(long game_mode, bool test_object_existence_before_creation);
void object_placement_create_active_zone_set_objects(long create_mode);
extern "C" void item_multiplayer_at_rest_state_initialize(long item_index);
extern "C" void object_activation_regions_update();
extern "C" void object_activation_regions_add_region(int object_index, unsigned char havok_garbage_collection);

struct s_tag_block;

const s_scenario_object_datum *scenario_object_try_and_get(scenario *scenario, e_object_type object_type, long scenario_datum_index);
bool object_placement_data_new_from_scenario_object(
    e_object_type object_type, long scenario_datum_index, const s_scenario_object_datum *scenario_object,
    s_tag_block *palette_block, bool force_physically_simulated_objects_at_rest, bool multiplayer_cinematic_object, object_placement_data *out_placement_data);


typedef char object_placement_data_ai_state_type_offset[(offsetof(object_placement_data, ai_state_type) == 0x134) ? 1 : -1];
typedef char object_placement_data_ai_state_size_offset[(offsetof(object_placement_data, ai_state_size) == 0x136) ? 1 : -1];
typedef char object_placement_data_ai_state_alignment_bits_offset[(offsetof(object_placement_data, ai_state_alignment_bits) == 0x138) ? 1 : -1];

#include "objects/object_type_definition.h"

enum e_object_placement_zone_set_create_mode
{
    _object_placement_zone_set_create_always = 0,
    _object_placement_zone_set_create_default,
    _object_placement_zone_set_create_during_cinematic,
    k_number_of_object_placement_create_modes
};

static __forceinline void object_type_get_placement_tag_block(e_object_type object_type, long *tag_block_offset, long *tag_block_element_size)
{
    *tag_block_offset = object_type_definition_get(object_type)->placement_tag_block_offset;
    *tag_block_element_size = object_type_definition_get(object_type)->placement_tag_block_element_size;
}

static __forceinline s_tag_block *scenario_get_object_type_scenario_datums(scenario *scenario_data, e_object_type object_type, long *datum_size)
{
    long placement_tag_block_offset;
    long placement_size;
    object_type_get_placement_tag_block(object_type, &placement_tag_block_offset, &placement_size);
    if (datum_size)
        *datum_size = placement_size;
    return (s_tag_block *)((char *)scenario_data + placement_tag_block_offset);
}
#endif // OBJECTS_OBJECT_PLACEMENT_H
