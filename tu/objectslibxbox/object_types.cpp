// objectslibxbox/object_types.obj: from the records 0xd64c8 0xe4380 0xfc2e0 0x108530 0x112830 0x2fbf28 0x349058 0x349360 0x349448 0x349560 0x349608 0x3496a8 0x349760
// @flags /TP /O2 /Oc
#include "math/real_math.h"
#include "scenario/scenario_objects.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
// @address 0x35ef30 ?object_types_initialize@@YAXXZ
// @address 0x1226f8 ?object_type_delete@@YAXJ@Z
// @address 0x35f320 ?object_type_new@@YA_NJPAUobject_placement_data@@PA_N@Z
// @address 0x35f438 ?object_type_place@@YAXJPBUs_scenario_object_datum@@@Z
// @address 0x35f580 ?object_type_preprocess_node_orientations@@YAXJPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@@Z
#include <string.h>
#include <math.h>
#include "animations/animation_interpolation.h"
#include "cache/cache_file_globals.h"
#include "objects/object_type_definition.h"
#include "math/matrix_math_types.h"
#include "tag_files/string_ids.h"


// @address 0x81d3e0 first_object_type_definition
object_type_definition *first_object_type_definition;
extern "C" {
// @address 0x75cc4c g_object_types_with_deleted_object_handlers_mask
unsigned long g_object_types_with_deleted_object_handlers_mask = 0xFFFFFFFF;
// @address 0x75d040 g_object_types_with_deleted_player_handlers_mask
unsigned long g_object_types_with_deleted_player_handlers_mask = _object_mask_all;
// @address 0x75d51c unit_vehicle_enter_animation_names
// 660-663 are entering-state string ids with no string_ids.h names yet.
long unit_vehicle_enter_animation_names[5] = {
    _string_id_global__enter, _string_id_global__enter_a,
    _string_id_global__enter_b, _string_id_global__enter_c,
    _string_id_global__enter_d,
};
}
#if !defined(_XBOX) || defined(__clang__)
#include "objects/objects.h"
#include "objects/mover_datum.h"
#include "units/motor_program_state.h"
#include "motor/motor_programs.h"
#include "motor/motor_program_definition.h"
#include "motor/motor_system.h"
#include "motor/mover.h"

struct s_scenario_vehicle;
struct s_scenario_weapon;
struct s_scenario_equipment;
struct s_scenario_control;
struct s_scenario_sound_scenery;
struct s_scenario_device;

extern "C" {
bool crate_update(long crate_index);
void vehicle_preprocess_node_orientations(long vehicle_index, const c_static_flags<255> *node_mask, long node_orientation_count,
    real_orientation *node_orientations);
bool giant_compute_function_value(long giant_index, long function_name, long function_owner_definition_index, float *value,
    bool *active, bool *deterministic);
}

void item_attach_to_marker(long parent_object_index, long parent_marker_name, long child_item_index, long child_marker_name);
bool device_compute_activation(long device_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active);
void vehicle_handle_deleted_object(long vehicle_object_index, long deleted_object_index);
void projectile_handle_deleted_object(long projectile_index, long deleted_object_index);
void biped_dispose_from_old_structure_bsp(long biped_index);
void biped_adjust_placement(object_placement_data *data);
bool biped_new(long biped_index, object_placement_data *placement, bool *out_of_memory);
void biped_place(long biped_index, s_scenario_biped *scenario_biped);
bool biped_update(long biped_index);
bool biped_post_update(long unit_index);
bool biped_compute_function_value(long biped_index, long function_type, long function_owner_definition_index, float *value_out,
    bool *active, bool *deterministic);
void biped_handle_deleted_object(long biped_index, long deleted_object_index);
void biped_fix_transform(long biped_index, real_point3d *position, real_vector3d *forward, real_vector3d *up);
void biped_postprocess_node_matrices(long biped_index, long node_matrices_count, real_matrix4x3 *node_matrices);
void biped_reset(long biped_index);

bool vehicle_new(long vehicle_index, object_placement_data *placement, bool *out_of_memory);
void vehicle_place(long vehicle_index, s_scenario_vehicle *scenario_vehicle);
bool vehicle_update(long vehicle_index);
bool vehicle_compute_function_value(long vehicle_index, long function_name, long function_owner_definition_index, float *value,
    bool *active, bool *deterministic);
void vehicle_reset(long vehicle_index);

bool weapon_new(long weapon_index, object_placement_data *placement, bool *out_of_memory);
void weapon_place(long weapon_index, const s_scenario_weapon *scenario_weapon);
bool weapon_update(long weapon_index);
bool weapon_compute_function_value(long weapon_index, long function_name, long function_owner_definition_index, float *value,
    bool *active, bool *deterministic);

bool equipment_new(long equipment_index, object_placement_data *placement_data, bool *out_of_memory);
void equipment_place(long equipment_index, s_scenario_equipment *scenario_equipment);
bool equipment_update(long equipment_index);
bool equipment_compute_function_value(long object_index, long function_type, long function_owner_definition_index, float *value_out,
    bool *active_out, bool *deterministic);

bool device_terminal_new(long terminal_index, object_placement_data *placement, bool *out_of_memory);
bool device_terminal_update(long terminal_index);
bool device_terminal_compute_function_value(long terminal_index, long function_index, long unused, float *value,
    bool *active, bool *deterministic);

bool projectile_new(long projectile_index, object_placement_data *placement_data, bool *out_of_memory);
bool projectile_update(long projectile_index);
bool projectile_compute_function_value(long projectile_index, long function, long function_owner_definition_index, float *result,
    bool *active, bool *deterministic);
bool projectile_handle_parent_destroyed(long projectile_index);

void scenery_initialize_for_new_structure_bsp(long scenery_index);
bool scenery_new(long object_index, object_placement_data *placement_data, bool *out_of_memory);
void scenery_place(long scenery_index, s_scenario_scenery *scenario_scenery);
bool scenery_update(long scenery_index);
void scenery_move(long scenery_index);
bool scenery_compute_activation(long scenery_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active);
void scenery_preprocess_root_node_matrix(long object_index, real_matrix4x3 *node_matrix);

bool machine_new(long machine_index, object_placement_data *placement, bool *out_of_memory);
void machine_place(long machine_index, s_scenario_machine *scenario_machine);
void machine_unplace(long machine_index);
void machine_delete(long machine_index);
bool device_update(long device_index);
bool machine_compute_activation(long machine_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active);

void control_place(long control_index, s_scenario_control *scenario_control);
void sound_scenery_place(long object_index, s_scenario_sound_scenery *scenario_sound_scenery);
bool sound_scenery_compute_activation(long sound_scenery_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active);

bool crate_new(long crate_index, object_placement_data *placement_data, bool *out_of_memory);
void crate_place(long crate_index, s_scenario_crate *scenario_crate);
void item_move(long object_index);

bool creature_new(long creature_index, object_placement_data *placement, bool *out_of_memory);
bool creature_update(long creature_index);
bool creature_compute_function_value(long creature_index, long function_name, long function_owner_definition_index, float *value,
    bool *active, bool *deterministic);

bool giant_new(long giant_index, object_placement_data *placement, bool *out_of_memory);
void giant_place(long giant_index, s_scenario_giant *scenario_giant);
bool giant_update(long giant_index);
void giant_preprocess_node_orientations(long giant_index, const c_static_flags<255> *node_mask, long node_orientation_count,
    real_orientation *node_orientations);

void object_create_children(long object_index);
bool object_compute_function_value(long object_index, long function_name, long function_owner_definition_index, float *value,
    bool *active, bool *deterministic);

bool mover_new(long mover_index, object_placement_data *placement, bool *out_of_memory);
bool mover_update(long mover_index);
bool mover_post_update(long mover_index);

bool unit_new(long unit_index, object_placement_data *placement, bool *out_of_memory);
void unit_create_children(long unit_index);
void unit_delete(long unit_index);
bool unit_update(long unit_index);
bool unit_post_update(long unit_index);
void unit_detach_simulation_entity(long unit_index);
void unit_detach_from_parent(long object_index);
void unit_handle_deleted_object(long unit_index, long deleted_object_index);
void unit_handle_deleted_player(long unit_index, long deleted_player_index);
void unit_animation_preprocess_root_node_matrix(long unit_index, real_matrix4x3 *matrix);
void unit_notify_impulse_sound(long unit_index, long sound_definition_index, long impulse_sound_index);

bool item_new(long item_index, object_placement_data *placement, bool *out_of_memory);
bool item_update(long item_index);
void item_attach_to_node(long parent_object_index, long item_index, short node_index);
void item_detach(long item_index);

void devices_initialize(void);
void devices_dispose(void);
void devices_initialize_for_new_map(void);
void devices_dispose_from_old_map();
bool device_new(long device_index, object_placement_data *placement, bool *out_of_memory);
void device_place(long device_index, s_scenario_device *actual_scenario_device);
void device_unplace(long device_index);
void device_delete(long device_index);
bool machine_update(long machine_index);
bool device_compute_function_value(long device_index, long function, long function_owner_definition_index, float *out_value,
    bool *out_active, bool *deterministic);
void device_preprocess_node_orientations(long device_index, const c_static_flags<255> *node_mask,
    long node_orientations_count, real_orientation *node_orientations);

namespace {
void object_type_noop() {}
void object_type_noop_place(long, const s_scenario_object_datum *) {}
void object_type_noop_object(long) {}
void object_type_noop_matrix(long, real_matrix4x3 *) {}
bool object_type_noop_region(long, short, unsigned long) { return false; }
bool object_type_new_true(long, object_placement_data *, bool *) { return true; }
bool object_type_update_true(long) { return true; }
bool object_type_compute_function_value_false(long, long, long, float *, bool *, bool *) { return false; }

template<typename T, void (*Fn)(long, T *)>
void object_place_cast(long object_index, const s_scenario_object_datum *scenario_object)
{
    Fn(object_index, reinterpret_cast<T *>(const_cast<s_scenario_object_datum *>(scenario_object)));
}
} // namespace

static object_type_definition g_object_type_definition = {
    "object", 'obje', 0x160, -1, -1, -1, 0, -1, 0,
    0, 0, 0, 0, 0, 0,
    object_adjust_placement, 0, object_place, 0, object_create_children, 0,
    0, 0, 0, 0, object_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition },
    0, 0
};
static object_type_definition g_motor_type_definition = {
    "motor", 0xffffffffUL, 0x0, -1, -1, -1, 0, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, mover_new, 0, 0, 0, mover_delete,
    mover_update, mover_post_update, mover_move, 0, 0,
    0, 0, 0, 0, 0, mover_handle_deleted_object,
    0x00000000UL,
    0, 0, 0, 0, mover_fix_transform_to_physics, mover_fix_transform_from_physics,
    mover_preprocess_node_orientations, mover_preprocess_root_node_matrix, 0, 0, 0, object_type_noop_object,
    { 0 },
    0, 0
};
static object_type_definition g_unit_type_definition = {
    "unit", 'unit', 0x448, -1, -1, -1, 0, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, unit_new, 0, 0, unit_create_children, unit_delete,
    unit_update, unit_post_update, 0, 0, unit_compute_function_value,
    0, unit_detach_simulation_entity, 0, 0, unit_detach_from_parent, unit_handle_deleted_object,
    0xffffffffUL,
    unit_handle_deleted_player, object_type_noop_region, 0, 0, 0, 0,
    0, unit_animation_preprocess_root_node_matrix, 0, 0, unit_notify_impulse_sound, object_type_noop_object,
    { &g_object_type_definition, &g_unit_type_definition },
    0, 0
};
static object_type_definition g_item_type_definition = {
    "item", 'item', 0x174, -1, -1, -1, 0, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, item_new, 0, 0, 0, 0,
    item_update, 0, item_move, 0, 0,
    0, 0, item_attach_to_marker, item_attach_to_node, item_detach, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_item_type_definition },
    0, 0
};
static object_type_definition g_device_type_definition = {
    "device", 'devi', 0x228, -1, -1, -1, 0, -1, 0,
    devices_initialize, devices_dispose, devices_initialize_for_new_map, devices_dispose_from_old_map, 0, 0,
    0, device_new, object_place_cast<s_scenario_device, device_place>, device_unplace, 0, device_delete,
    device_update, 0, 0, device_compute_activation, device_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    device_preprocess_node_orientations, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_device_type_definition },
    0, 0
};
static object_type_definition g_biped_type_definition = {
    "biped", 'bipd', 0x6b4, 212, 224, 116, 256, 0, &biped_mover_definition_data,
    object_type_noop, object_type_noop, object_type_noop, object_type_noop, object_type_noop_object, biped_dispose_from_old_structure_bsp,
    biped_adjust_placement, biped_new, object_place_cast<s_scenario_biped, biped_place>, 0, 0, object_type_noop_object,
    biped_update, biped_post_update, 0, 0, biped_compute_function_value,
    0, 0, 0, 0, 0, biped_handle_deleted_object,
    0x000014cbUL,
    0, 0, 0, biped_fix_transform, 0, 0,
    0, 0, biped_postprocess_node_matrices, biped_reset, 0, object_type_noop_object,
    { &g_object_type_definition, &g_motor_type_definition, &g_unit_type_definition, &g_biped_type_definition },
    0, 0
};
static object_type_definition g_vehicle_type_definition = {
    "vehicle", 'vehi', 0x784, 236, 248, 168, 256, 1, &vehicle_mover_definition_data,
    object_type_noop, object_type_noop, object_type_noop, object_type_noop, 0, 0,
    0, vehicle_new, object_place_cast<s_scenario_vehicle, vehicle_place>, 0, 0, 0,
    vehicle_update, 0, 0, 0, vehicle_compute_function_value,
    0, 0, 0, 0, 0, vehicle_handle_deleted_object,
    0x00001003UL,
    0, 0, 0, 0, 0, 0,
    vehicle_preprocess_node_orientations, 0, 0, vehicle_reset, 0, object_type_noop_object,
    { &g_object_type_definition, &g_motor_type_definition, &g_unit_type_definition, &g_vehicle_type_definition },
    0, 0
};
static object_type_definition g_weapon_type_definition = {
    "weapon", 'weap', 0x28c, 284, 296, 168, 128, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, weapon_new, object_place_cast<const s_scenario_weapon, weapon_place>, 0, 0, 0,
    weapon_update, 0, 0, 0, weapon_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_item_type_definition, &g_weapon_type_definition },
    0, 0
};
static object_type_definition g_equipment_type_definition = {
    "equipment", 'eqip', 0x190, 260, 272, 140, 256, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, equipment_new, object_place_cast<s_scenario_equipment, equipment_place>, 0, 0, 0,
    equipment_update, 0, 0, 0, equipment_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_item_type_definition, &g_equipment_type_definition },
    0, 0
};
static object_type_definition g_terminal_type_definition = {
    "terminal", 'term', 0x2a0, 344, 356, 96, 20, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, device_terminal_new, object_type_noop_place, 0, 0, object_type_noop_object,
    device_terminal_update, 0, 0, 0, device_terminal_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_device_type_definition, &g_terminal_type_definition },
    0, 0
};
static object_type_definition g_projectile_type_definition = {
    "projectile", 'proj', 0x1f8, -1, -1, -1, 0, -1, 0,
    object_type_noop, object_type_noop, object_type_noop, object_type_noop, 0, 0,
    0, projectile_new, 0, 0, 0, 0,
    projectile_update, 0, 0, 0, projectile_compute_function_value,
    0, 0, 0, 0, 0, projectile_handle_deleted_object,
    0x00001007UL,
    0, 0, projectile_handle_parent_destroyed, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_projectile_type_definition },
    0, 0
};
static object_type_definition g_scenery_type_definition = {
    "scenery", 'scen', 0x170, 188, 200, 180, 2000, -1, 0,
    0, 0, 0, 0, scenery_initialize_for_new_structure_bsp, 0,
    0, scenery_new, object_place_cast<s_scenario_scenery, scenery_place>, 0, 0, object_type_noop_object,
    scenery_update, 0, scenery_move, scenery_compute_activation, 0,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, scenery_preprocess_root_node_matrix, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_scenery_type_definition },
    0, 0
};
static object_type_definition g_machine_type_definition = {
    "machine", 'mach', 0x238, 320, 332, 112, 400, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, machine_new, object_place_cast<s_scenario_machine, machine_place>, machine_unplace, 0, machine_delete,
    machine_update, 0, 0, machine_compute_activation, object_type_compute_function_value_false,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_device_type_definition, &g_machine_type_definition },
    0, 0
};
static object_type_definition g_control_type_definition = {
    "control", 'ctrl', 0x230, 368, 380, 100, 100, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, object_place_cast<s_scenario_control, control_place>, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_device_type_definition, &g_control_type_definition },
    0, 0
};
static object_type_definition g_sound_scenery_type_definition = {
    "sound_scenery", 'ssce', 0x17c, 392, 404, 112, 256, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, object_type_new_true, object_place_cast<s_scenario_sound_scenery, sound_scenery_place>, 0, 0, 0,
    0, 0, 0, sound_scenery_compute_activation, 0,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_sound_scenery_type_definition },
    0, 0
};
static object_type_definition g_crate_type_definition = {
    "crate", 'bloc', 0x168, 1512, 1524, 176, 1536, -1, 0,
    0, 0, 0, 0, 0, 0,
    0, crate_new, object_place_cast<s_scenario_crate, crate_place>, 0, 0, 0,
    crate_update, 0, item_move, 0, object_type_compute_function_value_false,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    { &g_object_type_definition, &g_crate_type_definition },
    0, 0
};
static object_type_definition g_creature_type_definition = {
    "creature", 'crea', 0x240, 1576, 1588, 84, 128, -1, &creature_mover_definition_data,
    0, 0, 0, 0, 0, 0,
    0, creature_new, 0, 0, 0, 0,
    creature_update, 0, object_type_noop_object, 0, creature_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_motor_type_definition, &g_creature_type_definition },
    0, 0
};
static object_type_definition g_giant_type_definition = {
    "giant", 'gint', 0x3650, 416, 428, 132, 32, 2, &giant_mover_definition_data,
    0, 0, 0, 0, 0, 0,
    0, giant_new, object_place_cast<s_scenario_giant, giant_place>, 0, 0, 0,
    giant_update, 0, 0, 0, giant_compute_function_value,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    giant_preprocess_node_orientations, 0, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_motor_type_definition, &g_unit_type_definition, &g_giant_type_definition },
    0, 0
};
static object_type_definition g_effect_scenery_type_definition = {
    "effect scenery", 'efsc', 0x164, 440, 452, 84, 512, -1, 0,
    0, 0, 0, 0, object_type_noop_object, 0,
    0, object_type_new_true, object_type_noop_place, 0, 0, object_type_noop_object,
    object_type_update_true, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0x00000000UL,
    0, 0, 0, 0, 0, 0,
    0, object_type_noop_matrix, 0, 0, 0, object_type_noop_object,
    { &g_object_type_definition, &g_effect_scenery_type_definition },
    0, 0
};

object_type_definition *object_type_definitions[14] = {
    &g_biped_type_definition,
    &g_vehicle_type_definition,
    &g_weapon_type_definition,
    &g_equipment_type_definition,
    &g_terminal_type_definition,
    &g_projectile_type_definition,
    &g_scenery_type_definition,
    &g_machine_type_definition,
    &g_control_type_definition,
    &g_sound_scenery_type_definition,
    &g_crate_type_definition,
    &g_creature_type_definition,
    &g_giant_type_definition,
    &g_effect_scenery_type_definition
};
#else
extern "C" object_type_definition retail_73d318, retail_73d410, retail_73d620, retail_73d728, retail_73de08, retail_73d820, retail_73d920,
    retail_73dd00, retail_73df00, retail_73da18, retail_73db10, retail_73dff8, retail_73e0f0, retail_73e1e8;
object_type_definition *object_type_definitions[14] = {
 &retail_73d318, &retail_73d410,
 &retail_73d620, &retail_73d728,
 &retail_73de08, &retail_73d820,
 &retail_73d920, &retail_73dd00,
 &retail_73df00, &retail_73da18,
 &retail_73db10, &retail_73dff8,
 &retail_73e0f0, &retail_73e1e8
};
#endif


static __forceinline long object_type_from_group_tag(unsigned long group_tag) {
 long result = -1;
 for (long type = 0; type < k_object_types_count; type++) {
  object_type_definition *definition = object_type_definition_get((e_object_type)type);
  if (definition->group_tag == group_tag) { result = type; break; }
 }
 return result;
}
static __forceinline long object_type_from_definition_index(long definition_index) {
 unsigned long group_tag = tag_get_group_tag(definition_index);
 return object_type_from_group_tag(group_tag);
}
static __forceinline unsigned long object_types_flag(long bit) { return 1UL << bit; }
void object_types_initialize() {
 object_type_definition **link = &first_object_type_definition;
 for (long type = 0; type < k_object_types_count; type++) {
  object_type_definition *definition = object_type_definition_get((e_object_type)type);
  *link = definition;
  link = &definition->next;
  for (short part_index = 0; (unsigned short)part_index < 16; part_index++) {
   object_type_definition *part = definition->part_definitions[part_index];
   if (!part) break;
   definition->deleted_object_type_mask |= part->deleted_object_type_mask;
   if (!part->next) {
    *link = part;
    link = &part->next;
   }
  }
 }
 *link = 0;
 for (object_type_definition *definition = first_object_type_definition; definition; definition = definition->next) {
  if (definition->initialize) definition->initialize();
 }
 g_object_types_with_deleted_object_handlers_mask = 0;
 g_object_types_with_deleted_player_handlers_mask = 0;
 for (long type = 0; type < k_object_types_count; type++) {
  object_type_definition *definition = object_type_definition_get((e_object_type)type);
  if (definition->handle_deleted_object)
      g_object_types_with_deleted_object_handlers_mask |= object_types_flag(type);
  else
      g_object_types_with_deleted_object_handlers_mask &= ~object_types_flag(type);
  if (definition->handle_deleted_player)
      g_object_types_with_deleted_player_handlers_mask |= object_types_flag(type);
  else
      g_object_types_with_deleted_player_handlers_mask &= ~object_types_flag(type);
  for (long part_index = 0; part_index < 16; part_index++) {
   object_type_definition *part = definition->part_definitions[part_index];
   if (part) {
    definition->deleted_object_type_mask |= part->deleted_object_type_mask;
    if (part->handle_deleted_object) g_object_types_with_deleted_object_handlers_mask |= object_types_flag(type);
    if (part->handle_deleted_player) g_object_types_with_deleted_player_handlers_mask |= object_types_flag(type);
   }
  }
 }
 for (long type = 0; type < k_object_types_count; type++) {
  object_type_definition *definition = object_type_definition_get((e_object_type)type);
  unsigned long bit = object_types_flag(type);
  definition->deleted_object_notification_mask = 0;
  for (long other = 0; other < k_object_types_count; other++) {
   if (object_type_definition_get((e_object_type)other)->deleted_object_type_mask & bit) definition->deleted_object_notification_mask |= object_types_flag(other);
  }
 }
}
bool object_type_update(long object_index) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 bool result = false;
 long count = 0;
 object_type_definition *types[16];
 for (short type_index = 0; definition->part_definitions[type_index] && count < 16; type_index++) {
  types[count++] = definition->part_definitions[type_index];
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_update) result |= type->datum_update(object_index);
 }
 for (short type_index = (short)(count - 1); type_index >= 0; type_index--) {
  if (types[type_index]->datum_post_update) result |= types[type_index]->datum_post_update(object_index);
 }
 return result;
}
bool object_type_compute_function_value(long object_index, long function, long function_owner_tag_index, float *value, bool *active, bool *deterministic) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 bool result = false;
 *value = 0.0f;
 *active = false;
 for (long type_index = 0; !result && definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_compute_function_value) result = type->datum_compute_function_value(object_index, function, function_owner_tag_index, value, active, deterministic);
 }
 if (!result) {
  *value = 0.0f;
  *active = false;
 }
 return result;
}
void object_type_fix_transform(long object_index, real_point3d *position, real_vector3d *forward, real_vector3d *up) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 for (long type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_fix_transform) type->datum_fix_transform(object_index, position, forward, up);
 }
}
void object_type_fix_transform_from_physics(long object_index, real_matrix4x3 *world_matrix) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 for (long type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_fix_transform_from_physics) type->datum_fix_transform_from_physics(object_index, world_matrix);
 }
}
void object_type_delete(long object_index) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition=object_type_definition_get(object_data->object_identifier.get_type());
 for(short type_index=0;definition->part_definitions[type_index];type_index++) {
  object_type_definition *type_definition=definition->part_definitions[type_index];
  if(type_definition->datum_delete && object_data->types_created.test(type_index)) {
   type_definition->datum_delete(object_index);
   object_data->types_created.set(type_index,false);
  }
 }
}
void object_type_adjust_placement(object_placement_data *placement) {
 long type = object_type_from_definition_index(placement->definition_index);
 if (type != -1) {
  object_type_definition *definition = object_type_definition_get((e_object_type)type);
  for (short type_index = 0; definition->part_definitions[type_index]; type_index++) {
   object_type_definition *type_definition = definition->part_definitions[type_index];
   if (type_definition->datum_adjust_placement) type_definition->datum_adjust_placement(placement);
  }
 }
}
bool object_type_new(long object_index, object_placement_data *placement, bool *out_of_memory) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 bool success = true;
 object_data->types_created.clear();
 for (short type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type_definition = definition->part_definitions[type_index];
  if (type_definition->datum_new) {
   object_data->types_created.set(type_index, success);
   success = success && type_definition->datum_new(object_index, placement, out_of_memory);
  }
 }
 return success;
}
void object_type_place(long object_index,const s_scenario_object_datum *scenario_object) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition=object_type_definition_get(object_data->object_identifier.get_type());
 for (short type_index=0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type=definition->part_definitions[type_index];
  if (type->datum_place) type->datum_place(object_index,scenario_object);
 }
}
void object_type_unplace(long object_index) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 for (short type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_unplace) type->datum_unplace(object_index);
 }
}
void object_type_preprocess_node_orientations(long object_index, const c_static_flags<255> *node_mask, long node_orientation_count,
    real_orientation *node_orientations) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 for (short type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_preprocess_node_orientations) type->datum_preprocess_node_orientations(object_index, node_mask, node_orientation_count, node_orientations);
 }
}
// @rdata 0x8202496c
static const float k_object_types_ratio_epsilon = 0.0001f;
// @address 0x311db8 object_type_preprocess_node_orientations
extern "C" void object_type_preprocess_node_orientations(const c_interpolator_control *control, long node_count,
    const c_static_flags<255> *flags, const real_orientation *orientations, real_orientation *result_orientations)
{
 const real_orientation *orientation = orientations;
 if (control->enabled())
 {
  float ratio = control->get_ratio();
  if (fabsf(ratio - 1.0f) >= k_object_types_ratio_epsilon)
  {
   for (short node_index = 0; node_index < node_count; node_index++, orientation++, result_orientations++)
   {
    if (!flags || flags->test(node_index))
     orientations_interpolate(orientation, result_orientations, ratio, result_orientations);
   }
  }
 }
}

void object_type_fix_transform_to_physics(long object_index, real_matrix4x3 *world_matrix) {
 object_datum *object_data = OBJECT_GET(object_index, object_datum, _object_mask_all);
 object_type_definition *definition = object_type_definition_get(object_data->object_identifier.get_type());
 for (long type_index = 0; definition->part_definitions[type_index]; type_index++) {
  object_type_definition *type = definition->part_definitions[type_index];
  if (type->datum_fix_transform_to_physics) type->datum_fix_transform_to_physics(object_index, world_matrix);
 }
}
