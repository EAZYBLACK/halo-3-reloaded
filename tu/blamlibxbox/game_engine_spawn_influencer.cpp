// blamlibxbox/game_engine_spawn_influencer.obj: from the records 0x20a038 0x27ba08 0x27bb78 0x27bc80 0x27bd90 0x27bfa8 0x27c0e0 0x27c5c8 0x27c840 0x27c958 0x27caf8 0x27cc68 0x27cd78 0x27cea8 0x27cf90 0x27d110 0x27d218 0x27d458 0x27d608 0x27d8a8 0x27d9e8 0x27db20 0x27dc58 0x27dd60 0x27ddc0 0x27dec0 0x27e018 0x27e148 0x27e248
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "game/game_time_inline.h"
#include "units/unit_seat.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "math/random_math_range.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "game/game_types.h"
#include "game/player_traits.h"
#include "game/game_globals.h"
#include "game/game_globals_storage.h"
#include "objects/object_iterator.h"
#include <math.h>
#include <string.h>
#include "cseries/cseries.h"
#include "game/game_engine.h"
#include "objects/objects.h"
#include "game/game_engine_spawn_influencer.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_engine_current_entry.h"
#include "items/weapons.h"
#include "math/collisions_simple.h"
#include "game/game_engine_vip.h"
#include "memory/data.h"
#include "memory/datum_storage_access.h"
#include "objects/object_datum.h"
#include "units/unit_types.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "units/unit_definitions.h"
#include "objects/object_multiplayer_access.h"
#include "objects/multiplayer_object_types.h"
#include "game/game_engine_default.h"
#include "game/player_in_game_iterator.h"
#include "scenario/scenario_tag.h"
#include "game/dynamic_spawn_influencer_collection_types.h"
#include "game/dynamic_spawn_influencer_types.h"
#include "items/item_types.h"
#include "items/multiplayer_weapon_tracker.h"
#include "math/real_math_types.h"
#include "game/game_engine_list.h"
#include "scenario/scenario.h"

#include "game/game_engine_scoring_globals.h"
#include "game/multiplayer_constants.h"
#include "animations/animation_definition_storage.h"
#include "game/game_engine_ctf.h"
#include "units/unit_seat_flags.h"
#include "game/game_engine_base_variant.h"
#include "items/weapon_part_index_types.h"

template<typename t_object_type>
class c_multiplayer_object_iterator : public c_object_iterator_base
{
public:
    void begin(unsigned long type_mask, unsigned char header_mask, unsigned long match_flags)
    {
        object_iterator_begin_internal(type_mask, header_mask, match_flags);
    }
    bool next() { return object_iterator_next_with_match_flags_internal(); }
};


static __forceinline void spawn_influencer_copy_vector3d(const real_vector3d *source, real_vector3d *destination) { *destination = *source; }

static __forceinline void *game_engine_spawn_influencer_current_engine_inline()
{
    if (game_engine_globals->game_engine_index >= _game_engine_type_ctf && game_engine_globals->game_engine_index <= _game_engine_type_infection)
        return game_engines[game_engine_globals->game_engine_index];
    return 0;
}

static __forceinline c_game_variant *game_engine_spawn_influencer_multiplayer_get()
{
    game_options *options = &game_globals->options;
    if (options->game_mode == _game_mode_multiplayer) return &options->multiplayer_variant;
    return 0;
}

// @address 0x21a788 game_engine_get_damage_multiplier
extern "C" float game_engine_get_damage_multiplier(long attacker_player_index, long defender_player_index)
{
    float result = 1.0f;
    if (current_game_engine_entry() && attacker_player_index != defender_player_index)
    {
        c_game_variant *mp = game_engine_spawn_influencer_multiplayer_get();
        if (attacker_player_index != -1)
        {
            player_datum *player = (player_datum *)datum_try_and_get(tls_player_data(), attacker_player_index);
            if (player)
            {
                if ((mp->social_options_flags & FLAG(c_game_engine_social_options::_friendly_fire_enabled_bit)) != 0 ||
                    defender_player_index == -1 ||
                    ::game_engine_team_is_enemy((e_game_team)player->configuration.host.team,
                    (e_game_team)datum_get((player_datum *)tls_player_data()->data, defender_player_index)->configuration.host.team))
                {
                    result = player->player_traits.get_weapons_traits()->get_damage_modifier_percentage();
                }
                else
                {
                    result = 0.0f;
                }
            }
        }
    }
    return result;
}



// 0x27ba08
void game_engine_spawn_influencers_update(void)
{
    const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
    c_multiplayer_object_iterator<object_datum> iterator;
    iterator.begin(_object_mask_scenery, 0, 0);
    while (iterator.next())
    {
        s_data_array *object_data = tls_object_header_data();
        long try_object_index = iterator.get_index();
        void *verified_object = 0;
        if (try_object_index != -1)
        {
            long absolute_index = try_object_index & 0xffff;
            if (absolute_index < object_data->count)
            {
                s_object_header *header = (s_object_header *)((char *)object_data->data + object_data->size * absolute_index);
                long identifier = header->identifier;
                if (identifier != 0 && identifier == (try_object_index >> 16) && ((1 << header->object_type) & ~0UL) != 0)
                    verified_object = header->datum;
            }
        }
        unit_datum *object = (unit_datum *)verified_object;
        s_multiplayer_object_properties *multiplayer = 0;
        if (object && object->object.multiplayer_data_offset != -1)
            multiplayer = (s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset);
        if (multiplayer)
        {
            multiplayer->respawn_weight_randomness = _real_random_range(
                TLS_RANDOM_SEED, 0.0f, constants ? constants->spawn_random_max : 10.0f);
        }
    }
}

static __forceinline bool game_engine_spawn_influencer_game_options_valid()
{
    return game_globals && (game_globals->initializing || game_globals->map_active);
}

// @address 0x28cfa0 ?game_engine_spawn_influencers_build_collection_for_player@@YAXJPAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influencers_build_collection_for_player(long player_index, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    player_datum *player = (player_datum *)(tls_player_data()->data + (player_index & 0xffff) * sizeof(player_datum));
    spawn_influencer_collection->absolute_player_index = (short)player_index;
    spawn_influencer_collection->count = 0;
    game_engine_spawn_influencers_add_user_placed_influence(player_index, spawn_influencer_collection);
    if (game_engine_spawn_influencer_current_engine_inline())
        game_engine_spawn_influence_add_netgame_goal_object_influence(player_index, spawn_influencer_collection);
    game_engine_spawn_influencers_add_enemy_forbid_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_enemy_bias_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_ally_bias(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_dead_teammate_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_weapon_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_vehicle_influence(player, spawn_influencer_collection);
    game_engine_spawn_influence_add_projectile_influence(player, spawn_influencer_collection);
    game_engine_spawn_influence_add_equipment_influence(player, spawn_influencer_collection);
}


static __forceinline void game_engine_spawn_influencer_distance_weight(const s_dynamic_spawn_influencer *influencer, float distance, float *weight)
{
    if (distance > influencer->full_weight_radius)
    {
        float range = influencer->falloff_radius - influencer->full_weight_radius;
        if (range > 0.0001f)
            *weight = (influencer->falloff_radius - distance) / range;
        else
            *weight = 1.0f;
    }
    else
        *weight = 1.0f;
}

// @address 0x28d1b8 game_engine_spawn_influencer_test_point
// match: 0x28d1b8: pointer __restrict qualifier prevents alias reload
extern "C" bool game_engine_spawn_influencer_test_point(const real_point3d *point, const s_dynamic_spawn_influencer *influencer, float *__restrict out_percentage_of_nominal_weight)
{
    bool result;
    *out_percentage_of_nominal_weight = 0.0f;
    switch (influencer->shape)
    {
    case _spawn_influencer_shape_cylinder:
        {
            float distance;
            result = ::collision_point_in_cylinder(point, &influencer->transform,
                influencer->full_weight_radius > influencer->falloff_radius ? influencer->full_weight_radius : influencer->falloff_radius,
                influencer->height, (float *)(&distance));
            if (result)
                game_engine_spawn_influencer_distance_weight(influencer, distance, out_percentage_of_nominal_weight);
        }
        break;
    case _spawn_influencer_shape_pill:
        result = ::collision_point_in_pill(point, &influencer->transform,
            influencer->full_weight_radius, influencer->falloff_radius, (float *)(0));
        if (result)
            *out_percentage_of_nominal_weight = 1.0f;
        break;
    case _spawn_influencer_shape_cone:
        {
            real_vector3d axis;
            float distance;
            matrix4x3_transform_vector(&influencer->transform, &k_real_math_identity_matrix_storage.forward, &axis);
            fast_normalize3d(&axis);
            result = ::collision_point_in_cone(point, &influencer->transform,
                &axis,
                influencer->full_weight_radius > influencer->falloff_radius ? influencer->full_weight_radius : influencer->falloff_radius,
                influencer->height, (float *)(&distance), (float *)(0));
            if (result)
                game_engine_spawn_influencer_distance_weight(influencer, distance, out_percentage_of_nominal_weight);
        }
        break;
    case _spawn_influencer_shape_box:
        result = ::collision_point_in_box(point, &influencer->transform,
            influencer->full_weight_radius, influencer->falloff_radius, influencer->height);
        if (result)
            *out_percentage_of_nominal_weight = 1.0f;
        break;
    case _spawn_influencer_shape_sphere:
        result = ::collision_point_in_sphere(
            point, &influencer->transform.position, influencer->full_weight_radius);
        if (result)
            *out_percentage_of_nominal_weight = 1.0f;
        break;
    default:
        // match: 0x28d1b8: unreachable hint omits dead branch check
        __assume(0);
    }
    *out_percentage_of_nominal_weight = (*out_percentage_of_nominal_weight > 0.0f ? *out_percentage_of_nominal_weight : 0.0f) < 1.0f ? (*out_percentage_of_nominal_weight > 0.0f ? *out_percentage_of_nominal_weight : 0.0f) : 1.0f;
    return result;
}

const float k_real_max = 3.4028234663852886e+38f;
const float k_real_min = -3.4028234663852886e+38f;
// @address 0x28d3d0 game_engine_calculate_cumulative_spawn_location_weight
extern "C" float game_engine_calculate_cumulative_spawn_location_weight(const real_point3d *spawn_point, bool spawn_is_initial_player_spawn, bool spawn_point_is_initial_spawn_point_type, float natural_spawn_point_weight,
    float randomness, const s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    float total = natural_spawn_point_weight + randomness;
    for (long i = 0; i < spawn_influencer_collection->count; i++)
    {
        const s_dynamic_spawn_influencer *influencer = &spawn_influencer_collection->influencers[i];
        float factor;
        if (game_engine_spawn_influencer_test_point(spawn_point, influencer, &factor))
        {
            total += influencer->raw_weight * factor;
            if (!spawn_is_initial_player_spawn || !spawn_point_is_initial_spawn_point_type)
            {
                float minimum;
                long type = influencer->type;
                if (type == _spawn_influencer_type_respawn_zone || (type > _spawn_influencer_type_ctf_flag_away && type <= _spawn_influencer_type_territory_enemy))
                {
                    minimum = influencer->raw_weight;
                    if (minimum > 0.0f)
                        minimum = -minimum;
                }
                else
                {
                    minimum = k_real_min;
                }
                float maximum = influencer->raw_weight;
                if (!(type == _spawn_influencer_type_respawn_zone || (type > _spawn_influencer_type_ctf_flag_away && type <= _spawn_influencer_type_territory_enemy)))
                    maximum = k_real_max;
                total = PIN(total, minimum, maximum);
            }
        }
    }
    return total;
}

// 0x27bc80
void game_engine_spawn_influencer_record_player_death(long player_index)
{
    if (game_engine_spawn_influencer_game_options_valid() && game_globals->options.game_mode == _game_mode_multiplayer)
    {
        short absolute_player_index = (short)player_index;
        if (absolute_player_index >= 0 && absolute_player_index < 16)
        {
            player_datum *player = (player_datum *)datum_try_and_get(tls_player_data(), player_index);
            if (player && player->unit_index != -1)
            {
                real_matrix4x3 matrix;
                ::object_get_world_matrix(player->unit_index, &matrix);
                memmove(&game_engine_globals->dead_player_records[1], &game_engine_globals->dead_player_records[0], 63 * sizeof(s_dead_player_info));
                game_engine_globals->dead_player_records[0].player_index = player_index;
                game_engine_globals->dead_player_records[0].time_of_death = game_time_get();
                game_engine_globals->dead_player_records[0].location = matrix.position;
            }
        }
    }
}

// player influences come from the scenario's tag block when it has any, else from the multiplayer constants
template <s_player_spawn_influence s_multiplayer_constants::*k_constants_member>
static __forceinline bool game_engine_spawn_influencer_build_player(long block_index, s_dynamic_spawn_influencer *influencer)
{
    bool result = false;
    const s_player_spawn_influence *influence = 0;
    scenario *map = global_scenario;
    if (map && map->player_influences[block_index].count() > 0)
        influence = map->player_influences[block_index].begin();
    else
    {
        const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
        if (constants)
            influence = &(constants->*k_constants_member);
    }
    real_matrix4x3 matrix;
    if (influence)
        result = ::game_engine_build_player_spawn_influencer(influence,
            &matrix, influencer);
    return result;
}

#define SPAWN_INFLUENCER_PICK(scenario_block, constants_influence) \
    { \
        scenario *map = global_scenario; \
        if (map && (scenario_block).count() > 0) \
            influence = (scenario_block).begin(); \
        else \
        { \
            const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get(); \
            if (constants) \
                influence = &constants->constants_influence; \
        } \
    }

template <long k_block_index, s_player_spawn_influence s_multiplayer_constants::*k_constants_member>
static __forceinline const s_player_spawn_influence *game_engine_spawn_influencer_get_player_influence()
{
    const s_player_spawn_influence *influence = 0;
    scenario *map = global_scenario;
    if (map && map->player_influences[k_block_index].count() > 0)
        influence = map->player_influences[k_block_index].begin();
    else
    {
        const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
        if (constants)
            influence = &(constants->*k_constants_member);
    }
    return influence;
}

static __forceinline const s_player_spawn_influence *game_engine_spawn_influencer_get_dead_teammate_influence(float *duration)
{
    const s_player_spawn_influence *influence = 0;
    scenario *map = global_scenario;
    const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
    if (map && map->player_influences[4].count() > 0)
        influence = map->player_influences[4].begin();
    else if (constants)
        influence = &constants->dead_teammate_influence;
    *duration = constants ? constants->dead_teammate_influence_duration : 15.0f;
    return influence;
}

struct s_netgame_goal_spawn_influence;

// @address 0x28d508 ?game_engine_spawn_influencer_build@@YA_NW4e_dynamic_spawn_influencer_type@@JPAUs_dynamic_spawn_influencer@@PAM@Z
bool game_engine_spawn_influencer_build(e_dynamic_spawn_influencer_type type, long object_index, s_dynamic_spawn_influencer *out_influencer, float *out_duration_seconds)
{
    bool result = false;
    memset(out_influencer, 0, sizeof(*out_influencer));
    out_influencer->type = (unsigned char)type;
    out_influencer->team_designator = _multiplayer_team_designator_neutral;
    if (object_index != NONE)
        object_get_world_matrix(object_index, &out_influencer->transform);
    else
        memcpy(&out_influencer->transform, &k_real_math_identity_matrix_storage, sizeof(real_matrix4x3));

    real_matrix4x3 matrix;
    switch (type)
    {
    case _spawn_influencer_type_enemy_forbid:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_player_influence<0, &s_multiplayer_constants::ally_bias_influence>();
            if (influence)
                result = game_engine_build_player_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_enemy_bias:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_player_influence<1, &s_multiplayer_constants::enemy_bias_influence>();
            if (influence)
                result = game_engine_build_player_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_ally_bias:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_player_influence<2, &s_multiplayer_constants::vehicle_spawn_influencers>();
            if (influence)
                result = game_engine_build_player_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_selected_ally_bias:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_player_influence<3, &s_multiplayer_constants::projectile_spawn_influencers>();
            if (influence)
                result = game_engine_build_player_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_dead_teammate:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_dead_teammate_influence(out_duration_seconds);
            if (influence)
                result = game_engine_build_player_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_respawn_zone:
        result = game_engine_build_respawn_zone_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_weapon:
        result = game_engine_build_weapon_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_vehicle:
        result = game_engine_build_vehicle_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_projectile:
        result = game_engine_build_projectile_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_equipment:
        result = game_engine_build_equipment_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_koth_hill:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[0], netgame_goal_influences[0]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_oddball:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[1], netgame_goal_influences[1]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_ctf_flag_away:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[2], netgame_goal_influences[2]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_territory_ally:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[3], netgame_goal_influences[3]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_territory_enemy:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[4], netgame_goal_influences[4]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_infection_safe_zone_human:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[5], netgame_goal_influences[5]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_infection_safe_zone_zombie:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[6], netgame_goal_influences[6]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    case _spawn_influencer_type_vip:
        {
            const s_netgame_goal_spawn_influence *influence = 0;
            SPAWN_INFLUENCER_PICK(map->netgame_goal_influences[7], netgame_goal_influences[7]);
            if (influence)
                result = game_engine_build_netgame_goal_spawn_influencer(influence, &matrix, out_influencer);
            break;
        }
    default:
        // match: 0x28d508: unreachable hint omits dead branch check
        __assume(0);
    }
    return result;
}
#undef SPAWN_INFLUENCER_PICK

static __forceinline bool game_engine_spawn_influencer_designator_flag_is_at_home(e_multiplayer_team_designator designator)
{
    bool result = false;
    long identifier = game_engine_globals->team_designator_to_team_index[designator];
    s_game_engine_globals *globals = game_engine_globals;
    if ((unsigned long)designator <= _multiplayer_team_designator_neutral && game_engine_multiplayer_weapon_get((short)identifier))
        result = (globals->ctf.flag_weapon_flags[identifier] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) == 0;
    return result;
}
static __forceinline bool game_engine_spawn_influencer_flag_is_at_home(e_game_team team)
{
    bool result = false;
    if (current_game_engine_entry())
    {
        e_multiplayer_team_designator designator = game_engine_team_index_to_team_designator(team);
        result = game_engine_spawn_influencer_designator_flag_is_at_home(designator);
    }
    return result;
}
static __forceinline bool game_engine_spawn_influencer_flag_is_away(e_game_team team)
{
    bool result = false;
    if (current_game_engine_entry())
    {
        long weapon_index;
        result = c_ctf_engine::team_flag_is_away(game_engine_team_index_to_team_designator(team), &weapon_index);
    }
    return result;
}

// 0x27c840: game_engine_build_player_spawn_influencer and game_engine_build_netgame_goal_spawn_influencer
// have identical bodies; the linker folded them (ICF), so they share one address here
// @address 0x28dc68 ?game_engine_build_player_spawn_influencer@@YA_NPBUs_player_spawn_influence@@PBUreal_matrix4x3@@PAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_player_spawn_influencer(
    struct s_player_spawn_influence const *source_influencer, struct real_matrix4x3 const *matrix, struct s_dynamic_spawn_influencer *out_influencer)
{
    float height = fabs(source_influencer->lower_height) + source_influencer->upper_height;
    float offset = source_influencer->upper_height - height * 0.5f;
    bool result = true;
    if (fabs(offset) > 0.0001f)
    {
        real_point3d point;
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = offset;
        matrix4x3_transform_point(&out_influencer->transform, &point, &out_influencer->transform.position);
    }
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.forward, &out_influencer->transform.forward);
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.left, &out_influencer->transform.left);
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.up, &out_influencer->transform.up);
    out_influencer->shape = _spawn_influencer_shape_cylinder;
    out_influencer->full_weight_radius = source_influencer->full_weight_radius;
    out_influencer->falloff_radius = source_influencer->falloff_radius;
    out_influencer->height = height;
    out_influencer->raw_weight = source_influencer->weight;
    return result;
}

// @address 0x28dc68 ?game_engine_build_netgame_goal_spawn_influencer@@YA_NPBUs_netgame_goal_spawn_influence@@PBUreal_matrix4x3@@PAUs_dynamic_spawn_influencer@@@Z
// PC build only: on Xbox the image holds one body for both names, the player twin above.
#if !defined(_XBOX) || defined(__clang__)
bool game_engine_build_netgame_goal_spawn_influencer(
    struct s_netgame_goal_spawn_influence const *influence, struct real_matrix4x3 const *matrix, struct s_dynamic_spawn_influencer *out)
{
    float height = fabs(influence->lower_height) + influence->upper_height;
    float offset = influence->upper_height - height * 0.5f;
    bool result = true;
    if (fabs(offset) > 0.0001f)
    {
        real_point3d point;
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = offset;
        matrix4x3_transform_point(&out->transform, &point, &out->transform.position);
    }
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.forward, &out->transform.forward);
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.left, &out->transform.left);
    spawn_influencer_copy_vector3d(&k_real_math_identity_matrix_storage.up, &out->transform.up);
    out->shape = _spawn_influencer_shape_cylinder;
    out->full_weight_radius = influence->full_weight_radius;
    out->falloff_radius = influence->falloff_radius;
    out->height = height;
    out->raw_weight = influence->weight;
    return result;
}
#endif

static __forceinline long game_engine_spawn_influencer_object_owner_unit_index(long object_index)
{
    long unit_index = object_index;
    if (object_header_get(object_index)->object_type != _object_type_weapon)
    {
        while (unit_index != -1)
        {
            if (object_header_get(unit_index)->object_type == _object_type_biped)
                break;
            unit_index = ((unit_datum *)object_header_get(unit_index)->datum)->object.parent_object_index;
        }
    }
    else
    {
        item_datum *weapon = (item_datum *)object_header_get(object_index)->datum;
        unit_index = weapon->inventory_state ? weapon->inventory_unit_index : -1;
    }
    return unit_index;
}

static __forceinline long game_engine_spawn_influencer_weapon_owner(long weapon_index)
{
    long owner = weapon_index;
    if (object_header_get(weapon_index)->object_type != _object_type_weapon)
    {
        while (owner != -1)
        {
            s_object_header *header = object_header_get(owner);
            if (header->object_type == _object_type_biped)
                break;
            owner = ((unit_datum *)header->datum)->object.parent_object_index;
        }
    }
    else
    {
        item_datum *weapon = (item_datum *)object_header_get(weapon_index)->datum;
        owner = -1;
        if (weapon->inventory_state)
            owner = weapon->inventory_unit_index;
    }
    return owner;
}
static __forceinline long game_engine_spawn_influencer_current_weapon(long unit_index)
{
    unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
    long weapon_index = -1;
    if (unit->unit.current_weapon_index != -1)
        weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
    return weapon_index;
}
static __forceinline void game_engine_spawn_influencer_rotation_at(
    real_matrix4x3 *matrix, const real_vector3d *forward, const real_vector3d *up, const real_point3d *position)
{
    real_point3d saved_position = *position;
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = saved_position;
}
static __forceinline void game_engine_spawn_influencer_rotation(real_matrix4x3 *matrix, const real_vector3d *forward, const real_vector3d *up)
{
    real_point3d position = matrix->position;
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = position;
}

static __forceinline void game_engine_spawn_influencer_rotation_along_velocity(real_matrix4x3 *matrix, const real_vector3d *velocity)
{
    real_point3d position = matrix->position;
    real_vector3d perpendicular;
    matrix4x3_rotation_from_vectors(matrix, perpendicular3d(velocity, &perpendicular), velocity);
    matrix->position = position;
}
static __forceinline float game_engine_spawn_influencer_magnitude_squared(const real_vector3d *vector)
{
    return vector->i * vector->i + (vector->k * vector->k + vector->j * vector->j);
}
static __forceinline void game_engine_spawn_influencer_offset_position(real_matrix4x3 *matrix, float distance, const real_vector3d *direction)
{
    matrix->position.x = distance * direction->i + matrix->position.x;
    matrix->position.y = distance * direction->j + matrix->position.y;
    matrix->position.z = distance * direction->k + matrix->position.z;
}

// @address 0x28e090 ?game_engine_build_projectile_spawn_influencer@@YA_NJPAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_projectile_spawn_influencer(long object_index, s_dynamic_spawn_influencer *out_influencer)
{
    real_vector3d velocity;
    const s_projectile_spawn_influence *influence = game_engine_projectile_spawn_influence_try_and_get(object_index, &velocity);
    bool result = false;
    if (influence)
    {
        float speed_squared = game_engine_spawn_influencer_magnitude_squared(&velocity);
        if (speed_squared <= 10000.0f)
        {
            float speed = sqrtf(speed_squared);
            float distance = influence->lead_time_seconds * speed < 0.01f ? 0.01f : influence->lead_time_seconds * speed;
            if (speed > 0.01f)
            {
                real_point3d position = out_influencer->transform.position;
                real_vector3d perpendicular;
                const real_vector3d *left = perpendicular3d(&velocity, &perpendicular);
                real_matrix4x3 *transform = &out_influencer->transform;
                matrix4x3_rotation_from_vectors(transform, left, &velocity);
                transform->position = position;
                point_from_line3d(&out_influencer->transform.position, &velocity, distance * 0.5f, &out_influencer->transform.position);
            }
            result = true;
            out_influencer->shape = _spawn_influencer_shape_pill;
            out_influencer->full_weight_radius = influence->collision_cylinder_radius;
            out_influencer->falloff_radius = distance;
            out_influencer->raw_weight = influence->weight;
        }
    }
    return result;
}
// @address 0x28e1a0 ?game_engine_build_equipment_spawn_influencer@@YA_NJPAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_equipment_spawn_influencer(long object_index, struct s_dynamic_spawn_influencer * out_influencer)
{
    const s_equipment_spawn_influence *inf = game_engine_equipment_spawn_influence_try_and_get(object_index);
    bool result = false;
    if (inf)
    {
        s_multiplayer_object_properties *p = object_try_and_get_multiplayer(object_index);
        if (p)
        {
            switch (p->shape)
            {
            case _shape_sphere: out_influencer->shape = _spawn_influencer_shape_sphere; out_influencer->full_weight_radius = p->boundary_width_or_radius; out_influencer->raw_weight = inf->weight; result = true; break;
            case _shape_cylinder:
            out_influencer->shape = _spawn_influencer_shape_cylinder;
            out_influencer->falloff_radius = p->boundary_width_or_radius;
            out_influencer->full_weight_radius = p->boundary_width_or_radius;
            out_influencer->height = p->boundary_positive_height + fabsf(p->boundary_negative_height);
            out_influencer->raw_weight = inf->weight;
            result = true;
            break;
            case _shape_box:
            out_influencer->shape = _spawn_influencer_shape_box;
            out_influencer->full_weight_radius = p->boundary_width_or_radius;
            out_influencer->falloff_radius = p->boundary_box_length;
            out_influencer->height = p->boundary_positive_height + fabsf(p->boundary_negative_height);
            out_influencer->raw_weight = inf->weight;
            result = true;
            break;
            }
        }
    }
    return result;
}

static __forceinline const s_player_spawn_influence *game_engine_spawn_influencer_get_enemy_bias_influence()
{
    const s_player_spawn_influence *result = 0;
    scenario *map = global_scenario;
    if (map && map->player_influences[1].count() > 0)
        result = map->player_influences[1].begin();
    else
    {
        const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
        if (constants)
            result = &constants->enemy_bias_influence;
    }
    return result;
}

static __forceinline bool game_engine_spawn_influencer_build_player_influencer(
    long type, long object_index, s_dynamic_spawn_influencer *influencer, float *duration)
{
    bool result = false;
    memset(influencer, 0, sizeof(*influencer));
    influencer->type = (unsigned char)type;
    influencer->team_designator = _multiplayer_team_designator_neutral;
    if (object_index != -1)
        ::object_get_world_matrix(object_index, &influencer->transform);
    else
        memcpy(&influencer->transform, &k_real_math_identity_matrix_storage, sizeof(real_matrix4x3));
    real_matrix4x3 matrix;
    switch (type)
    {
    case _spawn_influencer_type_enemy_bias:
        {
            const s_player_spawn_influence *influence = game_engine_spawn_influencer_get_enemy_bias_influence();
            if (influence)
                result = ::game_engine_build_player_spawn_influencer(influence,
                    &matrix, influencer);
            break;
        }
    case _spawn_influencer_type_dead_teammate:
        {
            const s_player_spawn_influence *influence = 0;
            scenario *map = global_scenario;
            const s_multiplayer_constants *constants = game_engine_multiplayer_constants_try_and_get();
            if (map && map->player_influences[4].count() > 0)
                influence = map->player_influences[4].begin();
            else if (constants)
                influence = &constants->dead_teammate_influence;
            *duration = constants ? constants->dead_teammate_influence_duration : 15.0f;
            if (influence)
                result = ::game_engine_build_player_spawn_influencer(influence,
                    &matrix, influencer);
            break;
        }
    }
    return result;
}

// @address 0x28e2d0 ?game_engine_spawn_influencers_add_enemy_forbid_influence@@YAXJPBUplayer_datum@@PAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influencers_add_enemy_forbid_influence(long player_index, const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        player_datum *other_player = iterator.get_datum();
        if (other_player->unit_index != -1 && game_engine_players_are_enemies(player_index, iterator.get_index()))
        {
            s_dynamic_spawn_influencer influencer;
            if (game_engine_spawn_influencer_build(_spawn_influencer_type_enemy_forbid, other_player->unit_index, &influencer, 0))
            {
                if ((unsigned short)spawn_influencer_collection->count < 222)
                {
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                    break;
            }
        }
    }
}

// @address 0x28e3b8 ?game_engine_spawn_influencers_add_enemy_bias_influence@@YAXJPBUplayer_datum@@PAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influencers_add_enemy_bias_influence(long player_index, const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        player_datum *other_player = iterator.get_datum();
        if (other_player->unit_index != -1 && game_engine_players_are_enemies(player_index, iterator.get_index()))
        {
            s_dynamic_spawn_influencer influencer;
            float duration;
            bool built = game_engine_spawn_influencer_build_player_influencer(_spawn_influencer_type_enemy_bias, iterator.get_datum()->unit_index, &influencer, &duration);
            if (built)
            {
                if ((unsigned short)spawn_influencer_collection->count < 222)
                {
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                    break;
            }
        }
    }
}

// @address 0x28e538 game_engine_spawn_influencers_add_ally_bias
extern "C" void game_engine_spawn_influencers_add_ally_bias(
    long player_index, const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        long other_index = iterator.get_index();
        if (other_index != player_index)
        {
            player_datum *other_player = iterator.get_datum();
            if (other_player->unit_index != -1 && !game_engine_players_are_enemies(player_index, other_index))
            {
                s_dynamic_spawn_influencer influencer;
                e_dynamic_spawn_influencer_type type = (e_dynamic_spawn_influencer_type)(2 + (player->dead_camera_target_player_index == other_index));
                long unit_index = other_player->unit_index;
                if (game_engine_spawn_influencer_build(type, unit_index, &influencer, 0))
                {
                    if ((unsigned short)spawn_influencer_collection->count < 222)
                    {
                        memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                        spawn_influencer_collection->count++;
                    }
                    else
                        break;
                }
            }
        }
    }
}

// @address 0x28e640 ?game_engine_spawn_influencers_add_dead_teammate_influence@@YAXJPBUplayer_datum@@PAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influencers_add_dead_teammate_influence(long player_index, const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    s_dynamic_spawn_influencer influencer;
    float duration;
    if (game_engine_spawn_influencer_build_player_influencer(_spawn_influencer_type_dead_teammate, -1, &influencer, &duration))
    {
        float tick_length = game_tick_length();
        float current_time = (float)game_time_get() * tick_length;
        for (int index = 0; index < 64 && game_engine_globals->dead_player_records[index].player_index != -1; index++)
        {
            if ((float)game_engine_globals->dead_player_records[index].time_of_death * game_tick_length() < current_time - duration)
            {
                game_engine_globals->dead_player_records[index].player_index = -1;
                break;
            }
            if (datum_try_and_get(tls_player_data(), game_engine_globals->dead_player_records[index].player_index) &&
                !game_engine_players_are_enemies(player_index, game_engine_globals->dead_player_records[index].player_index))
            {
                if ((unsigned short)spawn_influencer_collection->count < 222)
                {
                    s_dead_player_info *dead_player = &game_engine_globals->dead_player_records[index];
                    influencer.transform.position = dead_player->location;
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                    break;
            }
        }
    }
}

static __forceinline bool game_engine_spawn_influencer_build_projectile(long object_index, s_dynamic_spawn_influencer *influencer)
{
    bool result = false;
    memset(influencer, 0, sizeof(*influencer));
    influencer->type = _spawn_influencer_type_projectile;
    influencer->team_designator = _multiplayer_team_designator_neutral;
    if (object_index != -1)
        ::object_get_world_matrix(object_index, &influencer->transform);
    else
        memcpy(&influencer->transform, &k_real_math_identity_matrix_storage, sizeof(real_matrix4x3));
    result = game_engine_build_projectile_spawn_influencer(object_index, influencer);
    return result;
}

static __forceinline bool game_engine_spawn_influencer_build_object_influencer(long type, long object_index, s_dynamic_spawn_influencer *influencer)
{
    bool result = false;
    memset(influencer, 0, sizeof(s_dynamic_spawn_influencer));
    influencer->type = (unsigned char)type;
    influencer->team_designator = _multiplayer_team_designator_neutral;
    if (object_index != -1)
        ::object_get_world_matrix(object_index, &influencer->transform);
    else
        memcpy(&influencer->transform, &k_real_math_identity_matrix_storage, sizeof(real_matrix4x3));
    switch (type)
    {
    case _spawn_influencer_type_weapon:
        result = game_engine_build_weapon_spawn_influencer(object_index, influencer);
        break;
    case _spawn_influencer_type_vehicle:
        result = game_engine_build_vehicle_spawn_influencer(object_index, influencer);
        break;
    case _spawn_influencer_type_equipment:
        result = ::game_engine_build_equipment_spawn_influencer(object_index, influencer);
        break;
    }
    return result;
}

static __forceinline bool game_engine_spawn_influencer_seat_flag_test(unsigned long flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}

// @address 0x28ea30 game_engine_spawn_influencers_add_weapon_influence
extern "C" void game_engine_spawn_influencers_add_weapon_influence(
    long player_index, const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        bool found = false;
        s_dynamic_spawn_influencer influencer;
        if (game_engine_players_are_enemies(player_index, iterator.get_index()) && iterator.get_datum()->unit_index != -1)
        {
            bool check_inventory = true;
            unit_datum *unit =
                (unit_datum *)object_header_get(iterator.get_datum()->unit_index)->datum;
            if (unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1)
            {
                unit_datum *parent =
                    (unit_datum *)object_header_get(unit->object.parent_object_index)->datum;
                const unit_definition *parent_definition = TAG_GET('unit', const unit_definition, parent->object.definition_index);
                const unit_seat *seat = &parent_definition->seats[unit->unit.parent_seat_index];
                if (game_engine_spawn_influencer_seat_flag_test(seat->flags, _unit_seat_is_gunner_bit))
                {
                    check_inventory = false;
                    long weapon_index = game_engine_spawn_influencer_current_weapon(
                        ((unit_datum *)object_header_get(iterator.get_datum()->unit_index)->datum)
                            ->object.parent_object_index);
                    if (weapon_index != -1)
                        found = game_engine_spawn_influencer_build_object_influencer(_spawn_influencer_type_weapon, weapon_index, &influencer);
                }
                else if (!game_engine_spawn_influencer_seat_flag_test(seat->flags, _unit_seat_allows_weapons_bit))
                {
                    check_inventory = false;
                }
            }
            if (check_inventory)
            {
                float best_weight = 0.0f;
                for (long index = 0; index < 4; index++)
                {
                    long weapon_index = unit->unit.weapon_object_indices[index];
                    if (weapon_index != -1)
                    {
                        s_dynamic_spawn_influencer candidate;
                        if (game_engine_spawn_influencer_build_object_influencer(_spawn_influencer_type_weapon, weapon_index, &candidate) && candidate.falloff_radius > best_weight)
                        {
                            memcpy(&influencer, &candidate, sizeof(candidate));
                            best_weight = candidate.falloff_radius;
                            found = true;
                        }
                    }
                }
            }
        }
        if (found)
        {
            if ((unsigned short)spawn_influencer_collection->count < 222)
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
            }
            else
                break;
        }
    }
}

// @address 0x28ecd0 game_engine_spawn_influencers_add_vehicle_influence
extern "C" void game_engine_spawn_influencers_add_vehicle_influence(const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    long count = 0;
    c_object_iterator<object_datum> iterator;
    iterator.begin(_object_mask_vehicle, 0);
    while (iterator.next() && count < 16)
    {
        s_dynamic_spawn_influencer influencer;
        if (game_engine_spawn_influencer_build_object_influencer(_spawn_influencer_type_vehicle, iterator.get_index(), &influencer))
        {
            if ((unsigned short)spawn_influencer_collection->count < 222)
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
                count++;
            }
            else
                break;
        }
    }
    // Keep the volatile count read.
    (void)(spawn_influencer_collection->count == 222 || count == 16);
}

// @address 0x28ee10 game_engine_spawn_influence_add_projectile_influence
extern "C" void game_engine_spawn_influence_add_projectile_influence(const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    long count = 0;
    c_object_iterator<object_datum> iterator;
    iterator.begin(_object_mask_projectile, 0);
    while (iterator.next() && count < 32)
    {
        s_dynamic_spawn_influencer influencer;
        if (game_engine_spawn_influencer_build_projectile(iterator.get_index(), &influencer))
        {
            if ((unsigned short)spawn_influencer_collection->count < 222)
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
                count++;
            }
            else
                break;
        }
    }
    // Keep the volatile count read.
    (void)(spawn_influencer_collection->count == 222 || count == 32);
}

// 0x27db20
void game_engine_spawn_influence_add_equipment_influence(const player_datum *player, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    long equipment_count = 0;
    c_object_iterator<equipment_datum> iterator;
    iterator.begin(_object_mask_equipment, 0);
    while (iterator.next() && equipment_count < 16)
    {
        s_dynamic_spawn_influencer influencer;
        if (game_engine_spawn_influencer_build_object_influencer(_spawn_influencer_type_equipment, iterator.get_index(), &influencer))
        {
            if (spawn_influencer_collection->count < sizeof(spawn_influencer_collection->influencers) / sizeof(spawn_influencer_collection->influencers[0]))
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(s_dynamic_spawn_influencer));
                spawn_influencer_collection->count++;
                equipment_count++;
            }
            else
            {
                break;
            }
        }
    }
    // Keep the volatile count read.
    (void)(spawn_influencer_collection->count == sizeof(spawn_influencer_collection->influencers) / sizeof(spawn_influencer_collection->influencers[0]) || equipment_count == 16);
}

// @address 0x28f080 ?game_engine_spawn_influence_add_netgame_goal_object_influence@@YAXJPAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influence_add_netgame_goal_object_influence(long player_index, s_dynamic_spawn_influencer_collection *collection)
{
    s_netgame_goal_influencer goal_influencers[16];
    long goal_influencer_count = 16;
    ((c_game_engine *)game_engine_spawn_influencer_current_engine_inline())
        ->assemble_spawn_influencers_for_player(player_index, goal_influencers, &goal_influencer_count);
    for (long goal_index = 0; goal_index < goal_influencer_count; goal_index++)
    {
        s_dynamic_spawn_influencer influencer;
        if (game_engine_spawn_influencer_build((e_dynamic_spawn_influencer_type)goal_influencers[goal_index].type,
                goal_influencers[goal_index].object_index, &influencer, 0))
        {
            if ((unsigned short)collection->count < 222)
            {
                memcpy(&collection->influencers[collection->count], &influencer, sizeof(influencer));
                collection->count++;
            }
            else
                break;
        }
    }
}

const s_multiplayer_constants *game_engine_multiplayer_constants_try_and_get(void)
{
    if (global_game_globals && global_game_globals->multiplayer_globals_index != -1)
    {
        const s_multiplayer_globals_definition *multiplayer_globals =
            TAG_GET('mulg', const s_multiplayer_globals_definition, global_game_globals->multiplayer_globals_index);
        if (multiplayer_globals && multiplayer_globals->runtime.count > 0 && multiplayer_globals->runtime.address)
        {
            return (const s_multiplayer_constants *)((const s_multiplayer_runtime_globals_definition *)multiplayer_globals->runtime.address)
                ->multiplayer_constants.address;
        }
    }
    return 0;
}

// Local copy of the multiplayer-constants lookup used by the spawn-influence helpers below
static __forceinline const s_multiplayer_constants *game_engine_spawn_influencer_multiplayer_constants_try_and_get(void)
{
    if (global_game_globals && global_game_globals->multiplayer_globals_index != -1)
    {
        const s_multiplayer_globals_definition *multiplayer_globals =
            TAG_GET('mulg', const s_multiplayer_globals_definition, global_game_globals->multiplayer_globals_index);
        if (multiplayer_globals && multiplayer_globals->runtime.count > 0 && multiplayer_globals->runtime.address)
        {
            return (const s_multiplayer_constants *)((const s_multiplayer_runtime_globals_definition *)multiplayer_globals->runtime.address)
                ->multiplayer_constants.address;
        }
    }
    return 0;
}

const s_weapon_spawn_influence *game_engine_weapon_spawn_influence_try_and_get(long object_index)
{
    const unit_datum *object = (unit_datum *)object_header_get(object_index)->datum;
    const s_weapon_spawn_influence *result = 0;
    if (global_scenario)
    {
        for (long index = 0; index < global_scenario->weapon_spawn_influencers.count(); index++)
        {
            const s_weapon_spawn_influence *influence = &global_scenario->weapon_spawn_influencers[index];
            if (influence->weapon_tag.index == object->object.definition_index)
            {
                result = influence;
                break;
            }
        }
    }
    if (!result)
    {
        const s_multiplayer_constants *constants = game_engine_spawn_influencer_multiplayer_constants_try_and_get();
        if (constants)
        {
            for (long index = 0; index < constants->weapon_selections.count(); index++)
            {
                const s_weapon_spawn_influence *influence = &constants->weapon_selections[index];
                if (influence->weapon_tag.index == object->object.definition_index)
                {
                    result = influence;
                    break;
                }
            }
        }
    }
    return result;
}

static __forceinline bool game_engine_spawn_influencer_user_object_has_multiplayer_properties(long index)
{
    return ((unit_datum *)object_get_and_verify_type(index, NONE))->object.multiplayer_data_offset != -1;
}

static __forceinline bool game_engine_spawn_influencer_user_can_be_used(long designator, long team)
{
    return designator == _multiplayer_team_designator_neutral || team == _multiplayer_team_designator_neutral || designator == team;
}

static __forceinline bool game_engine_spawn_influencer_user_build_respawn_zone(long object_index, s_dynamic_spawn_influencer *entry)
{
    bool result = false;
    memset(entry, 0, sizeof(*entry));
    entry->type = _spawn_influencer_type_respawn_zone;
    entry->team_designator = _multiplayer_team_designator_neutral;
    if (object_index != -1)
        ::object_get_world_matrix(object_index, &entry->transform);
    else
        entry->transform = k_real_math_identity_matrix_storage;
    result = game_engine_build_respawn_zone_influencer(object_index, entry);
    return result;
}

// @address 0x28e880 ?game_engine_spawn_influencers_add_user_placed_influence@@YAXJPAUs_dynamic_spawn_influencer_collection@@@Z
void game_engine_spawn_influencers_add_user_placed_influence(long player_index, s_dynamic_spawn_influencer_collection *spawn_influencer_collection)
{
    long count = 0;
    c_multiplayer_object_iterator<unit_datum> objects;
    objects.begin(_object_mask_scenery, 0, FLAG(_multiplayer_object_player_respawn_zone_bit));
    while (objects.next() && count < 16)
    {
        if (game_engine_spawn_influencer_user_object_has_multiplayer_properties(objects.get_index()))
        {
            s_dynamic_spawn_influencer entry;
            bool valid = game_engine_spawn_influencer_user_build_respawn_zone(objects.get_index(), &entry);
            if (valid &&
                game_engine_spawn_influencer_user_can_be_used((unsigned short)entry.team_designator,
                    current_game_engine()->get_player_team_designator(player_index)))
            {
                if ((unsigned short)spawn_influencer_collection->count < 222)
                {
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &entry, sizeof(entry));
                    spawn_influencer_collection->count++;
                    count++;
                }
                else
                    break;
            }
        }
    }
    // Keep the volatile count read.
    (void)(spawn_influencer_collection->count == 222 || count == 16);
}

// @address 0x28f2e8 ?game_engine_vehicle_spawn_influence_try_and_get@@YAPBUs_vehicle_spawn_influence@@JPATreal_vector3d@@PAM@Z
const s_vehicle_spawn_influence *game_engine_vehicle_spawn_influence_try_and_get(long object_index, real_vector3d *velocity, float *collision_model_radius)
{
    const unit_datum *object = (unit_datum *)object_header_get(object_index)->datum;
    const s_vehicle_spawn_influence *influence = 0;
    const s_vehicle_spawn_influence *result = 0;
    if (global_scenario)
    {
        long index = 0;
        if (index < global_scenario->vehicle_spawn_influencers.count())
        {
            long definition_index = object->object.definition_index;
            influence = global_scenario->vehicle_spawn_influencers.begin();
            for (; index < global_scenario->vehicle_spawn_influencers.count(); ++index, ++influence)
            {
            if (influence->vehicle_tag.index == definition_index)
            {
                result = influence;
                break;
            }
            }
        }
    }
    if (!result)
    {
        const s_multiplayer_constants *constants = game_engine_spawn_influencer_multiplayer_constants_try_and_get();
        if (constants)
        {
            long index = 0;
            if (index < constants->vehicle_selections.count())
            {
                long definition_index = object->object.definition_index;
                influence = constants->vehicle_selections.begin();
                for (; index < constants->vehicle_selections.count(); ++index, ++influence)
                {
                if (influence->vehicle_tag.index == definition_index)
                {
                    result = influence;
                    break;
                }
                }
            }
        }
    }
    if (result)
    {
        object_get_velocities(object_index, velocity, 0);
        float influence_radius = influence->pill_radius;
        if (!(influence_radius > 0.0001f))
        {
            *collision_model_radius = influence_radius
                = ((unit_datum *)object_header_get(object_index)->datum)->object.bounding_sphere_radius;
        } else *collision_model_radius = influence_radius;
    }
    return result;
}

// @address 0x28f440 ?game_engine_projectile_spawn_influence_try_and_get@@YAPBUs_projectile_spawn_influence@@JPATreal_vector3d@@@Z
const s_projectile_spawn_influence *game_engine_projectile_spawn_influence_try_and_get(long object_index, real_vector3d *velocity)
{
    scenario *map = global_scenario;
    const unit_datum *object = (unit_datum *)object_header_get(object_index)->datum;
    const s_projectile_spawn_influence *result = 0;
    if (map)
    {
        for (long index = 0; index < map->projectile_spawn_influencers.count(); index++)
        {
            const s_projectile_spawn_influence *influence = &map->projectile_spawn_influencers[index];
            if (influence->projectile_tag.index == object->object.definition_index)
            {
                result = influence;
                break;
            }
        }
    }
    if (!result)
    {
        const s_multiplayer_constants *constants = game_engine_spawn_influencer_multiplayer_constants_try_and_get();
        if (constants)
        {
            for (long index = 0; index < constants->projectile_selections.count(); index++)
            {
                const s_projectile_spawn_influence *selection = &constants->projectile_selections[index];
                if (selection->projectile_tag.index == object->object.definition_index)
                {
                    result = selection;
                    break;
                }
            }
        }
    }
    if (result)
        object_get_velocities(object_index, velocity, 0);
    return result;
}

const s_equipment_spawn_influence *game_engine_equipment_spawn_influence_try_and_get(long object_index)
{
    const unit_datum *object = (unit_datum *)object_header_get(object_index)->datum;
    const s_equipment_spawn_influence *result = 0;
    if (global_scenario)
    {
        for (long index = 0; index < global_scenario->equipment_spawn_influencers.count(); index++)
        {
            const s_equipment_spawn_influence *influence = &global_scenario->equipment_spawn_influencers[index];
            if (influence->equipment_tag.index == object->object.definition_index)
            {
                result = influence;
                break;
            }
        }
    }
    if (!result)
    {
        const s_multiplayer_constants *constants = game_engine_spawn_influencer_multiplayer_constants_try_and_get();
        if (constants)
        {
            for (long index = 0; index < constants->equipment_spawn_influencers.count(); index++)
            {
                const s_equipment_spawn_influence *influence = &constants->equipment_spawn_influencers[index];
                if (influence->equipment_tag.index == object->object.definition_index)
                {
                    result = influence;
                    break;
                }
            }
        }
    }
    return result;
}

// @address 0x28f670 game_engine_players_are_enemies
extern "C" bool game_engine_players_are_enemies(long player_index, long other_player_index)
{
    if (player_index != other_player_index)
    {
        if (game_engine_has_teams())
        {
            player_datum *player = (player_datum *)(tls_player_data()->data + (player_index & 0xffff) * sizeof(player_datum));
            player_datum *other_player = (player_datum *)(tls_player_data()->data + (other_player_index & 0xffff) * sizeof(player_datum));
            return ::game_engine_team_is_enemy((e_game_team)player->configuration.host.team, (e_game_team)other_player->configuration.host.team);
        }
        const c_game_engine *engine = current_game_engine();
        long designator = engine->get_player_team_designator(player_index);
        long other_designator = engine->get_player_team_designator(other_player_index);
        if (designator != _multiplayer_team_designator_neutral && other_designator != _multiplayer_team_designator_neutral)
            return designator != other_designator;
        return true;
    }
    return false;
}

static __forceinline long game_engine_spawn_influencer_unit_get_weapon(const unit_datum *unit, signed char inventory_index)
{
    long weapon_index = -1;
    if (inventory_index != -1)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}

// @address 0x28dd80 ?game_engine_build_weapon_spawn_influencer@@YA_NJPAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_weapon_spawn_influencer(long object_index, s_dynamic_spawn_influencer *out_influencer)
{
    const s_weapon_spawn_influence *influence = game_engine_weapon_spawn_influence_try_and_get(object_index);
    bool result = false;
    if (influence)
    {
        long unit_index = object_index;
        if (object_header_get(object_index)->object_type != _object_type_weapon)
        {
            while (unit_index != -1)
            {
                s_object_header *header = object_header_get(unit_index);
                if (header->object_type == _object_type_biped)
                    break;
                unit_index = ((unit_datum *)header->datum)->object.parent_object_index;
            }
        }
        else
        {
            item_datum *weapon = (item_datum *)object_header_get(object_index)->datum;
            long owner_index = -1;
            if (weapon->inventory_state)
                owner_index = weapon->inventory_unit_index;
            unit_index = owner_index;
        }
        if (unit_index != -1)
        {
            unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
            long current_weapon_index = game_engine_spawn_influencer_unit_get_weapon(unit, unit->unit.current_weapon_index);
            if (current_weapon_index == object_index)
            {
                real_vector3d forward = ((unit_datum *)((s_object_header *)tls_object_header_data()->data)
                    [DATUM_INDEX_TO_ABSOLUTE_INDEX(unit_index)].datum)->unit.aiming_vector;
                real_point3d position;
                if (!weapon_get_trigger_position(current_weapon_index, _weapon_barrel_primary, &position))
                    position = out_influencer->transform.position;
                real_vector3d up;
                real_vector3d *up_vector = perpendicular3d(&forward, &up);
                real_matrix4x3 *matrix = &out_influencer->transform;
                matrix4x3_rotation_from_vectors(matrix, &forward, up_vector);
                matrix->position = position;
                out_influencer->shape = _spawn_influencer_shape_cone;
                out_influencer->full_weight_radius = influence->full_weight_range;
                out_influencer->falloff_radius = influence->falloff_range;
                out_influencer->height = influence->falloff_cone_radius;
                out_influencer->raw_weight = influence->weight;
                result = true;
            }
        }
    }
    return result;
}

static __forceinline bool game_engine_vehicle_spawn_object_hidden(long object_index)
{
    return (((unit_datum *)object_header_get(object_index)->datum)->object.physics_flags >> _object_at_rest_bit) & 1;
}

static __forceinline void game_engine_vehicle_rotation_at(real_matrix4x3 *matrix, const real_vector3d *forward, const real_vector3d *up, real_point3d position);
static __forceinline void game_engine_vehicle_rotation_at(
    real_matrix4x3 * matrix, const real_vector3d *forward, const real_vector3d *up, real_point3d position)
{
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = position;
}

static __forceinline real_point3d *game_engine_vehicle_point_from_line(
    const real_point3d *point, const real_vector3d *vector, float distance, real_point3d *result);
static __forceinline real_point3d *game_engine_vehicle_point_from_line(
    const real_point3d *point, const real_vector3d *vector, float distance, real_point3d *result)
{
    result->x = point->x + vector->i * distance;
    result->y = point->y + vector->j * distance;
    result->z = point->z + vector->k * distance;
    return result;
}

// @address 0x28df20 ?game_engine_build_vehicle_spawn_influencer@@YA_NJPAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_vehicle_spawn_influencer(long object_index, s_dynamic_spawn_influencer *out_influencer)
{
    bool result = false;
    if (!game_engine_vehicle_spawn_object_hidden(object_index)) {
        real_vector3d velocity;
        float radius;
        const s_vehicle_spawn_influence *influence = game_engine_vehicle_spawn_influence_try_and_get(object_index, &velocity, &radius);
        if (influence && radius > 0.0f) {
            float minimum_speed = influence->minimum_velocity;
            if (minimum_speed <= 0.05f)
                minimum_speed = 0.05f;
            float speed_squared = game_engine_spawn_influencer_magnitude_squared(&velocity);
            if (speed_squared >= minimum_speed * minimum_speed) {
                float speed = sqrtf(speed_squared);
                float distance = influence->lead_time_seconds * speed;
                if (distance < 0.01f)
                    distance = 0.01f;
                if (speed > 0.01f) {
                    real_vector3d perpendicular;
                    game_engine_vehicle_rotation_at(
                        &out_influencer->transform, perpendicular3d(&velocity, &perpendicular), &velocity, out_influencer->transform.position);
                    game_engine_vehicle_point_from_line(&out_influencer->transform.position, &velocity, distance * 0.5f, &out_influencer->transform.position);
                }
                out_influencer->full_weight_radius = radius;
                out_influencer->falloff_radius = distance;
                out_influencer->shape = _spawn_influencer_shape_pill;
                out_influencer->raw_weight = influence->weight;
                result = true;
            }
        }
    }
    return result;
}
// @address 0x28d9f0 ?game_engine_build_respawn_zone_influencer@@YA_NJPAUs_dynamic_spawn_influencer@@@Z
bool game_engine_build_respawn_zone_influencer(long object_index, s_dynamic_spawn_influencer *out_influencer)
{
    bool result = false;
    s_multiplayer_object_properties *multiplayer = object_try_and_get_multiplayer(object_index);
    if (multiplayer)
    {
        out_influencer->team_designator = multiplayer->team_designator;
        out_influencer->raw_weight = multiplayer->respawn_weight;
        const c_game_engine *engine = (const c_game_engine *)game_engine_spawn_influencer_current_engine_inline();
        if (engine->get_type() == _game_engine_type_ctf)
        {
            e_game_team team = (e_game_team)game_engine_globals->team_designator_to_team_index[multiplayer->team_designator];
            if (game_engine_spawn_influencer_flag_is_at_home(team))
                out_influencer->raw_weight += multiplayer->flag_at_home_respawn_influencer_weight;
            else if (game_engine_spawn_influencer_flag_is_away(team))
                out_influencer->raw_weight += multiplayer->flag_away_respawn_influencer_weight;
        }
        s_multiplayer_object_boundary_geometry_data geometry;
        multiplayer_object_calculate_boundary_geometry(object_index, &geometry, 0);
        switch (multiplayer->shape)
        {
        case _shape_sphere:
            out_influencer->shape = _spawn_influencer_shape_sphere;
            out_influencer->full_weight_radius = geometry.width_or_radius;
            result = true;
            break;
        case _shape_cylinder:
            out_influencer->shape = _spawn_influencer_shape_cylinder;
            memcpy(&out_influencer->transform, &geometry.boundary_transform, sizeof(geometry.boundary_transform));
            out_influencer->full_weight_radius = geometry.width_or_radius;
            out_influencer->falloff_radius = geometry.width_or_radius;
            out_influencer->height = (float)fabs(geometry.negative_height) + geometry.positive_height;
            result = true;
            break;
        case _shape_box:
            out_influencer->shape = _spawn_influencer_shape_box;
            memcpy(&out_influencer->transform, &geometry.boundary_transform, sizeof(geometry.boundary_transform));
            out_influencer->full_weight_radius = geometry.width_or_radius;
            out_influencer->falloff_radius = geometry.box_length;
            out_influencer->height = (float)fabs(geometry.negative_height) + geometry.positive_height;
            result = true;
            break;
        }
    }
    return result;
}
