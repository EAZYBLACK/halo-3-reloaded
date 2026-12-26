#ifndef ITEMS_ITEM_DEFINITIONS_H
#define ITEMS_ITEM_DEFINITIONS_H
#include "objects/object_definitions.h"
// bits of _item_definition::flags
enum e_item_definition_flags
{
    _item_always_maintains_z_up_bit = 0,
    _item_destroyed_by_explosions_bit,
    _item_antigravity_bit,
    _item_physics_model_based_collision_filter_bit
};

// Item fields for pickup and damage aftermath handling.
// Message IDs at +0x108..+0x124 are read by chud_post_action_response.
struct _item_definition {
    _object_definition object;
    unsigned long flags;
    char spare_after_flags[0x108 - 0xfc];
    long pickup_primary_message;
    long swap_primary_message;
    long pickup_secondary_message;
    long swap_secondary_message;
    long picked_up_message;
    long switch_to_message;
    long switch_to_from_ai_message;
    long notify_empty_message;
    char spare_before_detonation_damage_effect[0x144 - 0x128];
    s_tag_reference detonation_damage_effect;
    float detonation_delay_timer_lower_bound;
    float detonation_delay_timer_upper_bound;
    s_tag_reference detonating_effect;
    s_tag_reference detonation_effect;
    float item_scale_settings[10];
    float grounded_angular_damping;
    float grounded_linear_damping;
};
typedef char item_definition_damage_offset[(offsetof(_item_definition, detonation_damage_effect) == 0x144) ? 1 : -1];
typedef char item_definition_delay_offset[(offsetof(_item_definition, detonation_delay_timer_lower_bound) == 0x154) ? 1 : -1];
typedef char item_definition_effect_offset[(offsetof(_item_definition, detonating_effect) == 0x15c) ? 1 : -1];
typedef char item_definition_item_scale_settings_offset[(offsetof(_item_definition, item_scale_settings) == 0x17c) ? 1 : -1];
typedef char item_definition_damping_offset[(offsetof(_item_definition, grounded_linear_damping) == 0x1a8) ? 1 : -1];
typedef char item_pickup_primary_message_offset[(offsetof(_item_definition, pickup_primary_message) == 0x108) ? 1 : -1];
typedef char item_empty_message_offset[(offsetof(_item_definition, notify_empty_message) == 0x124) ? 1 : -1];
#endif
