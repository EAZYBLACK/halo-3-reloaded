// networkinglibxbox/simulation_game_device_machines.obj: from the records 0x435c88 0x43a720 0x43a728 0x43a738 0x43a7c0 0x43a810 0x43a940 0x43aa50 0x43aae8 0x43acd0 0x43ad40 0x43ae18 0x43aea0 0x43b0f0 0x43b290 0x43b3e8 0x43b448 0x709f98 0x70c898
// @flags /TP /O2 /Oc
#include "simulation/simulation_queue_event_types.h"
#include "networking/simulation/simulation_entity_definition.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "networking/simulation/simulation_entity_database.h"
#include "cseries/cseries_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "memory/data_types.h"
#include "objects/object_types.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "objects/object_placement.h"
#include "simulation/game_interface/simulation_game_internal.h"
// @address 0x451630 ?event_type@c_simulation_device_touch_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x451638 ?event_type_name@c_simulation_device_touch_event_definition@@UAAPBDXZ
// @address 0x451650 ?entity_type_name@c_simulation_device_entity_definition@@UAAPBDXZ
// @address 0x44cb18 simulation_device_initialize_update_mask
// @address 0x451668 ?build_baseline_state_data@c_simulation_device_entity_definition@@UAA_NJPBXJPAX@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x424340 ?object_state_compare@c_simulation_object_entity_definition@@KA_NPAUs_simulation_object_state_data@@0@Z
// @address 0x423628 ?object_update_encode@c_simulation_object_entity_definition@@KA_N_NKPAKPBUs_simulation_view_telemetry_data@@PBUs_simulation_object_state_data@@PAVc_bitstream@@J00@Z
// @address 0x423c70 ?object_update_decode@c_simulation_object_entity_definition@@KA_N_NPAKPAUs_simulation_object_state_data@@PAVc_bitstream@@0@Z
// @address 0x44ae78 ?entity_creation_encode@c_simulation_device_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
// @address 0x4521c8 ?write_description_to_string@c_simulation_device_touch_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
#include <string.h>
#include "cache/cache_files.h"
#include "devices/devices.h"
#include "simulation/simulation_gamestate_entities.h"
#include "memory/bitstream.h"
#include "simulation/simulation_priority.h"
#include "networking/replication/replication_event.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "devices/device_group.h"
#include "devices/device_datum.h"
#include "simulation/game_interface/simulation_game_device_machines.h"


#include "simulation/game_interface/simulation_game_device_definitions.h"
#include "memory/data.h"
#if !defined(_XBOX) || defined(__clang__)
// tmp/probe (GAME-CHANGES "Client gear machines"): gear_predicted_position
#include <math.h>
#include "devices/device_definitions.h"
#include "game/game_simulation_predicates.h"
#include "objects/object_header_access.h"
#include "objects/object_type_enums.h"
#include "tag_files/tag_groups.h"
#endif

extern "C" {
// @address 0x4a220 ??_7c_simulation_device_entity_definition@@6B@
// @address 0x720198 ??__Eg_simulation_device_entity_definition@@YAXXZ
// @address 0x722b08 ??__Fg_simulation_device_entity_definition@@YAXXZ
// @address 0x7dbf84 g_simulation_device_entity_definition
c_simulation_device_entity_definition g_simulation_device_entity_definition;
// @address 0x4a2b4 ??_7c_simulation_device_touch_event_definition@@6B@
// @address 0x7dbf88 g_simulation_device_touch_event_definition
c_simulation_device_touch_event_definition g_simulation_device_touch_event_definition;
}

// @address 0x43e1d8 ?state_data_size@c_simulation_device_entity_definition@@UAAJXZ
long c_simulation_device_entity_definition::state_data_size()
{
  return sizeof(s_simulation_device_state_data);
}

// @address 0x451648 ?entity_type@c_simulation_device_entity_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_device_entity_definition::entity_type()
{
  return _simulation_entity_type_device;
}

// Initializes the device update mask.
extern "C" void simulation_device_initialize_update_mask(int *flags)
{
    *flags = 0x280000c;
}

e_simulation_event_type c_simulation_device_touch_event_definition::event_type()
{
  return _simulation_event_type_device_touch;
}

const char *c_simulation_device_touch_event_definition::event_type_name()
{
  return "device_touch";
}

const char *c_simulation_device_entity_definition::entity_type_name()
{
  return "device";
}


void c_simulation_device_touch_event_definition::write_description_to_string(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance, long buffer_length, char *buffer)
{
  csnzprintf(buffer, buffer_length, "device-touch: relevance %5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}


// 0x43a7c0: clears the 176-byte baseline state, then builds it from the creation data
bool c_simulation_device_entity_definition::build_baseline_state_data(
    long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data)
{
    bool result = false;
    memset(baseline_state_data, 0, sizeof(s_simulation_device_state_data));
    if ((unsigned char)c_simulation_object_entity_definition::object_build_baseline_state_data(
            (const s_simulation_object_creation_data *)creation_data, (s_simulation_object_state_data *)baseline_state_data) != 0)
    {
        result = true;
    }
    return result;
}

// 0x43acd0: the "device creation" debug line with the object's relevance

// @address 0x451b78 ?write_creation_description_to_string@c_simulation_device_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@JPAD@Z
void c_simulation_device_entity_definition::write_creation_description_to_string(
    const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer)
{
    float relevance = 0.0f;
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_length, "device creation: relevance=%5.3f", relevance);
}

// @address 0x451be8 ?update_minimum_required_bits@c_simulation_device_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
long c_simulation_device_entity_definition::update_minimum_required_bits(const s_simulation_entity *entity,
    const s_entity_update_data *update_data)
{
    long base;
    unsigned long bits = update_data->update_mask;
    object_calculate_update_requirements(entity, update_data, &base);
    long count = base + 4;

    if ((bits & FLAG(_simulation_device_update_position_bit)) != 0 && count > 32) {
        count = 32;
    }
    if ((bits & FLAG(_simulation_device_update_position_group_position_bit)) != 0 && count > 32) {
        count = 32;
    }
    if ((bits & FLAG(_simulation_device_update_power_bit)) != 0 && count > 32) {
        count = 32;
    }
    if ((bits & FLAG(_simulation_device_update_power_group_power_bit)) != 0 && count > 32) {
        count = 32;
    }
    return count;
}


void c_simulation_device_entity_definition::entity_creation_encode(long creation_data_size, const void *creation_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, bool encode_for_network)
{
    c_simulation_object_entity_definition::object_creation_encode((const s_simulation_object_creation_data *)creation_data, packet, encode_for_network);
}


const real k_device_compare_minimum = 0.0f;
const real k_device_compare_maximum = 1.0f;

// @address 0x452070 ?entity_state_lossy_compare@c_simulation_device_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_device_entity_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    s_simulation_device_state_data *first_state = (s_simulation_device_state_data *)state_data_a;
    s_simulation_device_state_data *second_state = (s_simulation_device_state_data *)state_data_b;
    bool equal = c_simulation_object_entity_definition::object_state_compare((s_simulation_object_state_data *)state_data_a, (s_simulation_object_state_data *)state_data_b);
    equal = equal &&
        c_bitstream::compare_quantized_reals(
            first_state->position, second_state->position, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
    first_state->position = second_state->position = k_device_compare_minimum;
    equal = equal &&
        c_bitstream::compare_quantized_reals(first_state->position_group_position, second_state->position_group_position, k_device_compare_minimum,
            k_device_compare_maximum, 14, false, false);
    first_state->position_group_position = second_state->position_group_position = k_device_compare_minimum;
    equal = equal &&
        c_bitstream::compare_quantized_reals(
            first_state->power, second_state->power, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
    first_state->power = second_state->power = k_device_compare_minimum;
    equal = equal &&
        c_bitstream::compare_quantized_reals(
            first_state->power_group_power, second_state->power_group_power, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
    first_state->power_group_power = second_state->power_group_power = k_device_compare_minimum;
    return equal;
}

// 0x43b0f0
const float k_one = 1.0f;
const float k_zero = 0.0f;

// @address 0x451ed0 ?entity_update_decode@c_simulation_device_entity_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_device_entity_definition::entity_update_decode(
    bool initial_update, unsigned long *update_mask, long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_device_state_data *state = (s_simulation_device_state_data *)state_data;
    bool success = true;
    bool object_success = c_simulation_object_entity_definition::object_update_decode(
        initial_update, update_mask, (s_simulation_object_state_data *)state, packet, decode_for_network);
    if (packet->read_bool("position-exists"))
    {
        state->position = packet->read_quantized_real("position", k_zero, k_one, 14, false);
        *update_mask |= 1UL << _simulation_device_update_position_bit;
    }
    if (packet->read_bool("position-group-position-exists"))
    {
        state->position_group_position = packet->read_quantized_real("position-group-position", k_zero, k_one, 14, false);
        *update_mask |= 1UL << _simulation_device_update_position_group_position_bit;
    }
    if (packet->read_bool("power-exists")) { state->power = packet->read_quantized_real("power", k_zero, k_one, 14, false); *update_mask |= 1UL << _simulation_device_update_power_bit; }
    if (packet->read_bool("power-group-power-exists"))
    {
        state->power_group_power = packet->read_quantized_real("power-group-power", k_zero, k_one, 14, false);
        *update_mask |= 1UL << _simulation_device_update_power_group_power_bit;
    }
    success = success && object_success;
    success = success && !packet->overflowed();
    return success;
}

// @address 0x4516b8 ?handle_object_update@c_simulation_device_entity_definition@@UAAKJKJPAX@Z
unsigned long c_simulation_device_entity_definition::handle_object_update(long device_index, unsigned long update_mask, long state_data_size, void *state_data)
{
    s_simulation_device_state_data *state = (s_simulation_device_state_data *)state_data;
    _device_datum *device = (_device_datum *)object_get_and_verify_type(device_index, NONE);
    unsigned long updated_mask = 0;
    unsigned long object_update_mask = update_mask & 0x3fff;
    updated_mask |= c_simulation_object_entity_definition::object_handle_update(device_index, object_update_mask, (s_simulation_object_state_data *)state);
    if ((update_mask & FLAG(_simulation_device_update_position_bit)) != 0 && state->position != device->position) {
        state->position = device->position;
        updated_mask |= FLAG(_simulation_device_update_position_bit);
    }
    if ((update_mask & FLAG(_simulation_device_update_position_group_position_bit)) != 0 && device->position_group_index != -1) {
        device_group_datum *group = datum_get<device_group_datum>(tls_device_groups_data(), device->position_group_index);
        if (state->position_group_position != group->desired_value) {
            state->position_group_position = group->desired_value;
            updated_mask |= FLAG(_simulation_device_update_position_group_position_bit);
        }
    }
    if ((update_mask & FLAG(_simulation_device_update_power_bit)) != 0 && state->power != device->power) {
        state->power = device->power;
        updated_mask |= FLAG(_simulation_device_update_power_bit);
    }
    if ((update_mask & FLAG(_simulation_device_update_power_group_power_bit)) != 0 && device->power_group_index != -1) {
        device_group_datum *group = datum_get<device_group_datum>(tls_device_groups_data(), device->power_group_index);
        if (state->power_group_power != group->desired_value) {
            state->power_group_power = group->desired_value;
            updated_mask |= FLAG(_simulation_device_update_power_group_power_bit);
        }
    }
    return updated_mask;
}



// @address 0x452228 ?apply_game_event@c_simulation_device_touch_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_device_touch_event_definition::apply_game_event(long reference_gamestate_count, const long *gamestate_indices, long payload_size, const void *payload)
{
    long device_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[0], _object_mask_device);
    long unit_index = simulation_gamestate_entity_get_object_index_type_safe(gamestate_indices[1], _object_mask_unit);
    if (device_index != -1 && unit_index != -1) {
        object_datum *unit = (object_datum *)object_get_and_verify_type(unit_index, NONE);
        bool dead = ((unit->damage_flags >> _object_dead_bit) & 1) != 0;
        if (!dead) {
            object_datum *device = (object_datum *)object_get_and_verify_type(device_index, NONE);
            if (distance_squared3d(&unit->bounding_sphere_center, &device->bounding_sphere_center) < 4.0f)
                device_touched(device_index, unit_index);
        }
    }
    return false;
}

static const real k_device_position_minimum = 0.0f;
static const real k_device_position_maximum = 1.0f;

#if !defined(_XBOX) || defined(__clang__)
namespace {
// tmp/probe (GAME-CHANGES "Client gear machines"): the share of the error between a gear machine's predicted position
// and the host's that one position update corrects, and the largest error so corrected, in seconds of the gear's motion
// (more: snapped, as retail does).
const real k_gear_position_correction_fraction = 0.1f;
const real k_gear_position_correction_limit_seconds = 0.5f;
const real k_gear_speed_epsilon = 0.0001f; // machine_update's devices_position_track_epsilon

// tmp/probe (GAME-CHANGES "Client gear machines"): the position a predicted client gives a gear machine (machine type
// 2, a wheel or rotor that turns all the time: Last Resort's turbine) for the host's position update `position`; false:
// none, the update applies as it is (retail).
//
// machine_update moves a gear's position by its speed every tick and wraps it at 1, on the host and on every client
// alike, so a client predicts the gear; the host also marks the position for an update every tick. Retail sets the
// client's position to each update it applies (apply_device_position_update). An update holds the host's position at
// the tick it was sent, and the client applies it at the first of its own ticks after it arrives: in steady state the
// same number of ticks later each time, which the prediction matches exactly. But when the time from the host's tick to
// the client's next tick varies across a tick boundary (network jitter, the two machines' frame pacing at 60, 144 or
// 240 Hz, their clocks drifting apart: any two PCs), some client ticks apply no update and the next applies two, or
// an update arrives a tick later than the one before it. The retail snap then sets the gear one tick back (it stands
// still for a tick) or one ahead (it moves two in one tick): the client's gear stutters while the host's turns evenly
// (rotor at 60 / 144 Hz with 5-35 ms of latency: 427 such snaps in 70 s, 11% of ticks standing or doubled).
//
// The client keeps its prediction instead and moves it a tenth of the way to the host's position at each update: the
// jitter's one-tick errors, which alternate, average out, and the gear stays on the host's track (it converges to
// it in about ten updates). An error larger than half a second of the gear's motion (a gear the host stopped or set,
// a long stall) is not jitter: snapped, as retail. A gear that does not turn, any other device, a forced update
// (creation) and a game that is not a predicted client (film playback) apply the update as retail does.
bool gear_predicted_position(long object_index, const _device_datum *device, real position, real *corrected)
{
    if (!game_simulation::game_is_predicted() || object_header_get(object_index)->object_type != _object_type_machine)
        return false;
    const machine_definition *definition = (const machine_definition *)tag_get('mach', device->definition_index);
    if (definition->type != _machine_gear)
        return false;
    // machine_update's speed: the powered and depowered speeds blended by the power
    const real speed = device->power * definition->powered_position_transition_time +
                       (1.0f - device->power) * definition->depowered_position_transition_time;
    if (fabsf(speed) <= k_gear_speed_epsilon)
        return false;
    // the position turns once from 0 to 1: the error the shorter way round
    real error = position - device->position;
    if (error > 0.5f)
        error -= 1.0f;
    else if (error < -0.5f)
        error += 1.0f;
    if (fabsf(error) > fabsf(speed) * k_gear_position_correction_limit_seconds)
        return false;
    real result = device->position + error * k_gear_position_correction_fraction;
    if (result >= 1.0f)
        result -= 1.0f;
    else if (result < 0.0f)
        result += 1.0f;
    *corrected = result;
    return true;
}
} // namespace
#endif

// @address 0x451990 ?apply_device_position_update@c_simulation_device_entity_definition@@SAXJ_N0M0M0M0M@Z
void c_simulation_device_entity_definition::apply_device_position_update(long device_index, bool initial_update, bool position_update,
    float position, bool position_group_update, float position_group_position, bool power_update, float power, bool power_group_update,
    float power_group_power)
{
    _device_datum *device = (_device_datum *)object_get_and_verify_type(device_index, NONE);
    if (initial_update || position_update)
    {
        if (!(position < k_device_position_minimum || position > k_device_position_maximum))
        {
#if !defined(_XBOX) || defined(__clang__)
            // tmp/probe (GAME-CHANGES "Client gear machines"): a predicted client's turning gear keeps its prediction,
            // corrected toward the host's position (gear_predicted_position)
            real corrected;
            if (!initial_update && gear_predicted_position(device_index, device, position, &corrected))
                position = corrected;
#endif
            device->position = position;
            device->position_velocity = 0.0f;
            device_set_animation_changed(device_index);
            if (device->position_group_index != -1)
                datum_get<device_group_datum>(tls_device_groups_data(), device->position_group_index)->desired_value = position;
        }
    }
    if (initial_update || position_group_update)
    {
        if (!(position_group_position < k_device_position_minimum || position_group_position > k_device_position_maximum))
        {
            if (device->position_group_index != -1)
            {
                device_group_set_desired_value(device_index, device->position_group_index, position_group_position);
                if (initial_update)
                    device_set_actual_position(device_index, position_group_position);
            }
        }
    }
    if (initial_update || power_update)
    {
        if (!(power < k_device_position_minimum || power > k_device_position_maximum))
        {
            device->power = power;
            device->power_velocity = 0.0f;
            device_set_animation_changed(device_index);
            if (device->power_group_index != -1)
                datum_get<device_group_datum>(tls_device_groups_data(), device->power_group_index)->desired_value = power;
        }
    }
    if (initial_update || power_group_update)
    {
        if (!(power_group_power < k_device_position_minimum || power_group_power > k_device_position_maximum))
        {
            if (device->power_group_index != -1)
            {
                device_group_set_desired_value(device_index, device->power_group_index, power_group_power);
                if (initial_update)
                    device_set_power(device_index, power_group_power);
            }
        }
    }
}


// @address 0x4517e8 ?create_object@c_simulation_device_entity_definition@@UAAJJPBXPAKJ0@Z
long c_simulation_device_entity_definition::create_object(long creation_data_size, const void *creation_data, unsigned long *update_mask, long initial_state_data_size, const void *initial_state_data)
{
    const s_simulation_object_creation_data *creation = (const s_simulation_object_creation_data *)creation_data;
    const s_simulation_device_state_data *state = (const s_simulation_device_state_data *)initial_state_data;
    long result = -1;
    object_placement_data placement;
    if (creation->object_definition_index != -1 && tag_try_and_get_unsafe(0x64657669, creation->object_definition_index) != 0)
    {
        ::c_simulation_object_entity_definition::object_setup_placement_data((s_simulation_object_creation_data const *)creation_data,
            (s_simulation_object_state_data const *)initial_state_data, (unsigned long *)(update_mask), (object_placement_data *)&placement);
        long object_index = this->object_create_object((const s_simulation_object_creation_data *)creation_data,
                                    (const s_simulation_object_state_data *)initial_state_data, update_mask, &placement);
        if (object_index != -1)
        {
            if (((*update_mask & (1 << _simulation_device_update_position_bit)) != 0) || ((*update_mask & (1 << _simulation_device_update_position_group_position_bit)) != 0) || ((*update_mask & (1 << _simulation_device_update_power_bit)) != 0) || ((*update_mask & (1 << _simulation_device_update_power_group_power_bit)) != 0))
            {
            apply_device_position_update(object_index, true, ((*update_mask & (1 << _simulation_device_update_position_bit)) != 0), state->position, ((*update_mask & (1 << _simulation_device_update_position_group_position_bit)) != 0),
                state->position_group_position, ((*update_mask & (1 << _simulation_device_update_power_bit)) != 0), state->power, ((*update_mask & (1 << _simulation_device_update_power_group_power_bit)) != 0), state->power_group_power);
                *update_mask &= ~(FLAG(_simulation_device_update_position_bit) | FLAG(_simulation_device_update_position_group_position_bit) | FLAG(_simulation_device_update_power_bit) | FLAG(_simulation_device_update_power_group_power_bit));
            }
        }
        result = object_index;
    }
    return result;
}

// @address 0x4518f8 ?apply_object_update@c_simulation_device_entity_definition@@UAAXJKJPBX@Z
void c_simulation_device_entity_definition::apply_object_update(long device_index, unsigned long p1, long state_data_size, void const *p3)
{
    const s_simulation_device_state_data *state_data = (const s_simulation_device_state_data *)p3;
    long update_mask = p1 & 0x3fff;
    if (update_mask != 0)
        this->object_apply_update(device_index, update_mask, (const s_simulation_object_state_data *)p3);
    if (!(p1 & (1u << _simulation_device_update_position_bit)) && !(p1 & (1u << _simulation_device_update_position_group_position_bit)) && !(p1 & (1u << _simulation_device_update_power_bit)) && !(p1 & (1u << _simulation_device_update_power_group_power_bit)))
        return;
    apply_device_position_update(device_index, false, (p1 & (1u << _simulation_device_update_position_bit)) != 0, state_data->position, (p1 & (1u << _simulation_device_update_position_group_position_bit)) != 0,
        state_data->position_group_position, (p1 & (1u << _simulation_device_update_power_bit)) != 0, state_data->power, (p1 & (1u << _simulation_device_update_power_group_power_bit)) != 0, state_data->power_group_power);
}



// @address 0x451c80 ?entity_update_encode@c_simulation_device_entity_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_device_entity_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data, const s_simulation_view_telemetry_data *telemetry_data,
    c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    const s_simulation_device_state_data *state = (const s_simulation_device_state_data *)state_data;
    bool result = false;
    unsigned long object_update_mask = update_mask & 0x3fff;
    long object_minimum_bits = must_leave_space_bits + 4;
    if (c_simulation_object_entity_definition::object_update_encode(initial_update, object_update_mask, update_mask_written, telemetry_data,
            (const s_simulation_object_state_data *)state, packet, object_minimum_bits, ensure_object_position_update_quantization_inside_bsp(), encode_for_network))
    {
        c_entity_update_encode_helper helper;
        long first_component = 14;
        long component_count = 4;
        unsigned long device_update_mask = update_mask & (FLAG(_simulation_device_update_position_bit) |
            FLAG(_simulation_device_update_position_group_position_bit) | FLAG(_simulation_device_update_power_bit) |
            FLAG(_simulation_device_update_power_group_power_bit));
        if (helper.make_room_for_update(packet, must_leave_space_bits, first_component, component_count, device_update_mask))
        {
            if (helper.write_component_header(14, "position-exists"))
                packet->write_quantized_real("position", state->position, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
            helper.finish_component();
            if (helper.write_component_header(15, "position-group-position-exists"))
                packet->write_quantized_real(
                    "position-group-position", state->position_group_position, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
            helper.finish_component();
            if (helper.write_component_header(16, "power-exists"))
                packet->write_quantized_real("power", state->power, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
            helper.finish_component();
            if (helper.write_component_header(17, "power-group-power-exists"))
                packet->write_quantized_real("power-group-power", state->power_group_power, k_device_compare_minimum, k_device_compare_maximum, 14, false, false);
            helper.finish_component();
            helper.finish_update(update_mask_written);
            result = true;
        }
    }
    return result;
}

// @address 0x414ef8 ?creation_data_size@c_simulation_device_entity_definition@@UAAJXZ
long c_simulation_device_entity_definition::creation_data_size()
{
    return sizeof(s_simulation_object_creation_data);
}

// @address 0x451660 ?update_flag_count@c_simulation_device_entity_definition@@UAAJXZ
long c_simulation_device_entity_definition::update_flag_count()
{
    return 18;
}

// @address 0x44a8e0 ?initial_update_mask@c_simulation_device_entity_definition@@UAAKXZ
unsigned long c_simulation_device_entity_definition::initial_update_mask()
{
    return 0x3db3f;
}

// @address 0x55a910 ?entity_type_is_gameworld_object@c_simulation_device_entity_definition@@UAA_NXZ
bool c_simulation_device_entity_definition::entity_type_is_gameworld_object()
{
    return true;
}

// @address 0x44f048 ?entity_can_be_created@c_simulation_device_entity_definition@@UAA_NPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_device_entity_definition::entity_can_be_created(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return object_entity_can_be_created(entity, telemetry_data);
}

// @address 0x44ae00 ?creation_minimum_required_bits@c_simulation_device_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_device_entity_definition::creation_minimum_required_bits(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 110;
}

// @address 0x44ae88 ?entity_creation_decode@c_simulation_device_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_device_entity_definition::entity_creation_decode(long creation_data_size, void *creation_data, c_bitstream *packet,
    bool decode_for_network)
{
    return object_entity_creation_decode(creation_data_size, creation_data, packet, decode_for_network);
}

// @address 0x55a910 ?entity_creation_lossy_compare@c_simulation_device_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_device_entity_definition::entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size)
{
    return true;
}

// @address 0x44f1a8 ?rotate_entity_indices@c_simulation_device_entity_definition@@UAAXPBUs_simulation_entity@@@Z
void c_simulation_device_entity_definition::rotate_entity_indices(const s_simulation_entity *entity)
{
    object_entity_rotate_indices(entity);
}

// @address 0x233de8 ?prepare_creation_data_for_gameworld@c_simulation_device_entity_definition@@UAAXJPAX@Z
void c_simulation_device_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data)
{
}

// @address 0x44ab88 ?prepare_state_data_for_gameworld@c_simulation_device_entity_definition@@UAAXKJPAX@Z
void c_simulation_device_entity_definition::prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data)
{
    object_entity_prepare_state_data(update_mask, state_data_size, state_data);
}

// @address 0x44a8f0 ?build_object_creation_data@c_simulation_device_entity_definition@@UAAXJJPAX@Z
void c_simulation_device_entity_definition::build_object_creation_data(long device_index, long creation_data_size, void *creation_data)
{
    object_entity_build_creation_data(device_index, creation_data_size, creation_data);
}

// @address 0x55a910 ?object_required_to_join_game@c_simulation_device_entity_definition@@UAA_NJ@Z
bool c_simulation_device_entity_definition::object_required_to_join_game(long device_index)
{
    return true;
}

// @address 0x1c3400 ?handle_delete_object@c_simulation_device_entity_definition@@UAA_NJ@Z
bool c_simulation_device_entity_definition::handle_delete_object(long device_index)
{
    return false;
}

// @address 0x55a910 ?promote_object_to_authority@c_simulation_device_entity_definition@@UAA_NJ@Z
bool c_simulation_device_entity_definition::promote_object_to_authority(long device_index)
{
    return true;
}

// @address 0x1c3400 ?ensure_object_position_update_quantization_inside_bsp@c_simulation_device_entity_definition@@UAA_NXZ
bool c_simulation_device_entity_definition::ensure_object_position_update_quantization_inside_bsp()
{
    return false;
}

// @address 0x1c3400 ?payload_size@c_simulation_device_touch_event_definition@@UAAJXZ
long c_simulation_device_touch_event_definition::payload_size()
{
    return 0;
}

// @address 0x415268 ?number_of_entity_references@c_simulation_device_touch_event_definition@@UAAJXZ
long c_simulation_device_touch_event_definition::number_of_entity_references()
{
    return 2;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_device_touch_event_definition@@UAA_NXZ
bool c_simulation_device_touch_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_device_touch_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_device_touch_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x1c3400 ?minimum_required_bits@c_simulation_device_touch_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_device_touch_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 0;
}

// @address 0x450698 ?calculate_relevance@c_simulation_device_touch_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_device_touch_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x4454e0 ?gather_requirements_data@c_simulation_device_touch_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_device_touch_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 2;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 0;
    return requirements;
}

// @address 0x233de8 ?event_payload_encode@c_simulation_device_touch_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_device_touch_event_definition::event_payload_encode(long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
}

// @address 0x55a910 ?event_payload_decode@c_simulation_device_touch_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_device_touch_event_definition::event_payload_decode(long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    return true;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_device_touch_event_definition@@UAAXJPAX@Z
void c_simulation_device_touch_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}
