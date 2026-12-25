#ifndef SCENARIO_SCENARIO_MAP_VARIANT_H
#define SCENARIO_SCENARIO_MAP_VARIANT_H

#include "objects/object_type_enums.h"

// Functions defined in tu/blamlibxbox/scenario_map_variant.cpp.

class c_bitstream;
class c_map_variant;

extern "C" unsigned __int64 map_variant_get_unique_id(const c_map_variant *variant);
void map_variant_show_helpers(c_map_variant *map_variant, bool show_em);
extern "C" void map_variant_process_attachment_for_all_scenario_objects(c_map_variant *map_variant);
void map_variant_validate_for_object_objective_games(c_map_variant *map_variant, long game_engine);
extern "C" void map_variant_quantize(c_map_variant *map_variant);
extern "C" unsigned char map_variant_decode(c_map_variant *map_variant, c_bitstream *packet);

union real_point3d;
union real_vector3d;
struct s_map_variant_object_simulation_decode_state;
struct s_map_variant_object_simulation_state;
struct s_scenario_multiplayer_object_properties;
struct s_scenario_multiplayer_object_properties;
struct s_variant_multiplayer_object_properties_definition;

extern "C" void apply_map_variant_multiplayer_object_properties_to_scenario_object_properties(const s_variant_multiplayer_object_properties_definition *properties,
	s_scenario_multiplayer_object_properties *placement);
extern "C" long map_variant_get_map_variant_index_for_definition_index(c_map_variant *map_variant, long definition_index);
extern "C" bool map_variant_lossily_compare_to(c_map_variant *map_variant, c_map_variant *other);
extern "C" const s_scenario_multiplayer_object_properties *map_variant_get_object_scenario_multiplayer_properties(c_map_variant *map_variant, long map_variant_index);
extern "C" bool map_variant_build_simulation_update(c_map_variant *map_variant, long chunk_index, unsigned long *update_mask,
	long state_data_size, s_map_variant_object_simulation_state *state_data);
extern "C" void map_variant_handle_local_physics_attachment(c_map_variant *map_variant, long map_variant_index);
extern "C" void map_variant_get_variant_object_spawn_location(c_map_variant *map_variant, long map_variant_index, real_point3d *position,
	real_vector3d *forward, real_vector3d *up);
extern "C" void map_variant_handle_deleted_object(c_map_variant *map_variant, long object_index);
extern "C" bool map_variant_apply_simulation_update(c_map_variant *map_variant, long chunk_index, unsigned long update_mask,
	long state_data_size, const s_map_variant_object_simulation_decode_state *state_data);
void map_variant_create_helper_object(long map_variant_index);
extern "C" bool map_variant_can_place_scenario_object(c_map_variant *map_variant, e_object_type object_type,
	long scenario_datum_index, s_variant_multiplayer_object_properties_definition *properties);
const s_scenario_multiplayer_object_properties *scenario_multiplayer_object_properties_try_and_get(e_object_type object_type, long scenario_datum_index);
extern "C" void map_variant_remove_scenario_object(c_map_variant *map_variant, e_object_type object_type,
	long scenario_index, const s_variant_multiplayer_object_properties_definition *properties);

#endif // SCENARIO_SCENARIO_MAP_VARIANT_H
