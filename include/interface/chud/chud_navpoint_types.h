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

// values of s_chud_navpoint::icon_type
enum
{
    _chud_navpoint_icon_type_speaker = 0,
    _chud_navpoint_icon_type_dead_teammate,
    _chud_navpoint_icon_type_standing_by,
    _chud_navpoint_icon_type_target,
    _chud_navpoint_icon_type_destination,
    _chud_navpoint_icon_type_bomb,
    _chud_navpoint_icon_type_flag,
    _chud_navpoint_icon_type_skull,
    _chud_navpoint_icon_type_hill,
    _chud_navpoint_icon_type_vip,
    _chud_navpoint_icon_type_padlock,
    _chud_navpoint_icon_type_territory_1,
    _chud_navpoint_icon_type_territory_2,
    _chud_navpoint_icon_type_territory_3,
    _chud_navpoint_icon_type_territory_4,
    _chud_navpoint_icon_type_territory_5,
    _chud_navpoint_icon_type_territory_6,
    _chud_navpoint_icon_type_territory_7,
    _chud_navpoint_icon_type_territory_8,
    _chud_navpoint_icon_type_territory_9,
    k_chud_navpoint_icon_type_count
};

// values of s_chud_navpoint::arrow_type
enum
{
    _chud_navpoint_arrow_type_player = 0,
    _chud_navpoint_arrow_type_enemy,
    _chud_navpoint_arrow_type_objective,
    k_chud_navpoint_arrow_type_count
};

// values of s_chud_navpoint::color_type, c_chud_navpoint_manager::s_managed_navpoint::color_type
enum
{
    _chud_navpoint_color_type_normal = 0,
    _chud_navpoint_color_type_neutral,
    _chud_navpoint_color_type_enemy,
    _chud_navpoint_color_type_dead,
    k_chud_navpoint_color_type_count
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
