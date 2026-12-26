// objectslibxbox/object_scripting.obj: from the records 0xe4318 0xfccf8 0x32ebb0 0x32ec18 0x32fe28 0x32fe58 0x32fea8 0x32fec0 0x32fef8 0x32ff10 0x330028 0x3301b0 0x330210 0x330270 0x330378 0x330458 0x330508 0x3305f8 0x330698 0x3306b0
// @flags /TP /O2
// @address 0x1201f2c g_object_scripting_state
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x344a78 ?__tls_set_g_object_early_movers_globals_allocator@@YAXPAX@Z
// @address 0x344ae0 ?object_early_movers_dispose@@YAXXZ
// @address 0xf4170 ?object_scripting_get_function_variable@@YA_NJJPAM@Z
// @address 0x345ef0 ?object_scripting_set_function_variable@@YAXJJMM@Z
// @address 0x10cbc0 ?object_scripting_clear_all_function_variables@@YAXJ@Z
// @address 0x345cf0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_object_early_movers_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x346560 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_object_scripting_state_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x346578 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_object_scripting_state_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x345dc0 ?object_scripting_dispose_from_old_map@@YAXXZ
// @address 0x346078 ?object_scripting_get_health@@YAMJ@Z
// @address 0x3460d8 ?object_scripting_get_shield@@YAMJ@Z
// @address 0x346138 ?object_scripting_set_shield_effect@@YAXJMM@Z
// @address 0x346240 ?object_at_marker@@YAJJJ@Z
// @address 0x345d88 ?object_scripting_initialize_for_new_map@@YAXXZ
// @address 0x345d20 ?object_scripting_initialize@@YAXXZ
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "objects/object_placement.h"
#include "objects/object_datum.h"
#include <math.h>
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "hs/hs_runtime.h"
#include "objects/object_scripting.h"
#include "objects/object_early_movers.h"
#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include "game/game_time_inline.h"
#include "objects/object_header.h"
#include "objects/object_early_movers_tls.h"
#include "math/real_math_types.h"
#include "objects/object_scripting_tls.h"
#include "cache/restricted_memory_layout.h"
#include "objects/object_scripting_state_types.h"
#include "cache/restricted_memory_registration.h"

extern "C" {
__declspec(thread) s_object_scripting_state *g_object_scripting_state;
}

static __forceinline object_datum *object_scripting_get_and_verify_type(long object_index, unsigned long type_mask)
{
    return (object_datum *)object_get_and_verify_type(object_index, type_mask);
}

// 0xe4318
bool object_scripting_get_function_variable(long object_index, long function_variable_string, float *value)
{
    bool result = false;
    object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
    if ((bool)((object->physics_flags >> _object_has_scripted_function_variables_bit) & 1)) {
        long variable_index;
        result = object_scripting_get_function_variable(object_index, function_variable_string, value, &variable_index);
    }
    return result;
}

void object_scripting_clear_all_function_variables(long object_index)
{
    if (object_index != -1) {
        object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
        if ((bool)((object->physics_flags >> _object_has_scripted_function_variables_bit) & 1)) {
            for (unsigned long variable_index = 0; variable_index < 32; variable_index++) {
                if (g_object_scripting_state->variable_owner_indexes[variable_index] == object_index)
                    g_object_scripting_state->variable_owner_indexes[variable_index] = -1;
            }
            object->m_physics_flags.set(_object_has_scripted_function_variables_bit, false);
        }
    }
}

void __tls_set_g_object_early_movers_globals_allocator(void *new_address)
{
    g_object_early_movers_globals = (s_object_early_movers_globals *)new_address;
}

void object_early_movers_dispose(void)
{
    g_object_early_movers_globals = 0;
}

// 0x32fe28
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_early_movers_globals_allocator>::deallocate(void *address)
{
    g_object_early_movers_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x32fe58
void object_scripting_initialize(void)
{
    void *state = (&g_object_scripting_state_allocator)
                      ->reserve_memory("object scripting", 0, 0x304, 0);
    g_object_scripting_state = (s_object_scripting_state *)state;
    ((s_object_scripting_state *)state)->map_initialized = false;
}

// 0x32fea8
// @address 0x345d70 ?object_scripting_dispose@@YAXXZ
void object_scripting_dispose(void)
{
    g_object_scripting_state = 0;
}

// 0x32fec0
void object_scripting_initialize_for_new_map(void)
{
    for (unsigned long variable_index = 0; variable_index < 32; variable_index++) {
        g_object_scripting_state->variable_owner_indexes[variable_index] = -1;
    }
    g_object_scripting_state->map_initialized = true;
}

// 0x32fef8
void object_scripting_dispose_from_old_map(void)
{
    g_object_scripting_state->map_initialized = false;
}

// @address 0x345dd8 ?object_scripting_get_function_variable@@YA_NJJPAMPAJ@Z
// match: 0x345dd8: __restrict keeps the *result_variable_index store hoisted; without it stw r10,0(r6) sinks below the loop setup
bool object_scripting_get_function_variable(long object_index, long function_variable_string, float *value, long *__restrict result_variable_index)
{
    bool result = false;
    *result_variable_index = -1;
    if (object_index != -1) {
        s_object_scripting_state *state = g_object_scripting_state;
        for (unsigned long variable_index = 0; variable_index < 32; variable_index++) {
            if (state->variable_owner_indexes[variable_index] == object_index &&
                state->variables[variable_index].function_variable_string == function_variable_string)
            {
                float start_value = state->variables[variable_index].old_value;
                float end_value = state->variables[variable_index].new_value;
                long start_time = state->variables[variable_index].new_value_set_time;
                long duration = state->variables[variable_index].interpolation_time;
                long elapsed = game_time_get() - start_time;
                if (elapsed >= duration || duration == 0) {
                    *value = end_value;
                } else {
                    float fraction = (float)elapsed / (float)duration;
                    *value = start_value + (end_value - start_value) * fraction;
                }
                *result_variable_index = variable_index;
                result = true;
                break;
            }
        }
    }
    return result;
}

// 0x330028
void object_scripting_set_function_variable(long object_index, long function_variable_string, float value, float interpolation_time_in_ticks)
{
    float duration_seconds = interpolation_time_in_ticks / 30.0f;
    if (object_index != -1 && function_variable_string != 0 && function_variable_string != -1) {
        long working_variable_index = -1;
        float current_value;
        float start_value = object_scripting_get_function_variable(object_index, function_variable_string, &current_value,
            &working_variable_index) ? current_value : value;
        if (working_variable_index == -1) {
            long oldest_time = 0x7fffffff;
            long oldest_index = -1;
            for (unsigned long variable_index = 0; variable_index < 32; variable_index++) {
                if (g_object_scripting_state->variable_owner_indexes[variable_index] == -1) {
                    working_variable_index = variable_index;
                    break;
                } else if (g_object_scripting_state->variables[variable_index].new_value_set_time < oldest_time) {
                    oldest_time = g_object_scripting_state->variables[variable_index].new_value_set_time;
                    oldest_index = variable_index;
                }
            }
            if (working_variable_index == -1) working_variable_index = oldest_index;
        }
        object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
        g_object_scripting_state->variable_owner_indexes[working_variable_index] = object_index;
        g_object_scripting_state->variables[working_variable_index].function_variable_string = function_variable_string;
        g_object_scripting_state->variables[working_variable_index].old_value = start_value;
        g_object_scripting_state->variables[working_variable_index].new_value = value;
        g_object_scripting_state->variables[working_variable_index].new_value_set_time = game_time_get();
        g_object_scripting_state->variables[working_variable_index].interpolation_time =
            game_seconds_to_ticks_round(duration_seconds > 0.0f ? duration_seconds : 0.0f);
        object->m_physics_flags.set(_object_has_scripted_function_variables_bit, true);
    }
}

// 0x3301b0
float object_scripting_get_health(long object_index)
{
    object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, ~0UL);
    float result = -1.0f;
    if (object) {
        result = (bool)((object->damage_flags >> _object_dead_bit) & 1) ? 0.0f : object->body_vitality;
    }
    return result;
}

// 0x330210
float object_scripting_get_shield(long object_index)
{
    object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, ~0UL);
    float result = -1.0f;
    if (object) {
        result = (bool)((object->damage_flags >> _object_dead_bit) & 1) ? 0.0f : object->shield_vitality;
    }
    return result;
}

// 0x330270
void object_scripting_set_shield_effect(long object_index, float shield_value, float shield_time)
{
    if (object_index != -1) {
        object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
        if (shield_value == 0.0f && shield_time == 0.0f) {
            object->m_damage_flags.set(_object_shield_damage_scripted_bit, false);
            object->current_shield_damage = 0.0f;
            object->recent_shield_damage = 0.0f;
            object->shield_damage_decay_timer_signed = -1;
        } else {
            long ticks = game_seconds_to_ticks_round(shield_time);
            object->shield_damage_decay_timer_signed = (signed char)(ticks > 127 ? 127 : ticks);
            if (object->shield_damage_decay_timer_signed == 0) {
                object->current_shield_damage = shield_value;
                object->recent_shield_damage = 0.0f;
            } else {
                object->recent_shield_damage = (shield_value - object->current_shield_damage) / (float)object->shield_damage_decay_timer_signed;
            }
            object->m_damage_flags.set(_object_shield_damage_scripted_bit, true);
        }
    }
}

// 0x330378
// @address 0x346240 ?object_at_marker@@YAJJJ@Z
long object_at_marker(long parent_object_index, long parent_marker_name_id)
{
    if (parent_object_index != -1) {
        object_datum *object = object_scripting_get_and_verify_type(parent_object_index, ~0UL);
        long child_index = object->first_child_object_index;
        object_marker marker;
        internal_object_get_markers_by_string_id(parent_object_index, parent_marker_name_id, &marker, 1, false);
        while (child_index != -1) {
            object_datum *child = object_scripting_get_and_verify_type(child_index, ~0UL);
            if (child->parent_node_index == marker.node_index &&
                distance3d(&marker.node_matrix.position, &child->relative_position) < 1.0f) {
                return child_index;
            }
            child_index = child->next_object_index;
        }
    }
    return -1;
}

// 0x330458
// @address 0x346320 ?objects_scripting_set_scale@@YAXJMF@Z
void objects_scripting_set_scale(long object_index, float scale, short interpolation_hs_tick_count)
{
    if (object_index != -1) {
        object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
        long child_index = object->first_child_object_index;
        object_set_scale(object_index, scale, (float)interpolation_hs_tick_count / 30.0f, true);
        while (child_index != -1) {
            object_datum *child = object_scripting_get_and_verify_type(child_index, ~0UL);
            objects_scripting_set_scale(child_index, scale, interpolation_hs_tick_count);
            child_index = child->next_object_index;
        }
    }
}

static __forceinline real_vector3d *object_scripting_velocity_cross(const real_vector3d *a, const real_vector3d *b, real_vector3d *r)
{
    float i = a->j * b->k - a->k * b->j;
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    r->i = i;
    r->j = j;
    r->k = k;
    return r;
}

static __forceinline real_vector3d *object_scripting_velocity_scale(const real_vector3d *v, float s, real_vector3d *r)
{
    r->i = v->i * s;
    r->j = v->j * s;
    r->k = v->k * s;
    return r;
}

static __forceinline real_vector3d *object_scripting_velocity_add(const real_vector3d *a, const real_vector3d *b, real_vector3d *r)
{
    r->i = a->i + b->i;
    r->j = a->j + b->j;
    r->k = a->k + b->k;
    return r;
}

// 0x330508
// @address 0x3463d0 ?object_scripting_set_velocity2@@YAXJMMM@Z
void object_scripting_set_velocity2(long object_index, float forward_velocity, float left_velocity, float up_velocity)
{
    if (object_index != -1) {
        object_datum *object = object_scripting_get_and_verify_type(object_index, ~0UL);
        real_vector3d left, forward, up, velocity;
        object_scripting_velocity_cross(&object->up, &object->forward, &left);
        object_scripting_velocity_scale(&object->forward, forward_velocity, &forward);
        object_scripting_velocity_scale(&left, left_velocity, &left);
        object_scripting_velocity_scale(&object->up, up_velocity, &up);
        object_scripting_velocity_add(&forward, &left, &velocity);
        object_scripting_velocity_add(&velocity, &up, &velocity);
        ::object_set_velocities(object_index, &velocity, 0);
    }
}

// @address 0x3464c0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_object_scripting_state_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_scripting_state_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0,
      __tls_set_g_object_scripting_state_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_object_scripting_state = (s_object_scripting_state *)address;
  return restricted_region_get_base_address(k_game_state_shared_region) + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// 0x330698
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_scripting_state_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x3306b0
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_scripting_state_allocator>::deallocate(void *address)
{
    __tls_set_g_object_scripting_state_allocator(0);
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

c_object_scripting_state_allocator g_object_scripting_state_allocator;
