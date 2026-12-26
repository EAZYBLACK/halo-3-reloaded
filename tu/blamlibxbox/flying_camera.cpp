// @address 0x8e62f8 ?g_camera_globals@@3Us_camera_globals@@A
// blamlibxbox/flying_camera.obj: from the records 0x2014c0 0x2969b8 0x2969c0 0x2969c8 0x2969f0 0x296a18 0x296b28 0x297628 0x45fc28
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "interface/controller_types.h"
#include "camera/debug_director_internals.h"
#include "camera/camera_globals.h"
#include "physics/collision_test_vector.h"
#include "math/matrix_math_types.h"
#include "memory/data_types.h"
#include "shell/shell.h"
#include <string.h>
#include <new>
#include <math.h>
#include "cseries/cseries_wrapped.h"

#include "scenario/scenario.h"
#include "camera/observer.h"
#include "math/periodic_functions.h"
#include "game/player_control.h"
#include "interface/user_interface_controller.h"
#include "camera/camera.h"
#include "objects/object_datum.h"
#include "physics/collision_types.h"
#include "physics/collision_feature_types.h"
#include "input/input_abstraction.h"
#if !defined(_XBOX) || defined(__clang__)
#include "input/input_abstraction_keyboard.h"
#endif
#include "input/input_abstraction_types.h"
#include "math/real_math.h"
#include "physics/collision_result_types.h"
#include "physics/collisions.h"
#include "camera/camera_types.h"
#include "camera/director.h"
#include "camera/saved_film_director_storage.h"
#include "camera/director_runtime_symbols.h"
#include "camera/director_globals_types.h"
#include "camera/flying_camera.h"
#include "memory/tls_globals.h"
#include "camera/observer_globals_types.h"
// @address 0x781494 ?k_default_horizontal_field_of_view@@3MA

#include "cseries/cseries.h"
// @address 0xd18b8 ?euler_angles2d_from_vector3d@@YAPATreal_euler_angles2d@@PAT1@PBTreal_vector3d@@@Z

#include "camera/following_camera.h"

#include "objects/object_type_access.h"

#include "camera/camera_mode_types.h"
#include "game/director_perspective_types.h"
#include "cseries/minimum.h"
#include "cseries/maximum.h"
#include "interface/c_player_profile.h"
struct s_observer_command;
// @address 0x96ce0 ?get_target@c_camera@@UBAJXZ
// @address 0x2a7fa0 ?update@c_flying_camera@@UAAXJMPAUs_observer_command@@@Z
// @address 0x2a7e10 ?set_position@c_flying_camera@@UAAXPBTreal_point3d@@@Z

typedef char flying_camera_game_input_state_size[(sizeof(s_game_input_state) == 0x100) ? 1 : -1];
typedef char flying_camera_look_settings_size[(sizeof(s_controller_look_settings) == 0x34) ? 1 : -1];
typedef char flying_camera_input_globals_size[(sizeof(s_input_abstraction_globals) == 0x4dc) ? 1 : -1];
typedef char flying_camera_dircam_f72_offset[(offsetof(s_camera_globals, flying_camera_zoomed_field_of_view) == 0x48) ? 1 : -1];
typedef char flying_camera_dircam_f100_offset[(offsetof(s_camera_globals, orbiting_camera_minimum_distance) == 0x64) ? 1 : -1];

// The camera a director holds until it selects a real camera mode.
class c_null_camera : public c_camera
{
public:
    virtual e_camera_mode get_type() const { return (e_camera_mode)NONE; }
    virtual e_director_perspective get_perspective() const { return _director_perspective_neutral; }
    virtual void update(long user_index, float elapsed_time, s_observer_command *command) {}
};

extern "C"
{
// @address 0x764640 g_director_camera_speed_scale

// @address 0x7b3a1c g_flying_camera_min_field_of_view
float g_flying_camera_min_field_of_view = 0.017453292f;
// @address 0x7b3a20 g_flying_camera_max_field_of_view
float g_flying_camera_max_field_of_view = 2.6179938f;
// @address 0x8e62f0 g_flying_camera_editor_speed_index
long g_flying_camera_editor_speed_index;
}

// @rdata 0x820222ec
static const float k_flying_camera_one = 1.0f;
// @rdata 0x82025034
static const float k_flying_camera_radians_per_degree = 0.017453292f;
// @tu0-rdata 0x82032eb4..0x82032ec8
static const long k_flying_camera_editor_speeds[5] = { 1, 5, 20, 40, 100 };
// @rdata-end

static __forceinline void flying_camera_cheat_teleport_to_camera()
{
}

static __forceinline real_vector3d *flying_camera_cross_product3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    float i = a->j * b->k - a->k * b->j;
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = i;
    result->j = j;
    result->k = k;
    return result;
}

static __forceinline real_vector3d *flying_camera_rotate_vector_about_axis(real_vector3d *vector, const real_vector3d *axis, float sine, float cosine)
{
    float scale = (axis->i * vector->i + axis->j * vector->j + axis->k * vector->k) * (k_flying_camera_one - cosine);
    float cross_i = vector->j * axis->k - vector->k * axis->j;
    float cross_j = vector->k * axis->i - vector->i * axis->k;
    const float &cross_k = vector->i * axis->j - vector->j * axis->i;
    vector->i = axis->i * scale + vector->i * cosine - cross_i * sine;
    vector->j = axis->j * scale + vector->j * cosine - cross_j * sine;
    const float &scaled_axis_k = axis->k * scale;
    vector->k = scaled_axis_k + vector->k * cosine - cross_k * sine;
    return vector;
}

// @address 0x415268 ?get_type@c_flying_camera@@UBA?AW4e_camera_mode@@XZ
e_camera_mode c_flying_camera::get_type() const
{
    return _camera_mode_flying;
}

__forceinline float c_flying_camera::get_field_of_view() const
{
    return m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_field_of_view * k_flying_camera_radians_per_degree : k_default_horizontal_field_of_view;
}

static __forceinline void flying_camera_get_input_state(e_controller_index controller_index, s_game_input_state **input_state)
{
    *input_state = &input_abstraction_globals.input_state[controller_index];
}

static __forceinline void flying_camera_get_player_look_angular_velocity(e_controller_index controller_index, real_euler_angles2d *angular_velocity)
{
    angular_velocity->yaw = input_abstraction_globals.player_controller_settings[controller_index].preferences.yaw_rate *
        k_flying_camera_radians_per_degree;
    angular_velocity->pitch = input_abstraction_globals.player_controller_settings[controller_index].preferences.pitch_rate *
        k_flying_camera_radians_per_degree;
}

// @address 0x2a7fa0 ?update@c_flying_camera@@UAAXJMPAUs_observer_command@@@Z
void c_flying_camera::update(long user_index, float elapsed_time, s_observer_command *result)
{
    bool use_old_controls = player_control_get_machinima_camera_use_old_controls() != 0;
    long controller_index = controller_index_from_user_index(user_index);

    if (controller_index != -1 && !camera_input_inhibited((e_controller_index)controller_index))
    {
        float movement_scale = k_flying_camera_one;
        s_game_input_state *input_state;
        flying_camera_get_input_state((e_controller_index)controller_index, &input_state);
        real_euler_angles2d angular_velocity;
        flying_camera_get_player_look_angular_velocity((e_controller_index)controller_index, &angular_velocity);
        s_controller_look_settings settings = input_abstraction_globals.player_controller_settings[controller_index];

        if (m_flags.test(_orientation_enabled))
        {
#if !defined(_XBOX) || defined(__clang__)
            if (!input_abstraction_apply_camera_mouse(controller_index, &m_orientation, m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_look_speed_scale : 1.0f))
#endif
            {
                m_orientation.yaw = input_state->look.i * (m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_look_speed_scale : k_flying_camera_one) *
                        g_camera_globals.camera_yaw_scale * angular_velocity.yaw * elapsed_time +
                    m_orientation.yaw;
                m_orientation.pitch = input_state->look.j * (m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_look_speed_scale : k_flying_camera_one) *
                        g_camera_globals.camera_pitch_scale * angular_velocity.pitch * elapsed_time +
                    m_orientation.pitch;
            }
            m_orientation.pitch = PIN(m_orientation.pitch, -1.4922565f, 1.4922565f);
        }

        if (!use_old_controls)
        {
            float amount = input_state->abstract_gamepad_buttons[_gamepad_analog_button_left_trigger].down_amount();
            if (amount != 0.0f)
            {
                float &boost_time = m_time_boosting;
                float boost = interpolate_linear(k_flying_camera_one, g_camera_globals.flying_camera_maximum_boost_speed, amount);
                if (g_camera_globals.flying_camera_time_to_maximum_boost != 0.0f && boost > k_flying_camera_one)
                {
                    float t = transition_function_evaluate(g_camera_globals.flying_camera_boost_transition_function,
                        PIN(boost_time / g_camera_globals.flying_camera_time_to_maximum_boost, 0.0f, k_flying_camera_one));
                    boost = interpolate_linear(k_flying_camera_one, boost, t);
                }
                movement_scale *= MAX(settings.flying_camera_thrust * boost, k_flying_camera_one);
                boost_time += elapsed_time;
            }
            else
            {
                m_time_boosting = 0.0f;
            }

            if (director_get(user_index)->get_type() == _director_mode_editor)
                movement_scale *= (float)k_flying_camera_editor_speeds[g_flying_camera_editor_speed_index] * g_director_camera_speed_scale;
        }

        movement_scale *= g_director_camera_speed_scale;
        movement_scale *= settings.flying_camera_speed;

        real_point3d position = m_position;
        real_vector3d forward;
        vector3d_from_euler_angles2d(&forward, &m_orientation);
        real_vector3d left;
        flying_camera_cross_product3d(global_up3d, &forward, &left);
        normalize3d(&left);

        short scheme = settings.panning;
        if (scheme == _camera_panning_hold_to_pan)
        {
            m_flags.set(_panning_enabled, input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_thumb].down_amount() == k_flying_camera_one);
        }
        else if (scheme == _camera_panning_toggle)
        {
            if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_thumb].down_frames() == 1)
            {
                if (m_flags.test(_panning_enabled))
                    m_flags.set(_panning_enabled, false);
                else
                    m_flags.set(_panning_enabled, true);
            }
        }
        else
        {
            m_flags.set(_panning_enabled, false);
        }

        if (m_flags.test(_lock_in_plane) || use_old_controls || m_flags.test(_panning_enabled))
        {
            forward.k = 0.0f;
            normalize3d(&forward);
        }

        if (m_flags.test(_movement_enabled))
        {
            point_from_line3d(&position, &forward, input_state->throttle.i * g_camera_globals.camera_forward_scale * movement_scale * elapsed_time, &position);
            point_from_line3d(&position, &left, input_state->throttle.j * g_camera_globals.camera_side_scale * movement_scale * elapsed_time, &position);

            float vertical;
            if (use_old_controls)
                vertical = input_state->abstract_gamepad_buttons[_gamepad_analog_button_right_trigger].down_amount() - input_state->abstract_gamepad_buttons[_gamepad_analog_button_left_trigger].down_amount();
            else
                vertical = input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_bumper].down_amount() - input_state->abstract_gamepad_buttons[_gamepad_binary_button_left_bumper].down_amount();
            vertical = g_camera_globals.camera_up_scale * vertical;

            if (!use_old_controls)
            {
                if (vertical != 0.0f && g_camera_globals.flying_camera_vertical_time_to_max_speed > 0.0f)
                {
                    float t = transition_function_evaluate(g_camera_globals.flying_camera_vertical_transition_function,
                        PIN(m_time_moving_vertical / g_camera_globals.flying_camera_vertical_time_to_max_speed, 0.0f, k_flying_camera_one));
                    float boost = interpolate_linear(k_flying_camera_one, g_camera_globals.camera_up_scale, t);
                    long sign = vertical < 0.0f ? -1 : 1;
                    boost = MAX(boost, k_flying_camera_one);
                    m_time_moving_vertical += elapsed_time;
                    vertical = (float)sign * boost;
                }
                else
                {
                    m_time_moving_vertical = 0.0f;
                }
                vector3d_from_euler_angles2d(&result->forward, &m_orientation);
                generate_up_vector3d(&result->forward, &result->up);
                float up_amount = vertical * movement_scale * elapsed_time;
                point_from_line3d(&position, &result->up, up_amount, &position);
            }
            else
            {
                float up_amount = vertical * movement_scale * elapsed_time;
                const float &horizontal_i = global_up3d->i * up_amount;
                const float &horizontal_j = global_up3d->j * up_amount;
                position.x += horizontal_i;
                position.y += horizontal_j;
                position.z += global_up3d->k * up_amount;
            }
        }

        if (use_old_controls)
        {
            if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up].down_frames() != 0)
                g_director_camera_speed_scale *= 1.03f;
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_down].down_frames() != 0)
                g_director_camera_speed_scale *= 0.97087383f;
        }

        if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_right_thumb].down_frames() == 1)
        {
            m_flags.toggle(_zoomed);
            result->parameter_timers[_observer_field_of_view] = g_camera_globals.flying_camera_zoom_transition_time;
            result->parameter_flags[_observer_field_of_view] = FLAG(_observer_time_valid_bit);
        }

        if (m_flags.test(_has_collision))
        {
            real_vector3d delta;
            vector_from_points3d(&m_position, &position, &delta);
            s_collision_test_flags test_flags;
            const s_collision_test_flags *base_flags = &_collision_test_environment_flags;
            test_flags.collision_flags = base_flags->collision_flags | (FLAG(_collision_test_soft_ceilings_bit) | FLAG(_collision_test_ignore_non_camera_camera_collision_bit));
            test_flags.object_flags = base_flags->object_flags | FLAG(_collision_test_objects_bit);
            float distance = (float)fabs((double)sqrtf(delta.i * delta.i + (delta.j * delta.j + delta.k * delta.k)));
            if (distance < 0.0001f)
            {
                s_collision_test_flags point_flags;
                point_flags.collision_flags = (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_ignore_non_camera_camera_collision_bit));
                point_flags.object_flags = 0x7fff;
                e_collision_result_type result_type;
                collision_test_point(point_flags, &m_position, -1, -1, &result_type);
                if ((long)result_type == _collision_result_object)
                {
                    real_point3d sample = m_position;
                    scale_vector3d(&result->forward, -0.08f, &forward);
                    bool found = false;
                    for (long index = 0; index < 5 && !found; index++)
                    {
                        point_from_line3d(&m_position, &forward, k_flying_camera_one - (float)index * 0.2f, &sample);
                        s_location location;
                        scenario_location_from_point(&location, &sample);
                        found = location.leaf_index != -1;
                    }
                    if (found)
                    {
                        position = sample;
                        m_position = sample;
                    }
                }
            }
            collision_plane planes[3];
            collision_move_sphere(test_flags, &m_position, &delta, 0.0f, g_camera_globals.flying_camera_bounding_sphere_radius,
                -1, -1, &position, &delta, 3, planes);
        }

        if (director_get(user_index)->get_type() == _director_mode_debug && input_state->abstract_gamepad_buttons[_gamepad_binary_button_a].down_frames() == 1)
        {
            collision_result collision;
            real_vector3d ray;
            vector3d_from_euler_angles2d(&ray, &m_orientation);
            scale_vector3d(&ray, 2000.0f, &ray);
            if (collision_test_vector(_collision_test_for_vehicles_flags, false, &position, &ray, -1, -1, -1, &collision) && valid_world_real_point3d(&collision.point))
            {
                result->timer = MAX(k_flying_camera_one, collision.fraction * 50.0f);
                position.x = collision.point.x - ray.i * 0.0005f;
                position.y = collision.point.y - ray.j * 0.0005f;
                position.z = collision.point.z - ray.k * 0.0005f;
            }
        }
        if (director_get(user_index)->get_type() == _director_mode_debug && input_state->abstract_gamepad_buttons[_gamepad_binary_button_b].down_frames() >= 1)
            flying_camera_cheat_teleport_to_camera();

        m_position = position;
    }

    vector3d_from_euler_angles2d(&result->forward, &m_orientation);
    generate_up_vector3d(&result->forward, &result->up);
    flying_camera_rotate_vector_about_axis(&result->up, &result->forward, (float)sin(m_roll), (float)cos(m_roll));

    if (use_old_controls && g_camera_globals.flying_camera_movement_delay == 0.0f)
        result->timer = MAX(result->timer, 0.3f);
    else
        result->timer = MAX(result->timer, g_camera_globals.flying_camera_movement_delay);

    result->focus_position = m_position;
    result->focus_offset = *global_origin3d;
    result->focus_distance = 0.0f;
    float field_of_view = get_field_of_view();
    float field_of_view_scale = g_camera_globals.camera_field_of_view_scale;
    field_of_view *= field_of_view_scale;
    result->horizontal_field_of_view = minimum(maximum(field_of_view, g_flying_camera_min_field_of_view), g_flying_camera_max_field_of_view);
    result->flags = (FLAG(_observer_command_valid_bit) | FLAG(_observer_command_can_modify_fov_bit));
    observer_validate_camera_command(result);
}

// @address 0x2a7e30 ?set_forward@c_flying_camera@@UAAXPBTreal_vector3d@@@Z
void c_flying_camera::set_forward(const real_vector3d *forward)
{
    euler_angles2d_from_vector3d(&m_orientation, forward);
}

// @address 0x2a7e38 ?set_roll@c_flying_camera@@UAAXM@Z
void c_flying_camera::set_roll(float roll)
{
    m_roll = roll;
}

// @address 0x2a7e40 ?enable_orientation@c_flying_camera@@UAAX_N@Z
void c_flying_camera::enable_orientation(bool enable)
{
    m_flags.set(_orientation_enabled, enable);
}

// @address 0x2a7e68 ?enable_movement@c_flying_camera@@UAAX_N@Z
void c_flying_camera::enable_movement(bool enable)
{
    m_flags.set(_movement_enabled, enable);
}

// @address 0x2a7e90 ??0c_flying_camera@@QAA@J@Z

// @address 0x98cd0 ?observer_try_and_get_camera@@YAPBUs_observer_result@@J@Z

c_flying_camera::c_flying_camera(long user_index)
{
    m_base_camera_flags.clear();
    m_target_object_index = -1;
    m_move_instant_ticks = 0;
    const s_observer_result *camera = observer_try_and_get_camera(user_index);
    if (!camera)
    {
        m_position.z = 0.0f;
        m_position.y = 0.0f;
        m_position.x = 0.0f;
        m_orientation.pitch = 0.0f;
        m_orientation.yaw = 0.0f;
    }
    else
    {
        m_position = camera->position;
        euler_angles2d_from_vector3d(&m_orientation, &camera->forward);
    }
    m_roll = 0.0f;
    m_flags.clear();
    m_flags.set(_zoomed, false);
    m_flags.set(_lock_in_plane, false);
    m_flags.set(_has_collision, true);
    m_flags.set(_orientation_enabled, true);
    m_flags.set(_movement_enabled, true);
    m_flags.set(_panning_enabled, false);
    m_time_boosting = 0.0f;
    m_time_moving_vertical = 0.0f;
}

// @address 0x2a8aa0 ?set_target@c_flying_camera@@UAAXJ@Z
void c_flying_camera::set_target(long object_index)
{
    m_target_object_index = object_index;
    if (object_index != -1 && ((1 << object_get_type(object_index)) & _object_mask_unit) != 0)
    {
        real_vector3d forward;
        following_camera_deterministic(object_index, &m_position, &forward);
        euler_angles2d_from_vector3d(&m_orientation, &forward);
    }
}

// @address 0x55abc8 ?get_perspective@c_flying_camera@@UBA?AW4e_director_perspective@@XZ
e_director_perspective c_flying_camera::get_perspective() const
{
    return _director_perspective_neutral;
}

// @address 0x3e2e4 ??_7c_null_camera@@6B@
// @address 0x1d10f0 ?get_type@c_null_camera@@UBA?AW4e_camera_mode@@XZ
// @address 0x55abc8 ?get_perspective@c_null_camera@@UBA?AW4e_director_perspective@@XZ
// @address 0x233de8 ?update@c_null_camera@@UAAXJMPAUs_observer_command@@@Z
// @address 0x3e2b0 ??_7c_director@@6B@
// @address 0x5a3e90 _purecall

// @address 0x211c08 ??0c_director@@QAA@J@Z
c_director::c_director(long user_index)
{
    memset(&m_last_observer_command, 0, sizeof(m_last_observer_command));
    m_user_index = user_index;
    m_change_camera_pause = 0.0f;
    m_watched_player_index = -1;
    m_player_switch_gui_activated = false;
    new (get_camera()) c_null_camera();
}
