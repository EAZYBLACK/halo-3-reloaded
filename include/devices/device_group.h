#ifndef DEVICES_DEVICE_GROUP_H
#define DEVICES_DEVICE_GROUP_H

#include <stddef.h>

// bits of device_group_datum::flags
enum
{
    _device_group_can_change_only_once_bit = 0,
    _device_group_changed_once_bit,
    _device_group_runtime_bit
};

struct device_group_datum {
    unsigned short identifier;
    unsigned short flags;
    float desired_value;
    float initial_value;
};

typedef char device_group_datum_size[(sizeof(device_group_datum) == 12) ? 1 : -1];
typedef char device_group_datum_actual_offset[(offsetof(device_group_datum, desired_value) == 4) ? 1 : -1];
typedef char device_group_datum_desired_offset[(offsetof(device_group_datum, initial_value) == 8) ? 1 : -1];

#endif // DEVICES_DEVICE_GROUP_H
