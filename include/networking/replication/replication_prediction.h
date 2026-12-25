#ifndef NETWORKING_REPLICATION_REPLICATION_PREDICTION_H
#define NETWORKING_REPLICATION_REPLICATION_PREDICTION_H

#include <stddef.h>
#include "math/real_math_types.h"

// These fields are read and written individually.
// This leaf lets prediction users share the records without importing motion.
struct s_player_prediction
{
    long predicted_entity_index, predicted_gamestate_index;
    unsigned char control_context_identifier;
    real_point3d position;
    real_vector3d forward, up, translational_velocity, angular_velocity;
};

struct s_player_predicted_aim_assist
{
    float primary_autoaim_level;
    float secondary_autoaim_level;
    long entity_index;
    long model_target_index;
    bool target_lead_vector_valid;
    bool only_target_lead_vector_valid;
    real_vector3d target_lead_vector;
};

typedef char player_prediction_size[(sizeof(s_player_prediction) == 0x48) ? 1 : -1];
typedef char player_prediction_position_offset[(offsetof(s_player_prediction, position) == 0xc) ? 1 : -1];
typedef char player_predicted_aim_assist_size[(sizeof(s_player_predicted_aim_assist) == 0x20) ? 1 : -1];
typedef char player_predicted_aim_assist_vector_offset[(offsetof(s_player_predicted_aim_assist, target_lead_vector) == 0x14) ? 1 : -1];

#endif // NETWORKING_REPLICATION_REPLICATION_PREDICTION_H
