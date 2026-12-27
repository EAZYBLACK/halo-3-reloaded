#include "multithreading/registered_thread_types.h"
#include "game/campaign_bots_hooks.h"
// blamlibxbox/main_render.obj: from the records 0x13fb68 0x140640 0x140778 0x140890 0x140970 0x140a90 0x140b98 0x140d68 0x140de8 0x141130 0x141190 0x1413c0 0x141438 0x142420 0x142468 0x142500 0x142558 0x150da0 0x150eb8 0x20d0e0 0x20d230 0x20d3d8 0x20d630 0x20d7c0 0x20dd28 0x20ddf8 0x20de30 0x20dec0 0x20ded8 0x20def0 0x20df08 0x20df20 0x20df38 0x20df50 0x20dfd0 0x20e000 0x20e018 0x21f100 0x21f290 0x21fdb0 0x2413a0 0x449500 0x450c40 0x450f48 0x451168 0x454470 0x4547b8
#include "render/object_render_message_queue_tls.h"
// @address 0x10a0 k_font_cache_vtable
// @address 0x808d30 g_player_window_constants
// @address 0x1202074 g_decal_message_queue
#define XVIDEO_MODE main_render_sdk_video_mode
#include "bink/bink_playback_types.h"
#undef XVIDEO_MODE
#include "multithreading/threads.h"
#include "main/main_render_types.h"
#include "cache/tag_resource_collector.h"
#include "main/main_render_prediction_types.h"
#include "structures/preplaced_decal_types.h"
#include "render/water_interaction_tls.h"
#include "math/real_math_constants.h"
#include "objects/object_name_list.h"
// @compiler xdk6130
#include "main/main_render_externs.h"
#include "text/font_id_types.h"
#include "cutscene/cinematic_globals_types.h"
#include "cache/cache_file_progress_types.h"
#include "memory/tls_data_arrays.h"
// @address 0xe70 ??_7c_ui_view@@6B@
// @address 0x11526d0 c_screen_postprocess::x_settings_internal
// @flags /TP /O2 /Oc
#include "cutscene/cinematic_new_globals_types.h"
#include "objects/object_reference_types.h"
#include <math.h>
#include "game/game_globals_storage.h"
#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "tag_files/tag_types.h"
#include "game/game_types.h"
#include "game/game_globals.h"
#include <ppcintrinsics.h>
#include <string.h>
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "simulation/simulation.h"
#include "camera/observer.h"
#include "effects/effects.h"
#include "interface/closed_caption.h"
#include "interface/interface.h"
#include "main/main.h"
#include "main/main_render.h"
#include "main/main_render_globals.h"
#include "game/game_time.h"
#include "rasterizer/xenon/command_buffer_cache.h"
#include "rasterizer/rasterizer_globals.h"
#include "main/main_time.h"
#include "scenario/scenario_pvs_types.h"
#include "multithreading/synchronized_value.h"
#include "rasterizer/rasterizer_main.h"
#include "cseries/global_real_argb_colors.h"
#include "render/render_water.h"
#include "render/render_water_globals.h"
#include "scenario/scenario_lightmap_definitions.h"
#include "text/draw_string.h"
#include "units/vehicle_type_component.h"
#include "bink/bink_playback.h"
#include "models/render_model_definitions.h"
#include "camera/director.h"
#include "cutscene/cinematics.h"
#include "scenario/scenario_tag.h"
#include "objects/cluster_reference.h"
#include "geometry/render_geometry_types.h"
#include "effects/decals.h"
#include "gpu_particle/particle_block.h"
#include "interface/user_interface.h"
#include "render/render.h"
#include "cache/predicted_resources.h"
#include "render/render_lens_flares.h"
#include "render/screen_postprocess_xenon.h"
#include "render/screen_postprocess.h"
#include "render/views/render_player_view.h"
#include "render/views/render_view.h"
#include "render/views/patchy_fog.h"
#include "scenario/scenario_geometry.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header_access.h"
#include "scenario/scenario_pvs.h"
#include "memory/data_types.h"
#include "memory/lruv_cache_types.h"
#include "interface/controller_types.h"
#include "memory/lruv_block_types.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "render/render_text_style_types.h"
#include "cache/cache_files.h"
#include "input/input_abstraction.h"
#include "networking/logic/network_session_interface.h"
#include "game/player_mapping_types.h"
#include "input/input_abstraction_types.h"
#include "visibility/visibility_collection.h"
#include "camera/observer_globals_types.h"
#include "main/main_time_types.h"
#include "main/game_tick_time_samples.h"
#include "structures/structure_bsp_tag.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "cache/tag_resource_cache_internal_handle.h"
#include "objects/object_datum.h"
#include "scenario/scenario_lightmap_types.h"
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "effects/effect_pending_pool.h"
#include "rasterizer/rasterizer_performance_throttles.h"
#include "rasterizer/rasterizer.h"
#include "game/game_time_types.h"
#include "game/player_mapping_inline.h"
#include "camera/director_globals_types.h"
#include "rasterizer/rasterizer_global_definitions.h"
#include "game/players_globals.h"
#include "cache/render_model_region_types.h"
#include "tag_files/tag_resource_cache_controller_demand_collector.h"
class c_simple_tag_resource_predictor : public c_tag_resource_collector
{
public:
    enum { k_group_flags_size = 0 };
    inline c_simple_tag_resource_predictor(bool print_this_frame, long priority, c_tag_resource_demand_collector *demand_collector)
    {
        m_predicting_molecule = false;
        m_priority = priority;
        m_grouping_count = 0;
        m_print_this_frame = print_this_frame;
        m_unique_grouping_count = 0;
        m_demand_collector = demand_collector;
        m_visited_molecules.clear();
        // There are no group flags, so the
        // clear is zero-sized. It emits no code but still counts in c2's symbol numbering.
        memset(&m_visited_molecules, 0, k_group_flags_size);
    }
    __forceinline ~c_simple_tag_resource_predictor() {}
    virtual long find_or_add_resource_molecule(long a, long b, long c);
    virtual bool predict_molecule(long prediction_molecule);
    virtual void begin_prediction_molecule(long prediction_molecule);
    virtual void end_prediction_molecule();
    virtual void add_resource(const s_tag_resource *resource);
    virtual void add_tag(long tag_index);

private:
    c_static_flags_no_init<65536> m_visited_molecules;
    bool m_print_this_frame;
    bool m_predicting_molecule;
    long m_priority;
    long m_grouping_count;
    long m_unique_grouping_count;
    c_tag_resource_demand_collector *m_demand_collector;
};
// The seam query initializes the stack; do not clear it before the query.
#include "structures/structure_seam_cluster_stack.h"
// Walks through a cluster and everything joined to it by a seam.
class c_seam_cluster_iterator
{
public:
    c_seam_cluster_iterator(long scenario_index, const s_cluster_reference &cluster_reference);
    __forceinline bool next()
    {
        m_current_seam_cluster_index++;
        bool result = m_current_seam_cluster_index < m_cluster_references.m_count;
        return result;
    }
    __forceinline s_cluster_reference get_cluster_reference() const
    {
        return m_cluster_references.m_elements[m_current_seam_cluster_index];
    }

    s_cluster_stack m_cluster_references;
    long m_current_seam_cluster_index;
};
#include "structures/structure_seams.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "bitmaps/bitmap_data.h"
#include "bitmaps/bitmap_hardware_resource.h"
#include "game/director_perspective_types.h"
extern "C" {
#include "multithreading/interlocked_slist.h"
#include "multithreading/interlocked_slist_push.h"
// @address 0x8e6090 g_effect_render_message_count
// @address 0xa53820 g_effect_reverse_event_queue
}
#include "effects/decal_message_types.h"
#include "effects/effect_message.h"
#include "objects/object_render_thread_message.h"
#include "multithreading/message_queue.h"
#include "effects/decal_system_types.h"
#include "rasterizer/xenon/command_buffer_cache_types.h"
// Hands every collector callback straight to the demand collector.
class c_potential_resource_collector : public c_tag_resource_collector
{
public:
    __forceinline c_potential_resource_collector(c_tag_resource_demand_collector *demand_collector) : m_demand_collector(demand_collector) {}
    virtual long find_or_add_resource_molecule(long a, long b, long c);
    virtual bool predict_molecule(long prediction_molecule);
    virtual void begin_prediction_molecule(long prediction_molecule);
    virtual void end_prediction_molecule();
    virtual void add_resource(const s_tag_resource *resource);
    virtual void add_tag(long tag_index);

private:
    c_tag_resource_demand_collector *m_demand_collector;
};
#include "camera/cinematic_scene_types.h"
#include "main/main_render_loading_types.h"
#include "main/levels_map_datum_types.h"
#include "main/levels_globals.h"
#include "render/ui_view.h"
#include "render/views/simple_view_types.h"
struct mr_synchronized_long {
    volatile long m_value;
    __forceinline long peek() const
    {
        long value = m_value;
        __lwsync();
        return value;
    }
};
template<long k_bit_count> class mr_synchronized_bitvector {
    mr_synchronized_long m_bits[(k_bit_count + 31) / 32];
public:
    bool test_bit(long index) const
    {
        long word = m_bits[index >> 5].peek();
        const long &bit = 1 << (index & 31);
        return (word & bit) != 0;
    }
};
template<class t_message, long k_count> struct mr_message_queue {
    mr_synchronized_long m_count;
    mr_synchronized_bitvector<k_count> m_valid;
    t_message m_messages[k_count];
};
struct s_font_header;
#include "text/font_cache_lock.h"
#include "text/font_cache_types.h"

#include "text/draw_string_types.h"
#include "text/rasterizer_draw_string_types.h"
#include "rasterizer/d3d_device.h"
struct s_cinematics_scene;
#include "main/main_render_resources.h"
#include "interface/first_person_weapon_runtime_types.h"
#include "interface/first_person_weapon_tls.h"
struct s_first_person_render_info {
    long player_character_type;
    long weapon_render_models[2];
};
#include "scenario/cluster_reference_helpers.h"
#include "rasterizer/rasterizer_timing_types.h"
#include "tag_files/tag_resource_control_datum.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/tag_resource_cache_address_cache.h"
#include "render/views/player_view_types.h"
#include "render/views/world_view_types.h"
#include "effects/beam_gpu.h"
#include "gpu_particle/particle_emitter_gpu.h"
#include "gpu_particle/contrail_gpu_types.h"
#include "effects/light_volume_gpu_types.h"
#include "render/water_renderer.h"
#include "render/render_player_view_globals.h"
class c_camera_fx_values;
// @address 0x74cd36 g_enable_better_cpu_gpu_sync_hs_setting
bool g_enable_better_cpu_gpu_sync_hs_setting = true;
// @address 0x74cd37 g_enable_better_cpu_gpu_sync
bool g_enable_better_cpu_gpu_sync = true;
// @address 0x74f783 enable_first_person_prediction
bool enable_first_person_prediction = true;
// @address 0x74f7e2 enable_structure_prediction
bool enable_structure_prediction = true;
// @address 0x74f7e3 enable_entire_pvs_prediction
bool enable_entire_pvs_prediction = true;
// @address 0x74fafa enable_cluster_objects_prediction
bool enable_cluster_objects_prediction = true;
// @address 0x74fafb g_cinematic_prediction_enable
bool g_cinematic_prediction_enable = true;
// @address 0x7e67fc g_main_pregame_frame_scales
float g_main_pregame_frame_scales[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
// @address 0x858434 c_cpu_gpu_synchronizer::m_fence
unsigned long c_cpu_gpu_synchronizer::m_fence;
// @address 0x855b30 g_main_render_loading_globals
s_main_render_loading_globals g_main_render_loading_globals;
// @address 0x8e676d c_cpu_gpu_synchronizer::m_fence_is_valid
bool c_cpu_gpu_synchronizer::m_fence_is_valid;
// @address 0x8e676e clear_command_buffer_cache
signed char clear_command_buffer_cache;
// @tu0-address 0x8c4713 c_performance_throttles::m_ignore_predefined_performance_throttles
signed char c_performance_throttles::m_ignore_predefined_performance_throttles;
// @address 0x11bcba0 ?frames_of_consecutive_delay@@3JA
long frames_of_consecutive_delay;
// @address 0x360e0 k_main_pregame_frame_colors
// @tu0-rdata 0x82035ae0..0x82035c24
const pregame_frame_definition k_main_pregame_frame_colors[] = {
    { { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.2f, 0.0f }, { 0.55f, 0.45f, 0.65f }, { 0.08f, 0.05f, 0.012f } },
    { { 0.047058824f, 0.06666667f, 0.1254902f }, { 1.0f, 1.0f, 1.0f }, { 0.015686275f, 0.023529412f, 0.039215688f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.55f, 0.45f, 0.65f }, { 0.08f, 0.05f, 0.012f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.55f, 0.45f, 0.65f }, { 0.08f, 0.05f, 0.012f } },
    { { 0.29f, 0.06f, 0.36f }, { 0.55f, 0.45f, 0.65f }, { 0.08f, 0.05f, 0.012f } },
    { { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.047058824f, 0.06666667f, 0.1254902f }, { 1.0f, 1.0f, 1.0f }, { 0.015686275f, 0.023529412f, 0.039215688f } },
};
// @rdata-end
namespace {
__forceinline bool main_render_game_paused()
{
    bool paused = false;
    if (cinematic_globals)
        paused = cinematic_globals->cinematic_in_progress;
    return paused;
}
}
// @address 0x1507e8 ??0c_player_render_camera_iterator@@QAA@XZ
c_player_render_camera_iterator::c_player_render_camera_iterator()
{
    m_next_window_index = 0;
    m_current_user_index = -1;
    m_current_observer_result = 0;
    if (main_render_game_paused() || tls_players_globals()->reading_terminal) {
        m_window_count = 1;
    } else {
#if !defined(_XBOX) || defined(__clang__)
        // PC: Campaign bots are local players with no view (game/campaign_bots_hooks.h).
        m_window_count = PIN(campaign_bot_view_count(tls_player_mapping_globals()->active_output_user_count), 1, 4);
#else
        m_window_count = PIN(tls_player_mapping_globals()->active_output_user_count, 1, 4);
#endif
    }
    if (m_window_count > 1) {
        if (rasterizer_get_is_widescreen()->fIsWideScreen)
            m_window_arrangement = _render_player_window_arrangement_multiple_horizontal;
        else
            m_window_arrangement = _render_player_window_arrangement_multiple_vertical;
    } else {
        m_window_arrangement = _render_player_window_arrangement_single;
    }
}
// @address 0x1509e0 predicted_resources_add_resources_from_first_person_render_model
extern "C" void predicted_resources_add_resources_from_first_person_render_model(c_tag_resource_collector *resource_collector, long render_model_index)
{
    if (render_model_index == -1)
        return;
    long handle = resource_collector->find_or_add_resource_molecule(render_model_index, 0, 0);
    if (resource_collector->predict_molecule(handle))
        return;
    resource_collector->begin_prediction_molecule(handle);
    signed char slots[16];
    slots[0] = 0;
    memset(&slots[1], 0, sizeof(slots) - sizeof(slots[0]));
    render_model_definition *definition = (render_model_definition *)tag_get('mode', render_model_index);
    for (long index = 0; index < definition->regions.count; index++) {
        signed char slot = slots[index];
        if (slot != -1)
            predicted_resources_add_resources_from_render_geometry_parts(resource_collector, &definition->render_geometry,
                &definition->materials,
                ((const render_model_permutation *)((const render_model_region *)definition->regions.address)[index].permutations.address)[slot].mesh_start_index);
    }
    resource_collector->end_prediction_molecule();
}
// @address 0x150b00 ?find_or_add_resource_molecule@c_simple_tag_resource_predictor@@UAAJJJJ@Z
long c_simple_tag_resource_predictor::find_or_add_resource_molecule(long a, long b, long c)
{
    return m_demand_collector->find_or_add_resource_molecule(a, b, c);
}
// @address 0x150c08 ?predict_molecule@c_simple_tag_resource_predictor@@UAA_NJ@Z
bool c_simple_tag_resource_predictor::predict_molecule(long prediction_molecule)
{
    unsigned char result = true;

    if (prediction_molecule != -1)
    {
        unsigned short i = (unsigned short)prediction_molecule;
        result = m_visited_molecules.test(i);
        if (!result)
        {
            result = m_demand_collector->predict_molecule(prediction_molecule);
            if (result)
                m_visited_molecules.set(i, true);
        }
    }

    return result;
}
// @address 0x150dd8 predicted_resources_add_resources_from_player_configuration_type
extern "C" void predicted_resources_add_resources_from_player_configuration_type(c_tag_resource_collector *resource_collector, long game_globals_index, long player_configuration_type)
{
    if (game_globals_index != -1) {
        const s_game_globals *definition = (const s_game_globals *)tag_get('matg', game_globals_index);
        if (player_configuration_type >= 0 && player_configuration_type < definition->player_representation.count()) {
            const s_game_globals_player_representation *element = &definition->player_representation[player_configuration_type];
            predicted_resources_add_resources_from_first_person_render_model(resource_collector, element->first_person_body.index);
            predicted_resources_add_resources_from_first_person_render_model(resource_collector, element->first_person_hands.index);
        }
    }
}
// @address 0x1511a0 ??0c_seam_cluster_iterator@@QAA@JABUs_cluster_reference@@@Z
c_seam_cluster_iterator::c_seam_cluster_iterator(long scenario_index, const s_cluster_reference &cluster_reference)
    : m_cluster_references(s_cluster_stack::_uninitialized)
{
    m_current_seam_cluster_index = -1;
    m_cluster_references.m_count = 0;
    if (!structure_seams_connected_cluster_references_get(scenario_index, cluster_reference, true, &m_cluster_references))
        m_cluster_references.m_count = 0;
}
// @address 0x151430 predicted_resources_add_resources_from_bitmap
extern "C" void predicted_resources_add_resources_from_bitmap(c_tag_resource_collector *resource_collector, unsigned long bitmap_tag_index)
{
    if (bitmap_tag_index == 0xffffffff)
        return;
    const bitmap_group *definition = (const bitmap_group *)tag_get('bitm', bitmap_tag_index);
    if ((definition->flags & FLAG(bitmap_group::_using_interop_resource_bit)) == 0)
        return;
    for (long section_index = 0; section_index < definition->bitmaps.count; section_index++)
        predicted_resources_add_resources_from_specific_bitmap(resource_collector, bitmap_tag_index, section_index);
}
// @address 0x1514a8 predicted_resources_add_resources_from_specific_bitmap
extern "C" void predicted_resources_add_resources_from_specific_bitmap(c_tag_resource_collector *resource_collector, unsigned long bitmap_tag_index, long bitmap_data_index)
{
    if (bitmap_tag_index == 0xffffffff)
        return;
    const bitmap_group *definition = (const bitmap_group *)tag_get('bitm', bitmap_tag_index);
    if (bitmap_data_index < 0)
        return;
    if (bitmap_data_index >= definition->bitmaps.count)
        return;
    if ((definition->flags & FLAG(bitmap_group::_using_interop_resource_bit)) == 0)
        return;
    const bitmap_data *element = &((const bitmap_data *)definition->bitmaps.address)[bitmap_data_index];
    if ((element->more_flags & FLAG(_bitmap_use_interleaved_texture_bit)) != 0)
        resource_collector->add_resource((const s_tag_resource *)
            &((const s_bitmap_hardware_resource *)definition->interleaved_hardware_textures.address)[element->interleaved_interop_index]);
    else
        resource_collector->add_resource((const s_tag_resource *)&((const s_bitmap_hardware_resource *)definition->hardware_textures.address)[bitmap_data_index]);
}
bool c_player_render_camera_iterator::next()
{
    bool result = m_next_window_index < m_window_count;
    if (result) {
        ++m_next_window_index;
        ++m_current_user_index;
        for (; m_current_user_index < 4 && !players_user_is_active(m_current_user_index); ++m_current_user_index) {
        }
        if (m_current_user_index >= 4) {
            m_current_user_index = -1;
            result = false;
        }
        if (m_current_user_index != -1)
            m_current_observer_result = &observer_get_globals()->observers[m_current_user_index].result;
    }
    return result;
}
namespace {
__forceinline void reset_object_render_message_queue()
{
    g_object_message_queue->clear();
}
}
__forceinline void c_decal_system::reset_render_message_queue()
{
    g_decal_message_queue->clear();
}
void main_render_purge_pending_messages()
{
    reset_object_render_message_queue();
    reset_effect_render_message_queue(false);
    c_decal_system::reset_render_message_queue();
}
// @address 0x1524d8 ?reset_effect_render_message_queue@@YAX_N@Z
void reset_effect_render_message_queue(bool flush_pending)
{
    g_effect_render_message_count = 0;
    ((t_message_queue<s_effect_message, 512> *)g_effect_message_queue)->clear();
    if (flush_pending) {
        PSLIST_ENTRY entry = InterlockedFlushSList((PSLIST_HEADER)&g_effect_reverse_event_queue.pending);
        __lwsync();
        while (entry) {
            PSLIST_ENTRY next = entry->Next;
            __lwsync();
            InterlockedPushEntrySList(&g_effect_reverse_event_queue.free_list, entry);
            entry = next;
        }
    }
}
// @address 0x152570 ?main_render_update_last_milliseconds@@YAXXZ
void main_render_update_last_milliseconds()
{
    __int64 milliseconds = GetTickCount();
    milliseconds |= g_main_time_globals->last_milliseconds & 0xffffffff00000000ui64;
    if (milliseconds < g_main_time_globals->last_milliseconds)
        milliseconds += 1i64 << 32;
    g_main_time_globals->last_publish_end_timestamp = milliseconds;
}
// @address 0x1152710 g_command_buffer_cache

// @address 0x160e10 ?begin_frame@c_command_buffer_cache@@QAAXXZ
void c_command_buffer_cache::begin_frame()
{
    if (c_rasterizer::g_tiling_configuration != g_command_buffer_cache.m_tiling_configuration) {
        g_command_buffer_cache.m_tiling_configuration = c_rasterizer::g_tiling_configuration;
        g_command_buffer_cache.reset();
    }
    bool alternate_entry_point = false;
    if (!main_render_game_paused() && !tls_players_globals()->reading_terminal) {
        alternate_entry_point = ((c_performance_throttles::get_current_performance_throttles()->throttle_flags >> s_performance_throttles::_object_disable_prt_bit) & 1) != 0;
    }
    if (alternate_entry_point != g_command_buffer_cache.alternate_entry_point) {
        g_command_buffer_cache.alternate_entry_point = alternate_entry_point;
        g_command_buffer_cache.reset();
    }
    if (clear_command_buffer_cache != 0) {
        g_command_buffer_cache.reset();
        clear_command_buffer_cache = 0;
    }
    g_command_buffer_cache.submit_count = 0;
    g_command_buffer_cache.collision_count = 0;
}
// @address 0x757548 c_performance_throttles::m_default_throttles
static __forceinline void performance_throttles_select_from_tag(long tuning_tag, long player_count, const s_performance_throttles **tuning)
{
    const s_tag_block *player_tunings = (const s_tag_block *)tag_get('perf', tuning_tag);
    if (player_count <= player_tunings->count)
        *tuning = &((const s_performance_throttles *)player_tunings->address)[player_count - 1];
}
#if !defined(_XBOX) || defined(__clang__)
extern "C" int __cdecl port_config_splitscreen_full_quality(void);
#endif
// @address 0x160f28 c_performance_throttles::update_current_performance_throttles
void c_performance_throttles::update_current_performance_throttles()
{
    long player_count;
    if (!main_render_game_paused() && !tls_players_globals()->reading_terminal) {
        player_count = tls_player_mapping_globals()->active_output_user_count;
        if ((short)player_count > 1)
            player_count = MAX(MIN(player_count, 4), 1);
        else
            player_count = 1;
#if !defined(_XBOX) || defined(__clang__)
        player_count = campaign_bot_view_count(player_count);
        if (port_config_splitscreen_full_quality() != 0)
            player_count = 1;
#endif
    } else {
        player_count = 1;
    }
    const s_performance_throttles *tuning = &c_performance_throttles::m_default_throttles[player_count - 1];
    if (!c_performance_throttles::m_ignore_predefined_performance_throttles) {
        long tuning_tag = global_scenario->performance_throttles.index;
        if (tuning_tag != -1) {
            performance_throttles_select_from_tag(tuning_tag, player_count, &tuning);
        } else {
            long rasterizer_globals_tag = global_game_globals->rasterizer_globals_ref.index;
            const c_rasterizer_globals *rasterizer_globals = rasterizer_globals_tag != -1
                ? (const c_rasterizer_globals *)tag_get('rasg', rasterizer_globals_tag)
                : NULL;
            long default_tuning_tag = rasterizer_globals->m_default_performance_throttles.index;
            if (default_tuning_tag != -1)
                performance_throttles_select_from_tag(default_tuning_tag, player_count, &tuning);
        }
    }
    memcpy(c_performance_throttles::get_current_performance_throttles(), tuning, sizeof(*tuning));
}
inline bool c_pvs_cluster_iterator::valid_cluster_reference() const
{
    return m_current_bsp_index < 16 && m_current_cluster_index < bit_vector_counts[m_current_bsp_index];
}
inline bool c_pvs_cluster_iterator::visible_cluster_reference() const
{
    return valid_cluster_reference() && bit_vector_counts[m_current_bsp_index] > 0 &&
        (bit_vectors[m_current_bsp_index][m_current_cluster_index >> 5] & (1 << (m_current_cluster_index & 31))) != 0;
}

__forceinline bool c_pvs_cluster_iterator::go_to_next_cluster()
{
    m_current_cluster_index++;
    while (m_current_bsp_index < 16 && !valid_cluster_reference()) {
        m_current_cluster_index = 0;
        m_current_bsp_index++;
    }
    return m_current_bsp_index < 16 && m_current_cluster_index < bit_vector_counts[m_current_bsp_index];
}

bool c_pvs_cluster_iterator::next()
{
    while (go_to_next_cluster() && !visible_cluster_reference()) {
    }
    bool result = visible_cluster_reference();
    return result;
}
// @address 0x21e700 ?find_or_add_resource_molecule@c_potential_resource_collector@@UAAJJJJ@Z
long c_potential_resource_collector::find_or_add_resource_molecule(long a, long b, long c)
{
    return m_demand_collector->find_or_add_resource_molecule(a, b, c);
}
// @address 0x21e718 ?predict_molecule@c_potential_resource_collector@@UAA_NJ@Z
bool c_potential_resource_collector::predict_molecule(long prediction_molecule)
{
    return m_demand_collector->predict_molecule(prediction_molecule);
}
// @address 0x21e730 ?begin_prediction_molecule@c_potential_resource_collector@@UAAXJ@Z
void c_potential_resource_collector::begin_prediction_molecule(long prediction_molecule)
{
    m_demand_collector->begin_resource_molecule(prediction_molecule);
}
// @address 0x21e748 ?end_prediction_molecule@c_potential_resource_collector@@UAAXXZ
void c_potential_resource_collector::end_prediction_molecule()
{
    m_demand_collector->end_resource_molecule();
}
// @address 0x21e760 ?add_resource@c_potential_resource_collector@@UAAXPBUs_tag_resource@@@Z
void c_potential_resource_collector::add_resource(const s_tag_resource *resource)
{
    m_demand_collector->demand_resource(resource);
}
// @address 0x21e778 ?add_tag@c_potential_resource_collector@@UAAXJ@Z
void c_potential_resource_collector::add_tag(long tag_index)
{
    m_demand_collector->demand_tag(tag_index);
}
// @address 0x21e790 ?begin_prediction_molecule@c_simple_tag_resource_predictor@@UAAXJ@Z
void c_simple_tag_resource_predictor::begin_prediction_molecule(long prediction_molecule)
{
    if (prediction_molecule != -1) {
        m_demand_collector->begin_resource_molecule(prediction_molecule);
        long i = datum_index_to_absolute_index(prediction_molecule);
        unsigned long *flags = m_visited_molecules.get_writeable_bits_direct();
        flags[i >> 5] |= 1 << (i & 31);
        m_predicting_molecule = true;
    }
}
// @address 0x21e810 ?end_prediction_molecule@c_simple_tag_resource_predictor@@UAAXXZ
void c_simple_tag_resource_predictor::end_prediction_molecule()
{
    if (m_predicting_molecule) {
        m_predicting_molecule = false;
        m_demand_collector->end_resource_molecule();
    }
}
// @address 0x21e840 ?add_resource@c_simple_tag_resource_predictor@@UAAXPBUs_tag_resource@@@Z
void c_simple_tag_resource_predictor::add_resource(const s_tag_resource *resource)
{
    m_demand_collector->demand_resource(resource);
}
// @address 0x21e858 ?add_tag@c_simple_tag_resource_predictor@@UAAXJ@Z
void c_simple_tag_resource_predictor::add_tag(long tag_index)
{
    m_demand_collector->demand_tag(tag_index);
}

static __forceinline void main_render_set_instance_bit(unsigned long *bits, long index)
{
    bits[index >> 5] |= 1 << (index & 31);
}
// @address 0x22fc48 predicted_resources_add_resources_from_cluster_decorators
extern "C" void predicted_resources_add_resources_from_cluster_decorators(c_tag_resource_collector *resource_collector, long scenario_definition_index, s_cluster_reference cluster_reference)
{
    const struct scenario *scenario = (const struct scenario *)tag_get('scnr', scenario_definition_index);
    unsigned long instance_mask[2];
    memset(instance_mask, 0, sizeof(instance_mask));
    const struct structure_bsp *bsp = (const struct structure_bsp *)tag_get('sbsp',
        ((const scenario_structure_bsp_reference *)scenario->structure_bsp_references.address)[cluster_reference.bsp_index].structure_bsp.index);
    const structure_cluster *cluster = &((const structure_cluster *)bsp->clusters.address)[cluster_reference.cluster_index];
    for (long instance_index = 0; instance_index < cluster->decorator_blocks.count; instance_index++) {
        if (((const s_tag_reference *)bsp->decorator_set_references.address)
            [((const s_decorator_group *)cluster->decorator_blocks.address)[instance_index].decorator_set_index].index != -1)
            main_render_set_instance_bit(instance_mask,
                ((const s_decorator_group *)cluster->decorator_blocks.address)[instance_index].decorator_set_index);
    }
    for (long definition_index = 0; definition_index < 48; definition_index++) {
        if (instance_mask[definition_index >> 5] & (1 << (definition_index & 31))) {
            const s_decorator_set *decorator_set = (const s_decorator_set *)tag_get('dctr',
                ((const s_tag_reference *)bsp->decorator_set_references.address)[definition_index].index);
            predicted_resources_add_resources_from_bitmap(resource_collector, decorator_set->texture.index);
        }
    }
    const scenario_structure_bsp_reference *reference
        = &((const scenario_structure_bsp_reference *)scenario->structure_bsp_references.address)[cluster_reference.bsp_index];
    if (reference->cubemap_bitmap_group_reference.index != -1) {
        for (long section_index = 0; section_index < cluster->cubemaps.count; section_index++)
            predicted_resources_add_resources_from_specific_bitmap(resource_collector, reference->cubemap_bitmap_group_reference.index,
                ((const s_structure_cluster_cubemap_info *)cluster->cubemaps.address)[section_index].cubemap_bitmap_index);
    }
}

// @address 0x2308f8 predicted_resources_add_attachment_resources_from_object_definition
extern "C" void predicted_resources_add_attachment_resources_from_object_definition(c_tag_resource_collector *resource_collector, long object_definition_index)
{
    long handle = resource_collector->find_or_add_resource_molecule(object_definition_index, 17, 0);
    if (!resource_collector->predict_molecule(handle)) {
        resource_collector->begin_prediction_molecule(handle);
        resource_collector->add_tag(object_definition_index);
        resource_collector->end_prediction_molecule();
    }
}
// @address 0x22fdd8 predicted_resources_add_resources_from_cluster_decals
extern "C" void predicted_resources_add_resources_from_cluster_decals(c_tag_resource_collector *resource_collector, long scenario_definition_index, s_cluster_reference cluster_reference)
{
    const struct scenario *scenario = (const struct scenario *)tag_get('scnr', scenario_definition_index);
    const scenario_structure_bsp_reference *reference
        = &((const scenario_structure_bsp_reference *)scenario->structure_bsp_references.address)[cluster_reference.bsp_index];
    unsigned long palette_flags[6];
    memset(palette_flags, 0, 4 * sizeof(palette_flags[0]));
    const struct structure_bsp *bsp = (const struct structure_bsp *)tag_get('sbsp', reference->structure_bsp.index);
    const structure_cluster *cluster = &((const structure_cluster *)bsp->clusters.address)[cluster_reference.cluster_index];
    unsigned long decal_count = (unsigned short)cluster->runtime_decal_count;
    if ((long)decal_count > 0) {
        const scenario_decal *decal = (const scenario_decal *)bsp->runtime_decals.address + cluster->first_runtime_decal_index;
        do {
            decal_count--;
            short palette_index = decal->palette_index;
            ++decal;
            palette_flags[palette_index >> 5] |= 1 << (palette_index & 31);
        } while (decal_count != 0);
    }
    for (long palette_index = 0; palette_index < scenario->decal_palette.count; palette_index++) {
        long decal_tag = ((const s_tag_reference *)scenario->decal_palette.address)[palette_index].index;
        if (decal_tag != -1)
            resource_collector->add_tag(decal_tag);
    }
}
namespace {
__forceinline const struct scenario *main_render_prediction_scenario_get(long scenario_index)
{
    return (const struct scenario *)tag_get('scnr', scenario_index);
}
__forceinline struct structure_bsp *main_render_prediction_bsp_get(long scenario_index, long bsp_index)
{
    long structure_bsp = ((const scenario_structure_bsp_reference *)main_render_prediction_scenario_get(scenario_index)->structure_bsp_references.address)
        [bsp_index].structure_bsp.index;
    return (struct structure_bsp *)tag_get('sbsp', structure_bsp);
}
}
// @address 0x151200 ?predict_structure_cluster_resources@@YAXPAVc_tag_resource_collector@@JABUs_cluster_reference@@@Z
void predict_structure_cluster_resources(c_tag_resource_collector *resource_collector, long scenario_index, const s_cluster_reference &cluster_reference)
{
    const scenario_structure_bsp_reference *reference
        = (const scenario_structure_bsp_reference *)main_render_prediction_scenario_get(scenario_index)->structure_bsp_references.address +
        cluster_reference.bsp_index;
    long group = resource_collector->find_or_add_resource_molecule(reference->structure_bsp.index,
                         cluster_reference.cluster_index, 0);
    if (!resource_collector->predict_molecule(group)) {
        resource_collector->begin_prediction_molecule(group);
        {
            s_cluster_reference cluster = cluster_reference;
            struct structure_bsp *bsp = main_render_prediction_bsp_get(scenario_index, cluster.bsp_index);
            predicted_resources_add_resources_from_render_geometry_parts(resource_collector,
                ::scenario_structure_bsp_get_render_geometry(scenario_index, cluster.bsp_index), &bsp->materials,
                (int)((const structure_cluster *)bsp->clusters.address)[cluster.cluster_index].mesh_index);
        }
        {
            s_cluster_reference cluster = cluster_reference;
            struct structure_bsp *bsp = main_render_prediction_bsp_get(scenario_index, cluster.bsp_index);
            predicted_resources_add_resources_from_render_geometry_instances(resource_collector,
                ::scenario_structure_bsp_get_render_geometry(scenario_index, cluster.bsp_index), &bsp->materials,
                (int)((const structure_cluster *)bsp->clusters.address)[cluster.cluster_index].mesh_index);
        }
        predicted_resources_add_resources_from_cluster_decals(resource_collector, scenario_index, cluster_reference);
        predicted_resources_add_resources_from_cluster_decorators(
            resource_collector, scenario_index, cluster_reference);
        resource_collector->end_prediction_molecule();
    }
}
// @address 0x251f50 cinematic_predict_shot
extern "C" void cinematic_predict_shot(s_cinematic_scene *scene, long shot_index, long ticks_left, void *demand_collector)
{
    c_tag_resource_collector *visitor = static_cast<c_tag_resource_collector *>(demand_collector);
    for (long index = 0; index < scene->objects.count; index++) {
        s_scene_object *entry = &((s_scene_object *)scene->objects.address)[index];
        if ((entry->shot_active_flags & (1 << shot_index)) == 0)
            continue;
        if ((entry->flags & FLAG(_scene_object_flags_comes_from_game)) == 0 && (entry->flags & FLAG(_scene_object_flags_not_created_dynamically)) == 0) {
            predicted_resources_add_all_resources_from_object_definition(visitor, entry->tag_type.index);
            continue;
        }
        short name_index = scenario_object_name_index_from_string(global_scenario, entry->name);
        long object_index;
        if (name_index >= 0 && name_index < 0x800)
            object_index = ((long *)g_object_name_list)[name_index];
        else
            object_index = -1;
        predicted_resources_add_resources_from_object_index(visitor, object_index);
    }
}
static __forceinline float main_render_loading_average(float total)
{
    return total * 0.011111111f;
}
// @address 0x467a58 main_render_smooth_loading_progress
extern "C" float main_render_smooth_loading_progress(float value)
{
    long index = g_main_render_loading_globals.history_index;
    float sum = 0.0f;
    long next_index = (index + 1) % 90;
    for (long n = 0; n < 90; n++) {
        float weight = (float)((index + 90 - n) % 90) * 0.022222223f;
        sum += weight * g_main_render_loading_globals.history[n];
    }
    float average = main_render_loading_average(sum);
    g_main_render_loading_globals.history[index] = value;
    g_main_render_loading_globals.history_index = next_index;
    return average;
}

static __forceinline float main_render_approach_loading_rate(float value, float target, float change)
{
    float result = value;
    if (result < target)
    {
        result += change;
        if (result <= target)
            return result;
        result = target;
    }
    else
    {
        result -= change;
        if (result > target)
            return result;
        result = target;
    }
    return result;
}
static __forceinline void main_render_clamp_loading_rate(float *stored, float &rate, float minimum, float maximum)
{
    if (MAX(rate, minimum) < maximum)
    {
        if (rate > minimum)
            return;
        rate = minimum;
    }
    else
        rate = maximum;
    *stored = rate;
}
static __forceinline void main_render_stamp_progress(float *timestamp, float position, float previous, float current, float elapsed)
{
    if (position > 0.5f)
    {
        position = (1.0f - position) * 2.0f;
        if (position < previous)
            return;
    }
    else
    {
        position *= 2.0f;
        if (position < previous)
            return;
    }
    if (position < current)
        *timestamp = elapsed;
}
// @address 0x467d60 rasterizer_loading_screen_set_completion_remainder
extern "C" void rasterizer_loading_screen_set_completion_remainder(float absolute_completion_remainder)
{
    unsigned long now = GetTickCount();
    float target_rate = 0.0f;
    float delta_elapsed = 0.0f;
    float elapsed = 0.0f;
    float previous_progress;
    float change = 0.0f;
    if (!g_main_render_loading_globals.started)
    {
        g_main_render_loading_globals.first_value = absolute_completion_remainder;
        g_main_render_loading_globals.start_time = now;
        previous_progress = 0.0f;
        g_main_render_loading_globals.rate = 0.025f;
        g_main_render_loading_globals.started = true;
    }
    else
    {
        previous_progress = g_main_render_loading_globals.smoothed_progress;
        elapsed = (float)(now - g_main_render_loading_globals.start_time) * 0.001f;
        delta_elapsed = elapsed - g_main_render_loading_globals.last_elapsed;
    }
    float threshold = 0.25f;
    bool update_rate = false;
    float completed = g_main_render_loading_globals.first_value - absolute_completion_remainder;
    g_main_render_loading_globals.last_value = absolute_completion_remainder;
    if (elapsed >= threshold)
    {
        float estimated_duration = g_main_render_loading_globals.first_value / (completed < 0.1f ? 0.1f : completed) * elapsed;
        if (estimated_duration < 0.0001f)
            target_rate = 1.0f;
        else
            target_rate = (float)(1.0 - previous_progress) / (estimated_duration - elapsed);
        update_rate = true;
    }
    float rate = g_main_render_loading_globals.rate;
    if (update_rate)
    {
        change = rate * 0.05f;
        rate = main_render_approach_loading_rate(rate, target_rate, change);
        g_main_render_loading_globals.rate = rate;
    }
    main_render_clamp_loading_rate(&g_main_render_loading_globals.rate, rate, 1.0f / 180.0f, 1.0f / 6.0f);
    g_main_render_loading_globals.smoothed_progress = rate * delta_elapsed + previous_progress;
    g_main_render_loading_globals.progress = main_render_smooth_loading_progress(g_main_render_loading_globals.smoothed_progress);
    float current_progress = g_main_render_loading_globals.smoothed_progress;
    for (long index = 0; index < 2048; ++index)
    {
        float position = (float)index * (1.0f / 2048.0f);
        main_render_stamp_progress(&g_main_render_loading_globals.clear_values[index], position,
            previous_progress, current_progress, elapsed);
    }
    g_main_render_loading_globals.last_elapsed = elapsed;
    g_main_render_loading_globals.delta_elapsed = delta_elapsed;
    g_main_render_loading_globals.last_time = now;
}
// @address 0x46b288 main_render_test_loading_buttons
extern "C" unsigned char main_render_test_loading_buttons(void)
{
    float first_button_amount;
    char buttons_held;
    buttons_held = 0;
    if (game_time_get_holiday() == _game_time_holiday_christmas) {
        first_button_amount = (&input_abstraction_globals.input_state[0].abstract_gamepad_buttons[_gamepad_binary_button_left_thumb])->down_amount();
        if (first_button_amount > 0.0f && (&input_abstraction_globals.input_state[0].abstract_gamepad_buttons[_gamepad_binary_button_right_thumb])->down_amount() > 0.0f)
            buttons_held = 1;
    }
    return buttons_held;
}


static __forceinline float main_render_curve_average(const real_point2d *curve, float first, float second)
{
    float a = rasterizer_main_evaluate_curve(curve, first);
    float b = rasterizer_main_evaluate_curve(curve, second);
    return (a + b) * 0.5f;
}
// @address 0x46b5d0 main_render_evaluate_loading_camera
extern "C" float main_render_evaluate_loading_camera(const s_main_render_camera_curves *curves, real_vector3d *position,
    real_vector3d *direction, float time, float projection_time, float *near_plane, float *far_plane)
{
    float before = 0.0f;
    time = PIN(time, 0.0f, 1000.0f);
    projection_time = PIN(projection_time, 0.0f, 1000.0f);
    float after = time + 0.1f;
    before = time - 0.1f;
    float position_angle = main_render_curve_average(curves->position_angle, after, before);
    float position_radius = main_render_curve_average(curves->position_radius, after, before);
    float position_height = main_render_curve_average(curves->position_height, after, before);
    if (main_render_test_loading_buttons())
        position_radius += 1.0f;
    float position_sine = (float)sin((double)position_angle);
    float position_cosine = (float)cos((double)position_angle);
    position->j = position_height;
    position->k = position_sine * position_radius;
    position->i = position_cosine * position_radius;
    float direction_angle = main_render_curve_average(curves->direction_angle, after, before);
    float direction_radius = main_render_curve_average(curves->direction_radius, after, before);
    float direction_before = rasterizer_main_evaluate_curve(curves->direction_height, before);
    float direction_after = rasterizer_main_evaluate_curve(curves->direction_height, after);
    float direction_sine = (float)sin((double)direction_angle);
    direction->i = (float)cos((double)direction_angle) * direction_radius;
    direction->k = direction_sine * direction_radius;
    direction->j = (direction_after + direction_before) * 0.5f;
    *near_plane = rasterizer_main_evaluate_curve(curves->near_plane, projection_time);
    *far_plane = rasterizer_main_evaluate_curve(curves->far_plane, projection_time);
    return rasterizer_main_evaluate_curve(curves->field_of_view, projection_time);
}

// @address 0x21de70 main_render_update_loading_screen
extern "C" void main_render_update_loading_screen()
{
    float progress;
    if (user_interface_networking_globals.start_game_when_ready) {
        e_campaign_id campaign;
        e_map_id map;
        s_level_datum level;
        network_life_cycle_session_get_map(&campaign, &map);
        if (!levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map, &level))
            return;
        if (!g_main_render_loading_globals.initialized)
            render_initialize_loading_screen();
        long estimate = (long)cache_file_map_progress_helper(
            _scenario_type_solo, level.scenario_file, _cache_file_megabytes_remaining);
        unsigned long remaining = ((unsigned long)estimate >> 2) * 1000;
        if (g_thread_owning_device.value != g_registered_thread_index || g_main_render_loading_globals.owner_thread != g_registered_thread_index)
            return;
        const float seconds_per_tick = k_real_one_thousandth_storage;
        progress = (float)(__int64)(long)remaining * seconds_per_tick;
    } else if (render_is_load_recently_complete()) {
        if (g_thread_owning_device.value != g_registered_thread_index || g_main_render_loading_globals.owner_thread != g_registered_thread_index)
            return;
        progress = 0.0f;
    } else {
        if (g_main_render_loading_globals.initialized) {
            g_main_render_loading_globals.initialized = false;
            g_main_render_loading_globals.owner_thread = -1;
        }
        return;
    }
    rasterizer_loading_screen_set_completion_remainder(progress);
}



void c_fullscreen_view::render_setup()
{
    c_rasterizer::begin(get_rasterizer_camera()->render_pixel_bounds, get_rasterizer_camera()->render_pixel_bounds);
    render_setup_window(get_rasterizer_camera(), get_rasterizer_projection());
}

// @address 0x460318 ?render@c_fullscreen_view@@UAAXXZ
void c_fullscreen_view::render()
{
    rectangle2d display_bounds;
    rectangle2d title_safe_bounds;
    rectangle2d render_bounds;
    interface_get_current_display_settings(&display_bounds, &title_safe_bounds, &render_bounds, NULL);
    user_interface_render(-1, -1, _console_window, &render_bounds, 1, false);
}



class c_view;
// @address 0x83f770 g_view_stack



static __forceinline bool main_render_pregame_frame_has_text(e_main_pregame_frame frame)
{
    return frame == _main_pregame_frame_crash_uploading || frame == _main_pregame_frame_crash_done;
}

static __forceinline bool main_render_bink_active()
{
    return bink_globals.initialized && bink_globals.playing;
}

// TU2 (12070), guessed name. main_loop_enter draws one frame of the user interface windows over black, inside its own
// render lock, before the render threads start.
// @address 0x21d980 main_render_first_frame
extern "C" void main_render_first_frame(void)
{
    c_fullscreen_view view;
    view.setup_camera(NULL);
    c_view::begin(&view);
    c_fullscreen_view::render_blank_frame(&global_real_argb_colors[_global_color_black].rgb);
    view.render();
    c_view::end();
}

// @address 0x21da70 ?main_render_pregame@@YAXW4e_main_pregame_frame@@PBD@Z
void main_render_pregame(e_main_pregame_frame pregame_frame_type, const char *pregame_frame_text)
{
    unsigned long lock = _internal_halt_render_thread_and_lock_resources("..\\main\\main_render.cpp", 413);
    c_view::abort_current_view_stack();
    c_fullscreen_view view;
    view.setup_camera(NULL);
    c_view::begin(&view);
    c_fullscreen_view::render_blank_frame(&k_main_pregame_frame_colors[pregame_frame_type].background);
    s_render_fullscreen_text_context style;
    style.string = pregame_frame_text;
    bool draw_text = true;
    style.text_color = &k_main_pregame_frame_colors[pregame_frame_type].text;
    style.shadow_color = &k_main_pregame_frame_colors[pregame_frame_type].shadow;
    style.font_scale = g_main_pregame_frame_scales[pregame_frame_type];
    if (pregame_frame_type != _main_pregame_frame_crash_uploading && pregame_frame_type != _main_pregame_frame_crash_done)
        draw_text = false;
    if (draw_text)
        render_fullscreen_text(&style, main_render_pregame_frame_has_text(pregame_frame_type));
    if (pregame_frame_type == _main_pregame_frame_normal)
    {
        view.render();
        if (main_render_bink_active())
        {
            bink_playback_update();
            bink_playback_render();
        }
    }
    c_view::end();
    unlock_resources_and_resume_render_thread(lock);
}

// @address 0x8e608c g_effect_intermediate_location_count
// @address 0x21d830 ?main_render_process_messages@@YAXXZ
void main_render_process_messages()
{
    if (g_crashed_thread_signal[k_thread_render].peek() != 1) {
        mr_message_queue<s_object_render_thread_message, 2048> *object_queue
            = (mr_message_queue<s_object_render_thread_message, 2048> *)g_object_message_queue;
        long object_message_count = object_queue->m_count.peek();
        for (long object_message_index = 0; object_message_index < object_message_count; object_message_index++) {
            if (object_queue->m_valid.test_bit(object_message_index))
                handle_object_render_message(&object_queue->m_messages[object_message_index], 0);
        }
        g_effect_intermediate_location_count = 0;
        ((t_message_queue<s_effect_message, 512> *)g_effect_message_queue)->process_messages(handle_effect_render_message, 0);
        mr_message_queue<s_decal_message, 256> *decal_queue = (mr_message_queue<s_decal_message, 256> *)g_decal_message_queue;
        long decal_message_count = decal_queue->m_count.peek();
        for (long decal_message_index = 0; decal_message_index < decal_message_count; decal_message_index++) {
            if (decal_queue->m_valid.test_bit(decal_message_index)) {
                if (decal_queue->m_messages[decal_message_index].type >= 1)
                    decal_system_remove_cluster_from_pvs(&decal_queue->m_messages[decal_message_index].cluster_ref);
                else
                    c_decal_system::add_cluster_to_pvs(&decal_queue->m_messages[decal_message_index].cluster_ref);
            }
        }
    }
    g_object_message_queue->clear();
    reset_effect_render_message_queue(0);
    c_decal_system::reset_render_message_queue();
}


// @address 0x21dc18 main_render_status_message
extern "C" void main_render_status_message(const wchar_t *message)
{
    c_fullscreen_view view;
    view.setup_camera(NULL);
    c_view::begin(&view);
    real_rgb_color background;
    background.red = 12.0f / 255.0f;
    background.green = 17.0f / 255.0f;
    background.blue = 32.0f / 255.0f;
    c_fullscreen_view::render_blank_frame(&background);
    {
        c_rasterizer_draw_string draw_string;
        c_font_cache_base font_cache;
        draw_string.m_font_id = _super_large_font;
        real_argb_color color = objects_get_default_argb_white()[0];
        real_argb_color shadow_color = objects_get_default_argb_white()[2];
        color.red = 1.0f;
        color.green = 1.0f;
        color.blue = 1.0f;
        shadow_color.red = 4.0f / 255.0f;
        shadow_color.green = 6.0f / 255.0f;
        shadow_color.blue = 10.0f / 255.0f;
        draw_string.m_styled_font_header = font_get_header(_super_large_font);
        draw_string.m_justification = _text_justification_center;
        draw_string.set_color_deprecated(&color, true);
        draw_string.set_shadow_color(&shadow_color);
        rectangle2d bounds;
        if (rasterizer_get_is_widescreen()->fIsWideScreen != 0) {
            c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&bounds);
        } else if (rasterizer_get_is_widescreen()->fIsHiDef != 0) {
            bounds.x0 = 32; bounds.y0 = 24; bounds.x1 = 608; bounds.y1 = 456;
        } else {
            bounds.x0 = 48; bounds.y0 = 36; bounds.x1 = 592; bounds.y1 = 444;
        }
        bounds.y0 += 200;
        draw_string.set_bounds(&bounds);
        draw_string.c_draw_string::draw(&font_cache, message);
    }
    c_view::end();
}

// @address 0x467f80 main_render_draw_loading_screen
extern "C" void main_render_draw_loading_screen()
{
    if (g_thread_owning_device.value != g_registered_thread_index || g_main_render_loading_globals.owner_thread != g_registered_thread_index)
        return;
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_albedo);
    D3DDevice_SetRenderState_ColorWriteEnable(c_rasterizer::get_device(), 15);
    D3DDevice_Clear(c_rasterizer::get_device(), 0, 0, 1, 0, 1.0f, 0, 0);
    struct s_camera_clip { float near_plane; float far_plane; } clip;
    real_vector3d position;
    real_vector3d direction;
    float field_of_view = main_render_evaluate_loading_camera(&g_main_render_loading_globals.camera_curves, &position, &direction,
        g_main_render_loading_globals.progress, g_main_render_loading_globals.smoothed_progress, &clip.near_plane, &clip.far_plane);
    float far_plane = clip.far_plane;
    float near_plane = clip.near_plane;
    double fade_double;
    if (g_main_render_loading_globals.completion_time == -1)
        fade_double = 1.0;
    else
        fade_double = 1.0 - (double)(unsigned int)(GetTickCount() - (unsigned long)g_main_render_loading_globals.completion_time) * 0.00034482758638408037;
    float fade = PIN((float)fade_double, 0.0f, 1.0f);
    clip.near_plane = fade * near_plane;
    clip.far_plane = fade * far_plane;
    chud_loading_draw_screen(g_main_render_loading_globals.chud_loading_screen_header, fade * field_of_view, clip.near_plane, clip.far_plane,
        g_main_render_loading_globals.smoothed_progress, &position, &direction);
}
// @address 0x10f4 ??_7c_simple_tag_resource_predictor@@6B@
// @address 0x3e7bc ??_7c_potential_resource_collector@@6B@
namespace {
__forceinline void main_render_first_person_get_render_info(long user_index, s_first_person_render_info *info)
{
    const first_person_weapon *weapons = &g_first_person_weapon_data[user_index];
    for (long weapon_index = 0; weapon_index < 2; weapon_index++) {
        const first_person_weapon_data *weapon = &weapons->weapon[weapon_index];
        info->weapon_render_models[weapon_index] = -1;
        if ((weapon->flags & FLAG(_weapon_visible_bit)) && weapon->attachment.weapon_index != -1)
            info->weapon_render_models[weapon_index] = weapon->attachment.weapon_render_model_index;
    }
    info->player_character_type = weapons->attachment.player_character_type;
}
__forceinline void main_render_camera_cluster_reference(const c_player_render_camera_iterator *iterator, s_cluster_reference *cluster_reference)
{
    if (iterator->get_observer_result())
        *cluster_reference = iterator->get_observer_result()->location.cluster_reference;
    else
        *(short *)cluster_reference = -1;
}
__forceinline void main_render_predict_structure(c_simple_tag_resource_predictor *predictor, long scenario_index, s_cluster_reference *cluster_reference)
{
    if (enable_structure_prediction) {
        const struct scenario *scenario = (const struct scenario *)global_tag_instances[(unsigned short)scenario_index].definition;
        c_seam_cluster_iterator seams(scenario_index, *cluster_reference);
        while (seams.next()) {
            *cluster_reference = seams.get_cluster_reference();
            predict_structure_cluster_resources(predictor, scenario_index, *cluster_reference);
            s_scenario_lightmap_bsp_data *lightmap = scenario_lightmap_find_bsp(scenario->new_lightmaps.index, cluster_reference->bsp_index);
            if (lightmap) {
                predicted_resources_add_resources_from_bitmap(predictor, lightmap->lightprobe_textures_bitmap_group_reference.index);
                predicted_resources_add_resources_from_bitmap(predictor, lightmap->dominant_light_intensity_bitmap_group_reference.index);
            }
        }
    }
}
__forceinline void main_render_pvs_iterator_initialize(
    c_pvs_cluster_iterator *iterator, long scenario_index, long zone_set_index, s_cluster_reference cluster_reference)
{
    iterator->reset();
    scenario_zone_set_pvs_get_row(scenario_index, (s_scenario_pvs_row *)iterator, zone_set_index, cluster_reference, false);
}
__forceinline void main_render_pvs_iterator_get(const c_pvs_cluster_iterator *iterator, s_cluster_reference *cluster_reference)
{
    cluster_reference->bsp_index = (signed char)iterator->get_structure_bsp_index();
    cluster_reference->cluster_index = (unsigned char)iterator->get_cluster_index();
}
__forceinline unsigned long main_render_pvs_iterator_bsp_mask(const c_pvs_cluster_iterator *iterator)
{
    unsigned long mask = 0;
    for (long structure_bsp_index = 0; structure_bsp_index < 16; structure_bsp_index++) {
        if (iterator->get_cluster_count(structure_bsp_index) > 0)
            mask |= 1 << structure_bsp_index;
    }
    return mask;
}
}
// @address 0x14fbd8 ?demand_callback@c_main_render_demand_callback@@UAAXJPAVc_tag_resource_demand_collector@@@Z
void c_main_render_demand_callback::demand_callback(long priority, c_tag_resource_demand_collector *demand_collector)
{
    if (!g_active_structure_bsp_mask)
        return;
    if (priority == _resource_demand_important_cinematic) {
        if (main_render_game_paused() && g_cinematic_prediction_enable) {
            c_potential_resource_collector visitor(demand_collector);
            s_cinematic_new_globals_definition *objects = cinematic_new_globals;
            if (objects->cinematic_tag_index != -1 && objects->scene_tag_index != -1) {
                s_cinematic_scene *list = (s_cinematic_scene *)tag_get('cisc', objects->scene_tag_index);
                if (list)
                    cinematic_predict_shot(list, objects->shot_index, 300, &visitor);
            }
        }
    } else if (priority == _resource_demand_predicted_cinematic) {
        if (main_render_game_paused() && g_cinematic_prediction_enable) {
            c_potential_resource_collector visitor(demand_collector);
            s_cinematic_new_globals_definition *objects = cinematic_new_globals;
            if (objects->cinematic_tag_index != -1 && objects->scene_tag_index != -1 && tag_get('cisc', objects->scene_tag_index))
                iterate_future_shots(300, cinematic_predict_shot, &visitor);
        }
    } else {
        c_player_render_camera_iterator iterator;
        while (iterator.next()) {
            if (priority == _resource_demand_first_person) {
                if (!enable_first_person_prediction)
                    return;
                c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                long user_index = iterator.get_user_index();
                if (user_index != -1) {
                    long unit_index = tls_player_mapping_globals()->output_user_unit_mapping[user_index];
                    if (unit_index != -1 && tls_director_globals()->director_info[user_index].perspective == _director_perspective_first_person) {
                        s_first_person_render_info render_info;
                        main_render_first_person_get_render_info(user_index, &render_info);
                        for (long weapon_index = 0; weapon_index < 2; weapon_index++)
                            predicted_resources_add_resources_from_first_person_render_model(&predictor, render_info.weapon_render_models[weapon_index]);
                        predicted_resources_add_resources_from_player_configuration_type(&predictor, m_game_globals_index, render_info.player_character_type);
                        c_simple_tag_resource_predictor object_predictor(m_print_this_frame, priority, demand_collector);
                        for (object_datum *object = object_get(unit_index);
                            object && object->parent_object_index != -1;
                            object = object_get(object->parent_object_index))
                            predicted_resources_add_resources_from_object_index(&object_predictor, object->parent_object_index);
                    }
                }
            } else {
                long scenario_index = m_scenario_index;
                const struct scenario *scenario = (const struct scenario *)global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(scenario_index)].definition;
                s_cluster_reference cluster_reference;
                main_render_camera_cluster_reference(&iterator, &cluster_reference);
                if (scenario_cluster_reference_valid(&cluster_reference)) {
                    switch (priority) {
                    case _resource_demand_immediate_area_structure: {
                        c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                        main_render_predict_structure(&predictor, scenario_index, &cluster_reference);
                        break;
                    }
                    case _resource_demand_immediate_area_objects:
                        if (enable_cluster_objects_prediction) {
                            c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                            c_seam_cluster_iterator seams(scenario_index, cluster_reference);
                            while (seams.next()) {
                                cluster_reference = seams.get_cluster_reference();
                                m_object_collector.visit_cluster(&cluster_reference);
                            }
                            const c_main_render_object_collector *objects = &m_object_collector;
                            long object_count = objects->m_predicted_object_indices.count;
                            for (long index = 0; index < object_count; index++)
                                predicted_resources_add_resources_from_object_index(&predictor, objects->m_predicted_object_indices.indices[index]);
                        }
                        break;
                    case _resource_demand_immediate_area_structure_effects:
                        if (enable_structure_prediction) {
                            c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                            c_seam_cluster_iterator seams(scenario_index, cluster_reference);
                            while (seams.next())
                                predicted_resources_add_resources_from_cluster_surface_materials(&predictor, m_scenario_index, m_game_globals_index,
                                    seams.m_cluster_references.m_elements[seams.m_current_seam_cluster_index]);
                        }
                        break;
                    case _resource_demand_immediate_area_objects_effects:
                        if (enable_cluster_objects_prediction) {
                            c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                            const c_main_render_object_collector *objects = &m_object_collector;
                            long definition_count = objects->m_predicted_object_definition_indices.count;
                            for (long index = 0; index < definition_count; index++)
                                predicted_resources_add_attachment_resources_from_object_definition(&predictor, objects->m_predicted_object_definition_indices.indices[index]);
                        }
                        break;
                    case _resource_demand_pvs_structure:
                        if (enable_structure_prediction && enable_entire_pvs_prediction) {
                            c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                            c_pvs_cluster_iterator pvs;
                            main_render_pvs_iterator_initialize(&pvs, scenario_index, m_zone_set_index, cluster_reference);
                            while (pvs.next()) {
                                s_cluster_reference pvs_cluster_reference;
                                main_render_pvs_iterator_get(&pvs, &pvs_cluster_reference);
                                predict_structure_cluster_resources(&predictor, m_scenario_index, pvs_cluster_reference);
                            }
                            unsigned long bsp_mask = main_render_pvs_iterator_bsp_mask(&pvs);
                            for (long structure_bsp_index = 0; structure_bsp_index < 16; structure_bsp_index++) {
                                if (bsp_mask & (1 << structure_bsp_index)) {
                                    s_scenario_lightmap_bsp_data *lightmap = scenario_lightmap_find_bsp(scenario->new_lightmaps.index, structure_bsp_index);
                                    if (lightmap) {
                                        predicted_resources_add_resources_from_bitmap(&predictor, lightmap->lightprobe_textures_bitmap_group_reference.index);
                                        predicted_resources_add_resources_from_bitmap(&predictor, lightmap->dominant_light_intensity_bitmap_group_reference.index);
                                    }
                                }
                            }
                        }
                        break;
                    case _resource_demand_pvs_objects:
                        if (enable_entire_pvs_prediction && enable_cluster_objects_prediction) {
                            c_simple_tag_resource_predictor predictor(m_print_this_frame, priority, demand_collector);
                            c_pvs_cluster_iterator pvs;
                            main_render_pvs_iterator_initialize(&pvs, scenario_index, m_zone_set_index, cluster_reference);
                            while (pvs.next()) {
                                s_cluster_reference pvs_cluster_reference;
                                main_render_pvs_iterator_get(&pvs, &pvs_cluster_reference);
                                m_object_collector.visit_cluster(&pvs_cluster_reference);
                            }
                            const c_main_render_object_collector *objects = &m_object_collector;
                            long object_count = objects->m_predicted_object_indices.count;
                            for (long index = 0; index < object_count; index++)
                                predicted_resources_add_resources_from_object_index(&predictor, objects->m_predicted_object_indices.indices[index]);
                        }
                        break;
                    case _resource_demand_pvs_effects:
                        break;
                    default:
                        // match: 0x14fbd8: unreachable hint omits dead branch check
                        __assume(0);
                    }
                }
            }
        }
    }
}
static __forceinline void main_render_get_target_display_vblank_index(__int64 *target)
{
    memcpy(target, &g_main_time_globals->target_display_vblank_index, sizeof(*target));
}
// @address 0x1525c8 ?main_render@@YAXXZ
void main_render()
{
    int render_frame = 1;
    unsigned long wait = _internal_halt_render_thread_and_lock_resources("..\\main\\main_render.cpp", 281);
    s_rasterizer_timing_data *timing = &g_rasterizer_timing_globals.next_time_set;
    timing->input_collection_time = g_main_time_globals->last_input_timestamp;
    timing->input_adjustment_time = g_main_time_globals->last_input_timestamp;
    timing->publishing_start_time = g_main_time_globals->last_publish_start_timestamp;
    timing->publishing_end_time = g_main_time_globals->last_publish_end_timestamp;
    timing->render_start_time = GetTickCount();
    main_render_process_messages();
#if !defined(_XBOX) || defined(__clang__)
    // PC inter-tick rendering already replaces pending snapshots. A single
    // normal 60 Hz interval exceeds the legacy 10 ms backlog threshold.
    if (port_d3d_frames_between_ticks())
        frames_of_consecutive_delay = 0;
    else
#endif
    {
        if (frames_of_consecutive_delay > 50) {
            render_frame = 0;
            frames_of_consecutive_delay = 0;
        }
        if ((long)(int)timing->render_start_time - (long)(int)timing->publishing_end_time > 10)
            ++frames_of_consecutive_delay;
        else
            frames_of_consecutive_delay = 0;
    }
    if ((unsigned char)render_frame) {
        int render_game = 1;
        if (c_rasterizer::begin_frame()) {
            if (!game_in_progress() || !tls_game_globals()->active_structure_bsp_mask)
                render_game = 0;
            else if (simulation_starting_up())
                render_game = 0;
            if ((unsigned char)render_game)
                render_game = 1;
            if ((unsigned char)render_game)
                main_render_game();
            else
                main_render_pregame(_main_pregame_frame_normal, 0);
            render_frame = 1;
        } else {
            render_frame = 0;
        }
        c_render_globals::set_frame_index(c_render_globals::get_frame_index() + 1);
    }
    g_rasterizer_timing_globals.next_time_set.render_end_time = GetTickCount();
    unlock_resources_and_resume_render_thread(wait);
    if ((unsigned char)render_frame) {
        __int64 target_vblank;
        main_render_get_target_display_vblank_index(&target_vblank);
        restricted_region_mirror_locked_for_current_thread(k_game_state_shared_region);
        main_time_throttle(target_vblank);
#if !defined(_XBOX) || defined(__clang__)
        port_d3d_set_frame_paced(main_time_is_throttled() && target_vblank != 0);
#endif
        c_rasterizer::end_frame();
#if !defined(_XBOX) || defined(__clang__)
        port_d3d_set_frame_paced(false);
#endif
        s_game_tick_time_samples *samples = g_main_render_timing_data;
        float zero = k_real_zero_storage;
        samples->shell_dt = zero;
        samples->flags.clear();
        samples->world_dt = zero;
        samples->elapsed_game_ticks = 0;
        samples->game_dt = zero;
    }
}
static __forceinline long main_render_external_handle(long handle) { return c_tag_resource_cache_internal_handle(handle).m_external_resource_handle; }
static __forceinline bool main_render_optional_handle(long handle) { return c_tag_resource_cache_internal_handle(handle).m_is_optional; }
class c_tag_resource_page_table_io_listener;


// @address 0x1506b0 tag_resource_cache_controller_demand_resource_list
extern "C" void tag_resource_cache_controller_demand_resource_list(c_tag_resource_cache_controller *controller, const c_wrapped_flags *demanded_resources,
    c_tag_resource_address_cache_control_interface *address_cache_control, c_tag_resource_page_table_io_listener *page_io_listener, bool *in_out_can_demand_new_pages)
{
    c_wrapped_flags requested_flags = *demanded_resources;
    c_wrapped_flags loaded_flags = controller->m_potentially_active_resources;
    unsigned long word_count = (unsigned long)(controller->m_resource_control_data->count + 31) >> 5;
    long resource_index = 0;
    long word_index = -1;
    unsigned long word = 0;
    for (;;)
    {
        if (!word)
        {
            do
            {
                ++word_index;
                if (word_index >= (long)word_count)
                    break;
                word = loaded_flags.m_bit_storage[word_index];
                word &= requested_flags.m_bit_storage[word_index];
            } while (!word);
        }
        bool valid = false;
        if (word_index < (long)word_count)
        {
            unsigned long low_bit = -word & word;
            word = (word - 1) & word;
            unsigned long bit = -low_bit & low_bit;
            resource_index = (word_index << 5) - (long)_CountLeadingZeros(bit) + 31;
            valid = true;
        }
        if (!valid)
            return;
        s_data_array *resources = controller->m_resource_control_data;
        long handle = -1;
        if (resource_index != -1)
        {
            const s_datum_header *datum = (const s_datum_header *)(resources->data + resources->size * resource_index);
            handle = ((unsigned long)(unsigned short)datum->identifier << 16) | resource_index;
        }
        long external_handle = main_render_external_handle(handle);
        bool optional = main_render_optional_handle(handle);
        tag_resource_cache_controller_demand_resource(controller, external_handle, optional, address_cache_control, page_io_listener, in_out_can_demand_new_pages);
    }
}

static __forceinline s_tag_resource_control_datum *main_render_resource_get(s_data_array *resources, long handle)
{
    return datum_get<s_tag_resource_control_datum>(resources, handle);
}
static __forceinline bool main_render_page_is_idle(c_tag_resource_cache_controller *controller, long handle)
{
    s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(
        controller->m_resource_page_table->m_page_table->m_resource_page_data, handle);
    return page->m_state <= _tag_resource_page_state_ready_to_read && (page->m_flags & FLAG(_tag_resource_page_failed_to_read_bit)) == 0;
}
static __forceinline bool main_render_async_available(c_tag_resource_page_table *table)
{
    return table->m_pending_resource_requests->actual_count < table->m_pending_resource_requests->maximum_count;
}
static __forceinline bool main_render_datum_has_state(const c_tag_resource_control_datum &datum) { return datum.m_resource_datum->m_state != _tag_resource_control_state_unready; }
static __forceinline bool main_render_control_active(s_tag_resource_control_datum *data)
{
    return (data->m_flags & FLAG(_tag_resource_control_necessary_bit)) != 0 || (data->m_flags & FLAG(_tag_resource_control_deferred_bit)) != 0;
}
static __forceinline bool main_render_page_has_io(s_tag_resource_page_datum *page)
{
    short io_references = page->m_reservation;
    return io_references == 1 || io_references == 3;
}

// @address 0x150e58 tag_resource_cache_controller_demand_resource
extern "C" void tag_resource_cache_controller_demand_resource(c_tag_resource_cache_controller *controller, long external_resource_handle, long resource_lod,
    c_tag_resource_address_cache_control_interface *address_cache_control, c_tag_resource_page_table_io_listener *page_io_listener, bool *out_allocation_succeeded)
{
    if (!controller->m_optional_caching_enabled)
        return;
    unsigned short salt = (unsigned short)~(external_resource_handle >> 16);
    bool is_optional = resource_lod == 1;
    if (is_optional)
        salt |= 0x8000;
    else
        salt &= 0x7fff;
    long index = datum_index_to_absolute_index(external_resource_handle) << 1;
    if (!is_optional)
        index++;
    s_data_array *resources = controller->m_resource_control_data;
    long handle = (salt << 16) | index;
    if (!datum_try_and_get(resources, handle))
        return;
    s_tag_resource_control_datum *data = main_render_resource_get(resources, handle);
    c_tag_resource_control_datum datum(controller->m_optional_caching_enabled, handle, &controller->m_control_datum_info, data,
        (c_tag_resource_cache_file_datum_handler *)controller->m_resource_datum_handler);
    if ((data->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit)) == 0)
        return;
    if (main_render_control_active(data)
        && (!main_render_datum_has_state(datum) || main_render_page_is_idle(controller, data->page_handle))
        && *out_allocation_succeeded
        && (!controller->m_throttle_demand_to_io
            || main_render_async_available(controller->m_resource_page_table->m_page_table)))
    {
        if (!data->m_state)
            data->m_state = _tag_resource_control_state_reserved;
        controller->m_resource_page_table->m_page_table->demand_page(data->page_handle, page_io_listener);
        *out_allocation_succeeded = !main_render_page_is_idle(controller, data->page_handle);
    }
    if (datum.deferred())
    {
        ((c_wrapped_flags *)&controller->m_demanded_deferred_resources)->set(datum.get_absolute_internal_index(), true);
        address_cache_control->mark_demanded_resource(datum.get_external_resource_handle());
    }
    c_tag_resource_page_table *table = controller->m_resource_page_table->m_page_table;
    long page_handle = data->page_handle;
    if (page_handle != -1)
    {
        s_tag_resource_page_datum *page = &((s_tag_resource_page_datum *)table->m_resource_page_data->data)[(unsigned short)page_handle];
        if (main_render_page_has_io(page) && page->buffer.m_size > 0 && page->m_state >= _tag_resource_page_state_valid)
        {
            s_lruv_cache *lru = table->m_resource_page_lruv_cache.m_lruv_cache;
            ((s_lruv_cache_block *)((s_data_array *)lru->blocks.block_data)->data)[(unsigned short)page_handle].last_used_frame_index = lru->frame_index;
        }
    }
}

// @address 0x74cdcb render_water_interaction_on
// @address 0x75a184 g_main_render_shader_state

static __forceinline bool main_render_water_interaction_recent(long last_water_interaction)
{
    return last_water_interaction != -1 && game_time_globals->time - last_water_interaction < 300;
}

// @address 0x21e000 ?main_render_game@@YAXXZ
void main_render_game()
{
    unsigned long lock = _internal_halt_render_thread_and_lock_resources("..\\main\\main_render.cpp", 835);
    if (!main_render_game_paused())
        observer_adopt_global_update_list();
    main_render_update_loading_screen();
    long camera_count, layout;
    {
        c_player_render_camera_iterator iterator;
        camera_count = iterator.get_window_count();
        layout = iterator.get_window_arrangement();
        main_render_process_messages();
        lens_flares_garbage_collect();
        g_enable_better_cpu_gpu_sync = g_enable_better_cpu_gpu_sync_hs_setting;
        if (g_enable_better_cpu_gpu_sync_hs_setting)
        {
            c_cpu_gpu_synchronizer::m_fence = D3DDevice_InsertFence(c_rasterizer::get_device());
            c_cpu_gpu_synchronizer::m_fence_is_valid = true;
        }
        for (long index = 0; index < camera_count; ++index)
        {
            long user_index;
            const s_observer_result *observer;
            if (iterator.next())
            {
                user_index = iterator.m_current_user_index;
                observer = iterator.m_current_observer_result;
            }
            else
            {
                user_index = 0;
                observer = &observer_get_globals()->observers[0].result;
            }
            c_player_view::x_global_player_views[index].setup_camera(index, camera_count, layout, user_index, observer, false);
        }
    }
    c_visible_items::clear_all();
    effects_frame_advance(g_main_render_timing_data->game_dt);
    float elapsed = g_main_render_timing_data->game_dt;
#if defined(_XBOX) && !defined(__clang__)
    long &gpr_allocation = g_main_render_shader_state.gpr_allocation;
    long &last_water_interaction = g_main_render_shader_state.last_water_interaction;
#else
    long &gpr_allocation = g_rasterizer_gpr_allocation;
    long &last_water_interaction = g_last_ripple_add_time;
#endif
    if (gpr_allocation != c_rasterizer::_gpr_all_to_vertex_shader)
    {
        (*rasterizer_shader_gpr_get_globals())[0] = 112;
        (*rasterizer_shader_gpr_get_globals())[1] = 16;
        D3DDevice_SetShaderGPRAllocation(c_rasterizer::get_device(), 0, 112, 16);
        gpr_allocation = c_rasterizer::_gpr_all_to_vertex_shader;
    }
    c_beam_gpu::frame_advance_all(elapsed);
    c_contrail_gpu::spawn_all();
    c_contrail_gpu::frame_advance_all(elapsed);
    c_light_volume_gpu::frame_advance_all(elapsed);
    c_particle_emitter_gpu::spawn_all();
    c_particle_emitter_gpu::frame_advance_all(elapsed);
    const s_performance_throttles *throttles = c_performance_throttles::get_current_performance_throttles();
    if (throttles->water_lod > 0.66f)
    {
        render_water_set_enabled_flags(true, true);
    }
    else if (throttles->water_lod <= 0.66f && throttles->water_lod >= 0.33f)
    {
        render_water_set_enabled_flags(false, true);
    }
    else
    {
        render_water_set_enabled_flags(false, false);
    }
    if (render_water_interaction_on)
    {
        unsigned long event_count = 0;
        if (g_main_render_timing_data->game_dt >= 0.00001f)
        {
            for (unsigned long index = 0; index < 128 && g_water_new_interaction_events[index].water_ripple_definition_index != -1; ++index)
                event_count = index + 1;
            if (event_count)
                last_water_interaction = game_time_globals->time;
        }
        if (main_render_water_interaction_recent(last_water_interaction))
        {
            char name[32];
            sprintf_s(name, sizeof(name), "ripple_frame_adavance");
            water_renderer_ripple_add(event_count);
            c_water_renderer::ripple_update();
        }
    }
    c_render_globals::set_depth_fade_active(true);
    c_patchy_fog::frame_advance_all(g_main_render_timing_data->game_dt);
    if (!g_main_render_loading_globals.initialized)
    {
        g_command_buffer_cache.begin_frame();
        c_performance_throttles::update_current_performance_throttles();
        memcpy(&c_screen_postprocess::x_editable_settings, &c_screen_postprocess::x_settings_internal, sizeof(c_screen_postprocess::x_editable_settings));
        rasterizer_get_is_widescreen();
        for (long index = 0; index < camera_count; ++index)
        {
            char name[32];
            sprintf_s(name, sizeof(name), "player_view %d", index);
            g_player_window_constants.i = 0.0f;
            g_player_window_constants.j = 0.0f;
            g_player_window_constants.k = 1.0f;
            g_player_window_constants.l = 1.0f;
            if (index == camera_count - 1)
                c_player_view::x_global_player_views[index].m_stall_cpu_to_wait_for_gpu = true;
            else
                c_player_view::x_global_player_views[index].m_stall_cpu_to_wait_for_gpu = false;
            main_render_view(&c_player_view::x_global_player_views[index], index);
        }
        c_ui_view ui_view;
        ui_view_setup_camera(&ui_view, 0, 1);
        c_view::begin(&ui_view);
        if (camera_count > 1)
            for (long index = 0; index < camera_count; ++index)
                screen_postprocess_blit_player_view(&c_player_view::x_global_player_views[index]);
        D3DDevice_SetRenderState_HighPrecisionBlendEnable(c_rasterizer::get_device(), 1);
        D3DDevice_SetRenderState_HighPrecisionBlendEnable1(c_rasterizer::get_device(), 1);
        D3DDevice_SetRenderState_HighPrecisionBlendEnable2(c_rasterizer::get_device(), 1);
        D3DDevice_SetRenderState_HighPrecisionBlendEnable3(c_rasterizer::get_device(), 1);
        if (main_render_bink_active())
            bink_playback_render();
        interface_splitscreen_render();
        director_render();
        cinematic_render(true, true);
        ui_view.c_ui_view::render();
        closed_caption_render();
        c_view::end();
        c_screenshot_render_engine screenshot_engine;
        screenshot_engine.capture_screenshot_if_requested(c_player_view::x_global_player_views,
            &render_game_globals->player_window[0].m_camera_fx_values, camera_count);
        c_render_globals::set_depth_fade_active(false);
        c_render_globals::set_distortion_active(false);
    }
    if (g_main_render_loading_globals.initialized)
        main_render_draw_loading_screen();
    unlock_resources_and_resume_render_thread(lock);
}
