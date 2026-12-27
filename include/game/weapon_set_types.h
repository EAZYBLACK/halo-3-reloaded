#ifndef GAME_WEAPON_SET_TYPES_H
#define GAME_WEAPON_SET_TYPES_H

#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"

enum e_weapon_set { _unit_weapon_set_primary, _unit_weapon_set_secondary, k_unit_weapon_set_count };

struct s_weapon_set { int weapon_set_name; s_tag_block remaps; };

// One entry of s_weapon_set::remaps or s_multiplayer_vehicle_set::vehicle_remap_table: the object to replace and its replacement.
struct s_multiplayer_object_remap_entry { int placed_object_name; int replacement_object_name; };

typedef char multiplayer_object_remap_entry_size[(sizeof(s_multiplayer_object_remap_entry) == 8) ? 1 : -1];

#endif // GAME_WEAPON_SET_TYPES_H
