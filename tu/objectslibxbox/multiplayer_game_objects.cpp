// objectslibxbox/multiplayer_game_objects.obj: from the records 0x2ed458 0x351830 0x351b40 0x351c40 0x351d30 0x351e38 0x352080 0x352288
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "memory/data_types.h"
#include "memory/tls_globals.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
#include "game/player_types.h"
#include "game/game_globals.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "game/map_variant.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/game_engine.h"
#include "objects/objects.h"
#include "units/units.h"
#include "math/collisions_simple.h"
#include "objects/multiplayer_game_objects.h"
#include "math/matrix_math.h"
#include "scenario/scenario.h"
#include "objects/multiplayer_object_types.h"
#include "game/game_engine_vip_variant.h"
#include "game/game_engine_vip_globals.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "objects/object_definitions.h"
#include "game/player_access.h"
// @address 0x302da8 ?calculate_influence_boundary_geometry@@YAXPAUs_multiplayer_object_boundary_geometry_data@@J@Z
// @address 0x367b18 ?multiplayer_get_spawn_object_position_and_facing_vectors@@YAXJPATreal_point3d@@PATreal_vector3d@@1@Z
// @address 0x367c08 ?point_in_multiplayer_object_boundary@@YA_NPBTreal_point3d@@PBUs_multiplayer_object_boundary_geometry_data@@@Z
// @address 0x367d10 ?player_in_multiplayer_object_boundary@@YA_NJPBUs_multiplayer_object_boundary_geometry_data@@@Z
// @address 0x367f58 ?multiplayer_object_calculate_boundary_geometry_from_properties@@YAXJPBUs_multiplayer_object_properties@@PAUs_multiplayer_object_boundary_geometry_data@@_N@Z
// @address 0x368160 ?multiplayer_object_calculate_box_boundary_geometry@@YAXPBUs_multiplayer_object_properties@@PAUs_multiplayer_object_boundary_geometry_data@@@Z

template<typename t_enum, typename t_storage, long k_minimum, long k_maximum>
static __forceinline bool multiplayer_game_objects_enum_in_range(const c_enum<t_enum, t_storage, k_minimum, k_maximum> &value)
{
    bool result = false;
    if (value.m_storage >= k_minimum && value.m_storage < k_maximum)
        result = true;
    return result;
}

template<typename t_enum, typename t_storage, long k_count>
static __forceinline bool multiplayer_game_objects_flags_valid(const c_flags_no_init<t_enum, t_storage, k_count> &flags)
{
    unsigned long mask = (1UL << k_count) - 1;
    return ((unsigned long)flags.get_unsafe() & ~mask) == 0;
}

// @rdata 0x8202496c
static const float multiplayer_game_objects_boundary_size_epsilon = 0.0001f;

void calculate_influence_boundary_geometry(s_multiplayer_object_boundary_geometry_data *boundary, long unit_index)
{
    if (unit_index != -1)
    {
        s_multiplayer_object_properties local;
        long definition_index = -1;
        local.flags.clear();
        local.teleporter_passability.clear();
        local.game_engine_placement_flags.clear();
        if (game_engine_running() && global_game_globals != 0 && global_game_globals->multiplayer_globals_index != -1)
        {
            const s_multiplayer_globals_definition *multiplayer_globals
                = TAG_GET('mulg', const s_multiplayer_globals_definition, global_game_globals->multiplayer_globals_index);
            if (multiplayer_globals != 0)
            {
                const s_multiplayer_runtime_globals_definition *runtime
                    = (const s_multiplayer_runtime_globals_definition *)multiplayer_globals->runtime.address;
                definition_index = runtime->vip_influence_area_reference.index;
            }
        }

        const _object_definition *boundary_definition = TAG_GET('obje', const _object_definition, definition_index);
        const s_multiplayer_object_properties_definition *geometry_definition
            = (const s_multiplayer_object_properties_definition *)boundary_definition->multiplayer_object.address;
        local.initialize_from_object_definition_and_scenario_placement(definition_index, geometry_definition, 0);
        float value = (float)(short)vip_variant->m_influence_radius;
        local.boundary_box_length = value;
        local.boundary_width_or_radius = value;
        multiplayer_object_calculate_boundary_geometry_from_properties(unit_index, &local, boundary, false);
    }
}

// @address 0x367708 ?initialize_from_object_definition_and_scenario_placement@s_multiplayer_object_properties@@QAAXJPBUs_multiplayer_object_properties_definition@@PBUs_scenario_multiplayer_object_properties@@@Z
void s_multiplayer_object_properties::initialize_from_object_definition_and_scenario_placement(long definition_index,
    const s_multiplayer_object_properties_definition *object_definition,
    const s_scenario_multiplayer_object_properties *placement_data)
{
    flags = object_definition->flags;
    type = object_definition->type;
    shape = object_definition->shape;
    remapping = _object_remapping_default;
    teleporter_channel = _channel_alpha;
    teleporter_passability = object_definition->teleporter_passability;
    game_engine_symmetric_placement = _game_engine_disregard_symmetry_for_placement;
    game_engine_placement_flags = object_definition->game_engine_placement_flags;
    if (game_engine_placement_flags.is_empty())
        game_engine_placement_flags.set_unsafe(k_all_scenario_game_engine_types);
    team_designator.m_storage = _multiplayer_team_designator_neutral;
    spawn_order = -1;
    quota_minimum = 0;
    quota_maximum = -1;
    spawn_timer_type = object_definition->default_spawn_timer_type;
    spawn_time_seconds = object_definition->default_spawn_time_seconds;
    abandoned_time_seconds = object_definition->default_abandoned_time_seconds;
    boundary_width_or_radius = object_definition->boundary_width_or_radius;
    boundary_box_length = object_definition->boundary_box_length;
    boundary_positive_height = object_definition->boundary_positive_height;
    boundary_negative_height = object_definition->boundary_negative_height;
    respawn_weight = object_definition->respawn_weight;
    respawn_weight_randomness = 0.0f;
    flag_away_respawn_influencer_weight = object_definition->flag_away_respawn_weight;
    flag_at_home_respawn_influencer_weight = object_definition->flag_at_home_respawn_weight;
    boundary_center_marker_name = object_definition->boundary_center_marker_name;
    spawned_object_marker_name = object_definition->spawned_object_marker_name;
    spawned_object_definition_index = object_definition->spawned_object_reference.index;
    boundary_material_name = object_definition->boundary_material_name;
    if (placement_data)
    {
        flags.set(_unique_spawn_bit, placement_data->spawn_flags.test(_placement_unique_spawn_bit));
        flags.set(_not_initially_placed_bit, placement_data->spawn_flags.test(_placement_not_initially_placed_bit));
        shape = multiplayer_game_objects_enum_in_range(placement_data->override_shape) &&
            placement_data->override_shape != _shape_unused
            ? placement_data->override_shape : shape;
        remapping = placement_data->remapping;
        teleporter_channel = placement_data->teleporter_channel;
        game_engine_symmetric_placement = placement_data->game_engine_symmetric_placement;
        const bool &placement_flags_valid = multiplayer_game_objects_flags_valid(placement_data->game_engine_placement_flags);
        if (placement_flags_valid && !placement_data->game_engine_placement_flags.is_empty())
            game_engine_placement_flags = placement_data->game_engine_placement_flags;
        team_designator = placement_data->team_designator;
        spawn_order = placement_data->spawn_order;
        quota_minimum = placement_data->quota_minimum;
        quota_maximum = placement_data->quota_maximum;
        if (placement_data->spawn_time_seconds > 0)
            spawn_time_seconds = placement_data->spawn_time_seconds;
        if (placement_data->abandoned_time_seconds != 0)
            abandoned_time_seconds = placement_data->abandoned_time_seconds;
        if (fabsf(placement_data->override_boundary_width_or_radius) > 0.001f)
            boundary_width_or_radius = placement_data->override_boundary_width_or_radius;
        if (fabsf(placement_data->override_boundary_box_length) > 0.001f)
            boundary_box_length = placement_data->override_boundary_box_length;
        if (fabsf(placement_data->override_boundary_positive_height) > 0.001f)
            boundary_positive_height = placement_data->override_boundary_positive_height;
        if (fabsf(placement_data->override_boundary_negative_height) > 0.001f)
            boundary_negative_height = placement_data->override_boundary_negative_height;
        if (fabsf(placement_data->respawn_weight) > multiplayer_game_objects_boundary_size_epsilon)
            respawn_weight = placement_data->respawn_weight;
    }
    boundary_standard_shader_index = object_definition->boundary_standard_shader_reference.index;
    boundary_opaque_shader_index = object_definition->boundary_opaque_shader_reference.index;
    switch (shape)
    {
    case _shape_sphere:
        boundary_standard_shader_index = object_definition->sphere_boundary_standard_shader_reference.index != -1 ? object_definition->sphere_boundary_standard_shader_reference.index : boundary_standard_shader_index;
        boundary_opaque_shader_index = object_definition->sphere_boundary_opaque_shader_reference.index != -1 ? object_definition->sphere_boundary_opaque_shader_reference.index : boundary_opaque_shader_index;
        break;
    case _shape_cylinder:
        boundary_standard_shader_index = object_definition->cylinder_boundary_standard_shader_reference.index != -1 ? object_definition->cylinder_boundary_standard_shader_reference.index : boundary_standard_shader_index;
        boundary_opaque_shader_index = object_definition->cylinder_boundary_opaque_shader_reference.index != -1 ? object_definition->cylinder_boundary_opaque_shader_reference.index : boundary_opaque_shader_index;
        break;
    case _shape_box:
        boundary_standard_shader_index = object_definition->box_boundary_standard_shader_reference.index != -1 ? object_definition->box_boundary_standard_shader_reference.index : boundary_standard_shader_index;
        boundary_opaque_shader_index = object_definition->box_boundary_opaque_shader_reference.index != -1 ? object_definition->box_boundary_opaque_shader_reference.index : boundary_opaque_shader_index;
        break;
    }
    validate_and_report(definition_index);
}

// @address 0x367a18 ?validate_and_report@s_multiplayer_object_properties@@QAAXJ@Z
void s_multiplayer_object_properties::validate_and_report(long definition_index)
{
    const bool &flags_valid = multiplayer_game_objects_flags_valid(flags);
    if (!flags_valid)
        flags.clear();
    if (type.m_storage < 0 || type.m_storage >= k_multiplayer_object_type_count)
        type = _ordinary_object;
    if (shape.m_storage < 0 || shape.m_storage >= k_multiplayer_object_boundary_count)
        shape = _shape_unused;
    if (remapping.m_storage < 0 || remapping.m_storage >= k_number_of_multiplayer_object_remapping_policies)
        remapping = _object_remapping_default;
    if (teleporter_channel.m_storage >= k_teleporter_channel_count)
        teleporter_channel = _channel_alpha;
    const bool &passability_valid = multiplayer_game_objects_flags_valid(teleporter_passability);
    if (!passability_valid)
        teleporter_passability.clear();
    if (game_engine_symmetric_placement.m_storage >= k_number_of_game_engine_symmetric_placement_settings)
        game_engine_symmetric_placement = _game_engine_disregard_symmetry_for_placement;
    const bool &game_engine_flags_valid = multiplayer_game_objects_flags_valid(game_engine_placement_flags);
    if (!game_engine_flags_valid)
        game_engine_placement_flags.clear();
    if (team_designator.m_storage >= k_multiplayer_team_designator_count)
        team_designator.m_storage = _multiplayer_team_designator_defender;
    if (spawn_timer_type.m_storage < 0 || spawn_timer_type.m_storage >= k_number_of_multiplayer_object_spawn_timer_types)
        spawn_timer_type = _timer_starts_on_death;
}

void multiplayer_get_spawn_object_position_and_facing_vectors(long object_index, real_point3d *position, real_vector3d *forward, real_vector3d *up)
{
    object_datum *object = object_get(object_index);
    s_multiplayer_object_properties *properties = (s_multiplayer_object_properties *)((char *)object + object->multiplayer_data_offset);

    bool get_world_matrix = true;
    real_matrix4x3 matrix;
    if (properties->spawned_object_marker_name != -1 && properties->spawned_object_marker_name != 0)
    {
        object_marker marker;
        if (internal_object_get_markers_by_string_id(object_index, properties->spawned_object_marker_name, &marker, 1, true) > 0)
        {
            memcpy(&matrix, &marker.matrix, sizeof(real_matrix4x3));
            get_world_matrix = false;
        }
    }

    if (get_world_matrix)
    {
        ::object_get_world_matrix(object_index, &matrix);
    }

    *position = matrix.position;
    matrix4x3_transform_vector(&matrix, global_forward3d, forward);
    matrix4x3_transform_vector(&matrix, global_up3d, up);
}

static __forceinline bool multiplayer_game_objects_point_in_sphere_boundary(
    const real_point3d *point, const s_multiplayer_object_boundary_geometry_data *boundary)
{
    return collision_point_in_sphere(point, &boundary->boundary_transform.position, boundary->bounding_sphere_radius);
}

static __forceinline bool multiplayer_game_objects_point_in_cylinder_boundary(
    const real_point3d *point, const s_multiplayer_object_boundary_geometry_data *boundary)
{
    if (collision_point_in_sphere(point, &boundary->boundary_transform.position, boundary->bounding_sphere_radius))
        return ::collision_point_in_cylinder(point, &boundary->boundary_transform,
            boundary->width_or_radius, boundary->positive_height + (float)fabs(boundary->negative_height), (float *)(0));
    else
        return false;
}

static __forceinline bool multiplayer_game_objects_point_in_box_boundary(const real_point3d *point, const s_multiplayer_object_boundary_geometry_data *boundary)
{
    if (collision_point_in_sphere(point, &boundary->boundary_transform.position, boundary->bounding_sphere_radius))
        return ::collision_point_in_box(point, &boundary->boundary_transform, boundary->width_or_radius,
            boundary->box_length, boundary->positive_height + (float)fabs(boundary->negative_height));
    else
        return false;
}

bool point_in_multiplayer_object_boundary(const real_point3d *point, const s_multiplayer_object_boundary_geometry_data *geometry_data)
{
    bool result = false;
    switch (geometry_data->shape)
    {
    case _shape_sphere:
        result = multiplayer_game_objects_point_in_sphere_boundary(point, geometry_data);
        break;
    case _shape_cylinder:
        result = multiplayer_game_objects_point_in_cylinder_boundary(point, geometry_data);
        break;
    case _shape_box:
        result = multiplayer_game_objects_point_in_box_boundary(point, geometry_data);
        break;
    }
    return result;
}



bool player_in_multiplayer_object_boundary(long player_index, const s_multiplayer_object_boundary_geometry_data *geometry_data)
{
    bool result = false;
    player_datum *player = player_get(player_index);
    if (player->unit_index != -1)
    {
        real_point3d points[2];
        object_get_origin(player->unit_index, &points[0]);
        unit_get_body_position(player->unit_index, &points[1]);
        for (unsigned long i = 0; !result && i < 2; i++)
            result = point_in_multiplayer_object_boundary(&points[i], geometry_data);
    }
    return result;
}

static __forceinline void multiplayer_game_objects_calculate_sphere_boundary_geometry(
    const s_multiplayer_object_properties *multiplayer_object_properties, s_multiplayer_object_boundary_geometry_data *boundary_geometry)
{
    boundary_geometry->bounding_sphere_radius = multiplayer_object_properties->boundary_width_or_radius;
}

static __forceinline void multiplayer_game_objects_calculate_cylinder_boundary_geometry(
    const s_multiplayer_object_properties *multiplayer_object_properties, s_multiplayer_object_boundary_geometry_data *boundary_geometry)
{
    real_vector3d up;
    float height = (float)fabs(multiplayer_object_properties->boundary_positive_height);
    float depth = (float)fabs(multiplayer_object_properties->boundary_negative_height);
    float total_height = depth + height;
    float offset = height - total_height * 0.5f;
    float radius = multiplayer_object_properties->boundary_width_or_radius;

    matrix4x3_transform_vector(&boundary_geometry->boundary_transform, global_up3d, &up);
    point_from_line3d(&boundary_geometry->boundary_transform.position, &up, offset, &boundary_geometry->boundary_transform.position);

    float maximum_height = height > depth ? height : depth;
    boundary_geometry->bounding_sphere_radius = maximum_height + radius + total_height;
}

// March picks the opaque shader when the last argument is set; the release body always takes the standard shader.
void multiplayer_object_calculate_boundary_geometry_from_properties(long object_index,
    const s_multiplayer_object_properties *multiplayer_object_properties, s_multiplayer_object_boundary_geometry_data *out_geometry_data,
    bool)
{
    memset(out_geometry_data, 0, sizeof(*out_geometry_data));
    out_geometry_data->shape = multiplayer_object_properties->shape;
    out_geometry_data->shader_definition_index = multiplayer_object_properties->boundary_standard_shader_index;
    out_geometry_data->width_or_radius = multiplayer_object_properties->boundary_width_or_radius;
    out_geometry_data->box_length = multiplayer_object_properties->boundary_box_length;
    out_geometry_data->positive_height = multiplayer_object_properties->boundary_positive_height;
    out_geometry_data->negative_height = multiplayer_object_properties->boundary_negative_height;
    ::object_get_world_matrix(object_index, &out_geometry_data->boundary_transform);

    if (multiplayer_object_properties->boundary_center_marker_name != -1 && multiplayer_object_properties->boundary_center_marker_name != 0)
    {
        object_marker marker;
        if (internal_object_get_markers_by_string_id(object_index, multiplayer_object_properties->boundary_center_marker_name, &marker, 1, true) > 0)
            out_geometry_data->boundary_transform.position = marker.matrix.position;
    }

    out_geometry_data->boundary_transform.scale = 1.0f;
    if ((bool)(_rotl(multiplayer_object_properties->flags, 32 - _fixed_boundary_orientation_bit) & 1))
    {
        out_geometry_data->boundary_transform.forward = *global_forward3d;
        out_geometry_data->boundary_transform.left = *global_left3d;
        out_geometry_data->boundary_transform.up = *global_up3d;
    }

    switch (multiplayer_object_properties->shape)
    {
    case _shape_sphere:
        multiplayer_game_objects_calculate_sphere_boundary_geometry(multiplayer_object_properties, out_geometry_data);
        break;
    case _shape_cylinder:
        multiplayer_game_objects_calculate_cylinder_boundary_geometry(multiplayer_object_properties, out_geometry_data);
        break;
    case _shape_box:
        multiplayer_object_calculate_box_boundary_geometry(multiplayer_object_properties, out_geometry_data);
        break;
    }
}

void multiplayer_object_calculate_box_boundary_geometry(
    const s_multiplayer_object_properties *multiplayer_object_properties, s_multiplayer_object_boundary_geometry_data *geometry_data)
{
    real_vector3d up;
    float width = multiplayer_object_properties->boundary_width_or_radius;
    float length = multiplayer_object_properties->boundary_box_length;
    float height = (float)fabs(multiplayer_object_properties->boundary_positive_height);
    float depth = (float)fabs(multiplayer_object_properties->boundary_negative_height);
    float half_extent = (depth + height) * 0.5f;
    float offset = height - half_extent;

    matrix4x3_transform_vector(&geometry_data->boundary_transform, global_up3d, &up);
    point_from_line3d(&geometry_data->boundary_transform.position, &up, offset, &geometry_data->boundary_transform.position);

    float x = (float)fabs(width) * 0.5f + geometry_data->boundary_transform.position.x;
    float y = (float)fabs(length) * 0.5f + geometry_data->boundary_transform.position.y;
    float z = geometry_data->boundary_transform.position.z + half_extent;
    geometry_data->bounding_sphere_radius = sqrtf(x * x + (z * z + y * y)) + (float)fabs(offset);
}
