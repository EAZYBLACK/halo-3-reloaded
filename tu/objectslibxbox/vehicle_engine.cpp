// objectslibxbox/vehicle_engine.obj: from the records 0x394b78 0x394c00 0x394d68 0x394f98
// @flags /TP /O2 /Oc
// @address 0x3aaa98 ?vehicle_engine_get_rpm_function_scale@@YAMPBUs_vehicle_engine@@@Z
// @address 0x3aac88 ?vehicle_engine_get_desired_gear@@YAFPBUs_vehicle_engine@@PBUs_vehicle_engine_definition@@M_N22@Z
#include <math.h>
#include "memory/tls_globals.h"
#include "tag_files/tag_types.h"
#include "sound/game_sound.h"
#include "units/vehicle_engine.h"
#include "units/bipeds.h"
#include "math/real_math.h"
#include "game/game_time_conversion.h"

const float k_fade_duration = 0.45f;
enum
{
 _vehicle_gear_none = -2,
 _vehicle_gear_neutral = -1,
 _vehicle_gear_reverse = 0,
 _vehicle_gear_first = 1,
};

static __forceinline float fade_elapsed(const s_vehicle_engine *fade)
{
  float ticks = fade->shift_counter;
  return ticks * tls_game_time_globals()->tick_length;
}

float vehicle_engine_get_rpm_function_scale(const s_vehicle_engine *fade)
{
  float result = k_real_one;
  if (fade_elapsed(fade) < k_fade_duration) {
    float t = fade_elapsed(fade) * (1.0f / 0.45f);
    float u;
    if (t < k_real_half)
      u = k_real_one - t * k_real_two;
    else
      u = (t - k_real_half) * k_real_two;
    result = (u + k_real_one) * k_real_half;
  }
  return result;
}

#define real_abs(x) ((x)>=0.0f ? (x) : -(x))
__forceinline float vehicle_engine_power(float x, float y) { return (float)pow(x, y); }
// @address 0x3aab20 ?vehicle_get_torque_from_torque_curve_definition@@YAMPBUs_vehicle_engine_definition@@MPBUs_toruqe_curve_definition@@@Z
float vehicle_get_torque_from_torque_curve_definition(
    struct s_vehicle_engine_definition const *engine, float rpm, struct s_toruqe_curve_definition const *curve)
{
 float rpm_fraction = curve->peak_torque_scale > 0.001f ? curve->peak_torque_scale : 0.001f;
 float peak_rpm = engine->engine_max_angular_velocity * rpm_fraction;
 float result = 0.0f;
 if (rpm < peak_rpm) {
  if (peak_rpm > 0.001f) {
   float slope = (curve->max_torque - curve->min_torque) / peak_rpm;
   float intercept = curve->min_torque;
   result = slope * rpm + intercept;
  } else result = 0.0f;
 } else if (rpm >= engine->engine_max_angular_velocity) {
  float slope = (curve->torque_at_2x_max_angular_velocity - curve->torque_at_max_angular_velocity) / engine->engine_max_angular_velocity;
  float intercept = curve->torque_at_max_angular_velocity - slope * engine->engine_max_angular_velocity;
  result = slope * rpm + intercept;
 } else {
  if (real_abs(engine->engine_max_angular_velocity - peak_rpm) > 0.0001f) {
   float slope = (curve->torque_at_max_angular_velocity - curve->max_torque) / (engine->engine_max_angular_velocity - peak_rpm);
   float intercept = curve->max_torque - peak_rpm * slope;
   if (real_abs(curve->max_torque) > 0.001f) {
    float multiplier = curve->max_torque;
    float fraction = (slope * rpm + intercept) / multiplier;
    if (fraction >= 0.0f && fraction <= 1.0f) fraction = vehicle_engine_power(fraction, curve->past_peak_torque_exponent);
    result = fraction * multiplier;
   } else result = 0.0f;
  } else result = 0.0f;
 }
 return result;
}

short vehicle_engine_get_desired_gear(const s_vehicle_engine *engine, const s_vehicle_engine_definition *engine_definition, float throttle,
    bool braking, bool airborne, bool locked)
{
 short desired=engine->gear;
 if (!(engine_definition->engine_max_angular_velocity<0.001f)) {
  float effective_throttle=braking ? 0.0f : throttle;
  float rpm=engine->engine_angular_velocity;
  float rpm_scale=PIN(rpm/engine_definition->engine_max_angular_velocity,0.0f,1.0f);
  if(effective_throttle==0.0f) {
   float neutral_delay=1.0f;
   if(rpm<0.25f*engine_definition->engine_max_angular_velocity || (!airborne && game_ticks_to_seconds((float)engine->ticks_in_gear)>neutral_delay)) desired=-1;
  } else if (!locked) {
   if(effective_throttle<0.0f) {
    if(!braking) desired=0;
   } else if(engine->gear<1) {
    if(!braking) desired=1;
   } else if(engine->gear>=0 && engine->gear<engine_definition->gears.count) {
    const s_vehicle_gear_definition *current_gear=&((const s_vehicle_gear_definition *)engine_definition->gears.address)[engine->gear];
    if(game_ticks_to_seconds((float)engine->ticks_above_shift_threshold)>current_gear->minimum_time_above_threshold_to_upshift && effective_throttle>=rpm_scale && rpm_scale>current_gear->up_shift_engine_scale)
     desired=(short)PIN(engine->gear+1,1,engine_definition->gears.count-1);
    if(game_ticks_to_seconds((float)engine->ticks_below_shift_threshold)>current_gear->minimum_time_below_threshold_to_downshift && rpm_scale<current_gear->down_shift_engine_scale)
     desired=(short)(desired<=0 ? 1 : PIN(engine->gear-1,1,engine_definition->gears.count-1));
   } else desired=-1;
  }
 }
 return desired;
}




static __forceinline float vehicle_get_gear_ratio(const s_vehicle_engine *engine, const s_vehicle_engine_definition *engine_definition, short gear_index)
{
 float ratio = 0.0f;
 if (gear_index != _vehicle_gear_neutral) {
  if (gear_index >= 0 && gear_index < engine_definition->gears.count)
   ratio = ((const s_vehicle_gear_definition *)engine_definition->gears.address)[gear_index].gear_ratio;
 } else
  ratio = 0.0f;
 return ratio;
}

static __forceinline float vehicle_engine_get_torque(
    const s_vehicle_engine *engine, const s_vehicle_engine_definition *engine_definition, short gear_index, float rpm)
{
 float torque = 0.0f;
 if (gear_index >= 0 && gear_index < engine_definition->gears.count) {
  const s_vehicle_gear_definition *gear_definition = &((const s_vehicle_gear_definition *)engine_definition->gears.address)[gear_index];
  float throttle_torque = vehicle_get_torque_from_torque_curve_definition(engine_definition, rpm, &gear_definition->curves[0]);
  float coast_torque = vehicle_get_torque_from_torque_curve_definition(engine_definition, rpm, &gear_definition->curves[1]);
  torque = (1.0f - engine->cruising_to_loaded_transition) * coast_torque + engine->cruising_to_loaded_transition * throttle_torque;
 }
 return torque;
}

static __forceinline bool vehicle_engine_shift(s_vehicle_engine *engine, signed char next_gear, short requested_gear)
{
 long pg = engine->gear;
 engine->gear = next_gear;
 engine->desired_gear = _vehicle_gear_none;
 engine->ticks_in_gear = 0;
 engine->ticks_above_shift_threshold = 0;
 engine->ticks_below_shift_threshold = 0;
 engine->clutch_in_ticks = 0;
 return pg != requested_gear;
}

// @address 0x3aaeb8 ?vehicle_engine_update@@YAXJPAUs_vehicle_engine@@PBUs_vehicle_engine_definition@@MF_N@Z
void vehicle_engine_update(long object_index, s_vehicle_engine *engine, const s_vehicle_engine_definition *engine_definition,
    float throttle, short requested_gear, bool clutch_disengaged)
{
 if (engine_definition->engine_max_angular_velocity > 0.001f) {
  if (engine->clutch_in_ticks != 0 || clutch_disengaged)
   throttle = 0.0f;
  float gear_ratio = vehicle_get_gear_ratio(engine, engine_definition, engine->gear);
  float rpm_scale = PIN(engine->engine_angular_velocity, -0.5f * engine_definition->engine_max_angular_velocity, 1.5f * engine_definition->engine_max_angular_velocity) / engine_definition->engine_max_angular_velocity;
  bool change_direction;
  if (requested_gear == _vehicle_gear_none || (requested_gear >= _vehicle_gear_first) == (engine->gear >= _vehicle_gear_first))
   change_direction = false;
  else
   change_direction = true;
  bool shifted = false;
  engine->cruising_to_loaded_transition += (throttle - rpm_scale) * (game_tick_length() / 0.022f);
  engine->cruising_to_loaded_transition = PIN(engine->cruising_to_loaded_transition, 0.0f, 1.0f);
  engine->shift_counter = MIN(engine->shift_counter + 1, 254);

  if (change_direction || (engine->gear == _vehicle_gear_neutral && requested_gear != engine->gear)) {
   shifted = vehicle_engine_shift(engine, (signed char)requested_gear, requested_gear);
  } else if (engine->desired_gear == _vehicle_gear_none && requested_gear == engine->gear) {
   engine->clutch_in_ticks = 0;
   engine->ticks_in_gear = MIN(engine->ticks_in_gear + 1, 255);
   if (engine->gear >= 0 && engine->gear < engine_definition->gears.count) {
    const s_vehicle_gear_definition *gear_definition = &((const s_vehicle_gear_definition *)engine_definition->gears.address)[engine->gear];
    if (rpm_scale > gear_definition->up_shift_engine_scale)
     engine->ticks_above_shift_threshold = MIN(engine->ticks_above_shift_threshold + 1, 255);
    else
     engine->ticks_above_shift_threshold = 0;
    if (rpm_scale < gear_definition->down_shift_engine_scale)
     engine->ticks_below_shift_threshold = MIN(engine->ticks_below_shift_threshold + 1, 255);
    else
     engine->ticks_below_shift_threshold = 0;
   }
  } else {
   long clutch_shift_ticks = (long)((float)game_tick_rate() * 0.05f);
   if (clutch_shift_ticks <= 1) clutch_shift_ticks = 1;
   if (engine->clutch_in_ticks == 0) {
    engine->desired_gear = (signed char)requested_gear;
    engine->clutch_in_ticks = 1;
   } else if (engine->clutch_in_ticks == clutch_shift_ticks) {
    shifted = vehicle_engine_shift(engine, engine->desired_gear, requested_gear);
    if (game_ticks_to_seconds((float)engine->shift_counter) > 0.45f)
     engine->shift_counter = 0;
   } else {
    engine->clutch_in_ticks++;
   }
  }

  if (engine->gear >= 0) {
   float torque = vehicle_engine_get_torque(engine, engine_definition, engine->gear, engine->engine_angular_velocity);
   engine->engine_angular_velocity += (torque + gear_ratio * engine->torque_from_wheels) * (game_tick_length() / engine_definition->engine_moment);
   engine->engine_angular_velocity = PIN(engine->engine_angular_velocity, 0.05f * engine_definition->engine_max_angular_velocity, global_lean_pivot_offset * engine_definition->engine_max_angular_velocity);
  } else {
   engine->engine_angular_velocity = engine->engine_angular_velocity * 0.95f;
  }
  if (shifted && engine_definition->gear_shift_sound.index != -1)
   object_impulse_sound_new(object_index, engine_definition->gear_shift_sound.index, -1, global_origin3d, global_forward3d, 1.0f);
 }
}
