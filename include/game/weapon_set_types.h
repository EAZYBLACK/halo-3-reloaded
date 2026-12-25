#ifndef GAME_WEAPON_SET_TYPES_H
#define GAME_WEAPON_SET_TYPES_H

#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"

enum e_weapon_set { _unit_weapon_set_primary, _unit_weapon_set_secondary, k_unit_weapon_set_count };

enum e_multiplayer_weapon_selection_name
{
    _multiplayer_weapon_selection_name_unchanged = 0x10387,
    _multiplayer_weapon_selection_name_random = 0x40003
};

struct s_weapon_set { int weapon_set_name; s_tag_block remaps; };

// One entry of s_weapon_set::remaps: the weapon selection to replace and its replacement.
struct s_weapon_set_remap { int placed_object_name; int replacement_object_name; };

typedef char weapon_set_remap_size[(sizeof(s_weapon_set_remap) == 8) ? 1 : -1];

#endif // GAME_WEAPON_SET_TYPES_H
