// networkinglibxbox/simulation_players.obj: from the records 0xa5428 0x3bde18 0x410250 0x4102e0 0x410348 0x410480 0x410560 0x4107e0 0x4108d0 0x410a78 0x410b68 0x410fa0
// @flags /TP /O2 /Oc
#include "memory/data_types.h"
// @address 0x426e50 simulation_player_collection_build
// @address 0x426f88 ?simulation_player_collection_get_in_game_mask@@YAKPBUs_player_collection@@@Z
// @address 0x4272e8 simulation_player_update_apply_left_game
// @address 0x4273d8 simulation_player_update_apply_swap
// @address 0x427aa8 ?simulation_player_update_apply_configuration@@YA_NPBUsimulation_player_update@@@Z
#include <string.h>
#include "game/game_time_types.h"
#include "game/game_time_access.h"
#include "game/players.h"
#include "simulation/simulation_players.h"
#include "memory/data.h"
#include "game/player_types.h"
#include "simulation/game_interface/simulation_game_interface.h"
#include "game/player_types.h"
#include "simulation/simulation_players_types.h"
#include "memory/tls_globals.h"
#include "game/game_globals_storage.h"


#include "simulation/simulation_players_types.h"
#include "networking/replication/replication_motion.h"
#include "simulation/simulation_world_types.h"
#include "simulation/simulation_distributed_view.h"
#include "game/players_globals.h"
#include "simulation/simulation_view.h"
#include "networking/replication/replication_encoding.h"

struct s_game_state;
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "game/player_configuration.h"
#include "game/game_engine_base_variant.h"
namespace {
static __forceinline bool simulation_players_is_authority(const c_simulation_world *world)
{
    return !(world->m_world_type == _simulation_world_type_synchronous_game_client || world->m_world_type == _simulation_world_type_synchronous_playback_client || world->m_world_type == _simulation_world_type_distributed_client);
}
static __forceinline c_simulation_view *simulation_players_get_authority_view(const c_simulation_world *world)
{
    c_simulation_view *view = 0;
    s_simulation_world_view_iterator iterator;
    iterator.view_type_mask = 10;
    iterator.next_world_view_index = 0;
    world->iterator_next(&iterator, &view);
    return view;
}
}

// @address 0xb5208 ?generate_action@c_simulation_player@@QAA_NPAUplayer_action@@PAK@Z
bool c_simulation_player::generate_action(player_action *action, unsigned long *action_test_flags)
{
    bool result = false;
    switch (m_player_type) {
    case _simulation_player_type_remote_predicted:
    case _simulation_player_type_remote_replicated: {
        c_simulation_view *view;
        if (simulation_players_is_authority(m_world))
            view = m_world->get_client_view_by_machine_identifier(&m_player_machine_identifier);
        else
            view = simulation_players_get_authority_view(m_world);
        if (view) {
            c_replication_control_view *control = &view->m_distributed_view->m_control_view;
            if (control) {
                s_player_motion motion;
                if (control->retrieve_motion(m_player_index, &motion)) {
                    player_action simulated_action;
                    simulation_game_reconstruct_simulated_action(&motion, &simulated_action);
                    m_current_action = simulated_action;
                    m_action_test_flags = 0;
                    m_current_action_time = game_time_get();
                }
            }
        }
        break;
    }
    default:
        break;
    }
    if (m_player_type != _simulation_player_type_local_zombie && m_current_action_time != -1) {
        float timeout = g_network_configuration.simulation_action_persist_time;
        if (game_ticks_to_seconds((float)(game_time_get() - m_current_action_time)) < timeout &&
            player_action_valid(&m_current_action))
        {
            *action = m_current_action;
            *action_test_flags = m_action_test_flags;
            result = true;
        }
    }
    return result;
}

bool c_simulation_player::generate_prediction(s_player_prediction *prediction)
{
    bool result = false;
    long control_index = m_player_index;
    if (m_player_type == _simulation_player_type_remote_predicted)
    {
        c_simulation_view *view = m_world->get_client_view_by_machine_identifier(&m_player_machine_identifier);
        if (view)
        {
            c_replication_control_view *control = &view->m_distributed_view->m_control_view;
            if (control && control->retrieve_prediction(control_index, prediction))
                result = player_prediction_valid(prediction);
        }
    }
    return result;
}

// @address 0x426d58 ?build_motion_data@c_simulation_player@@QBA_NPBUplayer_action@@_NPAUs_player_motion@@@Z
bool c_simulation_player::build_motion_data(const player_action *action, bool sending_to_authority, s_player_motion *motion) const
{
    player_datum *datum = (player_datum *)(tls_player_data()->data + 0x370 * (unsigned short)m_player_datum_index);
    simulation_game_build_motion_data_from_action(action, datum->unit_index, motion);
    if (sending_to_authority)
        return true;
    return datum->unit_index != -1;
}

// @address 0x426de8 ?simulation_player_collection_clear@@YAXPAUs_player_collection@@@Z
void simulation_player_collection_clear(s_player_collection *collection)
{
    memset(collection, 0, sizeof(*collection));
    for (long player_index = 0; player_index < 16; player_index++) {
        s_player_collection_player *player = &collection->players[player_index];
        player->left_game = false;
        player->left_game_time = -1;
        player->controller_index = -1;
        player->user_index = -1;
    }
}

void simulation_player_collection_build(s_player_collection *collection)
{
    c_data_iterator<player_datum> it;
    it.begin(tls_player_data());
    while (it.next()) {
        int absolute_index = (unsigned short)it.get_index();
        player_datum *player = it.get_datum();
        s_player_collection_player *entry = &collection->players[absolute_index];
        collection->player_valid_mask |= 1 << absolute_index;
        entry->identifier = player->player_identifier;
        if (player->flags & FLAG(_player_left_game_bit)) {
            entry->left_game = true;
            entry->left_game_time = player->left_game_time;
            memset(&entry->machine_identifier, 0, sizeof(entry->machine_identifier));
            entry->controller_index = -1;
            entry->user_index = -1;
        } else {
            entry->left_game = false;
            entry->left_game_time = -1;
            entry->machine_identifier = player->machine_identifier;
            entry->controller_index = player->machine_controller_index;
            entry->user_index = player->machine_user_index;
            entry->configuration_data = player->desired_configuration;
        }
    }
}

unsigned long simulation_player_collection_get_in_game_mask(const s_player_collection *collection)
{
    unsigned long in_game_mask = 0;
    unsigned long valid_mask = collection->player_valid_mask;
    for (long player_index = 0; player_index < 16; player_index++) {
        if (valid_mask & (1 << player_index)) {
            if (!collection->players[player_index].left_game)
                in_game_mask |= 1 << player_index;
            else
                in_game_mask &= ~(1 << player_index);
        }
    }
    return in_game_mask;
}

// @address 0x427068 ?simulation_player_collection_apply_update@@YAXPAUs_player_collection@@PBUsimulation_player_update@@@Z
void simulation_player_collection_apply_update(s_player_collection *collection, const simulation_player_update *player_update)
{
    s_player_collection_player *player = &collection->players[player_update->player_index];
    switch (player_update->update_type) {
    case _simulation_player_update_type_left_game:
        player->left_game = true;
        player->left_game_time = game_time_get();
        memset(&player->machine_identifier, 0, sizeof(player->machine_identifier));
        player->user_index = -1;
        player->controller_index = -1;
        break;
    case _simulation_player_update_type_swap: {
        s_player_collection_player *swap_player = &collection->players[player_update->swap_player_index];
        bool player1_valid = (collection->player_valid_mask & (1 << player_update->player_index)) != 0;
        bool player2_valid = (collection->player_valid_mask & (1 << player_update->swap_player_index)) != 0;
        bool player1_left_game = player->left_game;
        bool player2_left_game = swap_player->left_game;
        long player1_left_game_time = player->left_game_time;
        long player2_left_game_time = swap_player->left_game_time;
        if (player2_valid)
            collection->player_valid_mask |= 1 << player_update->player_index;
        else
            collection->player_valid_mask &= ~(1 << player_update->player_index);
        player->identifier = player_update->swap_player_identifier;
        player->left_game = player2_left_game;
        player->left_game_time = player2_left_game_time;
        if (player1_valid)
            collection->player_valid_mask |= 1 << player_update->swap_player_index;
        else
            collection->player_valid_mask &= ~(1 << player_update->swap_player_index);
        swap_player->identifier = player_update->player_identifier;
        swap_player->left_game = player1_left_game;
        swap_player->left_game_time = player1_left_game_time;
        break;
    }
    case _simulation_player_update_type_remove:
        collection->player_valid_mask &= ~(1 << player_update->player_index);
        memset(&player->identifier, 0, sizeof(player->identifier));
        player->left_game = false;
        player->left_game_time = -1;
        break;
    case _simulation_player_update_type_added:
        if (collection->player_valid_mask & (1 << player_update->player_index)) {
            player->left_game = false;
            player->left_game_time = -1;
        } else {
            collection->player_valid_mask |= 1 << player_update->player_index;
            player->identifier = player_update->player_identifier;
            if (player_update->player_left_game) {
                player->left_game = true;
                player->left_game_time = game_time_get();
            }
        }
        player->machine_identifier = player_update->machine_identifier;
        player->user_index = player_update->user_index;
        player->controller_index = player_update->controller_index;
        player->configuration_data = player_update->player_data;
        break;
    case _simulation_player_update_type_configuration:
        player->configuration_data = player_update->player_data;
        break;
    default:
        // match: 0x427068: unreachable hint omits dead branch check
        __assume(0);
    }
}

namespace {
static __forceinline player_datum *simulation_player_update_datum_try_get(long absolute_index)
{
    player_datum *result = 0;
    s_data_array *array = tls_player_data();
    if (absolute_index != -1 && absolute_index >= 0 && absolute_index < array->count) {
        player_datum *datum = (player_datum *)(array->data + array->size * absolute_index);
        if (datum->identifier != 0)
            result = datum;
    }
    return result;
}
}

bool simulation_player_update_apply_left_game(const simulation_player_update *player_update)
{
    long index = player_update->player_index;
    s_data_array *array = tls_player_data();
    player_datum *datum = 0;
    if (index != -1 && index >= 0 && index < array->count) {
        player_datum *candidate = (player_datum *)(array->data + array->size * index);
        if (candidate->identifier != 0) datum = candidate;
    }
    bool result = false;
    if (datum != 0) {
        if (memcmp(datum->player_identifier.identifier, &player_update->player_identifier, sizeof(datum->player_identifier.identifier)) == 0 && !(datum->flags & FLAG(_player_left_game_bit))) {
            long identifier = -1;
            if (index != -1)
                identifier = (*(unsigned short *)(array->data + array->size * index) << 16) | index;
            ::player_leave_game_internal(identifier);
            result = true;
        }
    }
    return result;
}

bool simulation_player_update_apply_swap(const simulation_player_update *player_update)
{
    player_datum *player = simulation_player_update_datum_try_get(player_update->player_index);
    player_datum *swap_player = simulation_player_update_datum_try_get(player_update->swap_player_index);
    bool success = false;
    if (player || swap_player) {
        if ((!player || (player->flags & FLAG(_player_left_game_bit))) && (!swap_player || (swap_player->flags & FLAG(_player_left_game_bit)))) {
            s_player_identifier identifier;
            s_player_identifier swap_identifier;
            if (player)
                identifier = player->player_identifier;
            else
                memset(&identifier, 0, sizeof(identifier));
            if (swap_player)
                swap_identifier = swap_player->player_identifier;
            else
                memset(&swap_identifier, 0, sizeof(swap_identifier));
            if (memcmp(&identifier, &player_update->player_identifier, sizeof(identifier)) == 0 &&
                memcmp(&swap_identifier, &player_update->swap_player_identifier, sizeof(swap_identifier)) == 0)
            {
                player_swap(player_update->player_index, player_update->swap_player_index);
                success = true;
            }
        }
    }
    return success;
}


// @address 0x427580 ?simulation_player_update_apply_remove@@YA_NPBUsimulation_player_update@@@Z
bool simulation_player_update_apply_remove(const simulation_player_update *player_update)
{
    long index = player_update->player_index;
    s_data_array *array = tls_player_data();
    player_datum *datum = 0;
    if (index != -1 && index >= 0 && index < array->count) {
        player_datum *candidate = (player_datum *)(array->data + array->size * index);
        if (candidate->identifier != 0) datum = candidate;
    }
    bool result = false;
    if (datum != 0) {
        if (memcmp(datum->player_identifier.identifier, &player_update->player_identifier, sizeof(datum->player_identifier.identifier)) == 0 && (datum->flags & FLAG(_player_left_game_bit))) {
            long player_index = -1;
            if (index != -1)
                player_index = (*(unsigned short *)(array->data + array->size * index) << 16) | index;
            player_delete(player_index);
            result = true;
        }
    }
    return result;
}


// @address 0x427670 ?simulation_player_update_apply_added@@YA_NPBUsimulation_player_update@@@Z
bool simulation_player_update_apply_added(const simulation_player_update *player_update)
{
    player_datum *player = simulation_player_update_datum_try_get(player_update->player_index);
    bool success = false;
    bool valid = false;
    long machine_index = -1;
    if (player_update->player_left_game ||
        (player_update->user_index >= 0 && player_update->user_index < 4 && player_update->controller_index >= 0 && player_update->controller_index < k_number_of_controllers))
        valid = true;
    if (valid && !player_update->player_left_game) {
        players_global_data *machine_globals = tls_players_globals();
        unsigned long machine_valid_mask = machine_globals->machine_valid_mask;
        s_machine_identifier machine_identifiers[16];
        memcpy(machine_identifiers, machine_globals->machine_identifiers, sizeof(machine_identifiers));
        for (long index = 0; index < 16; index++) {
            if ((machine_valid_mask & (1 << index)) != 0 &&
                memcmp(&player_update->machine_identifier, &machine_identifiers[index], sizeof(s_machine_identifier)) == 0)
            {
                machine_index = index;
                break;
            }
        }
        if (machine_index == -1)
            valid = false;
    }
    if (valid) {
        c_data_iterator<player_datum> iterator;
        iterator.begin(tls_player_data());
        while (iterator.next()) {
            if ((short)iterator.get_index() != player_update->player_index &&
                memcmp(&iterator.get_datum()->player_identifier, &player_update->player_identifier, sizeof(s_player_identifier)) == 0)
            {
                valid = false;
                break;
            }
        }
    }
    if (valid && !player_update->player_left_game) {
        c_data_iterator<player_datum> iterator;
        iterator.begin(tls_player_data());
        while (iterator.next()) {
            player_datum *datum = iterator.get_datum();
            if ((short)datum->machine_index == machine_index && (short)iterator.get_index() != player_update->player_index) {
                if (datum->machine_user_index == player_update->user_index || datum->machine_controller_index == player_update->controller_index) {
                    valid = false;
                    break;
                }
            }
        }
    }
    if (valid) {
        game_globals_storage *game_globals = tls_game_globals();
        game_player_options options;
        memset(&options, 0, sizeof(options));
        options.valid = true;
        options.player_left_game = player_update->player_left_game;
        if (!player_update->player_left_game) {
            options.machine_identifier = player_update->machine_identifier;
            options.user_index = (short)player_update->user_index;
            options.controller_index = player_update->controller_index;
        } else {
            options.user_index = -1;
            options.controller_index = -1;
        }
        options.player_identifier = player_update->player_identifier;
        memcpy(&options.configuration_data, &player_update->player_data, sizeof(options.configuration_data));
        if (game_globals->options.multiplayer_variant.flags & FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit)) {
            if (options.configuration_data.host.team_index > _multiplayer_team_first) {
                if (options.configuration_data.host.team_index >= _multiplayer_team_last)
                    options.configuration_data.host.team_index = _multiplayer_team_last;
            } else {
                options.configuration_data.host.team_index = _multiplayer_team_first;
            }
        } else {
            options.configuration_data.host.team_index = player_update->player_index;
        }
        if (!player) {
            if (player_new(player_update->player_index, &options, player_update->player_joined_in_progress) != -1)
                success = true;
        } else if (memcmp(&player->player_identifier, &options.player_identifier, sizeof(s_player_identifier)) == 0 && (player->flags & FLAG(_player_left_game_bit))) {
            s_data_array *players = tls_player_data();
            long player_index = -1;
            if (player_update->player_index != -1)
                player_index = (((player_datum *)(players->data + players->size * player_update->player_index))->identifier << 16) | player_update->player_index;
            player_rejoined_game(player_index, &options, player_update->player_joined_in_progress);
            success = true;
        }
    }
    return success;
}
extern "C" {
}

bool simulation_player_update_apply_configuration(const simulation_player_update *player_update)
{
    long index = player_update->player_index;
    s_data_array *array = tls_player_data();
    player_datum *datum = 0;
    if (index != -1 && index >= 0 && index < array->count) {
        player_datum *candidate = (player_datum *)(array->data + array->size * index);
        if (candidate->identifier != 0) datum = candidate;
    }
    bool result = false;
    if (datum != 0) {
        if (memcmp(datum->player_identifier.identifier, &player_update->player_identifier, sizeof(datum->player_identifier.identifier)) == 0) {
            long identifier = -1;
            if (index != -1)
                identifier = (*(unsigned short *)(array->data + array->size * index) << 16) | index;
            ::player_set_configuration(identifier, &player_update->player_data);
            result = true;
        }
    }
    return result;
}

// @address 0x3d4350 ?distributed_authority_dispatch_player_actions@c_simulation_world@@AAAXKPBUplayer_action@@@Z
void c_simulation_world::distributed_authority_dispatch_player_actions(unsigned long player_valid_mask, const player_action *player_actions)
{
    for (long player_index = 0; player_index < 16; player_index++) {
        c_simulation_player *player = &m_players[player_index];
        if (player->m_player_index == -1 || (player_valid_mask & (1 << player_index)) == 0)
            continue;
        s_player_motion motion;
        if (!((c_simulation_player *)player)->build_motion_data(&player_actions[player_index], false, &motion))
            continue;
        long control_index = m_players[player_index].m_player_index;
        s_machine_identifier machine_identifier;
        memcpy(&machine_identifier, &player->m_player_machine_identifier, sizeof(machine_identifier));
        s_simulation_world_view_iterator iterator;
        iterator.view_type_mask = 16;
        iterator.next_world_view_index = 0;
        c_simulation_view *view;
        while (iterator_next(&iterator, &view)) {
            s_machine_identifier view_machine_identifier;
            memcpy(&view_machine_identifier, &view->m_remote_machine_identifier, sizeof(view_machine_identifier));
            if (memcmp(&view_machine_identifier, &machine_identifier, sizeof(machine_identifier)) != 0) {
                c_replication_control_view *control = &((c_simulation_distributed_view *)view->m_distributed_view)->m_control_view;
                if (control != 0) {
                    control->send_motion(control_index, &motion);
                }
            }
        }
    }
}
