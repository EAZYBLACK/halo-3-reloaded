// blamlibxbox/game_allegiance.obj: from the records 0x9c990 0x9c9f8 0x9ca90 0x223168 0x2231c0 0x223240 0x2232f0 0x2233a0 0x2234f0 0x223638 0x223838 0x223918 0x2239f0 0x223ba0 0x223c40 0x223c58 0x223d50
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/game_types.h"
#include "game/game_allegiance_data.h"
#include "game/game_globals_storage.h"
// @address 0xac770 ?game_team_is_friendly@@YA_NW4e_game_team@@0@Z
// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z
// @address 0xac870 ?game_team_is_ally@@YA_NW4e_game_team@@0@Z
// @address 0x233d10 ?game_allegiance_initialize@@YAXXZ
// @address 0x233d68 ?game_allegiance_initialize_for_new_map@@YAXXZ
// @address 0x233df0 game_get_player_team
// @address 0x233ea0 ?game_team_is_traitor@@YA_NW4e_game_team@@0@Z
// @address 0x233f50 ?game_allegiance_create@@YAXW4e_game_team@@_N01FF@Z
// @address 0x2340a0 ?game_allegiance_remove@@YA_NW4e_game_team@@0@Z
// @address 0x2341e8 ?game_allegiance_incident@@YA_NW4e_game_team@@0F@Z
// @address 0x2343e8 game_allegiance_propogate_broken
// @address 0x2344c8 ?game_allegiance_provoke@@YAXW4e_game_team@@0@Z
// @address 0x2345a0 ?game_allegiance_broken@@YAXPAUgame_allegiance@@_N11@Z
// @address 0x234900 ?__tls_set_g_player_training_globals_allocator@@YAXPAX@Z

#include <string.h>
#include "cache/restricted_memory_regions.h"
#include "game/game_allegiance.h"
#include "game/game_allegiance_types.h"
#include "game/game_engine_team.h"
#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include "objects/object_header.h"
#include "units/unit_types.h"
#include "physics/impacts.h"
#include "memory/data.h"
#include "objects/object_datum.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "ai/ai.h"
#include "cache/restricted_memory_registration.h"
#include "game/game_simulation_inline.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "game/player_training_globals.h"
#include "game/game_allegiance_allocator.h"
#include "memory/data_types.h"
#include "memory/bit_vectors.h"






static __forceinline void allegiance_flag_set(unsigned long *flags, long bit, bool value)
{
    if (value) flags[bit >> 5] |= 1 << (bit & 31);
    else flags[bit >> 5] &= ~(1 << (bit & 31));
}

bool game_team_is_friendly(e_game_team our_team, e_game_team other_team)
{
    bool result = !game_team_is_enemy(our_team, other_team) || game_team_is_ally(our_team, other_team);
    return result;
}

bool game_team_is_enemy(e_game_team our_team, e_game_team other_team)
{
  bool result = true;
  int mode = tls_game_globals()->options.game_mode;

  if (mode == _game_mode_multiplayer) {
    result = game_engine_team_is_enemy(our_team, other_team);
  } else if (our_team == other_team) {
    result = false;
  } else if (our_team != -1 && other_team != -1 && mode == _game_mode_campaign &&
      (unsigned int)our_team <= 15 && (unsigned int)other_team <= 15) {
    int bit = (int)our_team * 16 + (int)other_team;
    result = (tls_game_allegiance_globals()->friendly_bitvector[bit >> 5] & (1 << (bit & 31))) == 0;
  }
  return result;
}

bool game_team_is_ally(e_game_team our_team, e_game_team other_team)
{
    bool result = false;
    long mode = tls_game_globals()->options.game_mode;
    if (mode == _game_mode_multiplayer) {
        result = !game_engine_team_is_enemy(our_team, other_team);
    } else if (our_team == -1 || other_team == -1) {
        result = false;
    } else {
        if (mode == _game_mode_campaign) {
            if ((unsigned long)our_team <= 15 && (unsigned long)other_team <= 15) {
                long bit = (long)our_team * 16 + (long)other_team;
                result = (tls_game_allegiance_globals()->ally_bitvector[bit >> 5] & (mode << (bit & 31))) != 0;
            }
        } else {
            result = (long)other_team - (long)our_team == 0;
        }
    }
    return result;
}

void game_allegiance_initialize()
{
    s_game_allegiance_globals *globals = (s_game_allegiance_globals *)g_game_allegiance_globals_allocator.reserve_memory(
        "game allegiance globals", 0, sizeof(s_game_allegiance_globals), 0);
    tls_game_allegiance_globals_set(globals);
    memset(globals, 0, sizeof(s_game_allegiance_globals));
}

// @address 0x233de8 ?game_allegiance_dispose@@YAXXZ
void game_allegiance_dispose(void)
{
}

void game_allegiance_initialize_for_new_map()
{
    memset(tls_game_allegiance_globals(), 0, sizeof(s_game_allegiance_globals));
    for (short team_index = 0; team_index < 16; team_index++) {
        long bit = team_index * 16 + team_index;
        allegiance_flag_set(tls_game_allegiance_globals()->friendly_bitvector, bit, true);
    }
}

// @address 0x233de8 ?game_allegiance_dispose_from_old_map@@YAXXZ
void game_allegiance_dispose_from_old_map(void)
{
}


extern "C" long game_get_player_team(long player_index)
{
    long result = -1;
    if (player_index != -1) {
        player_datum *player = (player_datum *)datum_try_and_get(tls_player_data(), player_index);
        if (player) {
            long mode = tls_game_globals()->options.game_mode;
            if (mode == _game_mode_campaign) {
                if (player->unit_index != -1)
                    result = ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit))->unit.team_index;
            } else if (mode == _game_mode_multiplayer) {
                result = player->configuration.host.team_index;
            }
        }
    }
    return result;
}

bool game_team_is_traitor(e_game_team our_team, e_game_team other_team)
{
  bool result = false;
  if (our_team != -1 && other_team != -1 && our_team != other_team &&
      tls_game_globals()->options.game_mode == _game_mode_campaign && (unsigned int)our_team <= 15 && (unsigned int)other_team <= 15) {
    result = bit_vector_test(tls_game_allegiance_globals()->ally_bitvector, our_team * 16 + other_team) &&
      !bit_vector_test(tls_game_allegiance_globals()->friendly_bitvector, our_team * 16 + other_team);
  }
  return result;
}

static __forceinline long game_allegiance_seconds_to_ticks_round(float seconds)
{
    return (long)((float)tls_game_time_globals()->tick_rate * seconds + 0.5f);
}
static __forceinline void game_allegiance_copy(game_allegiance *destination, const game_allegiance *source)
{
    *destination = *source;
}
void game_allegiance_create(e_game_team team1_index, bool team1_suspicious, e_game_team team2_index, bool team2_suspicious, short incident_threshold, short incident_decay_time)
{
    if (game_is_authoritative()) {
        s_game_allegiance_globals *globals = tls_game_allegiance_globals();
        short count = globals->allegiance_count;
        short index = 0;
        game_allegiance *entry = &globals->allegiances[0];
        for (; index < count; index++, entry++) {
            if ((entry->team1_index == team1_index && entry->team2_index == team2_index) ||
                (entry->team2_index == team1_index && entry->team1_index == team2_index))
                break;
        }
        if (index >= count && count < 16) {
            index = globals->allegiance_count;
            globals->allegiance_count = count + 1;
        }
        if (index < globals->allegiance_count) {
            entry = &globals->allegiances[index];
            entry->team1_index = team1_index;
            entry->team1_suspicious = team1_suspicious;
            entry->team2_index = team2_index;
            entry->team2_suspicious = team2_suspicious;
            entry->incident_threshold = incident_threshold;
            entry->incident_decay_time = incident_decay_time;
            entry->current_incidents = 0;
            entry->current_incident_decay_time = 0;
            entry->currently_broken = true;
            ::game_allegiance_broken(entry, false, false, false);
            entry->status_changed = false;
        }
    }
}
bool game_allegiance_remove(e_game_team team1_index, e_game_team team2_index)
{
    bool result = false;
    if (game_is_authoritative()) {
        short index = 0;
        game_allegiance *entry = &tls_game_allegiance_globals()->allegiances[0];
        for (; index < tls_game_allegiance_globals()->allegiance_count; index++, entry++) {
            if ((entry->team1_index == team1_index && entry->team2_index == team2_index) ||
                (entry->team2_index == team1_index && entry->team1_index == team2_index)) {
                ::game_allegiance_broken(entry, true, true, false);
                if (--tls_game_allegiance_globals()->allegiance_count > index)
                    game_allegiance_copy(&tls_game_allegiance_globals()->allegiances[index],
                        &tls_game_allegiance_globals()->allegiances[tls_game_allegiance_globals()->allegiance_count]);
                result = true;
                break;
            }
        }
    }
    return result;
}
bool game_allegiance_incident(e_game_team aggressor_team_index, e_game_team victim_team_index, short incident)
{
    bool result = false;
    if (game_is_authoritative()) {
        short index = 0;
        game_allegiance *entry = &tls_game_allegiance_globals()->allegiances[0];
        for (; index < tls_game_allegiance_globals()->allegiance_count; index++, entry++) {
            if ((entry->team1_index == aggressor_team_index && entry->team2_index == victim_team_index && entry->team2_suspicious) ||
                (entry->team2_index == aggressor_team_index && entry->team1_index == victim_team_index && entry->team1_suspicious)) {
                short delta = 0;
                long now = tls_game_time_globals()->time;
                if (now - entry->last_incident_time > game_allegiance_seconds_to_ticks_round(0.2f)) {
                    entry->last_incident_time = now;
                    switch (incident) {
                    case _allegiance_incident_accident: delta = 1; break;
                    case _allegiance_incident_betrayal: delta = 3; break;
                    case _allegiance_incident_forgive: delta = -1; break;
                    case _allegiance_incident_critical: delta = entry->incident_threshold - entry->current_incidents < 1 ? 1 : entry->incident_threshold - entry->current_incidents; break;
                    }
                    entry->current_incidents += delta;
                    if (entry->incident_decay_time != -1) entry->current_incident_decay_time = entry->incident_decay_time;
                    if (entry->incident_threshold != -1 && entry->current_incidents >= entry->incident_threshold) {
                        ::game_allegiance_broken(entry, true, false, true);
                        result = true;
                    }
                    break;
                }
            }
        }
    }
    return result;
}

extern "C" void game_allegiance_propogate_broken(long team1_index, long team2_index, bool currently_broken, bool permanently_broken)
{
    if (team1_index != _campaign_team_player && team2_index != _campaign_team_player) return;
    long other = team1_index == _campaign_team_player ? team2_index : team1_index;
    short index = 0;
    game_allegiance *entry = &tls_game_allegiance_globals()->allegiances[0];
    for (; index < tls_game_allegiance_globals()->allegiance_count; index++, entry++) {
        if (entry->team1_index == 1 && game_team_is_ally((e_game_team)entry->team2_index, (e_game_team)other))
            ::game_allegiance_broken(entry, currently_broken, permanently_broken, false);
        else if (entry->team2_index == 1 && game_team_is_ally((e_game_team)entry->team1_index, (e_game_team)other))
            ::game_allegiance_broken(entry, currently_broken, permanently_broken, false);
    }
}

void game_allegiance_provoke(e_game_team aggressor_team_index, e_game_team victim_team_index)
{
    if (game_is_authoritative()) {
        short index = 0;
        game_allegiance *entry = &tls_game_allegiance_globals()->allegiances[0];
        for (; index < tls_game_allegiance_globals()->allegiance_count; index++, entry++) {
            if ((entry->team1_index == aggressor_team_index && entry->team2_index == victim_team_index && entry->team2_suspicious) ||
                (entry->team2_index == aggressor_team_index && entry->team1_index == victim_team_index && entry->team1_suspicious)) {
                if (entry->current_incidents > 0 && entry->incident_decay_time != -1)
                    entry->current_incident_decay_time = entry->incident_decay_time;
                break;
            }
        }
    }
}


// @address 0x234750 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_game_allegiance_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x2347f0 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_game_allegiance_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
// @address 0x234808 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_game_allegiance_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z

// Registers a member of field layout 1 (see c_restricted_memory::add_member) and publishes its
// per-thread address. One of a family of identical allocators that differ
// only in the layout index, the update callback and the thread-local pointer.





void game_allegiance_broken(game_allegiance *allegiance, bool currently_broken, bool permanently_broken, bool propagate_broken)
{
    if (permanently_broken || allegiance->currently_broken != currently_broken) {
        allegiance->currently_broken = currently_broken;
        if (allegiance->team1_index < 16 && allegiance->team2_index < 16) {
            s_game_allegiance_globals *globals = tls_game_allegiance_globals();
            allegiance_flag_set(globals->ally_bitvector, allegiance->team1_index * 16 + allegiance->team2_index, !permanently_broken);
            allegiance_flag_set(globals->ally_bitvector, allegiance->team2_index * 16 + allegiance->team1_index, !permanently_broken);
            allegiance_flag_set(globals->friendly_bitvector, allegiance->team1_index * 16 + allegiance->team2_index, !currently_broken);
            allegiance_flag_set(globals->friendly_bitvector, allegiance->team2_index * 16 + allegiance->team1_index, !currently_broken);
        }
        allegiance->status_changed = true;
        ::ai_handle_allegiance_status_changed((e_game_team)allegiance->team1_index,
            (e_game_team)allegiance->team2_index, currently_broken, permanently_broken, propagate_broken);
    }
}



template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_allegiance_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0, __tls_set_g_game_allegiance_globals_allocator,
      0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = g_restricted_address[k_game_state_shared_region] + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  tls_game_allegiance_globals_set((s_game_allegiance_globals *)address);
  return g_restricted_address[k_game_state_shared_region] + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_allegiance_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_allegiance_globals_allocator>::deallocate(void *memory)
{
    int value = m_member_index;
    tls_game_allegiance_globals_set(0);
    restricted_region_free_member(k_game_state_shared_region, value);
}

// @address 0x1201f14 g_game_allegiance_globals
__declspec(thread) s_game_allegiance_globals *g_game_allegiance_globals;

void __tls_set_g_player_training_globals_allocator(void *new_address)
{
    player_training_globals_set((s_player_training_user *)new_address);
}



t_game_allegiance_allocation_manager g_game_allegiance_globals_allocator;

// @address 0x258e8 k_observer_default_aspect_ratio
// @rdata 0x820258e8..0x820258ec
const float k_observer_default_aspect_ratio = 1.3333334f;
// @rdata-end
