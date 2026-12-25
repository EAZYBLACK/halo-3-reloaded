#ifndef AI_CHARACTER_EVASION_PROPERTIES_H
#define AI_CHARACTER_EVASION_PROPERTIES_H
#include <stddef.h>

// Character tag block with evasion behavior settings.
struct character_evasion_properties
{
    float evasion_danger_threshold_attacking;
    float evasion_delay_timer;
    float evasion_chance;
    float evasion_proximity_threshold;
    float dive_retreat_chance;
};
typedef char character_evasion_properties_size[(sizeof(character_evasion_properties) == 20) ? 1 : -1];
typedef char character_evasion_properties_retreat_offset[(offsetof(character_evasion_properties, dive_retreat_chance) == 16) ? 1 : -1];
#endif
