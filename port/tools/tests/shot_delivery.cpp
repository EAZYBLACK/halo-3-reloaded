// Exercise the real trace helpers and extracted event writer without a game or socket.
#define _CRT_SECURE_NO_WARNINGS
#include <cstdarg>
#include "world.inc"

static unsigned long clock_ms;
static bool refuse, empty_magazine;
extern "C" unsigned long __stdcall GetTickCount() { return clock_ms; }
extern "C" void __cdecl port_write_error(const char *s) { std::fputs(s, stdout); }
char *csnzprintf(char *buffer, unsigned size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    std::vsnprintf(buffer, size, format, args);
    va_end(args);
    return buffer;
}
__declspec(thread) shot_delivery::state shot_delivery::trace;

// Production insertion, enqueue and apply. Replace storage, codec and the
// actual weapon with one element and a deterministic launch callback.
enum { _simulation_queue_element_type_event = 1 };
struct s_simulation_queue_element { long type, data_size; unsigned char data[1]; } element;
struct Queue {
    s_simulation_queue_element *front = nullptr;
    void enqueue(s_simulation_queue_element *p) { assert(!front); front = p; }
};
struct c_simulation_world {
    Queue m_game_simulation_queue, m_bookkeeping_simulation_queue;
    bool running = true;
    bool runs_simulation() { return running; }
    void simulation_queue_allocate(long type, long bytes, s_simulation_queue_element **out) {
        assert(bytes == 1);
        element = {type, bytes, {}};
        *out = &element;
    }
    void simulation_queue_enqueue(s_simulation_queue_element *);
} world;
struct c_simulation_event_definition {
    void prepare_event_data_for_gameworld(long, void *) {}
    bool apply_game_event(long, long *, long, void *) {
        if (empty_magazine) {
            shot_delivery::unfired(0, 0);
            return true;
        }
        if (refuse) {
            shot_delivery::blocked("timing", 4, 6, 1, 3);
            return false;
        }
        shot_delivery::launched(20, 3, -300, 88);
        return true;
    }
} definition;
struct Types {
    c_simulation_event_definition *get_event_definition(e_simulation_event_type type) {
        assert(type == _simulation_event_type_weapon_fire);
        return &definition;
    }
} types;
auto simulation_get_type_collection() { return &types; }
auto simulation_world_get_type_collection() { return &types; }
auto simulation_get_world() { return &world; }
long simulation_entity_get_gamestate_index(long ref) { return ref; }
bool encode_event_to_buffer(unsigned char *data, long, long *size, e_simulation_event_type type,
                            long count, long *refs, void *, long) {
    assert(count == 1 && refs[0] == 101);
    *data = (unsigned char)type;
    *size = 1;
    return true;
}
bool decode_event_from_buffer(unsigned char *data, long size, s_simulation_queue_decoded_event_data *event) {
    assert(size == 1);
    event->event_type = static_cast<e_simulation_event_type>(*data);
    return true;
}
#include "queue.inc"

int main(int argc, char **argv) {
    refuse = argc > 2 && !std::strcmp(argv[2], "refuse");
    empty_magazine = argc > 2 && !std::strcmp(argv[2], "empty");
    const int kind = argc > 1 ? std::atoi(argv[1]) : 11;
    constexpr auto fire = _simulation_event_type_weapon_fire;
    c_replication_outgoing_event e, unrelated;
    e.m_type = fire;
    c_simulation_event_handler client;
    c_replication_event_manager manager{&client, &e};
    c_replication_event_manager_view view;
    view.m_event_manager = &manager;
    clock_ms = 100;
    {
        shot_delivery::source_scope ready(true, 50, 7, 22, kind, 0);
        shot_delivery::bind(&e, fire);
    }
    for (long seq : {10L, 11L}) {
        clock_ms = seq == 10 ? 105 : 158;
        shot_delivery::packet channel(11, 22, &seq);
        s_replication_outgoing_request request{};
        assert(view.build_outgoing_requests(nullptr, 1, &request) == 1);
        shot_delivery::write(&unrelated, 42, true);
        if (seq == 10) {
            c_bitstream full{-1};
            view.write_to_packet(reinterpret_cast<LONG_PTR>(&e), 0, nullptr, seq, &full, 0);
        }
        c_bitstream ok{0};
        view.write_to_packet(reinterpret_cast<LONG_PTR>(&e), 0, nullptr, seq, &ok, 0);
        clock_ms += 2;
        channel.sent(224);
        if (seq == 10) view.notify_packet_retired(seq, false);
        else view.notify_packet_acknowledged(seq);
    }
    view.notify_packet_retired(10, true);
    assert(client.retired == 1 && !view.m_packet_list_length);
    shot_delivery::bind(&e, fire);
    assert(!shot_delivery::trace.events.find(&e));

    // Only the retry reached this simulated host. Its clock and handles differ.
    long seq = 11;
    const long owner = 101;
    clock_ms = 9000;
    {
        shot_delivery::packet channel(11, 22, &seq);
        {
            shot_delivery::packet consistency(11, 22, &seq, false);
            shot_delivery::receive_scope skip(fire, 101);
            assert(!shot_delivery::trace.incoming);
        }
        { shot_delivery::receive_scope other(1, 42); }
        clock_ms += 3;
        shot_delivery::receive_scope received(fire, 101);
        clock_ms += 2;
        world.running = false;
        simulation_queue_event_insert(fire, 1, &owner, 0, nullptr);
        assert(!world.m_game_simulation_queue.front && !shot_delivery::trace.queue.find(&element));
        world.running = true;
        simulation_queue_event_insert(fire, 1, &owner, 0, nullptr);
        assert(world.m_game_simulation_queue.front == &element);
    }
    clock_ms += 15;
    simulation_queue_event_apply(world.m_game_simulation_queue.front);
    shot_delivery::apply_scope reused(&element, fire);
    assert(!shot_delivery::trace.applying);
}
