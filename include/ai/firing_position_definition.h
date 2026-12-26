#ifndef AI_FIRING_POSITION_DEFINITION_H
#define AI_FIRING_POSITION_DEFINITION_H

#include <stddef.h>

#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"

// bits of firing_position_definition::flags
enum
{
    _firing_position_open_bit = 0,
    _firing_position_partial_bit,
    _firing_position_closed_bit,
    _firing_position_mobile_bit,
    _firing_position_wall_lean_bit,
    _firing_position_perch_bit,
    _firing_position_ground_bit,
    _firing_position_dynamic_cover_bit
};

// Firing-position tag entry.
// reads flags +0x10, the normal +0x1c and point.reference_frame().
struct firing_position_definition
{
    c_ai_point3d position;
    short flags;
    union { unsigned short posture_flags; short posture_flags_signed; };
    short area_index;
    short cluster_index;
    c_sector_ref sector_ref;
    real_euler_angles2d normal;
    float yaw;
};

typedef char firing_position_definition_size[(sizeof(firing_position_definition) == 0x28) ? 1 : -1];
typedef char firing_position_definition_flags_offset[(offsetof(firing_position_definition, flags) == 0x10) ? 1 : -1];
typedef char firing_position_definition_sector_ref_offset[(offsetof(firing_position_definition, sector_ref) == 0x18) ? 1 : -1];
typedef char firing_position_definition_normal_offset[(offsetof(firing_position_definition, normal) == 0x1c) ? 1 : -1];
typedef char firing_position_definition_yaw_offset[(offsetof(firing_position_definition, yaw) == 0x24) ? 1 : -1];

#endif // AI_FIRING_POSITION_DEFINITION_H
