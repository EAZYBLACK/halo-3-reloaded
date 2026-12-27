#ifndef AI_SPECIAL_MOVEMENT_TYPES_H
#define AI_SPECIAL_MOVEMENT_TYPES_H

class c_recent_obstacle;

// bits of special_movement::jump_height_flags
enum
{
    _jump_height_down_bit = 0,
    _jump_height_step_bit,
    _jump_height_crouch_bit,
    _jump_height_stand_bit,
    _jump_height_storey_bit,
    _jump_height_tower_bit
};

// bits of special_movement::hint_type_flags, character_movement_properties::movement_hint_flags
enum
{
    _movement_hint_vault_step_bit = 0,
    _movement_hint_vault_crouch_bit,
    _movement_hint_mount_step_bit = 5,
    _movement_hint_mount_crouch_bit,
    _movement_hint_mount_stand_bit,
    _movement_hint_hoist_step_bit = 10,
    _movement_hint_hoist_crouch_bit,
    _movement_hint_hoist_stand_bit
};

// What an actor may do to get past obstacles, filled by actor_special_movement_new (actor_moving.cpp) from the
// character's movement block and style, and read by the obstacle and path code.
struct special_movement
{
    unsigned long flags;                     // allowed hint-type bits (March: "k_hint_type_count < 32")
    unsigned long hint_type_flags;                 // character movement block movement hints
    long jump_height_flags;                            // (1 << jump height) - 1 (March: k_jump_height_count)
    bool jump_infinite;
    short ignore_size;
    short swipable_size;
    short leapable_size_min;
    short leapable_size_max;
    c_recent_obstacle *recent_obstacles;          // &actor->recent_obstacles
};

typedef char special_movement_size[(sizeof(void *) != 4 || sizeof(special_movement) == 0x1c) ? 1 : -1];

#endif // AI_SPECIAL_MOVEMENT_TYPES_H
