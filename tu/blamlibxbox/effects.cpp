// blamlibxbox/effects.obj: from the records 0xf6a10 0xf6d30 0xf6dd8 0xf75e8 0xf76e0 0xf7848 0xf7998 0xf7ad8 0xf7e08 0xf7ef0 0xf8140 0x112048 0x1120e8 0x116060 0x116310 0x116680 0x122888 0x142b10 0x1460c0 0x1461c0 0x1467f0 0x146870 0x14b810 0x1795a8 0x179708 0x1797e0 0x1807b0 0x180890 0x1841a0 0x22e638 0x232c40 0x232cb8 0x232d20 0x232d30 0x232d60 0x233040 0x233230 0x233310 0x233438 0x233588 0x233748 0x233750 0x233b10 0x233c90 0x233d30 0x233e08 0x233f30 0x234020 0x234120 0x234198 0x234268 0x2342d8 0x234360 0x234438 0x2345b0 0x234688 0x234870 0x2349b8 0x234b98 0x234c90 0x234d78 0x234e78 0x234f10 0x234fb0 0x235058 0x2351e0 0x235450 0x2355c0 0x235650 0x235728 0x235da0 0x235f80 0x236068 0x2360e0 0x236150 0x236260 0x236820 0x2369a0 0x236c78 0x236ef8 0x237028 0x2372a0 0x2373f0 0x2374e8 0x237650 0x237768 0x237860 0x2379d8 0x237af0 0x237f70 0x238100 0x2382e8 0x238408 0x238510 0x238618 0x238708 0x2388a0 0x238a60 0x238b20 0x238d10 0x238ed8 0x239048 0x239350 0x239528 0x239590 0x239928 0x239c80 0x239ce8 0x239db0 0x23a398 0x23aeb0 0x23af38 0x23afa0 0x23b178 0x23b1e0 0x23b460 0x23b560 0x23b668 0x23b788 0x23b868 0x23b938 0x23bc40 0x23bd20 0x23bf78 0x23c4e0 0x23c530 0x23c598 0x23c638 0x23c658 0x23c6f8 0x23c718 0x23c7b8 0x23c7d8 0x23c878 0x23c898 0x23c938 0x23c950 0x23c970 0x23ca10 0x23ca28 0x23ca48 0x23cae8 0x23cb00 0x23cb20 0x23cb78 0x23cc18 0x23cc98 0x23cd08 0x23d658 0x2b8600 0x31fa68 0x33dea8 0x33dff8 0x33e100 0x33e1a0 0x4fb848 0x708088 0x708098 0x7080a8 0x7080b8 0x7080c8 0x7080d8 0x7080e8 0x70bbf0 0x70bc08 0x70bc20 0x70bc38 0x70bc50 0x70bc68 0x70bc80
#include "effects/effect_message_queue_tls.h"
// @address 0x1201e88 effect_data
#include "effects/effect_data.h"
#include "effects/effect_match_markers_types.h"
#include "game/director_perspective_types.h"
__declspec(thread) s_data_array *effect_data;
// @address 0x1202064 g_effect_message_queue
extern "C" {
__declspec(thread) void *g_effect_message_queue;
}
#include "effects/particle_array_globals.h"
// @flags /TP /O2 /Oc
#include "game/players_globals_types.h"
// @address 0x1201eec g_effect_location_data
#include "effects/effect_location_data.h"
__declspec(thread) s_data_array *g_effect_location_data;
#include "effects/effect_array_globals.h"
#include "physics/breakable_surface_event_data.h"
// @address 0x1201fb8 g_effect_lightprobe_slot_data
#include "effects/effect_event_data.h"
#include "effects/effect_lightprobe_memory.h"
#include "effects/effect_lightprobe_slot_data.h"
__declspec(thread) s_data_array *g_effect_lightprobe_slot_data;
// @address 0x1201ec8 g_event_data
__declspec(thread) s_data_array *g_event_data;
#include "memory/data_types.h"
#include "units/unit_types.h"
#include "units/unit_inventory_inline.h"
#include "cutscene/cinematic_globals_types.h"
#include "cutscene/cinematics.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "scenario/cluster_reference_helpers.h"
#include "saved_games/iterator_types.h"
#include "game/player_mapping_types.h"
#include "effects/lens_flare_attachment_types.h"
#include "effects/light_volume_types.h"
#include "tag_files/tag_index.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "tag_files/tag_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "game/game_globals.h"
#include "game/game_globals_inline.h"
#include "objects/object_placement.h"
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "memory/datum_index_inlines.h"
#include "objects/object_datum.h"
#include "tag_files/string_ids.h"
#include "objects/object_header_access.h"
#include "objects/object_node_matrices_inline.h"
#include "objects/object_attachment_types.h"
#include "physics/collision_types.h"
#include "game/game_time_types.h"
#include "multithreading/synchronized_value.h"
#include "scenario/scenario_tag.h"
#include "render/render_visibility_collection_globals.h"
#include "gpu_particle/shader_slot_types.h"
#include "effects/effect_vector_types.h"
#include "effects/effect_deterministic_types.h"
#include "camera/observer_proximity.h"
#include "physics/water_physics_types.h"
#include "cseries/cseries.h"
// match: 0x33bd78: this unit has to declare c_aoe_damage_batchifier::add_damage_instance before object_new (found by image check)
#include "effects/effect_damage_batch_types.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "sound/game_sound.h"
#include "sound/game_sound_types.h"
#include "sound/game_looping_sound_data.h"
#include "ai/props.h"
#include "camera/observer.h"
#include "effects/contrails.h"
#include "visibility/visible_items.h"
#include "math/real_math_types.h"
#include "cache/restricted_memory.h"
#include "effects/effects.h"
#include "game/player_control.h"
#include "interface/first_person_weapons.h"
#include "items/weapons.h"
#include "math/periodic_functions.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "memory/tls_globals.h"
#include "objects/damage.h"
#include "objects/damage_data.h"
#include "objects/lights.h"
#include "physics/impacts.h"
#include "physics/water_physics.h"
#include "render/render_objects_static_lighting.h"
#include "units/vehicle_type_component.h"
#include "ai/ai.h"
#include "main/main_render.h"
#include "effects/particle_system.h"
#include "effects/particle_emitter.h"
#include "gpu_particle/light_volume_gpu.h"
#include "effects/decals.h"
#include "game/players.h"
#include "physics/collisions.h"
#include "physics/collision_result_types.h"
#include "effects/effect_globals_definition.h"
#include "effects/effects_particle_system_entry_types.h"
#include "effects/event_flags_types.h"
#include "effects/transparent_sort_layer_types.h"
#include "effects/event_status_types.h"
#include "effects/effects_particle_system_list_types.h"
#include "cache/cache_files.h"
#include "structures/structures.h"
#include "structures/cluster_bit_vectors.h"
#include "effects/effects_globals.h"
// @address 0x1202038 g_beam_gpu_row_data
// @address 0x1201f1c g_rasterizer_game_states
// @address 0xb34 k_random_word_normalization
#if !defined(_XBOX) || defined(__clang__)
extern "C" {
const float k_random_word_normalization = 0.000015259022f;
}
#endif
// @address 0x22578 k_real_zero_storage
// @address 0x12020d8 g_first_person_weapon_data
// @address 0x222ec k_real_constant_pool
// @address 0x1201fdc g_screen_effect_data
// @address 0x1201f0c g_director_globals
// @address 0xa09f50 g_visibility_globals
// @address 0x367a0 k_random_direction_table
// @address 0x8e6404 effect_globals
// @address 0x1201f90 g_light_volume_system_data
// @address 0x1201f94 g_beam_system_data
// @address 0x1201fa4 g_particle_emitter_gpu_proxy_data
// @address 0x1201fe4 g_light_volume_gpu_data
// @address 0x1201fe8 g_beam_gpu_data
// @address 0x1201ff4 g_light_volume_location_data
// @address 0x1201ff8 g_beam_location_data
// @address 0x1202014 g_light_volume_data
// @address 0x1202018 g_beam_data
__declspec(thread) s_rasterizer_game_states *g_rasterizer_game_states;
__declspec(thread) fpw_first_person *g_first_person_weapon_data;
__declspec(thread) s_data_array *g_screen_effect_data;
__declspec(thread) s_data_array *g_beam_location_data;
#include "effects/effect_counts.h"
__declspec(thread) s_effect_counts *g_effect_counts;
#include "effects/particle.h"
#include "effects/light_volume_allocator_globals.h"
#include "gpu_particle/gpu_particle_globals.h"
#include "gpu_particle/contrail_gpu.h"
#include "math/matrix_math_functions.h"
#include "camera/observer_globals_types.h"
#include "camera/director.h"
#include "camera/camera_fx_settings.h"
#include "geometry/geometry_sampling.h"
#include "cache/restricted_memory_regions_inline.h"
#include "multithreading/thread_tls.h"
// @address 0x152b80 ?effect_get_event@@YAPBUevent_datum@@PBUeffect_datum@@J@Z
// @address 0x243738 ?set_bit@?$c_synchronized_bitvector@$0CAA@@@QAAXJ_N@Z
// @address 0x2457b8 ?effect_detach@@YAXJ@Z
// @address 0x24bad0 ?effect_location_get_next_valid_index@@YAJPBUeffect_datum@@JF@Z
// @address 0x24d4b8 ?reserve_memory@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x24d590 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_effect_counts_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
#include "cseries/crt_xdk.h"
#include <ppcintrinsics.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
static const float k_effects_real_max = FLT_MAX;
static const float k_effects_minimum_intensity = 0.0001f;

#include "effects/effect_datum.h"

#include "effects/effect_definitions.h"
#include "effects/effect_event_definitions.h"
#include "models/model_types.h"
#include "items/weapon_definitions.h"


#include "multithreading/synchronized_bitvector.h"
#include "tag_files/tag_groups.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "effects/beam_gpu_types.h"
#include "effects/beam_location_types.h"
#include "effects/contrail.h"
#include "gpu_particle/contrail_gpu_types.h"
#include "effects/contrail_location.h"
#include "effects/beam_types.h"
#include "effects/contrail_system.h"
#include "effects/contrail_states_types.h"
#include "effects/particle_location_runtime_types.h"
#include "effects/particle_system_definitions.h"
#include "effects/effect_message.h"
#include "effects/effect_message_queue.h"

#if !defined(_XBOX) || defined(__clang__)
extern "C" {
s_effect_globals_definition *effect_globals;
}
#endif

#include "effects/effect_location_types.h"
#include "rasterizer/rasterizer_game_states.h"
#include "effects/effect_creation_data.h"
#include "geometry/geometry_sampling_types.h"
#include "gpu_particle/constant_entry_types.h"
#include "gpu_particle/beam_update_shader_types.h"
#include "gpu_particle/beam_render_shader.h"
#include "gpu_particle/light_volume_update_constant_list_types.h"
#include "gpu_particle/gpu_empty_constant_list_types.h"
#include "gpu_particle/vertex_shader.h"
#include "gpu_particle/light_volume_update_shader_types.h"
#include "interface/first_person_weapon_data_types.h"
#include "objects/object_definitions.h"
#include "effects/effect_damage_batch_types.h"
#include "effects/particle_movement_internals.h"
#include "effects/particle_states.h"
#include "effects/particle_runtime.h"
#include "effects/effect_creation_dependencies.h"
#include "effects/screen_effect_datum.h"
#include "physics/breakable_surface_event_types.h"
#include "structures/structure_bsp_tag.h"
#include "structures/structure_instanced_geometry.h"
#include "effects/screen_effect_definition_types.h"
#include "objects/cluster_reference_iterator.h"
#include "objects/object_cluster_reference.h"
#include "effects/beam_system_creation.h"
#include "effects/lens_flare_definitions.h"
#include "effects/lens_flares.h"
#include "scenario/scenario_definitions.h"
#include "scenario/scenario_lightmap_types.h"
#include "scenario/scenario_lightmap_lighting_types.h"
#include "render/render_lighting_types.h"
#include "render/views/player_view_types.h"
#include "camera/director_storage_types.h"
#include "visibility/visibility_collection.h"
#include "visibility/visibility_projections_and_volumes.h"
#include "effects/light_volume_definition_types.h"
#include "effects/effect_pending_pool.h"
#include "effects/beams.h"
#include "multithreading/interlocked_slist_push.h"
#include "rasterizer/rasterizer.h"
#include "objects/damage_effect_definitions.h"
#include "effects/decal_system_types.h"
#include "multithreading/interlocked_slist.h"
#include "models/model_variant_types.h"
#include "objects/crates.h"
#include "render/water_renderer.h"
#include "render/render.h"
#include "scenario/scenario_resource_registry.h"


struct s_effect_lightprobe_slot {
    short identifier;
    long effect_index;
    long object_index;
    real_point3d m_collision_point;
    real_vector3d m_collision_normal;
    float death_delay;
};


struct effect_marker_list {
    short node_index;
    real_matrix4x3 node_matrix;
    long count;
    const s_effect_vector *effect_vectors;
};


struct s_damage_data;
class c_decal_system;
struct data_array;
class c_contrail;
class c_contrail_profile;
struct s_light_volume_spawn_parameters;
class c_light_volume;
struct effect_vector_field;

extern "C" {
// @address 0x765d00 s_effect_message::x_last_referenced_particle_system_index
long s_effect_message::x_last_referenced_particle_system_index = -1;
// @address 0x765d04 s_effect_message::x_last_referenced_contrail_system_index
long s_effect_message::x_last_referenced_contrail_system_index = -1;
// @address 0x765d08 s_effect_message::x_last_referenced_light_volume_system_index
long s_effect_message::x_last_referenced_light_volume_system_index = -1;
// @address 0x765d0c s_effect_message::x_last_referenced_beam_system_index
long s_effect_message::x_last_referenced_beam_system_index = -1;
// @address 0x7a3160 k_effect_non_looping_death_delay
float k_effect_non_looping_death_delay = 0.0333366692066192626953125f;
// @address 0x809cd8 g_effect_intermediate_locations
s_effect_intermediate_location g_effect_intermediate_locations[128];
// @address 0x812a90 g_particle_system_lists
s_effects_particle_system_list g_particle_system_lists[4];
// @address 0x8e4a26 effects_corpse_nonviolent
bool effects_corpse_nonviolent;
// @address 0x8e6040 global_batchifier_pointer
c_aoe_damage_batchifier *global_batchifier_pointer;
// @address 0x8e6044 g_effect_location_warning_count
int g_effect_location_warning_count;
// @address 0x8e6048 effect_weather_occlusion_bounds
__declspec(align(8)) s_oriented_bounding_box effect_weather_occlusion_bounds;
// @address 0x8e6088 x_effect_holdback_type
long x_effect_holdback_type;
// @address 0x8e608c g_effect_intermediate_location_count
unsigned long g_effect_intermediate_location_count;
// @address 0x8e6090 g_effect_render_message_count
unsigned int g_effect_render_message_count;
// @address 0x11bcbb8 g_effect_last_allocation_succeeded
bool g_effect_last_allocation_succeeded[3];
// @address 0x11bcbbc g_event_last_allocation_succeeded
bool g_event_last_allocation_succeeded[3];
// @address 0x11bcbc0 g_effect_location_last_allocation_succeeded
bool g_effect_location_last_allocation_succeeded[3];
// @address 0x11bcbc3 g_effect_scenery_limit_reached
bool g_effect_scenery_limit_reached;
// @address 0x11bcbc4 g_effect_lightprobe_last_allocation_succeeded
bool g_effect_lightprobe_last_allocation_succeeded[3];
// @address 0x11bcbe0 g_light_volume_system_last_allocation_succeeded
bool g_light_volume_system_last_allocation_succeeded[3];
}

// Local c_data_iterator twin: the canonical form flips an fmadds tie in dangerous_effects_near_player.
struct player_datum_iterator {
    __forceinline void begin(s_data_array *data)
    {
        data_iterator_begin(&m_iterator, data);
    }
    __forceinline bool next()
    {
        m_datum = (player_datum *)data_iterator_next(&m_iterator);
        return m_datum != 0;
    }
    __forceinline player_datum *get_datum() const
    {
        return m_datum;
    }
    player_datum *m_datum;
    s_data_iterator m_iterator;
};
static __forceinline long atomic_or(long volatile *destination, long value)
{
    __lwsync();
    return _InterlockedOr(destination, value);
}
static __forceinline long atomic_and(long volatile *destination, long value)
{
    __lwsync();
    return _InterlockedAnd(destination, value);
}


const event_datum *effect_get_event(const effect_datum *effect, long event_block_index)
{
    event_datum *events = ((event_datum *)g_event_data->data);
    event_datum *event = &events[datum_index_to_absolute_index(effect->event_datum_head)];
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    bool linked = (definition->flags >> _effect_parallel_events_bit) & 1;
    if (linked) {
        for (int i = 0; i < event_block_index; i++)
            event = &events[datum_index_to_absolute_index(event->next_datum_index)];
    }
    return event;
}
// @address 0x23f1e8 ?__tls_set_g_decal_system_allocator@@YAXPAX@Z
void __tls_set_g_decal_system_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_decal_system_data, (s_data_array *)new_address);
}

// @address 0x24d150 ?adopt_old_effect_render_message_queue@@YAXPAX@Z
// @address 0x243940 ?__tls_set_g_effect_message_queue_allocator@@YAXPAX@Z

namespace {
static __forceinline long restricted_region_add_effect_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment, __tls_set_g_effect_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member);
    __tls_set_g_effect_data_allocator(address);
    return member;
}
static __forceinline long restricted_region_add_event_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment, __tls_set_g_event_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member);
    __tls_set_g_event_data_allocator(address);
    return member;
}
static __forceinline long effects_restricted_region_add_effect_location_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment, __tls_set_g_effect_location_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member);
    data_set_new_base_address((s_data_array **)&g_effect_location_data, (s_data_array *)address);
    return member;
}
static __forceinline long effects_restricted_region_add_contrail_location_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment, __tls_set_g_effect_lightprobe_slot_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member);
    data_set_new_base_address((s_data_array **)&g_effect_lightprobe_slot_data, (s_data_array *)address);
    return member;
}
static __forceinline long restricted_region_add_message_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment, __tls_set_g_effect_message_queue_allocator,
        adopt_old_effect_render_message_queue, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member);
    g_effect_message_queue = address;
    return member;
}
static __forceinline long effects_restricted_region_add_counts_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_render_region].add_member(name, type, size, alignment, __tls_set_g_effect_lightprobe_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_render_region, member);
    effect_lightprobe_data = static_cast<s_effect_lightprobe *>(address);
    return member;
}
static __forceinline long effects_restricted_region_add_effect_counts_member(const char *name, const char *type, unsigned int size, long alignment)
{
    long member = g_restricted_regions[k_game_state_update_region].add_member(name, type, size, alignment, __tls_set_g_effect_counts_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_update_region, member);
    g_effect_counts = (s_effect_counts *)address;
    return member;
}
static __forceinline void *effect_datum_try_and_get(const s_data_array *array, long index)
{
    void *result = 0;
    if (index != -1) {
        int absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(index);
        int identifier = index >> 16;
        if (absolute_index < array->count) {
            short *datum = (short *)(array->data + absolute_index * array->size);
            if (*datum != 0 && *datum == identifier)
                result = datum;
        }
    }
    return result;
}
}
__forceinline void c_beam_gpu::dispose_from_game() { g_beam_gpu_row_data = 0; g_beam_gpu_data = 0; }
__forceinline void c_beam::dispose_from_game() { g_beam_data = 0; }
__forceinline void c_beam_location::dispose_from_game() { g_beam_location_data = 0; }
__forceinline void c_beam_system::dispose_from_game() {
        c_beam_gpu::dispose_from_game();
        c_beam::dispose_from_game();
        c_beam_location::dispose_from_game();
        g_beam_system_data = 0;
}
__forceinline void c_contrail::dispose_from_game() { g_contrail_data_array = 0; }
__forceinline void c_contrail_gpu::dispose_from_game()
{
    g_light_volume_gpu_row_data = 0;
    g_light_volume_gpu_data = 0;
    g_light_volume_data = 0;
    g_light_volume_location_data = 0;
    g_light_volume_system_data = 0;
    g_contrail_gpu_row_data = 0;
    g_contrail_gpu_data = 0;
}
__forceinline void c_contrail_location::dispose_from_game() { g_contrail_location_data = 0; }
__forceinline void c_contrail_system::dispose_from_game() {
    c_contrail_gpu::dispose_from_game();
    g_contrail_profile_data = 0;
    c_contrail::dispose_from_game();
    c_contrail_location::dispose_from_game();
    g_contrail_system_data = 0;
}
// @address 0x8e6410 c_contrail_states::x_force_used_states

__forceinline void c_particle_location::dispose_from_game() { g_particle_location_data_array = 0; }

namespace {


}


__forceinline void c_particle_emitter::dispose_from_game() { g_particle_emitter_data = 0; }

__forceinline void c_particle_system::dispose_from_game() {
    g_particle_emitter_gpu_data = 0;
    g_particle_emitter_gpu_proxy_data = 0;
    c_particle_location::dispose_from_game();
    c_particle_emitter::dispose_from_game();
    g_particle_data = 0;
    g_particle_system_data_array = 0;
}

static __forceinline void effects_add_render_message(const s_effect_message *message)
{
    unsigned int count = g_effect_render_message_count + 1;
    if (count <= effect_globals->component_holdbacks[_effect_holdback_type_effect_message].holdbacks[message->m_priority].m_budget) {
        g_effect_render_message_count = count;
        ((t_message_queue<s_effect_message, 512> *)g_effect_message_queue)->try_add_message(message);
    }
}

// @address 0x243860 ?effects_particle_try_and_get@@YAPAXJ@Z
inline void *effects_particle_try_and_get(long particle_index)
{
    return effect_datum_try_and_get((const s_data_array *)g_particle_data, particle_index);
}
// @address 0x2438d8 ?__tls_set_g_event_data_allocator@@YAXPAX@Z
void __tls_set_g_event_data_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_event_data, (s_data_array *)new_address);
}
void __tls_set_g_effect_message_queue_allocator(void *new_address)
{
    g_effect_message_queue = new_address;
}
// @address 0x243950 ?effect_is_looping@@YA_NPBUeffect_datum@@@Z
bool effect_is_looping(const effect_datum *effect)
{
    return effect->is_looping();
}


static const real_matrix4x3 effects_gravity_identity = {1.0f, {{ {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f} }}, {0.0f, 0.0f, 0.0f}};
static const real_matrix4x3 effects_gravity_negative_identity = {1.0f, {{ {-1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f, -1.0f} }}, {0.0f, 0.0f, 0.0f}};
// @address 0x2448b0 ?build_gravity_effect_vectors@@YAXPBTreal_point3d@@QAUs_effect_vector@@@Z
void build_gravity_effect_vectors(const real_point3d *point, s_effect_vector effect_vectors[2])
{
    const real_vector3d *down = global_down3d;
    real_vector3d *down_destination = &effect_vectors[0].forward;
    *down_destination = *down;
    effect_vectors[0].position = *point;
    effect_vectors[0].name = _string_id_global__gravity;
    const real_vector3d *up = global_up3d;
    real_vector3d *up_destination = &effect_vectors[1].forward;
    *up_destination = *up;
    effect_vectors[1].position = *point;
    effect_vectors[1].name = _string_id_global__up;
}

// @address 0x243c60 ?effects_dispose@@YAXXZ
void effects_dispose()
{
    c_beam_system::dispose_from_game();
    c_contrail_system::dispose_from_game();
    c_particle_system::dispose_from_game();
    if ((void *)::effect_data) ::effect_data = 0;
    if (g_event_data) g_event_data = 0;
    if ((void *)g_effect_location_data) g_effect_location_data = 0;
    if ((void *)g_effect_lightprobe_slot_data) g_effect_lightprobe_slot_data = 0;
    if (effect_lightprobe_data) effect_lightprobe_data = 0;
    if ((void *)g_effect_counts) g_effect_counts = 0;
    g_effect_render_message_count = 0;
}
// @address 0x24bd98 ?effect_get_valid@@YA_NJ@Z
bool effect_get_valid(long effect_index)
{
    return effect_datum_try_and_get(::effect_data, effect_index) != 0;
}

// @address 0x24d100 effect_queue_message
extern "C" void effect_queue_message(const s_effect_message *message)
{
    effects_add_render_message(message);
}

// @address 0x24d1b8 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_effect_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_data_allocator>::free_memory()
{
    ::effect_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
// @address 0x24d258 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_data_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d278 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_event_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_event_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_event_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_event_data_allocator>::free_memory()
{
    g_event_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
// @address 0x24d318 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_event_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_event_data_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d338 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_location_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_location_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = effects_restricted_region_add_effect_location_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_location_data_allocator>::free_memory()
{
    g_effect_location_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
// @address 0x24d3d8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_location_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_location_data_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d3f8 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_lightprobe_slot_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_lightprobe_slot_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = effects_restricted_region_add_contrail_location_member(name, "", size, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_lightprobe_slot_data_allocator>::free_memory()
{
    g_effect_lightprobe_slot_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
// @address 0x24d498 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_effect_lightprobe_slot_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    __tls_set_g_effect_lightprobe_slot_data_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d4b8 ?reserve_memory@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_lightprobe_data_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment)
{
    // match: 0x24d4b8: value range assumption guides branch lowering
    __assume(alignment == 0);
    m_member_index = effects_restricted_region_add_counts_member(name, type, size, alignment);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}
// @address 0x24d558 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_lightprobe_data_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_render_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_lightprobe_data_allocator>::free_memory()
{
    effect_lightprobe_data = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}
// @address 0x24d570 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_lightprobe_data_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d590 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_effect_counts_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_counts_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment)
{
    // match: 0x24d590: value range assumption guides branch lowering
    __assume(alignment == 0);
    m_member_index = effects_restricted_region_add_effect_counts_member(name, type, size, alignment);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_update_region, m_member_index);
}
// @address 0x24d630 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_effect_counts_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_counts_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
template<> __forceinline void t_restricted_allocation_manager<k_game_state_update_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_counts_allocator>::free_memory()
{
    g_effect_counts = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}
// @address 0x24d648 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_effect_counts_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<field_proc_t>(0), static_cast<field_proc_t>(0),
    &__tls_set_g_effect_counts_allocator>::deallocate(void *allocation)
{
    free_memory();
}
// @address 0x24d668 ?reserve_memory@?$t_restricted_allocation_manager@$02$1?adopt_old_effect_render_message_queue@@YAXPAX@Z$0A@$1?__tls_set_g_effect_message_queue_allocator@@YAX0@Z@@QAAPAXPBD0IJ@Z
template<>
void *
t_restricted_allocation_manager<k_game_state_shared_region, adopt_old_effect_render_message_queue, static_cast<field_proc_t>(0),
    __tls_set_g_effect_message_queue_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment)
{
    m_member_index = restricted_region_add_message_member(name, type, size, alignment);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}
// @address 0x24d708 ?allocate@?$t_restricted_allocation_manager@$02$1?adopt_old_effect_render_message_queue@@YAXPAX@Z$0A@$1?__tls_set_g_effect_message_queue_allocator@@YAX0@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, adopt_old_effect_render_message_queue, static_cast<field_proc_t>(0),
    __tls_set_g_effect_message_queue_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
template<>
__forceinline void
t_restricted_allocation_manager<k_game_state_shared_region, adopt_old_effect_render_message_queue, static_cast<field_proc_t>(0),
    __tls_set_g_effect_message_queue_allocator>::free_memory()
{
    long member = m_member_index;
    g_effect_message_queue = 0;
    restricted_region_free_member(k_game_state_shared_region, member);
}
// @address 0x24d720 ?deallocate@?$t_restricted_allocation_manager@$02$1?adopt_old_effect_render_message_queue@@YAXPAX@Z$0A@$1?__tls_set_g_effect_message_queue_allocator@@YAX0@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, adopt_old_effect_render_message_queue, static_cast<field_proc_t>(0),
    __tls_set_g_effect_message_queue_allocator>::deallocate(
    void *allocation)
{
    free_memory();
}
// @address 0x24d740 ?clear@?$t_message_queue@Us_effect_message@@$0CAA@@@QAAXXZ
template<class message, long count>
void t_message_queue<message, count>::clear()
{
    message_count.set(0);
    ((c_synchronized_array<(count + 31) / 32> *)&in_use)->set_array(0);
}
#if !defined(_XBOX) || defined(__clang__)
template void t_message_queue<s_effect_message, 512>::clear();
#endif
template<> __forceinline void t_message_queue<s_effect_message, 512>::add_message(const s_effect_message *new_message)
{
    long index = message_count.increment() - 1;
    in_use.set_bit(index, false);
    memcpy(&messages[index], new_message, sizeof(s_effect_message));
    in_use.set_bit(index, true);
}
// @address 0x24d798 ?try_add_message@?$t_message_queue@Us_effect_message@@$0CAA@@@QAA_NPBUs_effect_message@@@Z
template<> bool t_message_queue<s_effect_message, 512>::try_add_message(const s_effect_message *new_message)
{
    if (message_count.peek() + 1 < 512) {
        add_message(new_message);
        return true;
    }
    return false;
}
// @address 0x24d838 ?process_messages@?$t_message_queue@Us_effect_message@@$0CAA@@@QAAXP6AXPAUs_effect_message@@J@ZJ@Z
template<> void t_message_queue<s_effect_message, 512>::process_messages(void (*callback)(s_effect_message *, long), long parameter)
{
    long message_limit = message_count.peek();
    for (long index = 0; index < message_limit; index++) {
        if (in_use.test_bit(index))
            callback(&messages[index], 0);
    }
}
template<long k_bit_count> void c_synchronized_bitvector<k_bit_count>::set_bit(long index, bool set)
{
    long volatile *word = &m_bits.get_member(index >> 5)->value;
    long mask = 1 << (index & 31);
    if (set)
        atomic_or(word, mask);
    else
        atomic_and(word, ~mask);
}
#if !defined(_XBOX) || defined(__clang__)
template void c_synchronized_bitvector<512>::set_bit(long index, bool set);
#endif
// @address 0x515688 ?__tls_set_g_command_script_allocator@@YAXPAX@Z
void __tls_set_g_command_script_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&command_script_data, (s_data_array *)new_address);
}


void effect_detach(long effect_index)
{
    effect_datum *datum = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (datum) {
        object_datum *object = (object_datum *)object_try_and_get_and_verify_type(datum->object_index, _object_mask_all);
        if (object) {
            object_attachment *attachments = (object_attachment *)((char *)object + object->attachments.offset);
            int count = object->attachments.size / sizeof(object_attachment);
            for (int i = 0; i < count; i++) {
                if (attachments[i].attachment_index == effect_index && attachments[i].attachment_type == _object_attachment_type_effect) {
                    attachments[i].attachment_index = -1;
                    break;
                }
            }
        }
    }
}


static __forceinline void effect_looping_sound_stop(long looping_sound_index)
{
    game_looping_sound_datum *sound = datum_get<game_looping_sound_datum>(game_looping_sound_data, looping_sound_index);
    sound->flags.set(_game_looping_sound_unattached_stop_bit, true);
}
static __forceinline void effects_stop_looping_sound(effect_datum *effect)
{
    if (effect->looping_sound_index != -1) {
        effect_looping_sound_stop(effect->looping_sound_index);
        effect->looping_sound_index = -1;
    }
}

// @address 0x2451d0 ?effect_stop@@YAXJ_N@Z
void effect_stop(long effect_index, bool and_delete)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        effects_stop_looping_sound(effect);
        effect->flags.set(_effect_stopped_bit, true);
        if (effect->flags.test(_effect_loop_bit))
            effect->flags.set(_effect_delete_on_stop_bit, and_delete);
        else
            effect_delete_internal(effect_index, true);
    }
}

static __forceinline void effects_datum_initialize_isolated(s_data_array *data, s_datum_header *datum)
{
    memset(datum, 0, data->size);
    if ((unsigned short)data->isolated_next_identifier == 0xffff)
        data->isolated_next_identifier = (short)0x8000;
    datum->identifier = data->isolated_next_identifier;
    data->isolated_next_identifier++;
}

// @address 0x107710 ?datum_new_in_range@@YAJPAUs_data_array@@JJ_N@Z
long datum_new_in_range(s_data_array *data, long minimum_index, long count_indices, bool use_isolated_salt)
{
    long result = -1;
    long absolute_index = -1;
    long index = minimum_index;
    long maximum_index = minimum_index + count_indices < data->count ? minimum_index + count_indices : data->count;
    for (; index < maximum_index; index++) {
        if (!(((unsigned long *)data->in_use_bit_vector)[index >> 5] & (1 << (index & 31)))) {
            absolute_index = index;
            break;
        }
    }
    if (absolute_index == -1 && index < minimum_index + count_indices)
        absolute_index = index;
    if (absolute_index != -1) {
        s_datum_header *datum = (s_datum_header *)(data->data + absolute_index * data->size);
        ((unsigned long *)data->in_use_bit_vector)[absolute_index >> 5] |= 1 << (absolute_index & 31);
        data->actual_count++;
        if (data->count <= absolute_index)
            data->count = absolute_index + 1;
        if (use_isolated_salt)
            effects_datum_initialize_isolated(data, datum);
        else
            ::datum_initialize(data, (s_datum_header *)datum);
        result = absolute_index | ((unsigned short)datum->identifier << 16);
    }
    return result;
}

// @address 0x108008 ?effect_delete_internal@@YAXJ_N@Z
void effect_delete_internal(long effect_index, bool detach)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (detach)
            effect_detach(effect_index);
        effects_stop_looping_sound(effect);
        effect->flags.set(_effect_deleted_bit, true);
        effect->death_delay = effect->object_index == -1 ? definition->death_delay : definition->local_space_death_delay;
    }
}

static __forceinline unsigned long *effect_get_random_seed_address(bool deterministic, const effect_datum *effect)
{
    if (deterministic) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (_rotl(definition->flags, 32 - _effect_must_be_deterministic_bit) & 1)
            return tls_random_seed();
    }
    return (unsigned long *)&effect->random_seed;
}

// @address 0x245998 ?effects_notify_unit_user_change@@YAXJJ_N@Z
void effects_notify_unit_user_change(long unit_index, long user_index, bool first_person)
{
    for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        if (first_person) {
            if (effect->object_index == unit_index && effect->flags.test(_effect_potentially_first_person_bit))
                effect->first_person_player_user_mask |= 1 << user_index;
        } else if ((effect->first_person_player_user_mask & (1 << user_index)) && effect->object_index == unit_index) {
            effect->first_person_player_user_mask &= ~(1 << user_index);
        }
    }
}

// @address 0x245a98 ?effect_real_random_range@@YAMPBD_NPBUeffect_datum@@MM@Z
float effect_real_random_range(const char *purpose, bool potentially_deterministic, const effect_datum *effect, float lower_bound, float upper_bound)
{
    unsigned long *seed = effect_get_random_seed_address(potentially_deterministic, effect);
    return _real_random_range(seed, lower_bound, upper_bound);
}

static __forceinline float effects_scale_random_range_value(const effect_datum *effect, float value, unsigned long mask_a, unsigned long mask_b, short index)
{
    if (mask_a & (1 << index))
        value *= effect->scale_a;
    if (mask_b & (1 << index))
        value *= effect->scale_b;
    return value;
}

// @address 0x245b30 ?effect_real_random_range@@YAMPBD_NPBUeffect_datum@@MMKKF@Z
float effect_real_random_range(const char *purpose, bool potentially_deterministic, const effect_datum *effect, float lower_bound, float upper_bound,
    unsigned long a_scale_flags, unsigned long b_scale_flags, short first_bit_index)
{
    float scaled_minimum = effects_scale_random_range_value(effect, lower_bound, a_scale_flags, b_scale_flags, first_bit_index);
    float scaled_range = effects_scale_random_range_value(effect, upper_bound - lower_bound, a_scale_flags, b_scale_flags, first_bit_index + 1);
    return effect_real_random_range(purpose, potentially_deterministic, effect, 0.0f, scaled_range) + scaled_minimum;
}


// @address 0x245bd0 ?effect_random_direction3d@@YAXPBD_NPBUeffect_datum@@PATreal_vector3d@@@Z
void effect_random_direction3d(const char *purpose, bool potentially_deterministic, const effect_datum *effect, real_vector3d *direction)
{
    unsigned long *seed = effect_get_random_seed_address(potentially_deterministic, effect);
    short index = random_range(seed, 0, 1026);
    *direction = k_random_direction_table[index];
}

// event_allocate (0x235450)
// @address 0x246070 event_allocate
extern "C" long event_allocate(const effect_definition *definition)
{
    bool deterministic = definition->flags.test(_effect_must_be_deterministic_bit);
    long event_count;
    if (definition->flags.test(_effect_parallel_events_bit))
        event_count = definition->events.count;
    else
        event_count = definition->events.count != 0;
    unsigned char priority = definition->priority;
    s_effect_counts *bucket = &g_effect_counts[deterministic];
    long result = -1;
    event_datum *previous = 0;
    long start = deterministic ? 0 : 320;
    if (bucket->allocated_events + event_count <= effect_globals->component_holdbacks[_effect_holdback_type_event].holdbacks[priority].m_budget) {
        for (long i = 0; i < event_count; i++) {
            long event_index = datum_new_in_range(g_event_data, start, 320, !deterministic);
            bucket->allocated_events++;
            g_event_last_allocation_succeeded[priority] = true;
            if (!previous)
                result = event_index;
            else
                previous->next_datum_index = event_index;
            previous = datum_get<event_datum>(g_event_data, event_index);
            previous->block_index = (unsigned char)i;
            previous->next_datum_index = -1;
            previous->counter = 0;
        }
    } else {
        g_event_last_allocation_succeeded[priority] = false;
    }
    return result;
}

// @address 0x2461e0 ?event_destroy@@YAXJE@Z
void event_destroy(long event_datum_index, unsigned char deterministic)
{
    if (event_datum_index != -1) {
        long next_event_index = datum_get<event_datum>(g_event_data, event_datum_index)->next_datum_index;
        if (next_event_index != -1)
            event_destroy(next_event_index, deterministic);
        ::datum_delete(g_event_data, event_datum_index);
        g_effect_counts[deterministic].allocated_events--;
    }
}

// @address 0x246270 ?effect_set_event@@YAXJF@Z
void effect_set_event(long effect_index, short event_block_index)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (event_block_index >= 0 && event_block_index < definition->events.count) {
            event_datum *event = datum_get<event_datum>(g_event_data, effect->event_datum_head);
            if (event->block_index != event_block_index)
                event->flags.set(_event_running_already, false);
            event->block_index = (unsigned char)event_block_index;
            event->flags.set(_event_in_duration_bit, true);
            effect_start_event(effect_index, effect->event_datum_head);
        }
    }
}


__forceinline s_effect_message::s_effect_message(long effect_index, long event_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_index);
    this->m_effect_datum_index = effect_index;
    m_effect_definition_index = effect->definition_index;
    this->m_event_datum_index = event_index;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, m_effect_definition_index);
    m_event_block_index = event->block_index;
    m_priority = ((const effect_event_definition *)definition->events.address)[event->block_index].priority;
    m_event_counter = event->counter;
    m_flags = 0;
}


__forceinline s_effect_message::s_effect_message(long effect_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, effect->event_datum_head);
    this->m_effect_datum_index = effect_index;
    m_effect_definition_index = effect->definition_index;
    m_event_datum_index = effect->event_datum_head;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, m_effect_definition_index);
    m_priority = definition->priority;
    m_event_block_index = event->block_index;
    m_event_counter = event->counter;
    m_flags = 0;
}

__forceinline s_effect_message::s_effect_message(long effect_index, long event_datum_index, unsigned char priority)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    this->m_effect_datum_index = effect_index;
    m_effect_definition_index = effect->definition_index;
    this->m_event_datum_index = event_datum_index;
    m_event_block_index = event->block_index;
    this->m_priority = priority;
    m_event_counter = event->counter;
    m_flags = 0;
}

static __forceinline bool effect_should_skip_event(const effect_datum *effect, long event_block_index)
{
    bool skip = false;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    if (event_block_index >= 0 && event_block_index < definition->events.count) {
        const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event_block_index];
        if (event_definition->skip_fraction > 0.0f &&
            effect_real_random_range("effect_should_skip_event", true, effect, 0.0f, 1.0f) < event_definition->skip_fraction)
            skip = true;
    }
    return skip;
}

// @address 0x249328 ?effect_get_next_event_index@@YAJPAUeffect_datum@@@Z
long effect_get_next_event_index(effect_datum *effect)
{
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, effect->event_datum_head);
    long loop_start_event_index = definition->loop_start_index;
    long last_event_index = definition->events.count - 1;
    long event_index = effect->flags.test(_effect_started_bit) ? event->block_index : -1;
    bool done = false;
    if (effect->is_looping() && loop_start_event_index == -1)
        loop_start_event_index = 0;
    while (!done) {
        done = true;
        if (effect_is_looping(effect) && event_index == last_event_index && loop_start_event_index != -1)
            event_index = loop_start_event_index;
        else
            event_index++;
        if (event_index < definition->events.count && effect_should_skip_event(effect, event_index))
            done = false;
    }
    return event_index;
}


// @address 0x2494c0 ?effect_start_event@@YAXJJ@Z
void effect_start_event(long effect_index, long event_datum_index)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event->block_index];
    event->flags.toggle(_event_in_duration_bit);
    event->flags.set(_event_stopped_bit, false);
    event->time = 0.0f;
    if (!event->flags.test(_event_in_duration_bit)) {
        if (event_definition->delay_bounds.lower == event_definition->delay_bounds.upper)
            event->duration = event_definition->delay_bounds.lower;
        else
            event->duration = effect_real_random_range(
                "effect_start_event 2", true, effect, event_definition->delay_bounds.lower, event_definition->delay_bounds.upper);
        if (event->duration == 0.0f)
            event->flags.toggle(_event_in_duration_bit);
    }
    if (event->flags.test(_event_in_duration_bit)) {
        if (event_definition->duration_bounds.lower == event_definition->duration_bounds.upper)
            event->duration = event_definition->duration_bounds.lower;
        else
            event->duration = effect_real_random_range("effect_start_event 1", true, effect,
                event_definition->duration_bounds.lower, event_definition->duration_bounds.upper);
        if (event->flags.test(_event_running_already)) {
            effect_send_event_restart_message(effect_index, event_datum_index);
        } else {
            event->counter++;
            event_create_particle_systems(effect_index, event_datum_index);
        }
        event_generate_parts(effect_index, event_datum_index, true);
        if (!definition->flags.test(_effect_no_part_reuse_bit))
            event->flags.set(_event_running_already, true);
    }
}

// @address 0x249680 ?effect_restart_all_events@@YAXJ@Z
void effect_restart_all_events(long effect_index)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    long event_index = effect->event_datum_head;
    while (event_index != -1) {
        event_datum *event = datum_get<event_datum>(g_event_data, event_index);
        event->flags.set(_event_in_duration_bit, true);
        effect_start_event(effect_index, event_index);
        event_index = event->next_datum_index;
    }
}


static __forceinline effect_location_datum *effects_location_get(long location_index)
{
    return datum_get<effect_location_datum>(g_effect_location_data, location_index);
}

// @address 0x245490 ?effect_delete_locations@@YAXJ@Z
void effect_delete_locations(long effect_index)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        bool deterministic = effect->flags.test(_effect_deterministic_bit);
        for (long location_block_index = 0; location_block_index < definition->locations.count; location_block_index++) {
            long location_index = effect->location_datum_indices[location_block_index];
            while (location_index != -1) {
                effect_location_datum *location = (effect_location_datum *)effect_datum_try_and_get((const s_data_array *)g_effect_location_data,
                    location_index);
                if (!location)
                    break;
                long next_location_index = location->next_instance_location_index;
                ::datum_delete((s_data_array *)g_effect_location_data, location_index);
                g_effect_counts[deterministic].allocated_locations--;
                location_index = next_location_index;
            }
            effect->location_datum_indices[location_block_index] = -1;
        }
    }
}


// @address 0x248f08 ?process_xsynced_effect@@YAXPBUs_effect_message@@@Z
void process_xsynced_effect(const s_effect_message *message)
{
    const s_effect_message *location_message = message;
    const s_effect_message::s_location_relocated *location_data = &location_message->m_location_relocated;
    effect_location_datum *location = (effect_location_datum *)effect_datum_try_and_get((const s_data_array *)g_effect_location_data,
        location_data->m_location_datum_index);
    if (location) {
        bool restarted = ((unsigned long)location_message->m_flags >> s_effect_message::_restarted_bit) & 1;
        if (g_effect_intermediate_location_count < 128) {
            long render_location_index = g_effect_intermediate_location_count++;
            s_effect_intermediate_location *render_location = &g_effect_intermediate_locations[render_location_index];
            long index = location->intermediate_location_index;
            if (index != -1) {
                s_effect_intermediate_location *last;
                do {
                    last = &g_effect_intermediate_locations[index];
                    index = last->m_next;
                } while (index != -1);
                last->m_next = (short)render_location_index;
            } else {
                location->intermediate_location_index = render_location_index;
            }
            render_location->m_matrix = location_data->m_matrix;
            render_location->m_next = -1;
            render_location->m_flags.set(s_effect_intermediate_location::_restarted_bit, restarted);
        }
    }
}

// @address 0x2458b0 ?effect_delete_first_person_locations@@YAXPAUeffect_datum@@@Z
void effect_delete_first_person_locations(effect_datum *effect)
{
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    bool deterministic = effect->flags.test(_effect_deterministic_bit);
    for (long location_block_index = 0; location_block_index < definition->locations.count; location_block_index++) {
        long *location_index = &effect->location_datum_indices[location_block_index];
        while (*location_index != -1) {
            effect_location_datum *location = effects_location_get(*location_index);
            if (location->node_designator != 0xffff && (location->node_designator & 0x8000)) {
                long next_location_index = location->next_instance_location_index;
                ::datum_delete((s_data_array *)g_effect_location_data, *location_index);
                g_effect_counts[deterministic].allocated_locations--;
                *location_index = next_location_index;
            } else {
                location_index = &location->next_instance_location_index;
            }
        }
    }
}

long effect_location_get_next_valid_index(const effect_datum *effect, long location_index, short type)
{
    long result = location_index;
    if (location_index != -1)
    {
        effect_location_datum *location = effects_location_get(location_index);
        bool first_person = location->node_designator != 0xffff && (location->node_designator & 0x8000);
        bool desired = false;
        switch (type)
        {
        case _effect_camera_mode_first_person_only:
            desired = true;
            break;
        case _effect_camera_mode_both:
            desired = first_person;
            break;
        }
        if (first_person != desired)
            result = effect_location_get_next_valid_index(effect, location->next_instance_location_index, type);
    }
    return result;
}

// event_update_time (0x238b20)
bool event_update_time(long effect_index, long event_datum_index, float delta_time)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    bool finished = event->flags.test(_event_stopped_bit);
    while (delta_time >= 0.0f && !finished) {
        float remaining = event->duration - event->time;
        float elapsed = delta_time;
        bool ended;
        if (delta_time >= remaining) {
            ended = true;
            event->time = event->duration;
            delta_time -= remaining;
            elapsed = remaining;
        } else {
            ended = false;
            event->time += delta_time;
            delta_time = -1.0f;
        }
        if (event->flags.test(_event_in_duration_bit)) {
            if (!effect->flags.test(_effect_invisible_bit)) {
                event_generate_accelerations(effect, event_datum_index, elapsed);
                event_generate_parts(effect_index, event_datum_index, false);
            }
            if (ended) {
                if (definition->flags.test(_effect_parallel_events_bit)) {
                    event->flags.set(_event_stopped_bit, true);
                    finished = true;
                    break;
                } else {
                    long next_event_index = effect_get_next_event_index(effect);
                    if (next_event_index < definition->events.count) {
                        effect_set_event(effect_index, (short)next_event_index);
                        event = datum_get<event_datum>(g_event_data, effect->event_datum_head);
                    } else {
                        finished = true;
                        break;
                    }
                }
            }
        } else if (ended) {
            effect_start_event(effect_index, event_datum_index);
        }
    }
    return finished;
}

// @address 0x24bb58 ?effect_location_get_next_instance@@YAPAUeffect_location_datum@@PBUeffect_datum@@PAJF@Z
effect_location_datum *effect_location_get_next_instance(const effect_datum *effect, long *location_datum_index, short camera_mode)
{
    long next_location_index = effect_location_get_next_valid_index(effect, *location_datum_index, camera_mode);
    effect_location_datum *location = 0;
    *location_datum_index = next_location_index;
    if (next_location_index != -1) {
        location = effects_location_get(next_location_index);
        *location_datum_index = location->next_instance_location_index;
    }
    return location;
}

static __forceinline bool effects_game_clusters_test_reference(const s_game_cluster_bit_vectors *clusters, const s_effect_cluster_reference *cluster_reference)
{
    long bsp_index = cluster_reference->bsp_index;
    long cluster_index = cluster_reference->cluster_index;
    return clusters->bit_vectors[bsp_index].test(cluster_index);
}

static __forceinline bool effects_cluster_visibility_valid(const effect_datum *effect)
{
    return cluster_reference_valid(&effect->cluster_reference) || inl_cinematic_in_progress();
}

// @address 0x249f70 ?effect_update_visibility@@YA_NJ@Z
bool effect_update_visibility(long effect_index)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    bool culled = true;
    if (effect->flags.test(_effect_weather_bit)) {
        culled = g_rasterizer_game_states->weather_enabled == 0;
    } else if (inl_cinematic_in_progress() || definition->flags.test(_effect_can_penetrate_walls_bit)) {
        culled = false;
    } else if (effects_cluster_visibility_valid(effect)) {
        if (definition->flags.test(_effect_must_be_deterministic_bit))
            culled = !effects_game_clusters_test_reference((const s_game_cluster_bit_vectors *)game_globals->cluster_pvs, &effect->cluster_reference);
        else
            culled = !effects_game_clusters_test_reference((const s_game_cluster_bit_vectors *)game_globals->cluster_pvs_local, &effect->cluster_reference);
    }
    if (culled != effect->flags.test(_effect_invisible_bit)) {
        effect->flags.set(_effect_invisible_bit, culled);
        if (culled && !effect->is_looping()) {
            effect_delete_internal(effect_index, true);
            effect = 0;
        }
    }
    return effect == 0;
}

// @address 0x249930 ?effect_update_time@@YA_NJM@Z
bool effect_update_time(long effect_index, float delta_time)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    if (effect->flags.test(_effect_deleted_bit)) {
        if (!(effect->death_delay > 0.0f))
            effect_destroy(effect_index, false);
        else
            effect->death_delay -= delta_time;
    } else if (!effect->flags.test(_effect_stopped_bit)) {
        bool all_finished = true;
        for (long event_index = effect->event_datum_head; event_index != -1; ) {
            if (!event_update_time(effect_index, event_index, delta_time))
                all_finished = false;
            event_datum *event = datum_get<event_datum>(g_event_data, event_index);
            event_index = event->next_datum_index;
        }
        if (all_finished) {
            const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
            if (definition->flags.test(_effect_parallel_events_bit) && effect->is_looping())
                effect_restart_all_events(effect_index);
            else {
                effect_delete_internal(effect_index, true);
                effect = 0;
            }
        }
        if (effect) {
            effect->flags.set(_effect_dynamic_loop_bit, false);
            if (effect->flags.test(_effect_object_deleted_bit))
                effect_delete_internal(effect_index, true);
        }
    }
    return effect == 0;
}

// @address 0x24a148 ?effect_update@@YAXJM@Z
void effect_update(long effect_index, float time_step)
{
    unsigned char done = effect_update_object(effect_index);
    if (done == 0)
        done = effect_update_visibility(effect_index);
    if (done == 0)
        effect_update_time(effect_index, time_step);
}


// @address 0x24c080 ?effect_ping_from_child_projectile@@YAXJPBTreal_vector3d@@@Z
void effect_ping_from_child_projectile(long effect_index, const real_vector3d *vector)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        for (long location_index = 0; location_index < definition->locations.count; location_index++) {
            const effect_location_definition *location_definition = &((const effect_location_definition *)definition->locations.address)[location_index];
            if (location_definition->marker_name == _string_id_global__child && effect->location_datum_indices[location_index] != -1) {
                effect_location_datum *location = effects_location_get(effect->location_datum_indices[location_index]);
                effect->flags.set(_effect_child_location_valid_bit, true);
                location->vector = *vector;
            }
        }
    }
}


// @address 0x24c180 ?effect_ping@@YA_NJJMM_N@Z
bool effect_ping(long effect_index, long effect_definition_index, float scale_a, float scale_b, bool force_restart)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    bool result = false;
    if (effect && effect->definition_index == effect_definition_index) {
        result = true;
        effect->flags.set(_effect_pinged_bit, true);
        if (force_restart || effect->flags.test(_effect_deleted_bit) || effect->flags.test(_effect_stopped_bit))
            effect_start(effect_index);
        effect->scale_a = scale_a;
        effect->scale_b = scale_b;
    }
    return result;
}


// @address 0x1199860 ?render_visibility_collection_globals@@3Us_render_visibility_collection_globals@@A
static __forceinline const s_damage_owner &effects_creation_default_damage_owner()
{
    return *damage_owner_unknown();
}

// @address 0x106bf8 ?effect_creation_data_initialize@@YAXPAUs_effect_creation_data@@@Z
void effect_creation_data_initialize(s_effect_creation_data *effect_creation_data)
{
    memset(effect_creation_data, 0, sizeof(*effect_creation_data));
    effect_creation_data->scale_a_function_reference = 0;
    float one = 1.0f;
    effect_creation_data->definition_index = -1;
    effect_creation_data->scale_a = one;
    effect_creation_data->scale_b = one;
    effect_creation_data->scale_b_function_reference = 0;
    effect_creation_data->change_color_reference = 0;
    effect_creation_data->node_index = -1;
    effect_creation_data->object_index = -1;
    effect_creation_data->parent_particle_index = -1;
    effect_creation_data->damage_owner = effects_creation_default_damage_owner();
    effect_creation_data->input_marker_name = _string_id_empty_string;
    effect_creation_data->explicit_marker_index = -1;
    effect_creation_data->collision = 0;
    effect_creation_data->breakable_surface_event_index = -1;
    *(long *)&effect_creation_data->location = -1;
}
// @address 0x244730 ?effect_in_player_range@@YA_NPBUs_effect_creation_data@@@Z
bool effect_in_player_range(const s_effect_creation_data *creation_data)
{
    bool in_range = true;
    if (creation_data->definition_index != -1 && creation_data->collision &&
        cluster_reference_valid(&creation_data->collision->location.cluster_reference) && !inl_cinematic_in_progress()) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, creation_data->definition_index);
        float minimum_distance = definition->always_play_distance;
        float maximum_distance = definition->never_play_distance;
        if (minimum_distance != 0.0f && maximum_distance != 0.0f) {
            float closest_distance_squared = k_effects_real_max;
            for (long user_index = 0; user_index < 4; user_index++) {
                const s_observer_result *camera = observer_try_and_get_camera(user_index);
                if (camera) {
                    float distance_squared = distance_squared3d(&camera->position, &creation_data->collision->point);
                    if (distance_squared < closest_distance_squared)
                        closest_distance_squared = distance_squared;
                }
            }
            if (closest_distance_squared >= minimum_distance * minimum_distance) {
                if (closest_distance_squared > maximum_distance * maximum_distance)
                    in_range = false;
                else
                    in_range = game_clusters_test(
                        &render_visibility_collection_globals.visible_clusters_bitvectors_frame, creation_data->collision->location.cluster_reference);
            }
        }
    }
    return in_range;
}


// @address 0x24c3a8 ?effect_initialize_lighting_samples@@YAXJPBUs_effect_creation_data@@@Z
void effect_initialize_lighting_samples(long effect_index, const s_effect_creation_data *creation_data)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    s_effect_lightprobe_slot *slot =
        datum_get<s_effect_lightprobe_slot>(g_effect_lightprobe_slot_data, effect->lightprobe_index);
    slot->effect_index = effect_index;
    slot->object_index = creation_data->object_index;
    if (creation_data->collision) {
        slot->m_collision_point = creation_data->collision->point;
        slot->m_collision_normal = creation_data->collision->plane.n;
    } else {
        slot->m_collision_normal = (*global_zero_vector3d);
    }
    slot->death_delay = 0.0f;
}

// @address 0x24c488 ?effect_create_lighting_samples@@YAXPAUeffect_datum@@PBUs_effect_creation_data@@@Z
void effect_create_lighting_samples(effect_datum *effect, const s_effect_creation_data *creation_data)
{
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    bool lightprobe = (definition->flags >> _effect_samples_lightmap_bit) & 1;
    bool lightprobe_always = (definition->flags >> _effect_samples_diffuse_texture_bit) & 1;
    if (lightprobe || lightprobe_always) {
        if ((unsigned long)(((s_data_array *)g_effect_lightprobe_slot_data)->actual_count + 1)
            <= effect_globals->component_holdbacks[_effect_holdback_type_lightprobe].holdbacks[definition->priority].m_budget) {
            effect->lightprobe_index = datum_new((s_data_array *)g_effect_lightprobe_slot_data);
            g_effect_lightprobe_last_allocation_succeeded[definition->priority] = true;
        } else {
            g_effect_lightprobe_last_allocation_succeeded[definition->priority] = false;
        }
    }
}


static const bool debug_effects_lightprobe_sampling = false;
static __forceinline const s_geometry_sample *effect_get_geometry_sample(long lightprobe_index)
{
    const s_geometry_sample *sample = debug_effects_lightprobe_sampling ? 0 : &c_geometry_sampler::m_default_lightprobe_sample;
    if (lightprobe_index != -1) {
        const s_effect_lightprobe *lightprobe = &effect_lightprobe_data[datum_index_to_absolute_index(lightprobe_index)];
        const s_geometry_sample *lightprobe_sample = debug_effects_lightprobe_sampling ? 0 : &lightprobe->m_geometry_sample;
        if (lightprobe->flags.test(s_effect_lightprobe::_initialized_bit))
            sample = lightprobe->flags.test(s_effect_lightprobe::_valid_bit) ? &lightprobe->m_geometry_sample : lightprobe_sample;
    }
    return sample;
}

// @address 0x24c860 ?effect_update_weather_occlusion@@YAXPBVc_particle_system_definition@@@Z
void effect_update_weather_occlusion(const c_particle_system_definition *particle_system_definition)
{
    effect_weather_occlusion_bounds.m_transform.scale = 1.0f;
    effect_weather_occlusion_bounds.m_transform.forward = *global_down3d;
    effect_weather_occlusion_bounds.m_transform.left = *global_left3d;
    effect_weather_occlusion_bounds.m_transform.up = *global_forward3d;
    effect_weather_occlusion_bounds.m_transform.position = *global_origin3d;
    float extent = particle_system_definition->m_lod_out_distance * 1.5f;
    if (!(effect_weather_occlusion_bounds.m_extents.j <= extent))
        extent = effect_weather_occlusion_bounds.m_extents.j;
    effect_weather_occlusion_bounds.m_extents.i = 10.0f;
    effect_weather_occlusion_bounds.m_extents.j = extent;
    effect_weather_occlusion_bounds.m_extents.k = extent;
}


extern "C" {
// @address 0x7dfe80 g_light_volume_gpu_update_shader
// @address 0x7e00f0 g_beam_gpu_update_shader

// @address 0x7e0184 g_beam_gpu_render_shader

}

// @address 0x7dff14 g_light_volume_gpu_render_shader
#if !defined(_XBOX) || defined(__clang__)
extern "C" {
s_gpu_global_vertex_shader<c_light_volume_gpu::s_render_vertex_shader_constant_list> g_light_volume_gpu_render_shader =
{
    0, { { 0, g_light_volume_gpu_render_shader.constants.slots, c_light_volume_gpu::s_render_vertex_shader_constant_list::slot_count, 0, {} } },
    _vertex_type_light_volume
};
}
#endif
// @address 0x243e50 ?effects_initialize_for_new_map@@YAXXZ
void effects_initialize_for_new_map(void)
{
    int particle_limits_definition_index;
    s_data_array *effect_data;
    s_data_array *event_data;
    s_data_array *effect_location_data;
    s_data_array *lightprobe_slot_data;
    int reset_count;
    s_effect_counts *effect_counts;
    long *deterministic_location_count_address;
    particle_limits_definition_index = global_game_globals->effect_globals.index;
    if (particle_limits_definition_index != -1) {
        effect_globals = (s_effect_globals_definition *)global_tag_instances
            [datum_index_to_absolute_index(particle_limits_definition_index)].definition;
    } else {
        effect_globals = 0;
    }
    effect_data = ::effect_data;
    effect_data->valid = 1;
    data_delete_all(effect_data);
    event_data = g_event_data;
    event_data->valid = 1;
    data_delete_all((s_data_array *)event_data);
    effect_location_data = (s_data_array *)g_effect_location_data;
    effect_location_data->valid = 1;
    data_delete_all((s_data_array *)effect_location_data);
    lightprobe_slot_data = (s_data_array *)g_effect_lightprobe_slot_data;
    lightprobe_slot_data->valid = 1;
    data_delete_all((s_data_array *)lightprobe_slot_data);
    c_particle_system::initialize_for_map();
    c_contrail_system::initialize_for_map();
    light_volume_system_initialize_for_map();
    c_beam_system::initialize_for_map();
    reset_count = 0;
    effect_counts = g_effect_counts;
    g_effect_render_message_count = reset_count;
    effect_counts[1].allocated_effects = 0;
    effect_counts[0].allocated_effects = 0;
    effect_counts[1].allocated_events = 0;
    effect_counts[0].allocated_events = 0;
    deterministic_location_count_address = &effect_counts[1].allocated_locations;
    *deterministic_location_count_address = 0;
    g_effect_location_warning_count = reset_count;
    effect_counts[0].allocated_locations = 0;
}
// @address 0x243f30 ?effects_dispose_from_old_map@@YAXXZ
void effects_dispose_from_old_map(void)
{
 ((s_data_array *)g_beam_gpu_row_data)->valid = 0;
 ((s_data_array *)g_beam_gpu_data)->valid = 0;
 g_beam_gpu_update_shader.vertex_shader.shader_reference = 0;
 g_beam_gpu_update_shader.pixel_shader.shader_reference = 0;
 g_beam_gpu_render_shader.shader_reference = 0;
 ((s_data_array *)g_beam_data)->valid = 0;
 ((s_data_array *)g_beam_location_data)->valid = 0;
 ((s_data_array *)g_beam_system_data)->valid = 0;
 ((s_data_array *)g_light_volume_gpu_row_data)->valid = 0;
 ((s_data_array *)g_light_volume_gpu_data)->valid = 0;
 g_light_volume_gpu_update_shader.vertex_shader.shader_reference = 0;
 g_light_volume_gpu_update_shader.pixel_shader.shader_reference = 0;
 g_light_volume_gpu_render_shader.shader_reference = 0;
 ((s_data_array *)g_light_volume_data)->valid = 0;
 g_light_volume_location_data->valid = 0;
 ((s_data_array *)g_light_volume_system_data)->valid = 0;
 c_contrail_system::dispose_from_map();
 c_particle_system::dispose_from_map();
 (::effect_data)->valid = 0;
 effect_globals = 0;
 (g_event_data)->valid = 0;
 ((s_data_array *)g_effect_location_data)->valid = 0;
 ((s_data_array *)g_effect_lightprobe_slot_data)->valid = 0;
 reset_effect_render_message_queue(true);
 g_effect_render_message_count = 0;
}

static __forceinline float effects_random_fraction(const char *name, bool deterministic, const effect_datum *effect)
{
    unsigned long *seed = effect_get_random_seed_address(deterministic, effect);
    random_seed_next(seed);
    return (float)(double)(*seed >> 16) * k_random_word_normalization;
}
// @address 0x245c78 ?effect_random_translational_velocity@@YAXPBD_NPBUeffect_datum@@PBTreal_vector3d@@PAT2@4MMMKK@Z
void effect_random_translational_velocity(const char *purpose, bool potentially_deterministic, const effect_datum *effect,
    const real_vector3d *forward, real_vector3d *direction, real_vector3d *velocity, float lower_bound, float upper_bound, float cone_angle,
    unsigned long a_scale_flags, unsigned long b_scale_flags)
{
    float speed = effect_real_random_range(purpose, potentially_deterministic, effect, lower_bound, upper_bound, a_scale_flags, b_scale_flags, 0);
    float scaled_angle = effects_scale_random_range_value(effect, cone_angle, a_scale_flags, b_scale_flags, 2);
    cone_angle = effects_random_fraction(purpose, potentially_deterministic, effect) * scaled_angle;
    *direction = *forward;
    if (cone_angle != 0.0f) {
        real_vector3d axis;
        effect_random_direction3d(purpose, potentially_deterministic, effect, &axis);
        rotate_vector_about_axis(direction, &axis, (float)sin(cone_angle), (float)cos(cone_angle));
    }
    velocity->i = direction->i * speed;
    velocity->j = direction->j * speed;
    velocity->k = direction->k * speed;
}

// @address 0x24a8a0 ?effect_get_part_to_node@@YAXPBUeffect_part_definition@@PBUreal_matrix4x3@@PAU2@@Z
void effect_get_part_to_node(const effect_part_definition *part_definition, const real_matrix4x3 *location_matrix, real_matrix4x3 *part_to_node)
{
    matrix4x3_rotation_from_angles(part_to_node, part_definition->euler_angles.yaw, part_definition->euler_angles.pitch, 0.0f);
    part_to_node->position = part_definition->offset;
    matrix4x3_multiply(location_matrix, part_to_node, part_to_node);
}

// @address 0x249c68 ?effect_update_object@@YA_NJ@Z
bool effect_update_object(long effect_index)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    if (effect->flags.test(_effect_deleted_bit) && effect->flags.test(_effect_pinged_bit)) {
        effect_send_restart_message(effect_index);
        if (effect->lightprobe_index != -1 && !definition->flags.test(_effect_force_use_own_lightprobe_bit))
            effect_send_sample_lightmap_message(effect_index);
        effect->flags.set(_effect_deleted_bit, false);
    }
    effect->flags.set(_effect_pinged_bit, false);
    if (!effect->flags.test(_effect_deleted_bit)) {
        if (effect->object_index != -1) {
            if (!object_try_and_get_and_verify_type(effect->object_index, _object_mask_all)) {
                effect_destroy(effect_index, false);
                effect = 0;
            }
            effect_get_location_from_object(effect);
            bool started = effect->flags.test(_effect_loop_bit) || effect->flags.test(_effect_dynamic_loop_bit);
            if (started) {
                long object_index = effect->object_index;
                bool value_valid = false;
                long root_object_index = -1;
                long parent_index = effect->object_index;
                while (parent_index != -1) {
                    root_object_index = parent_index;
                    parent_index = object_get(parent_index)->parent_object_index;
                }
                bool visible = false;
                if ((object_header_get(root_object_index)->flags & FLAG(_object_header_active_bit)) != 0 && !object_is_hidden(object_index))
                    visible = true;
                if (visible) {
                    bool first_deterministic = true;
                    bool second_deterministic = true;
                    long first_function = effect->scale_a_function_reference;
                    value_valid = first_function == 0 ||
                        object_get_function_value(
                            object_index, first_function, effect->definition_index, &effect->scale_a, &first_deterministic);
                    long second_function = effect->scale_b_function_reference;
                    if (second_function != 0)
                        object_get_function_value(effect->object_index, second_function, effect->definition_index, &effect->scale_b, &second_deterministic);
                    if (definition->flags.test(_effect_must_be_deterministic_bit) && !(first_deterministic && second_deterministic)) {
                        effect_delete_internal(effect_index, true);
                        effect = 0;
                    }
                } else {
                    effect->scale_a = k_real_zero_storage;
                    effect->scale_b = k_real_zero_storage;
                }
                if (!value_valid) {
                    if (definition->flags.test(_effect_deleted_when_inactive_bit)) {
                        effect_delete_internal(effect_index, true);
                        effect = 0;
                    } else if (!effect->flags.test(_effect_stopped_bit)) {
                        effect_stop(effect_index, false);
                    }
                } else if (effect->flags.test(_effect_stopped_bit)) {
                    if (effect->flags.test(_effect_delete_on_stop_bit)) {
                        effect_delete_internal(effect_index, true);
                        effect = 0;
                    } else {
                        effect_start(effect_index);
                    }
                }
            }
        }
    }
    return effect == 0;
}
static __forceinline void effects_first_person_weapon_get_worldspace_node_matrix(long user_index, long object_index, short node_index, real_matrix4x3 *matrix)
{
    s_first_person_weapon_user_data *first_person = &((s_first_person_weapon_user_data *)g_first_person_weapon_data)[user_index];
    long weapon_slot = first_person_weapon_get_weapon_slot(user_index, object_index);
    matrix4x3_multiply(&first_person->estimated_root_matrix, &first_person->weapon[weapon_slot].node_matrices[node_index], matrix);
}
static __forceinline short effects_real_node_index(short node_index)
{
    return node_index == -1 ? -1 : node_index & 0x7fff;
}
static __forceinline void effects_accelerate_scale(real_vector3d *vector, float scale)
{
    vector->i *= scale;
    vector->j *= scale;
    vector->k *= scale;
}
static __forceinline float effects_accelerate_normalize(real_vector3d *vector)
{
    float length = sqrtf(vector->i * vector->i + vector->j * vector->j + vector->k * vector->k);
    if (fabsf(length) >= k_effects_minimum_intensity)
        effects_accelerate_scale(vector, 1.0f / length);
    return length;
}
static __forceinline effect_location_datum *effects_accelerate_next_location(const effect_datum *effect, long *location_index)
{
    long next_location_index = effect_location_get_next_valid_index(effect, *location_index, _effect_camera_mode_independent);
    effect_location_datum *location = 0;
    *location_index = next_location_index;
    if (next_location_index != -1) {
        location = effects_location_get(next_location_index);
        *location_index = location->next_instance_location_index;
    }
    return location;
}
// @address 0x24a548 event_generate_accelerations
extern "C" void event_generate_accelerations(effect_datum *effect, long event_datum_index, float delta_time)
{
    if (delta_time <= 0.0f)
        return;
    long object_index = effect->object_index;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event->block_index];
    if (object_index == -1)
        return;
    const object_datum *object = object_get(object_index);
    const _object_definition *object_definition = TAG_GET('obje', const _object_definition, object->definition_index);
    for (long acceleration_index = 0; acceleration_index < event_definition->accelerations.count; acceleration_index++) {
        const effect_acceleration_definition *acceleration = &(
            (const effect_acceleration_definition *)event_definition->accelerations.address)[acceleration_index];
        short location_index = acceleration->location_index;
        if (location_index == -1)
            continue;
        long instance_index = effect->location_datum_indices[location_index];
        effect_location_datum *location;
        while ((location = effects_accelerate_next_location(effect, &instance_index)) != 0) {
            if (!definition->flags.test(_effect_must_be_deterministic_bit))
                continue;
            real_point3d position;
            real_vector3d direction;
            if (location->node_designator != 0xffff) {
                real_matrix4x3 node_matrix;
                effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
                float offset_x = node_matrix.scale * location->matrix.position.x;
                float offset_y = node_matrix.scale * location->matrix.position.y;
                float offset_z = node_matrix.scale * location->matrix.position.z;
                float forward_x = location->matrix.forward.i;
                float forward_y = location->matrix.forward.j;
                float forward_z = location->matrix.forward.k;
                position.x = (node_matrix.forward.i * offset_x + (node_matrix.up.i * offset_z + node_matrix.left.i * offset_y)) + node_matrix.position.x;
                position.y = (node_matrix.forward.j * offset_x + (node_matrix.up.j * offset_z + node_matrix.left.j * offset_y)) + node_matrix.position.y;
                position.z = (node_matrix.forward.k * offset_x + (node_matrix.up.k * offset_z + node_matrix.left.k * offset_y)) + node_matrix.position.z;
                direction.i = node_matrix.forward.i * forward_x + (node_matrix.up.i * forward_z + node_matrix.left.i * forward_y);
                direction.j = node_matrix.forward.j * forward_x + (node_matrix.up.j * forward_z + node_matrix.left.j * forward_y);
                direction.k = node_matrix.forward.k * forward_x + (node_matrix.up.k * forward_z + node_matrix.left.k * forward_y);
            } else {
                position = location->matrix.position;
                direction = location->matrix.forward;
            }
            real_vector3d velocity;
            ::_random_vector_in_cone3d((unsigned long *)(tls_random_seed()), (char const *)("effect-object-accelerate"),
                (char const *)("..\\effects\\effects.cpp"), 0x17cf, &direction, acceleration->inner_cone_angle,
                acceleration->outer_cone_angle, &velocity);
            effects_accelerate_normalize(&velocity);
            float scale = (float)game_time_globals->tick_rate * delta_time;
            effects_accelerate_scale(&velocity, scale * acceleration->acceleration * object_definition->acceleration_scale);
            object_set_damage_owner(effect->object_index, &effect->damage_owner, false);
            object_apply_acceleration(effect->object_index, -1, &position, &velocity, 0);
        }
    }
}

// @address 0x24bbc0 ?effect_get_node_matrix@@YAXPBUeffect_datum@@FPAUreal_matrix4x3@@@Z
void effect_get_node_matrix(const effect_datum *effect, short node_designator, real_matrix4x3 *node_matrix)
{
    if (node_designator != -1 && (node_designator & 0x8000) && effect->first_person_weapon_user_mask) {
        effects_first_person_weapon_get_worldspace_node_matrix(
            effect->first_person_weapon_user_index, effect->object_index, effects_real_node_index(node_designator), node_matrix);
    } else {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        unsigned char position_only = (definition->flags >> _effect_locations_hybrid_world_local_bit) & 1;
        if (position_only) {
            node_matrix->scale = 1.0f;
            node_matrix->matrix3x3 = global_identity4x3->matrix3x3;
            node_matrix->position = object_get_node_matrix(effect->object_index, effects_real_node_index(node_designator))->position;
        } else {
            memcpy(node_matrix, object_get_node_matrix(effect->object_index, effects_real_node_index(node_designator)), sizeof(real_matrix4x3));
        }
    }
}

static __forceinline unsigned short effects_local_random()
{
    unsigned long *seed = get_local_random_seed_address();
    random_seed_next(seed);
    return (unsigned short)(*seed >> 16);
}
static __forceinline long game_looping_sound_new(long definition_index, long effect_index)
{
    long looping_sound_index = datum_new(game_looping_sound_data);
    if (looping_sound_index != -1) {
        game_looping_sound_datum *sound = datum_get<game_looping_sound_datum>(game_looping_sound_data, looping_sound_index);
        sound->type = _game_looping_sound_effect;
        sound->state = _game_looping_sound_inactive;
        sound->flags.clear();
        sound->flags.set(_game_looping_sound_audible_last_frame_bit, true);
        sound->scale = 0.0f;
        sound->definition_index = definition_index;
        sound->playback_designator = -1;
        sound->object_attachment_index = -1;
        sound->effect.effect_index = effect_index;
        sound->flags.set(_game_looping_sound_not_attachment_bit, true);
    }
    return looping_sound_index;
}
// @address 0x2452a8 ?effect_start@@YAXJ@Z
void effect_start(long effect_index)
{
    c_aoe_damage_batchifier batch;
    global_batchifier_pointer = &batch;
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    effect->flags.set(_effect_started_bit, false);
    effect->flags.set(_effect_stopped_bit, false);
    if (definition->user_random == 0)
        effect->random_seed = effects_local_random();
    else
        effect->random_seed = definition->user_random;
    if (definition->flags.test(_effect_parallel_events_bit)) {
        effect_restart_all_events(effect_index);
    } else {
        long next_event_index = effect_get_next_event_index(effect);
        if (next_event_index < definition->events.count)
            effect_set_event(effect_index, (short)next_event_index);
        else
            effect_delete_internal(effect_index, true);
    }
    long sound_definition_index = definition->looping_sound.index;
    if (sound_definition_index != -1 && definition->looping_sound_location_index != -1 && !effect->flags.test(_effect_do_not_make_sounds_bit) && effect->looping_sound_index == -1) {
        long location_index = effect->location_datum_indices[definition->looping_sound_location_index];
        effect_location_datum *location = effect_location_get_next_instance(effect, &location_index, _effect_camera_mode_independent);
        if (location)
            effect->looping_sound_index = game_looping_sound_new(sound_definition_index, effect_index);
    }
    global_batchifier_pointer = 0;
    effect->flags.set(_effect_started_bit, true);
    batch.flush();
}

static __forceinline effect_location_datum *effects_next_location_instance(const effect_datum *effect, long *location_index, short type)
{
    *location_index = effect_location_get_next_valid_index(effect, *location_index, type);
    effect_location_datum *location = 0;
    if (*location_index != -1) {
        location = effects_location_get(*location_index);
        *location_index = location->next_instance_location_index;
    }
    return location;
}
// @address 0x246ba0 effect_get_first_valid_location
extern "C" const real_matrix4x3 *effect_get_first_valid_location(const effect_datum *effect, real_matrix4x3 *storage)
{
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    effect_location_datum *location = 0;
    for (long location_block_index = 0; location_block_index < definition->locations.count; location_block_index++) {
        long location_index = effect->location_datum_indices[location_block_index];
        if (location_index != -1) {
            location = effects_next_location_instance(effect, &location_index, _effect_camera_mode_independent);
            break;
        }
    }
    if (location) {
        if (location->node_designator != 0xffff && effect->object_index != -1) {
            real_matrix4x3 node_matrix;
            effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
            matrix4x3_multiply(&node_matrix, &location->matrix, storage);
            return storage;
        }
        return &location->matrix;
    }
    return 0;
}
// @address 0xca978 ?scenario_location_from_point@@YAXPAUs_location@@PBTreal_point3d@@@Z
// @address 0x246c88 ?effect_compute_scenario_location@@YA_NPAUeffect_datum@@@Z
bool effect_compute_scenario_location(effect_datum *effect)
{
    real_matrix4x3 matrix;
    const real_matrix4x3 *location_matrix = effect_get_first_valid_location(effect, &matrix);
    if (location_matrix) {
        scenario_location_from_point(&effect->location, &location_matrix->position);
    } else {
        location_invalidate(&effect->location);
    }
    return effect->cluster_reference.bsp_index != -1;
}

// @address 0x246d00 ?effect_get_transformed_location@@YAPBUreal_matrix4x3@@PBUeffect_datum@@PBUeffect_location_datum@@PAU1@@Z
const real_matrix4x3 *effect_get_transformed_location(const effect_datum *effect, const effect_location_datum *location, real_matrix4x3 *storage)
{
    if (location->node_designator != 0xffff && effect->object_index != -1) {
        real_matrix4x3 node_matrix;
        effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
        matrix4x3_multiply(&node_matrix, &location->matrix, storage);
        return storage;
    } else {
        return &location->matrix;
    }
}
static __forceinline const real_matrix4x3 *effects_first_person_weapon_get_camera_relative_node_matrix(long user_index, long object_index, short node_index)
{
    long weapon_slot = first_person_weapon_get_weapon_slot(user_index, object_index);
    s_first_person_weapon_user_data *first_person = &((s_first_person_weapon_user_data *)g_first_person_weapon_data)[user_index];
    first_person_weapon_data *weapon = &first_person->weapon[weapon_slot];
    return &weapon->node_matrices[node_index];
}

static __forceinline void effects_build_location(const effect_datum *effect, short node_index, real_matrix4x3 *matrix, bool first_person)
{
    if (first_person && node_index != -1 && (node_index & 0x8000) && effect->first_person_weapon_user_mask) {
        memcpy(matrix,
            effects_first_person_weapon_get_camera_relative_node_matrix(
                effect->first_person_weapon_user_index, effect->object_index, effects_real_node_index(node_index)),
            sizeof(real_matrix4x3));
    } else {
        effect_get_node_matrix(effect, node_index, matrix);
    }
}
// @address 0x246d70 ?effect_get_transformed_location_world_or_local@@YAPBUreal_matrix4x3@@PBUeffect_datum@@PBUeffect_location_datum@@PAU1@_N@Z
const real_matrix4x3 *effect_get_transformed_location_world_or_local(
    const effect_datum *effect, const effect_location_datum *location, real_matrix4x3 *storage, bool local)
{
    const real_matrix4x3 *result = 0;
    bool built = false;
    if (location->node_designator != 0xffff && effect->object_index != -1) {
        real_matrix4x3 node_matrix;
        effects_build_location(effect, (short)location->node_designator, &node_matrix, local);
        matrix4x3_multiply(&node_matrix, &location->matrix, storage);
        result = storage;
        built = true;
    }
    if (!built)
        result = &location->matrix;
    return result;
}


// @address 0x8e6408 c_particle_state_list::x_force_used_states
#if !defined(_XBOX) || defined(__clang__)
extern "C" {
unsigned long c_particle_state_list::x_force_used_states;
}
#endif

// @address 0x2475c0 ?effect_update_particle_locations@@YAXPBUeffect_datum@@PAVc_particle_system@@PBUreal_matrix4x3@@@Z
void effect_update_particle_locations(const effect_datum *effect, c_particle_system *particle_system, const real_matrix4x3 *matrix_override)
{
    const c_particle_system_definition *definition = particle_system->get_particle_system_definition();
    short camera_mode = definition->m_camera_mode;
    bool coordinate_system = definition->m_coordinate_system != 0;
    c_particle_state_list state_list;
    state_list.set_particle_system(particle_system);
    long location_block_index = definition->m_location_index;
    if (location_block_index != -1) {
        long particle_location_index = particle_system->get_first_location_index();
        long previous_location_index = -1;
        long location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[location_block_index], camera_mode);
        while (location_index != -1) {
            const effect_location_datum *location = effects_location_get(location_index);
            if (particle_location_index == -1)
                particle_location_index = particle_system->add_particle_location();
            if (particle_location_index != -1) {
                ::c_particle_location *particle_location = datum_get<c_particle_location>(g_particle_location_data_array, particle_location_index);
                long render_location_index = location->intermediate_location_index;
                while (render_location_index != -1) {
                    const s_effect_intermediate_location *render_location = &g_effect_intermediate_locations[render_location_index];
                    if (TEST_BIT(render_location->m_flags.get(), s_effect_intermediate_location::_restarted_bit)) {
                        const real_matrix4x3 *render_matrix = &render_location->m_matrix;
                        particle_location->m_flags &= ~FLAG(c_particle_location::_location_ever_pulsed_bit);
                        particle_location->set_matrix(render_matrix);
                        state_list.update_particle_location(particle_location);
                        int particle_count = particle_location_pulse(particle_location, 0.0f, &state_list);
                        particle_system->m_particle_count += particle_count;
                    }
                    render_location_index = render_location->m_next;
                }
                real_matrix4x3 location_matrix;
                particle_location->set_matrix(matrix_override
                        ? matrix_override
                        : effect_get_transformed_location_world_or_local(effect, location, &location_matrix, coordinate_system));
                particle_location->set_first_person(location->node_designator != 0xffff && (location->node_designator & 0x8000));
                if ((_rotl(particle_location->m_flags, 32 - c_particle_location::_location_ever_pulsed_bit) & 1) == 0) {
                    state_list.set_particle_location(particle_location);
                    int particle_count = particle_location_pulse(particle_location, 0.0f, &state_list);
                    particle_system->m_particle_count += particle_count;
                }
                previous_location_index = particle_location_index;
                particle_location_index = particle_location->get_next_location();
            }
            location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, camera_mode);
        }
        if (particle_location_index != -1)
            particle_system->remove_further_particle_locations(previous_location_index);
    }
}

// @address 0x132760 material_effect_create_effects
extern "C" int material_effect_create_effects(const long *effect_indices, const real_point3d *origin, const real_vector3d *forward,
    const real_vector3d *normal, const s_location *location, const real_plane3d *location_constraint_plane)
{
    int result = 0;
    const long *effect = &effect_indices[3];
    real_point3d offset_origin;
    offset_origin.x = normal->i * 0.01f + origin->x;
    offset_origin.y = normal->j * 0.01f + origin->y;
    offset_origin.z = normal->k * 0.01f + origin->z;
    int count = 3;
    do {
        long effect_index = *effect;
        if (effect_index != -1 && g_restricted_address[k_game_state_update_region] != 0) {
            effect_new_from_point_vector(effect_index, (char *)&offset_origin, (char *)forward, (char *)normal, _match_normal_markers, _effect_not_deterministic, (char *)location_constraint_plane, (char *)location);
            result = 1;
        }
        --count;
        ++effect;
    } while ((unsigned int)count != 0);
    return result;
}
// @address 0x248108 ?event_request_light_volume_system_location@@YAXJJPBUeffect_part_definition@@PBUreal_matrix4x3@@_N@Z
void event_request_light_volume_system_location(
    long effect_index, long event_datum_index, const effect_part_definition *part_definition, const real_matrix4x3 *part_to_world, bool first_person)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    if (!event->flags.test(_event_running_already)) {
        real_vector3d velocity;
        real_vector3d direction;
        effect_random_translational_velocity("event-request-light_volume-system", false, effect, &part_to_world->forward, &direction, &velocity,
            part_definition->velocity_lower_bound, part_definition->velocity_upper_bound, part_definition->velocity_cone_angle, part_definition->a_scales, part_definition->b_scales);
        s_effect_message message(effect_index, event_datum_index);
        message.m_type = s_effect_message::k_add_light_volume_system_location;
        message.m_priority = part_definition->priority;
        memcpy(&message.m_add_light_volume_system_location.m_matrix, part_to_world, sizeof(real_matrix4x3));
        message.m_add_light_volume_system_location.m_velocity = velocity;
        message.m_add_light_volume_system_location.m_random_seed =
            (unsigned long)(effect_real_random_range("event-request-light_volume-system", false, effect, 0.0f, 1.0f) * 4294967296.0f);
        message.m_flags = 0;
        effect_queue_message(&message);
    }
}

// @address 0x24e208 ?update_position@s_screen_effect_datum@@QAA_NXZ
bool s_screen_effect_datum::update_position()
{
    bool result = true;
    if (position_type == 1) {
        result = object_try_and_get_and_verify_type(position.attached_to_object.object_index, _object_mask_all) != 0;
        if (result)
            matrix4x3_transform_point(
                object_get_node_matrix(position.attached_to_object.object_index, position.attached_to_object.node_index),
                &position.attached_to_object.node_position, &world_position);
    }
    return result;
}

// @address 0x24d8b8 ?try_to_append_message_queue@?$t_message_queue@Us_effect_message@@$0CAA@@@QAAJPAV1@@Z
template<> long t_message_queue<s_effect_message, 512>::try_to_append_message_queue(t_message_queue *source)
{
    long count = source->message_count.peek();
    long failed = 0;
    for (long index = 0; index < count; index++) {
        if (source->in_use.test_bit(index) && !try_add_message(&source->messages[index]))
            failed++;
    }
    return failed;
}

static __forceinline long effects_prepend_message_queue(t_message_queue<s_effect_message, 512> *queue, t_message_queue<s_effect_message, 512> *source)
{
    long count = source->message_count.peek();
    long failed = source->try_to_append_message_queue(queue);
    queue->clear();
    failed += queue->try_to_append_message_queue(source);
    source->message_count.set(count);
    return failed;
}
// @address 0x24d150 ?adopt_old_effect_render_message_queue@@YAXPAX@Z
void adopt_old_effect_render_message_queue(void *old_base_address)
{
    effects_prepend_message_queue((t_message_queue<s_effect_message, 512> *)g_effect_message_queue, (t_message_queue<s_effect_message, 512> *)old_base_address);
}

// @address 0x249028 effect_send_restart_message
extern "C" void effect_send_restart_message(long effect_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    s_effect_message message(effect_index, effect->event_datum_head, definition->priority);
    message.m_type = s_effect_message::k_effect_restarted;
    effects_add_render_message(&message);
    effect_send_relocated_messages(effect_index, true);
}

// @address 0x249130 effect_send_event_restart_message
extern "C" void effect_send_event_restart_message(long effect_index, long event_datum_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    s_effect_message message(effect_index, event_datum_index, ((const effect_event_definition *)definition->events.address)[event->block_index].priority);
    message.m_type = s_effect_message::k_event_restarted;
    unsigned long count = g_effect_render_message_count + 1;
    if (count <= effect_globals->component_holdbacks[_effect_holdback_type_effect_message].holdbacks[message.m_priority].m_budget) {
        g_effect_render_message_count = count;
        ((t_message_queue<s_effect_message, 512> *)g_effect_message_queue)->try_add_message(&message);
    }

}

// @address 0x249238 ?effect_send_sample_lightmap_message@@YAXJ@Z
void effect_send_sample_lightmap_message(long effect_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    s_effect_message message(effect_index, effect->event_datum_head, definition->priority);
    message.m_type = s_effect_message::k_effect_sample_lightmap;
    effects_add_render_message(&message);
}

// @address 0x24c288 ?effect_update_attached_sound@@YA_NJPATreal_point3d@@PATreal_vector3d@@PAM@Z
bool effect_update_attached_sound(long effect_index, real_point3d *out_position, real_vector3d *out_direction, float *out_scale)
{
    bool result = false;
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (definition->looping_sound_location_index != -1) {
            long location_index = effect->location_datum_indices[definition->looping_sound_location_index];
            effect_location_datum *location = effect_location_get_next_instance(effect, &location_index, _effect_camera_mode_independent);
            if (location) {
                real_matrix4x3 matrix;
                const real_matrix4x3 *transform = effect_get_transformed_location(effect, location, &matrix);
                *out_position = transform->position;
                // match: 0x24c288: pointer __restrict qualifier prevents alias reload
                real_vector3d *__restrict forward = out_direction;
                *forward = transform->forward;
                if (definition->looping_sound_event_index != 0xff)
                    *out_scale = effect->scale_a;
                else
                    *out_scale = 1.0f;
                result = true;
            }
        }
    }
    return result;
}

static __forceinline effect_location_datum *effects_handle_deleted_next_location(const effect_datum *effect, long *location_index)
{
    long next_location_index = effect_location_get_next_valid_index(effect, *location_index, _effect_camera_mode_independent);
    effect_location_datum *location = 0;
    *location_index = next_location_index;
    if (next_location_index != -1) {
        location = effects_location_get(next_location_index);
        *location_index = location->next_instance_location_index;
    }
    return location;
}
static __forceinline void effects_handle_deleted_localize_location(const effect_datum *effect, effect_location_datum *location)
{
    if (location->node_designator != 0xffff && effect->object_index != -1) {
        real_matrix4x3 node_matrix;
        effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
        matrix4x3_multiply(&node_matrix, &location->matrix, &location->matrix);
    }
}
// @address 0x107860 ?effect_handle_deleted_object@@YAXJ@Z
void effect_handle_deleted_object(long effect_index)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    if (effect->flags.test(_effect_stopped_bit)) {
        effect->flags.set(_effect_deleted_bit, true);
        effect->death_delay = definition->death_delay;
    } else {
        effect->flags.set(_effect_object_deleted_bit, true);
    }
    for (long index = 0; index < definition->locations.count; index++) {
        long location_index = effect->location_datum_indices[index];
        effect_location_datum *location;
        while ((location = effects_handle_deleted_next_location(effect, &location_index)) != 0) {
            effects_handle_deleted_localize_location(effect, location);
            // match: 0x107860: short pun keeps li -1 + sth; plain -1/0xffff folds to lis+ori+sth with an RA cascade.
            *(short *)&location->node_designator = -1;
        }
    }
    effect_compute_scenario_location(effect);
    effect->flags.set(_effect_potentially_first_person_bit, false);
    effect->first_person_player_user_mask = 0;
    effect->first_person_weapon_user_mask = false;
    effect->first_person_weapon_user_index = 0;
    effect->object_index = -1;
}

static __forceinline bool effects_status_attachment_is_valid(const effect_datum *effect)
{
    bool valid = effect->parent_particle_index == -1 || effects_particle_try_and_get(effect->parent_particle_index) != 0;
    return valid;
}
static __forceinline bool effects_status_flag_test(unsigned long flags, long bit)
{
    bool result = ((flags >> bit) & 1) != 0;
    return result;
}
static __forceinline e_event_status effects_get_event_status_internal(long effect_index, long event_block_index, unsigned short event_counter, float *fraction)
{
    if (effect_index != -1) {
        const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        unsigned long flags = effect->flags;
        bool enabled =
            (!(effects_status_flag_test(flags, _effect_deleted_bit) || effects_status_flag_test(flags, _effect_stopped_bit)) && effects_status_attachment_is_valid(effect)) ||
            effects_status_flag_test(flags, _effect_reanimated_bit);
        const event_datum *event = effect_get_event(effect, event_block_index);
        if (event->block_index != event_block_index || event->counter != event_counter) {
            *fraction = 1.0f;
            return _event_dead;
        }
        bool may_finish = !effects_status_flag_test(flags, _effect_one_shot_bit);
        bool active = event->flags.test(_event_in_duration_bit) && !event->flags.test(_event_stopped_bit);
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x1568e0: the 0.0f is read at +0x320 off the k_real_constant_pool base (lis/addi/lfs); a literal is one lis/lfs and shifts the function
        *fraction = event->flags.test(_event_in_duration_bit) ? event->time / event->duration : k_real_constant_pool[200];
#else
        *fraction = event->flags.test(_event_in_duration_bit) ? event->time / event->duration : 0.0f;
#endif
        if (enabled && active)
            return _event_active;
        return may_finish ? _event_dormant : _event_dead;
    }
    *fraction = 1.0f;
    return _event_dead;
}
// @address 0x1568e0 ?effect_get_event_status@@YA?AW4e_event_status@@JJGPAM@Z
e_event_status effect_get_event_status(long effect_index, long event_block_index, unsigned short event_counter, float *age)
{
    return effects_get_event_status_internal(effect_index, event_block_index, event_counter, age);
}

// @address 0x121f10 ?effects_handle_deleted_object@@YAXJ@Z
void effects_handle_deleted_object(long deleted_object_index)
{
    for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        if (effect->object_index == deleted_object_index)
            effect_handle_deleted_object(effect_index);
    }
}

// @address 0x107db8 effect_update_particle_system
extern "C" void effect_update_particle_system(c_particle_system *particle_system)
{
    s_data_array *effect_data = ::effect_data;
    long effect_index = particle_system->m_effect_index;
    if (effect_index != -1) {
        unsigned short absolute_index = (unsigned short)effect_index;
        if (absolute_index < effect_data->count) {
            effect_datum *effect = (effect_datum *)(effect_data->data + effect_data->size * absolute_index);
            short identifier = effect->identifier;
            if (identifier != 0 && identifier == (effect_index >> 16)) {
                if (!effects_cluster_visibility_valid(effect))
                    return;
                bool has_particle = effect->parent_particle_index == -1 || effects_particle_try_and_get(effect->parent_particle_index) != 0;
                if (!has_particle)
                    return;
                long first_person = (signed char)effect->first_person_weapon_user_mask | (signed char)effect->first_person_player_user_mask;
                particle_system->m_lightprobe_index = effect->lightprobe_index;
                particle_system->m_effect_scale_a = effect->scale_a;
                particle_system->m_effect_scale_b = effect->scale_b;
                particle_system->m_first_person_user_mask = (unsigned short)first_person;
                particle_system->m_location = effect->location;
                const void *matrix = 0;
                if (particle_system->m_breakable_surface_event_index != -1) {
                    s_breakable_surface_set_broken_event *attached =
                        (s_breakable_surface_set_broken_event *)datum_try_and_get((const s_data_array *)g_breakable_surface_event_data,
                        particle_system->m_breakable_surface_event_index);
                    if (attached) {
                        short cluster_index = attached->instanced_geometry_instance_index;
                        if (cluster_index == -1) {
                            matrix = global_identity4x3;
                        } else {
                            signed char bsp_index = attached->structure_bsp_index;
                            s_tag_block *bsps = &global_scenario->structure_bsp_references;
                            scenario_structure_bsp_reference *bsp = &((scenario_structure_bsp_reference *)bsps->address)[bsp_index];
                            const char *definition = TAG_GET('sbsp', const char, bsp->structure_bsp.index);
                            const structure_instanced_geometry_instance *instances =
                                (const structure_instanced_geometry_instance *)((const structure_bsp *)definition)->instanced_geometry_instances.address;
                            matrix = &instances[cluster_index].world_transform;
                        }
                    }
                }
                const event_datum *event = effect_get_event(effect, particle_system->m_event_block_index);
                if (((_rotl(effect->flags, 32 - _effect_reanimated_bit) & 1) != 0) || TEST_BIT(event->flags, _event_reanimated_bit)) {
                    if (event->counter == particle_system->m_event_counter) {
                        long particle_index = particle_system->m_first_location_index;
                        if (particle_index != -1) {
                            do {
                                ::c_particle_location *particle =
                                    datum_get<c_particle_location>(g_particle_location_data_array, particle_index);
                                particle_index = particle->m_next_sibling_index;
                                particle->m_flags &= ~FLAG(c_particle_location::_location_ever_pulsed_bit);
                            } while (particle_index != -1);
                        }
                        particle_system->m_flags = (particle_system->m_flags & 0xFF8D) |
                            (FLAG(c_particle_system::_system_should_pulse_bit) | FLAG(c_particle_system::_system_should_frame_advance_bit) |
                            FLAG(c_particle_system::_system_should_render_bit));
                    }
                }
                effect_update_particle_locations(effect, (c_particle_system *)particle_system, (const real_matrix4x3 *)matrix);
                return;
            }
        }
    }
    particle_system->m_effect_index = -1;
}
enum e_effect_reuse_result
{
    _effect_reuse_none = 0,
    _effect_reuse_continue,
    _effect_reuse_restart
};

// @address 0x1074b0 effect_is_reusable
extern "C" long effect_is_reusable(const s_effect_creation_data *creation_data, long effect_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    if (creation_data->definition_index == effect->definition_index && effect->object_index == creation_data->object_index) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, creation_data->definition_index);
        real_matrix4x3 matrix;
        const real_matrix4x3 *location = effect_get_first_valid_location(effect, &matrix);
        if (location) {
            float distance_squared = distance_squared3d(&location->position, creation_data->position);
            if (!(distance_squared >= definition->continue_threshold * definition->continue_threshold))
                return _effect_reuse_continue;
            if (distance_squared < definition->overlap_threshold * definition->overlap_threshold)
                return _effect_reuse_restart;
        }
    }
    return _effect_reuse_none;
}

// @address 0x2455d8 ?effect_destroy@@YAXJ_N@Z
void effect_destroy(long effect_index, bool remove_pending_messages)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect) {
        bool deterministic = (effect->flags >> _effect_deterministic_bit) & 1;
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (remove_pending_messages) {
            t_message_queue<s_effect_message, 512> *queue = (t_message_queue<s_effect_message, 512> *)g_effect_message_queue;
            long message_count = queue->message_count.peek();
            for (long index = 0; index < message_count; index++) {
                if (queue->in_use.test_bit(index) && queue->messages[index].m_effect_datum_index == effect_index)
                    queue->in_use.set_bit(index, false);
            }
        }
        effect_detach(effect_index);
        if (effect->looping_sound_index != -1) {
            effect_looping_sound_stop(effect->looping_sound_index);
            effect->looping_sound_index = -1;
        }
        ::effect_delete_locations(effect_index);
        if (effect->lightprobe_index != -1) {
            s_effect_lightprobe_slot *slot =
                datum_get<s_effect_lightprobe_slot>(g_effect_lightprobe_slot_data, effect->lightprobe_index);
            slot->effect_index = -1;
            slot->death_delay = definition->lightprobe_death_delay;
        }
        const effect_datum *current = datum_get<effect_datum>(::effect_data, effect_index);
        event_destroy(current->event_datum_head, (current->flags >> _effect_deterministic_bit) & 1);
        ::datum_delete(effect_data, effect_index);
        g_effect_counts[deterministic].allocated_effects--;
    }
}


static __forceinline bool effects_allocate_events(long effect_index)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    effect->event_datum_head = event_allocate(TAG_GET('effe', const effect_definition, effect->definition_index));
    return effect->event_datum_head != -1;
}
// @address 0x245e00 ?effect_allocate@@YAJPBUs_effect_creation_data@@@Z
long effect_allocate(const s_effect_creation_data *creation_data)
{
    long effect_index = -1;
    if (creation_data->definition_index != -1) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, creation_data->definition_index);
        if (((bool)(_rotl(creation_data->flags, 32 - _effect_creation_create_deterministic_bit) & 1)) || !definition->flags.test(_effect_must_be_deterministic_bit)) {
            if (definition->events.count > 0) {
                bool deterministic = (bool)(_rotl(definition->flags, 32 - _effect_must_be_deterministic_bit) & 1);
                s_effect_counts *counts = &g_effect_counts[deterministic];
                const s_effect_component_holdbacks *limit_blocks = effect_globals->component_holdbacks;
                if ((unsigned long)(counts->allocated_effects + 1) <= limit_blocks[x_effect_holdback_type].holdbacks[definition->priority].m_budget) {
                    effect_index = datum_new_in_range(::effect_data, deterministic ? 0 : 320, 320, !deterministic);
                    counts->allocated_effects++;
                    g_effect_last_allocation_succeeded[definition->priority] = true;
                    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
                    datum_get<effect_datum>(::effect_data, effect_index)->definition_index = creation_data->definition_index;
                    effect->damage_owner = creation_data->damage_owner;
                    effect->damage_reporting_info = creation_data->damage_reporting_info;
                    effect->looping_sound_index = -1;
                    effect->object_index = -1;
                    effect->parent_particle_index = -1;
                    effect->first_person_player_user_mask = 0;
                    effect->first_person_weapon_user_mask = false;
                    effect->flags.clear();
                    effect->first_person_weapon_user_index = -1;
                    effect->flags.set(_effect_deterministic_bit, deterministic);
                    effect->lightprobe_index = -1;
                    effect->impact_size.x = 0.0f;
                    effect->impact_size.y = 0.0f;
                    if (creation_data->location_constraint_plane) {
                        effect->location_constraint_plane = *creation_data->location_constraint_plane;
                        effect->flags.set(_effect_has_location_constraint_plane_bit, true);
                    }
                    for (long index = 0; index < 8; index++) effect->location_datum_indices[index] = -1;
                    effect_create_lighting_samples(effect, creation_data);
                    if (!effects_allocate_events(effect_index)) {
                        effect_destroy(effect_index, true);
                        effect_index = -1;
                    }
                } else g_effect_last_allocation_succeeded[definition->priority] = false;
            }
        }
    }
    return effect_index;

}

// @address 0x24a908 effect_get_part_to_world
extern "C" void effect_get_part_to_world(
    const effect_datum *effect, const effect_part_definition *part_definition, const effect_location_datum *location, real_matrix4x3 *part_to_world)
{
    unsigned short node_index = location->node_designator;
    effect_get_part_to_node(part_definition, &location->matrix, part_to_world);
    if (node_index != 0xffff && effect->object_index != -1) {
        real_matrix4x3 node_matrix;
        effect_get_node_matrix(effect, (short)node_index, &node_matrix);
        matrix4x3_multiply(&node_matrix, part_to_world, part_to_world);
    }
    if (part_definition->flags & FLAG(_effect_part_definition_world_down_bit)) {
        part_to_world->forward = *global_down3d;
        part_to_world->up = *global_forward3d;
    }
}

// @address 0x156130 light_volume_system_create
extern "C" long light_volume_system_create(unsigned char priority, c_tag_index definition_index, long effect_index,
    unsigned char event_block_index, long event_counter, long effect_definition_index, unsigned char camera_mode)
{
    long profile_index = -1;
    s_data_array *data = (s_data_array *)g_light_volume_system_data;
    if ((unsigned long)(data->actual_count + 1) <= effect_globals->component_holdbacks[_effect_holdback_type_light_volume_system].holdbacks[priority].m_budget) {
        profile_index = datum_new(data);
        c_light_volume_system *profile = datum_get<c_light_volume_system>(g_light_volume_system_data, profile_index);
        profile->m_age = 0.0f;
        profile->m_effect_scale_a = 0.0f;
        profile->m_definition_index = definition_index;
        profile->m_effect_scale_b = 0.0f;
        profile->m_priority = priority;
        profile->m_effect_index = effect_index;
        profile->m_event_block_index = event_block_index;
        profile->m_event_counter = event_counter;
        profile->m_first_location_index = -1;
        profile->m_camera_mode = camera_mode;
        profile->m_first_person_user_mask = -1;
        profile->m_lod = 0;
        profile->m_flags = (profile->m_flags & ~(FLAG(c_light_volume_system::_light_volume_system_should_live_bit) |
            FLAG(c_light_volume_system::_light_volume_system_should_frame_advance_bit) |
            FLAG(c_light_volume_system::_light_volume_system_should_render_bit) |
            FLAG(c_light_volume_system::_light_volume_system_ever_frame_advanced_bit))) |
            (FLAG(c_light_volume_system::_light_volume_system_should_live_bit) |
            FLAG(c_light_volume_system::_light_volume_system_should_frame_advance_bit) | FLAG(c_light_volume_system::_light_volume_system_should_render_bit));
        g_light_volume_system_last_allocation_succeeded[priority] = true;
    } else {
        g_light_volume_system_last_allocation_succeeded[priority] = false;
    }
    return profile_index;
}
// @address 0x156230 light_volume_system_add_light_volume_location
extern "C" long light_volume_system_add_light_volume_location(c_light_volume_system *system, s_light_volume_spawn_parameters *matrix, long random_seed)
{
    long location_index = light_volume_location_create(system->m_priority,
        (system - (c_light_volume_system *)((s_data_array *)g_light_volume_system_data)->data) | ((unsigned short)system->m_identifier << 16),
        matrix, random_seed);
    if (location_index != -1) {
        long head_index = system->m_first_location_index;
        if (head_index == -1) {
            system->m_first_location_index = location_index;
            return location_index;
        }
        char *nodes = ((s_data_array *)g_light_volume_location_data)->data;
        c_light_volume_location *head =
            (c_light_volume_location *)(nodes + DATUM_INDEX_TO_ABSOLUTE_INDEX(head_index) * sizeof(c_light_volume_location));
        long next_index = head->m_next_sibling_index;
        if (next_index == -1) {
            head->m_next_sibling_index = location_index;
        } else {
            light_volume_location_add_sibling(
                (c_light_volume_location *)(nodes + DATUM_INDEX_TO_ABSOLUTE_INDEX(next_index) * sizeof(c_light_volume_location)), location_index);
        }
    }
    return location_index;
}
// @address 0x243908 ?__tls_set_g_effect_lightprobe_slot_data_allocator@@YAXPAX@Z
// @address 0x243930 ?__tls_set_g_effect_counts_allocator@@YAXPAX@Z
// @address 0x2438c0 ?__tls_set_g_effect_data_allocator@@YAXPAX@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0x2ca018 ?dispose_from_map@c_contrail_system@@SAXXZ
// @address 0x2c9900 ?dispose_from_map@c_particle_system@@SAXXZ
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x126420 ?matrix4x3_rotation_from_angles@@YAXPAUreal_matrix4x3@@MMM@Z
// @address 0xbdc38 ?matrix4x3_transform_point@@YAPATreal_point3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0x98cd0 ?observer_try_and_get_camera@@YAPBUs_observer_result@@J@Z
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0xab050 ?rotate_vector_about_axis@@YAPATreal_vector3d@@PAT1@PBT1@MM@Z
// @address 0x48aac0 ?first_person_weapon_get_weapon_slot@@YAJJJ@Z
static __forceinline long effects_attachment_next_index(s_data_array *array, long index)
{
    long next_absolute_index = ::data_next_absolute_index(array, (unsigned short)(index + 1));
    long next_index = -1;
    if (next_absolute_index != -1) {
        unsigned short identifier = *(unsigned short *)(array->data + array->size * next_absolute_index);
        next_index = (identifier << 16) | next_absolute_index;
    }
    return next_index;
}
// @address 0x126548 screen_effect_update
extern "C" void screen_effect_update(float delta_time)
{
    for (long screen_effect_index = ::data_next_index(g_screen_effect_data, -1); screen_effect_index != -1;
        screen_effect_index = effects_attachment_next_index(g_screen_effect_data, screen_effect_index))
    {
        bool keep = false;
        s_screen_effect_datum *screen_effect = datum_get<s_screen_effect_datum>(g_screen_effect_data, screen_effect_index);
        screen_effect->time_accumulator += delta_time;
        const s_area_screen_effect_definition *definition = (const s_area_screen_effect_definition *)global_tag_instances
            [datum_index_to_absolute_index(screen_effect->definition_index)].definition;
        for (long effect_index = 0; effect_index < definition->effects.count; effect_index++) {
            const s_single_screen_effect_definition *effect = definition->effects.address + effect_index;
            if (effect->lifetime <= 0.0f || screen_effect->time_accumulator <= effect->lifetime)
                keep = true;
        }
        if (keep)
            keep = screen_effect->update_position();
        if (!keep)
            ::datum_delete(g_screen_effect_data, screen_effect_index);
    }
}


// @address 0xd1338 ?game_test_cluster_activation@@YA_NPBUs_cluster_reference@@@Z
// @address 0x249af8 effect_get_location_from_object
extern "C" void effect_get_location_from_object(effect_datum *effect)
{
    long object_index = effect->object_index;
    long root_object_index = -1;
    while (object_index != -1) {
        root_object_index = object_index;
        object_index = object_get(object_index)->parent_object_index;
    }
    const object_datum *object = ((s_object_header *)object_header_data->data)[(unsigned short)root_object_index].datum;
    if (_rotl(object->flags, 32 - _object_connected_to_map_bit) & 1) {
        effect->velocity = object->translational_velocity;
        effect->location = object->location;
        if (!game_test_cluster_activation(&effect->cluster_reference)) {
            object_cluster_iterator iterator;
            s_cluster_reference cluster = object_get_first_cluster(&iterator, root_object_index);
            while (cluster.bsp_index != -1) {
                if (game_test_cluster_activation(&cluster)) {
                    effect->cluster_reference = cluster;
                    break;
                }
                cluster = object_get_next_cluster(&iterator, root_object_index);
            }
        }
    } else {
        const long invalid_location = -1;
        memcpy(&effect->location, &invalid_location, sizeof(effect->location));
    }
}

typedef char effect_marker_list_matrix_offset[(offsetof(effect_marker_list, node_matrix) == 4) ? 1 : -1];
typedef char effect_marker_list_size[(sizeof(void *) != 4 || ((sizeof(effect_marker_list) == 0x40))) ? 1 : -1];
static __forceinline void effects_inverse_transform_vector(const real_matrix4x3 *matrix, const real_vector3d *vector, real_vector3d *result)
{
    float i = vector->i;
    float j = vector->j;
    float k = vector->k;
    result->i = matrix->forward.i * i + matrix->forward.j * j + matrix->forward.k * k;
    result->j = matrix->left.i * i + matrix->left.j * j + matrix->left.k * k;
    result->k = matrix->up.i * i + matrix->up.j * j + matrix->up.k * k;
}
static __forceinline float effects_point_plane_distance(const real_plane3d *plane, const real_point3d *point)
{
    return point->x * plane->normal.i + point->y * plane->normal.j + point->z * plane->normal.k - plane->d;
}
static __forceinline float effects_intersect_plane(const real_point3d *point, const real_vector3d *vector, const real_plane3d *plane)
{
    float denominator = plane->normal.i * vector->i + plane->normal.j * vector->j + plane->normal.k * vector->k;
    if (denominator != 0.0f)
        return -effects_point_plane_distance(plane, point) / denominator;
    return 0.0f;
}
static __forceinline real_point3d *effects_project_point_onto_plane3d(const real_point3d *point, const real_plane3d *plane, real_point3d *result)
{
    float distance = effects_intersect_plane(point, &plane->normal, plane);
    return point_from_line3d(point, &plane->normal, distance, result);
}
static __forceinline void effects_marker_copy_component(float *destination, const float *source)
{
    float *const &field = destination;
    memcpy(field, source, sizeof(float));
}
static __forceinline void effects_marker_copy_point_words(const real_point3d * source, real_point3d * destination)
{
    effects_marker_copy_component(&destination->x,&source->x);
    effects_marker_copy_component(&destination->y,&source->y);
    effects_marker_copy_component(&destination->z,&source->z);
}
// @address 0x2469c0 ?effect_marker_list_get_marker@@YAXPAUobject_marker@@PBUeffect_marker_list@@FPBUreal_plane3d@@@Z
void effect_marker_list_get_marker(object_marker *marker, const effect_marker_list *marker_list, short effect_marker_index, const real_plane3d *location_constraint_plane)
{
    real_point3d position;
    real_vector3d normal;
    real_vector3d up;
    marker->node_index = marker_list->node_index;
    if ((unsigned short)marker_list->node_index != 0xffff) {
        const s_effect_vector *source = &marker_list->effect_vectors[effect_marker_index];
        matrix4x3_inverse_transform_point(&marker_list->node_matrix, &source->position, &position);
        effects_inverse_transform_vector(&marker_list->node_matrix, &source->forward, &normal);
        normalize3d(&normal);
    } else {
        const s_effect_vector *source = &marker_list->effect_vectors[effect_marker_index];
        position = source->position;
        normal = source->forward;
    }
    perpendicular3d(&normal, &up);
    normalize3d(&up);
    if (location_constraint_plane) {
        if (!(dot_product3d(&position, &location_constraint_plane->normal) - location_constraint_plane->d >= 0.000244140625f)) {
            float distance = vector_intersect_plane3d(&position, &location_constraint_plane->normal, location_constraint_plane);
            point_from_line3d(&position, &location_constraint_plane->normal, distance, &position);
            point_from_line3d(&position, &location_constraint_plane->normal, 0.000244140625f, &position);
        }
    }
    real_matrix4x3 *matrix = &marker->node_matrix;
    matrix4x3_rotation_from_vectors(matrix, &normal, &up);
    effects_marker_copy_point_words(&position, &matrix->position);

}

// @address 0x353d78 ?find_or_add_batch_index@c_aoe_damage_batchifier@@AAAJPBUs_damage_data@@@Z
long c_aoe_damage_batchifier::find_or_add_batch_index(const s_damage_data *damage_data)
{
    long result = -1;
    long batch_count = m_batch_count;
    for (long batch_index = 0; batch_index < m_batch_count; batch_index++) {
        const s_batch *batch = &m_batches[batch_index];
        if (batch->damage_effect_definition_index == damage_data->definition_index &&
            memcmp(&batch->damage_owner, &damage_data->damage_owner, sizeof(s_damage_owner)) == 0 &&
            batch->damage_reporting_info == damage_data->damage_reporting_info &&
            !(distance_squared3d(&damage_data->origin, &batch->origin) >= 2.25f)) {
            long cluster;
            for (cluster = 0; cluster < batch->valid_cluster_count; cluster++) {
                if (damage_data->location.cluster_index == batch->valid_clusters[cluster])
                    break;
            }
            if (cluster != batch->valid_cluster_count) {
                result = batch_index;
                break;
            }
        }
    }
    if (result == -1 && batch_count < k_maximum_batches) {
        result = m_batch_count++;
        m_batches[result].instance_count = 0;
    }
    return result;
}

// @address 0x353ec8 ?add_damage_instance_internal@c_aoe_damage_batchifier@@AAAXJJPBUs_damage_data@@@Z
void c_aoe_damage_batchifier::add_damage_instance_internal(long instance_index, long batch_index, const s_damage_data *damage_data)
{
    s_instance *instance = &m_instances[instance_index];
    s_batch *batch = &m_batches[batch_index];
    instance->origin = damage_data->origin;
    instance->batch_index = batch_index;
    instance->scale = damage_data->scales[0];
    if (batch->instance_count == 0) {
        batch->damage_effect_definition_index = damage_data->definition_index;
        batch->damage_owner = damage_data->damage_owner;
        batch->damage_reporting_info = damage_data->damage_reporting_info;
        batch->origin = damage_data->origin;
        batch->location = damage_data->location;
        batch->valid_cluster_count = structure_clusters_in_sphere(
            batch->location.cluster_reference, &batch->origin, 1.5f, 4, (s_cluster_reference *)batch->valid_clusters, 0);
    }
    batch->instance_count++;
}

// @address 0x353fd0 ?add_damage_instance@c_aoe_damage_batchifier@@QAA_NPBUs_damage_data@@@Z
bool c_aoe_damage_batchifier::add_damage_instance(const s_damage_data *damage_data)
{
    bool success = false;
    long instance_index = get_new_instance_index();
    if (instance_index != -1) {
        long batch_index = find_or_add_batch_index(damage_data);
        if (batch_index != -1) {
            add_damage_instance_internal(instance_index, batch_index, damage_data);
            success = true;
        } else {
            undo_new_instance_index();
        }
    }
    if (!success) {
        flush();
        success = add_damage_instance(damage_data);
    }
    return success;
}

static __forceinline void effects_request_system(long effect_index, long event_index, const effect_part_definition *part, long part_index, long type)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_index);
    if (!event->flags.test(_event_running_already)) {
        s_effect_message message(effect_index, event_index, part->priority);
        message.m_type = type;
        message.m_create_contrail_system.m_lifespan = event->duration;
        message.m_create_contrail_system.m_effect_scale_a = effect->scale_a;
        message.m_create_contrail_system.m_effect_scale_b = effect->scale_b;
        message.m_create_contrail_system.m_location = effect->location;
        message.m_create_contrail_system.m_object_index = effect->object_index;
        message.m_create_contrail_system.m_first_person_user_mask = effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        message.m_create_contrail_system.m_part_block_index = part_index;
        if (type == s_effect_message::k_create_contrail_system)
            message.m_create_contrail_system.m_lightprobe_index = (float)effect->lightprobe_index;
        effect_queue_message(&message);
    }
}
// @address 0x247898 ?event_request_contrail_system@@YAXJJPBUeffect_part_definition@@J@Z
void event_request_contrail_system(long effect_index, long event_datum_index, const effect_part_definition *part_definition, long part_block_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    if (!event->flags.test(_event_running_already)) {
        s_effect_message message(effect_index, event_datum_index, part_definition->priority);
        message.m_type = s_effect_message::k_create_contrail_system;
        message.m_create_contrail_system.m_lifespan = event->duration;
        message.m_create_contrail_system.m_effect_scale_a = effect->scale_a;
        message.m_create_contrail_system.m_effect_scale_b = effect->scale_b;
        message.m_create_contrail_system.m_location = effect->location;
        message.m_create_contrail_system.m_object_index = effect->object_index;
        message.m_create_contrail_system.m_first_person_user_mask = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        message.m_create_contrail_system.m_part_block_index = part_block_index;
        message.m_create_contrail_system.m_lightprobe_index = (float)effect->lightprobe_index;
        effect_queue_message(&message);
    }

}
static __forceinline unsigned char effect_cinematic_update_active()
{
    bool active = false;
    s_cinematic_globals_definition *cinematics = cinematic_globals;
    if (cinematics)
        active = cinematics->cinematic_in_progress;
    return active;
}
// @address 0x247ec0 effect_update_contrail_system
extern "C" void effect_update_contrail_system(s_effect_update_location *contrail_system, float delta_time)
{
    s_data_array *array = ::effect_data;
    long datum_index = contrail_system->m_effect_index;
    if (datum_index != -1) {
        unsigned short absolute_index = (unsigned short)datum_index;
        if (absolute_index < array->count) {
            effect_datum *effect = (effect_datum *)(array->data + absolute_index * array->size);
            short identifier = effect->identifier;
            if (identifier != 0 && identifier == (datum_index >> 16)) {
                bool update = (unsigned char)effect->location.cluster_reference.bsp_index != 255
                    || effect_cinematic_update_active() != 0;
                if (!update)
                    return;
                bool has_particle = effect->parent_particle_index == -1
                    || effects_particle_try_and_get(effect->parent_particle_index) != 0;
                if (!has_particle)
                    return;
                long first_person_flags = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
                contrail_system->m_lightprobe_index = effect->lightprobe_index;
                contrail_system->m_effect_scale_a = effect->scale_a;
                contrail_system->m_effect_scale_b = effect->scale_b;
                contrail_system->m_first_person_user_mask = first_person_flags;
                effect_update_contrail_locations(effect, contrail_system, delta_time);
                return;
            }
        }
    }
    contrail_system->m_effect_index = -1;
}
// @address 0x248010 ?event_request_light_volume_system@@YAXJJPBUeffect_part_definition@@J@Z
void event_request_light_volume_system(long effect_index, long event_datum_index, const effect_part_definition *part_definition, long part_block_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    if (!event->flags.test(_event_running_already)) {
        s_effect_message message(effect_index, event_datum_index, part_definition->priority);
        message.m_type = s_effect_message::k_create_light_volume_system;
        message.m_create_light_volume_system.m_location = effect->location;
        message.m_create_light_volume_system.m_lifespan = event->duration;
        message.m_create_light_volume_system.m_effect_scale_a = effect->scale_a;
        message.m_create_light_volume_system.m_effect_scale_b = effect->scale_b;
        message.m_create_light_volume_system.m_object_index = effect->object_index;
        message.m_create_light_volume_system.m_first_person_user_mask = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        message.m_create_light_volume_system.m_part_block_index = part_block_index;
        effect_queue_message(&message);
    }
}
// @address 0x248388 event_request_beam_system
extern "C" void event_request_beam_system(long effect_index, long event_datum_index, const effect_part_definition *part_definition, long part_block_index)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    if (!event->flags.test(_event_running_already)) {
        s_effect_message message(effect_index, event_datum_index, part_definition->priority);
        message.m_type = s_effect_message::k_create_beam_system;
        message.m_create_beam_system.m_location = effect->location;
        message.m_create_beam_system.m_lifespan = event->duration;
        message.m_create_beam_system.m_effect_scale_a = effect->scale_a;
        message.m_create_beam_system.m_effect_scale_b = effect->scale_b;
        message.m_create_beam_system.m_object_index = effect->object_index;
        message.m_create_beam_system.m_first_person_user_mask = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        message.m_create_beam_system.m_part_block_index = part_block_index;
        effect_queue_message(&message);
    }
}

// @address 0x247440 ?event_create_particle_system@@YAXPBUs_effect_message@@@Z
void event_create_particle_system(const s_effect_message *message)
{
    const s_effect_message::s_create_particle_system *parameters = &message->m_create_particle_system;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, message->m_effect_definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[message->m_event_block_index];
    const c_particle_system_definition *system_definition = &(
        (const c_particle_system_definition *)event_definition->particle_systems.address)[parameters->m_particle_system_block_index];
    long system_index = c_particle_system::create(system_definition, message->m_effect_datum_index, message->m_effect_definition_index,
        parameters->m_particle_system_block_index, message->m_event_block_index, message->m_event_counter, parameters->m_random_seed);
    if (system_index != -1) {
        c_particle_system *system = datum_get<c_particle_system>(g_particle_system_data_array, system_index);
        system->m_location = parameters->m_location;
        system->m_lightprobe_index = (long)message->m_create_particle_system.m_lightprobe_index;
        system->m_breakable_surface_event_index = message->m_create_particle_system.m_breakable_surface_event_index;
        system->m_effect_scale_a = message->m_create_particle_system.m_effect_scale_a;
        system->m_effect_scale_b = message->m_create_particle_system.m_effect_scale_b;
        system->m_object_index = message->m_create_particle_system.m_object_index;
        system->m_first_person_user_mask = (unsigned short)message->m_create_particle_system.m_first_person_user_mask;
        if ((bool)(_rotl(message->m_flags, 32 - s_effect_message::_attached_to_camera_bit) & 1)) system->m_flags |= FLAG(c_particle_system::_system_attached_to_camera_bit);
        else system->m_flags &= ~FLAG(c_particle_system::_system_attached_to_camera_bit);
        if ((bool)(_rotl(message->m_flags, 32 - s_effect_message::_weather_bit) & 1)) system->m_flags |= FLAG(c_particle_system::_system_is_weather_bit);
        else system->m_flags &= ~FLAG(c_particle_system::_system_is_weather_bit);
        if (message->m_flags & FLAG(s_effect_message::_particles_die_when_orphaned_bit)) system->m_flags |= FLAG(c_particle_system::_system_die_when_orphaned_bit);
        s_effect_message::x_last_referenced_particle_system_index = system_index;
    } else s_effect_message::x_last_referenced_particle_system_index = -1;

}

// @address 0x2ca180 ?create@c_contrail_system@@SAJEJJEJJE@Z
// @address 0x247b18 event_create_contrail_system
extern "C" void event_create_contrail_system(const s_effect_message *message)
{
    // match: 0x247b18: pointer __restrict qualifier prevents alias reload
    const s_effect_message *__restrict source = message;
    unsigned short event_block_index = message->m_event_block_index;
    const s_effect_message::s_create_contrail_system *parameters = &message->m_create_contrail_system;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, message->m_effect_definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[(long)event_block_index];
    const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[parameters->m_part_block_index];
    long effect_index = message->m_effect_datum_index;
    if (!effect_get_valid(effect_index)) effect_index = -1;
    typedef long (__cdecl *effects_contrail_create_abi)(unsigned char, c_tag_index, long, unsigned char, long, long, unsigned char);
    long system_index = reinterpret_cast<effects_contrail_create_abi>(&c_contrail_system::create)(part->priority, part->reference.index,
        effect_index, (unsigned char)event_block_index, message->m_event_counter, source->m_effect_definition_index, part->camera_mode);
    if (system_index != -1) {
        s_effect_message::x_last_referenced_contrail_system_index = system_index;
        c_contrail_system *system = datum_get<c_contrail_system>(g_contrail_system_data, system_index);
        system->m_part_block_index = parameters->m_part_block_index;
        system->m_lightprobe_index = (long)parameters->m_lightprobe_index;
        system->m_effect_scale_a = parameters->m_effect_scale_a;
        system->m_effect_scale_b = parameters->m_effect_scale_b;
        system->m_first_person_user_mask = (unsigned char)parameters->m_first_person_user_mask;
    } else s_effect_message::x_last_referenced_contrail_system_index = -1;

}

// @address 0x248270 event_create_light_volume_system
extern "C" void event_create_light_volume_system(const s_effect_message *message)
{
    // match: 0x248270: pointer __restrict qualifier prevents alias reload
    const s_effect_message *__restrict source = message;
    unsigned short event_block_index = message->m_event_block_index;
    const s_effect_message::s_create_light_volume_system *parameters = &message->m_create_light_volume_system;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, message->m_effect_definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[(long)event_block_index];
    const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[parameters->m_part_block_index];
    long effect_index = message->m_effect_datum_index;
    if (!effect_get_valid(effect_index)) effect_index = -1;
    long system_index = light_volume_system_create(part->priority, part->reference.index, effect_index,
        (unsigned char)event_block_index, message->m_event_counter, source->m_effect_definition_index, part->camera_mode);
    if (system_index != -1) {
        s_effect_message::x_last_referenced_light_volume_system_index = system_index;
        c_light_volume_system *system = datum_get<c_light_volume_system>(g_light_volume_system_data, system_index);
        system->m_part_block_index = parameters->m_part_block_index;
        system->m_effect_scale_a = parameters->m_effect_scale_a;
        system->m_effect_scale_b = parameters->m_effect_scale_b;
        system->m_first_person_user_mask = (signed char)parameters->m_first_person_user_mask;
    } else s_effect_message::x_last_referenced_light_volume_system_index = -1;

}
// @address 0x2485f8 ?event_create_beam_system@@YAXPBUs_effect_message@@@Z
void event_create_beam_system(const s_effect_message *message)
{
    // match: 0x2485f8: pointer __restrict qualifier prevents alias reload
    const s_effect_message *__restrict source = message;
    unsigned short event_block_index = message->m_event_block_index;
    const s_effect_message::s_create_beam_system *parameters = &message->m_create_beam_system;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, message->m_effect_definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[(long)event_block_index];
    const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[parameters->m_part_block_index];
    long effect_index = message->m_effect_datum_index;
    if (!effect_get_valid(effect_index)) effect_index = -1;
    long system_index = beam_system_create(part->priority, part->reference.index, effect_index, (unsigned char)event_block_index,
        message->m_event_counter, source->m_effect_definition_index, part->camera_mode);
    if (system_index != -1) {
        s_effect_message::x_last_referenced_beam_system_index = system_index;
        c_beam_system *system = datum_get<c_beam_system>(g_beam_system_data, system_index);
        system->m_part_block_index = parameters->m_part_block_index;
        system->m_effect_scale_a = parameters->m_effect_scale_a;
        system->m_effect_scale_b = parameters->m_effect_scale_b;
        system->m_first_person_user_mask = (signed char)parameters->m_first_person_user_mask;
    } else s_effect_message::x_last_referenced_beam_system_index = -1;

}


static __forceinline void effects_bsp_walk_system(s_data_array *data)
{
    s_iterator it;
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = data;
    it.datum = (s_datum *)data_iterator_next(&it.iterator);
    while (it.datum != 0) {
        it.datum = (s_datum *)data_iterator_next(&it.iterator);
    }
}
static __forceinline void effects_reset_make_invalid(s_data_array *array)
{
    array->valid = false;
}
// @address 0x244058 ?effects_reset@@YAXXZ
void effects_reset()
{
    s_iterator it;
    it.iterator.data = ::effect_data;
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.datum = (s_datum *)data_iterator_next(&it.iterator);
    while (it.datum != 0) {
        effect_destroy(it.iterator.index, true);
        it.datum = (s_datum *)data_iterator_next(&it.iterator);
    }
    c_particle_system::dispose_from_map();
    c_particle_system::initialize_for_map();
    c_contrail_system::dispose_from_map();
    c_contrail_system::initialize_for_map();
    effects_reset_make_invalid((s_data_array *)g_light_volume_gpu_row_data);
    effects_reset_make_invalid((s_data_array *)g_light_volume_gpu_data);
    g_light_volume_gpu_update_shader.vertex_shader.shader_reference = 0;
    g_light_volume_gpu_update_shader.pixel_shader.shader_reference = 0;
    g_light_volume_gpu_render_shader.shader_reference = 0;
    effects_reset_make_invalid((s_data_array *)g_light_volume_data);
    effects_reset_make_invalid((s_data_array *)g_light_volume_location_data);
    effects_reset_make_invalid((s_data_array *)g_light_volume_system_data);
    light_volume_system_initialize_for_map();
    effects_reset_make_invalid((s_data_array *)g_beam_gpu_row_data);
    effects_reset_make_invalid((s_data_array *)g_beam_gpu_data);
    g_beam_gpu_update_shader.vertex_shader.shader_reference = 0;
    g_beam_gpu_update_shader.pixel_shader.shader_reference = 0;
    g_beam_gpu_render_shader.shader_reference = 0;
    effects_reset_make_invalid((s_data_array *)g_beam_data);
    effects_reset_make_invalid((s_data_array *)g_beam_location_data);
    effects_reset_make_invalid((s_data_array *)g_beam_system_data);
    c_beam_system::initialize_for_map();
}
// @address 0x2441a8 ?effects_initialize_for_new_structure_bsp@@YAXK@Z
void effects_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    long index = ::data_next_index(effect_data, -1);
    while (index != -1) {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, index);
        if (effect->object_index != -1) {
            object_datum *object = (object_datum *)object_try_and_get_and_verify_type(effect->object_index, _object_mask_all);
            if (!object) {
                effect->object_index = -1;
                location_invalidate(&effect->location);
                effect_destroy(index, true);
                effect = 0;
            } else {
                effect->location = object->location;
            }
        } else {
            if (!(effect->flag_words[BIG_ENDIAN_VIEW_INDEX(0, 2)] & 1) && !effect_compute_scenario_location((effect_datum *)effect)) {
                effect_destroy(index, true);
                effect = 0;
            }
        }
        index = inl_data_next_index(::effect_data, index);
    }
    c_particle_system::initialize_for_new_structure_bsp();
    effects_bsp_walk_system(g_contrail_system_data);
    effects_bsp_walk_system((s_data_array *)g_light_volume_system_data);
    effects_bsp_walk_system((s_data_array *)g_beam_system_data);
}

// @address 0x244368 effects_dispose_from_old_structure_bsp
extern "C" void effects_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    handle_effect_reverse_messages();
}
// @address 0x244370 effects_prepare_for_non_bsp_zone_set_switch
extern "C" void effects_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *pending_zone_registry)
{
    handle_effect_reverse_messages();
    for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        long definition_index = datum_get<effect_datum>(::effect_data, effect_index)->definition_index & 0xffff;
        if (!pending_zone_registry->is_tag_available(definition_index))
            effect_destroy(effect_index, true);
    }
    s_iterator it;
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = (s_data_array *)g_particle_system_data_array;
    it.datum = (s_datum *)data_iterator_next(&it.iterator);
    if (it.datum) {
        do {
            c_particle_system *particle = (c_particle_system *)it.datum;
            long definition_index = particle->m_definition_index & 0xffff;
            if (!pending_zone_registry->is_tag_available(definition_index)) {
                long index = it.iterator.index;
                particle = datum_get<c_particle_system>(g_particle_system_data_array, index);
                ((c_particle_system *)particle)->release_particles();
                datum_delete((s_data_array *)g_particle_system_data_array, index);
            }
            it.datum = (s_datum *)data_iterator_next(&it.iterator);
        } while (it.datum);
    }
    contrail_system_prepare_for_non_bsp_zone_set_switch(old_non_bsp_zone_set, new_non_bsp_zone_set, pending_zone_registry);
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = (s_data_array *)g_light_volume_system_data;
    it.datum = (s_datum *)data_iterator_next(&it.iterator);
    if (it.datum) {
        do {
            c_light_volume_system *location = (c_light_volume_system *)it.datum;
            long definition_index = location->m_definition_index & 0xffff;
            if (!pending_zone_registry->is_tag_available(definition_index)) {
                long location_index = it.iterator.index;
                if (location_index != -1) {
                    c_light_volume_system *location_datum =
                        datum_get<c_light_volume_system>(g_light_volume_system_data, location_index);
                    long next_location_index = location_datum->m_first_location_index;
                    location_datum->m_first_location_index = -1;
                    if (next_location_index != -1) {
                        c_light_volume_location *contrail =
                            datum_get<c_light_volume_location>(g_light_volume_location_data, next_location_index);
                        long leaf_index = contrail->m_first_light_volume_index;
                        if (leaf_index != -1) {
                            c_light_volume *leaf = datum_get<c_light_volume>(g_light_volume_data, leaf_index);
                            long gpu_index = leaf->m_light_volume_gpu_index;
                            if (gpu_index != -1)
                                light_volume_gpu_destroy((unsigned int)gpu_index);
                            long volume_index = leaf->m_next_sibling_index;
                            if (volume_index != -1)
                                light_volume_destroy(volume_index);
                            datum_delete((s_data_array *)g_light_volume_data, leaf_index);
                        }
                        long child_index = contrail->m_next_sibling_index;
                        if (child_index != -1)
                            light_volume_location_destroy(child_index);
                        datum_delete((s_data_array *)g_light_volume_location_data, next_location_index);
                    }
                    datum_delete((s_data_array *)g_light_volume_system_data, location_index);
                }
            }
            it.datum = (s_datum *)data_iterator_next(&it.iterator);
        } while (it.datum);
    }
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = (s_data_array *)g_beam_system_data;
    it.datum = (s_datum *)data_iterator_next(&it.iterator);
    if (it.datum) {
        do {
            c_beam_system *location = (c_beam_system *)it.datum;
            long definition_index = location->m_definition_index & 0xffff;
            if (!pending_zone_registry->is_tag_available(definition_index)) {
                long location_index = it.iterator.index;
                if (location_index != -1) {
                    c_beam_system *location_datum =
                        datum_get<c_beam_system>(g_beam_system_data, location_index);
                    long next_location_index = location_datum->m_first_location_index;
                    location_datum->m_first_location_index = -1;
                    if (next_location_index != -1) {
                        c_beam_location *volume =
                            datum_get<c_beam_location>(g_beam_location_data, next_location_index);
                        long leaf_index = volume->m_first_beam_index;
                        if (leaf_index != -1) {
                            ::c_beam *leaf = datum_get<c_beam>(g_beam_data, leaf_index);
                            long gpu_index = leaf->m_beam_gpu_index;
                            if (gpu_index != -1)
                                ::c_beam_gpu::destroy(gpu_index);
                            long volume_index = leaf->m_next_sibling_index;
                            if (volume_index != -1)
                                ::c_beam::destroy(volume_index);
                            datum_delete((s_data_array *)g_beam_data, leaf_index);
                        }
                        long child_index = volume->m_next_sibling_index;
                        if (child_index != -1)
                            ::c_beam_location::destroy(child_index);
                        datum_delete((s_data_array *)g_beam_location_data, next_location_index);
                    }
                    datum_delete((s_data_array *)g_beam_system_data, location_index);
                }
            }
            it.datum = (s_datum *)data_iterator_next(&it.iterator);
        } while (it.datum);
    }
}
static __forceinline real_point3d *effects_transform_point(const real_matrix4x3 *matrix, const real_point3d *point, real_point3d *result)
{
    float x = point->x;
    float y = point->y;
    float z = point->z;
    x *= matrix->scale;
    y *= matrix->scale;
    z *= matrix->scale;
    result->x = x * matrix->matrix3x3.forward.i + y * matrix->matrix3x3.left.i + z * matrix->matrix3x3.up.i + matrix->position.x;
    result->y = x * matrix->matrix3x3.forward.j + y * matrix->matrix3x3.left.j + z * matrix->matrix3x3.up.j + matrix->position.y;
    result->z = x * matrix->matrix3x3.forward.k + y * matrix->matrix3x3.left.k + z * matrix->matrix3x3.up.k + matrix->position.z;
    return result;
}

static __forceinline real_vector3d *effects_lens_transform_normal(const real_matrix4x3 *matrix, const real_vector3d *normal, real_vector3d *result)
{
    float i = normal->i;
    float j = normal->j;
    float k = normal->k;
    result->i = i * matrix->forward.i + (k * matrix->up.i + j * matrix->left.i);
    result->j = i * matrix->forward.j + (k * matrix->up.j + j * matrix->left.j);
    result->k = i * matrix->forward.k + (k * matrix->up.k + j * matrix->left.k);
    return result;
}

static __forceinline effect_location_datum *effects_lens_next_location(const effect_datum *effect, long *location_index, short type)
{
    long next_location_index = effect_location_get_next_valid_index(effect, *location_index, type);
    effect_location_datum *location = 0;
    *location_index = next_location_index;
    if (next_location_index != -1)
    {
        location = effects_location_get(next_location_index);
        *location_index = location->next_instance_location_index;
    }
    return location;
}

static __forceinline const long &effects_lens_first_location(const effect_datum *effect, long location_block_index)
{
    return effect->location_datum_indices[location_block_index];
}


// @address 0x24a1b0 effect_generate_lens_flares
extern "C" void effect_generate_lens_flares(long effect_index, long user_index)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    long event_index = effect->event_datum_head;
    if (event_index != -1)
    {
        const real_argb_color *white = objects_get_default_argb_white();
        const float &one = 1.0f;
        const float &zero = 0.0f;
        do
        {
            event_datum *event = datum_get<event_datum>(g_event_data, event_index);
            const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event->block_index];
            if (!event->flags.test(_event_stopped_bit))
            {
                for (long part_index = 0; part_index < event_definition->parts.count; part_index++)
                {
                    const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[part_index];
                    if (part->reference.group_tag == 'lens' && part->reference.index != -1)
                    {
                        short location_block_index = part->location_index;
                        if (location_block_index >= 0 && location_block_index < definition->locations.count)
                        {
                            long location_index = effects_lens_first_location(effect, location_block_index);
                            long location_type = part->camera_mode;
                            unsigned short instance_key = 0;
                            effect_location_datum *location;
                            while ((location = effects_lens_next_location(effect, &location_index, location_type)) != 0)
                            {
                                real_point3d position = location->matrix.position;
                                real_vector3d direction = location->matrix.forward;
                                float intensity = one;
                                real_rgb_color color = white->rgb;
                                if (part->a_scales & (1 << _effect_part_type_scale_bit))
                                    intensity *= effect->scale_a;
                                if (part->b_scales & (1 << _effect_part_type_scale_bit))
                                    intensity *= effect->scale_b;
                                if (location->node_designator != 0xffff)
                                {
                                    real_matrix4x3 node_matrix;
                                    effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
                                    effects_transform_point(&node_matrix, &position, &position);
                                    effects_lens_transform_normal(&node_matrix, &direction, &direction);
                                }
                                if (part->reference.group_tag == 'lens')
                                {
                                    float fraction = event->time;
                                    if (event->duration != zero)
                                    {
                                        fraction /= event->duration;
                                        const s_lens_flare_definition *lens_definition =
                                            TAG_GET('lens', const s_lens_flare_definition, part->reference.index);
                                        intensity *= one - transition_function_evaluate(lens_definition->effect_falloff_function, fraction);
                                    }
                                    const bool &first_person = location->node_designator != 0xffff && (location->node_designator & 0x8000);
                                    lens_flares_create_internal(part->reference.index, _lens_flare_attachment_type_effect, effect_index,
                                        (unsigned short)(part_index * 8 + instance_key), &position, &direction, &color, fraction, intensity,
                                        one, first_person, user_index);
                                }
                                instance_key++;
                            }
                        }
                    }
                }
            }
            event_index = event->next_datum_index;
        }
        while (event_index != -1);
    }
}


// @address 0x248480 event_request_beam_system_location
extern "C" void event_request_beam_system_location(
    long effect_index, long event_datum_index, const effect_part_definition *part_definition, const real_matrix4x3 *part_to_world, unsigned char first_person)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
    if (!event->flags.test(_event_running_already)) {
        real_vector3d velocity;
        real_vector3d direction;
        effect_random_translational_velocity("event-request-beam-system", false, effect, &part_to_world->forward, &direction, &velocity,
            part_definition->velocity_lower_bound, part_definition->velocity_upper_bound, part_definition->velocity_cone_angle, part_definition->a_scales, part_definition->b_scales);
        s_effect_message message(effect_index, event_datum_index, part_definition->priority);
        message.m_type = s_effect_message::k_add_beam_system_location;
        memcpy(&message.m_add_beam_system_location.m_matrix, part_to_world, sizeof(real_matrix4x3));
        message.m_add_beam_system_location.m_velocity = velocity;
        message.m_add_beam_system_location.m_random_seed = (unsigned long)(effect_real_random_range("event-request-beam-system", false, effect, 0.0f,
            1.0f) * 4294967296.0f);
        message.m_flags = first_person != 0;
        effect_queue_message(&message);
    }
}

// @address 0x248d20 ?effect_send_relocated_messages@@YAXJ_N@Z
void effect_send_relocated_messages(long effect_index, bool restarted)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    if (definition->flags.test(_effect_track_subframe_movements_bit)) {
        s_effect_message message(effect_index, effect->event_datum_head, definition->priority);
        message.m_type = s_effect_message::k_location_relocated;
        message.m_flags = restarted ? 16 : 0;
        for (long index = 0; index < definition->locations.count; index++) {
            const s_tag_block *const &location_block = &definition->locations;
            const effect_location_definition *locations = (const effect_location_definition *)location_block->address;
            const effect_location_definition *location_definition = &locations[index];
            if ((bool)(_rotl(location_definition->flags, 32 - _effect_location_track_subframe_movements_bit) & 1)) {
                long location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[index], _effect_camera_mode_independent);
                while (location_index != -1) {
                    message.m_location_relocated.m_location_datum_index = location_index;
                    const effect_location_datum *location = effects_location_get(location_index);
                    real_matrix4x3 node_matrix;
                    real_matrix4x3 world_matrix;
                    const real_matrix4x3 *matrix;
                    if (location->node_designator != 0xffff && effect->object_index != -1) {
                        effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
                        matrix4x3_multiply(&node_matrix, &location->matrix, &world_matrix);
                        matrix = &world_matrix;
                    } else matrix = &location->matrix;
                    memcpy(&message.m_location_relocated.m_matrix, matrix, sizeof(real_matrix4x3));
                    effects_add_render_message(&message);
                    location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, _effect_camera_mode_independent);
                }
            }
        }
    }

}

// @address 0x248b90 ?event_request_decal_system@@YAXJJPBUeffect_part_definition@@PBUreal_matrix4x3@@@Z
void event_request_decal_system(long effect_index, long event_datum_index, const effect_part_definition *part_definition, const real_matrix4x3 *world_matrix)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    s_effect_message message(effect_index, event_datum_index, part_definition->priority);
    message.m_type = s_effect_message::k_create_decal_system;
    real_vector3d velocity;
    if (part_definition->velocity_lower_bound == 0.0f && part_definition->velocity_upper_bound == 0.0f) {
        velocity = world_matrix->forward;
    } else {
        real_vector3d direction;
        effect_random_translational_velocity("event-request-decal-system", false, effect, &world_matrix->forward, &direction, &velocity,
            part_definition->velocity_lower_bound, part_definition->velocity_upper_bound, part_definition->velocity_cone_angle, part_definition->a_scales, part_definition->b_scales);
    }
    message.m_create_decal_system.m_origin = world_matrix->position;
    message.m_create_decal_system.m_velocity = velocity;
    message.m_create_decal_system.m_object_index = effect->object_index;
    message.m_create_decal_system.m_part_reference_index = part_definition->reference.index;
    message.m_create_decal_system.m_part_priority = part_definition->priority;
    effects_add_render_message(&message);
}

// @address 0x24be00 ?effect_ping_from_impact@@YA_NJMMPBUreal_matrix4x3@@PBTreal_vector3d@@PBTreal_point2d@@PBUreal_plane3d@@@Z
bool effect_ping_from_impact(long effect_index, float scale_a, float scale_b, const real_matrix4x3 *location_matrix, const real_vector3d *impact_velocity,
    // match: 0x24be00: pointer __restrict qualifier prevents alias reload
    const real_point2d *__restrict impact_size, const real_plane3d *location_constraint_plane)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    bool result = false;
    if (effect) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (!effect->flags.test(_effect_deleted_bit)) effect->flags.set(_effect_dynamic_loop_bit, true);
        if (impact_velocity) effect->velocity = *impact_velocity;
        if (impact_size) effect->impact_size = *impact_size;
        effect->scale_a = scale_a;
        effect->scale_b = scale_b;
        if (location_matrix) {
            for (long index = 0; index < definition->locations.count; index++) {
                long location_index = effect->location_datum_indices[index];
                while (location_index != -1) {
                    effect_location_datum *location = effects_location_get(location_index);
                    location->matrix = *location_matrix;
                    location->matrix.scale = 1.0f;
                    location_index = location->next_instance_location_index;
                    if (location_constraint_plane) {
                        if (effects_point_plane_distance(location_constraint_plane, &location->matrix.position) < 0.000244140625f) {
                            effects_project_point_onto_plane3d(&location->matrix.position, location_constraint_plane, &location->matrix.position);
                            point_from_line3d(&location->matrix.position, &location_constraint_plane->normal, 0.000244140625f, &location->matrix.position);
                        }
                    }
                }
            }
        }
        result = true;
    }
    return result;

}

// @rdata 0x8202496c
static const float k_effects_common_epsilon = 0.0001f;
// @address 0x17b980 ?half_to_real@@YAMG@Z
static __forceinline float effects_lightprobe_normalize(real_vector3d *vector, float one, float epsilon)
{
    float length = sqrtf(vector->i * vector->i + vector->j * vector->j + vector->k * vector->k);
    if (!(fabsf(length) < epsilon)) {
        float inverse = one / length;
        vector->i *= inverse;
        vector->j *= inverse;
        vector->k *= inverse;
        return length;
    }
    return 0.0f;
}
// @address 0x2cdf40 effect_sample_lightprobes
extern "C" e_geometry_sample_result effect_sample_lightprobes(const real_point3d *point, s_geometry_sample *result)
{
    e_geometry_sample_result sample_result = _geometry_sample_result_no_lightprobes;
    scenario *scenario_local = global_scenario;
    long lightprobe_definition_index = scenario_local->new_lightmaps.index;
    unsigned long bsp_flags = ((const s_scenario_zone_set *)scenario_local->zone_sets.address)[global_zone_set_index].bsp_zone_flags;
    if (lightprobe_definition_index != -1)
    {
        const s_scenario_lightmap *definition =
            (const s_scenario_lightmap *)global_tag_instances[datum_index_to_absolute_index(lightprobe_definition_index)].definition;
        if (definition->airprobes.count > 0)
        {
            const s_tag_block *entries = &definition->airprobes;
            float distances[6];
            float weights[6];
            long indices[6];
            long probe_count = 0;
            long farthest_probe = -1;
            float farthest_distance = -100.0f;
            for (long entry_index = 0; entry_index < entries->count; entry_index++)
            {
                const s_scenario_lightmap_airprobe *entry = &((const s_scenario_lightmap_airprobe *)entries->address)[entry_index];
                if (entry->manual_bsp_flags & bsp_flags)
                {
                    float distance = sqrtf(distance_squared3d(&entry->position, point));
                    if (distance < 60.0f)
                    {
                        if (probe_count < 6)
                        {
                            distances[probe_count] = distance;
                            indices[probe_count] = entry_index;
                            if (distance > farthest_distance)
                            {
                                farthest_distance = distance;
                                farthest_probe = probe_count;
                            }
                            probe_count++;
                        }
                        else if (distance < farthest_distance)
                        {
                            distances[farthest_probe] = distance;
                            indices[farthest_probe] = entry_index;
                            farthest_distance = -100.0f;
                            farthest_probe = -1;
                            for (long probe_index = 0; probe_index < 6; probe_index++)
                            {
                                if (distances[probe_index] > farthest_distance)
                                {
                                    farthest_distance = distances[probe_index];
                                    farthest_probe = probe_index;
                                }
                            }
                        }
                    }
                }
            }

            if (probe_count > 0)
            {
                float total_weight = 0.0f;
                for (long probe_index = 0; probe_index < probe_count; probe_index++)
                {
                    float distance = MAX(distances[probe_index], 0.01f);
                    weights[probe_index] = 1.0f / ((distance * distance) * distance);
                    total_weight += weights[probe_index];
                }
                for (long probe_index = 0; probe_index < probe_count; probe_index++)
                    weights[probe_index] = ((1.0f / total_weight) * weights[probe_index]);

                memset(result, 0, sizeof(*result));
                result->diffuse.i = 0.0f;
                result->diffuse.j = 0.0f;
                result->diffuse.k = 0.0f;
                result->normal = *global_up3d;
                result->needs_interpolation = true;
                result->sample_point = *point;
                result->dominant_light_contrast = 10.0f;
                for (long probe_index = 0; probe_index < probe_count; probe_index++)
                {
                    const s_scenario_lightmap_airprobe *entry = &((const s_scenario_lightmap_airprobe *)entries->address)[indices[probe_index]];
                    float weight = weights[probe_index];
                    result->m_dominant_light_dir.i += half_to_real(entry->probe.dominant_light_direction[0]) * weight;
                    result->m_dominant_light_dir.j += half_to_real(entry->probe.dominant_light_direction[1]) * weight;
                    result->m_dominant_light_dir.k += half_to_real(entry->probe.dominant_light_direction[2]) * weight;
                    result->dominant_light_intensity.red += half_to_real(entry->probe.dominant_light_intensity[0]) * weight;
                    result->dominant_light_intensity.green += half_to_real(entry->probe.dominant_light_intensity[1]) * weight;
                    result->dominant_light_intensity.blue += half_to_real(entry->probe.dominant_light_intensity[2]) * weight;
                    for (long coefficient_index = 0; coefficient_index < 9; coefficient_index++)
                    {
                        result->light_probe_r[coefficient_index] += half_to_real(entry->probe.channel_coefficients[0][coefficient_index]) * weight;
                        result->light_probe_g[coefficient_index] += half_to_real(entry->probe.channel_coefficients[1][coefficient_index]) * weight;
                        result->light_probe_b[coefficient_index] += half_to_real(entry->probe.channel_coefficients[2][coefficient_index]) * weight;
                    }
                }
                effects_lightprobe_normalize(&result->m_dominant_light_dir, 1.0f, k_effects_common_epsilon);
                sample_result = _geometry_sample_result_sampled;
            }
        }
    }
    return sample_result;
}

// @rdata 0x82033e58
static const float k_effect_lightprobe_sample_height = 0.2f;
static __forceinline e_geometry_sample_result effect_sample_lighting(const real_point3d *point, const real_vector3d *direction,
    const effect_definition *definition, s_geometry_sample *sample)
{
    e_geometry_sample_result result = geometry_sampler_sample(*point, *direction, true, -1,
        definition->flags.test(_effect_samples_lightmap_bit), true, *sample);
    if (result != _geometry_sample_result_sampled)
        result = effect_sample_lightprobes(point, (s_geometry_sample *)sample);
    return result;
}
// @address 0x24c558 ?effect_update_lighting_samples@@YAXPBUeffect_datum@@@Z
void effect_update_lighting_samples(const effect_datum *effect)
{
    if (effect->lightprobe_index != -1)
    {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        s_effect_lightprobe *lightprobe = &effect_lightprobe_data[datum_index_to_absolute_index(effect->lightprobe_index)];
        s_geometry_sample *sample = &lightprobe->m_geometry_sample;
        const s_effect_lightprobe_slot *slot =
            datum_get<s_effect_lightprobe_slot>(g_effect_lightprobe_slot_data, effect->lightprobe_index);
        bool object_valid = slot->object_index != -1 && object_try_and_get_and_verify_type(slot->object_index, _object_mask_all);
        bool sampled = lightprobe->flags.test(s_effect_lightprobe::_valid_bit) && !object_valid;
        if (!sampled && object_valid && !definition->flags.test(_effect_force_use_own_lightprobe_bit))
        {
            render_lighting *lighting = object_update_cached_render_lighting(slot->object_index, 1000.0f);
            if (lighting)
            {
                sampled = true;
                lightprobe->flags.set(s_effect_lightprobe::_initialized_bit, true);
                memcpy(sample, &lighting->lightprobe_sample, sizeof(*sample));
            }
        }
        if (!sampled)
        {
            if (fabsf(slot->m_collision_normal.i - global_zero_vector3d->i) >= k_effects_common_epsilon ||
                fabsf(slot->m_collision_normal.j - global_zero_vector3d->j) >= k_effects_common_epsilon ||
                fabsf(slot->m_collision_normal.k - global_zero_vector3d->k) >= k_effects_common_epsilon)
            {
                real_point3d point = slot->m_collision_point;
                real_vector3d direction = slot->m_collision_normal;
                point.x += 0.01f * direction.i;
                point.y += 0.01f * direction.j;
                point.z += 0.01f * direction.k;
                direction.i = -direction.i;
                direction.j = -direction.j;
                direction.k = -direction.k;
                sampled = _geometry_sample_result_sampled == effect_sample_lighting(&point, &direction, definition, sample);
                lightprobe->flags.set(s_effect_lightprobe::_initialized_bit, true);
            }
        }
        if (!sampled)
        {
            real_matrix4x3 matrix;
            const real_matrix4x3 *location = effect_get_first_valid_location(effect, &matrix);
            if (location)
            {
                real_point3d point = location->position;
                point_from_line3d(&point, global_up3d, k_effect_lightprobe_sample_height, &point);
                sampled = _geometry_sample_result_sampled == effect_sample_lighting(&point, global_down3d, definition, sample);
                lightprobe->flags.set(s_effect_lightprobe::_initialized_bit, true);
            }
        }
        if (sampled)
            lightprobe->flags.set(s_effect_lightprobe::_valid_bit, true);
    }
}

typedef char effect_m_occlusion_view_offset[(sizeof(void *) != 4 || ((offsetof(c_player_view, m_occlusion_view) == 0x26dc))) ? 1 : -1];

static __forceinline bool effects_get_weather_occlusion_obb(const render_camera *render_camera, s_oriented_bounding_box *projection_bounds)
{
    const real_point3d *position = &render_camera->position;
    if (!(effect_weather_occlusion_bounds.m_transform.scale <= 0.0f)) {
        *projection_bounds = effect_weather_occlusion_bounds;
        projection_bounds->m_transform.position.x += position->x;
        projection_bounds->m_transform.position.y += position->y;
        projection_bounds->m_transform.position.z += position->z;
        return true;
    }
    return false;
}
static __forceinline unsigned char effects_system_test_render_flag(unsigned short value)
{
    unsigned char result = (value >> c_beam_system::_beam_system_should_render_bit) & 1;
    return result;
}
// @address 0x189620 ?submit_all@c_contrail_system@@SAXJJ@Z
void c_contrail_system::submit_all(long user_index, long pass)
{
    if (pass == _effect_pass_transparent) {
        bool valid_user = false;
        if (user_index != -1 && ((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_first_person)
            valid_user = true;
        long user = valid_user ? user_index : -1;
        c_data_iterator<c_contrail_system> iterator;
        iterator.begin(g_contrail_system_data);
        while (iterator.next()) {
            c_contrail_system *system = iterator.get_datum();
            if (((const c_flags_no_init<long, unsigned short, 16> *)&system->m_flags)->test(_contrail_system_should_render_bit)) {
                long first_person_type = system->m_camera_mode;
                bool visible = true;
                bool user_bit = ((signed char)system->m_first_person_user_mask & (1 << user)) != 0;
                if (first_person_type == _effect_camera_mode_first_person_only && !user_bit || first_person_type == _effect_camera_mode_third_person_only && user_bit)
                    visible = false;
                if (visible) {
                    for (long location_index = system->m_first_location_index; location_index != -1; ) {
                        c_contrail_location *location =
                            c_contrail_location::get(location_index);
                        location->submit();
                        location_index = location->m_next_sibling_index;
                    }
                }
            }
        }
    }
}
// @address 0x190908 light_volume_submit
extern "C" void light_volume_submit(c_light_volume *element)
{
    const real_point3d *center =
        &((const c_light_volume_location *)((const s_data_array *)g_light_volume_location_data)->data)
            [(unsigned short)element->m_parent_location_index].m_origin;
    if (visibility_volume_test_sphere_planes(g_visibility_globals.collection_input->region.projections[0].volume.vector_planes, center, element->m_length) != 0) {
        long location_index =
            datum_get<c_light_volume_location>(g_light_volume_location_data, element->m_parent_location_index)->m_parent_system_index;
        const c_light_volume_system *location =
            datum_get<c_light_volume_system>(g_light_volume_system_data, location_index);
        const s_tag_block *block = (const s_tag_block *)global_tag_instances[datum_index_to_absolute_index(location->m_definition_index)].definition;
        const c_light_volume_definition *entries = (const c_light_volume_definition *)block->address;
        c_transparency_renderer::add_element(center, 0, 0.0f,
            (e_transparent_sort_layer)entries[element->m_definition_block_index].m_shader.sort_layer,
            (void (*)(const void *, long))light_volume_render_callback, element, -1, 0.0f);
    }
}
// @address 0x190828 light_volume_system_submit
extern "C" void light_volume_system_submit(c_light_volume_system *system, long user)
{
    long first_person_type = system->m_camera_mode;
    bool visible = true;
    bool user_bit = (system->m_first_person_user_mask & (1 << user)) != 0;
    if (first_person_type == _effect_camera_mode_first_person_only && !user_bit || first_person_type == _effect_camera_mode_third_person_only && user_bit)
        visible = false;
    if (visible) {
        for (long volume_index = system->m_first_location_index; volume_index != -1; ) {
            c_light_volume_location *volume =
                &((c_light_volume_location *)((s_data_array *)g_light_volume_location_data)->data)[(unsigned short)volume_index];
            for (long element_index = volume->m_first_light_volume_index; element_index != -1; ) {
                c_light_volume *element = &((c_light_volume *)((s_data_array *)g_light_volume_data)->data)[(unsigned short)element_index];
                light_volume_submit(element);
                element_index = element->m_next_sibling_index;
            }
            volume_index = volume->m_next_sibling_index;
        }
    }
}
// @address 0x189780 light_volume_systems_submit_all
extern "C" void light_volume_systems_submit_all(int user_index, int render_pass)
{
    unsigned char viewer_valid;
    c_light_volume_system *contrail_system;
    int submit_user;
    c_data_iterator<c_light_volume_system> contrail_iterator;
    if (render_pass != _effect_pass_transparent) return;
    viewer_valid = 0;
    if (user_index != -1 && ((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_first_person)
        viewer_valid = 1;
    submit_user = ((unsigned char)viewer_valid != 0) ? user_index : -1;
    contrail_iterator.m_iterator.absolute_index = -1;
    contrail_iterator.m_iterator.index = -1;
    contrail_iterator.m_iterator.data = (s_data_array *)g_light_volume_system_data;
    contrail_system = (c_light_volume_system *)data_iterator_next(&contrail_iterator.m_iterator);
    contrail_iterator.m_datum = contrail_system;
    if (contrail_system != 0) {
        do {
            if ((unsigned int)effects_system_test_render_flag(contrail_system->m_flags) != 0)
                light_volume_system_submit((c_light_volume_system *)contrail_system, submit_user);
            contrail_system = (c_light_volume_system *)data_iterator_next(&contrail_iterator.m_iterator);
            contrail_iterator.m_datum = contrail_system;
        } while (contrail_system != 0);
    }
    return;
}
// @address 0x189858 effects_render
extern "C" void effects_render(int user_index, int effect_pass)
{
    unsigned char valid_effect_user;
    c_beam_system *beam_system;
    int effective_user;
    c_data_iterator<c_beam_system> beam_iterator;
    if (effect_pass != _effect_pass_transparent && effect_pass != _effect_pass_first_person) return;
    valid_effect_user = 0;
    if (user_index != -1 && ((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_first_person)
        valid_effect_user = 1;
    effective_user = valid_effect_user ? user_index : -1;
    beam_iterator.m_iterator.absolute_index = -1;
    beam_iterator.m_iterator.index = -1;
    beam_iterator.m_iterator.data = (s_data_array *)g_beam_system_data;
    beam_system = (c_beam_system *)data_iterator_next(&beam_iterator.m_iterator);
    beam_iterator.m_datum = beam_system;
    if (beam_system != 0) {
        do {
            if ((unsigned int)effects_system_test_render_flag(beam_system->m_flags) != 0)
                beam_system_submit(beam_system, effective_user, effect_pass);
            beam_system = (c_beam_system *)data_iterator_next(&beam_iterator.m_iterator);
            beam_iterator.m_datum = beam_system;
        } while (beam_system != 0);
    }
    return;
}
// @address 0x194218 ?render_weather_occlusion@c_player_view@@IAAXXZ
void c_player_view::render_weather_occlusion()
{
    bool available;
    if (g_rasterizer_game_states->atmosphere_fog_enabled
        && effects_get_weather_occlusion_obb(&m_render_camera, &c_occlusion_view::x_projection_bounds)) {
        m_occlusion_view.render(&m_render_camera.position);
        available = true;
    } else {
        available = false;
    }
    c_render_globals::set_weather_occlusion_available(available);

}


static __forceinline bool effects_particle_disposition_test(short disposition, bool violent)
{
    bool allowed;
    if (violent) allowed = disposition != 1;
    else allowed = disposition != 2;
    c_flags_no_init<long, unsigned char, 1> result;
    result.clear();
    result.set(0, allowed);
    unsigned char value = result;
    return value != 0;
}
static __forceinline unsigned char effects_particle_quality_bit(unsigned long flags)
{
    unsigned char result = (flags >> c_particle_system_definition::_particle_system_disabled_in_splitscreen_bit) & 1;
    return result;
}


// @address 0x246e80 ?event_create_particle_systems@@YAXJJ@Z
void event_create_particle_systems(long effect_index, long event_datum_index)
{
    // match: 0x246e80: manual index keeps r9/r10 colors; datum_get renumbers IL and swaps them.
    const effect_datum *effect =
        &((const effect_datum *)::effect_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_index)];
    const event_datum *event = &((event_datum *)g_event_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(event_datum_index)];
    short first_person_flags = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event->block_index];
    bool looping = (bool)((event_definition->flags >> _effect_event_definition_particles_die_when_orphaned_bit) & 1);
    bool low_quality = player_mapping_globals->active_output_user_count > 2 && !inl_cinematic_in_progress() && players_globals->reading_terminal == 0;
    long system_index = 0;
    if (event_definition->particle_systems.count > 0) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float seed_scale = 4294967296.0f;
    do {
        const c_particle_system_definition *system_definition = &(
            (const c_particle_system_definition *)event_definition->particle_systems.address)[system_index];
        unsigned short location_type = system_definition->m_camera_mode;
        bool environment_allowed;
        switch (system_definition->m_environment) {
        case _effect_environment_anywhere: environment_allowed = true; break;
        case _effect_environment_air: environment_allowed = !effect->flags.test(_effect_underwater_bit); break;
        case _effect_environment_water: environment_allowed = effect->flags.test(_effect_underwater_bit); break;
        case _effect_environment_vacuum: environment_allowed = false; break;
        // match: 0x246e80: unreachable hint omits dead branch check
        default: __assume(0);
        }
        if (environment_allowed) {
            bool disposition_allowed = effects_particle_disposition_test(
                                           system_definition->m_disposition, effect->flags.test(_effect_nonviolent_bit)) &&
                (location_type != _effect_camera_mode_first_person_only || effect->flags.test(_effect_potentially_first_person_bit));
            bool quality_allowed = disposition_allowed && !(low_quality && effects_particle_quality_bit(system_definition->m_flags));
            if (quality_allowed) {
                s_effect_message create_message(effect_index, event_datum_index, system_definition->m_priority);
                create_message.m_type = s_effect_message::k_create_particle_system;
                create_message.m_create_particle_system.m_lifespan = event->duration;
                create_message.m_create_particle_system.m_particle_system_block_index = system_index;
                create_message.m_create_particle_system.m_location = effect->location;
                create_message.m_create_particle_system.m_breakable_surface_event_index = effect->breakable_surface_event_index;
                create_message.m_create_particle_system.m_random_seed =
                    (unsigned long)(effect_real_random_range("creating-particle-system", false, effect, zero, one) * seed_scale);
                create_message.m_create_particle_system.m_lightprobe_index = (float)effect->lightprobe_index;
                create_message.m_create_particle_system.m_effect_scale_a = effect->scale_a;
                create_message.m_create_particle_system.m_effect_scale_b = effect->scale_b;
                create_message.m_create_particle_system.m_object_index = effect->object_index;
                create_message.m_create_particle_system.m_first_person_user_mask = first_person_flags;
                create_message.m_flags = looping ? 2 : 0;
                if (effect->flags.test(_effect_attached_to_camera_bit)) create_message.m_flags |= FLAG(s_effect_message::_attached_to_camera_bit);
                else create_message.m_flags &= ~FLAG(s_effect_message::_attached_to_camera_bit);
                if (effect->flags.test(_effect_weather_bit)) create_message.m_flags |= FLAG(s_effect_message::_weather_bit);
                else create_message.m_flags &= ~FLAG(s_effect_message::_weather_bit);
                effects_add_render_message(&create_message);
                long location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[system_definition->m_location_index], location_type);
                while (location_index != -1) {
                    const effect_location_datum *location = effects_location_get(location_index);
                    unsigned short first_person = system_definition->m_coordinate_system;
                    real_matrix4x3 temporary_matrix;
                    const real_matrix4x3 *matrix = effect_get_transformed_location_world_or_local(effect, location, &temporary_matrix, first_person);
                    s_effect_message location_message(effect_index, event_datum_index, system_definition->m_priority);
                    location_message.m_type = s_effect_message::k_add_particle_system_location;
                    memcpy(&location_message.m_add_particle_system_location.m_matrix, matrix, sizeof(real_matrix4x3));
                    location_message.m_add_particle_system_location.m_velocity = effect->velocity;
                    location_message.m_flags = location->node_designator != 0xffff && (location->node_designator & 0x8000);
                    effects_add_render_message(&location_message);
                    location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, location_type);
                }
                s_effect_message finalize_message(effect_index, event_datum_index, system_definition->m_priority);
                finalize_message.m_type = s_effect_message::k_initialize_particle_system;
                effects_add_render_message(&finalize_message);
            }
        }
        system_index++;
    } while (system_index < event_definition->particle_systems.count);

    }
}
// @address 0x76b744 ?global_forward3d@@3PBTreal_vector3d@@B
// @address 0x76b758 ?global_down3d@@3PBTreal_vector3d@@B
// @address 0x76b748 ?global_left3d@@3PBTreal_vector3d@@B
// @address 0x76b738 ?global_origin3d@@3PBTreal_point3d@@B

// @address 0x24c940 ?effect_get_lightmap_tint@@YA?BTreal_argb_color@@J@Z
const real_argb_color effect_get_lightmap_tint(long lightprobe_index)
{
    const s_geometry_sample *sample = effect_get_geometry_sample(lightprobe_index);
    static const float normalization = 1.0f / sqrtf(12.566370964050293f);
    real_argb_color color = { 0.0f, sample->light_probe_r[0] * normalization,
        sample->light_probe_g[0] * normalization, sample->light_probe_b[0] * normalization };
    static const float log_two = log(2.0f);
    float maximum_component = MAX(MAX(MAX(color.rgb.red, color.rgb.green), color.rgb.blue), k_effects_minimum_intensity);
    color.alpha = PIN(logf(maximum_component) / log_two, 0.0f, 1.0f);

    real_rgb_color *rgb = &color.rgb;
    float scale = exp(-color.alpha * log_two);
    rgb->red = scale * rgb->red;
    rgb->green = scale * rgb->green;
    rgb->blue = scale * rgb->blue;
    return color;
}

static __forceinline bool effects_update_contrail_visible(const effect_datum *effect)
{
    bool visible = effect->location.cluster_reference.bsp_index != -1 || inl_cinematic_in_progress();
    return visible;
}
static __forceinline bool effects_contrail_attachment_valid(const effect_datum *effect)
{
    bool valid = effect->parent_particle_index == -1 || effects_particle_try_and_get(effect->parent_particle_index) != 0;
    return valid;
}
// @address 0x15b880 effect_update_light_volume_system
extern "C" void effect_update_light_volume_system(c_light_volume_system *system)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, system->m_effect_index);
    if (effect && effects_update_contrail_visible(effect) && effects_contrail_attachment_valid(effect)) {
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        const effect_event_definition *event = &((const effect_event_definition *)definition->events.address)[system->m_event_block_index];
        const effect_part_definition *part = &((const effect_part_definition *)event->parts.address)[system->m_part_block_index];
        short render_type = part->camera_mode;
        short first_person_flags = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        system->m_effect_scale_a = effect->scale_a;
        system->m_effect_scale_b = effect->scale_b;
        system->m_first_person_user_mask = (signed char)first_person_flags;
        if (part->location_index != -1) {
            long node_index = system->m_first_location_index;
            long previous_index = -1;
            long location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[part->location_index], render_type);
            while (location_index != -1) {
                effect_location_datum *location = effects_location_get(location_index);
                s_light_volume_spawn_parameters spawn;
                effect_get_part_to_world(effect, part, location, &spawn.matrix);
                if (node_index == -1)
                    node_index = light_volume_system_add_light_volume_location(system, &spawn,
                        (unsigned long)(effect_real_random_range("event-request-light-volume-system", false, effect, 0.0f, 1.0f) *
                            4294967296.0f));
                if (node_index != -1) {
                    c_light_volume_location *node =
                        datum_get<c_light_volume_location>(g_light_volume_location_data, node_index);
                    node->m_origin = spawn.matrix.position;
                    node->m_direction = spawn.matrix.forward;
                    previous_index = node_index;
                    node_index = node->m_next_sibling_index;
                }
                location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, render_type);
            }
            if (node_index != -1) {
                long next_index;
                if (previous_index != -1) {
                    c_light_volume_location *previous =
                        datum_get<c_light_volume_location>(g_light_volume_location_data, previous_index);
                    next_index = previous->m_next_sibling_index;
                    previous->m_next_sibling_index = -1;
                } else {
                    next_index = system->m_first_location_index;
                    system->m_first_location_index = -1;
                }
                if (next_index != -1)
                    light_volume_location_destroy(next_index);
            }
        }
    }
    if (!effect)
        system->m_effect_index = -1;
}

static __forceinline bool effects_beam_location_attached(const effect_location_datum *location)
{
    bool attached = location->node_designator != 0xffff && (location->node_designator & 0x8000);
    return attached;
}
// @address 0x248710 ?effect_update_beam_system@@YAXPAVc_beam_system@@M@Z
void effect_update_beam_system(c_beam_system *beam_system, float delta_time)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, beam_system->m_effect_index);
    if (effect) {
        bool update = (unsigned char)effect->location.cluster_reference.bsp_index != 255
            || effect_cinematic_update_active() != 0;
        if (!update)
            return;
        bool attached = effect->parent_particle_index == -1
            || effects_particle_try_and_get(effect->parent_particle_index) != 0;
        if (!attached)
            return;
        float scale_a = effect->scale_a;
        long first_person_flags = (signed char)effect->first_person_weapon_user_mask | effect->first_person_player_user_mask;
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        const effect_event_definition *event = &((const effect_event_definition *)definition->events.address)[beam_system->m_event_block_index];
        const effect_part_definition *part = &((const effect_part_definition *)event->parts.address)[beam_system->m_part_block_index];
        short render_type = part->camera_mode;
        beam_system->m_effect_scale_a = scale_a;
        beam_system->m_effect_scale_b = effect->scale_b;
        beam_system->m_first_person_user_mask = (signed char)first_person_flags;
        if (part->location_index == -1)
            return;
        long location_chain = beam_system->m_first_location_index;
        long last_visited = -1;
        long valid_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[part->location_index], render_type);
        long secondary_index = -1;
        bool fixed_secondary = false;
        short secondary_type = render_type;
        if (part->secondary_location_index != -1) {
            fixed_secondary = ((const effect_location_definition *)definition->locations.address)
                                  [part->secondary_location_index].marker_name == _string_id_global__child;
            if (fixed_secondary)
                secondary_type = _effect_camera_mode_independent;
            if (!fixed_secondary || effect->flags.test(_effect_child_location_valid_bit))
                secondary_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[part->secondary_location_index], secondary_type);
        }
        if (valid_index != -1) {
            do {
                effect_location_datum *location = effects_location_get(valid_index);
                effect_location_datum *secondary_location = 0;
                if (secondary_index != -1)
                    secondary_location = effects_location_get(secondary_index);
                real_matrix4x3 part_to_world;
                effect_get_part_to_world(effect, part, location, &part_to_world);
                real_matrix4x3 secondary_to_world;
                if (secondary_index != -1)
                    effect_get_part_to_world(effect, part, secondary_location, &secondary_to_world);
                if (location_chain == -1) {
                    float random = effect_real_random_range("event-request-beam-system", false, effect, 0.0f, 1.0f);
                    location_chain = beam_system->add_beam_location(&part_to_world, (unsigned long)(random * 4294967296.0f));
                }
                if (location_chain != -1) {
                    c_beam_location *volume =
                        datum_get<c_beam_location>(g_beam_location_data, location_chain);
                    volume->m_origin = part_to_world.position;
                    if (effects_beam_location_attached(location))
                        volume->m_flags |= FLAG(c_beam_location::_first_person_bit);
                    else
                        volume->m_flags &= ~FLAG(c_beam_location::_first_person_bit);
                    if (secondary_index != -1) {
                        real_vector3d offset;
                        offset.i = secondary_to_world.position.x - part_to_world.position.x;
                        offset.j = secondary_to_world.position.y - part_to_world.position.y;
                        offset.k = secondary_to_world.position.z - part_to_world.position.z;
                        volume->m_length_cap = normalize3d(&offset);
                        volume->m_direction = offset;
                    } else {
                        volume->m_direction = part_to_world.forward;
                    }
                    last_visited = location_chain;
                    location_chain = volume->m_next_sibling_index;
                }
                valid_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, render_type);
                if (secondary_index != -1 && !fixed_secondary)
                    secondary_index = effect_location_get_next_valid_index(effect, secondary_location->next_instance_location_index, secondary_type);
            } while (valid_index != -1);
        }
        if (location_chain == -1)
            return;
        long destroy_index;
        if (last_visited != -1) {
            c_beam_location *previous = datum_get<c_beam_location>(g_beam_location_data, last_visited);
            destroy_index = previous->m_next_sibling_index;
            previous->m_next_sibling_index = -1;
        } else {
            destroy_index = beam_system->m_first_location_index;
            beam_system->m_first_location_index = -1;
        }
        if (destroy_index == -1)
            return;
        ::c_beam_location::destroy(destroy_index);
    } else {
        beam_system->m_effect_index = -1;
    }
}

// @address 0xa53820 g_effect_reverse_event_queue
s_effect_pool g_effect_reverse_event_queue;
// @address 0x243980 effects_initialize
extern "C" void effects_initialize()
{
    ::effect_data = data_new("effect", 640, sizeof(effect_datum), 0, (c_allocation_base *)&g_effect_data_allocator);
    g_event_data = (s_data_array *)data_new("effect event", 640, sizeof(event_datum), 0, (c_allocation_base *)&g_event_data_allocator);
    g_effect_location_data = data_new("effect location", 1152, sizeof(effect_location_datum), 0,
        (c_allocation_base *)&g_effect_location_data_allocator);
    g_effect_lightprobe_slot_data = (s_data_array *)data_new("effect geometry sample", 128, sizeof(s_effect_lightprobe_slot), 0,
        (c_allocation_base *)&g_effect_lightprobe_slot_data_allocator);
    effect_lightprobe_data = static_cast<s_effect_lightprobe *>(g_effect_lightprobe_data_allocator.reserve_memory("effect lightprobes", 0, 0xfe00, 0));
    g_effect_counts = (s_effect_counts *)g_effect_counts_allocator.reserve_memory("effect counts", 0, sizeof(s_effect_counts) * 2, 0);
    t_message_queue<s_effect_message, 512> *queue =
        (t_message_queue<s_effect_message, 512> *)g_effect_message_queue_allocator.reserve_memory(
            "effect messaging queue", 0, sizeof(t_message_queue<s_effect_message, 512>), 4);
    g_effect_message_queue = queue;
    queue->clear();
    g_effect_reverse_event_queue.pending.value = 0;
    g_effect_reverse_event_queue.free_list.value = 0;
    s_effect_pool_node *pool_node = g_effect_reverse_event_queue.nodes;
    unsigned long remaining = 128;
    do {
        --remaining;
        pool_node->free = 0;
        pool_node++;
    } while (remaining != 0);
    g_effect_reverse_event_queue.initialized = true;
    g_effect_reverse_event_queue.free_count = 128;
    for (long node_index = 127; node_index >= 0; node_index--) {
        __lwsync();
        InterlockedPushEntrySList(&g_effect_reverse_event_queue.free_list, &g_effect_reverse_event_queue.nodes[node_index]);
    }
    s_effect_counts *counts = g_effect_counts;
    counts[1].allocated_effects = 0;
    counts[0].allocated_effects = 0;
    counts[1].allocated_events = 0;
    counts[0].allocated_events = 0;
    counts[1].allocated_locations = 0;
    // match: 0x243980: int pun keeps the zero-store scheduled after the pool stores; a plain store hoists it 4 insns.
    *reinterpret_cast<int *>(&g_effect_render_message_count) = 0;
    counts[0].allocated_locations = 0;
    particle_system_initialize_for_game();
    contrail_system_initialize_for_game();
    g_light_volume_system_data = data_new("light_volume_system", 160, 44, 0, (c_allocation_base *)&g_memory_pool_allocator);
    g_light_volume_location_data = data_new("light_volume", 160, sizeof(c_light_volume_location), 0,
        (c_allocation_base *)&g_light_volume_location_allocator);
    g_light_volume_data = data_new("light_volume", 160, 52, 0, (c_allocation_base *)&g_light_volume_allocator);
    light_volume_gpu_initialize_for_game();
    g_beam_system_data = data_new("beam_system", 160, 44, 0,
        (c_allocation_base *)&g_beam_system_allocator);
    g_beam_location_data = data_new("beam", 160, 48, 0,
        (c_allocation_base *)&g_beam_location_allocator);
    g_beam_data = data_new("beam", 160, 52, 0, (c_allocation_base *)&g_beam_allocator);
    beam_gpu_initialize_for_game();
}

// @address 0x156860 light_volume_system_query_effect
extern "C" void light_volume_system_query_effect(c_light_volume_system *profile, float delta_time)
{
    if (!(delta_time <= 0.0f))
        effect_update_light_volume_system(profile);
    unsigned long status = effect_get_event_status(profile->m_effect_index, profile->m_event_block_index, profile->m_event_counter, &profile->m_age);
    if (status >= _event_dormant) {
        if (status != _event_dormant)
            profile->m_flags &= ~FLAG(c_light_volume_system::_light_volume_system_should_live_bit);
        else
            profile->m_flags &= ~(FLAG(c_light_volume_system::_light_volume_system_should_frame_advance_bit) | FLAG(c_light_volume_system::_light_volume_system_should_render_bit));
    } else {
        profile->m_flags |= (FLAG(c_light_volume_system::_light_volume_system_should_frame_advance_bit) | FLAG(c_light_volume_system::_light_volume_system_should_render_bit));
    }
}

// @address 0x244d40 effect_creation_data_initialize_from_markers
extern "C" void effect_creation_data_initialize_from_markers(s_effect_creation_data *creation_data, c_tag_index definition_index,
    long marker_count, const s_effect_vector *effect_vectors, const real_plane3d *location_constraint_plane, const s_location *location,
    e_effect_deterministic deterministic)
{
    effect_creation_data_initialize(creation_data);
    creation_data->definition_index = definition_index;
    creation_data->effect_vector_count = marker_count;
    creation_data->effect_vectors = effect_vectors;
    creation_data->location_constraint_plane = location_constraint_plane;
    creation_data->flags = 0;
    if (deterministic == _effect_deterministic)
        creation_data->flags = FLAG(_effect_creation_create_deterministic_bit);
    if (location)
        creation_data->location = *location;
}
// @address 0x244e88 effect_new_unattached_from_markers
extern "C" long effect_new_unattached_from_markers(c_tag_index definition_index, long, long structure_bsp_index, long,
    long vector_count, const s_effect_vector *vectors, const real_plane3d *plane, const s_location *hint, float scale,
    e_effect_deterministic deterministic)
{
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize_from_markers(&creation_data, definition_index, vector_count, vectors, plane, hint, deterministic);
    creation_data.scale_a = scale;
    creation_data.object_index = structure_bsp_index;
    creation_data.scale_b = scale;
    return effect_new_from_creation_data(&creation_data);
}
// @address 0x244ef8 effect_new_unattached_from_markers_lite
extern "C" long effect_new_unattached_from_markers_lite(c_tag_index definition_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long marker_count, const s_effect_vector *effect_vectors, const real_plane3d *location_constraint_plane,
    const s_location *location, e_effect_deterministic deterministic)
{
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize_from_markers(&creation_data, definition_index, marker_count, effect_vectors, location_constraint_plane, location, deterministic);
    if (damage_owner)
        creation_data.damage_owner = *damage_owner;
    creation_data.damage_reporting_info = damage_reporting_info;
    return effect_new_from_creation_data(&creation_data);
}
// @address 0x244db8 effect_new_unattached_from_markers_ex
// PC: parameter order of the caller (effect_creation.h; retail 0x33a4e0 passes plane = 0 in r9, scales in f1/f2, color, field, flags,
// deterministic in slots 11-14). With scale_a in slot 7 the x86 build read the caller's null plane as scale_a. GAME-CHANGES F147.
extern "C" void effect_new_unattached_from_markers_ex(c_tag_index definition_index, const s_damage_owner *damage_owner, long parent_effect_index,
    const real_vector3d *velocity, long vector_count, const s_effect_vector *vectors, const real_plane3d *, const s_location *hint,
    float scale_a, float scale_b, long reserved54, long reserved58, long region_permutation_index, long)
{
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize_from_markers(&creation_data, definition_index, vector_count, vectors, 0, hint, _effect_deterministic);
    if (damage_owner)
        creation_data.damage_owner = *damage_owner;
    if (velocity)
        creation_data.translational_velocity = *velocity;
    creation_data.scale_a = scale_a;
    creation_data.input_marker_name = parent_effect_index;
    creation_data.scale_b = scale_b;
    creation_data.color = reserved54;
    creation_data.impulse_field = reserved58;
    creation_data.overload_behavior_flags = region_permutation_index;
    effect_new_from_creation_data(&creation_data);
}
static __forceinline effect_location_datum *effects_danger_next_location(const effect_datum *effect, long *location_index)
{
    long next_location_index = effect_location_get_next_valid_index(effect, *location_index, _effect_camera_mode_independent);
    effect_location_datum *location = 0;
    *location_index = next_location_index;
    if (next_location_index != -1) {
        location = effects_location_get(next_location_index);
        *location_index = location->next_instance_location_index;
    }
    return location;
}
// @address 0x1079a0 ?dangerous_effects_near_player@@YA_NXZ
bool dangerous_effects_near_player()
{
    bool result = false;
    for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (!effect->flags.test(_effect_stopped_bit) && definition->runtime_danger_radius != 0.0f) {
            player_datum_iterator player_iterator;
            player_iterator.begin(player_data);
            while (player_iterator.next()) {
                player_datum *player = player_iterator.get_datum();
                if (player->unit_index != -1) {
                    const object_datum *unit = object_header_get(player->unit_index)->datum;
                    long location_index = effect->location_datum_indices[0];
                    effect_location_datum *location;
                    while ((location = effects_danger_next_location(effect, &location_index)) != 0) {
                        real_point3d point;
                        if (location->node_designator != 0xffff) {
                            real_matrix4x3 node_matrix;
                            effect_get_node_matrix(effect, (short)location->node_designator, &node_matrix);
                            effects_transform_point(&node_matrix, &location->matrix.position, &point);
                        } else {
                            point = location->matrix.position;
                        }
                        if (point_in_sphere(&unit->bounding_sphere_center, &point, unit->bounding_sphere_radius + definition->runtime_danger_radius)) {
                            result = true;
                            // match: 0x1079a0: goto keeps result in r21 with one shared epilogue;
                            // an early return drops r21 and emits a second __restgprlr epilogue.
                            goto done;
                        }
                    }
                }
            }
        }
    }
done:
    return result;
}

static __forceinline long effects_vector_find(long marker_name, long vector_count, const s_effect_vector *vectors)
{
    long result = -1;
    for (long vector_index = 0; vector_index < vector_count; vector_index++) {
        if (vectors[vector_index].name == marker_name) {
            result = vector_index;
            break;
        }
    }
    return result;
}
static __forceinline const real_plane3d *effects_effect_get_plane(const effect_datum *effect)
{
    return effect->flags.test(_effect_has_location_constraint_plane_bit) ? &effect->location_constraint_plane : 0;
}
static __forceinline long effects_location_new(effect_datum *effect, short location_block_index)
{
    long location_index = -1;
    long minimum_index = -1;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    bool deterministic = definition->flags.test(_effect_must_be_deterministic_bit);
    if (deterministic)
        minimum_index = 0;
    else
        minimum_index = 576;
    location_index = datum_new_in_range((s_data_array *)g_effect_location_data, minimum_index, 576, !deterministic);
    g_effect_counts[deterministic].allocated_locations++;
    effect_location_datum *location = effects_location_get(location_index);
    location->next_instance_location_index = effect->location_datum_indices[location_block_index];
    effect->location_datum_indices[location_block_index] = location_index;
    return location_index;
}
// @address 0x246348 effect_build_locations
extern "C" void effect_build_locations(long effect_index, long object_index, bool build_first_person_locations, const s_effect_vector *effect_vectors,
    long effect_vector_count, long effect_vector_node_index, bool refresh_existing)
{
    effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    long default_vector_index = effects_vector_find(_string_id_global__any, effect_vector_count, effect_vectors);
    const effect_definition *definition = (const effect_definition *)global_tag_instances[(unsigned short)(long)effect->definition_index].definition;
    if (!refresh_existing)
        effect_delete_locations(effect_index);
    effect_marker_list marker_list;
    marker_list.count = effect_vector_count;
    marker_list.effect_vectors = (const s_effect_vector *)effect_vectors;
    if (object_index != -1) {
        marker_list.node_index = (short)(effect_vector_node_index == -1 ? 0 : effect_vector_node_index);
        if (definition->flags.test(_effect_locations_hybrid_world_local_bit)) {
            marker_list.node_matrix.scale = 1.0f;
            marker_list.node_matrix.matrix3x3 = global_identity4x3->matrix3x3;
            marker_list.node_matrix.position = object_get_node_matrix(object_index, marker_list.node_index)->position;
        } else {
            memcpy(&marker_list.node_matrix, object_get_node_matrix(object_index, marker_list.node_index), sizeof(real_matrix4x3));
        }
    } else {
        marker_list.node_index = -1;
    }
    for (long location_block_index = 0; location_block_index < definition->locations.count; location_block_index++) {
        object_marker markers[16];
        long first_person_flags = 0;
        long marker_name = ((const effect_location_definition *)tag_block_get_element_with_size(
                                &definition->locations, location_block_index, sizeof(effect_location_definition)))
                               ->marker_name;
        long marker_count = 0;
        if (marker_name == _string_id_global__replace)
            marker_name = effect->input_marker_name;
        if (marker_name != _string_id_empty_string) {
            if (effect_vector_count > 0) {
                long vector_index = effects_vector_find(marker_name, effect_vector_count, effect_vectors);
                if (vector_index != -1) {
                    effect_marker_list_get_marker(&markers[marker_count], &marker_list, (short)vector_index, effects_effect_get_plane(effect));
                    if (marker_name == _string_id_global__child)
                        markers[marker_count & 15].node_index = -1;
                    marker_count++;
                }
            }
            if (marker_count == 0 && object_index != -1) {
                marker_count = internal_object_get_markers_by_string_id(object_index, marker_name, markers, 16, false);
                if (marker_count == 0 && marker_name == _string_id_global__root) {
                    marker_count = 1;
                } else if (marker_count > 0 && effect->explicit_marker_index != 0xff) {
                    markers[0] = markers[effect->explicit_marker_index % marker_count];
                    marker_count = 1;
                }
                if (build_first_person_locations) {
                    object_marker *first_person_markers = &markers[marker_count];
                    long first_person_count = first_person_weapon_get_markers_by_string_id(
                        object_index, marker_name, first_person_markers, (short)(16 - marker_count));
                    if (first_person_count != 0) {
                        if (definition->flags.test(_effect_must_be_deterministic_bit)) {
                            if (g_effect_location_warning_count < 100)
                                g_effect_location_warning_count++;
                        } else {
                            if (effect->explicit_marker_index != 0xff) {
                                *first_person_markers = markers[effect->explicit_marker_index % first_person_count + marker_count];
                                first_person_count = 1;
                            }
                            for (long index = 0; index < first_person_count; index++)
                                first_person_flags |= 1 << (index + marker_count);
                            marker_count += first_person_count;
                        }
                    }
                }
            }
            if (marker_count == 0 && default_vector_index != -1) {
                effect_marker_list_get_marker(&markers[marker_count], &marker_list, (short)default_vector_index, effects_effect_get_plane(effect));
                marker_count++;
            }
        }
        if (!refresh_existing) {
            const effect_location_definition *location_definition =
                (const effect_location_definition *)tag_block_get_element_with_size(
                    &definition->locations, location_block_index, sizeof(effect_location_definition));
            bool deterministic = effect->flags.test(_effect_deterministic_bit);
            for (long index = 0; index < marker_count; index++) {
                long limit_type = location_definition->priority;
                if ((unsigned long)(g_effect_counts[deterministic].allocated_locations + 1) <=
                    ((const s_effect_component_holdbacks::s_holdback *)tag_block_get_element_with_size(
                         &effect_globals->component_holdbacks[_effect_holdback_type_location].m_holdbacks, limit_type,
                         sizeof(s_effect_component_holdbacks::s_holdback)))
                        ->m_budget)
                {
                    g_effect_location_last_allocation_succeeded[limit_type] = true;
                    effects_location_new(effect, (short)location_block_index);
                } else {
                    g_effect_location_last_allocation_succeeded[limit_type] = false;
                }
            }
        }
        long location_index = effect->location_datum_indices[location_block_index];
        for (long index = 0; index < marker_count; index++) {
            if (location_index != -1) {
                effect_location_datum *location = effects_location_get(location_index);
                const object_marker *marker = &markers[index];
                location->node_designator = (short)marker->node_index == -1
                    ? -1
                    : ((short)marker->node_index & 0x7fff) | ((first_person_flags & (1 << index)) != 0 ? 0x8000 : 0);
                location->matrix = marker->node_matrix;
                location_index = location->next_instance_location_index;
                location->intermediate_location_index = -1;
            }
        }
    }
    long looping_sound_index = effect->looping_sound_index;
    if (looping_sound_index != -1) {
        bool stop_sound = false;
        if (definition->looping_sound_location_index == -1) {
            stop_sound = true;
        } else {
            long location_index = effect->location_datum_indices[definition->looping_sound_location_index];
            if (!effect_location_get_next_instance(effect, &location_index, _effect_camera_mode_independent))
                stop_sound = true;
        }
        if (stop_sound) {
            effect_looping_sound_stop(looping_sound_index);
            effect->looping_sound_index = -1;
        }
    }
}
static __forceinline effect_datum *effects_model_effect_try_and_get(long effect_index)
{
    effect_datum *result = 0;
    if (effect_index != -1) {
        const s_data_array *array = ::effect_data;
        int absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_index);
        int identifier = effect_index >> 16;
        if (absolute_index < array->count) {
            short *datum = (short *)(array->data + absolute_index * array->size);
            if (*datum != 0 && *datum == identifier)
                result = (effect_datum *)datum;
        }
    }
    return result;
}
// @address 0x335890 ?effects_object_model_state_changed@@YAXJ@Z
void effects_object_model_state_changed(long object_index)
{
    object_datum *object = object_get(object_index);
    const _object_definition *definition = TAG_GET('obje', const _object_definition, object->definition_index);
    if (definition->attachments.count > 0) {
        object_attachment *attachments = (object_attachment *)((char *)object + object->attachments.offset);
        for (long attachment_index = 0; attachment_index < definition->attachments.count; attachment_index++) {
            object_attachment *attachment = &attachments[attachment_index];
            if (attachment->attachment_type == _object_attachment_type_effect) {
                long effect_index = attachment->attachment_index;
                effect_datum *effect = effects_model_effect_try_and_get(attachment->attachment_index);
                if (effect) {
                    effect->flags.set(_effect_model_state_changed_bit, true);
                    long effect_object_index = effect->object_index;
                    real_point3d origin;
                    s_effect_vector vectors[2];
                    object_get_origin(effect_object_index, &origin);
                    build_gravity_effect_vectors(&origin, vectors);
                    effect_build_locations(effect_index, effect_object_index, effect->first_person_weapon_user_mask != 0, vectors, 2, -1, 0);
                }
            }
        }
    }
}

static __forceinline bool effects_notify_was_users(effect_datum *effect)
{
    return (signed char)effect->first_person_weapon_user_mask != 0;
}
static __forceinline bool effects_notify_arg_users(effect_datum *effect)
{
    return (signed char)effect->first_person_weapon_user_mask != 0;
}
static __forceinline long effects_notify_trailing_zeros(long users)
{
    long result = 0;
    while (!(users & 1)) {
        users >>= 1;
        result++;
    }
    return result;
}
static __forceinline long effects_notify_lowest_user(long users)
{
    long result;
    if (users == 0)
        result = -1;
    else
        result = effects_notify_trailing_zeros(users);
    return result;
}
// @address 0x121fb0 ?effects_notify_first_person@@YAXJJ_N@Z
void effects_notify_first_person(long user_index, long object_index, bool first_person)
{
    for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        signed char *users = &effect->first_person_weapon_user_mask;
        if (first_person) {
            long effect_object_index = effect->object_index;
            if (effect_object_index == object_index && effect->flags.test(_effect_potentially_first_person_bit)) {
                bool was_first_person = effects_notify_was_users(effect);
                effect->first_person_weapon_user_mask |= 1 << user_index;
                if (!was_first_person)
                    effect_build_locations(effect_index, effect_object_index, effects_notify_arg_users(effect), 0, 0, -1, 0);
            }
        } else if ((*users & (1 << user_index)) && effect->object_index == object_index) {
            *users &= ~(1 << user_index);
            if (!*users)
                effect_delete_first_person_locations(effect);
        }
        effect->first_person_weapon_user_index = (signed char)effects_notify_lowest_user(*users);
    }
}

// @address 0x244b50 effect_new_from_object_explicit
// PC: parameter order of the caller (effect_creation.h; retail 0x34d410 passes owner = 0 in r4, the object in r5, scales in f1/f2,
// the marker in slot 9). With the floats in slots 2 and 4 the x86 build read scale_a = 0 and scale_b = scale_a. GAME-CHANGES F147.
extern "C" void effect_new_from_object_explicit(
    c_tag_index definition_index, const s_damage_owner *, long object_index, float scale_a, float scale_b,
    const real_rgb_color *, const effect_vector_field *, long, long explicit_marker_index)
{
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize(&creation_data);
    creation_data.scale_a = scale_a;
    creation_data.flags |= FLAG(_effect_creation_create_deterministic_bit);
    creation_data.scale_b = scale_b;
    creation_data.definition_index = definition_index;
    creation_data.flags |= FLAG(_effect_creation_create_attached_bit);
    creation_data.object_index = object_index;
    creation_data.color = 0;
    creation_data.impulse_field = 0;
    real_point3d origin;
    object_get_origin(object_index, &origin);
    s_effect_vector vectors[3];
    build_gravity_effect_vectors(&origin, vectors);
    vectors[2].name = _string_id_global__child;
    creation_data.effect_vectors = vectors;
    creation_data.effect_vector_count = 3;
    creation_data.explicit_marker_index = explicit_marker_index;
    vectors[2].forward = *global_up3d;
    vectors[2].position = *global_origin3d;
    effect_new_from_creation_data(&creation_data);
}


// @address 0x1075a8 effects_render_pass
extern "C" void effects_render_pass(long user_index, long pass)
{
    c_rasterizer::set_z_buffer_mode(pass != _effect_pass_opaque ? c_rasterizer::_z_buffer_mode_read : c_rasterizer::_z_buffer_mode_write);
    if (pass == _effect_pass_transparent) {
        for (long effect_index = ::data_next_index(effect_data, -1); effect_index != -1;
            effect_index = inl_data_next_index(::effect_data, effect_index))
        {
            effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
            if (!effect->flags.test(_effect_stopped_bit) && !effect->flags.test(_effect_invisible_bit) && !effect->flags.test(_effect_deleted_bit))
                effect_generate_lens_flares(effect_index, user_index);
        }
    }
    c_contrail_system::submit_all(user_index, pass);
    light_volume_systems_submit_all(user_index, pass);
    effects_render(user_index, pass);
    s_effects_particle_system_list *list = &g_particle_system_lists[pass];
    for (long i = 0; i < list->count; i++) {
        s_effects_particle_system_entry *entry = &list->entries[i];
        c_particle_system *system = (c_particle_system *)(((s_data_array *)g_particle_system_data_array)->data +
            DATUM_INDEX_TO_ABSOLUTE_INDEX(entry->datum_index) * 88);
        particle_system_render(system, user_index, entry->first_person, pass);
    }
}


// @address 0x354070 ?flush@c_aoe_damage_batchifier@@QAAXXZ
void c_aoe_damage_batchifier::flush()
{
    long batch_index = 0;
    if (m_batch_count > 0) {
        s_batch *batch = m_batches;
        do {
            s_damage_data damage;
            damage_data_new(&damage, batch->damage_effect_definition_index);
            damage.scales[0] = 1.0f;
            damage.damage_owner = batch->damage_owner;
            damage.location = batch->location;
            damage.epicenter = batch->origin;
            damage.optional_batchifier = this;
            damage.origin = batch->origin;
            damage.damage_reporting_info = batch->damage_reporting_info;
            damage.direction = global_identity4x3->up;
            damage.area_of_effect_forward = global_identity4x3->up;
            const s_damage_effect_definition *effect_definition =
                TAG_GET('jpt!', const s_damage_effect_definition, batch->damage_effect_definition_index);
            m_flush_batch_index = batch_index;
            m_flush_batch_falloff = effect_definition->radius.lower;
            float maximum_distance = effect_definition->radius.upper;
            m_flush_batch_cutoff = maximum_distance;
            m_flush_batch_search_radius = maximum_distance + 1.5f;
            area_of_effect_cause_damage(&damage, -1, -1);
            batch_index++;
            batch++;
        } while (batch_index < m_batch_count);
    }
    m_batch_count = 0;
    m_instance_count = 0;
}

static __forceinline float effects_common_dot(const real_vector3d *a, const real_vector3d *b)
{
    return (a->i * b->i + a->k * b->k) + a->j * b->j;
}
static __forceinline real_vector3d *effects_common_reflect(const real_vector3d *incident, const real_vector3d *normal, real_vector3d *result)
{
    float scale = 2.0f * effects_common_dot(incident, normal);
    result->i = incident->i - scale * normal->i;
    result->j = incident->j - scale * normal->j;
    result->k = incident->k - scale * normal->k;
    return result;
}
static __forceinline float effects_common_normalize(real_vector3d *vector)
{
    float length = sqrtf(vector->i * vector->i + vector->j * vector->j + vector->k * vector->k);
    if (!(fabsf(length) < k_effects_common_epsilon))
        scale_vector3d(vector, 1.0f / length, vector);
    return length;
}
static __forceinline real_point3d *effects_common_point_from_line(
    const real_point3d *point, const real_vector3d *direction, float distance, real_point3d *result)
{
    result->x = point->x + distance * direction->i;
    result->y = point->y + distance * direction->j;
    result->z = point->z + distance * direction->k;
    return result;
}
// @address 0x1068d8 ?build_common_effect_vectors@@YAXPBTreal_point3d@@PBTreal_vector3d@@1PAUs_effect_vector@@@Z
void build_common_effect_vectors(const real_point3d *point, const real_vector3d *forward, const real_vector3d *normal, s_effect_vector *effect_vectors)
{
    s_water_physics_test_sphere_result water_result;
    long marker_names[] = {
        _string_id_global__normal, _string_id_global__forward, _string_id_global__backward, _string_id_global__reflection,
        _string_id_global__gravity, _string_id_global__up, _string_id_global__water_surface
    };
    for (long i = 0; i < 7; i++) {
        effect_vectors[i].position = *point;
        effect_vectors[i].name = marker_names[i];
    }
    effect_vectors[0].forward = *normal;
    effect_vectors[1].forward = *forward;
    scale_vector3d(forward, -1.0f, &effect_vectors[2].forward);
    effects_common_reflect(&effect_vectors[1].forward, &effect_vectors[0].forward, &effect_vectors[3].forward);
    effects_common_normalize(&effect_vectors[3].forward);
    effect_vectors[0].forward = *normal;
    effect_vectors[4].forward = *global_down3d;
    effect_vectors[5].forward = *global_up3d;
    if (water_physics_test_sphere(true, point, 0.0f, &water_result)) {
        effects_common_point_from_line(point, global_up3d, water_result.surface_distance, &effect_vectors[6].position);
        effect_vectors[6].forward = water_result.surface_plane.normal;
    } else {
        effect_vectors[6].forward = *global_up3d;
    }
}


// @address 0x245058 effect_update_parent_particle
// match: 0x245058: pointer __restrict qualifier prevents alias reload
extern "C" void effect_update_parent_particle(effect_datum *__restrict effect)
{
    if (effect->parent_particle_index != -1)
    {
        const c_particle *particle = (const c_particle *)effects_particle_try_and_get(effect->parent_particle_index);
        if (particle)
        {
            real_vector3d direction = particle->m_velocity;
            normalize3d_with_default(&direction, global_down3d);
            s_effect_vector vectors[7];
            build_common_effect_vectors(&particle->m_position, &direction, global_up3d, vectors);
            effect_marker_list marker_list;
            marker_list.count = 7;
            marker_list.effect_vectors = (const s_effect_vector *)vectors;
            object_marker markers[7];
            const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
            marker_list.node_index = 0xffff;
            object_marker *marker = markers;
            long i = 0;
            {
                for (; i < definition->locations.count; ++marker, ++i)
                {
                    long index = effect->location_datum_indices[i];
                    long marker_name = ((const effect_location_definition *)definition->locations.address)[i].marker_name;
                    if (index != -1)
                    {
                        effect_location_datum *location = effects_location_get(index);
                        long j = 0;
                        const s_effect_vector *v = vectors;
                        do
                        {
                            if (v->name == marker_name)
                                break;
                            ++j;
                            ++v;
                        } while (j < 7);
                        effect_marker_list_get_marker(marker, &marker_list, (short)i, 0);
                        location->matrix = marker->node_matrix;
                    }
                }
            }
            particle_set_scales((const c_particle *)particle, 0xef803, effect->particle_scale_a_state,
                effect->particle_scale_b_state, &effect->scale_a, &effect->scale_b);
        }
    }
}


// @address 0x107cd0 ?effects_frame_advance@@YAXM@Z
void effects_frame_advance(float dt)
{
    csmemset(&effect_weather_occlusion_bounds, 0, sizeof(effect_weather_occlusion_bounds));
    c_visible_items::clear_all();
    for (long effect_index = data_next_index(::effect_data, -1); effect_index != -1;
        effect_index = inl_data_next_index(::effect_data, effect_index))
    {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
        effect_update_lighting_samples(effect);
        effect_update_parent_particle(effect);
    }
    c_particle_system::frame_advance_all(dt);
    c_contrail_system::frame_advance_all(dt);
    light_volume_systems_frame_advance_all(dt);
    c_beam_system::frame_advance_all(dt);
    c_decal_system::frame_advance_all(dt);
}

// @address 0x244a28 ?effect_new_from_object@@YAJVc_tag_index@@PBUs_damage_owner@@JJMMPBTreal_rgb_color@@PBUeffect_vector_field@@J@Z
long effect_new_from_object(class c_tag_index definition_index, struct s_damage_owner const *damage_owner, long damage_reporting_info, long object_index, float scale_a, float scale_b,
    union real_rgb_color const *color, struct effect_vector_field const *impulse_field, long deterministic)
{
    real_point3d origin;
    s_effect_creation_data creation_data;
    s_effect_vector effect_vectors[3];

    creation_data.flags = 0;
    effect_creation_data_initialize(&creation_data);
    creation_data.definition_index = definition_index;
    creation_data.object_index = object_index;
    if (deterministic == _effect_deterministic)
        creation_data.flags |= FLAG(_effect_creation_create_deterministic_bit);
    else
        creation_data.flags &= ~FLAG(_effect_creation_create_deterministic_bit);
    creation_data.scale_a = scale_a;
    creation_data.scale_b = scale_b;
    creation_data.color = 0;
    creation_data.impulse_field = 0;
    creation_data.flags |= FLAG(_effect_creation_create_attached_bit);

    object_get_origin(object_index, &origin);
    build_gravity_effect_vectors(&origin, effect_vectors);
    effect_vectors[2].name = _string_id_global__child;
    creation_data.effect_vectors = effect_vectors;
    creation_data.effect_vector_count = 3;
    effect_vectors[2].forward = *global_up3d;
    effect_vectors[2].position = *global_origin3d;
    if (damage_owner != 0)
    {
        creation_data.damage_owner = *damage_owner;
    }
    creation_data.damage_reporting_info = damage_reporting_info;
    return effect_new_from_creation_data(&creation_data);
}

// @address 0x125f28 ?effects_update@@YAXXZ
void effects_update()
{
    global_batchifier_pointer = 0;
    handle_effect_reverse_messages();
    float delta_time = game_time_globals->tick_length;
    for (long slot_index = ::data_next_index((s_data_array *)g_effect_lightprobe_slot_data, -1); slot_index != -1;
        slot_index = inl_data_next_index((s_data_array *)g_effect_lightprobe_slot_data, slot_index))
    {
        s_effect_lightprobe_slot *slot = datum_get<s_effect_lightprobe_slot>(g_effect_lightprobe_slot_data, slot_index);
        if (slot->effect_index == -1) {
            slot->death_delay -= delta_time;
            if (slot->death_delay < 0.0f)
                ::datum_delete((s_data_array *)g_effect_lightprobe_slot_data, slot_index);
        }
    }
    c_aoe_damage_batchifier batch1;
    global_batchifier_pointer = &batch1;
    long index = inl_data_next_index(::effect_data, -1);
    for (; index != -1; index = inl_data_next_index(::effect_data, index)) {
        effect_datum *effect = datum_get<effect_datum>(::effect_data, index);
        const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
        if (!definition->flags.test(_effect_must_be_deterministic_bit))
            break;
        unsigned char done = effect_update_object(index);
        if (!done)
            done = effect_update_visibility(index);
        if (!done)
            effect_update_time(index, delta_time);
    }
    global_batchifier_pointer = 0;
    batch1.flush();
    c_aoe_damage_batchifier batch2;
    global_batchifier_pointer = &batch2;
    for (; index != -1; index = inl_data_next_index(::effect_data, index)) {
        unsigned char done = effect_update_object(index);
        if (!done)
            done = effect_update_visibility(index);
        if (!done)
            effect_update_time(index, delta_time);
    }
    global_batchifier_pointer = 0;
    batch2.flush();
    screen_effect_update(delta_time);
}

// @address 0x3ee60 k_effect_creation_random_name
// @address 0x247c48 effect_update_contrail_locations
extern "C" void effect_update_contrail_locations(const effect_datum *effect, s_effect_update_location *contrail_system, float delta_time)
{
    c_contrail_states states;
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[contrail_system->m_event_block_index];
    const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[contrail_system->m_part_block_index];
    long location_index = part->location_index;
    short render_type = part->camera_mode;
    if (location_index != -1) {
        long previous_location_index = -1;
        long current_location_index = contrail_system->m_first_location_index;
        long effect_location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[location_index], render_type);
        while (effect_location_index != -1) {
            const effect_location_datum *location = effects_location_get(effect_location_index);
            real_matrix4x3 part_to_world;
            effect_get_part_to_world(effect, part, location, &part_to_world);
            if (current_location_index == -1) {
                unsigned long seed = (unsigned long)(effect_real_random_range("event-request-contrail-system", false, effect, 0.0f, 1.0f) * 4294967296.0f);
                current_location_index = contrail_system->add_contrail_location(&part_to_world, seed);
            }
            if (current_location_index != -1) {
                c_contrail_location *contrail_location =
                    c_contrail_location::get(current_location_index);
                long render_location_index = location->intermediate_location_index;
                while (render_location_index != -1) {
                    const s_effect_intermediate_location *render_location = &g_effect_intermediate_locations[render_location_index];
                    contrail_location_move_to(contrail_location, delta_time, &render_location->m_matrix);
                    states.set_contrail_system(contrail_system);
                    contrail_location_pulse(contrail_location, 0.0f, true, &states);
                    render_location_index = render_location->m_next;
                }
                contrail_location_move_to(contrail_location, delta_time, &part_to_world);
                previous_location_index = current_location_index;
                current_location_index = contrail_location->m_next_sibling_index;
            }
            effect_location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, render_type);
        }
        if (current_location_index != -1) {
            long removed_location_index;
            if (previous_location_index != -1) {
                c_contrail_location *previous_location =
                    c_contrail_location::get(previous_location_index);
                removed_location_index = previous_location->m_next_sibling_index;
                previous_location->m_next_sibling_index = -1;
            } else {
                removed_location_index = contrail_system->m_first_location_index;
                contrail_system->m_first_location_index = -1;
            }
            if (removed_location_index != -1)
                c_contrail_location::destroy(removed_location_index);
        }
    }
}


static __forceinline bool effects_creation_flag_test(const s_effect_creation_data *creation_data, long bit)
{
    return ((const c_flags_no_init<long, unsigned long, 5> *)&creation_data->flags)->test(bit);
}
static __forceinline bool effects_weapon_age_external(long weapon_index)
{
    const object_datum *weapon = object_get(weapon_index);
    const struct weapon_definition *weapon_definition =
        TAG_GET('weap', const struct weapon_definition, weapon->definition_index);
    bool depleted = weapon_is_depleted(weapon_index);
    float age_per_round;
    if (!game_is_campaign() || (age_per_round = weapon_definition->external_aging_amount_campaign) <= 0.0f)
        age_per_round = weapon_definition->external_aging_amount;
    if (age_per_round > 0.0f)
        weapon_age(weapon_index, age_per_round);
    return depleted;
}
static __forceinline void effects_find_reusable_instance(const s_effect_creation_data *creation_data, long *out_reuse_mode, long *out_effect_index)
{
    *out_reuse_mode = 0;
    *out_effect_index = -1;
    if (creation_data->position &&
        (TAG_GET('effe', const effect_definition, creation_data->definition_index))->overlap_threshold > 0.0f)
    {
        for (long candidate_index = ::data_next_index(effect_data, -1); candidate_index != -1;
            candidate_index = ::data_next_index(effect_data, candidate_index))
        {
            *out_reuse_mode = effect_is_reusable(creation_data, candidate_index);
            if (*out_reuse_mode != 0) {
                *out_effect_index = candidate_index;
                break;
            }
        }
    }
}
static __forceinline bool effects_location_valid(const s_location *location)
{
    return location->cluster_reference.bsp_index != -1;
}
static __forceinline long effects_first_person_weapon_next_user(long weapon_index, long previous_user_index)
{
    long result = -1;
    for (long user_index = previous_user_index + 1; user_index < 4; ++user_index) {
        const s_first_person_weapon_user_data *user = &((const s_first_person_weapon_user_data *)g_first_person_weapon_data)[user_index];
        for (long slot = 0; slot < 2; ++slot) {
            if (weapon_index == user->weapon[slot].attachment[2]) {
                result = user_index;
                break;
            }
        }
    }
    return result;
}
static __forceinline void effects_set_scales(effect_datum *effect, float scale_a, float scale_b)
{
    effect->scale_a = scale_a;
    effect->scale_b = scale_b;
}
static __forceinline bool effects_object_is_nonviolent_corpse(long object_index)
{
    bool nonviolent = false;
    const unit_datum *biped = (const unit_datum *)object_try_and_get_and_verify_type(object_index, _object_mask_biped);
    if (biped && biped->object.m_damage_flags.test(_object_dead_bit))
        nonviolent = biped->unit.time_of_death != -1 && game_time_globals->tick_rate + biped->unit.time_of_death < game_time_globals->time;
    return nonviolent;
}
static __forceinline bool effects_test_underwater(const real_point3d *point)
{
    s_water_physics_test_sphere_result water_result;
    return water_physics_test_sphere(true, point, 0.0f, &water_result);
}
// @address 0x106ca0 ?effect_new_from_creation_data@@YAJPBUs_effect_creation_data@@@Z
long effect_new_from_creation_data(const s_effect_creation_data *creation_data)
{
    long effect_index = -1;
    if (creation_data->definition_index != -1) {
        bool weapon_aged_out = false;
        object_datum *object = 0;
        const _object_definition *object_definition = 0;
        if (creation_data->object_index != -1) {
            // match: 0x106ca0: manual header index keeps the lwz+rlwinm+lwzx flow; object_get CSEs the index load away.
            object =
                ((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(creation_data->object_index)].datum;
            if (object)
                object_definition = TAG_GET('obje', const _object_definition, object->definition_index);
        }
        if (creation_data->definition_index != -1 &&
            creation_data->object_index != -1 &&
            (TAG_GET('effe', const effect_definition, creation_data->definition_index))
                ->flags.test(_effect_age_creators_primary_weapon_bit) &&
            object &&
            ((1 << object->object_identifier.get_type()) & _object_mask_unit)) {
            const unit_datum *unit =
                (const unit_datum *)((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(creation_data->object_index)].datum;
            long weapon_index = unit_inventory_try_get_weapon(creation_data->object_index, unit->unit.current_weapon_index);
            if (weapon_index != -1)
                weapon_aged_out = effects_weapon_age_external(weapon_index);
        }
        if (!weapon_aged_out && (effects_creation_flag_test(creation_data, _effect_creation_create_deterministic_bit) || effect_in_player_range(creation_data))) {
            long reuse_mode;
            effects_find_reusable_instance(creation_data, &reuse_mode, &effect_index);
            if (reuse_mode == _effect_reuse_none)
                effect_index = effect_allocate(creation_data);
            if (effect_index != -1) {
                effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
                const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
                effect->breakable_surface_event_index = creation_data->breakable_surface_event_index;
                effect->conical_distribution_index = 0;
                effect->input_marker_name = creation_data->input_marker_name;
                effect->explicit_marker_index = (unsigned char)creation_data->explicit_marker_index;
                effect->death_delay = 0.0f;
                location_invalidate(&effect->location);
                effect->flags.set(_effect_attached_to_camera_bit, effects_creation_flag_test(creation_data, _effect_creation_create_attached_to_camera_bit));
                effect->flags.set(_effect_weather_bit, effects_creation_flag_test(creation_data, _effect_creation_create_weather_bit));
                effect->flags.set(_effect_do_not_make_sounds_bit, creation_data->overload_behavior_flags & FLAG(_effect_overload_behavior_do_not_create_sounds_bit));
                if (game_is_multiplayer() && object_definition)
                    effect->flags.set(_effect_does_not_spawn_objects_bit, (object_definition->flags >> _object_effects_do_not_spawn_objects_in_multiplayer_bit) & 1);
                if (effects_creation_flag_test(creation_data, _effect_creation_create_attached_bit)) {
                    effect->object_index = creation_data->object_index;
                    if (object) {
                        const unit_datum *unit = (const unit_datum *)object_try_and_get_and_verify_type(
                            effect->object_index, _object_mask_unit);
                        if (unit && unit->unit.player_index != -1) {
                            long player_index = unit->unit.player_index;
                            effect->flags.set(_effect_potentially_first_person_bit, true);
                            for (long user_index = player_get_first_output_user(player_index); user_index != -1;
                                user_index = player_mapping_get_next_output_user(player_index, user_index))
                                effect->first_person_player_user_mask |= 1 << user_index;
                        }
                        if (object->object_identifier.get_type() == _object_type_weapon) {
                            effect->flags.set(_effect_potentially_first_person_bit, true);
                            long weapon_index = effect->object_index;
                            for (long user_index = first_person_weapon_find_user_index_from_weapon(weapon_index); user_index != -1;
                                user_index = effects_first_person_weapon_next_user(weapon_index, user_index))
                                effect->first_person_weapon_user_mask |= 1 << user_index;
                            effect->first_person_weapon_user_index = (signed char)effects_notify_lowest_user(effect->first_person_weapon_user_mask);
                        }
                    }
                } else {
                    effect->velocity = creation_data->translational_velocity;
                }
                if (effects_creation_flag_test(creation_data, _effect_creation_create_looping_bit)) {
                    effect->flags.set(_effect_loop_bit, true);
                    effect->scale_a_function_reference = creation_data->scale_a_function_reference;
                    effect->scale_b_function_reference = creation_data->scale_b_function_reference;
                } else {
                    effects_set_scales(effect, creation_data->scale_a, creation_data->scale_b);
                    effect->flags.set(_effect_one_shot_bit,
                        definition->flags.test(_effect_cannot_be_restarted_bit));
                }
                if (effect->object_index != -1 && effects_corpse_nonviolent && effects_object_is_nonviolent_corpse(effect->object_index))
                    effect->flags.set(_effect_nonviolent_bit, true);
                effect->parent_particle_index = creation_data->parent_particle_index;
                if (effect->parent_particle_index != -1) {
                    effect->particle_scale_a_state = creation_data->scale_a_index;
                    effect->particle_scale_b_state = creation_data->scale_b_index;
                }
                effect_build_locations(effect_index, effect->object_index, effect->first_person_weapon_user_mask != 0,
                    creation_data->effect_vectors, creation_data->effect_vector_count, creation_data->node_index, reuse_mode != _effect_reuse_none);
                if (effect->object_index != -1 && effects_creation_flag_test(creation_data, _effect_creation_create_attached_bit)) {
                    effect_get_location_from_object(effect);
                } else if (effects_location_valid(&creation_data->location)) {
                    effect->location = creation_data->location;
                } else {
                    effect_compute_scenario_location(effect);
                }
                if (effect->lightprobe_index != -1) {
                    effect_initialize_lighting_samples(effect_index, creation_data);
                    effect_send_sample_lightmap_message(effect_index);
                }
                if (definition->flags.test(_effect_depends_on_environment_bit)) {
                    real_matrix4x3 matrix;
                    const real_matrix4x3 *location = effect_get_first_valid_location(effect, &matrix);
                    effect->flags.set(_effect_underwater_bit, location ? effects_test_underwater(&location->position) : false);
                }
                if (creation_data->impact_size)
                    effect->impact_size = *creation_data->impact_size;
                if (creation_data->collision
                    && creation_data->collision->type != _collision_result_structure
                    && creation_data->collision->type != _collision_result_instanced_geometry)
                    effect->flags.set(_effect_skip_decals_bit, true);
                if (reuse_mode != _effect_reuse_none) {
                    effect_ping(effect_index, creation_data->definition_index, creation_data->scale_a, creation_data->scale_b, reuse_mode == _effect_reuse_restart);
                    if (reuse_mode == _effect_reuse_restart)
                        effect_send_restart_message(effect_index);
                } else {
                    effect_start(effect_index);
                    float time_step =
                        (definition->flags.test(_effect_instant_bit) && !effect->is_looping())
                        ? k_effect_non_looping_death_delay
                        : 0.0f;
                    effect_update(effect_index, time_step);
                    if (!datum_try_and_get(::effect_data, effect_index))
                        effect_index = -1;
                }
            }
        }
    }
    return effect_index;
}


static __forceinline long effect_new_unattached_from_markers_lite_inline(c_tag_index definition_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_type, long vector_count, const s_effect_vector *vectors, const real_plane3d *plane,
    const s_location *hint, e_effect_deterministic deterministic)
{
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize_from_markers(&creation_data, definition_index, vector_count, vectors, plane, hint, deterministic);
    if (damage_owner)
        creation_data.damage_owner = *damage_owner;
    creation_data.damage_reporting_info = damage_reporting_type;
    return effect_new_from_creation_data(&creation_data);
}

// @address 0x244950 effect_new_from_point_vector
extern "C" int effect_new_from_point_vector(c_tag_index definition_index, char *point_ptr, char *forward_ptr, char *normal,
    int match_all_markers, int deterministic, char *location_constraint_plane, char *location)
{
    // match: 0x244950: char* params; typed point/plane/location params grow the caller unit_cause_melee_damage_response from 532 to 536 bytes.
    const real_point3d *point = (const real_point3d *)point_ptr;
    const real_vector3d *forward = (const real_vector3d *)forward_ptr;
    const real_vector3d *up = (const real_vector3d *)normal;
    const real_plane3d *plane = (const real_plane3d *)location_constraint_plane;
    const s_location *hint = (const s_location *)location;
    long effect_index = -1;
    if (definition_index != -1 && point) {
        s_effect_vector effect_vectors[8];
        long effect_vector_count = 7;
        build_common_effect_vectors(point, forward, up, effect_vectors);
        if (match_all_markers == _match_all_markers) {
            effect_vectors[7].position = *point;
            effect_vectors[7].forward = *forward;
            effect_vectors[7].name = _string_id_global__any;
            effect_vector_count++;
        }
        effect_index = effect_new_unattached_from_markers_lite_inline(
            definition_index, 0, 0, effect_vector_count, effect_vectors, plane, hint, (e_effect_deterministic)deterministic);
    }
    return effect_index;
}

// @address 0x244c40 ?effect_new_attached_from_marker_name@@YAJVc_tag_index@@PBUs_damage_owner@@JJFJMMPBTreal_rgb_color@@PBUeffect_vector_field@@JJ@Z
long effect_new_attached_from_marker_name(c_tag_index definition_index, const s_damage_owner *damage_owner, long damage_reporting_info,
    long object_index, short node_index, long marker_name, float scale_a, float scale_b, const real_rgb_color *change_color,
    const effect_vector_field *impulse_field, long overload_behavior_flags, long deterministic)
{
    s_effect_creation_data creation_data;
    object_marker markers[1];
    s_effect_vector vectors[2];

    creation_data.flags = 0;
    effect_creation_data_initialize(&creation_data);

    creation_data.flags |= FLAG(_effect_creation_create_attached_bit);
    if (deterministic == _effect_deterministic)
        creation_data.flags |= FLAG(_effect_creation_create_deterministic_bit);
    else
        creation_data.flags &= ~FLAG(_effect_creation_create_deterministic_bit);
    creation_data.definition_index = definition_index;
    creation_data.overload_behavior_flags = overload_behavior_flags;
    if (damage_owner != 0)
        creation_data.damage_owner = *damage_owner;
    creation_data.damage_reporting_info = (unsigned char)damage_reporting_info;
    creation_data.object_index = object_index;
    creation_data.node_index = node_index;
    creation_data.input_marker_name = marker_name;
    creation_data.scale_a = scale_a;
    creation_data.scale_b = scale_b;
    creation_data.color = 0;
    creation_data.impulse_field = 0;

    internal_object_get_markers_by_string_id(object_index, marker_name, markers, 1, false);
    build_gravity_effect_vectors(&markers[0].matrix.position, vectors);
    creation_data.effect_vectors = vectors;
    creation_data.effect_vector_count = 2;
    return effect_new_from_creation_data(&creation_data);
}


// @address 0x244f80 effect_new_breakable_surface
extern "C" long effect_new_breakable_surface(c_tag_index definition_index, long breakable_surface_event_index, float acceleration_scale, float area_scale)
{
    s_breakable_surface_set_broken_event *event =
        datum_get<s_breakable_surface_set_broken_event>(g_breakable_surface_event_data, breakable_surface_event_index);
    s_effect_vector vector;
    s_effect_creation_data creation_data;
    creation_data.flags = 0;
    effect_creation_data_initialize(&creation_data);
    creation_data.location = event->location;
    creation_data.definition_index = definition_index;
    creation_data.scale_b = area_scale;
    creation_data.breakable_surface_event_index = breakable_surface_event_index;
    creation_data.effect_vectors = &vector;
    creation_data.effect_vector_count = 1;
    creation_data.scale_a = 1.0f;
    vector.forward = event->impact_vector;
    vector.position = *global_origin3d;
    vector.name = _string_id_global__up;
    creation_data.input_marker_name = _string_id_global__up;
    return effect_new_from_creation_data(&creation_data);
}

static __forceinline s_effect_pool_node *effects_async_reverse_list(s_effect_pool_node *list)
{
    s_effect_pool_node *result = list;
    if (list) {
        s_effect_pool_node *previous = 0;
        do {
            s_effect_pool_node *next = list->free;
            list->free = previous;
            previous = list;
            list = next;
        } while (list);
        result = previous;
    }
    return result;
}
// @address 0x1261d8 handle_effect_reverse_messages
extern "C" void handle_effect_reverse_messages()
{
    s_effect_pool_node *list = (s_effect_pool_node *)InterlockedFlushSList(&g_effect_reverse_event_queue.pending);
    __lwsync();
    s_effect_pool_node *node = effects_async_reverse_list(list);
    while (node) {
        s_spawn_effect_from_particle *payload = &node->creation;
        s_effect_vector vectors[7];
        build_common_effect_vectors(&payload->position, &payload->forward, &payload->normal, vectors);
        c_tag_index definition = node->definition_index;
        s_effect_creation_data creation;
        creation.flags = 0;
        memset(&creation, 0, sizeof(creation));
        s_location location_hint = payload->location;
        long object_index = payload->parent_particle_datum_index;
        creation.scale_a = payload->scale_a;
        creation.node_index = -1;
        creation.scale_b = payload->scale_b;
        creation.object_index = -1;
        creation.scale_a_function_reference = 0;
        creation.location = location_hint;
        creation.parent_particle_index = object_index;
        creation.scale_b_function_reference = 0;
        creation.change_color_reference = 0;
        creation.input_marker_name = _string_id_empty_string;
        creation.damage_owner = effects_creation_default_damage_owner();
        creation.explicit_marker_index = -1;
        creation.collision = 0;
        creation.breakable_surface_event_index = -1;
        creation.flags = 0;
        creation.definition_index = definition;
        creation.effect_vector_count = 7;
        creation.location_constraint_plane = 0;
        creation.effect_vectors = vectors;
        if (creation.parent_particle_index != -1) {
            creation.scale_a_index = payload->scale_a_index;
            creation.scale_b_index = payload->scale_b_index;
        }
        effect_new_from_creation_data(&creation);
        s_effect_pool_node *next = node->free;
        __lwsync();
        InterlockedPushEntrySList(&g_effect_reverse_event_queue.free_list, node);
        node = next;
    }
}

long effect_new_weather(c_tag_index definition_index)
{
    s_effect_creation_data creation_data;
    s_effect_vector vectors[2];
    creation_data.flags = 0;
    effect_creation_data_initialize(&creation_data);
    creation_data.flags = 0;
    creation_data.flags |= 1 << _effect_creation_create_attached_to_camera_bit;
    creation_data.flags |= 1 << _effect_creation_create_weather_bit;
    creation_data.flags |= 1 << _effect_creation_create_looping_bit;
    creation_data.definition_index = definition_index;
    creation_data.effect_vectors = vectors;
    creation_data.effect_vector_count = 2;
    build_gravity_effect_vectors(global_origin3d, vectors);
    return effect_new_from_creation_data(&creation_data);
}

void effect_refresh_location(long effect_index, const s_cluster_reference *cluster_ref)
{
    effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, effect_index);
    if (effect)
    {
        effect->cluster_reference = *cluster_ref;
        effect->leaf_index = 0;
    }
}

void effect_handle_deleted_atmosphere(long effect_index)
{
    effect_destroy(effect_index, true);
}


static __forceinline void effects_create_decal_system(c_tag_index definition_index, const s_effect_message::s_create_decal_system *parameters)
{
    decal_system_create_at_index(parameters->m_part_priority, -1, definition_index,
        parameters->m_object_index, false, &parameters->m_origin, &parameters->m_velocity, 0);
}

static __forceinline void effects_handle_create_decal_system(const s_effect_message *message)
{
    const s_effect_message::s_create_decal_system *parameters = &message->m_create_decal_system;
    effects_create_decal_system(c_tag_index(parameters->m_part_reference_index), parameters);
}

// @address 0x24cb98 ?handle_effect_render_message@@YAXPAUs_effect_message@@J@Z
void handle_effect_render_message(s_effect_message *message, long user_param)
{
    switch (message->m_type)
    {
    case s_effect_message::k_create_particle_system:
        event_create_particle_system(message);
        break;
    case s_effect_message::k_add_particle_system_location:
        if (s_effect_message::x_last_referenced_particle_system_index != -1)
        {
            c_particle_system *system =
                datum_get<c_particle_system>(g_particle_system_data_array, s_effect_message::x_last_referenced_particle_system_index);
            long location_index = system->add_particle_location();
            if (location_index != -1)
            {
                ::c_particle_location *location = datum_get<c_particle_location>(g_particle_location_data_array, location_index);
                location->set_matrix(&message->m_add_particle_system_location.m_matrix);
                location->set_first_person((message->m_flags & FLAG(s_effect_message::_first_person_bit)) != 0);
            }
        }
        break;
    case s_effect_message::k_initialize_particle_system:
        if (s_effect_message::x_last_referenced_particle_system_index != -1)
        {
            c_particle_system *system =
                datum_get<c_particle_system>(g_particle_system_data_array, s_effect_message::x_last_referenced_particle_system_index);
            effect_update_particle_system(system);
        }
        s_effect_message::x_last_referenced_particle_system_index = -1;
        break;
    case s_effect_message::k_create_contrail_system:
        event_create_contrail_system(message);
        break;
    case s_effect_message::k_add_contrail_system_location:
        {
            const s_effect_message::s_add_contrail_system_location *parameters = &message->m_add_contrail_system_location;
            if (s_effect_message::x_last_referenced_contrail_system_index != -1)
            {
                c_contrail_system *system =
                    datum_get<c_contrail_system>(g_contrail_system_data, s_effect_message::x_last_referenced_contrail_system_index);
                system->add_contrail_location(&parameters->m_matrix, parameters->m_random_seed);
            }
        }
        break;
    case s_effect_message::k_initialize_contrail_system:
        if (s_effect_message::x_last_referenced_contrail_system_index != -1)
        {
            c_contrail_system *system = datum_get<c_contrail_system>(g_contrail_system_data, s_effect_message::x_last_referenced_contrail_system_index);
            system->query_effect(0.0f);
            if (system->get_should_pulse())
                system->pulse(0.0f, true);
        }
        s_effect_message::x_last_referenced_contrail_system_index = -1;
        break;
    case s_effect_message::k_create_light_volume_system:
        event_create_light_volume_system(message);
        break;
    case s_effect_message::k_add_light_volume_system_location:
        {
            s_effect_message::s_add_light_volume_system_location *parameters = &message->m_add_light_volume_system_location;
            if (s_effect_message::x_last_referenced_light_volume_system_index != -1)
            {
                c_light_volume_system *system =
                    datum_get<c_light_volume_system>(g_light_volume_system_data, s_effect_message::x_last_referenced_light_volume_system_index);
                light_volume_system_add_light_volume_location(system, (s_light_volume_spawn_parameters *)parameters, parameters->m_random_seed);
            }
        }
        break;
    case s_effect_message::k_initialize_light_volume_system:
        if (s_effect_message::x_last_referenced_light_volume_system_index != -1)
        {
            c_light_volume_system *system =
                datum_get<c_light_volume_system>(g_light_volume_system_data, s_effect_message::x_last_referenced_light_volume_system_index);
            light_volume_system_query_effect(system, 0.0f);
        }
        s_effect_message::x_last_referenced_light_volume_system_index = -1;
        break;
    case s_effect_message::k_create_beam_system:
        event_create_beam_system(message);
        break;
    case s_effect_message::k_add_beam_system_location:
        {
            const s_effect_message::s_add_beam_system_location *parameters = &message->m_add_beam_system_location;
            if (s_effect_message::x_last_referenced_beam_system_index != -1)
            {
                c_beam_system *system =
                    datum_get<c_beam_system>(g_beam_system_data, s_effect_message::x_last_referenced_beam_system_index);
                long location_index = system->add_beam_location(&parameters->m_matrix, parameters->m_random_seed);
                if (location_index != -1)
                {
                    c_beam_location *location =
                        datum_get<c_beam_location>(g_beam_location_data, location_index);
                    location->set_first_person((message->m_flags & FLAG(s_effect_message::_first_person_bit)) != 0);
                }
            }
        }
        break;
    case s_effect_message::k_initialize_beam_system:
        if (s_effect_message::x_last_referenced_beam_system_index != -1)
        {
            c_beam_system *system =
                datum_get<c_beam_system>(g_beam_system_data, s_effect_message::x_last_referenced_beam_system_index);
            system->query_effect(0.0f);
        }
        s_effect_message::x_last_referenced_beam_system_index = -1;
        break;
    case s_effect_message::k_create_decal_system:
        effects_handle_create_decal_system(message);
        break;
    case s_effect_message::k_effect_xsynced_bit:
        {
            effect_definition *definition = TAG_GET('effe', effect_definition, message->m_effect_definition_index);
            definition->flags.m_storage |= 1 << _effect_xsynced_bit;
        }
        break;
    case s_effect_message::k_global_xsynced_bit:
        break;
    case s_effect_message::k_location_relocated:
        process_xsynced_effect(message);
        break;
    case s_effect_message::k_effect_restarted:
        {
            effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, message->m_effect_datum_index);
            if (effect)
                effect->flags.m_storage |= 1 << _effect_reanimated_bit;
        }
        break;
    case s_effect_message::k_event_restarted:
        if (effect_datum_try_and_get(::effect_data, message->m_effect_datum_index))
        {
            event_datum *event = datum_get<event_datum>(g_event_data, message->m_event_datum_index);
            event->flags.m_storage |= 1 << _event_reanimated_bit;
        }
        break;
    case s_effect_message::k_effect_sample_lightmap:
        {
            effect_datum *effect = (effect_datum *)effect_datum_try_and_get(::effect_data, message->m_effect_datum_index);
            if (effect)
            {
                s_effect_lightprobe *lightprobe = &effect_lightprobe_data
                    [datum_index_to_absolute_index(effect->lightprobe_index)];
                lightprobe->flags.m_storage &= ~(FLAG(s_effect_lightprobe::_initialized_bit) | FLAG(s_effect_lightprobe::_valid_bit));
                effect_update_lighting_samples(effect);
            }
        }
        break;
    default:
        // match: 0x24cb98: unreachable hint omits dead branch check
        __assume(0);
    }
}

static const float k_effects_water_test_radius = 0.01f;
static const float k_effects_water_event_distance = 40.0f;
static __forceinline bool effects_part_test_flag(const effect_part_definition *part, long bit)
{
    return (part->flags & (1 << bit)) != 0;
}


static __forceinline bool effects_generate_disposition_allowed(bool violent, short disposition)
{
    return violent ? disposition != 1 : disposition != 2;
}

static __forceinline long effects_generate_root_object(long object_index)
{
    while (object_index != -1)
    {
        const object_datum *object = object_get(object_index);
        if (!(bool)((object->flags >> _object_created_with_parent_bit) & 1))
            break;
        object_index = object->parent_object_index;
    }
    return object_index;
}

static __forceinline void effects_finish_contrail_system(long effect_index, long event_index, const effect_part_definition *part)
{
    const event_datum *event = datum_get<event_datum>(g_event_data, event_index);
    if (!event->flags.test(_event_running_already))
    {
        s_effect_message message(effect_index, event_index, part->priority);
        message.m_type = s_effect_message::k_initialize_contrail_system;
        effect_queue_message(&message);
    }
}

static __forceinline void effects_finish_light_volume_system(long effect_index, long event_index, const effect_part_definition *part)
{
    const event_datum *event = datum_get<event_datum>(g_event_data, event_index);
    if (!event->flags.test(_event_running_already))
    {
        s_effect_message message(effect_index, event_index, part->priority);
        message.m_type = s_effect_message::k_initialize_light_volume_system;
        effect_queue_message(&message);
    }
}

static __forceinline void effects_finish_beam_system(long effect_index, long event_index, const effect_part_definition *part)
{
    const event_datum *event = datum_get<event_datum>(g_event_data, event_index);
    if (!event->flags.test(_event_running_already))
    {
        s_effect_message message(effect_index, event_index, part->priority);
        message.m_type = s_effect_message::k_initialize_beam_system;
        effect_queue_message(&message);
    }
}

// @address 0x24a9d0 ?event_generate_parts@@YAXJJ_N@Z
void event_generate_parts(long effect_index, long event_datum_index, bool state_change_generation)
{
    // match: 0x24a9d0: manual index keeps r9/r10 colors; datum_get renumbers IL and swaps them.
    const effect_datum *effect =
        &((const effect_datum *)::effect_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_index)];
    const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
    const event_datum *event = &((event_datum *)g_event_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(event_datum_index)];
    const effect_event_definition *event_definition = &((const effect_event_definition *)definition->events.address)[event->block_index];
    for (short part_index = 0; part_index < event_definition->parts.count; part_index++)
    {
        const effect_part_definition *part = &((const effect_part_definition *)event_definition->parts.address)[part_index];
        if (part->location_index >= 0 && part->location_index < definition->locations.count
            && (state_change_generation || effects_part_test_flag(part, _effect_part_definition_make_every_tick_bit))
            && part->reference.index != -1 && part->location_index != -1)
        {
            bool environment_allowed;
            switch (part->environment)
            {
            case _effect_environment_anywhere: environment_allowed = true; break;
            case _effect_environment_air: environment_allowed = !effect->flags.test(_effect_underwater_bit); break;
            case _effect_environment_water: environment_allowed = effect->flags.test(_effect_underwater_bit); break;
            case _effect_environment_vacuum: environment_allowed = false; break;
            // match: 0x24a9d0: unreachable hint omits dead branch check
            default: __assume(0);
            }
            if (environment_allowed && effects_generate_disposition_allowed(effect->flags.test(_effect_nonviolent_bit), part->disposition))
            {
                switch (part->runtime_tag_reference_base_class_tag)
                {
                case 'cntl': event_request_contrail_system(effect_index, event_datum_index, part, part_index); break;
                case 'ltvl': event_request_light_volume_system(effect_index, event_datum_index, part, part_index); break;
                case 'beam': event_request_beam_system(effect_index, event_datum_index, part, part_index); break;
                }

                long location_index = effect_location_get_next_valid_index(effect, effect->location_datum_indices[part->location_index], part->camera_mode);
                while (location_index != -1)
                {
                    const effect_location_datum *location = effects_location_get(location_index);
                    bool unattached = effects_part_test_flag(part, _effect_part_definition_never_attached_bit);
                    real_matrix4x3 part_to_world;
                    effect_get_part_to_world(effect, part, location, &part_to_world);
                    if (effects_part_test_flag(part, _effect_part_definition_offset_sphere_bit))
                    {
                        float radius = effect_real_random_range("effect-generate-part", true, effect, part->radius_modifier_lower_bound, part->radius_modifier_upper_bound);
                        union { s_collision_test_flags test_flags; unsigned __int64 test_flags_value; };
                        test_flags.collision_flags = (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit) |
                                FLAG(_collision_test_back_facing_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit) | FLAG(_collision_test_ignore_breakable_surfaces_bit));
                        test_flags.object_flags = 0;
                        long ignore_object_index = effect->object_index;
                        if (ignore_object_index != -1)
                            ignore_object_index = effects_generate_root_object(ignore_object_index);
                        float new_radius;
                        collision_get_unobstructed_point(test_flags_value, &part_to_world.position, radius,
                            ignore_object_index, -1, &part_to_world.position, &new_radius);
                        unattached = true;
                    }

                    float scale = effects_scale_random_range_value(effect, 1.0f, part->a_scales, part->b_scales, 5);
                    bool generate = !(location->node_designator != 0xffff && (location->node_designator & 0x8000) && part->runtime_tag_reference_base_class_tag != 'beam');
                    if (effect->flags.test(_effect_does_not_spawn_objects_bit))
                    {
                        if (part->runtime_tag_reference_base_class_tag == 'obje' || part->runtime_tag_reference_base_class_tag == 'char')
                            generate = false;
                    }
                    if (generate)
                        event_generate_part(effect_index, event_datum_index, &((effect_datum *)effect)->conical_distribution_index, part, location_index,
                            unattached, &part_to_world, scale);

                    bool may_delete_location = part->runtime_tag_reference_base_class_tag == 'jpt!' || part->runtime_tag_reference_base_class_tag == 'obje' || part->runtime_tag_reference_base_class_tag == 'char';
                    if (may_delete_location && !datum_try_and_get((const s_data_array *)g_effect_location_data, location_index))
                        break;
                    location_index = effect_location_get_next_valid_index(effect, location->next_instance_location_index, part->camera_mode);
                }

                switch (part->runtime_tag_reference_base_class_tag)
                {
                case 'cntl': effects_finish_contrail_system(effect_index, event_datum_index, part); break;
                case 'ltvl': effects_finish_light_volume_system(effect_index, event_datum_index, part); break;
                case 'beam': effects_finish_beam_system(effect_index, event_datum_index, part); break;
                }
            }
        }
    }
}

// @address 0x24afb8 ?event_generate_part@@YAXJJPAEPBUeffect_part_definition@@J_NPBUreal_matrix4x3@@M@Z
void event_generate_part(long effect_index, long event_datum_index, unsigned char *conical_distribution_index, const effect_part_definition *part_definition,
    long location_datum_index, bool force_unattached, const real_matrix4x3 *part_to_world, float scale)
{
    const effect_datum *effect = datum_get<effect_datum>(::effect_data, effect_index);
    const effect_location_datum *location = effects_location_get(location_datum_index);
    switch (part_definition->runtime_tag_reference_base_class_tag)
    {
    case 'rwrd':
        {
            real_point3d point = part_to_world->position;
            point.z -= 0.025f;
            s_water_physics_test_sphere_result result;
            if (water_physics_test_sphere(true, &point, k_effects_water_test_radius, &result))
            {
                real_point3d surface_point;
                point_from_line3d(&point, global_up3d, result.surface_distance, &surface_point);
                if (active_user_close_to_point_not_deterministic(&surface_point, k_effects_water_event_distance, _dont_adjust_for_fov_scale))
                    c_water_renderer::game_interation_event_add(part_definition->reference.index, &surface_point, global_zero_vector3d, &result.water_velocity);
            }
        }
        break;
    case 'jpt!':
        {
            s_damage_data damage;
            damage_data_new(&damage, part_definition->reference.index);
            damage.damage_owner = effect->damage_owner;
            damage.damage_reporting_info = effect->damage_reporting_info;
            damage.scales[0] = scale;
            damage.location = effect->location;
            damage.epicenter = part_to_world->position;
            damage.origin = part_to_world->position;
            damage.direction = part_to_world->forward;
            damage.area_of_effect_forward = part_to_world->forward;
            if (global_batchifier_pointer && effects_part_test_flag(part_definition, _effect_part_definition_batched_aoe_damage_bit))
                global_batchifier_pointer->add_damage_instance(&damage);
            else
                area_of_effect_cause_damage(&damage, -1, -1);
        }
        break;
    case 'obje':
        {
            object_placement_data placement;
            object_placement_data_new(&placement, part_definition->reference.index, effect->object_index, &effect->damage_owner);
            if (simulation_query_object_placement(&placement))
            {
                const effect_definition *definition = TAG_GET('effe', const effect_definition, effect->definition_index);
                bool distributed = false;
                if (effects_part_test_flag(part_definition, _effect_part_definition_inherit_parent_variant_bit))
                {
                    long object_index = effect->object_index;
                    if (object_try_and_get_and_verify_type(object_index, _object_mask_all))
                    {
                        const object_datum *object = object_get(object_index);
                        signed char variant_index = object->variant_index;
                        if (variant_index != -1)
                        {
                            const _object_definition *object_definition =
                                TAG_GET('obje', const _object_definition, object->definition_index);
                            if (object_definition->model.index != -1)
                            {
                                const s_model_definition *model =
                                    TAG_GET('hlmt', const s_model_definition, object_definition->model.index);
                                if (variant_index >= 0 && variant_index < model->variants.count)
                                    placement.variant_name = ((const s_model_variant *)model->variants.address)[variant_index].name;
                            }
                        }
                    }
                }
                placement.position = part_to_world->position;
                placement.forward = part_to_world->forward;
                placement.up = part_to_world->up;
                if (definition->conical_distribution.count)
                {
                    const s_effect_conical_distribution_definition *distribution = (const s_effect_conical_distribution_definition *)definition->conical_distribution.address;
                    if (distribution->pitch_count && distribution->yaw_count)
                    {
                        long count = distribution->yaw_count * distribution->pitch_count;
                        long index = *conical_distribution_index % count;
                        long angular_index = index % distribution->yaw_count;
                        long radial_index = index / distribution->yaw_count;
                        unsigned long *seed = tls_random_seed();
                        _distriubuite_vector_in_cone3d(seed, "effect conical distribution", "..\\effects\\effects.cpp", 6452,
                            &part_to_world->forward, radial_index, distribution->pitch_count, angular_index, distribution->yaw_count, 0.0f,
                            distribution->spread, distribution->distribution_exponent, &placement.translational_velocity);
                        scale_vector3d(&placement.translational_velocity,
                            _real_random_range(seed, part_definition->velocity_lower_bound, part_definition->velocity_upper_bound), &placement.translational_velocity);
                        *conical_distribution_index = effect->conical_distribution_index + 1;
                        distributed = true;
                    }
                }
                if (!distributed)
                {
                    real_vector3d base_direction = *vector3d_from_euler_angles2d(&base_direction, &part_definition->velocity_euler_angles);
                    real_vector3d direction;
                    matrix4x3_transform_vector(part_to_world, &base_direction, &base_direction);
                    effect_random_translational_velocity("effect-generate-part", true, effect, &base_direction, &direction,
                        &placement.translational_velocity, part_definition->velocity_lower_bound, part_definition->velocity_upper_bound, part_definition->velocity_cone_angle,
                        part_definition->a_scales, part_definition->b_scales);
                }
                placement.translational_velocity.i += effect->velocity.i;
                placement.translational_velocity.j += effect->velocity.j;
                placement.translational_velocity.k += effect->velocity.k;
                float angular_speed = effect_real_random_range("effect-generate-part", true, effect, part_definition->angular_velocity_lower_bound,
                    part_definition->angular_velocity_upper_bound, part_definition->a_scales, part_definition->b_scales, 3);
                if (angular_speed != 0.0f)
                {
                    effect_random_direction3d("effect-generate-part", true, effect, &placement.angular_velocity);
                    scale_vector3d(&placement.angular_velocity, angular_speed, &placement.angular_velocity);
                }
                else
                    placement.angular_velocity = *global_zero_vector3d;
                long object_index = object_new(&placement);
                if (object_index != -1)
                {
                    const s_object_header *header = object_header_get(object_index);
                    if (!((1 << header->type) & (1 << _object_type_crate)) || ((const crate_datum *)header->datum)->self_destruction_timer == -1)
                        object_set_garbage(object_index, true, 0);
                    simulation_action_object_create(object_index);
                }
            }
        }
        break;
    case 'snd!':
        if (!effect->flags.test(_effect_do_not_make_sounds_bit))
        {
            if (effect->object_index != -1 && !force_unattached)
                object_impulse_sound_new(effect->object_index, part_definition->reference.index, effects_real_node_index((short)location->node_designator),
                    &location->matrix.position, &location->matrix.forward, scale);
            else
            {
                struct { s_sound_location sound; s_location location; } spatial;
                spatial.sound.position = part_to_world->position;
                sound_location_set_forward(&spatial.sound, &part_to_world->forward);
                spatial.location = effect->location;
                spatial.sound.translational_velocity = *global_zero_vector3d;
                unattached_impulse_sound_new(part_definition->reference.index, &spatial.sound, scale);
            }
        }
        break;
    case 'ligh':
        if (!datum_get<event_datum>(g_event_data, event_datum_index)->flags.test(_event_running_already))
        {
            if (effect->object_index != -1 && !force_unattached)
            {
                real_matrix4x3 part_to_node;
                effect_get_part_to_node(part_definition, &location->matrix, &part_to_node);
                light_new_unattached(part_definition->reference.index, effect->object_index, effects_real_node_index((short)location->node_designator),
                    &part_to_node.position, &part_to_node.forward, &part_to_node.up, scale);
            }
            else
                light_new_unattached(part_definition->reference.index, -1, -1, &part_to_world->position, &part_to_world->forward, &part_to_world->up, scale);
        }
        break;
    case 'decs':
        if (!effect->flags.test(_effect_skip_decals_bit) || effects_part_test_flag(part_definition, _effect_part_definition_never_attached_bit))
            event_request_decal_system(effect_index, event_datum_index, part_definition, part_to_world);
        break;
    case 'char':
        if (part_definition->reference.index != -1)
        {
            short node_index = (short)location->node_designator;
            if (!(node_index != -1 && (location->node_designator & 0x8000)))
            {
                const event_datum *event = datum_get<event_datum>(g_event_data, event_datum_index);
                ai_handle_effect_creation(part_definition->reference.index,
                    (short)(long)((float)game_time_globals->tick_rate * event->duration + 0.5f), effect->object_index,
                    effects_real_node_index(node_index), part_definition->velocity_lower_bound, part_definition->velocity_upper_bound, &location->matrix);
            }
        }
        break;
    case 'cntl':
        event_request_contrail_system_location(effect_index, event_datum_index, part_definition, part_to_world, false);
        break;
    case 'ltvl':
        event_request_light_volume_system_location(effect_index, event_datum_index, part_definition, part_to_world, false);
        break;
    case 'beam':
        event_request_beam_system_location(effect_index, event_datum_index, part_definition, part_to_world, location->node_designator != 0xffff && (location->node_designator & 0x8000));
        break;
    case 'lens':
        break;
    case 'sefc':
        if (!datum_get<event_datum>(g_event_data, event_datum_index)->flags.test(_event_running_already))
        {
            if (effect->object_index != -1 && !force_unattached)
            {
                real_matrix4x3 part_to_node;
                effect_get_part_to_node(part_definition, &location->matrix, &part_to_node);
                screen_effect_new(part_definition->reference.index, effect->object_index,
                    effects_real_node_index((short)location->node_designator), &part_to_node.position);
            }
            else
            {
                long definition_index = part_definition->reference.index;
                long index = datum_new(g_screen_effect_data);
                if (index != -1)
                {
                    s_screen_effect_datum *screen_effect = datum_get<s_screen_effect_datum>(g_screen_effect_data, index);
                    screen_effect->definition_index = definition_index;
                    screen_effect->position_type = 0;
                    screen_effect->world_position = part_to_world->position;
                    screen_effect->time_accumulator = 0.0f;
                }
            }
        }
        break;
    default:
        if (!g_effect_scenery_limit_reached)
            g_effect_scenery_limit_reached = true;
        break;
    }
}

t_effect_data_allocator g_effect_data_allocator;
t_event_data_allocator g_event_data_allocator;
t_effect_location_data_allocator g_effect_location_data_allocator;
t_effect_lightprobe_slot_data_allocator g_effect_lightprobe_slot_data_allocator;
t_effect_lightprobe_allocator g_effect_lightprobe_data_allocator;
t_effect_counts_allocator g_effect_counts_allocator;
t_effect_message_queue_allocator g_effect_message_queue_allocator;


// @address 0x3efbc ??_7?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@6B@
// @address 0x7a31a0 ?g_effect_lightprobe_data_allocator@@3V?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_effect_lightprobe_data_allocator@@YAXPAX@Z@@A
