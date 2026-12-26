// blamlibxbox/recorded_animations.obj: from the records 0xd3d40 0x241838 0x241c10 0x241c28 0x241c70 0x241c88 0x241ca0 0x241e68 0x241f08 0x241f98 0x242038 0x463810
#include "cutscene/recorded_animation_globals.h"
#include "cutscene/recorded_animation_playback_v1.h"
// @flags /TP /O2
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "effects/light_volume_gpu_types.h"
#include "memory/data_types.h"
#include "units/unit_control.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
// @address 0x47a628 ?__tls_set_g_light_volume_gpu_allocator@@YAXPAX@Z
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "units/units.h"
#include "cutscene/recorded_animations.h"
#include "units/vehicles.h"
#include "cache/restricted_memory.h"
#include "memory/data.h"

#include "units/unit_types.h"
#include "scenario/scenario_access.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"
#include "multithreading/thread_tls.h"

// @address 0x1202044 animation_threads
__declspec(thread) s_data_array *animation_threads;

struct animation_playback
{
    void (*initialize_event_stream)(animation_playback_controller *controller, unit_control_data *control, unsigned char **event_stream,
        unsigned char unit_control_data_version);
    bool (*apply_event_stream)(animation_playback_controller *controller, unit_control_data *control, long *relative_ticks,
        unsigned char **event_stream);
};




// @address 0x2527c0 ?__tls_set_g_animation_threads_allocator@@YAXPAX@Z
void __tls_set_g_animation_threads_allocator(void *new_address)
{
    data_set_new_base_address(&animation_threads_data(), (s_data_array *)new_address);
}

// @address 0x2527d8 ?recorded_animations_initialize@@YAXXZ
void recorded_animations_initialize()
{
    animation_threads_data() = data_new("recorded animations", 1, sizeof(animation_thread), 0, (c_allocation_base *)&g_animation_threads_allocator);
}

// @address 0x233de8 ?recorded_animations_dispose@@YAXXZ
void recorded_animations_dispose(void)
{
}

// @address 0x252820 ?recorded_animations_initialize_for_new_map@@YAXXZ
void recorded_animations_initialize_for_new_map()
{
    data_make_valid(animation_threads_data());
}

// @address 0x252838 ?recorded_animations_dispose_from_old_map@@YAXXZ
void recorded_animations_dispose_from_old_map()
{
    animation_threads_data()->valid = false;
}

extern "C" {
// @address 0x765b68 k_recorded_animation_codec_definitions
animation_playback k_recorded_animation_codec_definitions[2] =
{
    {
        (void (*)(animation_playback_controller *, unit_control_data *, unsigned char **, unsigned char))recorded_animation_initialize_event_stream,
        (bool (*)(animation_playback_controller *, unit_control_data *, long *, unsigned char **))recorded_animation_apply_event_stream
    },
    {
        (void (*)(animation_playback_controller *, unit_control_data *, unsigned char **, unsigned char))recorded_animation_initialize_event_stream_v1,
        (bool (*)(animation_playback_controller *, unit_control_data *, long *, unsigned char **))recorded_animation_apply_event_stream_v1
    }
};
}

extern "C" {
// @address 0x765b78 playback_codec
animation_playback *playback_codec[4] =
{
    &k_recorded_animation_codec_definitions[1],
    &k_recorded_animation_codec_definitions[1],
    &k_recorded_animation_codec_definitions[1],
    &k_recorded_animation_codec_definitions[0]
};
}


static __forceinline bool recorded_animations_unit_controllable(long unit_index)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    return (unit->unit.unit_flags & FLAG(_unit_controllable_bit)) != 0;
}
static __forceinline void recorded_animations_unit_set_controllable(long unit_index, bool controllable)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (controllable)
        unit->unit.unit_flags |= FLAG(_unit_controllable_bit);
    else
        unit->unit.unit_flags &= ~FLAG(_unit_controllable_bit);
}
static __forceinline void recorded_animations_unit_set_possessed(long unit_index, bool possessed)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (possessed)
        unit->unit.unit_flags |= FLAG(_unit_possessed_by_recording_bit);
    else
        unit->unit.unit_flags &= ~FLAG(_unit_possessed_by_recording_bit);
}

// @address 0x252850 ?recorded_animation_play_internal@@YA_NJFG@Z
bool recorded_animation_play_internal(long unit_index, short animation_index, unsigned short extra_flags)
{
    bool result = false;
    if (unit_index != -1)
    {
        if (animation_index != -1 && animation_index < global_scenario_get()->recorded_animations.count)
        {
            long thread_index;
            animation_thread *thread = get_controlling_thread(unit_index, &thread_index);
            recorded_animation_definition *definition = TAG_BLOCK_GET_ELEMENT(&global_scenario_get()->recorded_animations, animation_index,
                recorded_animation_definition);
            if (recorded_animation_controlling_unit(unit_index) == 0)
            {
                if (thread == 0)
                {
                    thread_index = ::datum_new(animation_threads_data());
                    if (thread_index != -1)
                        thread = datum_get<animation_thread>(animation_threads_data(), thread_index);
                }
                if (thread != 0)
                {
                thread->unit_index = unit_index;
                thread->relative_ticks = 0;
                thread->ticks_left = definition->ticks;
                thread->event_stream = (unsigned char *)tag_data_get_pointer(&definition->animation_data, 0,
                    definition->animation_data.size);
                thread->version = definition->version - 1;
                thread->flags &= ~FLAG(_recording_thread_finished_bit);
                playback_codec[thread->version]->initialize_event_stream(
                    &thread->animation_state, &thread->controller, &thread->event_stream, definition->unit_control_data_version);
                unit_set_actively_controlled(unit_index, true);
                if (recorded_animations_unit_controllable(unit_index))
                    thread->flags |= FLAG(_recording_thread_unit_was_controlled_bit);
                else
                    thread->flags &= ~FLAG(_recording_thread_unit_was_controlled_bit);
                recorded_animations_unit_set_controllable(unit_index, false);
                recorded_animations_unit_set_possessed(unit_index, true);
                thread->flags = thread->flags | extra_flags;
                result = true;
                }
            }
        }
    }
    return result;
}

// @address 0x252a18 ?recorded_animation_controlling_unit@@YA_NJ@Z
bool recorded_animation_controlling_unit(long unit_index)
{
    bool result = false;
    c_data_iterator<animation_thread> iterator;
    iterator.begin(animation_threads_data());
    while (iterator.next())
    {
        animation_thread *thread = iterator.get_datum();
        if (thread->unit_index == unit_index && (thread->flags & FLAG(_recording_thread_finished_bit)) == 0)
        {
            result = true;
            break;
        }
    }
    return result;
}


// @address 0x252ab8 ?get_controlling_thread@@YAPAUanimation_thread@@JPAJ@Z
animation_thread *get_controlling_thread(long unit_index, long *thread_index_reference)
{
    animation_thread *result = 0;
    long result_index = -1;
    c_data_iterator<animation_thread> iterator;
    iterator.begin(animation_threads_data());
    while (iterator.next())
    {
        animation_thread *thread = iterator.get_datum();
        if (thread->unit_index == unit_index)
        {
            result_index = iterator.get_index();
            result = thread;
            break;
        }
    }
    if (thread_index_reference)
        *thread_index_reference = result_index;
    return result;
}

// @address 0xe3b10 ?recorded_animations_update@@YAXXZ
void recorded_animations_update()
{
    c_data_iterator<animation_thread> iterator;
    iterator.begin(animation_threads_data());
    while (iterator.next())
    {
        animation_thread *thread = iterator.get_datum();
        unit_datum *unit = (unit_datum *)object_try_and_get_and_verify_type_inline(thread->unit_index, _object_mask_unit);
        if (unit != 0)
        {
            if ((thread->flags & FLAG(_recording_thread_finished_bit)) == 0)
            {
                bool finished;
                unit_control_data *control = &thread->controller;
                thread->ticks_left = thread->ticks_left - 1;
                finished = playback_codec[thread->version]->apply_event_stream(
                               &thread->animation_state, control, &thread->relative_ticks, &thread->event_stream) == 0;
                thread->relative_ticks = thread->relative_ticks + 1;
                unit_control(thread->unit_index, control);
                if (finished)
                    thread->flags |= FLAG(_recording_thread_finished_bit);
                else
                    thread->flags &= ~FLAG(_recording_thread_finished_bit);
            }
            else
            {
                recorded_animations_unit_set_controllable(thread->unit_index, (thread->flags & FLAG(_recording_thread_unit_was_controlled_bit)) != 0);
                recorded_animations_unit_set_possessed(thread->unit_index, false);
                unit_set_actively_controlled(thread->unit_index, false);
                if ((thread->flags & FLAG(_recording_thread_delete_unit_on_complete_bit)) != 0)
                {
                    long unit_index = thread->unit_index;
                    if (unit_index != -1 && !object_is_or_contains_player(unit_index))
                        object_delete(unit_index);
                }
                if ((thread->flags & FLAG(_recording_thread_hover_vehicle_on_complete_bit)) != 0)
                    vehicle_hover(thread->unit_index, true);
                ::datum_delete(animation_threads_data(), iterator.get_index());
            }
        }
        else
        {
            ::datum_delete(animation_threads_data(), iterator.get_index());
        }
    }
}

namespace {
static __forceinline long animation_threads_add_member(const char *name, const char *type, unsigned int size, long alignment_bits)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size,
        alignment_bits, __tls_set_g_animation_threads_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member_index);
    data_set_new_base_address(&animation_threads_data(), (s_data_array *)address);
    return member_index;
}

}
template<> __forceinline void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_animation_threads_allocator>::reserve_memory(const char *name, const char *type, unsigned int size,
    long alignment_bits)
{
    m_member_index = animation_threads_add_member(name, type, size, alignment_bits);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
// @address 0x2523e8 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_light_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_light_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
// @address 0x252b48 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_animation_threads_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    __tls_set_g_animation_threads_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
// @address 0x252be8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_animation_threads_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    __tls_set_g_animation_threads_allocator>::deallocate(void *allocation)
{
    animation_threads_data() = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
void __tls_set_g_light_volume_gpu_allocator(void *object)
{
    data_set_new_base_address(&g_light_volume_gpu_data, (s_data_array *)object);
}


extern "C" {
t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_light_globals_allocator> g_cinematic_light_globals_allocator;
}
t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    __tls_set_g_animation_threads_allocator> g_animation_threads_allocator;

