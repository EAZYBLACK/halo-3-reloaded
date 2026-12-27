#ifndef PHYSICS_CHARACTER_PHYSICS_MOVE_OUTPUT_H
#define PHYSICS_CHARACTER_PHYSICS_MOVE_OUTPUT_H

#include "physics/havok_contact_point_reference.h"

// 16-byte result of a character physics move, consumed by the biped motor system.
struct s_character_physics_move_output_datum
{
    // bits of s_character_physics_move_output_datum::flags
    enum e_flag
    {
        _no_contact_with_ground_bit = 0,
        _landed_bit,
        _localized_physics_accepted_bit
    };

    bool flags_test(long bit) const { return (flags & (1UL << bit)) != 0; }
    void set_flag(long bit, bool value) { unsigned long mask = 1UL << bit; if (value) flags |= mask; else flags &= ~mask; }
    long localized_physics_in_use_object_index;
    unsigned long flags;
    s_havok_contact_point_reference ground;
    long bumped_object_index;
};

typedef char character_physics_move_output_size[(sizeof(s_character_physics_move_output_datum) == 16) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_MOVE_OUTPUT_H
