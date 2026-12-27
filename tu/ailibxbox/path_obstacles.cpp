// ailibxbox/path_obstacles.obj: from the records 0xc7ce0 0xc7d90 0xc9240 0xcf148 0xd0228 0xd0528 0xd0840 0xd0980 0x5059d8 0x50b200 0x569990
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "effects/effect_location_data.h"
#include "ai/path_state_types.h"
#include "memory/data_types.h"
#include "memory/tls_data_arrays.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include <string.h>
#include "math/real_math.h"
#include "memory/static_arrays.h"
#include "tag_files/tag_types.h"
#include "objects/object_datum.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/actor_datum.h"
#include "ai/path_obstacle_types.h"
#include "math/matrix_math.h"
#include <math.h>
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "ai/path_obstacles.h"
#include "ai/ai_globals.h"
#include "ai/path_obstacle_avoidance.h"
#include "ai/sector.h"
#include "effects/effects.h"
#include "memory/data.h"
#include "ai/special_movement_types.h"
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "units/biped_definitions.h"
#include "ai/obstacle_profile.h"
#include "cseries/crt_xdk.h"
#include "effects/effect_datum.h"
#include "effects/effect_definitions.h"
#include "effects/effect_data.h"
#include "effects/effect_location_types.h"
#include "ai/hint_ref.h"
#include "ai/obstacle_path_types.h"
#include "ai/path_debug_storage.h"
#include "ai/path_types.h"
#include "ai/pathfinding_sector_types.h"
#include "ai/pathfinding_data.h"
#include "ai/ai_reference_frame.h"
#include "math/projection_math.h"
#include "physics/havok_component_class.h"
// @address 0x583820 ?obstacles_disc_neighborhood@@YAXPBUobstacles@@MFPAV?$c_static_flags_no_init@$0EA@@@@Z
// @address 0xd7b00 obstacle_profile_new
// @address 0xd7bb0 ?obstacle_profile_set_actor@@YAXJPBTreal_point3d@@PBTreal_vector3d@@F_NPAUs_obstacle_profile@@@Z
// @address 0xd9060 ?obstacles_add_disc@@YA_NPAUobstacles@@JFPBTreal_point3d@@M@Z
// @address 0xe0668 ?obstacles_recompute@@YAXPAUobstacles@@M@Z
// @address 0xe07a8 ?obstacles_disc_tangents@@YAXPBUobstacles@@FPBTreal_point2d@@MPATreal_vector2d@@2PAM@Z

struct c_damage_effect_obstacles {
    short m_obstacle_count;
    short padding;
    struct entry {
        short weight;
        short padding;
        real_point3d position;
        float radius;
    } m_obstacles[32];
};

struct effect_location_iterator {
    const effect_datum *effect;
    long next_index;
    __forceinline const effect_location_datum *next() {
        long index = effect_location_get_next_valid_index(effect, next_index, _effect_camera_mode_both);
        if (index == -1)
            return 0;
        const effect_location_datum *location = &((effect_location_datum *)g_effect_location_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(index)];
        next_index = location->next_instance_location_index;
        return location;
    }
};

// flood fill: every disc that overlaps one already reached (from the seed on) is marked in the bit vector
void obstacles_disc_neighborhood(const obstacles *list, float radius, short seed_disc_index,
                                 c_static_flags_no_init<64> *disc_flags)
{
    memset(disc_flags, 0, ((list->disc_count + 31) >> 5) * 4);
    if (seed_disc_index != -1)
    {
        short stack_top = 0;
        short stack[256];
        disc_flags->set(seed_disc_index, true);
        stack[stack_top++] = seed_disc_index;
        while (stack_top > 0)
        {
            --stack_top;
            const disc *current = &list->discs[stack[stack_top]];
            for (short i = seed_disc_index + 1; i < list->disc_count; i++)
            {
                if (!disc_flags->test(i))
                {
                    const disc *candidate = &list->discs[i];
                    if (point_in_circle(&current->center, &candidate->center,
                                              (current->radius + radius) + (candidate->radius + radius)))
                    {
                        disc_flags->set(i, true);
                        stack[stack_top++] = i;
                    }
                }
            }
        }
    }
}

// match: 0xd7b00: __restrict on profile keeps the no-alias schedule; without it the prologue spills an extra GPR and the copy loads recolor
extern "C" void obstacle_profile_new(s_obstacle_profile * __restrict profile, const real_point3d *center, float radius,
                             long flags, profile_source *movement, const real_vector3d *movement_direction,
                             long ignore_source_object_index, long ignore_target_object_index)
{
    real_vector3d direction_copy = *movement_direction;
    real_vector3d direction_copy2 = direction_copy;
    real_point3d position_copy = *center;
    profile->radius = radius;
    profile->flags = flags;
    profile->center = position_copy;
    profile->projected_min_z = -3.4028234663852886e+38f;
    profile->movement = (special_movement *)movement;
    profile->projected_max_z = 3.4028234663852886e+38f;
    profile->biped = 0;
    profile->ignore_size = _rigid_body_size_default;
    profile->swipable_size = _rigid_body_size_default;
    profile->leapable_size_min = _rigid_body_size_default;
    profile->leapable_size_max = _rigid_body_size_default;
    profile->moving_along_facing = true;
    profile->broadly_moving_along_facing = true;
    profile->in_vehicle = false;
    profile->movement_direction = direction_copy;
    profile->facing_direction = direction_copy2;
    profile->ignore_source_object_index = ignore_source_object_index;
    profile->ignore_target_object_index = ignore_target_object_index;
}

void obstacle_profile_set_actor(long actor_index, union real_point3d const *destination, union real_vector3d const *facing_direction, short projection_axis,
    bool projection_sign, struct s_obstacle_profile *profile)
    {
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        object_datum *object_data = (object_datum *)object_get_and_verify_type(actor->unit_index, NONE);
        if (object_data->type == _object_type_biped)
        {
            profile->biped = (biped_datum *)object_data;
            if (object_data->parent_object_index == -1 && projection_axis == 2 && projection_sign)
            {
                biped_definition *unit_definition =
                    (biped_definition *)tag_get('bipd', object_data->definition_index);
                if (destination)
                {
                    profile->projected_min_z =
                        profile->center.z > destination->z ? destination->z : profile->center.z;
                    profile->projected_max_z =
                        profile->center.z > destination->z ? profile->center.z : destination->z;
                    profile->projected_max_z += unit_definition->physics.collision_height_standing;
                }
            }
        }
        if (facing_direction)
        {
            float dot = dot_product3d(&profile->movement_direction, facing_direction);
            profile->facing_direction = *facing_direction;
            if (actor->flags & FLAG(_actor_control_moving_forced_by_aiming_bit))
            {
                profile->moving_along_facing = dot > 0.95f;
                profile->broadly_moving_along_facing = dot > 0.8660254f;
            }
            else
            {
                profile->moving_along_facing = true;
                profile->broadly_moving_along_facing = true;
            }
        }
        profile->in_vehicle = actor->root_vehicle_index != -1;
        if (profile->movement)
        {
            if (profile->flags & FLAG(_obstacle_ignore_bit))
                profile->ignore_size = profile->movement->ignore_size;
            if (profile->flags & FLAG(_obstacle_smashable_bit))
                profile->swipable_size = profile->movement->swipable_size;
            if (profile->flags & FLAG(_obstacle_leapable_bit))
            {
                profile->leapable_size_min = profile->movement->leapable_size_min;
                profile->leapable_size_max = profile->movement->leapable_size_max;
            }
        }
    }

// appends an entry unless the list is full
bool obstacles_add_disc(obstacles *list, long object_index, short flags, const real_point3d *center,
                        float radius)
{
    short count = list->disc_count;
    if (count == 256)
        return false;
    disc *entry = &list->discs[count];
    list->disc_count = count + 1;
    if (flags & FLAG(_disc_optional_bit))
        list->disc_optional_count++;
    if (flags & FLAG(_disc_destroyable_bit))
        list->high_threshold_disc_count++;
    entry->flags = flags;
    entry->object_index = object_index;
    entry->obstacle_index = -1;
    set_real_point2d(&entry->center, center->x, center->y);
    entry->radius = radius;
    return true;
}

// claims the spawn slots: frees every slot to -1, then for each still-free slot takes its neighborhood and tags it with the slot's new group id
void obstacles_recompute(struct obstacles * list, float radius)
{
    list->obstacle_count = 0;
    for (short i = 0; i < list->disc_count; i++)
        list->discs[i].obstacle_index = -1;

    for (short i = 0; i < list->disc_count; i++)
    {
        if ((unsigned short)list->discs[i].obstacle_index == 0xffff)
        {
            unsigned short old = list->obstacle_count;
            list->obstacle_count = old + 1;
            c_static_flags_no_init<256> mask;
            obstacles_disc_neighborhood(list, radius, i, (c_static_flags_no_init<64> *)&mask);
            for (short j = 0; j < list->disc_count; j++)
            {
                if (mask.test(j))
                    list->discs[j].obstacle_index = old;
            }
        }
    }
}

// tangent directions from a point to a disc; the tangent length is 0 when the point is on the disc centre


static inline float obstacle_disc_tangent_normalize2d(real_vector2d *v)
{
    float length = sqrtf(v->i * v->i + v->j * v->j);
    if (fabsf(length) >= k_real_epsilon)
    {
        float inverse = k_real_one / length;
        v->i *= inverse;
        v->j *= inverse;
        return length;
    }
    return k_real_zero;
}

static inline real_vector2d *obstacle_disc_tangent_rotate2d(const real_vector2d *v, float sine, float cosine, real_vector2d *result)
{
    result->i = cosine * v->i - sine * v->j;
    result->j = sine * v->i + cosine * v->j;
    return result;
}

static inline real_vector2d *obstacle_disc_tangent_set2d(real_vector2d *v, float i, float j)
{
    v->i = i;
    v->j = j;
    return v;
}

static void obstacle_disc_tangent_split(const real_vector2d *direction, float center_distance, float radius, real_vector2d *tangent0,
    real_vector2d *tangent1, float *tangent_length)
{
    float sine = 1.0f;
    if (center_distance > 0.0f)
    {
        sine = radius / center_distance;
        sine = sine > 1.0f ? 1.0f : sine;
    }
    float cosine = sqrtf(1.0f - sine * sine);
    obstacle_disc_tangent_rotate2d(direction, -sine, cosine, tangent0);
    obstacle_disc_tangent_rotate2d(direction, sine, cosine, tangent1);
    *tangent_length = center_distance * cosine;
}

void obstacles_disc_tangents(const obstacles *obs, short disc_index, const real_point2d *point, float radius, real_vector2d *right_direction,
    // match: 0xe07a8: __restrict on distance keeps its store hoisted above the tangent stores; without it the store sinks and tangents recolor to fr12
    real_vector2d *left_direction, float *__restrict tangent_distance)
{
    const float k_tangent_epsilon = 0.00390625f;
    const disc *disc = &obs->discs[disc_index];
    real_vector2d direction;
    vector_from_points2d(point, &disc->center, &direction);
    float length = obstacle_disc_tangent_normalize2d(&direction);
    if (length > 0.0f)
    {
        obstacle_disc_tangent_split(&direction, length, disc->radius + radius + k_tangent_epsilon, right_direction, left_direction, tangent_distance);
    }
    else
    {
        obstacle_disc_tangent_set2d(right_direction, 0.0f, -1.0f);
        obstacle_disc_tangent_set2d(left_direction, 0.0f, 1.0f);
        *tangent_distance = 0.0f;
    }
}

#define PATH_OBSTACLES_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define PATH_OBSTACLES_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define PATH_OBSTACLES_PIN(v, lo, hi) PATH_OBSTACLES_MIN(PATH_OBSTACLES_MAX(v, lo), hi)
static __forceinline real_vector3d *path_obstacles_cluster_vector(const real_point3d *a, const real_point3d *b, real_vector3d *v)
{
    v->i = b->x - a->x;
    v->j = b->y - a->y;
    v->k = b->z - a->z;
    return v;
}
static __forceinline float path_obstacles_cluster_distance(const real_point3d *a, const real_point3d *b)
{
    real_vector3d v;
    path_obstacles_cluster_vector(a, b, &v);
    return sqrtf(v.k * v.k + (v.j * v.j + v.i * v.i));
}
static const float k_path_obstacles_cluster_one = 1.0f;
static const float k_path_obstacles_cluster_ten = 10.0f;
static const float k_path_obstacles_cluster_two = 2.0f;
static const float k_path_obstacles_cluster_limit = 3.0f;
static const float k_path_obstacles_cluster_zero = 0.0f;
static __forceinline const float &path_obstacles_cluster_zero()
{
    return k_path_obstacles_cluster_zero;
}
static __forceinline float path_obstacles_cluster_score(const c_damage_effect_obstacles::entry *entry, const real_point3d *point)
{
    float distance = path_obstacles_cluster_distance(point, &entry->position);
    float score = path_obstacles_cluster_zero();
    if (distance < k_path_obstacles_cluster_one)
        score = k_path_obstacles_cluster_one;
    else if (distance < entry->radius)
        score = PATH_OBSTACLES_PIN((float)entry->weight / distance * k_path_obstacles_cluster_ten, 
            path_obstacles_cluster_zero(), k_path_obstacles_cluster_one);
    return score;
}
// @address 0x51f818 obstacles_cluster_add_point
extern "C" void obstacles_cluster_add_point(c_damage_effect_obstacles *clusters, const real_point3d *point, float radius)
{
    short best = -1;
    float best_score = path_obstacles_cluster_zero();
    for (short i = 0; i < clusters->m_obstacle_count; ++i) {
        float score = path_obstacles_cluster_score(&clusters->m_obstacles[i], point);
        if (score > best_score) {
            best = i;
            best_score = score;
        }
    }
    if (best != -1)
        clusters->m_obstacles[best].weight++;
    else if ((unsigned short)clusters->m_obstacle_count < 32) {
        short index = clusters->m_obstacle_count++;
        clusters->m_obstacles[index].weight = 1;
        clusters->m_obstacles[index].position = *point;
        float limit = radius * k_path_obstacles_cluster_two;
        clusters->m_obstacles[index].radius = limit > k_path_obstacles_cluster_limit ? k_path_obstacles_cluster_limit : limit;
    }
}

static __forceinline long path_obstacles_effect_next_index(s_data_array *array, long index)
{
    long absolute_index = data_next_absolute_index(array, (index + 1) & 0xffff);
    long result = -1;
    if (absolute_index != -1)
        result = (*(unsigned short *)(array->data + absolute_index * array->size) << 16) | absolute_index;
    return result;
}
static __forceinline float path_obstacles_transform_axis(float x, float y, float z, float forward, float left, float up, float position)
{
    return x * forward + (y * left + z * up) + position;
}
static __forceinline real_point3d *path_obstacles_effect_transform_point(const real_matrix4x3 *matrix, const real_point3d *point, real_point3d *result)
{
    const float & up_i = matrix->up.i;
    float x = point->x;
    float y = point->y;
    float z = point->z;
    float scale = matrix->scale;
    x *= scale;
    y *= scale;
    z *= scale;
    result->x = x * matrix->forward.i + (y * matrix->left.i + z * up_i) + matrix->position.x;
    result->y = path_obstacles_transform_axis(x, y, z, matrix->forward.j, matrix->left.j, matrix->up.j, matrix->position.y);
    result->z = x * matrix->forward.k + (y * matrix->left.k + z * matrix->up.k) + matrix->position.z;
    return result;
}
static __forceinline real_point3d *path_obstacles_effect_position(
    const effect_datum *effect, const effect_location_datum *location, real_point3d *position)
{
                        if ((short)location->node_designator != -1) {
                            real_matrix4x3 matrix;
                            effect_get_node_matrix(effect, (short)location->node_designator, &matrix);
                            path_obstacles_effect_transform_point(&matrix, &location->matrix.position, position);
                        } else {
                            *position = location->matrix.position;
                        }
return position;
}
// @address 0xe0050 effects_gather_damage_obstacles
extern "C" void effects_gather_damage_obstacles(c_damage_effect_obstacles *damage_effect_obstacles)
{
    for (long effect_index = data_next_index(effect_data, -1); effect_index != -1;
         effect_index = path_obstacles_effect_next_index(effect_data, effect_index)) {
        const effect_datum *effect = &((effect_datum *)effect_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_index)];
        const effect_definition *definition =
            TAG_GET('effe', const effect_definition, effect->definition_index);
        if (!definition->flags.test(_effect_must_be_deterministic_bit))
            return;
        if (!effect->flags.test(_effect_stopped_bit) && definition->runtime_danger_radius != 0.0f) {
            if (effect->object_index != -1) {
                // match: 0xe0050: manual header-table read; accessor calls here shift numbering and flip a downstream fmuls in this function
                object_datum *object = (object_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect->object_index)].datum;
                if ((1 << object->type) & _object_mask_unit)
                    continue;
                if (object->parent_object_index != -1) {
                    object_datum *parent = (object_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(object->parent_object_index)].datum;
                    if ((1 << parent->type) & _object_mask_unit)
                        continue;
                }
            }
            for (long index = 0; index < definition->locations.count; ++index) {
                effect_location_iterator iterator;
                iterator.effect = effect;
                iterator.next_index = effect->location_datum_indices[index];
                if (iterator.next_index != -1) {
                    const effect_location_datum *location;
                    while ((location = iterator.next()) != 0) {
                        real_point3d position;
                        obstacles_cluster_add_point(damage_effect_obstacles, path_obstacles_effect_position(effect, location, &position), definition->runtime_danger_radius);
                    }
                }
            }
        }
    }
}

// @address 0xe0350 obstacles_get_discs_in_sphere
extern "C" void obstacles_get_discs_in_sphere(long actor_index, long flags, short projection_axis, bool projection_sign, special_movement *movement, obstacles *obs, obstacles *ignored_obstacles,
    const real_point3d *center, const real_point3d *actor_position, float radius, const real_vector3d *movement_direction, const real_vector3d *facing_direction,
    long ignore_source_object_index, long ignore_target_object_index)
{
    s_location location;
    real_point3d point_copy;
    s_obstacle_profile profile;
    long indices[512];
    obstacle_profile_new(&profile, center, radius, flags, (profile_source *)movement, movement_direction, ignore_source_object_index, ignore_target_object_index);
    if (actor_index != -1)
        ::obstacle_profile_set_actor(
            actor_index, actor_position, facing_direction, projection_axis, projection_sign, &profile);
    if (ignore_source_object_index != -1) {
        object_header_datum *element = object_header_get(ignore_source_object_index);
        const object_datum *object_data = (const object_datum *)element->datum;
        location = object_data->location;
    } else {
        point_copy.x = center->x;
        point_copy.y = center->y;
        point_copy.z = center->z + 0.05f;
        scenario_location_from_point(&location, &point_copy);
    }
    short count = objects_in_sphere(1, _object_mask_pathfinding_obstacle, &location, center, radius, indices, 0x200);
    if (count > 0) {
        short i = 0;
        do {
            obstacle_object_test(actor_index, indices[i], &profile, projection_axis, projection_sign, obs, ignored_obstacles);
            i = (short)(i + 1);
        } while (i < count);
    }
}

// @address 0x525040 ?get_sector_flags_normal@@YAXJPATreal_vector3d@@@Z
// sector.h inline (COMDAT, `f i` in the March map): out-of-line copy, register-opaque to every caller
// match: 0xdef68: inline lets cl expand this into path_avoid_obstacles; plain, 4 words of its normal loads change
#if defined(_XBOX) && !defined(__clang__)
inline void get_sector_flags_normal(long flags, real_vector3d *normal)
#else
void get_sector_flags_normal(long flags, real_vector3d *normal)
#endif
{
    if (flags & FLAG(_sector_floor))
        set_real_vector3d(normal, 0.0f, 0.0f, 1.0f);
    else if (flags & FLAG(_sector_ceiling))
        set_real_vector3d(normal, 0.0f, 0.0f, -1.0f);
    else if (flags & FLAG(_sector_wall_north))
        set_real_vector3d(normal, 0.0f, 1.0f, 0.0f);
    else if (flags & FLAG(_sector_wall_south))
        set_real_vector3d(normal, 0.0f, -1.0f, 0.0f);
    else if (flags & FLAG(_sector_wall_east))
        set_real_vector3d(normal, 1.0f, 0.0f, 0.0f);
    else if (flags & FLAG(_sector_wall_west))
        set_real_vector3d(normal, -1.0f, 0.0f, 0.0f);

}

static __forceinline void path_obstacles_new(obstacles *list)
{
    list->obstacle_count = 0;
    list->disc_count = 0;
    list->disc_optional_count = 0;
    list->high_threshold_disc_count = 0;
    list->medium_threshold_disc_count = 0;
}
// Inline expansion of normalize3d; the out-of-line copy lives in real_math.obj.
static __forceinline float normalize3d_inline(real_vector3d *vector)
{
    float length = sqrtf(vector->i * vector->i + (vector->j * vector->j + vector->k * vector->k));
    if (fabsf(length) >= k_real_epsilon)
    {
        scale_vector3d(vector, 1.0f / length, vector);
        return length;
    }
    return 0.0f;
}
// Inline expansion of normalize2d; the out-of-line copy lives in real_math.obj.
static __forceinline float normalize2d_inline(real_vector2d *vector)
{
    float length = sqrtf(vector->i * vector->i + vector->j * vector->j);
    if (!(fabsf(length - 0.0f) < k_real_epsilon))
    {
        float scale = 1.0f / length;
        vector->i = vector->i * scale;
        vector->j = vector->j * scale;
    }
    else
    {
        length = 0.0f;
    }
    return length;
}
// Local spelling of projection_sign_from_vector3d; the shared copy lives in projection_math.h.
static __forceinline bool projection_sign_from_vector3d_inline(const real_vector3d *vector, short projection)
{
    return vector->n[projection] > 0.0f;
}
static __forceinline bool path_obstacles_process_step(const path_step *step)
{
    return (unsigned short)step->type == 0xffff && step->sector_ref.valid();
}
static __forceinline step *path_obstacles_get_step(obstacle_path *path, short index)
{
    return &path->steps[index];
}
// Local spelling of point_in_sphere summing i+(k+j); real_math.h sums i+j+k via distance_squared3d.
static __forceinline bool point_in_sphere_inline(const real_point3d *point, const real_point3d *center, float radius)
{
    real_vector3d delta;
    delta.i = point->x - center->x;
    delta.j = point->y - center->y;
    delta.k = point->z - center->z;
    bool result = delta.i * delta.i + (delta.k * delta.k + delta.j * delta.j) <= radius * radius;
    return result;
}

// @address 0xdef68 path_avoid_obstacles
extern "C" bool path_avoid_obstacles(long actor_index, const path_state *state, short input_step_count,
    // match: 0xdef68: pointer __restrict qualifier prevents alias reload
    const path_step *input_steps, bool allow_high_threshold_hints, short *avoided_step_count, path_step *__restrict avoided_steps,
    bool *steps_finish_path, long *ignorable_obstacle_ref, short *ignorable_obstacle_flags_ref, bool *obstacle_on_goal)
{
    bool result = true;
    actor_datum *actor = 0;
    float radius = PATH_OBSTACLES_MAX(state->input.pathfinding_radius, 0.2f);
    float obstacle_radius = 4.0f;
    short previous_output_count = 0;
    long obstacle_flags = 0;
    bool final_point_flag = *steps_finish_path;
    c_damage_effect_obstacles clusters;
    clusters.m_obstacle_count = 0;
    memset(clusters.m_obstacles, 0, sizeof(clusters.m_obstacles));
    c_ai_point3d previous_point;
    c_sector_ref previous_sector;
    obstacles ignorable_obstacles;

    if (actor_index != -1)
    {
        actor = datum_get<actor_datum>(actor_data, actor_index);
        if (actor->root_vehicle_index != -1)
            obstacle_radius = 20.0f;
    }
    if (ignorable_obstacle_ref)
        *ignorable_obstacle_ref = -1;
    if (state->debug && !state->debug->debug_use_stored_obstacles)
        state->debug->stored_obstacle_step_count = 0;
    if (obstacle_on_goal)
        *obstacle_on_goal = false;
    if (actor)
    {
        obstacle_flags |= FLAG(_obstacle_ignore_bit);
        obstacle_flags |= FLAG(_obstacle_decelerate_bit);
        if (actor->root_vehicle_index == -1)
        {
            obstacle_flags |= FLAG(_obstacle_leapable_bit);
            if (actor->combat_status >= _actor_combat_status_active || allow_high_threshold_hints)
            {
                obstacle_flags |= FLAG(_obstacle_smashable_bit);
                if ((state->movement.flags & FLAG(_obstacle_vaultable_bit)) && (state->movement.hint_type_flags & (FLAG(_movement_hint_vault_step_bit) | FLAG(_movement_hint_vault_crouch_bit))))
                    obstacle_flags |= FLAG(_obstacle_vaultable_bit);
                if ((state->movement.flags & FLAG(_obstacle_mountable_bit)) &&
                    (state->movement.hint_type_flags & (FLAG(_movement_hint_mount_step_bit) | FLAG(_movement_hint_mount_crouch_bit) |
                    FLAG(_movement_hint_mount_stand_bit))))
                    obstacle_flags |= FLAG(_obstacle_mountable_bit);
                if ((state->movement.flags & FLAG(_obstacle_hoistable_bit)) && (state->movement.hint_type_flags & (FLAG(_movement_hint_hoist_crouch_bit) | FLAG(_movement_hint_hoist_stand_bit))))
                    obstacle_flags |= FLAG(_obstacle_hoistable_bit);
            }
        }
    }
    effects_gather_damage_obstacles(&clusters);

    for (short point_index = 0; point_index < input_step_count; point_index++)
    {
        obstacles local_obstacles;
        obstacle_path local_path;
        obstacles *obstacle_list = &local_obstacles;
        obstacle_path *path = &local_path;
        const path_step *point = &input_steps[point_index];
        short reference_frame = point->point.reference_frame();
        bool final_segment = point_index == input_step_count - 1 && final_point_flag;
        unsigned short partial_obstacle = 0xffff;
        bool sector_point = path_obstacles_process_step(point);
        bool direct = false;
        long flags = obstacle_flags;
        short projection = 2;
        bool projection_sign = true;
        if (!sector_point)
        {
            direct = input_steps[point_index].type == _hint_type_wall_jump;
            if (direct)
                flags = 1;
        }
        if (*avoided_step_count >= 4)
        {
            *steps_finish_path = false;
            break;
        }
        if (point->sector_ref.valid())
        {
            c_sector_ref sector = point->sector_ref;
            // match: 0xdef68: pathfinding_get_sector takes a short, sign-extending the sector index.
            const struct sector *sector_data = &(
                (struct sector *)pathfinding_data_get(sector.m_bsp_index)->sectors.address)[(short)sector.sector_index];
            real_vector3d normal;
            if (sector_data->flags & FLAG(_sector_step))
                normal = *global_up3d;
            else
                get_sector_flags_normal(sector_data->flags, &normal);
            projection = projection_from_vector3d(&normal);
            projection_sign = projection_sign_from_vector3d_inline(&normal, projection);
        }
        c_ai_point3d start_point;
        c_sector_ref start_sector;
        if (point_index > 0)
        {
            start_sector = previous_sector;
            start_point = previous_point;
        }
        else
        {
            start_sector = state->input.start_sector_ref;
            start_point = state->input.start_point;
        }
        real_point3d start;
        ai_point_get_position(&start_point, &start);
        ai_reference_frame_inverse_transform_point(reference_frame, &start, &start);
        project_point3d(&start, projection, projection_sign, &start);
        real_point3d goal;
        project_point3d(&point->point.m_point, projection, projection_sign, &goal);
        c_sector_ref goal_sector = point->sector_ref;
        if (sector_point || direct)
        {
            if (state->debug)
            {
                obstacle_list = &state->debug->path_obstacles[point_index];
                path = &state->debug->path_obstacle_paths[point_index];
            }
            real_vector3d direction;
            ai_vector_from_points3d(&start_point, &point->point, &direction);
            normalize3d_inline(&direction);
            real_vector3d actor_facing;
            if (actor)
                actor_facing = actor->facing_vector;
            real_point3d start_position;
            ai_point_get_position(&start_point, &start_position);
            real_point3d goal_position;
            ai_point_get_position(&point->point, &goal_position);
            short cluster_count = clusters.m_obstacle_count;
            path_obstacles_new(obstacle_list);
            path_obstacles_new(&ignorable_obstacles);
            for (short cluster_index = 0; cluster_index < cluster_count; cluster_index++)
            {
                c_damage_effect_obstacles::entry *cluster = &clusters.m_obstacles[cluster_index];
                if (point_in_sphere_inline(&start_position, &cluster->position, cluster->radius + obstacle_radius))
                    obstacles_add_disc(obstacle_list, -1, 0, &cluster->position, cluster->radius);
            }
            obstacles_get_discs_in_sphere(actor_index, flags, projection, projection_sign, (special_movement *)&state->movement, obstacle_list,
                &ignorable_obstacles, &start_position, &goal_position, obstacle_radius, &direction,
                actor ? &actor_facing : 0, state->input.ignore_source_object_index, state->input.ignore_target_object_index);
            for (short disc_index = 0; disc_index < obstacle_list->disc_count; disc_index++)
            {
                disc *entry = &obstacle_list->discs[disc_index];
                real_point3d center;
                center.x = entry->center.x;
                center.y = entry->center.y;
                center.z = 0.0f;
                ai_reference_frame_inverse_transform_point(reference_frame, &center, &center);
                entry->center.x = center.x;
                entry->center.y = center.y;
            }
            for (short disc_index = 0; disc_index < ignorable_obstacles.disc_count; disc_index++)
            {
                disc *entry = &ignorable_obstacles.discs[disc_index];
                real_point3d center;
                center.x = entry->center.x;
                center.y = entry->center.y;
                center.z = 0.0f;
                ai_reference_frame_inverse_transform_point(reference_frame, &center, &center);
                entry->center.x = center.x;
                entry->center.y = center.y;
            }
            if (state->input.attractor_valid && state->input.obstacle_avoid_attractor)
            {
                real_point3d ignore_position;
                ai_reference_frame_inverse_transform_point(reference_frame, &state->input.attractor_point, &ignore_position);
                obstacles_add_disc(obstacle_list, state->input.attractor_object_index, FLAG(_disc_optional_bit), &ignore_position, state->input.attractor_obstacle_radius);
            }
            ::obstacles_recompute(obstacle_list, radius);
            if (state->debug && !state->debug->debug_use_stored_obstacles)
                state->debug->stored_obstacle_step_count++;
        }
        if (sector_point && obstacle_list->disc_count > 0)
        {
            bool found = path_find(state, path, state->input.ignore_broken_surfaces, obstacle_list, radius, &start, start_sector, &goal, goal_sector,
                projection,
                projection_sign, final_segment, false);
            if (!found && !allow_high_threshold_hints && obstacle_list->disc_optional_count > 0)
                found = path_find(state, path, state->input.ignore_broken_surfaces, obstacle_list, radius, &start, start_sector, &goal, goal_sector,
                projection,
                    projection_sign, final_segment, true);
            if (!found && allow_high_threshold_hints &&
                ((obstacle_list->high_threshold_disc_count > 0 && path->blocking_obstacle_index != NONE) || obstacle_list->disc_optional_count > 0))
            {
                for (short disc_index = 0; disc_index < obstacle_list->disc_count; disc_index++)
                {
                    disc *entry = &obstacle_list->discs[disc_index];
                    if (entry->obstacle_index == path->blocking_obstacle_index && (entry->flags & FLAG(_disc_destroyable_bit)))
                        entry->flags |= FLAG(_disc_optional_bit);
                    else
                        entry->flags &= ~FLAG(_disc_optional_bit);
                }
                partial_obstacle = path->blocking_obstacle_index;
                if (point_index > 0)
                {
                    project_point3d(&input_steps[point_index - 1].point.m_point, projection, projection_sign, &start);
                    start_sector = input_steps[point_index - 1].sector_ref;
                }
                found = path_find(state, path, state->input.ignore_broken_surfaces, obstacle_list, radius, &start, start_sector, &goal, goal_sector,
                projection,
                    projection_sign, final_segment, true);
            }
            if (found)
            {
                bool overflow = false;
                short step_count = 0;
                path_step steps[64];
                if (path->goal_found_exactly)
                {
                    inverse_project_point3d(&goal, projection, projection_sign, &previous_point.m_point);
                    previous_point.m_reference_frame = reference_frame;
                    previous_sector = goal_sector;
                }
                else
                {
                    step *last = path_obstacles_get_step(path, path->goal_step_index);
                    real_point3d last_point;
                    last_point.x = last->point.x;
                    last_point.y = last->point.y;
                    last_point.z = goal.z;
                    inverse_project_point3d(&last_point, projection, projection_sign, &previous_point.m_point);
                    previous_point.m_reference_frame = reference_frame;
                    previous_sector = last->sector_ref;
                }
                short node_index = path->goal_step_index;
                while (node_index != 0)
                {
                    path_step *step = &steps[step_count++];
                    struct step *node = path_obstacles_get_step(path, node_index);
                    step->sector_ref = node->sector_ref;
                    step->type = -1;
                    step->hint_ref.clear();
                    step->flags = 0;
                    real_point3d node_position;
                    inverse_project_point3d(&node->point, projection, projection_sign, &node_position);
                    step->point.set(&node_position, input_steps[point_index].point.reference_frame());
                    node_index = node->previous_step_index;
                    if (step_count >= 64)
                    {
                        overflow = true;
                        break;
                    }
                }
                short count = *avoided_step_count;
                for (short index = step_count - 1; index >= 0; index--)
                {
                    if (count >= 4)
                    {
                        overflow = true;
                        break;
                    }
                    avoided_steps[count] = steps[index];
                    count++;
                }
                *avoided_step_count = count;
                if (overflow)
                {
                    *steps_finish_path = false;
                    break;
                }
            }
            else
            {
                if (point_index == input_step_count - 1)
                {
                    for (short disc_index = 0; disc_index < obstacle_list->disc_count; disc_index++)
                    {
                        if ((obstacle_list->discs[disc_index].flags & FLAG(_disc_contains_goal_bit)) && obstacle_on_goal)
                            *obstacle_on_goal = true;
                    }
                }
                result = false;
                break;
            }
        }
        else
        {
            bool clear = true;
            if (direct && obstacle_list->disc_count > 0)
            {
                for (short disc_index = 0; disc_index < obstacle_list->disc_count; disc_index++)
                {
                    const disc *entry = &obstacle_list->discs[disc_index];
                    float overlap = entry->radius + radius - distance2d(&goal.xy, &entry->center);
                    if (overlap > radius)
                    {
                        clear = false;
                        break;
                    }
                }
            }
            if (clear)
            {
                path_step *output = &avoided_steps[*avoided_step_count];
                *output = input_steps[point_index];
                (*avoided_step_count)++;
                previous_point = output->point;
                previous_sector = output->sector_ref;
            }
            else
            {
                result = false;
                break;
            }
        }
        if (result && sector_point && ignorable_obstacle_ref && *ignorable_obstacle_ref == -1 &&
            (ignorable_obstacles.disc_count > 0 || partial_obstacle != 0xffff))
        {
            short partial_index = (short)partial_obstacle;
            if (partial_index != -1)
            {
                for (short disc_index = 0; disc_index < obstacle_list->disc_count; disc_index++)
                {
                    const disc *entry = &obstacle_list->discs[disc_index];
                    if (entry->obstacle_index == partial_index)
                    {
                        real_point3d center;
                        center.x = entry->center.x;
                        center.y = entry->center.y;
                        center.z = 0.0f;
                        obstacles_add_disc(&ignorable_obstacles, entry->object_index, entry->flags, &center, entry->radius);
                    }
                }
            }
            for (short index = previous_output_count; index < *avoided_step_count; index++)
            {
                const path_step *output = &avoided_steps[index];
                if ((unsigned short)output->type == 0xffff)
                {
                    const real_point3d *from;
                    c_sector_ref from_sector;
                    if (index == 0)
                    {
                        from = &state->input.start_point.m_point;
                        from_sector = state->input.start_sector_ref;
                    }
                    else
                    {
                        const path_step *previous = &avoided_steps[index - 1];
                        from = &previous->point.m_point;
                        from_sector = previous->sector_ref;
                    }
                    real_vector3d direction;
                    vector_from_points3d(from, &output->point.m_point, &direction);
                    float distance = normalize2d_inline(&direction.xy);
                    direction.k = 0.0f;
                    if (final_segment && index == *avoided_step_count - 1)
                        distance -= 0.25f;
                    if (distance > 0.0f &&
                        ::actor_test_ignorable_obstacles(actor_index, &ignorable_obstacles, projection, projection_sign,
                            from, from_sector, &direction, radius, distance, ignorable_obstacle_ref, ignorable_obstacle_flags_ref))
                    {
                        break;
                    }
                }
            }
        }
        previous_output_count = *avoided_step_count;
    }
    return result;
}
