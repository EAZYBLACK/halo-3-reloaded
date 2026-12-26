// blamlibxbox/character_physics.obj: from the records 0xabe40 0xe1640 0xe24a0 0xe29b8 0xe6e60 0x10b600 0x10b880 0x2b1610
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "physics/character_physics_globals.h"
// @address 0x1201ebc game_time_globals
// @address 0x1201ea8 object_header_data
// @address 0x3b08c k_real_math_zero_vector3d_storage
// @address 0x2496c k_real_math_epsilon_storage
#include "math/real_math_constants.h"
#include "physics/character_physics_mode_melee.h"
#include "math/matrix_math_types.h"
#include "game/game_globals.h"
#include "game/player_information_definition.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "tag_files/tag_types.h"
#include "objects/object_reference_types.h"
#include "physics/character_physics_output.h"
#include "physics/character_physics_input.h"
#include "phys/phys_collide.h"
#include <ppcintrinsics.h>
#include <stdlib.h>
#include <string.h>
#include "objects/objects.h"
#include "physics/character_physics.h"
#include "physics/havok.h"
#include "objects/object_datum.h"
#include "objects/object_early_movers.h"
#include "animations/animation_manager.h"
#include "physics/havok_contact_points.h"
#include "scenario/scenario.h"
#include "physics/havok_component.h"
#include <math.h>
#include "physics/character_physics_component.h"


#include "physics/character_physics_move_input.h"
#include "physics/havok_component_class.h"
#include "physics/havok_component_datum_access.h"
#include "objects/object_header_access.h"
#include "game/game_time_inline.h"
#include "physics/character_physics_move_output.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/character_physics_mode_flying.h"
#include "physics/character_physics_mode_sentinel.h"
#include "math/real_math_types.h"

#include "physics/character_physics_definition_types.h"
#include "math/real_math_functions.h"
#include "math/real_math.h"
#include "memory/datum_index.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "physics/physics_model_definition_types.h"
#include "physics/havok_constants_types.h"


// match: 0xf2810: returning the threshold through a one-field struct keeps the comparison operand in its own register.
struct s_melee_magnitude_threshold { float value; };



static __forceinline real_vector3d *character_physics_scale_vector(const real_vector3d *const &vector, float scale, real_vector3d *result) {
    result->i = scale * vector->i;
    result->j = scale * vector->j;
    result->k = scale * vector->k;
    return result;
}
static __forceinline float character_physics_dot(const real_vector3d *a, const real_vector3d *const &b) {
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline real_vector3d *character_physics_cross(const real_vector3d *a, const real_vector3d *b, real_vector3d *result) {
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = a->j * b->k - a->k * b->j;
    result->j = j;
    result->k = k;
    return result;
}


static __forceinline short character_physics_controlling_body(const c_havok_component *component) {
    long index = component->m_object_postion_controlling_rigid_body_index;
    return (short)((index >= 0 && index < component->m_rigid_bodies.getSize()) ? index : -1);
}
static __forceinline long character_physics_finite_inertia(const c_havok_component *component, short index) {
    return _rotl(~(unsigned long)component->m_rigid_bodies[index].m_flags, 32 - c_havok_component::c_rigid_body::_has_infinite_inertia_tensor_bit) & 1;
}


static __forceinline bool character_physics_test_flags(unsigned long flags, long bit) { return (bool)((flags >> bit) & 1); }
static __forceinline long character_physics_object_local_physics_get(long index) {
    long result = -1;
    object_datum *object = OBJECT_GET(index, object_datum, NONE);
    if (character_physics_test_flags(object->physics_flags, _object_was_in_local_physics_bit) || character_physics_test_flags(object->physics_flags, _object_in_local_physics_bit))
        result = object->local_physics_space_object_index;
    return result;
}
static __forceinline long character_physics_object_accepted_physics_get(long index) {
    long result = -1;
    object_datum *object = OBJECT_GET(index, object_datum, NONE);
    if (character_physics_test_flags(object->physics_flags, _object_accepted_local_physics_bit) &&
        (character_physics_test_flags(object->physics_flags, _object_was_in_local_physics_bit) || character_physics_test_flags(object->physics_flags, _object_in_local_physics_bit)))
        result = object->local_physics_space_object_index;
    return result;
}
#define character_physics_flags_set(flags, bit, value) ((value) ? (*(flags) |= (1 << (bit))) : (*(flags) &= ~(1 << (bit))))
static __forceinline bool character_physics_early_mover_velocity(
    long index, real_vector3d *linear, real_vector3d *angular, bool linear_velocity, bool angular_velocity)
{
    real_point3d origin;
    ::object_get_center_of_mass(index, &origin);
    return ::object_get_early_mover_local_space_velocity(index, &origin,
        linear, angular, linear_velocity, angular_velocity);
}
static __forceinline long character_physics_phantom_count(c_havok_component *component) {
    long result;
    if (!component->m_bodies_in_phantom) result = 0; else result = component->m_bodies_in_phantom->getSize();
    return result;
}
static __forceinline void character_physics_phantom_info(c_havok_component *component, long index, long *object, long *body, long *material) {
    const c_havok_component::s_body_in_phantom *phantom = &(*component->m_bodies_in_phantom)[index];
    *object = phantom->object_index; *body = phantom->rigid_body_index; *material = phantom->physics_model_material_index;
}


struct s_melee_clamp_data;
// @address 0x22578 k_real_zero_storage
static __forceinline const real_vector3d &character_physics_init_zero() {
    return *global_zero_vector3d;
}



__forceinline void c_character_physics_mode_melee_datum::initialize() {
    m_maximum_distance = k_real_zero_storage;
    m_flags.set_unsafe(0);
    m_melee_target_biped_index = -1;
    m_melee_ticks_until_attack = -1;
    m_initial_aiming_vector = character_physics_init_zero();
    m_initial_velocity = character_physics_init_zero();
    m_exit_invisible_crouched_uber_melee_offset = 0;
}

// @address 0x8e62c3 enable_flight_noise
bool enable_flight_noise;

static __forceinline float character_physics_magnitude_squared(const real_vector3d *vector) {
    return vector->i * vector->i + vector->j * vector->j + vector->k * vector->k;
}
static __forceinline float character_physics_magnitude(const real_vector3d *vector) {
    return (float)sqrt(character_physics_magnitude_squared(vector));
}
static __forceinline real_vector3d *character_physics_point_from_line(
    const real_vector3d *point, const real_vector3d *direction, const float &distance, real_vector3d *result)
{
    result->i = point->i + direction->i * distance;
    result->j = point->j + direction->j * distance;
    result->k = point->k + direction->k * distance;
    return result;
}
static __forceinline real_vector3d *character_physics_add_vectors(const real_vector3d *a, const real_vector3d *b, real_vector3d *result) {
    result->i = a->i + b->i;
    result->j = a->j + b->j;
    result->k = a->k + b->k;
    return result;
}
static __forceinline real_vector3d *character_physics_multiply_vectors(const real_vector3d *a, const real_vector3d *b, real_vector3d *result) {
    result->i = a->i * b->i;
    result->j = a->j * b->j;
    result->k = a->k * b->k;
    return result;
}


static __forceinline void character_physics_set_animation(s_character_physics_update_output_datum *output, int animation)
{
    output->animation_state = (s_character_physics_update_output_datum::e_animation_state)animation;
}

#if defined(_XBOX) && !defined(__clang__)
// match: 0xf2810: 0.0f compares load at -0x23f0 off the shared k_real_math_epsilon_storage base; 0.0f adds a lis each
#define k_character_physics_real_zero (&k_real_math_epsilon_storage)[-2300]
#else
#define k_character_physics_real_zero 0.0f
#endif

static __forceinline void character_physics_animate_ground(s_character_physics_update_output_datum *output, const s_character_physics_update_input_datum *input)
{
    if (input->throttle.i != k_character_physics_real_zero ||
        input->throttle.j != k_character_physics_real_zero ||
        input->throttle.k != k_character_physics_real_zero)
    {
        if (fabs(input->throttle.i) < fabs(input->throttle.j))
        {
            if (input->throttle.j < k_character_physics_real_zero)
                character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_right);
            else
                character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_left);
        }
        else if (input->throttle.i < k_character_physics_real_zero)
            character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_back);
        else
            character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_front);
    }
}

static __forceinline void character_physics_animate_flying(s_character_physics_update_output_datum *output, const s_character_physics_update_input_datum *input)
{
    character_physics_set_animation(output, s_character_physics_update_output_datum::_state_idle);
    if (fabs(input->throttle.i) < fabs(input->throttle.j))
    {
        if (input->throttle.j < -0.0001f)
            character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_right);
        else if (input->throttle.j > k_real_math_epsilon_storage)
            character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_left);
    }
    else if (input->throttle.i < -0.0001f)
        character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_back);
    else if (input->throttle.i > k_real_math_epsilon_storage)
        character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_front);
}


static __forceinline float character_physics_tenth_float(void)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0xf2810: 0.1f loads at -0x1b50 off the shared k_real_math_epsilon_storage base; 0.1f adds a lis
    return (&k_real_math_epsilon_storage)[-1748];
#else
    return 0.1f;
#endif
}

static __forceinline s_melee_magnitude_threshold melee_magnitude_threshold_make(float value)
{
    s_melee_magnitude_threshold result = {value};
    return result;
}
static __forceinline void character_physics_melee_animation(
    s_character_physics_update_output_datum *output, const s_character_physics_update_input_datum *input)
{
    if (input->melee.has_target == 0)
        return;
    
    if (input->melee.target_distance >= melee_magnitude_threshold_make(character_physics_tenth_float()).value)
        character_physics_set_animation(output, s_character_physics_update_output_datum::_state_move_front);
}



static const float k_character_physics_ground_max = 3.402823466e+38f;
static const float k_character_physics_ground_one = 1.0f;
static const float k_character_physics_ground_zero = 0.0f;
static __forceinline float character_physics_ground_one() { return k_character_physics_ground_one; }
static __forceinline float character_physics_snap_movement(float value) {
    long sign;
    if (value != k_character_physics_ground_zero) {
        if (!(value >= k_character_physics_ground_zero)) sign = -1;
        else sign = 1;
    } else sign = 0;
    return (float)__fsel((float)fabs(value) - 0.92f, (double)sign, value);
}


// @address 0xf2810 ?update_animation@c_character_physics_component@@AAAXPAUs_character_physics_update_output_datum@@PBUs_character_physics_update_input_datum@@@Z
void c_character_physics_component::update_animation(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input)
{
    if ((physics_input->flags & FLAG(s_character_physics_update_input_datum::_urgent_transition_to_idle_state_bit)) != 0)
    {
        physics_output->animation_state_urgent = true;
        character_physics_set_animation(physics_output, s_character_physics_update_output_datum::_state_idle);
        return;
    }
    switch (m_mode)
    {
    case _mode_ground:
        character_physics_animate_ground(physics_output, physics_input);
        return;
    case _mode_flying:
        character_physics_animate_flying(physics_output, physics_input);
        return;
    case _mode_dead:
        return;
    case _mode_melee:
        character_physics_melee_animation(physics_output, physics_input);
        return;
    case _mode_posture:
    case _mode_climbing:
        if (!get_mode_sentinel()->is_climbing())
            return;
        {
            float vertical = physics_input->throttle.k;
            if (!(vertical >= k_character_physics_real_zero))
                character_physics_set_animation(physics_output, s_character_physics_update_output_datum::_state_climb_down);
            else if (!(vertical <= k_character_physics_real_zero))
                character_physics_set_animation(physics_output, s_character_physics_update_output_datum::_state_climb_up);
            else
                character_physics_set_animation(physics_output, s_character_physics_update_output_datum::_state_idle);
        }
        return;
    default:
        // match: 0xf2810: unreachable hint omits dead branch check
        __assume(0);
    }
}

// @address 0x11b4c8 ?character_physics_move_input_datum_initialize@@YAXPAUs_character_physics_move_input_datum@@PAVc_character_physics_component@@PBUs_character_physics_definition@@JJ_N3333333PBTreal_point3d@@PBTreal_vector3d@@55@Z
void character_physics_move_input_datum_initialize(s_character_physics_move_input_datum *physics_input, c_character_physics_component *character_physics_component,
    const s_character_physics_definition *character_physics_definition, long object_index, long havok_component_index,
    bool at_rest, bool airborne, bool running_custom_animation_with_no_translation, bool recovering_from_jump, bool jumped, bool climb_anything,
    bool does_not_climb_ladders, bool ground_plane_relative_slopes,
    const real_point3d *position, const real_vector3d *up, const real_vector3d *aiming, const real_vector3d *throttle)
{
    physics_input->accepted_early_mover_object_index = character_physics_object_accepted_physics_get(object_index);
    physics_input->early_mover_object_index = character_physics_object_local_physics_get(object_index);
    physics_input->mode = character_physics_component->m_mode;
    physics_input->sub_initialized = false;
    physics_input->character_physics_definition = character_physics_definition;
    physics_input->object_index = object_index;
    physics_input->havok_component_index = havok_component_index;
    physics_input->flags = 0;
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_at_rest_bit, at_rest);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_airborne_bit, airborne);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_running_custom_animation_with_no_translation_bit, running_custom_animation_with_no_translation);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_recovering_from_jump_bit, recovering_from_jump);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_jumped_bit, false);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_climb_anything_bit, climb_anything);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_ground_plane_relative_slopes_bit, climb_anything);
    character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_does_not_climb_ladders_bit, does_not_climb_ladders);
    real_vector3d angular;
    if (character_physics_early_mover_velocity(object_index, &physics_input->early_mover_localized_velocity, &angular, true, true)) character_physics_flags_set(&physics_input->flags, s_character_physics_move_input_datum::_has_early_mover_localized_velocity_bit, true);
    else physics_input->early_mover_localized_velocity = *global_zero_vector3d;
    physics_input->position = *position;
    physics_input->up = *up;
    physics_input->aiming = *aiming;
    physics_input->throttle = *throttle;
}

// @address 0x11b748 ?move@c_character_physics_component@@QAAXPAUs_character_physics_move_output_datum@@PBUs_character_physics_move_input_datum@@@Z
void c_character_physics_component::move(s_character_physics_move_output_datum *physics_output, const s_character_physics_move_input_datum *physics_input) {
    // match: 0x11b748: pointer __restrict qualifier prevents alias reload
    s_character_physics_move_output_datum * __restrict out = physics_output;
    out->flags = 0;
    out->ground = k_invalid_contact_point_reference;
    out->bumped_object_index = -1;
    out->localized_physics_in_use_object_index = -1;
    out->flags |= FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit);
    switch (m_mode) {
    case _mode_ground: get_mode_ground()->move(out, physics_input); break;
    case _mode_flying: break;
    case _mode_dead: get_mode_dead()->move(out, physics_input); break;
    case _mode_posture: case _mode_climbing: get_mode_sentinel()->move(out, physics_input); break;
    case _mode_melee: break;
    // match: 0x11b748: unreachable hint omits dead branch check
    default: __assume(0);
    }
    long object_index = out->localized_physics_in_use_object_index != -1 ? out->localized_physics_in_use_object_index : physics_input->accepted_early_mover_object_index;
    if (physics_input->early_mover_object_index != -1 && object_index == physics_input->early_mover_object_index) {
        object_datum *object = OBJECT_GET(physics_input->early_mover_object_index, object_datum, NONE);
        if (object->havok_component_index != -1) {
            c_havok_component *component = &(
                (c_havok_component *)g_havok_component_data->data)[datum_index_to_absolute_index(object->havok_component_index)];
            _object_definition *definition = (_object_definition *)tag_get(NONE, object->definition_index);
            s_model_definition *model = (s_model_definition *)tag_get(NONE, definition->model.index);
            s_physics_model_definition *physics = (s_physics_model_definition *)tag_get(NONE, model->physics_model_index);
            long count = character_physics_phantom_count(component);
            for (long index = 0; index < count; index++) {
                long body_object, body_index, material_index;
                character_physics_phantom_info(component, index, &body_object, &body_index, &material_index);
                if (body_object == physics_input->object_index) {
                    s_physics_model_material *material = &((s_physics_model_material *)physics->materials.address)[material_index];
                    s_physics_model_phantom_type *phantom = &((s_physics_model_phantom_type *)physics->phantom_types.address)[material->phantom_type_block_index];
                    if ((phantom->flags >> _physics_model_phantom_flag_localizes_physics_bit) & 1) { out->flags |= FLAG(s_character_physics_move_output_datum::_localized_physics_accepted_bit); break; }
                }
            }
        }
    }
    if (out->flags & FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit)) m_flags |= FLAG(_no_contact_with_ground_bit); else m_flags &= ~FLAG(_no_contact_with_ground_bit);
}

// @address 0x2c6f50 ?set_mode@c_character_physics_component@@QAAXW4e_mode@1@@Z
void c_character_physics_component::set_mode(e_mode new_mode) {
    e_mode previous_mode = (e_mode)m_mode;
    bool melee_rebuild;
    if (m_mode == _mode_melee && ((c_character_physics_mode_melee_datum *)m_character_physics_mode_datum_buffer)->is_running_invisible_crouched_uber_melee()) melee_rebuild = true;
    else melee_rebuild = false;
    if (m_mode != _mode_none) {
        switch ((e_mode)m_mode) {
        case _mode_ground: get_mode_ground()->dispose(); break;
        case _mode_flying: get_mode_flying()->dispose(); break;
        case _mode_dead: get_mode_dead()->dispose(); break;
        case _mode_melee: character_physics_mode_melee_datum_dispose((const s_melee_clamp_data *)m_character_physics_mode_datum_buffer, m_object_index); break;
        case _mode_posture: case _mode_climbing: get_mode_sentinel()->dispose(m_object_index); break;
        // match: 0x2c6f50: unreachable hint omits dead branch check
        default: __assume(0);
        }
    }
    m_mode = (unsigned char)new_mode;
    switch ((e_mode)m_mode) {
    case _mode_ground: get_mode_ground()->initialize(); break;
    case _mode_flying: get_mode_flying()->initialize(); break;
    case _mode_dead: get_mode_dead()->initialize(); break;
    case _mode_melee: ((c_character_physics_mode_melee_datum *)m_character_physics_mode_datum_buffer)->initialize(); break;
    case _mode_posture: case _mode_climbing: {
        real_point3d origin;
        object_get_origin(m_object_index, &origin);
        get_mode_sentinel()->initialize(m_mode == _mode_climbing, &origin);
        break;
    }
    // match: 0x2c6f50: unreachable hint omits dead branch check
    default: __assume(0);
    }
    if (previous_mode != (e_mode)m_mode &&
        (melee_rebuild || previous_mode == _mode_dead || m_mode == _mode_dead || previous_mode == _mode_posture ||
            previous_mode == _mode_climbing || m_mode == _mode_posture || m_mode == _mode_climbing))
        ::havok_object_rebuild(m_object_index, 0);
}

static __forceinline bool character_physics_uses_player_control(const s_character_physics_definition *definition)
{
    return ((definition->flags >> s_character_physics_definition::_use_player_physics_bit) & 1) != 0;
}
// match: 0xf1498: retain the accessor locals and inline boundaries used by the rotation operand ties.
static __forceinline object_header_datum *character_physics_object_header_get(long object_index) {
    long absolute_index = object_index & 0xffff;
    object_header_datum *header = &((object_header_datum *)object_header_data->data)[absolute_index];
    return header;
}
static __forceinline object_datum *character_physics_object_get_and_verify_type(long object_index) {
    object_header_datum *header = character_physics_object_header_get(object_index);
    object_datum *object = (object_datum *)header->datum;
    return object;
}
static __forceinline c_havok_component *character_physics_havok_component_get(long havok_component_index) {
    long absolute_index = havok_component_index & 0xffff;
    c_havok_component *component = &((c_havok_component *)g_havok_component_data->data)[absolute_index];
    return component;
}
static __forceinline short character_physics_controlling_rigid_body_index(const c_havok_component *component) {
    return (short)((component->m_object_postion_controlling_rigid_body_index >= 0 
        && component->m_object_postion_controlling_rigid_body_index < component->m_rigid_bodies.getSize())
            ? component->m_object_postion_controlling_rigid_body_index
            : -1);
}
static __forceinline long character_physics_rigid_body_finite_inertia(const c_havok_component *component, long rigid_body_index) {
    const c_havok_component::c_rigid_body *rigid_body = &component->m_rigid_bodies[rigid_body_index];
    return _rotl(~(unsigned long)rigid_body->m_flags, 32 - c_havok_component::c_rigid_body::_has_infinite_inertia_tensor_bit) & 1;
}
static __forceinline bool character_physics_physics_flag_test(const unsigned long *flags, long bit) { return (bool)((*flags >> bit) & 1); }
static __forceinline long character_physics_accepted_local_physics_object_get(long object_index) {
    object_datum *object = character_physics_object_get_and_verify_type(object_index);
    long result = -1;
    bool accepted = character_physics_physics_flag_test(&object->physics_flags, _object_accepted_local_physics_bit);
    bool bit1 = character_physics_physics_flag_test(&object->physics_flags, _object_was_in_local_physics_bit);
    bool bit2 = character_physics_physics_flag_test(&object->physics_flags, _object_in_local_physics_bit);
    if (accepted && (bit1 || bit2)) result = object->local_physics_space_object_index;
    return result;
}
static __forceinline long character_physics_local_physics_object_get(long object_index) {
    object_datum *object = character_physics_object_get_and_verify_type(object_index);
    long result = -1;
    bool bit1 = character_physics_physics_flag_test(&object->physics_flags, _object_was_in_local_physics_bit);
    bool bit2 = character_physics_physics_flag_test(&object->physics_flags, _object_in_local_physics_bit);
    if (bit1 || bit2) result = object->local_physics_space_object_index;
    return result;
}
static __forceinline float character_physics_dot_product(const real_vector3d *a, const real_vector3d *b) {
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline real_vector3d *character_physics_cross_product(const real_vector3d *a, const real_vector3d *b, real_vector3d *result) {
    float i = a->j * b->k - a->k * b->j;
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = i;
    result->j = j;
    result->k = k;
    return result;
}


// @address 0xf1498 character_physics_update_input_datum_initialize
extern "C" void character_physics_update_input_datum_initialize(long object_index, s_character_physics_update_input_datum *physics_input,
        c_character_physics_component *character_physics_component,
    const s_character_physics_definition *character_physics_definition, long havok_component_index, const c_animation_manager *animation_manager,
    float movement_scale, e_havok_group havok_group, bool connected_to_physics, bool playing_turning_animation, bool animation_control_exact_facing, bool ignore_animation_translation,
    bool at_rest, bool airborne, bool has_contact_with_ground, bool slipping, bool stunned, bool climb_anything,
    bool ground_plane_relative_slopes, bool magic_deceleration,
    float gravity, float boost_power, const real_vector3d *throttle, const real_point3d *position,
    const real_vector3d *forward, const real_vector3d *up, const real_vector3d *desired_facing_vector, const real_vector3d *aiming,
    const real_vector3d *velocity, const phys_shape *shape_switch_request)
{
    c_havok_component *havok_component = character_physics_havok_component_get(havok_component_index);
    physics_input->accepted_early_mover_object_index = character_physics_accepted_local_physics_object_get(object_index);
    physics_input->early_mover_object_index = character_physics_local_physics_object_get(object_index);
    physics_input->mode = character_physics_component->m_mode;
    physics_input->character_physics_definition = character_physics_definition;
    physics_input->havok_component_index = havok_component_index;
    physics_input->movement_scale = movement_scale;
    physics_input->havok_group = havok_group;
    physics_input->animation_manager = animation_manager;
    physics_input->flags = 0;
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_connected_to_physics_bit, connected_to_physics);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_at_rest_bit, at_rest);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_airborne_bit, airborne);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_has_contact_with_ground_bit, has_contact_with_ground);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_slipping_bit, slipping);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_stunned_bit, stunned);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_climb_anything_bit, climb_anything);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_ground_plane_relative_slopes_bit, ground_plane_relative_slopes);
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_physically_controlled_rotation_bit, character_physics_controlling_rigid_body_index(havok_component) != -1 &&
        character_physics_rigid_body_finite_inertia(havok_component, character_physics_controlling_rigid_body_index(havok_component)));
    character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_magic_deceleration_bit, magic_deceleration);
    real_vector3d angular_velocity;
    if (character_physics_early_mover_velocity(object_index, &physics_input->early_mover_localized_velocity, &angular_velocity, true, true))
        character_physics_flags_set(&physics_input->flags, s_character_physics_update_input_datum::_has_early_mover_localized_velocity_bit, true);
    else
        physics_input->early_mover_localized_velocity = k_real_math_zero_vector3d_storage;
    physics_input->gravity = gravity;
    physics_input->boost_power = boost_power;
    physics_input->throttle = *throttle;
    physics_input->position = *position;
    physics_input->forward = *forward;
    physics_input->up = *up;
    physics_input->aiming = *aiming;
    physics_input->desired_facing_vector = *desired_facing_vector;
    physics_input->velocity = *velocity;
    physics_input->shape_switch_request = shape_switch_request;
    physics_input->desired_movement_speed = k_real_math_zero_vector3d_storage;
    physics_input->acceleration_maximum = 4.8f;
    physics_input->airborne_acceleration_maximum = 0.0f;
    physics_input->sub_initialized = false;
    if (physics_input->animation_manager->valid() && !ignore_animation_translation)
    {
        real_vector3d motion;
        float yaw_rate;
        animation_manager->read_state_motion_data(object_index, &motion, &yaw_rate);
        character_physics_scale_vector(&motion, physics_input->movement_scale, &physics_input->desired_movement_speed);
        if (fabs(yaw_rate) >= 0.0001f)
        {
            real_vector3d new_forward = physics_input->forward;
            float angle = yaw_rate * game_time_globals->tick_length;
            rotate_vector_about_axis(&new_forward, &physics_input->up, sin(angle), cos(angle));
            normalize3d(&new_forward);
            if (animation_control_exact_facing && playing_turning_animation)
            {
                float facing_dot = character_physics_dot_product(desired_facing_vector, &physics_input->forward);
                if (facing_dot > 0.5f)
                {
                    real_vector3d old_cross, new_cross;
                    character_physics_cross_product(desired_facing_vector, &physics_input->forward, &old_cross);
                    character_physics_cross_product(desired_facing_vector, &new_forward, &new_cross);
                    bool overshoot = false;
                    if (facing_dot > 0.99f)
                    {
                        float new_dot = character_physics_dot_product(desired_facing_vector, &new_forward);
                        if (new_dot < facing_dot)
                            overshoot = true;
                    }
                    if (character_physics_dot_product(&old_cross, &physics_input->up) * character_physics_dot_product(&new_cross, &physics_input->up) <= 0.0f || overshoot)
                    {
                        new_forward = *desired_facing_vector;
                        character_physics_cross_product(&physics_input->up, &new_forward, &old_cross);
                        character_physics_cross_product(&old_cross, &physics_input->up, &new_forward);
                        normalize3d(&new_forward);
                        physics_input->flags |= FLAG(s_character_physics_update_input_datum::_urgent_transition_to_idle_state_bit);
                    }
                }
            }
            physics_input->forward = new_forward;
        }
    }
}

// @address 0xf6cb8 ?character_physics_update_input_datum_initialize_ground@@YAXPAUs_character_physics_update_input_datum@@PAVc_character_physics_component@@_N22MM@Z
void character_physics_update_input_datum_initialize_ground(s_character_physics_update_input_datum *physics_input,
    c_character_physics_component *character_physics_component, bool disable_player_physics, bool walking, bool affected_by_phantom_this_tick,
    float stun_fraction, float crouch)
{
    physics_input->ground.last_support_havok_component_index = character_physics_component->get_mode_ground()->get_support_havok_component_index();
    physics_input->ground.last_support_rigid_body_index = character_physics_component->get_mode_ground()->get_support_rigid_body_index();
    const real_matrix4x3 *support_matrix = character_physics_component->get_mode_ground()->get_support_havok_component_matrix();
    memcpy(&physics_input->ground.last_support_havok_component_matrix, support_matrix, sizeof(real_matrix4x3));
    physics_input->ground.ground_plane = *character_physics_component->get_mode_ground()->get_ground_plane();
    physics_input->ground.stun_fraction = stun_fraction;
    physics_input->ground.adhesion_velocity_scale = k_character_physics_ground_zero;
    physics_input->ground.affected_by_phantom_this_tick = affected_by_phantom_this_tick;
    physics_input->sub_initialized = true;
    physics_input->ground.movement_forward = physics_input->forward;
    if (physics_input->flags & FLAG(s_character_physics_update_input_datum::_airborne_bit))
        crouch = k_character_physics_ground_zero;
    bool player_control = character_physics_uses_player_control(physics_input->character_physics_definition) && !disable_player_physics;
    if (player_control)
    {
        const s_game_globals_player_information *control =
            (const s_game_globals_player_information *)global_game_globals->player_information.address;
        real_vector2d movement = { physics_input->throttle.i, physics_input->throttle.j };
        float magnitude_squared = movement.i * movement.i + movement.j * movement.j;
        if (magnitude_squared > character_physics_ground_one())
        {
            float scale = character_physics_ground_one() / sqrtf(magnitude_squared);
            movement.i = scale * movement.i;
            movement.j = scale * movement.j;
        }
        movement.i = character_physics_snap_movement(movement.i);
        movement.j = character_physics_snap_movement(movement.j);
        if (movement.i > k_character_physics_ground_zero)
            physics_input->desired_movement_speed.i = control->run_forward_speed * (character_physics_ground_one() - crouch) + control->sneak_forward_speed * crouch;
        else
            physics_input->desired_movement_speed.i = control->run_backward_speed * (character_physics_ground_one() - crouch) + control->sneak_backward_speed * crouch;
        physics_input->desired_movement_speed.j = control->run_sideways_speed * (character_physics_ground_one() - crouch) + control->sneak_sideways_speed * crouch;
        physics_input->desired_movement_speed.k = k_character_physics_ground_zero;
        physics_input->acceleration_maximum = control->run_acceleration * (character_physics_ground_one() - crouch) + control->sneak_acceleration * crouch;
        physics_input->airborne_acceleration_maximum = control->airborne_acceleration;
        if (walking)
        {
            physics_input->desired_movement_speed.i = movement.i > k_character_physics_ground_zero ? control->walking_speed : k_character_physics_ground_zero;
            physics_input->desired_movement_speed.j = k_character_physics_ground_zero;
        }
        physics_input->desired_movement_speed.i *= movement.i;
        physics_input->desired_movement_speed.j *= movement.j;
        physics_input->ground.movement_forward = physics_input->desired_facing_vector;
    }
    else if (!(physics_input->flags & FLAG(s_character_physics_update_input_datum::_slipping_bit)) && !(physics_input->flags & FLAG(s_character_physics_update_input_datum::_airborne_bit)))
        physics_input->acceleration_maximum = k_character_physics_ground_max;
}
static __forceinline void character_physics_projection_distance(float distance, real_vector3d *result)
{
    result->i = -distance;
}
// @address 0xf22f8 ?character_physics_update_input_datum_initialize_flying@@YAXJPAUs_character_physics_update_input_datum@@PAVc_character_physics_component@@MM@Z
void character_physics_update_input_datum_initialize_flying(
    long object_index, s_character_physics_update_input_datum *physics_input, c_character_physics_component *character_physics_component, float bank, float crouch)
{
    physics_input->flying.bank = bank;
    const s_character_physics_definition *definition = physics_input->character_physics_definition;
    physics_input->sub_initialized = true;
    float throttle = 1.0f - MIN(character_physics_magnitude(&physics_input->throttle), 1.0f);
    float acceleration = 1.0f;
    if (definition->flying.flying_crouch_velocity_modifier > 0.0f)
    {
        if (crouch == 1.0f)
            acceleration = definition->flying.flying_crouch_velocity_modifier;
        else if (crouch > 0.0f)
            acceleration = 1.0f + crouch * (definition->flying.flying_crouch_velocity_modifier - 1.0f);
    }
    acceleration *= physics_input->boost_power;
    real_vector3d acceleration_scale;
    acceleration_scale.i = acceleration * physics_input->movement_scale * definition->flying.flying_velocity;
    acceleration_scale.j = acceleration * physics_input->movement_scale * definition->flying.flying_sidestep_velocity;
    acceleration_scale.k = acceleration * physics_input->movement_scale * definition->flying.flying_sidestep_velocity;
    physics_input->acceleration_maximum = acceleration * physics_input->movement_scale *
        ((1.0f - throttle) * definition->flying.flying_acceleration + throttle * definition->flying.flying_deceleration);
    physics_input->airborne_acceleration_maximum = physics_input->acceleration_maximum;
    physics_input->desired_movement_speed.i = physics_input->throttle.i * acceleration_scale.i;
    physics_input->desired_movement_speed.j = physics_input->throttle.j * acceleration_scale.j;
    physics_input->desired_movement_speed.k = physics_input->throttle.k * acceleration_scale.k;

    real_vector3d animation_velocity;
    float animation_yaw_rate;
    physics_input->animation_manager->read_state_motion_data(object_index, &animation_velocity, &animation_yaw_rate);
    scale_vector3d(&animation_velocity, physics_input->movement_scale, &animation_velocity);
    real_vector3d animation_direction = animation_velocity;
    normalize3d(&animation_direction);
    real_vector3d animation_offset;
    character_physics_projection_distance(character_physics_dot(&animation_direction, &physics_input->desired_movement_speed), &animation_offset);
    character_physics_point_from_line(&physics_input->desired_movement_speed, &animation_direction, animation_offset.i, &physics_input->desired_movement_speed);
    character_physics_add_vectors(&animation_velocity, &physics_input->desired_movement_speed, &physics_input->desired_movement_speed);

    if (enable_flight_noise)
    {
        unsigned long noise_seed = game_time_globals->time * physics_input->havok_component_index;
        real_vector3d noise;
        noise.i = TEST_BIT(noise_seed, 0) ? 1.0f : 0.0f;
        noise.j = TEST_BIT(noise_seed, 1) ? 1.0f : 0.0f;
        noise.k = TEST_BIT(noise_seed, 2) ? 1.0f : 0.0f;
        noise.i *= TEST_BIT(noise_seed, 3) ? 1.0f : -1.0f;
        noise.j *= TEST_BIT(noise_seed, 4) ? 1.0f : -1.0f;
        noise.k *= TEST_BIT(noise_seed, 5) ? 1.0f : -1.0f;
        noise.i *= TEST_BIT(noise_seed, 6) ? 1.0f : 0.5f;
        noise.j *= TEST_BIT(noise_seed, 7) ? 1.0f : 0.5f;
        noise.k *= TEST_BIT(noise_seed, 8) ? 1.0f : 0.5f;
        scale_vector3d(&noise, 0.2f, &noise);
        character_physics_multiply_vectors(&noise, &acceleration_scale, &noise);
        character_physics_add_vectors(&noise, &physics_input->desired_movement_speed, &physics_input->desired_movement_speed);
    }
}


static __forceinline void object_move_position(
    long object_index, const real_point3d *position, const real_vector3d *forward, const real_vector3d *up, const s_location *location)
{
    object_set_position_internal(object_index, position, forward, up, location, false, true, false, false);
    object_set_requires_motion(object_index);
}

// @address 0xbbc20 ?update@c_character_physics_component@@QAAXPAUs_character_physics_update_output_datum@@PBUs_character_physics_update_input_datum@@@Z
void c_character_physics_component::update(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input)
{
    physics_output->flags = 0;
    physics_output->up = physics_input->up;
    physics_output->forward = physics_input->forward;
    physics_output->new_velocity = *global_zero_vector3d;
    physics_output->animation_state = s_character_physics_update_output_datum::_state_none;
    physics_output->animation_state_urgent = false;
    physics_output->is_origin_translated_flag = false;
    physics_output->translated_origin = *global_origin3d;
    physics_output->surface_velocity = *global_zero_vector3d;
    if (m_collision_damage_immunity_counter != 0)
        m_collision_damage_immunity_counter += 255;
    switch (m_mode - 1) {
    case 0:
        get_mode_ground()->update(physics_output, physics_input);
        break;
    case 1:
        get_mode_flying()->update(physics_output, physics_input);
        break;
    case 2:
        get_mode_dead()->update(physics_output, physics_input);
        break;
    case 5: {
        short tick = game_time_globals->tick_rate;
        m_collision_damage_immunity_counter = (int)((float)tick * 0.3f + 0.5f);
        get_mode_melee()->update(physics_output, physics_input);
        break;
    }
    case 3:
    case 4:
        get_mode_sentinel()->update(physics_output, physics_input);
        break;
    default:
        // match: 0xbbc20: unreachable hint omits dead branch check
        __assume(0);
    }
    update_animation(physics_output, physics_input);
    const phys_shape *shape = physics_input->shape_switch_request;
    if (shape != 0) {
        c_havok_component *havok_component = havok_component_get(physics_input->havok_component_index);
        const phys_rigid_body *body = havok_component->m_rigid_bodies[0].m_rigid_body;
        if (body->get_collider()->get_shape() != shape) {
            int type = shape->get_type_id();
            if (type == PHYS_SHAPE_CAPSULE) {
                float diameter = g_havok_constants.havok_collision_tolerance * 2.0f;
                const phys_capsule_shape *input_capsule = (const phys_capsule_shape *)shape;
                phys_capsule_shape capsule(input_capsule->get_vertex(0), input_capsule->get_vertex(1),
                    (input_capsule->get_convex_radius() - diameter > g_havok_constants.havok_collision_tolerance) ?
                        input_capsule->get_convex_radius() - g_havok_constants.havok_collision_tolerance * 2.0f :
                        g_havok_constants.havok_collision_tolerance);
                real_matrix4x3 matrix;
                ((c_havok_component *)havok_component)->get_rigid_body_transform(0, &matrix);
                matrix.position.z += diameter * 0.5f;
                if (!havok_world_shape_collides(&capsule, physics_input->havok_component_index, &matrix, (e_havok_group)physics_input->havok_group))
                    physics_output->flags |= FLAG(s_character_physics_update_output_datum::_can_swap_shape);
                else
                    physics_output->flags &= ~FLAG(s_character_physics_update_output_datum::_can_swap_shape);
            }
            else if (type == PHYS_SHAPE_SPHERE || (type == PHYS_SHAPE_CONVEX_OFFSET 
        && ((const phys_convex_offset_shape *)shape)->get_child_shape()->get_type_id() == PHYS_SHAPE_SPHERE)) {
                physics_output->flags |= FLAG(s_character_physics_update_output_datum::_can_swap_shape);
            }
            else {
                physics_output->flags &= ~FLAG(s_character_physics_update_output_datum::_can_swap_shape);
            }
        }
        else {
            physics_output->flags |= FLAG(s_character_physics_update_output_datum::_can_swap_shape);
        }
    }
    if (character_physics_test_flags(physics_input->character_physics_definition->flags, s_character_physics_definition::_not_physical_bit)) {
        object_set_velocities(m_object_index, &physics_output->new_velocity, 0);
        real_point3d origin;
        point_from_line3d(&physics_input->position, &physics_output->new_velocity, game_tick_length(), &origin);
        object_move_position(m_object_index, &origin, 0, 0, 0);
    }
    if (TEST_BIT(physics_output->flags, s_character_physics_update_output_datum::_slipping_bit))
        m_flags |= FLAG(_slipping_bit);
    else
        m_flags &= ~FLAG(_slipping_bit);
}
