// blamlibxbox/character_physics_mode_dead.obj: from the records 0x2dea38 0x2df170 0x2df388
// @flags /TP /O2 /Oc
#include <stddef.h>
#include "physics/havok_group_types.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include "math/matrix_math.h"
#include "memory/data.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "phys/phys_base.h"
#include "physics/character_physics_output.h"
#include "phys/phys_collide.h"
#include "physics/havok.h"
#include "render/render_objects_static_lighting.h"
#include "physics/character_physics_input.h"
#include "physics/havok_contact_points.h"
#include "physics/havok_component.h"
#include "physics/character_physics_shape_types.h"
#include "physics/character_physics_definition_types.h"
#include "memory/data_types.h"
#include "math/real_math_types.h"
#include "physics/havok_constants_types.h"
#include "physics/character_physics_ground_helpers.h"
#include "physics/physics_constants_globals.h"
#include "physics/havok_contact_point.h"
#include "physics/havok_component_class.h"
#include "physics/havok_contact_point_iterator.h"
#include "physics/character_physics_move_input.h"
#include "physics/character_physics_move_output.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/havok_math.h"
#include "game/game_time_inline.h"

struct s_body_world;

// match: 0x2f4388, 0x2f4cd8: old inline accessor; the const-short owner at 0x1ba838 is held by AN2.
static __forceinline short character_physics_mode_dead_controlling_body(const c_havok_component *component)
{
    long index = component->m_object_postion_controlling_rigid_body_index;
    return (short)(VALID_INDEX(index, component->get_rigid_body_count()) ? index : NONE);
}


const float k_dead_resting_seconds = 0.2f;

static __forceinline unsigned char character_physics_mode_dead_increment_ticks(unsigned char ticks)
{
    return (unsigned char)MIN(ticks + 1, 254);
}

// @address 0x2f4388 ?update@c_character_physics_mode_dead_datum@@QAAXPAUs_character_physics_update_output_datum@@PBUs_character_physics_update_input_datum@@@Z
void c_character_physics_mode_dead_datum::update(s_character_physics_update_output_datum *physics_output, const s_character_physics_update_input_datum *physics_input)
{
    bool apply_support_velocity = false;
    real_vector3d support_velocity_delta;
    c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, physics_input->havok_component_index);
    physics_output->new_velocity = physics_input->velocity;
    if (physics_input->accepted_early_mover_object_index != NONE) {
        object_datum *support_object = (object_datum *)object_get_and_verify_type(physics_input->accepted_early_mover_object_index, _object_mask_all);
        if (support_object->havok_component_index != NONE) {
            c_havok_component *support_component = datum_get<c_havok_component>(g_havok_component_data, support_object->havok_component_index);
            if (character_physics_mode_dead_controlling_body(support_component) != NONE) {
                real_vector3d support_velocity;
                support_component->get_rigid_body_linear_velocity_at_point(
                    character_physics_mode_dead_controlling_body(support_component), &support_velocity, &physics_input->position);
                subtract_vectors3d(&support_velocity, &m_local_physics_last_velocity, &support_velocity_delta);
                apply_support_velocity = magnitude_squared3d(&m_local_physics_last_velocity) > 0.0f;
                m_local_physics_last_velocity = support_velocity;
            }
        }
    } else {
        m_local_physics_last_velocity = *global_zero_vector3d;
    }

    if (m_on_restable_slope_ticks && (physics_output->new_velocity.k < 0.01f || physics_input->velocity.k < 0.01f)) {
        float speed = square_root(physics_output->new_velocity.i * physics_output->new_velocity.i + physics_output->new_velocity.j * physics_output->new_velocity.j);
        float deceleration = 2.0f * game_tick_length();
        if (speed > deceleration) {
            float scale = 1.0f - deceleration / speed;
            physics_output->new_velocity.i *= scale;
            physics_output->new_velocity.j *= scale;
        } else {
            physics_output->new_velocity.i = 0.0f;
            physics_output->new_velocity.j = 0.0f;
        }
    }

    if (magnitude_squared3d(&physics_input->desired_movement_speed) > 0.000000009999999f) {
        if (TEST_BIT(physics_output->flags, s_character_physics_update_output_datum::_slipping_bit))
            physics_output->flags |= FLAG(s_character_physics_update_output_datum::_slipping_bit);
        else
            physics_output->flags &= ~FLAG(s_character_physics_update_output_datum::_slipping_bit);
        real_point2d acceleration;
        acceleration.x = physics_input->desired_movement_speed.i * physics_input->forward.i - physics_input->desired_movement_speed.j * physics_input->forward.j;
        acceleration.y = physics_input->desired_movement_speed.i * physics_input->forward.j + physics_input->desired_movement_speed.j * physics_input->forward.i;
        real_vector2d delta;
        delta.i = acceleration.x - physics_input->velocity.i;
        delta.j = acceleration.y - physics_input->velocity.j;
        float magnitude = magnitude2d(&delta);
        float maximum;
        if (TEST_BIT(physics_input->flags, s_character_physics_update_input_datum::_airborne_bit))
            maximum = physics_input->airborne_acceleration_maximum;
        else
            maximum = physics_input->acceleration_maximum;
        float limit = game_tick_length() * maximum;
        if (magnitude > limit)
            scale_vector2d(&delta, limit / magnitude, &delta);
        if (!TEST_BIT(physics_input->flags, s_character_physics_update_input_datum::_airborne_bit)) {
            physics_output->new_velocity.i += delta.i;
            physics_output->new_velocity.j += delta.j;
        }
    }

    const float k_slow_speed = 1.5f;
    if (TEST_BIT(physics_input->flags, s_character_physics_update_input_datum::_at_rest_bit) || magnitude_squared3d(&physics_output->new_velocity) < k_slow_speed * k_slow_speed) {
        m_relaxation_ticks = character_physics_mode_dead_increment_ticks(m_relaxation_ticks);
        m_active_ticks = 0;
    } else {
        m_relaxation_ticks = 0;
        m_active_ticks = character_physics_mode_dead_increment_ticks(m_active_ticks);
    }

    if (physics_input->dead.in_relaxation_state) {
        m_dead_size = 0;
    } else if (physics_input->dead.update_size && get_dead_size() < 2) {
        float radius_offset = g_havok_constants.havok_collision_tolerance + 0.001f;
        long new_dead_size = NONE;
        phys_transform transform;
        transform.get_rotation().set_to_identity();
        for (long dead_size = m_dead_size + 1; dead_size < 3; dead_size++) {
            const s_character_physics_dead_sphere *sphere = TAG_BLOCK_GET_ELEMENT(
                &physics_input->character_physics_definition->dead_spheres, dead_size, const s_character_physics_dead_sphere);
            phys_sphere_shape shape(MAX(sphere->shape.get_convex_radius() - radius_offset, g_havok_constants.havok_collision_tolerance));
            phys_vec4_from_real_point3d(&transform.get_translation(), &physics_input->position);
            transform.get_translation().add4(sphere->transform.get_translation());
            real_matrix4x3 matrix;
            matrix4x3_from_hkTransform(&matrix, &transform);
            if (!havok_world_shape_collides(&shape, physics_input->havok_component_index, &matrix, physics_input->havok_group))
                new_dead_size = dead_size;
        }
        if (new_dead_size != NONE) {
            m_dead_size = (unsigned char)new_dead_size;
            havok_object_rebuild(component->get_object_index(), 0);
        }
    }

    c_havok_contact_point_iterator contact_points(component->get_object_index(), false);
    if (contact_points.valid()) {
        long rigid_body_index = character_physics_mode_dead_controlling_body(component);
        bool touching_other = false;
        c_havok_contact_point_iterator iterator(component->get_object_index(), false);
        while (iterator.valid()) {
            c_havok_contact_point *contact_point = iterator.get_contact_point();
            if (contact_point->get_contact_havok_component_index() != NONE && contact_point->get_contact_point_object_index() != physics_input->accepted_early_mover_object_index) {
                touching_other = true;
                break;
            }
            iterator.next();
        }
        if (!touching_other && rigid_body_index != NONE) {
            const float k_resting_speed = 0.05f;
            if (-k_resting_speed <= physics_output->new_velocity.i && physics_output->new_velocity.i <= k_resting_speed &&
                -k_resting_speed <= physics_output->new_velocity.j && physics_output->new_velocity.j <= k_resting_speed &&
                physics_output->new_velocity.k >= -global_gravity_get() - k_resting_speed && physics_output->new_velocity.k <= k_resting_speed) {
                m_near_zero_velocity_ticks = character_physics_mode_dead_increment_ticks(m_near_zero_velocity_ticks);
            }
        } else {
            m_near_zero_velocity_ticks = 0;
        }
    } else {
        m_near_zero_velocity_ticks = 0;
    }

    if (apply_support_velocity)
        add_vectors3d(&physics_output->new_velocity, &support_velocity_delta, &physics_output->new_velocity);
}

// @address 0x2f4ac0 ?snap_facing@c_character_physics_mode_dead_datum@@QAAXPATreal_vector3d@@0PBUs_character_physics_update_input_datum@@@Z
void c_character_physics_mode_dead_datum::snap_facing(real_vector3d *forward, real_vector3d *up, const s_character_physics_update_input_datum *physics_input)
{
    if ((physics_input->flags & (1 << s_character_physics_update_input_datum::_physically_controlled_rotation_bit)) || physics_input->dead.in_relaxation_state || m_contact_with_ground_ticks <= 2 || m_on_restable_slope_ticks <= 2) {
        *forward = physics_input->forward;
        *up = physics_input->up;
    } else {
        float dot = dot_product3d(&physics_input->up, &physics_input->dead.resting_surface_normal);
        dot = PIN(dot, -1.0f, 1.0f);
        if (fabs(dot - 1.0f) >= 0.0001f) {
            float angle = ::arccosine(dot);
            if (angle != 0.0f) {
                real_vector3d axis;
                cross_product3d(&physics_input->up, &physics_input->dead.resting_surface_normal, &axis);
                if (normalize3d(&axis) != 0.0f) {
                    *up = physics_input->up;
                    *forward = physics_input->forward;
                    rotate_vector_about_axis(up, &axis, (float)sin(angle), (float)cos(angle));
                    rotate_vector_about_axis(forward, &axis, (float)sin(angle), (float)cos(angle));
                    normalize3d(up);
                    normalize3d(forward);
                }
            }
        }
    }
}

// @address 0x2f4cd8 ?move@c_character_physics_mode_dead_datum@@QAAXPAUs_character_physics_move_output_datum@@PBUs_character_physics_move_input_datum@@@Z
void c_character_physics_mode_dead_datum::move(s_character_physics_move_output_datum *physics_output, const s_character_physics_move_input_datum *physics_input)
{
    s_havok_contact_point_reference best = k_invalid_contact_point_reference;
    bool has_contact = false;
    m_on_fixed_surface = false;
    unsigned long flags = physics_input->flags;
    if (!TEST_BIT(flags, 9)) {
        c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, physics_input->havok_component_index);
        float best_height = -3.402823466e+38F;
        c_havok_contact_point_iterator iterator(component->get_object_index(), false);
        while (iterator.valid()) {
            c_havok_contact_point *contact_point = iterator.get_contact_point();
            const real_vector3d *normal = contact_point->get_normal();
            if (normal->k > best_height) {
                best = *iterator.get_reference();
                best_height = normal->k;
            }
            iterator.next();
        }
        if (best.rigid_body_index != NONE) {
            c_havok_contact_point *contact_point = component->get_contact_point(best.rigid_body_index, best.contact_point_index);
            if (physics_input->early_mover_object_index != NONE && contact_point->get_contact_point_object_index() == physics_input->early_mover_object_index)
                physics_output->localized_physics_in_use_object_index = physics_input->early_mover_object_index;
            if (TEST_BIT(flags, s_character_physics_move_input_datum::_airborne_bit))
                m_resting_surface_normal = *contact_point->get_normal();
            else
                add_vectors3d(&m_resting_surface_normal, contact_point->get_normal(), &m_resting_surface_normal);
            normalize3d_with_default(&m_resting_surface_normal, global_up3d);
            has_contact = true;
            if (contact_point->get_contact_point_object_index() == NONE || contact_point->get_contact_point_object_index() == physics_input->accepted_early_mover_object_index)
                m_on_fixed_surface = true;
            else
                m_on_fixed_surface = false;
        } else {
            has_contact = false;
            m_resting_surface_normal = *global_up3d;
        }
        if (!havok_component_is_active(component))
            has_contact = true;
    }
    if (has_contact) {
        if (TEST_BIT(physics_input->flags, s_character_physics_move_input_datum::_at_rest_bit))
            m_on_restable_slope_ticks = MIN(m_on_restable_slope_ticks + 1, 254);
        else
            m_on_restable_slope_ticks = (dot_product3d(global_up3d, &m_resting_surface_normal) > 0.5f) ? MIN(m_on_restable_slope_ticks + 1, 254) : 0;
        m_contact_with_ground_ticks = MIN(m_contact_with_ground_ticks + 1, 254);
    } else {
        m_on_restable_slope_ticks = 0;
        m_contact_with_ground_ticks = 0;
    }
    if (m_on_restable_slope_ticks == 0) {
        if (m_near_zero_velocity_ticks <= game_seconds_to_ticks_round(k_dead_resting_seconds)) {
            physics_output->flags |= FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit);
            return;
        }
    }
    physics_output->flags &= ~FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit);
}

#if !defined(_WIN64) && !defined(__LP64__)
typedef char contact_iterator_object_offset[(offsetof(c_havok_contact_point_iterator, object_index) == 4) ? 1 : -1];
typedef char contact_iterator_size[(sizeof(c_havok_contact_point_iterator) == 12) ? 1 : -1];
#endif
