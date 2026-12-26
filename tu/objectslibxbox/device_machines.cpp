// objectslibxbox/device_machines.obj: from the records 0xec348 0x348868 0x348a60 0x348a88 0x348b28 0x348ca0 0x348ed0
#include "tag_files/string_ids.h"
#include "sound/game_sound_globals.h"
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "visibility/visibility_portal_activation_types.h"
#include "memory/tls_globals.h"
#include "devices/device_animation_control.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/real_math_constants.h"
#include "cseries/cseries_wrapped.h"
#include "memory/data.h"
#include "tag_files/tag_types.h"
#include "animations/animation_id.h"
#include "objects/object_datum.h"
#include <math.h>
#include "devices/device_datum.h"
#include "devices/device_definitions.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "scenario/scenario_definitions.h"
#include "structures/structure_bsp_tag.h"
#include "structures/structure_cluster_portal.h"
#include "units/unit_types.h"
#include "units/unit_definitions.h"
#include "units/vehicle_definitions.h"
#include "objects/objects.h"
#include "objects/object_animation_manager_inline.h"
#include "cseries/bit_test.h"
#include "ai/ai_reference_frame.h"
#include "devices/device_machines.h"
#include "devices/devices.h"
#include "devices/device_group.h"
#include "physics/havok_utilities.h"
#include "sound/game_sound.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "cache/cache_files.h"
#include "scenario/scenario.h"
#include "structures/cluster_bit_vectors.h"
#include "animations/animation_manager.h"
#include "objects/object_placement.h"
#include "scenario/scenario_tag.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "devices/machine_datum.h"
#include "scenario/scenario_objects.h"
#include "objects/object_type_access.h"
#include "structures/structure_portal_reference_types.h"
// @address 0x35e740 ?machine_place@@YAXJPAUs_scenario_machine@@@Z
// @address 0x35eb78 ?machine_door_test_object@@YA_NJPAJF@Z
struct s_animation_event_data;

typedef char machine_datum_flags_offset[(offsetof(_machine_datum, machine_flags) == 0x228) ? 1 : -1];
typedef char machine_datum_pathfinding_offset[(offsetof(_machine_datum, door_machine_first_portal_index) == 0x232) ? 1 : -1];
typedef char machine_definition_policy_offset[(offsetof(machine_definition, pathfinding_policy) == 0x1a4) ? 1 : -1];
namespace
{
    static __forceinline bool machine_definition_flag_test(const machine_definition *definition, long bit)
    {
        bool result = (bool)((definition->flags >> bit) & 1);
        return result;
    }
    static __forceinline const structure_bsp *structure_bsp_get(long bsp_index)
    {
        return (const structure_bsp *)tag_get('sbsp', TAG_BLOCK_GET_ELEMENT(
            &global_scenario->structure_bsp_references, bsp_index, scenario_structure_bsp_reference)->structure_bsp.index);
    }
    static __forceinline s_portal_reference device_machines_door_portal_reference_get(long zone_set_index, long bsp_index, long portal_index)
    {
        s_portal_reference result;
        short bsp_part = (short)(bsp_index << 10);
        result.value = (short)((*TAG_BLOCK_GET_ELEMENT(
            &TAG_BLOCK_GET_ELEMENT(
                &TAG_BLOCK_GET_ELEMENT(&global_scenario->zone_set_pvs,
                    TAG_BLOCK_GET_ELEMENT(&global_scenario->zone_sets, zone_set_index, s_scenario_zone_set)->zone_set_pvs_index,
                    s_scenario_zone_set_pvs)->structure_portal_device_mapping_block,
                bsp_index, s_scenario_bsp_machine_door_mapping)->machine_door_portal_references,
            portal_index, short) &
                                   1023) |
            bsp_part);
        return result;
    }
    static __forceinline long device_machines_portal_index(s_portal_reference reference)
    {
        return ((long)reference.value << 22) >> 22;
    }
    static __forceinline bool device_machines_cluster_test(const s_game_cluster_bit_vectors *vectors, long bsp_index, long cluster)
    {
        return (vectors->bit_vectors[bsp_index].m_storage[cluster >> 5] & (1 << (cluster & 31))) != 0;
    }
    static __forceinline device_group_datum *device_machines_group_get(long group_index)
    {
        return datum_get<device_group_datum>(g_device_groups_data, group_index);
    }
    static __forceinline long device_machines_portal_bsp_index(s_portal_reference reference)
    {
        return ((long)reference.value << 16) >> 26;
    }
    static __forceinline void device_machines_portal_activation_set_active(s_portal_reference reference, bool active)
    {
        long portal_index = device_machines_portal_index(reference);
        unsigned long *words = &g_active_portal_bitvectors[device_machines_portal_bsp_index(reference) * 16];
        if (active)
            words[portal_index >> 5] |= 1UL << (portal_index & 31);
        else
            words[portal_index >> 5] &= ~(1UL << (portal_index & 31));
    }
    static __forceinline void device_machines_set_door_occlusion(long bsp_index, long door_index, float occlusion)
    {
        if (bsp_index != -1)
        {
            long quantized_occlusion = quantize_real(occlusion, 0.0f, 1.0f, 16, false, false);
            long occlusion_index = game_sound_compute_group_item_offset(bsp_index, door_index);
            g_game_sound_globals->portal_occlusions[occlusion_index] = (unsigned short)quantized_occlusion;
        }
    }
}


static __forceinline void machine_align_rigid_bodies_to_node_positions(long machine_index)
{
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    havok_object_keyframed_rigid_bodies_to_node_transforms(machine_index, true);
    machine->machine_flags.set(_machine_in_motion_bit, false);
}

// @address 0xfc1a0 ?device_update@@YA_NJ@Z
bool device_update(long device_index)
{
    bool result = false;
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(device_index, _object_mask_machine);
    const machine_definition *definition = (const machine_definition *)tag_get('mach', machine->definition_index);
    c_animation_manager *manager = 0;
    if (object_has_animation_manager(device_index))
        manager = (c_animation_manager *)object_header_block_get(machine, &machine->animation);

    machine->device_flags &= ~FLAG(_device_can_move_bit);
    float zero = 0.0f;
    float one = 1.0f;
    if ((machine->device_flags & FLAG(_device_animation_using_position_track)) != 0)
    {
        if ((machine->device_flags & FLAG(_device_position_track_animation_complete)) == 0)
        {
            float previous_position = machine->position;
            float playback_ratio;
            bool finished = update_device_animation_control(device_index, &machine->position_track, manager,
                &machine->position_channel, previous_position, &playback_ratio);
            machine->position = playback_ratio;
            machine->position_velocity = (playback_ratio - previous_position) / tls_game_time_globals()->tick_length;
            if (finished)
                machine->device_flags |= FLAG(_device_position_track_animation_complete);
            else
                machine->device_flags &= ~FLAG(_device_position_track_animation_complete);
            device_set_animation_changed(device_index);
            result = true;
        }
    }
    else if (machine->position_group_index != -1)
    {
        device_group_datum *group = device_machines_group_get(machine->position_group_index);
        if (group->desired_value != machine->position || machine->position_velocity != zero
            || (machine->device_flags & FLAG(_device_force_update_bit)) != 0)
        {
            if (manager != 0 && machine->position_channel.valid())
            {
                float playback_ratio = machine->position;
                if ((machine->device_flags & FLAG(_device_position_reversed_bit)) != 0)
                    playback_ratio = one - playback_ratio;
                machine->position_channel.set_frame_position_from_playback_ratio(playback_ratio);
            }

            float power = machine->power;
            float inverse_power = one - power;
            float acceleration = definition->depowered_position_acceleration_time * inverse_power
                + definition->powered_position_acceleration_time * power;
            float maximum_velocity = definition->depowered_position_transition_time * inverse_power
                + definition->powered_position_transition_time * power;
            bool opening = machine->position_velocity > zero;
            if (acceleration > zero && maximum_velocity > zero)
                machine->device_flags |= FLAG(_device_can_move_bit);
            else
                machine->device_flags &= ~FLAG(_device_can_move_bit);

            if ((float)machine->delay_ticks * tls_game_time_globals()->tick_length >= definition->delay_time
                || machine->position != zero || group->desired_value < machine->position)
            {
                float old_velocity = machine->position_velocity;
                float previous_position = machine->position;
                if (fabsf(old_velocity) > maximum_velocity)
                    machine->position_velocity = opening ? maximum_velocity : -maximum_velocity;
                if (accelerate_to_position(&machine->position, &machine->position_velocity, group->desired_value,
                        tls_game_time_globals()->tick_length, acceleration, maximum_velocity, zero, one,
                        (definition->device_flags & FLAG(_device_position_loops_bit)) != 0))
                {
                    device_effect_new(device_index, opening ? definition->positive_stop_effect.index : definition->negative_stop_effect.index);
                }
                else
                {
                    if (machine->position_velocity != zero && old_velocity * machine->position_velocity <= zero)
                        device_effect_new(device_index, machine->position_velocity > old_velocity
                            ? definition->positive_start_effect.index : definition->negative_start_effect.index);
                }
                if (previous_position != machine->position || (machine->device_flags & FLAG(_device_force_update_bit)) != 0)
                {
                    device_set_animation_changed(device_index);
                    if (manager != 0 && machine->position_channel.valid())
                    {
                        float playback_ratio;
                        if ((machine->device_flags & FLAG(_device_position_reversed_bit)) != 0)
                            playback_ratio = one - machine->position;
                        else
                            playback_ratio = machine->position;
                        machine->position_channel.update_to_playback_ratio(playback_ratio, manager,
                            object_animation_callback, device_index);
                    }
                }
            }
            else
            {
                machine->delay_ticks = (short)(machine->delay_ticks + 1);
                if (machine->delay_ticks == 1)
                    device_effect_new(device_index, definition->delay_effect.index);
            }
            result = true;
        }
        else
        {
            machine->delay_ticks = 0;
        }
    }

    if ((machine->device_flags & FLAG(_device_animation_using_overlay_track)) != 0)
    {
        if ((machine->device_flags & FLAG(_device_overlay_track_animation_complete)) == 0)
        {
            bool finished = update_device_animation_control(device_index, &machine->overlay_track, manager,
                &machine->power_and_overlay_track_channel, zero, 0);
            if (finished)
                machine->device_flags |= FLAG(_device_overlay_track_animation_complete);
            else
                machine->device_flags &= ~FLAG(_device_overlay_track_animation_complete);
            device_set_animation_changed(device_index);
            result = true;
        }
    }
    else if ((machine->device_flags & FLAG(_device_animation_using_position_track)) == 0 && machine->power_group_index != -1)
    {
        device_group_datum *group = device_machines_group_get(machine->power_group_index);
        if (group->desired_value != machine->power || machine->power_velocity != zero)
        {
            if (manager != 0 && machine->power_and_overlay_track_channel.valid())
                machine->power_and_overlay_track_channel.set_frame_position_from_playback_ratio(machine->power);

            float previous_power = machine->power;
            accelerate_to_position(&machine->power, &machine->power_velocity, group->desired_value,
                tls_game_time_globals()->tick_length, definition->power_acceleration_time, definition->power_transition_time,
                zero, one, false);
            if (previous_power != machine->power)
            {
                device_set_animation_changed(device_index);
                if (manager != 0 && machine->power_and_overlay_track_channel.valid())
                    machine->power_and_overlay_track_channel.update_to_playback_ratio(machine->power, manager,
                        object_animation_callback, device_index);
            }
            result = true;
        }
    }

    if ((machine->device_flags & FLAG(_device_animation_using_position_track)) != 0 || machine->position_group_index != -1)
    {
        if ((machine->device_flags & FLAG(_device_force_update_bit)) != 0)
        {
            if (((1 << object_get_type(device_index)) & _object_mask_machine) != 0)
            {
                object_compute_node_matrices(device_index);
                machine_align_rigid_bodies_to_node_positions(device_index);
            }
            result = true;
            machine->device_flags &= ~FLAG(_device_force_update_bit);
        }
    }
    return result;
}

void machine_place(long machine_index, s_scenario_machine *scenario_machine)
{
    _machine_datum *machine =
        (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    if ((scenario_machine->flags & FLAG(_scenario_machine_does_not_operate_automatically_bit)) != 0)
        machine->machine_flags.set(_machine_does_not_operate_automatically_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_does_not_close_automatically_bit)) != 0)
        machine->machine_flags.set(_machine_does_not_close_automatically_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_one_sided_bit)) != 0)
        machine->machine_flags.set(_machine_one_sided_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_one_sided_for_player_bit)) != 0)
        machine->machine_flags.set(_machine_one_sided_for_player_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_never_appears_locked_bit)) != 0)
        machine->machine_flags.set(_machine_never_appears_locked_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_opened_by_melee_attack_bit)) != 0)
        machine->machine_flags.set(_machine_opened_by_melee_attack_bit, true);
    if ((scenario_machine->flags & FLAG(_scenario_machine_ignores_player_bit)) != 0)
        machine->machine_flags.set(_machine_ignores_player_bit, true);
    machine->object_flag_bits().set(_object_static_pathfinding_bit, false);
    machine->object_flag_bits().set(_object_dynamic_pathfinding_disabled_bit, false);
    long definition_index = machine->definition_index;
    short policy = _machine_pathfinding_policy_none;
    switch (scenario_machine->pathfinding_policy)
    {
    case _scenario_machine_pathfinding_policy_default:
        if (definition_index != -1)
        {
            const machine_definition *definition =
                (const machine_definition *)tag_get('mach', definition_index);
            switch (definition->pathfinding_policy)
            {
            case _machine_pathfinding_policy_discs:
                policy = _machine_pathfinding_policy_cut_out;
                break;
            case _machine_pathfinding_policy_sectors:
                policy = _machine_pathfinding_policy_sectors;
                break;
            case _machine_pathfinding_policy_cut_out:
                policy = _machine_pathfinding_policy_discs;
                break;
            }
        }
        break;
    case _scenario_machine_pathfinding_policy_discs:
        policy = _machine_pathfinding_policy_cut_out;
        break;
    case _scenario_machine_pathfinding_policy_sectors:
        policy = _machine_pathfinding_policy_sectors;
        break;
    case _scenario_machine_pathfinding_policy_cut_out:
        policy = _machine_pathfinding_policy_discs;
        break;
    }
    switch (policy)
    {
    case _machine_pathfinding_policy_discs:
    case _machine_pathfinding_policy_none:
        machine->object_flag_bits().set(_object_dynamic_pathfinding_disabled_bit, true);
        break;
    case _machine_pathfinding_policy_sectors:
        machine->object_flag_bits().set(_object_static_pathfinding_bit, true);
        object_refresh_reference_frames(machine_index);
        machine->object_flag_bits().set(_object_dynamic_pathfinding_disabled_bit, true);
        break;
    }
    object_update_collision_culling(machine_index);
}

// @address 0x35e938 ?machine_unplace@@YAXJ@Z
void machine_unplace(long machine_index)
{
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    machine->machine_flags.m_storage = 0;
}

// @address 0x35e960 ?machine_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool machine_new(long machine_index, object_placement_data *placement, bool *out_of_memory)
{
    _machine_datum *machine =
        (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    const machine_definition *definition =
        (const machine_definition *)tag_get('mach', machine->definition_index);
    machine->object_flag_bits().set(_object_static_lighting_recompute_bit, machine_definition_flag_test(definition, _machine_is_elevator_bit));
    machine->object_flag_bits().set(_object_static_lighting_raycast_sideways_bit, machine_definition_flag_test(definition, _machine_is_elevator_bit));
    machine->door_machine_first_portal_index = -1;
    machine->door_machine_portal_index_count = 0;
    machine->door_machine_portal_structure_bsp_index = -1;
    return true;
}

// @address 0x35ea00 ?machine_delete@@YAXJ@Z
void machine_delete(long machine_index)
{
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    if (machine->door_machine_portal_index_count > 0)
    {
        for (long door_index = machine->door_machine_first_portal_index;
             door_index < machine->door_machine_first_portal_index + machine->door_machine_portal_index_count; door_index++)
        {
            s_portal_reference portal = device_machines_door_portal_reference_get(
                global_zone_set_index, machine->door_machine_portal_structure_bsp_index, door_index);
            device_machines_portal_activation_set_active(portal, true);
            device_machines_set_door_occlusion(machine->door_machine_portal_structure_bsp_index, door_index, 0.0f);
        }
    }
}

bool machine_door_test_object(long machine_index, long *object_indices, short object_count)
{
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    bool result = false;
    if ((machine->machine_flags.m_storage & FLAG(_machine_does_not_operate_automatically_bit)) == 0)
    {
        for (long i = 0; i < object_count; i++)
        {
            long index = object_indices[i];
            unit_datum *obj = (unit_datum *)object_get_and_verify_type(index, -1);
            if (((1 << obj->object.identifier_type) & _object_mask_unit) != 0)
            {
                unit_datum *unit = obj;
                unit_definition *definition = (unit_definition *)tag_get('unit', unit->object.definition_index);
                bool opens = true;
                if (((1 << object_get_type(index)) & _object_mask_vehicle) != 0)
                {
                    vehicle_definition *vehicle = (vehicle_definition *)tag_get('vehi', unit->object.definition_index);
                    if (!test_bit(vehicle->flags, _vehicle_can_trigger_automatically_opening_doors_bit))
                        opens = false;
                }
                if ((opens && test_bit(unit->object.damage_flags, _object_dead_bit)) || test_bit(definition->flags, _unit_cannot_open_doors_automatically_bit))
                    opens = false;
                if (opens && ((machine->machine_flags.m_storage & FLAG(_machine_one_sided_bit))
                    || ((machine->machine_flags.m_storage & FLAG(_machine_one_sided_for_player_bit)) && unit->unit.player_index != -1))
                    && machine->position == 0.0f)
                {
                    object_marker marker;
                    if (internal_object_get_markers_by_string_id(machine_index, _string_id_global__one_way, &marker, 1, false) <= 0)
                    {
                        marker.matrix.position = machine->bounding_sphere_center;
                        object_get_orientation(machine_index, &marker.matrix.forward, 0);
                    }
                    real_vector3d direction;
                    vector_from_points3d(&marker.matrix.position, &unit->object.bounding_sphere_center, &direction);
                    if (dot_product3d(&marker.matrix.forward, &direction) > 0.0f)
                        opens = false;
                }
                if ((machine->machine_flags.m_storage & FLAG(_machine_ignores_player_bit)) && unit->unit.player_index != -1)
                    opens = false;
                if (opens)
                    result = true;
            }
        }
    }
    return result;
}

// @address 0x35eda8 ?machine_compute_activation@@YA_NJPBUs_game_cluster_bit_vectors@@PA_N@Z
bool machine_compute_activation(long machine_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active)
{
    bool result = false;
    _machine_datum *machine = (_machine_datum *)object_get_and_verify_type(machine_index, _object_mask_machine);
    if (machine->door_machine_portal_index_count > 0)
    {
        long bsp_index = machine->door_machine_portal_structure_bsp_index;
        const structure_bsp *definition = structure_bsp_get(bsp_index);
        long end_index = machine->door_machine_first_portal_index + machine->door_machine_portal_index_count;
        for (long i = machine->door_machine_first_portal_index; i < end_index; i++)
        {
            s_portal_reference reference = device_machines_door_portal_reference_get(global_zone_set_index, bsp_index, i);
            const cluster_portal *portal = TAG_BLOCK_GET_ELEMENT(&definition->cluster_portals, device_machines_portal_index(reference), cluster_portal);
            if (device_machines_cluster_test(cluster_activation, bsp_index, portal->cluster_indices[0]) ||
                device_machines_cluster_test(cluster_activation, bsp_index, portal->cluster_indices[1]))
            {
                *out_active = true;
                break;
            }
        }
        result = true;
    }
    return result;
}
