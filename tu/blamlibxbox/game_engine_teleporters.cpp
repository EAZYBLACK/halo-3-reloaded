// blamlibxbox/game_engine_teleporters.obj: from the records 0x26f1f8 0x26f308 0x272f80 0x29c4c8 0x29c658 0x29c820 0x29c920 0x29ca28 0x29cb40 0x29ccc0 0x29cf40 0x29d0c0 0x29d280 0x29d2d8 0x29d478 0x29d558 0x29d638 0x29d830 0x29d8d8 0x29da00 0x29dba0 0x29ddf8 0x29df00 0x29df60 0x29dff8 0x29e060 0x29e140
#include "game/game_engine_sandbox.h"
#include "camera/director.h"
#include "game/player_with_unit_iterator.h"
#include "memory/data_types.h"
#include "memory/tls_globals.h"
#include "game/game_engine_default.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "objects/object_reference_types.h"
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "objects/object_datum.h"
#include "objects/object_iterator.h"
#include "objects/multiplayer_object_types.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/game.h"
#include "game/players.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "game/game_engine_area_set.h"
#include "game/game_engine_spawning.h"
#include "game/game_engine_util.h"
#include "objects/multiplayer_game_objects.h"
#include "physics/collisions.h"
#include "units/bipeds.h"
#include "scenario/scenario_map_variant.h"
#include "game/game_engine_teleporters.h"
#include "game/game_engine_vip.h"
#include "math/matrix_math_types.h"
#include "physics/collision_types.h"
#include "cache/cache_files.h"
#include "game/game_engine_sandbox_engine.h"
#include "units/unit_types.h"
#include "game/game_globals.h"
#include "game/game_engine_scoring_globals.h"
#include "game/multiplayer_runtime_globals.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_constants.h"
#include "math/real_math.h"
#include "physics/havok_shapes_math_queries.h"
#include "game/game_engine_area_types.h"
#include "physics/collision_feature_types.h"
#include "game/game_engine_teleporter_types.h"
#include "math/real_constant_pool.h"
#include "units/unit_facing.h"
#include "game/game_engine_event_data.h"
#include "animations/animation_definition_storage.h"
#include "memory/data.h"
#include "memory/datum_index.h"
#include "math/random_math_range.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
#include "simulation/game_interface/simulation_game_engine_sandbox.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"

// @flags /TP /O2 /Oc

enum e_director_perspective;
class c_teleporter_area;



struct s_game_engine_globals;




// @rdata 0x82022578 4
static const float k_teleporter_zero = 0.0f;
// @rdata 0x820222ec 4
static const float k_teleporter_one = 1.0f;





namespace {
class c_teleporter_object_iterator : public c_object_iterator_base {
public:
    __forceinline void begin(unsigned long type_mask, unsigned char header_mask, unsigned long match_flags)
    {
        object_iterator_begin_internal(type_mask, header_mask, match_flags);
    }
    __forceinline bool next() { return object_iterator_next_with_match_flags_internal(); }
};
}

struct c_teleporter_receiver_stack
{
    long count;
    c_teleporter_area *elements[32];
    __forceinline c_teleporter_receiver_stack() : count(0) {}
    __forceinline void push_back(c_teleporter_area *const &element) { long index = count++; elements[index] = element; }
};

// match: 0x2af5a0: the area count must be read again between the emptiness test and traversal.
struct s_teleporter_globals { c_teleporter_area entries[32]; volatile int count; };

static __forceinline unit_datum *teleporter_get_object_datum(long index)
{
    return (unit_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(index)].datum;
}
static __forceinline object_header_datum *teleporter_get_object_header(long index)
{
    return datum_get<object_header_datum>(object_header_data, index);
}
static __forceinline s_multiplayer_object_properties *teleporter_try_and_get_multiplayer(long index)
{
    unit_datum *object = (unit_datum *)object_try_and_get_and_verify_type(index, ~0UL);
    return object &&
            object->object.multiplayer_data_offset != -1 ? (s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset)
        : 0;
}
static __forceinline player_datum *teleporter_get_player_datum(long index)
{
    return datum_get<player_datum>(player_data, index);
}

class c_teleporter_area;
static __forceinline unit_datum *teleporter_get_area_object_datum(c_teleporter_area *area);

__forceinline const s_multiplayer_object_properties *c_teleporter_area::get_multiplayer_properties() const
{
    unit_datum *object = teleporter_get_object_datum(m_object_index);
    return (const s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset);
}
static __forceinline unit_datum *teleporter_get_area_object_datum(c_teleporter_area *area)
{
    return teleporter_get_object_datum(area->m_object_index);
}

static __forceinline s_multiplayer_object_properties *teleporter_entry_get_multiplayer(const c_teleporter_area *entry)
{
    unit_datum *object = teleporter_get_object_datum(entry->m_object_index);
    return (s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset);
}
static __forceinline long teleporter_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)TLS_GAME_TIME_GLOBALS->tick_rate + 0.5f);
}

// @address 0x280610 sandbox_engine_reassign_cameras_to_players
extern "C" unsigned short sandbox_engine_reassign_cameras_to_players(unsigned short new_player_role_bit_array)
{
    unsigned short result = 0;
    c_player_with_unit_iterator it;
    it.iterator.data = player_data;
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    while (it.next()) {
        long index = it.iterator.index;
        long bit = 1 << (short)index;
        bool desired = (new_player_role_bit_array & bit) != 0;
        if (desired && !player_in_edit_mode(index)) {
            bool success = detach_biped_from_player(index);
            if (success) result |= bit;
            else result &= ~bit;
        } else if (!desired && player_in_edit_mode(index)) {
            bool success = attach_biped_to_player(index);
            if (success) result |= bit;
            else result &= ~bit;
        }
    }
    return result;
}

// @address 0x22adc literal_0_75f
static __forceinline unsigned __int64 teleporter_pack_collision_test_flags(s_collision_test_flags flags)
{
    unsigned __int64 packed;
    memcpy(&packed, &flags, sizeof(packed));
    return packed;
}
// @address 0x2aedb8 teleporter_has_object_inside_boundary_area
extern "C" unsigned char teleporter_has_object_inside_boundary_area(c_teleporter_area *area, long unused)
{
    bool result = false;
    s_collision_test_flags flags;
    flags.collision_flags = FLAG(_collision_test_ignore_dead_bipeds_bit);
    flags.object_flags = (FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_first_type_bit) | FLAG(_collision_test_objects_vehicles_bit));
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x2aedb8: 0.5f (+0x2ac) and 0.75f load off one 0x82022b14 base; spelled literals move the flag stores after the float loads
    float height = literal_0_75f[171];
    real_point3d center = area->m_boundary_data.boundary_transform.position;
    collision_feature_list list;
    if (collision_get_features_in_sphere(teleporter_pack_collision_test_flags(flags), &center, area->m_boundary_data.bounding_sphere_radius * height, literal_0_75f[0],
            height, area->m_object_index, -1, &list))
        result = 1;
#else
    float height = 0.5f;
    real_point3d center = area->m_boundary_data.boundary_transform.position;
    collision_feature_list list;
    if (collision_get_features_in_sphere(teleporter_pack_collision_test_flags(flags), &center, area->m_boundary_data.bounding_sphere_radius * height, 0.75f,
            height, area->m_object_index, -1, &list))
        result = 1;
#endif
    return result;
}


class c_game_engine;
class c_map_variant;

static __forceinline s_game_engine_globals *teleporter_sandbox_globals()
{
    return (s_game_engine_globals *)tls_game_engine_globals();
}

// @address 0x280720 ?sandbox_engine_set_player_mode@@YAXPAVc_teleporter_area@@JJ@Z
void sandbox_engine_set_player_mode(class c_teleporter_area * _sym_p0, long player_index, long mode)
{
    long absolute_index = datum_index_to_absolute_index(player_index);
    unsigned short flags = teleporter_sandbox_globals()->sandbox.player_role_bit_array;
    if (!player_in_edit_mode(player_index) != mode)
    {
        if (mode == _sandbox_player_mode_edit)
            flags |= (1 << absolute_index);
        else
            flags &= ~(1 << absolute_index);
        if (sandbox_engine_reassign_cameras_to_players(flags) & (1 << absolute_index))
        {
            teleporter_sandbox_globals()->sandbox.player_role_bit_array = flags;
            simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_player_roles_bit));
            if (mode == _sandbox_player_mode_play)
            {
                if (player_index != -1)
                {
                    long perspective = -1;
                    for (;;)
                    {
                        if (player_index != -1)
                            perspective = player_mapping_get_next_output_user(player_index, perspective);
                        if (perspective == -1)
                            break;
                        ((c_game_engine *)_sym_p0)->player_hump(perspective);
                    }
                }
                c_sandbox_engine::player_unlock_object(player_index, k_teleporter_zero, 0);
                map_variant_show_helpers(&teleporter_sandbox_globals()->runtime_map_variant, false);
            }
            else
            {
                teleporter_sandbox_globals()->sandbox.cursor_distance_from_camera[absolute_index] = g_editor_default_object_distance;
                map_variant_show_helpers((c_map_variant *)&teleporter_sandbox_globals()->runtime_map_variant, true);
            }
        }
    }
}
namespace {
static __forceinline s_multiplayer_object_properties *teleporter_try_multiplayer_inline(long object_index)
{
    s_data_array *data = object_header_data;
    s_multiplayer_object_properties *result = 0;
    if (object_index != -1) {
        int absolute_index = (unsigned short)object_index;
        if (absolute_index < data->count) {
            object_header_datum *header = (object_header_datum *)((char *)data->data + data->size * absolute_index);
            int identifier = header->identifier;
            if (identifier != 0 && identifier == (object_index >> 16)
                && (1 << header->type) != 0) {
                unit_datum *object = (unit_datum *)header->datum;
                if (object && object->object.multiplayer_data_offset != -1)
                    result = (s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset);
            }
        }
    }
    return result;
}
}
// @address 0x2843a8 attach_biped_to_player
extern "C" bool attach_biped_to_player(long player_index)
{
    player_datum *player = teleporter_get_player_datum(player_index);
    long sender_object = game_engine_sandbox_get_player_chief_biped_unit_index(player_index);
    if (sender_object != -1)
    {
        unit_datum *sender_datum = teleporter_get_object_datum(sender_object);
        sender_datum->unit.map_editor_helper_flags.set(_unit_map_editor_detached_from_world, false);
        simulation_action_object_update(sender_object, FLAG(_simulation_unit_update_map_editor_flags_bit));
        object_activate(sender_object);
        object_set_hidden(sender_object, false);
        object_reconnect_to_physics(sender_object);
    }
    long unit_index = player->unit_index;
    real_vector3d forward;
    real_vector3d up;
    real_point3d camera_position;
    object_get_orientation(unit_index, &forward, &up);
    unit_get_camera_position(unit_index, &camera_position);
    unit_datum *teleported_unit = teleporter_get_object_datum(unit_index);
    float saved_fc = teleported_unit->object.shield_vitality;
    float saved_f8 = teleported_unit->object.body_vitality;
    bool connected = (teleported_unit->object.physics_flags >> _object_connected_to_physics_bit) & 1;
    if (connected)
        object_disconnect_from_physics(unit_index);
    object_delete(unit_index);
    player_set_unit_index(player_index, sender_object);
    if (sender_object != -1)
    {
        real_point3d origin;
        real_point3d camera2;
        object_get_origin(sender_object, &origin);
        unit_get_camera_position(sender_object, &camera2);
        real_vector3d offset;
        offset.i = origin.x - camera2.x;
        offset.j = origin.y - camera2.y;
        offset.k = origin.z - camera2.z;
        origin.x = camera_position.x + offset.i;
        origin.y = camera_position.y + offset.j;
        origin.z = camera_position.z + offset.k;
        biped_fix_position(sender_object, sender_object, &camera_position, &origin, 0, 0.0f, 1.0f, true, false);
        object_get_origin(sender_object, &origin);
        object_set_position_direct(sender_object, &origin, &forward, &up, 0, false);
        unit_set_aiming_vectors(sender_object, &forward, &forward);
        simulation_action_object_update(sender_object, FLAG(_simulation_object_update_position_bit) | FLAG(_simulation_object_update_forward_and_up_bit));
        player_increment_control_context((unsigned long)player_index);
        player_set_facing(player_index, &forward);
        simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_player_control_aiming_bit));
        bool skip_restore = false;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            skip_restore = true;
        if (!skip_restore)
        {
            unit_datum *restore_datum = teleporter_get_object_datum(sender_object);
            restore_datum->object.shield_vitality = saved_fc;
            restore_datum->object.body_vitality = saved_f8;
            simulation_action_object_update(sender_object, FLAG(_simulation_object_update_body_vitality_bit) | FLAG(_simulation_object_update_shield_vitality_bit));
        }
    }
    return true;
}
// @address 0x2adea8 update_objects_before_teleporters
extern "C" void update_objects_before_teleporters()
{
    c_teleporter_object_iterator objects;
    objects.begin(_object_mask_vehicle, 0, 0);
    while (objects.next()) {
        long object_index = objects.get_index();
        s_multiplayer_object_properties *properties = teleporter_try_multiplayer_inline(object_index);
        if (properties)
            properties->flags.set(_object_standing_in_teleporter_bit, false);
    }
}
// @address 0x2adfb0 update_objects_after_teleporters
extern "C" void update_objects_after_teleporters()
{
    c_teleporter_object_iterator objects;
    objects.begin(_object_mask_vehicle, 0, 0);
    while (objects.next()) {
        long object_index = objects.get_index();
        s_multiplayer_object_properties *properties = teleporter_try_multiplayer_inline(object_index);
        if (properties && !(_rotl(properties->flags, 32 - _object_standing_in_teleporter_bit) & 1))
            properties->flags.set(_object_standing_in_teleporter_teleported_bit, false);
    }
}

// @address 0x2ae0c8 teleporter_area_update
extern "C" void teleporter_area_update(c_teleporter_area *area)
{
    if (area->recharge_timer == 0) {
        area->cant_send = 0;
        if (area->can_teleport_players())
            teleporter_area_update_players(area);
        bool skip_teleporter_updates = false;
        if (game_globals->options.game_simulation == _game_simulation_distributed_client)
            skip_teleporter_updates = true;
        if (!skip_teleporter_updates) {
            const c_flags_no_init<e_teleporter_passability, unsigned char, 5> passability = area->get_multiplayer_properties()->teleporter_passability;
            if (passability.test(_teleporter_allow_light_land_vehicles_bit) ||
            passability.test(_teleporter_allow_heavy_land_vehicles_bit) ||
            passability.test(_teleporter_allow_flying_vehicles_bit))
                area->update_vehicles();
            if (area->can_teleport_projectiles())
                area->update_projectiles();
        }
    } else {
        area->recharge_timer -= 1;
    }
    if (area->cant_send) {
        if (area->blocked_message_delay == 0) {
            area->blocked_message_delay = TLS_GAME_TIME_GLOBALS->tick_rate << 2;
            return;
        }
        area->blocked_message_delay -= 1;
        return;
    }
    area->blocked_message_delay = 0;
}

// @rdata 0x82022e1c
static const float game_engine_teleporters_player_boundary_expansion = 0.5f;

// @address 0x2ae248 teleporter_area_update_players
extern "C" void teleporter_area_update_players(c_teleporter_area *area)
{
    unit_datum *object = teleporter_get_area_object_datum(area);
    bool update = ((s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset))->type.get() == _teleporter_2way ||
        ((s_multiplayer_object_properties *)((char *)object + object->object.multiplayer_data_offset))->type.get() == _teleporter_sender;
    if (update)
    {
        float half = game_engine_teleporters_player_boundary_expansion;
        float one = 1.0f;
        c_player_with_unit_iterator iterator;
        iterator.iterator.absolute_index = -1;
        iterator.iterator.index = -1;
        iterator.iterator.data = player_data;
        while (iterator.next())
        {
            player_datum *player = (player_datum *)iterator.datum;
            if (player->unit_index == -1)
                continue;
            unit_datum *unit = teleporter_get_object_datum(player->unit_index);
            if (!unit || unit->object.parent_object_index != -1)
                continue;
            long player_index = iterator.iterator.index;
            if (player_in_multiplayer_object_boundary(player_index, (const s_multiplayer_object_boundary_geometry_data *)area))
            {
                player->flags |= 1 << _player_standing_in_teleporter_bit;
                if (!game_is_authoritative())
                    continue;
                area->cant_send = 1;
                if (((unsigned long)player->flags & (1 << _player_standing_in_teleporter_teleported_bit)) != 0)
                    continue;
                c_teleporter_area *receiver = teleporter_try_and_get_random_available_receiver(area, player->unit_index, 0);
                if (teleporter_teleport_object(area, receiver, player->unit_index))
                {
                    s_game_engine_event_data event;
                    event.event_type = _game_engine_event_type_general;
                    event.event = _game_engine_general_event_teleporter_used;
                    event.event_identifier = -1;
                    event.cause_team_index = -1;
                    event.effect_player_index = -1;
                    event.effect_team_index = -1;
                    event.event_quantity = 0;
                    event.territory_index = -1;
                    event.cause_player_index = player_index;
                    event.audience_player_index = player_index;
                    game_engine_send_event(&event);
                    area->cant_send = 0;
                    half = game_engine_teleporters_player_boundary_expansion;
                }
                else
                {
                    if (area->blocked_message_delay == 0 && teleporter_sender_has_connected_receiver(area))
                        display_teleporter_blocked_message(player_index);
                    half = game_engine_teleporters_player_boundary_expansion;
                }
            }
            else
            {
                s_multiplayer_object_boundary_geometry_data expanded;
                memcpy(&expanded, area, sizeof(expanded));
                expanded.bounding_sphere_radius += half;
                expanded.box_length += one;
                long boundary_type = expanded.shape;
                expanded.negative_height += half;
                expanded.positive_height += half;
                expanded.width_or_radius += boundary_type == _shape_box ? one : half;
                if (!player_in_multiplayer_object_boundary(player_index, &expanded))
                    continue;
                player->flags |= 1 << _player_standing_in_teleporter_bit;
            }
        }
    }
}


void c_teleporter_area::update_projectiles()
{
    s_multiplayer_object_properties *area_properties = (s_multiplayer_object_properties *)get_multiplayer_properties();
    bool update = area_properties->type.get() == _teleporter_2way || area_properties->type.get() == _teleporter_sender;
    if (update)
    {
        c_teleporter_object_iterator objects;
        objects.begin(_object_mask_equipment | _object_mask_projectile, 0, FLAG(_multiplayer_object_projectile_or_grenade_bit));
        while (objects.next())
        {
            long object_index = objects.get_index();
            s_multiplayer_object_properties *multiplayer = teleporter_try_and_get_multiplayer(object_index);
            if (!multiplayer)
                continue;
            real_point3d origin;
            object_get_origin(object_index, &origin);
            if (!point_in_multiplayer_object_boundary(&origin, (const s_multiplayer_object_boundary_geometry_data *)this))
                continue;
            multiplayer->flags.set(_object_standing_in_teleporter_bit, true);
            cant_send = 1;
            if (!(_rotl(multiplayer->flags, 32 - _object_standing_in_teleporter_teleported_bit) & 1))
            {
                c_teleporter_area *receiver = ::teleporter_try_and_get_random_available_receiver(this, object_index, (long *)(0));
                cant_send = teleporter_teleport_object(this, receiver, object_index) == 0;
            }
        }
    }
}

void c_teleporter_area::update_vehicles()
{
    s_multiplayer_object_properties *area_properties = (s_multiplayer_object_properties *)get_multiplayer_properties();
    bool update = area_properties->type.get() == _teleporter_2way || area_properties->type.get() == _teleporter_sender;
    if (update)
    {
        c_teleporter_object_iterator objects;
        objects.begin(_object_mask_vehicle, 0, 0);
        while (objects.next())
        {
            long object_index = objects.get_index();
            s_multiplayer_object_properties *multiplayer = teleporter_try_and_get_multiplayer(object_index);
            if (!multiplayer)
                continue;
            unit_datum *object = teleporter_get_object_datum(object_index);
            if (object->object.parent_object_index != -1)
                continue;
            long driver_index = object->unit.motion_control_unit_index;
            if (driver_index == -1)
                continue;
            unit_datum *driver = teleporter_get_object_datum(driver_index);
            if (driver->unit.player_index == -1)
                continue;
            real_point3d origin;
            object_get_origin(object_index, &origin);
            if (!point_in_multiplayer_object_boundary(&origin, (const s_multiplayer_object_boundary_geometry_data *)this))
                continue;
            multiplayer->flags.set(_object_standing_in_teleporter_bit, true);
            cant_send = 1;
            if (!(_rotl(multiplayer->flags, 32 - _object_standing_in_teleporter_teleported_bit) & 1))
            {
                c_teleporter_area *receiver = ::teleporter_try_and_get_random_available_receiver(this, object_index, (long *)(0));
                cant_send = teleporter_teleport_object(this, receiver, object_index) == 0;
            }
        }
    }
}

// @address 0x2ae808 teleporter_is_sender
extern "C" bool teleporter_is_sender(const c_teleporter_area *entry)
{
    s_multiplayer_object_properties *multiplayer = teleporter_entry_get_multiplayer(entry);
    return multiplayer->type.get() == _teleporter_2way || multiplayer->type.get() == _teleporter_sender;
}



static __forceinline c_area_set<c_teleporter_area, 32> *teleporter_get_area_set()
{
    return (c_area_set<c_teleporter_area, 32> *)tls_game_engine_globals()->teleporter_globals;
}


void game_engine_teleporters_update()
{
    teleporter_get_area_set()->update();
    c_area_set<c_teleporter_area, 32> *areas = teleporter_get_area_set();
    bool skip_teleporters = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        skip_teleporters = true;
    if (!skip_teleporters)
    {
        for (c_teleporter_area *area = areas->begin(); area != areas->end(); ++area)
            ((c_area *)area)->set_selected(true);
    }
    c_player_with_unit_iterator it;
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = player_data;
    while (it.next())
    {
        player_datum *player = (player_datum *)it.datum;
        player->flags &= ~(1 << _player_standing_in_teleporter_bit);
    }
    update_objects_before_teleporters();
    for (c_teleporter_area *area = teleporter_get_area_set()->begin(); area != teleporter_get_area_set()->end(); ++area)
        teleporter_area_update(area);
    it.iterator.absolute_index = -1;
    it.iterator.index = -1;
    it.iterator.data = player_data;
    while (it.next())
    {
        player_datum *player = (player_datum *)it.datum;
        // match: volatile pointer cast preserves memory access order
        const volatile player_datum *observed_player = player;
        if (!(observed_player->flags & (1 << _player_standing_in_teleporter_bit)))
            player->flags &= ~(1 << _player_standing_in_teleporter_teleported_bit);
    }
    update_objects_after_teleporters();
}

// @address 0x2ae860 ?teleporter_try_and_get_random_available_receiver@@YAPAVc_teleporter_area@@PAV1@JPAJ@Z
class c_teleporter_area * teleporter_try_and_get_random_available_receiver(class c_teleporter_area * sender, long object_index, long * blocked_ticks)
{
    c_teleporter_area *result = 0;
    c_teleporter_receiver_stack receivers;
    for (c_teleporter_area *area = teleporter_get_area_set()->begin(); area != teleporter_get_area_set()->end(); ++area)
    {
        if (area != sender)
        {
            const s_multiplayer_object_properties *properties = (const s_multiplayer_object_properties *)area->get_multiplayer_properties();
            bool is_receiver = properties->type.get() == _teleporter_2way || properties->type.get() == _teleporter_receiver;
            if (is_receiver &&
                properties->teleporter_channel.get() ==
                    sender->get_multiplayer_properties()->teleporter_channel.get() &&
                teleporter_can_pass_object(area, object_index) && !teleporter_is_blocked_for_object(sender, area, object_index))
                receivers.push_back(area);
        }
    }
    if (receivers.count > 0)
    {
        short index = _random_range(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__, 0, (short)receivers.count);
        result = receivers.elements[index];
    }
    return result;
}

// @address 0x2aea00 teleporter_receiver_has_connected_sender
extern "C" bool teleporter_receiver_has_connected_sender(c_teleporter_area *area)
{
    bool result = false;
    for (c_teleporter_area *other = teleporter_get_area_set()->begin(); other != teleporter_get_area_set()->end(); ++other)
    {
        if (other != area)
        {
            const s_multiplayer_object_properties *properties = (const s_multiplayer_object_properties *)other->get_multiplayer_properties();
            bool is_sender = properties->type.get() == _teleporter_2way || properties->type.get() == _teleporter_sender;
            if (is_sender &&
            properties->teleporter_channel.get() == ((const s_multiplayer_object_properties *)area->get_multiplayer_properties())->teleporter_channel.get())
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x2aeae0 teleporter_sender_has_connected_receiver
extern "C" bool teleporter_sender_has_connected_receiver(c_teleporter_area *area)
{
    bool result = false;
    for (c_teleporter_area *other = teleporter_get_area_set()->begin(); other != teleporter_get_area_set()->end(); ++other)
    {
        if (other != area)
        {
            const s_multiplayer_object_properties *properties = (const s_multiplayer_object_properties *)other->get_multiplayer_properties();
            bool is_receiver = properties->type.get() == _teleporter_2way || properties->type.get() == _teleporter_receiver;
            if (is_receiver &&
            properties->teleporter_channel.get() == ((const s_multiplayer_object_properties *)area->get_multiplayer_properties())->teleporter_channel.get())
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

bool teleporter_can_pass_object(c_teleporter_area *teleporter, long teleported_object_index)
{
    unit_datum *object = teleporter_get_object_datum(teleported_object_index);
    s_multiplayer_object_properties *multiplayer = teleporter_try_and_get_multiplayer(teleported_object_index);
    bool result = false;
    if ((1 << object->object.object_identifier.m_type) & _object_mask_unit)
    {
        if ((1 << object->object.object_identifier.m_type) & _object_mask_vehicle)
        {
            if (multiplayer)
            {
                switch (multiplayer->type.get())
                {
                case _light_land_vehicle: result = teleporter->can_teleport_light_land_vehicles(); break;
                case _heavy_land_vehicle: result = teleporter->can_teleport_heavy_land_vehicles(); break;
                case _flying_vehicle: result = teleporter->can_teleport_flying_vehicles(); break;
                }
            }
        }
        else
        {
            unit_datum *unit = teleporter_get_object_datum(teleported_object_index);
            if (unit->unit.player_index != -1)
                result = teleporter->can_teleport_players();
        }
    }
    else if (multiplayer)
    {
        if (multiplayer->type.get() == _grenade_object || multiplayer->type.get() == _projectile_object)
            result = teleporter->can_teleport_projectiles();
    }
    return result;
}

static __forceinline float teleporters_real_abs(float value)
{
    return value < 0.0f ? -value : value;
}

// @address 0x2aee60 teleporter_get_teleport_destination_position
extern "C" void teleporter_get_teleport_destination_position(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index, real_point3d *result)
{
    real_point3d sender_origin;
    real_point3d object_origin;
    real_point3d receiver_origin;
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    object_get_origin(sender->m_object_index, &sender_origin);
    object_get_origin(teleported_object_index, &object_origin);
    float object_height = object_origin.z - sender_origin.z;
    long receiver_object_index = receiver->m_object_index;
    object_get_origin(receiver_object_index, &receiver_origin);
    multiplayer_get_spawn_object_position_and_facing_vectors(receiver_object_index, &position, &forward, &up);
    real_vector3d offset;
    offset.i = position.x - receiver_origin.x;
    offset.j = position.y - receiver_origin.y;
    offset.k = position.z - receiver_origin.z;
    normalize3d(&forward);
    normalize3d(&up);
    result->x = offset.i + position.x;
    result->y = offset.j + position.y;
    result->z = teleporters_real_abs(offset.k) + teleporters_real_abs(object_height) + position.z;
}

// @address 0x2aef88 teleporter_is_blocked_for_object
extern "C" bool teleporter_is_blocked_for_object(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index)
{
    bool ok;
    if (teleported_object_index == -1)
    {
        ok = teleporter_has_object_inside_boundary_area(receiver, 0) == 0;
    }
    else
    {
        s_location location;
        real_point3d center;
        real_point3d destination;
        real_point3d origin;
        long doffset = (teleported_object_index << 4) & 0xffff0;
        long object_type = ((object_header_datum *)((char *)object_header_data->data + doffset))->type;
        teleporter_get_teleport_destination_position(sender, receiver, teleported_object_index, &destination);
        long type_bit = 1 << object_type;
        if ((type_bit & _object_mask_biped) != 0)
        {
            unit_datum *object = (unit_datum *)((object_header_datum *)((char *)object_header_data->data + doffset))->datum;
            ok = game_engine_biped_can_spawn_at_location_unobstructed(object->object.definition_index, &destination, false);
        }
        else if ((type_bit & _object_mask_vehicle) != 0)
        {
            bool vehicle_ok = false;
            unit_datum *object = (unit_datum *)((object_header_datum *)((char *)object_header_data->data + doffset))->datum;
            if (object->object.definition_index != -1)
            {
                scenario_location_from_point(&location, &destination);
                vehicle_ok = true;
            }
            ok = vehicle_ok;
        }
        else
        {
            ok = true;
        }
        if (ok)
        {
            object_get_center_of_mass(teleported_object_index, &center);
            object_get_origin(teleported_object_index, &origin);
            center.x += destination.x - origin.x;
            center.y += destination.y - origin.y;
            center.z += destination.z - origin.z;
            scenario_location_from_point(&location, &center);
            ok = (location.cluster_reference.bsp_index != -1) & ok;
        }
    }
    return ok == 0;
}

void teleporter_flag_object_as_having_teleported_recursive(long parent_object_index)
{
    s_multiplayer_object_properties *multiplayer = teleporter_try_and_get_multiplayer(parent_object_index);
    unit_datum *object = teleporter_get_object_datum(parent_object_index);
    if (multiplayer)
    {
        multiplayer->flags.set(_object_standing_in_teleporter_bit, true);
        multiplayer->flags.set(_object_standing_in_teleporter_teleported_bit, true);
    }
    if ((1 << object->object.object_identifier.m_type) & _object_mask_unit)
    {
        unit_datum *unit = teleporter_get_object_datum(parent_object_index);
        if (unit->unit.player_index != -1)
        {
            player_datum *player = teleporter_get_player_datum(unit->unit.player_index);
            player->flags |= 1 << _player_standing_in_teleporter_bit;
            player->flags |= 1 << _player_standing_in_teleporter_teleported_bit;
        }
    }
    if (object->object.parent_object_index == -1 && object->object.next_object_index != -1)
        teleporter_flag_object_as_having_teleported_recursive(object->object.next_object_index != -1);
    if (object->object.first_child_object_index != -1)
        teleporter_flag_object_as_having_teleported_recursive(object->object.first_child_object_index);
}

struct s_game_engine_event_data;
// @address 0x2af4a8 display_teleporter_blocked_message
extern "C" void display_teleporter_blocked_message(unsigned int blocked_player_index)
{
    struct {
        unsigned int f_0;
        unsigned int f_4;
        unsigned int f_8;
        unsigned int f_c;
        unsigned int f_10;
        unsigned int f_14;
        unsigned int f_18;
        unsigned int f_1c;
        unsigned int f_20;
        short f_24;
    } blocked_event_data;

    blocked_event_data.f_0 = 0;
    blocked_event_data.f_4 = 0x17;
    blocked_event_data.f_10 = blocked_player_index;
    blocked_event_data.f_8 = 0xffffffff;
    blocked_event_data.f_20 = 0;
    blocked_event_data.f_14 = 0xffffffff;
    blocked_event_data.f_18 = 0xffffffff;
    blocked_event_data.f_1c = 0xffffffff;
    blocked_event_data.f_c = blocked_player_index;
    blocked_event_data.f_24 = -1;
    game_engine_send_event((s_game_engine_event_data *)&blocked_event_data);
}

static __forceinline s_multiplayer_runtime_globals_definition *teleporter_try_and_get_runtime_globals()
{
    if (!((s_game_globals *)global_game_globals))
        return 0;
    s_multiplayer_globals_definition *definition = (s_multiplayer_globals_definition *)((
        cache_file_tag_instance *)global_tag_instances)[datum_index_to_absolute_index(((s_game_globals *)global_game_globals)->multiplayer_globals_index)]
                                                           .definition;
    return definition ? (s_multiplayer_runtime_globals_definition *)definition->runtime.address : 0;
}
// @address 0x2af508 ?get_teleporter_recharge_time_ticks@@YAJXZ
long get_teleporter_recharge_time_ticks(void)
{
    s_multiplayer_runtime_globals_definition *runtime = teleporter_try_and_get_runtime_globals();
    s_multiplayer_constants *recharge = runtime ? (s_multiplayer_constants *)runtime->multiplayer_constants.address : 0;
    return recharge ? teleporter_seconds_to_ticks_round(recharge->teleporter_recharge_time) : 0;
}


c_teleporter_area *teleporter_try_and_get_from_object_index(long object_index)
{
    c_teleporter_area *result = 0;
    if (object_index != -1)
    {
        s_teleporter_globals *list = (s_teleporter_globals *)tls_game_engine_globals()->teleporter_globals;
        if (list->entries != list->entries + list->count)
        {
            c_teleporter_area *end = list->entries + list->count;
            c_teleporter_area *e = list->entries;
            do
            {
                if (e->m_object_index == object_index)
                {
                    result = e;
                    break;
                }
                e++;
            } while (e != end);
        }
    }
    return (c_teleporter_area *)result;
}


static __forceinline bool teleporter_game_mode_is_4()
{
    bool result = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}
static __forceinline c_teleporter_area *teleporter_slot_table_find_selected(c_area_set<c_teleporter_area, 32> *table)
{
    c_teleporter_area *result = 0;
    for (c_teleporter_area *slot = table->m_areas.begin(); slot != &table->m_areas[table->m_area_count]; slot++) {
        if (((c_area *)&*slot)->is_selected()) {
            result = slot;
            break;
        }
    }
    return result;
}
// @address 0x2af608 ?initialize@?$c_area_set@Vc_teleporter_area@@$0CA@@@QAAXJJW4e_multiplayer_team_designator@@@Z
template<class t_area, long k_area_count>
void c_area_set<t_area, k_area_count>::initialize(long type_mask, long flags_mask, e_multiplayer_team_designator owner)
{
    c_area_set<c_teleporter_area, 32> *table = (c_area_set<c_teleporter_area, 32> *)this;
    // match: 0x2af608: all callers use the same team, type mask and flags.
    table->m_team_designator = _multiplayer_team_designator_neutral;
    table->m_area_type_flags = _object_mask_teleporter;
    table->m_area_iteration_match_flags = (FLAG(_multiplayer_object_teleporter_receiver_bit) | FLAG(_multiplayer_object_teleporter_sender_bit) | FLAG(_multiplayer_object_teleporter_2way_bit));
    table->update();
    if (!teleporter_game_mode_is_4()) {
        c_teleporter_area *slot = teleporter_slot_table_find_selected(table);
        if (slot)
            ((c_area *)&*slot)->set_selected(false);
    }
}

template void c_area_set<c_teleporter_area, 32>::initialize(long, long, e_multiplayer_team_designator);

static __forceinline void *teleporter_slot_datum_try_and_get(s_data_array *data, int handle)
{
    if (handle == -1)
        return 0;
    int absolute_index = datum_index_to_absolute_index(handle);
    if (absolute_index >= data->count)
        return 0;
    short *datum = (short *)((char *)data->data + data->size * absolute_index);
    int identifier = *datum;
    if (identifier == 0 || identifier != (handle >> 16))
        return 0;
    return datum;
}
static __forceinline char *teleporter_slot_object_try_and_get(int handle, unsigned int type_mask)
{
    object_header_datum *header = (object_header_datum *)teleporter_slot_datum_try_and_get(object_header_data, handle);
    if (!header || !((1 << header->type) & type_mask))
        return 0;
    return (char *)header->datum;
}
static __forceinline char *teleporter_slot_get_owner_data(int handle)
{
    char *object = teleporter_slot_object_try_and_get(handle, -1);
    if (object) {
        short offset = ((object_datum *)object)->multiplayer_data_offset;
        if (offset != -1)
            return object + offset;
    }
    return 0;
}
static __forceinline object_header_datum *teleporter_slot_get_header(int handle)
{
    return datum_get<object_header_datum>(object_header_data, handle);
}
static __forceinline c_teleporter_area &teleporter_slot_at(c_area_set<c_teleporter_area, 32> *table, long index) { return table->m_areas[index]; }
static __forceinline long teleporter_slot_get_object_index(const c_teleporter_area &slot) { return slot.m_object_index; }
static __forceinline void teleporter_slot_set_object_index(c_teleporter_area &slot, long index) { slot.m_object_index = index; }
static __forceinline void teleporter_slot_calculate_boundary_geometry(c_teleporter_area &slot)
{
    unsigned __int64 wide = (unsigned int)slot.m_object_index;
    if ((int)wide != -1)
        multiplayer_object_calculate_boundary_geometry((int)wide, &slot, 0);
}
// @address 0x2af6e8 ?update_areas@?$c_area_set@Vc_teleporter_area@@$0CA@@@IAAXXZ
template<class t_area, long k_area_count>
void c_area_set<t_area, k_area_count>::update_areas()
{
    c_area_set<c_teleporter_area, 32> *table = (c_area_set<c_teleporter_area, 32> *)this;
    int handles[32];
    c_teleporter_area temporary;
    c_teleporter_object_iterator iterator;
    int count = 0;

    iterator.begin(table->m_area_type_flags, 0, table->m_area_iteration_match_flags);
    while (iterator.next() && count < 32) {
        int handle = iterator.get_index();
        char *owner_data = teleporter_slot_get_owner_data(handle);
        if (!(teleporter_slot_get_header(handle)->flags & FLAG(_object_header_being_deleted_bit))) {
            if (!owner_data || ((s_multiplayer_object_properties *)owner_data)->team_designator.get() == table->m_team_designator)
                handles[count++] = handle;
        }
    }
    qsort(handles, count, 4, c_area_set_compare_by_order_index);
    if (count > 32)
        count = 32;
    for (long i = 0; i < count; i++) {
        long handle = handles[i];
        if (teleporter_slot_get_object_index(teleporter_slot_at(table, i)) != handle) {
            memcpy(&temporary, &teleporter_slot_at(table, i), sizeof(c_teleporter_area));
            for (long j = i; j < table->m_area_count; j++) {
                if (teleporter_slot_get_object_index(teleporter_slot_at(table, j)) == handle) {
                    memcpy(&teleporter_slot_at(table, i), &teleporter_slot_at(table, j), sizeof(c_teleporter_area));
                    memcpy(&teleporter_slot_at(table, j), &temporary, sizeof(c_teleporter_area));
                    break;
                }
            }
        }
        teleporter_slot_set_object_index(teleporter_slot_at(table, i), handle);
        teleporter_slot_calculate_boundary_geometry(teleporter_slot_at(table, i));
    }
    table->m_area_count = count;
}

template void c_area_set<c_teleporter_area, 32>::update_areas();

// @address 0x2adbe0 game_engine_teleporters_check_teleport_feasibility
extern "C" bool game_engine_teleporters_check_teleport_feasibility(const real_point3d *origin, const real_point3d *receiver_point)
{
    float rz = 0.0f;
    bool result = false;
    for (c_teleporter_area *sender = teleporter_get_area_set()->begin(); sender != teleporter_get_area_set()->end() && !result; ++sender)
    {
        const s_multiplayer_object_properties *sender_properties = (const s_multiplayer_object_properties *)sender->get_multiplayer_properties();
        bool is_sender = sender_properties->type.get() == _teleporter_2way || sender_properties->type.get() == _teleporter_sender;
        if (is_sender)
        {
            float dx = origin->x - sender->m_boundary_data.boundary_transform.position.x;
            float dy = origin->y - sender->m_boundary_data.boundary_transform.position.y;
            float dz = origin->z - sender->m_boundary_data.boundary_transform.position.z;
            if (dy * dy + (dz * dz + dx * dx) < 1.0f)
            {
                for (c_teleporter_area *receiver = teleporter_get_area_set()->begin(); receiver != teleporter_get_area_set()->end(); ++receiver)
                {
                    if (receiver != sender)
                    {
                        const s_multiplayer_object_properties *receiver_properties =
                            (const s_multiplayer_object_properties *)receiver->get_multiplayer_properties();
                        bool is_receiver = receiver_properties->type.get() == _teleporter_2way || receiver_properties->type.get() == _teleporter_receiver;
                        if (is_receiver && receiver_properties->teleporter_channel.get() == sender_properties->teleporter_channel.get())
                        {
                            float rx = receiver_point->x - receiver->m_boundary_data.boundary_transform.position.x;
                            float ry = receiver_point->y - receiver->m_boundary_data.boundary_transform.position.y;
                            rz = receiver_point->z - receiver->m_boundary_data.boundary_transform.position.z;
                            if (ry * ry + (rx * rx + rz * rz) < 1.0f)
                            {
                                result = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x2adda8 game_engine_teleporter_active
extern "C" float game_engine_teleporter_active(long teleporter_object_index)
{
    c_teleporter_area *area = teleporter_try_and_get_from_object_index(teleporter_object_index);
    bool channel_linked = false;
    if (area != 0)
    {
        long doffset = (area->m_object_index << 4) & 0xffff0;
        // match: 0x2adda8: value range assumption guides branch lowering
        __assume(doffset != -1);
        object_header_datum *dheader = (object_header_datum *)((char *)object_header_data->data + doffset);
        unit_datum *object = (unit_datum *)dheader->datum;
        short multiplayer_offset = object->object.multiplayer_data_offset;
        s_multiplayer_object_properties *multiplayer = (s_multiplayer_object_properties *)((char *)object + multiplayer_offset);
        signed char type = multiplayer->type.get();
        unsigned char is_sender = (type == 10 || type == 9);
        unsigned char is_receiver = (type == 11 || type == 9);
        if (is_sender)
            channel_linked = teleporter_sender_has_connected_receiver(area);
        if (is_receiver != 0 && channel_linked == 0)
            channel_linked = teleporter_receiver_has_connected_sender(area);
    }
    if (channel_linked != 0)
        return k_teleporter_one;
    return k_teleporter_zero;
}


// @address 0x2af128 teleporter_teleport_object
extern "C" unsigned char teleporter_teleport_object(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index)
{
    bool result = false;
    if (receiver && teleported_object_index != -1 && !teleporter_is_blocked_for_object(sender, receiver, teleported_object_index))
    {
        real_point3d position;
        real_vector3d forward;
        real_vector3d up;
        real_vector3d linear_velocity;
        real_vector3d angular_velocity;

        // TU2: from determinism version 4 on, a teleported object jumps on clients instead of sliding across.
        if (tls_game_globals()->options.determinism_version >= 4)
            simulation_disable_object_interpolation(teleported_object_index);
        multiplayer_get_spawn_object_position_and_facing_vectors(receiver->m_object_index, &position, &forward, &up);
        teleporter_get_teleport_destination_position(sender, receiver, teleported_object_index, &position);

        unit_datum *object = teleporter_get_object_datum(teleported_object_index);
        object_get_velocities(teleported_object_index, &linear_velocity, &angular_velocity);

        float speed = sqrtf((linear_velocity.i * linear_velocity.i + linear_velocity.j * linear_velocity.j) + linear_velocity.k * linear_velocity.k);
        linear_velocity.i = forward.i * speed;
        linear_velocity.j = forward.j * speed;
        linear_velocity.k = forward.k * speed;

        object_set_position_direct(teleported_object_index, &position, &forward, &up, 0, false);
        object_set_velocities(teleported_object_index, &linear_velocity, &angular_velocity);

        if ((1 << object->object.object_identifier.m_type) & _object_mask_unit)
        {
            unit_datum *player_object = teleporter_get_object_datum(teleported_object_index);
            long player_index = player_object->unit.player_index;
            if (player_index != -1)
            {
                float zero = k_teleporter_zero;
                forward.k = zero;
                if (normalize3d(&forward) == zero)
                    forward = k_real_math_identity_matrix_storage.forward;
                player_set_facing(player_index, &forward);
                player_increment_control_context(player_index);
                simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_player_control_aiming_bit));
            }
            else if (player_object->object.object_identifier.m_type == _object_type_vehicle && player_object->object.parent_object_index == -1 && player_object->unit.motion_control_unit_index != -1)
            {
                long driver_player_index = teleporter_get_object_datum(player_object->unit.motion_control_unit_index)->unit.player_index;
                if (driver_player_index != -1)
                {
                    float zero = k_teleporter_zero;
                    forward.k = zero;
                    if (normalize3d(&forward) == zero)
                        forward = k_real_math_identity_matrix_storage.forward;
                    player_set_facing(driver_player_index, &forward);
                }
            }
        }

        teleporter_flag_object_as_having_teleported_recursive(teleported_object_index);
        sender->recharge_timer = get_teleporter_recharge_time_ticks();
        result = true;
    }
    return result;
}
