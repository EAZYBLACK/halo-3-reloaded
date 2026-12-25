#ifndef ITEMS_WEAPON_CONTROL_FLAGS_H
#define ITEMS_WEAPON_CONTROL_FLAGS_H

enum e_weapon_control_flags
{
    _weapon_control_power_toggle_bit = 0, // weapons toggles integrated_light_power while set; units maps control 22/27 onto it
    _weapon_control_primary_trigger_bit = 1,  // trigger_down[0]; barrel 0 fires while set
    _weapon_control_secondary_trigger_bit = 2,  // trigger_down[1]; barrel 1 fires while set
    _weapon_control_primary_predicted_trigger_bit = 3,  // trigger_held[0]
    _weapon_control_secondary_predicted_trigger_bit = 4,  // trigger_held[1]
    _weapon_control_user_busy_bit = 5,            // the weapon is busy (reload owner); units sets it from the reload-owner check
    _weapon_control_user_suppress_events_bit = 6,        // forces fire while set; units sets it from the player trigger ticks
    _weapon_control_zoomed_bit = 7,   // the trigger uses the secondary barrel; units sets it while zoomed
    _weapon_control_tertiary_weapon_bit = 8,  // trigger_down[2]; units maps control 31 onto it
    k_weapon_control_flags_count = 8
};

#endif
