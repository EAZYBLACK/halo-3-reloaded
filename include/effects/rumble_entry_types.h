#ifndef EFFECTS_RUMBLE_ENTRY_TYPES_H
#define EFFECTS_RUMBLE_ENTRY_TYPES_H

// One damage response asking for controller vibration.
struct player_rumble_impulse
{
    long damage_response_index;
    long class_index;
    float rumble_scale;
};

#endif // EFFECTS_RUMBLE_ENTRY_TYPES_H
