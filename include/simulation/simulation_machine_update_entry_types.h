#ifndef SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H
#define SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H

#include "math/matrix_math_types.h"
#include "memory/data_types.h"

enum e_simulation_update_camera_type
{
    _simulation_update_camera_none,
    _simulation_update_camera_first_person,
    _simulation_update_camera_third_person_or_flying,
    k_simulation_update_camera_type_count,
    k_simulation_update_camera_type_bits = 2,
};

// The camera a film is watched through, when the film itself carries one (a clip's recorded camera).
struct s_simulation_camera_update {
    union {
        unsigned long words[9];
        struct {
            long camera_type;
            long target_absolute_player_index;
            real_point3d position;
            real_vector3d forward;
            bool zoomed;
        };
    };
};

typedef char simulation_camera_update_size[(sizeof(s_simulation_camera_update) == 0x24) ? 1 : -1];
typedef char simulation_camera_update_position_offset[(offsetof(s_simulation_camera_update, position) == 0x8) ? 1 : -1];

#endif // SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H
