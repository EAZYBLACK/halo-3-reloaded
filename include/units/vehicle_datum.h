#ifndef UNITS_VEHICLE_DATUM_H
#define UNITS_VEHICLE_DATUM_H

#include <stddef.h>

#include "units/unit_types.h"
#include "units/vehicle_type_component.h"
#include "ai/sector_ref.h"
#include "animations/animation_id.h"

// March vehicle_reset: c_flags_no_init<e_vehicle_flags, unsigned short, 10>.
enum e_vehicle_flags
{
    _vehicle_blurred_bit = 0,
    _vehicle_e_brake_blurred_bit,
    _vehicle_hovering_bit,
    _vehicle_control_jump_bit,
    _vehicle_control_boost_bit,
    _vehicle_upending_bit,
    _vehicle_suspension_uninitialized_bit,
    _vehicle_auto_turret_bit,
    _vehicle_auto_trigger_primary_bit,
    _vehicle_auto_trigger_secondary_bit
};

// values of _vehicle_datum::upending_type
enum
{
    _vehicle_not_upending = 0,
    _vehicle_upending_along_back,
    _vehicle_upending_along_forward,
    _vehicle_upending_along_left,
    _vehicle_upending_along_right,
    NUMBER_OF_VEHICLE_UPENDING_TYPES
};

struct _vehicle_datum {
    __forceinline c_vehicle_type_alien_fighter *get_alien_fighter()
    {
        return type_component.get_type_alien_fighter();
    }
    union {
        unsigned short flags;
        c_flags_no_init<e_vehicle_flags, unsigned short, 10> m_flags;
    };
    unsigned char upside_down_on_ground_ticks;                        // grounded ticks spent upside down (vehicle_motor_program)
    unsigned char airborne_ticks;
    unsigned char upending_type;
    unsigned char upending_ticks;
    unsigned char on_ground_ticks;
    unsigned short slipping_wheels_bit_vector; // friction-point mask
    float mean_antigrav_fraction;
    union {
        char type_state[0x84];
        c_vehicle_type_component type_component;
        struct { char type_component_state[0x64]; unsigned char suspension_last_measurement[32]; };
    };                                  // (vehicle-type component storage)
    unsigned char suspension[32];
    long last_physics_cache_update_time;                              // game time of the last friction-point query (havok_vehicle_physics)
    long squad_index;                                       // (squads.cpp)
    long next_vehicle_index;
    long starting_location_name;
    long bipeds_killed;                                           // (vehicle_reset)
    unsigned long disallowed_seats[2];                          // (ai_vehicle_reserve)
    long reserved_seats[128];                                 // 64 allied + 64 enemy actor indices
    long last_pathfinding_attempt_time;                                  // (vehicle_find_pathfinding_location)
    short pathfinding_structure_index;
    long pathfinding_surface_index;
    c_sector_ref pathfinding_sector;
    long pathfinding_instanced_geometry_index;
    long pathfinding_object_index;
    unsigned long pathfinding_bsp_reference;
    real_point3d pathfinding_point;
    long last_known_animation_graph_index;
    c_animation_id impulse_ids[4];
    c_animation_id acceleration_animation_id[3];
    float driver_force_position;
    float driver_force_scale;
    real_vector3d auto_aiming_vector;
    real_point3d last_soft_ceiling_update_position;
    object_header_block_reference vehicle_physics_cache;                    // (vehicle_new allocates this block)
};

struct vehicle_datum {
    object_datum object;
    _unit_datum unit;
    _vehicle_datum vehicle;
};

typedef char vehicle_datum_size[(sizeof(vehicle_datum) == 0x784) ? 1 : -1];
typedef char vehicle_datum_type_state_offset[(offsetof(vehicle_datum, vehicle.type_state) == 0x458) ? 1 : -1];
typedef char vehicle_datum_mean_antigrav_fraction_offset[(offsetof(vehicle_datum, vehicle.mean_antigrav_fraction) == 0x454) ? 1 : -1];
typedef char vehicle_datum_offset_unit[(offsetof(vehicle_datum, unit) == 0x160) ? 1 : -1];
typedef char vehicle_datum_offset_vehicle[(offsetof(vehicle_datum, vehicle) == 0x448) ? 1 : -1];
typedef char vehicle_datum_offset_airborne_ticks[(offsetof(vehicle_datum, vehicle.airborne_ticks) == 0x44b) ? 1 : -1];
typedef char vehicle_datum_offset_on_ground_ticks[(offsetof(vehicle_datum, vehicle.on_ground_ticks) == 0x44e) ? 1 : -1];
typedef char vehicle_datum_offset_slipping_wheels_bit_vector[(offsetof(vehicle_datum, vehicle.slipping_wheels_bit_vector) == 0x450) ? 1 : -1];
typedef char vehicle_datum_offset_squad[(offsetof(vehicle_datum, vehicle.squad_index) == 0x500) ? 1 : -1];
typedef char vehicle_datum_offset_vehicle_physics_cache[(offsetof(vehicle_datum, vehicle.vehicle_physics_cache) == 0x780) ? 1 : -1];
typedef char vehicle_datum_offset_disallowed_seats[(offsetof(vehicle_datum, vehicle.disallowed_seats) == 0x510) ? 1 : -1];
typedef char vehicle_datum_offset_reserved_seats[(offsetof(vehicle_datum, vehicle.reserved_seats) == 0x518) ? 1 : -1];

typedef char vehicle_upending_type_offset[(offsetof(vehicle_datum, vehicle.upending_type) == 0x44c) ? 1 : -1];
typedef char vehicle_upending_ticks_offset[(offsetof(vehicle_datum, vehicle.upending_ticks) == 0x44d) ? 1 : -1];
typedef char vehicle_upside_down_on_ground_ticks_offset[(offsetof(vehicle_datum, vehicle.upside_down_on_ground_ticks) == 0x44a) ? 1 : -1];
typedef char vehicle_last_physics_cache_update_time_offset[(offsetof(vehicle_datum, vehicle.last_physics_cache_update_time) == 0x4fc) ? 1 : -1];
typedef char vehicle_pathfinding_surface_index_offset[(offsetof(vehicle_datum, vehicle.pathfinding_surface_index) == 0x720) ? 1 : -1];
typedef char vehicle_pathfinding_instanced_geometry_index_offset[
    (offsetof(vehicle_datum, vehicle.pathfinding_instanced_geometry_index) == 0x728) ? 1 : -1];
typedef char vehicle_pathfinding_bsp_reference_offset[(offsetof(vehicle_datum, vehicle.pathfinding_bsp_reference) == 0x730) ? 1 : -1];

typedef char vehicle_suspension_offset[(offsetof(vehicle_datum, vehicle.suspension_last_measurement) == 0x4bc) ? 1 : -1];
typedef char vehicle_suspension_offset[(offsetof(vehicle_datum, vehicle.suspension) == 0x4dc) ? 1 : -1];
typedef char vehicle_driver_force_position_offset[(offsetof(vehicle_datum, vehicle.driver_force_position) == 0x760) ? 1 : -1];
typedef char vehicle_driver_force_scale_offset[(offsetof(vehicle_datum, vehicle.driver_force_scale) == 0x764) ? 1 : -1];

#endif // UNITS_VEHICLE_DATUM_H
