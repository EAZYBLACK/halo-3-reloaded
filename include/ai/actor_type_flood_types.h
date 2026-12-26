#ifndef INCLUDE_AI_ACTOR_TYPE_FLOOD_TYPES_H
#define INCLUDE_AI_ACTOR_TYPE_FLOOD_TYPES_H

#include <stddef.h>
#include "ai/squad_types.h"
#include "tag_files/tag_types.h"

extern "C" void actor_berserk(long actor_index, bool berserk, bool immediate);
extern "C" bool clump_actor_berserk_allowed(long index, long actor_index, long target_prop_index);
// bits of character_general_properties::flags
enum
{
    _character_general_swarm_bit = 0,
    _character_general_flying_bit,
    _character_general_dual_wields_bit,
    _character_general_gravemind_bit,
    _character_general_gravemind_chorus_bit,
    _character_general_dont_trade_weapons_bit,
    _character_general_dont_stow_weapons_bit,
    _character_general_hero_bit,
    _character_general_leader_independent_bit,
    _character_general_has_active_camo
};

struct character_general_properties {
    unsigned long flags;
    unsigned short type;
    short rank;
    short combat_positioning;
    float combat_max_dist_from_leader;
    float absolute_max_dist_from_leader;
    float scariness;
    short default_grenade_type;
    short behavior_tree_root;
};

struct style_definition
{
    char name[32];
    short status_decay_option;
    short attitude;
    unsigned long control_flags;
    s_style_flags behavior_flags;
    c_typed_tag_block<long> special_movement;
    s_tag_block behavior_names;
};

typedef char style_definition_movement_offset[(offsetof(style_definition, special_movement) == 0x44) ? 1 : -1];

typedef char behavior_flags_definition_behavior_flags_offset[(offsetof(style_definition, behavior_flags) == 0x28) ? 1 : -1];

typedef char character_general_combat_max_dist_from_leader_offset[(offsetof(character_general_properties, combat_max_dist_from_leader) == 0xc) ? 1 : -1];

typedef char character_general_scariness_offset[(offsetof(character_general_properties, scariness) == 0x14) ? 1 : -1];

typedef char character_general_properties_size[(sizeof(character_general_properties) == 0x1c) ? 1 : -1];
typedef char character_general_combat_positioning_offset[(offsetof(character_general_properties, combat_positioning) == 8) ? 1 : -1];
typedef char character_general_behavior_root_offset[(offsetof(character_general_properties, behavior_tree_root) == 0x1a) ? 1 : -1];
typedef char style_definition_size[(sizeof(style_definition) == 0x5c) ? 1 : -1];
typedef char style_definition_control_offset[(offsetof(style_definition, control_flags) == 0x24) ? 1 : -1];
typedef char style_definition_behavior_names_offset[(offsetof(style_definition, behavior_names) == 0x50) ? 1 : -1];

#endif
