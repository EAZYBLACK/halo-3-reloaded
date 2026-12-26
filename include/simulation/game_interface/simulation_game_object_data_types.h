#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_DATA_TYPES_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_DATA_TYPES_H

#include "math/real_math_types.h"
#include <stddef.h>

enum
{
    _simulation_object_update_dead_bit = 0,
    _simulation_object_update_position_bit,
    _simulation_object_update_forward_and_up_bit,
    _simulation_object_update_scale_bit,
    _simulation_object_update_translational_velocity_bit,
    _simulation_object_update_angular_velocity_bit,
    _simulation_object_update_body_vitality_bit,
    _simulation_object_update_shield_vitality_bit,
    _simulation_object_update_region_state_bit,
    _simulation_object_update_constraints_bit,
    _simulation_object_update_owner_team_bit,
    _simulation_object_update_parent_bit,
    _simulation_object_update_multiplayer_properties_bit,
    _simulation_object_update_map_variant_index_bit
};

struct s_simulation_object_creation_data
{
    long scenario_datum_index;
    short map_variant_index;
    bool object_respawned;
    bool object_is_respawned;
    long object_definition_index;
    long child_variant_index;
};

struct s_simulation_object_state_data
{
    real_point3d relative_position;
    real_vector3d forward;
    real_vector3d up;
    float scale;
    real_vector3d translational_velocity;
    real_vector3d angular_velocity;
    float body_vitality;
    bool body_stun_ticks_is_zero;
    float shield_vitality;
    bool shield_stun_ticks_is_zero;
    bool shield_charging;
    bool shield_depleted;
    bool dead;
    short owner_team_index;
    unsigned char region_count;
    unsigned char region_state[16];
    unsigned char constraint_count;
    unsigned short destroyed_constraints;
    unsigned short loosened_constraints;
    long parent_entity_index;
    long parent_gamestate_index;
    long parent_node_index;
    bool initial_attachment;
    real_point3d position_at_attachment_time;
    real_vector3d up_at_attachment_time;
    real_vector3d forward_at_attachment_time;
    unsigned short multiplayer_object_data_flags;
    short map_variant_index;
};

typedef char simulation_object_creation_data_size[(sizeof(s_simulation_object_creation_data) == 0x10) ? 1 : -1];
typedef char simulation_object_state_data_size[(sizeof(s_simulation_object_state_data) == 0xa0) ? 1 : -1];
typedef char simulation_object_state_parent_offset[(offsetof(s_simulation_object_state_data, parent_entity_index) == 0x68) ? 1 : -1];

#endif
