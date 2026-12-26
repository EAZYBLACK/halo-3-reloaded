// objectslibxbox/devices.obj: from the records 0xec9a0 0xeee48 0x117260 0x247fb0 0x3583b0 0x358408 0x358458 0x358530 0x3585d0 0x3586d8 0x3586e0 0x358840 0x3588c0 0x358938 0x358ae8 0x358b60 0x358ba8 0x358cf8 0x358d88 0x358e98 0x359030 0x359118 0x3592b0 0x3593d0 0x359438 0x3595a8 0x3598c8 0x359ee8 0x359fd8 0x35a088 0x35a138 0x35a1d8
#include "tag_files/string_ids.h"
#include "math/real_math_constants.h"
#include "cache/restricted_memory.h"
#include "sound/game_sound_globals.h"
#include "visibility/visibility_portal_activation_types.h"
#include "multithreading/thread_tls.h"
#include "devices/device_animation_control.h"
#include "objects/object_reference_types.h"
#include "game/game_globals_storage.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "objects/object_types.h"
#include "animations/animation_id.h"
#include "objects/object_iterator.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "tag_files/tag_groups.h"
#include "memory/data_types.h"
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "devices/device_machines.h"
#include "devices/devices.h"
#include "devices/device_group.h"
#include "physics/havok_utilities.h"
#include "devices/device_controls.h"
#include "devices/device_terminals.h"
#include "memory/data.h"
#include "math/matrix_math.h"
#include "sound/game_sound.h"
#include "cache/cache_file_globals.h"
#include "scenario/scenario.h"
#include "scenario/scenario_access.h"
#include "devices/device_groups_storage.h"
#include "memory/tls_globals.h"
#include "devices/device_datum.h"
#include "devices/machine_datum.h"
#include "scenario/scenario_objects.h"
#include "models/model_types.h"
#include "devices/device_definitions.h"
#include "memory/datum_index_inlines.h"
#include <math.h>
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_memory_region_members.h"
#include "animations/animation_manager.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "math/real_math_functions.h"
#include "animations/animation_definitions.h"
#include "animations/animation_graph_node_types.h"
#include "animations/animation_search_path_iterator.h"
#include "game/game_time_types.h"
#include "scenario/scenario_definitions.h"
#include "tag_files/tag_index.h"
#include "effects/effect_creation.h"
#include "physics/havok_component.h"
#include "physics/havok_component_class.h"
#include "structures/structure_portal_reference_types.h"
#include "objects/object_header_access.h"
#include "effects/effect_deterministic_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"


// @flags /TP /O2
// @address 0x2593e8 ?__tls_set_g_impact_data_allocator@@YAXPAX@Z
// @address 0x1201f28 g_device_groups_data
extern "C" {
__declspec(thread) s_data_array *g_device_groups_data;
}

static const long k_device_function_position = 132;
static const long k_device_function_power = 133;
static const long k_device_function_power_velocity = 504;
static const long k_device_function_position_velocity = 505;
static const long k_device_function_unusable = 506;
static const long k_device_function_delay = 507;
static const long k_device_function_not_fully_open = 581;

struct s_data_array;


// bits of scenario_device_group::flags
enum
{
    _scenario_device_group_can_change_only_once_bit = 0
};

struct scenario_device_group {
    char name[32];
    float initial_value;
    unsigned long flags;
};

struct s_device_groups_data_publisher
{
    static __forceinline void publish(void *address)
    {
        data_set_new_base_address((s_data_array **)&g_device_groups_data, (s_data_array *)address);
    }
};



struct s_scenario_device_datum {
    short power_group_index;
    short position_group_index;
    unsigned long flags;
};

struct s_scenario_device : s_scenario_object_datum {
    s_scenario_device_datum device;
};

struct s_devices_function_group_index { long value; };

void __tls_set_g_impact_data_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&TLS_IMPACT_DATA, (s_data_array *)new_address);
}

struct scenario;

namespace {
static __forceinline long devices_datum_new_with_value(float value, unsigned short flags)
{
    long index = datum_new(g_device_groups_data);
    if (index != -1) {
        device_group_datum *datum = datum_get<device_group_datum>(g_device_groups_data, index);
        datum->desired_value = value;
        datum->flags = flags;
        datum->initial_value = value;
    }
    return index;
}
}

// @address 0x36e2e0 ?devices_dispose@@YAXXZ
void devices_dispose(void)
{
    if (device_groups_non_gamestate) {
        if (g_device_groups_data) {
            data_dispose(g_device_groups_data);
            g_device_groups_data = 0;
        }
        device_groups_non_gamestate = 0;
    }
}

// @address 0x8129d5 device_groups_non_gamestate
bool device_groups_non_gamestate;
// @address 0x36e288 ?devices_initialize@@YAXXZ
void devices_initialize(void)
{
    g_device_groups_data = (s_data_array *)data_new("device groups", 0x400, 0xc, 0, (c_allocation_base *)&g_device_groups_data_allocator);
    device_groups_non_gamestate = 0;
}

// @address 0x36e330 ?devices_initialize_for_new_map@@YAXXZ
void devices_initialize_for_new_map(void)
{
    s_data_array *data = g_device_groups_data;
    data->valid = 1;
    data_delete_all(data);
    scenario *scenario = global_scenario_get();
    for (long i = 0; i < scenario->device_groups.count; ++i) {
        scenario_device_group *element = TAG_BLOCK_GET_ELEMENT(&scenario->device_groups, i, scenario_device_group);
        unsigned short flags = 0;
        if (element->flags & FLAG(_scenario_device_group_can_change_only_once_bit))
            flags = FLAG(_device_group_can_change_only_once_bit);
        devices_datum_new_with_value(element->initial_value, flags);
    }
}

struct s_state;


// @address 0x36e4a8 ?device_unplace@@YAXJ@Z
void device_unplace(long device_index)
{
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    if (device->power_group_index != -1) {
        if (datum_get<device_group_datum>(g_device_groups_data, device->power_group_index)->flags & FLAG(_device_group_runtime_bit))
            datum_delete(g_device_groups_data, device->power_group_index);
    }
    long position_group_index = device->position_group_index;
    device->power_group_index = -1;
    if (position_group_index != -1) {
        if (datum_get<device_group_datum>(g_device_groups_data, position_group_index)->flags & FLAG(_device_group_runtime_bit))
            datum_delete(g_device_groups_data, position_group_index);
    }
    device->position_group_index = -1;
    device->position_track.current_position = 0.0f;
    device->position_track.current_velocity = 0.0f;
    device->position_track.time_remaining = 0.0f;
    device->position_track.cruise_start_time = 0.0f;
    device->position_track.cruise_end_time = 0.0f;
    device->position_track.cruise_velocity = 0.0f;
    device->position_track.exit_velocity = 0.0f;
    device->position_track.exit_pos = 0.0f;
    device->overlay_track.current_position = 0.0f;
    device->overlay_track.current_velocity = 0.0f;
    device->overlay_track.time_remaining = 0.0f;
    device->overlay_track.cruise_start_time = 0.0f;
    device->overlay_track.cruise_end_time = 0.0f;
    device->overlay_track.cruise_velocity = 0.0f;
    device->overlay_track.exit_velocity = 0.0f;
    device->overlay_track.exit_pos = 0.0f;
}

// @address 0x36e5b0 ?device_delete@@YAXJ@Z
void device_delete(long device_index)
{
    device_unplace(device_index);
}

// @address 0x36e718 ?device_group_get_from_scenario_index@@YAJF@Z
long device_group_get_from_scenario_index(short scenario_device_group_index)
{
    long group_index = -1;
    if (scenario_device_group_index >= 0 && scenario_device_group_index < global_scenario_get()->device_groups.count) {
        group_index = datum_absolute_index_to_index(g_device_groups_data, scenario_device_group_index);
        device_group_datum *group = datum_get<device_group_datum>(g_device_groups_data, group_index);
        if (group->flags & FLAG(_device_group_runtime_bit))
            group_index = -1;
    }
    return group_index;
}

// @address 0x36ea38 device_compute_activation
bool device_compute_activation(long device_index, const s_game_cluster_bit_vectors *, bool *out_active)
{
    bool result = false;
    if (device_index != -1) {
        _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
        if (device->device_flags & FLAG(_device_force_update_bit)) {
            *out_active = true;
            result = true;
        }
    }
    return result;
}

// 0x358cf8 (dev: device_set_animation_changed(long))
// @address 0x36ebd0 ?device_set_animation_changed@@YAXJ@Z
void device_set_animation_changed(long object_index)
{
    _device_datum *device = (_device_datum *)object_header_get(object_index)->datum;
    if ((1 << device->object_type) & _object_mask_device) {
        device->device_flags |= FLAG(_device_animation_changed_bit);
        object_wake(object_index);
    }
    for (long child_index = device->first_child_object_index; child_index != -1;
         child_index = ((_device_datum *)object_header_get(child_index)->datum)->next_object_index) {
        device_set_animation_changed(child_index);
    }
}

// 0x358d88 (dev: device_group_change_only_once_more_set(long,bool))
// @address 0x36ec60 ?device_group_change_only_once_more_set@@YAXJ_N@Z
void device_group_change_only_once_more_set(long device_group_index, bool change_only_once_more)
{
    if (device_group_index != -1) {
        device_group_datum *group = datum_get<device_group_datum>(g_device_groups_data, device_group_index);
        if (change_only_once_more)
            group->flags |= FLAG(_device_group_can_change_only_once_bit);
        else
            group->flags &= ~FLAG(_device_group_can_change_only_once_bit);
        group->flags &= ~FLAG(_device_group_changed_once_bit);

        c_object_iterator<_device_datum> iterator;
        iterator.begin(_object_mask_device, 0);
        while (iterator.next()) {
            _device_datum *device = iterator.get_datum();
            if (device->power_group_index == device_group_index)
                object_wake(iterator.get_index());
            if (device->position_group_index == device_group_index)
                object_wake(iterator.get_index());
        }
    }
}


// @address 0x36e798 ?device_set_power@@YAXJM@Z
void device_set_power(long device_index, float power)
{
    if (device_index != -1) {
        _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
        device_set_animation_changed(device_index);
        device->power = power;
        object_wake(device_index);
        device_group_set_desired_value(device_index, device->power_group_index, power);
        simulation_action_object_update(device_index, FLAG(_simulation_device_update_power_bit));
    }
}

// @address 0x36e9c0 ?device_set_actual_position@@YAXJM@Z
void device_set_actual_position(long device_index, float desired_value)
{
    if (device_index != -1) {
        _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
        if (device->position_group_index != -1)
            device_group_set_actual_value(device->position_group_index, desired_value);
        device->device_flags |= FLAG(_device_force_update_bit);
        object_wake(device_index);
    }
}

// @address 0x36f2a8 ?device_group_new@@YAJMK@Z
long device_group_new(float desired_value, unsigned long flags)
{
    return devices_datum_new_with_value(desired_value, flags);
}

const float k_device_animation_minimum_velocity = 0.0000001f;
#define DEVICES_MIN(a, b) (((a) > (b)) ? (b) : (a))
#define DEVICES_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define DEVICES_PIN(v, lo, hi) ((DEVICES_MAX((v), (lo)) < (hi)) ? DEVICES_MAX((v), (lo)) : (hi))
// @address 0x36ea80 ?device_group_set_actual_value@@YAXJM@Z
void device_group_set_actual_value(long device_group_index, float value)
{
    if (device_group_index != -1) {
        value = DEVICES_PIN(value, 0.0f, 1.0f);
        device_group_datum *group = datum_get<device_group_datum>(g_device_groups_data, device_group_index);
        group->desired_value = value;

        c_object_iterator<_device_datum> iterator;
        iterator.begin(_object_mask_device, 0);
        while (iterator.next()) {
            long device_index = iterator.get_index();
            _device_datum *device = iterator.get_datum();
            if (device->power_group_index == device_group_index) {
                device_set_animation_changed(device_index);
                device->power = value;
                device->power_velocity = 0.0f;
                object_wake(device_index);
                simulation_action_object_update(device_index, FLAG(_simulation_device_update_power_bit));
            }
            if (device->position_group_index == device_group_index) {
                device_set_animation_changed(device_index);
                device->position = value;
                device->position_velocity = 0.0f;
                object_wake(device_index);
                simulation_action_object_update(device_index, FLAG(_simulation_device_update_position_bit));
            }
        }
    }
}

// @address 0x36f310 ?setup_device_animation_control@@YAXPAUs_device_animation_control@@MMMMMM@Z
void setup_device_animation_control(s_device_animation_control *control, float target_pos, float total_time,
    float acceleration_time, float deceleration_time, float start_velocity, float end_velocity)
{
    total_time = DEVICES_MAX(total_time, 0.0f);
    acceleration_time = DEVICES_MAX(acceleration_time, 0.0f);
    deceleration_time = DEVICES_MAX(deceleration_time, 0.0f);
    acceleration_time = DEVICES_MIN(acceleration_time, total_time);
    float deceleration_start = total_time - acceleration_time;
    deceleration_time = DEVICES_MIN(deceleration_start, deceleration_time);

    float initial_position = DEVICES_PIN(control->current_position, 0.0f, 1.0f);
    float final_position = DEVICES_PIN(target_pos, 0.0f, 1.0f);
    float distance = final_position - initial_position;

    control->current_position = final_position;
    control->current_velocity = end_velocity;
    control->time_remaining = 0.0f;
    control->cruise_start_time = 0.0f;
    control->cruise_end_time = 0.0f;
    control->cruise_velocity = 0.0f;
    control->exit_velocity = 0.0f;
    control->exit_pos = final_position;

    if (fabsf(total_time) < 0.0001f)
        return;
    if (fabsf(distance) < 0.000001f)
        return;

    float half_acceleration = acceleration_time * 0.5f;
    float half_deceleration = deceleration_time * 0.5f;
    control->exit_pos = final_position;
    control->current_position = initial_position;
    control->current_velocity = start_velocity;
    control->time_remaining = total_time;
    control->cruise_start_time = deceleration_start;
    control->cruise_end_time = deceleration_time;
    control->cruise_velocity = 0.0f;
    control->exit_velocity = end_velocity;

    float cruise_time = (deceleration_start - deceleration_time) + half_deceleration + half_acceleration;
    if (cruise_time != 0.0f)
        control->cruise_velocity = (distance - half_acceleration * start_velocity - half_deceleration * end_velocity) / cruise_time;
    else
        control->cruise_velocity = distance / total_time;
    float cruise_velocity = control->cruise_velocity;
    if (fabsf(cruise_velocity) < k_device_animation_minimum_velocity)
        control->cruise_velocity = cruise_velocity < 0.0f ? -k_device_animation_minimum_velocity : k_device_animation_minimum_velocity;
}


class c_restricted_memory;


class c_animation_channel;

static __forceinline _device_datum *devices_device_get(long object_index)
{
    return (_device_datum *)object_header_get(object_index)->datum;
}

static __forceinline bool devices_device_has_animation(long object_index)
{
    return devices_device_get(object_index)->animation.offset != -1;
}

static __forceinline void *devices_device_block_get(long object_index, const object_header_block_reference *reference)
{
    return (char *)devices_device_get(object_index) + reference->offset;
}

struct render_model_definition;
class c_model_animation_graph;
struct s_animation_event_data;
// @address 0x36e408 ?device_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool device_new(long device_index, object_placement_data *placement, bool *out_of_memory)
{
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    device->position_group_index = -1;
    device->power_group_index = -1;
    device->position_channel.initialize();
    device->power_and_overlay_track_channel.initialize();
    device->position_track.current_position = 0.0f;
    device->position_track.current_velocity = 0.0f;
    device->position_track.time_remaining = 0.0f;
    device->position_track.cruise_start_time = 0.0f;
    device->position_track.cruise_end_time = 0.0f;
    device->position_track.cruise_velocity = 0.0f;
    device->position_track.exit_velocity = 0.0f;
    device->position_track.exit_pos = 0.0f;
    device->overlay_track.current_position = 0.0f;
    device->overlay_track.current_velocity = 0.0f;
    device->overlay_track.time_remaining = 0.0f;
    device->overlay_track.cruise_start_time = 0.0f;
    device->overlay_track.cruise_end_time = 0.0f;
    device->overlay_track.cruise_velocity = 0.0f;
    device->overlay_track.exit_velocity = 0.0f;
    device->overlay_track.exit_pos = 0.0f;
    return true;
}

// @address 0x36e5b8 ?device_preprocess_node_orientations@@YAXJPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@@Z
void device_preprocess_node_orientations(
    long device_index, const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations)
{
    _device_datum *device = devices_device_get(device_index);
    _object_definition *definition = (_object_definition *)tag_get(0, device->definition);
    if (definition->model.index != -1) {
        s_model_definition *model = (s_model_definition *)tag_get(0, definition->model.index);
        if (model->render_model_index != -1) {
            const render_model_definition *render_model = (const render_model_definition *)tag_get(0, model->render_model_index);
            if (devices_device_has_animation(device_index)) {
                c_animation_channel *position = (c_animation_channel *)&device->position_channel;
                if (position->valid())
                    position->apply_weighted_node_orientations((const render_model_definition *)render_model, 1.0f, node_mask,
                        node_orientations_count, node_orientations, 0, device_index);
                c_animation_channel *power = (c_animation_channel *)&device->power_and_overlay_track_channel;
                if (power->valid())
                    power->apply_weighted_node_orientations((const render_model_definition *)render_model, 1.0f, node_mask,
                        node_orientations_count, node_orientations, 0, device_index);
            }
        }
    }
}

// @address 0x36fdc0 ?device_set_overlay_track@@YA_NJJ@Z
bool device_set_overlay_track(long device_index, long animation_name)
{
    bool result = false;
    if (device_index != -1)
    {
        _device_datum *state = (_device_datum *)object_try_and_get_and_verify_type(device_index, _object_mask_device);
        if (state != 0 && (unsigned short)devices_device_get(device_index)->animation.offset != 0xffff)
        {
            unsigned char ok;
            float zero = k_real_zero_storage;
            state->overlay_track.current_position = zero;
            state->overlay_track.current_velocity = zero;
            state->overlay_track.time_remaining = zero;
            state->overlay_track.cruise_start_time = zero;
            state->overlay_track.cruise_end_time = zero;
            state->overlay_track.cruise_velocity = zero;
            state->overlay_track.exit_velocity = zero;
            state->overlay_track.exit_pos = zero;
            result = device_setup_power_and_overlay_track_animation_channel(device_index, animation_name);
            ok = (unsigned char)result;
            if (ok == 0)
                device_setup_power_and_overlay_track_animation_channel(device_index, _string_id_global__power);
            object_wake(device_index);
            if (ok != 0)
                state->device_flags |= FLAG(_device_animation_using_overlay_track);
            else
                state->device_flags &= ~FLAG(_device_animation_using_overlay_track);
        }
    }
    return result;
}

// @address 0x36feb0 ?device_setup_position_animation_channel@@YA_NJJ@Z
bool device_setup_position_animation_channel(long device_index, long animation_name)
{
    bool success = false;
    if (device_index != -1 && devices_device_has_animation(device_index))
    {
        _device_datum *device = devices_device_get(device_index);
        void *manager = devices_device_block_get(device_index, &device->animation);
        success = ((c_animation_manager *)manager)->setup_animation_channel_by_name(
            (c_animation_channel *)&device->position_channel, animation_name, FLAG(_animation_playback_force_subframe_interpolation));
        if (!success)
            success = ((c_animation_manager *)manager)
                          ->setup_animation_channel_by_parallel_impulse((c_animation_channel *)&device->position_channel, _string_id_global__current, _string_id_global__current, animation_name,
                              FLAG(_animation_playback_force_subframe_interpolation));
        object_wake(device_index);
    }
    return success;
}

// @address 0x36ff60 ?device_setup_power_and_overlay_track_animation_channel@@YA_NJJ@Z
bool device_setup_power_and_overlay_track_animation_channel(long device_index, long animation_name)
{
    bool success = false;
    if (device_index != -1 && devices_device_has_animation(device_index))
    {
        _device_datum *device = devices_device_get(device_index);
        void *manager = devices_device_block_get(device_index, &device->animation);
        success = ((c_animation_manager *)manager)->setup_animation_channel_by_name(
            (c_animation_channel *)&device->power_and_overlay_track_channel, animation_name, FLAG(_animation_playback_force_subframe_interpolation));
        if (!success)
            success = ((c_animation_manager *)manager)
                          ->setup_animation_channel_by_parallel_impulse(
                              (c_animation_channel *)&device->power_and_overlay_track_channel, _string_id_global__current, _string_id_global__current, animation_name, FLAG(_animation_playback_force_subframe_interpolation));
        object_wake(device_index);
    }
    return success;
}

// @address 0x370010 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_device_groups_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_device_groups_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_member<s_device_groups_data_publisher>(k_game_state_shared_region, name, "", size, 0, __tls_set_g_device_groups_data_allocator);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// @address 0x3700b0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_device_groups_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template <>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_device_groups_data_allocator>::deallocate(void *allocation)
{
    g_device_groups_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// match: noalias declaration preserves caller live registers

struct s_location;


static __forceinline long devices_animation_graph_find_node(const c_model_animation_graph *graph, long node_name)
{
    for (long node_index = 0; node_index < graph->m_node_list.count; node_index++)
    {
        if (((const animation_graph_node *)graph->m_node_list.address)[node_index].name == node_name)
            return node_index;
    }
    return -1;
}

static __forceinline object_datum *devices_position_track_object_get(long object_index)
{
    return object_header_get(object_index)->datum;
}

// @rdata 0x8202496c
static const float devices_position_track_epsilon = 0.0001f;
// @rdata 0x8202b42c
static const float devices_position_track_frames_to_seconds = 0.033333335f;


static __forceinline float devices_animation_control_update_velocity(s_device_animation_control *control, float velocity, float cruise_velocity,
    float target_velocity, float time, float seconds_per_tick)
{
    float rate = (target_velocity - velocity) / time;
    float minimum_velocity = DEVICES_MIN(velocity, cruise_velocity);
    float maximum_velocity = DEVICES_MAX(velocity, cruise_velocity);
    control->current_velocity = rate * seconds_per_tick + velocity;
    return DEVICES_PIN(control->current_velocity, minimum_velocity, maximum_velocity);
}

// @address 0x36f480 update_device_animation_control
extern "C" bool update_device_animation_control(long device_index, s_device_animation_control *control, const c_animation_manager *animation_manager,
    c_animation_channel *animation_channel, float frame_pos_in, float *frame_pos_out)
{
    bool finished = false;
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    if (animation_channel->valid())
    {
        float seconds_per_tick = game_time_globals->tick_length;
        float current_velocity = control->current_velocity;
        if (fabsf(current_velocity) < k_device_animation_minimum_velocity)
            control->current_velocity = current_velocity < 0.0f ? -k_device_animation_minimum_velocity : k_device_animation_minimum_velocity;
        float duration = DEVICES_MAX(control->time_remaining - seconds_per_tick, 0.0f);
        control->time_remaining = duration;
        if (fabsf(duration) < 0.0001f)
        {
            finished = true;
            control->time_remaining = 0.0f;
            control->current_velocity = control->exit_velocity;
            control->current_position = control->exit_pos;
        }
        else if (duration < seconds_per_tick * 2.0f)
        {
            control->current_position = (control->exit_pos - control->current_position) / duration + control->current_position;
        }
        else
        {
            float acceleration_time = DEVICES_MAX(duration - control->cruise_start_time, 0.0f);
            float cruise_time = DEVICES_MAX(duration - control->cruise_end_time, 0.0f);
            float deceleration_time = DEVICES_MIN(duration, control->cruise_end_time);
            float cruise_velocity = control->cruise_velocity;
            float velocity = control->current_velocity;
            if (acceleration_time > 0.0f)
                control->current_velocity = devices_animation_control_update_velocity(
                    control, velocity, cruise_velocity, cruise_velocity, acceleration_time, seconds_per_tick);
            else if (cruise_time > 0.0f)
                control->current_velocity = devices_animation_control_update_velocity(
                    control, velocity, cruise_velocity, cruise_velocity, cruise_time, seconds_per_tick);
            else
                control->current_velocity = devices_animation_control_update_velocity(
                    control, velocity, cruise_velocity, control->exit_velocity, deceleration_time, seconds_per_tick);
            control->current_position = control->current_velocity * seconds_per_tick + control->current_position;
            setup_device_animation_control(control, control->exit_pos, duration, acceleration_time, deceleration_time,
                control->current_velocity, control->exit_velocity);
        }
        control->current_position = DEVICES_PIN(control->current_position, 0.0f, 1.0f);
        frame_pos_in = control->current_position;
        animation_channel->update_to_playback_ratio(frame_pos_in, animation_manager, object_animation_callback, device_index);
        device->device_flags |= FLAG(_device_animation_changed_bit);
    }
    if (frame_pos_out)
        *frame_pos_out = frame_pos_in;
    return finished;
}

// @address 0x36f7a0 device_set_position_track
extern "C" bool device_set_position_track(long device_index, long animation_name, float interpolation_time)
{
    bool result = false;
    if (device_index != -1)
    {
        _device_datum *device = (_device_datum *)object_try_and_get_and_verify_type(device_index, _object_mask_device);
        if (device)
        {
            _object_definition *definition = (_object_definition *)tag_get(0, device->definition);
            if (definition->model.index != -1)
            {
                s_model_definition *model = (s_model_definition *)tag_get(0, definition->model.index);
                if (model->render_model_index != -1)
                {
                    const render_model_definition *render_model = (const render_model_definition *)tag_get(0, model->render_model_index);
                    if (devices_device_has_animation(device_index))
                    {
                        c_animation_manager *manager = (c_animation_manager *)((char *)device + device->animation.offset);
                        bool animated = false;
                        float velocity = 0.0f;
                        real_matrix4x3 original;
                        matrix4x3_rotation_from_vectors(&original, &device->forward, &device->up);
                        original.position = device->relative_position;
                        real_matrix4x3 desired = original;
                        if (device->device_flags & FLAG(_device_animation_using_position_track))
                        {
                            c_animation_id animation_id = device->position_channel.m_animation_id;
                            float frame = device->position_channel.m_frame_position * devices_position_track_frames_to_seconds;
                            real_matrix4x3 current;
                            {
                                real_matrix4x3 initial;
                                animation_graph_get_animation_root_matrix(
                                    manager->m_graph_tag_index, animation_id, 0.0f, render_model, &initial);
                                animation_graph_get_animation_root_matrix(
                                    manager->m_graph_tag_index, animation_id, frame, render_model, &current);
                                c_model_animation_graph *graph = (c_model_animation_graph *)tag_get(0, manager->m_graph_tag_index);
                                long node_index = devices_animation_graph_find_node(graph, _string_id_global__origin_marker);
                                if (node_index != -1)
                                {
                                    object_datum *object = devices_position_track_object_get(device_index);
                                    desired = ((real_matrix4x3 *)((char *)object + object->node_matrices.offset))[(short)node_index];
                                }
                                else
                                {
                                    real_matrix4x3 inverse;
                                    matrix4x3_inverse(&initial, &inverse);
                                    matrix4x3_multiply(&current, &inverse, &initial);
                                    matrix4x3_multiply(&desired, &initial, &desired);
                                }
                            }
                            animated = true;
                            float seconds_per_tick = game_time_globals->tick_length;
                            if (seconds_per_tick > 0.0f)
                            {
                                float previous_frame = frame - seconds_per_tick;
                                if (previous_frame > 0.0f)
                                {
                                    real_matrix4x3 previous;
                                    animation_graph_get_animation_root_matrix(manager->m_graph_tag_index,
                                        animation_id, previous_frame, render_model, &previous);
                                    real_vector3d delta;
                                    delta.k = current.position.z - previous.position.z;
                                    delta.i = current.position.x - previous.position.x;
                                    delta.j = current.position.y - previous.position.y;
                                    float distance_squared = delta.i * delta.i + delta.j * delta.j + delta.k * delta.k;
                                    if (distance_squared > 0.0f)
                                        velocity = sqrtf(distance_squared) / seconds_per_tick;
                                }
                            }
                        }
                        device->position_track.current_position = 0.0f;
                        device->position_track.current_velocity = 0.0f;
                        device->position_track.time_remaining = 0.0f;
                        device->position_track.cruise_start_time = 0.0f;
                        device->position_track.cruise_end_time = 0.0f;
                        device->position_track.cruise_velocity = 0.0f;
                        device->position_track.exit_velocity = 0.0f;
                        device->position_track.exit_pos = 0.0f;
                        device->position = 0.0f;
                        device->position_velocity = 0.0f;
                        if (animated && device->parent_object_index == -1)
                        {
                            real_vector3d forward = desired.forward;
                            real_vector3d up = desired.up;
                            normalize3d(&forward);
                            normalize3d(&up);
                            if (fabsf(original.position.x - desired.position.x) >= devices_position_track_epsilon ||
                                fabsf(original.position.y - desired.position.y) >= devices_position_track_epsilon ||
                                fabsf(original.position.z - desired.position.z) >= devices_position_track_epsilon ||
                                fabsf(original.forward.i - forward.i) >= devices_position_track_epsilon ||
                                fabsf(original.forward.j - forward.j) >= devices_position_track_epsilon ||
                                fabsf(original.forward.k - forward.k) >= devices_position_track_epsilon ||
                                fabsf(original.up.i - up.i) >= devices_position_track_epsilon ||
                                fabsf(original.up.j - up.j) >= devices_position_track_epsilon ||
                                fabsf(original.up.k - up.k) >= devices_position_track_epsilon)
                            {
                                object_set_position_direct(device_index, &desired.position, &forward, &up, 0, false);
                                if (devices_position_track_object_get(device_index)->node_orientations.offset != -1)
                                {
                                    object_datum *object = devices_position_track_object_get(device_index);
                                    real_orientation *node_orientations = (real_orientation *)((char *)object + object->node_orientations.offset);
                                    real_orientation *original_node_orientations =
                                        (real_orientation *)((char *)object + object->original_node_orientations.offset);
                                    real_orientation orientation;
                                    matrix4x3_to_orientation(&original, &orientation);
                                    orientations_multiply(&orientation, node_orientations, node_orientations);
                                    orientations_multiply(&orientation, original_node_orientations, original_node_orientations);
                                    real_matrix4x3 matrix;
                                    real_matrix4x3 inverse;
                                    matrix4x3_rotation_from_vectors(&matrix, &device->forward, &device->up);
                                    matrix.position = device->relative_position;
                                    matrix4x3_inverse(&matrix, &inverse);
                                    matrix4x3_to_orientation(&inverse, &orientation);
                                    orientations_multiply(&orientation, node_orientations, node_orientations);
                                    orientations_multiply(&orientation, original_node_orientations, original_node_orientations);
                                }
                            }
                        }
                        if (interpolation_time > 0.0f && devices_position_track_object_get(device_index)->node_orientations.offset != -1)
                            object_start_interpolation(device_index, interpolation_time);
                        result = device_setup_position_animation_channel(device_index, animation_name);
                        unsigned char success = (unsigned char)result;
                        if (success == 0)
                        {
                            device_setup_position_animation_channel(device_index, _string_id_global__position);
                        }
                        else if (velocity > 0.0f)
                        {
                            c_animation_id animation_id = device->position_channel.m_animation_id;
                            float duration = device->position_channel.get_authored_duration();
                            if (duration > 0.0f)
                            {
                                real_matrix4x3 first;
                                real_matrix4x3 last;
                                animation_graph_get_animation_root_matrix(
                                    manager->m_graph_tag_index, animation_id, 0.0f, render_model, &first);
                                animation_graph_get_animation_root_matrix(
                                    manager->m_graph_tag_index, animation_id, duration, render_model, &last);
                                real_vector3d delta;
                                delta.j = last.position.y - first.position.y;
                                delta.k = last.position.z - first.position.z;
                                delta.i = last.position.x - first.position.x;
                                float distance_squared = delta.i * delta.i + delta.j * delta.j + delta.k * delta.k;
                                if (distance_squared > 0.0f)
                                    device->position_track.current_velocity = sqrtf(distance_squared) * velocity;
                            }
                        }
                        object_wake(device_index);
                        object_compute_node_matrices(device_index);
                        device->device_flags |= FLAG(_device_animation_changed_bit);
                        if (success != 0)
                            device->device_flags |= FLAG(_device_animation_using_position_track);
                        else
                            device->device_flags &= ~FLAG(_device_animation_using_position_track);
                    }
                }
            }
        }
    }
    return result;
}

// match: the unsigned flag wrapper preserves terminal test/set signedness and scheduling.
static __forceinline c_flags_no_init<long, unsigned short, 16> &devices_terminal_flag_bits(_terminal_datum *terminal)
{
    return *(c_flags_no_init<long, unsigned short, 16> *)&terminal->flags;
}

static __forceinline _device_datum *devices_touched_object_get(long object_index)
{
    return (_device_datum *)object_header_get(object_index)->datum;
}
static __forceinline void devices_control_touched(long control_index, long unit_index)
{
    _device_datum *control = devices_touched_object_get(control_index);
    control_definition *definition = (control_definition *)tag_get(0, control->definition);
    if (definition->trigger == 0)
        control_toggle(control_index);
}
static __forceinline bool devices_terminal_allow_interaction(long terminal_index)
{
    _terminal_datum *terminal = (_terminal_datum *)devices_touched_object_get(terminal_index);
    bool result = false;
    if ((unsigned short)terminal->state.get() == _terminal_state_default && !devices_terminal_flag_bits(terminal).test(_terminal_start_bit))
        result = true;
    return result;
}
static __forceinline void devices_terminal_touched(long terminal_index, long unit_index)
{
    object_wake(terminal_index);
    if (devices_terminal_allow_interaction(terminal_index))
    {
        _terminal_datum *terminal = (_terminal_datum *)devices_touched_object_get(terminal_index);
        devices_terminal_flag_bits(terminal).set(_terminal_start_bit, true);
        terminal->reader_unit_index = unit_index;
    }
}

// @address 0x36ef08 ?device_touched@@YAXJJ@Z
void device_touched(long device_index, long unit_index)
{
    _device_datum *device = devices_touched_object_get(device_index);
    switch (device->object_type)
    {
    case _object_type_terminal:
        devices_terminal_touched(device_index, unit_index);
        break;
    case _object_type_control:
        devices_control_touched(device_index, unit_index);
        break;
    }
}


static __forceinline bool devices_control_allow_interaction(long device_index, const real_point3d *point, const real_vector3d *vector)
{
    control_datum *control = (control_datum *)object_try_and_get_and_verify_type(device_index, _object_mask_control);
    bool result = true;
    if (control && !(control->control_flags & FLAG(_control_usable_from_both_sides_bit)))
    {
        object_marker marker;
        if (internal_object_get_markers_by_string_id(device_index, _string_id_global__front, &marker, 1, false) == 1 &&
            dot_product3d(vector, &marker.matrix.forward) > 0.0f)
        {
            result = false;
        }
    }
    return result;
}

static __forceinline device_group_datum *devices_group_get(long index)
{
    return datum_get<device_group_datum>(g_device_groups_data, index);
}

static __forceinline bool devices_groups_allow_interaction(long device_index)
{
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    bool result = false;
    if (device->position_group_index != -1)
    {
        result = true;
        device_group_datum *position_group = devices_group_get(device->position_group_index);
        device_group_datum *power_group = devices_group_get(device->power_group_index);
        if ((position_group->flags & FLAG(_device_group_can_change_only_once_bit)) && (position_group->flags & FLAG(_device_group_changed_once_bit)))
            result = false;
        if (device->device_flags & FLAG(_device_not_usable_bit))
            result = false;
        if (power_group->desired_value != 1.0f)
            result = false;
    }
    return result;
}

// @address 0x36eff0 ?device_allow_interaction@@YA_NJPBTreal_point3d@@PBTreal_vector3d@@@Z
bool device_allow_interaction(long device_index, const real_point3d *point, const real_vector3d *vector)
{
    bool result = false;
    if (devices_control_allow_interaction(device_index, point, vector) && devices_groups_allow_interaction(device_index))
    {
        result = true;
        if (object_header_get(device_index)->object_type == _object_type_terminal)
            result = device_terminal_allow_interaction(device_index, point);
    }
    return result;
}


static __forceinline s_scenario_zone_set_pvs *devices_portal_zones_get()
{
    return (s_scenario_zone_set_pvs *)global_scenario->zone_set_pvs.address;
}
static __forceinline s_scenario_zone_set *devices_portal_sets_get()
{
    return (s_scenario_zone_set *)global_scenario->zone_sets.address;
}
static __forceinline s_portal_reference devices_door_portal_reference_get(long zone_set_index, long bsp_index, long portal_index)
{
    s_portal_reference result;
    short bsp_part = (short)(bsp_index << 10);
    const s_scenario_bsp_machine_door_mapping *mappings = (const s_scenario_bsp_machine_door_mapping *)
        devices_portal_zones_get()[devices_portal_sets_get()[zone_set_index].zone_set_pvs_index].structure_portal_device_mapping_block.address;
    result.value = (short)((((const short *)mappings[bsp_index].machine_door_portal_references.address)[portal_index] &
                               1023) |
        bsp_part);
    return result;
}
static __forceinline long devices_portal_index(s_portal_reference reference)
{
    return reference.portal_index;
}
static __forceinline long devices_portal_bsp_index(s_portal_reference reference)
{
    return reference.bsp_index;
}
static __forceinline void devices_portal_activation_set_active(s_portal_reference reference, bool active)
{
    long portal_index = devices_portal_index(reference);
    unsigned long *words = g_active_portal_bitvectors + 16 * devices_portal_bsp_index(reference);
    if (active)
        words[portal_index >> 5] |= 1UL << (portal_index & 31);
    else
        words[portal_index >> 5] &= ~(1UL << (portal_index & 31));
}
static __forceinline void devices_set_door_occlusion(long bsp_index, long door_index, float occlusion)
{
    if (bsp_index != -1)
    {
        long quantized_occlusion = quantize_real(occlusion, 0.0f, 1.0f, 16, false, false);
        long occlusion_index = game_sound_compute_group_item_offset(bsp_index, door_index);
        g_game_sound_globals->portal_occlusions[occlusion_index] = (short)quantized_occlusion;
    }
}

// @address 0xfed10 device_update_portals
extern "C" void device_update_portals(long object_index)
{
    _machine_datum *device = (_machine_datum *)object_header_get(object_index)->datum;
    machine_definition *definition = (machine_definition *)tag_get(0, device->definition);
    bool active = false;
    if (device->position_group_index != -1) {
        bool present = ((device->device_flags & FLAG(_device_can_move_bit)) != 0 &&
                           datum_get<device_group_datum>(g_device_groups_data, device->position_group_index)->desired_value != 0.0f) ||
            device->position != 0.0f;
        active = present;
    }
    float occlusion = (definition->door_occlusion_lower_bound - definition->door_occlusion_upper_bound) * device->position + definition->door_occlusion_upper_bound;
    for (long door_index = device->door_machine_first_portal_index; door_index < device->door_machine_first_portal_index + device->door_machine_portal_index_count; door_index++) {
        s_portal_reference portal = devices_door_portal_reference_get(global_zone_set_index, device->door_machine_portal_structure_bsp_index, door_index);
        devices_portal_activation_set_active(portal, active);
        devices_set_door_occlusion(device->door_machine_portal_structure_bsp_index, door_index, PIN(occlusion, 0.0f, 1.0f));
    }
}


// @address 0x36ed70 ?device_place@@YAXJPAUs_scenario_device@@@Z
void device_place(long device_index, s_scenario_device *actual_scenario_device)
{
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    s_scenario_device_datum *properties = &actual_scenario_device->device;
    if (properties->power_group_index == -1)
        device->power_group_index = device_group_new((properties->flags & FLAG(_scenario_device_initially_off_bit)) ? 0.0f : 1.0f, FLAG(_device_group_runtime_bit));
    else
        device->power_group_index = device_group_get_from_scenario_index(properties->power_group_index);
    if (properties->position_group_index == -1)
        device->position_group_index = device_group_new((properties->flags & FLAG(_scenario_device_initially_open_bit)) ? 1.0f :
            0.0f, FLAG(_device_group_runtime_bit) | ((properties->flags >> _scenario_device_changes_only_once_bit) & 1));
    else
        device->position_group_index = device_group_get_from_scenario_index(properties->position_group_index);
    device->power = datum_get<device_group_datum>(g_device_groups_data, device->power_group_index)->desired_value;
    device->position = datum_get<device_group_datum>(g_device_groups_data, device->position_group_index)->desired_value;
    if (properties->flags & FLAG(_scenario_device_position_reversed_bit))
        device->device_flags |= FLAG(_device_position_reversed_bit);
    if (properties->flags & FLAG(_scenario_device_not_usable_bit))
        device->device_flags |= FLAG(_device_not_usable_bit);
    device_setup_position_animation_channel(device_index, _string_id_global__position);
    device_setup_power_and_overlay_track_animation_channel(device_index, _string_id_global__power);
    device->device_flags |= FLAG(_device_force_update_bit);
}

union real_rgb_color;
struct effect_vector_field;

// @address 0x36f188 ?device_effect_new@@YAXJJ@Z
void device_effect_new(long device_index, long effect_index)
{
    if (effect_index != NONE)
    {
        _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
        s_damage_owner owner = device->damage_owner;
        switch (tag_get_group_tag(effect_index))
        {
        case 'effe':
            effect_new_from_object(effect_index, &owner, 0, device_index,
                device->position, device->power, 0, 0, _effect_deterministic);
            break;
        case 'snd!':
            object_impulse_sound_new(device_index, effect_index, NONE, global_origin3d, global_forward3d, 1.0f);
            break;
        }
    }
}

// @address 0x36e810 ?device_group_set_desired_value@@YA_NJJM@Z
bool device_group_set_desired_value(long device_index, long device_group_index, float desired_value)
{
    bool changed = false;
    desired_value = DEVICES_PIN(desired_value, 0.0f, 1.0f);
    if (device_group_index != -1) {
        device_group_datum *group = datum_get<device_group_datum>(g_device_groups_data, device_group_index);
        if (group->desired_value != desired_value) {
            if (!TEST_BIT(group->flags, _device_group_can_change_only_once_bit) || !TEST_BIT(group->flags, _device_group_changed_once_bit)) {
                group->desired_value = desired_value;
                changed = true;
                group->flags |= FLAG(_device_group_changed_once_bit);
            }
        }
    }
    if (changed) {
        c_object_iterator<_device_datum> iterator;
        iterator.begin(_object_mask_device, 0);
        while (iterator.next()) {
            _device_datum *device = iterator.get_datum();
            long object_index = iterator.get_index();
            device_definition *definition =
                (device_definition *)tag_get(0, device->definition_index);
            if (device->power_group_index == device_group_index) {
                simulation_action_object_update(object_index, FLAG(_simulation_device_update_power_group_power_bit));
                device_effect_new(object_index, desired_value > 0.0f ? definition->repowered_effect.index : definition->depowered_effect.index);
                object_wake(object_index);
            }
            if (device->position_group_index == device_group_index) {
                simulation_action_object_update(object_index, FLAG(_simulation_device_update_position_group_position_bit));
                object_wake(object_index);
            }
        }
    }
    return changed;
}


static __forceinline bool devices_update_flag_test(unsigned long flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}
static __forceinline bool devices_update_game_is_predicted()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}
static __forceinline bool devices_update_object_has_animation_manager(long object_index)
{
    _device_datum *object = (_device_datum *)object_header_get(object_index)->datum;
    return (unsigned short)object->animation.offset != 0xffff;
}

// @address 0xfc7f8 ?machine_update@@YA_NJ@Z
bool machine_update(long machine_index)
{
    _machine_datum *device = (_machine_datum *)object_header_get(machine_index)->datum;
    control_definition *definition = (control_definition *)tag_get(0, device->definition_index);
    c_animation_manager *animation_manager = 0;
    bool has_animation = false;
    bool result = false;

    if (devices_update_flag_test(device->physics_flags, _object_has_havok_shape_phantoms_bit))
    {
        if (fabsf(device->power) >= devices_position_track_epsilon || devices_update_flag_test(device->physics_flags, _object_physics_phantom_power_on_bit))
        {
            if (device->havok_component_index != -1)
            {
                c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, device->havok_component_index);
                havok_component_update_phantoms((c_havok_component *)component,
                    device->power > 0.0f || devices_update_flag_test(device->physics_flags, _object_physics_phantom_power_on_bit));
                result = true;
            }
        }
    }

    if (devices_update_object_has_animation_manager(machine_index) && device->position_channel.valid())
    {
        animation_manager = (c_animation_manager *)((char *)device + device->animation.offset);
        has_animation = true;
    }

    if (definition->type == _control_off_button)
    {
        if (has_animation)
            device->position_channel.set_frame_position_from_playback_ratio(device->position);
        device->position_velocity = 0.0f;
        float depowered_speed = definition->depowered_position_transition_time;
        float powered_speed = definition->powered_position_transition_time;
        float speed = device->power * powered_speed + (1.0f - device->power) * depowered_speed;
        if (fabsf(speed) > devices_position_track_epsilon)
        {
            device->position += speed * game_time_globals->tick_length;
            if (device->position >= 1.0f)
            {
                device->position -= 1.0f;
                if (has_animation)
                {
                    device->position_channel.update_to_playback_ratio(1.0f, animation_manager, object_animation_callback, machine_index);
                    device->position_channel.set_frame_position_from_playback_ratio(0.0f);
                }
            }
            simulation_action_object_update(machine_index, FLAG(_simulation_device_update_position_bit));
            device_set_animation_changed(machine_index);
            if (has_animation)
                device->position_channel.update_to_playback_ratio(device->position, animation_manager, object_animation_callback, machine_index);
            if (device->position_group_index != -1)
                devices_group_get(device->position_group_index)->desired_value = device->position;
            result = true;
        }
    }

    bool door_tested = false;
    if (!(device->machine_flags.get_unsafe() & FLAG(_machine_does_not_operate_automatically_bit)) && definition->type == _control_toggle_switch)
    {
        result = true;
        if (((game_time_globals->time + machine_index) & 3) == 0 && !devices_update_game_is_predicted())
        {
            float radius = definition->automatic_activation_radius;
            if (radius < devices_position_track_epsilon)
                radius = device->bounding_sphere_radius;
            long object_indices[16];
            long count = objects_in_sphere(1, _object_mask_unit_non_giant, &device->location, &device->bounding_sphere_center, radius, object_indices, 16);
            door_tested = machine_door_test_object(machine_index, object_indices, (short)count);
            if (door_tested)
            {
                if (device->position_group_index != -1)
                    device_group_set_desired_value(machine_index, device->position_group_index, 1.0f);
                device->door_open_ticks = -3;
            }
        }
    }

    if ((unsigned short)device->door_machine_first_portal_index != 0xffff)
        device_update_portals(machine_index);

    if (definition->type == _control_toggle_switch)
    {
        if (device->position == 1.0f && !(device->machine_flags.get_unsafe() & FLAG(_machine_does_not_close_automatically_bit)) && !devices_update_game_is_predicted() && !door_tested)
        {
            device->door_open_ticks++;
            if (((game_time_globals->time + machine_index) & 3) == 0 &&
                game_time_globals->tick_length * (float)device->door_open_ticks > definition->call_value)
            {
                if (device->position_group_index != -1)
                    device_group_set_desired_value(machine_index, device->position_group_index, 0.0f);
            }
            result = true;
        }
        else
        {
            device->door_open_ticks = 0;
        }
    }

    bool node_matrices_changed = (device->device_flags & FLAG(_device_animation_changed_bit)) != 0;
    if (node_matrices_changed)
    {
        result = true;
        object_compute_node_matrices(machine_index);
        device->device_flags &= ~FLAG(_device_animation_changed_bit);
    }

    long parent_object_index = device->parent_object_index;
    bool requires_motion = node_matrices_changed;
    while (!requires_motion && parent_object_index != -1)
    {
        s_object_header *parent_header = object_header_get(parent_object_index);
        object_datum *parent = parent_header->datum;
        if (TEST_BIT(parent_header->flags, _object_header_requires_motion_bit))
            requires_motion = true;
        parent_object_index = parent->parent_object_index;
    }

    if (requires_motion)
    {
        havok_object_keyframed_rigid_bodies_to_node_transforms(machine_index, false);
        device->machine_flags.set_unsafe(device->machine_flags.get_unsafe() | FLAG(_machine_in_motion_bit));
        result = true;
        object_set_requires_motion(machine_index);
    }
    else
    {
        havok_object_halt_keyframed_rigid_bodies(machine_index);
        device->machine_flags.set_unsafe(device->machine_flags.get_unsafe() & ~FLAG(_machine_in_motion_bit));
    }
    return result;
}

static __forceinline float devices_function_ticks_to_seconds(float ticks)
{
    return game_time_globals->tick_length * ticks;
}
static __forceinline s_devices_function_group_index devices_function_group_index(const _machine_datum *machine)
{
    s_devices_function_group_index result;
    result.value = machine->position_group_index;
    return result;
}
// @address 0x127128 ?device_compute_function_value@@YA_NJJJPAMPA_N1@Z
bool device_compute_function_value(long device_index, long function, long function_owner_definition_index,
    float *out_value, bool *out_active, bool *deterministic)
{
    _device_datum *device = (_device_datum *)object_header_get(device_index)->datum;
    device_definition *definition = (device_definition *)tag_get(0, device->definition_index);
    bool result = true;
    float value = 0.0f;
    switch (function)
    {
    case k_device_function_position:
        value = device->position;
        break;
    case k_device_function_power:
        value = device->power;
        break;
    case k_device_function_power_velocity:
        if (device->power_velocity != 0.0f && definition->power_transition_time != 0.0f)
            value = fabsf(device->power_velocity) / definition->power_transition_time;
        break;
    case k_device_function_position_velocity:
        if (device->position_velocity != 0.0f)
        {
            if ((device->device_flags & FLAG(_device_animation_using_position_track)))
            {
                if (!(device->device_flags & FLAG(_device_position_track_animation_complete)) && fabsf(device->position_track.cruise_velocity) >= 0.0001f)
                    value = fabsf(device->position_velocity) / fabsf(device->position_track.cruise_velocity);
            }
            else if (fabsf(definition->powered_position_transition_time) >= 0.0001f)
                value = fabsf(device->position_velocity) / definition->powered_position_transition_time;
        }
        break;
    case k_device_function_unusable:
        if (device->power == 0.0f)
            value = 1.0f;
        if (device->object_type == _object_type_machine && device->position_group_index != -1)
        {
            _machine_datum *machine = (_machine_datum *)object_header_get(device_index)->datum;
            device_group_datum *group = datum_get<device_group_datum>(g_device_groups_data, devices_function_group_index(machine).value);
            if ((machine->machine_flags.get_unsafe() & FLAG(_machine_does_not_operate_automatically_bit))
                || (machine->machine_flags.get_unsafe() & FLAG(_machine_one_sided_bit))
                || (machine->machine_flags.get_unsafe() & FLAG(_machine_one_sided_for_player_bit))
                || (machine->machine_flags.get_unsafe() & FLAG(_machine_ignores_player_bit)))
                value = 1.0f;
            if ((group->flags & FLAG(_device_group_can_change_only_once_bit)) != 0 && (group->flags & FLAG(_device_group_changed_once_bit)) != 0)
                value = 1.0f;
            if (machine->position == 1.0f || (machine->machine_flags.get_unsafe() & FLAG(_machine_never_appears_locked_bit)))
                value = 0.0f;
        }
        break;
    case k_device_function_delay:
        if (definition->delay_time > 0.0f)
            value = devices_function_ticks_to_seconds((float)device->delay_ticks) / definition->delay_time;
        break;
    case k_device_function_not_fully_open:
        value = (float)(device->position <= 0.9f);
        break;
    default:
        result = false;
        break;
    }
    value = DEVICES_PIN(value, 0.0f, 1.0f);
    if (result)
    {
        *out_value = value;
        *out_active = value > 0.0f;
    }
    return result;
}


c_device_groups_data_allocator g_device_groups_data_allocator;
