// blamlibxbox/character_physics_mode_melee.obj: from the records 0x2f4910 0x2f4ac8 0x2f4c48 0x2f4d98 0x2f5008 0x2f50e0
// @flags /TP /O2 /Oc
#include "cseries/cseries_types.h"
// @address 0x30a910 character_physics_mode_melee_datum_pin_localized_velocity
#include <math.h>
#include "memory/tls_slot_aliases.h"
#include "render/render_objects_static_lighting.h"
#include "physics/character_physics_mode_melee.h"
#include "physics/character_physics_mode_melee_externs.h"
// @rdata 0x827e6ad4
static const float k_melee_rate_scale = 0.375f;
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include "math/real_math.h"
#include "math/real_math_globals.h"



struct s_melee_adjustment
{
    real_vector3d offset;                                   // +0
    long reserved0c;
    real_vector3d previous;                                 // +16
};

struct s_melee_magnitude { float value; };



struct s_melee_velocity_component { float value; };

struct s_melee_update_distance_component
{
    explicit s_melee_update_distance_component(float distance) : value(distance) {}
    float value;
};


static __forceinline s_melee_magnitude character_physics_mode_melee_velocity_magnitude(const real_vector3d *v)
{
    s_melee_magnitude magnitude;
    magnitude.value = sqrtf(v->j * v->j + v->i * v->i + v->k * v->k);
    return magnitude;
}

static __forceinline void character_physics_mode_melee_velocity_offset(const real_vector3d &a, const real_vector3d &b, real_vector3d &o)
{
    o.i = a.i - b.i;
    o.j = a.j - b.j;
    o.k = a.k - b.k;
}



// @address 0x7bd48c k_maximum_melee_rotation_angular_velocity
float k_maximum_melee_rotation_angular_velocity = 18.849556f;

const real character_physics_mode_melee_vertical_tolerance = 0.3f;

extern "C" bool character_physics_mode_melee_datum_pin_localized_velocity(const s_melee_clamp_data *data, real_vector3d *velocity)
{
    bool result = false;
    float speed = magnitude3d(velocity);
    float max_speed = character_physics_mode_melee_velocity_magnitude(&data->initial_velocity).value + 0.8f;
    if (speed > max_speed)
    {
        float scale = max_speed / speed;
        result = true;
        velocity->i *= scale;
        velocity->j *= scale;
        velocity->k *= scale;
    }
    s_melee_adjustment work;
    work.previous = *velocity;
    character_physics_mode_melee_velocity_offset(data->initial_velocity, *velocity, work.offset);
    float distance = normalize3d(&work.offset);
    if (distance > 1.2f)
    {
        float excess = distance - 1.2f;
        float back = -dot_product3d(&work.previous, &work.offset);
        if (back <= excess)
            excess = back;
        if (excess > 0.0f)
        {
            point_from_line3d(&work.previous, &work.offset, excess, velocity);
            result = true;
        }
    }
    if (velocity->k - data->initial_velocity.k > character_physics_mode_melee_vertical_tolerance)
    {
        velocity->k = data->initial_velocity.k + character_physics_mode_melee_vertical_tolerance;
        return true;
    }
    return result;
}





// @address 0x30aa90 ?update@c_character_physics_mode_melee_datum@@QAAXPAUs_character_physics_update_output_datum@@PBUs_character_physics_update_input_datum@@@Z
void c_character_physics_mode_melee_datum::update(
    s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input)
{
    real_vector3d velocity = physics_input->melee.target_velocity;
    real_vector3d target_velocity = physics_input->velocity;
    if (physics_input->flags & FLAG(s_character_physics_update_input_datum::_ground_plane_relative_slopes_bit))
    {
        subtract_vectors3d(&target_velocity, &physics_input->early_mover_localized_velocity, &target_velocity);
        subtract_vectors3d(&velocity, &physics_input->early_mover_localized_velocity, &velocity);
    }
    update_internal(physics_output, physics_input->melee.physics_radius, physics_input->melee.target_physics_radius, physics_input->melee.has_target, &velocity,
        &physics_input->melee.target_position, &physics_input->aiming, &target_velocity, &physics_input->position);
    if (physics_input->flags & FLAG(s_character_physics_update_input_datum::_ground_plane_relative_slopes_bit))
        add_vectors3d(&physics_output->new_velocity, &physics_input->early_mover_localized_velocity, &physics_output->new_velocity);
}

// @address 0x30a758 character_physics_mode_melee_compute_rate
extern "C" float character_physics_mode_melee_compute_rate(float value, long count, unsigned char fast, long, long)
{
    float threshold = fast ? 0.15f : 0.1f;
    float step = 0.0f;
    float scaled = value * k_melee_rate_scale;
    float maximum = TLS_GAME_TIME_GLOBALS->tick_length * 12.0f;
    if (count > 1 && value > threshold)
        step = (value - threshold) * 2.0f / (float)(count - 1);
    step = MAX(scaled, step);
    if (MAX(step, 0.001f) >= maximum)
        return maximum;
    if (step <= 0.001f)
        return 0.001f;
    return step;
}


static __forceinline float character_physics_mode_melee_maximum_real(float a, float b)
{
    return a > b ? a : b;
}

static __forceinline long character_physics_mode_melee_minimum_long(long a, long b)
{
    return a < b ? a : b;
}

// @address 0x30ae50 character_physics_mode_melee_datum_calculate_time_estimate
extern "C" float character_physics_mode_melee_datum_calculate_time_estimate(s_rate_input *input, float target_distance)
{
    float limit = input->maximum;
    if (limit != 0.0f && target_distance > limit)
        target_distance = limit;
    unsigned long flags = input->flags;
    float rate = character_physics_mode_melee_compute_rate(target_distance, input->count,
        flags & FLAG(c_character_physics_mode_melee_datum::_uber_dash_bit), (flags >> c_character_physics_mode_melee_datum::_multiplayer_dash_bit) & 1, 0);
    float offset = rate * 4.0f;
    offset *= 0.5f;
    float three_times = rate * 3.0f;
    float twice = rate * 2.0f;
    float adjustment = character_physics_mode_melee_maximum_real((twice + three_times) * 0.5f, 0.0f);
    float result = 6.0f;
    if (rate >= 0.001f)
    {
        float estimate = (target_distance - (adjustment + offset)) / rate + result;
        result = character_physics_mode_melee_maximum_real(estimate, 0.0001f);
    }
    return result;
}

// @rdata 0x82022578
static const float k_melee_prediction_zero = 0.0f;
// @rdata 0x82022e18
static const float k_melee_prediction_tenth = 0.1f;
// @rdata 0x82022e1c
static const float k_melee_prediction_half = 0.5f;
// @rdata 0x82024330
static const float k_melee_prediction_maximum_rate = 3.0f;
// @rdata 0x8202496c
static const float k_melee_prediction_epsilon = 0.0001f;


static __forceinline float character_physics_mode_melee_magnitude3d_yzx(const real_vector3d *v)
{
    return sqrtf(v->j * v->j + v->k * v->k + v->i * v->i);
}

static __forceinline s_melee_velocity_component character_physics_mode_melee_first_velocity_component(const real_vector3d *velocity)
{
    s_melee_velocity_component component;
    component.value = velocity->i;
    return component;
}

// @address 0x30abe0 character_physics_mode_melee_datum_calculate_target
extern "C" void character_physics_mode_melee_datum_calculate_target(
    s_rate_input *input,
    const real_point3d *position,
    const real_vector3d *aiming,
    float physics_radius,
    const real_point3d *target_biped_position,
    const real_vector3d *target_biped_velocity,
    float target_biped_physics_radius,
    real_point3d * out_target_position,
    // match: 0x30abe0: pointer __restrict qualifier prevents alias reload
    real_vector3d *__restrict out_target_vector,
    // match: 0x30abe0: pointer __restrict qualifier prevents alias reload
    float *__restrict out_target_distance,
    // match: 0x30abe0: pointer __restrict qualifier prevents alias reload
    float *__restrict out_time_estimate,
    bool * out_limited_travel)
{
    bool limited_travel = false;
    const float zero = k_melee_prediction_zero;
    float scale = zero;
    real_vector3d offset;
    offset.i = target_biped_position->x - position->x;
    offset.j = target_biped_position->y - position->y;
    offset.k = target_biped_position->z - position->z;

    float distance = character_physics_mode_melee_magnitude3d_yzx(&offset);
    float length;
    if (distance > k_melee_prediction_epsilon)
    {
        const float tenth = k_melee_prediction_tenth;
        float margin;
        if (input->flags & FLAG(c_character_physics_mode_melee_datum::_uber_dash_bit))
            margin = 0.15f;
        else
            margin = tenth;
        float lead = zero;
        bool lead_flag = ((input->flags >> c_character_physics_mode_melee_datum::_multiplayer_dash_bit) & 1) != 0;
        if (lead_flag && !(input->flags & FLAG(c_character_physics_mode_melee_datum::_uber_dash_bit)))
            lead = tenth;
        lead = target_biped_physics_radius - lead;
        if (lead < zero)
            lead = zero;
        length = distance - (lead + margin);
        if (length <= k_melee_prediction_epsilon)
            length = k_melee_prediction_epsilon;
        scale = length / distance;
        offset.i *= scale;
        offset.j *= scale;
        offset.k *= scale;
    }
    else
    {
        length = k_melee_prediction_epsilon;
    }

    float rate = character_physics_mode_melee_datum_calculate_time_estimate(input, length);
    float capped_rate = rate > k_melee_prediction_maximum_rate ? k_melee_prediction_maximum_rate : rate;

    real_vector3d predicted;
    predicted.i = character_physics_mode_melee_first_velocity_component(target_biped_velocity).value * (TLS_GAME_TIME_GLOBALS->tick_length * capped_rate);
    float inverse = zero;
    predicted.j = target_biped_velocity->j * (TLS_GAME_TIME_GLOBALS->tick_length * capped_rate);
    predicted.k = target_biped_velocity->k * (TLS_GAME_TIME_GLOBALS->tick_length * capped_rate);
    float predicted_squared = predicted.j * predicted.j + predicted.k * predicted.k + predicted.i * predicted.i;
    if (predicted_squared > 0.25f)
    {
        inverse = k_melee_prediction_half / sqrtf(predicted_squared);
        predicted.i *= inverse;
        predicted.j *= inverse;
        predicted.k *= inverse;
    }

    real_vector3d direction;
    direction.i = predicted.i + offset.i;
    direction.j = predicted.j + offset.j;
    float clamp_scale = zero;
    direction.k = predicted.k + offset.k;

    float speed = character_physics_mode_melee_magnitude3d_yzx(&direction);
    if (speed <= k_melee_prediction_epsilon)
        speed = k_melee_prediction_epsilon;

    float speed_rate = character_physics_mode_melee_datum_calculate_time_estimate(input, speed);
    if (input->maximum != zero && speed > input->maximum)
    {
        clamp_scale = input->maximum / speed;
        speed = input->maximum;
        limited_travel = true;
        direction.i *= clamp_scale;
        direction.j *= clamp_scale;
        direction.k *= clamp_scale;
    }

    real_point3d impact;
    impact.x = position->x + direction.i;
    impact.y = position->y + direction.j;
    impact.z = position->z + direction.k;

    float normalized = normalize3d(&direction);
    real_vector3d result_direction;
    if (normalized == zero)
        result_direction = *aiming;
    else
    {
        result_direction.words[2] = direction.words[2];
        result_direction.words[1] = direction.words[1];
        result_direction.words[0] = direction.words[0];
    }
    *out_target_position = impact;
    *out_target_distance = speed;
    *out_target_vector = result_direction;
    *out_time_estimate = speed_rate;
    *out_limited_travel = limited_travel;
}



// @rdata 0x820242c0
static const float k_melee_update_maximum_distance = 5.0f;
// @rdata 0x82022c20
static const float k_melee_update_maximum_speed = 3.5f;
// @rdata 0x82024330
static const float k_melee_update_acceleration_ticks = 3.0f;

static __forceinline float melee_update_dot(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + (a->j * b->j + a->k * b->k);
}

static __forceinline real_vector3d *melee_update_scale(const real_vector3d *vector, float scale, real_vector3d *result)
{
    result->i = vector->i * scale;
    result->j = vector->j * scale;
    result->k = vector->k * scale;
    return result;
}

static __forceinline long melee_update_round(float value)
{
    return (long)(value + 0.5f);
}

static __forceinline s_melee_update_distance_component melee_update_distance_component(float speed, float ticks)
{
    return s_melee_update_distance_component(speed * ticks);
}

static __forceinline float melee_update_stopping_distance(float rate, float zero)
{
    return character_physics_mode_melee_maximum_real(
        melee_update_distance_component(rate, 2.0f).value * zero + melee_update_distance_component(rate, 3.0f).value * 0.5f, zero);
}


// @address 0x30af28 ?update_internal@c_character_physics_mode_melee_datum@@AAAXPAUs_character_physics_update_output_datum@@MM_NPBTreal_vector3d@@PBTreal_point3d@@223@Z
void c_character_physics_mode_melee_datum::update_internal(s_character_physics_update_output_datum *physics_output, float physics_radius,
    float target_physics_radius, bool has_target, const real_vector3d *target_velocity, const real_point3d *target_position, const real_vector3d *aiming,
    const real_vector3d *velocity, const real_point3d *position)
{
    physics_output->new_velocity = *velocity;
    const float zero = 0.0f;
    if (has_target)
    {
        real_point3d new_target;
        real_vector3d new_direction;
        float distance;
        float predicted_ticks;
        bool limited_travel;
        character_physics_mode_melee_datum_calculate_target((s_rate_input *)this, position, aiming, physics_radius, target_position, target_velocity, target_physics_radius,
            &new_target, &new_direction, &distance, &predicted_ticks, &limited_travel);
        if (!m_flags.test(_has_target_bit))
        {
            m_flags.set(_limited_travel_bit, limited_travel);
            m_initial_target_velocity_dot_vector = melee_update_dot(target_velocity, &new_direction);
            m_target_position = new_target;
            m_target_vector = new_direction;
            m_target_velocity = *target_velocity;
            m_target_distance = distance;
            m_time_to_target = 0;
            m_counter = 0;
            bool uber_dash = m_flags.test(_uber_dash_bit);
            long duration_ticks = character_physics_mode_melee_minimum_long(30, melee_update_round((float)(uber_dash ? 6 : 2) + predicted_ticks));
            m_maximum_counter = duration_ticks;
            m_maximum_speed_per_tick = character_physics_mode_melee_compute_rate(distance, m_melee_ticks_until_attack, uber_dash, m_flags.test(_multiplayer_dash_bit), 1);
            physics_output->new_velocity = *global_zero_vector3d;
            m_flags.set(_has_target_bit, true);
        }
        else
        {
            float cosine = melee_update_dot(&m_target_vector, &new_direction);
            cosine = PIN(cosine, -1.0f, 1.0f);
            float angular_speed = arccosine(cosine) / TLS_GAME_TIME_GLOBALS->tick_length;
            if (limited_travel)
                m_flags.set(_limited_travel_bit, true);
            if (distance < k_melee_update_maximum_distance && angular_speed < k_maximum_melee_rotation_angular_velocity)
            {
                float speed = melee_update_dot(&physics_output->new_velocity, &m_target_vector);
                speed = MAX(speed, zero);
                float reverse_speed = -speed;
                point_from_line3d(&physics_output->new_velocity, &m_target_vector, reverse_speed,
                    &physics_output->new_velocity);
                point_from_line3d(
                    &physics_output->new_velocity, &new_direction, speed, &physics_output->new_velocity);
                m_target_position = new_target;
                m_target_vector = new_direction;
                m_target_velocity = *target_velocity;
                m_target_distance = distance;
                if (!m_flags.test(_started_decelerating_bit))
                {
                    bool uber_dash = m_flags.test(_uber_dash_bit);
                    long ticks = uber_dash ? 6 : 2;
                    long duration_ticks = character_physics_mode_melee_minimum_long(30, melee_update_round((float)ticks + distance));
                    float rate = character_physics_mode_melee_compute_rate(distance, m_melee_ticks_until_attack, uber_dash, m_flags.test(_multiplayer_dash_bit), 1);
                    m_maximum_speed_per_tick = MAX(m_maximum_speed_per_tick, rate);
                    m_maximum_counter = MAX(m_maximum_counter, duration_ticks);
                }
            }
            else
                m_flags.set(_has_target_bit, false);
        }
    }
    c_flags_no_init<e_flags, unsigned long, 8> phase_flags = m_flags;
    if (phase_flags.test(_has_target_bit))
    {
        float rate = m_maximum_speed_per_tick;
        float acceleration = rate * (1.0f / 3.0f);
        float stopping_distance = melee_update_stopping_distance(rate, zero);
        float relative_distance = zero;
        float initial_speed = zero;
        float tick_length = TLS_GAME_TIME_GLOBALS->tick_length;
        real_vector3d displacement;
        melee_update_scale(&physics_output->new_velocity, tick_length, &displacement);
        real_vector3d previous_displacement;
        melee_update_scale(&m_target_velocity, tick_length, &previous_displacement);
        float speed = melee_update_dot(&displacement, &m_target_vector);
        float relative_speed = -melee_update_dot(&previous_displacement, &m_target_vector);
        float speed_twice = speed * 2.0f;
        float current_stopping_distance = character_physics_mode_melee_maximum_real((speed_twice + speed * 3.0f) * 0.5f, zero);
        float next_speed = speed + acceleration;
        float next_stopping_distance = character_physics_mode_melee_maximum_real((next_speed * 3.0f + (next_speed + speed)) * 0.5f, zero);
        if (relative_speed > zero || phase_flags.test(_multiplayer_dash_bit) || phase_flags.test(_uber_dash_bit))
            relative_distance = relative_speed * 1.5f;
        if (rate < 0.001f)
        {
            m_time_to_target = 0;
            m_flags.set_unsafe(phase_flags.get_unsafe() | (FLAG(_started_decelerating_bit) | FLAG(_finished_decelerating_bit)));
        }
        else
        {
            bool decelerating = phase_flags.test(_started_decelerating_bit);
            if (!decelerating && m_target_distance > current_stopping_distance + relative_distance && (float)(m_maximum_counter - m_counter) > 3.0f)
            {
                float elapsed_ticks = (float)m_counter;
                if (elapsed_ticks < 3.0f && m_target_distance > next_stopping_distance + relative_distance)
                {
                    float increase = rate - speed <= acceleration ? rate - speed : acceleration;
                    point_from_line3d(&displacement, &m_target_vector, increase, &displacement);
                    float distance_to_cruise = (3.0f - elapsed_ticks) * ((increase + speed + rate) * 0.5f) + stopping_distance;
                    long cruise_ticks = melee_update_round((float)floor((m_target_distance - distance_to_cruise) / rate));
                    float acceleration_ticks = k_melee_update_acceleration_ticks - (float)m_counter;
                    float cruise = (float)cruise_ticks;
                    m_time_to_target = (long)(cruise + acceleration_ticks + 2.0f);
                }
                else
                {
                    long cruise_ticks = melee_update_round((float)floor((m_target_distance - stopping_distance) / rate));
                    m_time_to_target = (long)((float)cruise_ticks + 2.0f);
                }
            }
            else
            {
                real_vector3d unit_displacement = displacement;
                float length = normalize3d(&unit_displacement);
                if (!decelerating)
                {
                    initial_speed = PIN(m_initial_target_velocity_dot_vector * 1.5f, zero, k_melee_update_maximum_speed);
                    float minimum_speed = initial_speed * tick_length;
                    float relative_minimum = relative_speed * -1.5f;
                    if (relative_minimum < zero)
                        relative_minimum = zero;
                    m_flags.set_unsafe(phase_flags.get_unsafe() | FLAG(_started_decelerating_bit));
                    m_deceleration_end_speed_per_tick = minimum_speed <= relative_minimum ? minimum_speed : relative_minimum;
                    m_deceleration_per_tick = (length - m_deceleration_end_speed_per_tick) * (1.0f / 3.0f);
                    if (m_deceleration_per_tick <= 0.0001f)
                        m_flags.set(_finished_decelerating_bit, true);
                }
                if (m_flags.test(_finished_decelerating_bit))
                    m_time_to_target = 0;
                else if (length < m_deceleration_end_speed_per_tick)
                {
                    m_time_to_target = 0;
                    m_flags.set(_finished_decelerating_bit, true);
                }
                else if (length - m_deceleration_per_tick < m_deceleration_end_speed_per_tick)
                {
                    m_time_to_target = 0;
                    m_flags.set(_finished_decelerating_bit, true);
                    point_from_line3d(&displacement, &unit_displacement, -(length - m_deceleration_end_speed_per_tick),
                        &displacement);
                }
                else
                {
                    point_from_line3d(&displacement, &unit_displacement, -m_deceleration_per_tick, &displacement);
                    m_time_to_target = melee_update_round((float)floor(length / m_deceleration_per_tick - 0.5f));
                }
            }
        }
        melee_update_scale(&displacement, (float)TLS_GAME_TIME_GLOBALS->tick_rate, &physics_output->new_velocity);
    }
    m_counter++;
    if (m_melee_ticks_until_attack > 0)
    {
        m_melee_ticks_until_attack--;
        if (m_melee_ticks_until_attack == 0)
            m_melee_ticks_until_attack = -1;
    }
    bool finished = false;
    if (m_target_distance > k_melee_update_maximum_distance || !m_flags.test(_has_target_bit) || m_flags.test(_finished_decelerating_bit) ||
        m_time_to_target <= 0 || m_counter >= m_maximum_counter + 6)
        finished = true;
    if (finished)
        physics_output->flags |= FLAG(s_character_physics_update_output_datum::_mode_failed_bit);
    else
        physics_output->flags &= ~FLAG(s_character_physics_update_output_datum::_mode_failed_bit);
    if (finished)
        character_physics_mode_melee_datum_pin_localized_velocity((const s_melee_clamp_data *)this, &physics_output->new_velocity);
}
