// objectslibxbox/vehicle_type_human_jeep.obj: from the records 0x3705b0 0x370c30 0x370e88 0x370690
// @flags /TP /O2 /Oc
#include "units/vehicle_type_human_jeep.h"
#include "units/vehicle_definitions.h"
#include "models/model_types.h"
#include "models/render_model_definitions.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include <math.h>
#include "animations/animation_id.h"
#include "math/matrix_math.h"
#include "units/vehicle_engine.h"
#include "units/vehicle_utilities.h"
#include "units/vehicles.h"
#include "animations/animation_manager.h"
#include "units/vehicle_datum.h"
#include "physics/havok_vehicle_physics.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "math/real_math_types.h"
#include "physics/physics_variable_types.h"

static __forceinline float human_jeep_game_tick_length() { return tls_game_time_globals()->tick_length; }
static __forceinline vehicle_datum *human_jeep_physics_vehicle_get(long index)
{
    return (vehicle_datum *)object_get_and_verify_type(index, _object_mask_vehicle);
}
static __forceinline void human_jeep_matrix4x3_rotation_from_quaternion(real_matrix4x3 *matrix,
    const real_quaternion *quaternion) {
 matrix3x3_rotation_from_quaternion(&matrix->matrix3x3,quaternion);
 matrix->position.x=0.0f; matrix->position.y=0.0f; matrix->position.z=0.0f;
 matrix->scale=1.0f;
}
typedef void (*animation_callback)(long,const render_model_definition *,c_animation_channel *,float,float,float,void *);
static __forceinline vehicle_datum *human_jeep_datum_get(long index,
    unsigned long mask) { return (vehicle_datum *)object_get_and_verify_type(index, mask); }
static __forceinline const s_vehicle_human_jeep_definition *human_jeep_definition_get(long index) { return TAG_GET('vehi',
    vehicle_definition, index)->jeep; }
static __forceinline const s_vehicle_human_jeep_definition *human_jeep_vehicle_definition_get(long index)
{
    return ((vehicle_definition *)tag_get(0, index))->jeep;
}
static __forceinline void *human_jeep_object_header_block_get(long index,
    const short *reference) { return (char *)human_jeep_datum_get(index, -1)+*reference; }
// @address 0x3864d0 ?update_control@c_vehicle_type_human_jeep@@QAAXJ@Z
void c_vehicle_type_human_jeep::update_control(long vehicle_index) {
 vehicle_datum *v=human_jeep_datum_get(vehicle_index,_object_mask_vehicle);
 const s_vehicle_human_jeep_definition *definition=human_jeep_definition_get(v->object.definition_index);
 real_vector3d control; scale_vector3d(&v->unit.throttle,v->unit.throttle_scale,&control);
 vehicle_update_boost(vehicle_index,0);
 ::vehicle_update_control_classic(vehicle_index, &v->object.forward, &v->object.up, control.i, control.j,
     &definition->steering, &definition->turning,
     0, 0, engine.gear == _vehicle_gear_reverse, false, &turn,
     (float *)(0), (float *)(0));
 m_control_e_brake=(human_jeep_datum_get(vehicle_index,_object_mask_vehicle)->unit.control_flags&FLAG(_unit_control_boost_bit))!=0;
}
static __forceinline float human_jeep_safe_divide(float numerator,float denominator) {
 float result=0.0f;
 if(fabsf(denominator)>0.001f) result=numerator/denominator;
 return result;
}
static __forceinline float human_jeep_gear_ratio(const s_vehicle_engine *engine,
    const s_vehicle_engine_definition *definition, short gear_index) {
 float result=0.0f;
 if(gear_index!=-1) {
  if(gear_index>=0 && gear_index<definition->gears.count) {
   const s_vehicle_gear_definition *gear_definition=&((const s_vehicle_gear_definition *)definition->gears.address)[gear_index];
   result=gear_definition->gear_ratio;
  }
 } else {
  result=0.0f;
 }
 return result;
}
static __forceinline float human_jeep_wheel_ground_speed(const s_vehicle_engine *engine,
    const s_vehicle_engine_definition *definition) {
 return engine->engine_angular_velocity*human_jeep_gear_ratio(engine,definition,engine->gear);
}
static __forceinline float human_jeep_normalize3d(real_vector3d *vector) {
 float length=sqrtf(magnitude_squared3d(vector));
 if(!(fabsf(length-0.0f)<k_real_epsilon)) scale_vector3d(vector,1.0f/length,vector);
 else length=0.0f;
 return length;
}
// @address 0x3865b0 ?update_physics@c_vehicle_type_human_jeep@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_human_jeep::update_physics(long vehicle_index,s_havok_vehicle_physics_instance *instance) {
 float tick_length=human_jeep_game_tick_length();
 vehicle_datum *vehicle=human_jeep_physics_vehicle_get(vehicle_index);
 const s_vehicle_human_jeep_definition *definition=human_jeep_vehicle_definition_get(vehicle->object.definition_index);
 float half_turning=turn*0.5f;
 float cosine=(float)cos(half_turning);
 float sine=(float)sin(half_turning);
 float throttle=vehicle_compute_throttle1d(vehicle_index);
 float abs_throttle=throttle>=0.0f?throttle:-throttle;
 m_braking_counter.update(vehicle_index);
 bool braking=m_braking_counter.is_braking(vehicle_index);
 short desired_gear=vehicle_engine_get_desired_gear(&engine, &definition->engine, throttle, braking,
     vehicle->unit.motion_control_unit_index!=-1, false);
 vehicle_engine_update(vehicle_index,&engine,&definition->engine,abs_throttle,desired_gear,braking);
 float wheel_speed=braking?0.0f:human_jeep_wheel_ground_speed(&engine,&definition->engine);
 real_quaternion quaternion;
 for(long point_index=0;point_index<instance->physics->friction_points.count;point_index++) {
  const s_friction_point_definition *point_definition=
      &((const s_friction_point_definition *)
          instance->physics->friction_points.address)[point_index];
  bool positive_rotation=(point_definition->flags>>_friction_point_front_turning_bit)&1;
  bool negative_rotation=(point_definition->flags>>_friction_point_rear_turning_bit)&1;
  instance->friction_points[point_index].ground_friction_velocity=wheel_speed;
  if(braking) instance->friction_points[point_index].braking=true;
  if(positive_rotation) {
   quaternion.v.i=0.0f; quaternion.v.j=0.0f; quaternion.v.k=sine; quaternion.w=cosine;
   human_jeep_matrix4x3_rotation_from_quaternion(&instance->friction_points[point_index].rotation_matrix,&quaternion);
   matrix4x3_multiply(&instance->world_matrix, &instance->friction_points[point_index].rotation_matrix,
       &instance->friction_points[point_index].rotation_matrix);
  } else if(negative_rotation) {
   quaternion.v.i=0.0f; quaternion.v.j=0.0f; quaternion.v.k=-sine; quaternion.w=cosine;
   human_jeep_matrix4x3_rotation_from_quaternion(&instance->friction_points[point_index].rotation_matrix,&quaternion);
   matrix4x3_multiply(&instance->world_matrix, &instance->friction_points[point_index].rotation_matrix,
       &instance->friction_points[point_index].rotation_matrix);
  } else {
   instance->friction_points[point_index].rotation_matrix.matrix3x3=instance->world_matrix.matrix3x3;
  }
 }
 for(long wheel_index=0;wheel_index<instance->physics->anti_gravity_points.count;wheel_index++)
  instance->anti_gravity_points[wheel_index].antigrav_fraction=vehicle->unit.throttle_scale;
 float stop_fraction=m_stop_counter.calculate_fraction(vehicle_index);
 havok_vehicle_physics_update(vehicle_index,instance,stop_fraction,true,0,0,0);
 engine.torque_from_wheels=instance->wheel_total_frictional_torque;
 bool any_active=false;
 for(long point_index=0;point_index<instance->physics->friction_points.count;point_index++) {
  if(instance->friction_points[point_index].on_ground) {
   any_active=true;
   break;
  }
 }
 if(!any_active) engine.ticks_above_shift_threshold=0;
 m_stop_counter.update(vehicle_index,abs_throttle,braking);
 wheel+=wheel_speed*tick_length;
 wheel=definition->wheel_circumference>0.001f?(float)fmod(wheel,definition->wheel_circumference):0.0f;
 if(wheel<0.0f) wheel+=definition->wheel_circumference;
 if(!m_control_e_brake) {
  rear_wheel+=wheel_speed*tick_length;
  rear_wheel=definition->wheel_circumference>0.001f?(float)fmod(rear_wheel,
      definition->wheel_circumference):0.0f;
  if(rear_wheel<0.0f) rear_wheel+=definition->wheel_circumference;
 }
 real_point3d positions[3];
 long point_count=0;
 m_grounded_up_vector=instance->world_matrix.matrix3x3.up;
 for(long point_index=0;point_index<instance->physics->friction_points.count;point_index++) {
  if(instance->friction_points[point_index].on_ground) {
   positions[point_count]=instance->friction_points[point_index].ground_position;
   point_count++;
  }
  if(point_count==3) {
   real_vector3d first,second,normal;
   vector_from_points3d(&positions[0],&positions[1],&first);
   vector_from_points3d(&positions[0],&positions[2],&second);
   cross_product3d(&first,&second,&normal);
   if(human_jeep_normalize3d(&normal)!=0.0f) {
    if(dot_product3d(&normal,global_up3d)<0.0f) scale_vector3d(&normal,-1.0f,&normal);
    m_grounded_up_vector=normal;
   }
   break;
  }
 }
}
// @address 0x386b50 ?process_animation_channels@c_vehicle_type_human_jeep@@QAAXJP6AXJPBUrender_model_definition@@PAVc_animation_channel@@MMMPAX@Z21_N@Z
void c_vehicle_type_human_jeep::process_animation_channels(long vehicle_index, animation_callback callback,
    void *context, c_animation_channel *channel, bool find_animations)
{
 vehicle_datum *vehicle=human_jeep_datum_get(vehicle_index,_object_mask_vehicle);
 const vehicle_definition *definition=(vehicle_definition *)tag_get(0,vehicle->object.definition_index);
 const s_vehicle_human_jeep_definition *jeep=human_jeep_vehicle_definition_get(vehicle->object.definition_index);
 const s_model_definition *model=(const s_model_definition *)tag_get(0,definition->model.index);
 const render_model_definition *render_model=(render_model_definition *)tag_get(0,model->render_model_index);
 c_animation_manager *manager=(c_animation_manager *)human_jeep_object_header_block_get(vehicle_index,
     &vehicle->object.animation.offset);
 if(find_animations) {
  ground_speed_animation_id=manager->find_parallel_impulse_animation_id(_string_id_global__current,_string_id_global__current,_string_id_global__ground_speed);
  ground_rear_animation_id=manager->find_parallel_impulse_animation_id(_string_id_global__current,_string_id_global__current,_string_id_global__ground_speed_rear);
  turn_animation_id=manager->find_parallel_impulse_animation_id(_string_id_global__current,_string_id_global__current,_string_id_global__steering);
 }
 if(ground_speed_animation_id.valid() && manager->setup_animation_channel_by_index(channel,ground_speed_animation_id,0)) {
  float value=jeep->wheel_circumference>0.0f ? wheel/jeep->wheel_circumference : 0.0f;
  vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, (vehicles_animation_channel *)channel,
      value, 0.0f, 1.0f, context);
 }
 if(ground_rear_animation_id.valid() && manager->setup_animation_channel_by_index(channel,ground_rear_animation_id,0)) {
  float value=jeep->wheel_circumference>0.0f ? rear_wheel/jeep->wheel_circumference : 0.0f;
  vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, (vehicles_animation_channel *)channel,
      value, 0.0f, 1.0f, context);
 }
 if (turn_animation_id.valid() && manager->setup_animation_channel_by_index(channel, turn_animation_id, 0))
     vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model,
         (vehicles_animation_channel *)channel, turn, 0.0f, 1.0f, context);
}
// @address 0x386da8 ?compute_function_value@c_vehicle_type_human_jeep@@QAA_NJJPAMPA_N@Z
bool c_vehicle_type_human_jeep::compute_function_value(long vehicle_index, long function_name, float *magnitude,
    bool *force_active) {
 // match: 0x386da8: pointer __restrict qualifier prevents alias reload
 vehicle_datum *__restrict vehicle=(vehicle_datum *)object_get_and_verify_type(vehicle_index,_object_mask_vehicle);
 const s_vehicle_human_jeep_definition *definition=TAG_GET('vehi', vehicle_definition,
     vehicle->object.definition_index)->jeep;
 bool result=true;
 switch(function_name) {
 case _string_id_global__engine_power:
  *magnitude=human_jeep_safe_divide(engine.engine_angular_velocity,definition->engine.engine_max_angular_velocity);
  *magnitude=*magnitude*vehicle_engine_get_rpm_function_scale(&engine);
  if(vehicle->unit.throttle_scale<=0.0f) {
   *magnitude=0.0f;
   *force_active=false;
  } else {
   *force_active=true;
  }
  break;
 case _string_id_global__speed_absolute: {
  float maximum_ground_speed=human_jeep_gear_ratio(&engine, &definition->engine,
      (short)(definition->engine.gears.count-1))*definition->engine.engine_max_angular_velocity;
  float ground_speed=human_jeep_wheel_ground_speed(&engine,&definition->engine);
  *magnitude=human_jeep_safe_divide(fabsf(ground_speed),fabsf(maximum_ground_speed));
  break;
 }
 case _string_id_global__engine_rpm:
  *magnitude=human_jeep_safe_divide(engine.engine_angular_velocity,definition->engine.engine_max_angular_velocity);
  *magnitude=*magnitude*vehicle_engine_get_rpm_function_scale(&engine);
  break;
 case _string_id_global__engine_cruising:
  *magnitude=PIN(1.0f-engine.cruising_to_loaded_transition,0.0f,1.0f)*human_jeep_safe_divide(engine.engine_angular_velocity,definition->engine.engine_max_angular_velocity);
  break;
 case _string_id_global__jump:
  *magnitude=m_braking_counter.is_braking(vehicle_index) || (vehicle->unit.control_flags&FLAG(_unit_control_jump_bit))!=0 || m_control_e_brake ? 1.0f : 0.0f;
  break;
 case _string_id_global__front_left_tire_position: case _string_id_global__front_right_tire_position:
  *magnitude=human_jeep_safe_divide(wheel,definition->wheel_circumference);
  break;
 case _string_id_global__back_left_tire_position: case _string_id_global__back_right_tire_position:
  *magnitude=human_jeep_safe_divide(rear_wheel,definition->wheel_circumference);
  break;
 case _string_id_global__front_left_tire_velocity: case _string_id_global__front_right_tire_velocity:
  if(m_braking_counter.is_braking(vehicle_index) || (vehicle->unit.control_flags&FLAG(_unit_control_jump_bit))!=0)
   *magnitude=0.0f;
  else
   *magnitude=human_jeep_safe_divide(fabsf(engine.engine_angular_velocity),fabsf(definition->engine.engine_max_angular_velocity));
  break;
 case _string_id_global__back_left_tire_velocity: case _string_id_global__back_right_tire_velocity:
  if(m_braking_counter.is_braking(vehicle_index) || (vehicle->unit.control_flags&FLAG(_unit_control_jump_bit))!=0 || m_control_e_brake)
   *magnitude=0.0f;
  else
   *magnitude=human_jeep_safe_divide(fabsf(engine.engine_angular_velocity),fabsf(definition->engine.engine_max_angular_velocity));
  break;
 default:
  result=false;
  break;
 }
 return result;
}
