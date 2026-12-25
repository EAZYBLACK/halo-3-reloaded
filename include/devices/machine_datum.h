#ifndef DEVICES_MACHINE_DATUM_H
#define DEVICES_MACHINE_DATUM_H
#include "devices/device_datum.h"
enum e_machine_flags
{
    _machine_does_not_operate_automatically_bit = 0,
    _machine_does_not_close_automatically_bit = 1,
    _machine_one_sided_bit = 2,
    _machine_one_sided_for_player_bit = 3,
    _machine_never_appears_locked_bit = 4,
    _machine_opened_by_melee_attack_bit = 5,
    _machine_in_motion_bit = 6,
    _machine_ignores_player_bit = 7
};
struct _machine_datum : _device_datum
{
    // This unit uses the nonvolatile object flags view; keep c_flags set codegen.
    __forceinline c_flags_no_init<e_object_data_flags, unsigned long, 32> &object_flag_bits()
    {
        return *(c_flags_no_init<e_object_data_flags, unsigned long, 32> *)&flags;
    }
    c_flags_no_init<e_machine_flags, unsigned long, 32> machine_flags;
    long door_open_ticks; // machine_update increments +0x22c while the door is open.
    short pathfinding_policy;
    short door_machine_first_portal_index;
    short door_machine_portal_index_count;
    short door_machine_portal_structure_bsp_index;
};
typedef char machine_datum_header_flags_offset[(offsetof(_machine_datum, machine_flags) == 0x228) ? 1 : -1];
typedef char machine_datum_door_open_ticks_offset[(offsetof(_machine_datum, door_open_ticks) == 0x22c) ? 1 : -1];
typedef char machine_datum_pathfinding_offset[(offsetof(_machine_datum, door_machine_first_portal_index) == 0x232) ? 1 : -1];
#endif
