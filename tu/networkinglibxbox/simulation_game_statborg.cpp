// networkinglibxbox/simulation_game_statborg.obj: from the records 0x42b820 0x42b838 0x42b898 0x42b908 0x42b990 0x42ba10 0x42ba68 0x42bae0 0x42bb10 0x42bb90 0x42bc40 0x42bdd0 0x709ef8 0x70c7a8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/simulation/simulation_entity_definition.h"
#include "simulation/simulation_entity_types.h"
#include "memory/tls_globals.h"
#include "networking/simulation/simulation_entity_database.h"
#include "simulation/simulation_game_entity_definitions.h"
#include <string.h>
#include "simulation/simulation_priority.h"
#include "cseries/cseries.h"
#include "game/game_engine_default.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_list.h"
#include "simulation/game_interface/simulation_game_statborg.h"

class c_bitstream;

#include "simulation/game_interface/simulation_game_statborg_entity_definition.h"

#include "memory/bitstream.h"
struct s_simulation_game_statborg_data
{
    short stats[11];
    bool total_score_is_final_score;
};
struct s_simulation_game_statborg_state_data
{
    s_simulation_game_statborg_data player_data[16];
    s_simulation_game_statborg_data team_data[8];
    bool finalized;
};


// @address 0x48a80 ??_7c_simulation_game_statborg_entity_definition@@6B@
// @address 0x7200f8 ??__Eg_simulation_game_statborg_entity_definition@@YAXXZ
// @address 0x722a18 ??__Fg_simulation_game_statborg_entity_definition@@YAXXZ
// @address 0x7dbeb4 g_simulation_game_statborg_entity_definition
c_simulation_game_statborg_entity_definition g_simulation_game_statborg_entity_definition;

enum { k_statborg_baseline_size = 0x242 };

namespace
{
    static __forceinline c_game_engine *statborg_current_game_engine()
    {
        long index = ((s_game_engine_globals *)tls_game_engine_globals())->game_engine_index;
        if (index < 1)
            return 0;
        if (index > 10)
            return 0;
        return game_engines[index];
    }

    static __forceinline long game_engine_globals_get_statborg_gamestate_index()
    {
        long index = -1;
        if (statborg_current_game_engine())
            index = ((s_game_engine_globals *)tls_game_engine_globals())->statborg_gamestate_index;
        return index;
    }

    static __forceinline void game_engine_globals_set_statborg_gamestate_index(long gamestate_index)
    {
        ((s_game_engine_globals *)tls_game_engine_globals())->statborg_gamestate_index = gamestate_index;
    }

        static __forceinline void game_engine_globals_build_statborg_baseline(long state_data_size, void *state_data)
    {
        void *baseline = state_data;
        memset(baseline, 0, k_statborg_baseline_size);
    }
}

// @address 0x442590 ?entity_type_name@c_simulation_game_statborg_entity_definition@@UAAPBDXZ
const char *c_simulation_game_statborg_entity_definition::entity_type_name()
{
    return "game-engine-statborg";
}

// @address 0x4425a8 ?gameworld_attachment_valid@c_simulation_game_statborg_entity_definition@@UAA_NJ@Z
bool c_simulation_game_statborg_entity_definition::gameworld_attachment_valid(long gamestate_index)
{
    bool valid = false;
    long attached_gamestate_index = -1;
    attached_gamestate_index = game_engine_globals_get_statborg_gamestate_index();
    if (attached_gamestate_index != -1)
    {
        if (attached_gamestate_index == gamestate_index)
        {
            valid = true;
        }
    }
    return valid;
}

// @address 0x442678 ?update_minimum_required_bits@c_simulation_game_statborg_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
long c_simulation_game_statborg_entity_definition::update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data)
{
    unsigned long update_mask = update_data->update_mask;
    long minimum_bits = 25;
    if ((update_mask & 0x00ffffffUL) != 0)
        minimum_bits += 177;
    if ((update_mask & (1UL << _simulation_game_statborg_update_finalized_bit)) != 0)
        minimum_bits += 1;
    return minimum_bits;
}

// @address 0x442780 ?create_game_entity@c_simulation_game_statborg_entity_definition@@UAA_NJJPBXKJ0@Z
bool c_simulation_game_statborg_entity_definition::create_game_entity(long gamestate_index, long creation_data_size, const void *creation_data,
    unsigned long initial_update_mask, long initial_state_data_size, const void *initial_state_data)
{
    bool success = true;
    game_engine_globals_set_statborg_gamestate_index(gamestate_index);
    if (initial_update_mask != 0)
        update_game_entity(gamestate_index, initial_update_mask, initial_state_data_size, initial_state_data);
    return success;
}

// @address 0x4427d8 ?delete_game_entity@c_simulation_game_statborg_entity_definition@@UAA_NJ@Z
bool c_simulation_game_statborg_entity_definition::delete_game_entity(long gamestate_index)
{
    bool success = false;
    if (gameworld_attachment_valid(gamestate_index))
    {
        game_engine_globals_set_statborg_gamestate_index(-1);
        success = true;
    }
    return success;
}

// @address 0x442850 ?build_baseline_state_data@c_simulation_game_statborg_entity_definition@@UAA_NJPBXJPAX@Z
bool c_simulation_game_statborg_entity_definition::build_baseline_state_data(long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data)
{
    bool success = true;
    game_engine_globals_build_statborg_baseline(baseline_state_data_size, baseline_state_data);
    return success;
}

// @address 0x442880 ?build_updated_state_data@c_simulation_game_statborg_entity_definition@@UAA_NPBUs_simulation_entity@@PAKJPAX@Z
bool c_simulation_game_statborg_entity_definition::build_updated_state_data(
    const s_simulation_entity *entity, unsigned long *update_mask, long update_state_data_size, void *update_state_data)
{
    c_game_statborg *statborg = 0;
    if (statborg_current_game_engine() != 0)
        statborg = &((s_game_engine_globals *)tls_game_engine_globals())->stats;
    statborg->build_statborg_update(update_mask, update_state_data_size, update_state_data);
    return true;
}

// @address 0x442900 ?update_game_entity@c_simulation_game_statborg_entity_definition@@UAA_NJKJPBX@Z
bool c_simulation_game_statborg_entity_definition::update_game_entity(long gamestate_index, unsigned long update_mask, long update_state_data_size, const void *update_state_data)
{
    bool updated = false;
    if (gameworld_attachment_valid(gamestate_index))
    {
        c_game_statborg *statborg = 0;
        if (statborg_current_game_engine() != 0)
            statborg = &((s_game_engine_globals *)tls_game_engine_globals())->stats;
        if (statborg->apply_statborg_update(update_mask, update_state_data_size, update_state_data))
            updated = true;
    }
    return updated;
}

// @address 0x4429b0 ?entity_update_encode@c_simulation_game_statborg_entity_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_game_statborg_entity_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state, const s_simulation_view_telemetry_data *telemetry_data,
    c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    s_simulation_game_statborg_state_data *state_data = (s_simulation_game_statborg_state_data *)state;
    bool result = false;
    c_entity_update_encode_helper helper;
    if (helper.make_room_for_update(packet, must_leave_space_bits, 0, 25, update_mask))
    {
        long index;
        for (index = 0; index < 16; ++index)
        {
            if (helper.write_component_header(index, "player-update-exists"))
            {
                for (long stat = 0; stat < 11; ++stat)
                    packet->write_integer("stat", (unsigned short)state_data->player_data[index].stats[stat], 16);
                packet->write_bool("total-score-is-final-score", state_data->player_data[index].total_score_is_final_score);
            }
            helper.finish_component();
        }
        for (index = 0; index < 8; ++index)
        {
            if (helper.write_component_header(index + 16, "team-update-exists"))
            {
                for (long stat = 0; stat < 11; ++stat)
                    packet->write_integer("stat", (unsigned short)state_data->team_data[index].stats[stat], 16);
                packet->write_bool("total-score-is-final-score", state_data->team_data[index].total_score_is_final_score);
            }
            helper.finish_component();
        }
        if (helper.write_component_header(24, "finalized-exists"))
        {
            if ((helper.m_update_overflowed_mask & 0x00ffffffUL) != 0)
                helper.skip_component();
            else
                packet->write_bool("finalized", state_data->finalized);
        }
        helper.finish_component();
        helper.finish_update(update_mask_written);
        result = true;
    }
    return result;
}
// @address 0x442b40 ?entity_update_decode@c_simulation_game_statborg_entity_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_game_statborg_entity_definition::entity_update_decode(
    bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_game_statborg_state_data *state = (s_simulation_game_statborg_state_data *)state_data;
    unsigned long mask = 0;
    bool success = true;
    for (long player = 0; player < 16; ++player)
    {
        if (packet->read_bool("player-update-exists"))
        {
            for (long stat = 0; stat < 11; ++stat)
            {
                unsigned long value = packet->read_integer("stat", 16);
                if (value & 0x8000)
                    value |= 0xffff0000UL;
                state->player_data[player].stats[stat] = (short)value;
            }
            state->player_data[player].total_score_is_final_score = packet->read_bool("total-score-is-final-score");
            mask |= 1UL << player;
        }
    }
    for (long team = 0; team < 8; ++team)
    {
        if (packet->read_bool("team-update-exists"))
        {
            for (long stat = 0; stat < 11; ++stat)
            {
                unsigned long value = packet->read_integer("stat", 16);
                if (value & 0x8000)
                    value |= 0xffff0000UL;
                state->team_data[team].stats[stat] = (short)value;
            }
            state->team_data[team].total_score_is_final_score = packet->read_bool("total-score-is-final-score");
            mask |= 1UL << (team + 16);
        }
    }
    if (packet->read_bool("finalized-exists"))
    {
        state->finalized = packet->read_bool("finalized");
        mask |= 1UL << _simulation_game_statborg_update_finalized_bit;
    }
    success = success && mask != 0;
    *update_mask = mask;
    return success;
}

extern "C" {
 /* "statborg creation: relevance=%5.3f" */
}

// @address 0x442608 ?write_creation_description_to_string@c_simulation_game_statborg_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@JPAD@Z
void c_simulation_game_statborg_entity_definition::write_creation_description_to_string(
    const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer)
{
    float relevance;

    relevance = 0.0f;
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_length, "statborg creation: relevance=%5.3f", relevance);
}

extern "C" {
 /* "statborg update: relevance=%5.3f: period=%d" */
}

// @address 0x442700 ?write_update_description_to_string@c_simulation_game_statborg_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_entity_update_data@@JPAD@Z
void c_simulation_game_statborg_entity_definition::write_update_description_to_string(
    const s_simulation_entity *entity, const s_entity_update_data *update_data, long buffer_length, char *buffer)
{
    float relevance;
    int period;

    relevance = 0.0f;
    period = 0;
    ::simulation_calculate_entity_update_priority(entity, update_data, &relevance, (long *)&period);
    csnzprintf(buffer, buffer_length, "statborg update: relevance=%5.3f:period=%d", relevance, period);
}

// @address 0x43dbd0 ?entity_type@c_simulation_game_statborg_entity_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_game_statborg_entity_definition::entity_type()
{
    return _simulation_entity_type_game_statborg;
}

// @address 0x4425a0 ?state_data_size@c_simulation_game_statborg_entity_definition@@UAAJXZ
long c_simulation_game_statborg_entity_definition::state_data_size()
{
    return 578;
}

// @address 0x1c3400 ?creation_data_size@c_simulation_game_statborg_entity_definition@@UAAJXZ
long c_simulation_game_statborg_entity_definition::creation_data_size()
{
    return 0;
}

// @address 0x4454a8 ?update_flag_count@c_simulation_game_statborg_entity_definition@@UAAJXZ
long c_simulation_game_statborg_entity_definition::update_flag_count()
{
    return 25;
}

// @address 0x1c3400 ?initial_update_mask@c_simulation_game_statborg_entity_definition@@UAAKXZ
unsigned long c_simulation_game_statborg_entity_definition::initial_update_mask()
{
    return 0;
}

// @address 0x55a910 ?entity_replication_required_for_view_activation@c_simulation_game_statborg_entity_definition@@UAA_NPBUs_simulation_entity@@@Z
bool c_simulation_game_statborg_entity_definition::entity_replication_required_for_view_activation(const s_simulation_entity *entity)
{
    return true;
}

// @address 0x1c3400 ?entity_type_is_gameworld_object@c_simulation_game_statborg_entity_definition@@UAA_NXZ
bool c_simulation_game_statborg_entity_definition::entity_type_is_gameworld_object()
{
    return false;
}

// @address 0x55a910 ?entity_can_be_created@c_simulation_game_statborg_entity_definition@@UAA_NPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_game_statborg_entity_definition::entity_can_be_created(const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x1c3400 ?creation_minimum_required_bits@c_simulation_game_statborg_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_game_statborg_entity_definition::creation_minimum_required_bits(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 0;
}

// @address 0x233de8 ?entity_creation_encode@c_simulation_game_statborg_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
void c_simulation_game_statborg_entity_definition::entity_creation_encode(long creation_data_size, const void *creation_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network)
{
}

// @address 0x55a910 ?entity_creation_decode@c_simulation_game_statborg_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_game_statborg_entity_definition::entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network)
{
    return true;
}

// @address 0x55a910 ?entity_state_lossy_compare@c_simulation_game_statborg_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_game_statborg_entity_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    return true;
}

// @address 0x55a910 ?entity_creation_lossy_compare@c_simulation_game_statborg_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_game_statborg_entity_definition::entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size)
{
    return true;
}

// @address 0x233de8 ?build_creation_data@c_simulation_game_statborg_entity_definition@@UAAXJJPAX@Z
void c_simulation_game_statborg_entity_definition::build_creation_data(long gamestate_index, long creation_data_size, void *creation_data)
{
}

// @address 0x233de8 ?rotate_entity_indices@c_simulation_game_statborg_entity_definition@@UAAXPBUs_simulation_entity@@@Z
void c_simulation_game_statborg_entity_definition::rotate_entity_indices(const s_simulation_entity *entity)
{
}

// @address 0x233de8 ?prepare_creation_data_for_gameworld@c_simulation_game_statborg_entity_definition@@UAAXJPAX@Z
void c_simulation_game_statborg_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data)
{
}

// @address 0x233de8 ?prepare_state_data_for_gameworld@c_simulation_game_statborg_entity_definition@@UAAXKJPAX@Z
void c_simulation_game_statborg_entity_definition::prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data)
{
}
