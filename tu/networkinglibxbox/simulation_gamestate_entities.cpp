// networkinglibxbox/simulation_gamestate_entities.obj: from the records 0x229af0 0x22d1b8 0x22d258 0x3aef88 0x3aefa0 0x3af058 0x3af0d0 0x3af138 0x3af198 0x3af200 0x3af2a0 0x40dda0 0x42d328 0x42d6a0 0x42d9b8 0x42da08
// @flags /TP /O2
#include "physics/breakable_surface_event_data.h"
#include "objects/object_header.h"
#include "game/map_variant.h"
#include "multithreading/thread_tls.h"
#include "memory/data_types.h"
#include "objects/object_datum.h"
#include "memory/data_typed_access.h"
// @address 0x23a6a0 ?__tls_set_g_breakable_surface_set_broken_event_allocator@@YAXPAX@Z
// @address 0x23dd68 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_breakable_surface_set_broken_event_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x23de08 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_breakable_surface_set_broken_event_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x3c53b0 ?simulation_gamestate_entities_build_clear_flags@@YAXPAUs_simulation_queue_gamestate_clear_data@@@Z
// @address 0x3c5468 ?simulation_gamestate_entities_notify_simulation_world_reset@@YAXXZ
// @address 0x3c54e0 ?simulation_gamestate_entity_create@@YAJXZ
// @address 0x3c5548 ?simulation_gamestate_entity_get_object_index@@YAJJ@Z
// @address 0x3c55a8 ?simulation_gamestate_entity_get_object_index_type_safe@@YAJJK@Z
// @address 0x3c5610 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_simulation_gamestate_entity_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x3c56b0 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_simulation_gamestate_entity_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x4248a8 ?apply_game_event@c_simulation_object_refresh_event_definition@@UAA_NJPBJJPBX@Z
// @address 0x444068 ?gameworld_attachment_valid@c_simulation_map_variant_entity_definition@@UAA_NJ@Z
// @address 0x4443d8 ?delete_game_entity@c_simulation_map_variant_entity_definition@@UAA_NJ@Z
// @address 0x4446f0 ?build_updated_state_data@c_simulation_map_variant_entity_definition@@UAA_NPBUs_simulation_entity@@PAKJPAX@Z
// @address 0x444740 ?update_game_entity@c_simulation_map_variant_entity_definition@@UAA_NJKJPBX@Z
#include <string.h>
#include "cache/restricted_memory_regions.h"
#include "simulation/game_interface/simulation_game_entities.h"
#include "simulation/simulation_gamestate_entities.h"
#include "simulation/game_interface/simulation_game_objects.h"
#include "memory/tls_globals.h"
#include "scenario/scenario_map_variant.h"


#include "simulation/simulation_gamestate_entities.h"
#include "game/game_engine_scoring_globals.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_memory_registration.h"
#include "simulation/game_interface/simulation_game_breakable_surfaces.h"
#include "networking/simulation/simulation_entity_database.h"
#include "simulation/game_interface/simulation_game_map_variant.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"







static __forceinline s_simulation_gamestate_entity *simulation_gamestate_entity_datum_get(long index)
{
    return (s_simulation_gamestate_entity *)(tls_simulation_gamestate_entity_data()->data +
        (index & 0xffff) * sizeof(s_simulation_gamestate_entity));
}

void __tls_set_g_breakable_surface_set_broken_event_allocator(void *new_address)
{
    data_set_new_base_address(&g_breakable_surface_event_data, (s_data_array *)new_address);
}

static __forceinline long restricted_region_add_simulation_gamestate_entity_member(const char *name, const char *type,
    unsigned int size, long alignment_bits)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, alignment_bits,
        __tls_set_g_breakable_surface_set_broken_event_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member_index);
    data_set_new_base_address(&g_breakable_surface_event_data, (s_data_array *)address);
    return member_index;
}
static __forceinline long restricted_region_add_object_member(const char *name, const char *type,
    unsigned int size, long alignment_bits)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, type, size, alignment_bits,
        __tls_set_g_simulation_gamestate_entity_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_update_region, member_index);
    data_set_new_base_address(&tls_simulation_gamestate_entity_data_slot(), (s_data_array *)address);
    return member_index;
}


// 0x22d1b8
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_breakable_surface_set_broken_event_allocator>::allocate(
    unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_simulation_gamestate_entity_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// 0x22d258
template <>
void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    __tls_set_g_breakable_surface_set_broken_event_allocator>::deallocate(void *memory)
{
    g_breakable_surface_event_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// @address 0x3c5398 ?__tls_set_g_simulation_gamestate_entity_data_allocator@@YAXPAX@Z
void __tls_set_g_simulation_gamestate_entity_data_allocator(void *new_address)
{
    data_set_new_base_address(&tls_simulation_gamestate_entity_data_slot(), (s_data_array *)new_address);
}

void simulation_gamestate_entities_build_clear_flags(s_simulation_queue_gamestate_clear_data *gamestate_clear_data_out)
{
    c_data_iterator<s_simulation_gamestate_entity> iterator;
    memset(gamestate_clear_data_out, 0, sizeof(*gamestate_clear_data_out));
    iterator.begin(tls_simulation_gamestate_entity_data());
    while (iterator.next())
    {
        s_simulation_gamestate_entity *datum = iterator.get_datum();
        if (datum->marked_for_deletion == 0)
        {
            short absolute_index = iterator.get_absolute_index();
            gamestate_clear_data_out->simulation_gamestate_entities_to_clear[absolute_index >> 5] |= 1UL << (absolute_index & 31);
            datum->marked_for_deletion = 1;
        }
    }
}

void simulation_gamestate_entities_notify_simulation_world_reset(void)
{
    c_data_iterator<s_simulation_gamestate_entity> iterator;
    iterator.begin(tls_simulation_gamestate_entity_data());
    while (iterator.next())
        iterator.get_datum()->simulation_entity_index = -1;
}

long simulation_gamestate_entity_create(void)
{
    long index = datum_new(tls_simulation_gamestate_entity_data());
    if (index != -1) {
        s_simulation_gamestate_entity *datum = simulation_gamestate_entity_datum_get(index);
        datum->object_index = -1;
        datum->simulation_entity_index = -1;
        datum->marked_for_deletion = 0;
    }
    return index;
}

long simulation_gamestate_entity_get_object_index(long gamestate_index)
{
    long object_index = -1;
    s_simulation_gamestate_entity *datum = 0;
    s_data_array *data = tls_simulation_gamestate_entity_data();
    if (gamestate_index != -1) {
        int absolute_index = gamestate_index & 0xffff;
        if (absolute_index < data->count) {
            short *entry = (short *)(data->data + data->size * absolute_index);
            int identifier = *entry;
            if (identifier != 0 && identifier == (gamestate_index >> 16))
                datum = (s_simulation_gamestate_entity *)entry;
        }
    }
    if (datum)
        object_index = datum->object_index;
    return object_index;
}

long simulation_gamestate_entity_get_object_index_type_safe(long gamestate_index, unsigned long object_type_mask)
{
    long result = -1;
    if (gamestate_index != -1) {
        long object_index = simulation_gamestate_entity_get_object_index(gamestate_index);
        if (object_index != -1 && ((1 << object_header_get(object_index)->object_type) & object_type_mask))
            result = object_index;
    }
    return result;
}

// 0x3af200
template <>
void *t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_simulation_gamestate_entity_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_object_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_update_region, m_member_index);
}

// 0x3af2a0
template <>
void t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_simulation_gamestate_entity_data_allocator>::deallocate(void *memory)
{
    tls_simulation_gamestate_entity_data_slot() = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}




bool c_simulation_object_refresh_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices,
    long payload_size, const void *payload)
{
    long handle = gamestate_indices[0];
    bool result = false;
    if (handle != -1) {
        s_data_array *data = tls_simulation_gamestate_entity_data();
        unsigned char exists = (datum_try_and_get(data, handle) != 0) && 1;
        if (exists) {
            s_simulation_gamestate_entity *datum =
                datum_get_typed<s_simulation_gamestate_entity>(data, handle);
            long latch_index = datum->simulation_entity_index;
            if (latch_index != -1)
                simulation_entity_force_update(latch_index, handle,
                    FLAG(_simulation_object_update_position_bit) | FLAG(_simulation_object_update_forward_and_up_bit) |
                    FLAG(_simulation_object_update_translational_velocity_bit) | FLAG(_simulation_object_update_angular_velocity_bit));
            result = true;
        }
    }
    return result;
}

bool c_simulation_map_variant_entity_definition::gameworld_attachment_valid(long gamestate_index)
{
    bool valid = false;
    long group_index = simulation_gamestate_entity_get_object_index(gamestate_index);
    if (group_index != -1 && breakable_surface_group_get_gamestate_index(group_index) == gamestate_index)
        valid = true;
    return valid;
}

bool c_simulation_map_variant_entity_definition::delete_game_entity(long gamestate_index)
{
    bool success = false;
    if (gameworld_attachment_valid(gamestate_index))
    {
        long group_index = simulation_gamestate_entity_get_object_index(gamestate_index);
        breakable_surface_group_set_gamestate_index(group_index, -1);
        simulation_gamestate_entity_datum_get(gamestate_index)->object_index = -1;
        success = true;
    }
    return success;
}

bool c_simulation_map_variant_entity_definition::build_updated_state_data(const s_simulation_entity *entity,
    unsigned long *update_mask, long update_state_data_size, void *update_state_data)
{
    long object_index = simulation_gamestate_entity_get_object_index(entity->gamestate_index);
    return map_variant_build_simulation_update(&tls_game_engine_globals()->runtime_map_variant, object_index, update_mask, update_state_data_size,
        static_cast<s_map_variant_object_simulation_state *>(update_state_data));
}

bool c_simulation_map_variant_entity_definition::update_game_entity(long gamestate_index, unsigned long update_mask,
    long update_state_data_size, const void *update_state_data)
{
    bool result = false;
    long object_index = simulation_gamestate_entity_get_object_index(gamestate_index);
    if (object_index != NONE && gameworld_attachment_valid(gamestate_index))
    {
        // match: 0x444740: taking the map address directly gives this r30 and shifts the three saved decode arguments down one register.
        c_map_variant *const &map_variant = &tls_game_engine_globals()->runtime_map_variant;
        result = map_variant_apply_simulation_update(map_variant, object_index, update_mask, update_state_data_size,
            static_cast<const s_map_variant_object_simulation_decode_state *>(update_state_data));
    }
    return result;
}

typedef t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_simulation_gamestate_entity_data_allocator> simulation_gamestate_entity_data_allocation_manager;
simulation_gamestate_entity_data_allocation_manager g_simulation_gamestate_entity_data_allocator;

