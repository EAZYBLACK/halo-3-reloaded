// objectslibxbox/giant_scarab_motor_program.obj: from the records 0xdc250 0x3932f0 0x393350 0x393460 0x393740 0x393968 0x393a50 0x393b70 0x3944e8 0x394980
// @flags /TP /O2 /Oc
#include "animations/animation_id.h"
#include "animations/animation_state_change_settings.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "game/game_globals_storage.h"
#include "objects/object_datum.h"
#include "units/motor_program_state.h"
#include "animations/animation_control_data.h"
// @address 0x3a9210 ?giant_scarab_activate@@YA_NJ@Z
// @address 0x3a9270 giant_handle_buckling_desire
// @address 0x3a9888 giant_exit_buckle
// @address 0x3132f0 ?snap_to_position@c_mixing_board_slider@@QAAXM@Z
// @address 0xec0a0 ?set_defaults@s_animation_control_data@@QAAXXZ
// @address 0x7bd4a0 ?g_mixing_board_definition_list@@3PAVc_mixing_board_definition@@A
#include "cseries/cseries.h"
#include "math/real_math.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "objects/damage.h"
#include "units/giants.h"
#include "motor/giant_scarab_motor_program.h"
#include "motor/state_change_flag_bits_types.h"
#include "units/slider_movement_pattern_types.h"
#include "motor/mixing_board_component_types.h"
#include "units/slider_target_position_types.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "animations/animation_manager.h"
#include "units/motor_task.h"
#include "units/unit_types.h"
#include "units/giant_datum.h"
#include "animations/mixing_board/animation_manager_mixing_board.h"
#include "units/giant_definitions.h"
#include "tag_files/string_ids.h"

struct s_giant_scarab_motor_state : c_motor_program_state
{
    bool active;
};

struct s_giant_locomotion_cycle
{
    long state_animation;
    long primary_blend;
    long secondary_blend;
    float primary_blend_weight;
    float secondary_blend_weight;
    long animation_flags;
    long playback_flags;
    long unused;
};
struct s_giant_locomotion_tag_instance
{
    long group;
    giant_definition *definition;
};

bool giant_scarab_activate(long giant_index)
{
    unit_datum *giant = (unit_datum *)object_get_and_verify_type(giant_index, NONE);
    s_giant_scarab_motor_state *motor = (s_giant_scarab_motor_state *)((char *)giant + giant->unit.motor_state.offset);
    giant_setup_foot_tracking_data(giant_index);
    motor->active = false;
    return true;
}

template float t_short_fixed<13>::export_real() const;

// @address 0x7bd824 k_mixing_board_slider_targets

// @address 0xec0a0 ?set_defaults@s_animation_control_data@@QAAXXZ
// match: 0x3a9270: inline lets giant_handle_buckling_desire inline set_defaults; out of line the r30/r31 saves and 0x70 frame drop to 0x60
#if defined(_XBOX) && !defined(__clang__)
inline void s_animation_control_data::set_defaults()
#else
void s_animation_control_data::set_defaults()
#endif
{
    mode_desired = _string_id_global__current;
    state_desired = _string_id_global__idle;
    state_is_urgent = false;
    crouching = false;
    animation_flags = 0;
    playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
    for (int i = 0; i < 2; i++)
    {
        blend_state[i] = -1;
        blend_weight[i] = 0.0f;
    }
}

static __forceinline giant_datum *giant_scarab_motor_get(long object_index)
{
    return (giant_datum *)object_get_and_verify_type(object_index, NONE);
}

extern "C" void giant_exit_buckle(long giant_index, s_animation_control_data *animation_control)
{
    giant_datum *giant = (giant_datum *)object_get_and_verify_type(giant_index, NONE);
    c_animation_manager *unit = (c_animation_manager *)((char *)giant + giant->object.animation.offset);
    unit->get_mixing_board_slider(_giant_slider_buckle)->snap_to_position(1.0f);
    giant->motor_flags.clear(k_giant_buckle_rotation_bit);
    giant->buckling_state = k_giant_buckle_state_none;
    (animation_control)->set_defaults();
    animation_control->state_desired = _string_id_global__idle;
    animation_control->animation_flags = (FLAG(_stop_current_animation) | FLAG(_disable_analog_blending) | FLAG(_disable_transitions));
    animation_control->playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_loop_bit) | FLAG(_animation_playback_allow_random_start) |
            FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
    ::object_damage_handle_resurrection(giant_index);
}

extern "C" bool giant_handle_buckling_desire(long giant_index, s_animation_control_data *animation_control)
{
    bool result = false;
    giant_datum *giant = giant_scarab_motor_get(giant_index);
    s_giant_scarab_anim *anim = (s_giant_scarab_anim *)&giant->buckling_type;
    if (anim->count == 0 && giant->motor_flags.test(k_giant_waiting_to_buckle))
    {
        giant->motor_flags.clear(k_giant_waiting_to_buckle);
        anim->index = 0;
        if (giant->motor_flags.test(k_giant_buckle_death_bit))
            anim->index = 2;
        else if (giant->motor_flags.test(k_giant_buckle_crouch_bit))
            anim->index = 1;
        giant_datum *giant2 = giant_scarab_motor_get(giant_index);
        TAG_POINTER(giant_buckle_parameters) *const &anims_addr =
            &TAG_GET('gint', giant_definition, giant2->object.definition_index)->buckle_settings;
        giant_buckle_parameters *entry = &(*anims_addr)[giant2->buckling_type];
        if (entry)
        {
            (animation_control)->set_defaults();
            result = true;
            animation_control->state_desired = entry->buckle_animation;
            animation_control->animation_flags = (FLAG(_stop_current_animation) | FLAG(_disable_analog_blending) | FLAG(_disable_transitions));
            animation_control->playback_flags = (FLAG(_animation_playback_allow_random_variation) | FLAG(_animation_playback_force_subframe_interpolation));
        }
    }
    return result;
}

static __forceinline giant_definition *giant_locomotion_tag_definition(long index)
{
    return TAG_GET('gint', giant_definition, index);
}
static __forceinline bool giant_locomotion_is_locomotion(long state)
{
    bool result = false;
    switch (state)
    {
    case _string_id_global__move_front:
    case _string_id_global__move_back:
    case _string_id_global__move_left:
    case _string_id_global__move_right:
    case _string_id_global__turn_left_45:
    case _string_id_global__turn_right_45:
    case _string_id_global__move_front_turn_left_45:
    case _string_id_global__move_front_turn_right_45:
    case _string_id_global__move_back_turn_left_45:
    case _string_id_global__move_back_turn_right_45:
    case _string_id_global__move_left_turn_left_45:
    case _string_id_global__move_left_turn_right_45:
    case _string_id_global__move_right_turn_left_45:
    case _string_id_global__move_right_turn_right_45:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    return result;
}
static __forceinline bool giant_locomotion_use_channel(c_animation_manager *m)
{
    bool use_channel = true;
    bool channel_ready = m->m_state_channel.m_initialized && m->m_state_channel.m_graph_index != -1
        && (unsigned short)m->m_state_channel.m_animation_id.m_index < 0x8000;
    if (channel_ready)
        use_channel = ((_rotl(m->m_state_channel.m_state_flags.get_unsafe(), 32 - _animation_state_reached_last_frame_bit) & 1) != 0);
    return use_channel;
}
static __forceinline bool giant_locomotion_channel_valid(const c_animation_manager *m)
{
    return m->m_state_channel.m_initialized && m->m_state_channel.m_graph_index != -1 && m->m_state_channel.m_animation_id.m_index >= 0;
}
static __forceinline float giant_locomotion_authored_duration(const c_animation_manager *m)
{
    float result = 0.0f;
    if (giant_locomotion_channel_valid(m))
        result = ((const c_channel_base *)m)->get_authored_duration();
    return result;
}

// @address 0x3a9660 ?giant_update_movement_speed@@YA_NJ@Z
bool giant_update_movement_speed(long giant_index)
{
    giant_datum *g = giant_scarab_motor_get(giant_index);
    giant_definition *definition = giant_locomotion_tag_definition(g->object.definition_index);
    c_animation_manager *m = (c_animation_manager *)((char *)g + g->object.animation.offset);
    c_mixing_board_slider *s = m->get_mixing_board_slider(_giant_slider_speed);
    long state = m->m_goal_settings.state;
    bool result = false;
    if (giant_locomotion_is_locomotion(state) && !((const c_animation_manager *)m)->state_channel_finished())
    {
        result = true;
        s_giant_locomotion_cycle c;
        if (giant_build_locomotion_cycle(giant_index, &c) && c.state_animation == state && !(g->flags & FLAG(k_giant_waiting_to_buckle)))
        {
            if (s->m_slider_target.get() != _slider_target_on)
            {
                float time = MAX(definition->acceleration_time, 0.0001f);
                s->move_to_target(_slider_target_on, _movement_pattern_linear, time);
            }
        }
        else if (s->m_slider_target.get() != _slider_target_off)
        {
            float remaining = giant_locomotion_authored_duration(m) - ((const c_animation_manager *)m)->get_authored_state_time();
            float time = MAX(definition->deceleration_time, 0.0001f);
            if (remaining <= time)
            {
                time = MAX(remaining, 0.001f);
                s->move_to_target(_slider_target_off, _movement_pattern_linear, time);
            }
        }
    }
    return result;
}

static __forceinline real_vector2d *giant_cycle_scale(const real_vector2d *v, float scale, real_vector2d *result)
{
    result->i = v->i * scale;
    result->j = v->j * scale;
    return result;
}
static __forceinline float giant_cycle_normalize(real_vector2d *v)
{
    float length = sqrtf(magnitude_squared2d(v));
    if (fabsf(length - 0.0f) < 0.0001f)
        length = 0.0f;
    else
        giant_cycle_scale(v, 1.0f / length, v);
    return length;
}
// @address 0x3a9380 ?giant_build_locomotion_cycle@@YA_NJPAUs_giant_locomotion_cycle@@@Z
bool giant_build_locomotion_cycle(long giant_index, s_giant_locomotion_cycle *locomotion_cycle)
{
    unit_datum *giant = (unit_datum *)object_get_and_verify_type(giant_index, NONE);
    bool result = false;
    long state = _string_id_global__move_front, right = _string_id_global__move_front_turn_right_45, left = _string_id_global__move_front_turn_left_45;
    float movement = 0.0f, turning = 0.0f;
    long primary = _string_id_global__turn_right_45, secondary = _string_id_global__move_front_turn_right_45;
    float forward_amount = MAX(fabsf(giant->unit.throttle.i), 0.0f);
    float side_amount = MAX(fabsf(giant->unit.throttle.j), 0.0f);
    if (forward_amount >= side_amount)
    {
        movement = forward_amount;
        if (giant->unit.throttle.i >= 0.0f) { state = _string_id_global__move_front; right = _string_id_global__move_front_turn_right_45; left = _string_id_global__move_front_turn_left_45; }
        else { state = _string_id_global__move_back; right = _string_id_global__move_back_turn_right_45; left = _string_id_global__move_back_turn_left_45; }
    }
    else
    {
        movement = side_amount;
        if (giant->unit.throttle.j <= 0.0f) { state = _string_id_global__move_right; right = _string_id_global__move_right_turn_right_45; left = _string_id_global__move_right_turn_left_45; }
        else { state = _string_id_global__move_left; right = _string_id_global__move_left_turn_right_45; left = _string_id_global__move_left_turn_left_45; }
    }
    real_vector2d forward = { giant->object.forward.i, giant->object.forward.j };
    real_vector2d aiming = { giant->unit.desired_facing_vector.i, giant->unit.desired_facing_vector.j };
    giant_cycle_normalize(&forward);
    giant_cycle_normalize(&aiming);
    float angle = signed_angle_between_vectors2d(&forward, &aiming) * 57.29578f;
    angle = PIN(angle, -45.0f, 45.0f);
    turning = MAX(fabsf(angle / 45.0f), 0.0f);
    if (angle > 0.0f) { primary = _string_id_global__turn_left_45; secondary = left; }
    else { primary = _string_id_global__turn_right_45; secondary = right; }
    float threshold = 0.8f;
    if (giant->unit.control_flags & FLAG(_unit_control_exact_facing_bit)) threshold = 0.35f;
    if (movement >= 0.2f || turning >= threshold)
    {
        real_vector3d weights;
        if ((1.0f - movement) + turning <= 1.0f)
        {
            primary = state;
            weights.j = 0.5f * turning;
            weights.k = 0.5f * MAX(1.0f - movement, 0.0f);
            weights.i = MAX(0.5f - weights.j - weights.k, 0.0f);
        }
        else
        {
            weights.j = 0.5f * movement;
            weights.k = 0.5f * MAX(1.0f - turning, 0.0f);
            weights.i = MAX(0.5f - weights.j - weights.k, 0.0f);
        }
        float total = weights.i + weights.j + weights.k;
        if (total > 0.0f)
            scale_vector3d(&weights, 1.0f / total, &weights);
        locomotion_cycle->primary_blend_weight = weights.j;
        locomotion_cycle->secondary_blend_weight = weights.k;
        locomotion_cycle->state_animation = primary;
        locomotion_cycle->primary_blend = secondary;
        locomotion_cycle->animation_flags = (FLAG(_stop_current_animation) | FLAG(_disable_analog_blending) | FLAG(_disable_transitions));
        locomotion_cycle->playback_flags = 31;
        locomotion_cycle->secondary_blend = _string_id_global__stationary_march;
        result = true;
    }
    return result;
}

// @address 0x3a9970 giant_update_buckle_animation_frame
extern "C" void giant_update_buckle_animation_frame(
    long giant_index, giant_datum *giant, t_short_fixed<13> *buckle_slider, c_animation_manager *animation_manager, bool snap_to_position)
{
    c_animation_channel *channel = &animation_manager->m_state_channel;
    t_short_fixed<13> weight_value = *buckle_slider;
    float playback_ratio = giant->buckling_depth * weight_value.export_real();
    if (snap_to_position)
    {
        if (channel->valid())
        {
            channel->set_frame_position_from_playback_ratio(playback_ratio);
            return;
        }
    }
    else if (channel->valid())
    {
        channel->update_to_playback_ratio(playback_ratio, animation_manager, object_animation_callback, giant_index);
    }
}

static __forceinline short giant_scarab_game_difficulty_level_get()
{
    return tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

static __forceinline giant_buckle_parameters *giant_scarab_get_variant(long object_index)
{
    giant_datum *giant = giant_scarab_motor_get(object_index);
    giant_definition *definition = TAG_GET('gint', giant_definition, giant->object.definition_index);
    TAG_POINTER(giant_buckle_parameters) *const &animations = &definition->buckle_settings;
    return &(*animations)[giant->buckling_type];
}

// @address 0x3a9a90 ?giant_update_buckling_state@@YA_NJPAUs_animation_control_data@@@Z
bool giant_update_buckling_state(long giant_index, s_animation_control_data *animation_control)
{
    bool result = false;
    giant_datum *giant = giant_scarab_motor_get(giant_index);
    if (giant->motor_flags.test(k_giant_buckle_death_bit) && giant->buckling_type != 2)
    {
        giant->motor_flags.clear(k_giant_buckle_rotation_bit);
        giant->buckling_state = k_giant_buckle_state_none;
        if (!giant_handle_buckling_desire(giant_index, animation_control))
            giant_exit_buckle(giant_index, animation_control);
        object_start_interpolation(giant_index, 0.5f);
        result = true;
    }

    giant_buckle_parameters *variant = giant_scarab_get_variant(giant_index);
    if (variant)
    {
        c_animation_manager *manager = (c_animation_manager *)((char *)giant + giant->object.animation.offset);
        long state_name = manager->get_state_name();
        bool settled = fabsf(variant->buckle_gravity_scale) >= 0.0001f;
        if (state_name == variant->buckle_animation)
        {
            short difficulty = PIN(giant_scarab_game_difficulty_level_get(), _campaign_difficulty_level_easy, _campaign_difficulty_level_impossible);
            float buckle_duration = variant->buckle_lower_time;
            float rise_duration = variant->buckle_raise_time;
            float buckled_duration = variant->buckle_pause_time[difficulty];
            c_mixing_board_slider *slider = manager->get_mixing_board_slider(_giant_slider_buckle);
            result = true;
            animation_control->state_desired = _string_id_global__current;
            if (giant->buckling_state == k_giant_buckle_state_none)
            {
                giant->buckling_state = k_giant_buckle_state_descending;
                giant_setup_buckling_parameters(giant_index);
                slider->snap_to_target(_slider_target_off);
                if (!(fabsf(giant->buckling_slider_start) < k_real_epsilon))
                    slider->snap_to_position(giant->buckling_slider_start);
                if (!settled)
                    slider->move_to_target(_slider_target_on, (e_slider_movement_pattern)variant->buckle_lower_curve_type, buckle_duration);
                long impulse = variant->descending_overlay_animation;
                if (impulse != -1 && variant->descending_overlay_scale != 0.0f)
                {
                    c_animation_channel *channel = manager->get_mixing_board_animation_channel(3);
                    if (!channel->valid() || !channel->playing() || channel->m_impulse_name != impulse)
                        manager->setup_animation_channel_by_parallel_impulse(channel, _string_id_global__current, _string_id_global__current, impulse,
                            k_animation_playback_looping_flags | FLAG(_animation_playback_custom_animation_bit));
                    c_mixing_board_slider *impulse_slider = manager->get_mixing_board_slider(_giant_slider_buckle_overlay);
                    impulse_slider->snap_to_target(_slider_target_on);
                    impulse_slider->move_to_target(_slider_target_off, _movement_pattern_light_ease_out, buckle_duration);
                    manager->get_mixing_board_slider(_giant_slider_buckle_overlay_max)->snap_to_position(variant->descending_overlay_scale);
                    giant_update_buckle_animation_frame(giant_index, (giant_datum *)giant, &slider->m_value, manager, true);
                }
            }
            else if (giant->buckling_state == k_giant_buckle_state_descending)
            {
                bool finished = !slider->active();
                if (settled)
                    finished = fabsf(slider->get_value().export_real() - 1.0f) < 0.0001f;
                if (!finished)
                {
                    if (settled)
                    {
                        float tick_length = tls_game_time_globals()->tick_length;
                        float slider_value = slider->get_value().export_real();
                        float position = slider_value + giant->buckling_slider_velocity * tick_length;
                        giant->buckling_slider_velocity += giant->buckling_slider_acceleration * tick_length;
                        position = PIN(position, 0.0f, 1.0f);
                        slider->snap_to_position(position);
                    }
                    giant_update_buckle_animation_frame(giant_index, (giant_datum *)giant, &slider->m_value, manager, false);
                }
                else
                {
                    giant->buckling_state = k_giant_buckle_state_paused;
                    giant->buckling_timeout = buckled_duration;
                    giant_update_buckle_animation_frame(giant_index, (giant_datum *)giant, &slider->m_value, manager, false);
                    long impulse = variant->paused_overlay_animation;
                    if (impulse != -1 && variant->paused_overlay_scale != 0.0f)
                    {
                        c_animation_channel *channel = manager->get_mixing_board_animation_channel(3);
                        if (!channel->valid() || !channel->playing() || channel->m_impulse_name != impulse)
                            manager->setup_animation_channel_by_parallel_impulse(channel, _string_id_global__current, _string_id_global__current,
                                impulse, k_animation_playback_looping_flags | FLAG(_animation_playback_custom_animation_bit));
                        c_mixing_board_slider *impulse_slider = manager->get_mixing_board_slider(_giant_slider_buckle_overlay);
                        impulse_slider->snap_to_target(_slider_target_on);
                        impulse_slider->move_to_target(_slider_target_off, _movement_pattern_light_ease_out, buckled_duration);
                        manager->get_mixing_board_slider(_giant_slider_buckle_overlay_max)->snap_to_position(variant->paused_overlay_scale);
                    }
                    else
                    {
                        manager->get_mixing_board_animation_channel(3)->reset();
                    }
                }
            }
            else if (giant->buckling_state == k_giant_buckle_state_paused)
            {
                if (slider->active())
                    object_start_interpolation(giant_index, 0.5f);
                if (giant->buckling_type == 2)
                {
                    giant->buckling_state = k_giant_buckle_state_dead;
                    manager->get_mixing_board_animation_channel(3)->reset();
                }
                else if (!((bool)(_rotl(giant->unit.unit_flags, 32 - _unit_crouching_bit) & 1)))
                {
                    giant->buckling_timeout -= tls_game_time_globals()->tick_length;
                    if (giant->buckling_timeout < 0.0f)
                    {
                        giant->buckling_timeout = 0.0f;
                        slider->move_to_target(_slider_target_off, (e_slider_movement_pattern)variant->buckle_raise_curve_type, rise_duration);
                        giant->buckling_state = k_giant_buckle_state_ascending;
                        manager->get_mixing_board_animation_channel(3)->reset();
                    }
                }
            }
            else if (giant->buckling_state == k_giant_buckle_state_ascending)
            {
                if (slider->active())
                    giant_update_buckle_animation_frame(giant_index, (giant_datum *)giant, &slider->m_value, manager, false);
                else
                    giant_exit_buckle(giant_index, animation_control);
            }
            else
            {
                result = false;
                ((c_animation_manager *)manager)->m_flags |= FLAG(_animation_manager_pause_animation);
                giant->motor_flags.set(k_giant_dead_and_finished_animating_bit);
            }
        }
    }
    return result;
}

// @address 0x3aa8a0 ?giant_scarab_update@@YA_NJPAUs_animation_control_data@@@Z
bool giant_scarab_update(long giant_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    giant_datum *giant = (giant_datum *)object_get_and_verify_type(giant_index, NONE);
    giant_definition *definition = TAG_GET('gint', giant_definition, giant->object.definition_index);
    giant_update_animation_desires(giant_index, &control);
    c_animation_manager *unit = (c_animation_manager *)((char *)giant + giant->object.animation.offset);
    c_mixing_board_slider *slider = unit->get_mixing_board_slider(_giant_slider_speed);
    float position = slider->get_value().export_real();
    float playback_rate = position * (1.0f - definition->minimum_playback_scale) + definition->minimum_playback_scale;
    bool channel_valid = unit->m_state_channel.m_initialized != 0 && unit->m_state_channel.m_graph_index != -1
        && (unsigned short)unit->m_state_channel.m_animation_id.m_index < 0x8000;
    if (channel_valid)
        unit->m_state_channel.m_playback_speed = MAX(playback_rate, 0.0001f);
    bool result = giant_handle_motor_update(giant_index, true);
    if (control.mode_desired != _string_id_global__current || control.state_desired != _string_id_global__current)
    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        requested.goal_flags.clear();
        requested.transition_flags.clear();
        requested.state_flags.clear();
        motor_animation_build_state_change_settings_from_control_data(giant_index, &control, &requested, &settings);
        result = (0 != motor_task_execute_state_change_settings(giant_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
    }
    return result;
}

// @address 0x3aa408 ?giant_update_animation_desires@@YA_NJPAUs_animation_control_data@@@Z
bool giant_update_animation_desires(long giant_index, s_animation_control_data *animation_control)
{
    long locomotion_flags = FLAG(_stop_current_animation) | FLAG(_disable_analog_blending) | FLAG(_disable_transitions);
    long locomotion_playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_loop_bit) | FLAG(_animation_playback_allow_random_start) |
        FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
    animation_control->set_defaults();
    animation_control->state_desired = _string_id_global__current;
    animation_control->animation_flags = locomotion_flags;
    animation_control->playback_flags = locomotion_playback_flags;
    giant_datum *giant = giant_scarab_motor_get(giant_index);
    giant_definition *definition = giant_locomotion_tag_definition(giant->object.definition_index);
    c_animation_manager *manager = (c_animation_manager *)((char *)giant + giant->object.animation.offset);
    c_mixing_board_slider *slider = manager->get_mixing_board_slider(_giant_slider_speed);
    bool result;
    if (manager->m_goal_settings.state != _string_id_global__idle
        && ((!giant_locomotion_use_channel(manager) && !((const c_animation_manager *)manager)->state_channel_finished())
            || (unsigned short)giant->buckling_state != k_giant_buckle_state_none))
    {
        bool moving = giant_update_movement_speed(giant_index);
        result = (bool)(moving | giant_update_buckling_state(giant_index, animation_control));
    }
    else
    {
        animation_control->set_defaults();
        animation_control->state_desired = _string_id_global__idle;
        animation_control->animation_flags = locomotion_flags;
        animation_control->playback_flags = locomotion_playback_flags;
        {
            bool filled = false;
            if (!(giant->custom_animation_recovery_time > 0.0f) && !giant_handle_buckling_desire(giant_index, animation_control)
                && (unsigned short)giant->buckling_state == k_giant_buckle_state_none)
            {
                s_giant_locomotion_cycle cycle;
                if (giant_build_locomotion_cycle(giant_index, &cycle))
                {
                    animation_control->blend_weight[0] = cycle.primary_blend_weight;
                    animation_control->blend_weight[1] = cycle.secondary_blend_weight;
                    animation_control->animation_flags = cycle.animation_flags;
                    animation_control->playback_flags = cycle.playback_flags;
                    animation_control->state_desired = cycle.state_animation;
                    animation_control->blend_state[0] = cycle.primary_blend;
                    animation_control->blend_state[1] = cycle.secondary_blend;
                    filled = true;
                }
            }
            if (filled)
            {
                float time = MAX(definition->acceleration_time, 0.0001f);
                slider->move_to_target(_slider_target_on, _movement_pattern_linear, time);
            }
            else
            {
                slider->snap_to_target(_slider_target_on);
            }
        }
        result = true;
    }
    giant_datum *giant2 = giant_scarab_motor_get(giant_index);
    if (((giant2->flags & FLAG(k_giant_waiting_to_buckle)) != 0) && (((_rotl(giant->flags, 32 - k_giant_buckle_crouch_bit) & 1) == 0)))
    {
        c_animation_channel *channel = ((const c_animation_manager *)manager)->get_mixing_board_animation_channel(3);
        bool channel_ready = channel->m_initialized != 0 && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
        if (!channel_ready || !channel->playing())
        {
            giant_definition *scarab_definition = TAG_GET('gint', giant_definition, giant2->object.definition_index);
            TAG_POINTER(giant_buckle_parameters) *const &animations = &scarab_definition->buckle_settings;
            giant_buckle_parameters *entry = &(*animations)[giant2->buckling_type];
            if (entry != 0)
            {
                long impulse = entry->descending_overlay_animation;
                if (impulse != -1 && !(entry->descending_overlay_scale <= 0.0f) &&
                    ((const c_animation_manager *)manager)->setup_animation_channel_by_parallel_impulse(
                        channel, _string_id_global__current, _string_id_global__current, impulse, k_animation_playback_looping_flags | FLAG(_animation_playback_custom_animation_bit)))
                {
                    float authored = 0.0f;
                    bool channel_valid = manager->m_state_channel.m_initialized && manager->m_state_channel.m_graph_index != -1
                        && (unsigned short)manager->m_state_channel.m_animation_id.m_index < 0x8000;
                    if (channel_valid)
                        authored = ((const c_channel_base *)manager)->get_authored_duration();
                    float state_time = ((const c_animation_manager *)manager)->get_authored_state_time();
                    float remaining = authored - state_time;
                    c_mixing_board_slider *duration_slider = manager->get_mixing_board_slider(_giant_slider_buckle_overlay);
                    duration_slider->snap_to_target(_slider_target_off);
                    duration_slider->move_to_target(_slider_target_on, _movement_pattern_light_ease_out, remaining);
                    manager->get_mixing_board_slider(_giant_slider_buckle_overlay_max)->snap_to_position(entry->descending_overlay_scale);
                }
            }
        }
    }
    return result;
}
