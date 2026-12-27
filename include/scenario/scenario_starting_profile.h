#ifndef SCENARIO_SCENARIO_STARTING_PROFILE_H
#define SCENARIO_SCENARIO_STARTING_PROFILE_H

#include "tag_files/tag_types.h"
#include <stddef.h>

// A starting weapon entry with loaded and reserve round counts.
struct starting_weapon_info
{
    s_tag_reference weapon;
    unsigned short rounds_loaded;
    unsigned short rounds_total;
};
struct scenario_starting_profile
{
    char name[32];
    float starting_health_damage;
    float starting_shield_damage;
    starting_weapon_info starting_weapons[2];
    unsigned char starting_grenade_counts[4];
};
typedef char scenario_starting_profile_grenades_offset[(offsetof(scenario_starting_profile, starting_grenade_counts) == 0x50) ? 1 : -1];
typedef char scenario_starting_profile_size[(sizeof(scenario_starting_profile) == 0x54) ? 1 : -1];

#endif
