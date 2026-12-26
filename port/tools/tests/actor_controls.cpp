// Small stand-ins for the game world, object table, views and clock.
// One simulated unit moves from the unassigned path to a freed control slot.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "networking/campaign_gameplay.h"
#include <cassert>
#include <cstdio>
#include <cstring>

struct vector2 { float i, j; };
struct throttle3 {
    union { vector2 xy; struct { float i, j; }; };
    float k;
};
using real_euler_angles2d = vector2;
struct unit_control_data {
    throttle3 throttle;
    int animation_seat, primary_trigger, secondary_trigger, facing_vector, aiming_vector, looking_vector;
    int aiming_speed, control_flags, gaze_position, weapon_set, zoom_level, aim_assist_data;
};
static_assert(sizeof(unit_control_data) <= 32 * sizeof(int));
void unit_control_clear(unit_control_data *c) { *c = {}; }
struct s_player_motion {
    int control_context, motion_flags;
    vector2 desired_facing_angles, throttle;
    int weapon_set, zoom_level, predicted_weapon_fire[4], predicted_aim_assist;
};
#define TEST_BIT(value, bit) (((value) & (1u << (bit))) != 0)
#define SET_BIT(value, bit, flag) ((value) = (flag) ? (value) | (1u << (bit)) : (value) & ~(1u << (bit)))
void vector3d_from_euler_angles2d(int *, const vector2 *) {}
const int *simulation_game_motion_weapon(const s_player_motion *m) { return &m->weapon_set; }
void simulation_game_reconstruct_predicted_aim_assist(const int *, int *) {}
// Only seed the type and horizontal axes. The vertical flag writer is under test.
void simulation_game_build_motion_data_from_control(const unit_control_data *c, long, s_player_motion *m) {
    *m = {};
    m->control_context = 1;
    m->throttle = c->throttle.xy;
}
struct c_replication_control_view {
    s_player_motion m_motion[32];
    unsigned long m_motion_available_send;
    bool pending;
    bool retrieve_motion(long index, s_player_motion *out) {
        assert(index == 27);
        if (!pending) return false;
        pending = false;
        *out = m_motion[index];
        return true;
    }
} stream{};
struct distributed_view { c_replication_control_view &m_control_view; } network{stream};
enum { _network_message_test, k_refresh_identifier };
struct s_refresh_message {
    struct { int identifier; bool in_sequence; } header;
    unsigned long long game_instance;
    unsigned long generation;
    long entity;
};
struct c_simulation_view {
    bool connected = true, backlog = false;
    int requests = 0;
    long requested_entity = -1;
    bool established() const { return connected; }
    bool observer_channel_backlogged(int type) const {
        assert(type == _network_message_test);
        return backlog;
    }
    void send_message(int type, long size, const s_refresh_message *hint, bool) {
        assert(type == _network_message_test && size == sizeof(*hint));
        assert(hint->header.identifier == k_refresh_identifier && hint->header.in_sequence);
        assert(hint->game_instance == 51 && hint->generation == 8);
        requested_entity = hint->entity;
        ++requests;
    }
    distributed_view *m_distributed_view = &network;
    c_replication_control_view *get_control_view() { return &m_distributed_view->m_control_view; }
} view;
struct s_simulation_world_view_iterator { bool done; };
struct c_simulation_world;
struct c_simulation_actor {
    long m_simulation_actor_index = -1, m_unit_index = -1, m_current_control_time = -1;
    c_simulation_world *m_world = nullptr;
    unit_control_data m_current_control{};
    void initialize(c_simulation_world *world, long index, long unit) {
        m_world = world;
        m_simulation_actor_index = index;
        m_unit_index = unit;
        m_current_control_time = -1;
        unit_control_clear(&m_current_control);
    }
    bool exists() const { return m_simulation_actor_index != -1; }
    long get_control_index() const { return m_simulation_actor_index + 16; }
    bool generate_control(long *, unit_control_data *);
};
constexpr int _simulation_world_type_distributed_authority = 7;
struct c_simulation_world {
    int m_world_type = _simulation_world_type_distributed_authority;
    long m_next_update_number = 0;
    c_simulation_actor m_actors[16];
    c_simulation_view *authority = nullptr;
    c_simulation_view *get_authority_view() { return authority; }
    void iterator_begin(s_simulation_world_view_iterator *it, int mask) {
        assert(mask == 16);
        it->done = false;
    }
    bool iterator_next(s_simulation_world_view_iterator *it, c_simulation_view **out) {
        if (it->done) return false;
        it->done = true;
        *out = &view;
        return true;
    }
    long create_actor(long, long);
    void distributed_authority_dispatch_actor_control(unsigned long, const unit_control_data *);
} world;
struct game_globals_storage { struct { int game_mode, game_simulation, map_id; unsigned long long game_instance = 51; } options; };
game_globals_storage game_data{{1, 5, 0}}, *game_globals = &game_data;
game_globals_storage *tls_game_globals() { return game_globals; }
struct simulation_data { bool simulation_aborted; c_simulation_world *world; } sim{false, &world};
simulation_data *simulation_globals_get() { return &sim; }
struct player_data { bool input_inhibited; } players{}, *players_globals = &players;
struct clock_data { long time; } clock_state{10};
#define TLS_GAME_TIME_GLOBALS (&clock_state)
long game_time_get() { return clock_state.time; }
float game_ticks_to_seconds(float ticks) { return ticks / 30; }
struct config { float simulation_action_persist_time; } g_network_configuration{2};
int warnings;
#define csnzprintf std::snprintf
void port_write_error(const char *) { ++warnings; }

struct actor_datum {
    long unit_index = 73;
    int flags, output_movement_type, output_control_flags, output_analog_primary_trigger, output_analog_secondary_trigger;
    throttle3 output_throttle;
    int output_facing_vector, output_aiming_vector, output_looking_vector, output_aiming_speed, output_gaze_position, frozen;
} actor{};
int actor_data;
template<typename T> T *datum_get(int, long index) { assert(index == 6); return &actor; }
enum { _object_type_biped, _object_type_vehicle, _unit_running_blindly_bit, _unit_possessed_by_recording_bit };
enum { _string_id_global__combat = 1, _string_id_global__patrol, _string_id_global__asleep, _string_id_global__armored,
       _string_id_global__protected, _string_id_global__berserk, _string_id_global__flee, _string_id_global__flaming, _string_id_global__stunned };
struct object_datum {
    int object_type = _object_type_biped, gamestate_index = 4, parent_object_index = -1, damage_flags = 0;
    throttle3 translational_velocity{};
};
struct unit_datum {
    object_datum object;
    struct {
        long last_player_index = -1, motion_control_unit_index = -1;
        long player_index = -1, actor_index = 6, simulation_actor_index = -1;
        long predicted_simulation_actor_index = -1, predicted_player_index = -1;
        int desired_animation_seat = 0;
        struct { bool test(int) const { return false; } } m_unit_flags;
        throttle3 throttle{};
    } unit;
} subject;
unit_datum *object_get(long index) { assert(index == actor.unit_index); return &subject; }
int direct, updates;
void unit_control(long index, const unit_control_data *c) {
    ++direct;
    object_get(index)->unit.throttle = c->throttle;
}
void simulation_action_object_update(long index, long mask) {
    assert(index == 73 && mask == 0x4000);
    ++updates;
}
void unit_set_actively_controlled(long index, bool active) { assert(index == 73 && active); }
struct remote_entry {
    bool valid;
    struct { int entity, mode, x, y, z; } pose;
    unsigned received;
};
struct s_motion_sample {
    long entity;
    unsigned long received, requested;
    bool valid, attached, pending;
};
struct campaign_data {
    bool waiting_for_map_reset;
    remote_entry remote[campaign_gameplay::entity_slots];
    s_motion_sample samples[campaign_gameplay::entity_slots];
    unsigned long last_request, generation = 8;
} g_campaign_state{};
bool campaign_state_is_client() { return true; }
long entity_from_gamestate(long index) { return index; }
unsigned long now_ms = 2000;
unsigned long network_time_get() { return now_ms; }
c_simulation_world *campaign_state_world() { return &world; }

constexpr int _object_mask_unit = 1;
unit_datum driver;
const unit_datum *object_try_and_get_and_verify_type(long index, long mask) {
    assert(index == 7 && mask == _object_mask_unit);
    return &driver;
}
// Consume diagnostic arguments without linking the game logger.
#define PD_EVENT(category, event, a, b, c) do { (void)(a); (void)(b); (void)(c); } while (0)
long pd_scaled(float value, int scale) { return static_cast<long>(value * scale); }
#include "decisions.inc"

static void allocation() {
    for (long i = 0; i < 16; ++i) assert(world.create_actor(-1, 100 + i) == i);
    assert(world.create_actor(-1, 73) == -1 && warnings == 1);
    actor.output_throttle.k = 1;
    actor_unit_control(6);
    assert(direct == 1 && !updates && subject.unit.throttle.k == 1);
    world.m_actors[11] = {};
    actor.output_throttle.k = -1;
    actor_unit_control(6);
    auto &slot = world.m_actors[11];
    assert(direct == 1 && updates == 1 && subject.unit.simulation_actor_index == 11);
    assert(slot.m_unit_index == 73 && slot.m_current_control.throttle.k == -1 && slot.m_current_control_time == 10);
    sim.simulation_aborted = true;
    clock_state.time = 11;
    actor_unit_control(6);
    assert(direct == 1 && slot.m_current_control_time == 10);
    sim.simulation_aborted = false;
}

static void motion() {
    c_simulation_actor receiver;
    receiver.initialize(&world, 11, 74);
    world.authority = &view;
    unit_control_data input[16]{}, output{};
    long unit = -1;
    assert(!receiver.generate_control(&unit, &output));
    auto dispatch = [&](float z, int expected_flags, float expected_z) {
        input[11].throttle.k = z;
        stream.m_motion_available_send = 0;
        world.distributed_authority_dispatch_actor_control(1u << 11, input);
        assert(stream.m_motion_available_send == (1u << 27));
        assert(stream.m_motion[27].motion_flags == expected_flags);
        stream.pending = true; // Loop back the single outgoing motion without a packet codec.
        assert(receiver.generate_control(&unit, &output) && unit == 74 && output.throttle.k == expected_z);
    };
    dispatch(0.5f, 0, 0);
    dispatch(-0.5f, 0, 0);
    dispatch(0.51f, 16, 1);
    dispatch(-0.51f, 32, -1);
    clock_state.time += 59;
    assert(receiver.generate_control(&unit, &output) && output.throttle.k == -1);
    ++clock_state.time;
    assert(!receiver.generate_control(&unit, &output));
    game_data.options.game_mode = 2;
    dispatch(1, 0, 0);
}

static void pose() {
    world.authority = &view;
    // Reuse slot 4 with a new handle. The old pose must not leak into the new unit.
    subject.object.gamestate_index = campaign_gameplay::entity_slots + 4;
    auto &remote = g_campaign_state.remote[4];
    remote = {true, {4, _string_id_global__patrol, 0, 0, -127}, 900};
    auto &u = subject.unit;
    u.desired_animation_seat = 0;
    u.throttle.k = 0;
    simulation_campaign_state_apply_pose(&subject);
    auto &sample = g_campaign_state.samples[4];
    assert(sample.valid && sample.entity == subject.object.gamestate_index && u.desired_animation_seat == 0);
    sample.valid = false;
    remote.pose.entity = subject.object.gamestate_index;
    u.last_player_index = 2;
    simulation_campaign_state_apply_pose(&subject);
    u.last_player_index = -1;
    u.motion_control_unit_index = 7;
    driver.unit.player_index = 2;
    simulation_campaign_state_apply_pose(&subject);
    assert(!sample.valid && u.desired_animation_seat == 0);
    driver.unit.player_index = -1;
    subject.object.parent_object_index = 9;
    simulation_campaign_state_apply_pose(&subject);
    assert(sample.valid && sample.attached && u.desired_animation_seat == 0);
    subject.object.parent_object_index = -1;
    simulation_campaign_state_apply_pose(&subject);
    assert(u.desired_animation_seat == _string_id_global__patrol && u.throttle.k == 0);
    u.simulation_actor_index = -1;
    u.predicted_simulation_actor_index = 11;
    simulation_campaign_state_apply_pose(&subject);
    assert(u.throttle.k == 0);
    u.predicted_simulation_actor_index = -1;
    remote.received = 899;
    simulation_campaign_state_apply_pose(&subject);
    assert(u.throttle.k == 0);
    remote.received = 900;
    simulation_campaign_state_apply_pose(&subject);
    assert(u.throttle.k == -1);
    // Detaching at rest still requests a fresh position, once.
    assert(view.requests == 1 && view.requested_entity == subject.object.gamestate_index && sample.pending);
}

static void refresh() {
    auto &sample = g_campaign_state.samples[4];
    auto apply = [](unsigned long when) {
        now_ms = when;
        simulation_campaign_state_apply_pose(&subject);
    };
    // A pending request retries at two seconds, unless the channel is busy.
    apply(3999);
    assert(view.requests == 1);
    view.connected = false;
    apply(4000);
    assert(view.requests == 1 && sample.requested == 2000);
    view.connected = true;
    view.backlog = true;
    apply(4000);
    assert(view.requests == 1 && sample.requested == 2000);
    view.backlog = false;
    apply(4001);
    assert(view.requests == 2 && sample.requested == 4001);
    simulation_campaign_state_position(&subject.object, 0.1f, false);
    assert(!sample.attached && !sample.pending && sample.received == 4001);
    apply(6001);
    assert(view.requests == 2);

    // Start a new unit in the same slot. It must earn its own stale-motion request.
    subject.object.gamestate_index += campaign_gameplay::entity_slots;
    subject.object.translational_velocity.i = 1;
    apply(6002);
    apply(7251);
    assert(view.requests == 2 && sample.received == 6002);
    apply(7252);
    assert(view.requests == 3 && view.requested_entity == subject.object.gamestate_index);

    // Even an immediate dismount must respect the client-wide 250 ms budget.
    subject.object.translational_velocity.i = 0;
    subject.object.parent_object_index = 9;
    apply(7253);
    subject.object.parent_object_index = -1;
    apply(7501);
    assert(view.requests == 3);
    apply(7502);
    assert(view.requests == 4);
}

int main() {
    allocation();
    motion();
    pose();
    refresh();
    std::puts("Actor handoff, motion thresholds, cache timeout, pose and motion refresh passed");
}
