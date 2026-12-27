// networkinglibxbox/network_search.obj: from the records 0x402b40 0x402bc0 0x402d88
// @flags /TP /O2
// @address 0x419888 ?network_search_session@@YAPAUs_available_session@@J@Z
// @address 0x419908 network_search_begin
// @address 0x419ad0 ?network_search_end@@YAXXZ
// @address 0x90608 GetTickCount
// @address 0x419fc0 ?release_storage@c_session_tracker@@QAAXXZ
#include "cseries/cseries_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "networking/logic/session_tracker_class.h"
#include <string.h>
#include <stdlib.h>
#include "networking/logic/network_search.h"
#include "networking/logic/network_recruiting_search.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/transport/transport_security.h"
#include "cseries/crt_xdk.h"
#include "shell/shell_types.h"
#include "networking/network_time_types.h"

#include "networking/logic/network_recruiting_search_internals.h"
#include "networking/logic/network_search_types.h"
#include "memory/data.h"
#include "networking/logic/network_broadcast_search_types.h"
#include "networking/logic/network_broadcast_search.h"
#include "networking/transport/transport_globals.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/logic/network_search_globals.h"
#endif
// @address 0x82be1c g_network_search_globals
#if defined(_XBOX) && !defined(__clang__)
static s_network_search_globals g_network_search_globals;
#else
// The port links the search globals by name (networking/logic/network_search_globals.h, C linkage): the game
// browser units read the squads this unit finds.
s_network_search_globals g_network_search_globals;
#endif



#include "networking/online/voice_interface_types.h"
#include "networking/online/online_url_name_globals.h"
#include "networking/transport/transport_qos_globals.h"
#include "networking/logic/network_bandwidth_globals.h"
#include "networking/online/online_lsp_xenon.h"

struct s_search_globals
{
    s_transport_globals transport;
    s_voice_interface_globals voice;
    __declspec(align(8)) s_online_url_name_globals url;
    __declspec(align(8)) s_transport_qos_globals qos; // TU2: url grew to 0x94; qos stays 8-aligned (0x10ed618)
    s_network_bandwidth_globals bandwidth;
    s_network_search_globals squads;
    s_online_lsp_globals lsp;
    s_network_broadcast_search_globals search;
};
typedef char network_search_voice_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, voice) == 0x88))) ? 1 : -1];
typedef char network_search_url_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, url) == 0x448))) ? 1 : -1];
typedef char network_search_qos_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, qos) == 0x4e0))) ? 1 : -1];
typedef char network_search_bandwidth_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, bandwidth) == 0x4e8))) ? 1 : -1];
typedef char network_search_lsp_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, lsp) == 0x528))) ? 1 : -1];
typedef char network_search_squads_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, squads) == 0x50c))) ? 1 : -1];
typedef char network_search_broadcast_offset[(sizeof(void *) != 4 || ((offsetof(s_search_globals, search) == 0x5b8))) ? 1 : -1];

#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
#include "networking/transport/transport_platform_types.h"

bool network_search_initialize()
{
  memset(&g_network_search_globals, 0, sizeof(g_network_search_globals));
  return true;
}

struct s_network_recruiting_search_globals;
// The Xbox build lays transport, voice, url, qos, bandwidth, squads, lsp and broadcast search end to end from
// transport_globals, and this unit reaches the squads (+0x4f4) and broadcast search (+0x5a0) through that base.
// The PC link places each global on its own, so the port names transport_globals, g_network_search_globals and
// g_broadcast_search_globals directly.
#define network_search_globals (*(s_search_globals *)&transport_globals)

static __forceinline bool slot_active(const s_available_session *slot)
{
  return slot->session_valid != 0 && 1;
}
static __forceinline bool slot_ready(const s_available_session *slot)
{
  return slot_active(slot) && slot->status_data.header.network_platform == _transport_platform_xenon;
}

static __forceinline bool network_search_physical_link_available()
{
#if defined(__clang__)
  bool result = transport_globals.initialized && transport_globals.started;
#else
  bool result = network_search_globals.transport.initialized && network_search_globals.transport.started;
#endif
  return result;
}

static __forceinline bool network_search_broadcast_search_begin(long controller,long maximum,s_available_session *storage)
{
#if defined(__clang__)
  s_network_broadcast_search_globals &g = g_broadcast_search_globals;
#else
  s_network_broadcast_search_globals &g = network_search_globals.search;
#endif
  if (!g.search_active)
  {
    if (network_search_physical_link_available())
    {
      g.search_active = true;
      g.sessions_updated = false;
      g.last_broadcast_message_sent = 0;
      g.search_nonce = transport_secure_nonce_generate();
      g.maximum_session_count = maximum;
      g.session_storage = storage;
      memset(g.session_storage, 0, sizeof(s_available_session) * g.maximum_session_count);
    }
  }
  return g.search_active;
}

static __forceinline bool network_search_recruiting_search_begin(long controller,long flags,long maximum,s_available_session *storage)
{
  s_network_recruiting_search_globals &g = g_recruiting_search_globals;
  if (!g.search_active)
  {
    bool success = false;
    bool unused = false;
    g.matchmaking_quality.initialize();
    success = g.recruiting_seeker.search_begin( (e_controller_index)controller, flags,
        unused, &g.matchmaking_quality);
    if (success)
    {
      g.search_active = true;
      g.sessions_updated = false;
      g.maximum_session_count = maximum;
      g.session_storage = storage;
      memset(g.session_storage, 0, sizeof(s_available_session) * g.maximum_session_count);
    }
  }
  return g.search_active;
}

s_available_session *network_search_session(long session_index)
{
  s_available_session *result = 0;
  if (session_index >= 0 && session_index < g_network_search_globals.available_sessions_count) {
    s_available_session *slot = &g_network_search_globals.available_sessions[session_index];
    if (slot_ready(slot))
      result = slot;
  }
  return result;
}

extern "C" bool network_search_begin(long controller_index)
{
  bool result = false;
#if defined(__clang__)
  s_network_search_globals &g = g_network_search_globals;
#else
  s_network_search_globals &g = network_search_globals.squads;
#endif
  if (!g.available_sessions)
    g.available_sessions = (s_available_session *)((c_allocation_base *)g.available_sessions_allocator)->allocate(sizeof(s_available_session) * g.maximum_sessions, "session_array");
  if (g.available_sessions)
  {
    g.available_sessions_count = g.maximum_sessions;
    switch (g.search_category)
    {
    case _category_system_link: result = network_search_broadcast_search_begin(controller_index, g.available_sessions_count, g.available_sessions); break;
    case _category_xbox_live: result = network_search_recruiting_search_begin(controller_index, g.squad_search_flags, g.available_sessions_count, g.available_sessions); break;
    case _category_dummy_sessions: result = true; break;
    // match: 0x419908: without it the switch gains a cmplwi 3/bge range check before the jump table
    default: __assume(0);
    }
  }
  return result;
}

// @address 0x8e64d8 network_time_globals

static __forceinline void network_search_recruiting_search_end()
{
  s_network_recruiting_search_globals &g = g_recruiting_search_globals;
  long start = g.recruiting_seeker.m_search_start_time;
  long now = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
  g.matchmaking_quality.m_search_time = (now - start) / 1000;
  // match: 0x419ad0: direct flag-byte access preserves the elapsed-time/flag-test schedule.
  if (g.recruiting_seeker.flags.m_storage & FLAG(_recruiting_seeker_online_search_in_progress_bit))
    g.recruiting_seeker.flags.m_storage &= ~FLAG(_recruiting_seeker_online_search_in_progress_bit);
  session_tracker_globals.session_tracker.release_storage();
  g.recruiting_seeker.flags.m_storage &= ~FLAG(_recruiting_seeker_search_in_progress_bit);
  // match: 0x419ad0: spelled `= false`, the zero is hoisted into nonvolatile r28 and the frame grows 112->128B
  g.search_active = (bool)(_rotl(g.recruiting_seeker.flags.m_storage & ~FLAG(_recruiting_seeker_search_in_progress_bit), 32 - _recruiting_seeker_search_in_progress_bit) & 1);
}

void network_search_end()
{
  s_network_search_globals &g = g_network_search_globals;
  switch (g.search_category)
  {
  case _category_system_link: network_broadcast_search_end(); break;
  case _category_xbox_live: network_search_recruiting_search_end(); break;
  }
  if (g.available_sessions)
  {
    ((c_allocation_base *)g.available_sessions_allocator)->deallocate(g.available_sessions);
    g.available_sessions = 0;
    g.available_sessions_count = 0;
  }
}
