// ailibxbox/actor_moving_objects.obj: from the records 0x567ec8 0x567f30 0x568098
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "units/action_request.h"
#include "memory/tls_globals.h"
#include "memory/data.h"
#include "memory/data_inline.h"
#include "game/game_time_types.h"
#include "objects/object_placement.h"
// @address 0x581dc0 ?ignored_obstacle_register@@YAXJJF_N@Z
#include <string.h>
#include "math/real_math.h"
#include "math/matrix_math.h"
#include "motor/action_system.h"
#include "ai/actor_moving.h"
#include "ai/ai_hint_definitions.h"
#include "units/unit_animation.h"
#include "ai/actor_moving_objects.h"
#include "ai/character_definitions.h"
#include "ai/recent_obstacle.h"
#include "game/game_time_inline.h"
#include "ai/special_movement_types.h"
#include "ai/pathfinding_geometry.h"


extern "C" {
}

#include "ai/actor_datum.h"
#include "ai/character_properties_types.h"

// March 82f84cf8. Keep the time-helper dependency in the owning unit.
__forceinline void c_recent_obstacle::set(long index, float delay, bool successful)
{
    clear();
    object_index = index;
    ticks = (short)game_seconds_to_ticks_round(delay);
    flags.set(_recent_obstacle_successful_bit, successful);
    flags.set(_recent_obstacle_valid_bit, true);
}



c_recent_obstacle *actor_find_recent_obstacle(long actor_index, long object_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    return c_recent_obstacle::find_recent_obstacle(actor->recent_obstacles, 3, object_index);
}

void ignored_obstacle_register(long actor_index, long object_index, short type, bool successful)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    short selected_index = -1;
    short shortest_ticks = 32767;
    for (short slot_index = 0; slot_index < 3; ++slot_index) {
        c_recent_obstacle *obstacle = &actor->recent_obstacles[slot_index];
        if (obstacle->object_index == object_index) {
            selected_index = slot_index;
            break;
        } else if (!obstacle->valid() && shortest_ticks >= 0) {
            selected_index = slot_index;
            shortest_ticks = -1;
        } else if (obstacle->ticks < shortest_ticks) {
            selected_index = slot_index;
            shortest_ticks = obstacle->ticks;
        }
    }
    if (selected_index != -1) {
        c_recent_obstacle *obstacle = &actor->recent_obstacles[selected_index];
        float seconds = successful ? 3.0f : 5.0f;
        obstacle->set(object_index, seconds, successful);
    }
}




static inline void actor_moving_objects_action_request_clear(action_request *request)
{
    memset((__int64 *)request, 0, sizeof(*request));
}

static __forceinline void actor_moving_objects_clear_obstacle(actor_datum *actor)
{
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
}


// @address 0x581f28 ?actor_moving_handle_object_hint@@YA_NJJPBFPATreal_vector3d@@1@Z
bool actor_moving_handle_object_hint(long actor_index, long object_index, const short *obstacle_flags, real_vector3d *desired_facing_vector, real_vector3d *desired_throttle)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    bool handled = false;
    bool can_jump = false;
    float minimum_alignment = 0.5f;
    short hint_type = -1;
    short type = -1;
    if (flag_test((unsigned long)*obstacle_flags, (long)_obstacle_vaultable_bit))
        type = _hint_type_vault;
    else if (flag_test((unsigned long)*obstacle_flags, (long)_obstacle_hoistable_bit))
        type = _hint_type_hoist;
    switch (type) {
    case _hint_type_vault:
        if (movement->movement_hint_flags & (FLAG(_movement_hint_vault_step_bit) | FLAG(_movement_hint_vault_crouch_bit))) {
            minimum_alignment = 0.95f;
            hint_type = _hint_type_vault;
            can_jump = true;
        }
        break;
    case _hint_type_hoist:
        if (movement->movement_hint_flags & (FLAG(_movement_hint_hoist_crouch_bit) | FLAG(_movement_hint_hoist_stand_bit))) {
            minimum_alignment = 0.8660254f;
            hint_type = _hint_type_hoist;
        }
        break;
    }
    if (hint_type != -1) {
        float radius = movement->pathfinding_radius;
        bool failed = false;
        unsigned char found = false;
        object_marker marker;
        real_point3d point;
        switch (hint_type) {
        case _hint_type_vault:
            found = ai_hint_find_vault_marker(actor_index, object_index, radius, &marker, &point);
            break;
        case _hint_type_mount:
            found = ai_hint_find_mount_marker(actor_index, object_index, radius, &marker, &point);
            break;
        case _hint_type_hoist:
            found = ai_hint_find_hoist_marker(actor_index, object_index, radius, &marker, &point);
            break;
        }
        if (found) {
            long animation = -1;
            long fallback_animation = -1;
            bool has_animation = false;
            real_matrix4x3 root_matrix;
            switch (hint_type) {
            case _hint_type_vault:
                animation = _string_id_global__vault;
                break;
            case _hint_type_hoist:
                switch (((long)::ai_hint_get_best_hoist_height(actor->unit_index, point.z - actor->position.body_position.z))) {
                case _action_hoist_crouch:
                    animation = _string_id_global__hoist_crouch;
                    fallback_animation = _string_id_global__hoist;
                    break;
                case _action_hoist_stand:
                    animation = _string_id_global__hoist_stand;
                    fallback_animation = _string_id_global__hoist;
                    break;
                default:
                    animation = _string_id_global__hoist;
                    break;
                }
                break;
            }
            if (unit_animation_build_root_matrix_by_seat_and_state(actor->unit_index, animation, _string_id_global__enter, false, 3, &root_matrix))
                has_animation = true;
            else if (unit_animation_build_root_matrix_by_seat_and_state(actor->unit_index, fallback_animation, _string_id_global__enter, false, 3, &root_matrix))
                has_animation = true;
            if (has_animation) {
                real_vector3d direction;
                vector_from_points3d(&actor->position.body_position, &point, &direction);
                direction.k = 0.0f;
                float distance = normalize3d(&direction);
                if (distance > 0.0f && distance < root_matrix.position.x * -1.3f &&
                    dot_product3d(&actor->facing_vector, &direction) > 0.0f) {
                    if (fabsf(dot_product3d(&marker.matrix.left, &direction)) >= minimum_alignment) {
                        if (dot_product3d(&actor->facing_vector, &direction) > 0.99f) {
                            action_request request;
                            actor_moving_objects_action_request_clear(&request);
                            bool submitted = false;
                            switch (hint_type) {
                            case _hint_type_vault: {
                                special_movement special;
                                actor_special_movement_new(actor_index, &special);
                                if (ai_hint_vault_range_valid(&actor->position.body_position, &point, &special)) {
                                    request.type = _action_vault;
                                    submitted = true;
                                    request.vault.target.set_object(object_index);
                                    request.vault.alignment = direction;
                                    request.vault.point = point;
                                }
                                break;
                            }
                            case _hint_type_hoist:
                                request.type = _action_hoist;
                                submitted = true;
                                request.hoist.target.set_object(object_index);
                                request.hoist.alignment = direction;
                                request.hoist.point = point;
                                break;
                            }
                            if (submitted) {
                                submitted = action_submit(actor->unit_index, &request);
                                if (submitted)
                                    actor_moving_objects_clear_obstacle(actor);
                            }
                            ignored_obstacle_register(actor_index, object_index, hint_type, submitted);
                            if (!submitted && can_jump && actor_moving_jump(actor_index, &point, true))
                                actor_moving_objects_clear_obstacle(actor);
                            if (!submitted)
                                failed = true;
                        } else {
                            *desired_facing_vector = direction;
                            *desired_throttle = *global_zero_vector3d;
                            actor->flags &= ~FLAG(_actor_control_moving_bit);
                            actor->flags = (actor->flags & ~(FLAG(_actor_control_free_facing_vector_bit) | FLAG(_actor_control_face_exactly_bit))) | FLAG(_actor_control_face_exactly_bit);
                        }
                        handled = true;
                    } else {
                        failed = true;
                    }
                }
            } else {
                failed = true;
            }
        } else {
            failed = true;
        }
        if (failed) {
            *desired_throttle = *global_zero_vector3d;
            ignored_obstacle_register(actor_index, object_index, hint_type, false);
        }
    }
    return handled;
}
