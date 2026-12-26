// objectslibxbox/giants.obj: from the records 0x35e008 0x35e0e0 0x35e1a0 0x35e390 0x35e4a8 0x35e568 0x35e850 0x35e918 0x35ea48 0x35ec08 0x35edb8 0x35f1c0 0x35f5d0 0x35f948 0x35fb98 0x35fc00 0x35fcb0 0x35fde8 0x3600d0 0x3602e8 0x3607b0 0x360c08 0x360d68
// @flags /TP /O2 /Oc
#include "objects/object_header.h"
#include "objects/object_node_matrices_inline.h"
#include "tag_files/tag_groups.h"
#include "memory/datum_index.h"
#include "memory/data_inline.h"
#include "tag_files/string_ids.h"
#include "ai/sector_geometry.h"
#include "physics/collision_test_vector.h"
#include "math/real_math_constants.h"
#include "math/real_math_globals.h"
#include "animations/animation_definition_storage.h"
#include "physics/physics_constants_globals.h"
#include "objects/object_reference_types.h"
#include "units/giant_tuning.h"
#include "math/real_math.h"
#include "game/game_globals_storage.h"
#include "tag_files/tag_types.h"
#include "animations/animation_id.h"
#include "objects/object_placement.h"
#include "units/motor_enums.h"
#include "units/motor_program_state.h"
#include <float.h>
#include <math.h>
#include "math/matrix_math.h"
#include "ai/sector_ref.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/ai_reference_frame.h"
#include "items/weapons.h"
#include "models/models.h"
#include "models/render_model_definitions.h"
#include "objects/object_early_movers.h"
#include "physics/havok.h"
#include "physics/havok_utilities.h"
#include "units/giants.h"
#include "objects/object_datum.h"
#include "animations/animation_interpolation.h"
#include "units/slider_movement_pattern_types.h"
#include "units/scenario_unit_datum_types.h"
#include "cache/cache_files.h"
#include "physics/havok_component.h"
#include "units/unit_animation.h"
#include "units/unit_types.h"
#include "memory/tls_globals.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "physics/collision_types.h"
#include "units/slider_target_position_types.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "animations/mixing_board/animation_manager_mixing_board.h"
union real_point3d;
union real_vector3d;
// @address 0x373fc0 ?giant_new@@YA_NJPAUobject_placement_data@@PA_N@Z
// @address 0x374448 ?giant_clear_foot_tracking_data@@YAXJ@Z
// @address 0x374730 ?giant_setup_foot_tracking_data@@YAXJ@Z
// @address 0x375b90 ?giant_preprocess_node_orientations@@YAXJPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@@Z

enum e_foot_tracking_state;

#include "units/giant_datum.h"

#include "memory/data_types.h"

#include "game/game_time_types.h"

struct s_giant_foot_tracking_member
{
    long foot_marker_name;
    real_bounds foot_range;
    long ankle_marker_name;
    real_bounds ankle_range;
    short default_setting;
};

#include "animations/animation_graph_node_types.h"


#include "animations/animation_manager.h"
#include "animations/animation_search_path_iterator.h"
#include "objects/scenery.h"
template float t_short_fixed<13>::export_real() const;

extern "C" {
const float k_giant_elevation_delta_bias = 1.0f;
const float k_real_max = FLT_MAX;
const float k_real_min = -FLT_MAX;

// @address 0x11bcbfc k_maxd_favour_lowest
unsigned char k_maxd_favour_lowest;
}
struct s_data_array;
class c_havok_component;

#include "scenario/scenario_objects.h"

#include "units/giant_definitions.h"




#include "animations/animation_definition_types.h"



#include "physics/havok_component_inline.h"


namespace {
class c_buckling_map_iterator
{
public:
    __forceinline void setup(const s_buckling_workspace *workspace, long start_x, long start_y)
    {
        m_workspace = workspace;
        m_xpos = start_x;
        m_ypos = start_y;
    }
    __forceinline bool valid() const
    {
        return m_workspace && m_xpos >= 0 && m_xpos < m_workspace->width && m_ypos >= 0 && m_ypos < m_workspace->height;
    }
    __forceinline const real_point3d *get_point_const() const { return &m_workspace->points[m_ypos][m_xpos]; }
    __forceinline bool next()
    {
        bool result = valid();
        if (result)
        {
            m_xpos++;
            if (m_xpos >= m_workspace->width)
            {
                m_xpos = 0;
                m_ypos++;
                if (m_ypos >= m_workspace->height)
                    result = false;
            }
        }
        return result;
    }
private:
    const s_buckling_workspace *m_workspace;
    long m_xpos, m_ypos;
};
}






static __forceinline bool giants_physics_flag_test(const giant_datum *giant, long bit)
{
    return ((giant->object.physics_flags >> bit) & 1) != 0;
}

static __forceinline bool giants_unit_flag_test(const giant_datum *giant, long bit)
{
    return ((giant->unit.unit_flags >> bit) & 1) != 0;
}

static __forceinline bool giants_control_flag_test(const giant_datum *giant, long bit)
{
    return ((giant->unit.control_flags >> bit) & 1) != 0;
}

// 0x35e4a8: the giant's slider value as a real, 0 unless its object is up to date and its flag bit 2 is clear
// @address 0x374388 giant_buckling_magnitude_get
extern "C" float giant_buckling_magnitude_get(long giant_index)
{
    float result = 0.0f;
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    if ((unsigned char)giant_waiting_to_buckle_or_buckling(giant_index) != 0 && !flag_test(giant->flags, (long)k_giant_buckle_crouch_bit))
    {
        const c_animation_manager *animation = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
        result = animation->get_mixing_board_slider(_giant_slider_buckle)->get_value().export_real();
    }
    return result;
}

// @address 0x373ee8 ?giant_place@@YAXJPAUs_scenario_giant@@@Z
void giant_place(long giant_index, s_scenario_giant *scenario_giant)
{
    unit_place(giant_index, &scenario_giant->unit);
    giant_setup_foot_tracking_data(giant_index);
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, 1 << _object_type_giant);
    short policy;
    switch (scenario_giant->pathfinding_policy)
    {
    case _scenario_scenery_pathfinding_default:
    case _scenario_scenery_pathfinding_dynamic:
    case _scenario_scenery_cut_out:
    case _scenario_scenery_none:
        policy = _pathfinding_policy_none;
        break;
    case _scenario_scenery_pathfinding_static:
        policy = _pathfinding_policy_static;
        break;
    }
    if (policy == _pathfinding_policy_static)
    {
        giant->object.object_flags |= 1 << _object_static_pathfinding_bit;
        object_refresh_reference_frames(giant_index);
    }
    object_update_collision_culling(giant_index);
}

// 0x35e0e0: the giant's construction: motor program set, identity matrix copied, foot tracking set up, center found
bool giant_new(long giant_index, struct object_placement_data *placement, bool *out_of_memory)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    c_motor_program_state *state = (c_motor_program_state *)((char *)giant + giant->unit.motor_state.offset);
    state->set_program(giant_index, _motor_program_giant_scarab);
    giant->weapon_timeout = 0;
    giant->buckling_target = k_real_math_identity_matrix_storage;
    giant_setup_foot_tracking_data(giant_index);
    object_get_center_of_mass(giant_index, &giant->pathfinding_point);
    giant->last_pathfinding_attempt_time = -1;
    giant->pathfinding_structure_index = -1;
    giant->pathfinding_surface_index = -1;
    giant->pathfinding_object_index = -1;
    giant->pathfinding_sector.clear();
    giant->pathfinding_bsp_reference = 0xffffffff;
    return true;
}

// @rdata 0x820222ec
static const float k_giant_active_interpolation_time = 1.0f;
// @address 0x374080 ?giant_update@@YA_NJ@Z
bool giant_update(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    do
    {
        if (*(long *)((char *)giant + giant->unit.motor_state.offset) != 11)
        {
            if (flag_test(giant->flags, (long)k_giant_custom_animation_recovery_bit))
            {
                unsigned long *giant_flags = &giant->flags;
                *giant_flags &= ~FLAG(k_giant_custom_animation_recovery_bit);
                object_start_interpolation(giant_index, giant->custom_animation_recovery_time);
            }
            giant->custom_animation_recovery_time -= TLS_GAME_TIME_GLOBALS->tick_length;
            if (giant->custom_animation_recovery_time < 0.0f)
                giant->custom_animation_recovery_time = 0.0f;
            if (giant->custom_animation_recovery_time > 0.0f)
                break;
            if (giants_physics_flag_test(giant, _object_has_havok_shape_phantoms_bit))
            {
                long havok_component_index = giant->object.havok_component_index;
                if (havok_component_index != -1)
                    havok_component_update_phantoms(objects_havok_component_get(havok_component_index), (bool)((giant->object.physics_flags >> _object_physics_phantom_power_on_bit) & 1));
            }
            giant_datum *object = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
            if (giants_control_flag_test(object, _unit_control_crouch_modifier_bit))
            {
                if (!giants_unit_flag_test(object, _unit_crouching_bit))
                {
                    unsigned long *object_flags = &object->flags;
                    *object_flags |= FLAG(k_giant_waiting_to_buckle);
                    object->flags |= FLAG(k_giant_buckle_crouch_bit);
                    unsigned long *object_unit_flags = &object->unit.unit_flags;
                    *object_unit_flags |= FLAG(_unit_crouching_bit);
                    break;
                }
                if ((object->unit.control_flags & FLAG(_unit_control_crouch_modifier_bit)) != 0)
                    break;
            }
            if ((bool)(_rotl(object->unit.unit_flags, 32 - _unit_crouching_bit) & 1))
            {
                unsigned long *object_flags = &object->flags;
                *object_flags &= ~FLAG(k_giant_waiting_to_buckle);
                object->flags |= FLAG(k_giant_buckle_crouch_bit);
                unsigned long *object_unit_flags = &object->unit.unit_flags;
                *object_unit_flags &= ~FLAG(_unit_crouching_bit);
            }
        }
        else
        {
            giant->custom_animation_recovery_time = k_giant_active_interpolation_time;
            if (!flag_test(giant->flags, (long)k_giant_custom_animation_recovery_bit))
            {
                unsigned long *giant_flags = &giant->flags;
                *giant_flags |= FLAG(k_giant_custom_animation_startup_bit);
                giant->flags |= FLAG(k_giant_custom_animation_recovery_bit);
            }
        }
    } while (false);
    giant->pathfinding_structure_index = -1;
    giant->pathfinding_surface_index = -1;
    giant->pathfinding_instanced_geometry_index = -1;
    giant->pathfinding_object_index = -1;
    giant->pathfinding_bsp_reference = -1;
    giant->pathfinding_sector.clear();
    object_get_center_of_mass(giant_index, &giant->pathfinding_point);
    return true;
}

// @address 0x374270 giant_compute_function_value
extern "C" bool giant_compute_function_value(long giant_index, long function_name, long function_owner_definition_index, float *value, bool *active, bool *deterministic)
{
    float function_value = 0.0f;
    bool result = true;
    switch (function_name)
    {
    case _string_id_global__buckle:
        function_value = giant_buckling_magnitude_get(giant_index);
        break;
    default:
        result = false;
        break;
    }
    if (result)
    {
        function_value = PIN(function_value, 0.0f, 1.0f);
        *value = function_value;
        *active = function_value > 0.0f;
    }
    else
    {
        giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
        signed char index = giant->unit.current_weapon_index;
        if (index != -1)
        {
            long tag_index = giant->unit.weapon_object_indices[index];
            if (tag_index != -1)
                result = weapon_compute_function_value(tag_index, function_name, function_owner_definition_index, value, active, deterministic);
        }
    }
    return result;
}

void giant_clear_foot_tracking_data(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);

    for (long foot_index = 0; foot_index < 4; foot_index++)
    {
        s_giant_foot_data *foot = &giant->foot_data[foot_index];

        foot->foot_marker_name = -1;
        foot->target_point = *global_origin3d;
        foot->source_point = *global_origin3d;
        foot->test_point = *global_origin3d;
        foot->test_vector = *global_zero_vector3d;
        foot->target_point = *global_origin3d;
        foot->target_scale = 0.0f;
        foot->state = k_foot_tracking_unlocked;
        foot->foot_flags.clear();
    }
}

void giant_setup_foot_tracking_data(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const c_animation_manager *animation = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
    const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get('jmad', animation->m_graph_tag_index);

    giant_clear_foot_tracking_data(giant_index);
    giant->foot_count = graph->m_foot_markers.count;
    for (long foot_index = 0; foot_index < giant->foot_count; foot_index++)
    {
        s_giant_foot_data *foot = &giant->foot_data[foot_index];

        foot->foot_marker_name = TAG_BLOCK_GET_ELEMENT(&graph->m_foot_markers, foot_index, const s_giant_foot_tracking_member)->foot_marker_name;
        foot->state = k_foot_tracking_unlocked;
        foot->target_scale = 0.0f;
    }
}

// 0x35e918: the giant's elevation moves toward the average of its flagged feet's elevations, scaled by the factor
// @address 0x3747f8 giant_update_elevation
extern "C" void giant_update_elevation(long giant_index, float adjustment_scale)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    float elevation = giant->object.relative_position.z;
    long count = 0;
    float elevation_delta = 0.0f;
    float maximum = k_real_min;
    float minimum = k_real_max;
    for (long i = 0; i < giant->foot_count; ++i)
    {
        const s_giant_foot_data *foot = &giant->foot_data[i];
        if (foot->foot_flags.test(k_giant_foot_target_ready_bit))
        {
            elevation_delta += foot->target_point.z - elevation;
            ++count;
            maximum = maximum > foot->target_point.z ? maximum : foot->target_point.z;
            minimum = minimum > foot->target_point.z ? foot->target_point.z : minimum;
        }
    }
    if (maximum != k_real_min)
    {
        float delta = maximum - elevation;
        elevation_delta += delta;
        ++count;
    }
    if (k_maxd_favour_lowest && minimum != k_real_max)
    {
        float delta = elevation - minimum;
        elevation_delta += delta;
        ++count;
    }
    if (count > 0)
    {
        elevation_delta += k_giant_elevation_delta_bias;
        float average_delta = elevation_delta / (float)count;
        const giant_definition *definition = (const giant_definition *)tag_get('gint', giant->object.definition_index);
        giant->object.relative_position.z += average_delta * definition->elevation_change_rate * adjustment_scale;
    }
}

class c_model_animation;

// @address 0x374928 ?giant_update_foot_tracking@@YAXJ@Z
void giant_update_foot_tracking(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const c_animation_manager *manager = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
    for (long foot_index = 0; foot_index < giant->foot_count; foot_index++)
    {
        s_giant_foot_data *foot = &giant->foot_data[foot_index];
        if (foot->foot_marker_name != -1)
        {
            long old_state = foot->state.get();
            if (!((const c_animation_manager *)manager)->get_current_foot_tracking_state(foot_index,
                &foot->state, &foot->target_scale, &foot->target_frame_index))
            {
                const c_model_animation_graph *graph =
                    (const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index);
                foot->state = graph->find_foot_tracking_default_state(foot_index, manager->m_goal_settings.mode);
                foot->target_scale = 1.0f;
                foot->target_frame_index = (short)(long)manager->m_state_channel.m_frame_position;
            }
            if (foot->state.get() != old_state && foot->state.get() == k_foot_tracking_locking)
                foot->foot_flags.set(k_giant_foot_target_ready_bit, false);
            if (old_state == k_foot_tracking_unlocked && foot->state.get() == k_foot_tracking_locked)
                foot->foot_flags.set(k_giant_foot_target_ready_bit, false);
            if (!TEST_BIT(foot->foot_flags.get_unsafe(), k_giant_foot_target_ready_bit))
            {
                bool success = false;
                real_matrix4x3 matrix;
                if (giant_solve_future_marker_position(giant_index, foot->foot_marker_name, foot->target_frame_index, &matrix))
                {
                    foot->source_point = matrix.position;
                    success = ::giant_find_ground_point(giant_index, &matrix.position,
                        &foot->test_point, &foot->test_vector,
                        &foot->target_point);
                }
                if (success)
                    foot->foot_flags.set(k_giant_foot_target_ready_bit, true);
            }
        }
    }
}

// 0x35ec08: the ground point under a foot: a collision test straight down from above it, pinned to the giant's ground range
// @address 0x374ae8 ?giant_find_ground_point@@YA_NJPBTreal_point3d@@PAT1@PATreal_vector3d@@1@Z
bool giant_find_ground_point(long giant_index, union real_point3d const *foot_point, union real_point3d *test_point_out,
    union real_vector3d *test_vector_out, union real_point3d *ground_point_out)
{
    bool result = false;
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const giant_definition *definition = (const giant_definition *)tag_get('gint', giant->object.definition_index);
    float height = definition->max_vertical_reach * 2.0f;
    real_point3d start;
    start.x = foot_point->x;
    start.y = foot_point->y;
    start.z = foot_point->z + height;
    real_vector3d vector;
    vector.i = 0.0f;
    vector.j = 0.0f;
    vector.k = -(height * 2.0f);
    if (test_point_out)
        *test_point_out = start;
    if (test_vector_out)
        *test_vector_out = vector;
    *ground_point_out = *foot_point;
    collision_result collision;
    if (collision_test_vector(_collision_test_structure_geometry_flags, 0, &start, &vector, giant_index, -1, -1, &collision))
    {
        float maximum = giant->object.relative_position.z + definition->max_vertical_reach;
        float minimum = giant->object.relative_position.z - definition->max_vertical_reach;
        *ground_point_out = collision.point;
        ground_point_out->z = PIN(ground_point_out->z, minimum, maximum);
        result = true;
    }
    return result;
}



static __forceinline short giants_game_difficulty_level_get(void)
{
    return game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

// 0x35f948: the giant's variant scale: by difficulty while its state is 2, or its mixing board slider's move while it is 3
// @address 0x375828 giant_set_buckle_desire
extern "C" void giant_set_buckle_desire(long object_index)
{
    giant_datum *giant = OBJECT_GET(object_index, giant_datum, _object_mask_giant);
    bool active = (unsigned char)giant_waiting_to_buckle_or_buckling(object_index) && giant->buckling_type == 0;
    if (!active)
    {
        unsigned long *flags = &giant->flags;
        *flags |= FLAG(k_giant_waiting_to_buckle);
        giant->flags &= ~FLAG(k_giant_buckle_crouch_bit);
        return;
    }
    const giant_definition *definition = (const giant_definition *)tag_get(0, giant->object.definition_index);
    // match: 0x375828: tag definition is non-null, folding the variant check below
    __assume(definition != 0);
    const giant_buckle_parameters *variant = &definition->buckle_settings[giant->buckling_type];
    if (!variant)
        return;
    if (giant->buckling_state == k_giant_buckle_state_paused)
    {
        short index = PIN(giants_game_difficulty_level_get(), 0, 3);
        giant->buckling_timeout = variant->buckle_pause_time[index];
    }
    else if (giant->buckling_state == k_giant_buckle_state_ascending)
    {
        const c_animation_manager *animation = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
        c_mixing_board_slider *slider = animation->get_mixing_board_slider(_giant_slider_buckle);
        giant->buckling_slider_start = slider->get_value().export_real();
        giant->buckling_state = k_giant_buckle_state_descending;
        float *velocity = &giant->buckling_slider_acceleration;
        *velocity = 0.0f;
        bool settled = (float)fabs(variant->buckle_gravity_scale) >= k_real_epsilon;
        if (!settled)
            slider->move_to_target(
                    _slider_target_on, (e_slider_movement_pattern)variant->buckle_lower_curve_type, giant->buckling_slider_start * variant->buckle_lower_time);
    }
}

// 0x35fb98: the giant's animation state is its variant's value, else the giant's flag bit 0
// @address 0x375a78 giant_waiting_to_buckle_or_buckling
extern "C" long giant_waiting_to_buckle_or_buckling(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    // match: 0x375a78: volatile read preserves memory access order
    long flag = static_cast<volatile unsigned long &>(giant->flags) & FLAG(k_giant_waiting_to_buckle);
    long value = giant_get_variant_animation_state(giant_index);
    const c_animation_manager *animation = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
    return (animation->m_goal_settings.state == value) ? 1 : flag;
}

class c_animation_manager;

// 0x35fc00: the giant's animation setup: unit setup, then its channel and slider linked to their parent sliders
// @address 0x375ae0 ?giant_animation_setup_mixing_board@@YAXPAVc_animation_manager@@@Z
void giant_animation_setup_mixing_board(c_animation_manager *animation_manager)
{
    unit_animation_setup_mixing_board(animation_manager);
    c_animation_channel *channel = animation_manager->get_mixing_board_animation_channel(3);
    channel->m_parent_slider_type = _mixing_board_parent_slider_regular;
    channel->m_parent_slider_index = 7;
    c_mixing_board_slider *slider = animation_manager->get_mixing_board_slider(_giant_slider_buckle_overlay);
    slider->m_parent_slider_type = _mixing_board_parent_slider_regular;
    slider->m_parent_slider_index = 8;
}

// 0x35fcb0: the giant's node orientation, blended from identity by its mixing board slider and multiplied in
void giant_preprocess_node_orientations(long giant_index, const c_static_flags<255> *node_mask, long node_orientation_count, real_orientation *node_orientations)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    if (*(long *)((char *)giant + giant->unit.motor_state.offset) != 11 && flag_test(giant->flags, (long)k_giant_buckle_rotation_bit))
    {
        const c_animation_manager *animation = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
        if (animation->m_goal_settings.state == giant_get_variant_animation_state(giant_index) &&
            giant->buckle_rotation_node_index >= 0 && giant->buckle_rotation_node_index < node_orientation_count &&
            (!node_mask || node_mask->test(giant->buckle_rotation_node_index)))
        {
            real_quaternion rotation;
            quaternions_interpolate(&k_real_math_identity_orientation_storage.rotation, &giant->buckle_rotation,
                animation->get_mixing_board_slider(_giant_slider_buckle)->get_value().export_real(), &rotation);
            quaternions_multiply(&node_orientations[giant->buckle_rotation_node_index].rotation, &rotation, &node_orientations[giant->buckle_rotation_node_index].rotation);
        }
    }
}

// @address 0x375fb0 ?compute_score_of_buckle_angles@@YAMPIBUs_buckling_workspace@@MMPBUreal_matrix4x3@@PAU2@@Z
// match: 0x375fb0: pointer __restrict qualifier prevents alias reload
float compute_score_of_buckle_angles(const s_buckling_workspace *__restrict workspace, float pitch_radians, float roll_radians,
    const real_matrix4x3 *max_depth_matrix, real_matrix4x3 *output_world_matrix)
{
    float score = -3.402823466e+38f;
    real_matrix4x3 rotation;
    matrix4x3_rotation_from_angles(&rotation, 0.0f, pitch_radians, roll_radians);
    real_matrix4x3 world;
    matrix4x3_multiply(max_depth_matrix, &rotation, &world);
    real_vector3d normal = world.up;
    real_point3d origin = max_depth_matrix->position;
    if (normal.k > 0.0f)
    {
        float plane_distance = -(origin.x * normal.i) - origin.y * normal.j - origin.z * normal.k;
        float reciprocal = 1.0f / normal.k;
        score = 0.0f;
        long point_index = 0;
        c_buckling_map_iterator iterator;
        iterator.setup(workspace, 0, 0);
        while (iterator.valid())
        {
            const real_point3d *point = iterator.get_point_const();
            float x_dot = point->x * normal.i;
            float y_dot = point->y * normal.j;
            float numerator = x_dot + y_dot + plane_distance;
            float plane_z = -(numerator * reciprocal);
            float depth = point->z - plane_z;
            if (depth > 0.0f)
            {
                origin.z += depth;
                world.position.z += depth;
                plane_distance = -(origin.x * normal.i) - origin.y * normal.j - origin.z * normal.k;
                score += -depth * point_index;
            }
            else
                score += depth;
            point_index++;
            iterator.next();
        }
    }
    *output_world_matrix = world;
    return score;
}
// 0x360c08: the giant's variant value, 845 when its variant has none
// @address 0x376ae8 giant_get_variant_animation_state
extern "C" long giant_get_variant_animation_state(long giant_index)
{
    long value = _string_id_global__buckle;
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const giant_definition *definition = (const giant_definition *)tag_get(0, giant->object.definition_index);
    // match: 0x376ae8: tag definition is non-null, folding the variant check below
    __assume(definition != 0);
    const giant_buckle_parameters *variant = &definition->buckle_settings[giant->buckling_type];
    if (variant && variant->buckle_animation != -1)
        value = variant->buckle_animation;
    return value;
}

static __forceinline real_point3d *giants_buckling_transform_point(const real_matrix4x3 *matrix, const real_point3d *point, real_point3d *result)
{
    float forward_j = matrix->forward.j;
    float up_j = matrix->up.j;
    float scaled_x = point->x * matrix->scale;
    float y = point->y;
    y *= matrix->scale;
    float z = point->z;
    z *= matrix->scale;
    result->x = scaled_x * matrix->forward.i + y * matrix->left.i + z * matrix->up.i + matrix->position.x;
    result->y = (scaled_x * forward_j + z * up_j) + y * matrix->left.j + matrix->position.y;
    result->z = (y * matrix->left.k + z * matrix->up.k) + scaled_x * matrix->forward.k + matrix->position.z;
    return result;
}

static __forceinline float giants_buckling_distance_squared2d(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    return dx * dx + dy * dy;
}

// @address 0x375cc8 ?setup_buckling_globals@@YAXJJJPBUreal_matrix4x3@@MMMM@Z
void setup_buckling_globals(long giant_index, long x_step_count, long y_step_count, const real_matrix4x3 *world_center_matrix,
    float x_min, float y_min, float x_stride, float y_stride)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    giant->buckle_workspace.width = (short)x_step_count;
    giant->buckle_workspace.height = (short)y_step_count;
    memcpy(&giant->bottom_center, world_center_matrix, sizeof(real_matrix4x3));
    giant->maxima = world_center_matrix->position;
    giant->minima = world_center_matrix->position;
    real_point3d ground;
    if (::giant_find_ground_point(giant_index, &world_center_matrix->position, 0,
            0, &ground))
    {
        giant->bottom_center.position.z = ground.z;
        giant->maxima = ground;
        giant->minima = ground;
    }
    for (long x = 0; x < x_step_count; ++x)
    {
        for (long y = 0; y < y_step_count; ++y)
        {
            real_point3d local_point;
            local_point.x = x_min + (float)x * x_stride;
            local_point.y = y_min + (float)y * y_stride;
            local_point.z = 0.0f;
            real_point3d world_point;
            giants_buckling_transform_point(world_center_matrix, &local_point, &world_point);
            real_point3d *point = &giant->buckle_workspace.points[y][x];
            *point = world_point;
            if (::giant_find_ground_point(giant_index, &world_point, 0,
                    0, &ground))
                *point = ground;
            if (point->z > giant->maxima.z)
                giant->maxima = *point;
            else if (point->z == giant->maxima.z)
            {
                float highest_distance = giants_buckling_distance_squared2d(&giant->bottom_center.position, &giant->maxima);
                float point_distance = giants_buckling_distance_squared2d(&giant->bottom_center.position, point);
                if (point_distance < highest_distance)
                    giant->maxima = *point;
            }
            if (point->z < giant->minima.z)
            {
                giant->minima = *point;
                giant->bottom_center.position.z = point->z;
            }
        }
    }
}
struct render_model_definition;

// 0x35f5d0: the giant's node matrices, adjusted for foot IK when its feet are planted
// @address 0x3754b0 ?giant_adjust_node_matrices@@YAXJJPAUreal_matrix4x3@@@Z
void giant_adjust_node_matrices(long giant_index, long node_matrices_count, real_matrix4x3 *node_matrices)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const giant_definition *definition = (const giant_definition *)tag_get(0, giant->object.definition_index);
    float ik_scale = definition->ankle_ik_scale > 0.0f ? definition->ankle_ik_scale : 1.0f;
    ik_scale = MIN(ik_scale, 1.0f);
    if (*(long *)((char *)giant + giant->unit.motor_state.offset) != 11)
    {
        c_animation_manager *manager = (c_animation_manager *)((char *)giant + giant->object.animation.offset);
        const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get(0, manager->m_graph_tag_index);
        float elevation_ratio = 1.0f;
        const c_interpolator_control *elevation_control = &manager->m_animation_node_interpolator;
        if (giant->custom_animation_recovery_time > 0.0f && elevation_control->enabled())
            elevation_ratio = elevation_control->get_ratio();
        giant_update_foot_tracking(giant_index);
        giant_update_elevation(giant_index, elevation_ratio);
        for (long foot_index = 0; foot_index < giant->foot_count; foot_index++)
        {
            s_giant_foot_data *foot = &giant->foot_data[foot_index];
            object_marker foot_marker;
            object_marker ankle_marker;
            if (foot->state.get() != k_foot_tracking_unlocked && foot->foot_flags.test(k_giant_foot_target_ready_bit))
            {
                const s_giant_foot_tracking_member *member = TAG_BLOCK_GET_ELEMENT(&graph->m_foot_markers, foot_index, const s_giant_foot_tracking_member);
                if (member->foot_marker_name != -1)
                {
                    if (internal_object_get_markers_by_string_id(giant_index, member->foot_marker_name, &foot_marker, 1, false))
                    {
                        const animation_graph_node *node = &((const animation_graph_node *)graph->m_node_list.address)[foot_marker.node_index];
                        if (node->parent_node_index != -1)
                        {
                            long foot_node_index = foot_marker.node_index;
                            long parent_node_index = node->parent_node_index;
                            float parent_distance = distance3d(&node_matrices[parent_node_index].position, &node_matrices[foot_node_index].position);
                            float marker_distance = distance3d(&node_matrices[foot_node_index].position, &foot_marker.matrix.position);
                            float minimum_length = fabsf(marker_distance - parent_distance);
                            float maximum_length = marker_distance + parent_distance;
                            float range = fabsf(maximum_length - minimum_length);
                            minimum_length += range * 0.25f;
                            maximum_length -= range * 0.2f;
                            if (member->ankle_marker_name != -1)
                            {
                                if (internal_object_get_markers_by_string_id(giant_index, member->ankle_marker_name, &ankle_marker, 1, false))
                                {
                                    real_vector3d direction;
                                    vector_from_points3d(&foot->target_point, &ankle_marker.matrix.position, &direction);
                                    direction.k = MAX(direction.k, minimum_length);
                                    float length = normalize3d(&direction) * ik_scale;
                                    length = PIN(length, minimum_length, maximum_length);
                                    real_point3d ankle_point;
                                    point_from_line3d(&foot->target_point, &direction, length, &ankle_point);
                                    giant_ik_foot_chain(giant_index, &ankle_point, foot->target_scale *elevation_ratio, member->ankle_marker_name, -100.0f,
                                        100.0f, node_matrices_count, node_matrices);
                                }
                            }
                            giant_ik_foot_chain(giant_index, &foot->target_point, foot->target_scale *elevation_ratio, member->foot_marker_name, -100.0f,
                                100.0f, node_matrices_count, node_matrices);
                        }
                    }
                }
            }
        }
    }
}

struct s_objects_element_array;

static __forceinline real_vector3d *giants_ik_cross_product(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    result->i = a->j * b->k - a->k * b->j;
    result->j = a->k * b->i - a->i * b->k;
    result->k = a->i * b->j - a->j * b->i;
    return result;
}

// @address 0x3750a0 ?giant_ik_foot_chain@@YA_NJPATreal_point3d@@MJMMJPAUreal_matrix4x3@@@Z
bool giant_ik_foot_chain(long giant_index, real_point3d *world_target_point, float target_scale, long foot_marker_name, float lower_limit, float upper_limit,
    long node_matrices_count, real_matrix4x3 *node_matrices)
{
    bool result = false;
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const s_model_definition *model = (const s_model_definition *)tag_get(0, 
        ((const _object_definition *)global_tag_instances[datum_index_to_absolute_index(giant->object.definition_index)].definition)->model.index);
    const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get(0, 
        ((const c_animation_manager *)((const char *)giant + giant->object.animation.offset))->m_graph_tag_index);
    object_marker marker;
    if (internal_object_get_markers_by_string_id(giant_index, foot_marker_name, &marker, 1, false) != 0)
    {
        const animation_graph_node *node = &((const animation_graph_node *)graph->m_node_list.address)[marker.node_index];
        if (node->parent_node_index != -1)
        {
            long joint_index = marker.node_index;
            long root_index = node->parent_node_index;
            real_matrix4x3 inverse_joint;
            matrix4x3_inverse(&node_matrices[joint_index], &inverse_joint);
            real_point3d foot = marker.matrix.position;
            real_vector3d reach_direction;
            vector_from_points3d(&node_matrices[root_index].position, &foot, &reach_direction);
            normalize3d(&reach_direction);
            real_vector3d forward;
            vector_from_points3d(&node_matrices[joint_index].position, &foot, &forward);
            normalize3d(&forward);
            real_vector3d root_forward;
            vector_from_points3d(&node_matrices[root_index].position, &node_matrices[joint_index].position, &root_forward);
            normalize3d(&root_forward);
            real_vector3d up;
            giants_ik_cross_product(&reach_direction, &root_forward, &up);
            normalize3d(&up);
            real_matrix4x3 end_matrix;
            matrix4x3_from_point_and_nonaxial_vectors(&end_matrix, &marker.matrix.position, &forward, &up);
            real_vector3d displacement;
            vector_from_points3d(&foot, world_target_point, &displacement);
            displacement.k = PIN(displacement.k, -100.0f, 100.0f);
            real_point3d adjusted_point;
            point_from_line3d(&foot, &displacement, target_scale, &adjusted_point);
            if (target_scale < 1.0f)
            {
                real_point3d ground_point;
                if (giant_find_ground_point(giant_index, &adjusted_point, 0, 0, &ground_point) && adjusted_point.z < ground_point.z)
                    adjusted_point.z = ground_point.z;
            }
            real_matrix4x3 target_matrix;
            matrix4x3_from_point_and_nonaxial_vectors(&target_matrix, &adjusted_point, &forward, &up);
            real_matrix4x3 joint_matrix;
            real_matrix4x3 root_matrix;
            matrix4x3_from_point_and_nonaxial_vectors(&root_matrix, &node_matrices[root_index].position, &root_forward, &up);
            matrix4x3_from_point_and_nonaxial_vectors(&joint_matrix, &node_matrices[joint_index].position, &forward, &up);
            real_matrix4x3 inverse_root;
            matrix4x3_inverse(&root_matrix, &inverse_root);
            real_matrix4x3 inverse_basis;
            matrix4x3_inverse(&joint_matrix, &inverse_basis);
            real_matrix4x3 root_offset;
            matrix4x3_multiply(&inverse_root, &node_matrices[root_index], &root_offset);
            real_matrix4x3 joint_offset;
            matrix4x3_multiply(&inverse_basis, &node_matrices[joint_index], &joint_offset);
            matrix4x3_inverse_kinematics_adjust_matrices_new(&target_matrix, &root_matrix, &joint_matrix, &end_matrix);
            matrix4x3_multiply(&root_matrix, &root_offset, &node_matrices[root_index]);
            matrix4x3_multiply(&joint_matrix, &joint_offset, &node_matrices[joint_index]);
            real_matrix4x3 delta_matrix;
            matrix4x3_multiply(&node_matrices[joint_index], &inverse_joint, &delta_matrix);
            real_matrix4x3 delta_basis;
            memcpy(&delta_basis, &delta_matrix, sizeof(delta_basis));
            matrix4x3_from_point_and_nonaxial_vectors(&delta_matrix, &delta_basis.position, &delta_basis.forward, &delta_basis.up);
            if (internal_object_get_markers_by_string_id(giant_index, foot_marker_name, &marker, 1, false) != 0)
            {
                float dx = marker.matrix.position.x - adjusted_point.x;
                float dy = marker.matrix.position.y - adjusted_point.y;
                float dz = marker.matrix.position.z - adjusted_point.z;
                if (dx * dx + (dz * dz + dy * dy) < 0.01f)
                    result = true;
            }
            const render_model_definition *render_model = (const render_model_definition *)tag_get(0, model->render_model_index);
            model_adjust_node_matrices_children_recursive(render_model, &delta_matrix, joint_index, node_matrices_count, node_matrices);
        }
    }
    return result;
}
// @address 0x827600 s_giant_orientations
#if !defined(_XBOX) || defined(__clang__)
extern "C" {
real_orientation s_giant_orientations[255];
}
#endif
// @rdata 0x8202496c
static const float giants_motion_epsilon = 0.0001f;
static __forceinline void giants_matrix_from_orientation(real_matrix4x3 *matrix, const real_orientation *orientation)
{
    matrix3x3_rotation_from_quaternion(&matrix->rotation, &orientation->rotation);
    matrix->position = orientation->translation;
    matrix->scale = orientation->scale;
}
static __forceinline const c_model_animation *giants_channel_animation(const c_animation_channel *channel)
{
    const c_model_animation *animation = 0;
    if (channel->m_animation_id.valid())
        animation = ((const c_model_animation_graph *)tag_get(0, channel->m_graph_index))->get_animation(channel->m_animation_id);
    return animation;
}

// @address 0x374c98 ?giant_solve_future_marker_position@@YA_NJJJPAUreal_matrix4x3@@@Z
bool giant_solve_future_marker_position(long giant_index, long marker_name, long frame_index, real_matrix4x3 *marker_matrix_out)
{
    bool result = false;
    object_marker marker;
    if (internal_object_get_markers_by_string_id(giant_index, marker_name, &marker, 1, false))
    {
        giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
        memcpy(marker_matrix_out, &marker.matrix, sizeof(*marker_matrix_out));
        const c_animation_channel *channel = (const c_animation_channel *)((const char *)giant + giant->object.animation.offset);
        if (channel->valid())
        {
            long current_frame = (long)channel->m_frame_position;
            if (frame_index >= current_frame)
            {
                const c_model_animation *animation = giants_channel_animation(channel);
                long total_frames = animation->frame_count;
                frame_index = PIN(frame_index, 0, total_frames);
                float ratio = animation->get_playback_ratio_from_frame_position((float)frame_index);
                const _object_definition *object_definition = (const _object_definition *)tag_get(0, giant->object.definition_index);
                const s_model_definition *model = (const s_model_definition *)tag_get(0, object_definition->model.index);
                if (model->render_model_index != -1)
                {
                const render_model_definition *render_model = (const render_model_definition *)tag_get(0, model->render_model_index);
                real_orientation *orientations = s_giant_orientations;
                model_get_node_orientations((s_objects_element_array *)render_model, render_model->nodes.count, (char (*)[32])orientations);
                channel->apply_weighted_node_orientations_at_playback_ratio(
                    render_model, ratio, 1.0f, 0, render_model->nodes.count, orientations, 0, giant_index);
                real_matrix4x3 world;
                object_get_world_matrix(giant_index, &world);
                long frame_count = frame_index - current_frame;
                if (frame_count < 0)
                    frame_count = total_frames - current_frame + frame_index;
                long sample_frame = current_frame;
                for (long frame_offset = 0; frame_offset < frame_count; ++frame_offset)
                {
                    if (++sample_frame >= total_frames)
                        sample_frame = 0;
                    real_point3d translation;
                    float yaw;
                    channel->get_motion_data_for_frame(sample_frame, &translation, &yaw);
                    real_vector3d transformed;
                    matrix4x3_transform_vector(&world, (const real_vector3d *)&translation, &transformed);
                    real_point3d new_position;
                    point_from_line3d(&world.position, &transformed, 1.0f, &new_position);
                    real_vector3d forward = world.forward;
                    real_vector3d up = world.up;
                    if (fabsf(yaw) >= giants_motion_epsilon)
                    {
                        float cosine = (float)cos(yaw);
                        float sine = (float)sin(yaw);
                        rotate_vector_about_axis(&forward, &world.up, sine, cosine);
                    }
                    matrix4x3_rotation_from_vectors(&world, &forward, &up);
                    world.position = new_position;
                }
                real_matrix4x3 local;
                matrix4x3_from_orientation(&local, &orientations[marker.node_index]);
                real_matrix4x3 combined;
                matrix4x3_multiply(&local, &marker.node_matrix, &combined);
                const render_model_node *node = (const render_model_node *)render_model->nodes.address + marker.node_index;
                while (node->parent_node_index != -1)
                {
                    real_matrix4x3 parent_matrix;
                    giants_matrix_from_orientation(&parent_matrix, &orientations[node->parent_node_index]);
                    matrix4x3_multiply(&parent_matrix, &combined, &combined);
                    node = (const render_model_node *)render_model->nodes.address + node->parent_node_index;
                }
                matrix4x3_multiply(&world, &combined, &combined);
                memcpy(marker_matrix_out, &combined, sizeof(*marker_matrix_out));
                result = true;
                }
            }
            else
                result = true;
        }
    }
    return result;
}




// @address 0x3761c8 ?giant_setup_buckling_parameters@@YAXJ@Z
void giant_setup_buckling_parameters(long giant_index)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    const c_animation_manager *animation_manager = (const c_animation_manager *)((const char *)giant + giant->object.animation.offset);
    const giant_definition *definition = (const giant_definition *)tag_get(0, giant->object.definition_index);
    // match: 0x3761c8: tag definition is non-null, folding the variant check below
    __assume(definition != 0);
    const giant_buckle_parameters *variant = &definition->buckle_settings[giant->buckling_type];
    if (!variant || animation_manager->m_goal_settings.state != variant->buckle_animation)
        return;

    giant->buckling_depth = 1.0f;
    unsigned long *giant_flags = &giant->flags;
    *giant_flags &= ~FLAG(k_giant_buckle_rotation_bit);
    giant->buckle_rotation_node_index = -1;
    giant->buckle_rotation = *global_identity_quaternion;
    object_get_world_matrix(giant_index, &giant->buckling_target);
    if (variant->forward_scan_step <= 0 || variant->side_scan_step <= 0)
        return;

    object_marker marker;
    if (!internal_object_get_markers_by_string_id(giant_index, variant->buckle_marker, &marker, 1, false))
        return;

    giant->buckling_depth = 0.0f;
    const c_model_animation *animation = giants_channel_animation((const c_animation_channel *)animation_manager);
    short frame_count = animation->frame_count;
    real_matrix4x3 best_matrix;
    real_matrix4x3 matrix;
    if (!giant_solve_future_marker_position(giant_index, variant->buckle_marker, 0, &best_matrix) ||
        !giant_solve_future_marker_position(giant_index, variant->buckle_marker, frame_count - 1, &matrix))
        return;

    float x_start = -variant->facing_scan_distance;
    float y_start = -variant->side_scan_distance;
    float x_step = variant->facing_scan_distance / (float)variant->forward_scan_step;
    float y_step = variant->side_scan_distance / (float)variant->side_scan_step;
    long x_step_count = variant->forward_scan_step * 2;
    long y_step_count = variant->side_scan_step * 2;
    real_vector3d forward = giant->object.forward;
    forward.k = 0.0f;
    normalize3d(&forward);
    real_matrix4x3 world_center_matrix;
    real_matrix4x3 max_depth_matrix;
    matrix4x3_from_point_and_nonaxial_vectors(&world_center_matrix, &best_matrix.position, &forward, global_up3d);
    matrix4x3_from_point_and_nonaxial_vectors(&max_depth_matrix, &matrix.position, &forward, global_up3d);
    setup_buckling_globals(giant_index, x_step_count, y_step_count, &world_center_matrix, x_start, y_start, x_step, y_step);

    float pitch_minimum = variant->buckle_pitch_min;
    float pitch_maximum = variant->buckle_pitch_max;
    float roll_minimum = variant->buckle_roll_min;
    float roll_maximum = variant->buckle_roll_max;
    if (pitch_minimum > pitch_maximum)
        pitch_maximum = pitch_minimum;
    if (roll_minimum > roll_maximum)
        roll_maximum = roll_minimum;
    const s_buckling_workspace *map = &giant->buckle_workspace;
    float best_score = compute_score_of_buckle_angles(map, 0.0f, 0.0f, &max_depth_matrix, &best_matrix);
    float pitch_step = MAX((pitch_maximum - pitch_minimum) * 0.1f, 0.01f);
    float roll_step = MAX((roll_maximum - roll_minimum) * 0.1f, 0.01f);
    for (float roll = roll_minimum; roll <= roll_maximum; roll += roll_step)
    {
        for (float pitch = pitch_minimum; pitch <= pitch_maximum; pitch += pitch_step)
        {
            float score = compute_score_of_buckle_angles(map, pitch, roll, &max_depth_matrix, &matrix);
            if (score > best_score)
            {
                best_score = score;
                memcpy(&best_matrix, &matrix, sizeof(real_matrix4x3));
            }
        }
    }

    short node_index = marker.node_index;
    real_matrix4x3 *node_matrix = object_get_node_matrix(giant_index, node_index);
    real_matrix4x3 relative;
    real_matrix4x3 rotation_matrix;
    matrix4x3_inverse(&max_depth_matrix, &matrix);
    matrix4x3_multiply(&matrix, node_matrix, &relative);
    matrix4x3_multiply(&best_matrix, &relative, &matrix);
    matrix4x3_inverse(node_matrix, &relative);
    matrix4x3_multiply(&relative, &matrix, &rotation_matrix);
    matrix3x3_rotation_to_quaternion(&rotation_matrix.rotation, &giant->buckle_rotation);
    giant->buckle_rotation_node_index = node_index;
    *giant_flags |= FLAG(k_giant_buckle_rotation_bit);
    memcpy(&giant->buckling_target, &best_matrix, sizeof(real_matrix4x3));

    float center_z = world_center_matrix.position.z;
    float depth = max_depth_matrix.position.z - center_z;
    giant->buckling_slider_start = 0.0f;
    giant->buckling_depth = 0.0f;
    giant->buckling_slider_acceleration = giants_motion_epsilon;
    if (fabs(depth) < giants_motion_epsilon)
        return;

    giant->buckling_depth = (best_matrix.position.z - center_z) / depth;
    giant->buckling_depth = PIN(giant->buckling_depth, 0.0f, 1.0f);
    giant->buckling_slider_velocity = 0.0f;
    float marker_offset = marker.matrix.position.z - center_z;
    giant->buckling_slider_start = PIN(marker_offset / depth, 0.0f, 1.0f);
    float speed = global_gravity_get() * variant->buckle_gravity_scale;
    giant->buckling_slider_acceleration = speed / (float)fabs(depth);
    giant->buckling_slider_acceleration = MAX(giant->buckling_slider_acceleration, giants_motion_epsilon);
}
struct s_location;

class c_animation_channel;
class c_model_animation_graph;

static __forceinline bool giant_animation_channel_active(const c_animation_channel *channel)
{
    return channel->m_initialized != 0 && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}

static __forceinline bool giant_object_flag_test(unsigned long flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}

static __forceinline bool giant_animation_is_world_relative(const c_model_animation *animation)
{
    return ((animation->internal_flags >> _animation_world_relative_bit) & 1) != 0;
}

static __forceinline const c_model_animation *giants_get_active_animation(const c_animation_manager *motion)
{
    const c_animation_channel *channel = &motion->m_state_channel;
    if (giant_animation_channel_active(&motion->m_transition_channel))
        channel = &motion->m_transition_channel;
    if ((unsigned short)channel->m_animation_id.m_index < 0x8000)
        return ((const c_model_animation_graph *)tag_get('jmad', channel->m_graph_index))->get_animation(channel->m_animation_id);
    return 0;
}
static __forceinline void giants_read_state_motion_offsets(const c_animation_manager *motion, real_vector3d *translation, float *yaw)
{
    if (giant_animation_channel_active(&motion->m_transition_channel))
    {
        ((const c_animation_channel *)&motion->m_transition_channel)->get_motion_offsets(translation, yaw);
    }
    else if (giant_animation_channel_active(&motion->m_state_channel))
    {
        ((const c_animation_channel *)&motion->m_state_channel)->get_motion_offsets(translation, yaw);
    }
    else
    {
        memcpy(translation, &k_real_math_origin3d, sizeof(*translation));
        *yaw = 0.0f;
    }
}

// @address 0x376690 ?giant_handle_motor_update@@YA_NJ_N@Z
bool giant_handle_motor_update(long giant_index, bool allow_giant_ik_and_elevation_control)
{
    object_datum *object = (object_datum *)OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    c_animation_manager *motion = (c_animation_manager *)((char *)object + ((giant_datum *)object)->object.animation.offset);
    c_animation_manager *manager = (c_animation_manager *)motion;
    bool result = false;
    if (manager->current_state_contains_motion_data()
        && !manager->state_channel_finished()
        && !manager->state_channel_paused()
        && (motion->m_flags & FLAG(_animation_manager_pause_animation)) == 0)
    {
        real_vector3d forward = object->forward;
        const c_model_animation *animation = giants_get_active_animation(motion);
        if (animation != 0 && !giant_animation_is_world_relative(animation))
        {
            real_vector3d translation;
            float yaw;
            giants_read_state_motion_offsets(motion, &translation, &yaw);
            real_matrix4x3 matrix;
            matrix4x3_rotation_from_vectors(&matrix, &object->forward, &object->up);
            real_vector3d offset;
            matrix4x3_transform_vector(&matrix, &translation, &offset);
            real_point3d new_position;
            point_from_line3d(&object->relative_position, &offset, 1.0f, &new_position);
            if (fabs(yaw) >= 0.0001f)
            {
                float cosine = (float)cos(yaw);
                float sine = (float)sin(yaw);
                rotate_vector_about_axis(&forward, &object->up, sine, cosine);
            }
            object_set_position_direct(giant_index, &new_position, &forward, &object->up, 0, false);
        }
        result = true;
    }
    havok_object_halt_keyframed_rigid_bodies(giant_index);
    if (flag_test(((giant_datum *)object)->flags, (long)k_giant_custom_animation_startup_bit))
        object_disconnect_from_physics(giant_index);
    object_compute_node_matrices(giant_index);
    if (allow_giant_ik_and_elevation_control)
    {
        long node_count = (unsigned long)object->node_matrices.size / sizeof(real_matrix4x3);
        real_matrix4x3 *node_matrices = (real_matrix4x3 *)((char *)object + object->node_matrices.offset);
        giant_adjust_node_matrices(giant_index, node_count, node_matrices);
    }
    bool reconnected = false;
    if (flag_test(((giant_datum *)object)->flags, (long)k_giant_custom_animation_startup_bit))
    {
        object_reconnect_to_physics(giant_index);
        reconnected = true;
    }
    giant_datum *giant = (giant_datum *)object;
    unsigned long *flags = &giant->flags;
    *flags &= ~FLAG(k_giant_custom_animation_startup_bit);
    if (flag_test(giant->flags, (long)k_giant_dead_and_finished_animating_bit))
    {
        giant->static_physics_timer = (unsigned char)MIN(giant->static_physics_timer + 1, 254);
        float rebuild_time = (float)TLS_GAME_TIME_GLOBALS->tick_rate * 0.7f + 0.5f;
        long rebuild_tick = (long)rebuild_time;
        if (giant->static_physics_timer == rebuild_tick)
        {
            *flags |= FLAG(k_giant_constructed_with_static_physics_bit);
            havok_object_rebuild(giant_index, 0);
            if (object_early_mover_local_space_index(giant_index) != -1)
            {
                long child_index = ((object_datum *)OBJECT_GET(giant_index, giant_datum, _object_mask_giant))->first_child_object_index;
                while (child_index != -1)
                {
                    object_datum *child = object_get(child_index);
                    long next_index = child->next_object_index;
                    if (giant_object_flag_test(child->physics_flags, _object_is_early_mover_child_bit))
                        object_delete(child_index);
                    child_index = next_index;
                }
            }
        }
    }
    else
    {
        havok_object_keyframed_rigid_bodies_to_node_transforms(giant_index, reconnected);
    }
    return result;
}


// @address 0x376c48 ?giant_find_pathfinding_location@@YAXJPAFPAJPAVc_sector_ref@@PATreal_point3d@@1PAK@Z
void giant_find_pathfinding_location(
    // match: 0x376c48: pointer __restrict qualifier prevents alias reload
    long giant_index, short *, long *, c_sector_ref *__restrict sector_ref, real_point3d *pathfinding_point_ref, long *pathfinding_object_index_ref, unsigned long *pathfinding_bsp_reference_ref)
{
    giant_datum *giant = OBJECT_GET(giant_index, giant_datum, _object_mask_giant);
    bool result = false;
    long game_time = TLS_GAME_TIME_GLOBALS->time;
    if (game_time > giant->last_pathfinding_attempt_time)
    {
        collision_result collision;
        giant->last_pathfinding_attempt_time = game_time;
        real_point3d start;
        object_get_origin(giant_index, &start);
        point_from_line3d(&start, global_up3d, 0.4f, &start);
        real_vector3d vector;
        scale_vector3d(global_down3d, 4.0f, &vector);
        if (collision_test_vector(_collision_test_pathfinding_flags, 0, &start, &vector, -1, -1, -1, &collision))
        {
            giant->pathfinding_point = collision.point;
            giant->pathfinding_structure_index = (short)collision.structure_bsp_index;
            giant->pathfinding_surface_index = collision.surface_index;
            giant->pathfinding_object_index = collision.object_index;
            giant->pathfinding_bsp_reference = collision.bsp_reference;
            if (collision.surface_index != -1)
                giant->pathfinding_sector = collision_surface_get_sector((short)collision.structure_bsp_index, collision.surface_index,
                    collision.instanced_geometry_instance_index, collision.object_index, collision.bsp_reference, &collision.point);
            else
            {
                giant->pathfinding_sector.clear();
            }
            result = true;
        }
    }
    else
    {
        result = true;
    }
    if (result)
    {
        if (pathfinding_point_ref)
            *pathfinding_point_ref = giant->pathfinding_point;
        if (pathfinding_object_index_ref)
            *pathfinding_object_index_ref = giant->pathfinding_object_index;
        if (pathfinding_bsp_reference_ref)
            *pathfinding_bsp_reference_ref = giant->pathfinding_bsp_reference;
        if (sector_ref)
        {
            *sector_ref = giant->pathfinding_sector;
            return;
        }
    }
    else
    {
        if (pathfinding_point_ref)
            object_get_origin(giant_index, pathfinding_point_ref);
        if (pathfinding_object_index_ref)
            *pathfinding_object_index_ref = -1;
        if (pathfinding_bsp_reference_ref)
            *pathfinding_bsp_reference_ref = -1;
        if (sector_ref)
        {
            sector_ref->clear();
        }
    }
}
