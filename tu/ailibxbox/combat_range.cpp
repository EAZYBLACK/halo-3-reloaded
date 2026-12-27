// ailibxbox/combat_range.obj: from the records 0x11d200 0x11da18 0x11db30 0x11df98
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/combat_range_constants.h"
#include "ai/actor_destination.h"
#include "memory/tls_globals.h"
#include "units/unit_seat.h"
#include "math/real_math.h"
#include "units/unit_passenger_iterator.h"
#include "ai/actor_datum.h"
#include <math.h>
#include <float.h>
#include "ai/actors.h"
#include "ai/actor_combat.h"
#include "ai/ai_reference_frame.h"
#include "ai/objectives.h"
#include "units/bipeds.h"
#include "ai/props.h"
#include "ai/character_definitions.h"
#include "ai/combat_range.h"
#include "ai/objective_definitions.h"
#include "ai/prop_state.h"
#include "ai/character_weapon_properties.h"
#include "ai/actor_type_flood_types.h"
#include "units/unit_types.h"
#include "units/unit_definitions.h"
#include "objects/object_datum.h"
#include "ai/squad_types.h"
#include "ai/firing_position_definition.h"
#include "cache/cache_files.h"
#include "ai/ai_point3d.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "ai/Zone.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "objects/object_header_access.h"
#include "memory/datum_index.h"
#include "units/unit_seat_flags.h"
#include "ai/actor_firing_position.h"

// @address 0x12d0c8 combat_range_get_actor_weapon_bounds
// @address 0x12d8e0 ?add_actor@c_combat_range@@QAAXJ@Z
// @address 0x35d140 ?biped_get_current_weapon@@YAJJ@Z
// @address 0xbf920 ?actor_weapon_properties_get@@YAPAUcharacter_weapon_properties@@J@Z
// @address 0xd0258 ?character_weapon_properties_get@@YAPAUcharacter_weapon_properties@@JJ@Z
// @address 0xd1520 ?actor_get_weapon_bounds@@YA_NJPAUcharacter_weapon_properties@@PAM11@Z
// @address 0xbdad0 ?character_definition_general_properties_get@@YAPAUcharacter_general_properties@@J@Z
struct s_variant_reference;

extern "C" {
// @address 0x7e6760 k_leader_ideal_fraction
// @address 0x7e6764 k_leader_combat_range_scale
float k_leader_ideal_fraction[] = { 0.8f };
float k_leader_combat_range_scale[] = { 0.5f };
const float k_max_combat_range_scale = 0.5f;
const float k_combat_range_maximum_fraction = 0.8f;
const float k_combat_range_leader_distance = 4.0f;
const float k_real_max = FLT_MAX;
}

#define combat_range_actor_data tls_actor_data()
#define combat_range_object_header_data tls_object_header_data()

static __forceinline zone_definition *combat_range_zone_get(long zone_index)
{
    return (zone_definition *)global_scenario->ai_zones.address + ((unsigned long)zone_index & 0xffff);
}

static __forceinline area_definition *combat_range_zone_area_get(zone_definition *zone, short area_index)
{
    return (area_definition *)zone->areas.address + area_index;
}


bool combat_range_get_actor_weapon_bounds(long actor_index, float *range_min, float *range_max, float *firing_range_max)
{
    character_weapon_properties *best = actor_weapon_properties_get(actor_index);
    actor_datum *player = (actor_datum *)(combat_range_actor_data->data + (actor_index & 0xffff) * 0xa8c);
    bool result = false;
    if (!best) {
        if (player->root_vehicle_index != -1) {
            long vehicle_index = player->root_vehicle_index;
            bool found_gunner = false;
            c_multi_unit_passenger_iterator iterator;
            iterator.begin(vehicle_index);
            if (iterator.next()) {
                const cache_file_tag_instance *tags = global_tag_instances;
                do {
                    object_datum *unit = object_get(iterator.m_passenger_unit_index);
                    if (unit->type)
                        continue;
                    long weapon_index = biped_get_current_weapon(iterator.m_passenger_unit_index);
                    if (weapon_index == -1)
                        continue;
                    long owner_index = ((unit_datum *)unit)->unit.actor_index;
                    object_header_datum *headers = (object_header_datum *)combat_range_object_header_data->data;
                    long definition_index = headers[datum_index_to_absolute_index(weapon_index)].datum->definition_index;
                    if (owner_index == -1)
                        owner_index = actor_index;
                    character_weapon_properties *properties = character_weapon_properties_get(
                        ((actor_datum *)(combat_range_actor_data->data + (owner_index & 0xffff) * 0xa8c))->character_definition_index,
                        definition_index);
                    if (!properties)
                        continue;
                    bool gunner = false;
                    if (iterator.m_passenger_seat_index != -1 && iterator.m_passenger_parent_unit_index != -1) {
                        object_datum *vehicle = headers[datum_index_to_absolute_index(iterator.m_passenger_parent_unit_index)].datum;
                        unit_definition *definition = (unit_definition *)tags[datum_index_to_absolute_index(vehicle->definition_index)].definition;
                        gunner = (((unit_seat *)definition->seats.address)[iterator.m_passenger_seat_index].flags >> _unit_seat_is_gunner_bit) & 1;
                    }
                    if (!best || (gunner && !found_gunner) || best->maximum_firing_range > properties->maximum_firing_range)
                        best = properties;
                    found_gunner = found_gunner || gunner;
                } while (iterator.next());
            }
        }
    }
    if (best)
        result = actor_get_weapon_bounds(actor_index, best, range_min, range_max, firing_range_max);
    if (!result && ::actor_get_standing(actor_index) == _actor_standing_leader) {
        if (range_min)
            *range_min = 3.0f;
        if (range_max)
            *range_max = 6.0f;
        if (firing_range_max)
            *firing_range_max = 15.0f;
        return true;
    }
    return result;
}



typedef char combat_range_size[(sizeof(c_combat_range) == 0x68) ? 1 : -1];
typedef char combat_range_target_offset[(offsetof(c_combat_range, m_target_point) == 0x18) ? 1 : -1];
typedef char combat_range_actor_count_offset[(offsetof(c_combat_range, m_follower_count) == 0x3e) ? 1 : -1];


__forceinline bool c_combat_range::set_target_from_actor(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(combat_range_actor_data, actor_index);
    m_target_valid = false;
    if (actor->target_prop_index != -1) {
        prop_state *prop = (prop_state *)prop_state_get_by_index(actor->target_prop_index);
        m_target_point = prop->body_position;
        m_target_valid = true;
    }
    return m_target_valid;
}

__forceinline bool c_combat_range::set_weapon_range_from_actor(long actor_index)
{
    m_weapon_range_valid = combat_range_get_actor_weapon_bounds(actor_index, &m_weapon_range_min, &m_weapon_range_max, &m_firing_range_max);
    return m_weapon_range_valid;
}

__forceinline void c_combat_range::set_constraints_from_actor(long actor_index)
{
    if (actor_index != -1) {
        long squad_index = datum_get<actor_datum>(combat_range_actor_data, actor_index)->squad_index;
        if (squad_index != -1) {
            squad_datum *squad = (squad_datum *)(tls_squad_data()->data + (squad_index & 0xffff) * 0xb0);
            if (::squad_valid_task((squad_datum *)(const s_variant_reference *)squad))
                set_constraints_from_task(squad->objective_index, squad->task_index);
        }
    }
}

__forceinline void c_combat_range::get_constraints(short standing, float *constraints_min_out, float *constraints_max_out)
{
    float constraint_maximum = k_real_max;
    float constraint_minimum = 0.0f;
    if (standing == _actor_standing_leader && m_leader_constraints_valid) {
        constraint_minimum = m_leader_constraints_min;
        constraint_maximum = m_leader_constraints_max;
    } else if (m_constraints_valid) {
        constraint_minimum = m_constraints_min;
        constraint_maximum = m_constraints_max;
    }
    *constraints_min_out = constraint_minimum;
    *constraints_max_out = constraint_maximum;
}

__forceinline void c_combat_range::set_constraints(float constraints_min, float constraints_max)
{
    m_constraints_min = constraints_min;
    m_constraints_max = constraints_max;
    m_constraints_valid = true;
}

__forceinline void c_combat_range::set_leader_constraints(float leader_constraints_min, float leader_constraints_max)
{
    m_leader_constraints_min = leader_constraints_min;
    m_leader_constraints_max = leader_constraints_max;
    m_leader_constraints_valid = true;
}



void c_combat_range::add_actor(long actor_index)
{
    character_general_properties *properties = (character_general_properties *)character_definition_general_properties_get(
        ((actor_datum *)(combat_range_actor_data->data + (actor_index & 0xffff) * 0xa8c))->character_definition_index);
    if (::actor_get_standing(actor_index) == _actor_standing_leader) {
        m_leader_index = actor_index;
        return;
    }
    float bounds[2];
    if ((!properties || !(properties->flags & FLAG(_character_general_leader_independent_bit))) && actor_get_weapon_bounds(actor_index, 0, &bounds[0], &bounds[1], 0)) {
        float maximum = 4.0f;
        if (properties && properties->combat_max_dist_from_leader > 0.0f)
            maximum = properties->combat_max_dist_from_leader;
        if (m_max_leader_dist > maximum)
            maximum = m_max_leader_dist;
        m_max_leader_dist = maximum;
        float minimum = bounds[0];
        if (!(m_follower_min_range > minimum))
            minimum = m_follower_min_range;
        m_follower_min_range = minimum;
        float distance = m_follower_max_range;
        if (!(distance > bounds[1]))
            distance = bounds[1];
        m_follower_max_range = distance;
        m_follower_count++;
    }
}

// @address 0x12d9f8 ?place_actor@c_combat_range@@QAA_NJ@Z
bool c_combat_range::place_actor(long actor_index)
{
    bool result = false;
    if ((m_target_valid || set_target_from_actor(actor_index)) &&
        (m_weapon_range_valid || set_weapon_range_from_actor(actor_index))) {
        if (!m_constraints_valid)
            set_constraints_from_actor(actor_index);

        short standing = ::actor_get_standing(actor_index);
        float ideal_fraction = 0.3f;
        float ideal_scale = ideal_fraction;
        actor_datum *actor = datum_get<actor_datum>(combat_range_actor_data, actor_index);
        character_general_properties *properties = (character_general_properties *)character_definition_general_properties_get(actor->character_definition_index);
        float minimum = m_weapon_range_min;
        float spread = m_weapon_range_max - minimum;
        float range_scale = 1.0f;
        if (m_follower_count > 0 && actor->root_vehicle_index == -1 && (!properties || !(properties->flags & FLAG(_character_general_leader_independent_bit)))) {
            switch (standing) {
            case _actor_standing_none:
                break;
            case _actor_standing_follower:
            case _actor_standing_peer:
                if (m_leader_index != -1) {
                    float weapon_range = k_combat_range_leader_distance;
                    if (properties && properties->combat_max_dist_from_leader > 0.0f)
                        weapon_range = properties->combat_max_dist_from_leader;
                    float leader_minimum;
                    float leader_maximum;
                    combat_range_get_actor_weapon_bounds(m_leader_index, &leader_minimum, &leader_maximum, 0);
                    real_point3d destination;
                    actor_get_destination(m_leader_index, &destination);
                    float value = distance2d(&destination.xy, &m_target_point.xy) -
                        k_leader_combat_range_scale[0] * ((leader_maximum - leader_minimum) * k_leader_ideal_fraction[0]) - weapon_range;
                    if (minimum <= value)
                        minimum = value;
                }
                break;
            default: {
                float follower_minimum;
                float follower_maximum;
                get_constraints(_actor_standing_follower, &follower_minimum, &follower_maximum);
                minimum = m_max_leader_dist + MAX(m_follower_min_range, follower_minimum);
                range_scale = k_leader_combat_range_scale[0];
                ideal_scale = k_leader_ideal_fraction[0];
                break;
            }
            }
        }
        float leader_minimum;
        float leader_maximum;
        get_constraints(standing, &leader_minimum, &leader_maximum);
        float weapon_minimum = m_weapon_range_min;
        minimum = MAX(leader_minimum, MAX(minimum, weapon_minimum));
        float maximum_range = range_scale * spread + minimum;
        if (standing != _actor_standing_leader && minimum < weapon_minimum)
            minimum = weapon_minimum;
        float overflow = maximum_range - leader_maximum;
        if (overflow > 0.0f) {
            minimum -= overflow;
            maximum_range -= overflow;
        }
        if (standing != _actor_standing_leader && minimum < weapon_minimum) {
            float ratio = MAX(k_max_combat_range_scale, 1.0f - (weapon_minimum - minimum) / (maximum_range - minimum));
            minimum = (1.0f - ratio) * (maximum_range - minimum) + minimum;
            range_scale = ratio;
        }
        minimum = MAX(range_scale * k_max_combat_range_scale, minimum);
        m_range_min_inner = minimum;
        m_range_max_outer = maximum_range;
        m_range_min_outer = MAX(0.0f, minimum - (range_scale * k_max_combat_range_scale));
        m_range_max_inner = range_scale * spread * k_combat_range_maximum_fraction + minimum;
        m_range_max_firing = m_range_max_outer - m_weapon_range_max + m_firing_range_max;
        m_range_ideal = (m_range_max_inner - m_range_min_inner) * ideal_scale + m_range_min_inner;
        if (actor->root_vehicle_index != -1) {
            float adjusted = (m_range_max_inner - m_range_min_inner) * k_combat_range_maximum_fraction + m_range_min_inner;
            float limit = (m_weapon_range_max - m_weapon_range_min) * ideal_fraction + m_weapon_range_min;
            if (adjusted <= limit)
                limit = adjusted;
            if (limit <= m_range_ideal)
                limit = m_range_ideal;
            m_range_ideal = limit;
        }
        result = true;
    }
    return result;
}


// @address 0x12de68 ?set_constraints_from_task@c_combat_range@@QAA_NFF@Z
bool c_combat_range::set_constraints_from_task(short objective_index, short task_index)
{
    float dy = 0.0f;
    m_constraints_valid = false;
    if (m_target_valid) {
        s_objective *objective = (s_objective *)global_scenario->ai_objectives.address + objective_index;
        s_task *task = (s_task *)objective->tasks.address + task_index;
        bool leader_ready = false;
        bool found = false;
        bool found_leader = false;
        float minimum = 3.4028234663852886e+38f;
        float maximum = 0.0f;
        float leader_minimum = 3.4028234663852886e+38f;
        float leader_maximum = 0.0f;
        if (m_leader_index != -1)
            leader_ready = datum_get<actor_datum>(combat_range_actor_data, m_leader_index)->goal_status == _actor_goal_achieved;
        for (short area_index = 0; area_index < task->areas.count; ++area_index) {
            s_area_reference *area = (s_area_reference *)task->areas.address + area_index;
            if (leader_ready && !(area->flags & 1))
                continue;
            short type = area->type;
            if (type == 1)
                continue;
            if ((unsigned short)area->zone_index == 0xffff)
                continue;
            if (area->area_index == -1)
                continue;
            zone_definition *zone = combat_range_zone_get(area->zone_index);
            area_definition *definition = combat_range_zone_area_get(zone, area->area_index);
            short firing_position = definition->starting_index;
            long end = firing_position + definition->count;
            for (; firing_position < end; ++firing_position) {
                if (firing_position >= 0 && firing_position < zone->firing_points.count) {
                    real_point3d position;
                    ::ai_point_get_position(
                        (::c_ai_point3d const *)&((firing_position_definition *)zone->firing_points.address)[firing_position],
                        &position);
                    float dx = m_target_point.x - position.x;
                    dy = m_target_point.y - position.y;
                    float distance_squared = dy * dy + dx * dx;
                    if (minimum > distance_squared)
                        minimum = distance_squared;
                    if (maximum <= distance_squared)
                        maximum = distance_squared;
                    if (type == 2) {
                        if (leader_minimum > distance_squared)
                            leader_minimum = distance_squared;
                        if (leader_maximum <= distance_squared)
                            leader_maximum = distance_squared;
                        found_leader = true;
                    }
                    found = true;
                }
            }
        }
        if (found) {
            set_constraints(sqrtf(minimum), sqrtf(maximum));
            if (found_leader)
                set_leader_constraints(sqrtf(leader_minimum), sqrtf(leader_maximum));
        }
    }
    return m_constraints_valid;
}
