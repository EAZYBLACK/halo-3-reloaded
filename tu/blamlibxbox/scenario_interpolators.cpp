//  0x11df76c scenario_interpolator_globals
#include "scenario/scenario_interpolator_globals.h"
// blamlibxbox/scenario_interpolators.obj: from the records 0x12a188 0x242a40 0x242a50 0x242ba8 0x242c50 0x242c98 0x242cb0 0x242cd8 0x242d10 0x242e10 0x242e90 0x242f20 0x242ff0 0x243100 0x243218 0x2432b8 0x2432d0
// @flags /TP /O2 /Oc
#include "tag_files/tag_types.h"
#include "multithreading/thread_tls.h"
#include "memory/tls_globals.h"
// @address 0x253800 ?scenario_interpolators_initialize@@YAXXZ
// @address 0x253848 ?scenario_interpolators_dispose@@YAXXZ
// @address 0x253860 ?scenario_interpolators_initialize_for_new_map@@YAXXZ
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "scenario/scenario_access.h"
#include <string.h>
#include "cache/restricted_memory_regions.h"
#include "game/game_time.h"
#include "scenario/scenario_interpolators.h"
#include "scenario/scenario_interpolators_allocator.h"
#include "scenario/scenario_interpolator_types.h"
#include "math/function_definitions.h"
#include "math/real_math_trigonometry.h"
#include "tag_files/tag_groups.h"
// @address 0x253600 ?scenario_interpolator_time_fraction_smooth@@YAMM@Z
// @address 0x253758 ?scenario_get_interpolator_state@@YAPAUs_scenario_interpolator_state@@JPAJ@Z

#include "cache/restricted_memory_layout.h"



#include <math.h>
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"
static const float scenario_interpolators_pi = 3.1415927f;

#define SCENARIO_INTERPOLATORS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SCENARIO_INTERPOLATORS_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SCENARIO_INTERPOLATORS_PIN(value, lower, upper) SCENARIO_INTERPOLATORS_MIN(SCENARIO_INTERPOLATORS_MAX(value, lower), upper)
#define SCENARIO_INTERPOLATORS_PIN_LOW(value, lower) ((value) < (lower) ? (lower) : (value))


struct s_scenario_interpolator
{
    long name;
    long accelerator_interpolator_name;
    unsigned long multiplier_interpolator_name;
    c_function_definition function;
    short runtime_accelerator_interpolator_index;
    short runtime_multiplier_interpolator_index;
};


// 0x242a40
void __tls_set_g_scenario_interpolator_globals_allocator(void *new_address)
{
    scenario_interpolator_globals = (s_scenario_interpolator_globals *)new_address;
}

// 0x242a50
float scenario_interpolator_time_fraction_smooth(float time_fraction)
{
    return SCENARIO_INTERPOLATORS_PIN(
        0.5f - 0.5f * cosine(SCENARIO_INTERPOLATORS_PIN(time_fraction, 0.0f, 1.0f) * scenario_interpolators_pi), 0.0f,
        1.0f);
}



static __forceinline s_scenario_interpolator_globals *scenario_interpolators_globals_get()
{
    return (s_scenario_interpolator_globals *)scenario_interpolator_globals;
}


static __forceinline unsigned char scenario_interpolators_function_type(const c_function_definition *function)
{
    return *(const unsigned char *)function->m_data.address;
}

// 0x12a188: advances every interpolator of the scenario by the frame delta
void scenario_interpolators_frame_update(float delta)
{
    if (scenario_interpolator_globals == 0)
        return;
    if (global_scenario == 0 || global_scenario->interpolators.count <= 0)
        return;
    float now = game_time_get_safe_in_seconds();
    for (long index = 0; index < global_scenario->interpolators.count; ++index)
    {
        s_scenario_interpolator_state *state = &scenario_interpolators_globals_get()->states[index];
        s_scenario_interpolator *definition = TAG_BLOCK_GET_ELEMENT(&global_scenario->interpolators, index, s_scenario_interpolator);
        if (state->flags & FLAG(_scenario_interpolator_state_active_bit))
        {
            float value = 0.0f;
            if (state->end_time > state->start_time)
            {
                float fraction = SCENARIO_INTERPOLATORS_PIN_LOW((now - state->start_time) / (state->end_time - state->start_time), 0.0f);
                if (state->flags & FLAG(_scenario_interpolator_state_smooth_bit))
                    fraction = scenario_interpolator_time_fraction_smooth(fraction);
                else
                    fraction = SCENARIO_INTERPOLATORS_PIN(fraction, 0.0f, 1.0f);
                value = state->start * (1.0f - fraction) + state->target * fraction;
            }
            state->time_current = now;
            state->value_current = value;
        }
        if (scenario_interpolators_function_type(&definition->function) == 3)
            state->flags |= FLAG(_scenario_interpolator_state_periodic_bit);
        else
            state->flags &= ~FLAG(_scenario_interpolator_state_periodic_bit);
    }
    for (long index = 0; index < global_scenario->interpolators.count; ++index)
    {
        s_scenario_interpolator_state *state = &scenario_interpolators_globals_get()->states[index];
        s_scenario_interpolator *definition = TAG_BLOCK_GET_ELEMENT(&global_scenario->interpolators, index, s_scenario_interpolator);
        if ((state->flags & FLAG(_scenario_interpolator_state_active_bit)) && definition->runtime_accelerator_interpolator_index >= 0 &&
            definition->runtime_accelerator_interpolator_index < global_scenario->interpolators.count)
        {
            s_scenario_interpolator_state *source = &scenario_interpolators_globals_get()->states[definition->runtime_accelerator_interpolator_index];
            s_scenario_interpolator *source_definition =
                TAG_BLOCK_GET_ELEMENT(&global_scenario->interpolators, definition->runtime_accelerator_interpolator_index, s_scenario_interpolator);
            if ((unsigned short)source_definition->runtime_accelerator_interpolator_index == 0xffff && (unsigned short)source_definition->runtime_multiplier_interpolator_index == 0xffff)
                state->phase += delta * source->value_current;
        }
    }
}

// 0x242ba8
s_scenario_interpolator_state *scenario_get_interpolator_state(long name_id, long *out_index)
{
    s_scenario_interpolator_state *result = 0;
    long index = -1;
    if (scenario_interpolator_globals != 0 && global_scenario_get() != 0 && name_id != 0)
    {
        for (long interpolator_index = 0; interpolator_index < global_scenario_get()->interpolators.count; ++interpolator_index)
        {
            s_scenario_interpolator *interpolator =
                TAG_BLOCK_GET_ELEMENT(&global_scenario_get()->interpolators, interpolator_index, s_scenario_interpolator);
            if (interpolator->name && interpolator->name == name_id)
            {
                index = interpolator_index;
                scenario_interpolators_globals_get()->last_interpolator_name_id = name_id;
                break;
            }
        }
    }
    if (index != -1)
    {
        if (out_index)
            *out_index = index;
        result = &scenario_interpolators_globals_get()->states[index];
    }
    else if (out_index)
        *out_index = -1;
    return result;
}

// 0x242c50
void scenario_interpolators_initialize(void)
{
    scenario_interpolator_globals = (s_scenario_interpolator_globals *)(
        ((t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
        &__tls_set_g_scenario_interpolator_globals_allocator>
                            *)&g_scenario_interpolator_globals_allocator)
                       ->reserve_memory("scenario interpolator globals", 0, 516, 0));
}

// 0x242c98
void scenario_interpolators_dispose(void)
{
    scenario_interpolator_globals = 0;
}

// 0x242cb0
void scenario_interpolators_initialize_for_new_map(void)
{
    void *interpolator_globals = scenario_interpolator_globals;
    if (interpolator_globals == 0)
        return;
    memset(interpolator_globals, 0, sizeof(s_scenario_interpolator_globals));
}

// @address 0x233de8 ?scenario_interpolators_dispose_from_old_map@@YAXXZ
void scenario_interpolators_dispose_from_old_map(void)
{
}


// 0x242cd8: the current value of an interpolator, evaluated at its own index
float scenario_interpolator_get_current_value(long interpolator_index)
{
    float result = 0.0f;
    s_scenario_interpolator_state *state = &scenario_interpolators_globals_get()->states[interpolator_index];
    if (state)
        result = scenario_interpolator_evaluate_at(interpolator_index, state->value_current);
    return result;
}

// 0x242d10: the value of interpolator index, offset by its integrated value, scaled by its linked interpolator and mapped through its function
float scenario_interpolator_evaluate_at(long interpolator_index, float value_in)
{
    float result = 0.0f;
    s_scenario_interpolator_state *state = &scenario_interpolators_globals_get()->states[interpolator_index];
    if (state)
    {
        float offset = state->phase + value_in;
        s_scenario_interpolator *definition =
            TAG_BLOCK_GET_ELEMENT(&global_scenario_get()->interpolators, interpolator_index, s_scenario_interpolator);
        short link = definition->runtime_multiplier_interpolator_index;
        if (link >= 0 && link < global_scenario_get()->interpolators.count)
        {
            s_scenario_interpolator *linked =
                TAG_BLOCK_GET_ELEMENT(&global_scenario_get()->interpolators, link, s_scenario_interpolator);
            if ((unsigned short)linked->runtime_multiplier_interpolator_index == 0xffff)
            {
                float legacy = definition->function.evaluate_legacy(offset, 0.0f);
                result = definition->function.map_to_output_range_legacy(scenario_interpolator_get_current_value(definition->runtime_multiplier_interpolator_index) * legacy);
            }
        }
        else
            result = definition->function.evaluate_scalar(offset, 0.0f);
    }
    return result;
}

// 0x242e10: starts the interpolator named name, from its current value to target over duration seconds
long hs_interpolator_start(long name_id, float final_value, float time_to_reach_final_value)
{
    long index = -1;
    s_scenario_interpolator_state *state = scenario_get_interpolator_state(name_id, &index);
    if (state)
    {
        float now = game_time_get_safe_in_seconds();
        state->start = state->value_current;
        state->target = final_value;
        state->time_current = now;
        state->phase = 0.0f;
        unsigned char flags = state->flags;
        flags |= FLAG(_scenario_interpolator_state_active_bit);
        flags &= ~FLAG(_scenario_interpolator_state_smooth_bit);
        state->start_time = now;
        state->end_time = now + time_to_reach_final_value;
        state->flags = flags;
    }
    return index;
}

// 0x242e90: the current value of the interpolator named name, or its evaluated value when evaluate is set
float hs_interpolator_get_current_value(long name_id, bool use_function)
{
    long index = -1;
    s_scenario_interpolator_state *state = scenario_get_interpolator_state(name_id, &index);
    float result = 0.0f;
    if (state)
    {
        result = state->value_current;
        if (use_function)
        {
            s_scenario_interpolator_state *evaluated = &scenario_interpolators_globals_get()->states[index];
            result = evaluated ? scenario_interpolator_evaluate_at(index, evaluated->value_current) : 0.0f;
        }
    }
    return result;
}

// 0x242f20: the interpolator named name at a time fraction, smoothed or clamped by its flags
float hs_interpolator_evaluate_at_time_fraction(long name_id, float time_fraction_in, bool use_function)
{
    long index = -1;
    s_scenario_interpolator_state *state = scenario_get_interpolator_state(name_id, &index);
    float result = 0.0f;
    if (state)
    {
        float fraction = time_fraction_in;
        if (state->flags & FLAG(_scenario_interpolator_state_smooth_bit))
            fraction = scenario_interpolator_time_fraction_smooth(fraction);
        else
            fraction = SCENARIO_INTERPOLATORS_PIN(fraction, 0.0f, 1.0f);
        result = (1.0f - fraction) * state->start + state->target * fraction;
        if (use_function)
            result = scenario_interpolator_evaluate_at(index, result);
    }
    return result;
}

// 0x242ff0: the interpolator named name at an absolute time between its start and end times
float hs_interpolator_evaluate_at_time(long name_id, float time_in, bool use_function)
{
    long index = -1;
    s_scenario_interpolator_state *state = scenario_get_interpolator_state(name_id, &index);
    float result = 0.0f;
    if (state)
    {
        if (state->end_time > state->start_time)
        {
            float fraction = SCENARIO_INTERPOLATORS_PIN_LOW((time_in - state->start_time) / (state->end_time - state->start_time), 0.0f);
            if (state->flags & FLAG(_scenario_interpolator_state_smooth_bit))
                fraction = scenario_interpolator_time_fraction_smooth(fraction);
            else
                fraction = SCENARIO_INTERPOLATORS_PIN(fraction, 0.0f, 1.0f);
            result = (1.0f - fraction) * state->start + state->target * fraction;
            if (use_function)
                result = scenario_interpolator_evaluate_at(index, result);
        }
    }
    return result;
}

// 0x243100: the interpolator named name, advanced by time_delta from its last time
float hs_interpolator_evaluate_at_time_delta(long name_id, float time_delta, bool use_function)
{
    long index = -1;
    s_scenario_interpolator_state *state = scenario_get_interpolator_state(name_id, &index);
    float result = 0.0f;
    if (state)
    {
        if (state->end_time > state->start_time)
        {
            float now = state->time_current + time_delta;
            float fraction = SCENARIO_INTERPOLATORS_PIN_LOW((now - state->start_time) / (state->end_time - state->start_time), 0.0f);
            if (state->flags & FLAG(_scenario_interpolator_state_smooth_bit))
                fraction = scenario_interpolator_time_fraction_smooth(fraction);
            else
                fraction = SCENARIO_INTERPOLATORS_PIN(fraction, 0.0f, 1.0f);
            result = (1.0f - fraction) * state->start + state->target * fraction;
            if (use_function)
                result = scenario_interpolator_evaluate_at(index, result);
        }
    }
    return result;
}

// @address 0x253dc8 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_scenario_interpolator_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_interpolator_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, type, size, 0,
      __tls_set_g_scenario_interpolator_globals_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_update_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  scenario_interpolator_globals = (s_scenario_interpolator_globals *)address;
  return restricted_region_get_member_address(k_game_state_update_region, member_index);
}

// 0x2432b8
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_interpolator_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x2432d0
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_interpolator_globals_allocator>::deallocate(void *memory)
{
    long member_index = m_member_index;
    scenario_interpolator_globals = 0;
    restricted_region_free_member(k_game_state_update_region, member_index);
}


// @address 0x1201f6c scenario_interpolator_globals
__declspec(thread) s_scenario_interpolator_globals *scenario_interpolator_globals;

c_scenario_interpolator_allocation_manager g_scenario_interpolator_globals_allocator;
