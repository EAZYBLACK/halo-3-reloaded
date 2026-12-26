#ifndef GAME_GAME_ENGINE_SANDBOX_DEPENDENCIES_H
#define GAME_GAME_ENGINE_SANDBOX_DEPENDENCIES_H

#include "math/real_math_types.h"
#include "game/map_variant_object_properties_types.h"

class c_map_variant;
// values of s_simulation_queue_sandbox_event_data::type
enum e_sandbox_queue_event_type
{
    _sandbox_event_create_object = 0,
    _sandbox_event_delete_object,
    _sandbox_event_switch_mode,
    _sandbox_event_grab_object,
    _sandbox_event_drop_object,
    _sandbox_event_edit_properties,
    _sandbox_event_edit_budget,
    _sandbox_event_change_gametype,
    k_number_of_sandbox_event_types
};

struct s_simulation_queue_sandbox_event_data {
  long type;
  long object_definition_index;
  long map_variant_index;
  long player_absolute_index;
  float throw_force;
  unsigned char quota_min;
  unsigned char quota_max;
  real_point3d position;
  long selected_gametype;
  s_variant_multiplayer_object_properties_definition properties;
};

typedef char sandbox_editor_action_size[(sizeof(s_simulation_queue_sandbox_event_data) == 0x40) ? 1 : -1];
typedef char sandbox_editor_action_properties_offset[(offsetof(s_simulation_queue_sandbox_event_data, properties) == 0x28) ? 1 : -1];
typedef char sandbox_editor_action_position_offset[(offsetof(s_simulation_queue_sandbox_event_data, position) == 0x18) ? 1 : -1];
union real_vector3d;

#if !defined(_XBOX) || defined(__clang__)
extern "C" void object_physics_dynamic_force(long object_index, unsigned char enable);
#else
extern "C" int object_physics_dynamic_force(...);
#endif
extern "C" void simulation_queue_sandbox_event_insert(s_simulation_queue_sandbox_event_data *event_data);
extern "C" void object_update_soft_ceiling(long object_index, const real_vector3d *position);

// Window manager the sandbox engine reads.
class c_window_manager;
extern "C" c_window_manager g_window_manager;

#endif // GAME_GAME_ENGINE_SANDBOX_DEPENDENCIES_H
