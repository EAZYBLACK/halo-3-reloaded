// ailibxbox/actor_looking.obj: from the records 0xb8918 0xbc0d8 0xbcbd8 0xbcf00 0xbd0c0 0xc1688 0xd1370 0xd1508 0x568568 0x568650 0x5689b8 0x568a60 0x568c40 0x568cc0 0x568ed0 0x569028 0x5690d8 0x5694c8
// @compiler xdk6130
// @flags /TP /O2 /J /Oc
#include "ai/ai_collision_constants.h"
#include "ai/actor_looking_constants.h"
#include "memory/tls_globals.h"
#include "ai/actor_storage.h"
#include "objects/object_reference_types.h"
#include "physics/collision_types.h"
#include "physics/collision_test_flags.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "units/unit_seat.h"
#include "objects/object_header.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include "math/real_math_trigonometry.h"
#include "ai/ai_direction.h"
#include "math/matrix_math.h"
#include <math.h>
#include <stdlib.h>
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "ai/actor_looking.h"
#include "ai/actor_datum.h"
#include "ai/ai_player_types.h"
#include "ai/ai_player.h"
#include "ai/ai_player_storage.h"
#include "ai/behavior_posture_info_types.h"
#include "units/unit_types.h"
#include "units/unit_definitions.h"
#include "units/biped_types.h"
#include "tag_files/tag_groups.h"
#include "ai/ai_actions.h"
#include "render/render_objects_static_lighting.h"
#include "units/unit_animation.h"
#include "ai/character_definitions.h"
#include "game/game_allegiance.h"
#include "cache/cache_files.h"
#include "physics/collision_test_vector.h"
#include "ai/actor_posture.h"
#include "memory/data_typed_access.h"
#include "math/random_math_range.h"
#include "game/game_time_inlines.h"
#include "game/game_time_inline.h"
#include "ai/ai_direction_mode_types.h"
#include "ai/actor_perception.h"
#include "ai/actor_types.h"
// @address 0xcccf0 ?actor_get_looking_bounds@@YA_NJPIAM000@Z
// @address 0xd14b0 ?aiming_at_target@@YA_NJ@Z
// @address 0xe1198 ?actor_look_get_object_interest_time@@YAJJJ@Z
// @address 0x582848 ?actor_interest_object_ignore@@YAXJJ@Z
// @address 0x5828f0 ?actor_update_look_interest@@YAXJ@Z
// @address 0x582d60 ?idle_time_get@@YAJJ_N0@Z
// @address 0xbe458 ?normalize2d@@YAMPATreal_vector2d@@@Z
// @address 0x1a6320 ?get@c_ai_direction@@QAA_NJW4e_ai_direction_mode@@PBTreal_point3d@@PATreal_vector3d@@PA_NPAT3@@Z
#define ACTOR_LOOKING_MIN(a, b) ((a) < (b) ? (a) : (b))
#define ACTOR_LOOKING_MAX(a, b) ((a) > (b) ? (a) : (b))
#define ACTOR_LOOKING_PIN(x, lo, hi) ACTOR_LOOKING_MIN(ACTOR_LOOKING_MAX(x, lo), hi)

union real_vector2d;


extern "C" {
// @address 0x7e5ee8 k_minor_axis_look_yaw_deviation
float k_minor_axis_look_yaw_deviation = 0.17453292f;
// @address 0x7e5eec k_minor_axis_look_pitch_deviation
float k_minor_axis_look_pitch_deviation = 0.0872664601f;
// @address 0x7e5ef0 k_interest_max_weight
float k_interest_max_weight = 11.0f;
}

namespace {
struct character_look_properties
{
    float maximum_aiming_deviation_yaw;
    float maximum_aiming_deviation_pitch;
    float maximum_looking_deviation_yaw;
    float maximum_looking_deviation_pitch;
    float runtime_maximum_aiming_deviation_cosine;
    float pad14;
    float runtime_maximum_looking_deviation_cosine;
    float pad1c;
    real_bounds noncombat_looking_delta_angles;
    real_bounds combat_looking_delta_angles;
    real_bounds noncombat_looking_times;
    real_bounds noncombat_aiming_times;
    real_bounds combat_looking_times;
    real_bounds combat_aiming_times;
};

static __forceinline character_look_properties *character_definition_look_properties_get(long character_definition_index)
{
    character_look_properties *result = 0;
    while (character_definition_index != -1)
    {
        character_definition *definition = (character_definition *)tag_get('char', character_definition_index);
        if (definition->look.count > 0)
        {
            result = (character_look_properties *)definition->look.address;
            break;
        }
        else
        {
            character_definition_index = definition->parent_reference.index;
            continue;
        }
    }
    return result;
}
}


namespace {
}

namespace {
// match: 0x582b50: retain this validator access shape with its integer-shaped interface.
static __forceinline actor_datum *actor_looking_affect_actor_get(long actor_index)
{
    long absolute_index = actor_index & 0xffff;
    actor_datum *actor = &((actor_datum *)tls_actor_data()->data)[absolute_index];
    return actor;
}
}

// NOTE: direction mode 3 has no enumerator name (the header only names 0-2), so the casts in this file stay literal.
// @address 0xc8700 ?actor_look_affect_movement@@YAXJ@Z
void actor_look_affect_movement(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    if (actor->aim_direction.direction_type == _ai_direction_movement && !actor->path.valid)
    {
        actor->aim_type = _aim_type_facing;
        actor->aim_direction.to_vector(&actor->facing_vector);
        actor->flags &= ~FLAG(_actor_control_moving_forced_by_aiming_bit);
    }
    else if (actor->aim_type >= _aim_type_facing_fixed && actor->type != _actor_pureform_stealth &&
        actor->aim_direction.get(actor_index, _ai_direction_mode_aim, 0, &actor->moving_forced_aim_direction, 0, 0))
    {
        actor->flags |= FLAG(_actor_control_moving_forced_by_aiming_bit);
    }
    else
    {
        actor->flags &= ~FLAG(_actor_control_moving_forced_by_aiming_bit);
    }
}

// @rdata 0x820222ec
static const float actor_looking_friendly_interest = 1.0f;
// @rdata 0x8202a6fc
static const float actor_looking_interest_distance = 4.0f;
static __forceinline short actor_looking_player_index_get(long player)
{
    short result = -1;
    ai_player_state *players = tls_ai_player_states();
    for (long index = 0; index < 4; ++index, ++players)
    {
        if (players->player_index == player)
        {
            result = (short)index;
            break;
        }
    }
    return result;
}
static __forceinline unsigned long actor_looking_classify(
    actor_datum *actor, unit_datum *object, int type, float &type_score, float &friend_score, float &activity_score)
{
    if (type & _object_mask_unit) {
        short player_index = -1;
        if (object->object.body_vitality == 0.0f && object->object.shield_vitality == 0.0f) return false;
        unit_datum *occupant = object;
        if (type & _object_mask_vehicle) {
            if (object->unit.motion_control_unit_index == -1) return false;
            occupant = OBJECT_GET(object->unit.motion_control_unit_index, unit_datum, _object_mask_all);
            if (occupant->unit.actor_index != -1) type_score = 0.4f;
            else if (occupant->unit.player_index != -1) {
                type_score = 1.0f;
                player_index = actor_looking_player_index_get(occupant->unit.player_index);
            }
        }
        else {
            if (occupant->unit.actor_index != -1) type_score = 0.6f;
            else if (occupant->unit.player_index != -1) {
                type_score = 1.0f;
                player_index = actor_looking_player_index_get(occupant->unit.player_index);
            }
        }
        if (player_index != -1 && actor->player_looking_at_me &&
            actor->player_looking_index == player_index)
            activity_score = 1.0f;
        if (!game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)object->unit.team_index)) friend_score = actor_looking_friendly_interest;
    } else if ((type & _object_mask_projectile) != 0 || (type & _object_mask_crate) != 0) type_score = 0.3f;

    return true;
}
// @address 0xcc9c8 actor_look_compute_object_interest
extern "C" float actor_look_compute_object_interest(long actor_index, const real_vector3d *input_facing_vector, long object_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    object_header_datum *header = object_header_get(object_index);
    unit_datum *object = (unit_datum *)header->datum;
    float interest = 0.0f;
    float type_score = 0.0f, friend_score = 0.0f, activity_score = 0.0f;
    int object_type = header->object_type;
    if (actor->root_vehicle_index == -1 || object_index != actor->root_vehicle_index)
    {
    int type = 1 << object_type;
    if ((type & _object_mask_projectile) == 0 || (object->object.ai_flags & FLAG(_object_ai_perceived_bit)) != 0)
    {
    real_vector3d direction = {
        object->object.relative_position.i - actor->position.body_position.i,
        object->object.relative_position.j - actor->position.body_position.j,
        object->object.relative_position.k - actor->position.body_position.k };
    float distance = normalize3d(&direction);
    if (object_type == _object_type_biped || valid_idle_vector(actor_index, input_facing_vector, 0, &direction))
    {
    if (actor_looking_classify(actor, object, type, type_score, friend_score, activity_score))
    {
    type_score *= 3.0f;
    activity_score *= 2.0f;
    float speed = sqrtf(object->object.translational_velocity.i*object->object.translational_velocity.i +
        object->object.translational_velocity.j*object->object.translational_velocity.j +
        object->object.translational_velocity.k*object->object.translational_velocity.k);
    if (!(speed <= 3.0f)) speed = 3.0f;
    float speed_score = (0.1f + 0.9f * (speed / 3.0f)) * 3.0f;
    float range = actor_looking_interest_distance - distance;
    if (!(range > 0.0f)) range = 0.0f;
    float range_score = (range * 0.225f + 0.1f) * 2.0f;
    return (type_score + (friend_score + (activity_score + range_score)) + speed_score) / k_interest_max_weight;
    }
    }
    }
    }
    return interest;
}

// match: 0xcccf0: pointer __restrict qualifier prevents alias reload
bool actor_get_looking_bounds(long actor_index, float *__restrict look_yaw_deviation,
    // match: 0xcccf0: pointer __restrict qualifier prevents alias reload
    float *__restrict aim_yaw_deviation, float *__restrict look_aim_delta_left, float *__restrict look_aim_delta_right)
{
    bool result = false;
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    character_look_properties *look_properties = character_definition_look_properties_get(actor->character_index);
    if (look_properties != 0)
    {
        result = true;
        *aim_yaw_deviation = look_properties->runtime_maximum_aiming_deviation_cosine;
        if (actor->driver)
        {
            unit_datum *vehicle = OBJECT_GET(actor->root_vehicle_index, unit_datum, _object_mask_vehicle);
            character_vehicle_properties *vehicle_properties = character_vehicle_properties_get(actor_index, vehicle->object.definition_index);
            if (vehicle_properties != 0)
                *aim_yaw_deviation = cosine(vehicle_properties->ai_aim_deviation_yaw);
        }
        else if (actor->passenger)
        {
            unit_datum *unit = OBJECT_GET(actor->unit_index, unit_datum, _object_mask_unit);
            if (unit->unit.parent_seat_index != -1)
            {
                unit_datum *parent = OBJECT_GET(unit->object.parent_object_index, unit_datum, _object_mask_unit);
                unit_definition *definition = (unit_definition *)tag_get('unit', parent->object.definition_index);
                unit_seat *seat = &((unit_seat *)definition->seats.address)[unit->unit.parent_seat_index];
                *aim_yaw_deviation = cosine(-seat->yaw_minimum > seat->yaw_maximum ?
                    -seat->yaw_minimum : seat->yaw_maximum);
            }
        }
        *look_yaw_deviation = look_properties->runtime_maximum_looking_deviation_cosine;
        if (actor->state_mode == _actor_mode_combat)
        {
            *look_aim_delta_left = cosine(look_properties->combat_looking_delta_angles.lower);
            *look_aim_delta_right = cosine(look_properties->combat_looking_delta_angles.upper);
        }
        else
        {
            *look_aim_delta_left = cosine(look_properties->noncombat_looking_delta_angles.lower);
            *look_aim_delta_right = cosine(look_properties->noncombat_looking_delta_angles.upper);
        }
    }
    return result;
}


namespace {
static __forceinline actor_datum *aiming_actor_get(s_data_array *array, long actor_index)
{
    long absolute_index = actor_index & 0xffff;
    actor_datum *actor = &((actor_datum *)array->data)[absolute_index];
    return actor;
}
}
bool aiming_at_target(long actor_index)
{
    bool result = false;
    actor_datum *actor = aiming_actor_get(tls_actor_data(), actor_index);
    if ((actor->flags & FLAG(_actor_control_aiming_succeeded_bit)) != 0 && actor->aim_type >= _aim_type_default &&
        (actor->aim_direction.direction_type == _ai_direction_target ||
         actor->aim_direction.direction_type == _ai_direction_prop &&
         actor->aim_direction.object_index == actor->target_prop_index))
    {
        result = true;
    }
    return result;
}

long actor_look_get_object_interest_time(long actor_index, long object_index)
{
    object_header_datum *header = object_header_get(object_index);
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    long object_type_bit = 1 << header->object_type;
    float scale = 1.0f;
    if ((object_type_bit & _object_mask_unit) != 0)
    {
        unit_datum *object = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
        if (object->unit.actor_index != -1)
            scale = 2.0f;
        else if (object->unit.player_index != -1)
            scale = 4.0f;
    }
    else if ((object_type_bit & _object_mask_projectile) != 0)
        scale = 3.0f;
    else if ((object_type_bit & _object_mask_crate) != 0)
        scale = 1.5f;
    if (actor->combat_status >= _actor_combat_status_active)
        scale *= 0.5f;
    return (long)((float)tls_game_time_globals()->tick_rate * scale + 0.5f);
}

namespace {
}

// @address 0x5823f8 ?actor_look_valid_aim_vector@@YA_NMPATreal_vector3d@@0_N@Z
bool actor_look_valid_aim_vector(float yaw_deviation, real_vector3d *facing_vector, real_vector3d *attempted_aiming_vector, bool flying)
{
    bool result = false;
    if (flying)
    {
        result = facing_vector->i * attempted_aiming_vector->i + (facing_vector->k * attempted_aiming_vector->k + facing_vector->j * attempted_aiming_vector->j) > yaw_deviation;
    }
    else
    {
        real_vector2d direction = attempted_aiming_vector->xy;
        real_vector2d aim = facing_vector->xy;
        if (::normalize2d(&direction) > 0.0f && ::normalize2d(&aim) > 0.0f)
        {
            if (aim.j * direction.j + direction.i * aim.i > yaw_deviation)
                result = true;
        }
    }
    return result;
}


void actor_interest_object_ignore(long actor_index, long object_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    long oldest_time = 0x7fffffff;
    short oldest_index = -1;
    for (short index = 0; index < 4; ++index)
    {
        if (actor->recent_interest_objects[index].index == object_index)
        {
            oldest_index = index;
            break;
        }
        if (actor->recent_interest_objects[index].time < oldest_time)
        {
            oldest_time = actor->recent_interest_objects[index].time;
            oldest_index = index;
        }
    }
    actor->recent_interest_objects[oldest_index].index = object_index;
    actor->recent_interest_objects[oldest_index].time = tls_game_time_globals()->time;
}

long idle_time_get(long actor_index, bool scale_up, bool aiming)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    long result = game_seconds_integer_to_ticks(3);
    character_look_properties *look_properties = character_definition_look_properties_get(actor->character_index);
    if (look_properties != 0)
    {
        float minimum;
        float maximum;
        if (actor->combat_status >= _actor_combat_status_alert)
        {
            if (aiming)
            {
                minimum = look_properties->combat_aiming_times.lower;
                maximum = look_properties->combat_aiming_times.upper;
            }
            else
            {
                minimum = look_properties->combat_looking_times.lower;
                maximum = look_properties->combat_looking_times.upper;
            }
        }
        else if (aiming)
        {
            minimum = look_properties->noncombat_aiming_times.lower;
            maximum = look_properties->noncombat_aiming_times.upper;
        }
        else
        {
            minimum = look_properties->noncombat_looking_times.lower;
            maximum = look_properties->noncombat_looking_times.upper;
        }
        result = game_seconds_to_ticks_round(
            _real_random_range(tls_random_seed(), minimum, maximum));
    }
    return result;
}

namespace {
}

// @address 0x583358 ?allow_idle_looking@@YA_NJ_N@Z
bool allow_idle_looking(long actor_index, bool aiming)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    bool result = true;
    if (actor->in_midair ||
        OBJECT_GET(actor->unit_index, unit_datum, _object_mask_unit)->object.object_type == _object_type_biped &&
        OBJECT_GET(actor->unit_index, biped_datum, _object_mask_biped)->biped.physics.m_mode == c_character_physics_component::_mode_climbing)
    {
        result = false;
    }
    else if ((short)actor->state_mode >= _actor_mode_combat && (actor->flags & FLAG(_actor_control_moving_bit)) != 0)
    {
        result = false;
    }
    else if ((short)actor->state_mode <= _actor_mode_asleep)
    {
        result = false;
    }
    else if (motor_animation_busy(actor->unit_index))
    {
        result = false;
    }
    else if (idle_time_get(actor_index, true, aiming) == 0)
    {
        result = false;
    }
    return result;
}

// match: 0x582b50: the fully typed validator rewrite changes one FMA operand pair.
// @address 0x582b50 ?valid_idle_vector@@YA_NJPBTreal_vector3d@@EPAT1@@Z
bool valid_idle_vector(long actor_index, const real_vector3d *input_facing_vector, unsigned char aiming, real_vector3d *direction_in)
{
    bool valid = true;
    actor_datum * actor = actor_looking_affect_actor_get(actor_index);
    character_look_properties *look_properties = character_definition_look_properties_get(actor->character_index);
    if (aiming != 0 && (actor->flags & FLAG(_actor_control_free_facing_vector_bit)) != 0)
    {
        valid = true;
    }
    else if (look_properties == 0)
    {
        valid = true;
    }
    else
    {
        real_vector3d *direction = direction_in;
        const real_vector3d *reference = aiming != 0 ? input_facing_vector : &actor->desired_aiming_vector;
        real_vector3d flat_reference = *reference;
        flat_reference.k = 0.0f;
        real_vector3d flat_direction = *direction;
        flat_direction.k = 0.0f;
        if (normalize3d(&flat_direction) != 0.0f && normalize3d(&flat_reference) != 0.0f)
        {
            float angle = flat_direction.k * direction->k;
            angle = (direction->j * flat_direction.j + direction->i * flat_direction.i) + angle;
            angle = ACTOR_LOOKING_PIN(angle, -1.0f, 1.0f);
            angle = ::arccosine(angle);
            if (direction->k < 0.0f)
                angle = -angle;

            float skew = signed_angle_between_vectors2d(&flat_reference.xy, &flat_direction.xy);
            const float *limits = (const float *)look_properties;
            if (aiming != 0)
            {
                if (fabs(skew) > limits[0] + 0.01)
                    valid = false;
                else if (fabs(angle) > limits[1] + 0.01)
                    valid = false;
            }
            else
            {
                if (fabs(skew) > limits[2] + 0.01)
                    valid = false;
                else if (fabs(angle) > limits[3] + 0.01)
                    valid = false;
            }
        }
    }
    return valid;
}

// @address 0x582ad0 ?valid_idle_vector@@YAEJPBTreal_vector3d@@EPAVc_ai_direction@@@Z
unsigned char valid_idle_vector(long looking_actor_index, const real_vector3d *input_facing_vector,
    unsigned char aiming_flag, c_ai_direction *look_direction)
{
    real_vector3d resolved_vector;
    bool result = false;
    if (look_direction->get(looking_actor_index, (e_ai_direction_mode)((aiming_flag != 0) + 2), 0, &resolved_vector, 0, 0))
        result = valid_idle_vector(looking_actor_index, input_facing_vector, aiming_flag, &resolved_vector);
    return result;
}

// @rdata 0x82022574
static const float actor_looking_minimum_interest = 0.3f;
// @rdata 0x82022550
static const float actor_looking_current_interest_scale = 1.1f;
// @rdata 0x82022adc
static const float actor_looking_recent_interest_scale = 0.75f;

// @address 0x5828f0 ?actor_update_look_interest@@YAXJ@Z
void actor_update_look_interest(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    if (actor->pathfinding_timeslice == 0)
        return;
    long old_interest = actor->current_interest_object_index;
    float best = actor_looking_minimum_interest;
    long best_object = -1;
    long results[130];
    short count = objects_in_sphere(0, _object_mask_mover | _object_mask_projectile | _object_mask_crate, &actor->position.body_location, &actor->position.head_position, 7.0f, results, 128);
    if (count > 0)
    {
        short i = 0;
        do
        {
            long object = results[i];
            if (object != actor->unit_index)
            {
                float value = actor_look_compute_object_interest(actor_index, &actor->desired_aiming_vector, object);
                if (object == old_interest && value > actor_looking_minimum_interest)
                    value *= actor_looking_current_interest_scale;
                short match_slot = 0;
                long scan_slot = 0;
                do
                {
                    if (actor->recent_interest_objects[scan_slot].index == object)
                    {
                        long elapsed = tls_game_time_globals()->time - actor->recent_interest_objects[match_slot].time;
                        long duration = actor_look_get_object_interest_time(actor_index, object);
                        if ((float)elapsed < (float)duration * 2.0f)
                            value = 0.0f;
                        else if ((float)elapsed < (float)duration * 3.0f)
                            value *= actor_looking_recent_interest_scale;
                        break;
                    }
                    match_slot = (short)(scan_slot + 1);
                    scan_slot = match_slot;
                } while (scan_slot < 4);
                if (value > best)
                {
                    best = value;
                    best_object = object;
                }
            }
            i = (short)(i + 1);
        } while (i < count);
    }
    actor->current_interest_object_index = best_object;
    if (best_object != -1)
    {
        actor->current_interest_object_interest = best;
        return;
    }
    actor->current_interest_object_interest = 0.0f;
}


static __forceinline real_vector3d *actor_looking_rotate_projected_vector(
    real_vector3d *vector, const real_vector3d *axis, float sine, float cosine, float scale)
{
    float cross_i = vector->j * axis->k - vector->k * axis->j;
    float cross_j = vector->k * axis->i - vector->i * axis->k;
    float cross_k = vector->i * axis->j - vector->j * axis->i;
    vector->i = axis->i * scale + vector->i * cosine - cross_i * sine;
    vector->j = axis->j * scale + vector->j * cosine - cross_j * sine;
    const float &cosine_k = vector->k * cosine;
    vector->k = axis->k * scale + cosine_k - cross_k * sine;
    return vector;
}

static inline void actor_looking_set_vector_k(real_vector3d *vector, float k)
{
    vector->k = k;
}

// @address 0x5824e0 ?actor_look_find_random_vector@@YA_NPBTreal_point3d@@PBTreal_vector3d@@_NMMMMPAT2@@Z
bool actor_look_find_random_vector(const real_point3d *center_point, const real_vector3d *base_vector, bool avoid_obstructions, float yaw_min,
    float yaw_max, float pitch_min, float pitch_max, real_vector3d *result_vector)
{
    real_vector3d axis;
    real_vector3d best_vector;
    float best_t = 0.0f;
    bool result = false;
    bool clear;
    axis.i = -base_vector->j;
    axis.j = base_vector->i;
    actor_looking_set_vector_k(&axis, 0.0f);
    best_vector = *global_forward3d;
    if (normalize3d(&axis) == 0.0f)
        axis = *global_left3d;
    long count = 0;
    do
    {
        float yaw = _real_random_range(tls_random_seed(), yaw_min, yaw_max);
        float pitch = _real_random_range(tls_random_seed(), pitch_min, pitch_max);
        float pitch_cosine = 0.0f;
        float pitch_sine = 0.0f;
        real_vector3d test_vector = *base_vector;
        float yaw_cosine = 0.0f;
        float yaw_sine = 0.0f;
        float scale = 0.0f;
        pitch_cosine = (float)cos(pitch);
        pitch_sine = (float)sin(pitch);
        float vector_i = test_vector.i;
        float axis_k = axis.k;
        scale = (axis.i * vector_i + axis.j * test_vector.j + axis_k * test_vector.k) * (1.0f - pitch_cosine);
        actor_looking_rotate_projected_vector(&test_vector, &axis, pitch_sine, pitch_cosine, scale);
        yaw_cosine = (float)cos(yaw);
        yaw_sine = (float)sin(yaw);
        real_vector3d *rotated = &test_vector;
        const real_vector3d *rotation_axis = global_up3d;
        float rotation_sine = yaw_sine;
        float rotation_cosine = yaw_cosine;
        float rotation_scale = (rotation_axis->i * rotated->i + rotation_axis->j * rotated->j + rotation_axis->k * rotated->k) * (1.0f - rotation_cosine);
        float rotation_cross_i = rotated->j * rotation_axis->k - rotated->k * rotation_axis->j;
        float rotation_cross_j = rotated->k * rotation_axis->i - rotated->i * rotation_axis->k;
        float rotation_cross_k = rotated->i * rotation_axis->j - rotated->j * rotation_axis->i;
        rotated->i = rotation_axis->i * rotation_scale + rotated->i * rotation_cosine - rotation_cross_i * rotation_sine;
        rotated->j = rotation_axis->j * rotation_scale + rotated->j * rotation_cosine - rotation_cross_j * rotation_sine;
        rotated->k = rotation_axis->k * rotation_scale + rotated->k * rotation_cosine - rotation_cross_k * rotation_sine;
        real_vector3d ray;
        ray.i = test_vector.i * 3.0f;
        ray.j = test_vector.j * 3.0f;
        ray.k = test_vector.k * 3.0f;
        collision_result collision;
        clear = !collision_test_vector(k_perception_collision_flags, false, center_point, &ray, -1, -1, -1, &collision);
        if (clear)
        {
            normalize3d(&test_vector);
            result = true;
            *result_vector = test_vector;
            break;
        }
        if (collision.t > best_t)
        {
            best_t = collision.t;
            best_vector = test_vector;
        }
        count = (short)(count + 1);
    } while (count < 10);
    if (!clear && best_t > 0.0f)
    {
        normalize3d(&best_vector);
        *result_vector = best_vector;
        result = true;
    }
    return result;
}

// @address 0x582eb8 ?actor_test_looking_direction@@YA_NJPBTreal_point3d@@PBTreal_vector3d@@MPAM@Z
bool actor_test_looking_direction(long actor_index, const real_point3d *center_point, const real_vector3d *base_vector, float distance, float *result_t)
{
    float t = 1.0f;
    collision_result collision;
    real_vector3d vector;
    scale_vector3d(base_vector, distance, &vector);
    bool clear = !collision_test_vector(k_perception_collision_flags, false, center_point, &vector, -1, -1, -1, &collision);
    if (!clear)
        t = collision.t;
    if (result_t)
        *result_t = t;
    return clear;
}

// @rdata 0x820242c0
static const float actor_looking_test_distance = 5.0f;

static __forceinline float actor_looking_test_dot(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + (a->j * b->j + a->k * b->k);
}

extern "C" {
// @address 0x2b768 k_actor_aiming_test_distance
const float k_actor_aiming_test_distance = 1.25f;
}

// match: 0xcceb0: float_control pragma preserves single-precision rounding in the alignment blend
#pragma float_control(precise, on, push)
// match: 0xcceb0: fenv_access pragma blocks fmadds contraction in the alignment blend
#pragma fenv_access(on)
static __forceinline float actor_looking_candidate_alignment(const real_vector3d *candidate, const real_vector3d *direction, float minimum)
{
    return actor_looking_test_dot(candidate, direction) > minimum ? actor_looking_test_dot(candidate, direction) : minimum;
}
// match: 0xcceb0: fenv_access pragma blocks fmadds contraction in the alignment blend
#pragma fenv_access(off)
// match: 0xcceb0: float_control pragma preserves single-precision rounding in the alignment blend
#pragma float_control(pop)

// @address 0xcceb0 ?test_stupid_aiming_direction@@YA_NJ_NPBTreal_point3d@@PBTreal_vector3d@@PAT2@PA_N@Z
bool test_stupid_aiming_direction(long actor_index, bool generate_new_vector, const real_point3d *center_point,
    const real_vector3d *base_vector, real_vector3d *result_vector, bool *modified_out)
{
    bool result = false;
    bool adjusted = false;
    actor_datum *actor = actor_looking_affect_actor_get(actor_index);
    if (actor->root_vehicle_index == -1 && !actor->flying && !actor->in_midair)
    {
        real_vector3d flat_direction = *base_vector;
        flat_direction.k = 0.0f;
        if (normalize3d(&flat_direction) > 0.0f)
        {
            float collision_t;
            if (actor_test_looking_direction(actor_index, center_point, &flat_direction, k_actor_aiming_test_distance, &collision_t))
            {
                if (result_vector)
                    *result_vector = flat_direction;
                result = true;
            }
            else
            {
                real_vector3d candidates[8];
                short best_index = -1;
                float best_score = 0.0f;
                for (short index = 0; index < 8; index++)
                {
                    candidates[index] = flat_direction;
                    float angle = (float)index * 0.7853982f;
                    float score = 1.0f;
                    float cosine = (float)cos(angle);
                    float sine = (float)sin(angle);
                    rotate_vector_about_axis(&candidates[index], global_up3d, sine, cosine);
                    if (!actor_test_looking_direction(actor_index, center_point, &candidates[index], actor_looking_test_distance, &collision_t))
                        score = collision_t * 0.2f;
                    score *= actor_looking_candidate_alignment(&candidates[index], &flat_direction, 0.6f);
                    if (score > best_score)
                    {
                        best_score = score;
                        best_index = index;
                    }
                }
                if (best_index != -1 && actor_looking_test_dot(&candidates[best_index], &flat_direction) < 0.8660254f)
                {
                    if (result_vector)
                        *result_vector = candidates[best_index];
                    adjusted = true;
                    result = true;
                }
            }
        }
    }
    if (modified_out)
        *modified_out = adjusted;
    return result;
}

// @address 0xe12d8 find_new_random_vector
bool find_new_random_vector(long actor_index, const real_vector3d *input_facing_vector, bool direction_from_idle, bool aiming, c_ai_direction *direction_out)
{
    bool result = false;
    actor_datum *actor = &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
    float x_min = 0.0f;
    float x_max = 0.0f;
    float y_min = 0.0f;
    float y_max = 0.0f;
    float scale = 1.0f;
    real_vector3d direction;
    character_look_properties *look_properties = character_definition_look_properties_get(actor->character_index);
    if (look_properties != 0)
    {
        if (actor->vehicle_driver_type > _actor_vehicle_driver_unknown)
            scale = 0.6f;

        if (aiming)
        {
            if (actor->current_interest_object_index != -1)
            {
                bool use_random;
                if (actor->gunner)
                    use_random = false;
                else if (actor->current_interest_object_interest > 0.5f)
                    use_random = true;
                else
                    use_random = _real_random_range(tls_random_seed(), 0.0f, 1.0f) < 0.33f;

                if (use_random)
                {
                    bool valid;
                    if ((actor->flags & FLAG(_actor_control_moving_bit)) == 0)
                    {
                        valid = true;
                    }
                    else
                    {
                        unit_datum *object = OBJECT_GET(actor->current_interest_object_index, unit_datum, _object_mask_all);
                        real_vector3d object_direction;
                        vector_from_points3d(&actor->position.body_position, &object->object.relative_position, &object_direction);
                        valid = valid_idle_vector(actor_index, input_facing_vector, aiming, &object_direction);
                    }

                    if (valid)
                    {
                        direction_out->to_object(actor->current_interest_object_index);
                        actor_interest_object_ignore(actor_index, actor->current_interest_object_index);
                        result = true;
                        // match: 0xe12d8: goto joins the shared li r26,1 / mr r3,r26 exit; an early return emits a second __restfpr_26/__restgprlr_25 epilogue.
                        goto done;
                    }
                }
            }

            direction = *input_facing_vector;
            direction.k = 0.0f;
            if (normalize3d(&direction) == 0.0f)
                direction = global_identity4x3->forward;
            x_min = -look_properties->maximum_aiming_deviation_yaw * scale;
            x_max = look_properties->maximum_aiming_deviation_yaw * scale;
            y_max = 0.0f;
            y_min = 0.0f;
        }
        else
        {
            if (direction_from_idle)
            {
                direction = actor->desired_aiming_vector;
            }
            else if (!actor->idle_major_direction.get(actor_index, _ai_direction_mode_look, 0, &direction, 0, 0))
            {
                direction = actor->facing_vector;
            }

            real_vector3d flat_direction = direction;
            flat_direction.k = 0.0f;
            if (normalize3d(&flat_direction) != 0.0f)
            {
                real_vector3d flat_idle = actor->desired_aiming_vector;
                flat_idle.k = 0.0f;
                if (normalize3d(&flat_idle) != 0.0f)
                {
                    const real_bounds *limits = (actor->state_mode == _actor_mode_combat)
                        ? &look_properties->combat_looking_delta_angles
                        : &look_properties->noncombat_looking_delta_angles;
                    if (direction_from_idle)
                    {
                        x_min = -limits->lower * scale;
                        x_max = limits->upper * scale;
                        y_min = -10.0f * 0.017453292f * scale;
                        y_max = 10.0f * 0.017453292f * scale;
                    }
                    else
                    {
                        float skew = signed_angle_between_vectors2d(&flat_idle.xy, &flat_direction.xy);
                        float angle = direction.i * flat_direction.i + direction.j * flat_direction.j + direction.k * flat_direction.k;
                        angle = ACTOR_LOOKING_PIN(angle, -1.0f, 1.0f);
                        angle = ::arccosine(angle);
                        if (direction.k < 0.0f)
                            angle = -angle;

                        x_min = skew - k_minor_axis_look_yaw_deviation;
                        x_max = skew + k_minor_axis_look_yaw_deviation;
                        y_min = angle - k_minor_axis_look_pitch_deviation;
                        y_max = angle + k_minor_axis_look_pitch_deviation;
                        x_min = ACTOR_LOOKING_MAX(x_min, -look_properties->maximum_looking_deviation_yaw * scale);
                        float yaw_limit = look_properties->maximum_looking_deviation_yaw * scale;
                        x_max = x_max > yaw_limit ? yaw_limit : x_max;
                        y_min = ACTOR_LOOKING_MAX(y_min, -look_properties->maximum_looking_deviation_pitch * scale);
                        float pitch_limit = look_properties->maximum_looking_deviation_pitch * scale;
                        y_max = y_max > pitch_limit ? pitch_limit : y_max;
                        x_min -= skew;
                        x_max -= skew;
                        y_min -= angle;
                        y_max -= angle;
                    }
                }
            }
        }

        {
            real_vector3d new_vector;
            if (actor_look_find_random_vector(&actor->position.head_position, &direction, true, x_min, x_max, y_min, y_max, &new_vector))
            {
                direction_out->to_vector(&new_vector);
                result = true;
            }
        }
    }

done:
    if (!result)
    {
        direction_out->to_vector(&actor->facing_vector);
    }
    return result;
}

// @rdata 0x82022e1c
static const float actor_looking_idle_time_scale = 0.5f;



enum
{
    _idle_vector_look = 0,
    _idle_vector_aim,
    _idle_vector_face,
    k_num_idle_vector_types
};

// @address 0x582f68 actor_generate_idle_vector
extern "C" unsigned char actor_generate_idle_vector(long actor_index, const real_vector3d *input_facing_vector,
    unsigned char generate_minor_axis, short vector_type, real_vector3d *random_vector,
    bool *gaze_point_valid, real_point3d *gaze_point)
{
    bool aim_adjusted;
    real_vector3d facing_vector;
    real_vector3d aim_vector;
    bool combat = vector_type != _idle_vector_look;
    unsigned char combat_flag = combat;
    bool changed = false;
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    if (combat_flag != 0 && actor->pathfinding_timeslice && ((actor->flags >> _actor_control_free_facing_vector_bit) & 1) != 0)
    {
        if (!actor->idle_major_direction.get(actor_index, _ai_direction_mode_aim, 0, &aim_vector, 0, 0))
            aim_vector = actor->desired_facing_vector;
        changed = test_stupid_aiming_direction(actor_index, true, &actor->position.head_position,
            &aim_vector, &facing_vector, &aim_adjusted);
        if (aim_adjusted)
        {
            actor->idle_major_timer = idle_time_get(actor_index, true, combat);
            actor->idle_minor_timer = idle_time_get(actor_index, false, combat);
            actor->idle_major_direction.to_vector(&facing_vector);
            actor->idle_minor_direction = actor->idle_major_direction;
            actor->flags |= FLAG(_actor_control_face_exactly_bit);
        }
    }
    if ((changed & 0xff) == 0)
    {
        unsigned char idle_valid;
        if (actor->idle_major_timer == 0)
            idle_valid = 0;
        else if ((actor->flags & FLAG(_actor_control_moving_bit)) == 0 && actor->idle_major_direction.direction_type == _ai_direction_object)
            idle_valid = 1;
        else
            idle_valid = valid_idle_vector(actor_index, input_facing_vector, 1, &actor->idle_major_direction);
        if ((idle_valid & 0xff) == 0)
        {
            c_ai_direction *idle_direction = &actor->idle_major_direction;
            changed = find_new_random_vector(actor_index, input_facing_vector, true, true, idle_direction);
            if ((changed & 0xff) != 0)
            {
                if (idle_direction->direction_type == _ai_direction_object)
                {
                    unsigned long *seed = tls_random_seed();
                    unsigned long random_value = random_seed_next(seed);
                    long interest_time = actor_look_get_object_interest_time(actor_index, actor->idle_major_direction.object_index);
                    unsigned long random_high = random_value >> 16;
                    float fraction = (float)random_high * (1.0f / 65535.0f);
                    float scale = fraction * actor_looking_idle_time_scale + 0.75f;
                    actor->idle_minor_timer = actor->idle_major_timer = (long)((float)interest_time * scale);
                }
                else
                    actor->idle_major_timer = idle_time_get(actor_index, true, combat);
                actor->idle_minor_direction = *idle_direction;
            }
        }
        if ((generate_minor_axis & 0xff) != 0)
        {
            if (actor->idle_minor_timer == 0 ||
                (valid_idle_vector(actor_index, input_facing_vector, 0, &actor->idle_minor_direction) & 0xff) == 0)
                changed = find_new_random_vector(actor_index, input_facing_vector, false, false, &actor->idle_minor_direction);
        }
        if ((changed & 0xff) != 0)
        {
            if (actor->idle_minor_direction.direction_type == _ai_direction_object)
                actor->idle_minor_timer = actor_look_get_object_interest_time(actor_index, actor->idle_minor_direction.object_index);
            else
                actor->idle_minor_timer = idle_time_get(actor_index, false, combat);
            long previous_time = actor->idle_major_timer;
            long best_time = actor->idle_minor_timer;
            if (best_time <= previous_time)
                best_time = previous_time;
            actor->idle_major_timer = best_time;
        }
    }
    long mode = 2 + (combat_flag != 0);
    bool got_direction;
    if (generate_minor_axis)
        got_direction = actor->idle_minor_direction.get(actor_index, (e_ai_direction_mode)mode,
            0, random_vector, gaze_point_valid, gaze_point);
    else
        got_direction = actor->idle_major_direction.get(actor_index, (e_ai_direction_mode)mode,
            0, random_vector, gaze_point_valid, gaze_point);
    if (!got_direction)
        *random_vector = actor->facing_vector;
    return 1;
}

extern "C" {
// @address 0x23a38 k_behavior_posture_info
}

static __forceinline long actor_looking_motor_program(long unit_index)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    return *(const long *)((const char *)unit + unit->unit.motor_state.offset);
}

static __forceinline bool actor_looking_currently_firing_burst(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    bool firing = false;
    if (actor->current_fire_target_type > _actor_fire_target_none)
        firing = actor->fire_state == _actor_fire_state_bursting;
    return firing;
}

static __forceinline void actor_looking_reset_idle_timers(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    short time = (short)game_seconds_to_ticks_round(1.0f);
    actor->idle_major_timer = time;
    actor->idle_minor_timer = time;
    actor->idle_major_direction.to_vector(&actor->facing_vector);
    actor->idle_minor_direction.to_vector(&actor->facing_vector);
}

static __forceinline bool actor_looking_variable_camera_up(long unit_index)
{
    long program = actor_looking_motor_program(unit_index);
    bool variable_up = false;
    if (program == _motor_program_biped_climb || program == _motor_program_biped_leap)
        variable_up = true;
    return variable_up;
}

static __forceinline void actor_looking_exact_facing(long actor_index, bool exact)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    if (exact)
        actor->output_control_flags |= FLAG(_unit_control_exact_facing_bit);
    else
        actor->output_control_flags &= ~FLAG(_unit_control_exact_facing_bit);
}

// @address 0xcbec8 ?actor_look_update@@YAXJ@Z
void actor_look_update(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(tls_actor_data(), actor_index);
    bool used_idle = false;
    bool exit_posture = false;
    bool has_look_point = false;
    real_point3d look_point;
    long posture = actor_get_posture(actor_index);
    long peek_type = _posture_category_none;
    if (posture != _ai_posture_none)
        peek_type = k_behavior_posture_info[posture].category;

    actor->idle_major_timer = (long)MAX((float)(actor->idle_major_timer - 1), 0.0f);
    actor->idle_minor_timer = (long)MAX((float)(actor->idle_minor_timer - 1), 0.0f);
    actor_update_look_interest(actor_index);
    actor->desired_aiming_vector = actor->facing_vector;
    actor->desired_looking_vector = actor->facing_vector;
    float looking_deviation;
    float aiming_deviation;
    float bounds[2];
    bool unrestricted_aim = false;
    if (actor_get_looking_bounds(actor_index, &looking_deviation, &aiming_deviation, &bounds[0], &bounds[1]))
    {
        bool has_override = false;
        real_vector3d reference = actor->facing_vector;
        bool used_override = false;
        if (actor->glance_timer > 0)
            has_override = true;
        if (TEST_BIT(actor->flags, _actor_control_free_facing_vector_bit) && TEST_BIT(FLAG(_motor_program_biped_ground) | FLAG(_motor_program_biped_airborne) | FLAG(_motor_program_biped_flying) | FLAG(_motor_program_biped_climb), actor_looking_motor_program(actor->unit_index)))
        {
            bool got_facing = false;
            if (posture == _ai_posture_none)
            {
                if (has_override && actor->glance_priority >= _glance_priority_face)
                {
                    if (actor->glance_direction.get(actor_index, _ai_direction_mode_alignment, 0, &reference, 0, 0))
                    {
                        used_override = true;
                        got_facing = true;
                    }
                }
                else if ((unsigned long)(actor->aim_type - 3) <= 1)
                {
                    if (actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, 0, &reference, 0, 0))
                        got_facing = true;
                }
            }
            if (!got_facing)
                reference = actor->facing_vector;
            actor->desired_facing_vector = reference;
            actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
        }

        {
            real_vector3d direction;
            bool got_aim = false;
            if (actor_looking_currently_firing_burst(actor_index) && !actor->abort_burst)
            {
                direction = actor->current_fire_target_aim_vector;
                got_aim = normalize3d(&direction) > 0.0f;
            }
            else if (has_override && (actor->glance_priority >= _glance_priority_face ||
                                      (actor->glance_priority >= _glance_priority_aim && actor->aim_type < _aim_type_facing_fixed)))
            {
                if (actor->glance_direction.get(actor_index, _ai_direction_mode_aim, 0, &direction, 0, 0))
                {
                    got_aim = true;
                    unrestricted_aim = true;
                    used_override = true;
                }
            }
            else
            {
                switch (actor->aim_type)
                {
                case _aim_type_default:
                    if (actor->aim_direction.get(actor_index, _ai_direction_mode_aim, 0, &direction, 0, 0))
                    {
                        got_aim = true;
                        break;
                    }
                case _aim_type_none:
                case _aim_type_facing:
                    if ((short)actor->state_mode >= _actor_mode_combat && TEST_BIT(actor->flags, _actor_control_moving_bit))
                    {
                        c_ai_direction movement = {};
                        movement.to_movement();
                        if (movement.get(actor_index, _ai_direction_mode_aim, 0, &direction, 0, 0))
                        {
                            got_aim = true;
                            unrestricted_aim = true;
                        }
                        break;
                    }
                case _aim_type_idle:
                    if (allow_idle_looking(actor_index, true) &&
                        actor_generate_idle_vector(actor_index, &reference, false, _idle_vector_aim, &direction, 0, 0))
                    {
                        if (!TEST_BIT(actor->flags, _actor_control_moving_bit))
                            unrestricted_aim = true;
                        used_idle = true;
                        got_aim = true;
                    }
                    break;
                case _aim_type_facing_fixed:
                    if (actor->aim_direction.get(actor_index, _ai_direction_mode_aim, 0, &direction, 0, 0))
                    {
                        got_aim = true;
                        if (peek_type == _posture_category_open)
                        {
                            exit_posture = true;
                            aiming_deviation = 0.70710677f;
                        }
                    }
                    break;
                }
            }

            if (got_aim && (TEST_BIT(actor->flags, _actor_control_free_facing_vector_bit) || unrestricted_aim ||
                            (posture == _ai_posture_none && TEST_BIT(actor->flags, _actor_control_moving_forced_by_aiming_bit)) ||
                            actor_look_valid_aim_vector(aiming_deviation, &actor->facing_vector, &direction,
                                                        actor->flying)))
            {
                actor->desired_aiming_vector = direction;
                actor->flags |= FLAG(_actor_control_aiming_succeeded_bit);
            }
            else if (exit_posture)
            {
                if (!motor_animation_busy(actor->unit_index))
                    actor_exit_posture(actor_index);
                actor->desired_aiming_vector = direction;
                actor->flags |= FLAG(_actor_control_aiming_succeeded_bit);
            }
            else
            {
                if (allow_idle_looking(actor_index, true) &&
                    actor_generate_idle_vector(actor_index, &reference, false, _idle_vector_face, &direction, 0, 0))
                {
                    got_aim = true;
                    used_idle = true;
                    actor->desired_aiming_vector = direction;
                    actor->flags |= FLAG(_actor_control_aiming_succeeded_bit);
                }
                if (!got_aim)
                {
                    actor->flags &= ~FLAG(_actor_control_aiming_succeeded_bit);
                    actor->desired_aiming_vector = actor->desired_facing_vector;
                }
            }
        }
        {
            real_vector3d direction;
            bool got_look = false;
            if (has_override && (actor->aim_type < _aim_type_facing_fixed || actor->glance_priority >= _glance_priority_face))
            {
                if (actor->glance_direction.get(actor_index, _ai_direction_mode_look, 0, &direction,
                                                       &has_look_point, &look_point))
                {
                    used_override = true;
                    got_look = true;
                }
            }
            else
            {
                switch (actor->look_type)
                {
                case _look_type_none:
                case _look_type_idle:
                    if (actor->aim_type < _aim_type_facing_fixed && actor->situation.highest_prop_class < _prop_class_uninspected_orphan &&
                        !((short)actor->state_mode >= _actor_mode_combat && TEST_BIT(actor->flags, _actor_control_moving_bit)) &&
                        allow_idle_looking(actor_index, false))
                    {
                        if (actor_generate_idle_vector(actor_index, &reference, true, _idle_vector_look, &direction, &has_look_point, &look_point))
                        {
                            used_idle = true;
                            got_look = true;
                        }
                    }
                    else
                    {
                        direction = actor->desired_aiming_vector;
                        got_look = true;
                    }
                    break;
                case _look_type_default:
                    if (actor->look_direction.get(actor_index, _ai_direction_mode_look, 0, &direction,
                                                             &has_look_point, &look_point))
                        got_look = true;
                    break;
                }
            }
            if (got_look)
                actor->desired_looking_vector = direction;
            else
                actor->desired_looking_vector = actor->facing_vector;
        }
        if (!used_idle)
            actor_looking_reset_idle_timers(actor_index);
        if (used_override && actor->glance_direction.direction_type == _ai_direction_object)
            actor_interest_object_ignore(actor_index, actor->glance_direction.object_index);
    }
    if (!actor->flying && !actor_looking_variable_camera_up(actor->unit_index))
    {
        actor->desired_facing_vector.k = 0.0f;
        if (normalize3d(&actor->desired_facing_vector) == 0.0f)
            actor->desired_facing_vector = actor->facing_vector;
    }
    if (actor->glance_timer > 0)
    {
        if (--actor->glance_timer <= 0)
            actor->glance_priority = _glance_priority_look;
    }
    if (actor->emotion_ticks > 0)
    {
        if (--actor->emotion_ticks <= 0)
            unit_set_emotional_state(actor->unit_index, -1, 1.0f, 2.5f);
    }
    actor->output_facing_vector = actor->desired_facing_vector;
    actor->output_aiming_vector = actor->desired_aiming_vector;
    actor->output_looking_vector = actor->desired_looking_vector;
    actor_looking_exact_facing(actor_index, TEST_BIT(actor->flags, _actor_control_face_exactly_bit));
    if (has_look_point)
    {
        actor->output_control_flags |= FLAG(_unit_control_gaze_bit);
        actor->output_gaze_position = look_point;
    }
    if (actor->combat_status < _actor_combat_status_alert && (short)actor->state_mode < _actor_mode_combat && actor->output_movement_type != _actor_movement_type_combat &&
        actor->output_movement_type != _actor_movement_type_armored)
        actor->output_aiming_speed = _unit_aiming_speed_casual;
    else
        actor->output_aiming_speed = _unit_aiming_speed_alert;
}
