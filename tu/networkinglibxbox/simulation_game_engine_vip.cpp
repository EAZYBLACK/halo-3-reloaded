// networkinglibxbox/simulation_game_engine_vip.obj: from the records 0x4297b0 0x4297c0 0x4297d0 0x429878 0x429900 0x429a88
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/simulation/simulation_entity_definition.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "simulation/simulation_priority.h"
#include "memory/bitstream.h"
#include "cseries/cseries.h"
#include "simulation/simulation_entity_types.h"
// @address 0x440540 ?update_minimum_required_bits@c_simulation_vip_engine_globals_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
// @address 0x195930 ?csnzprintf@@YAPADPADIPBDZZ
// @address 0x452c28 ?global_update_decode@c_simulation_game_engine_globals_definition@@SA_NPAKPAUs_game_engine_state_data@@PAVc_bitstream@@@Z
// @address 0x45da60 ?make_room_for_update@c_entity_update_encode_helper@@QAA_NPAVc_bitstream@@JJJK@Z
// @address 0x45dad0 ?write_component_header@c_entity_update_encode_helper@@QAA_NJPBD@Z
// @address 0x45db58 ?finish_component@c_entity_update_encode_helper@@QAAXXZ


#include "game/game_types.h"
#include "simulation/game_interface/simulation_game_engine_vip.h"

// @address 0x440518 ?entity_type_name@c_simulation_vip_engine_globals_definition@@UAAPBDXZ
const char *c_simulation_vip_engine_globals_definition::entity_type_name() {
    return "vip-engine-globals";
}
// @address 0x440530 ?initial_update_mask@c_simulation_vip_engine_globals_definition@@UAAKXZ
unsigned long c_simulation_vip_engine_globals_definition::initial_update_mask() {
    return 0x1fffffff;
}
long c_simulation_vip_engine_globals_definition::update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data) {
    unsigned int flags = update_data->update_mask;
    long minimum_bits = global_update_minimum_required_bits(update_data) + 23;
    for (e_multiplayer_team_designator team = _multiplayer_team_designator_first;
        team < _multiplayer_team_designator_neutral; team = (e_multiplayer_team_designator)(team + 1)) {
        if ((flags & (1 << (team + 6))) != 0) {
            long team_bits = 34;
            minimum_bits = team_bits > minimum_bits ? minimum_bits : team_bits;
        }
    }
    for (long player = 0; player < 12; ++player) {
        if ((flags & (1 << (player + 15))) != 0) {
            long player_bits = 37;
            minimum_bits = player_bits > minimum_bits ? minimum_bits : player_bits;
        }
    }
    if ((flags & FLAG(_simulation_vip_update_defending_team_index)) != 0) {
        long vip_bits = 33;
        minimum_bits = vip_bits > minimum_bits ? minimum_bits : vip_bits;
    }
    return minimum_bits;
}
// @address 0x440528 ?update_flag_count@c_simulation_vip_engine_globals_definition@@UAAJXZ
long c_simulation_vip_engine_globals_definition::update_flag_count() {
    return 29;
}

// @address 0x43fd28 ?entity_type@c_simulation_vip_engine_globals_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_vip_engine_globals_definition::entity_type()
{
    return _simulation_entity_type_vip_engine_globals;
}

// @address 0x413b40 ?state_data_size@c_simulation_vip_engine_globals_definition@@UAAJXZ
long c_simulation_vip_engine_globals_definition::state_data_size()
{
    return 76;
}

// @address 0x55a910 ?entity_state_lossy_compare@c_simulation_vip_engine_globals_definition@@UAA_NPAX0J@Z
bool c_simulation_vip_engine_globals_definition::entity_state_lossy_compare(void *, void *, long)
{
    return true;
}


// @address 0x4405e8 ?write_update_description_to_string@c_simulation_vip_engine_globals_definition@@UAAXPBUs_simulation_entity@@PBUs_entity_update_data@@JPAD@Z
void c_simulation_vip_engine_globals_definition::write_update_description_to_string(
    const s_simulation_entity *entity, const s_entity_update_data *update_data, long buffer_length, char *buffer)
{
    int period;
    float relevance;
    char name[1024];

    relevance = 0.0f;
    period = 0;
    global_update_write_description_to_string(update_data, sizeof(name), name);
    ::simulation_calculate_entity_update_priority(entity, update_data, &relevance, (long *)&period);
    csnzprintf(buffer, buffer_length, "vip update: %s relevance=%5.3f: period=%d", name, relevance, period);
}


// @address 0x485a0 k_vip_team_vip_component_name
// @address 0x485b4 k_vip_zone_data_component_name
// @address 0x485cc k_vip_defending_team_component_name
// @rdata 0x820485a0..0x820485e8
extern "C" {
const char k_vip_team_vip_component_name[20] = "vip-team-vip-exists";
const char k_vip_zone_data_component_name[24] = "vip-zone-data-exists";
const char k_vip_defending_team_component_name[28] = "vip-defending-team-exists";
}
// @rdata-end

// @address 0x485e8 ??_7c_simulation_vip_engine_globals_definition@@6B@
// @address 0x7dbea4 g_simulation_vip_engine_globals_definition
c_simulation_vip_engine_globals_definition g_simulation_vip_engine_globals_definition;


// @address 0x440670 ?entity_update_encode@c_simulation_vip_engine_globals_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_vip_engine_globals_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    const s_vip_engine_state_data *state = (const s_vip_engine_state_data *)state_data;
    bool result = false;
    unsigned long global_update_mask = update_mask & k_simulation_game_engine_update_mask;
    long global_maximum_bits = must_leave_space_bits + 23;
    if (global_update_encode(global_update_mask, update_mask_written,
        (const s_game_engine_state_data *)state, packet, global_maximum_bits))
    {
        c_entity_update_encode_helper helper;
        long first_component_index = 6;
        long component_count = 23;
        unsigned long vip_update_mask = update_mask & (((1i64 << component_count) - 1) << first_component_index);
        if (helper.make_room_for_update(packet, must_leave_space_bits, first_component_index,
            component_count, vip_update_mask))
        {
            for (long team = 0; team < 8; ++team)
            {
                if (helper.write_component_header(team + 6, k_vip_team_vip_component_name))
                    packet->write_integer("vip-team-vip", state->team_vip_absolute_player_index[team] + 1, 5);
                helper.finish_component();
            }
            for (long zone = 0; zone < 12; ++zone)
            {
                if (helper.write_component_header(zone + 15, k_vip_zone_data_component_name))
                    packet->write_integer("vip-zone-data", state->team_has_visited_zone[zone], 8);
                helper.finish_component();
            }
            if (helper.write_component_header(28, k_vip_defending_team_component_name))
                packet->write_integer("vip-defending-team", state->defending_team_index + 1, 4);
            helper.finish_component();
            helper.finish_update(update_mask_written);
            result = true;
        }
    }
    return result;
}

// @address 0x4407f8 ?entity_update_decode@c_simulation_vip_engine_globals_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_vip_engine_globals_definition::entity_update_decode(bool initial_update, unsigned long *update_mask, long state_data_size,
                 void *state_data, c_bitstream *packet, bool decode_for_network)
{
    s_vip_engine_state_data *state = (s_vip_engine_state_data *)state_data;
    unsigned long decoded_mask = 0;
    bool success = true;
    success = success && c_simulation_game_engine_globals_definition::global_update_decode(
        &decoded_mask, (s_game_engine_state_data *)state, packet);
    unsigned long mask = decoded_mask;
    for (long team = 0; team < 8; team++)
    {
        if (((c_bitstream *)(packet))->read_bool("vip-team-vip-exists"))
        {
            state->team_vip_absolute_player_index[team] = (short)(((c_bitstream *)(packet))->read_integer("vip-team-vip", 5) - 1);
            success = (success && state->team_vip_absolute_player_index[team] >= -1) ? (state->team_vip_absolute_player_index[team] < 16) : 0;
            mask |= 1 << (team + 6);
        }
    }
    for (long zone = 0; zone < 12; zone++)
    {
        if (((c_bitstream *)(packet))->read_bool("vip-zone-data-exists"))
        {
            state->team_has_visited_zone[zone] = (unsigned char)((c_bitstream *)(packet))->read_integer("vip-zone-data", 8);
            mask |= 1 << (zone + 15);
        }
    }
    if (((c_bitstream *)(packet))->read_bool("vip-defending-team-exists"))
    {
        state->defending_team_index = ((c_bitstream *)(packet))->read_integer("vip-defending-team", 4) - 1;
        success = success && state->defending_team_index >= -1 && state->defending_team_index < k_multiplayer_team_count;
        mask |= 1 << _simulation_vip_update_defending_team_index;
    }
    success = success && mask != 0;
    *update_mask = mask;
    return success;
}
