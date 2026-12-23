#ifndef ITEMS_SHOT_DELIVERY_TRACE_H
#define ITEMS_SHOT_DELIVERY_TRACE_H

#include "items/hit_registration_trace.h"
#include "simulation/simulation_queue_event_types.h"

extern "C" unsigned long __stdcall GetTickCount();

// Local HALO3_HITREG_TRACE only. Nothing here is serialized into a packet or
// a recording. Pointers are temporary lookup keys and never leave the process.
namespace shot_delivery
{
    inline bool enabled() { return hit_registration::tracing(hit_registration::battle_rifle); }

    struct entry { const void *key; unsigned id; };
    struct table
    {
        entry slots[256];
        unsigned next;

        unsigned find(const void *key, bool remove = false)
        {
            for (auto &slot : slots)
                if (slot.key == key) {
                    unsigned id = slot.id;
                    if (remove) slot = {};
                    return id;
                }
            return 0;
        }

        void assign(const void *key, unsigned id)
        {
            find(key, true); // An allocator can reuse the address of a cancelled event.
            if (id) slots[next++ % 256] = {key, id};
        }
    };

    struct packet;
    struct state
    {
        unsigned serial, source, incoming, applying;
        packet *channel;
        table events, queue;
    };
    extern __declspec(thread) state trace;

    struct source_scope
    {
        unsigned prior;
        source_scope(bool active, int tick, int shot, int weapon, unsigned char kind, int barrel) : prior(trace.source)
        {
            trace.source = active && hit_registration::tracing(kind) ? ++trace.serial : 0;
            if (trace.source)
                HITREG_TRACE("ready id=%u ms=%lu tick=%d shot=%d weapon=%d kind=%d barrel=%d\n",
                    trace.source, GetTickCount(), tick, shot, weapon, (int)kind, barrel);
        }
        ~source_scope() { trace.source = prior; }
    };

    // Channel identifiers are oriented from shooter to receiver on both ends.
    // The sequence is populated by the connection client before event decoding.
    struct packet
    {
        packet *prior;
        unsigned from, to, start, ordinal;
        const long *sequence;
        bool tracked;
        packet(unsigned sender, unsigned receiver, const long *number, bool active = true)
            : prior(trace.channel), from(sender), to(receiver), start(0), ordinal(0),
              sequence(number), tracked(false)
        {
            trace.channel = active && enabled() ? this : nullptr;
            if (trace.channel) start = GetTickCount();
        }
        ~packet() { trace.channel = prior; }

        void log(const char *stage, unsigned id, unsigned owner)
        {
            HITREG_TRACE("%s id=%u ms=%lu from=%u to=%u seq=%ld ord=%u entity=%u packet_ms=%u\n",
                stage, id, GetTickCount(), from, to, *sequence, ordinal, owner & 0xf00003ffu, start);
        }
        void sent(long bytes)
        {
            if (tracked)
                HITREG_TRACE("wire ms=%lu from=%u to=%u seq=%ld bytes=%ld\n",
                    GetTickCount(), from, to, *sequence, bytes);
        }
    };

    inline void bind(const void *event, long type)
    {
        if (enabled())
            trace.events.assign(event, type == _simulation_event_type_weapon_fire ? trace.source : 0);
    }

    inline void attempt(const void *event)
    {
        if (trace.channel) {
            unsigned id = trace.events.find(event);
            if (id)
                HITREG_TRACE("eligible id=%u ms=%lu seq=%ld\n", id, GetTickCount(), *trace.channel->sequence);
        }
    }

    inline void write(const void *event, long owner, bool committed)
    {
        packet *p = trace.channel;
        if (!p) return;
        unsigned id = trace.events.find(event);
        if (id) {
            p->log(committed ? "packed" : "rollback", id, (unsigned)owner);
            if (committed) p->tracked = true;
        }
        // All event types share this order. A rolled-back write has no wire slot.
        if (committed) ++p->ordinal;
    }

    struct receive_scope
    {
        unsigned prior;
        receive_scope(long type, long owner) : prior(trace.incoming)
        {
            trace.incoming = 0;
            packet *p = trace.channel;
            if (!p) return;
            if (type == _simulation_event_type_weapon_fire) {
                trace.incoming = ++trace.serial;
                p->log("received", trace.incoming, (unsigned)owner);
            }
            ++p->ordinal;
        }
        ~receive_scope() { trace.incoming = prior; }
    };

    inline void inserted(const void *element)
    {
        if (!enabled()) return;
        trace.queue.assign(element, trace.incoming);
        if (trace.incoming)
            HITREG_TRACE("inserted id=%u ms=%lu\n", trace.incoming, GetTickCount());
    }

    struct apply_scope
    {
        unsigned prior;
        apply_scope(const void *element, long type) : prior(trace.applying)
        {
            trace.applying = type == _simulation_event_type_weapon_fire && enabled()
                ? trace.queue.find(element, true) : 0;
            if (trace.applying)
                HITREG_TRACE("apply id=%u ms=%lu\n", trace.applying, GetTickCount());
        }
        ~apply_scope() { trace.applying = prior; }
        void result(bool accepted)
        {
            if (trace.applying)
                HITREG_TRACE("decision id=%u accepted=%d\n", trace.applying, (int)accepted);
        }
    };

    // The host handler already evaluated the gate. Do not re-run gameplay checks.
    inline void blocked(const char *gate, long recovery = -1, long recovery_duration = -1,
                        long firing = -1, long firing_duration = -1)
    {
        if (trace.applying)
            HITREG_TRACE("blocked id=%u gate=%s recovery=%ld recovery_duration=%ld firing=%ld firing_duration=%ld\n",
                trace.applying, gate, recovery, recovery_duration, firing, firing_duration);
    }

    inline void unfired(int barrel, int loaded)
    {
        if (trace.applying)
            HITREG_TRACE("unfired id=%u barrel=%d loaded=%d\n", trace.applying, barrel, loaded);
    }

    inline void launched(int tick, int shot, int projectile, int weapon)
    {
        if (trace.applying)
            HITREG_TRACE("linked id=%u tick=%d shot=%d projectile=%d weapon=%d\n",
                trace.applying, tick, shot, projectile, weapon);
    }
}

#endif
