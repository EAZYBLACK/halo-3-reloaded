// networkinglibxbox/simulation_game_engine_oddball.obj: from the records 0x428168 0x428178 0x428180 0x428210 0x428298 0x428530 0x428740 0x709ea8 0x70c730
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/simulation/simulation_entity_definition.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "math/real_math_globals.h"
#include "simulation/simulation_encoding.h"
#include "cseries/cseries.h"
#include "simulation/simulation_priority.h"
#include "math/real_math_types.h"
#include <math.h>
#include "memory/bitstream.h"
#include "memory/static_arrays.h"
#include "simulation/simulation_entity_types.h"
#include "simulation/game_interface/simulation_game_engine_oddball.h"
struct s_game_engine_state_data;

namespace {
struct s_oddball_compare_state
{
    char global_state[44];
    c_static_array<long, 5> ball_object_indices;
    c_static_array<real_point3d, 5> ball_positions;
};
}
// @address 0x195930 ?csnzprintf@@YAPADPADIPBDZZ
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x3c3fe8 ?simulation_write_quantized_position@@YAXPAVc_bitstream@@PBTreal_point3d@@J_NPBTreal_rectangle3d@@@Z
// @address 0x3c4258 ?simulation_compare_quantized_positions@@YA_NPBTreal_point3d@@0JPBTreal_rectangle3d@@@Z
// @address 0x4529c8 ?global_update_encode@c_simulation_game_engine_globals_definition@@SA_NKPAKPBUs_game_engine_state_data@@PAVc_bitstream@@J@Z
// @address 0x45d3d8 ?simulation_calculate_entity_update_priority@@YAMPBUs_simulation_entity@@PBUs_entity_update_data@@PAMPAJ@Z
// @address 0x45da60 ?make_room_for_update@c_entity_update_encode_helper@@QAA_NPAVc_bitstream@@JJJK@Z
// @address 0x45dad0 ?write_component_header@c_entity_update_encode_helper@@QAA_NJPBD@Z
// @address 0x45db58 ?finish_component@c_entity_update_encode_helper@@QAAXXZ
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x452c28 ?global_update_decode@c_simulation_game_engine_globals_definition@@SA_NPAKPAUs_game_engine_state_data@@PAVc_bitstream@@@Z

// @address 0x48030 ??_7c_simulation_oddball_engine_globals_definition@@6B@
// @address 0x7200a8 ??__Eg_simulation_oddball_engine_globals_definition@@YAXXZ
// @address 0x7229a0 ??__Fg_simulation_oddball_engine_globals_definition@@YAXXZ
// @address 0x7dbe90 g_simulation_oddball_engine_globals_definition
c_simulation_oddball_engine_globals_definition g_simulation_oddball_engine_globals_definition;

// @address 0x43eeb0 ?entity_type_name@c_simulation_oddball_engine_globals_definition@@UAAPBDXZ
const char *c_simulation_oddball_engine_globals_definition::entity_type_name()
{
    return "oddball-engine-globals";
}

// @address 0x43eed0 ?update_minimum_required_bits@c_simulation_oddball_engine_globals_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
long c_simulation_oddball_engine_globals_definition::update_minimum_required_bits(const s_simulation_entity *entity, const s_entity_update_data *update_data)
{
  int minimum_bits;
  unsigned int update_flags;
  update_flags = update_data->update_mask;
  minimum_bits = global_update_minimum_required_bits(update_data);
  minimum_bits = minimum_bits + 4;
  if (((update_flags & FLAG(_simulation_oddball_update_spawn_timers_bit)) != 0) && (0x32 <= minimum_bits)) {
    minimum_bits = 0x32;
  }
  if (((update_flags & FLAG(_simulation_oddball_update_spawn_positions_bit)) != 0) && (0xff <= minimum_bits)) {
    minimum_bits = 0xff;
  }
  if (((update_flags & FLAG(_simulation_oddball_update_reset_timers_bit)) != 0) && (0x32 <= minimum_bits)) {
    minimum_bits = 0x32;
  }
  if (((update_flags & FLAG(_simulation_oddball_update_ownership_bit)) != 0) && (0x46 <= minimum_bits)) {
    minimum_bits = 0x46;
  }
  return minimum_bits;
}


// @address 0x43ef60 ?write_update_description_to_string@c_simulation_oddball_engine_globals_definition@@UAAXPBUs_simulation_entity@@PBUs_entity_update_data@@JPAD@Z
void c_simulation_oddball_engine_globals_definition::write_update_description_to_string(
    const s_simulation_entity *entity, const s_entity_update_data *update_data, long buffer_length, char *buffer)
{
  int period;
  float relevance;
  char name[1024];

  relevance = 0.0f;
  period = 0;
  global_update_write_description_to_string(update_data, sizeof(name), name);
  simulation_calculate_entity_update_priority(entity,
      update_data, &relevance, (long *)&period);
  csnzprintf(buffer, buffer_length, "oddball update: %s relevance=%5.3f: period=%d", name, relevance, period);
}







// @address 0x43efe8 ?entity_update_encode@c_simulation_oddball_engine_globals_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_oddball_engine_globals_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    const s_oddball_engine_state_data *state = (const s_oddball_engine_state_data *)state_data;
    bool result = false;
    if (global_update_encode(update_mask & k_simulation_game_engine_update_mask, update_mask_written,
            (const s_game_engine_state_data *)state, packet, must_leave_space_bits + 4)) {
        c_entity_update_encode_helper helper;
        if (helper.make_room_for_update(packet, must_leave_space_bits, 6, 4,
            update_mask & (FLAG(_simulation_oddball_update_spawn_timers_bit) | FLAG(_simulation_oddball_update_spawn_positions_bit) |
            FLAG(_simulation_oddball_update_reset_timers_bit) | FLAG(_simulation_oddball_update_ownership_bit)))) {
            if (helper.write_component_header(6, "spawn-timers-exist")) {
                for (long i = 0; i < 5; ++i) {
                    packet->write_bool("spawn-timer-exists", state->ball_spawn_timer[i] != 0);
                    if (state->ball_spawn_timer[i] != 0)
                        packet->write_integer("spawn-timer", state->ball_spawn_timer[i], 12);
                }
            }
            helper.finish_component();
            if (helper.write_component_header(7, "spawn-positions-exist")) {
                for (long i = 0; i < 5; ++i) {
                    bool exists = fabs(state->ball_spawn_position[i].x) < 0.0001f &&
                        fabs(state->ball_spawn_position[i].y) < 0.0001f &&
                        fabs(state->ball_spawn_position[i].z) < 0.0001f;
                    packet->write_bool("spawn-position-exists", exists);
                    if (exists)
                        simulation_write_quantized_position(packet, &state->ball_spawn_position[i], 16, false, 0);
                }
            }
            helper.finish_component();
            if (helper.write_component_header(8, "reset-timers-exist")) {
                for (long i = 0; i < 5; ++i) {
                    packet->write_bool("reset-timer-exists", state->ball_reset_timer[i] != 0);
                    if (state->ball_reset_timer[i] != 0)
                        packet->write_integer("reset-timer", state->ball_reset_timer[i], 12);
                }
            }
            helper.finish_component();
            if (helper.write_component_header(9, "ownership-exists")) {
                for (long i = 0; i < 5; ++i) {
                    packet->write_integer("owner-player-absolute-index", state->ball_owner_player_absolute_index[i] + 1, 5);
                    packet->write_integer("ball-seconds", state->ball_second_count[i], 7);
                }
            }
            helper.finish_component();
            helper.finish_update(update_mask_written);
            result = true;
        }
    }
    return result;
}


// @address 0x43f280 ?entity_update_decode@c_simulation_oddball_engine_globals_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_oddball_engine_globals_definition::entity_update_decode(bool, unsigned long *update_mask, long, void *state_data, c_bitstream *packet, bool)
{
    s_oddball_engine_state_data *state = static_cast<s_oddball_engine_state_data *>(state_data);
    unsigned long local = 0;
    unsigned long flags;
    bool valid = !(!((unsigned char)c_simulation_game_engine_globals_definition::global_update_decode(&local, (s_game_engine_state_data *)state, packet))) && 1;
    if (packet->read_bool("spawn-timers-exist")) {
        for (long i = 0; i < 5; ++i) {
            if (packet->read_bool("spawn-timer-exists"))
                state->ball_spawn_timer[i] = packet->read_integer("spawn-timer", 12);
            else
                state->ball_spawn_timer[i] = 0;
        }
        flags = local | FLAG(_simulation_oddball_update_spawn_timers_bit);
    } else {
        flags = local;
    }
    if (packet->read_bool("spawn-positions-exist")) {
        for (long i = 0; i < 5; ++i) {
            if (packet->read_bool("spawn-position-exists"))
                ::simulation_read_quantized_position(
                    packet, &state->ball_spawn_position[i], 16, 0);
            else
                state->ball_spawn_position[i] = *global_origin3d;
        }
        flags |= FLAG(_simulation_oddball_update_spawn_positions_bit);
    }
    if (packet->read_bool("reset-timers-exist")) {
        for (long i = 0; i < 5; ++i) {
            if (packet->read_bool("reset-timer-exists"))
                state->ball_reset_timer[i] = (short)packet->read_integer("reset-timer", 12);
            else
                state->ball_reset_timer[i] = 0;
        }
        flags |= FLAG(_simulation_oddball_update_reset_timers_bit);
    }
    if (packet->read_bool("ownership-exists")) {
        for (long i = 0; i < 5; ++i) {
            state->ball_owner_player_absolute_index[i] = (short)(packet->read_integer("owner-player-absolute-index", 5) - 1);
            state->ball_second_count[i] = (char)packet->read_integer("ball-seconds", 7);
        }
        flags |= FLAG(_simulation_oddball_update_ownership_bit);
    }
    {
        bool result = valid && flags != 0;
        *update_mask = flags;
        return result;
    }
}

// @address 0x55abc8 ?entity_type@c_simulation_oddball_engine_globals_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_oddball_engine_globals_definition::entity_type()
{
    return _simulation_entity_type_oddball_engine_globals;
}

// @address 0x43eec8 ?update_flag_count@c_simulation_oddball_engine_globals_definition@@UAAJXZ
long c_simulation_oddball_engine_globals_definition::update_flag_count()
{
    return 10;
}

// @address 0x43eec0 ?state_data_size@c_simulation_oddball_engine_globals_definition@@UAAJXZ
long c_simulation_oddball_engine_globals_definition::state_data_size()
{
    return 152;
}

// @address 0x43e0b0 ?initial_update_mask@c_simulation_oddball_engine_globals_definition@@UAAKXZ
unsigned long c_simulation_oddball_engine_globals_definition::initial_update_mask()
{
    return 63;
}

// @address 0x43f490 ?entity_state_lossy_compare@c_simulation_oddball_engine_globals_definition@@UAA_NPAX0J@Z
bool c_simulation_oddball_engine_globals_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    s_oddball_compare_state *first = (s_oddball_compare_state *)state_data_a;
    s_oddball_compare_state *second = (s_oddball_compare_state *)state_data_b;
    bool equal = true;
    for (long ball = 0; ball < 5; ++ball) {
        equal = equal && simulation_compare_quantized_positions(&first->ball_positions[ball], &second->ball_positions[ball], 16, 0);
        first->ball_positions[ball] = *global_origin3d;
        second->ball_positions[ball] = *global_origin3d;
    }
    return equal;
}
