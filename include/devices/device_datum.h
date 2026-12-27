#ifndef DEVICES_DEVICE_DATUM_H
#define DEVICES_DEVICE_DATUM_H

#include <stddef.h>
#include "objects/object_datum.h"
#include "devices/device_animation_control.h"
#include "animations/mixing_board/channels/animation_channel.h"

// bits of _device_datum::device_flags
enum
{
    _device_position_reversed_bit = 0,
    _device_not_usable_bit,
    _device_animation_changed_bit,
    _device_animation_using_position_track,
    _device_animation_using_overlay_track,
    _device_position_track_animation_complete,
    _device_overlay_track_animation_complete,
    _device_force_update_bit,
    _device_can_move_bit
};

// Device state shared by machines, controls and terminals.
// Holds position and power/overlay animation controls with their channels.
struct _device_datum : object_datum
{
    unsigned long device_flags;
    long power_group_index;
    float power;
    float power_velocity;
    long position_group_index;
    float position;
    float position_velocity;
    short delay_ticks;
    short pad17e;
    s_device_animation_control position_track;
    s_device_animation_control overlay_track;
    c_animation_channel position_channel;
    c_animation_channel power_and_overlay_track_channel;
};

typedef char device_datum_animation_offset[(offsetof(_device_datum, animation) + offsetof(object_header_block_reference, offset) == 0x150) ? 1 : -1];
typedef char device_datum_flags_offset[(offsetof(_device_datum, device_flags) == 0x160) ? 1 : -1];
typedef char device_datum_position_offset[(offsetof(_device_datum, position) == 0x174) ? 1 : -1];
typedef char device_datum_position_track_offset[(offsetof(_device_datum, position_track) == 0x180) ? 1 : -1];
typedef char device_datum_overlay_control_offset[(offsetof(_device_datum, overlay_track) == 0x1a0) ? 1 : -1];
typedef char device_datum_position_channel_offset[(offsetof(_device_datum, position_channel) == 0x1c0) ? 1 : -1];
typedef char device_datum_overlay_channel_offset[(offsetof(_device_datum, power_and_overlay_track_channel) == 0x1f4) ? 1 : -1];
typedef char device_datum_size[(sizeof(_device_datum) == 0x228) ? 1 : -1];

#endif // DEVICES_DEVICE_DATUM_H
