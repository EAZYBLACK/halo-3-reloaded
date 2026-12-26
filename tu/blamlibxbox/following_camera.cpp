// @address 0x781494 ?k_default_horizontal_field_of_view@@3MA
// blamlibxbox/following_camera.obj: from the records 0x1ecac8 0x295318 0x295a98 0x295d08 0x295fa8 0x296078
// @compiler xdk6130
#include "units/biped_types.h"
#include "units/biped_definitions.h"
// @flags /TP /O2 /Oc
#include "game/player_control_globals.h"
#include "game/game_globals_storage.h"
#include "units/vehicle_types.h"
#include "units/unit_types.h"
#include <math.h>
#include "math/matrix_math.h"
#include "objects/object_header.h"
#include "game/player_mapping_types.h"
#include "game/game.h"
#include "game/players.h"
#include "objects/objects.h"
#include "camera/following_camera.h"
#include "camera/observer.h"
#include "scenario/wind.h"
#include "units/vehicles.h"
#include "camera/camera_types.h"
#include "interface/chud/chud.h"
#include "tag_files/tag_groups.h"
#include "units/unit_camera.h"

#include "camera/camera_track.h"
#include "tag_files/tag_types.h"
#include "scenario/scenario.h"
#include "game/game_globals.h"
#include "game/player_control_types.h"
#include "game/player_control_camera.h"
#include "saved_games/saved_film_globals.h"
#include "saved_games/saved_film_timer_globals.h"
#include "units/vehicle_definitions.h"
#include "units/vehicle_alien_scout_definitions.h"
#include "motor/mover_inline.h"
#include "math/real_math_trigonometry.h"
#include "game/game_time_types.h"
#include "camera/camera_mode_types.h"
#include "camera/director_globals_types.h"
#include "camera/camera_field_of_view_setting.h"

extern "C" {
// @address 0x7b3a04 k_following_camera_fov_min
float k_following_camera_fov_min = k_degrees_to_radians;
// @address 0x7b3a08 k_following_camera_fov_max
float k_following_camera_fov_max = 150.0f * k_degrees_to_radians;
}

// @address 0x970410 saved_film_manager_globals


static __forceinline float following_camera_arcsine(float value)
{
    float result = -1.0f;
    if (value > -1.0f)
    {
        if (value < 1.0f)
            result = value;
        else
            result = 1.0f;
    }
    return (float)asin((double)result);
}

// @address 0x1fcf90 matrix4x3_rotation_to_angles
// match: 0x1fcf90: pointer __restrict qualifier prevents alias reload
extern "C" void matrix4x3_rotation_to_angles(const real_matrix4x3 * matrix, real_euler_angles3d *__restrict angles)
{
    float pitch = -following_camera_arcsine(matrix->up.i);
    angles->pitch = pitch;
    float cosine = (float)cos((double)pitch);
    if (cosine > 0.0001)
    {
        float scale = 1.0f / cosine;
        angles->roll = (float)atan2((double)-(matrix->up.j * scale), (double)(matrix->up.k * scale));
        angles->yaw = (float)atan2((double)-(matrix->left.i * scale), (double)(matrix->forward.i * scale));
    }
    else
    {
        angles->roll = 0.0f;
        angles->yaw = (float)atan2((double)matrix->forward.j, (double)matrix->left.j);
    }
}

// @address 0x2a6ef0 ?set_target@c_following_camera@@UAAXJ@Z
void c_following_camera::set_target(long object_index)
{
    m_target_object_index = object_index;
    m_confined = 0;
    m_facing_offset_pitch = 0.0f;
    m_last_unit_index = object_index;
    m_facing_offset_yaw = 0.0f;
    m_crouched = 0;
    m_distance_scale = 1.0f;
    m_zoomed = 0;
    m_zoom_level = 0;
    m_seat_index = -1;
    m_prefer_tight = 0;
    m_acceleration_offset = *global_zero_vector3d;
}

// @address 0x2a7160 ?camera_track_splut@@YAXPBUs_unit_camera@@MPATreal_vector3d@@1_N@Z
// match: 0x2a7160: pointer __restrict qualifier prevents alias reload
void camera_track_splut(const s_unit_camera *camera, float time, real_vector3d *__restrict orientation_vector, real_vector3d *offset, bool use_secondary_camera_track)
{
    long track_index = -1;
    long index = use_secondary_camera_track ? 1 : 0;
    if (camera->unit_camera_tracks.count()) {
        long last = camera->unit_camera_tracks.count() - 1;
        const s_unit_camera_track *reference = &camera->unit_camera_tracks[index > last ? last : index];
        if (reference) track_index = reference->track.index;
    }
    if (track_index == -1) track_index = global_game_globals->camera.begin()->default_unit_camera_track.index;
    s_camera_track_definition *track = TAG_GET('trak', s_camera_track_definition, track_index);
    if (track && track->control_points.count() >= 4) {
        float step = 1.0f / (float)(track->control_points.count() - 1);
        short original = (short)((float)(track->control_points.count() - 1) * time);
        short first = original;
        while (first > 0 && !(first + 4 <= track->control_points.count() && first <= original - 1)) --first;
        if (orientation_vector) {
            real_point3d axis = {1.0f, 0.0f, 0.0f};
            real_point3d directions[4];
            for (long index = 0; index < 4; ++index) {
                real_quaternion orientation = track->control_points[first + index].orientation;
                quaternion_transform_point(&orientation, &axis, &directions[index]);
            }
            uniform_cubic_spline_vector3d(orientation_vector->n, directions[0].n, directions[1].n, directions[2].n, directions[3].n, (float)first * step, step, time);
        }
        if (offset) {
            uniform_cubic_spline_vector3d(offset->n, track->control_points[first].position.n, track->control_points[first + 1].position.n,
                track->control_points[first + 2].position.n, track->control_points[first + 3].position.n, (float)first *step, step, time);
        }
    } else {
        if (orientation_vector) *orientation_vector = *global_forward3d;
        if (offset) *offset = *global_zero_vector3d;
    }
}


// @address 0x2a7400 ?compute_t_from_pitch@@YAMPBUs_unit_camera@@M_N@Z
float compute_t_from_pitch(const s_unit_camera *camera, float desired_pitch, bool use_secondary_camera_track)
{
    float t;
    float minimum = 0.0f;
    float maximum = 1.0f;
    do
    {
        t = (minimum + maximum) * 0.5f;
        real_vector3d forward;
        camera_track_splut(camera, t, &forward, 0, use_secondary_camera_track);
        real_euler_angles2d angles;
        float horizontal_y = forward.j;
        float horizontal_x = forward.i;
        angles.yaw = (float)atan2((double)horizontal_y, (double)horizontal_x);
        angles.pitch = (float)atan2((double)forward.k, (double)sqrtf(horizontal_x * horizontal_x + horizontal_y * horizontal_y));
        if (angles.pitch < desired_pitch)
            minimum = t;
        else
            maximum = t;
    } while (maximum - minimum > 0.0001f);
    return t;
}


// @address 0x2a74d0 ?following_camera_update_acceleration@@YAXMPATreal_vector3d@@PBT1@11PBUs_unit_camera_acceleration@@@Z
void following_camera_update_acceleration(float seconds, real_vector3d *offset, const real_vector3d *input_forward,
    const real_vector3d *input_up, const real_vector3d *translational_velocity, const s_unit_camera_acceleration *camera_offset)
{
    real_vector3d horizontal = *input_forward;
    horizontal.k = 0.0f;
    if (normalize3d(&horizontal) == 0.0f) {
        horizontal = *input_up;
        horizontal.k = 0.0f;
        if (normalize3d(&horizontal) == 0.0f) horizontal = *global_forward3d;
    }
    real_matrix4x3 matrix;
    matrix4x3_rotation_from_vectors(&matrix, &horizontal, global_up3d);
    real_vector3d local_facing, local_result, local_acceleration, adjusted;
    matrix4x3_inverse_transform_vector(&matrix, input_forward, &local_facing);
    matrix4x3_inverse_transform_vector(&matrix, offset, &local_result);
    matrix4x3_inverse_transform_vector(&matrix, translational_velocity, &local_acceleration);
    float max_change = camera_offset->maximum_displacement_velocity * seconds;
    for (long i = 0; i < 3; ++i) {
        const s_unit_camera_acceleration_displacement_function *axis = &camera_offset->velocity_displacements[i];
        float aligned_scale = axis->camera_scale_axial;
        float unaligned_scale = axis->camera_scale_perpendicular;
        float value = local_acceleration.n[i];
        float sign = value > 0.0f ? -1.0f : 1.0f;
        float desired = axis->scale * (float)pow(fabs(axis->k * value), axis->power) * sign;
        float lower = desired > -axis->maximum ? desired : -axis->maximum;
        if (lower < axis->maximum) {
            if (desired <= -axis->maximum)
                desired = -axis->maximum;
        } else {
            desired = axis->maximum;
        }
        if (aligned_scale != 0.0f || unaligned_scale != 0.0f) {
            float alignment = ((local_facing.n[i] - 0.70710677f) * 3.4142134f) < 0.0f ? 0.0f : ((local_facing.n[i] - 0.70710677f) * 3.4142134f);
            desired *= (aligned_scale - unaligned_scale) * alignment + unaligned_scale;
        }
        float delta = desired - local_result.n[i];
        float lower_change = delta > -max_change ? delta : -max_change;
        if (lower_change < max_change) {
            if (delta <= -max_change)
                delta = -max_change;
        } else {
            delta = max_change;
        }
        adjusted.n[i] = local_result.n[i] + delta;
    }
    matrix4x3_transform_vector(&matrix, &adjusted, offset);
}

static __forceinline s_player_control_output_state *following_camera_player_state(long user_index)
{
    return &((s_player_control_globals *)player_control_globals)->output_state[user_index];
}


static __forceinline bool following_camera_vehicle_has_fixed_camera_yaw(long vehicle_index)
{
    bool result = false;
    if (vehicle_get_type(vehicle_index) == _vehicle_type_alien_scout)
    {
        unit_datum *vehicle = OBJECT_GET(vehicle_index, unit_datum, _object_mask_vehicle);
        const s_vehicle_alien_scout_definition *definition = (const s_vehicle_alien_scout_definition *)
            TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->alien_scout.address;
        result = (definition->flags & FLAG(s_vehicle_alien_scout_definition::_locked_camera_bit)) != 0;
    }
    return result;
}

static __forceinline bool following_camera_unit_desires_tight_camera_track(long unit_index)
{
    bool tight = false;
    unit_datum *unit = (unit_datum *)object_try_and_get_and_verify_type(unit_index, _object_mask_unit);
    if (unit != 0)
        tight = unit->unit.m_unit_flags.test(_unit_desires_tight_camera_track);
    return tight || game_is_playback();
}


#if !defined(_XBOX) || defined(__clang__)
// PC (port/sdk/d3d/null_device.cpp): whether the frames between two ticks are drawn interpolated (HALO3_FPS above 30).
extern "C" unsigned long port_d3d_frame_interpolation(void);

namespace {
// tmp/probe (GAME-CHANGES "High-Hz camera"): per user, the velocity of the unit the camera follows at the last two
// ticks (following_camera_display_velocity).
struct s_following_camera_velocity
{
    bool valid;                 // false: nothing recorded
    long time;                  // the game time of current
    long unit_index;
    real_vector3d previous;     // the unit's velocity at the tick before
    real_vector3d current;      // and at this tick
};
s_following_camera_velocity g_following_camera_velocities[4]; // zero (.bss): nothing recorded
}

// tmp/probe (GAME-CHANGES "High-Hz camera"): the velocity the acceleration offset follows (camera_acceleration). update
// runs every main-loop pass and moves m_acceleration_offset toward a target made from the unit's velocity, which
// changes only on ticks: with frames drawn between ticks the target jumps at every tick and the offset, chasing it at
// its rate, zigzags 3-5 mm about its path once a tick (a 30 Hz shake of a Banshee's or Chopper's camera at 240 Hz).
// With frames between ticks drawn interpolated, the target follows the velocity as interpolated for the frame (the
// previous tick's and this tick's, by the tick's leftover: the time the frame shows the vehicle at), so it moves
// smoothly; at HALO3_FPS=30 it is the console's. The command's own velocity (the observer's) is unchanged.
static void following_camera_display_velocity(long user_index, long unit_index, const real_vector3d *velocity,
    real_vector3d *result)
{
    *result = *velocity;
    if (user_index < 0 || user_index >= 4 || port_d3d_frame_interpolation() == 0 || game_time_globals == 0 ||
        !game_time_globals->initialized)
        return;
    s_following_camera_velocity *entry = &g_following_camera_velocities[user_index];
    const long time = game_time_globals->time;
    if (!entry->valid || entry->unit_index != unit_index || time < entry->time) {
        // another unit, or game time went back (a revert, a new map): nothing to blend from
        entry->valid = true;
        entry->unit_index = unit_index;
        entry->time = time;
        entry->previous = *velocity;
        entry->current = *velocity;
        return;
    }
    if (time != entry->time) {
        // a new tick; after more than one in a pass (a stall) the velocity before it is not known
        entry->previous = time - entry->time == 1 ? entry->current : *velocity;
        entry->current = *velocity;
        entry->time = time;
    }
    float t = game_time_globals->leftover_ticks;
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    result->i = entry->previous.i + (entry->current.i - entry->previous.i) * t;
    result->j = entry->previous.j + (entry->current.j - entry->previous.j) * t;
    result->k = entry->previous.k + (entry->current.k - entry->previous.k) * t;
}

// tmp/probe (GAME-CHANGES "High-Hz camera"): the offset the following camera of a user's director added to its
// command's position (world space; update moves it every main-loop pass), for the render-side interpolation
// (tmp/probe/extra/high_hz_interpolation.cpp, camera_anchor), which blends only the tick-driven rest. False when the
// director's camera is another. The observer has a valid result for a user only from the commands of that user's
// director's camera, so the director has made its camera.
bool following_camera_get_user_acceleration_offset(long user_index, real_vector3d *offset)
{
    if (tls_director_globals() == 0)
        return false;
    c_director *director = director_get(user_index);
    const c_camera *camera = director != 0 ? director->get_camera() : 0;
    if (camera == 0 || camera->get_type() != _camera_mode_following)
        return false;
    *offset = *static_cast<const c_following_camera *>(camera)->get_acceleration_offset();
    return true;
}

// The vehicle-relative pitch range player_control_modify_desired_angles keeps a user's look in: when the camera of
// the unit the user's unit rides (unit_get_camera_info: a vehicle seat) has a pitch range and not flag 1, the look is
// clamped to it in that unit's frame (object_get_orientation) every main-loop pass. That unit and the range, for the
// first-person or following camera of the user's director (whose forward is the look); false otherwise. Render-side
// (tmp/probe/extra/high_hz_interpolation.cpp, vehicle_pitch_range_turn): the frame is a tick pose, so a look held at
// the limit of a tilting vehicle follows it once a tick.
bool player_look_get_user_vehicle_pitch_range(long user_index, long *vehicle_index, real_bounds *range)
{
    if (tls_director_globals() == 0)
        return false;
    c_director *director = director_get(user_index);
    const c_camera *camera = director != 0 ? director->get_camera() : 0;
    if (camera == 0 || (camera->get_type() != _camera_mode_following && camera->get_type() != _camera_mode_first_person))
        return false;
    const long unit_index = camera->get_target();
    if (unit_index == -1 || object_try_and_get_and_verify_type(unit_index, _object_mask_unit) == 0)
        return false;
    s_unit_camera_info info;
    unit_get_camera_info(unit_index, &info);
    if (info.unit_camera == 0 || (info.unit_camera->flags & FLAG(_unit_camera_flag_pitch_bounds_in_absolute_space)) != 0 || info.unit_index == unit_index ||
        (info.unit_camera->pitch_range.upper == 0.0f && info.unit_camera->pitch_range.lower == 0.0f))
        return false;
    *vehicle_index = info.unit_index;
    *range = info.unit_camera->pitch_range;
    return true;
}
#endif

static __forceinline float following_camera_sine(float angle)
{
    return (float)sin((double)angle);
}

// @address 0x2a6770 ?update@c_following_camera@@UAAXJMPAUs_observer_command@@@Z
void c_following_camera::update(long user_index, float seconds, s_observer_command *result)
{
    if (m_target_object_index == -1)
        return;
    long controller_unit = -1;
    if (user_index != -1)
        controller_unit = tls_player_mapping_globals()->output_user_unit_mapping[user_index];
    s_unit_camera_info camera_info;
    real_euler_angles2d angles;
    real_vector3d forward;
    real_vector3d offset;
    if (m_target_object_index == controller_unit)
    {
        unit_get_camera_info(following_camera_player_state(user_index)->unit_index, &camera_info);
        angles = following_camera_player_state(user_index)->output.desired_angles;
        object_header_datum *header = object_header_get(m_target_object_index);
        if (header->object_type == _object_type_biped)
        {
            biped_datum *biped = OBJECT_GET(m_target_object_index, biped_datum, _object_mask_unit);
            float scale =
                TAG_GET('bipd', biped_definition, biped->object.definition_index)->root_offset_camera_scale;
            camera_info.unit_origin.x += biped->biped.root_offset.x * scale;
            camera_info.unit_origin.y += biped->biped.root_offset.y * scale;
            camera_info.unit_origin.z += biped->biped.root_offset.z * scale;
        }
    }
    else
    {
        unit_get_camera_info(m_target_object_index, &camera_info);
        forward = OBJECT_GET(camera_info.unit_index, unit_datum, _object_mask_unit)->unit.aiming_vector;
        euler_angles2d_from_vector3d(&angles, &forward);
    }
    bool variable_up = false;
    bool fixed_yaw = false;
    result->horizontal_field_of_view = k_default_horizontal_field_of_view;
    result->focus_position = camera_info.unit_origin;
    result->timer = 0.0f;
    result->flags = 0;
    result->horizontal_field_of_view = cortana_effect_get_fov_scale() * result->horizontal_field_of_view;
    // PC: the Field of View setting (camera/camera_field_of_view_setting.h), in the third-person vehicle view too.
    result->horizontal_field_of_view *= camera_field_of_view_setting_scale();
    result->horizontal_field_of_view = PIN(result->horizontal_field_of_view, k_following_camera_fov_min, k_following_camera_fov_max);
    result->flags |= FLAG(_observer_command_can_modify_fov_bit);
    if (camera_info.unit_index != m_last_unit_index || camera_info.seat_index != m_seat_index)
    {
        float timer = result->timer;
        if (timer < 0.5f)
            timer = 0.5f;
        result->timer = timer;
    }
    m_seat_index = camera_info.seat_index;
    m_last_unit_index = camera_info.unit_index;
    if (camera_info.seat_index != -1)
    {
        long parent = m_target_object_index;
        long ultimate = -1;
        if (parent != -1)
        {
            do
            {
                ultimate = parent;
                parent = object_get(parent)->parent_object_index;
            } while (parent != -1);
        }
        result->collision_ignore_objects[0] = ultimate;
        result->collision_ignore_objects_count = 1;
        result->flags |= FLAG(_observer_command_has_collision_ignore_objects_bit);
    }
    if (camera_info.unit_camera)
    {
        unit_datum *unit = OBJECT_GET(camera_info.unit_index, unit_datum, _object_mask_unit);
        if (mover_has_variable_camera_up(camera_info.unit_index))
            variable_up = true;
        if (TEST_BIT(1 << object_header_get(camera_info.unit_index)->object_type, _object_type_vehicle))
            fixed_yaw = following_camera_vehicle_has_fixed_camera_yaw(camera_info.unit_index);
        bool crouching = (unit->unit.control_flags & FLAG(_unit_control_crouch_modifier_bit)) != 0 || (unit->unit.control_flags & FLAG(_unit_control_jump_bit)) != 0;
        if (crouching != m_crouched)
        {
            float value = result->parameter_timers[_observer_focus_offset];
            result->parameter_flags[_observer_focus_offset] = FLAG(_observer_time_valid_bit);
            if (value < 0.5f)
                value = 0.5f;
            result->parameter_timers[_observer_focus_offset] = value;
            m_crouched = crouching;
        }
        bool tight = following_camera_unit_desires_tight_camera_track(camera_info.unit_index);
        if (tight != m_prefer_tight)
        {
            float timer = result->timer;
            float half = 0.5f;
            if (timer >= half)
                half = timer;
            result->timer = half;
            m_prefer_tight = tight;
        }
        float pitch = PIN(m_facing_offset_pitch + angles.pitch, -1.5707964f, 1.5707964f);
        float t = compute_t_from_pitch(camera_info.unit_camera, pitch, tight);
        camera_track_splut(camera_info.unit_camera, t, &forward, &offset, tight);
        angles.yaw = m_facing_offset_yaw + angles.yaw;
        angles.pitch = pitch;
        if (variable_up)
            player_build_aiming_vector_from_facing(unit->unit.player_index, &angles, &result->forward);
        else
            vector3d_from_euler_angles2d(&result->forward, &angles);
        if (fixed_yaw)
        {
            real_euler_angles2d unit_angles;
            euler_angles2d_from_vector3d(&angles, &result->forward);
            euler_angles2d_from_vector3d(&unit_angles, &unit->object.forward);
            angles.yaw = unit_angles.yaw;
            vector3d_from_euler_angles2d(&result->forward, &angles);
        }
        result->focus_distance = sqrtf(offset.i * offset.i + offset.j * offset.j + offset.k * offset.k);
        result->focus_offset.x = (result->focus_distance * cosine(pitch) + offset.i) * m_distance_scale;
        result->focus_offset.y = -(m_distance_scale * offset.j);
        result->focus_offset.z = (result->focus_distance * following_camera_sine(pitch) + offset.k) * m_distance_scale;
        object_get_velocities(camera_info.unit_index, &result->focus_velocity, 0);
        result->flags |= FLAG(_observer_command_valid_bit);
        if (variable_up)
        {
            real_vector3d left;
            object_get_orientation(camera_info.unit_index, &forward, &offset);
            cross_product3d(&offset, &result->forward, &left);
            cross_product3d(&result->forward, &left, &result->up);
            normalize3d(&result->up);
            result->flags |= FLAG(_observer_command_variable_up_bit);
        }
        else
        {
            generate_up_vector3d(&result->forward, &result->up);
        }
    }
    if (camera_info.unit_index != -1 && camera_info.unit_camera && camera_info.unit_camera->unit_camera_acceleration_block.count())
    {
        real_vector3d *offset_vector = &m_acceleration_offset;
#if !defined(_XBOX) || defined(__clang__)
        real_vector3d velocity;
        following_camera_display_velocity(user_index, camera_info.unit_index, &result->focus_velocity, &velocity);
        following_camera_update_acceleration(seconds, offset_vector, &result->forward, &result->up, &velocity,
            camera_info.unit_camera->unit_camera_acceleration_block.begin());
#else
        following_camera_update_acceleration(seconds, offset_vector, &result->forward, &result->up, &result->focus_velocity,
            camera_info.unit_camera->unit_camera_acceleration_block.begin());
#endif
        point_from_line3d(&result->focus_position, offset_vector, 1.0f, &result->focus_position);
    }
    if (camera_info.unit_index != -1)
    {
        long object_index = camera_info.unit_index;
        long ultimate;
        do {
            ultimate = object_index;
            object_index = object_get(object_index)->parent_object_index;
        } while (object_index != -1);
        object_get_center_of_mass(ultimate, &result->safe_position);
        result->flags |= FLAG(_observer_command_has_safe_position_bit);
        if (game_is_playback() && tls_game_globals()->options.game_mode == _game_mode_multiplayer && saved_film_manager_globals.playback_game_speed == 1.0f)
        {
            if (m_target_object_index != -1 && ((1 << object_header_get(m_target_object_index)->object_type) & _object_mask_unit) != 0 && !saved_film_director_unit_is_film_recorder(m_target_object_index))
            {
                result->parameter_flags[_observer_orientation] = FLAG(_observer_time_valid_bit);
                result->parameter_timers[_observer_orientation] = 0.05f;
                result->timer += 0.05f;
            }
        }
    }
    observer_validate_camera_command(result);
}
