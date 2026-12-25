#ifndef UNITS_VEHICLE_AUTO_CONTROL_H
#define UNITS_VEHICLE_AUTO_CONTROL_H

#include <stddef.h>

#include "objects/object_types.h"

// An automatic turret: what it is tracking, who it fires for, and the trigger volume and ranges it watches.
class c_vehicle_auto_turret
{
public:
    bool init(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index);
    bool control(long vehicle_index);
    void update_auto_target(long vehicle_index);
    void track_auto_target(long vehicle_index);
    float score_target(long vehicle_index, long target_unit_index);

    long m_target_index;
    long m_target_time;
    long m_range_time;
    long m_lost_time;
    s_damage_owner m_damage_owner;
    bool m_damage_owner_valid;
    long m_volume_index;
    float m_min_range;
    float m_alt_range;
    float m_alt_time;
};

typedef char vehicle_auto_turret_size[(sizeof(c_vehicle_auto_turret) == 0x30) ? 1 : -1];
typedef char vehicle_auto_turret_damage_owner_offset[(offsetof(c_vehicle_auto_turret, m_damage_owner) == 0x10) ? 1 : -1];
typedef char vehicle_auto_turret_damage_owner_valid_offset[(offsetof(c_vehicle_auto_turret, m_damage_owner_valid) == 0x1c) ? 1 : -1];
typedef char vehicle_auto_turret_volume_offset[(offsetof(c_vehicle_auto_turret, m_volume_index) == 0x20) ? 1 : -1];

#endif // UNITS_VEHICLE_AUTO_CONTROL_H
