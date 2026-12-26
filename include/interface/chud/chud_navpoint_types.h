#ifndef INTERFACE_CHUD_CHUD_NAVPOINT_TYPES_H
#define INTERFACE_CHUD_CHUD_NAVPOINT_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

// bits of s_chud_navpoint::flags, c_chud_navpoint_manager::s_managed_navpoint::flags
enum
{
    _chud_navpoint_draw_offscreen_bit = 0,
    _chud_navpoint_standing_by_bit,
    _chud_navpoint_firing_bit,
    _chud_navpoint_taking_damage_bit,
    _chud_navpoint_speaking_bit,
    _chud_navpoint_name_bit,
    _chud_navpoint_show_on_motion_sensor_bit,
    _chud_navpoint_can_display_distance_bit
};

// March c_chud_navpoint_manager::submit_navpoint (836a1938) copies 44 bytes.
// The
// identifier may name a player, an object, or a territory; state selects color.
struct s_chud_navpoint
{
    long navpoint_identifier;
    long arrow_type;
    long icon_type;
    long color_type;
    unsigned long flags;
    float alpha;
    wchar_t navpoint_text[4];
    real_point3d position_worldspace;
};

typedef char chud_navpoint_size[(sizeof(s_chud_navpoint) == 0x2c) ? 1 : -1];
typedef char chud_navpoint_flags_offset[(offsetof(s_chud_navpoint, flags) == 0x10) ? 1 : -1];
typedef char chud_navpoint_navpoint_text_offset[(offsetof(s_chud_navpoint, navpoint_text) == 0x18) ? 1 : -1];
typedef char chud_navpoint_position_worldspace_offset[(offsetof(s_chud_navpoint, position_worldspace) == 0x20) ? 1 : -1];

#endif // INTERFACE_CHUD_CHUD_NAVPOINT_TYPES_H
