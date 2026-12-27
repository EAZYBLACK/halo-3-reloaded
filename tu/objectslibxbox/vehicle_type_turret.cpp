// objectslibxbox/vehicle_type_turret.obj: from the records 0xd7948 0xd7a80 0xd7c60 0xd7d58
// @flags /TP /O2 /Oc
#include "memory/data_types.h"
#include <math.h>
#include "game/game_globals_storage.h"
#include "game/game_time_types.h"
#include "game/game_time_access.h"
#include "game/game_time_inline.h"
#include "game/player_types.h"

#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "items/weapons.h"
#include "scenario/scenario_trigger_volumes.h"
#include "memory/data.h"
#include "objects/object_header.h"
#include "units/vehicle_type_turret.h"
#include "units/unit_facing.h"
#include "scenario/scenario.h"
#include "scenario/scenario_tag.h"
#include "objects/object_datum.h"
#include "units/vehicle_datum.h"
#include "objects/objects.h"

#include "math/real_math.h"
#include "math/real_math_types.h"

#include "cseries/cseries.h"
#include "cseries/bit_operations.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"

// @rdata 0x82024334
static const float k_turret_target_lost_timeout_seconds = 2.0f;
// @rdata 0x82022550
static const float k_turret_target_switch_scale = 1.1f;

// @address 0xe78d0 ?update_auto_target@c_vehicle_auto_turret@@QAAXJ@Z
void c_vehicle_auto_turret::update_auto_target(long vehicle_index)
{
    float rounding_half = 0.5f;
    if (m_target_time != NONE &&
        game_time_get() - m_target_time <=
            (long)((float)tls_game_time_globals()->tick_rate + rounding_half))
        return;

    float switch_scale = 0.0f;
    float best_weight = 0.0f;
    long best_target_index = NONE;
    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(tls_player_data());
    if (player_iterator.next()) {
        switch_scale = k_turret_target_switch_scale;
        do {
            player_datum *player = player_iterator.get_datum();
            if (player->unit_index != NONE) {
                float weight = score_target(vehicle_index, player->unit_index);
                if (weight > best_weight * switch_scale) {
                    best_weight = weight;
                    best_target_index = player->unit_index;
                }
            }
        } while (player_iterator.next());
    }

    if (m_target_index != NONE && best_target_index == NONE) {
        if (m_lost_time == NONE)
            m_lost_time = game_time_get();
        if (game_time_get() - m_lost_time <
            (long)(k_turret_target_lost_timeout_seconds * (float)tls_game_time_globals()->tick_rate + rounding_half)) {
            object_datum *target = (object_datum *)object_get_and_verify_type(m_target_index, NONE);
            const real_point3d *target_position = &target->bounding_sphere_center;
            if (m_volume_index == NONE || ::scenario_trigger_volume_test_point(m_volume_index, target_position))
                best_target_index = m_target_index;
        }
    }

    if (m_target_index != best_target_index) {
        m_target_index = best_target_index;
        m_target_time = game_time_get();
        m_range_time = NONE;
        m_lost_time = NONE;
    }
}

// @address 0xe7ab0 ?score_target@c_vehicle_auto_turret@@QAAMJJ@Z
float c_vehicle_auto_turret::score_target(long vehicle_index, long target_unit_index)
{
    long handle = m_volume_index;
    float result = 0.0f;
    object_datum *vehicle = (object_datum *)object_get_and_verify_type(vehicle_index, NONE);
    object_datum *target = (object_datum *)object_get_and_verify_type(target_unit_index, NONE);
    const real_point3d *point = &target->bounding_sphere_center;
    if (handle == -1) {
        float dz = 0.0f;
        float dx = vehicle->bounding_sphere_center.x - point->x;
        dz = vehicle->bounding_sphere_center.z - point->z;
        float dy = vehicle->bounding_sphere_center.y - point->y;
        float distance = dy * dy + (dx * dx + dz * dz);
        if (distance < 100.0f)
            result = 100.0f - distance;
    } else if (::scenario_trigger_volume_test_point((int)handle, point)) {
        float dz = 0.0f;
        float dx = vehicle->bounding_sphere_center.x - point->x;
        dz = vehicle->bounding_sphere_center.z - point->z;
        float dy = vehicle->bounding_sphere_center.y - point->y;
        result = dy * dy + (dx * dx + dz * dz);
    }
    return result;
}

// Five degrees in radians through the codebase float factor (0x3c8efa35); the named
// shared constant is unusable here because referencing it forces this double into .data.
// @rdata 0x820599c8
extern "C" {
const double k_turret_track_angle = 5.0 * 0.017453292f;
}

// @address 0xe7ba8 ?track_auto_target@c_vehicle_auto_turret@@QAAXJ@Z
void c_vehicle_auto_turret::track_auto_target(long vehicle_index)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    bool tracking = false;
    bool lost = false;

    if (m_target_index != NONE) {
        object_datum *target = (object_datum *)object_get_and_verify_type(m_target_index, NONE);
        real_point3d target_position = target->bounding_sphere_center;
        real_point3d aim_position;
        unit_get_aim_position(vehicle_index, &aim_position);
        real_vector3d aim_vector;
        vector_from_points3d(&aim_position, &target_position, &aim_vector);
        float distance = normalize3d(&aim_vector);

        if (distance < m_min_range)
            m_range_time = NONE;
        else if (m_range_time == NONE)
            m_range_time = game_time_get();

        if (m_alt_range != 0.0f && distance >= m_alt_range) {
            lost = true;
        } else if (m_alt_time != 0.0f && m_range_time != NONE &&
                   game_time_get() - m_range_time >
                       game_seconds_to_ticks_round(m_alt_time)) {
            lost = true;
        } else if (distance > m_min_range) {
            tracking = true;
        }

        if (distance > 0.0f) {
            vehicle_datum *unit = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
            long weapon_index = unit->unit.current_weapon_index != NONE ? unit->unit.weapon_object_indices[unit->unit.current_weapon_index] : NONE;
            if (weapon_index != NONE) {
                float time = weapon_estimate_time_to_target(weapon_index, lost != 0, distance);
                real_vector3d velocity;
                object_get_velocities(m_target_index, &velocity, 0);
                scale_vector3d(&velocity, time, &velocity);
                point_from_line3d(&target_position, &velocity, 1.0f, &target_position);
                vector_from_points3d(&aim_position, &target_position, &aim_vector);
                normalize3d(&aim_vector);
            }
            vehicle->vehicle.auto_aiming_vector = aim_vector;
            ::simulation_action_object_update(vehicle_index, FLAG(_simulation_vehicle_update_auto_turret_aiming_bit));
            float dot = dot_product3d(&aim_vector, &vehicle->unit.aiming_vector);
            if (dot < (float)cos(k_turret_track_angle)) {
                lost = false;
                tracking = false;
            }
        }
    }

    if (tracking) vehicle->vehicle.flags |= FLAG(_vehicle_auto_trigger_primary_bit); else vehicle->vehicle.flags &= ~FLAG(_vehicle_auto_trigger_primary_bit);
    if (lost) vehicle->vehicle.flags |= FLAG(_vehicle_auto_trigger_secondary_bit); else vehicle->vehicle.flags &= ~FLAG(_vehicle_auto_trigger_secondary_bit);
    ::simulation_action_object_update(vehicle_index, FLAG(_simulation_vehicle_update_auto_turret_triggers_bit));
}

// @address 0xe7798 ?control@c_vehicle_auto_turret@@QAA_NJ@Z
bool c_vehicle_auto_turret::control(long vehicle_index)
{
    bool result = false;
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    do {
        if (!bit_test(vehicle->vehicle.flags, _vehicle_auto_turret_bit))
            break;
        bool skip_update = false;
        if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
            skip_update = true;
        if (!skip_update) {
            if (m_volume_index != NONE && (m_volume_index < 0 || m_volume_index >= global_scenario->trigger_volumes.count)) {
                m_volume_index = NONE;
                vehicle->vehicle.flags &= ~FLAG(_vehicle_auto_turret_bit);
                break;
            }
            update_auto_target(vehicle_index);
            track_auto_target(vehicle_index);
        }
        unsigned short flags = vehicle->vehicle.flags;
        SET_BIT(vehicle->unit.control_flags, _unit_control_primary_weapon_primary_trigger_bit, bit_test(flags, _vehicle_auto_trigger_primary_bit));
        SET_BIT(vehicle->unit.control_flags, _unit_control_primary_weapon_secondary_trigger_bit, bit_test(flags, _vehicle_auto_trigger_secondary_bit));
        unit_set_aiming_vectors(vehicle_index, &vehicle->vehicle.auto_aiming_vector, &vehicle->vehicle.auto_aiming_vector);
        result = true;
    } while (0);
    return result;
}
