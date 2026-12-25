#ifndef AI_SWARM_SPAWNER_DEFINITION_H
#define AI_SWARM_SPAWNER_DEFINITION_H

#include "ai/swarm_spawner_types.h"

// Complete swarm spawner definition passed when spawning swarms.
struct swarm_spawner_definition
{
    s_swarm_spawner_reference reference;
    const real_matrix4x3 *local_transform;
    short node_index;
    short lifetime_ticks;
    float yaw_min, yaw_max, pitch_min, pitch_max;
    float velocity_min, velocity_max;
    float form_lifetime_min, form_lifetime_max;
    float time_between_min;
    float time_between_max;
};

typedef char swarm_spawner_definition_size[(sizeof(void *) != 4 || sizeof(swarm_spawner_definition) == 0x3c) ? 1 : -1];
typedef char swarm_spawner_definition_yaw_offset[(sizeof(void *) != 4 || offsetof(swarm_spawner_definition, yaw_min) == 0x14) ? 1 : -1];

#endif // AI_SWARM_SPAWNER_DEFINITION_H
