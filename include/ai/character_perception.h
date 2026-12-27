#ifndef AI_CHARACTER_PERCEPTION_H
#define AI_CHARACTER_PERCEPTION_H

#include <stddef.h>

// The selected perception block has a 0x2c stride in character_definitions.cpp.
// These fields combine the distance, frustum, hearing and awareness readers.
struct character_perception_properties
{
    long flags;
    float maximum_vision_distance;
    float central_vision_angle;
    float maximum_vision_angle;
    float peripheral_vision_angle;
    float peripheral_distance;
    float hearing_distance;
    float notice_projectile_chance;
    float notice_vehicle_chance;
    float awareness_time;
    float first_acknowledgement_surprise_distance; // actor_stimulus_surprise reads +0x28
};
typedef char character_perception_size[(sizeof(character_perception_properties) == 0x2c) ? 1 : -1];
typedef char character_perception_awareness_time_offset[(offsetof(character_perception_properties, awareness_time) == 0x24) ? 1 : -1];

// Character perception block selected by the actor's perception mode.
// Defined in tu/ailibxbox/character_definitions.cpp.
extern "C" character_perception_properties *actor_perception_properties_get(int actor_index);

#endif // AI_CHARACTER_PERCEPTION_H
