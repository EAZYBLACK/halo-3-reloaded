#ifndef AI_CHARACTER_SCARAB_PROPERTIES_H
#define AI_CHARACTER_SCARAB_PROPERTIES_H

// March character_definition_scarab_properties_get selects a 24-byte element.
// actor_type_scarab reads the first two distances; giant steering reads +8..+20.
struct character_scarab_properties
{
    float fighting_min_radius;
    float fighting_max_radius;
    float min_anticipated_aim_radius;
    float max_anticipated_aim_radius;
    float snap_forward_angle;
    float snap_forward_angle_max;
};
typedef char character_scarab_properties_size[(sizeof(character_scarab_properties) == 24) ? 1 : -1];

#endif
