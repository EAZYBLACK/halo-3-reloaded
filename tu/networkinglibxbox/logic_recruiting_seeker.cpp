#include "networking/online/online_session_results_types.h"
#include "interface/controller_inline.h"
// networkinglibxbox/logic_recruiting_seeker.obj: from the records 0x445380 0x445480 0x445560 0x445820 0x4459e8 0x445bf0 0x445c78
// @flags /TP /O2 /Oc
#include "cseries/crt_xdk.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "networking/logic/session_tracker_class.h"
#include "shell/shell.h"
#include "cseries/cseries.h"
// @address 0x45bf58 ?search_begin@c_recruiting_seeker@@QAA_NW4e_controller_index@@J_NPAVc_matchmaking_quality@@@Z
// @address 0x45c058 ?update_session_search@c_recruiting_seeker@@AAAXXZ
// @address 0x45c138 ?update_online_session_search@c_recruiting_seeker@@AAAXXZ
// @address 0x45c3f8 ?update_tracked_session_statistics@c_recruiting_seeker@@AAAXXZ
// @address 0x45c5c0 ?update_online_session_search_initiate@c_recruiting_seeker@@AAAXXZ
// @address 0x45c7c8 ?mark_current_session_search_query_failed@c_recruiting_seeker@@AAAXXZ
// @address 0x45c850 ?build_online_query_from_query@c_recruiting_seeker@@AAAXPBUs_recruiting_session_search_query@@PAUs_online_session_search_parameters@@@Z
#include "networking/online/online_guide_xenon.h"
#include "networking/online/online_constants.h"
#include "cseries/language.h"
#include <string.h>
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "networking/online/online_session_search_xenon.h"
#include "networking/online/online_session_results.h"
#include "networking/transport/transport_security.h"
#include "cseries/cseries_wrapped.h"
#include "networking/network_session_tracker_session_status_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_matchmaking_seeker.h"
struct s_online_session_search_parameters;
#include "networking/logic/logic_session_tracker.h"
#include "interface/user_interface_controller.h"
class c_matchmaking_quality;
#include "networking/network_time_types.h"
#include "cseries/language_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_session_tracker_unsuitable_reason_types.h"
#include "networking/network_configuration_types.h"
#include "networking/transport/transport_security_types.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/network_globals.h"
#include "interface/controller_types.h"
#include "networking/online/online_session_search_types.h"
#include "networking/network_configuration.h"
// The flag names are not attested (March's map gives only the type, c_flags<e_recruiting_seeker_flags, unsigned char, 6>).


#include "networking/logic/logic_recruiting_seeker_types.h"



// @address 0x8e64d8 network_time_globals
#include "networking/network_time_access.h"
#include "networking/online_property_id_types.h"
typedef char recruiting_search_size[(sizeof(s_recruiting_session_search) == 0x2e0) ? 1 : -1];
typedef char recruiting_search_query_offset[(offsetof(s_recruiting_session_search, online_query) == 0xb8) ? 1 : -1];
// @address 0x81d3e8 g_transport_security_globals

struct s_recruiting_search_name_status {
    char name[16];
    long status_data[4];
};

bool c_recruiting_seeker::search_begin(e_controller_index controller_index, long squad_search_flags, bool, c_matchmaking_quality *matchmaking_quality)
{
    initialize();
    m_controller_index = controller_index;
    m_search_start_time = network_time_get();
    flags.set(_recruiting_seeker_expect_local_machine_in_search_results_bit, false);
    m_squad_search_flags = squad_search_flags;
    if (!session_tracker_globals.session_tracker.allocate_storage(_network_session_tracker_sort_desirability, _network_session_qos_status_data_matchmaking, matchmaking_quality))
        flags.set(_recruiting_seeker_search_failed_bit, true);
    else
        flags.set(_recruiting_seeker_search_in_progress_bit, true);
    return flags.test(_recruiting_seeker_search_in_progress_bit);
}


void c_recruiting_seeker::update_session_search()
{
    long session_count;
    long session_index;
    s_network_session_tracker_session_status status;
    if (!flags.test(_recruiting_seeker_online_search_in_progress_bit) && !flags.test(_recruiting_seeker_online_search_results_being_tracked_bit))
        update_online_session_search_initiate();
    if (flags.test(_recruiting_seeker_online_search_in_progress_bit))
        update_online_session_search();
    if (flags.test(_recruiting_seeker_online_search_results_being_tracked_bit)) {
        session_count = session_tracker_globals.session_tracker.get_session_count();
        for (session_index = 0; session_index < session_count; ++session_index)
        {
            session_tracker_globals.session_tracker.get_session_status(session_index, &status);
            if (status.status != _tracked_session_completed_full_qos)
                continue;
            s_network_session_tracker_session_data session_data;
            if (!session_tracker_globals.session_tracker.get_session_data(session_index, &session_data))
            {
                ::network_session_tracker_mark_session_unsuitable(&session_data.description,
                    _session_unsuitable_failed_to_get_session_data);
                continue;
            }
        }
        update_tracked_session_statistics();
    }
}

static __forceinline bool logic_recruiting_seeker_online_search_get_results(s_online_session_search_results *results)
{
    return online_session_build_search_result_from_results_buffer(
        (char *)online_session_search_globals.session_search_overlapped_task + 8, results);
}
static __forceinline const s_transport_secure_address *logic_recruiting_seeker_transport_address_get_safe()
{
    return &g_transport_security_globals.local_secure_address;
}
static __forceinline void logic_recruiting_seeker_wchar_to_ascii(const wchar_t *source, char *destination, long count, long *written)
{
    long length = 0;
    const wchar_t *src = source;
    char *dst = destination;
    long remaining = count;
    while (remaining > 0) {
        wchar_t character = *src;
        if (remaining == 1) *dst = 0;
        else if (character <= 127) *dst = (char)character;
        else *dst = '?';
        ++src; ++dst; --remaining; ++length;
        if (character == 0) break;
    }
    if (written) *written = length;
}
void c_recruiting_seeker::update_online_session_search()
{
    s_recruiting_search_name_status buffer;
    e_online_session_search_status status = online_session_search_get_status();
    bool search_complete = false;
    bool cleanup = true;
    bool failed = false;
    switch (status) {
    case _online_session_search_none: failed = true; break;
    case _online_session_search_in_progress: cleanup = false; break;
    case _online_session_search_complete: search_complete = true; break;
    case _online_session_search_failed: failed = true; break;
    // match: 0x45c138: default __assume(0) omits the cmplwi-3/bgt status guard, keeps bl get_status hoisted, and pins the bool color r11
    default: __assume(0);
    }
    if (search_complete) {
        s_online_session_search_results results;
        results.result_count = 0;
        memset(results.results, 0, sizeof(results.results));
        if (!logic_recruiting_seeker_online_search_get_results(&results)) {
            failed = true;
        } else {
            flags.set(_recruiting_seeker_online_search_results_being_tracked_bit, true);
            m_session_searches[m_current_session_search_index].status.session_count = results.result_count;
            m_session_searches[m_current_session_search_index].status.completed_timestamp = network_time_get();
            m_current_search_completed_time = network_time_get();
            m_total_sessions_found += results.result_count;
            const s_transport_secure_address *local_address = logic_recruiting_seeker_transport_address_get_safe();
            for (long index = 0; index < (long)results.result_count; index++) {
                s_online_session_search_result *result = &results.results[index];
                csstrnzcpy(buffer.name, "UNKNOWN", 16);
                logic_recruiting_seeker_wchar_to_ascii(result->session_name, buffer.name, 16, 0);
                if (!transport_secure_address_compare(local_address, &result->description.host_address)) {
                    session_tracker_globals.session_tracker.add_session(buffer.name, &result->description);
                }
            }
            long session_count = session_tracker_globals.session_tracker.get_session_count();
            if (session_count > 0) {
                long unsuitable_count = 0;
                long undesirable_count = 0;
                for (long session_index = 0; session_index < session_count; session_index++) {
                    session_tracker_globals.session_tracker.get_session_status(session_index,
                        (s_network_session_tracker_session_status *)buffer.status_data);
                    long tracker_status_type = buffer.status_data[0];
                    if (tracker_status_type == _tracked_session_unsuitable) unsuitable_count++;
                    else if (tracker_status_type == _tracked_session_undesireable) undesirable_count++;
                }
                if (unsuitable_count > 0 && unsuitable_count + undesirable_count == session_count) session_tracker_globals.session_tracker.clear_unsuitable_sessions();
            }
        }
    }
    if (failed) mark_current_session_search_query_failed();
    if (cleanup) flags.set(_recruiting_seeker_online_search_in_progress_bit, false);
}

void c_recruiting_seeker::update_tracked_session_statistics()
{
    long session_count = session_tracker_globals.session_tracker.get_session_count();
    s_recruiting_session_search_status *stats = &m_session_searches[m_current_session_search_index].status;
    m_current_sessions_contacted_count = 0;
    stats->qos_desired_count = 0;
    stats->probe_only_qos_completed_count = 0;
    stats->full_qos_completed_count = 0;
    stats->undesirable_session_count = 0;
    stats->unsuitable_reasons_count.set_all(0);
    stats->unsuitable_session_count = 0;
    stats->unsuitable_reasons_count.set_all(0);
    for (long index = 0; index < session_count; index++)
    {
        if (session_tracker_globals.session_tracker.session_completed_initial_qos(index))
            m_current_sessions_contacted_count++;
        volatile s_network_session_tracker_session_status status;
        session_tracker_globals.session_tracker.get_session_status(index, (s_network_session_tracker_session_status *)&status);
        switch (status.status)
        {
        case _tracked_session_qos_needed: stats->qos_desired_count++; break;
        case _tracked_session_completed_probe_only_qos: stats->probe_only_qos_completed_count++; break;
        case _tracked_session_completed_full_qos: stats->full_qos_completed_count++; break;
        case _tracked_session_unsuitable: stats->unsuitable_session_count++; stats->unsuitable_reasons_count[status.unsuitable_reason]++; break;
        case _tracked_session_undesireable: stats->undesirable_session_count++; stats->undesirable_reasons_count[status.undesirable_reason]++; break;
        // match: 0x45c3f8: default __assume(0) omits the cmplwi-4/bgt status guard and pins the tracker-base colors r27/r28
        default: __assume(0);
        }
    }
    if (stats->unsuitable_session_count + stats->undesirable_session_count == session_count)
        flags.set(_recruiting_seeker_online_search_results_being_tracked_bit, false);
}


static __forceinline long get_gamer_zone(long controller_index) { return (*controller_get((e_controller_index)controller_index)).m_player_profile.m_gamer_zone; }
static __forceinline e_online_data_type online_constant_get_property_data_type(long property_id) { return k_online_property_data_type_map[property_id]; }

void c_recruiting_seeker::update_online_session_search_initiate()
{
    bool advance = false;
    bool repeat = false;
    s_recruiting_session_search *current;
    if (m_current_session_search_index != -1) {
        if (flags.get_unsafe() & FLAG(_recruiting_seeker_online_search_failed_bit)) {
            long time = m_session_searches[m_current_session_search_index].status.last_failure_time;
            if ((long)network_time_get() - time > g_network_configuration.failed_session_search_wait_time_ms) {
                repeat = true;
                advance = true;
            }
        } else {
            long time = this->m_current_search_completed_time;
            if ((long)network_time_get() - time > g_network_configuration.session_search_wait_time_ms)
                advance = true;
        }
    } else {
        advance = true;
    }
    if (advance && m_current_session_search_index == 15) {
        long time = m_session_searches[15].status.start_timestamp;
        if ((long)network_time_get() - time < g_network_configuration.final_session_search_query_minimum_time_ms)
            advance = false;
        else
            repeat = true;
    }
    if (advance) {
        m_total_session_searches++;
        flags.set_unsafe(flags.get_unsafe() & ~FLAG(_recruiting_seeker_online_search_failed_bit));
        session_tracker_globals.session_tracker.clear();
        m_total_session_contacted_count = m_current_sessions_contacted_count + m_total_session_contacted_count;
        if (repeat) {
            m_session_searches[m_current_session_search_index].status.retry_count++;
        } else {
            s_recruiting_session_search *stage;
            m_current_session_search_index++;
            m_session_search_count++;
            stage = &m_session_searches[m_current_session_search_index];
            build_online_query_from_query(&stage->query, &stage->online_query);
        }
        current = &m_session_searches[m_current_session_search_index];
        if (!::online_session_search_initiate(&current->online_query)) {
            mark_current_session_search_query_failed();
            return;
        }
        m_session_searches[m_current_session_search_index].status.start_timestamp = (long)network_time_get();
        flags.set_unsafe(flags.get_unsafe() | FLAG(_recruiting_seeker_online_search_in_progress_bit));
    }
}

void c_recruiting_seeker::mark_current_session_search_query_failed()
{
    m_total_session_search_failures++;
    m_session_searches[m_current_session_search_index].status.failure_count++;
    m_session_searches[m_current_session_search_index].status.last_failure_time = network_time_get();
    flags.set(_recruiting_seeker_online_search_failed_bit, true);
}

void c_recruiting_seeker::build_online_query_from_query(const s_recruiting_session_search_query *query, s_online_session_search_parameters *online_query_out)
{
    online_query_out->controller_index = m_controller_index;
    if (online_query_out->controller_index == -1)
        online_query_out->controller_index = _controller0;
    online_query_out->query = _online_session_search_query_id_recruiting;
    online_query_out->context_count = 0;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_type;
    online_query_out->contexts[online_query_out->context_count].value = _online_context_value_game_type_standard;
    online_query_out->context_count++;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_mode;
    online_query_out->contexts[online_query_out->context_count].value = _online_context_value_game_mode_non_matchmaking;
    online_query_out->context_count++;

    long value = -1;
    if (m_squad_search_flags & (1 << _restrict_game_mode_campaign_bit)) value = _online_context_value_game_mode_campaign;
    else if (m_squad_search_flags & (1 << _restrict_game_mode_custom_game_bit)) value = _online_context_value_game_mode_custom;
    else if (m_squad_search_flags & (1 << _restrict_game_mode_map_editor_bit)) value = _online_context_value_game_mode_map_editor;
    else if (m_squad_search_flags & (1 << _restrict_game_mode_theater_bit)) value = _online_context_value_game_mode_theater;
    if (value != -1) {
        online_query_out->contexts[online_query_out->context_count].id = _online_context_id_non_matchmade_game_mode;
        online_query_out->contexts[online_query_out->context_count].value = value;
        online_query_out->context_count++;
    }
    value = -1;
    if (m_squad_search_flags & (1 << _restrict_game_size_small_bit)) value = _online_context_value_game_size_small;
    else if (m_squad_search_flags & (1 << _restrict_game_size_medium_bit)) value = _online_context_value_game_size_medium;
    else if (m_squad_search_flags & (1 << _restrict_game_size_large_bit)) value = _online_context_value_game_size_large;
    if (value != -1) {
        online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_size;
        online_query_out->contexts[online_query_out->context_count].value = value;
        online_query_out->context_count++;
    }
    value = -1;
    if (m_squad_search_flags & (1 << _restrict_map_size_small_bit)) value = _online_context_value_map_size_small;
    else if (m_squad_search_flags & (1 << _restrict_map_size_medium_bit)) value = _online_context_value_map_size_medium;
    else if (m_squad_search_flags & (1 << _restrict_map_size_large_bit)) value = _online_context_value_map_size_large;
    if (value != -1) {
        online_query_out->contexts[online_query_out->context_count].id = _online_context_id_map_size;
        online_query_out->contexts[online_query_out->context_count].value = value;
        online_query_out->context_count++;
    }
    value = -1;
    if (m_squad_search_flags & (1 << _restrict_game_rules_ctf_bit)) value = _online_context_value_game_rules_ctf;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_slayer_bit)) value = _online_context_value_game_rules_slayer;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_oddball_bit)) value = _online_context_value_game_rules_oddball;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_king_bit)) value = _online_context_value_game_rules_king;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_sandbox_bit)) value = _online_context_value_game_rules_sandbox;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_vip_bit)) value = _online_context_value_game_rules_vip;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_juggernaut_bit)) value = _online_context_value_game_rules_juggernaut;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_territories_bit)) value = _online_context_value_game_rules_territories;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_assault_bit)) value = _online_context_value_game_rules_assault;
    else if (m_squad_search_flags & (1 << _restrict_game_rules_infection_bit)) value = _online_context_value_game_rules_infection;
    if (value != -1) {
        online_query_out->contexts[online_query_out->context_count].id = _online_context_game_rules;
        online_query_out->contexts[online_query_out->context_count].value = value;
        online_query_out->context_count++;
    }

    online_query_out->property_count = 0;
    if (m_squad_search_flags & (1 << _restrict_language_bit)) {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_gamer_language;
        // match: 0x45c850: __restrict on type hoists the g_current_language load+cmpwi above the property stores (bare pointer sinks them 2 instrs)
        c_enum<e_online_data_type, unsigned char, 0, 255> *__restrict type = &online_query_out->properties[online_query_out->property_count].type;
        *type = online_constant_get_property_data_type(_online_property_id_gamer_language);
        online_query_out->properties[online_query_out->property_count].value_as_long = get_current_language();
        online_query_out->property_count++;
    }
    if (m_squad_search_flags & (1 << _restrict_gamerzone_bit)) {
        long gamer_zone = MIN(MAX(get_gamer_zone(MIN(MAX((long)m_controller_index, 0), 3)), 0), 4);
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_gamer_zone;
        online_query_out->properties[online_query_out->property_count].type = online_constant_get_property_data_type(_online_property_id_gamer_zone);
        online_query_out->properties[online_query_out->property_count].value_as_long = gamer_zone;
        online_query_out->property_count++;
    }
    if (m_squad_search_flags & (1 << _restrict_rating_bit)) {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_average_experience_rating;   // TU2 (12070): 34; TU0: 32
        online_query_out->properties[online_query_out->property_count].type = online_constant_get_property_data_type(_online_property_id_average_experience_rating);
        online_query_out->properties[online_query_out->property_count].value_as_long = 0;
        online_query_out->property_count++;
    }
}
