// interfacelibxbox/chud.obj: from the records 0x118dd8 0x12bc50 0x12cdf0 0x12db38 0x12f300 0x12f388 0x12f6a8 0x12f920 0x130438 0x130610 0x130bf0 0x130e28 0x130f10 0x131118 0x131d00 0x1321a8 0x132478 0x134e68 0x135490 0x135740 0x135920 0x135d90 0x135f00 0x135fe8 0x136338 0x1364b0 0x136d30 0x136f08 0x166220 0x166490 0x166568 0x1665f8 0x167d18 0x186930 0x18e438 0x18eab8 0x1a8378 0x1aaea0 0x4645e8 0x4712d0 0x4712e8 0x471300 0x471318 0x471330 0x471340 0x471350 0x4713a8 0x471440 0x471690 0x471800 0x471900 0x471cb0 0x471f20 0x471f70 0x472090 0x4721f0 0x4722f8 0x472440 0x472580 0x472658 0x472720 0x472788 0x4728e0 0x472968 0x472a10 0x472b88 0x472cf8 0x472db8 0x472e60 0x472e88 0x472f30 0x472f58 0x473000 0x473028 0x4730c8 0x4730e0 0x473100 0x4731a0 0x4731b8 0x487820 0x4878c8 0x487930 0x4879e8 0x487b68 0x487e10 0x487fd0 0x488100 0x488618 0x4886f0 0x4889d8 0x488a78 0x488a90 0x49b610 0x4e42a0 0x4e43e8 0x4e44b8 0x4e4618
// @address 0x8e66f0 g_rasterizer_device
// @address 0x83f624 g_rasterizer_alpha_blend_mode
// @address 0x7e6bf8 g_rasterizer_sampler_filter_modes
// @address 0x1a5df8 rasterizer_device_set_sampler_filter_modes
// @address 0x12020a8 g_chud_widget_data
// @address 0x1201edc x_persistent_user_data
// @flags /TP /O2 /Oc
// @address 0x1201f0c g_director_globals
// @address 0xb34 k_random_word_normalization
// @address 0x97040c g_universal_saved_film_tick
// @address 0x83f61c g_rasterizer_current_z_buffer_mode
// @address 0x1202038 g_beam_gpu_row_data
// @address 0x12020cc g_observer_globals
// @address 0x145890 ?widget_definition_should_be_active@c_chud_update_user_data@@QAA_NPAUs_chud_widget_base@@PAUs_chud_widget_collection@@J@Z
// @address 0x145e70 ?widget_definition_should_be_hidden@c_chud_update_user_data@@QAA_NPAUs_chud_widget_base@@PAUs_chud_widget_collection@@J@Z
// @address 0x1b8328 ?__tls_set_g_main_gamestate_timing_data_allocator@@YAXPAX@Z
// @address 0x47b3f0 ?__tls_set_g_beam_row_gpu_allocator@@YAXPAX@Z
// @address 0x489008 ?chud_dispose_from_old_map@@YAXXZ
// @address 0x488878 ?set_fade@c_chud_cinematic_fade@@QAAXMM@Z
struct s_widget_geometry;

// @address 0x18a200 D3DDevice_SetPixelShaderConstantFN
struct s_chud_widget_collection;

#define XVIDEO_MODE XDK_VIDEO_MODE
#include <xtl.h>
#undef XVIDEO_MODE
#include "items/weapon_part_index_types.h"
#include "game/weapon_set_types.h"
#include "rasterizer/rasterizer_device_state.h"
#include "rasterizer/rasterizer_sampler_filter_state.h"
#include "effects/player_effects.h"
#include "saved_games/saved_film_work_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "game/campaign_bots_hooks.h"
#endif
#include "game/campaign_metagame_player_types.h"
#include "game/players_globals_types.h"
#include "rasterizer/rasterizer_depth_bias_globals.h"
#include "interface/chud/chud_manager.h"
#include "game/player_control_globals.h"
#include "game/player_control_types.h"
#include "camera/director_storage_types.h"
#include "camera/saved_film_director_storage.h"
#include "game/campaign_metagame_globals.h"
#include "render/render_texture_camera_globals.h"
#include "interface/chud/chud_render_dependencies.h"
#include "saved_games/saved_film_tick.h"
#include "items/equipment_globals.h"
#include "effects/effect_runtime_storage.h"
#include "cseries/cseries_unicode.h"
#include "interface/chud/chud_widget_data.h"
#include "interface/chud/chud_navpoint_manager.h"
#include "interface/chud/chud_user_data_types.h"
#include "game/game_engine_list.h"
#include "game/game_globals_storage.h"
#include "game/game_engine_default.h"
#include "game/player_types.h"
#include "items/item_types.h"
#include "units/unit_definitions.h"
#include "networking/online/voice_observer_types.h"
#include "networking/online/voice_lifecycle.h"
#include "rasterizer/rasterizer_vertex_types.h"
#include "interface/chud/chud_messaging_manager.h"
#include "memory/tls_data_arrays.h"
#include "simulation/simulation.h"
#include "bitmaps/bitmap_group.h"
#include "main/main.h"
#include "game/game_engine_team.h"
#include "text/font_id_types.h"
#include "scenario/scenario.h"
#include "math/real_constant_pool.h"
#include "game/player_control_constants.h"
#include "math/real_math_types.h"
#include <string.h>
#include "math/real_math.h"
#include "cseries/bit_operations.h"
#include "math/random_math_range.h"
#include "math/real_constant_pool_access.h"
#include "game/game_time_access.h"
#include "cseries/maximum.h"
#include "math/matrix_math_types.h"
#include "memory/data_types.h"
#include "tag_files/tag_groups.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "objects/object_placement.h"
#include "units/unit_types.h"
#include "units/unit_control.h"
#include "units/unit_inventory_inline.h"
#include "memory/static_arrays.h"
#include <math.h>
#include <stddef.h>
#include "scenario/scenario_tag.h"
#include "objects/object_types.h"
#include "cache/restricted_memory.h"
#include "bitmaps/bitmap_data.h"
#include "game/game_time_types.h"
#include "game/game_globals.h"
#include "game/game_globals_inline.h"
#include "cache/restricted_memory_regions.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_allocation_manager_inline.h"
#include "game/game_variant_inline.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "objects/objects.h"
#include "sound/game_sound.h"
#include "units/units.h"
#include "interface/chud/chud.h"
#include "interface/chud/chud_draw.h"
#include "text/font_cache_lock.h"
#include "rasterizer/rasterizer_states.h"
#include "interface/chud/chud_messaging.h"
#include "items/equipment.h"
#include "items/weapons.h"
#include "ai/weapon_datum_types.h"
#include "math/periodic_functions.h"
#include "networking/online/voice_xenon.h"
#include "rasterizer/rasterizer_main.h"
#include "sound/sound_manager.h"
#include "cutscene/cinematics.h"
#include "game/game_time.h"
#include "gpu_particle/particle_block.h"
#include "interface/user_interface_controller.h"
#include "memory/data.h"
#include "memory/datum_index_inlines.h"
#include "game/player_access.h"
#include "objects/object_datum.h"
#include "game/game_allegiance.h"
#include "interface/controller_types.h"
#include "interface/c_controller.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "cache/restricted_memory_layout.h"
#include "items/equipment_definitions.h"
#include "render/render_camera_types.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "units/unit_interface_state_types.h"
#include "interface/chud/chud_cortana_definition_types.h"
#include "interface/chud/cortana_globals_types.h"
#include "cache/restricted_memory_registration.h"
#include "game/player_training.h"
#include "interface/chud/chud_messaging_handle_types.h"
#include "interface/chud/utf32_types.h"
#include "rasterizer/rasterizer_hue_saturation.h"
#include "networking/online/voice_interface_types.h"
#include "game/player_mapping_types.h"
#include "game/player_mapping_inlines.h"
#include "text/character_data_index_types.h"
#include "game/game_engine_interface_state_types.h"
#include "game/game_engine_scoring_globals.h"
#include "render_methods/render_method_definitions.h"
#include "interface/chud/chud_definitions.h"
#include "interface/chud/chud_update_user_data_types.h"
#include "objects/object_header.h"
#include "items/weapon_definition_access.h"
#include "interface/chud/chud_globals_definitions.h"
#include "creatures/creature_datum.h"
#include "objects/object_material_types.h"
#include "models/model_target_types.h"
#include "models/model_types.h"
#include "interface/chud/chud_persistent_global_data.h"
#include "saved_games/saved_film_recording_types.h"
#include "game/game_time_inline.h"
#include "interface/chud/chud_directional_damage.h"
#include "interface/chud/chud_motion_sensor.h"
#include "cutscene/cinematic_globals_types.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "rasterizer/rasterizer_shader_definitions.h"
#include "rasterizer/rasterizer_sampler_texture_calls.h"
#include "sound/game_sound_types.h"
#include "sound/game_looping_sound_data.h"
#include "camera/camera_script_globals_types.h"
#include "interface/chud/cortana_effect_definition.h"
#include "scenario/scenario_cutscene_flag.h"
#include "interface/chud/chud_draw_types.h"
#include "text/font_cache_types.h"
#include "text/draw_string_types.h"
#include "text/rasterizer_draw_string_types.h"
#include "camera/observer_globals_types.h"
#include "interface/controller_inline.h"
#include "game/game_globals_interface_types.h"
#include "game/campaign_metagame_definitions.h"
#include "interface/chud_draw_globals.h"
#include "items/weapon_interface_state_types.h"
#include "simulation/simulation_world.h"
#include "interface/chud/chud_navpoints.h"
#include "render/views/player_view_types.h"
#include "../../port/sdk/runtime/port_config.h"
#include "interface/chud/chud_sampler_filter_mode.h"
#include "multithreading/thread_tls.h"
#include "interface/chud/chud_external_input_types.h"
#include "units/unit_seat_flags.h"
#include "game/director_perspective_types.h"
#include "game/game_results_types.h"
#include "game/game_skulls.h"
#include "simulation/simulation_world_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "render/splitscreen_layout_setting.h"
#endif

// March 2007 TLS: ?x_persistent_user_data@c_chud_manager@@2PAVc_chud_persistent_user_data@@A.
__declspec(thread) c_chud_persistent_user_data *c_chud_manager::x_persistent_user_data;
__declspec(thread) s_data_array *g_chud_widget_data[4];

class c_chud_state_allocator {
public:
    c_chud_state_allocator() : m_member_index(-1), m_owner_thread_index(-1) {}
    ~c_chud_state_allocator() {}
    void *reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits);
    virtual void *allocate(unsigned int size, const char *name);
    virtual void deallocate(void *allocation);
private:
    long m_member_index;
    long m_owner_thread_index;
};

struct s_chud_curve_follower {
    long flags;
    real_point3d offset;
    real_point3d position;
    s_tag_block curve;
    real_point3d secondary;
};

struct s_chud_curve_key_3d
{
    unsigned int frame;
    real_point3d value;
};

struct s_chud_curve_3d
{
    int count;
#ifdef HALO3_64BIT
    TAG_POINTER(s_chud_curve_key_3d) keys;
#else
    s_chud_curve_key_3d *keys;
#endif
};

struct s_chud_curve_key_2d
{
    unsigned int frame;
    real_point2d value;
};

struct s_chud_curve_2d
{
    int count;
#ifdef HALO3_64BIT
    TAG_POINTER(s_chud_curve_key_2d) keys;
#else
    s_chud_curve_key_2d *keys;
#endif
};

struct s_cortana_effect_3d {
    long flags;
    real_point3d source_mix;
    real_point2d effect_default;
    s_tag_block effect_animation;
    real_point3d dest_mix;
};

struct s_cortana_tentacle_point
{
    real_point2d position;
    real_vector2d tangent;
    float width;
};

struct s_tentacle_config
{
    float k_y_min;
    float k_y_max;
    float k_width_min;
    float k_width_max;
    float k_delta_time;
    float k_normal_time_scale;
    float k_x_wobble_min;
    float k_x_wobble_max;
    float k_y_wobble_min;
    float k_y_wobble_max;
};

struct s_chud_cinematic_curve_set
{
    s_tag_block channels[5];
};

struct s_cortana_tentacle
{
    s_cortana_tentacle_point control_points[32];
    float theta;
};

struct s_damage_flash_owner_argument
{
    const s_damage_owner *value;
};

struct s_damage_flash_direction_argument
{
    real_vector3d *value;
};

struct s_damage_flash_elapsed_ticks
{
    long value;
};

template<typename t_datum_type>
class c_chud_data_iterator
{
public:
    __forceinline void begin(s_data_array *data)
    {
        m_iterator.absolute_index = -1;
        m_iterator.index = -1;
        m_iterator.data = data;
    }
    __forceinline bool next()
    {
        m_datum = (t_datum_type *)::data_iterator_next(&m_iterator);
        return m_datum != 0;
    }
    __forceinline t_datum_type *get_datum() const { return m_datum; }
    __forceinline long get_index() const { return m_iterator.index; }
private:
    t_datum_type *m_datum;
    s_data_iterator m_iterator;
};


namespace nl_3193 {
__forceinline wchar_t *ustrnzcpy(wchar_t *dest, const wchar_t *source, long size)
{
    const wchar_t *s = source;
    for (long i = 0; i <= size - 1; ++i)
    {
        dest[i] = *s;
        if (dest[i] == 0)
            break;
        ++s;
    }
    dest[size - 1] = 0;
    return dest;
}
}

// @address 0x13f270 chud_get_active_skin_index
extern "C" long chud_get_active_skin_index(long user_index)
{
    long result = 0;
    long key = chud_get_active_skin_type(user_index);
    if (key != _chud_skin_type_default) {
        s_chud_globals_definition *table = chud_globals;
        for (long i = 0; i < table->row_count; ++i) {
            if (table->skins[i].type == key) {
                result = i;
                break;
            }
        }
    }
    return result;
}

// @address 0x13f2f8 chud_get_active_skin_type
extern "C" long chud_get_active_skin_type(long user_index)
{
    long player_index = player_index_from_user_index_render(user_index);
    long result = _chud_skin_type_default;
    if (player_index != -1)
    {
        switch (player_get_character_type(player_index))
        {
        case _player_character_type_masterchief:
        case _player_character_type_chief_multiplayer:
            result = _chud_skin_type_default;
            break;
        case _player_character_type_dervish:
        case _player_character_type_elite_multiplayer:
        case _player_character_type_elite_coop:
            result = _chud_skin_type_dervish;
            break;
        case _player_character_type_monitor:
            result = _chud_skin_type_monitor;
            break;
        }
    }
    return result;
}


static __forceinline bool chud_player_is_immune_to_headshot(long player_index)
{
    bool immune = false;
    if (game_globals->options.game_mode == _game_mode_campaign)
        immune = true;
    else if (game_globals->options.game_mode == _game_mode_multiplayer)
        immune = player_get(player_index)->player_traits.get_shield_vitality_traits()->get_headshot_immunity_setting() == _headshot_immunity_on;
    return immune;
}

// 0x12f6a8
// @address 0x13f618 ?study_autoaim@c_chud_update_user_data@@IAAXJ@Z
void c_chud_update_user_data::study_autoaim(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    autoaim_flags = 0;
    targeted_object_index = -1;
    long target_object_index = unit->unit.aim_assist_data.object_index;
    if (target_object_index != -1 && (unit->unit.aim_assist_data.flags & FLAG(_aim_assist_targeting_result_only_lead_vector_valid_bit)) == 0)
    {
        unit_datum *target = (unit_datum *)object_try_and_get_and_verify_type(target_object_index, _object_mask_all);
        if (target)
        {
            s_object_material_definition *definition = (s_object_material_definition *)tag_get(1868720741, target->object.definition_index);
            bool immune_to_headshot = false;
            targeted_object_index = target_object_index;
            long type_bit = 1 << target->object.type;
            if ((type_bit & _object_mask_unit) != 0)
            {
                if (game_team_is_friendly((e_game_team)unit->unit.team_index, (e_game_team)target->unit.team_index))
                    autoaim_flags |= FLAG(_autoaim_friendly_bit);
                if (target->unit.player_index != -1)
                    immune_to_headshot = chud_player_is_immune_to_headshot(target->unit.player_index);
                if (target->object.parent_object_index != -1 && target->unit.parent_seat_index != -1)
                {
                    unit_datum *parent = (unit_datum *)object_get_and_verify_type(target->object.parent_object_index, _object_mask_unit);
                    unit_definition *parent_definition = (unit_definition *)tag_get(1970170228, parent->object.definition_index);
                    unit_seat *seat = &parent_definition->seats.begin()[target->unit.parent_seat_index];
                    immune_to_headshot = (bool)((seat->flags >> _unit_seat_blocks_headshots_bit) & 1) | immune_to_headshot;
                }
            }
            else if ((type_bit & (1 << _object_type_creature)) != 0)
            {
                if (game_team_is_friendly((e_game_team)unit->unit.team_index, (e_game_team)((creature_datum *)target)->creature.team_index))
                    autoaim_flags |= FLAG(_autoaim_friendly_bit);
            }
            else if ((type_bit & (1 << _object_type_equipment)) != 0)
            {
                if (game_team_is_friendly((e_game_team)unit->unit.team_index, (e_game_team)((equipment_datum *)target)->creator_damage_owner.damage_owner_team_index))
                    autoaim_flags |= FLAG(_autoaim_friendly_bit);
            }
            if (definition->model.index != -1)
            {
                if (unit->unit.aim_assist_data.model_target_index != -1 && unit->unit.aim_assist_data.primary_autoaim_level >= 1.0f)
                {
                    s_model_definition *model = (s_model_definition *)tag_get(1751936372, definition->model.index);
                    if (unit->unit.aim_assist_data.model_target_index < model->targets.count)
                    {
                        s_model_target *element = &((s_model_target *)model->targets.address)[unit->unit.aim_assist_data.model_target_index];
                        if ((element->flags & (1 << _model_target_headshot_bit)) != 0 && !immune_to_headshot)
                            autoaim_flags |= FLAG(_autoaim_headshot_bit);
                        if ((element->flags & (1 << _model_target_vulnerable_bit)) != 0)
                            autoaim_flags |= FLAG(_autoaim_vulnerable_bit);
                    }
                }
            }
        }
    }
}

// 0x130438
long chud_compute_unit_backpack_weapon_index(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    long readied_weapon = ::unit_inventory_get_must_be_readied_weapon(unit_index);
    long backpack_weapon = ::unit_get_current_backpack_weapon(unit_index);
    long current_weapon = unit_inventory_get_weapon_or_none(unit_index,
        ((unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit))->unit.current_weapon_index);
    if (current_weapon != -1 && weapon_is_support_weapon(current_weapon)) {
        readied_weapon = unit->unit.current_weapon_index;
    }
    if (readied_weapon != -1) {
        long greatest_age = -1;
        backpack_weapon = -1;
        for (long i = 0; i < 4; ++i) {
            if (i != readied_weapon && unit->unit.weapon_object_indices[i] != -1) {
                long age = unit->unit.weapon_last_used_at_game_time[i];
                if (age > greatest_age) {
                    greatest_age = age;
                    backpack_weapon = unit->unit.weapon_object_indices[i];
                }
            }
        }
    }
    return backpack_weapon;
}

typedef char chud_saved_film_recording_start_theta_offset[(offsetof(s_saved_film_hud_interface_state, recording_start_theta) == 0x14) ? 1 : -1];
typedef char chud_saved_film_recording_offset[(offsetof(s_saved_film_hud_interface_state, recording) == 0x18) ? 1 : -1];

// @address 0x140d98 saved_film_snippet_get_hud_interface_state
extern "C" void saved_film_snippet_get_hud_interface_state(s_saved_film_hud_interface_state *timer)
{
    long state = saved_film_snippet_globals.current_state;
    if (state == _saved_film_snippet_state_recording ||
        state == _saved_film_snippet_state_recorded_and_ready ||
        state == _saved_film_snippet_state_previewing_waiting_for_seek ||
        state == _saved_film_snippet_state_previewing ||
        state == _saved_film_snippet_state_commiting_invoking_title_keyboard ||
        state == _saved_film_snippet_state_commiting_waiting_title_keyboard ||
        state == _saved_film_snippet_state_commiting_invoking_description_keyboard ||
        state == _saved_film_snippet_state_commiting_waiting_description_keyboard ||
        state == _saved_film_snippet_state_commiting_initiate_creation ||
        state == _saved_film_snippet_state_commiting_wait_for_creation ||
        state == _saved_film_snippet_state_commiting_initiate_metadata_update ||
        state == _saved_film_snippet_state_commiting_wait_for_metadata_update ||
        state == _saved_film_snippet_state_resetting) {
        float duration = timer->duration_in_seconds;
        float elapsed = game_time_globals->tick_length * (float)saved_film_snippet_globals.recording_start_tick;
        timer->recording = true;
        if (duration < 0.0001f)
            timer->recording_start_theta = 0.0f;
        else
            timer->recording_start_theta = elapsed / duration;
    }
}

// 0x130f10

// 0x132478
static __forceinline real_vector3d *chud_slot_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *v)
{
    v->i = b->x - a->x;
    v->j = b->y - a->y;
    v->k = b->z - a->z;
    return v;
}
static __forceinline float chud_slot_magnitude_squared(const real_vector3d *a)
{
    return a->i * a->i + a->j * a->j + a->k * a->k;
}
static __forceinline float chud_slot_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d vector;
    return chud_slot_magnitude_squared(chud_slot_vector_from_points(a, b, &vector));
}
// @address 0x1423e8 ?sensor_get_noisemaker_zone@c_chud_equipment_effect_manager@@QAAJPBTreal_point3d@@_N@Z
long c_chud_equipment_effect_manager::sensor_get_noisemaker_zone(const real_point3d *sensor_origin, bool use_flash_radius)
{
    long index;
    for (index = 0; index < k_max_noisemaker_zone_count; index++)
    {
        const s_noisemaker_zone *zone = &m_noisemaker_zones[index];
        if (zone->valid)
        {
            float radius = use_flash_radius ? zone->flash_radius : zone->blip_radius;
            if (chud_slot_distance_squared(sensor_origin, &zone->position) < radius * radius)
                break;
        }
    }
    if (index >= k_max_noisemaker_zone_count)
        return -1;
    return index;
}

// @address 0x144dd8 chud_compute_curvature_info
extern "C" s_chud_curvature_info *chud_compute_curvature_info(long user_index, long current_resolution)
{
    s_chud_skin_info *row = &chud_globals->skins[chud_get_active_skin_index(user_index)];
    long index = 0;
    for (; index < row->curvature_infos_count; ++index) {
        if ((row->curvature_infos[index].supported_res_flags & (1 << current_resolution)) != 0)
            break;
    }
    if (index >= row->curvature_infos_count)
        index = 0;
    return &row->curvature_infos[index];
}

// Every widget in this user's update sees the same player masks.
struct s_chud_widget_conditions
{
    unsigned short active[k_chud_state_group_count];
    long flashing;
    unsigned short hide;

    explicit s_chud_widget_conditions(const c_chud_update_user_data &data)
        : flashing(data.flash_flags), hide(data.hidden_state_flags)
    {
        memcpy(active, data.active_flags, sizeof(active));
    }

    static bool matches_mask(unsigned short required, unsigned short flags)
    {
        return !required || (required & flags) != 0;
    }

    bool matches(const state *candidate, const s_chud_definition_weapon_state *weapon) const
    {
        if (!candidate)
            return true;
        for (long i = 0; i < NUMBEROF(candidate->active_flags); ++i)
            if (!matches_mask(candidate->active_flags[i], active[i]))
                return false;
        // The tag's word between these groups is the grenade impulse mask.
        return matches_mask(candidate->active_flags_12, active[_chud_state_group_unit_zoom]) &&
            matches_mask(candidate->active_flags_14, active[_chud_state_group_unit_armed]) &&
            matches_mask(candidate->active_flags_16, active[_chud_state_group_unit_misc]) &&
            (!weapon || (matches_mask(candidate->weapon_active_flags[0], weapon->armed_state) &&
                         matches_mask(candidate->weapon_active_flags[1], weapon->crosshair_state) &&
                         matches_mask(candidate->weapon_active_flags[2], weapon->misc_state)));
    }
};

static const state *chud_first_widget_state(const c_typed_tag_block<state> &states)
{
    return states.count() ? states.begin() : 0;
}

static bool chud_widget_active(long user_index, s_chud_widget_base *widget, s_chud_widget_collection *collection,
    const s_chud_definition_weapon_state *weapon, const s_chud_widget_conditions &conditions)
{
    return conditions.matches(chud_first_widget_state(collection->state_data), weapon) &&
        conditions.matches(chud_first_widget_state(widget->state_data), weapon) &&
        c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(widget->scripting_class, user_index) &&
        c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(collection->scripting_class, user_index);
}

// 0x135920
bool c_chud_update_user_data::widget_definition_should_be_active(
    s_chud_widget_base *widget_definition, s_chud_widget_collection *widget_collection, long weapon_index)
{
    const s_chud_definition_weapon_state *weapon = find_weapon_state(weapon_index);
    return (weapon || weapon_index == -1) && chud_widget_active(user_index, widget_definition, widget_collection, weapon, s_chud_widget_conditions(*this));
}

static bool chud_widget_flashing(s_chud_widget_base *widget, s_chud_widget_collection *collection,
    const s_chud_definition_weapon_state *weapon, long flashing)
{
    const state *states[] = { chud_first_widget_state(collection->state_data), chud_first_widget_state(widget->state_data) };
    for (long i = 0; i < NUMBEROF(states); ++i) {
        const state *candidate = states[i];
        if (candidate && ((candidate->flashing & flashing) || (weapon && (candidate->weaponFlashing & weapon->flash_flags))))
            return true;
    }
    return false;
}

// 0x135d90
bool c_chud_update_user_data::widget_definition_should_be_flashing(
    s_chud_widget_base *widget_definition, s_chud_widget_collection *widget_collection, long weapon_index)
{
    return chud_widget_flashing(widget_definition, widget_collection, find_weapon_state(weapon_index), flash_flags);
}

static bool chud_widget_hidden(s_chud_widget_base *widget, s_chud_widget_collection *collection, unsigned short flags)
{
    const state *parent = chud_first_widget_state(collection->state_data);
    const state *child = chud_first_widget_state(widget->state_data);
    return (parent && (parent->hide & flags)) || (child && (child->hide & flags));
}

bool c_chud_update_user_data::widget_definition_should_be_hidden(
    s_chud_widget_base *widget_definition, s_chud_widget_collection *widget_collection, long weapon_index)
{
    return (weapon_index == -1 || find_weapon_state(weapon_index)) && chud_widget_hidden(widget_definition, widget_collection, hidden_state_flags);
}

__forceinline void c_chud_impulse_manager::picked_up_grenade(long grenade_definition_index)
{
    s_game_globals *globals = global_game_globals;
    for (long index = 0; index < globals->grenades.count(); ++index) {
        s_game_globals_grenade *element = globals->grenades.count() ? &globals->grenades[index] : 0;
        if (element && element->item.index == grenade_definition_index) {
            ++m_grenade_pickups[index];
            break;
        }
    }
}

__forceinline long c_chud_impulse_manager::get_grenade_pickup_count(long grenade_index)
{
    return m_grenade_pickups[grenade_index];
}

__forceinline long c_chud_impulse_manager::get_ammo_pickup_count(long weapon_index)
{
    long count = 0;
    if (weapon_index != -1 && m_ammo_pickup_count > 0) {
        weapon_datum *weapon = (weapon_datum *)object_try_and_get_and_verify_type(weapon_index, _object_mask_weapon);
        if (weapon) {
            for (long index = 0; index < m_ammo_pickup_count; ++index) {
                if (m_ammo_pickups[index].definition_index == weapon->definition_index) {
                    count = m_ammo_pickups[index].count;
                    break;
                }
            }
        }
    }
    return count;
}

// 0x136d30
// @address 0x146ca0 ?widget_definition_should_be_impulse@c_chud_update_user_data@@SA_NJPAUs_chud_widget_base@@PAUs_chud_widget_collection@@JPAJ@Z
bool c_chud_update_user_data::widget_definition_should_be_impulse(
    long user_index, s_chud_widget_base *widget_definition, s_chud_widget_collection *widget_collection, long weapon_index, long *impulse_value)
{
    state *widget_state = widget_definition->state_data.count() ? widget_definition->state_data.begin() : 0;
    state *collection_state = widget_collection->state_data.count() ? widget_collection->state_data.begin() : 0;
    bool impulse = false;
    if (widget_state || collection_state) {
        for (long i = 0; i < 2; ++i) {
            state *candidate = i ? widget_state : collection_state;
            if (candidate) {
                if (candidate->impulse_grenade_flags) {
                    c_chud_impulse_manager *manager = c_chud_impulse_manager::get(user_index);
                    if (candidate->impulse_grenade_flags & 1) {
                        *impulse_value = manager->get_grenade_pickup_count(0);
                        impulse = *impulse_value > 0;
                        break;
                    } else if (candidate->impulse_grenade_flags & 2) {
                        *impulse_value = manager->get_grenade_pickup_count(1);
                        impulse = *impulse_value > 0;
                        break;
                    } else if (candidate->impulse_grenade_flags & 4) {
                        *impulse_value = manager->get_grenade_pickup_count(2);
                        impulse = *impulse_value > 0;
                        break;
                    } else if (candidate->impulse_grenade_flags & 8) {
                        *impulse_value = manager->get_grenade_pickup_count(3);
                        impulse = *impulse_value > 0;
                        break;
                    }
                }
                if (candidate->impulse_ammo_flags) {
                    c_chud_impulse_manager *manager = c_chud_impulse_manager::get(user_index);
                    if (candidate->impulse_ammo_flags & 2) {
                        *impulse_value = manager->get_ammo_pickup_count(weapon_index);
                        impulse = *impulse_value > 0;
                        break;
                    }
                }
            }
        }
    }
    return impulse;
}

// @address 0x176500 chud_get_scoreboard_fade
extern "C" float chud_get_scoreboard_fade(long user_index)
{
    float one = real_constant_pool_one();
    game_globals_storage *globals = game_globals;
    bool game_active = false;
    if (globals != 0 && globals->game_in_progress && !globals->initializing && globals->map_active)
        game_active = true;
    if (game_active && globals->options.game_mode != _game_mode_ui_shell)
    {
        long rumble_index = controller_index_from_user_index(user_index);
        if (rumble_index != -1)
        {
            return one - c_gui_screen_scoreboard::get_scoreboard_alpha((e_controller_index)rumble_index);
        }
    }
    return one;
}

void __tls_set_g_main_gamestate_timing_data_allocator(void *new_address)
{
    g_main_gamestate_timing_data = (s_game_tick_time_samples *)new_address;
}

void __tls_set_g_beam_row_gpu_allocator(void *object)
{
    data_set_new_base_address((s_data_array **)&g_beam_gpu_row_data, (s_data_array *)object);
}

// 0x4712d0
// @address 0x488248 ?__tls_set_g_user_widget_allocator_0@@YAXPAX@Z
void __tls_set_g_user_widget_allocator_0(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_chud_widget_data[0], (s_data_array *)new_address);
}

// 0x4712e8
// @address 0x488260 ?__tls_set_g_user_widget_allocator_1@@YAXPAX@Z
void __tls_set_g_user_widget_allocator_1(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_chud_widget_data[1], (s_data_array *)new_address);
}

// 0x471300
// @address 0x488278 ?__tls_set_g_user_widget_allocator_2@@YAXPAX@Z
void __tls_set_g_user_widget_allocator_2(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_chud_widget_data[2], (s_data_array *)new_address);
}

// 0x471318
// @address 0x488290 ?__tls_set_g_user_widget_allocator_3@@YAXPAX@Z
void __tls_set_g_user_widget_allocator_3(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_chud_widget_data[3], (s_data_array *)new_address);
}

// 0x471340
// @address 0x4882b8 ?__tls_set_g_chud_persistent_global_data_allocator@@YAXPAX@Z
void __tls_set_g_chud_persistent_global_data_allocator(void *new_address)
{
    c_chud_manager::x_persistent_global_data = (c_chud_persistent_global_data *)new_address;
}

// @address 0x4882c8 map_quality_value_to_shader_value
extern "C" int map_quality_value_to_shader_value(int type)
{
    int result = -1;
    switch (type)
    {
    case 0:
    case 1:
        result = -1;
        break;
    case 2:
        result = 1;
        break;
    case 3:
        result = 0;
        break;
    }
    return result;
}

void c_chud_cinematic_fade::set_fade(float new_fade_value, float time)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x488878: shared constant-pool base register serves the 0.0f compare and the 0.5f rounding load
    float zero = k_real_constant_pool_half[-553];
#else
    float zero = 0.0f;
#endif
    if (time == zero) {
        m_fade_current = new_fade_value;
        m_fade_velocity = zero;
        m_fade_desired = new_fade_value;
        return;
    }

    int ticks_per_second = game_time_globals->tick_rate;
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x488878: shared constant-pool base register (loaded once at the 0.0f compare) supplies 0.5f
    int ticks = (int)((float)ticks_per_second * time + k_real_constant_pool_half[0]);
#else
    int ticks = (int)((float)ticks_per_second * time + 0.5f);
#endif
    if (ticks <= 1)
        ticks = 1;
    float difference = new_fade_value - m_fade_current;
    m_fade_desired = new_fade_value;
    m_fade_velocity = difference / (float)(long long)ticks;
}

// @address 0x488778 ?start@c_chud_directional_damage@@QAAXPBTreal_vector3d@@MFMMMPATreal_argb_color@@@Z
void c_chud_directional_damage::start(const real_vector3d *direction, float duration, short fade_function, float size,
    float inner_scale, float outer_scale, real_argb_color *color)
{
    s_instance *damage=&m_instances[get_oldest_index()];
    damage->direction=*direction;
    damage->fade_function=fade_function;
    damage->creation_time=game_time_get();
    damage->end_time=damage->creation_time+game_seconds_to_ticks_round(duration);
    damage->size=size;
    damage->inner_scale=inner_scale;
    damage->outer_scale=outer_scale;
    damage->color=*color;
}

class c_chud_persistent_user_data;
class c_chud_navpoint_manager;


// @address 0x4882a8 ?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z
void __tls_set_g_chud_persistent_user_data_allocator(void *new_address)
{
    c_chud_manager::x_persistent_user_data = (c_chud_persistent_user_data *)new_address;
}

// @address 0x489fa0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_user_data_allocator>::reserve_memory(const char *name, const char *type,
    unsigned int size, long alignment_bits)
{
    // match: 0x489fa0: folding alignment_bits to 0 keeps li r7,0 in the add_member argument setup
    __assume(alignment_bits == 0);
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, alignment_bits,
        __tls_set_g_chud_persistent_user_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member_index);
    __tls_set_g_chud_persistent_user_data_allocator(address);
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, member_index);
}

// @address 0x48a040 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_user_data_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x48a058 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_user_data_allocator>::deallocate(void *allocation)
{
    __tls_set_g_chud_persistent_user_data_allocator(0);
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// @address 0x4e7b8 ??_7?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z@@6B@
// @tu0-address 0x70a488 ??__Eg_chud_persistent_user_data_allocator@@YAXXZ
// @address 0x722df0 ??__Fg_chud_persistent_user_data_allocator@@YAXXZ
// @address 0x7e2574 ?g_chud_persistent_user_data_allocator@@3V?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_user_data_allocator@@YAXPAX@Z@@A
t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_user_data_allocator> g_chud_persistent_user_data_allocator;

// 0x471690
__forceinline void c_chud_equipment_effect_manager::initialize()
{
    memset(this, 0, sizeof(*this));
    reset_for_new_tick(0);
}

// @address 0x488608 ?initialize@c_chud_manager@@SAXXZ
void c_chud_manager::initialize()
{
    g_chud_widget_data[0] = (s_data_array *)data_new("chud widgets", 128, 24, 0, (c_allocation_base *)&g_user_widget_allocator_0);
    g_chud_widget_data[1] = (s_data_array *)data_new("chud widgets", 128, 24, 0, (c_allocation_base *)&g_user_widget_allocator_1);
    g_chud_widget_data[2] = (s_data_array *)data_new("chud widgets", 128, 24, 0, (c_allocation_base *)&g_user_widget_allocator_2);
    g_chud_widget_data[3] = (s_data_array *)data_new("chud widgets", 128, 24, 0, (c_allocation_base *)&g_user_widget_allocator_3);
    c_chud_persistent_global_data *persistent_global_data = (c_chud_persistent_global_data *)
        g_chud_persistent_global_data_allocator.reserve_memory("chud", "persistent user data", sizeof(c_chud_persistent_global_data), 0);
    c_chud_manager::x_persistent_global_data = persistent_global_data;
    persistent_global_data->m_equipment_effect_manager.initialize();
    c_chud_persistent_user_data *persistent_user_data = (c_chud_persistent_user_data *)
        g_chud_persistent_user_data_allocator.reserve_memory("chud", "persistent user data", 0xa200, 0);
    c_chud_manager::x_persistent_user_data = persistent_user_data;
    for (long user_index = 0; user_index < 4; user_index++)
        chud_persistent_user_data_initialize(&persistent_user_data[user_index], user_index);
}

// 0x471f20
// @address 0x488e98 chud_initialize
extern "C" void chud_initialize(void)
{
    c_chud_manager::initialize();
    g_cortana_globals = (s_cortana_globals *)g_cortana_globals_allocator.reserve_memory("chud",
        "cortana effect",
        16, 0);
}

// 0x472090 natural source

// 0x4721f0
static __forceinline bool chud_cinematic_letterbox_active()
{
    bool active = false;
    if (cinematic_globals)
        active = cinematic_globals->cinematic_in_progress && cinematic_globals->letter_box && cinematic_globals->letter_box_amount > 0.0f;
    return active;
}
// @address 0x489168 chud_should_draw_screen_saved_film
extern "C" unsigned char chud_should_draw_screen_saved_film(int user_index)
{
    bool result = true;
    if (user_index == -1)
    {
        result = 0;
    }
    else
    {
        s_director_storage *entry = &g_director_globals->directors[user_index];
        if (!entry->get_director()->should_draw_hud_saved_film()
            || c_gui_screen_scoreboard::is_scoreboard_displayed((e_controller_index)controller_index_from_user_index(user_index))
            || c_gui_screen_scoreboard::is_scoreboard_displayed(k_any_controller))
        {
            result = 0;
        }
        else
        {
            if (inl_cinematic_in_progress() && chud_cinematic_letterbox_active())
                result = 0;
        }
    }
    return result;
}

// 0x472440

struct D3DDevice;
// @address 0x140e80 chud_get_current_resolution
extern "C" long chud_get_current_resolution(long user_index)
{
    bool widescreen = rasterizer_get_is_widescreen()->fIsWideScreen != 0;
    long player_count = players_get_active_user_count();
    long player_index = player_get_user_from_controller(controller_index_from_user_index(user_index));
#if !defined(_XBOX) || defined(__clang__)
    if (splitscreen_full_height_view(player_count, player_index))
        player_count = 1; // a full-height view takes the single-player layout
    else if (widescreen && player_count > 1 && port_config_splitscreen_hud_shapes())
        player_count = 4; // the HUD of a full-width view takes its centred 16:9 part, as a quarter of the screen does
#endif
    if (!widescreen) {
        if (player_count > 1) {
            if (player_count >= 3 && (player_count != 3 || player_index != 0))
                return _chud_window_state_480i_quarterscreen;
            else
                return _chud_window_state_480_halfscreen;
        } else {
            return _chud_window_state_480i_fullscreen;
        }
    } else {
        rectangle2d bounds;
        ::c_rasterizer::get_display_pixel_bounds(&bounds);
        float width = bounds.x1;
        float height = bounds.y1;
        if (width * width < height * height * 2.3703704f) {
            if (player_count > 1) {
                if (player_count >= 3 && (player_count != 3 || player_index != 0))
                    return _chud_window_state_480p_quarterscreen;
                else
                    return _chud_window_state_480_halfscreen;
            } else {
                return _chud_window_state_480p_fullscreen;
            }
        } else {
            if (player_count > 1) {
                if (player_count >= 3 && (player_count != 3 || player_index != 0))
                    return _chud_window_state_720p_quarterscreen;
                else
                    return _chud_window_state_720p_halfscreen;
            } else {
                return _chud_window_state_720p_fullscreen;
            }
        }
    }
}

// @address 0x4893b8 chud_apply_distortion
extern "C" void chud_apply_distortion(int width, int height)
{
    long shader_count = chud_globals->shader_count;
    s_tag_reference *vertex_shader = 0;
    if (shader_count > 20)
        vertex_shader = &chud_globals->shaders[20].vertex_shader;
    s_tag_reference *pixel_shader = 0;
    if (shader_count > 20)
        pixel_shader = &chud_globals->shaders[20].pixel_shader;
    long vertex_shader_index = vertex_shader ? vertex_shader->index : -1;
    long pixel_shader_index = pixel_shader ? pixel_shader->index : -1;
    c_rasterizer::set_vertex_shader(
        c_rasterizer_vertex_shader::get(vertex_shader_index), _vertex_type_chud_simple, _transfer_vertex_none, _entry_point_albedo);
    c_rasterizer::set_pixel_shader(c_rasterizer_pixel_shader::get(pixel_shader_index), _entry_point_albedo);
    if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_additive) {
        D3DDevice *device = g_rasterizer_device;
        g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_additive;
        D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
        D3DDevice_SetRenderState_BlendOp(device, 0);
        D3DDevice_SetRenderState_SrcBlend(device, 1);
        D3DDevice_SetRenderState_DestBlend(device, 1);
    }
    c_rasterizer::set_z_buffer_mode(c_rasterizer::_z_buffer_mode_off);
    D3DDevice_SetRenderState_CullMode(g_rasterizer_device, 0);
    D3DDevice_SetRenderState_ColorWriteEnable(g_rasterizer_device, 15);
    c_rasterizer::set_aliased_surface_as_texture(3, c_rasterizer::_surface_chud_turbulence);
    c_rasterizer::draw_fullscreen_quad(width, height);
}

// 0x472580

// @address 0x4895d0 chud_picked_up_grenade
extern "C" void chud_picked_up_grenade(long user_index, long grenade_definition_index)
{
    if (user_index >= 0 && user_index < 4 && !game_is_playback()) {
        c_chud_impulse_manager::get(user_index)->picked_up_grenade(grenade_definition_index);
    }
}

// 0x472720


// @address 0x489858 chud_texture_cam_set

// 0x472968
// @address 0x4898e0 ?chud_get_widget_collection_and_definition@@YAXJJJPAPAUs_chud_widget_collection@@PAPAUs_chud_widget_base@@PA_N@Z
void chud_get_widget_collection_and_definition(
    long chud_definition_index, long collection_index, long widget_index, s_chud_widget_collection **widget_collection, s_chud_widget_base **widget_definition, bool *is_text_widget)
{
    *widget_collection = 0;
    *widget_definition = 0;
    if (chud_definition_index == -1)
        return;

    s_chud_definition *definition = (s_chud_definition *)tag_get('chdt', chud_definition_index);
    if (collection_index < 0 || collection_index >= definition->widget_collection_count)
        return;

    s_chud_widget_collection *entry = &(definition->widget_collections)[collection_index];
    int first_count = entry->bitmap_widget_count;
    *widget_collection = entry;

    void *element;
    if (widget_index < first_count) {
        element = &entry->bitmap_widgets[widget_index].base;
        if (is_text_widget)
            *is_text_widget = false;
    } else {
        element = &entry->text_widgets[widget_index - first_count].base;
        if (is_text_widget)
            *is_text_widget = true;
    }
    *widget_definition = (s_chud_widget_base *)element;
}

// @address 0x1bae80 ?deallocate@?$t_restricted_allocation_manager@$02$1?main_thread_combine_timing_data@@YAXPAX@Z$0A@$1?__tls_set_g_main_gamestate_timing_data_allocator@@YAX0@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, &main_thread_combine_timing_data, static_cast<void (*)(void *)>(0),
    &__tls_set_g_main_gamestate_timing_data_allocator>::deallocate(void *allocation)
{
    g_main_gamestate_timing_data = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x472a10

static __forceinline void chud_unattached_looping_sound_stop(long sound_index)
{
    game_looping_sound_datum *sound = &((game_looping_sound_datum *)game_looping_sound_data->data)[(unsigned short)sound_index];
    sound->flags.set(_game_looping_sound_unattached_stop_bit, true);
}
static __forceinline chud_sound_element_definition *chud_sound_block_get_element(s_tag_block *block, long index)
{
    return &((chud_sound_element_definition *)block->address)[index];
}
// @address 0x489988 ?chud_play_sound@@YAXJJPAUs_tag_block@@PAJPAG@Z
void chud_play_sound(long user_index, long type_flags, s_tag_block *sounds, long *sound_handles, unsigned short *sound_flags)
{
#if !defined(_XBOX) || defined(__clang__)
    if (campaign_bot_user(user_index))
        return;
#endif
    for (short i = 0; i < sounds->count && i < 8; i++)
    {
        chud_sound_element_definition *reference = chud_sound_block_get_element(sounds, i);
        if ((reference->type_flags & type_flags) != 0)
        {
            switch (reference->chief_sound.group_tag)
            {
            case 'lsnd':
                if (sound_handles[i] == -1)
                    sound_handles[i] = ::unattached_looping_sound_start(reference->chief_sound.index, -1, reference->scale);
                break;
            case 'snd!':
                if (sound_handles[i] == -1 || ((1 << i) & *sound_flags) == 0)
                {
                    if (sound_handles[i] != -1)
                        sound_stop_impulse(sound_handles[i]);
                    sound_handles[i] = ::unspatialized_impulse_sound_new(reference->chief_sound.index, reference->scale);
                }
                break;
            }
            *sound_flags |= (1 << i);
        }
        else if (sound_handles[i] != -1)
        {
            if (reference->chief_sound.group_tag == 0x6c736e64u)
                chud_unattached_looping_sound_stop(sound_handles[i]);
            sound_handles[i] = -1;
            *sound_flags &= ~(1 << i);
        }
    }
}

// 0x472cf8
// @address 0x489c70 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_0@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_0>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}


// 0x472db8
// @address 0x489d30 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_1@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_1>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x472e60
// @address 0x489dd8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_1@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_1>::deallocate(void *allocation)
{
    g_chud_widget_data[1] = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x472e88
// @address 0x489e00 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_2@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_2>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x472f30
// @address 0x489ea8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_2@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_2>::deallocate(void *allocation)
{
    g_chud_widget_data[2] = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x472f58
// @address 0x489ed0 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_3@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_3>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x473000
// @address 0x489f78 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_3@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_3>::deallocate(void *allocation)
{
    g_chud_widget_data[3] = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x473100
// @address 0x48a078 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_global_data_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_chud_persistent_global_data_allocator::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits)
{
    long member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, 0, __tls_set_g_chud_persistent_global_data_allocator, 0, 0);
    unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
    void *address = g_restricted_address[k_game_state_shared_region] + offset;
    m_thread_id = get_current_thread_index();
    m_member_index = member_index;
    __tls_set_g_chud_persistent_global_data_allocator(address);
    return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// 0x4731a0
// @address 0x48a118 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_global_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_global_data_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x4731b8
// @address 0x48a130 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_chud_persistent_global_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_global_data_allocator>::deallocate(void *allocation)
{
    long value = m_member_index;
    c_chud_manager::x_persistent_global_data = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

// 0x487820
// @address 0x49eaf0 ?__tls_set_g_cortana_globals_allocator@@YAXPAX@Z
void __tls_set_g_cortana_globals_allocator(void *new_address)
{
    g_cortana_globals = (s_cortana_globals *)new_address;
}

// 0x4878c8

// @address 0x49eb98 chud_stop_screen_effect
extern "C" void chud_stop_screen_effect(void)
{
    if (g_cortana_globals->cortana_effect_index != -1) {
        s_cortana_effect_definition *definition =
            (s_cortana_effect_definition *)tag_get('crte', g_cortana_globals->cortana_effect_index);
        g_cortana_globals->cortana_effect_index = -1;
        g_camera_script_globals->internal_cinematic.render_main_camera_to_texture_camera = false;
        g_render_texture_camera_globals->active = false;
        g_render_texture_camera_globals->bink_is_active = false;
        if (definition->cinematic_scene.index != -1)
            cinematic_reset_scene_and_show_chud();
    }
}

// 0x487930

// @address 0x49ec00 cortana_effect_play
extern "C" void cortana_effect_play(long activation_name)
{
    if (activation_name == -1)
        return;
    s_cortana_effect_definition *definition =
        (s_cortana_effect_definition *)((cache_file_tag_instance *)global_tag_instances)[(unsigned short)activation_name].definition;
    s_cortana_globals *cortana_globals = g_cortana_globals;
    cortana_globals->cortana_effect_index = activation_name;
    cortana_globals->cortana_effect_tick = 0;
    cortana_globals->cortana_effect_start_game_tick = game_time_globals->time;
    cortana_globals->cortana_effect_length = definition->effect_length_ticks;
    if (definition->cinematic_scene.index == -1)
        return;
    long flag_count = global_scenario->cutscene_flags.count();
    long flag_index = 0;
    if (flag_count > 0) {
        long flag_id = definition->cinematic_anchor_name;
        do {
            if (global_scenario->cutscene_flags.begin()[flag_index].name == flag_id)
                break;
            flag_index = flag_index + 1;
        } while (flag_index < flag_count);
    }
    if (flag_index != flag_count) {
        g_camera_script_globals->enabled = true;
        g_camera_script_globals->first_update = true;
    }
}

// 0x4879e8
static __forceinline void chud_cycle_color_set(float *color, float r, float g, float b)
{
    color[0] = r;
    color[1] = g;
    color[2] = b;
}

// @address 0x49ecb8 cortana_build_hsv_constants
extern "C" void cortana_build_hsv_constants(float hue, float saturation, float *out_scales)
{
    float seconds = hue * 0.016666668f;
    int sector = (int)(float)floor((double)seconds) % 6;
    float fraction = seconds - (float)(double)sector;
    float complement = (float)(1.0 - saturation);
    float fall = (float)(1.0 - fraction * saturation);
    float rise = (float)(1.0 - (1.0 - fraction) * saturation);
    switch (sector) {
    case 0: chud_cycle_color_set(out_scales, 1.0f, rise, complement); break;
    case 1: chud_cycle_color_set(out_scales, fall, 1.0f, complement); break;
    case 2: chud_cycle_color_set(out_scales, complement, 1.0f, rise); break;
    case 3: chud_cycle_color_set(out_scales, complement, fall, 1.0f); break;
    case 4: chud_cycle_color_set(out_scales, rise, complement, 1.0f); break;
    case 5: chud_cycle_color_set(out_scales, 1.0f, complement, fall); break;
    }
}

// 0x4889d8
// @address 0x49fca8 ?reserve_memory@c_chud_state_allocator@@QAAPAXPBD0IJ@Z
void *c_chud_state_allocator::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x49fca8: value range assumption guides branch lowering
    __assume(alignment_bits == 0);
    long member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment_bits, __tls_set_g_cortana_globals_allocator, 0, 0);
    __tls_set_g_cortana_globals_allocator(restricted_region_get_member_address(k_game_state_shared_region, member_index));
    m_member_index = member_index;
    m_owner_thread_index = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, member_index);
}

// 0x488a78
// @address 0x49fd48 ?allocate@c_chud_state_allocator@@UAAPAXIPBD@Z
void *c_chud_state_allocator::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x488a90
// @address 0x49fd60 ?deallocate@c_chud_state_allocator@@UAAXPAX@Z
void c_chud_state_allocator::deallocate(void *allocation)
{
    __tls_set_g_cortana_globals_allocator(0);
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// 0x4e4618

typedef char s_chud_curve_follower_size[(sizeof(s_chud_curve_follower) == 0x34) ? 1 : -1];
typedef char s_chud_curve_follower_secondary_offset[(offsetof(s_chud_curve_follower, secondary) == 0x28) ? 1 : -1];

static __forceinline s_chud_curve_key_3d *chud_curve_get_key_3d(s_chud_curve_3d *c, int i)
{
#ifdef HALO3_64BIT
    return (s_chud_curve_key_3d *)c->keys + i;
#else
    s_chud_curve_key_3d **data = &c->keys;
    s_chud_curve_key_3d *&ref = *data;
    return ref + i;
#endif
}
static __forceinline void chud_curve_interpolate_3d(const real_point3d *a, const real_point3d *b, float t, real_point3d *out)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    out->x = dx * t + a->x;
    out->y = dy * t + a->y;
    out->z = dz * t + a->z;
}
static __forceinline int chud_curve_find_key_3d(s_chud_curve_3d *c, unsigned int frame)
{
    int i = 0;
    int count = c->count;
    if (count > 0) {
        s_chud_curve_key_3d *key = c->keys;
        do {
            if (key->frame >= frame) break;
            ++i;
            ++key;
        } while (i < count);
    }
    return i;
}

// 0x4e44b8
// @address 0x4fe0c8 chud_compute_curve_value_3d
// match: 0x4fe0c8: pointer __restrict qualifier prevents alias reload
extern "C" bool chud_compute_curve_value_3d(void *curve, unsigned long frame, bool smooth, real_point3d *__restrict out)
{
    s_chud_curve_3d *c = (s_chud_curve_3d *)curve;
    bool result = false;
    int i = chud_curve_find_key_3d(c, frame);
    if (i != 0 && i != c->count) {
        s_chud_curve_key_3d *key = chud_curve_get_key_3d(c, i);
        unsigned int start = key[-1].frame;
        unsigned int span = key->frame - start;
        if ((int)span > 1) {
            float t = (float)(frame - start) / (float)span;
            if (smooth) {
                t = (float)(1.0 - ((float)::cos((double)(t * 3.1415927f)) + 1.0f) * 0.5f);
            }
            chud_curve_interpolate_3d(&key[-1].value, &key->value, t, out);
            return true;
        } else {
            *out = key->value;
            result = true;
        }
    }
    return result;
}

static __forceinline s_chud_curve_key_2d *chud_curve_get_key_2d(s_chud_curve_2d *c, int i)
{
#ifdef HALO3_64BIT
    return (s_chud_curve_key_2d *)c->keys + i;
#else
    s_chud_curve_key_2d **data = &c->keys;
    s_chud_curve_key_2d *&ref = *data;
    return ref + i;
#endif
}
static __forceinline void chud_curve_interpolate_2d(const real_point2d *a, const real_point2d *b, float t, real_point2d *out)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    out->x = dx * t + a->x;
    out->y = dy * t + a->y;
}
static __forceinline int chud_curve_find_key_2d(s_chud_curve_2d *c, unsigned int frame)
{
    int i = 0;
    int count = c->count;
    if (count > 0) {
        s_chud_curve_key_2d *key = c->keys;
        do {
            if (key->frame >= frame) break;
            ++i;
            ++key;
        } while (i < count);
    }
    return i;
}

// 0x4e42a0
// @address 0x4fdeb0 chud_compute_curve_value_2d
// match: 0x4fdeb0: pointer __restrict qualifier prevents alias reload
extern "C" bool chud_compute_curve_value_2d(s_chud_curve_2d *c, unsigned int frame, unsigned char smooth, real_point2d *__restrict out)
{
    bool result = false;
    int i = chud_curve_find_key_2d(c, frame);
    if (i != 0 && i != c->count) {
        s_chud_curve_key_2d *key = chud_curve_get_key_2d(c, i);
        unsigned int start = key[-1].frame;
        unsigned int span = key->frame - start;
        if ((int)span > 1) {
            float t = (float)(frame - start) / (float)span;
            if (smooth) {
                t = (float)(1.0 - ((float)::cos((double)(t * 3.1415927f)) + 1.0f) * 0.5f);
            }
            chud_curve_interpolate_2d(&key[-1].value, &key->value, t, out);
            return true;
        } else {
            *out = key->value;
            result = true;
        }
    }
    return result;
}

// @address 0x4fe228 chud_compute_follower_value_3d
extern "C" void chud_compute_follower_value_3d(s_chud_curve_follower *follower, unsigned long frame, real_point3d *position,
    real_point3d *offset, real_point3d *secondary)
{
    *position = follower->position;
    bool smooth = (follower->flags & 1) != 0;
    if (follower->curve.count != 0) {
        real_point3d delta;
        if (chud_compute_curve_value_3d(follower->curve.address, frame, smooth, &delta)) {
            position->x = position->x + delta.x;
            position->y = position->y + delta.y;
            position->z = position->z + delta.z;
        }
    }
    if (offset != 0)
        *offset = follower->offset;
    if (secondary != 0)
        *secondary = follower->secondary;
}


// 0x4e43e8
typedef char s_chud_curve_follower_2d_size[(sizeof(s_cortana_effect_3d) == 0x30) ? 1 : -1];
typedef char s_chud_curve_follower_2d_dest_mix_offset[(offsetof(s_cortana_effect_3d, dest_mix) == 0x24) ? 1 : -1];

// @address 0x4fdff8 chud_compute_follower_value_2d
extern "C" void chud_compute_follower_value_2d(s_cortana_effect_3d *follower, unsigned long frame, real_point2d *position,
    real_point3d *offset, real_point3d *secondary)
{
    *position = follower->effect_default;
    bool smooth = (follower->flags & 1) != 0;
    if (follower->effect_animation.count != 0) {
        real_point2d delta;
        if (chud_compute_curve_value_2d((s_chud_curve_2d *)follower->effect_animation.address, frame, smooth, &delta)) {
            position->x = position->x + delta.x;
            position->y = position->y + delta.y;
        }
    }
    if (offset != 0)
        *offset = follower->source_mix;
    if (secondary != 0)
        *secondary = follower->dest_mix;
}

struct s_chud_shared_persistent_user_data;


static __forceinline void chud_strip_set_point2d(real_point2d *point, float x, float y)
{
    point->x = x;
    point->y = y;
}


static __forceinline void chud_strip_add_quad(s_widget_geometry *geometry, const s_cortana_tentacle_point *points, long index, float u0,
    float u1, float side)
{
    const s_cortana_tentacle_point *a = &points[index];
    const s_cortana_tentacle_point *b = &points[index + 1];
    long quad_index = geometry->quad_count++;
    s_widget_geometry_quad_simple *quad = &geometry->quads[quad_index];
    quad->corners[0].position = a->position;
    chud_strip_set_point2d(&quad->corners[0].texcoord, u0, 1.0f);
    float a_width = a->width;
    point_from_line2d(&a->position, &a->tangent, a_width * side, &quad->corners[1].position);
    chud_strip_set_point2d(&quad->corners[1].texcoord, u0, 0.0f);
    float b_width = b->width;
    point_from_line2d(&b->position, &b->tangent, b_width * side, &quad->corners[2].position);
    chud_strip_set_point2d(&quad->corners[2].texcoord, u1, 0.0f);
    quad->corners[3].position = b->position;
    chud_strip_set_point2d(&quad->corners[3].texcoord, u1, 1.0f);
}

// @address 0x49f0e0 cortana_effect_build_tentacle_geometry
extern "C" void cortana_effect_build_tentacle_geometry(const s_cortana_tentacle_point *tentacle, s_widget_geometry *geometry)
{
    geometry->quad_count = 0;
    for (long i = 0; i < 31; i++)
    {
        float u0 = (float)i / 31.0f;
        float u1 = (float)(i + 1) / 31.0f;
        chud_strip_add_quad(geometry, tentacle, i, u0, u1, -1.0f);
        chud_strip_add_quad(geometry, tentacle, i, u0, u1, 1.0f);
    }
}

static __forceinline void chud_find_widget_collection_and_definition(
    long tag_index, long collection_index, long widget_index, s_chud_widget_collection **collection, s_chud_widget_base **widget)
{
    *collection = 0;
    *widget = 0;
    if (tag_index != -1)
    {
        s_chud_definition *definition = (s_chud_definition *)tag_get('chdt', tag_index);
        if (collection_index >= 0 && collection_index < definition->widget_collection_count)
        {
            *collection = &definition->widget_collections[collection_index];
            *widget = (*collection)->get_widget_by_index(widget_index);
        }
    }
}

// @address 0x1456b0 ?compute_desired_widget_state@c_chud_update_user_data@@QAAJJJJJJPA_N@Z
long c_chud_update_user_data::compute_desired_widget_state(
    long user_index, long chud_definition_index, long collection_index, long widget_index, long weapon_index, bool *hidden)
{
    return compute_desired_widget_state(user_index, chud_definition_index, collection_index, widget_index, weapon_index,
        hidden, s_chud_widget_conditions(*this));
}

long c_chud_update_user_data::compute_desired_widget_state(
    long user_index, long collection_tag_index, long collection_index, long widget_index, long object_index, bool *hidden,
    const s_chud_widget_conditions &conditions)
{
    long state = _widget_state_off;
    // match: preserve the write summary so callers reload widget state.
    this->user_index = this->user_index;
    *hidden = false;
    s_chud_widget_collection *collection;
    s_chud_widget_base *widget;
    chud_find_widget_collection_and_definition(collection_tag_index, collection_index, widget_index, &collection, &widget);
    if (collection && widget)
    {
        const s_chud_definition_weapon_state *weapon = find_weapon_state(object_index);
        if (!weapon && object_index != -1)
            return _widget_state_off;
        if (widget_definition_type_is_impulse(widget, collection, object_index))
        {
            long count;
            if (widget_definition_should_be_impulse(user_index, widget, collection, object_index, &count) &&
                chud_widget_active(this->user_index, widget, collection, weapon, conditions))
                state = _widget_state_impulse;
        }
        else if (chud_widget_active(this->user_index, widget, collection, weapon, conditions))
        {
            if (chud_widget_flashing(widget, collection, weapon, conditions.flashing))
                state = _widget_state_flashing;
            else
                state = _widget_state_active;
        }
        if (state != _widget_state_off && chud_widget_hidden(widget, collection, conditions.hide))
            *hidden = true;
    }
    return state;
}

// @address 0x140b60 chud_get_saved_film_progress
extern "C" void chud_get_saved_film_progress(s_saved_film_hud_interface_state *progress)
{
    long length = saved_film_history_globals.estimated_length_in_ticks;
    // match: 0x140b60: plain peek() load swaps two registers at +0x61/+0x6d; the tick is read as a volatile long
    long tick = const_cast<const volatile long &>(g_universal_saved_film_tick.value);
    progress->duration_in_seconds = game_ticks_to_seconds(length);
    progress->marker_position_in_seconds = game_ticks_to_seconds(tick);
    progress->number_of_chapters_available = saved_film_history_record_manager_chapter_count(saved_film_history_globals.archive_records);
    progress->buffered_theta = 0.0f;
    for (long i = 0; i < 10; i++)
        progress->chapter_mark_theta[i] = 0.0f;
    float *marker = progress->chapter_mark_theta;
    long earliest = length;
    for (long i = 0; i < 16; i++)
    {
        s_saved_film_history_archive_record *entry = &saved_film_history_globals.archive_records[i];
        if (entry->valid)
        {
            if (entry->chapter)
                *marker++ = game_ticks_to_seconds(entry->film_tick) / progress->duration_in_seconds;
            if (!entry->chapter && entry->film_tick < earliest)
                earliest = entry->film_tick;
        }
    }
    float fraction = length > 0 ? (float)tick / (float)length : 0.0f;
    progress->current_position_theta = fraction;
    progress->buffered_theta = fraction;
    if (earliest != length)
        progress->buffered_theta = length > 0 ? game_ticks_to_seconds(earliest) / progress->duration_in_seconds : 0.0f;
    progress->recording_start_theta = 0.0f;
    progress->recording = false;
}

// @address 0x7e264c g_chud_turn_yaw_wrap
float g_chud_turn_yaw_wrap = 6.28318548f;
// @address 0x7e2650 g_chud_turn_yaw_limit
float g_chud_turn_yaw_limit = 3.14159274f;

static __forceinline float chud_angle_difference(float a, float b)
{
    float half_circle = k_player_control_half_turn;
    float full_circle = k_player_control_full_turn;
    float difference = a - b;
    float delta = difference;
    if (delta >= half_circle)
        delta -= full_circle;
    if (delta <= -half_circle)
        delta += full_circle;
    return delta;
}

// @address 0x146e78 chud_point_tracker_clamp_target_vector_to_cone
extern "C" void chud_point_tracker_clamp_target_vector_to_cone(const real_vector3d *target_vector, const real_vector3d *cone_vector,
    const real_euler_angles2d *cone_center_angles, float cone_angle, real_vector3d *out_vector, float *behind_us_yaw_sign)
{
    *out_vector = *target_vector;
    real_euler_angles2d current_angles;
    float yaw_delta;
    float pitch_difference;
    {
        real_euler_angles2d desired_angles;
        euler_angles2d_from_vector3d(&desired_angles, target_vector);
        euler_angles2d_from_vector3d(&current_angles, cone_vector);
        if (cone_center_angles)
        {
            real_vector3d reference_vector;
            vector3d_from_euler_angles2d(&reference_vector, cone_center_angles);
            if (dot_product3d(cone_vector, &reference_vector) > (float)cos(10.0 * 0.017453292f))
                current_angles = *cone_center_angles;
        }
        yaw_delta = chud_angle_difference(desired_angles.yaw, current_angles.yaw);
        pitch_difference = desired_angles.pitch - current_angles.pitch;
    }
    float turn_yaw_delta = yaw_delta;
    float pitch_delta = pitch_difference;
    if (behind_us_yaw_sign)
    {
        float previous_direction = *behind_us_yaw_sign;
        if ((float)fabs(yaw_delta) > g_chud_turn_yaw_limit - 0.5235988f)
        {
            if (previous_direction > 0.0f && yaw_delta < 0.0f)
                turn_yaw_delta = yaw_delta + g_chud_turn_yaw_wrap;
            else if (previous_direction < 0.0f && yaw_delta > 0.0f)
                turn_yaw_delta = yaw_delta - g_chud_turn_yaw_wrap;
        }
        *behind_us_yaw_sign = turn_yaw_delta > 0.0f ? 1.0f : -1.0f;
    }
    float magnitude = sqrtf(turn_yaw_delta * turn_yaw_delta + pitch_delta * pitch_delta);
    if (magnitude > cone_angle)
    {
        float scale = cone_angle / magnitude;
        real_euler_angles2d limited_angles;
        limited_angles.yaw = current_angles.yaw + turn_yaw_delta * scale;
        limited_angles.pitch = current_angles.pitch + pitch_delta * scale;
        vector3d_from_euler_angles2d(out_vector, &limited_angles);
    }
}

static __forceinline unsigned long chud_random_value(unsigned long *seed)
{
    return random_seed_next(seed) >> 16;
}

static __forceinline float chud_random_fraction(unsigned long *seed)
{
    return (float)chud_random_value(seed) * k_random_word_normalization;
}

static __forceinline void chud_damage_flash_get_angles(long unit_index, const real_point3d *position, real_euler_angles2d *angles)
{
    real_point3d head_position;
    real_vector3d direction;
    unit_get_head_position(unit_index, &head_position);
    vector_from_points3d(position, &head_position, &direction);
    normalize3d(&direction);
    euler_angles2d_from_vector3d(angles, &direction);
}

// @address 0x75043c g_tentacle_config
s_tentacle_config g_tentacle_config = { -1.5f, 1.0f, 0.17f, 0.03f, -0.1f, 0.05f, 0.8f, 0.6f, 0.1f, 0.2f };


static __forceinline float chud_strip_scales(long strip_index, float *center_scale, float *width_scale)
{
    short function = _periodic_function_wander;
    float bias = 1.0f;
    float half = 0.5f;
    float strip_spacing = 53.4070778f;
    float center_offset = 21.9911499f;
    float width_offset = 28.274334f;
    s_cortana_globals *cortana_globals = g_cortana_globals;
    long ticks = cortana_globals->cortana_effect_tick;
    float wave_speed = g_tentacle_config.k_normal_time_scale;
    long rate = game_time_globals->tick_rate;
    float phase = (float)strip_index * strip_spacing + (float)ticks * wave_speed / (float)rate;
    *center_scale = (periodic_function_evaluate(function, phase + center_offset) + bias) * half;
    *width_scale = (periodic_function_evaluate(function, phase + width_offset) + bias) * half;
    return phase;
}


// @address 0x13bbc0 cortana_effect_get_fov_scale
extern "C" float cortana_effect_get_fov_scale(void)
{
    float one = 1.0f;
    float result = one;
    s_cortana_globals *cortana_globals = g_cortana_globals;
    if (cortana_globals->cortana_effect_index != -1)
    {
        s_cortana_effect_definition *definition =
            (s_cortana_effect_definition *)tag_get('crte', cortana_globals->cortana_effect_index);
        if (definition->background_effect_params.s_tag_block::count != 0)
        {
            s_cortana_background_effect_params *reference = (s_cortana_background_effect_params *)definition->background_effect_params.address;
            if (reference != 0 && reference->fov_effect.count != 0)
            {
                real_point2d position;
                real_point3d scratch;
                chud_compute_follower_value_2d((s_cortana_effect_3d *)reference->fov_effect.address, cortana_globals->cortana_effect_tick, &position,
                    &scratch, &scratch);
                result = position.x;
            }
        }
    }
    return result;
}

// @address 0x1765d8 chud_get_cinematic_fade
extern "C" float chud_get_cinematic_fade(void)
{
    float one = 1.0f;
    float result = one;
    s_cortana_globals *cortana_globals = g_cortana_globals;
    if (cortana_globals->cortana_effect_index != -1)
    {
        s_cortana_effect_definition *definition =
            (s_cortana_effect_definition *)tag_get('crte', cortana_globals->cortana_effect_index);
        if (definition->background_effect_params.s_tag_block::count != 0)
        {
            s_cortana_background_effect_params *reference = (s_cortana_background_effect_params *)definition->background_effect_params.address;
            if (reference != 0 && reference->chud_alpha_effect.count != 0)
            {
                real_point2d position;
                real_point3d scratch;
                chud_compute_follower_value_2d((s_cortana_effect_3d *)reference->chud_alpha_effect.address, cortana_globals->cortana_effect_tick, &position,
                    &scratch, &scratch);
                result = position.x;
            }
        }
    }
    return result;
}

// @address 0x49ee38 cortana_effect_build_tentacle
extern "C" void cortana_effect_build_tentacle(long tentacle_index, s_cortana_tentacle_point *tentacle)
{
    float center_scale;
    float width_scale;
    float phase = chud_strip_scales(tentacle_index, &center_scale, &width_scale);
    for (long i = 0; i < 32; i++)
    {
        s_cortana_tentacle_point *point = &tentacle[i];
        float t = (float)i / 31.0f;
        float center = g_tentacle_config.k_y_min +
            (g_tentacle_config.k_y_max - g_tentacle_config.k_y_min) * t * center_scale;
        float width_t = (float)pow((double)t, 0.5);
        float wave_phase = g_tentacle_config.k_delta_time * t + phase;
        float y = (periodic_function_evaluate(_periodic_function_wander, wave_phase + 1.0f) - 0.5f) *
                (g_tentacle_config.k_y_wobble_min +
                    (g_tentacle_config.k_y_wobble_max - g_tentacle_config.k_y_wobble_min) * t) +
            center;
        float x = (periodic_function_evaluate(_periodic_function_wander, wave_phase) - 0.5f) *
            (g_tentacle_config.k_x_wobble_min +
                (g_tentacle_config.k_x_wobble_max - g_tentacle_config.k_x_wobble_min) * t);
        point->position.x = x;
        point->position.y = y;
        point->width = g_tentacle_config.k_width_min +
            (g_tentacle_config.k_width_max - g_tentacle_config.k_width_min) * width_t * width_scale;
    }
    for (long i = 0; i < 32; i++)
    {
        real_vector2d direction;
        if (i == 0)
            vector_from_points2d(&tentacle[i + 1].position, &tentacle[i].position, &direction);
        else if (i == 31)
            vector_from_points2d(&tentacle[i].position, &tentacle[i - 1].position, &direction);
        else
            vector_from_points2d(&tentacle[i + 1].position, &tentacle[i - 1].position, &direction);
        if (normalize2d(&direction) == 0.0f)
            direction = k_real_math_identity_matrix_storage.left.xy;
        tentacle[i].tangent.i = -direction.j;
        tentacle[i].tangent.j = direction.i;
    }
}


// @address 0x49f2a0 cortana_effect_render_tentacles
extern "C" void cortana_effect_render_tentacles(void)
{
    s_cortana_globals *cortana_globals = g_cortana_globals;
    if (cortana_globals->cortana_effect_index != -1)
    {
        s_cortana_effect_definition *definition =
            (s_cortana_effect_definition *)tag_get('crte', cortana_globals->cortana_effect_index);
        if (definition->texcam_effect_params.count != 0)
        {
            s_chud_cinematic_curve_set *reference = (s_chud_cinematic_curve_set *)definition->texcam_effect_params.address;
            if (reference != 0 && reference->channels[2].count != 0)
            {
                real_point2d position;
                real_point3d scratch;
                chud_compute_follower_value_2d((s_cortana_effect_3d *)reference->channels[2].address, cortana_globals->cortana_effect_tick, &position,
                    &scratch, &scratch);
                if (position.y > 0.0f && chud_globals != 0 && chud_globals->flood_texture.index != -1 &&
                    chud_globals->cinematic_strip_resource.index != -1)
                {
                    for (long strip_index = 0; strip_index < 50; strip_index++)
                    {
                        s_widget_geometry geometry;
                        geometry.texture_reference = -1;
                        s_cortana_tentacle strip;
                        cortana_effect_build_tentacle(strip_index, strip.control_points);
                        cortana_effect_build_tentacle_geometry(strip.control_points, &geometry);
                        cortana_effect_draw_tentacle_geometry(strip_index, 50, position.x, position.y, &geometry);
                    }
                }
            }
        }
    }
}
static __forceinline const s_observer_result *chud_user_observer_camera(long user_index)
{
    return &g_observer_globals->observers[user_index].result;
}
static __forceinline rectangle2d *chud_set_rectangle2d(rectangle2d *rectangle, short x0, short y0, short x1, short y1)
{
    rectangle->x0 = x0;
    rectangle->y0 = y0;
    rectangle->x1 = x1;
    rectangle->y1 = y1;
    return rectangle;
}

struct s_chud_shared_persistent_user_data;

// @address 0x145400 ?update@c_chud_cortana_effect@@QAAXJ@Z
void c_chud_cortana_effect::update(long user_index)
{
 for (long i = 0; i < 2; i++)
 {
  if (m_sounds[i] == 0)
   m_sounds[i] = -1;
  if (m_sound_handles_far[i] == 0)
   m_sound_handles_far[i] = -1;
 }
 object_marker marker;
 if (m_suck_enabled && m_suck_object_index != -1 && global_scenario != 0 &&
  object_try_and_get_and_verify_type(m_suck_object_index, -1) != 0 &&
  internal_object_get_markers_by_string_id(m_suck_object_index, m_suck_marker_id, &marker, 1, false) != 0)
 {
  m_effect_origin = marker.matrix.position;
  m_desired_power = 1.0f;
 }
 else
  m_desired_power = 0.0f;
 if (m_current_power != m_desired_power)
 {
  m_current_power = m_current_power + PIN(m_desired_power - m_current_power, -0.06666667f, 0.06666667f);
 }
 if (m_current_power > 0.0f)
 {
  const s_chud_cortana_definition *cortana = (const s_chud_cortana_definition *)tag_block_get_element_with_size(
      &chud_globals->cortana_configs, 0, sizeof(s_chud_cortana_definition));
  const s_chud_cortana_suck_definition *suck = (const s_chud_cortana_suck_definition *)tag_block_get_element_with_size(
      &cortana->suck_definitions, 0, sizeof(s_chud_cortana_suck_definition));
  const real_point3d *camera = &chud_user_observer_camera(user_index)->position;
  float distance = sqrtf(distance_squared3d(camera, &m_effect_origin)) / m_range_multiplier;
  m_cortana_distance_t = PIN(distance / suck->maximum_distance, 0.0f, 1.0f);
  compute_effect_config(user_index);
  update_noise(m_effect_blend);
 }
 else
 {
  for (long i = 0; i < 2; i++)
  {
   if (m_sounds[i] != -1)
   {
    chud_unattached_looping_sound_stop(m_sounds[i]);
    m_sounds[i] = -1;
   }
   if (m_sound_handles_far[i] != -1)
   {
    chud_unattached_looping_sound_stop(m_sound_handles_far[i]);
    m_sound_handles_far[i] = -1;
   }
  }
  m_near_config_flags = 0;
  m_far_config_flags = 0;
 }
}

struct c_chud_messaging_manager;
    __forceinline void c_chud_messaging_manager::update(long user_index)
    {
        chud_post_action_response(user_index);
        chud_messaging_manager_update_messages(this, user_index);
        update_medals(user_index);
        update_state_messages(user_index);
    }



__forceinline void c_chud_directional_damage::reset()
{
    for (long i = 0; i < 4; i++)
    {
        s_instance *entry = &m_instances[i];
        entry->point_tracker.m_active = false;
        entry->point_tracker.m_behind_camera_yaw_sign = 0.0f;
        entry->creation_time = 0;
        entry->end_time = 0;
        entry->arrow_alpha = 0.0f;
        entry->arrow_yaw = 0.0f;
        entry->arrow_behind_us_yaw_sign = 0.0f;
    }
}

static __forceinline void chud_impulse_manager_reset(c_chud_impulse_manager *manager)
{
    manager->m_ammo_pickup_count = 0;
    for (long i = 0; i < 4; i++)
        manager->m_grenade_pickups[i] = 0;
}


static __forceinline void chud_persistent_display_state_reset(s_chud_shared_persistent_user_data *data)
{
    memset(data, 0, sizeof(*data));
    data->cortana_effect.m_desired_power = 0.0f;
    data->cortana_effect.m_current_power = 0.0f;
    data->cortana_effect.m_sounds[0] = -1;
    data->cortana_effect.m_range_multiplier = 1.0f;
    long *indices = &data->cortana_effect.m_sound_handles[1];
    indices[0] = -1;
    indices[1] = -1;
    indices[2] = -1;
    for (long i = 1; i >= 0; i--)
        data->cortana_effect.m_states[i] = 0;
    data->widget_list_heads[0] = -1;
    data->widget_list_heads[1] = -1;
}

__forceinline void c_chud_persistent_user_data::initialize_sounds(long user_index)
{
    memset(m_last_sound_handles, 255, sizeof(m_last_sound_handles));
    m_sound_flags = 0;
}

__forceinline long c_chud_persistent_user_data::get_active_chud_definition_index(long chud_definition_index, long weapon_index)
{
    long result = -1;
    for (long i = 0; i < 8; i++)
    {
        if (m_persistent_definitions[i].chud_definition_index == chud_definition_index && m_persistent_definitions[i].weapon_index == weapon_index)
        {
            result = i;
            break;
        }
    }
    return result;
}

__forceinline long c_chud_persistent_user_data::add_active_chud_definition_index(long chud_definition_index, long weapon_index,
    bool *full_delete_happened)
{
    long i;
    for (i = 0; i < 8; i++)
    {
        if (m_persistent_definitions[i].chud_definition_index == -1 && m_persistent_definitions[i].weapon_index == -1)
            break;
    }
    if (i >= 8)
    {
        reset();
        data_delete_all((s_data_array *)g_chud_widget_data[m_user_index]);
        *full_delete_happened = true;
        i = 0;
    }
    m_persistent_definitions[i].chud_definition_index = chud_definition_index;
    m_persistent_definitions[i].weapon_index = weapon_index;
    return i;
}

__forceinline void c_chud_persistent_user_data::active_chud_definition_notify_widget_created(long active_definition_num)
{
    m_persistent_definitions[active_definition_num].active_widget_count++;
}

__forceinline void c_chud_persistent_user_data::active_chud_definition_notify_widget_deleted(long active_definition_num)
{
    if (--m_persistent_definitions[active_definition_num].active_widget_count == 0)
    {
        m_persistent_definitions[active_definition_num].chud_definition_index = -1;
        m_persistent_definitions[active_definition_num].weapon_index = -1;
    }
}

__forceinline void c_chud_persistent_user_data::update_sounds(long user_index, c_chud_update_user_data *update_data)
{
    unsigned long sound_flags = update_data->get_sound_flags();
    s_chud_skin_info *row = &chud_globals->skins[chud_get_active_skin_index(user_index)];
    if (((1UL << ((s_director_globals *)g_director_globals)->director_info[user_index].perspective) & (FLAG(_director_perspective_first_person) | FLAG(_director_perspective_third_person))) == 0)
        sound_flags = 0;
    chud_play_sound(user_index, sound_flags, &row->warning_sounds, m_last_sound_handles, &m_sound_flags);
}

// @address 0x233de8 ?chud_dispose@@YAXXZ
void chud_dispose(void)
{
}

void chud_dispose_from_old_map(void)
{
    for (long user_index = 0; user_index < 4; ++user_index) {
        g_chud_widget_data[user_index]->valid = false;
        s_chud_shared_persistent_user_data *user_data = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
        user_data->cortana_effect.m_desired_power = 0.0f;
        user_data->cortana_effect.m_current_power = 0.0f;
        user_data->cortana_effect.m_sounds[0] = -1;
        user_data->cortana_effect.m_range_multiplier = 1.0f;
        user_data->cortana_effect.m_sounds[1] = -1;
        user_data->cortana_effect.m_sound_handles_far[0] = -1;
        user_data->cortana_effect.m_sound_handles_far[1] = -1;
        user_data->cortana_effect.m_far_config_flags = 0;
        user_data->cortana_effect.m_near_config_flags = 0;
    }
    chud_globals = 0;
    // match: 0x489008: the game clears the index before setting it to none
    g_cortana_globals->cortana_effect_index = 0;
    g_cortana_globals->cortana_effect_index = -1;
}

extern "C" void chud_texture_cam_set(bool value)
{
    for (long user_index = inl_players_first_active_user(); user_index != -1; user_index = players_next_active_user(user_index)) {
        c_chud_manager::x_persistent_user_data[user_index].m_flags[0] = value;
    }
}

typedef char chud_persistent_user_size[(sizeof(c_chud_persistent_user_data) == 0x2880) ? 1 : -1];
typedef char chud_persistent_fade_offset[(offsetof(c_chud_persistent_user_data, m_cinematic_fade) == 0x238) ? 1 : -1];
typedef char chud_persistent_sensor_offset[(offsetof(c_chud_persistent_user_data, m_motion_sensor) == 0x244) ? 1 : -1];
typedef char chud_persistent_widget_head_offset[(offsetof(c_chud_persistent_user_data,
    m_shared_data.widget_list_heads) == 0x1580) ? 1 : -1];
typedef char chud_persistent_navpoint_offset[(offsetof(c_chud_persistent_user_data, m_navpoint_manager) == 0x1634) ? 1 : -1];
typedef char chud_persistent_messaging_offset[(offsetof(c_chud_persistent_user_data, m_messaging_manager) == 0x1fb0) ? 1 : -1];

__forceinline c_chud_impulse_manager *c_chud_impulse_manager::get(long user_index)
{
    return &c_chud_manager::x_persistent_user_data[user_index].m_impulse_manager;
}

// @address 0x489700 chud_set_campaign_objective
extern "C" void chud_set_campaign_objective(const wchar_t *text, float up_time_seconds)
{
    for (long user_index = inl_players_first_active_user(); user_index != -1; user_index = players_next_active_user(user_index)) {
        s_chud_shared_persistent_user_data *update = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
        if (text != 0) {
            update->campaign_objective_timer = game_seconds_to_ticks_round(up_time_seconds);
            nl_3193::ustrnzcpy(update->campaign_objective_text, text, 256);
        } else {
            update->campaign_objective_timer = 0;
        }
    }
}

// @address 0x4894f8 chud_picked_up_ammunition
extern "C" void chud_picked_up_ammunition(long user_index, long weapon_definition_index, short count)
{
    if (user_index >= 0 && user_index < 4 && !game_is_playback()) {
        c_chud_impulse_manager *manager = &c_chud_manager::x_persistent_user_data[user_index].m_impulse_manager;
        for (long i = 0; i < 3; ++i) {
            if (i >= manager->m_ammo_pickup_count) {
                manager->m_ammo_pickups[i].definition_index = weapon_definition_index;
                manager->m_ammo_pickups[i].count = count;
                ++manager->m_ammo_pickup_count;
                return;
            }
            if (manager->m_ammo_pickups[i].definition_index == weapon_definition_index) {
                manager->m_ammo_pickups[i].count += count;
                return;
            }
        }
    }
}

void chud_motion_sensor_invalidate(long user_index)
{
    if (user_index >= 0 && user_index < 4) {
        c_chud_manager::x_persistent_user_data[user_index].m_motion_sensor.reset();
    }
}

// @address 0x128ca0 ?chud_set_player_training_text@@YAXJPA_W@Z
void chud_set_player_training_text(long user_index, wchar_t *text)
{
    if (user_index >= 0 && user_index < 4) {
        s_chud_shared_persistent_user_data *persistent_data;
        persistent_data = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
        if (text != 0) {
            persistent_data->player_training_available = true;
            nl_3193::ustrnzcpy(persistent_data->player_training_text, text, 256);
        } else {
            persistent_data->player_training_available = false;
        }
    }
}

typedef char chud_persistent_motion_sensor_offset[(offsetof(c_chud_persistent_user_data, m_motion_sensor) == 0x244) ? 1 : -1];
typedef char chud_persistent_messaging_offset[(offsetof(c_chud_persistent_user_data, m_messaging_manager) == 0x1fb0) ? 1 : -1];
typedef char chud_update_m_game_engine_state_offset[(offsetof(c_chud_update_user_data, m_game_engine_state) == 0x484) ? 1 : -1];
typedef char chud_runtime_widget_size[(sizeof(s_chud_runtime_widget_datum) == 0x18) ? 1 : -1];
typedef char chud_persistent_display_size[(sizeof(s_chud_shared_persistent_user_data) == 0x72c) ? 1 : -1];
typedef char chud_persistent_user_size[(sizeof(c_chud_persistent_user_data) == 0x2880) ? 1 : -1];
typedef char chud_persistent_display_offset[(offsetof(c_chud_persistent_user_data, m_shared_data) == 0xf08) ? 1 : -1];
typedef char chud_display_tracker_offset[(offsetof(s_chud_shared_persistent_user_data, lockable_target_tracker) == 0x524) ? 1 : -1];
typedef char chud_display_constants_offset[(offsetof(s_chud_shared_persistent_user_data, saved_film_data) == 0x6e8) ? 1 : -1];
typedef char chud_display_thread_safe_current_resolution_offset[(offsetof(s_chud_shared_persistent_user_data, thread_safe_current_resolution) == 0x728) ? 1 : -1];

/* ---- 0x12cdf0: per-user chud update -------------------------------------------- */
static __forceinline unsigned __int64 user_interface_get_player_hash_bits(e_controller_index controller_index, long bit_count)
{
    // match: 0x13cd60: controller indices are limited to the four local controllers.
    __assume((unsigned long)controller_index < 4);
    unsigned __int64 hash_bits = 0xcafebeefcafebeefui64;
    c_controller_interface *controller = controller_get(controller_index);
    if (controller)
        hash_bits = controller->get_hash_bits(bit_count);
    return hash_bits;
}
static __forceinline c_chud_persistent_user_data *chud_persistent_user_data_get(long user_index)
{
    return &c_chud_manager::x_persistent_user_data[user_index];
}
static __forceinline s_chud_runtime_widget_datum *chud_widget_datum_get(long user_index, long widget_index)
{
    return datum_get<s_chud_runtime_widget_datum>(g_chud_widget_data[user_index], widget_index);
}

// @address 0x13cd60
void c_chud_persistent_user_data::update(long user_index, float dt)
{
    long elapsed_msec = (long)(dt * 1000.0f);
    c_chud_update_user_data update_data(user_index, m_active_unit_index, m_flags[2]);
    m_flags[2] = false;

    c_static_array<unsigned long, 8> widget_flags[8];
    for (long i = 0; i < NUMBEROF(widget_flags); i++)
        widget_flags[i].set_all(0);

    update_from_update_data(user_index, &update_data);
    update_sounds(user_index, &update_data);

    long controller_index = controller_index_from_user_index(user_index);
    if (controller_index == -1)
        controller_index = controller_get_first_signed_in_controller();
    if (controller_index != -1)
        m_alpha_watermark = user_interface_get_player_hash_bits((e_controller_index)controller_index, 30);

    m_directional_damage.update(user_index, dt);
    m_cinematic_fade.update();
    m_navpoint_manager.update(user_index);
    m_motion_sensor.update(true, &m_navpoint_manager);
    m_messaging_manager.update(user_index);
    chud_persistent_user_data_get(user_index)->m_shared_data.cortana_effect.update(user_index);
    const s_chud_widget_conditions conditions(update_data);

    long widget_list_heads[16];
    long widget_list_tails[16];
    memset(widget_list_heads, -1, sizeof(widget_list_heads));
    memset(widget_list_tails, -1, sizeof(widget_list_tails));

    unsigned long active_definition_flags = 0;
    for (long i = 0; i < 8; i++)
    {
        long definition_index = chud_persistent_user_data_get(user_index)->m_persistent_definitions[i].chud_definition_index;
        if (definition_index != -1 && update_data.contains_chud_definition_index(definition_index))
            active_definition_flags |= FLAG(i);
    }

    long widget_index;
    {
        s_data_array *widget_data = g_chud_widget_data[user_index];
        long absolute_index = data_next_absolute_index(widget_data, 0);
        widget_index = datum_absolute_index_to_index(widget_data, absolute_index);
    }
    while (widget_index != NONE)
    {
        s_chud_runtime_widget_datum *widget = chud_widget_datum_get(user_index, widget_index);
        s_persistent_chud_definition_data *definition_entry = &chud_persistent_user_data_get(user_index)->m_persistent_definitions[widget->runtime_hud_num];
        long anchor = _chud_widget_anchor_bottom_left;
        bool hidden = false;
        long desired_state = _widget_state_off;
        if ((active_definition_flags & FLAG(widget->runtime_hud_num)) != 0)
        {
            desired_state = update_data.compute_desired_widget_state(user_index, definition_entry->chud_definition_index,
                widget->collection_index, widget->widget_index, definition_entry->weapon_index, &hidden, conditions);
        }
        long state = update_data.compute_actual_widget_state(definition_entry->chud_definition_index, widget->collection_index,
            widget->widget_index, definition_entry->weapon_index, desired_state, widget->widget_state, widget->state_timer_msec);

        s_chud_definition *definition = (s_chud_definition *)tag_get('chdt', definition_entry->chud_definition_index);
        if (widget->collection_index >= 0 && widget->collection_index < definition->widget_collection_count)
        {
            s_chud_widget_collection *collection = &(definition->widget_collections)[widget->collection_index];
            long runtime_index = collection->get_widget_runtime_index(widget->widget_index);
            if (runtime_index != -1)
                widget_flags[widget->runtime_hud_num].get_elements()[runtime_index >> 5] |= FLAG(runtime_index & 31);
            else
                state = _widget_state_off;
        }
        else
        {
            state = _widget_state_off;
        }

        if (state == _widget_state_off)
        {
            chud_persistent_user_data_get(user_index)->active_chud_definition_notify_widget_deleted(widget->runtime_hud_num);
            datum_delete((s_data_array *)g_chud_widget_data[user_index], widget_index);
        }
        else
        {
            s_chud_widget_collection *collection;
            s_chud_widget_base *widget_definition;
            bool text;
            chud_get_widget_collection_and_definition(definition_entry->chud_definition_index, widget->collection_index, widget->widget_index,
                &collection, &widget_definition, &text);
            if (widget_definition)
            {
                anchor = widget_definition->sort_layer;
                if (anchor == _chud_widget_anchor_grenade_human)
                    anchor = collection->sort_layer;
            }

            long impulse_count;
            if (state == _widget_state_impulse && c_chud_update_user_data::widget_definition_should_be_impulse(user_index, widget_definition, collection,
                definition_entry->weapon_index, &impulse_count))
            {
                widget->state_timer_msec = 0;
                widget->input_values[0] = (float)impulse_count;
            }

            if (state != widget->widget_state)
            {
                widget->state_timer_msec = 0;
                widget->widget_state = (short)state;
            }
            else
            {
                if (!game_time_get_paused())
                    widget->state_timer_msec += (short)((32767 - widget->state_timer_msec) > elapsed_msec ? elapsed_msec : (32767 - widget->state_timer_msec));
                if (collection && widget_definition)
                {
                    long duration = widget_definition->compute_state_duration_msec(widget->widget_state, true);
                    if (duration > 0)
                        widget->state_timer_msec = (short)(widget->state_timer_msec % (2 * duration));
                }
            }

            if (hidden)
                widget->flags |= FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit);
            else
                widget->flags &= ~FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit);

            if ((widget_definition->base_flags & FLAG(_chud_widget_base_skip_input_update_when_inactive_bit)) == 0 || widget->widget_state == _widget_state_active)
                update_widget_external_inputs(user_index, widget, &update_data);

            long list_index = (text ? 1 : 0) + 2 * anchor;
            if (list_index >= 0 && list_index < NUMBEROF(widget_list_heads))
            {
                if (widget_list_tails[list_index] == -1)
                {
                    widget_list_tails[list_index] = widget_index;
                    widget_list_heads[list_index] = widget_index;
                    widget->next_drawn_widget_index = -1;
                }
                else
                {
                    widget->next_drawn_widget_index = widget_list_heads[list_index];
                    widget_list_heads[list_index] = widget_index;
                }
            }
        }
        s_data_array *widget_data = g_chud_widget_data[user_index];
        long absolute_index = data_next_absolute_index(widget_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(widget_index + 1));
        widget_index = datum_absolute_index_to_index(widget_data, absolute_index);
    }

    for (long info_index = update_data.get_next_definition_info_index(-1);
        info_index != -1;
        info_index = update_data.get_next_definition_info_index(info_index))
    {
        s_chud_definition_info *info = update_data.get_definition_info(info_index);
        const s_chud_definition_weapon_state *weapon = update_data.find_weapon_state(info->weapon_index);
        if (!weapon && info->weapon_index != -1)
            continue;
        long active_definition_index = get_active_chud_definition_index(info->chud_definition_index, info->weapon_index);
        s_chud_definition *definition = (s_chud_definition *)tag_get('chdt', info->chud_definition_index);
        long collection_count = definition->widget_collection_count;
        for (long collection_index = 0; collection_index < collection_count; collection_index++)
        {
            s_chud_widget_collection *collection = &(definition->widget_collections)[collection_index];
            // Existing widgets have already advanced their exit animations. A new
            // widget cannot enter while its parent collection is inactive.
            if (!conditions.matches(chud_first_widget_state(collection->state_data), weapon) ||
                !c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(collection->scripting_class, update_data.user_index))
                continue;
            long widget_count = collection->get_widget_count();
            for (long widget_index = 0; widget_index < widget_count; widget_index++)
            {
                bool exists = active_definition_index != -1
                    ? ((widget_flags[active_definition_index].get_elements()[collection->get_widget_runtime_index(widget_index) >> 5]
                        & FLAG(collection->get_widget_runtime_index(widget_index) & 31)) != 0)
                    : false;
                if (!exists)
                {
                    bool hidden = false;
                    long desired_state = update_data.compute_desired_widget_state(user_index, info->chud_definition_index,
                        collection_index, widget_index, info->weapon_index, &hidden, conditions);
                    if (desired_state == _widget_state_off)
                        continue;
                    long state = update_data.compute_actual_widget_state(info->chud_definition_index, collection_index,
                        widget_index, info->weapon_index, desired_state, _widget_state_off, 0);
                    if (state != _widget_state_off)
                    {
                        long anchor = _chud_widget_anchor_bottom_left;
                        if (active_definition_index == -1)
                        {
                            bool reset_required = false;
                            active_definition_index = add_active_chud_definition_index(info->chud_definition_index, info->weapon_index, &reset_required);
                            if (reset_required)
                            {
                                memset(widget_list_heads, -1, sizeof(widget_list_heads));
                                memset(widget_list_tails, -1, sizeof(widget_list_tails));
                            }
                        }

                        s_persistent_chud_definition_data *definition_entry = &chud_persistent_user_data_get(user_index)->m_persistent_definitions[active_definition_index];
                        s_chud_widget_collection *widget_collection;
                        s_chud_widget_base *widget_definition;
                        bool text;
                        chud_get_widget_collection_and_definition(definition_entry->chud_definition_index, collection_index, widget_index,
                            &widget_collection, &widget_definition, &text);
                        if (widget_definition)
                        {
                            anchor = widget_definition->sort_layer;
                            if (anchor == _chud_widget_anchor_grenade_human)
                                anchor = widget_collection->sort_layer;
                        }

                        long new_widget_index = datum_new((s_data_array *)g_chud_widget_data[user_index]);
                        if (new_widget_index != -1)
                        {
                            s_chud_runtime_widget_datum *widget = chud_widget_datum_get(user_index, new_widget_index);
                            widget->runtime_hud_num = (signed char)active_definition_index;
                            widget->collection_index = (signed char)collection_index;
                            widget->widget_index = (signed char)widget_index;
                            widget->widget_state = (short)state;
                            widget->state_timer_msec = 0;
                            if (hidden)
                                widget->flags |= FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit);
                            else
                                widget->flags &= ~FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit);
                            if ((widget_definition->base_flags & FLAG(_chud_widget_base_equipment_hack_bit)) != 0 && update_data.fresh_unit)
                                widget->state_timer_msec = 10000;
                            for (long input_index = 0; input_index < 2; input_index++)
                                widget->input_values[input_index] = 0.0f;
                            chud_persistent_user_data_get(user_index)->active_chud_definition_notify_widget_created(widget->runtime_hud_num);

                            long impulse_count;
                            if (state == _widget_state_impulse && c_chud_update_user_data::widget_definition_should_be_impulse(user_index, widget_definition, widget_collection,
                                definition_entry->weapon_index, &impulse_count))
                            {
                                widget->input_values[0] = (float)impulse_count;
                            }
                            update_widget_external_inputs(user_index, widget, &update_data);

                            long list_index = (text ? 1 : 0) + 2 * anchor;
                            if (list_index >= 0 && list_index < NUMBEROF(widget_list_heads))
                            {
                                if (widget_list_tails[list_index] == -1)
                                {
                                    widget_list_tails[list_index] = new_widget_index;
                                    widget_list_heads[list_index] = new_widget_index;
                                    widget->next_drawn_widget_index = -1;
                                }
                                else
                                {
                                    widget->next_drawn_widget_index = widget_list_heads[list_index];
                                    widget_list_heads[list_index] = new_widget_index;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    s_chud_shared_persistent_user_data *display_state = &chud_persistent_user_data_get(m_user_index)->m_shared_data;
    long head = -1;
    long tail = -1;
    long anchor7_head = -1;
    long anchor7_tail = -1;
    for (long list_index = 0; list_index < NUMBEROF(widget_list_heads); list_index++)
    {
        bool not_anchor7 = (list_index >> 1) != 7;
        long *merged_head = not_anchor7 ? &head : &anchor7_head;
        long *merged_tail = not_anchor7 ? &tail : &anchor7_tail;
        long list_head = widget_list_heads[list_index];
        long list_tail = widget_list_tails[list_index];
        if (list_head != -1)
        {
            if (*merged_head == -1)
            {
                *merged_head = list_head;
                *merged_tail = list_tail;
            }
            else
            {
                chud_widget_datum_get(user_index, *merged_tail)->next_drawn_widget_index = list_head;
                *merged_tail = list_tail;
            }
        }
    }
    display_state->widget_list_heads[0] = head;
    display_state->widget_list_heads[1] = anchor7_head;
    chud_impulse_manager_reset(&m_impulse_manager);
}
// @address 0x4883b8 ?reset@c_chud_persistent_user_data@@QAAXXZ
void c_chud_persistent_user_data::reset()
{
    for (long i = 0; i < 8; i++)
    {
        m_persistent_definitions[i].active_widget_count = 0;
        m_persistent_definitions[i].chud_definition_index = -1;
        m_persistent_definitions[i].weapon_index = -1;
    }
    m_directional_damage.reset();
    m_cinematic_fade.set_fade(1.0f, 0.0f);
    m_motion_sensor.reset();
    m_navpoint_manager.reset();
    chud_impulse_manager_reset(&m_impulse_manager);
    m_messaging_manager.reset();
    m_flags[0] = false;
    m_flags[1] = false;
    m_flags[2] = false;
    s_chud_shared_persistent_user_data *update_data = &m_shared_data;
    chud_persistent_display_state_reset(update_data);
    update_data->first_person_theta = ((s_director_globals *)g_director_globals)->director_info[m_user_index].perspective == _director_perspective_first_person ? 1.0f : 0.0f;
    update_data->firebomb_before_spike = false;
}

// @address 0x488320 chud_persistent_user_data_initialize
extern "C" void chud_persistent_user_data_initialize(c_chud_persistent_user_data *data, long user_index)
{
    data->m_user_index = user_index;
    data->m_active_unit_index = -1;
    c_chud_motion_sensor *sensor = &data->m_motion_sensor;
    sensor->m_user_index = user_index;
    sensor->m_tracking_distance = 10.0f;
    sensor->m_radar_distance = 8.0f;
    sensor->m_oo_radar_distance = 0.125f;
    for (long i = 0; i < 20; i++)
        sensor->m_tracked_entities[i].tracked_object_index = -1;
    for (long i = 0; i < 10; i++)
        sensor->m_histories[i].blip_count = 0;
    sensor->m_recent_history_index = 0;
    sensor->m_multiplayertracking_flags = 0;
    memset(data->m_last_sound_handles, 255, sizeof(data->m_last_sound_handles));
    data->m_sound_flags = 0;
    data->reset();
}

__forceinline void c_chud_scripting::initialize_for_new_map()
{
    m_show_all = true;
    m_show_weapon_stats = true;
    m_show_crosshair = true;
    m_show_shield = true;
    m_show_grenades = true;
    m_show_messages = true;
    m_show_motion_sensor = true;
    m_show_spike_grenades = true;
    m_show_fire_grenades = true;
}

// @address 0x488ee8 ?chud_initialize_for_new_map@@YAXXZ
void chud_initialize_for_new_map(void)
{
    s_game_globals *game_globals = global_game_globals;
    s_game_globals_interface_tag_references *interface_tags =
        game_globals->interface_tag_references.count != 0
            ? (s_game_globals_interface_tag_references *)game_globals->interface_tag_references.address
            : 0;
    if (interface_tags->chud_globals.index != -1)
        chud_globals = (s_chud_globals_definition *)tag_get('chgd', interface_tags->chud_globals.index);
    else
        chud_globals = 0;
    for (long user_index = 0; user_index < 4; ++user_index)
    {
        data_make_valid(g_chud_widget_data[user_index]);
        chud_persistent_user_data_initialize(&c_chud_manager::x_persistent_user_data[user_index],
            user_index);
        c_chud_manager::x_persistent_user_data[user_index].initialize_sounds(user_index);
    }
    c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.initialize_for_new_map();
    memset(&g_cortana_globals->cortana_effect_index, 0, sizeof(g_cortana_globals->cortana_effect_index));
    g_cortana_globals->cortana_effect_index = -1;
}


static __forceinline void chud_set_real_vector4d(float *vector, float i, float j, float k, float l)
{
    vector[0] = i;
    vector[1] = j;
    vector[2] = k;
    vector[3] = l;
}

// @address 0x141088 ?update_from_update_data@c_chud_persistent_user_data@@QAAXJPAVc_chud_update_user_data@@@Z
void c_chud_persistent_user_data::update_from_update_data(long user_index, c_chud_update_user_data *update_data)
{
    long unit_index = update_data->unit_index;
    bool hud_changed = false;
    s_chud_shared_persistent_user_data *display = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;

    if (m_active_unit_index != unit_index)
    {
        s_chud_globals_definition *table = chud_globals;
        if (table && user_index >= 0 && user_index < 4)
        {
            s_chud_skin_info *row = &table->skins[chud_get_active_skin_index(user_index)];
            chud_play_sound(user_index, 0, &row->warning_sounds, m_last_sound_handles, &m_sound_flags);
        }
        reset();
        data_delete_all((s_data_array *)g_chud_widget_data[m_user_index]);
        m_active_unit_index = unit_index;
        hud_changed = true;
        update_data->fresh_unit = true;
    }

    if (update_data->unit_index != -1)
    {
        float shield_vitality = update_data->shield_vitality;
        float last_shield_vitality = m_last_shield_vitality;
        if (last_shield_vitality > shield_vitality)
        {
            long recharge_ticks = m_fade_time;
            if (recharge_ticks < 0 || recharge_ticks > 1)
                m_last_shield_hit_time = game_time_globals->time;
            if (game_ticks_to_seconds(game_time_globals->time - m_last_shield_hit_time) < 0.5f)
            {
                m_fade_time = 0;
            }
            else
            {
                m_last_shield_vitality = shield_vitality;
                m_fade_time = (long)(game_ticks_to_seconds(game_time_globals->time - m_last_shield_hit_time) + (float)recharge_ticks);
                m_last_shield_hit_time = game_time_globals->time;
            }
        }
        else
        {
            m_last_shield_vitality = shield_vitality;
            if (last_shield_vitality < shield_vitality)
                m_fade_time = -1;
            else if (m_fade_time > 0)
                m_fade_time = (long)(game_ticks_to_seconds(game_time_globals->time - m_last_shield_hit_time) + (float)m_fade_time);
            m_last_shield_hit_time = game_time_globals->time;
        }
    }
    else
    {
        m_last_shield_vitality = 0.0f;
        m_fade_time = -1;
        m_last_shield_hit_time = game_time_globals->time;
    }

    if (update_data->unit_index != -1)
    {
        long target_index = -1;
        bool has_target = false;
        if (update_data->zoom_level != -1 && update_data->targeted_object_index != -1)
        {
            target_index = update_data->targeted_object_index;
            has_target = true;
        }
        if (has_target)
        {
            real_point3d camera_position = chud_user_observer_camera(user_index)->position;
            real_point3d target_position;
            object_get_origin(target_index, &target_position);
            real_vector3d offset;
            vector_from_points3d(&target_position, &camera_position, &offset);
            m_target_elevation = (target_position.z - camera_position.z) * 3.048f;
            m_target_distance = sqrtf(dot_product3d(&offset, &offset)) * 3.048f;
        }
    }

    if (update_data->unit_index != -1)
    {
        s_chud_skin_info *row = &chud_globals->skins[chud_get_active_skin_index(user_index)];
        if (update_data->is_dual_wielding)
            display->backpack_and_equipment_vertical_offset = row->backpack_and_equipment_vertical_offset_dual_wield;
        else if (update_data->has_no_secondary_weapons())
            display->backpack_and_equipment_vertical_offset = row->backpack_and_equipment_vertical_offset_single_wield;
        else
            display->backpack_and_equipment_vertical_offset = row->backpack_and_equipment_vertical_offset_no_wield;
        if (update_data->equipment_index != -1)
            display->backpack_horizontal_offset = row->equipment_horizontal_size;
        else
            display->backpack_horizontal_offset = 0.0f;
    }

    long score_count = update_data->m_saved_film_state.number_of_chapters_available;
    chud_set_real_vector4d(&display->scores[0], update_data->get_score(score_count, 0), update_data->get_score(score_count, 1),
        update_data->get_score(score_count, 2), update_data->get_score(score_count, 3));
    chud_set_real_vector4d(&display->scores[4], update_data->get_score(score_count, 4), update_data->get_score(score_count, 5),
        update_data->get_score(score_count, 6), update_data->get_score(score_count, 7));
    chud_set_real_vector4d(&display->scores[8], update_data->get_score(score_count, 8), update_data->get_score(score_count, 9), -1.0f, -1.0f);
    chud_set_real_vector4d(&display->external_input_718, update_data->m_saved_film_state.recording ? update_data->m_saved_film_state.recording_start_theta : 2.0f,
        update_data->m_saved_film_state.buffered_theta, update_data->m_saved_film_state.current_position_theta, -1.0f);

    nl_3193::ustrnzcpy(display->scoreboard_time_left, update_data->m_game_engine_state.time_left_string, 20);
    nl_3193::ustrnzcpy(display->scoreboard_arming_meter_name, update_data->m_game_engine_state.arming_meter_string, 32);
    nl_3193::ustrnzcpy(display->scoreboard_talking_player_name, update_data->m_game_engine_state.talking_player_name_string, 32);
    nl_3193::ustrnzcpy(display->scoreboard_variant_name, update_data->m_game_engine_state.variant_name_string, 32);
    display->scoreboard_friendly_color = update_data->m_game_engine_state.friendly_color;
    display->scoreboard_enemy_color = update_data->m_game_engine_state.enemy_color;
    display->arming_meter_color = update_data->m_game_engine_state.arming_meter_color;

    bool visible = update_data->m_game_engine_state.friendly_over_enemy;
    if (display->scoreboard_player_leading_fraction_initialized)
    {
        float *opacity = &display->scoreboard_player_leading_fraction;
        *opacity += visible ? 0.06666667f : -0.06666667f;
        display->scoreboard_player_leading_fraction = PIN(display->scoreboard_player_leading_fraction, 0.0f, 1.0f);
    }
    else
    {
        display->scoreboard_player_leading_fraction_initialized = true;
        display->scoreboard_player_leading_fraction = visible ? 1.0f : 0.0f;
    }

    display->scoreboard_scores_max_width = 0;
    if (update_data->m_game_engine_state.friendly_score_available)
    {
        wchar_t count_text[128];
        usnzprintf(count_text, 128, L"%d", update_data->m_game_engine_state.friendly_score);
        float width = chud_get_string_width(6, count_text);
        display->scoreboard_scores_max_width = (long)maximum((float)display->scoreboard_scores_max_width, width);
    }
    if (update_data->m_game_engine_state.enemy_score_available)
    {
        wchar_t count_text[128];
        usnzprintf(count_text, 128, L"%d", update_data->m_game_engine_state.enemy_score);
        float width = chud_get_string_width(6, count_text);
        display->scoreboard_scores_max_width = (long)maximum((float)display->scoreboard_scores_max_width, width);
    }

    s_campaign_metagame_interface_state *color_data = &update_data->metagame_state;
    for (long color_index = 0; color_index < 4; color_index++)
    {
        display->player_count = color_data->active_player_count;
        display->player_emblem_info[color_index] = color_data->emblem_info[color_index];
        display->player_colors[color_index].alpha = 1.0f;
        real_rgb_color color;
        display->player_colors[color_index].rgb = *player_profile_get_rgb_color(&color, color_data->change_color[color_index]);
    }

    float perspective_step = 1.0f / ((float)game_time_globals->tick_rate * 0.5f);
    if (((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_first_person)
        display->first_person_theta += perspective_step;
    else
        display->first_person_theta -= perspective_step;
    display->first_person_theta = chud_user_observer_camera(user_index)->view_offset.i;

    display->firebomb_before_spike = false;
    if (c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(_chud_scripting_class_grenade_fire, user_index) &&
        !c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(_chud_scripting_class_grenade_spike, user_index))
        display->firebomb_before_spike = true;

    if (unit_index != -1)
    {
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit_non_giant);
        long equipment_index = unit->unit.equipment_object_index;
        display->invincible_theta = 0.0f;
        if (equipment_index != -1)
        {
            equipment_datum *equipment = (equipment_datum *)object_get_and_verify_type(equipment_index, _object_mask_equipment);
            equipment_definition *definition = (equipment_definition *)tag_get('eqip', equipment->item.object.definition_index);
            if (definition->equipment_types[_equipment_type_invincibility].count != 0)
            {
                float fraction = equipment_active_fraction(equipment_index);
                if (fraction > 0.0001f)
                {
                    if (fraction < 0.05f)
                    {
                        display->invincible_theta = 1.0f - (0.05f - fraction) * 20.0f;
                    }
                    else
                    {
                        float remaining = 1.0f - fraction;
                        if (remaining < 0.05f)
                            display->invincible_theta = (0.05f - remaining) * 20.0f;
                        else
                            display->invincible_theta = 1.0f;
                    }
                }
            }
        }
    }

    bool weapon_zoomed = false;
    long weapon_slots[4] = { 0, 1, 3, 4 };
    for (long slot_index = 0; slot_index < 4; slot_index++)
    {
        s_chud_definition_info *definition = &update_data->m_incoming_definition_infos[weapon_slots[slot_index]];
        if (definition->weapon_index != -1)
        {
            s_chud_definition_weapon_state *weapon = &definition->weapon_state;
            if (weapon->locked || weapon->locking)
            {
                weapon_zoomed = true;
                display->lockable_target_point = weapon->lock_point;
                break;
            }
        }
    }
    display->lockable_target_available = weapon_zoomed;

    if (!hud_changed)
    {
        if (!update_data->has_primary_and_backpack_weapons() || update_data->zoom_level != -1 || !m_flags[1])
            hud_changed = true;
    }
    update_data->suppress_weapon_swap_animations = hud_changed;
    m_flags[1] = update_data->has_primary_and_backpack_weapons();
    if (display->campaign_objective_timer > 0)
        display->campaign_objective_timer--;
    display->thread_safe_current_resolution = chud_get_current_resolution(user_index);
}

static __forceinline unsigned long chud_game_campaign_skulls()
{
    game_options *options = &game_globals->options;
    return options->game_mode == _game_mode_campaign ? options->campaign_active_primary_skulls : 0;
}

static __forceinline bool chud_game_skull_is_active(long skull)
{
    return ((chud_game_campaign_skulls() >> skull) & 1) != 0;
}

static __forceinline const c_game_variant *chud_game_multiplayer_variant()
{
    game_options *options = &game_globals->options;
    return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}

static __forceinline const void *chud_game_variant_get_engine_variant(const c_game_variant *variant, long engine_type)
{
    return variant->m_game_engine_index == engine_type ? variant->m_variant_storage : 0;
}

enum
{
    _chud_sound_cue_shield_recharging = 0,
    _chud_sound_cue_shield_damage,
    _chud_sound_cue_shield_low,
    _chud_sound_cue_shield_empty,
    _chud_sound_cue_health_low,
    _chud_sound_cue_health_empty,
    _chud_sound_cue_minor_damage,
    _chud_sound_cue_major_damage,
    _chud_sound_cue_rocket_locking,
    _chud_sound_cue_rocket_locked,
    _chud_sound_cue_tracking_target,
    _chud_sound_cue_locked_target,
    _chud_sound_cue_vip,
    _chud_sound_cue_juggernaut,
    _chud_sound_cue_zombie,
    _chud_sound_cue_last_man_standing
};

// @address 0x141c70 ?get_sound_flags@c_chud_update_user_data@@QAAKXZ
unsigned long c_chud_update_user_data::get_sound_flags()
{
    float low_shield_threshold = 0.25f;
    unsigned long flags = 0;
    if (!inl_cinematic_in_progress() && unit_index != -1)
    {
        float last_shield_vitality = c_chud_manager::x_persistent_user_data[user_index].m_last_shield_vitality;
        if (last_shield_vitality != -1.0f && game_engine_player_has_shield(player_index))
        {
            if (damage_flags & FLAG(_object_shield_charging_bit))
                flags |= FLAG(_chud_sound_cue_shield_recharging);
            else
                flags &= ~FLAG(_chud_sound_cue_shield_recharging);
            if (last_shield_vitality > shield_vitality)
                flags |= FLAG(_chud_sound_cue_shield_damage);
            else
                flags &= ~FLAG(_chud_sound_cue_shield_damage);
            if (!chud_game_skull_is_active(_campaign_skull_secondary_blind))
            {
                if (shield_vitality < low_shield_threshold && shield_vitality > 0.0f)
                    flags |= FLAG(_chud_sound_cue_shield_low);
                else
                    flags &= ~FLAG(_chud_sound_cue_shield_low);
                if (shield_vitality == 0.0f)
                    flags |= FLAG(_chud_sound_cue_shield_empty);
                else
                    flags &= ~FLAG(_chud_sound_cue_shield_empty);
            }
        }
        long weapon_index = unit_inventory_get_weapon_or_none(unit_index, ((unit_datum *)object_get_and_verify_type(unit_index,
            _object_mask_unit))->unit.current_weapon_index);
        if (weapon_index != -1)
        {
            s_chud_definition_weapon_state *weapon = &m_incoming_definition_infos[weapon_is_support_weapon(weapon_index) ? 3 : 0].weapon_state;
            if (weapon->locking)
                flags |= FLAG(_chud_sound_cue_rocket_locking);
            else
                flags &= ~FLAG(_chud_sound_cue_rocket_locking);
            if (weapon->locked)
                flags |= FLAG(_chud_sound_cue_rocket_locked);
            else
                flags &= ~FLAG(_chud_sound_cue_rocket_locked);
        }
        if (tracked_target)
            flags |= FLAG(_chud_sound_cue_tracking_target);
        else
            flags &= ~FLAG(_chud_sound_cue_tracking_target);
        if (locked_target)
            flags |= FLAG(_chud_sound_cue_locked_target);
        else
            flags &= ~FLAG(_chud_sound_cue_locked_target);
        if (game_is_multiplayer())
        {
            const c_game_variant *variant = chud_game_multiplayer_variant();
            const void *vip_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_vip);
            const void *juggernaut_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_juggernaut);
            const void *infection_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_infection);
            bool vip = vip_variant && (m_game_engine_state.variant_custom_flags & FLAG(game_engine_interface_state::_variant_custom_a_available_bit));
            bool juggernaut = juggernaut_variant && (m_game_engine_state.variant_custom_flags & FLAG(game_engine_interface_state::_variant_custom_a_available_bit));
            bool zombie = infection_variant && (m_game_engine_state.variant_custom_flags & FLAG(game_engine_interface_state::_variant_custom_a_available_bit));
            bool last_man = infection_variant && (bool)((m_game_engine_state.variant_custom_flags >> game_engine_interface_state::_variant_custom_b_available_bit) & 1);
            if (vip)
                flags |= FLAG(_chud_sound_cue_vip);
            else
                flags &= ~FLAG(_chud_sound_cue_vip);
            if (juggernaut)
                flags |= FLAG(_chud_sound_cue_juggernaut);
            else
                flags &= ~FLAG(_chud_sound_cue_juggernaut);
            if (zombie)
                flags |= FLAG(_chud_sound_cue_zombie);
            else
                flags &= ~FLAG(_chud_sound_cue_zombie);
            if (last_man)
                flags |= FLAG(_chud_sound_cue_last_man_standing);
            else
                flags &= ~FLAG(_chud_sound_cue_last_man_standing);
        }
        if (game_is_multiplayer() && shield_vitality >= 1.0f)
            flags &= ~FLAG(_chud_sound_cue_shield_damage);
    }
    return flags;
}


// @address 0x8e4a1d chud_debug_metagame
bool chud_debug_metagame;
// @address 0x11bcba8 g_chud_debug_medal_counter
long g_chud_debug_medal_counter;

static __forceinline bool chud_campaign_metagame_enabled()
{
    return game_globals->options.campaign_metagame_enabled && !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_disabled_due_to_saved_game_bit))
        && !(g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_suppressed_due_to_no_gameplay_bit));
}

static __forceinline const s_campaign_metagame_globals *chud_campaign_metagame_definition_get()
{
    const s_campaign_metagame_globals *definition = 0;
    if (global_game_globals && global_game_globals->campaign_metagame_block.count() == 1)
        definition = global_game_globals->campaign_metagame_block.begin();
    return definition;
}

static __forceinline void chud_metagame_post_debug_medal(long medal_value)
{
    if (campaign_metagame_enabled())
    {
        c_chud_messaging_manager *manager = &c_chud_manager::x_persistent_user_data->m_messaging_manager;
        long result;
        s_chud_messaging_handle handle = { chud_globals };
        if (chud_messaging_clamp_index(handle, medal_value, &result))
        {
            c_chud_messaging_manager::s_medal *medal = &manager->m_medals[chud_messaging_manager_get_new_medal_index(manager)];
            medal->valid = true;
            medal->medal_index = medal_value;
            medal->updated = false;
            medal->post_time = game_time_globals->time;
            medal->desired_slot_index = 0.0f;
            medal->current_slot_index = 0.0f;
        }
    }
}

// @address 0x140580 campaign_metagame_get_hud_interface_state
extern "C" bool campaign_metagame_get_hud_interface_state(long user_index, s_campaign_metagame_interface_state *state_data)
{
    long player_index = player_index_from_user_index_render(user_index);
    const s_campaign_metagame_globals *definition = chud_campaign_metagame_definition_get();
    memset(state_data, 0, sizeof(*state_data));
    if (chud_campaign_metagame_enabled() && player_index != -1)
    {
        state_data->active_player_count = 1;
        if (game_globals->options.game_mode == _game_mode_campaign && definition && definition->style_block.count() == 8)
        {
            c_chud_data_iterator<player_datum> iterator;
            iterator.begin(player_data);
            while (iterator.next())
            {
                long index = iterator.get_index();
                s_metagame_state *owner_slot = template_metagame_state_get(g_campaign_metagame_runtime_globals, index, 1);
                s_metagame_state_secondary *player_slot = template_metagame_state_get(&g_campaign_metagame_runtime_globals_secondary, index, 1);
                long slot;
                if (index == player_index)
                    slot = 0;
                else
                    slot = state_data->active_player_count++;
                long score = owner_slot->scripted_points - player_slot->secondary_subtotal + owner_slot->subtotal;
                state_data->emblems[slot] = iterator.get_datum()->configuration.client.appearance.emblem_info;
                state_data->change_color[slot] = iterator.get_datum()->configuration.client.appearance.change_color_index[_object_change_color_primary];
                state_data->active_player_subtotals[slot] = score;
                state_data->active_player_talking[slot] = false;
                if (slot == 0)
                {
                    state_data->game_timer = (float)g_campaign_metagame_runtime_globals_secondary.total_elapsed_tick_count * game_time_globals->tick_length / 60.0f;
                    state_data->transient_score = owner_slot->transient_subtotal;
                    if (owner_slot->transient_scripted_points_timer > 0)
                    {
                        state_data->transient_score += owner_slot->transient_scripted_points_amount;
                        state_data->active_player_subtotals[slot] -= owner_slot->transient_scripted_points_amount;
                    }
                    state_data->score_multiplier = campaign_metagame_scenario_subtotal_multiplier_get();
                    state_data->time_multiplier = campaign_metagame_scenario_completion_multiplier_get(g_campaign_metagame_runtime_globals_secondary.total_elapsed_tick_count, 0);
                    state_data->multikill_available = owner_slot->multikill_display_timer > 0;
                    state_data->negative_transient_score = owner_slot->negative_toast_amount;
                    state_data->negative_transient_score_available = owner_slot->negative_toast_timer > 0;
                }
            }
            if (game_globals->options.campaign_metagame_scoring == _metagame_on_group_scoring)
            {
                long first = 0;
                for (long i = 1; i < state_data->active_player_count; i++)
                    state_data->active_player_subtotals[first] += state_data->active_player_subtotals[i];
                state_data->active_player_count = 1;
            }
        }
    }
    if (chud_debug_metagame)
    {
        state_data->active_player_talking[0] = true;
        state_data->active_player_talking[1] = false;
        state_data->active_player_talking[2] = false;
        state_data->active_player_subtotals[1] = -456;
        state_data->game_timer = 123.45f;
        state_data->active_player_count = 3;
        state_data->active_player_subtotals[0] = 123;
        state_data->score_multiplier = 3.0f;
        state_data->active_player_subtotals[2] = 0x786450;
        for (long i = 0; i < 4; i++)
        {
            state_data->emblems[i].background_color_index = 3;
            state_data->emblems[i].background_emblem_index = 4;
            state_data->emblems[i].emblem_info_flags = 0;
            state_data->emblems[i].foreground_emblem_index = 5;
            state_data->emblems[i].primary_color_index = 6;
            state_data->emblems[i].secondary_color_index = 7;
        }
        long first_player = player_index_from_user_index_render(inl_next_active_user(-1));
        if (first_player != -1)
            state_data->emblems[0] = player_get(first_player)->configuration.client.appearance.emblem_info;
        switch ((game_time_globals->time % (game_time_globals->tick_rate * 3)) / game_time_globals->tick_rate)
        {
        case 0:
            state_data->transient_score = 123;
            break;
        case 1:
            state_data->transient_score = 234;
            break;
        case 2:
            state_data->transient_score = 0;
            break;
        }
        if (game_time_globals->time % 70 == 0)
        {
            g_chud_debug_medal_counter++;
            switch (g_chud_debug_medal_counter % 3)
            {
            case 0:
                chud_metagame_post_debug_medal(_medal_class_special);
                break;
            case 1:
                chud_metagame_post_debug_medal(_medal_class_role_spree);
                break;
            }
        }
    }
    return state_data->active_player_count > 0;
}


static __forceinline real_euler_angles2d *chud_player_control_get_facing_angles(long user_index)
{
    return &player_control_globals->output_state[user_index].output.desired_angles;
}
static __forceinline c_chud_persistent_user_data *chud_external_user_state_get(long user_index)
{
    return &c_chud_manager::x_persistent_user_data[user_index];
}

static __forceinline void *chud11_tag_block_get_element(const s_tag_block *block, long index, long element_size)
{
    return (char *)block->address + index * element_size;
}
static __forceinline s_chud_widget_base *chud11_widget_definition_collection_get_widget(s_chud_widget_collection *collection, long index)
{
    if (index < collection->bitmap_widget_count)
        return &collection->bitmap_widgets[index].base;
    index -= collection->bitmap_widget_count;
    return &collection->text_widgets[index].base;
}
static __forceinline long chud11_persistent_user_data_get_widget_anchor_type(s_chud_widget_base *widget,
    s_chud_widget_collection *collection)
{
    long result = -1;
    if (widget->placement_data.count != 0)
    {
        s_chud_widget_placement_data *element = (s_chud_widget_placement_data *)widget->placement_data.address;
        if (element != 0)
        {
            result = element->anchor;
            if ((unsigned long)result == _chud_widget_anchor_parent)
            {
                if (collection->placement_data.count != 0)
                {
                    s_chud_widget_placement_data *collection_element = (s_chud_widget_placement_data *)collection->placement_data.address;
                    if (collection_element != 0)
                        result = collection_element->anchor;
                }
            }
        }
    }
    return result;
}
// @address 0x1462a8 ?update_widget_external_inputs@c_chud_persistent_user_data@@QAAXJPAUs_chud_runtime_widget_datum@@PAVc_chud_update_user_data@@@Z
void c_chud_persistent_user_data::update_widget_external_inputs(long user_index, s_chud_runtime_widget_datum *widget,
    c_chud_update_user_data *update_user_data)
{
    s_persistent_chud_definition_data *entry = &c_chud_manager::x_persistent_user_data[user_index].m_persistent_definitions[widget->runtime_hud_num];
    s_chud_definition *definition = (s_chud_definition *)tag_get(1667785844, entry->chud_definition_index);
    s_chud_widget_collection *collection = &definition->widget_collections[widget->collection_index];
    s_chud_widget_base *widget_entry = chud11_widget_definition_collection_get_widget(collection, widget->widget_index);
    s_chud_widget_render_data *inputs;
    if (widget_entry->render_data.count != 0)
        inputs = (s_chud_widget_render_data *)widget_entry->render_data.address;
    else
        inputs = 0;
    long anchor_type = chud11_persistent_user_data_get_widget_anchor_type(widget_entry, collection);
    if (inputs != 0)
    {
        float *output = &widget->input_values[0];
        short *input_index = inputs->external_inputs;
        unsigned long remaining = 2;
        do
        {
            float value = *output;
            *output = update_user_data->evaluate_external_input((short)*input_index, entry->weapon_index, anchor_type, value);
            --remaining;
            ++input_index;
            ++output;
        } while (remaining != 0);
    }
    if ((widget_entry->base_flags & FLAG(_chud_widget_base_reset_timer_on_input_change_bit)) != 0 && widget->widget_state == _widget_state_active)
        widget->state_timer_msec = 0;
}
// @address 0x146420 ?evaluate_external_input@c_chud_update_user_data@@QAAMJJJM@Z
float c_chud_update_user_data::evaluate_external_input(long external_input_type, long weapon_index, long widget_anchor_type, float previous_value)
{
    float result = 1.0f;
    s_chud_definition_weapon_state *weapon = find_weapon_state(weapon_index);
    switch (external_input_type)
    {
    case _widget_render_external_input_zero:
        result = 0.0f;
        break;
    case _widget_render_external_input_one:
        result = 1.0f;
        break;
    case _widget_render_external_input_debug_slide_1:
        {
            float byte_value = (float)(unsigned char)game_time_get();
            result = (float)(byte_value / 255.0);
        }
        break;
    case _widget_render_external_input_debug_slide_100:
    {
        long time = game_time_get();
        result = (float)(time - time / 100 * 100);
        break;
    }
    case _widget_render_external_input_shield_amount:
        result = MIN(MAX(shield_vitality, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_amount_2:
        result = MIN(MAX(shield_vitality - 1.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_amount_3:
        result = MIN(MAX(shield_vitality - 2.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_amount_4:
        result = MIN(MAX(shield_vitality - 3.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_recent_damage:
        result = MIN(MAX(chud_external_user_state_get(user_index)->m_last_shield_vitality, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_recent_damage_2:
        result = MIN(MAX(chud_external_user_state_get(user_index)->m_last_shield_vitality - 1.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_recent_damage_3:
        result = MIN(MAX(chud_external_user_state_get(user_index)->m_last_shield_vitality - 2.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_shield_recent_damage_4:
        result = MIN(MAX(chud_external_user_state_get(user_index)->m_last_shield_vitality - 3.0f, 0.0f), 1.0f) * 255.0f;
        break;
    case _widget_render_external_input_weapon_ammo_loaded:
        if (weapon)
            result = weapon->primary_clip_remaining;
        break;
    case _widget_render_external_input_weapon_ammo_reserve:
        if (weapon)
            result = weapon->primary_total_remaining;
        break;
    case _widget_render_external_input_weapon_heat:
        if (weapon)
            result = weapon->heat * 255.0f;
        break;
    case _widget_render_external_input_weapon_battery:
        if (weapon)
            result = weapon->battery;
        break;
    case _widget_render_external_input_impulse_value:
        result = previous_value;
        break;
    case _widget_render_external_input_autoaim:
        result = primary_autoaim;
        if (autoaim_flags & FLAG(_autoaim_friendly_bit))
            result = -1.0f;
        break;
    case _widget_render_external_input_grenade_selected:
        if (widget_anchor_type >= _chud_widget_anchor_grenade_human && widget_anchor_type <= _chud_widget_anchor_grenade_fire)
            result = widget_anchor_type - _chud_widget_anchor_grenade_human == current_grenade_index ? 1.0f : 0.0f;
        break;
    case _widget_render_external_input_grenade_count:
        if (widget_anchor_type >= _chud_widget_anchor_grenade_human && widget_anchor_type <= _chud_widget_anchor_grenade_fire)
            result = (float)grenade_counts[widget_anchor_type - _chud_widget_anchor_grenade_human];
        break;
    case _widget_render_external_input_weapon_charge:
        if (weapon)
            result = weapon->charge;
        break;
    case _widget_render_external_input_locking_amount:
        if (weapon)
            result = weapon->locking_theta;
        break;
    case _widget_render_external_input_scoreboard_friendly_score:
        result = (float)m_game_engine_state.friendly_score;
        break;
    case _widget_render_external_input_scoreboard_enemy_score:
        result = (float)m_game_engine_state.enemy_score;
        break;
    case _widget_render_external_input_scoreboard_score_max:
        result = (float)m_game_engine_state.score_max;
        break;
    case _widget_render_external_input_arming_meter_fraction:
        result = m_game_engine_state.arming_meter_fraction;
        break;
    case _widget_render_external_input_yaw:
        result = chud_player_control_get_facing_angles(user_index)->yaw / 6.2831855f;
        break;
    case _widget_render_external_input_pitch:
        result = (chud_player_control_get_facing_angles(user_index)->pitch + 1.5707964f) / 3.1415927f;
        break;
    case _widget_render_external_input_sniper_flava_target_distance:
        result = chud_external_user_state_get(user_index)->m_target_distance;
        break;
    case _widget_render_external_input_sniper_flava_target_elevation:
        result = chud_external_user_state_get(user_index)->m_target_elevation;
        break;
    case _widget_render_external_input_sandbox_budget_fraction:
        result = m_game_engine_state.budget_fraction;
        break;
    case _widget_render_external_input_sandbox_budget_left:
        result = m_game_engine_state.budget_total - m_game_engine_state.budget_spent;
        break;
    case _widget_render_external_input_savedfilm_current_position_theta:
        result = m_saved_film_state.current_position_theta;
        break;
    case _widget_render_external_input_savedfilm_total_time:
        result = m_saved_film_state.duration_in_seconds;
        break;
    case _widget_render_external_input_savedfilm_marker_time:
        result = m_saved_film_state.marker_position_in_seconds;
        break;
    case _widget_render_external_input_savedfilm_recording_start_theta:
        result = m_saved_film_state.recording_start_theta;
        break;
    case _widget_render_external_input_savedfilm_buffered_theta:
        result = m_saved_film_state.buffered_theta;
        break;
    case _widget_render_external_input_metagame_time:
        result = metagame_state.game_timer;
        break;
    case _widget_render_external_input_metagame_transient_score:
        result = (float)metagame_state.transient_score;
        break;
    case _widget_render_external_input_metagame_primary_score:
        result = (float)metagame_state.active_player_subtotals[0];
        break;
    case _widget_render_external_input_metagame_secondary_score:
        result = (float)metagame_state.active_player_subtotals[1];
        break;
    case _widget_render_external_input_metagame_tertiary_score:
        result = (float)metagame_state.active_player_subtotals[2];
        break;
    case _widget_render_external_input_metagame_quaternary_score:
        result = (float)metagame_state.active_player_subtotals[3];
        break;
    case _widget_render_external_input_metagame_time_multiplier:
        result = metagame_state.time_multiplier;
        break;
    case _widget_render_external_input_metagame_skull_and_diff_multiplier:
        result = metagame_state.score_multiplier;
        break;
    case _widget_render_external_input_metagame_negative_transient_score:
        result = (float)metagame_state.negative_transient_score;
        break;
    case _widget_render_external_input_motion_sensor_range:
        result = motion_sensor_range;
        break;
    case _widget_render_external_input_network_debug_latency:
        result = (float)latency;
        break;
    case _widget_render_external_input_network_debug_latency_quality:
        result = (float)map_quality_value_to_shader_value(external_types_6e0[0]);
        break;
    case _widget_render_external_input_network_debug_host_framerate_quality:
        result = (float)map_quality_value_to_shader_value(external_types_6e0[1]);
        break;
    case _widget_render_external_input_network_debug_client_framerate_quality:
        result = (float)map_quality_value_to_shader_value(external_types_6e0[2]);
        break;
    default:
        break;
    }
    return result;
}

// match: 0x4b2908: precise blocks the 1.0f/denominator reciprocal and keeps per-component mul-then-div order
#pragma float_control(precise, on, push)
// @address 0x4b2908 curved_hud_test_transform_simple
extern "C" void curved_hud_test_transform_simple(c_curved_hud_test *data, float first, float second, real_point2d *result)
{
    real_vector3d first_direction;
    normals_interpolate_experiment(&data->m_basis[0].xyz, &data->m_basis[1].xyz,
        first,
        &first_direction);
    real_vector3d second_direction;
    normals_interpolate_experiment(&data->m_basis[3].xyz, &data->m_basis[2].xyz,
        first,
        &second_direction);
    real_vector3d direction;
    normals_interpolate_experiment(&first_direction, &second_direction, second, &direction);
    normalize3d(&direction);
    float distance = data->m_offset_z;
    float y_scale = data->m_scale.j;
    float x_scale = data->m_scale.i;
    float denominator = distance + direction.k;
    float x = x_scale * direction.i / denominator;
    float y = y_scale * direction.j / denominator;
    result->x = x;
    result->y = y;
}
// match: 0x4b2908: pops the precise block so later code uses default float contraction
#pragma float_control(pop)

// @address 0x488c28 ?noisemaker_zone_make_fake_directional_damage@c_chud_equipment_effect_manager@@QAAXJJPAVc_chud_directional_damage@@@Z
void c_chud_equipment_effect_manager::noisemaker_zone_make_fake_directional_damage(long user_index, long zone_index, c_chud_directional_damage *directional_damage)
{
    s_noisemaker_zone *zone = &m_noisemaker_zones[zone_index];
    union { long ticks; s_damage_flash_elapsed_ticks value; } elapsed;
    elapsed.ticks = game_time_globals->time - zone->start_time;
    s_damage_flash_elapsed_ticks elapsed_ticks = elapsed.value;
    unsigned long seed = (elapsed_ticks.value << 4) ^ zone->datum_index;
    long random = chud_random_value(&seed);
    if (!game_time_get_paused() && (random & 4) && ((random & 0x10) || (random & 0x40)) && (random & 0x100) && (random & 0x200) &&
        (random & 0x800) && user_index != -1)
    {
        long unit_index = player_mapping_globals->output_user_unit_mapping[user_index];
        if (unit_index != -1)
        {
            s_chud_globals_definition *table = chud_globals;
            if (table)
            {
                s_chud_skin_info *row = &table->skins[chud_get_active_skin_index(user_index)];
                if (row->jammer_damage_response.index != -1)
                {
                    real_euler_angles2d angles;
                    {
                        real_point3d head_position;
                        real_vector3d direction;
                        unit_get_head_position(unit_index, &head_position);
                        vector_from_points3d(&zone->position, &head_position, &direction);
                        s_damage_flash_direction_argument normal_direction = { &direction };
                        ((float (*)(s_damage_flash_direction_argument))normalize3d)(normal_direction);
                        euler_angles2d_from_vector3d(&angles, &direction);
                    }
                    angles.yaw += chud_random_fraction(&seed) * 0.2617994f - 0.2617994f;
                    angles.pitch += chud_random_fraction(&seed) * 0.2617994f - 0.2617994f;
                    angles.pitch = PIN(angles.pitch, -1.5707964f, 1.5707964f);
                    {
                        real_vector3d forward;
                        vector3d_from_euler_angles2d(&forward, &angles);
#if defined(_XBOX) && !defined(__clang__)
                        // match: 0x488c28: shared constant-pool base register addresses both k_damage_owner_unknown and the 1.0f load
                        s_damage_flash_owner_argument owner = { (const s_damage_owner *)&k_real_constant_pool_one[7497] };
#else
                        s_damage_flash_owner_argument owner = { &k_damage_owner_unknown };
#endif
                        float one = real_constant_pool_one();
                        ((void (*)(long, long, long, s_damage_flash_owner_argument, const real_vector3d *, float, float, long,
                            bool))player_effect_start)(
                            unit_index, user_index, row->jammer_damage_response.index, owner, &forward, one, one, 1, true);
#if !defined(_XBOX) || defined(__clang__)
                        if (row->jammer_damage_sound.index != -1 && !campaign_bot_user(user_index))
#else
                        if (row->jammer_damage_sound.index != -1)
#endif
                            unspatialized_impulse_sound_new(row->jammer_damage_sound.index, one);
                    }
                }
            }
        }
    }
}

static __forceinline long get_widget_animation_duration(s_chud_widget_base *base, long state)
{
    if (base->animation_data.count && base->animation_data.address)
    {
        s_chud_widget_animation_data *animation = (s_chud_widget_animation_data *)base->animation_data.address;
        return animation->compute_type_duration_msec(state - 1, false);
    }
    return 0;
}

// @address 0x145f58 ?compute_actual_widget_state@c_chud_update_user_data@@QAAJJJJJJJJ@Z
long c_chud_update_user_data::compute_actual_widget_state(
    long chud_definition_index, long collection_index, long widget_index, long weapon_index, long desired_widget_state, long current_widget_state, long current_widget_timer)
{
    // match: preserve the write summary so callers reload widget state.
    user_index = user_index;
    long result = desired_widget_state;
    s_chud_widget_collection *collection = 0;
    s_chud_widget_base *base = 0;
    if (chud_definition_index != -1)
    {
        s_chud_definition *definition = TAG_GET('chdt', s_chud_definition, chud_definition_index);
        if (collection_index >= 0 && collection_index < definition->widget_collection_count)
        {
            collection = &definition->widget_collections[collection_index];
            if (widget_index < collection->bitmap_widget_count)
                base = &collection->bitmap_widgets[widget_index].base;
            else
                base = &collection->text_widgets[widget_index - collection->bitmap_widget_count].base;
        }
    }
    if (collection && base) {
        switch (desired_widget_state) {
        case _widget_state_off:
            switch (current_widget_state) {
            case _widget_state_active:
            case _widget_state_flashing:
                if (get_widget_animation_duration(base, _widget_state_unreadying)) result = _widget_state_unreadying;
                break;
            case _widget_state_initializing:
            case _widget_state_readying:
            case _widget_state_unreadying:
            case _widget_state_impulse:
                if (current_widget_timer < base->compute_state_duration_msec(current_widget_state, false)) result = current_widget_state;
                break;
            }
            break;
        case _widget_state_active:
            switch (current_widget_state) {
            case _widget_state_off:
                if (initializing && get_widget_animation_duration(base, _widget_state_initializing)) result = _widget_state_initializing;
                else if (get_widget_animation_duration(base, _widget_state_readying)) result = _widget_state_readying;
                break;
            case _widget_state_initializing:
            case _widget_state_readying:
            case _widget_state_unreadying:
            case _widget_state_impulse: {
                long duration = base->compute_state_duration_msec(current_widget_state, false);
                if (current_widget_timer < duration && duration != -1) result = current_widget_state;
                break;
            }
            }
            break;
        }
        if ((base->base_flags & FLAG(_chud_widget_base_weapon_swap_hack_bit)) && suppress_weapon_swap_animations) {
            if (result == _widget_state_readying) result = _widget_state_active;
            else if (result == _widget_state_unreadying) result = _widget_state_off;
        }
    }
    if (result == _widget_state_active) {
        if ((base && (base->base_flags & FLAG(_chud_widget_base_die_on_active_bit))) || (collection && (collection->base_flags & FLAG(_chud_widget_base_die_on_active_bit)))) result = _widget_state_off;
    }
    return result;
}

// 0x488100


// @address 0x49f3d0 cortana_effect_set_constants
extern "C" void cortana_effect_set_constants(void)
{
    s_cortana_globals *cortana_globals = g_cortana_globals;
    s_cortana_effect_definition *definition =
        TAG_GET('crte', s_cortana_effect_definition, cortana_globals->cortana_effect_index);
    int enabled;
    union u_shader_constant
    {
        real_vector4d vector;
        real_point3d point;
    };
    real_vector4d origin;
    u_shader_constant constants[16];
    real_point2d position;

    memset(constants, 0, sizeof(constants));
    origin.x = 1.0f;
    origin.y = 1.0f;
    origin.z = 1.0f;
    origin.w = 1.0f;
    constants[0].vector = origin;
    constants[2].vector = origin;
    constants[15].vector = origin;
    enabled = 0;

    if (definition->background_effect_params.s_tag_block::count != 0)
    {
        s_cortana_background_effect_params *reference = (s_cortana_background_effect_params *)definition->background_effect_params.address;
        if (reference != 0)
        {
            if (reference->hsv_effect.count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->hsv_effect.address, g_cortana_globals->cortana_effect_tick,
                    &constants[1].point, 0, 0);
            if (reference->color_scale_effect.count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->color_scale_effect.address, g_cortana_globals->cortana_effect_tick,
                    &constants[0].point, 0, 0);
        }
    }
    if (definition->texcam_effect_params.count != 0)
    {
        s_chud_cinematic_curve_set *reference = (s_chud_cinematic_curve_set *)definition->texcam_effect_params.address;
        if (reference != 0)
        {
            if (reference->channels[0].count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->channels[0].address, g_cortana_globals->cortana_effect_tick,
                    &constants[2].point, 0, 0);
            if (reference->channels[1].count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->channels[1].address, g_cortana_globals->cortana_effect_tick,
                    &constants[14].point, &constants[12].point, &constants[13].point);
            if (reference->channels[3].count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->channels[3].address, g_cortana_globals->cortana_effect_tick,
                    &constants[15].point, 0, 0);
        }
    }
    if (definition->composite_effect_params.count != 0)
    {
        s_chud_cinematic_curve_set *reference = (s_chud_cinematic_curve_set *)definition->composite_effect_params.address;
        if (reference != 0)
        {
            if (reference->channels[0].count != 0)
                chud_compute_follower_value_2d((s_cortana_effect_3d *)reference->channels[0].address, g_cortana_globals->cortana_effect_tick,
                    &constants[5].point.xy, &constants[3].point, &constants[4].point);
            if (reference->channels[1].count != 0)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->channels[1].address, g_cortana_globals->cortana_effect_tick,
                    &constants[8].point, &constants[6].point, &constants[7].point);
            if (reference->channels[2].count != 0)
            {
                chud_compute_follower_value_2d((s_cortana_effect_3d *)reference->channels[2].address, g_cortana_globals->cortana_effect_tick,
                    &position, &constants[9].point, &constants[10].point);
                cortana_build_hsv_constants(position.x, position.y, constants[11].vector.n);
                enabled = 1;
            }
        }
    }
    D3DDevice_SetPixelShaderConstantB(g_rasterizer_device, 8, &enabled, 1);
    D3DDevice_SetPixelShaderConstantFN(g_rasterizer_device, 57, constants[0].vector.n, 16, ((unsigned __int64)31) << 45);
}

// @address 0x49f8e8 set_texture_proc_render_composite
extern "C" void set_texture_proc_render_composite(void)
{
    c_rasterizer::set_aliased_surface_as_texture(0, c_rasterizer::_surface_cortana_effect);
    c_rasterizer::set_aliased_surface_as_texture(1, c_rasterizer::_surface_albedo);
    c_rasterizer::set_sampler_address_mode(
        1, (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_border), (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_border), (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_border));
    long tag_index = chud_globals->flood_texture.index;
    if (tag_index != -1) {
        c_rasterizer_texture_ref texture_ref;
        void *entry;
        texture_ref.clear();
        ::bitmap_group_get_xenon_hardware_format(tag_index, 0, &texture_ref, (bitmap_data const **)((void **)&entry), (__int64 *)(0));
        c_rasterizer::set_sampler_address_mode(2, (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_wrap), (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_wrap),
            (c_rasterizer::e_sampler_address_mode)(c_rasterizer::_sampler_address_wrap));
        long texture_value = texture_ref.get_datum_ref();
        // match: preserve the accepted compiler barrier before binding the sampler reference.
        void __cdecl _ReadWriteBarrier(void);
        _ReadWriteBarrier();
        texture_ref = c_rasterizer_texture_ref(texture_value);
        rasterizer_set_sampler_texture_reference(2, texture_ref);
        if (g_rasterizer_sampler_filter_modes[2] != c_rasterizer::_sampler_filter_bilinear) {
            D3DDevice *device = g_rasterizer_device;
            g_rasterizer_sampler_filter_modes[2] = c_rasterizer::_sampler_filter_bilinear;
            rasterizer_device_set_sampler_filter_modes(device, 2, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
        }
    }
}

// @address 0x8b9318 g_chud_draw_globals

static __forceinline void chud_screen_set_point3d(real_point3d *point, float x, float y, float z)
{
    point->x = x;
    point->y = y;
    point->z = z;
}
static __forceinline void chud_screen_set_rectangle2d(real_rectangle2d *bounds, float x0, float x1, float y0, float y1)
{
    bounds->x0 = x0;
    bounds->x1 = x1;
    bounds->y0 = y0;
    bounds->y1 = y1;
}
static __forceinline void chud_screen_set_vector2d(real_vector2d *vector, float i, float j)
{
    vector->i = i;
    vector->j = j;
}
// @rdata 0x82033e58
static const float chud_screen_wave_amplitude = 0.2f;
static __forceinline void chud_screen_texture_bounds(real_rectangle2d *bounds, const real_vector2d *wave, const real_vector2d *scale)
{
    bounds->x0 = -(wave->i * chud_screen_wave_amplitude);
    bounds->x1 = wave->i * chud_screen_wave_amplitude + scale->i;
    bounds->y0 = -(wave->j * chud_screen_wave_amplitude);
    bounds->y1 = wave->j * chud_screen_wave_amplitude + scale->j;
}

// @address 0x49f9c0 cortana_effect_render_composite_pass
extern "C" void cortana_effect_render_composite_pass(void)
{
    real_point3d position = *global_origin3d;
    real_vector3d up = *global_up3d;
    real_vector3d left = *global_left3d;
    s_cortana_effect_definition *definition = (s_cortana_effect_definition *)tag_get('crte', g_cortana_globals->cortana_effect_index);
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_cortana_effect);
    if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_opaque)
    {
        g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_opaque;
        D3DDevice_SetRenderState_AlphaBlendEnable(g_rasterizer_device, 0);
    }
    real_point3d adjustments = *global_origin3d;
    union
    {
        real_rgb_color filter;
        real_point3d saturation;
    };
    filter.red = 1.0f;
    filter.green = 1.0f;
    filter.blue = 1.0f;
    real_rgb_color offset = { 0.0f, 0.0f, 0.0f };
    if (definition->background_effect_params.s_tag_block::count)
    {
        s_cortana_background_effect_params *reference = (s_cortana_background_effect_params *)definition->background_effect_params.address;
        if (reference)
        {
            if (reference->hsv_effect.count)
                chud_compute_follower_value_3d((s_chud_curve_follower *)reference->hsv_effect.address, g_cortana_globals->cortana_effect_tick,
                    &adjustments, 0, 0);
            if (reference->color_scale_effect.count)
                chud_compute_follower_value_3d(
                    (s_chud_curve_follower *)reference->color_scale_effect.address, g_cortana_globals->cortana_effect_tick, &saturation, 0, 0);
        }
    }
    hue_saturation_control_set_hue_saturaton_and_color_filters(g_hue_saturation_control_in_gamestate, adjustments.x, adjustments.y, adjustments.z, &filter,
        &offset);
    float screen_width = g_chud_draw_globals.virtual_width;
    float screen_height = g_chud_draw_globals.virtual_height;
    chud_screen_set_point3d(&position, screen_width * 0.5f, screen_height * 0.5f, 0.0f);
    real_rectangle2d bounds;
    float horizontal_radius = screen_width * 0.8f;
    float vertical_radius = screen_height * 0.8f;
    real_vector2d texture_scale;
    chud_screen_set_vector2d(&texture_scale, (float)(screen_width / 128.0), (float)(screen_height / 128.0));
    float phase = (float)g_cortana_globals->cortana_effect_tick * g_tentacle_config.k_normal_time_scale
        / (float)game_time_globals->tick_rate;
    chud_screen_set_rectangle2d(&bounds, -horizontal_radius, horizontal_radius, -vertical_radius, vertical_radius);
    real_vector2d wave;
    wave.i = periodic_function_evaluate(_periodic_function_wander, phase + 97.38937f) - 0.5f;
    wave.j = periodic_function_evaluate(_periodic_function_wander, phase + 84.823006f) - 0.5f;
    real_rectangle2d texture_bounds;
    chud_screen_texture_bounds(&texture_bounds, &wave, &texture_scale);
    cortana_effect_draw_quad(&bounds, &position, &up, &left, &texture_bounds, set_texture_proc_render_composite, _chud_shader_type_cortana_composite);
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_display);
}

// @address 0x13f890 ?compute_weapon_update@c_chud_update_user_data@@IAAXJJPBUs_aim_assist_targeting_result@@@Z
void c_chud_update_user_data::compute_weapon_update(long weapon_index, long chud_definition_type, const s_aim_assist_targeting_result *aim_assist_targeting)
{
    weapon_datum *weapon = (weapon_datum *)object_get_and_verify_type(weapon_index, _object_mask_weapon);
    s_chud_definition_weapon_state *update = &m_incoming_definition_infos[chud_definition_type].weapon_state;
    weapon_interface_state interface_state;
    weapon_build_weapon_interface_state(weapon_index, &interface_state);
    m_incoming_definition_infos[chud_definition_type].chud_definition_index =
        TAG_GET('weap', weapon_definition, weapon->definition_index)
            ->chud_interface.index;
    m_incoming_definition_infos[chud_definition_type].weapon_index = weapon_index;
    update->heat = interface_state.heat;
    update->battery = interface_state.battery == 3.402823466e+38f ? 3.402823466e+38f : interface_state.battery * 100.0f;
    update->barrel_spin = interface_state.barrel_spin;
    update->overheating = (float)interface_state.overheated;
    update->charge = interface_state.charge;
    update->primary_clip_remaining = (float)interface_state.magazines[_weapon_magazine_primary].rounds_loaded;
    update->primary_clip_max = (float)interface_state.magazines[_weapon_magazine_primary].rounds_loaded_maximum;
    update->primary_total_remaining = interface_state.magazines[_weapon_magazine_primary].rounds_inventory == -1 ? 3.402823466e+38f : (float)interface_state.magazines[_weapon_magazine_primary].rounds_inventory;
    update->primary_total_max = (float)interface_state.magazines[_weapon_magazine_primary].rounds_inventory_maximum;
    update->reloading = interface_state.magazines[_weapon_magazine_primary].reloading;
    update->fired = interface_state.fired;
    update->lock_available = interface_state.lock_available;
    update->locking = interface_state.locking;
    update->locked = interface_state.locked;
    update->locking_theta = interface_state.locking_theta;
    update->lock_point = interface_state.lock_point;
    update->weapon_flags = 0;
    update->armed_state = 0;
    update->crosshair_state = 0;
    switch (chud_definition_type) {
    case _chud_definition_type_weapon_primary:
        update->armed_state |= (1 << _chud_weapon_armed_state_right_hand);
        break;
    case _chud_definition_type_weapon_secondary:
        update->armed_state |= (1 << _chud_weapon_armed_state_left_hand);
        break;
    case _chud_definition_type_weapon_backpack:
        update->armed_state |= (1 << _chud_weapon_armed_state_backpack);
        break;
    case _chud_definition_type_weapon_support:
        update->armed_state |= (1 << _chud_weapon_armed_state_right_hand);
        break;
    case _chud_definition_type_weapon_parent:
        update->armed_state |= (1 << _chud_weapon_armed_state_right_hand);
        break;
    }
    if ((autoaim_flags & (1 << _autoaim_friendly_bit)) != 0)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_friendly);
    else if (interface_state.charged_plasma_pistol && weapons_aim_assist_targeting_is_valid_for_plasma_pistol_lock(aim_assist_targeting) && aim_assist_targeting->primary_autoaim_level >= 1.0f)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_plasma_track);
    else if ((autoaim_flags & (1 << _autoaim_invincible_bit)) != 0)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_invincible);
    else if ((autoaim_flags & (1 << _autoaim_vulnerable_bit)) != 0)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_enemy_weakpoint);
    else if (update->lock_available)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_lock_available);
    else if ((autoaim_flags & (1 << _autoaim_headshot_bit)) != 0)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_enemy_headshot);
    else if (primary_autoaim < 1.0f)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_normal);
    else
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_enemy);
    if ((update->crosshair_state & (1 << _chud_weapon_crosshair_state_lock_available)) == 0)
        update->crosshair_state |= (1 << _chud_weapon_crosshair_state_lock_unavailable);
    else
        update->crosshair_state &= ~(1 << _chud_weapon_crosshair_state_lock_unavailable);
    if (update->locking)
        update->misc_state |= (1 << _chud_misc_hidden_state_zoomed_bit);
    else if (update->locked)
        update->misc_state |= (1 << _chud_misc_hidden_state_grenades_unusable_bit);
    if ((update->misc_state & (1 << _chud_misc_hidden_state_grenades_unusable_bit)) == 0)
        update->misc_state |= (1 << _chud_misc_hidden_state_backpack_weapon_unavailable_bit);
    else
        update->misc_state &= ~(1 << _chud_misc_hidden_state_backpack_weapon_unavailable_bit);
    if (m_incoming_definition_infos[chud_definition_type].chud_definition_index != -1) {
        s_chud_definition *definition = TAG_GET('chdt', s_chud_definition, m_incoming_definition_infos[chud_definition_type].chud_definition_index);
        if (update->primary_clip_remaining <= (float)definition->low_ammo_loaded_threshold && !update->reloading)
            update->flash_flags |= (1 << _chud_flash_weapon_ammo_loaded_low_bit);
        else if (update->primary_clip_remaining == 0.0f && !update->reloading)
            update->flash_flags |= (1 << _chud_flash_weapon_ammo_loaded_empty_bit);
        if (update->primary_total_remaining <= (float)definition->low_ammo_reserve_threshold)
            update->flash_flags |= (1 << _chud_flash_weapon_ammo_reserve_low_bit);
        else if (update->primary_total_remaining == 0.0f)
            update->flash_flags |= (1 << _chud_flash_weapon_ammo_reserve_empty_bit);
        if (update->battery <= (float)definition->low_battery_threshold)
            update->flash_flags |= (1 << _chud_flash_weapon_battery_low_bit);
        else if (update->battery == 0.0f)
            update->flash_flags |= (1 << _chud_flash_weapon_battery_empty_bit);
        if (update->overheating != 0.0f)
            update->flash_flags |= (1 << _chud_flash_weapon_overheating_bit);
    }
}


// @address 0x489b00 chud_should_draw_motion_sensor
extern "C" bool chud_should_draw_motion_sensor(long user_index)
{
    bool result = false;
    if ((unsigned long)user_index <= 3 && user_index != -1) {
        long player_index = player_mapping_globals->output_user_player_mapping[user_index];
        if (player_index != -1) {
            if ((unsigned short)player_control_globals->output_state[user_index].output.desired_zoom_level == 0xffff
                || ((s_director_globals *)g_director_globals)->director_info[user_index].perspective != _director_perspective_first_person) {
                if (c_chud_manager::x_persistent_global_data->m_chud_scripting_globals.scripting_class_is_active(_chud_scripting_class_motion_sensor, user_index))
                    result = true;
            }
            bool alive = true;
            if (game_engine_running() && player_get(player_index)->player_traits.get_sensor_traits()->m_motion_tracker_setting.get() == _motion_tracker_off)
                alive = false;
            if (!alive)
                result = false;
            if (player_get(player_index)->unit_index == -1)
                result = false;
        }
    }
    bool skull_active = chud_game_skull_is_active(_campaign_skull_secondary_IWHBYD);
    bool final_result = false;
    if (!skull_active)
        final_result = result;
    return final_result;
}


// @address 0x19e050 ?render_debug@c_chud_cortana_effect@@QAAXJ@Z
void c_chud_cortana_effect::render_debug(long user_index)
{
    if (m_current_power > 0.0f && chud_cortana_debug)
    {
        real_point3d position = chud_user_observer_camera(user_index)->position;
        real_vector3d forward = chud_user_observer_camera(user_index)->forward;
        real_vector3d direction;
        vector_from_points3d(&position, &m_effect_origin, &direction);
        normalize3d(&direction);
        float distance = sqrtf(distance_squared3d(&position, &m_effect_origin));
        float facing = 0.0f > dot_product3d(&direction, &forward) ? 0.0f : dot_product3d(&direction, &forward);
        rectangle2d bounds;
        chud_set_rectangle2d(&bounds, 100, 150, 1000, 1000);
        char text[2048];
        text[0] = '\0';
        csnzappendf(text, sizeof(text), "current power= %f|n", m_current_power);
        csnzappendf(text, sizeof(text), "distance= %.3f, facing= %.3f|n", distance, facing);
        csnzappendf(text, sizeof(text), "effect blend= %.3f|n", m_effect_blend);
        csnzappendf(text, sizeof(text),
            "noise a velocity      = %.3f : %.3f|nnoise a scale x       = %.3f : %.3f|nnoise a scale y       = %.3f : %.3f|n"
            "noise b velocity      = %.3f : %.3f|nnoise b scale x       = %.3f : %.3f|nnoise b scale y       = %.3f : %.3f|n"
            "noise pix. threshold  = %.3f : %.3f|nnoise pix. persistence= %.3f : %.3f|nnoise pix. velocity   = %.3f : %.3f|n"
            "noise pix. turbulence = %.3f : %.3f|nnoise trans. scale x  = %.3f : %.3f|nnoise trans. scale y  = %.3f : %.3f|n",
            m_noise_bounds.lower, m_noise_bounds.upper,
            m_vertex_bounds[0].lower, m_vertex_bounds[0].upper,
            m_vertex_bounds[1].lower, m_vertex_bounds[1].upper,
            m_vertex_bounds[2].lower, m_vertex_bounds[2].upper,
            m_vertex_bounds[3].lower, m_vertex_bounds[3].upper,
            m_vertex_bounds[4].lower, m_vertex_bounds[4].upper,
            m_pixel_bounds[0].lower, m_pixel_bounds[0].upper,
            m_pixel_bounds[1].lower, m_pixel_bounds[1].upper,
            m_pixel_bounds[2].lower, m_pixel_bounds[2].upper,
            m_pixel_bounds[3].lower, m_pixel_bounds[3].upper,
            m_pixel_bounds[4].lower, m_pixel_bounds[4].upper,
            m_pixel_bounds[5].lower, m_pixel_bounds[5].upper);
        c_rasterizer_draw_string draw_string;
        c_font_cache_base font_cache;
        draw_string.set_bounds(&bounds);
        draw_string.c_draw_string::draw(&font_cache, text);
    }
}

static __forceinline float chud_scaled_fade(long user_index, float base_scale)
{
    return chud_get_scoreboard_fade(user_index) * chud_get_cinematic_fade() * base_scale;
}
// @address 0x8e69a4 chud_contain_turbulence
bool chud_contain_turbulence;
// @address 0x176290 chud_draw_turbulence
extern "C" void chud_draw_turbulence(long user_index)
{
    chud_contain_turbulence = 0;
    if (!chud_should_draw_screen_normal(user_index) || chud_globals == 0 || (unsigned long)user_index > 3)
        return;

    float scale = c_chud_manager::x_persistent_user_data[user_index].m_cinematic_fade.get_fade();
    if (!chud_draw_begin(user_index, chud_scaled_fade(user_index, scale), 1, 0))
        return;

    c_rasterizer::set_render_target(0, c_rasterizer::_surface_chud_turbulence);
    c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_none);

    real_vector4d color;
    color.i = 0.5f;
    color.j = 0.5f;
    color.k = 0.0f;
    color.l = 0.0f;

    float z_scale = 1.0f;
    union { float as_float; unsigned long as_dword; } slope_scale_bias = { g_zero };
    union { float as_float; unsigned long as_dword; } depth_bias = { g_zero };
    if (g_rasterizer_use_floating_point_z_buffer)
        z_scale = -1.0f;
    if (g_rasterizer_current_z_buffer_mode != c_rasterizer::_z_buffer_mode_off || g_rasterizer_use_floating_point_z_buffer != g_rasterizer_current_z_buffer_floating_point)
    {
        g_rasterizer_current_z_buffer_mode = c_rasterizer::_z_buffer_mode_off;
        g_rasterizer_current_z_buffer_floating_point = g_rasterizer_use_floating_point_z_buffer;
        D3DDevice_SetRenderState_ZEnable(g_rasterizer_device, 0);
        slope_scale_bias.as_float *= z_scale;
        depth_bias.as_float *= z_scale;
        D3DDevice_SetRenderState_SlopeScaleDepthBias(g_rasterizer_device, slope_scale_bias.as_dword);
        D3DDevice_SetRenderState_DepthBias(g_rasterizer_device, depth_bias.as_dword);
    }

    D3DDevice_SetRenderState_CullMode(g_rasterizer_device, 0);
    D3DDevice_SetRenderState_ColorWriteEnable(g_rasterizer_device, 15);
    if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_additive)
    {
        D3DDevice *device = g_rasterizer_device;
        g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_additive;
        rasterizer_set_alpha_blend_mode(device, c_rasterizer::_alpha_blend_additive);
    }
    c_rasterizer::clearf(c_rasterizer::_clear_target0, &color, 0.0f, 0);

    long index = data_next_index((s_data_array *)g_chud_widget_data[user_index], -1);
    if (index != -1)
    {
        do
        {
            s_chud_runtime_widget_datum *widget =
                &((s_chud_runtime_widget_datum *)((s_data_array *)g_chud_widget_data[user_index])->data)[(unsigned short)index];
            long tag_index =
                c_chud_manager::x_persistent_user_data[user_index].m_persistent_definitions[widget->runtime_hud_num].chud_definition_index;
            chud_draw_widget(user_index, widget, tag_index, 1);
            index = data_next_index((s_data_array *)g_chud_widget_data[user_index], index);
        } while (index != -1);
    }

    if (chud_contain_turbulence)
        c_rasterizer::resolve_surface(c_rasterizer::_surface_chud_turbulence, 0, 0, 0, 0);
}

// @address 0x19e6d0 chud_draw_screen_saved_film
extern "C" void chud_draw_screen_saved_film(int user_index)
{

    if (chud_should_draw_screen_saved_film(user_index) != 0
        && chud_globals != 0
        && (unsigned int)user_index <= 3
        && chud_draw_begin(user_index, 1.0f, 0, 1) != 0)
    {
        c_chud_persistent_user_data *persistent = c_chud_manager::x_persistent_user_data + user_index;
        long index = persistent->m_shared_data.widget_list_heads[1];
        if (index != -1)
        {
            do
            {
                s_chud_runtime_widget_datum *widget =
                    &((s_chud_runtime_widget_datum *)((s_data_array *)g_chud_widget_data[user_index])->data)[(unsigned short)index];
                long tag_index =
                    c_chud_manager::x_persistent_user_data[user_index].m_persistent_definitions[widget->runtime_hud_num].chud_definition_index;
                chud_draw_widget(user_index, widget, tag_index, 0);
                index = widget->next_drawn_widget_index;
            } while (index != -1);
        }
    }
}

/* ---- 0x12db38: build the per-user chud update data ------------------------------- */
static __forceinline long unit_get_current_weapon_verified(long unit_index)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    long weapon_index = -1;
    if (unit->unit.current_weapon_index != -1)
        weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
    return weapon_index;
}
static __forceinline long chud_unit_get_dual_weapon(long unit_index)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    long weapon_index = -1;
    if (unit->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
        weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_indices[_unit_weapon_set_secondary]];
    return weapon_index;
}
static __forceinline short chud_unit_grenade_count(long unit_index, short grenade_index)
{
    short count;
    if (grenade_index != -1)
        count = OBJECT_GET(unit_index, unit_datum, _object_mask_unit)->unit.grenade_counts[grenade_index];
    else
        count = 0;
    return count;
}
static __forceinline long chud_hud_interface_index(const c_typed_tag_block<s_tag_reference> *block)
{
    short index = (short)MIN(block->count() - 1, 0);
    long result;
    if (index < 0)
    {
        result = -1;
    }
    else
    {
        const s_tag_reference *reference = &(*block)[index & 0x0fffffff];
        result = reference->index;
    }
    return result;
}
static __forceinline int chud_game_engine_index_out_of_range(long index)
{
    if (index < 1)
        return 1;
    if (index > 10)
        return 1;
    return 0;
}
static __forceinline void chud_definition_set(s_chud_definition_info *definition, long tag_index)
{
    definition->weapon_index = -1;
    definition->chud_definition_index = tag_index;
}
static __forceinline c_game_engine *chud_game_engine_get_validated()
{
    long index = game_engine_globals->game_engine_index;
    if (!chud_game_engine_index_out_of_range(index) && game_engines[index])
        return game_engines[index];
    return 0;
}
static __forceinline bool chud_game_session_active()
{
    game_globals_storage *game = game_globals;
    return game && (game->initializing || game->map_active);
}
static __forceinline bool chud_voice_available()
{
    s_voice_interface_globals *voice = &g_voice_interface_globals;
    bool available = false;
    if (voice->initialized)
    {
        e_voice_lifecycle lifecycle = voice_get_lifecycle();
        if (lifecycle > _voice_lifecycle_none && lifecycle <= _voice_lifecycle_in_game_team_only)
            available = true;
    }
    return available;
}
static __forceinline void chud_bit_flag_set(unsigned short &flags, long bit, bool value)
{
    if (value)
        flags |= (unsigned short)FLAG(bit);
    else
        flags &= (unsigned short)~FLAG(bit);
}
static __forceinline void chud_bit_flag_set(long &flags, long bit, bool value)
{
    if (value)
        flags |= FLAG(bit);
    else
        flags &= ~FLAG(bit);
}
static __forceinline long verified_equipment_remaining_charges(long equipment_index)
{
    equipment_datum *equipment = OBJECT_GET(equipment_index, equipment_datum, _object_mask_equipment);
    short charges = ((equipment_definition *)tag_get('eqip', equipment->item.object.definition_index))->charges;
    long remaining = -1;
    if (charges != -1)
        remaining = charges - equipment->charges_used;
    return remaining;
}
static __forceinline int chud_grenade_type_valid(long grenade_type)
{
    if (grenade_type < 0)
        return 0;
    if (grenade_type >= 4)
        return 0;
    return 1;
}

#if !defined(_XBOX) || defined(__clang__)
// PC: the user's player is zoomed in with the binoculars: zoomed, holding no weapon that zooms itself
// (unit_rotate_zoom_level's test). chud_draw.cpp keeps the binoculars' frame
// where Halo 3 draws it when Crosshair Position is Centered.
extern "C" bool chud_user_zoomed_with_binoculars(long user_index)
{
    const long player_index = player_index_from_user_index_render(user_index);
    if (player_index == -1 || ((s_director_globals *)g_director_globals)->director_info[user_index].perspective != _director_perspective_first_person)
        return false;
    const long unit_index = player_get(player_index)->unit_index;
    if (unit_index == -1 || OBJECT_GET(unit_index, unit_datum, _object_mask_unit)->unit.current_zoom_level == -1)
        return false;
    const long weapon_index = unit_get_current_weapon_verified(unit_index);
    return weapon_index == -1 || !weapon_is_zoomable(weapon_index);
}
#endif

// @address 0x13daa8 ??0c_chud_update_user_data@@QAA@JJ_N@Z
c_chud_update_user_data::c_chud_update_user_data(long user_index, long previous_unit_index, bool force_initialization)
{
    memset(this, 0, sizeof(*this));
    this->user_index = user_index;
    this->player_index = -1;
    this->unit_index = -1;
    for (long i = 0; i < 12; i++)
    {
        m_incoming_definition_infos[i].chud_definition_index = -1;
        m_incoming_definition_infos[i].weapon_index = -1;
    }
    s_chud_skin_info *row = &chud_globals->skins[chud_get_active_skin_index(user_index)];
    this->player_index = player_index_from_user_index_render(user_index);
    if (this->player_index != -1)
    {
    player_datum *player = player_get(this->player_index);
    if (force_initialization || player->unit_index != previous_unit_index)
        initializing = true;
    if (player->unit_index != -1)
    {
        bool weapons_hidden = false;
        const long unit_index = player->unit_index;
        unit_datum *unit = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit);
        this->unit_index = unit_index;
        const s_aim_assist_targeting_result *targeting = &unit->unit.aim_assist_data;
        unit_interface_state interface_state;
        unit_build_unit_interface_state(player->unit_index, &interface_state);
        unit_valid = true;
        primary_autoaim = targeting->primary_autoaim_level;
        secondary_autoaim = targeting->secondary_autoaim_level;
        body_vitality = unit->object.body_vitality;
        this->shield_vitality = unit->object.shield_vitality;
        current_grenade_index = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit)->unit.current_grenade_index;
        for (long grenade_index = 0; grenade_index < 4; grenade_index++)
            grenade_counts[grenade_index] = chud_unit_grenade_count(player->unit_index, (short)grenade_index);
        is_single_wielding = interface_state.is_single_wielding;
        is_dual_wielding = interface_state.is_dual_wielding;
        long zoom_level;
        if (((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_first_person)
            zoom_level = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit)->unit.current_zoom_level;
        else
            zoom_level = -1;
        this->zoom_level = zoom_level;
        grenades_disabled = interface_state.grenades_disabled;
        frag_grenade_count = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit)->unit.grenade_counts[_unit_grenade_human_fragmentation];
        plasma_grenade_count = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit)->unit.grenade_counts[_unit_grenade_covenant_plasma];
        damage_flags = unit->object.damage_flags;
        binoculars_enabled = false;
        const long &current_unit_index = player->unit_index;
        if (zoom_level != -1 && unit_get_current_weapon_verified(player->unit_index) != -1)
        {
            if (weapon_rotate_zoom_level(unit_get_current_weapon_verified(current_unit_index), -1) == -1)
                binoculars_enabled = true;
        }
        motion_sensor_enabled = chud_should_draw_motion_sensor(user_index);
        shield_enabled = game_engine_player_has_shield(this->player_index);
        tracked_target = (bool)((player->flags >> _player_is_tracked_target_bit) & 1);
        locked_target = (bool)((player->flags >> _player_is_locked_target_bit) & 1);
        equipment_index = OBJECT_GET(this->unit_index, unit_datum, _object_mask_unit)->unit.equipment_object_index;
        if (equipment_index != -1 && verified_equipment_remaining_charges(equipment_index) == 0)
            equipment_index = -1;
        unit_definition *definition = (unit_definition *)tag_get('unit', unit->object.definition_index);
        m_incoming_definition_infos[_chud_definition_type_unit].chud_definition_index = chud_hud_interface_index(&definition->huds);
        m_incoming_definition_infos[_chud_definition_type_unit].weapon_index = -1;
        c_chud_scripting *chud_scripting = &c_chud_manager::x_persistent_global_data->m_chud_scripting_globals;
        if (!chud_scripting->scripting_class_is_active(_chud_scripting_class_grenade_spike, user_index) && grenade_counts[_unit_grenade_brute_claymore] > 0)
            chud_scripting->m_show_spike_grenades = true;
        if (!chud_scripting->scripting_class_is_active(_chud_scripting_class_grenade_fire, user_index) && grenade_counts[_unit_grenade_firebomb] > 0)
            chud_scripting->m_show_fire_grenades = true;
        study_autoaim(player->unit_index);
        if (equipment_index != -1)
        {
            equipment_datum *equipment = OBJECT_GET(equipment_index, equipment_datum, _object_mask_equipment);
            long hud_interface_index = ((equipment_definition *)tag_get('eqip', equipment->item.object.definition_index))->chud_reference_index;
            chud_definition_set(&m_incoming_definition_infos[_chud_definition_type_equipment], hud_interface_index);
        }
        // match: 0x13daa8: qualifying the guard read keeps the parent lookup load in r8 at 0x12e018 after the seat check.
        const volatile object_datum &object = unit->object;
        if (object.parent_object_index != -1 && unit->unit.parent_seat_index != -1)
        {
            unit_datum *parent = OBJECT_GET(unit->object.parent_object_index, unit_datum, _object_mask_unit);
            unit_definition *parent_definition = (unit_definition *)tag_get('unit', parent->object.definition_index);
            unit_seat *seat = &parent_definition->seats.begin()[unit->unit.parent_seat_index];
            m_incoming_definition_infos[_chud_definition_type_unit_parent].chud_definition_index = chud_hud_interface_index(&seat->seat_huds);
            m_incoming_definition_infos[_chud_definition_type_unit_parent].weapon_index = -1;
            if (!(bool)((seat->flags >> _unit_seat_allows_weapons_bit) & 1))
                weapons_hidden = true;
            if ((bool)((seat->flags >> _unit_seat_is_gunner_bit) & 1))
            {
                long weapon_index = unit_get_current_weapon_verified(unit->object.parent_object_index);
                if (weapon_index == -1)
                {
                    for (long child_index = parent->object.first_child_object_index; child_index != -1; )
                    {
                        unit_datum *child = OBJECT_GET(child_index, unit_datum, _object_mask_unit);
                        if ((bool)((child->object.flags >> _object_created_with_parent_bit) & 1)
                            && (FLAG(child->object.type) & _object_mask_unit) != 0
                            && (bool)((((unit_definition *)tag_get('obje', child->object.definition_index))->flags >> _unit_turret_receives_parent_gunner_bit) & 1))
                        {
                            weapon_index = unit_inventory_get_weapon_or_none(child_index,
                                OBJECT_GET(child_index, unit_datum, _object_mask_unit)->unit.current_weapon_index);
                            if (weapon_index != -1)
                                break;
                        }
                        child_index = child->object.next_object_index;
                    }
                }
                if (weapon_index != -1)
                {
                    compute_weapon_update(weapon_index, _chud_definition_type_weapon_parent, targeting);
                    m_incoming_definition_infos[_chud_definition_type_unit_parent].weapon_index = m_incoming_definition_infos[_chud_definition_type_weapon_parent].weapon_index;
                }
            }
        }
        if (!weapons_hidden && unit_get_current_weapon_verified(player->unit_index) != -1)
        {
            long weapon_index = unit_get_current_weapon_verified(current_unit_index);
            compute_weapon_update(weapon_index, weapon_is_support_weapon(weapon_index) ? _chud_definition_type_weapon_support : _chud_definition_type_weapon_primary, targeting);
        }
        if (!weapons_hidden && chud_unit_get_dual_weapon(player->unit_index) != -1)
            compute_weapon_update(chud_unit_get_dual_weapon(current_unit_index), _chud_definition_type_weapon_secondary,
                targeting);
        long backpack_weapon_index = chud_compute_unit_backpack_weapon_index(player->unit_index);
        if (!weapons_hidden && backpack_weapon_index != -1)
            compute_weapon_update(backpack_weapon_index, _chud_definition_type_weapon_backpack, targeting);
    }

    if (game_globals->options.game_mode == _game_mode_multiplayer)
    {
        game_engine_get_hud_interface_state(user_index, &m_game_engine_state);
        m_incoming_definition_infos[_chud_definition_type_scoreboard].chud_definition_index = row->interface_references[0].index;
        m_incoming_definition_infos[_chud_definition_type_scoreboard].weapon_index = -1;
        if (!g_chud_network_status_override)
        {
            long *network_status = m_network_quality;
            network_status[0] = 0;
            network_status[1] = 0;
            network_status[2] = 0;
            network_status[3] = 0;
            network_session_interface_get_game_network_quality(network_status);
        }
    }
    else if (game_globals->options.game_mode == _game_mode_campaign && campaign_metagame_get_hud_interface_state(user_index, &metagame_state))
    {
        chud_definition_set(&m_incoming_definition_infos[_chud_definition_type_scoreboard], row->interface_references[1].index);
    }
    chud_definition_set(&m_incoming_definition_infos[_chud_definition_type_sandbox], row->interface_references[3].index);
    s_saved_film_hud_interface_state *saved_film_progress = &m_saved_film_state;
    memset(saved_film_progress, 0, sizeof(*saved_film_progress));
    chud_get_saved_film_progress(saved_film_progress);
    saved_film_snippet_get_hud_interface_state(saved_film_progress);
    chud_definition_set(&m_incoming_definition_infos[_chud_definition_type_saved_film], row->interface_references[2].index);
    if (game_globals->options.game_mode == _game_mode_multiplayer)
    {
        c_game_engine *game_engine = chud_game_engine_get_validated();
        m_incoming_definition_infos[_chud_definition_type_multiplayer_intro].chud_definition_index = game_engine ? game_engine->get_message_chud_reference() : -1;
        m_incoming_definition_infos[_chud_definition_type_multiplayer_intro].weapon_index = -1;
    }

    if (game_globals->options.game_mode == _game_mode_multiplayer)
    {
        long game_engine_index = game_engine_globals->game_engine_index;
        const bool has_teams = !chud_game_engine_index_out_of_range(game_engine_index)
            && game_engines[game_engine_index] && (game_engine_globals->flags & FLAG(_game_engine_variant_has_teams_bit)) != 0;
        if (has_teams)
            active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_team);
        else
            active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_ffa);
        switch (m_game_engine_state.game_engine_type)
        {
        case _game_engine_type_ctf: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_ctf); break;
        case _game_engine_type_slayer: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_slayer); break;
        case _game_engine_type_oddball: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_oddball); break;
        case _game_engine_type_king: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_king); break;
        case _game_engine_type_vip: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_vip); break;
        case _game_engine_type_juggernaut: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_juggernaut); break;
        case _game_engine_type_territories: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_territories); break;
        case _game_engine_type_assault: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_assault); break;
        case _game_engine_type_infection: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_infection); break;
        case _game_engine_type_sandbox: active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_multiplayer_sandbox); break;
        }
        c_game_engine *game_engine = chud_game_engine_get_validated();
        long team_designator;
        if (game_engine)
            team_designator = game_engine->get_player_team_designator(this->player_index);
        else
            team_designator = game_engine_team_index_to_team_designator((e_game_team)player->configuration.host.team_index);
        const c_game_variant *variant = current_game_variant();
        bool symmetric = variant ? variant->get_rules_are_symmetric() : false;
        const void *vip_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_vip);
        const void *juggernaut_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_juggernaut);
        const void *infection_variant = chud_game_variant_get_engine_variant(variant, _game_engine_type_infection);
        bool vip = vip_variant && (bool)((m_game_engine_state.variant_custom_flags >> game_engine_interface_state::_variant_custom_a_available_bit) & 1);
        bool juggernaut = juggernaut_variant && (bool)((m_game_engine_state.variant_custom_flags >> game_engine_interface_state::_variant_custom_a_available_bit) & 1);
        bool infection = infection_variant && (bool)((m_game_engine_state.variant_custom_flags >> game_engine_interface_state::_variant_custom_a_available_bit) & 1);
        bool special_role = vip || juggernaut || infection;
        if (!special_role)
        {
            if (!symmetric)
            {
                SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_game_team_offense, team_designator != 0);
                SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_game_team_defense, team_designator == 0);
            }
            else
            {
                active_flags[_chud_state_group_team_and_voice] |= FLAG(_chud_game_team_doesnt_apply);
            }
        }
        else
        {
            active_flags[_chud_state_group_team_and_voice] |= FLAG(_chud_game_team_special);
            if (vip && !symmetric)
                active_flags[_chud_state_group_team_and_voice] |= FLAG(_chud_game_team_special_and_defense);
        }
    }
    else
    {
        bool multiple_players = false;
        if (game_globals->options.game_mode == _game_mode_campaign)
            multiple_players = players_get_active_and_in_game_count(true) > 1;
        if (multiple_players)
            active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_campaign_coop);
        else
            active_flags[_chud_state_group_game] |= FLAG(_chud_game_state_campaign_single);
    }

    long voice_state;
    long voice_talking;
    voice_get_local_player_hud_state((unsigned short)this->player_index, &voice_state, &voice_talking);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_no_voice_icon, voice_state == _voice_player_hud_configuration_none);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_banned_voice_icon, voice_state == _voice_player_hud_configuration_unavailable_due_to_user || voice_state == _voice_player_hud_configuration_unavailable_due_to_game);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_radio_voice_icon, voice_state == _voice_player_hud_configuration_push_to_talk && voice_talking == _voice_player_hud_status_none);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_radio_broadcasting_icon, voice_state == _voice_player_hud_configuration_push_to_talk && voice_talking == _voice_player_hud_status_broadcasting_push_to_talk);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_open_icon, voice_state == _voice_player_hud_configuration_open_channel && voice_talking == _voice_player_hud_status_none);
    SET_BIT(active_flags[_chud_state_group_team_and_voice], _chud_voice_open_broadcasting_icon, voice_state == _voice_player_hud_configuration_open_channel && voice_talking == _voice_player_hud_status_broadcasting_open_channel);
    switch ((unsigned long)chud_get_active_skin_type(user_index))
    {
    case _chud_skin_type_default: active_flags[_chud_state_group_skin] |= FLAG(_chud_skin_state_spartan); break;
    case _chud_skin_type_dervish: active_flags[_chud_state_group_skin] |= FLAG(_chud_skin_state_elite); break;
    case _chud_skin_type_monitor: active_flags[_chud_state_group_skin] |= FLAG(_chud_skin_state_monitor); break;
    }
    chud_bit_flag_set(active_flags[_chud_state_group_game], _chud_game_state_film_playback, chud_game_session_active() && game_globals->options.game_playback != _game_playback_none);
    active_flags[_chud_state_group_window_size] |= FLAG(chud_get_current_resolution(user_index));
    if (player->unit_index != -1 && game_engine_is_player_in_edit_mode(this->player_index, 0, 0))
        active_flags[_chud_state_group_sandbox_editor] |= FLAG(m_game_engine_state.crosshair_state) | 0x10;

    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_friendly_score_available, m_game_engine_state.friendly_score_available);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_enemy_score_available, m_game_engine_state.enemy_score_available);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_variant_name_available, wcslen(m_game_engine_state.variant_name_string) != 0);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_talking_player_available, m_game_engine_state.talking_player_available);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_arming_meter_available, m_game_engine_state.arming_meter_available);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_time_left_available, m_game_engine_state.timed_game || m_game_engine_state.in_sudden_death);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_friendly_possession_marker, m_game_engine_state.friendly_has_possession_marker);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_enemy_possession_marker, m_game_engine_state.enemy_has_possession_marker);
    bool show_time_remaining = m_game_engine_state.round_starting;
    if (!show_time_remaining)
    {
        unsigned long hud_flags = m_game_engine_state.variant_custom_flags;
        SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_variant_custom_a, (bool)((hud_flags >> game_engine_interface_state::_variant_custom_a_available_bit) & 1));
        SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_variant_custom_b, (bool)((hud_flags >> game_engine_interface_state::_variant_custom_b_available_bit) & 1));
        SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_variant_custom_c, (bool)((hud_flags >> game_engine_interface_state::_variant_custom_c_available_bit) & 1));
    }
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_round_start_period, show_time_remaining);
    SET_BIT(active_flags[_chud_state_group_game_engine], _chud_game_engine_state_test_enabled, g_network_interface_show_network_quality || g_chud_network_status_override);

    c_chud_persistent_user_data *persistent = c_chud_manager::x_persistent_user_data;
    bool training_active = persistent[user_index].m_flags[0];
    if (g_cortana_globals->cortana_effect_index != -1)
        training_active = false;
    SET_BIT(active_flags[_chud_state_group_misc], _chud_misc_state_texture_cam_available, training_active);
    if (this->zoom_level != -1 && targeted_object_index != -1)
        active_flags[_chud_state_group_misc] |= FLAG(_chud_misc_state_sniper_flava_available);
    c_chud_persistent_user_data *user_persistent = &persistent[this->user_index];
    SET_BIT(active_flags[_chud_state_group_misc], _chud_misc_state_player_training_available, user_persistent->m_shared_data.player_training_available);
    SET_BIT(active_flags[_chud_state_group_misc], _chud_misc_state_campaign_objective_available, user_persistent->m_shared_data.campaign_objective_timer > 0);

    game_globals_storage *game = game_globals;
    float motion_tracker_range;
    if (game->options.game_mode == _game_mode_multiplayer)
        motion_tracker_range = player->player_traits.m_sensors.get_motion_tracker_range_meters();
    else
        motion_tracker_range = 25.0f;
    motion_sensor_range = motion_tracker_range;
    SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_sensor_range_10m, fabsf(motion_tracker_range - 10.0f) < 0.0001f);
    SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_sensor_range_25m, fabsf(motion_tracker_range - 25.0f) < 0.0001f);
    SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_sensor_range_75m, fabsf(motion_tracker_range - 75.0f) < 0.0001f);
    SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_sensor_range_150m, fabsf(motion_tracker_range - 150.0f) < 0.0001f);
    if (game->options.game_mode == _game_mode_campaign)
    {
        long player_count = metagame_state.active_player_count;
        if (player_count > 0)
        {
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_primary_talking, metagame_state.active_player_talking[0]);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_secondary_available, player_count > 1);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_secondary_talking, metagame_state.active_player_talking[1]);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_tertiary_available, player_count > 2);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_tertiary_talking, metagame_state.active_player_talking[2]);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_quaternary_available, player_count > 3);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_quaternary_talking, metagame_state.active_player_talking[3]);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_transient_score_available, metagame_state.transient_score != 0);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_multikill_available, metagame_state.multikill_available);
            SET_BIT(active_flags[_chud_state_group_hindsight], _chud_hindsight_state_meta_negative_score_available, metagame_state.negative_transient_score_available);
        }
    }

    if (this->unit_index != -1)
    {
        bool has_maximum_shield = player->player_traits.m_shield_vitality.get_maximum_shield_vitality() > 0.0f;
        switch (this->zoom_level)
        {
        case -1: active_flags[_chud_state_group_unit_zoom] |= FLAG(_chud_unit_zoom_state_unzoomed); break;
        case 0: active_flags[_chud_state_group_unit_zoom] |= FLAG(_chud_unit_zoom_state_zoom1); break;
        case 1: active_flags[_chud_state_group_unit_zoom] |= FLAG(_chud_unit_zoom_state_zoom2); break;
        }
        if (m_incoming_definition_infos[_chud_definition_type_weapon_support].weapon_index != -1)
            active_flags[_chud_state_group_unit_armed] |= FLAG(_chud_unit_armed_state_support_weapon);
        else if (m_incoming_definition_infos[_chud_definition_type_weapon_secondary].weapon_index != -1)
            active_flags[_chud_state_group_unit_armed] |= FLAG(_chud_unit_armed_state_dual_wielding);
        else if (m_incoming_definition_infos[_chud_definition_type_weapon_primary].weapon_index != -1)
            active_flags[_chud_state_group_unit_armed] |= FLAG(_chud_unit_armed_state_single_wielding);
        else
            active_flags[_chud_state_group_unit_armed] |= FLAG(_chud_unit_armed_state_unarmed);
        if (motion_sensor_enabled)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_motion_sensor_enabled);
        else
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_motion_sensor_disabled);
        long grenade_index = current_grenade_index;
        if (chud_grenade_type_valid(grenade_index) && grenade_counts[grenade_index] > 0)
            active_flags[_chud_state_group_unit_misc] |= FLAG(grenade_index + 2);
        if (binoculars_enabled)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_binoculars_enabled);
        else
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_binoculars_disabled);
        if (((s_director_globals *)g_director_globals)->director_info[user_index].perspective == _director_perspective_third_person)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_third_person);
        else
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_first_person);
        long player_index = this->player_index;
        if (player_index != -1 && chud_voice_available() && voice_player_is_talking((unsigned short)player_index))
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_talking);
        player_index = this->player_index;
        if (player_index != -1 && chud_voice_available())
        {
            bool incoming = false;
            if (g_voice_interface_globals.initialized)
                incoming = g_voice_observer.get_player_push_to_talk_mask(player_index & 0xffff) != 0;
            if (incoming)
                active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_broadcasting);
        }
        float shield_vitality = this->shield_vitality;
        if (shield_vitality > 3.0f)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_overshield_4);
        if (shield_vitality > 2.0f)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_overshield_3);
        if (shield_vitality > 1.0f)
            active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_overshield_2);
        SET_BIT(active_flags[_chud_state_group_unit_misc], _chud_unit_misc_state_shield_available, has_maximum_shield);
        if (has_maximum_shield && shield_vitality == 0.0f)
            flash_flags |= FLAG(_chud_flash_weapon_ammo_loaded_empty_bit);
        else if (has_maximum_shield && shield_vitality <= 0.25f)
            flash_flags |= FLAG(_chud_flash_weapon_ammo_loaded_low_bit);
        long grenade_type = 0;
        do
        {
            chud_bit_flag_set(flash_flags, grenade_type + 2, grenade_counts[grenade_type] == 0);
        } while (++grenade_type < 4);
    }
    else
    {
        active_flags[_chud_state_group_unit_zoom] |= FLAG(_chud_unit_zoom_state_unzoomed);
        active_flags[_chud_state_group_unit_misc] |= FLAG(_chud_unit_misc_state_third_person);
    }
    bool zoom_visible;
    if (this->unit_index != -1)
        zoom_visible = this->zoom_level != -1;
    else
        zoom_visible = false;
    SET_BIT(hidden_state_flags, _chud_misc_hidden_state_zoomed_bit, zoom_visible);
    SET_BIT(hidden_state_flags, _chud_misc_hidden_state_grenades_unusable_bit, !has_no_secondary_weapons());
    if (m_incoming_definition_infos[_chud_definition_type_weapon_backpack].weapon_index == -1)
        hidden_state_flags |= FLAG(_chud_misc_hidden_state_backpack_weapon_unavailable_bit);
    }
}

// 0x4722f8
// @address 0x489270 chud_generate_damage_flash_texture
extern "C" bool chud_generate_damage_flash_texture(long user_index)
{
    bool result = false;
    if (chud_should_draw_screen_normal(user_index) && chud_globals != 0 && (unsigned int)user_index <= 3)
    {
        c_chud_persistent_user_data &user = c_chud_manager::x_persistent_user_data[user_index];
        long i = 0;
        while (i < NUMBEROF(user.m_directional_damage.m_instances) &&
            user.m_directional_damage.m_instances[i].end_time <= game_time_globals->time)
            ++i;
        if (i == NUMBEROF(user.m_directional_damage.m_instances))
            return false;
        float base_scale = user.m_cinematic_fade.get_fade();
        if (chud_draw_begin((int)user_index, chud_scaled_fade(user_index, base_scale), 0, 0) != 0)
        {
            c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_none);
            c_rasterizer::set_render_target(0, c_rasterizer::_surface_aux_chud_overlay);
            c_rasterizer::set_render_target(1, c_rasterizer::_surface_none);
            if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_opaque)
            {
                g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_opaque;
                D3DDevice_SetRenderState_AlphaBlendEnable(g_rasterizer_device, 0);
            }
            result = user.m_directional_damage.generate_damage_flash_texture(user_index);
            if (result)
                c_rasterizer::resolve_surface(c_rasterizer::_surface_aux_chud_overlay, 0, 0, 0, 0);
            c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_depth_stencil);
        }
    }
    return result;
}

// @address 0x1969a8 ?chud_draw_screen@@YAXJ@Z
void chud_draw_screen(long user_index)
{
    if (chud_should_draw_screen_normal(user_index) && chud_globals != 0 && (unsigned int)user_index <= 3)
    {
        float fade_scale = c_chud_manager::x_persistent_user_data[user_index].m_cinematic_fade.get_fade();
        float fade = chud_get_scoreboard_fade(user_index) * chud_get_cinematic_fade() * fade_scale;
        if (chud_draw_begin(user_index, fade, 1, 0) != 0)
        {
            long widget_index = c_chud_manager::x_persistent_user_data[user_index].m_shared_data.widget_list_heads[0];
            if (widget_index != -1)
            {
                do
                {
                    s_chud_runtime_widget_datum *widget = &(
                        (s_chud_runtime_widget_datum *)((s_data_array *)g_chud_widget_data[user_index])->data)[(unsigned short)widget_index];
                    chud_draw_widget(user_index, widget,
                        c_chud_manager::x_persistent_user_data[user_index]
                        .m_persistent_definitions[widget->runtime_hud_num].chud_definition_index, 0);
                    widget_index = widget->next_drawn_widget_index;
                } while (widget_index != -1);
            }
            if (chud_should_draw_motion_sensor(user_index))
                c_chud_manager::x_persistent_user_data[user_index].m_motion_sensor.draw();
            bool draw_widgets = true;
            if (players_globals->reading_terminal != 0)
                draw_widgets = false;
            if (draw_widgets)
                chud_navpoint_manager_draw(&c_chud_manager::x_persistent_user_data[user_index].m_navpoint_manager, user_index);
            c_chud_manager::x_persistent_user_data[user_index].m_messaging_manager.draw(user_index);
#if !defined(_XBOX) || defined(__clang__)
            if (user_index == 0 && fade > 0.5f) // the keyboard is the first player's; a faded HUD leaves it to the overlay
                chud_draw_text_chat(user_index);
#endif
            c_chud_manager::x_persistent_user_data[user_index].m_shared_data.cortana_effect.render_debug(user_index);
        }
    }
    if (g_cortana_globals->cortana_effect_index != -1 && chud_globals != 0 && (unsigned int)user_index <= 3
        && chud_draw_begin(user_index, real_constant_pool_one(), 1, 0) != 0 && g_cortana_globals->cortana_effect_index != -1)
    {
        cortana_effect_set_constants();
        c_rasterizer::set_render_target(0, c_rasterizer::_surface_cortana_effect);
        c_rasterizer::resolve_surface(c_rasterizer::_surface_cortana_effect, 0, 0, 0, 0);
        cortana_effect_render_cortana_buffer();
        cortana_effect_render_tentacles();
        c_rasterizer::resolve_surface(c_rasterizer::_surface_albedo, 0, 0, 0, 0);
        cortana_effect_render_composite_pass();
    }
}

// @address 0x177d88 chud_cortana_effect_begin_frame
extern "C" void chud_cortana_effect_begin_frame(c_chud_cortana_effect *effect, long user_index)
{
    int enabled;
    int disabled;
    real_point2d screen_position;
    float x, y;
    if (!(effect->m_current_power <= 0.0f)) {
        c_curved_hud_test curved_hud;
        c_chud_point_tracker *tracker = &effect->m_effect_tracker;
        tracker->m_active = true;
        const real_point3d *position = &effect->m_effect_origin;
        tracker->m_position = *position;
        chud_point_tracker_prepare_for_draw(tracker, 0.0f);
        screen_position = effect->m_effect_tracker.m_position_screenspace;
        curved_hud.inverse_transform(&screen_position, &x, &y);
        effect->set_constants(effect->m_effect_blend, x, y);
        c_rasterizer::set_render_target(0, c_rasterizer::_surface_albedo);
        c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_none);
        c_rasterizer::clear(c_rasterizer::_clear_target, 0, 1.0f, 0);
        if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_alpha_blend) {
            g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_alpha_blend;
            D3DDevice *device = g_rasterizer_device;
            D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
            D3DDevice_SetRenderState_BlendOp(device, 0);
            D3DDevice_SetRenderState_SrcBlend(device, 6);
            D3DDevice_SetRenderState_DestBlend(device, 7);
        }
        D3DDevice_SetRenderState_ColorWriteEnable(g_rasterizer_device, 15);
        enabled = 1;
        D3DDevice_SetVertexShaderConstantB(g_rasterizer_device, 7, &enabled, 1);
        D3DDevice_SetPixelShaderConstantB(g_rasterizer_device, 7, &enabled, 1);
    } else {
        if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_alpha_blend) {
            g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_alpha_blend;
            rasterizer_set_alpha_blend_mode(g_rasterizer_device, c_rasterizer::_alpha_blend_alpha_blend);
        }
        disabled = 0;
        D3DDevice_SetVertexShaderConstantB(g_rasterizer_device, 7, &disabled, 1);
        D3DDevice_SetPixelShaderConstantB(g_rasterizer_device, 7, &disabled, 1);
        c_chud_point_tracker *tracker = &effect->m_effect_tracker;
        tracker->m_active = false;
        tracker->m_position = *global_origin3d;
    }
}

// @address 0x11fd80c g_chud_projection_normalized_scale
real_point2d g_chud_projection_normalized_scale;
// @address 0x11fd814 g_chud_projection_top_center
real_point2d g_chud_projection_top_center;
// @address 0x11fd81c g_chud_projection_bottom_right
real_point2d g_chud_projection_bottom_right;
// @address 0x11fd824 g_chud_projection_top_left
real_point2d g_chud_projection_top_left;

static __forceinline void chud_draw_set_vertex_texture_select(long sampler_index, const c_rasterizer_texture_ref *a,
    const c_rasterizer_texture_ref *b)
{
    rasterizer_set_sampler_texture_reference(sampler_index + 20, *(sampler_index >= 0 ? b : a));
}
static __forceinline void chud_draw_scale_camera_bounds(
    real_rectangle2d *rectangle, const rectangle2d *bounds, const render_camera *camera, const real_rectangle2d *reference)
{
    set_real_rectangle2d(rectangle,
        reference->x1 * ((real)bounds->x0 / (real)camera->render_pixel_bounds.x1),
        reference->x1 * ((real)bounds->x1 / (real)camera->render_pixel_bounds.x1),
        reference->y1 * ((real)bounds->y0 / (real)camera->render_pixel_bounds.y1),
        reference->y1 * ((real)bounds->y1 / (real)camera->render_pixel_bounds.y1));
}
static __forceinline void chud_draw_scale_bounds(
    real_rectangle2d *rectangle, const rectangle2d *bounds, const rectangle2d *fullscreen_bounds, const real_rectangle2d *reference)
{
    set_real_rectangle2d(rectangle,
        reference->x1 * ((real)bounds->x0 / (real)fullscreen_bounds->x1),
        reference->x1 * ((real)bounds->x1 / (real)fullscreen_bounds->x1),
        reference->y1 * ((real)bounds->y0 / (real)fullscreen_bounds->y1),
        reference->y1 * ((real)bounds->y1 / (real)fullscreen_bounds->y1));
}
// @address 0x176668 chud_draw_begin
extern "C" unsigned char chud_draw_begin(long user_index, float global_hud_alpha, bool setup_cortana_effect, bool drawing_saved_film)
{
    if (!chud_globals)
        return false;
    s_chud_skin_info *skin = &chud_globals->skins[chud_get_active_skin_index(user_index)];
    if (skin->curvature_infos_count < 1)
        return false;

    s_chud_shared_persistent_user_data *persistent_user_data =
        &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
    const c_player_view *view = c_player_view::get_global_player_view();
    const render_camera *rasterizer_camera = view->get_rasterizer_camera();

    g_chud_draw_globals.user_index = user_index;
    g_chud_draw_globals.user_skin_index = chud_get_active_skin_index(user_index);
    g_chud_draw_globals.current_resolution = persistent_user_data->thread_safe_current_resolution;
    g_chud_draw_globals.current_curvature_info = chud_compute_curvature_info(user_index, g_chud_draw_globals.current_resolution);
    g_chud_draw_globals.current_sensor_origin = g_chud_draw_globals.current_curvature_info->sensor_origin;
    g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds = rasterizer_camera->window_title_safe_pixel_bounds;

    real inset_x = (real)(g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x1 - g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x0) *
        g_chud_draw_globals.current_curvature_info->safe_frame_ding.i * 0.5f;
    real inset_y = (real)(g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y1 - g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y0) *
        g_chud_draw_globals.current_curvature_info->safe_frame_ding.j * 0.5f;
    g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x0 += (long)inset_x;
    g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y0 += (long)inset_y;
    g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x1 -= (long)inset_x;
    g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y1 -= (long)inset_y;

    set_real_rectangle2d(&g_chud_draw_globals.displayed_global_bounds,
        (real)rasterizer_camera->display_pixel_bounds.x0,
        (real)rasterizer_camera->display_pixel_bounds.x1,
        (real)rasterizer_camera->display_pixel_bounds.y0,
        (real)rasterizer_camera->display_pixel_bounds.y1);
    const rectangle2d *fullscreen_pixel_bounds = &rasterizer_camera->render_pixel_bounds;
    const rectangle2d *fullscreen_title_safe_pixel_bounds = &rasterizer_camera->render_title_safe_pixel_bounds;
    set_real_rectangle2d(&g_chud_draw_globals.displayed_global_safe_bounds,
        g_chud_draw_globals.displayed_global_bounds.x1 *(
            (real)rasterizer_camera->render_title_safe_pixel_bounds.x0 / (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.displayed_global_bounds.x1 *(
            (real)rasterizer_camera->render_title_safe_pixel_bounds.x1 / (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.displayed_global_bounds.y1 *(
            (real)rasterizer_camera->render_title_safe_pixel_bounds.y0 / (real)rasterizer_camera->render_pixel_bounds.y1),
        g_chud_draw_globals.displayed_global_bounds.y1 * ((real)rasterizer_camera->render_title_safe_pixel_bounds.y1 /
            (real)rasterizer_camera->render_pixel_bounds.y1));
    set_real_rectangle2d(&g_chud_draw_globals.displayed_window_bounds,
        g_chud_draw_globals.displayed_global_bounds.x1 *((real)(rasterizer_camera->window_pixel_bounds.x0 + rasterizer_camera->window_final_location.x) /
            (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.displayed_global_bounds.x1 *((real)(rasterizer_camera->window_pixel_bounds.x1 + rasterizer_camera->window_final_location.x) /
            (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.displayed_global_bounds.y1 *((real)(rasterizer_camera->window_pixel_bounds.y0 + rasterizer_camera->window_final_location.y) /
            (real)rasterizer_camera->render_pixel_bounds.y1),
        g_chud_draw_globals.displayed_global_bounds.y1 * ((real)
            (rasterizer_camera->window_pixel_bounds.y1 + rasterizer_camera->window_final_location.y) / (real)rasterizer_camera->render_pixel_bounds.y1));
    chud_draw_scale_bounds(&g_chud_draw_globals.displayed_window_safe_bounds, &g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds, fullscreen_pixel_bounds,
        &g_chud_draw_globals.displayed_global_bounds);
    set_real_rectangle2d(&g_chud_draw_globals.rendered_global_bounds,
        (real)rasterizer_camera->render_pixel_bounds.x0,
        (real)rasterizer_camera->render_pixel_bounds.x1,
        (real)rasterizer_camera->render_pixel_bounds.y0,
        (real)rasterizer_camera->render_pixel_bounds.y1);
    chud_draw_scale_camera_bounds(&g_chud_draw_globals.rendered_global_safe_bounds, fullscreen_title_safe_pixel_bounds, rasterizer_camera,
        &g_chud_draw_globals.rendered_global_bounds);
    set_real_rectangle2d(&g_chud_draw_globals.rendered_window_bounds,
        g_chud_draw_globals.rendered_global_bounds.x1 *((real)(rasterizer_camera->window_pixel_bounds.x0 + rasterizer_camera->window_final_location.x) /
            (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.rendered_global_bounds.x1 *((real)(rasterizer_camera->window_pixel_bounds.x1 + rasterizer_camera->window_final_location.x) /
            (real)rasterizer_camera->render_pixel_bounds.x1),
        g_chud_draw_globals.rendered_global_bounds.y1 *((real)(rasterizer_camera->window_pixel_bounds.y0 + rasterizer_camera->window_final_location.y) /
            (real)rasterizer_camera->render_pixel_bounds.y1),
        g_chud_draw_globals.rendered_global_bounds.y1 * ((real)
            (rasterizer_camera->window_pixel_bounds.y1 + rasterizer_camera->window_final_location.y) / (real)rasterizer_camera->render_pixel_bounds.y1));
    chud_draw_scale_camera_bounds(&g_chud_draw_globals.rendered_window_safe_bounds, &g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds, rasterizer_camera,
        &g_chud_draw_globals.rendered_global_bounds);

    g_chud_draw_globals.virtual_width = (real)g_chud_draw_globals.current_curvature_info->virtual_width;
    g_chud_draw_globals.virtual_height = (real)g_chud_draw_globals.current_curvature_info->virtual_height;
    g_chud_draw_globals.global_alpha = global_hud_alpha;

    // Split-screen camera bounds already include the per-view HUD margin. Only the retail layout
    // clips them again against the HUD tag's fullscreen TV safe area.
    if (g_chud_draw_globals.current_curvature_info->global_safe_frame_fraction.i != 0.0f &&
        g_chud_draw_globals.current_curvature_info->global_safe_frame_fraction.j != 0.0f &&
        (view->player_window_count <= 1 || !port_config_splitscreen_symmetric_hud()))
    {
        real margin_x = (1.0f - g_chud_draw_globals.current_curvature_info->global_safe_frame_fraction.i) * 0.5f;
        real margin_y = (1.0f - g_chud_draw_globals.current_curvature_info->global_safe_frame_fraction.j) * 0.5f;

        real display_width = g_chud_draw_globals.displayed_global_bounds.x1 - g_chud_draw_globals.displayed_global_bounds.x0;
        real display_height = g_chud_draw_globals.displayed_global_bounds.y1 - g_chud_draw_globals.displayed_global_bounds.y0;
        set_real_rectangle2d(&g_chud_draw_globals.displayed_global_safe_bounds,
            display_width * margin_x,
            display_width * (1.0f - margin_x),
            display_height * margin_y,
            display_height * (1.0f - margin_y));
        g_chud_draw_globals.displayed_window_safe_bounds.x0 = g_chud_draw_globals.displayed_window_bounds.x0 >
                g_chud_draw_globals.displayed_global_safe_bounds.x0
            ? g_chud_draw_globals.displayed_window_bounds.x0
            : g_chud_draw_globals.displayed_global_safe_bounds.x0;
        g_chud_draw_globals.displayed_window_safe_bounds.y0 = g_chud_draw_globals.displayed_window_bounds.y0 >
                g_chud_draw_globals.displayed_global_safe_bounds.y0
            ? g_chud_draw_globals.displayed_window_bounds.y0
            : g_chud_draw_globals.displayed_global_safe_bounds.y0;
        g_chud_draw_globals.displayed_window_safe_bounds.x1 = g_chud_draw_globals.displayed_window_bounds.x1 >
                g_chud_draw_globals.displayed_global_safe_bounds.x1
            ? g_chud_draw_globals.displayed_global_safe_bounds.x1
            : g_chud_draw_globals.displayed_window_bounds.x1;
        g_chud_draw_globals.displayed_window_safe_bounds.y1 = g_chud_draw_globals.displayed_window_bounds.y1 >
                g_chud_draw_globals.displayed_global_safe_bounds.y1
            ? g_chud_draw_globals.displayed_global_safe_bounds.y1
            : g_chud_draw_globals.displayed_window_bounds.y1;

        real virtual_width = g_chud_draw_globals.rendered_global_bounds.x1 - g_chud_draw_globals.rendered_global_bounds.x0;
        real virtual_height = g_chud_draw_globals.rendered_global_bounds.y1 - g_chud_draw_globals.rendered_global_bounds.y0;
        set_real_rectangle2d(&g_chud_draw_globals.rendered_global_safe_bounds,
            virtual_width * margin_x,
            virtual_width * (1.0f - margin_x),
            virtual_height * margin_y,
            virtual_height * (1.0f - margin_y));
        g_chud_draw_globals.rendered_window_safe_bounds.x0 = g_chud_draw_globals.rendered_window_bounds.x0 >
                g_chud_draw_globals.rendered_global_safe_bounds.x0
            ? g_chud_draw_globals.rendered_window_bounds.x0
            : g_chud_draw_globals.rendered_global_safe_bounds.x0;
        g_chud_draw_globals.rendered_window_safe_bounds.y0 = g_chud_draw_globals.rendered_window_bounds.y0 >
                g_chud_draw_globals.rendered_global_safe_bounds.y0
            ? g_chud_draw_globals.rendered_window_bounds.y0
            : g_chud_draw_globals.rendered_global_safe_bounds.y0;
        g_chud_draw_globals.rendered_window_safe_bounds.x1 = g_chud_draw_globals.rendered_window_bounds.x1 >
                g_chud_draw_globals.rendered_global_safe_bounds.x1
            ? g_chud_draw_globals.rendered_global_safe_bounds.x1
            : g_chud_draw_globals.rendered_window_bounds.x1;
        g_chud_draw_globals.rendered_window_safe_bounds.y1 = g_chud_draw_globals.rendered_window_bounds.y1 >
                g_chud_draw_globals.rendered_global_safe_bounds.y1
            ? g_chud_draw_globals.rendered_global_safe_bounds.y1
            : g_chud_draw_globals.rendered_window_bounds.y1;

        real pixel_x0 = g_chud_draw_globals.rendered_global_safe_bounds.x0 - (real)rasterizer_camera->window_final_location.x;
        g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x0 =
            (short)((real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x0 > pixel_x0 ? (real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x0 : pixel_x0);
        real pixel_y0 = g_chud_draw_globals.rendered_global_safe_bounds.y0 - (real)rasterizer_camera->window_final_location.y;
        g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y0 =
            (short)((real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y0 > pixel_y0 ? (real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y0 : pixel_y0);
        real pixel_x1 = g_chud_draw_globals.rendered_global_safe_bounds.x1 - (real)rasterizer_camera->window_final_location.x;
        g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x1 =
            (short)((real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x1 > pixel_x1 ? pixel_x1 : (real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.x1);
        real pixel_y1 = g_chud_draw_globals.rendered_global_safe_bounds.y1 - (real)rasterizer_camera->window_final_location.y;
        g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y1 =
            (short)((real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y1 > pixel_y1 ? pixel_y1 : (real)g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds.y1);
    }

#if !defined(_XBOX) || defined(__clang__)
    if (view->player_window_count > 1 && port_config_splitscreen_hud_shapes())
    {
        // The HUD is authored for a 16:9 view, which is left as it is (but for the pixel or two its size may be off). In a wider
        // view, keep to the centred 16:9 part.
        const rectangle2d *window = &rasterizer_camera->window_pixel_bounds;
        const real stretch = (real)(window->x1 - window->x0) * 9.0f / ((real)(window->y1 - window->y0) * 16.0f);
        if (stretch < 0.99f || stretch > 1.01f)
        {
            rectangle2d *bounds = &g_chud_draw_globals.adjusted_camera_window_title_safe_pixel_bounds;
            if (stretch > 1.0f)
            {
                const real center = 0.5f * (real)(bounds->x0 + bounds->x1);
                const real half_width = 0.5f * (real)(bounds->x1 - bounds->x0) / stretch;
                bounds->x0 = (short)(center - half_width);
                bounds->x1 = (short)(center + half_width);
            }

            // The layout is stretched over the bounds: make it as wide (or as high) as they are, so both directions have one scale.
            const real scale_x = (real)(bounds->x1 - bounds->x0) / g_chud_draw_globals.virtual_width;
            const real scale_y = (real)(bounds->y1 - bounds->y0) / g_chud_draw_globals.virtual_height;
            if (scale_x > scale_y)
                g_chud_draw_globals.virtual_width *= scale_x / scale_y;
            else
                g_chud_draw_globals.virtual_height *= scale_y / scale_x;
        }
    }
#endif

    g_chud_draw_globals.global_first_person_theta = drawing_saved_film ? 0.0f : persistent_user_data->first_person_theta;
    c_curved_hud_test curved_hud_test;
    curved_hud_test.set_constants(user_index);
    if (drawing_saved_film)
    {
        g_chud_draw_globals.global_first_person_theta = persistent_user_data->first_person_theta;
        c_curved_hud_test projection;
        curved_hud_test_transform_simple(&projection, 0.0f, 1.0f, &g_chud_projection_top_left);
        curved_hud_test_transform_simple(&projection, 1.0f, 0.0f, &g_chud_projection_bottom_right);
        curved_hud_test_transform_simple(&projection, 0.5f, 1.0f, &g_chud_projection_top_center);
        real width = g_chud_projection_bottom_right.x - g_chud_projection_top_left.x;
        real width_divisor = width < 0.0001f ? 0.0001f : width;
        g_chud_projection_normalized_scale.x = (g_chud_projection_top_center.x - g_chud_projection_top_left.x) / width_divisor;
        real height = g_chud_projection_bottom_right.y - g_chud_projection_top_left.y;
        real height_divisor = height < 0.0001f ? 0.0001f : height;
        g_chud_projection_normalized_scale.y = (g_chud_projection_top_center.y - g_chud_projection_top_left.y) / height_divisor;
        g_chud_draw_globals.saved_film_bar_position.i = g_chud_projection_normalized_scale.x * g_chud_draw_globals.virtual_width;
        g_chud_draw_globals.saved_film_bar_position.j = g_chud_projection_normalized_scale.y * g_chud_draw_globals.virtual_height;
        g_chud_draw_globals.global_first_person_theta = 0.0f;
    }

    if (skin->microtexture_reference.index != -1)
    {
        c_rasterizer_texture_ref texture_ref;
        const bitmap_data *bitmap;
        bitmap_group_get_xenon_hardware_format(skin->microtexture_reference.index, 0, &texture_ref, &bitmap, 0);
        c_rasterizer_texture_ref sampler_texture_ref = texture_ref;
        rasterizer_set_sampler_texture_reference(1, sampler_texture_ref);
        c_rasterizer::set_sampler_address_mode(1, c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap,
            c_rasterizer::_sampler_address_wrap);
        chud_draw_set_sampler_filter_mode(1, c_rasterizer::_sampler_filter_bilinear);
    }
    if (persistent_user_data->lockable_target_available)
    {
        c_chud_point_tracker *point_tracker = &persistent_user_data->lockable_target_tracker;
        point_tracker->m_active = true;
        point_tracker->m_position = persistent_user_data->lockable_target_point;
        chud_point_tracker_prepare_for_draw(point_tracker, 1.0f);
    }
    if (skin->noise_texture_reference.index != -1)
    {
        c_rasterizer_texture_ref texture_ref;
        const bitmap_data *bitmap;
        bitmap_group_get_xenon_hardware_format(skin->noise_texture_reference.index, 0, &texture_ref, &bitmap, 0);
        c_rasterizer_texture_ref vertex_texture_ref = texture_ref;
        c_rasterizer_texture_ref vertex_sampler_texture_ref = vertex_texture_ref;
        chud_draw_set_vertex_texture_select(2, &vertex_texture_ref, &vertex_sampler_texture_ref);
        chud_draw_set_sampler_filter_mode(22, c_rasterizer::_sampler_filter_point);
        c_rasterizer::set_sampler_address_mode(22, c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap,
            c_rasterizer::_sampler_address_wrap);
        chud_draw_set_sampler_filter_mode(22, c_rasterizer::_sampler_filter_point);
    }
    if (setup_cortana_effect)
    {
        chud_cortana_effect_begin_frame(&persistent_user_data->cortana_effect, user_index);
    }
    else
    {
        if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_alpha_blend)
        {
            g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_alpha_blend;
            D3DDevice *device = g_rasterizer_device;
            D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
            D3DDevice_SetRenderState_BlendOp(device, 0);
            D3DDevice_SetRenderState_SrcBlend(device, 6);
            D3DDevice_SetRenderState_DestBlend(device, 7);
        }
        BOOL vertex_shader_value = 0;
        BOOL pixel_shader_value = 0;
        g_rasterizer_device->SetVertexShaderConstantB(7, &vertex_shader_value, 1);
        g_rasterizer_device->SetPixelShaderConstantB(7, &pixel_shader_value, 1);
    }
    if (drawing_saved_film)
        c_rasterizer::set_pixel_shader_constant(33, 4, persistent_user_data->saved_film_data);
    c_rasterizer::begin_high_quality_blend();
    c_rasterizer::set_z_buffer_mode(c_rasterizer::_z_buffer_mode_off);
    D3DDevice_SetRenderState_CullMode(g_rasterizer_device, 0);
    return true;
}

// @address 0x142118
void c_chud_directional_damage::update(long user_index, float dt)
{
    if (user_index != -1)
    {
        long unit_index = player_mapping_globals->output_user_unit_mapping[user_index];
        if (unit_index != -1)
        {
            real_point3d head_position;
            unit_get_head_position(unit_index, &head_position);
            c_chud_equipment_effect_manager *manager = &c_chud_manager::x_persistent_global_data->m_equipment_effect_manager;
            long zone_index = manager->sensor_get_noisemaker_zone(&head_position, true);
            if (zone_index != -1)
                manager->noisemaker_zone_make_fake_directional_damage(user_index, zone_index, this);
        }
    }
    for (long index = 0; index < 4; index++)
    {
        c_chud_directional_damage::s_instance *damage = &m_instances[index];
        long time = game_time_get();
        if (damage->end_time > time)
        {
            const s_observer_result *camera = chud_user_observer_camera(user_index);
            damage->fade_alpha = transition_function_evaluate(damage->fade_function,
                1.0f - (float)(time - damage->creation_time) / (float)(damage->end_time - damage->creation_time));
            real_point3d point;
            point_from_line3d(&camera->position, &damage->direction, -1.0f, &point);
            damage->point_tracker.update(&point, true);
            damage->arrow_alpha = damage->fade_alpha;
            float cosine = (float)cos(15.0 * 0.017453292f);
            float facing = dot_product3d(&damage->direction, &camera->forward);
            float scale;
            if (facing < -cosine)
                scale = 0.0f;
            else
                scale = MIN(facing + 1.0f, 1.0f);
            damage->arrow_alpha = damage->arrow_alpha * scale;
            if (damage->arrow_alpha > 0.0f)
            {
                real_vector3d desired;
                negate_vector3d(&damage->direction, &desired);
                real_vector3d result;
                chud_point_tracker_clamp_target_vector_to_cone(
                    &desired, &camera->forward, chud_player_control_get_facing_angles(user_index), 0.43633232f, &result, &damage->arrow_behind_us_yaw_sign);
                real_vector3d side;
                cross_product3d(&camera->forward, &camera->up, &side);
                real_vector2d local;
                local.j = dot_product3d(&result, &side);
                local.i = dot_product3d(&camera->up, &result);
                damage->arrow_yaw = -(float)atan2(-local.j, local.i);
            }
        }
    }
}

typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_0> t_chud_user_data_allocator_0;
t_chud_user_data_allocator_0 g_user_widget_allocator_0;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_1> t_chud_user_data_allocator_1;
t_chud_user_data_allocator_1 g_user_widget_allocator_1;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_2> t_chud_user_data_allocator_2;
t_chud_user_data_allocator_2 g_user_widget_allocator_2;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_3> t_chud_user_data_allocator_3;
t_chud_user_data_allocator_3 g_user_widget_allocator_3;
t_chud_persistent_global_data_allocator g_chud_persistent_global_data_allocator;

// @address 0x8129d6 g_chud_network_status_override
bool g_chud_network_status_override;
// @address 0x8129d7 g_network_interface_show_network_quality
bool g_network_interface_show_network_quality;
// @address 0x8e6936 chud_cortana_debug
bool chud_cortana_debug;
// @address 0x8e6980 chud_globals
s_chud_globals_definition *chud_globals;
extern "C" {
c_chud_state_allocator g_cortana_globals_allocator;
}


// @address 0x1201ef8 g_cortana_globals
__declspec(thread) s_cortana_globals *g_cortana_globals;
// @address 0x1201f5c x_persistent_global_data
__declspec(thread) c_chud_persistent_global_data *c_chud_manager::x_persistent_global_data;

// @address 0x8e6718 g_rasterizer_use_floating_point_z_buffer
