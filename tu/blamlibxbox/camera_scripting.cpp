// @address 0x781494 ?k_default_horizontal_field_of_view@@3MA
#include "objects/object_name_list.h"
// blamlibxbox/camera_scripting.obj: from the records 0x153458 0x290bf8 0x290d70 0x290ed0 0x290ee0 0x290f80 0x291198 0x291370 0x2913f8 0x291630 0x291770 0x2918d0 0x291948 0x291a38 0x291ab0 0x291b40 0x292930 0x292a18 0x292d28 0x292e38 0x292ee8 0x2930a8 0x2930d8 0x2930e8 0x293278 0x293318 0x293330 0x2b93b0 0x301180 0x301278 0x301330 0x3015a0 0x3016c8 0x3018e0 0x3019f0
#include "math/real_math_constants.h"
#include "interface/chud/cortana_globals_types.h"
// @flags /TP /O2
#include "cutscene/cinematic_new_globals_types.h"
#include "camera/observer_globals_types.h"
#include "render/render_texture_camera_globals.h"
#include "math/matrix_math_types.h"
#include "camera/cinematic_scene_types.h"
#include "tag_files/tag_types.h"
#include "animations/animation_id.h"
#include "units/motor_enums.h"
// @address 0x1634c8 ?scripted_camera_get_first_person_camera_object@@YAJXZ
// @address 0x2a2328 ?__tls_set_g_camera_script_globals_allocator@@YAXPAX@Z
// @address 0x2a2e90 ?calculate_field_of_view@@YAMM@Z
// @address 0x317788 cinematic_scripting_destroy_object
#include <math.h>
#include <string.h>
#include "game/game_time_types.h"
#include "cache/restricted_memory_regions.h"
#include "game/players.h"
#include "game/player_mapping_types.h"
#include "objects/objects.h"
#include "sound/game_sound.h"
#include "camera/camera_scripting.h"
#include "camera/director.h"
#include "camera/first_person_camera.h"
#include "camera/observer.h"
#include "render/render_objects_static_lighting.h"
#include "cutscene/cinematics.h"
#include "game/game_time.h"
#include "motor/action_system.h"
#include "objects/lights.h"
#include "render/camera_fx_settings.h"
#include "hs/hs.h"
#include "hs/hs_library_external.h"
#include "units/unit_scripting.h"
#include "objects/scenery.h"
#include "sound/game_sound_definitions.h"
#include "scenario/scenario_cutscene_flag.h"
#include "camera/cinematic_scene_reference_types.h"
#include "camera/observer_depth_of_field_types.h"
#include "scenario/scenario_cinematic_reference_types.h"
#include "camera/cinematic_types.h"
#include "game/director_perspective_types.h"
#include "cache/cache_file_globals.h"
#include "math/real_math.h"
#include "math/real_math_globals.h"
#include "math/matrix_math.h"

// The object the thread state at TLS 0x8c focuses while it is active in mode
// 4, when that object is live and of type 0, 1 or 12; else -1.
struct real_matrix4x3;

#include "animations/animation_manager.h"
#include "camera/camera_script_globals_types.h"

#include "camera/camera_pan_navigator.h"

#include "objects/object_datum.h"
#include "units/unit_types.h"
#include "memory/data_types.h"

#include "animations/animation_definition_types.h"
#include "animations/animation_search_path_iterator.h"

#include "scenario/scenario_cutscene_camera_point.h"


#include "camera/scripted_camera.h"

#include "scenario/scenario_tag.h"
#include "interface/chud/cortana_effect_definition.h"

#include "game/game_globals.h"
#include "game/game_globals_storage.h"

#include "camera/camera_scripting_globals.h"
#include "camera/director_runtime_symbols.h"
#include "scenario/scenario_runtime_symbols.h"


struct s_extra_camera_frame { long camera_enabled; s_camera_frame frame; };
struct s_object_shot { long frame_count; TAG_POINTER(s_extra_camera_frame) frames; long definition; };
struct s_scene_extra_camera { long name; long type; long shot_count; TAG_POINTER(s_object_shot) shots; long definition; };
typedef char camera_shot_size[(sizeof(s_scene_shot) == 0xa4) ? 1 : -1];
typedef char camera_shot_frames_offset[(offsetof(s_scene_shot, frames) == 0x9c) ? 1 : -1];

#include "cutscene/cinematic_globals_types.h"
#include "camera/cinematic_scene_music_types.h"



#include "camera/observer_command.h"

#include "memory/tls_globals.h"
#include "math/real_constant_pool.h"
#include "objects/object_node_matrices_inline.h"
#include "scenario/scenario.h"
#include "cache/restricted_memory_registration.h"
#include "scenario/scenario_access.h"
#include "animations/animation_definitions.h"
#include "animations/animation_scalar_node_orientations.h"
#include "math/real_math_functions.h"
#include "interface/gui_model_widget_externs.h"
#include "memory/datum_index.h"
#include "tag_files/tag_groups.h"
#include "game/game_time_inline.h"
#include "animations/mixing_board/channels/anim_computation_flags_types.h"
namespace {
#include "multithreading/thread_tls.h"
}

long scripted_camera_get_first_person_camera_object(void)
{
  long result = -1;
  s_scripted_camera_globals *state = g_camera_script_globals;
  if (state->enabled && state->mode == _camera_script_mode_first_person) {
    long object_index = state->relative_object_index;
    if (object_try_and_get_and_verify_type(object_index, _object_mask_unit))
      result = object_index;
  }
  return result;
}


bool c_camera_pan_navigator::set_parameters(float total_time, float ease_in_time, float ease_out_time, float start_velocity_scale, float end_velocity_scale)
{
    bool result = false;
    short total_ticks = (short)game_seconds_to_ticks_round(total_time);
    short acceleration_ticks = (short)game_seconds_to_ticks_round(ease_in_time);
    short deceleration_ticks = (short)game_seconds_to_ticks_round(ease_out_time);
    m_initialized = false;
    if (total_ticks > 0) {
        float divisor = (start_velocity_scale - 1.0f) * (float)acceleration_ticks
            + (end_velocity_scale - 1.0f) * (float)deceleration_ticks + (float)(total_ticks * 2);
        if (divisor > k_real_one_thousandth_storage) {
            m_x = 2.0f / divisor;
            m_a = m_x * start_velocity_scale;
            if (acceleration_ticks > 0)
                m_magic_a = (m_x - m_a) / (2.0f * (float)acceleration_ticks);
            else
                m_magic_a = 0.0f;
            if (deceleration_ticks > 0)
                m_magic_b = m_x * (end_velocity_scale - 1.0f) / (2.0f * (float)deceleration_ticks);
            else
                m_magic_b = 0.0f;
            m_ease_in_ticks = acceleration_ticks;
            m_ease_out_ticks = deceleration_ticks;
            m_total_ticks = total_ticks;
            m_initialized = true;
            result = true;
        }
    }
    return result;
}

// @address 0x1201e8c g_camera_script_globals
__declspec(thread) s_scripted_camera_globals *g_camera_script_globals;

void __tls_set_g_camera_script_globals_allocator(void *new_address)
{
    g_camera_script_globals = (s_scripted_camera_globals *)new_address;
}

#define CAMERA_MAX(a,b) ((a)>(b)?(a):(b))
#define CAMERA_MIN(a,b) ((a)<(b)?(a):(b))
#define CAMERA_PIN(a,b,c) CAMERA_MIN(CAMERA_MAX(a,b),c)
static __forceinline float camera_pan_dot_product3d(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
float c_camera_pan_navigator::evaluate(long current_tick_count)
{
    float result = 1.0f;
    if (m_initialized) {
        real_vector3d linear = { m_a, m_x, m_x };
        real_vector3d quadratic = { m_magic_a, 0.0f, m_magic_b };
        real_vector3d time;
        time.i = (float)CAMERA_PIN(current_tick_count, 0, m_ease_in_ticks);
        time.j = (float)CAMERA_PIN(current_tick_count - m_ease_in_ticks, 0, m_total_ticks - m_ease_out_ticks - m_ease_in_ticks);
        time.k = (float)CAMERA_PIN(current_tick_count - (m_total_ticks - m_ease_out_ticks), 0, m_ease_out_ticks);
        real_vector3d squared = { time.i * time.i, time.j * time.j, time.k * time.k };
        result = camera_pan_dot_product3d(&linear, &time) + camera_pan_dot_product3d(&quadratic, &squared);
    }
    return CAMERA_PIN(result, 0.0f, 1.0f);
}

namespace {
static __forceinline const c_model_animation_graph *camera_scripting_get_animation_graph(long graph_index)
{
    return (const c_model_animation_graph *)tag_get('jmad', graph_index);
}
static __forceinline long camera_scripting_get_game_time()
{
    return game_time_globals->time;
}
static __forceinline void camera_scripting_begin_animation()
{
    g_camera_script_globals->mode = _camera_script_mode_animation;
    g_camera_script_globals->first_update = true;
}
static __forceinline s_scripted_camera_globals::s_scripted_camera_animation *camera_scripting_get_animation_state()
{
    return &g_camera_script_globals->internal_animation;
}
}
// @address 0x2a25f0 ?scripted_camera_set_animation_relative_with_speed_loop_offset@@YAXJJJFM_NM@Z
void scripted_camera_set_animation_relative_with_speed_loop_offset(long animation_graph_index, long animation_name_id, long unit_index,
    short flag_index, float animation_playback_speed, bool animation_loops, float animation_offset)
{
    if (animation_graph_index != -1) {
        const c_model_animation_graph *graph = camera_scripting_get_animation_graph(animation_graph_index);
        c_animation_id animation_id = graph->find_animation(animation_name_id);
        const long &animation_index = animation_id.m_index;
        if (animation_index >= 0) {
            const c_model_animation *animation = graph->get_animation(animation_id);
            if (animation) {
                animation_playback_speed = animation_playback_speed > 0.01f ? animation_playback_speed : 0.01f;
                camera_scripting_begin_animation();
                s_scripted_camera_globals::s_scripted_camera_animation *state = camera_scripting_get_animation_state();
                float duration = ((float)animation->get_frame_count() - 1.0f) / 30.0f;
                duration *= animation_playback_speed;
                state->animation_graph_index = animation_graph_index;
                state->animation_name_id = animation_name_id;
                state->relative_cutscene_flag_index = flag_index;
                state->animation_playback_speed = animation_playback_speed;
                state->start_tick = (long)((float)camera_scripting_get_game_time() - (float)game_seconds_to_ticks_round(duration) * animation_offset);
                state->animation_loops = animation_loops;
                g_camera_script_globals->game_tick_timer = game_seconds_to_ticks_round(duration);
                if (unit_index != -1 && object_try_and_get_and_verify_type(unit_index, _object_mask_unit)
                    && unit_is_playing_custom_animation(unit_index))
                    g_camera_script_globals->relative_object_index = unit_index;
                else
                    g_camera_script_globals->relative_object_index = -1;
            }
        }
    }
}

// @address 0x2a2d28 ?scripted_camera_get_relative_object_space@@YAXJPAUreal_matrix4x3@@@Z
void scripted_camera_get_relative_object_space(long relative_object_index, real_matrix4x3 *out_object_space) {
    if (object_try_and_get_and_verify_type(relative_object_index, (unsigned long)-1)) {
        bool transformed = false;
        if (!transformed)
            *out_object_space = *object_get_node_matrix(relative_object_index, 0);
    } else {
        *out_object_space = k_real_math_identity_matrix_storage;
    }
}


static __forceinline void camera_scripting_activate_pan()
{
    g_camera_script_globals->mode = _camera_script_mode_point_pan;
    g_camera_script_globals->first_update = true;
}
static __forceinline s_scripted_camera_constant_pan *camera_scripting_get_pan()
{
    return &g_camera_script_globals->internal_constant_pan;
}

// @address 0x2a27c8 ?scripted_camera_set@@YAXFFJ@Z
void scripted_camera_set(short camera_point_index, short hs_tick_count, long relative_to_object_index)
{
    scenario *scenario_view = global_scenario;
    if (camera_point_index >= 0 && camera_point_index < scenario_view->cutscene_camera_points.count) {
        scenario_cutscene_camera_point *point = &((scenario_cutscene_camera_point *)scenario_view->cutscene_camera_points.address)[camera_point_index];
        scripted_camera_set_internal((e_scenario_camera_type)point->type, &point->position, &point->orientation,
            hs_ticks_to_seconds(hs_tick_count), camera_point_index, relative_to_object_index);
    }
}


static __forceinline void camera_scripting_begin_scripted()
{
    g_camera_script_globals->scripted_mode = _camera_script_mode_point;
    g_camera_script_globals->first_update = true;
}
static __forceinline s_scripted_camera_control_point *camera_scripting_get_scripted_state()
{
    // match: 0x2a2f98: removing the mode assumption swaps the operands of an add in scripted_camera_update
    __assume((e_camera_script_mode)g_camera_script_globals->scripted_mode == _camera_script_mode_point);
    s_scripted_camera_control_point *result = &g_camera_script_globals->internal_control_point;
    return result;
}
// @address 0x2a2850 ?scripted_camera_set_internal@@YAXW4e_scenario_camera_type@@PBTreal_point3d@@PBTreal_euler_angles3d@@MFJ@Z
void scripted_camera_set_internal(e_scenario_camera_type scenario_camera_type, const real_point3d *point,
    const real_euler_angles3d *orientation, float interpolation_seconds, short camera_point_index, long relative_to_object_index)
{
    camera_scripting_begin_scripted();
    s_scripted_camera_control_point *scripted = camera_scripting_get_scripted_state();
    scripted->camera_type = scenario_camera_type;
    scripted->camera_point_index = camera_point_index;
    g_camera_script_globals->point = *point;
    vectors3d_from_euler_angles3d(&g_camera_script_globals->forward, &g_camera_script_globals->up, orientation);
    g_camera_script_globals->game_tick_timer = game_seconds_to_ticks_round(interpolation_seconds);
    s_scripted_camera_globals *state = g_camera_script_globals;
    if (relative_to_object_index != -1) {
        switch (scripted->camera_type) {
        case _scenario_camera_type_target_relative:
            break;
        case _scenario_camera_type_ignore_target_orientation: {
            real_matrix4x3 matrix;
            scripted_camera_get_relative_object_space(relative_to_object_index, &matrix);
            matrix4x3_transform_vector(&matrix, &state->forward, &state->forward);
            matrix4x3_transform_vector(&matrix, &state->up, &state->up);
            matrix4x3_transform_vector(&matrix, &state->position_offset, &state->position_offset);
            break;
        }
        case _scenario_camera_type_ignore_target_updates: {
            real_matrix4x3 matrix;
            scripted_camera_get_relative_object_space(relative_to_object_index, &matrix);
            matrix4x3_transform_point(&matrix, &state->point, &state->point);
            matrix4x3_transform_vector(&matrix, &state->forward, &state->forward);
            matrix4x3_transform_vector(&matrix, &state->up, &state->up);
            relative_to_object_index = -1;
            break;
        }
        case _scenario_camera_type_dolly: {
            real_matrix4x3 matrix;
            s_scripted_camera_dolly *target = &scripted->dolly;
            scripted_camera_get_relative_object_space(relative_to_object_index, &matrix);
            matrix4x3_transform_vector(&matrix, &state->forward, &state->forward);
            matrix4x3_transform_vector(&matrix, &state->up, &state->up);
            matrix4x3_transform_vector(&matrix, &state->position_offset, &state->position_offset);
            target->start_point = matrix.position;
            cross_product3d(&state->forward, &state->up, &target->movement_vector);
            normalize3d(&target->movement_vector);
            break;
        }
        default:
            // match: 0x2a2850: unreachable hint omits dead branch check
            __assume(0);
            break;
        }
    }
    state->relative_object_index = relative_to_object_index;
    director_update(0.0f);
    observer_update(0.0001f);
}

// @address 0x2a2a88 ?scripted_camera_set_pan@@YAXFF@Z
void scripted_camera_set_pan(short camera_point_index, short hs_tick_count)
{
    if (hs_tick_count > 0) {
        scenario_cutscene_camera_point *point = &((scenario_cutscene_camera_point *)global_scenario->cutscene_camera_points.address)[camera_point_index];
        float duration = hs_ticks_to_seconds(hs_tick_count);
        camera_scripting_activate_pan();
        s_scripted_camera_constant_pan *pan = camera_scripting_get_pan();
        pan->target_point = point->position;
        real_matrix4x3 matrix;
        matrix4x3_rotation_from_angles(&matrix, point->orientation.yaw, point->orientation.pitch, point->orientation.roll);
        real_matrix3x3 rotation;
        rotation.forward = matrix.forward;
        rotation.up = matrix.up;
        rotation.left = matrix.left;
        matrix3x3_rotation_to_quaternion(&rotation, &pan->target_orientation);
        pan->start_time = camera_scripting_get_game_time();
        pan->pan_navigator.set_parameters(duration, 0.0f, 0.0f, 1.0f, 1.0f);
    } else {
        scripted_camera_set(camera_point_index, hs_tick_count, -1);
    }
}

// @address 0x2a2bc8 ?scripted_camera_pan@@YAXFFFFMFM@Z
void scripted_camera_pan(short start_camera_point_index, short end_camera_point_index, short total_hs_ticks, short ease_in_hs_ticks,
    float start_velocity_scale, short ease_out_hs_ticks, float end_velocity_scale)
{
    scripted_camera_set(start_camera_point_index, 0, -1);
    camera_scripting_activate_pan();
    if (camera_scripting_get_pan()->pan_navigator.set_parameters(hs_ticks_to_seconds(total_hs_ticks),
            hs_ticks_to_seconds(ease_in_hs_ticks),
            hs_ticks_to_seconds(ease_out_hs_ticks), start_velocity_scale, end_velocity_scale)) {
        scenario_cutscene_camera_point *location = &((scenario_cutscene_camera_point *)global_scenario->cutscene_camera_points.address)[end_camera_point_index];
        s_scripted_camera_constant_pan *pan = camera_scripting_get_pan();
        camera_scripting_activate_pan();
        pan->target_point = location->position;
        real_matrix4x3 matrix;
        matrix4x3_rotation_from_angles(&matrix, location->orientation.yaw, location->orientation.pitch, location->orientation.roll);
        matrix3x3_rotation_to_quaternion(&matrix.matrix3x3, &pan->target_orientation);
        pan->start_time = camera_scripting_get_game_time();
        return;
    }
    scripted_camera_set_pan(end_camera_point_index, total_hs_ticks);
}

float calculate_field_of_view(float focal_length)
{
  s_game_globals *definition =
      (s_game_globals *)tag_get('matg', global_scenario_game_globals_index);
  s_cinematics_globals_definition *element = definition->cinematics_globals.count() ? (s_cinematics_globals_definition *)definition->cinematics_globals.address : 0;
  return (float)atan(element->cinematics_film_aperture / (focal_length * 2.0f)) * 2.0f;
}


// @address 0x2a4500 ?get_perspective@c_scripted_camera@@UBA?AW4e_director_perspective@@XZ
e_director_perspective c_scripted_camera::get_perspective() const
{
    return scripted_camera_get_first_person_camera_object() == -1 ? _director_perspective_scripted : _director_perspective_first_person;
}

// @address 0x2a4530 ?update@c_scripted_camera@@UAAXJMPAUs_observer_command@@@Z
void c_scripted_camera::update(long user_index, float dt, s_observer_command *result)
{
    scripted_camera_update(0, 0, result);
}

static __forceinline long camera_scripting_first_active_user()
{
    long result = -1;
    for (long user_index = 0; user_index < 4; ++user_index) {
        if (player_mapping_globals->output_user_player_mapping[user_index] != -1) {
            result = user_index;
            break;
        }
    }
    return result;
}

// @address 0x2a4340 ?cinematic_camera_set_easing_in@@YAXMMMMMM@Z
// 0x292ee8 (the March dev build names it cinematic_camera_set_easing_in)
void cinematic_camera_set_easing_in(float easing_in_time, float ending_velocity, float quaternion_w, float quaternion_x, float quaternion_y, float quaternion_z)
{
    s_scripted_camera_globals::s_scripted_camera_cinematic *state = &g_camera_script_globals->internal_cinematic;
    const s_observer_result *camera = (const s_observer_result *)observer_try_and_get_camera(
        camera_scripting_first_active_user());
    if (camera) {
        state->easing_position_initial = camera->position;
        real_matrix4x3 matrix;
        matrix4x3_rotation_from_vectors(&matrix, &camera->forward, &camera->up);
        matrix.position = *global_origin3d;
        matrix3x3_rotation_to_quaternion(&matrix.matrix3x3, &state->easing_look_initial);
    } else {
        state->easing_position_initial = *global_origin3d;
        state->easing_look_initial = *global_identity_quaternion;
    }
    state->field_of_view = quaternion_w;
    state->easing_velocity.i = quaternion_x;
    state->easing_velocity.j = quaternion_y;
    state->easing_velocity.k = quaternion_z;
    state->velocity_final = ending_velocity;
    state->easing_time = (float)game_seconds_to_ticks_round(easing_in_time);
    state->easing_type = _easing_type_in;
}

// @address 0x2a4540 ?cinematic_camera_set_easing_out@@YAXM@Z
void cinematic_camera_set_easing_out(float easing_out_time)
{
    s_scripted_camera_globals::s_scripted_camera_cinematic *state = &g_camera_script_globals->internal_cinematic;
    const s_observer_result *camera = (const s_observer_result *)observer_try_and_get_camera(
        camera_scripting_first_active_user());
    if (camera) {
        real_matrix4x3 matrix;
        matrix4x3_rotation_from_vectors(&matrix, &camera->forward, &camera->up);
        matrix.position = *global_origin3d;
        matrix3x3_rotation_to_quaternion(&matrix.matrix3x3, &state->easing_look_final);
        state->easing_position_final = camera->position;
    } else {
        state->easing_look_final = *global_identity_quaternion;
        state->easing_position_final = *global_origin3d;
    }
    state->easing_time = (float)game_seconds_to_ticks_round(easing_out_time);
    state->easing_type = _easing_type_out;
    g_camera_script_globals->internal_cinematic.last_frame = 0;
    g_camera_script_globals->field_of_view_time_elapsed = 0.0f;
}

// @address 0x2a46d0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_camera_script_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_camera_script_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits) {
    // match: 0x2a46d0: value range assumption guides branch lowering
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_register_member(k_game_state_shared_region, name, type, size, alignment_bits,
        __tls_set_g_camera_script_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// 0x293318
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_camera_script_globals_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x293330
template <>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_camera_script_globals_allocator>::deallocate(void *memory)
{
    long value = m_member_index;
    g_camera_script_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

namespace {

}

// @address 0x2a2338 ?transform_into_flag_space@@YAXPAUreal_matrix4x3@@J@Z
void transform_into_flag_space(struct real_matrix4x3 * matrix, long cutscene_flag_index) {
    if (cutscene_flag_index != -1) {
        scenario_cutscene_flag *flag = (scenario_cutscene_flag *)tag_block_get_element_with_size(
            &global_scenario_get()->cutscene_flags, cutscene_flag_index, sizeof(scenario_cutscene_flag));
        real_vector3d forward;
        real_vector3d up;
        real_matrix4x3 flag_matrix;
        vector3d_from_euler_angles2d(&forward, &flag->facing);
        generate_up_vector3d(&forward, &up);
        matrix4x3_from_point_and_vectors(&flag_matrix, &flag->position, &forward, &up);
        matrix4x3_multiply(&flag_matrix, matrix, matrix);
    }
}


// @address 0x2cecf0 cinematic_lights_initialize_for_shot
extern "C" void cinematic_lights_initialize_for_shot(long shot_index)
{
    real_matrix4x3 block;
    cinematic_lights_destroy();
    long handle = cinematic_new_globals->scene_tag_index;
    if (handle != -1) {
        s_cinematic_scene *list = (s_cinematic_scene *)tag_get('cisc', handle);
        if (list != 0 && shot_index >= 0 && shot_index < list->shots.count) {
            s_scene_shot *item = &((s_scene_shot *)((s_cinematic_scene *)tag_get('cisc', handle))->shots.address)[shot_index];
            render_exposure_set_environment_darken(item->environment_darken * 8.0f);
            memcpy(&block, &k_real_math_identity_matrix_storage, sizeof(block));
            if (item->frames_count > 0)
                scripted_camera_get_deterministic_cinematic_camera_matrix(item->frames, &block);
            long index = 0;
            if (item->lighting_count > 0) {
                long offset = 0;
                do {
                    s_scene_shot_lighting *element = (s_scene_shot_lighting *)((char *)item->lighting + offset);
                    long key = element->lighting.index;
                    if (key != -1) {
                        long target = cinematic_object_try_and_get_by_index(element->shot_object_index);
                        if (target != -1)
                            cinematic_light_object_internal(target, element->marker_id, key, &block);
                    }
                    ++index;
                    offset += sizeof(s_scene_shot_lighting);
                } while (index < item->lighting_count);
            }
        }
    }
}

// @address 0x317028 scripted_camera_get_scene
s_cinematic_scene *scripted_camera_get_scene(long cinematic_index, long scene_index) {
    s_cinematic_scene *result = 0;
    s_cinematic *cinematic = 0;
    long scene_tag_index = -1;

    if (cinematic_index >= 0) {
        scenario *scen = global_scenario_get();
        if (cinematic_index < scen->cinematics.count) {
            s_scenario_cinematic_reference *cinematic_reference =
                (s_scenario_cinematic_reference *)tag_block_get_element_with_size(&scen->cinematics, cinematic_index, sizeof(s_scenario_cinematic_reference));
            if (cinematic_reference->cinematic.index != -1)
                cinematic = (s_cinematic *)tag_get('cine', cinematic_reference->cinematic.index);
        }
    }

    if (cinematic) {
        if (scene_index >= 0 && scene_index < cinematic->scenes.count) {
            s_cinematic_scene_reference *scene_reference =
                (s_cinematic_scene_reference *)tag_block_get_element_with_size(&cinematic->scenes, scene_index, sizeof(s_cinematic_scene_reference));
            scene_tag_index = scene_reference->scene_reference.index;
        }
    } else if (cinematic_index != -1 && (cinematic_index < 0 || cinematic_index > 1000)
        && tag_get_group_tag(cinematic_index) == 'crte') {
        s_cortana_effect_definition *transition = (s_cortana_effect_definition *)tag_get('crte', cinematic_index);
        scene_tag_index = transition->cinematic_scene.index;
    }

    if (scene_tag_index != -1)
        result = (s_cinematic_scene *)tag_get('cisc', scene_tag_index);
    return result;
}

// @address 0x317120 cinematic_scripting_object_coop_flags_valid
bool cinematic_scripting_object_coop_flags_valid(long cinematic_index, long scene_index, long object_index) {
    bool result = false;
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (scene && object_index >= 0 && object_index < scene->objects.count) {
        s_scene_object *object =
            (s_scene_object *)tag_block_get_element_with_size(&scene->objects, object_index, sizeof(s_scene_object));
        if (object) {
            long player_count = 0;
            if (game_globals->options.game_mode == _game_mode_campaign) {
                player_count = players_get_active_and_in_game_count(true);
            }
            result = ((1 << (player_count - 1)) & object->override_creation_flags) == 0;
        }
    }
    return result;
}

namespace {
static __forceinline bool camera_scripting_structure_active(long index) {
    if (index == -1 || (unsigned long)index > 1000) return true;
    return index < 32 && ((1UL << index) & g_active_cinematic_zone_mask) != 0;
}
static __forceinline long camera_scripting_object_index(short index) {
    if (index < 0 || index >= 2048) return -1;
    return ((long *)g_object_name_list)[index];
}
}
void scripted_camera_set_animation_relative_with_speed_loop_offset(long bsp_index, long camera_index, long object_index, short name_index)
{
    s_cinematic_scene *track = scripted_camera_get_scene(bsp_index, camera_index);
    if (track && camera_scripting_structure_active(bsp_index) && object_index >= 0 && object_index < track->objects.count) {
        s_scene_object *object = (s_scene_object *)tag_block_get_element_with_size(
            &track->objects, object_index, sizeof(s_scene_object));
        if (object) {
            if ((long)object->flags & FLAG(_scene_object_flags_effect_object)) {
                if (name_index != -1 && camera_scripting_object_index(name_index) == -1)
                    ::object_new_by_name(name_index, 0, 0);
            } else {
                hs_object_create_anew(name_index);
            }
            long index = camera_scripting_object_index(name_index);
            if (index != -1) {
                ::object_set_hidden(index, false);
                ::object_set_always_active(index, 1);
            }
        }
    }
}

// @address 0x2a3d88 ?scripted_camera_get_deterministic_cluster_reference@@YA?AUs_cluster_reference@@XZ
s_cluster_reference scripted_camera_get_deterministic_cluster_reference(void)
{
    s_cluster_reference result;
    result.value() = -1;
    s_scripted_camera_globals *state = g_camera_script_globals;
    int mode = (short)state->mode - 1;
    real_matrix4x3 matrix;
    real_point3d position;
    real_vector3d forward;
    float time;
    switch (mode) {
    case 0:
        result = scenario_cluster_reference_from_point(&state->point);
        break;
    case 1:
        result = scenario_cluster_reference_from_point(&state->internal_constant_pan.target_point);
        break;
    case 2:
        if (scripted_camera_get_deterministic_animated_camera_matrix(&matrix, &time))
            result = scenario_cluster_reference_from_point(&matrix.position);
        break;
    case 3: {
        long object_index = scripted_camera_get_first_person_camera_object();
        if (object_index != -1) {
            first_person_camera_deterministic(object_index, &position, &forward);
            result = scenario_cluster_reference_from_point(&position);
        }
        break;
    }
    case 4:
        if (state->internal_cinematic.cinematic_scene_tag_index != -1) {
            scripted_camera_get_deterministic_cinematic_camera_matrix(0, &matrix);
            result = scenario_cluster_reference_from_point(&matrix.position);
        }
        break;
    }
    return result;
}


// @address 0x2a3e70 ?scripted_camera_get_deterministic_animated_camera_matrix@@YA_NPAUreal_matrix4x3@@PAM@Z
bool scripted_camera_get_deterministic_animated_camera_matrix(real_matrix4x3 *out_matrix, float *time)
{
    bool result = false;
    s_scripted_camera_globals::s_scripted_camera_animation *animation_state = camera_scripting_get_animation_state();
    const c_model_animation_graph *graph = camera_scripting_get_animation_graph(animation_state->animation_graph_index);
    if (graph) {
        c_animation_id animation_id = graph->find_animation(animation_state->animation_name_id);
        const long &animation_index = animation_id.m_index;
        if (animation_index >= 0) {
            const c_model_animation *animation = graph->get_animation(animation_id);
            long object_index = g_camera_script_globals->relative_object_index;
            float animation_time;
            if (object_index != -1 && object_try_and_get_and_verify_type(object_index, _object_mask_unit) &&
                action_executing(object_index, _action_custom_animation)) {
                object_datum *object = ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
                const c_animation_manager *animation_manager = (const c_animation_manager *)((char *)object + object->animation.offset);
                animation_time = animation_manager->get_authored_state_time();
            } else {
                animation_time = (float)(camera_scripting_get_game_time() - animation_state->start_tick) * game_time_globals->tick_length *
                    animation_state->animation_playback_speed;
            }
            float last_frame = (float)(animation->get_frame_count() - 1);
            if (animation_state->animation_loops)
                animation_time = (float)fmod(animation_time, last_frame * (1.0f / 30.0f));
            animation_time = CAMERA_PIN(animation_time, 0.0f, animation_time);
            *time = animation_time;
            real_matrix4x3 root_matrix;
            float frame = animation_time * 30.0f;
            last_frame -= 1.0f;
            if (frame >= 1.0f && frame <= last_frame) {
                animation_graph_get_animation_root_matrix(animation_state->animation_graph_index, animation_id,
                    animation_time, NULL, &root_matrix);
            } else {
                real_orientation orientation;
                {
                    real_orientation last_orientation;
                    real_orientation first_orientation;
                    internal_compute_node_orientations_new(animation_state->animation_graph_index, animation_id, 1, last_frame * (1.0f / 30.0f) * 30.0f,
                        1.0f, NULL, &last_orientation, FLAG(_anim_compute_subframe_accurate), false, 0.0f, 0.0f);
                    internal_compute_node_orientations_new(
                        animation_state->animation_graph_index, animation_id, 1, 1.0f, 1.0f, NULL, &first_orientation, FLAG(_anim_compute_subframe_accurate), false, 0.0f, 0.0f);
                    float t;
                    if (frame < 1.0f) {
                        t = frame * 0.5f;
                        t += 0.5f;
                    } else {
                        t = (frame - last_frame) * 0.5f;
                    }
                    t = CAMERA_PIN(t, 0.0f, 1.0f);
                    orientations_interpolate(&last_orientation, &first_orientation, t, &orientation);
                }
                matrix4x3_from_point_and_quaternion(&root_matrix, &orientation.translation, &orientation.rotation);
            }
            if (!valid_world_real_point3d(&root_matrix.position))
                root_matrix.position = *global_origin3d;
            const long &flag_index = animation_state->relative_cutscene_flag_index;
            transform_into_flag_space(&root_matrix, flag_index);
            memcpy(out_matrix, &root_matrix, sizeof(*out_matrix));
            result = true;
        }
    }
    return result;
}

// @address 0x2a4180 ?scripted_camera_get_deterministic_cinematic_camera_matrix@@YAXPBUs_camera_frame@@PAUreal_matrix4x3@@@Z
void scripted_camera_get_deterministic_cinematic_camera_matrix(const s_camera_frame *frame, real_matrix4x3 *out_matrix)
{
    if (g_camera_script_globals->mode == _camera_script_mode_cinematic) {
        s_scripted_camera_globals::s_scripted_camera_cinematic *state = &g_camera_script_globals->internal_cinematic;
        if (!frame) {
            s_cinematic_scene *definition = (s_cinematic_scene *)tag_get('cisc', state->cinematic_scene_tag_index);
            s_scene_shot *shot = &((s_scene_shot *)definition->shots.address)[CAMERA_PIN(state->shot_index, 0, definition->shots.count - 1)];
            frame = &shot->frames[CAMERA_PIN(state->frame_index, 0, shot->frames_count - 1)];
        }
        matrix4x3_from_point_and_vectors(out_matrix, &frame->camera_position, &frame->camera_forward, &frame->camera_up);
        ::transform_into_flag_space(out_matrix, state->relative_cutscene_flag_index);
    }
}
inline float observer_suggested_field_of_view() { return k_default_horizontal_field_of_view; }
// @address 0x2a4290 ?scripted_camera_get_field_of_view@@YAMXZ
float scripted_camera_get_field_of_view(void)
{
    float field_of_view = observer_suggested_field_of_view();
    bool in_progress = false;
    if (cinematic_globals)
        in_progress = cinematic_globals->cinematic_in_progress;
    if (in_progress && g_camera_script_globals->field_of_view_end != 0.0f) {
        if (g_camera_script_globals->field_of_view_time_elapsed >= g_camera_script_globals->field_of_view_time_total) {
            field_of_view = g_camera_script_globals->field_of_view_end;
        } else {
            float t = g_camera_script_globals->field_of_view_time_elapsed / g_camera_script_globals->field_of_view_time_total;
            t = CAMERA_PIN(t, 0.0f, 1.0f);
            field_of_view = interpolate_linear(g_camera_script_globals->field_of_view_start, g_camera_script_globals->field_of_view_end, t);
        }
    }
    return field_of_view;
}

const float k_camera_scripting_degrees_to_radians = 0.017453292f;
static __forceinline bool camera_scripting_valid_field_of_view(float field_of_view)
{
    long bits[1];
    *(float *)bits = field_of_view;
    return (bits[0] & 0x7f800000) != 0x7f800000
        && !(field_of_view < k_observer_field_of_view_minimum) && field_of_view <= k_observer_field_of_view_maximum;
}
// @address 0x2a2da0 ?scripted_camera_set_field_of_view@@YAXMF@Z
void scripted_camera_set_field_of_view(float fov, short hs_tick_count)
{
    float suggested = observer_suggested_field_of_view();
    if (g_camera_script_globals->field_of_view_start == 0.0f)
        g_camera_script_globals->field_of_view_start = suggested;
    g_camera_script_globals->field_of_view_start = scripted_camera_get_field_of_view();
    g_camera_script_globals->field_of_view_time_elapsed = 0.0f;
    g_camera_script_globals->field_of_view_time_total = hs_ticks_to_seconds(hs_tick_count);
    g_camera_script_globals->field_of_view_end = fov * k_camera_scripting_degrees_to_radians;
    if (!camera_scripting_valid_field_of_view(g_camera_script_globals->field_of_view_end))
        memset(&g_camera_script_globals->field_of_view_time_elapsed, 0, 4 * sizeof(float));
}

// @address 0x2a2f08 ?cinematic_camera_update_texture_camera@@YAXPAUs_camera_frame@@@Z
void cinematic_camera_update_texture_camera(s_camera_frame *frame)
{
    real_matrix4x3 matrix;
    matrix4x3_from_point_and_vectors(&matrix, &frame->camera_position, &frame->camera_forward, &frame->camera_up);
    // match: 0x2a2f08: pointer __restrict qualifier prevents alias reload
    s_scripted_camera_globals::s_scripted_camera_cinematic *__restrict flag_space = &g_camera_script_globals->internal_cinematic;
    ::transform_into_flag_space(&matrix, flag_space->relative_cutscene_flag_index);
    render_texture_camera_set_position_and_direction(
        true, &matrix.position, &matrix.forward, &matrix.up, calculate_field_of_view(frame->focal_length) * 57.29578f);
}


// @address 0x2a23d8 ?scripted_camera_game_tick@@YAXXZ
void scripted_camera_game_tick(void)
{
    g_camera_script_globals->game_tick_timer = g_camera_script_globals->game_tick_timer - 1 >= 0 ? g_camera_script_globals->game_tick_timer - 1 : 0;
    g_camera_script_globals->field_of_view_time_elapsed += game_ticks_to_seconds(1.0f);
    if (g_camera_script_globals->mode == _camera_script_mode_cinematic) {
        ++g_camera_script_globals->internal_cinematic.total_cinematic_ticks;
        if (g_camera_script_globals->internal_cinematic.easing_type.get() != _easing_type_out) {
            long frame = (long)(game_ticks_to_seconds((float)g_camera_script_globals->internal_cinematic.total_cinematic_ticks) * 30.0f);
            s_scripted_camera_globals::s_scripted_camera_cinematic *track = &g_camera_script_globals->internal_cinematic;
            if (track->cinematic_scene_tag_index != -1) {
                s_cinematic_scene *definition = (s_cinematic_scene *)tag_get('cisc', track->cinematic_scene_tag_index);
                s_scene_shot *shot = &((s_scene_shot *)definition->shots.address)[track->shot_index];
                if (track->frame_index >= shot->frames_count && definition->shots.count > track->shot_index + 1)
                    track->frame_index = shot->frames_count - 1;
                if ((g_cortana_globals->cortana_effect_index != -1 || track->render_main_camera_to_texture_camera) && shot->frames_count > 0
                    && track->frame_index >= 0 && track->frame_index < shot->frames_count) {
                    if (track->frame_index >= 0 && track->frame_index < shot->frames_count)
                        cinematic_camera_update_texture_camera(&shot->frames[track->frame_index]);
                }
                track->frame_index += frame - track->last_frame;
                track->last_frame = frame;
            }
            if (track->easing_type.get() == _easing_type_in && (float)track->last_frame > track->easing_time)
                track->easing_type = _easing_type_off;
        } else {
            g_camera_script_globals->internal_cinematic.last_frame =
                (long)(game_ticks_to_seconds((float)g_camera_script_globals->internal_cinematic.total_cinematic_ticks) * 30.0f);
            if ((float)g_camera_script_globals->internal_cinematic.last_frame > g_camera_script_globals->internal_cinematic.easing_time)
                g_camera_script_globals->internal_cinematic.easing_type = _easing_type_off;
        }
    }
}

// @address 0x317448 cinematic_scripting_start_animation
extern "C" void cinematic_scripting_start_animation(long cinematic_index, long scene_index, long scene_object_index,
    long object_index, long animation_string)
{
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (scene && scene_object_index >= 0 && scene_object_index < scene->objects.count) {
        s_scene_object *entry = (s_scene_object *)tag_block_get_element_with_size(
            &scene->objects, scene_object_index, sizeof(s_scene_object));
        if (entry && object_index != -1) {
            const object_datum *object =
                ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
            long type_mask = 1 << object->type;
            if (((type_mask & _object_mask_scenery) != 0 || (type_mask & _object_mask_effect_scenery) != 0) && ((long)entry->flags & FLAG(_scene_object_flags_effect_object)) == 0) {
                long relative_object_index = cinematic_object_get(scene->anchor);
                scenery_animation_start_private(object_index,
                    entry->animation_graph.index,
                    animation_string, 0, relative_object_index, true, false);
            } else if ((type_mask & _object_mask_unit) != 0 && ((long)entry->flags & FLAG(_scene_object_flags_effect_object)) == 0) {
                long relative_object_index = cinematic_object_get(scene->anchor);
                unit_start_user_animation_relative(object_index,
                    entry->animation_graph.index,
                    animation_string, false, relative_object_index);
                unit_scripting_limit_lipsync_to_mouth_only(object_index, true);
            }
        }
    }
}
static __forceinline long camera_scripting_object_animation_disabled(const s_scene_object *entry)
{
    long flags = (long)entry->flags;
    if ((flags & FLAG(_scene_object_flags_effect_object)) != 0)
        return flags & FLAG(_scene_object_flags_effect_object);
    return 0;
}

// @address 0x317570 cinematic_scripting_create_and_animate_object
extern "C" void cinematic_scripting_create_and_animate_object(long cinematic_index, long scene_index, long scene_object_index,
    short name_index, long object_index, long animation_string, bool custom_script_result)
{
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (!scene)
        return;
    if (!camera_scripting_structure_active(cinematic_index)
        || scene_object_index < 0
        || scene_object_index >= scene->objects.count)
        return;
    s_scene_object *entry = (s_scene_object *)tag_block_get_element_with_size(
        &scene->objects, scene_object_index, sizeof(s_scene_object));
    if (!entry)
        return;
    if (!cinematic_scripting_object_coop_flags_valid(cinematic_index, scene_index, scene_object_index))
        return;
    if (!custom_script_result)
        return;
    long entry_flags = (long)entry->flags;
    if ((entry_flags & FLAG(_scene_object_flags_comes_from_game)) == 0) {
        if ((entry_flags & FLAG(_scene_object_flags_not_created_dynamically)) != 0) {
            scripted_camera_set_animation_relative_with_speed_loop_offset(cinematic_index, scene_index, scene_object_index, name_index);
            long object_name_index = camera_scripting_object_index(name_index);
            object_index = object_name_index;
        }
        else {
            cinematic_scripting_create_cinematic_object(cinematic_index, scene_index, scene_object_index);
            long entry_object_index = cinematic_object_get((const char *)entry);
            object_index = entry_object_index;
        }
    }
    if (object_index != -1) {
        if (((long)entry->flags & FLAG(_scene_object_flags_no_lightmap_shadow)) != 0) {
            object_datum *object = ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
            object->flags |= FLAG(_object_shadowless_bit);
            object_update_visibility_culling(object_index);
        }
        bool invalidate;
        if (scene->lighting_reset == _scene_reset_object_lighting_reset || (scene->lighting_reset == _scene_reset_object_lighting_default && scene->objects.count < 100))
            invalidate = true;
        else
            invalidate = false;
        if (invalidate)
            render_object_invalidate_render_state(object_index);
    }
    if (!camera_scripting_object_animation_disabled(entry))
        cinematic_scripting_start_animation(cinematic_index, scene_index, scene_object_index, object_index, animation_string);
}
// @address 0x317788 cinematic_scripting_destroy_object
extern "C" void cinematic_scripting_destroy_object(long cinematic_index, long scene_index, long scene_object_index, long object_index)
{
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (scene && scene_object_index >= 0 && scene_object_index < scene->objects.count) {
        s_scene_object *entry = (s_scene_object *)tag_block_get_element_with_size(
            &scene->objects, scene_object_index, sizeof(s_scene_object));
        if (entry && object_index != -1) {
            long entry_flags = (long)entry->flags;
            object_datum *object = ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
            if ((entry_flags & FLAG(_scene_object_flags_not_created_dynamically)) == 0 && (entry_flags & FLAG(_scene_object_flags_comes_from_game)) == 0) {
                ::object_set_hidden(object_index, true);
                object_set_always_active(object_index, false);
                ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum->flags &= ~FLAG(_object_cinematic_visibility_bit);
            }
            long type_bits = 1 << object->type;
            if ((type_bits & _object_mask_unit) != 0 && (type_bits & _object_mask_scenery) == 0 && (type_bits & _object_mask_effect_scenery) == 0) {
                action_submit(object_index, _action_stop_custom_animation);
                unit_scripting_limit_lipsync_to_mouth_only(object_index, false);
            }
        }
    }
}

// @address 0x317898 cinematic_scripting_start_music
extern "C" void cinematic_scripting_start_music(long cinematic_index, long scene_index, long shot_index, long music_index)
{
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (scene && shot_index >= 0 && shot_index < scene->shots.count) {
        s_scene_shot *shot = (s_scene_shot *)tag_block_get_element_with_size(&scene->shots, shot_index, sizeof(s_scene_shot));
        if (shot && music_index >= 0 && music_index < shot->music.count) {
            s_scene_shot_music *sound = (s_scene_shot_music *)tag_block_get_element_with_size(
                &shot->music, music_index, sizeof(s_scene_shot_music));
            if (sound->music.group_tag == 'snd!') {
                scripted_sound_new_internal(sound->music.index, -1, 1.0f, k_scripted_sound_default_gain, k_scripted_sound_default_gain, -1, 0);
                return;
            }
            if (sound->music.group_tag == 'lsnd')
                scripted_looping_sound_start_with_effect(sound->music.index, -1, 1.0f, 0);
        }
    }
}

static __forceinline void camera_scripting_update_points_interpolate(const real_point3d *a, const real_point3d *b, float t, real_point3d *result)
{
    float inverse = 1.0f - t;
    float product = b->x * t;
    result->x = a->x * inverse + product;
    product = a->y * inverse;
    result->y = b->y * t + product;
    product = a->z * inverse;
    result->z = b->z * t + product;
}
inline void camera_scripting_update_matrix_to_vectors(const real_matrix4x3 *matrix,
    real_point3d *point, real_vector3d *forward, real_vector3d *up)
{
    *forward = matrix->forward;
    *up = matrix->up;
    *point = matrix->position;
}
inline void camera_scripting_update_matrix_to_quaternion(const real_matrix4x3 *matrix, real_quaternion *orientation)
{
    matrix3x3_rotation_to_quaternion(&matrix->matrix3x3, orientation);
}
inline void camera_scripting_update_quaternions_interpolate(const real_quaternion *a,
    const real_quaternion *b, float t, real_quaternion *result)
{
    quaternions_slerp_interpolate(a, b, t, result);
    quaternion_normalize(result);
}
static __forceinline float camera_scripting_update_ticks_real(float seconds)
{
    return seconds * (float)game_time_globals->tick_rate;
}
inline real_vector3d *camera_scripting_update_subtract_vectors(const real_point3d *a, const real_point3d *b,
    real_vector3d *result)
{
    result->i = a->x - b->x;
    result->j = a->y - b->y;
    result->k = a->z - b->z;
    return result;
}
static __forceinline real_vector3d *camera_scripting_update_scale_vector(const real_vector3d *vector,
    float scale, real_vector3d *result)
{
    result->i = vector->i * scale;
    result->j = vector->j * scale;
    result->k = vector->k * scale;
    return result;
}
static __forceinline float camera_scripting_update_dot_product(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline float camera_scripting_update_dot_product(const real_point3d *a, const real_vector3d *b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline real_plane3d *camera_scripting_update_plane_from_point_and_normal(real_plane3d *plane,
    const real_point3d *point, const real_vector3d *normal)
{
    plane->normal = *normal;
    plane->distance = camera_scripting_update_dot_product(point, &plane->normal);
    return plane;
}
static __forceinline real_point3d *camera_scripting_update_point_from_line(const real_point3d *point,
    const real_vector3d *vector, float t, real_point3d *result)
{
    float product = vector->i * t;
    result->x = point->x + product;
    product = vector->j * t;
    result->y = point->y + product;
    product = vector->k * t;
    result->z = point->z + product;
    return result;
}
inline real_matrix3x3 *camera_scripting_update_matrix_from_vectors(real_matrix3x3 *matrix,
    const real_vector3d *forward, const real_vector3d *up)
{
    matrix->forward = *forward;
    cross_product3d(up, forward, &matrix->left);
    matrix->up = *up;
    return matrix;
}

static __forceinline float camera_scripting_update_arctangent(float y, float x)
{
    return (float)atan2(y, x);
}
static __forceinline float camera_scripting_update_get_speed()
{
    return game_time_globals->speed;
}
static __forceinline long camera_scripting_update_get_time()
{
    return game_time_globals->time;
}
static __forceinline float camera_scripting_update_sine(float angle)
{
    return (float)sin(angle);
}
static __forceinline float camera_scripting_update_cosine(float angle)
{
    return (float)cos(angle);
}

// @address 0x2a2f98 ?scripted_camera_update@@YAXPAXPBUs_camera_control@@PAUs_observer_command@@@Z
void scripted_camera_update(void *, const s_camera_control *, s_observer_command *command_arg)
{
    s_observer_command *command = command_arg;
    bool valid = true;
    float speed = camera_scripting_update_get_speed();
    command->flags = 0;
    command->horizontal_field_of_view = scripted_camera_get_field_of_view();
    command->flags |= FLAG(_observer_command_force_time_bit);
    if (game_time_get_paused())
        command->flags |= FLAG(_observer_command_freeze_camera_bit);
    else
        command->flags &= ~FLAG(_observer_command_freeze_camera_bit);
    s_scripted_camera_globals *state = g_camera_script_globals;
    switch ((short)state->mode) {
    case _camera_script_mode_point: {
        s_scripted_camera_control_point *scripted = camera_scripting_get_scripted_state();
        long object_index = state->relative_object_index;
        if (object_index != -1) {
            object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, ~0u);
            if (object) {
                scripted_camera_get_relative_object_space(object_index, &command->focus_space);
                switch ((e_scenario_camera_type)scripted->camera_type) {
                case _scenario_camera_type_ignore_target_orientation:
                    command->focus_space.forward = *global_forward3d;
                    command->focus_space.up = *global_up3d;
                    command->focus_space.left = *global_left3d;
                default:
                    command->flags |= FLAG(_observer_command_relative_bit);
                    break;
                case _scenario_camera_type_dolly: {
                    s_scripted_camera_dolly *target = &scripted->dolly;
                    float scale;
                    real_plane3d plane;
                    command->focus_space.forward = *global_forward3d;
                    command->focus_space.up = *global_up3d;
                    command->focus_space.left = *global_left3d;
                    camera_scripting_update_plane_from_point_and_normal(&plane, &command->focus_space.position, &target->movement_vector);
                    scale = vector_intersect_plane3d(&target->start_point, &target->movement_vector, &plane);
                    camera_scripting_update_point_from_line(&target->start_point, &target->movement_vector, scale, &command->focus_space.position);
                    command->flags |= FLAG(_observer_command_relative_bit);
                    break;
                }
                }
            } else {
                valid = false;
            }
        }
        if (valid) {
            float duration = game_ticks_to_seconds((float)state->game_tick_timer);
            command->timer = speed != 0.0f ? duration / speed : 0.0f;
            command->forward = state->forward;
            command->up = state->up;
            if (state->relative_object_index != -1) {
                float angle = camera_scripting_update_arctangent(command->forward.j, command->forward.i);
                float projected = camera_scripting_update_dot_product(&g_camera_script_globals->point, &command->forward);
                if (projected > 0.0f)
                    projected = 0.0f;
                command->focus_position = *global_origin3d;
                float x = -(command->forward.i * projected);
                command->focus_distance = -projected;
                float y = -(command->forward.j * projected);
                float z = -(command->forward.k * projected);
                float cosine = camera_scripting_update_cosine(angle);
                command->focus_offset.x = camera_scripting_update_sine(angle) * y + cosine * x;
                float sine = camera_scripting_update_sine(angle);
                cosine = camera_scripting_update_cosine(angle);
                command->focus_offset.z = z;
                command->focus_offset.y = sine * x - cosine * y;
                state = g_camera_script_globals;
                command->relative_space_identifier = state->relative_object_index;
            } else {
                command->relative_space_identifier = -1;
            }
            command->focus_position = state->point;
            command->flags |= FLAG(_observer_command_valid_bit);
        }
        break;
    }
    case _camera_script_mode_point_pan: {
        s_scripted_camera_constant_pan *pan = &state->internal_constant_pan;
        float scale = pan->pan_navigator.evaluate(camera_scripting_update_get_time() - pan->start_time);
        command->timer = 0.0f;
        scale = CAMERA_PIN(scale, 0.0f, 1.0f);
        real_quaternion orientation;
        {
            real_matrix3x3 rotation;
            camera_scripting_update_matrix_from_vectors(&rotation, &state->forward, &state->up);
            matrix3x3_rotation_to_quaternion(&rotation, &orientation);
        }
        quaternions_slerp_interpolate(&orientation, &pan->target_orientation, scale, &orientation);
        quaternion_normalize(&orientation);
        real_matrix4x3 matrix;
        matrix4x3_from_point_and_quaternion(&matrix, global_origin3d, &orientation);
        command->forward = matrix.forward;
        command->up = matrix.up;
        camera_scripting_update_points_interpolate(&g_camera_script_globals->point, &pan->target_point,
            CAMERA_PIN(scale, 0.0f, 1.0f), &command->focus_position);
        command->flags |= FLAG(_observer_command_valid_bit);
        break;
    }
    case _camera_script_mode_animation: {
        float animation_time = 0.0f;
        real_matrix4x3 matrix;
        if (scripted_camera_get_deterministic_animated_camera_matrix(&matrix, &animation_time)) {
            command->focus_distance = 0.0f;
            command->timer = 0.0f;
            command->forward = matrix.forward;
            command->up = matrix.up;
            command->focus_position = matrix.position;
            command->flags |= (FLAG(_observer_command_valid_bit) | FLAG(_observer_command_force_time_bit) | FLAG(_observer_command_ignore_obstructions_bit));
            command->relative_space_identifier = -1;
        }
        break;
    }
    case _camera_script_mode_first_person: {
        long object_index = scripted_camera_get_first_person_camera_object();
        if (object_index != -1)
            first_person_camera_for_unit_and_vector(object_index,
                &((unit_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum)->unit.aiming_vector, command);
        break;
    }
    case _camera_script_mode_cinematic: {
        s_scripted_camera_globals::s_scripted_camera_cinematic *track = &state->internal_cinematic;
        bool texture_camera = false;
        if (track->cinematic_scene_tag_index != -1) {
            s_cinematic_scene *definition = (s_cinematic_scene *)tag_get('cisc', track->cinematic_scene_tag_index);
            if (definition->shots.count > 0) {
                s_scene_shot *shot = &((s_scene_shot *)definition->shots.address)[CAMERA_PIN(track->shot_index, 0, definition->shots.count - 1)];
                if (shot->frames_count > 0) {
                    s_camera_frame *frame = &shot->frames[CAMERA_PIN(track->frame_index, 0, shot->frames_count - 1)];
                    {
                        real_matrix4x3 matrix;
                        scripted_camera_get_deterministic_cinematic_camera_matrix(frame, &matrix);
                        command->timer = 0.0f;
                        command->focus_distance = 0.0f;
                        command->forward = matrix.forward;
                        command->up = matrix.up;
                        command->focus_position = matrix.position;
                    }
                    command->horizontal_field_of_view = calculate_field_of_view(frame->focal_length);
                    if (frame->depth_of_field)
                        command->depth_of_field.flags |= FLAG(s_observer_depth_of_field::_active_bit);
                    else
                        command->depth_of_field.flags &= ~FLAG(s_observer_depth_of_field::_active_bit);
                    command->depth_of_field.near_focal_plane_distance = frame->near_focal_plane_distance;
                    command->depth_of_field.far_focal_plane_distance = frame->far_focal_plane_distance;
                    command->depth_of_field.focal_depth = frame->focal_depth;
                    command->depth_of_field.blur_amount = frame->blur_amount;
                    short easing = (short)track->easing_type;
                    if (easing == 1 && camera_scripting_update_ticks_real(hs_ticks_to_seconds(track->last_frame)) < track->easing_time) {
                            real_point3d unused_position;
                            float scale = camera_scripting_update_ticks_real(hs_ticks_to_seconds(track->last_frame)) / track->easing_time;
                            float weight = ((track->velocity_final - 2.0f) * scale + (3.0f - track->velocity_final)) * scale * scale;
                            command->focus_position.x = (command->focus_position.x - track->easing_position_initial.x) * weight + track->easing_position_initial.x;
                            command->focus_position.y = (command->focus_position.y - track->easing_position_initial.y) * weight + track->easing_position_initial.y;
                            command->focus_position.z = (command->focus_position.z - track->easing_position_initial.z) * weight + track->easing_position_initial.z;
                            real_matrix4x3 matrix;
                            matrix4x3_from_point_and_vectors(&matrix, global_origin3d, &command->forward, &command->up);
                            real_quaternion current_orientation;
                            camera_scripting_update_matrix_to_quaternion(&matrix, &current_orientation);
                            real_quaternion orientation;
                            camera_scripting_update_quaternions_interpolate(&track->easing_look_initial, &track->easing_look_final, weight, &orientation);
                            matrix4x3_from_point_and_quaternion(&matrix, global_origin3d, &orientation);
                            camera_scripting_update_matrix_to_vectors(&matrix, &unused_position, &command->forward, &command->up);
                    }
                    else if (easing == 2 &&
                        camera_scripting_update_ticks_real(hs_ticks_to_seconds(track->last_frame)) < track->easing_time)
                    {
                            real_point3d unused_position;
                            float scale = camera_scripting_update_ticks_real(hs_ticks_to_seconds(track->last_frame)) / track->easing_time;
                            real_vector3d delta;
                            camera_scripting_update_subtract_vectors(&track->easing_position_initial,
                                &track->easing_position_final, &delta);
                            command->focus_position.x = (track->velocity.i - 2.0f * delta.i) * scale * scale * scale
                                + (3.0f * delta.i - 2.0f * track->velocity.i) * scale * scale
                                + track->velocity.i * scale + track->easing_position_final.x;
                            command->focus_position.y = (track->velocity.j - 2.0f * delta.j) * scale * scale * scale
                                + (3.0f * delta.j - 2.0f * track->velocity.j) * scale * scale
                                + track->velocity.j * scale + track->easing_position_final.y;
                            command->focus_position.z = (track->velocity.k - 2.0f * delta.k) * scale * scale * scale
                                + (3.0f * delta.k - 2.0f * track->velocity.k) * scale * scale
                                + track->velocity.k * scale + track->easing_position_final.z;
                            real_matrix4x3 matrix;
                            real_quaternion orientation;
                            camera_scripting_update_quaternions_interpolate(&track->easing_look_final, &track->easing_look_initial, scale, &orientation);
                            matrix4x3_from_point_and_quaternion(&matrix, global_origin3d, &orientation);
                            camera_scripting_update_matrix_to_vectors(&matrix, &unused_position, &command->forward, &command->up);
                    }
                }
                command->relative_space_identifier = -1;
                command->flags |= (FLAG(_observer_command_valid_bit) | FLAG(_observer_command_force_time_bit) | FLAG(_observer_command_ignore_obstructions_bit));
                for (long object_index = 0; object_index < definition->extra_cameras.count; ++object_index) {
                    s_scene_extra_camera *objects = (s_scene_extra_camera *)definition->extra_cameras.address;
                    s_scene_extra_camera *object = &objects[object_index];
                    if (object->shot_count > 0) {
                        s_object_shot *shot = &object->shots[CAMERA_PIN(track->shot_index, 0, object->shot_count - 1)];
                        if (shot->frame_count > 0) {
                            s_extra_camera_frame *frame = &shot->frames[CAMERA_PIN(track->frame_index, 0, shot->frame_count - 1)];
                            if (object->type == 0x3cb && frame->camera_enabled) {
                                cinematic_camera_update_texture_camera(&frame->frame);
                                texture_camera = texture_camera || (frame->camera_enabled & 1) != 0;
                            }
                            if (track->active_camera_name == object->name) {
                                real_matrix4x3 matrix;
                                matrix4x3_from_point_and_vectors(&matrix, &frame->frame.camera_position, &frame->frame.camera_forward, &frame->frame.camera_up);
                                transform_into_flag_space(&matrix, track->relative_cutscene_flag_index);
                                command->timer = 0.0f;
                                command->focus_distance = 0.0f;
                                command->forward = matrix.forward;
                                command->up = matrix.up;
                                command->focus_position = matrix.position;
                                command->horizontal_field_of_view = calculate_field_of_view(frame->frame.focal_length);
                                if (frame->frame.depth_of_field)
                                    command->depth_of_field.flags |= FLAG(s_observer_depth_of_field::_active_bit);
                                else
                                    command->depth_of_field.flags &= ~FLAG(s_observer_depth_of_field::_active_bit);
                                command->depth_of_field.near_focal_plane_distance = frame->frame.near_focal_plane_distance;
                                command->depth_of_field.far_focal_plane_distance = frame->frame.far_focal_plane_distance;
                                command->depth_of_field.focal_depth = frame->frame.focal_depth;
                                command->depth_of_field.blur_amount = frame->frame.blur_amount;
                            }
                        }
                    }
                }
            }
        }
        if (track->easing_type.get() != _easing_type_out) {
            long user_index = camera_scripting_first_active_user();
            if (user_index != -1) {
                const real_point3d *position = &g_observer_globals->observers[user_index].result.position;
                track->velocity.i = position->x - command->focus_position.x;
                track->velocity.j = position->y - command->focus_position.y;
                track->velocity.k = position->z - command->focus_position.z;
                camera_scripting_update_scale_vector(&track->velocity, 30.0f, &track->velocity);
            } else {
                track->velocity = *global_zero_vector3d;
            }
        }
        if (texture_camera != track->texture_camera_enabled) {
            if (texture_camera) {
                g_render_texture_camera_globals->active = true;
            } else {
                g_render_texture_camera_globals->active = false;
                g_render_texture_camera_globals->bink_is_active = false;
            }
        }
        break;
    }
    }
    g_camera_script_globals->first_update = false;
    command->parameter_timers[_observer_field_of_view] = 0.0f;
    command->parameter_flags[_observer_field_of_view] = (FLAG(_observer_time_valid_bit) | FLAG(_observer_time_force_bit));
    command->flags |= FLAG(_observer_command_can_modify_fov_bit);
    observer_validate_camera_command(command);
}

t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_camera_script_globals_allocator> g_camera_script_globals_allocator;

