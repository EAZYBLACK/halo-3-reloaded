// blamlibxbox/mixing_board_slider.obj: from the records 0xd7278 0xdbed0 0xdbf90 0xf0868 0x2fd460 0x708ff8 0x70c110
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include "cseries/cseries.h"
// @address 0xebd20 ?move_to_target@c_mixing_board_slider@@QAAXW4e_slider_target_positions@@W4e_slider_movement_pattern@@M@Z
// @address 0xebde0 ?move_to_target@c_mixing_board_slider@@QAAXW4e_slider_target_positions@@W4e_slider_movement_pattern@@V?$t_short_fixed@$07@@@Z
// @address 0x100730 ?export_real@?$t_short_fixed@$07@@QBAMXZ
// @address 0x3132f0 ?snap_to_position@c_mixing_board_slider@@QAAXM@Z

#include "animations/mixing_board/mixing_board_slider.h"
#include "units/slider_movement_pattern_types.h"
#include "memory/tls_globals.h"
#include "units/slider_target_position_types.h"
#include "animations/mixing_board/mixing_board_slider_types.h"


template<typename t_type> inline t_type const &mixing_board_slider_min(t_type const &a, t_type const &b)
{
    return a > b ? b : a;
}
inline float clamp_to_unit_space(float input)
{
    return MIN(MAX(input, 0.0f), 1.0f);
}

// 0xdbed0
void c_mixing_board_slider::move_to_target(e_slider_target_positions target_position, e_slider_movement_pattern movement_pattern, float seconds)
{
    t_short_fixed<8> scaled;
    movement_pattern = (e_slider_movement_pattern)PIN(movement_pattern, 0, 6);
    seconds = PIN(seconds, 0.0f, 127.0f);
    if ((g_short_fixed_8_scale_initialized & 1) == 0)
    {
        g_short_fixed_8_scale_initialized |= 1;
        g_short_fixed_8_scale = literal_256_0f;
    }
    scaled.m_value = (short)(g_short_fixed_8_scale * seconds);
    move_to_target(target_position, movement_pattern, scaled);
}

// 0xdbf90
void c_mixing_board_slider::move_to_target(e_slider_target_positions target_position, e_slider_movement_pattern movement_pattern, t_short_fixed<8> duration)
{
    c_mixing_board_slider *slider = this;
    movement_pattern = (e_slider_movement_pattern)PIN(movement_pattern, 0, 6);
    if (target_position == slider->m_slider_target && movement_pattern == slider->m_slider_pattern)
    {
        slider->m_seconds_remaining = slider->m_seconds_remaining > duration ? duration : slider->m_seconds_remaining;
    }
    else
    {
        slider->m_slider_target = target_position;
        slider->m_slider_pattern = movement_pattern;
        slider->m_total_seconds = duration;
        slider->m_seconds_remaining = duration;
        slider->m_starting_value = slider->m_value;
    }
}

// 0xf0868
template float t_short_fixed<8>::export_real() const;

void c_mixing_board_slider::snap_to_position(float position)
{
    freeze();
    position = clamp_to_unit_space(position);
    m_value.import_real(position);
}

// @address 0x7bd824 k_mixing_board_slider_targets
// @address 0x71f1f8 ??__Ek_mixing_board_slider_targets@@YAXXZ

static __forceinline float mixing_board_slider_seconds_per_tick()
{
    return tls_game_time_globals()->tick_length;
}

static __forceinline void mixing_board_slider_import_duration(t_short_fixed<8> *duration, float value)
{
    if ((g_short_fixed_8_scale_initialized & 1) == 0)
    {
        g_short_fixed_8_scale_initialized |= 1;
        g_short_fixed_8_scale = literal_256_0f;
    }
    duration->m_value = (short)(g_short_fixed_8_scale * value);
}

// match: 0xe70c8: precise keeps the case-1..6 easing fmuls+fadds chains split (xdk c2 fuses them into fmadds)
#pragma float_control(precise, on, push)
static __forceinline float evaluate_slider_movement_pattern(float fraction, e_slider_movement_pattern movement_pattern)
{
    fraction = PIN(fraction, 0.0001f, 1.0f);
    switch (movement_pattern)
    {
    case _movement_pattern_linear:
        break;
    case _movement_pattern_light_ease_in:
        fraction = (1.0f - fraction) * fraction + fraction;
        break;
    case _movement_pattern_full_ease_in:
        fraction = (1.0f - fraction) * fraction * fraction + fraction;
        break;
    case _movement_pattern_light_ease_out:
        fraction = fraction * fraction;
        break;
    case _movement_pattern_full_ease_out:
        fraction = fraction * fraction * fraction;
        break;
    case _movement_pattern_light_ease_in_and_out:
        if (fraction < 0.5f)
        {
            float t = fraction * 2.0f;
            fraction = t * t * t * 0.5f;
        }
        else
        {
            float t = (fraction - 0.5f) * 2.0f;
            fraction = ((1.0f - t) * t + t) * 0.5f + 0.5f;
        }
        break;
    case _movement_pattern_full_ease_in_and_out:
        if (fraction < 0.5f)
        {
            float t = fraction * 2.0f;
            fraction = t * t * 0.5f;
        }
        else
        {
            float t = (fraction - 0.5f) * 2.0f;
            fraction = ((1.0f - t) * t * t + t) * 0.5f + 0.5f;
        }
        break;
    default:
        // match: 0xe70c8: __assume(0) omits the movement_pattern range check before the easing jump table
        __assume(0);
    }
    return fraction;
}
// match: 0xe70c8: precise keeps the case-1..6 easing fmuls+fadds chains split (xdk c2 fuses them into fmadds)
#pragma float_control(pop)


__forceinline bool c_mixing_board_slider::update()
{
    unsigned char target_position = m_slider_target.m_storage;
    if (target_position != _slider_target_unspecified)
    {
        const t_short_fixed<13> &target_entry = k_mixing_board_slider_targets[target_position];
        t_short_fixed<13> target = target_entry;
        if (m_value.m_value != target.m_value)
        {
            if (m_total_seconds.m_value != 0)
            {
                t_short_fixed<8> tick;
                mixing_board_slider_import_duration(&tick, mixing_board_slider_seconds_per_tick());
                if (m_seconds_remaining > tick)
                {
                    float remaining = m_seconds_remaining.export_real();
                    remaining -= mixing_board_slider_seconds_per_tick();
                    float start = m_starting_value.export_real();
                    float distance = target.export_real() - start;
                    float fraction = 1.0f - remaining / m_total_seconds.export_real();
                    fraction = evaluate_slider_movement_pattern(fraction, m_slider_pattern);
                    short old_position = m_value.m_value;
                    float position = fraction * distance + start;
                    m_value.import_real(position);
                    short start_position = m_starting_value.m_value;
                    short lower = start_position > target.m_value ? target.m_value : start_position;
                    short upper = start_position > target.m_value ? start_position : target.m_value;
                    m_value.m_value = PIN(m_value.m_value, lower, upper);
                    mixing_board_slider_import_duration(&m_seconds_remaining, remaining);
                    if (m_value.m_value == old_position)
                    {
                        if (m_value.m_value < target.m_value)
                            m_value.m_value++;
                        else if (m_value.m_value > target.m_value)
                            m_value.m_value--;
                        else
                            snap_to_target(m_slider_target);
                    }
                }
                else
                {
                    snap_to_target((e_slider_target_positions)target_position);
                }
            }
            else
            {
                snap_to_target((e_slider_target_positions)target_position);
            }
        }
        else
        {
            freeze();
        }
    }
    return false;
}

// @address 0xe70c8 mixing_board_slider_update
extern "C" bool mixing_board_slider_update(c_mixing_board_slider *slider)
{
    return slider->update();
}

extern "C" {
const t_short_fixed<13> k_mixing_board_slider_targets[4] = { 0, 0, 4096, 8192 };
}

// @address 0x338ac literal_256_0f
// @address 0x7e990c g_short_fixed_8_scale_initialized
// @address 0x7e9910 g_short_fixed_8_scale
extern "C" {
const float literal_256_0f = 256.0f;
unsigned long g_short_fixed_8_scale_initialized;
float g_short_fixed_8_scale;
}
