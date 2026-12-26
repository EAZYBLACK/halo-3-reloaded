#ifndef UNITS_VEHICLE_ENGINE_H
#define UNITS_VEHICLE_ENGINE_H

#include <stddef.h>
#include "tag_files/tag_types.h"

// Note: "toruqe" is the established spelling used by this interface; keep it as is.
struct s_toruqe_curve_definition
{
    float min_torque;
    float max_torque;
    float peak_torque_scale;
    float past_peak_torque_exponent;
    float torque_at_max_angular_velocity;
    float torque_at_2x_max_angular_velocity;
};

struct s_vehicle_gear_definition
{
    s_toruqe_curve_definition curves[2];
    float minimum_time_above_threshold_to_upshift;
    float up_shift_engine_scale;
    float gear_ratio;
    float minimum_time_below_threshold_to_downshift;
    float down_shift_engine_scale;
};

struct s_vehicle_engine_definition
{
    float engine_moment;
    float engine_max_angular_velocity;
    s_tag_block gears;
    s_tag_reference gear_shift_sound;
};

#if !defined(_WIN64) && !defined(__LP64__)
typedef char vehicle_torque_curve_size[(sizeof(s_toruqe_curve_definition) == 0x18) ? 1 : -1];
typedef char vehicle_gear_definition_size[(sizeof(s_vehicle_gear_definition) == 0x44) ? 1 : -1];
typedef char vehicle_gear_ratio_offset[(offsetof(s_vehicle_gear_definition, gear_ratio) == 0x38) ? 1 : -1];
typedef char vehicle_engine_definition_size[(sizeof(s_vehicle_engine_definition) == 0x24) ? 1 : -1];
typedef char vehicle_engine_gears_offset[(offsetof(s_vehicle_engine_definition, gears) == 8) ? 1 : -1];
typedef char vehicle_engine_shift_sound_offset[(offsetof(s_vehicle_engine_definition, gear_shift_sound) == 0x14) ? 1 : -1];
#endif

// values of s_vehicle_engine::gear, s_vehicle_engine::desired_gear
enum e_vehicle_gear
{
    _vehicle_gear_none = -2,
    _vehicle_gear_parking,
    _vehicle_gear_reverse,
    _vehicle_gear_1st
};

// March vehicle_engine_reset clears 20 bytes and initializes gear at 0xc and desired_gear at 0xd.
// The leading words hold throttle, rpm and load torque, followed by gears and shift timing counters.
struct s_vehicle_engine
{
    float cruising_to_loaded_transition;
    float engine_angular_velocity;
    float torque_from_wheels;
    signed char gear;
    signed char desired_gear;
    unsigned char shift_counter;
    unsigned char clutch_in_ticks;
    unsigned char ticks_in_gear;
    unsigned char ticks_above_shift_threshold;
    unsigned char ticks_below_shift_threshold;
};

typedef char vehicle_engine_size[(sizeof(s_vehicle_engine) == 0x14) ? 1 : -1];
typedef char vehicle_engine_gear_offset[(offsetof(s_vehicle_engine, gear) == 0xc) ? 1 : -1];
typedef char vehicle_engine_shift_counter_offset[(offsetof(s_vehicle_engine, shift_counter) == 0xe) ? 1 : -1];
typedef char vehicle_engine_ticks_above_shift_threshold_offset[(offsetof(s_vehicle_engine, ticks_above_shift_threshold) == 0x11) ? 1 : -1];

// Functions defined in tu/objectslibxbox/vehicle_engine.cpp that other units call.

struct s_vehicle_engine;
struct s_vehicle_engine_definition;

float vehicle_engine_get_rpm_function_scale(const s_vehicle_engine *engine);
short vehicle_engine_get_desired_gear(const s_vehicle_engine *engine,const s_vehicle_engine_definition *engine_definition,float input_throttle,bool is_braking,
    bool has_driver,bool only_consider_parking_brake);
void vehicle_engine_update(long object_index, s_vehicle_engine *engine, const s_vehicle_engine_definition *engine_definition,
    float input_throttle, short desired_gear, bool is_braking);
float vehicle_get_torque_from_torque_curve_definition(const s_vehicle_engine_definition *engine_definition, float angular_velocity, const s_toruqe_curve_definition *torque_definition);

#endif // UNITS_VEHICLE_ENGINE_H
