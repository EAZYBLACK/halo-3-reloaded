#ifndef AI_PROP_STATE_H
#define AI_PROP_STATE_H

#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"

// AI prop actor state.
struct prop_state {
    long last_update_time;
    real_point3d body_position;
    real_point3d center_of_mass;
    real_vector3d velocity;
    union
    {
        real_vector3d aiming;
        real_point3d aiming_position;
    };
    s_location body_location;
    union {
        real_point3d head_position;
        struct {
            real_point2d head_position_xy;
            float height;
        };
    };
    long vehicle_index;
    union {
        c_sector_ref pathfinding_sector_ref;
        struct {
            short bsp_index;
            unsigned short sector_index;
        };
    };
    union {
        c_ai_point3d pathfinding_point;
        struct {
            long target[3];
            short s58;
            short s5a;
        };
    };
    long death_time;
    long posture;
    bool dead;
    bool noncombat;
    bool in_combat;
    bool fighting;
    bool shooting;
    bool flying;
    bool vehicle_gunner;
    bool dangerous_vehicle_driver;
    bool preferred_target;
    bool underwater;
    bool pathfinding_data_valid;
    char pad6f;
};

typedef char prop_state_size[(sizeof(prop_state) == 0x70) ? 1 : -1];

#endif // AI_PROP_STATE_H
