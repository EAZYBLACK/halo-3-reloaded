// blamlibxbox/game_engine_notifications.obj: from the records 0x1116e8 0x275610 0x2757a8 0x275870 0x275a98 0x2768d0 0x276ba8 0x276cc0 0x276f88 0x276fe8 0x277148 0x277308 0x2773e0 0x2774c0 0x2775c8 0x2776f0 0x277890 0x277930 0x277a28 0x277b90 0x35cc78 0x275968
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "game/game_engine_notifications.h"
#include "memory/tls_globals.h"
#include "game/game_engine_kill_flags_types.h"
#include "game/player_with_unit_iterator.h"
#include "game/game_time_inline.h"
#include "camera/director.h"
#include "game/game_engine_waypoint_constants.h"
#include "units/unit_seat.h"
#include "units/unit_seat_flags.h"
#include "memory/data_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
#include "game/game_types.h"
#include "game/game_globals_storage.h"
#include "items/multiplayer_weapon_tracker.h"
#include "units/motor_enums.h"
#include "cseries/cseries.h"
#include <stdlib.h>
#include <string.h>
#include "game/game.h"
#include "game/game_engine.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "game/game_engine_player_traits.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_results.h"
#include "game/game_engine_simulation.h"
#include "memory/data.h"
#include "motor/action_system.h"
#include "game/game_engine_event_data.h"
#include "game/player_types.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_default.h"
#include "items/item_types.h"
#include "objects/object_datum.h"
#include "items/weapon_definitions.h"
#include "game/game_time_types.h"
#include "game/game_engine_list.h"
#include "game/game_engine_get_inline.h"
#include "tag_files/tag_groups.h"
#include "units/unit_types.h"
#include "units/unit_definitions.h"
#include "main/main_game.h"
#include "camera/director_notification_types.h"
#include "camera/saved_film_director_storage.h"
#include "game/game_engine_teleporter_types.h"
#include "game/game_engine_notifications_dependencies.h"
#include "game/player_in_game_iterator.h"
#include "game/game_results_types.h"
#include "ai/weapon_datum_types.h"
#include "units/biped_types.h"
#include "physics/character_physics_mode_melee.h"
#include "game/game_engine_simulation_externs.h"
#include "memory/datum_index.h"
#include "objects/damage_reporting_types.h"
#include "game/game_achievements_types.h"
#include "game/director_perspective_types.h"
#include "game/game_engine_base_variant.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"

// @address 0x33bfc global_invalid_dead_point

// @address 0x286c98 ?game_engine_player_nearby_item@@YAXJJ@Z
// @address 0x2888e8 ?game_engine_player_changed_indices@@YAXJJ@Z
// @address 0x2889f0 game_engine_player_prepare_to_change_team
// @address 0x288b18 ?game_engine_player_changed_teams@@YAXJW4e_game_team@@0@Z

enum e_director_perspective;


struct s_game_engine_globals;
struct s_data_array;

// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0xb07f0 ?current_game_engine@@YAPBVc_game_engine@@XZ


// @address 0xb0318 ?action_executing@@YA_NJW4e_action@@@Z
// @address 0xbc5a0 ?datum_try_and_get@@YAPAXPBUs_data_array@@J@Z
// @address 0x907a0 ?game_is_playback@@YA_NXZ


static __forceinline bool notifications_game_is_predicted(void)
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}


static __forceinline int notifications_engine_index_out_of_range(int x)
{
    if ((x < 1)) return 1;
    if ((x > 10)) return 1;
    return 0;
}

static __forceinline bool notifications_area_set_contains(c_area_set<c_teleporter_area, 32> *table, int object_index)
{
    bool found = false;
    c_teleporter_area *area = table->m_areas.begin();
    c_teleporter_area *end = table->m_areas.begin() + table->m_area_count;
    for (; area != end; ++area)
    {
        if (area->m_object_index == object_index)
        {
            found = true;
            break;
        }
    }
    return found;
}


// @address 0x286bd0 game_engine_unit_exited_vehicle
extern "C" void game_engine_unit_exited_vehicle(long unit_index, long vehicle_index)
{
    unit_datum *unit = (unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), unit_index)->datum;
    if (tls_game_globals()->options.game_mode == _game_mode_multiplayer && !notifications_game_is_predicted()) {
        long player_index = unit->unit.player_index;
        if (player_index != -1 && action_executing(unit_index, _action_vehicle_ejection)) {
            player_datum *player = (player_datum *)datum_try_and_get(tls_player_data(), player_index);
            if (player) {
                player->last_evicted_vehicle_index = vehicle_index;
                player->last_evicted_vehicle_game_time = game_time_get();
            }
        }
    }
}

void game_engine_player_nearby_item(long player_index, long item_index)
{
    if (game_engine_get()) {
        item_datum *item = (item_datum *)datum_get<object_header_datum>(tls_object_header_data(), item_index)->datum;
        if ((1 << item->object.type) & _object_mask_weapon) {
            weapon_definition *definition = (weapon_definition *)global_tag_instances[datum_index_to_absolute_index(item->object.definition_index)].definition;
            if (definition->multiplayer_weapon_type != _weapon_multiplayer_type_none) {
                c_game_engine *engine = (c_game_engine *)current_game_engine();
                engine->player_nearby_multiplayer_weapon(player_index, item_index);
                return;
            }
            item->last_relevant_time = game_time_get();
        }
    }
}

static __forceinline player_datum *notifications_player_get(long player_index)
{
    return datum_get<player_datum>(tls_player_data(), player_index);
}
static __forceinline unsigned short notifications_next_shot_identifier(void)
{
    unsigned short identifier = ((s_game_engine_globals *)game_engine_globals)->global_shot_id;
    ++((s_game_engine_globals *)game_engine_globals)->global_shot_id;
    return identifier;
}
// @address 0x287fd0 ?game_engine_notify_shot_fired@@YAFJE@Z
short game_engine_notify_shot_fired(long player_index, unsigned char damage_reporting_info)
{
    short result = -1;
    if (game_engine_get() && player_index != -1)
    {
        long maximum_age = game_tick_rate() * 60;
        player_datum *player = notifications_player_get(player_index);
        long selected_shot = 0;
        long oldest_age = 0;
        long time = game_time_get();
        for (long shot_index = 0; shot_index < 8; ++shot_index)
        {
            long age = time - player->shot_info[shot_index].game_time;
            if ((unsigned short)player->shot_info[shot_index].shot_id == 0xffff)
            {
                selected_shot = shot_index;
                break;
            }
            else if (age > maximum_age)
            {
                selected_shot = shot_index;
                break;
            }
            else if (age > oldest_age)
            {
                selected_shot = shot_index;
                oldest_age = age;
            }
        }
        result = notifications_next_shot_identifier();
        player->shot_info[selected_shot].shot_id = result;
        player->shot_info[selected_shot].damage_reporting_info = damage_reporting_info;
        player->shot_info[selected_shot].game_time = time;
    }
    return result;
}

// @address 0x2883b0 game_engine_player_activated
extern "C" void game_engine_player_activated(long object_index)
{
    c_game_engine *engine = game_engine_get();
    if (engine)
        engine->player_activated(object_index);
}


// @address 0x105f10 ?game_engine_get_statborg@@YAPAVc_game_statborg@@XZ
// @address 0x3bfe70 ?simulation_action_game_statborg_update@@YAXK@Z

__forceinline void c_game_statborg::player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b)
{
    if (!notifications_game_is_predicted())
    {
        long absolute_player_index1 = player_absolute_index_a;
        long absolute_player_index2 = player_absolute_index_b;
        s_game_statborg_player_stats_values temporary_stats = player_stats[absolute_player_index1];
        player_stats[absolute_player_index1] = player_stats[absolute_player_index2];
        player_stats[absolute_player_index2] = temporary_stats;
        simulation_action_game_statborg_update(1 << absolute_player_index1);
        simulation_action_game_statborg_update(1 << absolute_player_index2);
    }
}

// @address 0x2552d0 ?game_results_notify_player_indices_changed@@YAXXZ
static __forceinline void notifications_events_notify_player_deleted(long player_index)
{
    for (long event_index = 0; event_index < 64; ++event_index)
    {
        s_game_engine_queued_event *queued_event = &((s_game_engine_globals *)game_engine_globals)->game_engine_event_queue[event_index];
        if (queued_event->flags.test(_game_engine_queued_event_valid_bit) && !queued_event->flags.test(_game_engine_queued_event_played_bit) &&
            (queued_event->event_data.audience_player_index == player_index ||
             queued_event->event_data.cause_player_index == player_index ||
             queued_event->event_data.effect_player_index == player_index))
        {
            queued_event->flags.set(_game_engine_queued_event_valid_bit, false);
        }
    }
}
// @address 0x288730 ?game_engine_player_deleted@@YAXJ@Z
void game_engine_player_deleted(long player_index)
{
    if (game_engine_get())
    {
        long absolute_player_index = (unsigned short)player_index;
        game_engine_get_statborg()->player_deleted(player_index);
        ::simulation_action_game_engine_player_update((short)absolute_player_index, 0x1ffff);
        game_results_notify_player_indices_changed();
        notifications_events_notify_player_deleted(player_index);
    }
}

// 0x2773e0
void game_engine_player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b)
{
    if (game_engine_get())
        game_engine_get_statborg()->player_indices_swapped(player_absolute_index_a, player_absolute_index_b);
}


static __forceinline void notifications_events_player_changed_indices(long old_player_index, long new_player_index)
{
    for (long event_index = 0; event_index < 64; ++event_index)
    {
        s_game_engine_queued_event *queued_event = &((s_game_engine_globals *)game_engine_globals)->game_engine_event_queue[event_index];
        if ((queued_event->flags.get_unsafe() & FLAG(_game_engine_queued_event_valid_bit)) != 0 && (queued_event->flags.get_unsafe() & FLAG(_game_engine_queued_event_played_bit)) == 0)
        {
            if (queued_event->event_data.audience_player_index == old_player_index)
                queued_event->event_data.audience_player_index = new_player_index;
            if (queued_event->event_data.cause_player_index == old_player_index)
                queued_event->event_data.cause_player_index = new_player_index;
            if (queued_event->event_data.effect_player_index == old_player_index)
                queued_event->event_data.effect_player_index = new_player_index;
        }
    }
}
void game_engine_player_changed_indices(long player_old_index, long player_new_index)
{
    if (game_engine_get())
    {
        long old_absolute_player_index = (unsigned short)player_old_index;
        long new_absolute_player_index = (unsigned short)player_new_index;
        const c_game_engine *engine = game_engine_get();
        engine->player_changed_indices(player_old_index, player_new_index);
        ::simulation_action_game_engine_player_update((short)old_absolute_player_index, 0x1ffff);
        ::simulation_action_game_engine_player_update((short)new_absolute_player_index, 0x1ffff);
        game_results_notify_player_indices_changed();
        notifications_events_player_changed_indices(player_old_index, player_new_index);
    }
}

// @address 0x289310 ?game_engine_has_teams@@YA_NXZ

static __forceinline player_datum *notification_prepare_player_get(long index)
{
    return datum_get<player_datum>(tls_player_data(), index);
}

extern "C" void game_engine_player_prepare_to_change_team(long player_index, long team_index)
{
    if (game_engine_get() && game_engine_has_teams() && !notifications_game_is_predicted())
    {
        player_datum *player = notification_prepare_player_get(player_index);
        long respawn_ticks = player->respawn_timer > 2 * game_tick_rate()
            ? player->respawn_timer : 2 * game_tick_rate();
        if (team_index != player->configuration.host.team_index && player->unit_index != -1)
        {
            object_kill_instantly(player->unit_index, 0, 1, 1, 0, 0);
            if (player->unit_index != -1)
                player->respawn_timer = respawn_ticks;
        }
    }
}


struct s_player_datum;


// @address 0xbdcd0 ?unit_get_head_position@@YAXJPATreal_point3d@@@Z

static __forceinline const c_game_variant *notifications_current_game_variant(void)
{
    const game_options *options = &tls_game_globals()->options;
    return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}

static __forceinline long notifications_inherit_respawn_ticks(long player_index, long ticks, long earliest_ticks)
{
    player_datum *player = notification_prepare_player_get(player_index);
    long result = ticks;
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        player_datum *other = (player_datum *)iterator.m_player_iterator.m_datum;
        if (other->respawn_timer > 0 &&
            !current_game_engine()->team_is_enemy((e_game_team)other->configuration.host.team_index,
            (e_game_team)player->configuration.host.team_index))
        {
            if (other->respawn_timer >= earliest_ticks && other->respawn_timer < result)
                result = other->respawn_timer;
        }
    }
    return result;
}

// @address 0x287cf8 ?game_engine_setup_player_for_respawn@@YAXJ@Z
void game_engine_setup_player_for_respawn(long player_index)
{
    player_datum *player = notification_prepare_player_get(player_index);
    s_player_navpoint_data *waypoint = &((s_game_engine_globals *)game_engine_globals)->player_navpoint_data[(short)player_index];
    long respawn_ticks = game_seconds_to_ticks_round((float)notifications_current_game_variant()->respawn_time_seconds);
    long minimum_ticks = game_seconds_to_ticks_round(1.0f);
    long earliest_ticks = player->respawn_penalty > minimum_ticks ? player->respawn_penalty : minimum_ticks;
    long ticks = player->respawn_penalty + respawn_ticks > minimum_ticks ? player->respawn_penalty + respawn_ticks : minimum_ticks;
    if (game_engine_has_teams() && (notifications_current_game_variant()->respawn_option_flags & FLAG(c_game_engine_respawn_options::_inherit_respawn_time_bit)) != 0)
        ticks = notifications_inherit_respawn_ticks(player_index, ticks, earliest_ticks);
    if (notifications_current_game_variant()->respawn_growth_seconds == 0)
        player->respawn_penalty = 0;
    if (player->unit_index != -1)
    {
        waypoint->last_living_location_valid = true;
        unit_get_head_position(player->unit_index, &waypoint->last_living_location);
    }
    else
    {
        waypoint->last_living_location_valid = false;
        waypoint->last_living_location = global_invalid_dead_point;
    }
    ::simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit));
    if (!notifications_game_is_predicted())
    {
        long time = game_time_get();
        long *last_time = &((s_game_engine_globals *)game_engine_globals)->game_time_at_last_respawn;
        long *count = &((s_game_engine_globals *)game_engine_globals)->respawn_count_current_tick;
        if (time == *last_time)
            ticks += 2 * *count;
        else
            *count = 0;
        *last_time = time;
        (*count)++;
        game_engine_player_set_spawn_timer(player_index, ticks);
    }
    waypoint->total_time_to_respawn_in_ticks = (unsigned short)ticks;
    waypoint->current_time_to_respawn_in_ticks = (unsigned short)ticks;
}

// @address 0x289958 ?game_engine_recompute_active_teams@@YAXXZ
// @address 0x219470 ?game_engine_adjust_team_score_for_composition@@YAXW4e_game_team@@@Z
// @address 0x261080 ?game_engine_send_event@@YAXPAUs_game_engine_event_data@@@Z


void game_engine_player_changed_teams(long player_index, e_game_team old_team_index, e_game_team new_team_index)
{
    if (game_engine_get() && game_engine_has_teams())
    {
        c_game_statborg *statborg = game_engine_get_statborg();
        if (!notifications_game_is_predicted())
        {
            unsigned short index = (unsigned short)player_index;
            statborg->player_stats[index].values[_statborg_entry_round_score] = 0;
            simulation_action_game_statborg_update(1 << index);
        }
        current_game_engine()->player_changed_teams(player_index);
        if (!notifications_game_is_predicted())
        {
            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition(old_team_index);
            game_engine_adjust_team_score_for_composition(new_team_index);
        }
        if (!notifications_game_is_predicted() && game_time_get() > 1)
        {
            s_game_engine_event_data event;
            event.event_type = _game_engine_event_type_general;
            event.event = _game_engine_general_event_player_switched_team;
            event.event_identifier = -1;
            event.audience_player_index = -1;
            event.cause_player_index = -1;
            event.cause_team_index = -1;
            event.effect_player_index = -1;
            event.effect_team_index = -1;
            event.event_quantity = 0;
            event.territory_index = -1;
            event.cause_player_index = player_index;
            event.cause_team_index = notification_prepare_player_get(player_index)->configuration.host.team_index;
            event.effect_team_index = new_team_index;
            game_engine_send_event((s_game_engine_event_data *)&event);
        }
    }
}


// @address 0x288570 ?game_engine_player_rejoined@@YAXJ@Z
void game_engine_player_rejoined(long player_index)
{
    if (game_engine_get())
    {
        long absolute_player_index = datum_index_to_absolute_index(player_index);
        if (!notifications_game_is_predicted() && game_engine_has_teams())
        {
            player_datum *player = notification_prepare_player_get(player_index);
            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition((e_game_team)player->configuration.host.team_index);
        }
        game_engine_get()->player_rejoined(player_index);
        game_engine_assemble_player_traits(player_index);
        if (!notifications_game_is_predicted())
            ::simulation_action_game_engine_player_update((short)absolute_player_index, 62);
        if (!notifications_game_is_predicted())
        {
            s_game_engine_event_data event;
            event.event_type = _game_engine_event_type_general;
            event.event = _game_engine_general_event_player_rejoined;
            event.event_identifier = -1;
            event.audience_player_index = -1;
            event.cause_player_index = -1;
            event.cause_team_index = -1;
            event.effect_player_index = -1;
            event.effect_team_index = -1;
            event.event_quantity = 0;
            event.territory_index = -1;
            event.cause_player_index = player_index;
            event.cause_team_index = notification_prepare_player_get(player_index)->configuration.host.team_index;
            game_engine_send_event((s_game_engine_event_data *)&event);
        }
        game_results_notify_player_indices_changed();
        game_results_statistic_set(absolute_player_index, _game_team_none, _game_results_statistic_games_played, 1);
    }
}

// @address 0x288cb8 game_engine_user_has_new_unit_index
extern "C" void game_engine_user_has_new_unit_index(long user_index, long unit_index)
{
    if (!game_is_playback() &&
        ((1u << ((s_director_globals *)g_director_globals)->director_info[user_index].perspective) & (FLAG(_director_perspective_first_person) | FLAG(_director_perspective_third_person))) &&
        unit_index != -1) {
        ((s_game_engine_globals *)game_engine_globals)->fade_to_black_amount[user_index] = 1.0f;
        ((s_game_engine_globals *)game_engine_globals)->fade_to_black_cache_latch |= 1 << user_index;
    }
}

// @address 0x21a988 ?game_engine_multiplayer_weapon_get_internal@@YAPAUs_multiplayer_weapon_tracker@@J@Z
static __forceinline weapon_datum *inventory_object_get(long object_index)
{
    return (weapon_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
}

// @address 0x1215b0 ?game_engine_handle_deleted_object@@YAXJ@Z
void game_engine_handle_deleted_object(long object_index)
{
    weapon_datum *object = inventory_object_get(object_index);
    int engine_index;
    c_game_engine *engine;
    c_area_set<c_teleporter_area, 32> *table;

    if (((1 << ((item_datum *)object)->object.type) & _object_mask_weapon) != 0)
    {
        if ((unsigned char)((object->weapon_flags.get_unsafe() >> _weapon_multiplayer_tracking_bit) & 1) != 0)
        {
            game_engine_multiplayer_weapon_deregister(object_index);
        }
    }

    engine_index = ((s_game_engine_globals *)game_engine_globals)->game_engine_index;
    if (!notifications_engine_index_out_of_range(engine_index))
    {
        engine = game_engines[engine_index];
        if (engine != 0)
        {
            engine->handle_deleted_object(object_index);
        }
    }

    if (main_game_globals.map_change_pending == 0)
    {
        table = (c_area_set<c_teleporter_area, 32> *)&((s_game_engine_globals *)game_engine_globals)->teleporter_globals;
        if (notifications_area_set_contains(table, object_index) != 0)
        {
            table->update();
        }
    }
}

static __forceinline s_multiplayer_weapon_tracker *notifications_multiplayer_weapon_tracker_get(long index)
{
    return &((s_game_engine_globals *)game_engine_globals)->multiplayer_weapons[index];
}
// 0x277930
void game_engine_multiplayer_weapon_register(long weapon_index, short multiplayer_weapon_identifier)
{
    if (game_engine_get())
    {
        weapon_datum *weapon = inventory_object_get(weapon_index);
        if (((s_game_engine_globals *)game_engine_globals)->multiplayer_weapon_count < 8u)
        {
            long tracker_index = ((s_game_engine_globals *)game_engine_globals)->multiplayer_weapon_count++;
            s_multiplayer_weapon_tracker *tracker = notifications_multiplayer_weapon_tracker_get(tracker_index);
            weapon->weapon_flags.set(_weapon_multiplayer_tracking_bit, true);
            weapon->multiplayer_weapon_identifier = multiplayer_weapon_identifier;
            ::simulation_action_object_update(weapon_index, FLAG(_simulation_weapon_update_multiplayer_weapon_identifier_bit));
            tracker->weapon_index = weapon_index;
            tracker->multiplayer_weapon_identifier = multiplayer_weapon_identifier;
            tracker->owner_unit_index = -1;
            tracker->owner_player_index = -1;
            const c_game_engine *engine = current_game_engine();
            engine->multiplayer_weapon_register(weapon_index);
            if (weapon->item.inventory_unit_index != -1)
                game_engine_multiplayer_weapon_picked_up(weapon_index, weapon->item.inventory_unit_index);
        }
    }
}


// @address 0x288e50 ?game_engine_multiplayer_weapon_deregister@@YAXJ@Z
void game_engine_multiplayer_weapon_deregister(long weapon_index)
{
    if (game_engine_get())
    {
        weapon_datum *weapon = inventory_object_get(weapon_index);
        s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get_internal(weapon_index);
        if (tracker->owner_unit_index != -1)
            game_engine_multiplayer_weapon_drop_internal(weapon_index, weapon->item.inventory_unit_index);
        const c_game_engine *engine = game_engine_get();
        engine->multiplayer_weapon_deregister(weapon_index);
        weapon->weapon_flags.set(_weapon_multiplayer_tracking_bit, false);
        weapon->multiplayer_weapon_identifier = -1;
        ::simulation_action_object_update(weapon_index, FLAG(_simulation_weapon_update_multiplayer_weapon_identifier_bit));
        long tracker_index = tracker - &((s_game_engine_globals *)game_engine_globals)->multiplayer_weapons[0];
        if (tracker_index < (long)((s_game_engine_globals *)game_engine_globals)->multiplayer_weapon_count - 1)
        {
            s_multiplayer_weapon_tracker *destination = notifications_multiplayer_weapon_tracker_get(tracker_index);
            *destination = *notifications_multiplayer_weapon_tracker_get(((s_game_engine_globals *)game_engine_globals)->multiplayer_weapon_count - 1);
        }
        --((s_game_engine_globals *)game_engine_globals)->multiplayer_weapon_count;
    }
}

// @address 0x288fb8 ?game_engine_multiplayer_weapon_picked_up@@YAXJJ@Z
void game_engine_multiplayer_weapon_picked_up(long weapon_index, long unit_index)
{
    if (game_engine_get()) {
        weapon_datum *weapon = inventory_object_get(weapon_index);
        unit_datum *unit = (unit_datum *)inventory_object_get(unit_index);
        s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get_internal(weapon_index);
        tracker->owner_unit_index = unit_index;
        tracker->owner_player_index = unit->unit.player_index;
        weapon->weapon_flags.set(_weapon_multiplayer_inventory_flag, true);
        game_engine_get()->multiplayer_weapon_picked_up(weapon_index, unit_index);
    }
}

// @address 0x372b58 ?item_update_player_inventory@@YAXJ@Z
void item_update_player_inventory(long item_index)
{
    weapon_datum *weapon = inventory_object_get(item_index);
    bool owned_by_player = false;
    if (weapon->item.inventory_state != _item_inventory_state_free)
        owned_by_player = ((unit_datum *)inventory_object_get(weapon->item.inventory_unit_index))->unit.player_index != -1;
    if (owned_by_player)
        weapon->item.inventory_flags |= FLAG(_item_belongs_to_player_bit);
    else
        weapon->item.inventory_flags &= ~FLAG(_item_belongs_to_player_bit);
    if ((1 << ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(item_index)].type) & _object_mask_weapon) {
        if ((unsigned char)((weapon->weapon_flags.get_unsafe() >> _weapon_multiplayer_tracking_bit) & 1) && game_engine_get()) {
            s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get_internal(item_index);
            if (tracker->owner_unit_index != -1)
                tracker->owner_player_index = ((unit_datum *)inventory_object_get(tracker->owner_unit_index))->unit.player_index;
        }
    }
}

// @address 0x2bbdf8 game_grant_achievement_to_player

static __forceinline void notifications_event_initialize(long type, long event, s_game_engine_event_data *data)
{
    data->event_type = type;
    data->event = event;
    data->event_identifier = -1;
    data->audience_player_index = -1;
    data->cause_player_index = -1;
    data->cause_team_index = -1;
    data->effect_player_index = -1;
    data->effect_team_index = -1;
    data->event_quantity = 0;
    data->territory_index = -1;
}

static __forceinline void notifications_event_set_cause(long player_index, s_game_engine_event_data *data)
{
    data->cause_player_index = player_index;
    data->cause_team_index = datum_get<player_datum>(tls_player_data(), player_index)->configuration.host.team_index;
}


// @address 0x288410 ?game_engine_player_left@@YAXJ@Z
void game_engine_player_left(long player_index)
{
    if (game_engine_get())
    {
        if (!notifications_game_is_predicted() && game_engine_has_teams())
        {
            player_datum *player = notification_prepare_player_get(player_index);
            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition((e_game_team)player->configuration.host.team_index);
        }
        game_engine_get()->player_left(player_index);
        s_game_engine_event_data event;
        notifications_event_initialize(_game_engine_event_type_general, _game_engine_general_event_player_quit, &event);
        event.cause_player_index = player_index;
        event.cause_team_index = notification_prepare_player_get(player_index)->configuration.host.team_index;
        game_engine_handle_event(&event, false);
        game_results_notify_player_indices_changed();
        ::simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_active_in_game_bit));
    }
}

// @address 0x286a38 ?game_engine_unit_entered_vehicle@@YAXJJ@Z
void game_engine_unit_entered_vehicle(long unit_index, long vehicle_index)
{
    game_globals_storage *globals = tls_game_globals();
    unit_datum *unit = (unit_datum *)datum_get<object_header_datum>(tls_object_header_data(), unit_index)->datum;
    if (globals->options.game_mode == _game_mode_multiplayer && !notifications_game_is_predicted()) {
        if (unit->unit.player_index != -1 && unit->unit.parent_seat_index != -1) {
            item_datum *vehicle = (item_datum *)datum_get<object_header_datum>(tls_object_header_data(), vehicle_index)->datum;
            unit_definition *definition = (unit_definition *)global_tag_instances[datum_index_to_absolute_index(vehicle->object.definition_index)].definition;
            if ((bool)(_rotl(definition->seats[unit->unit.parent_seat_index].flags, 32 - _unit_seat_boarding_bit) & 1)) {
                s_game_engine_event_data event;
                notifications_event_initialize(_game_engine_event_type_general, _game_engine_general_event_boarded_vehicle, &event);
                notifications_event_set_cause(unit->unit.player_index, &event);
                game_engine_send_event(&event);
                long player_index = unit->unit.player_index;
                player_datum *player = (player_datum *)datum_try_and_get(tls_player_data(), player_index);
                if (player != 0 && player->last_evicted_vehicle_index == vehicle_index) {
                    float elapsed = (float)(double)(int)(game_time_get() - player->last_evicted_vehicle_game_time) * game_tick_length();
                    if (!(elapsed > 1e+01f))
                        game_grant_achievement_to_player(player_index, _achievement_reboard_vehicle);
                }
            }
        }
    }
}

static __forceinline float notifications_game_ticks_to_seconds(long ticks)
{
    return (float)ticks * game_tick_length();
}

__forceinline void c_game_statborg::player_added(long player_index)
{
    if (!notifications_game_is_predicted())
    {
        long absolute_player_index = datum_index_to_absolute_index(player_index);
        memset(&player_stats[absolute_player_index], 0, sizeof(s_game_statborg_player_stats_values));
        simulation_action_game_statborg_update(1 << absolute_player_index);
    }
}

// @address 0x2880e8 ?game_engine_player_added@@YAXJ@Z
void game_engine_player_added(long player_index)
{
    if (game_engine_get())
    {
        long absolute_player_index = datum_index_to_absolute_index(player_index);
        if (!notifications_game_is_predicted() && game_engine_has_teams())
        {
            player_datum *player = notification_prepare_player_get(player_index);
            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition((e_game_team)player->configuration.host.team_index);
        }
        game_engine_assemble_player_traits(player_index);
        game_engine_get()->player_added(player_index);
        game_engine_get_statborg()->player_added(player_index);
        if (!notifications_game_is_predicted() && notifications_game_ticks_to_seconds(game_time_get()) > 1.0f)
        {
            s_game_engine_event_data event;
            notifications_event_initialize(_game_engine_event_type_general, _game_engine_general_event_player_joined, &event);
            notifications_event_set_cause(player_index, &event);
            game_engine_send_event(&event);
        }
        if (!notifications_game_is_predicted())
        {
            player_datum *player = notification_prepare_player_get(player_index);
            player->remaining_lives = notifications_current_game_variant()->lives_per_round;
            ::simulation_action_game_engine_player_update((short)absolute_player_index, FLAG(_simulation_game_engine_player_update_lives_remaining_bit));
        }
        long user_index = -1;
        do
        {
            if (player_index != -1)
                user_index = player_mapping_get_next_output_user(player_index, user_index);
            if (user_index != -1)
            {
                ((s_game_engine_globals *)game_engine_globals)->fade_to_black_amount[user_index] = 1.0f;
                ((s_game_engine_globals *)game_engine_globals)->fade_to_black_cache_latch |= 1 << user_index;
            }
        } while (user_index != -1);
        game_results_notify_player_indices_changed();
        game_results_statistic_set(absolute_player_index, _game_team_none, _game_results_statistic_games_played, 1);
    }
}


struct e_game_results_damage_type_description;

static __forceinline player_datum *notifications_kill_player_get(long index)
{
    return datum_get<player_datum>(tls_player_data(), index);
}
static __forceinline unit_datum *notifications_kill_object_get(long index)
{
    return (unit_datum *)((object_header_datum *)tls_object_header_data()->data)[datum_index_to_absolute_index(index)].datum;
}
static __forceinline void notifications_kill_event_effect(long player_index, s_game_engine_event_data *event)
{
    event->effect_player_index = player_index;
    event->effect_team_index = (e_game_team)notifications_kill_player_get(player_index)->configuration.host.team_index;
}


static __forceinline long notifications_kill_inventory_weapon(const unit_datum *unit, short weapon_slot)
{
    return weapon_slot == -1 ? -1 : unit->unit.weapon_object_indices[weapon_slot];
}
static __forceinline bool notifications_kill_unit_is_action(object_header_datum *header)
{
    unit_datum *unit = (unit_datum *)header->datum;
    return unit &&
        ((biped_datum *)unit)->biped.physics.get_mode() == c_character_physics_component::_mode_melee &&
        ((biped_datum *)unit)->biped.physics.get_mode_melee()->is_uber_dash();
}
static __forceinline long notifications_kill_shared_lives(e_game_team team)
{
    return (signed char)((s_game_engine_globals *)game_engine_globals)->shared_team_lives[team];
}
static __forceinline void notifications_kill_consume_shared_life(e_game_team team)
{
    --((s_game_engine_globals *)game_engine_globals)->shared_team_lives[team];
}
static __forceinline long notifications_kill_elapsed()
{
    if (game_time_get() - ((s_game_engine_globals *)game_engine_globals)->round_start_time < 0)
        return 0;
    return game_time_get() - ((s_game_engine_globals *)game_engine_globals)->round_start_time;
}

// @rdata 0x82022e1c 4
static const float k_kill_notification_rounding = 0.5f;
#if !defined(_XBOX) || defined(__clang__)
// Death from the Grave uses the May 14, 2007 multiplayer beta delay (build 10015).
static const float k_kill_notification_airborne_time = 0.05f;
#else
// @rdata 0x820221b8 4
static const float k_kill_notification_airborne_time = 0.95f;
#endif
#if !defined(_MSC_VER) || defined(__clang__)
// Invalid dead-point sentinel owned by game_engine_notifications.obj; the PC link needs this
// definition, while the Xbox build takes the bytes from the image splice (address tag above).
// The words below are the shipped .rdata bytes for the link only.
extern "C" {
const real_point3d global_invalid_dead_point = { 0.0f, 0.0f, 500.0f };
}
#endif
static __forceinline long notifications_kill_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)game_tick_rate() + k_kill_notification_rounding);
}

static __forceinline bool notifications_kill_use_shared_life(e_game_team team)
{
    bool result = false;
    if (::game_engine_is_team_active(team) && ((s_game_engine_globals *)game_engine_globals)->shared_team_lives[team] > 0)
    {
        result = true;
        ((s_game_engine_globals *)game_engine_globals)->shared_team_lives[team]--;
        simulation_action_game_engine_globals_update(FLAG(_simulation_game_engine_update_team_shared_lives_bit));
    }
    return result;
}

static __forceinline void notifications_kill_apply_penalties(long killer, long victim, player_datum *victim_player)
{
    if (killer != -1)
    {
        bool enemy = game_engine_team_is_enemy((e_game_team)notifications_kill_player_get(killer)->configuration.host.team_index,
            (e_game_team)victim_player->configuration.host.team_index);
        if (killer == victim)
        {
            const c_game_variant *variant = (const c_game_variant *)notifications_current_game_variant();
            victim_player->respawn_penalty += notifications_kill_seconds_to_ticks_round((float)variant->suicide_penalty_seconds);
        }
        else if (!enemy && !victim_player->respawn_timer)
        {
            player_datum *killer_player = notifications_kill_player_get(killer);
            const c_game_variant *variant = (const c_game_variant *)notifications_current_game_variant();
            killer_player->respawn_penalty += notifications_kill_seconds_to_ticks_round((float)variant->betrayal_penalty_seconds);
        }
    }
}

// @address 0x286ec0 game_engine_player_killed
extern "C" void game_engine_player_killed(long killing_player_index,
    long killing_object_index,
    long dead_player_index,
    bool friendly_fire,
    unsigned char damage_reporting_info,
    bool killer_did_death_blow)
{
    if (!game_engine_get())
        return;
    short victim_absolute_index = (short)dead_player_index;
    player_datum *victim_player = notifications_kill_player_get(dead_player_index);
    long killer_streak = 0;
    long damage_type = damage_reporting_info >> 2;
    long damage_flags = damage_reporting_info & 3;
    long damage_class = 0;
    if ((unsigned long)damage_type <= _damage_reporting_type_elephant_turret)
        damage_class = ((const long *)g_game_results_damage_type_descriptions)[damage_type];
    long message = -1;
    c_flags<e_game_engine_kill_flags, long, 24> kill_flags;
    kill_flags.clear();
    victim_player->time_of_death = notifications_kill_elapsed();
    notifications_kill_apply_penalties(killing_player_index, dead_player_index, victim_player);
    if (tls_game_globals()->options.game_mode == _game_mode_multiplayer &&
        !notifications_game_is_predicted() &&
        game_engine_in_round() &&
        victim_player->remaining_lives != -1)
    {
        victim_player->remaining_lives = (short)MAX(victim_player->remaining_lives - 1, 0);
        if (victim_player->remaining_lives == 0 && game_engine_has_teams())
        {
            if (notifications_kill_use_shared_life((e_game_team)victim_player->configuration.host.team_index))
                ++victim_player->remaining_lives;
        }
        simulation_action_game_engine_player_update(victim_absolute_index, FLAG(_simulation_game_engine_player_update_lives_remaining_bit));
    }
    game_engine_setup_player_for_respawn(dead_player_index);
    if (damage_type != _damage_reporting_type_teleporter)
    {
        if (victim_player->flags & FLAG(_player_left_game_bit))
            message = _game_engine_general_event_player_quit;
        else if (killing_player_index == -1)
        {
            if (damage_type == _damage_reporting_type_falling_damage) message = _game_engine_general_event_killed_by_falling;
            else if (damage_type != _damage_reporting_type_bomb_explosion) message = _game_engine_general_event_killed_by_unknown;
        }
        else if (killing_player_index == dead_player_index)
            message = damage_type == _damage_reporting_type_falling_damage ? _game_engine_general_event_killed_by_falling : _game_engine_general_event_suicide;
        else if (friendly_fire)
            message = _game_engine_general_event_kill_teammate;
        else
        {
            if (damage_class == 3)
            {
                kill_flags.set(_game_engine_special_kill_melee_bit, true);
                if (damage_flags == 2)
                {
                    message = _game_engine_general_event_kill_stealth_melee;
                    kill_flags.set(_game_engine_special_kill_assassination_bit, true);
                }
                else
                    message = _game_engine_general_event_kill_melee;
            }
            else if (damage_type == _damage_reporting_type_collision_damage || damage_flags == 3)
            {
                message = _game_engine_general_event_kill_collision;
                kill_flags.set(_game_engine_special_kill_collision_bit, true);
            }
            else if (damage_class == 4 && damage_flags == 2)
            {
                message = _game_engine_general_event_kill_sticky_grenade;
                kill_flags.set(_game_engine_special_kill_sticky_grenade_bit, true);
            }
            else if (damage_flags == 1 && (damage_type == _damage_reporting_type_sniper_rifle || damage_type == _damage_reporting_type_beam_rifle))
                message = _game_engine_general_event_kill_sniper;
            else if (damage_type == _damage_reporting_type_flame_thrower || damage_type == _damage_reporting_type_firebomb_grenade)
                message = _game_engine_general_event_kill_flame;
            else if (damage_type == _damage_reporting_type_spartan_laser)
                message = _game_engine_general_event_kill_spartanlaser;
            else
                message = _game_engine_general_event_kill;
            kill_flags.set(_game_engine_special_kill_headshot_bit, damage_flags == 1);
            if (!game_engine_are_players_tied() && game_engine_get_player_place(dead_player_index) == 0)
                kill_flags.set(_game_engine_special_kill_leader_killed_bit, true);
            if (game_engine_has_teams())
            {
                e_game_team team = (e_game_team)victim_player->configuration.host.team_index;
                if (::game_engine_is_team_active(team) && game_engine_teams_get_number_of_players_alive(team) == 1)
                    kill_flags.set(_game_engine_special_kill_team_elimination_bit, true);
            }
            if (!game_engine_has_teams())
            {
                long count = 0;
                c_player_with_unit_iterator iterator;
                iterator.iterator.data = tls_player_data();
                iterator.iterator.absolute_index = -1;
                iterator.iterator.index = -1;
                while (iterator.next())
                    ++count;
                if (count == 2) kill_flags.set(_game_engine_special_kill_ffa_elimination_bit, true);
            }
        }
    }
    long override_message = game_engine_get()->player_killed_player_get_kill_message(killing_player_index, dead_player_index, friendly_fire);
    if (override_message != -1)
        message = override_message;
    if (killing_player_index != -1 && killing_player_index != dead_player_index && !friendly_fire)
    {
        long absolute_killer = datum_index_to_absolute_index(killing_player_index);
        c_game_statborg *statborg = game_engine_get_statborg();
        const s_game_statborg_player_stats *killer_stats = &statborg->players[absolute_killer];
        const s_game_statborg_player_stats *victim_stats = &statborg->players[datum_index_to_absolute_index(dead_player_index)];
        long multiple = killer_stats->multiple_kills;
        long streak = killer_stats->kills_in_a_row;
        long team_streak = (short)killer_stats->team_kills_in_a_row;
        long sniper = killer_stats->sniper_kills_in_a_row;
        long shotgun = killer_stats->shotgun_kills_in_a_row;
        long sword = killer_stats->sword_kills_in_a_row;
        long vehicle = killer_stats->vehicle_kills_in_a_row;
        bool ended_streak = victim_stats->kills_in_a_row >= 5 || victim_stats->sniper_kills_in_a_row >= 5 ||
            victim_stats->shotgun_kills_in_a_row >= 5 || victim_stats->sword_kills_in_a_row >= 5 || victim_stats->vehicle_kills_in_a_row >= 5;
        killer_streak = streak;
        if (multiple == 10) ::game_engine_award_medal(_game_results_medal_multiple_kill_10, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 9) ::game_engine_award_medal(_game_results_medal_multiple_kill_9, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 8) ::game_engine_award_medal(_game_results_medal_multiple_kill_8, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 7) ::game_engine_award_medal(_game_results_medal_multiple_kill_7, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 6) ::game_engine_award_medal(_game_results_medal_multiple_kill_6, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 5) ::game_engine_award_medal(_game_results_medal_multiple_kill_5, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 4) ::game_engine_award_medal(_game_results_medal_multiple_kill_4, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 3) ::game_engine_award_medal(_game_results_medal_multiple_kill_3, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (multiple == 2) ::game_engine_award_medal(_game_results_medal_multiple_kill_2, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (streak == 5) ::game_engine_award_medal(_game_results_medal_5_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (streak == 10) ::game_engine_award_medal(_game_results_medal_10_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (streak == 15) ::game_engine_award_medal(_game_results_medal_15_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (streak == 20) ::game_engine_award_medal(_game_results_medal_20_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (streak == 25) ::game_engine_award_medal(_game_results_medal_25_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (streak == 30) ::game_engine_award_medal(_game_results_medal_30_kills_in_a_row, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (sniper == 5) ::game_engine_award_medal(_game_results_medal_sniper_kill_5, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (sniper == 10) ::game_engine_award_medal(_game_results_medal_sniper_kill_10, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (shotgun == 5) ::game_engine_award_medal(_game_results_medal_shotgun_kill_5, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (shotgun == 10) ::game_engine_award_medal(_game_results_medal_shotgun_kill_10, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (sword == 5) ::game_engine_award_medal(_game_results_medal_sword_kill_5, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (sword == 10) ::game_engine_award_medal(_game_results_medal_sword_kill_10, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (vehicle == 5) ::game_engine_award_medal(_game_results_medal_collision_kill_5, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        else if (vehicle == 10) ::game_engine_award_medal(_game_results_medal_collision_kill_10, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (team_streak >= 4 && game_engine_has_teams())
        {
            e_game_team team = (e_game_team)victim_player->configuration.host.team_index;
            if (::game_engine_is_team_active(team) && game_engine_teams_get_number_of_players_alive(team) <= 1)
                ::game_engine_award_medal(_game_results_medal_extermination, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        }
        if (damage_flags == 0 || damage_flags == 1)
        {
            switch (damage_type)
            {
            case _damage_reporting_type_sniper_rifle: case _damage_reporting_type_beam_rifle:
                if (damage_flags == 1) ::game_engine_award_medal(_game_results_medal_sniper_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
                break;
            case _damage_reporting_type_flame_thrower:
            case _damage_reporting_type_firebomb_grenade:
                ::game_engine_award_medal(_game_results_medal_flame_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
                break;
            case _damage_reporting_type_spartan_laser:
                ::game_engine_award_medal(_game_results_medal_spartanlaser_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
                break;
            }
        }
        if (victim_player->unit_index != -1)
        {
            object_header_datum *headers = ((object_header_datum *)tls_object_header_data()->data);
            object_header_datum *unit_header = &headers[datum_index_to_absolute_index(victim_player->unit_index)];
            if (unit_header->type == _object_type_biped)
            {
                unit_datum *unit = (unit_datum *)unit_header->datum;
                long weapon_index = notifications_kill_inventory_weapon(unit, unit->unit.current_weapon_index);
                if (weapon_index != -1)
                {
                    object_header_datum *weapon_header = &headers[datum_index_to_absolute_index(weapon_index)];
                    if (weapon_header->type == _object_type_weapon)
                    {
                        weapon_definition *definition =
                            (weapon_definition *)global_tag_instances[datum_index_to_absolute_index(weapon_header->datum->definition_index)]
                                .definition;
                        bool action = notifications_kill_unit_is_action(unit_header);
                        if (definition->weapon_class_name == _string_id_global__sword && action && damage_type != _damage_reporting_type_energy_blade)
                        { ::game_engine_award_medal(_game_results_medal_shotgun_kill_sword,
                            absolute_killer,
                            killing_player_index,
                            dead_player_index,
                            (int *)((int *)&kill_flags)); message = _game_engine_general_event_shotgun_kill_sword; }
                    }
                }
            }
        }
        if (damage_type == _damage_reporting_type_collision_damage || damage_flags == 3)
            ::game_engine_award_medal(_game_results_medal_vehicle_impact_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (damage_class == 4 && damage_flags == 2)
            ::game_engine_award_medal(_game_results_medal_stickygrenade_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        player_datum *killer_player = notifications_kill_player_get(killing_player_index);
        if (killer_player->unit_index == -1)
        {
            if ((float)killer_player->dead_timer * game_tick_length() > k_kill_notification_airborne_time && killer_did_death_blow)
            { ::game_engine_award_medal(_game_results_medal_deadplayer_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags)); message = _game_engine_general_event_kill_deadplayer; }
        }
        else if (game_engine_has_teams())
        {
            unit_datum *unit = notifications_kill_object_get(killer_player->unit_index);
            long parent = unit->object.parent_object_index;
            if (parent != -1 && (unsigned short)unit->unit.parent_seat_index != 0xffff)
            {
                short seat = unit->unit.parent_seat_index;
                long unit_index = killer_player->unit_index;
                long root;
                do { root = unit_index; unit_index = notifications_kill_object_get(root)->object.parent_object_index; } while (unit_index != -1);
                if (!unit_seat_test_flag(parent, (short)seat, _unit_seat_is_driver_bit) || root != parent)
                {
                    short driver_seat = ::unit_get_driver_seat(root);
                    if (driver_seat != -1)
                    {
                        long driver_index = unit_seat_get_occupant(root, driver_seat);
                        object_header_datum *headers = ((object_header_datum *)tls_object_header_data()->data);
                        if (driver_index != -1 && ((1 << headers[datum_index_to_absolute_index(driver_index)].type) & _object_mask_unit))
                        {
                            unit_datum *driver = (unit_datum *)headers[datum_index_to_absolute_index(driver_index)].datum;
                            long player_index = driver->unit.player_index;
                            if (player_index != -1 && (unsigned long)(datum_index_to_absolute_index(player_index)) <= 15 &&
                                !game_engine_team_is_enemy((e_game_team)killer_player->configuration.host.team_index,
                                    (e_game_team)notifications_kill_player_get(datum_index_to_absolute_index(player_index))->configuration.host.team_index))
                            {
                                ::game_engine_award_medal(_game_results_medal_driver_assist_gunner,
                                    datum_index_to_absolute_index(player_index),
                                    driver->unit.player_index,
                                    killing_player_index,
                                    (int *)((int *)&kill_flags));
                                if (!notifications_game_is_predicted())
                                {
                                    s_game_engine_event_data event;
                                    notifications_event_initialize(_game_engine_event_type_general, _game_engine_general_event_driver_assist_gunner, &event);
                                    notifications_event_set_cause(driver->unit.player_index, &event);
                                    event.effect_player_index = killing_player_index;
                                    event.effect_team_index = (e_game_team)notifications_kill_player_get(killing_player_index)->configuration.host.team_index;
                                    game_engine_send_event(&event);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (ended_streak)
            ::game_engine_award_medal(_game_results_medal_player_kill_spreeplayer, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        if (damage_class == 3)
        {
            if (kill_flags.test(_game_engine_special_kill_assassination_bit))
                ::game_engine_award_medal(_game_results_medal_bashbehind_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
            else
                ::game_engine_award_medal(_game_results_medal_bash_kill, absolute_killer, killing_player_index, dead_player_index, (int *)((int *)&kill_flags));
        }
    }
    if (!notifications_game_is_predicted() && message != -1)
    {
        s_game_engine_event_data event;
        notifications_event_initialize(_game_engine_event_type_general, message, &event);
        if (killing_player_index != -1)
            notifications_event_set_cause(killing_player_index, &event);
        notifications_kill_event_effect(dead_player_index, &event);
        game_engine_send_event(&event);
    }
    game_engine_get()->player_killed_player(
        killing_player_index, killing_object_index, dead_player_index, friendly_fire, c_flags<e_game_engine_kill_flags, long, 24>(kill_flags.get_unsafe()), killer_streak);
}


static __forceinline void *notifications_datum_try_and_get(const s_data_array *data, long datum_index)
{
    void *result = 0;
    if (datum_index != -1) {
        long absolute_index = datum_index & 0xffff;
        if (absolute_index < data->count) {
            short *datum = (short *)(data->data + data->size * absolute_index);
            long identifier = *datum;
            if (identifier != 0 && identifier == (datum_index >> 16))
                result = datum;
        }
    }
    return result;
}

// @address 0x286d90 ?game_engine_player_damaged_player@@YAXJJJ_N@Z
void game_engine_player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire)
{
    if (notifications_datum_try_and_get(tls_player_data(), killing_player_index) == 0)
        killing_player_index = -1;
    if (notifications_datum_try_and_get(tls_player_data(), dead_player_index) == 0)
        dead_player_index = -1;
    else
        game_engine_set_player_waypoint_action(dead_player_index, _player_navpoint_action_taking_damage);
    if (game_engine_get() != 0 && dead_player_index != -1)
    {
        const c_game_engine *engine = current_game_engine();
        engine->player_damaged_player(killing_player_index, killing_object_index, dead_player_index, friendly_fire);
    }
}
