#ifndef AI_SQUAD_GROUP_DATUM_H
#define AI_SQUAD_GROUP_DATUM_H

#include <stddef.h>

// squads_build_hierarchy reads the parent at +0x10 and child links at +4/+0xc.
struct squad_group_datum {          /* 0x24 */
    short identifier, highest_combat_status;
    long first_group_child_index;        /* heads the child list (squads_build_hierarchy) */
    long first_leaf_child_index;
    long next_sibling_index;         /* links the children of one parent */
    long parent_index;
    bool active;
    bool placed;
    bool enemy_visible;
    short current_count;
    short original_vitality;
    short prebattle_living_count;
    short current_in_combat_count;
    float current_strength_fraction;
};

typedef char squad_group_datum_size[(sizeof(squad_group_datum) == 0x24) ? 1 : -1];
typedef char squad_group_parent_offset[(offsetof(squad_group_datum, parent_index) == 0x10) ? 1 : -1];
typedef char squad_group_current_in_combat_count_offset[(offsetof(squad_group_datum, current_in_combat_count) == 0x1e) ? 1 : -1];

#endif
