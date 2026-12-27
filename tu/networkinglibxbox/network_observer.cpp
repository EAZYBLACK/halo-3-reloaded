// networkinglibxbox/network_observer.obj: from the records 0x1238a8 0x123978 0x125e10 0x126490 0x1264e8 0x1265d8 0x126758 0x3ca598 0x3d8dc0 0x3d8f98 0x3d91d0 0x3d9318 0x3d9388 0x3d9518 0x3d9568 0x3d9688 0x3d9bf8 0x3d9cd0 0x3d9d58 0x3d9e28 0x3d9ea0 0x3da2e8 0x3da388 0x3da470 0x3da878 0x3da928 0x3daab0 0x3dada0 0x3daf28 0x3db288 0x3db360 0x3db438 0x3db510 0x3db638 0x3db698 0x3db9b0 0x3dbbe0 0x3dbd08 0x3dc780 0x3dc918 0x3dc9f8
// @flags /TP /O2 /Oc
#include "cseries/crt_xdk.h"
#include "xbox/xnet_services.h"
#include "networking/session/network_session_runtime_bindings.h"
#include "networking/logic/life_cycle/life_cycle_globals_access.h"
// @address 0xf6db48 g_network_life_cycle_globals
#include "networking/delivery/network_channel_activity_types.h"
#include "networking/delivery/network_channel_state_types.h"
#include "networking/delivery/network_channel_closure_reason_types.h"
#include "networking/network_observer_owner_types.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "cseries/bit_operations.h"
#include "networking/messages/network_messages_connect.h"
#include "memory/data_types.h"
#include <stddef.h>
#include "networking/transport/transport_qos.h"
#include "networking/transport/transport_security.h"
#include "networking/session/network_managed_session.h"
#include "networking/logic/network_join.h"
#include "networking/transport/transport_address.h"
#include "networking/online/voice_xenon.h"
#include "networking/online/voice_lifecycle.h"
#include "cseries/pointer_utilities.h"
#include "networking/messages/network_message_type_collection.h"
#include "memory/sliding_window.h"
#include "networking/delivery/network_delivery_types.h"
#include "networking/transport/transport_security_types.h"
#include "networking/network_statistics.h"
#include "networking/observer_state_types.h"
#include "networking/in_addr_types.h"
#include "networking/online/online_files.h"
#include "networking/session/network_observer.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/online/voice_queue_types.h"
#include "networking/delivery/network_link.h"
struct s_transport_session_description;
enum e_transport_platform;
// @address 0x90608 GetTickCount
// @address 0x3b7010 ?transport_secure_connection_status@@YA?AW4e_transport_secure_connection@@PBUtransport_address@@@Z
// @address 0x82c160 ?g_network_join_data@@3Us_networking_join_data@@A
// @address 0x10eb728 ?g_voice_queue@@3Vc_voice_queue@@A
// @address 0x136378 network_join_is_any_join_in_progress_or_join_queue_active
// @address 0x1363d0 network_join_is_any_join_in_progress
// @address 0x1364c0 ?record_throughput_bandwidth@c_network_observer@@AAAXJJJJ@Z
// @address 0x3e6250 ?is_peer_joining_this_session@c_network_session@@QBA_NXZ
// @address 0x453740 ?add_event@c_network_time_statistics@@QAAXJ@Z
// @address 0x453a58 ?add_event@c_network_window_statistics@@QAAXJ@Z
// @address 0x135cf8 ?stream_check_stream_channel_connections@c_network_observer@@AAA_NPA_N@Z
// @address 0x136640 ?update_voice_repeater_use@c_network_observer@@AAAXXZ
// @address 0x3e0bb8 network_owner_entry_is_pending
// @address 0x3f1e90 ?quality_statistics_get_ratings@c_network_observer@@QAAXPAJ00@Z
// @address 0x3f2080 ?quality_statistics_notify_established_connectivity@c_network_observer@@AAAXJ_N@Z
// @address 0x3f20f0 ?quality_statistics_report_badness@c_network_observer@@AAAXJ_NPBD@Z
// @address 0x3f2280 ?observer_channel_find_by_network_channel@c_network_observer@@QBAJW4e_network_observer_owner@@PAVc_network_channel@@@Z
// @address 0x3f2960 ?voice_data_available@c_network_observer@@SA_NJ_NPAJ@Z
// @address 0x3f2a38 ?observer_channel_backlogged@c_network_observer@@QBA_NW4e_network_observer_owner@@JW4e_network_message_type@@@Z
// @address 0x3f2ac0 ?observer_channel_currently_alive@c_network_observer@@QBA_NW4e_network_observer_owner@@J@Z
// @address 0x3f35e0 ?change_observer_state@c_network_observer@@AAAXJW4e_observer_state@@@Z
// @address 0x3f3690 ?update_observer_timeout@c_network_observer@@AAAXJ@Z
// @address 0x3f4278 ?discard_secure_connection@c_network_observer@@AAAXJ_NW4e_network_channel_closure_reason@@@Z
// @address 0x42f090 ?close@c_network_channel@@QAAXW4e_network_channel_closure_reason@@@Z
// @address 0x3cc3c0 ??0c_network_channel@@QAA@XZ
// @address 0x1369b0 ?send_all_pending_messages@c_network_message_gateway@@QAAXXZ
// @address 0x3b7420 ?transport_address_get_insecure_xbox_address@@YA_NPBUtransport_address@@PAUin_addr@@@Z
// @address 0x61fc10 XNetUnregisterInAddr
// @address 0x3f3ff0 ?packet_rate_get_maximum_given_bandwidth_bps@c_network_observer@@ABAMJ_N0@Z
// @address 0x3f41a0 ?build_secure_connection@c_network_observer@@ABA_NW4e_network_observer_owner@@_NPBUs_transport_secure_address@@PAUtransport_address@@@Z
// @address 0x3f4400 ?handle_connect_request@c_network_observer@@QAAXPBUtransport_address@@PBUs_network_message_connect_request@@@Z
// @address 0x42ec50 ?establish@c_network_channel@@QAAXK@Z
// @address 0x42eac8 ?open@c_network_channel@@QAAXPBUtransport_address@@_NK@Z
// @address 0x3f2c08 ?allocate_observer@c_network_observer@@AAAJW4e_network_observer_owner@@PBUs_transport_secure_address@@@Z
// @address 0x3b6e58 ?transport_secure_address_compare@@YA_NPBUs_transport_secure_address@@0@Z
// @address 0x3f4718 ?handle_packet_event@c_network_observer@@QAAXPAVc_network_channel@@W4e_network_packet_event@@JJJ@Z
// @address 0x3f4948 network_observer_stream_balance_set_observer_bandwidth
// @address 0x3f4a70 network_observer_stream_balance_all_stream_bandwidth
// @address 0x3f54e8 ?stream_initialize@c_network_observer@@AAAXJ@Z
// @address 0x3f5680 ?stream_set_bandwidth@c_network_observer@@AAAXJJ@Z
// @address 0x3f5760 ?bandwidth_monitor_events@c_network_observer@@AAAXJJJ@Z
// @address 0x3f22d0 ?observer_channel_send_message@c_network_observer@@QAAXW4e_network_observer_owner@@J_NW4e_network_message_type@@JPBX@Z
// @address 0x4075b0 ?send_message_directed@c_network_message_gateway@@QAA_NPBUtransport_address@@W4e_network_message_type@@JPBX@Z
// @address 0x42c920 ?send_message@c_network_message_queue@@QAAXW4e_network_message_type@@JPBX@Z
// @address 0x435990 ?encode_peer_voice_stream@c_voice_queue@@QAAJJPAEJ@Z
// @address 0x3f1a60 ?established@c_network_channel@@QBA_NXZ
// @address 0x4356f0 ?get_peer_voice_stream_size@c_voice_queue@@QAAJJ@Z
// @address 0x4355e8 ?has_packets_to_transmit@c_voice_queue@@QAA_NJ@Z
// @address 0x3b6ce0 ?transport_secure_address_decode@@YA_NPBUs_transport_session_description@@PBUs_transport_secure_address@@GPAUtransport_address@@@Z
// @address 0x3b6fb8 ?transport_secure_connection_initiate@@YA_NPBUtransport_address@@@Z
#include "cseries/cseries_types.h"
#include <stdlib.h>
#include <string.h>
#include <ppcintrinsics.h>
#include "networking/session/network_session.h"
#include "networking/session/network_session_strings.h"
#include "game/game_results.h"
#include "game/player_identifier_types.h"
// @address 0x3f1c58 ?reset_bandwidth@c_network_observer@@QAAXXZ

#include "networking/delivery/network_channel.h"

#include "networking/network_configuration_types.h"
typedef char observer_owner_offset_1[(offsetof(s_network_session_peer, properties.client_badness_rating) == 0xcc) ? 1 : -1];
typedef char observer_owner_offset_2[(offsetof(s_network_session_peer, user_player_indices) == 0x104) ? 1 : -1];
typedef char observer_owner_offset_3[
    (offsetof(c_network_session_membership, m_shared_network_membership.players) +
        offsetof(s_network_session_player, player_data.client.ban_flags) == 0x1234) ? 1 : -1];
#include "networking/online/voice_interface_types.h"
#include "networking/network_time_types.h"
extern "C" {
// @address 0x8e64d8 network_time_globals
}
struct s_voice_interface_globals;
struct s_network_configuration;
#include "networking/network_configuration.h"

#include "networking/logic/life_cycle/life_cycle_globals_types.h"

#include "networking/logic/network_join_queue_types.h"



class c_network_observer_owner
{
public:
    virtual bool desire_channel_heartbeat(long observer_channel_index) const = 0;
    virtual long get_stream_priority(long observer_index) = 0;
    virtual bool should_initiate_connection(long observer_index, bool immediate) = 0;
    virtual void notify_observer_connection(long observer_index, unsigned long connection_identifier, bool connected) = 0;
    virtual void observer_state_dead(long observer_index) = 0;
};
#include "networking/session/network_observer_configuration.h"

#include "networking/transport/transport_qos_target_types.h"

#include "networking/transport/transport_qos_types.h"
#include "networking/messages/network_message_gateway.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/online/online_managed_session_types.h"
#include "networking/transport/transport_qos_globals.h"
#include "networking/session/network_quality.h"
#include "networking/logic/network_session_interface.h"
#include "networking/online/online_file_manager.h"
#include "networking/delivery/network_observer_globals.h"
#if !defined(_XBOX) || defined(__clang__)
#include "simulation/simulation.h"
#endif

static __forceinline c_network_session *network_observer_life_cycle_get_squad_session(void)
{
  c_network_session *result = 0;
  if (g_network_life_cycle_globals.initialized)
    result = g_network_life_cycle_globals.manager.m_active_squad_session;
  return result;
}

static __forceinline c_network_session *network_observer_life_cycle_get_group_session(void)
{
  c_network_session *result = 0;
  if (g_network_life_cycle_globals.initialized)
    result = g_network_life_cycle_globals.manager.m_group_session;
  return result;
}

static __forceinline c_network_session *network_observer_life_cycle_get_session_5c(void)
{
  c_network_session *result = 0;
  if (g_network_life_cycle_globals.initialized)
    result = g_network_life_cycle_globals.manager.m_target_session;
  return result;
}

static __forceinline bool network_observer_session_established(const c_network_session *session)
{
  return (unsigned long)session->m_local_state >= _network_session_state_peer_established && (unsigned long)session->m_local_state < _network_session_state_election;
}

static __forceinline e_network_join_queue_mode network_observer_join_get_join_queue_mode(void)
{
  return g_network_join_data.join_queue_mode;
}

static __forceinline long network_observer_join_number_of_joins_in_queue(void)
{
  return g_network_join_data.join_queue_entry_count;
}

// 0x126490
bool network_join_is_any_join_in_progress_or_join_queue_active(void)
{
  bool join_in_progress = network_join_is_any_join_in_progress();
  if (!join_in_progress)
  {
    e_network_join_queue_mode join_queue_mode = network_observer_join_get_join_queue_mode();
    if ((join_queue_mode == _network_join_open_to_join_squad || join_queue_mode == _network_join_process_queued_group_joins) &&
        network_observer_join_number_of_joins_in_queue() != 0)
    {
      join_in_progress = true;
    }
  }
  return join_in_progress;
}

// 0x1264e8
bool network_join_is_any_join_in_progress(void)
{
  c_network_session *squad_session = network_observer_life_cycle_get_squad_session();
  c_network_session *group_session = network_observer_life_cycle_get_group_session();
  c_network_session *session_5c = network_observer_life_cycle_get_session_5c();
  return !session_5c->disconnected()
      || (!group_session->disconnected() && (!network_observer_session_established(group_session) || group_session->is_peer_joining_this_session()))
      || (!squad_session->disconnected() && squad_session->is_peer_joining_this_session());
}

class c_network_link;
class c_network_observer;
class c_network_message_gateway;
class c_network_message_handler;
class c_network_message_type_collection;
class c_network_channel;
struct transport_address;
inline float c_network_time_statistics::average_values_per_second()
{
    check_interval_rollover();
    return (float)m_stored_total.total_values * m_period_inverse_seconds;
}
static __forceinline void network_observer_statistics_reset(c_network_time_statistics *statistics)
{
    statistics->m_total_events = 0;
    statistics->m_total_values = 0;
    statistics->m_current_interval_start_timestamp = 0;
    memset(&statistics->m_current_interval, 0, sizeof(statistics->m_current_interval));
    statistics->m_next_interval_index = 0;
    memset(statistics->m_stored_intervals, 0, sizeof(statistics->m_stored_intervals));
    memset(&statistics->m_stored_total, 0, sizeof(statistics->m_stored_total));
}
static __forceinline void network_observer_statistics_initialize(c_network_time_statistics *statistics, long period_duration_msec)
{
    statistics->m_period_duration_msec = period_duration_msec;
    statistics->m_interval_duration_msec = statistics->m_period_duration_msec / 20;
    statistics->m_period_inverse_seconds = 1000.0f / (float)statistics->m_period_duration_msec;
    network_observer_statistics_reset(statistics);
}

namespace
{
    static __forceinline unsigned long network_observer_time_get()
    {
        if (network_time_globals.time_locked)
            return network_time_globals.time_locked_timestamp;
        return GetTickCount();
    }
    static __forceinline long network_observer_time_since(unsigned long time)
    {
        return (long)(network_observer_time_get() - time);
    }
    static __forceinline void network_observer_record_badness(unsigned __int64 *history, bool bad)
    {
        for (long i = 1; i > 0; --i)
            history[i] = (history[i] << 1) | (history[i - 1] >> 63);
        history[0] <<= 1;
        if (bad)
            history[0] |= 1;
    }
    static __forceinline void network_observer_voice_set_repeater_use(e_voice_repeater_usage usage)
    {
        if (g_voice_interface_globals.initialized)
            g_voice_interface_globals.repeater_use = usage;
    }
}

struct s_network_message_connect_request;

extern "C" {
// match: 0x61fc10: SDK header adoption is blocked by this unit's current types/API arguments: 'in_addr' : 'struct' type redefinition.

}

static __forceinline void network_observer_secure_connection_terminate(const transport_address *address)
{
    in_addr insecure_address;
    if (transport_address_get_insecure_xbox_address(address, &insecure_address))
    {
        e_transport_secure_connection status = transport_secure_connection_status(address);
        if (status == _transport_secure_connection_connecting || status == _transport_secure_connection_established)
            XNetUnregisterInAddr(insecure_address.s_addr);
    }
}

class c_network_observer;
class c_network_link;
class c_network_message_type_collection;
class c_network_message_handler;

__forceinline void c_network_observer::stream_dispose(long observer_index, bool disconnected, const char *reason)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (disconnected && !g_network_configuration.observer.disable_bad_connectivity_anticheating &&
            observer->stream.active && observer->stream.is_simulation)
            quality_statistics_report_badness(observer_index, true, reason);
        if (observer->stream.is_simulation)
            network_observer_bandwidth_monitor_stop(observer_index);
        observer->stream.active = false;
    }


static __forceinline const s_online_managed_session *network_observer_managed_session_get(long session_index)
{
  return &online_session_manager_globals.managed_sessions[session_index];
}

namespace
{
  static inline bool network_observer_session_class_is_squad_established(long session_index)
  {
    bool established = false;
    if (network_observer_managed_session_get(session_index)->session_class == _network_session_class_xbox_live)
      established = true;
    return established;
  }
  static inline bool network_observer_session_is_squad(long session_index)
  {
    bool squad = false;
    bool squad_bit = (network_observer_managed_session_get(session_index)->flags >> _online_managed_session_master_bit) & 1;
    if (squad_bit)
      squad = true;
    return squad;
  }
  static inline void network_observer_voice_set_outgoing_channel_count(long channel_count, long voice_channel_count)
  {
    if (g_voice_interface_globals.initialized)
    {
      g_voice_interface_globals.outgoing_channel_count_in_game = channel_count;
      g_voice_interface_globals.outgoing_channel_count_out_of_game = voice_channel_count;
    }
  }
}

// global random seed

inline long c_network_observer::stream_get_current_latency_threshold(long observer_index, bool growing) const
{
    const s_channel_observer *observer = &m_channel_observers[observer_index];
    long overhead;
    if (!observer->stream.is_simulation)
        overhead = m_configuration->stream_growth_out_of_game_maximum_rtt_increase_msec;
    else
        overhead = growing ? m_configuration->stream_growth_simulation_maximum_rtt_increase_msec : m_configuration->stream_non_growth_simulation_maximum_rtt_increase_msec;
    return overhead;
}

inline void c_network_observer::stream_backoff_update(long observer_index, long backoff_tolerance_bps, long maximum_backoff_level, long backoff_time)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (abs(observer->stream.current_bandwidth_bps - observer->stream.maximum_bandwidth_bps) > backoff_tolerance_bps)
        observer->stream.maximum_bandwidth_find_duplicate_count = 1;
    else
        observer->stream.maximum_bandwidth_find_duplicate_count = observer->stream.maximum_bandwidth_find_duplicate_count + 2 > maximum_backoff_level ? maximum_backoff_level : observer->stream.maximum_bandwidth_find_duplicate_count + 2;
    observer->stream.time_to_grow_bandwidth_base = network_observer_time_get();
    observer->stream.time_to_grow_bandwidth_delta = backoff_time * observer->stream.maximum_bandwidth_find_duplicate_count;
    observer->stream.maximum_bandwidth_bps = observer->stream.current_bandwidth_bps;
    observer->stream.consecutive_probe_failures = 1;
    observer->stream.allocated_bandwidth_bps = observer->stream.current_bandwidth_bps;
    stream_set_bandwidth(observer_index, observer->stream.allocated_bandwidth_bps);
}

static inline long network_observer_clamp_bps_64(int64 n)
{
    if (n > 0x7fffffff)
        return 0x7fffffff;
    if (n < 0)
        return 0;
    return (long)n;
}

static inline long network_observer_overprobe_pin(int64 n, long floor, long ceiling)
{
    if (n < (int64)floor)
        n = (int64)floor;
    if (n > (int64)ceiling)
        n = (int64)ceiling;
    return (long)n;
}

static inline long network_observer_stream_clamp_growth_shift(long probes, long shift, long maximum)
{
    long result = probes >> shift;
    if (result > maximum)
        result = maximum;
    return result;
}

inline void c_network_observer::stream_probe_overhead(long observer_index, long *overhead) const
{
    if (!m_channel_observers[observer_index].stream.is_simulation)
        *overhead = m_configuration->stream_growth_out_of_game_maximum_rtt_increase_msec;
    else
        *overhead = m_configuration->stream_growth_simulation_maximum_rtt_increase_msec;
}

// 0x123978
void c_network_observer::stream_update()
{
    bool channels_changed = false;
    bool thresholds_unknown = false;
    bool reset_successful_probes = false;
    bool voice_active = false;
    bool any_high_priority = false;
    bool any_low_priority = false;
    unsigned long active_streams = 0;
    unsigned long congested_streams = 0;
    unsigned long streams_wants_to_grow = 0;
    unsigned long streams_requiring_bandwidth_mask = 0;
    unsigned long streams_probeable = 0;
    unsigned long streams_backed_off = 0;
    unsigned long streams_unstable = 0;
    unsigned long streams_failed = 0;
    long observer_index;
    unsigned long observer_mask = 1;
    long stream_count = 0;
    long saturated_count = 0;
    long host_count = 0;
    long client_count = 0;
    long requiring_count = 0;
    long probeable_count = 0;
    long total_bandwidth_bps = 0;
    long stable_bandwidth_bps = 0;
    long total_sent_bps = 0;
    unsigned long streams_to_probe = 0;
    bool probe_all = false;

    long backoff_failures = m_configuration->stream_probe_failure_limit;
    long stream_period = m_configuration->mini_period_minimum_duration;
    long minimum_deviation = m_configuration->mini_period_minimum_rtt_deviation;
    long growth_threshold_bps = m_configuration->stream_wants_more_bandwidth_fudge_factor;
    long growth_minimum_bps = m_configuration->stream_wants_more_bandwidth_fudge_factor_small;
    long backoff_time = m_configuration->stream_rebalance_interval_msec;
    long loss_average_shift = m_configuration->packet_loss_rate_gain_bits;
    long loss_deviation_shift = m_configuration->packet_loss_rate_deviation_gain_bits;
    long latency_threshold_base = m_configuration->maximum_rtt_increase_msec;
    long loss_threshold_base = m_configuration->maximum_lost_packet_rate_increase;
    long loss_minimum_deviation = m_configuration->minimum_packet_loss_deviation;
    long loss_minimum_spread = m_configuration->minimum_probe_packet_loss_deviation;
    long backoff_tolerance_bps = m_configuration->stream_maximum_bandwidth_maximum_delta;
    long maximum_backoff_level = m_configuration->stream_maximum_bandwidth_skip_max;

    long growth_base_bps = m_configuration->stream_parameters[_observer_expansion_state_stable].growth_base_bps;
    long growth_shift = m_configuration->stream_parameters[_observer_expansion_state_stable].growth_shift;
    long maximum_growth_shift = m_configuration->stream_parameters[_observer_expansion_state_stable].maximum_growth_shift;
    long probe_time = m_configuration->stream_parameters[_observer_expansion_state_stable].probe_time;
    long recover_time = m_configuration->stream_parameters[_observer_expansion_state_stable].recover_time;
    long settle_time = m_configuration->stream_parameters[_observer_expansion_state_stable].settle_time;
    float settle_scale = m_configuration->stream_parameters[_observer_expansion_state_stable].settle_scale;
    long backoff_bps = m_configuration->stream_parameters[_observer_expansion_state_stable].backoff_bps;
    long stable_time = m_configuration->stream_parameters[_observer_expansion_state_stable].stable_time;
    long overprobe_minimum_bps = m_configuration->stream_parameters[_observer_expansion_state_stable].overprobe_minimum_bps;
    long overprobe_maximum_bps = m_configuration->stream_parameters[_observer_expansion_state_stable].overprobe_maximum_bps;
    long overprobe_percentage = m_configuration->stream_parameters[_observer_expansion_state_stable].overprobe_percentage;

    long measurement_elapsed = network_observer_time_since(m_stream_period_start_timestamp);
    bool measure_bandwidth = measurement_elapsed >= m_configuration->stream_period_maximum_msec;
    bool bandwidth_changed = m_stream_period_restart_flag;
    m_stream_period_restart_flag = false;
    if (measure_bandwidth)
        m_stream_period_start_timestamp = network_observer_time_get();

    bool period_elapsed = network_observer_time_since(m_stream_mini_period_start_timestamp) >= stream_period;
    if (period_elapsed)
        m_stream_mini_period_start_timestamp = network_observer_time_get();

    if (stream_check_stream_channel_connections(&channels_changed))
    {
        measure_bandwidth = true;
        bandwidth_changed = true;
        m_stream_abort_growth = true;
        m_stream_needs_rebalancing = true;
    }

    if (network_join_is_any_join_in_progress_or_join_queue_active())
        m_stream_abort_growth = true;

    if (period_elapsed)
        m_stream_all_streams_are_stable = true;

    for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (observer->state != _observer_state_none && observer->stream.active)
        {
            if ((observer->stream.is_simulation || observer->stream.is_load_bearing) &&
                (observer->stream.time_to_grow_bandwidth_base == 0 || network_observer_time_since(observer->stream.time_to_grow_bandwidth_base) >= observer->stream.time_to_grow_bandwidth_delta))
            {
                long desired_bps;
                if (observer->stream.is_simulation_client)
                    desired_bps = m_configuration->stream_distributed_client_upstream_bandwidth_bps;
                else if (observer->stream.is_simulation_authority)
                    desired_bps = m_configuration->stream_distributed_host_upstream_bandwidth_bps;
                else
                    desired_bps = m_configuration->stream_out_of_game_upstream_bandwidth_bps;

                if (observer->stream.allocated_bandwidth_bps < desired_bps)
                {
                    observer->stream.allocated_bandwidth_bps = desired_bps;
                    observer->stream.time_to_grow_bandwidth_base = network_observer_time_get();
                    if (observer->stream.time_to_grow_bandwidth_delta == 0)
                        observer->stream.time_to_grow_bandwidth_delta = backoff_time;
                    m_stream_needs_rebalancing = true;
                }
            }

            if (observer->stream.is_synchronous && observer->stream.is_synchronous_joining)
                voice_active = true;
            if (observer->stream.is_simulation_authority)
                any_low_priority = true;
            if (observer->stream.is_simulation_client)
                any_high_priority = true;

            stream_count++;
            active_streams |= observer_mask;

            if (stable_bandwidth_bps != -1)
            {
                if (observer->stream.maximum_bandwidth_bps > m_configuration->stream_maximum_bps)
                    stable_bandwidth_bps = -1;
                else
                    stable_bandwidth_bps += observer->stream.maximum_bandwidth_bps;
            }

            observer->stream.saturate_stream = observer->stream.is_simulation || observer->stream.is_load_bearing && m_probe_state != _observer_probe_state_none;
            if (observer->stream.is_simulation)
                host_count++;
            else if (observer->stream.is_load_bearing)
                client_count++;

            long throughput_bps = (long)(observer->transmitted_bytes_statistics.average_values_per_second() * 8.0f);
            total_bandwidth_bps = network_observer_clamp_bps_64((int64)total_bandwidth_bps + (int64)throughput_bps);

            bool wants_to_grow;
            if (observer->stream.saturate_stream)
                wants_to_grow = true;
            else if (observer->stream.is_load_bearing)
                wants_to_grow = observer->stream.current_bandwidth_bps < observer->stream.allocated_bandwidth_bps;
            else if (throughput_bps > growth_threshold_bps)
                wants_to_grow = throughput_bps >= observer->stream.current_bandwidth_bps - growth_threshold_bps;
            else
                wants_to_grow = throughput_bps >= observer->stream.current_bandwidth_bps - growth_minimum_bps;

            if (!observer->stream.has_completed_initial_probe &&
                observer->stream.current_bandwidth_bps < observer->stream.allocated_bandwidth_bps &&
                observer->stream.saturate_stream)
            {
                streams_requiring_bandwidth_mask |= observer_mask;
                requiring_count++;
            }

            if (wants_to_grow && observer->stream.current_bandwidth_bps < observer->stream.allocated_bandwidth_bps)
            {
                streams_wants_to_grow |= observer_mask;
                observer->stream.stream_requires_more_bandwidth = true;
                if (observer->stream.has_completed_initial_probe == 1 && (observer->stream.consecutive_probe_failures == 0 || m_configuration->fast_probe_failed_streams))
                {
                    streams_probeable |= observer_mask;
                    probeable_count++;
                }
                if (observer->stream.congest_at_rtt_msec == -1 || observer->stream.congest_at_lost_packet_rate == -1)
                    thresholds_unknown = true;
            }
            else
            {
                observer->stream.stream_requires_more_bandwidth = false;
            }

            if (observer->stream.consecutive_probe_failures != 0)
                streams_failed |= observer_mask;

            if (observer->stream.allocated_bandwidth_bps != m_configuration->stream_minimum_bps &&
                observer->stream.maximum_bandwidth_bps > m_configuration->stream_maximum_bps)
            {
                streams_unstable |= observer_mask;
            }

            if (period_elapsed)
            {
                if (observer->stream.mini_period_last_maximum_average_rtt != 0 &&
                    observer->stream.mini_period_maximum_average_rtt <= observer->stream.mini_period_last_maximum_average_rtt)
                {
                    m_streams_that_are_still_growing &= ~observer_mask;
                }

                if (observer->stream.mini_period_maximum_average_rtt_fast_deviation != -1)
                    observer->average_rtt_deviation_msec += (observer->stream.mini_period_maximum_average_rtt_fast_deviation - observer->average_rtt_deviation_msec) >>
                        m_configuration->stream_rtt_average_gain_bits;

                do
                {

                    long packets = observer->stream.mini_period_delivered_packet_count;
                    packets += observer->stream.mini_period_lost_packet_count;
                    long packet_loss = -1;
                    if (packets > 0)
                        packet_loss = observer->stream.mini_period_lost_packet_count * 100 / packets;

                    if (packet_loss == -1)
                        break;

                    if (m_configuration->packet_loss_spike_threshold != 0 && packet_loss >= m_configuration->packet_loss_spike_threshold)
                    {
                        if (packets >= m_configuration->packet_loss_spike_minimum_packet_count)
                            observer->stream.packet_loss_spike_count++;
                        if (packets >= m_configuration->packet_loss_spike_minimum_packet_count || m_configuration->packet_loss_spike_skip_averaging_any_spike != 0)
                            break;
                    }

                    long loss_delta = packet_loss - observer->stream.average_lost_packet_rate;
                    observer->stream.average_lost_packet_rate_unshifted += loss_delta;
                    observer->stream.average_lost_packet_rate = observer->stream.average_lost_packet_rate_unshifted >> loss_average_shift;
                    observer->stream.average_lost_packet_rate_deviation += (abs(loss_delta) - observer->stream.average_lost_packet_rate_deviation) >> loss_deviation_shift;
                    observer->stream.average_lost_packet_rate_deviation = MAX(loss_minimum_spread, observer->stream.average_lost_packet_rate_deviation);

                    if (observer->stream.average_lost_packet_rate < observer->stream.period_minimum_lost_packet_rate)
                        observer->stream.period_minimum_lost_packet_rate = observer->stream.average_lost_packet_rate;
                    if (observer->stream.average_lost_packet_rate > observer->stream.period_maximum_lost_packet_rate)
                        observer->stream.period_maximum_lost_packet_rate = observer->stream.average_lost_packet_rate;

                    if (observer->stream.mini_period_initial_lost_packet_rate != -1 && abs(observer->stream.average_lost_packet_rate - observer->stream.mini_period_initial_lost_packet_rate) > observer->stream.average_lost_packet_rate_deviation)
                        m_stream_all_streams_are_stable = false;
                } while (false);

                int64 interval_total = (int64)observer->stream.mini_period_bits_transmitted_game + (int64)observer->stream.mini_period_bits_transmitted_fill + (int64)observer->stream.mini_period_bits_transmitted_voice;
                if (interval_total > 0)
                {
                    observer->stream.packet_data_game_ratio = (long)((int64)observer->stream.mini_period_bits_transmitted_game * 100 / interval_total);
                    observer->stream.packet_data_fill_ratio = (long)((int64)observer->stream.mini_period_bits_transmitted_fill * 100 / interval_total);
                    observer->stream.packet_data_voice_ratio = (long)((int64)observer->stream.mini_period_bits_transmitted_voice * 100 / interval_total);
                }
                else
                {
                    observer->stream.packet_data_game_ratio = 0;
                    observer->stream.packet_data_fill_ratio = 0;
                    observer->stream.packet_data_voice_ratio = 0;
                }

                observer->stream.mini_period_delivered_packet_count = 0;
                observer->stream.mini_period_lost_packet_count = 0;
                observer->stream.mini_period_last_maximum_average_rtt = observer->stream.mini_period_maximum_average_rtt;
                observer->stream.mini_period_maximum_average_rtt_fast_deviation = observer->average_rtt_fast_deviation_msec;
                observer->stream.mini_period_initial_lost_packet_rate = observer->stream.average_lost_packet_rate;
                observer->stream.mini_period_bits_transmitted_game = 0;
                observer->stream.mini_period_bits_transmitted_fill = 0;
                observer->stream.mini_period_bits_transmitted_voice = 0;
                observer->stream.mini_period_initial_rtt_msec = observer->average_rtt_msec;
                observer->stream.mini_period_maximum_average_rtt = observer->average_rtt_msec;
            }

            if (observer->stream.mini_period_initial_rtt_msec != -1)
            {
                long latency_change = abs(observer->average_rtt_msec - observer->stream.mini_period_initial_rtt_msec);
                if (latency_change > m_configuration->stream_stability_deviation_multiplier * MAX(minimum_deviation, observer->average_rtt_deviation_msec) / 100)
                    m_stream_all_streams_are_stable = false;
            }

            if (measure_bandwidth)
            {
                if (!bandwidth_changed)
                {
                    long received_bps = 0;
                    long sent_bps = 0;
                    if (measurement_elapsed > 0)
                    {
                        sent_bps = network_observer_clamp_bps_64((int64)observer->stream.period_throughput_bytes * 8000 / (int64)measurement_elapsed);
                        received_bps = network_observer_clamp_bps_64((int64)observer->stream.period_transmission_bytes * 8000 / (int64)measurement_elapsed);
                        total_sent_bps = network_observer_clamp_bps_64((int64)total_sent_bps + (int64)sent_bps);
                        if (observer->stream.is_simulation)
                            bandwidth_monitor_events(observer_index, received_bps, sent_bps);
                        if (sent_bps > observer->stream.current_bandwidth_bps)
                            sent_bps = observer->stream.current_bandwidth_bps;
                    }

                    bool saturated = !observer->stream.period_bandwidth_restricted || sent_bps >= m_configuration->stream_throughput_satiated_bandwidth_bps;
                    if (saturated && !observer->stream.current_packet_rate_limiting)
                        saturated_count++;

                    if (observer->stream.congest_at_rtt_msec == -1 ||
                        observer->stream.period_maximum_average_rtt_msec - observer->stream.period_minimum_average_rtt_msec <= MAX(observer->average_rtt_deviation_msec, observer->average_rtt_interval_msec))
                    {
                        long latency_overhead = stream_get_current_latency_threshold(observer_index, false);
                        long latency_threshold = (observer->average_rtt_msec + latency_overhead +
                            MAX(observer->average_rtt_deviation_msec, observer->average_rtt_interval_msec) + latency_threshold_base) *
                            m_configuration->stream_congestion_rtt_multiplier / 100;
                        if (observer->stream.congest_at_rtt_msec == -1 || !observer->stream.congest_at_rtt_locked ||
                            latency_threshold < observer->stream.congest_at_rtt_msec)
                        {
                            observer->stream.congest_at_rtt_locked = true;
                            observer->stream.congest_at_rtt_msec = latency_threshold;
                        }
                    }

                    observer->stream.recent_period_transmission_bps = received_bps;
                    observer->stream.recent_period_throughput_bps = sent_bps;
                }

                if (observer->stream.congest_at_lost_packet_rate == -1 || observer->stream.last_known_good_lost_packet_rate_bandwidth_bps == -1 ||
                    observer->stream.period_maximum_lost_packet_rate - observer->stream.period_minimum_lost_packet_rate <= observer->stream.average_lost_packet_rate_deviation)
                {
                    long previous_loss_threshold = observer->stream.congest_at_lost_packet_rate;
                    long loss_deviation = MAX(loss_minimum_deviation, observer->stream.average_lost_packet_rate_deviation);
                    long current_loss_average = observer->stream.average_lost_packet_rate;
                    long loss_threshold = current_loss_average +
                        current_loss_average * m_configuration->packet_loss_deviation_adjustment / 100 +
                        loss_deviation * m_configuration->packet_rate_deviation_adjustment / 100 + loss_threshold_base;

                    if (observer->stream.congest_at_lost_packet_rate == -1 || observer->stream.last_known_good_lost_packet_rate_bandwidth_bps == -1 ||
                        loss_threshold - observer->stream.last_known_good_lost_packet_rate_deviation < observer->stream.last_known_good_lost_packet_rate)
                    {
                        observer->stream.congest_at_lost_packet_rate = loss_threshold;
                    }

                    if (observer->stream.last_known_good_lost_packet_rate_bandwidth_bps != -1 && loss_threshold >= observer->stream.last_known_good_lost_packet_rate)
                    {
                        if (loss_threshold - observer->stream.last_known_good_lost_packet_rate_deviation <= previous_loss_threshold &&
                            observer->stream.last_known_good_lost_packet_rate_bandwidth_bps < observer->stream.current_bandwidth_bps)
                        {
                            observer->stream.last_known_good_lost_packet_rate_bandwidth_bps = observer->stream.current_bandwidth_bps;
                        }
                    }
                    else
                    {
                        observer->stream.last_known_good_lost_packet_rate = loss_threshold;
                        observer->stream.last_known_good_lost_packet_rate_deviation = loss_deviation;
                        observer->stream.last_known_good_lost_packet_rate_bandwidth_bps = observer->stream.current_bandwidth_bps;
                    }
                }

                observer->stream.period_transmission_bytes = 0;
                observer->stream.period_throughput_bytes = 0;
                observer->stream.period_minimum_average_rtt_msec = 9999;
                observer->stream.period_maximum_average_rtt_msec = 0;
                observer->stream.period_start_average_rtt_msec = observer->average_rtt_msec;
                observer->stream.period_minimum_lost_packet_rate = 100;
                observer->stream.period_maximum_lost_packet_rate = 0;
            }

            if (observer->stream.is_simulation || observer->stream.is_load_bearing)
            {
                if (observer->stream.congest_at_rtt_msec != -1 && observer->average_rtt_msec > observer->stream.congest_at_rtt_msec)
                {
                    congested_streams |= observer_mask;
                }
                else if (observer->stream.is_simulation && m_configuration->maximum_rtt_for_automatic_congestion != 0 &&
                    observer->average_rtt_msec >= m_configuration->maximum_rtt_for_automatic_congestion)
                {
                    long packet_rate = (long)observer->stream.current_packet_rate;
                    if (packet_rate >= m_configuration->minimum_packet_rate_for_automatic_congestion)
                        congested_streams |= observer_mask;
                }

                if (observer->stream.congest_at_lost_packet_rate != -1 && observer->stream.average_lost_packet_rate > observer->stream.congest_at_lost_packet_rate)
                    congested_streams |= observer_mask;
            }
        }
    }

    m_has_simulation_stream = host_count != 0;

    if (measure_bandwidth && !bandwidth_changed)
        record_throughput_bandwidth(total_sent_bps, stream_count, saturated_count, measurement_elapsed);

    if (m_probe_state == _observer_probe_state_none && total_bandwidth_bps > m_bandwidth_maximum_throughput_bps)
        m_bandwidth_maximum_throughput_bps = total_bandwidth_bps;

    bool throttle_expired = true;
    if (m_time_of_end_of_last_probe != -1)
    {
        if (!any_high_priority)
        {
            m_time_of_end_of_last_probe = -1;
        }
        else if (m_time_to_delay_next_probe == -1)
        {
            throttle_expired = false;
            long throttle_duration = m_configuration->client_probe_additional_client_delay_msec * (stream_count - 1) + m_configuration->client_probe_base_delay_msec;
            m_time_to_delay_next_probe = throttle_duration +
                random_range(get_local_random_seed_address(), -m_configuration->client_probe_variability,
                    m_configuration->client_probe_variability) *
                    throttle_duration / 100;
        }
        else if (network_observer_time_since(m_time_of_end_of_last_probe) < m_time_to_delay_next_probe)
        {
            throttle_expired = false;
        }
        else
        {
            m_time_of_end_of_last_probe = -1;
            m_time_to_delay_next_probe = -1;
        }
    }

    if (m_configuration->round_robin_probes)
    {
        unsigned long unprobed_streams = streams_wants_to_grow & ~m_recently_probed_streams;
        if (unprobed_streams == 0)
        {
            m_recently_probed_streams = 0;
        }
        else
        {
            streams_wants_to_grow = unprobed_streams & ~streams_probeable;
            if (streams_wants_to_grow == 0)
                streams_wants_to_grow = unprobed_streams;
        }
    }

    long expansion_state = m_expansion_state;
    if (m_probe_state == _observer_probe_state_none)
    {
        m_stream_abort_growth = false;
        if (congested_streams != 0)
        {
            m_probe_state = _observer_probe_state_throttle;
            m_time_of_probe = -1;
        }
        else if (!m_stream_needs_rebalancing && network_observer_time_since(m_time_of_expansion) < backoff_time)
        {
            if (thresholds_unknown)
            {
                expansion_state = _observer_expansion_state_stable;
            }
            else if (network_join_is_any_join_in_progress_or_join_queue_active())
            {
                expansion_state = _observer_expansion_state_stable;
                m_stream_abort_growth = true;
            }
            else if (!m_stream_all_streams_are_stable)
            {
                expansion_state = _observer_expansion_state_stable;
            }
            else if (streams_wants_to_grow == 0)
            {
                expansion_state = _observer_expansion_state_stable;
            }
            else if (!throttle_expired)
            {
                expansion_state = _observer_expansion_state_stable;
            }
            else if (streams_requiring_bandwidth_mask != 0)
            {
                expansion_state = _observer_expansion_state_initial;
            }
            else if (streams_probeable != 0 && probeable_count > 1 && (streams_wants_to_grow & ~streams_probeable) == 0)
            {
                expansion_state = _observer_expansion_state_fast;
                if (m_expansion_state != _observer_expansion_state_fast)
                    reset_successful_probes = true;
            }
            else
            {
                expansion_state = _observer_expansion_state_slow;
            }
        }
        else
        {
            m_stream_needs_rebalancing = false;
            expansion_state = _observer_expansion_state_balance;
            m_time_of_expansion = network_observer_time_get();
        }
    }

    switch (m_expansion_state)
    {
    case _observer_expansion_state_stable:
        if (m_probe_state == _observer_probe_state_none && expansion_state != _observer_expansion_state_stable)
            m_expansion_state = expansion_state;
        break;
    case _observer_expansion_state_initial:
        if (m_probe_state == _observer_probe_state_none)
        {
            if (expansion_state != _observer_expansion_state_initial)
            {
                m_expansion_state = expansion_state;
            }
            else
            {
                m_probe_state = _observer_probe_state_start;
                m_time_of_probe = -1;
                streams_to_probe = streams_requiring_bandwidth_mask;
                streams_probeable = streams_requiring_bandwidth_mask;
                probe_all = (streams_failed & streams_requiring_bandwidth_mask) == 0;
            }
        }
        growth_base_bps = m_configuration->stream_parameters[_observer_expansion_state_initial].growth_base_bps;
        growth_shift = m_configuration->stream_parameters[_observer_expansion_state_initial].growth_shift;
        maximum_growth_shift = m_configuration->stream_parameters[_observer_expansion_state_initial].maximum_growth_shift;
        probe_time = m_configuration->stream_parameters[_observer_expansion_state_initial].probe_time;
        recover_time = m_configuration->stream_parameters[_observer_expansion_state_initial].recover_time;
        settle_time = m_configuration->stream_parameters[_observer_expansion_state_initial].settle_time;
        settle_scale = m_configuration->stream_parameters[_observer_expansion_state_initial].settle_scale;
        backoff_bps = m_configuration->stream_parameters[_observer_expansion_state_initial].backoff_bps;
        stable_time = m_configuration->stream_parameters[_observer_expansion_state_initial].stable_time;
        overprobe_minimum_bps = m_configuration->stream_parameters[_observer_expansion_state_initial].overprobe_minimum_bps;
        overprobe_maximum_bps = m_configuration->stream_parameters[_observer_expansion_state_initial].overprobe_maximum_bps;
        overprobe_percentage = m_configuration->stream_parameters[_observer_expansion_state_initial].overprobe_percentage;
        break;
    case _observer_expansion_state_fast:
        if (m_probe_state == _observer_probe_state_throttle)
        {
            m_expansion_state = _observer_expansion_state_slow;
        }
        else if (m_probe_state == _observer_probe_state_none)
        {
            if (expansion_state != _observer_expansion_state_fast)
            {
                m_expansion_state = expansion_state;
            }
            else
            {
                m_time_of_probe = -1;
                streams_to_probe = streams_wants_to_grow;
                probe_all = true;
                m_probe_state = _observer_probe_state_start;
            }
        }
        growth_base_bps = m_configuration->stream_parameters[_observer_expansion_state_fast].growth_base_bps;
        growth_shift = m_configuration->stream_parameters[_observer_expansion_state_fast].growth_shift;
        maximum_growth_shift = m_configuration->stream_parameters[_observer_expansion_state_fast].maximum_growth_shift;
        probe_time = m_configuration->stream_parameters[_observer_expansion_state_fast].probe_time;
        recover_time = m_configuration->stream_parameters[_observer_expansion_state_fast].recover_time;
        settle_time = m_configuration->stream_parameters[_observer_expansion_state_fast].settle_time;
        settle_scale = m_configuration->stream_parameters[_observer_expansion_state_fast].settle_scale;
        backoff_bps = m_configuration->stream_parameters[_observer_expansion_state_fast].backoff_bps;
        stable_time = m_configuration->stream_parameters[_observer_expansion_state_fast].stable_time;
        overprobe_minimum_bps = m_configuration->stream_parameters[_observer_expansion_state_fast].overprobe_minimum_bps;
        overprobe_maximum_bps = m_configuration->stream_parameters[_observer_expansion_state_fast].overprobe_maximum_bps;
        overprobe_percentage = m_configuration->stream_parameters[_observer_expansion_state_fast].overprobe_percentage;
        break;
    case _observer_expansion_state_slow:
        if (m_probe_state == _observer_probe_state_none)
        {
            if (expansion_state != _observer_expansion_state_slow)
            {
                m_expansion_state = expansion_state;
            }
            else
            {
                m_time_of_probe = -1;
                streams_to_probe = streams_wants_to_grow;
                probe_all = false;
                m_probe_state = _observer_probe_state_start;
            }
        }
        growth_base_bps = m_configuration->stream_parameters[_observer_expansion_state_slow].growth_base_bps;
        growth_shift = m_configuration->stream_parameters[_observer_expansion_state_slow].growth_shift;
        maximum_growth_shift = m_configuration->stream_parameters[_observer_expansion_state_slow].maximum_growth_shift;
        probe_time = m_configuration->stream_parameters[_observer_expansion_state_slow].probe_time;
        recover_time = m_configuration->stream_parameters[_observer_expansion_state_slow].recover_time;
        settle_time = m_configuration->stream_parameters[_observer_expansion_state_slow].settle_time;
        settle_scale = m_configuration->stream_parameters[_observer_expansion_state_slow].settle_scale;
        backoff_bps = m_configuration->stream_parameters[_observer_expansion_state_slow].backoff_bps;
        stable_time = m_configuration->stream_parameters[_observer_expansion_state_slow].stable_time;
        overprobe_minimum_bps = m_configuration->stream_parameters[_observer_expansion_state_slow].overprobe_minimum_bps;
        overprobe_maximum_bps = m_configuration->stream_parameters[_observer_expansion_state_slow].overprobe_maximum_bps;
        overprobe_percentage = m_configuration->stream_parameters[_observer_expansion_state_slow].overprobe_percentage;
        break;
    case _observer_expansion_state_balance:
        if (m_probe_state == _observer_probe_state_none)
        {
            m_expansion_state = network_observer_stream_balance_all_stream_bandwidth(this, total_bandwidth_bps, stable_bandwidth_bps,
                streams_unstable == 0 && stream_count > 0, voice_active, stream_count, host_count, client_count,
                streams_wants_to_grow, requiring_count);
            m_recently_probed_streams = 0;
        }
        break;
    }

    switch (m_probe_state)
    {
    case _observer_probe_state_start:
        if (m_stream_abort_growth)
        {
            m_probe_state = _observer_probe_state_none;
            m_time_of_probe = -1;
        }
        else
        {
            unsigned long probe_mask = 0;
            long lowest_target_bps = 0x7FFFFFFF;
            long lowest_bandwidth_bps = 0;
            long probe_class = -1;
            long probe_count = 0;
            long maximum_growth_bps;
            if (total_bandwidth_bps < m_allocated_upstream_bandwidth && m_bandwidth_estimate_reliable)
                maximum_growth_bps = m_configuration->maximum_aggressive_total_growth_bandwidth_bps;
            else
                maximum_growth_bps = m_configuration->maximum_cautious_total_growth_bandwidth_bps;

            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (streams_to_probe & observer_mask)
                {
                    long current_bandwidth_bps = observer->stream.current_bandwidth_bps;
                    long successful_probes = observer->stream.consecutive_probe_successes;
                    long maximum_shift = maximum_growth_shift;
                    if (observer->stream.is_synchronous && observer->stream.is_synchronous_joining)
                        maximum_shift = m_configuration->synchronous_joining_maximum_stream_growth_shift;

                    long stream_growth_shift = network_observer_stream_clamp_growth_shift(successful_probes, growth_shift, maximum_shift);
                    long total_growth_shift = total_bandwidth_bps >> m_configuration->stream_growth_base_upstream_shift;
                    if (total_growth_shift > m_configuration->stream_growth_base_upstream_shift_max)
                        total_growth_shift = m_configuration->stream_growth_base_upstream_shift_max;
                    stream_growth_shift = MAX(total_growth_shift, stream_growth_shift);

                    long growth_bps = growth_base_bps << stream_growth_shift;
                    if (growth_bps > maximum_growth_bps)
                        growth_bps = maximum_growth_bps;
                    long target_bps = network_observer_clamp_bps_64((int64)current_bandwidth_bps + (int64)growth_bps);
                    if (target_bps < lowest_target_bps)
                    {
                        lowest_bandwidth_bps = current_bandwidth_bps;
                        lowest_target_bps = target_bps;
                        probe_class = observer->stream.consecutive_probe_successes > m_configuration->maximum_consecutive_probe_successes
                            ? m_configuration->maximum_consecutive_probe_successes : observer->stream.consecutive_probe_successes;
                        probe_mask = observer_mask;
                        probe_count = 1;
                    }
                }
            }

            if (probe_count <= 0)
            {
                m_probe_state = _observer_probe_state_none;
                m_time_of_probe = -1;
                break;
            }

            if (probe_all)
            {
                unsigned long candidates = streams_to_probe;
                if (m_configuration->round_robin_probes)
                    candidates |= streams_probeable;
                else
                    probe_class = -1;

                while (lowest_target_bps > lowest_bandwidth_bps)
                {
                    unsigned long grow_mask = probe_mask;
                    long requiring_count = probe_count;
                    int64 total_available_bandwidth = (int64)lowest_target_bps - (int64)lowest_bandwidth_bps;

                    observer_mask = 1;
                    for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
                    {
                        s_channel_observer *candidate = &m_channel_observers[observer_index];
                        if ((candidates & observer_mask) && !(grow_mask & observer_mask))
                        {
                            const long &candidate_bps = candidate->stream.current_bandwidth_bps;
                            long candidate_class = candidate->stream.consecutive_probe_successes > m_configuration->maximum_consecutive_probe_successes
                                ? m_configuration->maximum_consecutive_probe_successes : candidate->stream.consecutive_probe_successes;
                            if (candidate_bps < lowest_target_bps && candidate_bps >= lowest_bandwidth_bps &&
                                candidate_bps < candidate->stream.allocated_bandwidth_bps &&
                                candidate_bps < m_configuration->stream_minimum_great_bandwidth_bps &&
                                (probe_class == -1 || candidate_class == probe_class))
                            {
                                grow_mask |= observer_mask;
                                total_available_bandwidth += (int64)lowest_target_bps - (int64)candidate_bps;
                                requiring_count++;
                            }
                        }
                    }

                    if (total_available_bandwidth <= (int64)maximum_growth_bps)
                    {
                        probe_mask = grow_mask;
                        probe_count = requiring_count;
                        break;
                    }
                    lowest_target_bps -= (long)((total_available_bandwidth - (int64)maximum_growth_bps + (int64)requiring_count - 1) / (int64)requiring_count);
                }
            }

            m_recently_probed_streams |= probe_mask;

            long overprobe_bps = network_observer_overprobe_pin(
                                     (int64)total_bandwidth_bps * (int64)overprobe_percentage / 100, overprobe_minimum_bps, overprobe_maximum_bps) /
                probe_count;
            if (m_configuration->check_single_stream_overprobe)
            {
                observer_mask = 1;
                for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
                {
                    if (probe_mask & observer_mask)
                    {
                        s_channel_observer *observer = &m_channel_observers[observer_index];
                        long limit_bps = network_observer_overprobe_pin(
                            (int64)observer->stream.current_bandwidth_bps * (int64)overprobe_percentage * (int64)host_count / 100, overprobe_minimum_bps,
                            overprobe_maximum_bps);
                        if (limit_bps / probe_count < overprobe_bps)
                            overprobe_bps = limit_bps / probe_count;
                    }
                }
            }

            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                if (probe_mask & observer_mask)
                {
                    s_channel_observer *observer = &m_channel_observers[observer_index];
                    if (reset_successful_probes)
                        observer->stream.consecutive_probe_successes = 0;

                    long bandwidth_bps = lowest_target_bps;
                    if (bandwidth_bps > observer->stream.allocated_bandwidth_bps)
                        bandwidth_bps = observer->stream.allocated_bandwidth_bps;
                    bandwidth_bps = MAX(bandwidth_bps, m_configuration->stream_minimum_bps);
                    observer->stream.probe_previous_bandwidth = observer->stream.current_bandwidth_bps;
                    long latency_overhead;
                    stream_probe_overhead(observer_index, &latency_overhead);
                    long latency_deviation = MAX(observer->average_rtt_deviation_msec, observer->average_rtt_interval_msec);
                    observer->stream.probe_maximum_rtt_msec = observer->average_rtt_msec + latency_deviation + latency_overhead + latency_threshold_base;
                    observer->stream.overprobe_bps = overprobe_bps;
                    stream_set_bandwidth(observer_index, network_observer_clamp_bps_64((int64)bandwidth_bps + (int64)overprobe_bps));
                }
            }

            for (observer_index = 0; observer_index < 32; observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                {
                    if (m_configuration->use_deviation_only_for_related_rtt_timeout)
                        observer->stream.related_probe_maximum_rtt_msec = observer->average_rtt_msec +
                            m_configuration->stream_stability_deviation_multiplier * observer->average_rtt_deviation_msec / 100;
                    else
                        observer->stream.related_probe_maximum_rtt_msec = observer->average_rtt_msec + MAX(observer->average_rtt_deviation_msec, observer->average_rtt_interval_msec);
                }
            }

            m_time_of_probe = network_observer_time_get();
            m_time_of_probe_delay = 0;
            m_probe_state = _observer_probe_state_probe;
            m_stream_period_restart_flag = true;
        }
        break;

    case _observer_probe_state_probe:
    {
        long probe_elapsed = network_observer_time_since(m_time_of_probe);
        unsigned long probe_congested = congested_streams;
        bool congested = probe_congested != 0;
        bool all_spiking = false;
        if (congested || probe_elapsed >= recover_time)
        {
            if (m_streams_that_are_still_growing != 0)
                m_time_of_probe_delay = probe_elapsed;

            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active &&
                    observer->stream.probe_previous_bandwidth != -1 && observer->stream.probe_maximum_rtt_msec != -1 &&
                    observer->average_rtt_msec > observer->stream.probe_maximum_rtt_msec)
                {
                    congested = true;
                    probe_congested |= observer_mask;
                }
            }
        }
        else
        {
            m_streams_that_are_still_growing = active_streams;
        }

        if (congested)
        {
            bool any_spiking = false;
            all_spiking = true;
            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                {
                    if (observer->stream.related_probe_maximum_rtt_msec == -1 || observer->average_rtt_msec <= observer->stream.related_probe_maximum_rtt_msec)
                    {
                        all_spiking = false;
                    }
                    else
                    {
                        any_spiking = true;
                        probe_congested |= observer_mask;
                    }
                }
            }
            if (!any_spiking)
                all_spiking = false;
        }

        if (!congested && !m_stream_all_streams_are_stable)
            m_time_of_probe_delay = probe_elapsed;

        if (congested || m_stream_abort_growth)
        {
            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                {
                    if (observer->stream.probe_previous_bandwidth != -1)
                    {
                        if (!m_stream_abort_growth && (m_configuration->fail_all_member_probes_together || (probe_congested & observer_mask)))
                        {
                            observer->stream.consecutive_probe_successes = 0;
                            observer->stream.consecutive_probe_failures++;
                        }
                        observer->stream.overprobe_bps = 0;
                        stream_set_bandwidth(observer_index, observer->stream.probe_previous_bandwidth);
                        observer->stream.probe_previous_bandwidth = -1;
                        streams_backed_off |= observer_mask;
                    }
                    else
                    {
                        if (!all_spiking && (m_configuration->stream_fail_all_failed_related_probes == 0 || observer->stream.related_probe_maximum_rtt_msec == -1 ||
                            observer->average_rtt_msec <= observer->stream.related_probe_maximum_rtt_msec))
                        {
                            continue;
                        }
                        observer->stream.consecutive_probe_successes = 0;
                        observer->stream.consecutive_probe_failures++;
                        streams_backed_off |= observer_mask;
                    }
                }
            }

            if (!congested)
            {
                m_probe_state = _observer_probe_state_none;
                m_time_of_probe = -1;
                break;
            }
            else
            {
                if (all_spiking && any_low_priority)
                {
                    if (m_bandwidth_congestion_bps == -1)
                        m_bandwidth_congestion_bps = m_allocated_upstream_bandwidth;
                    m_bandwidth_congestion_bps += (total_bandwidth_bps - m_bandwidth_congestion_bps) >> m_configuration->stream_congestion_bandwidth_average_gain_bits;
                }
                m_probe_state = _observer_probe_state_settle;
            }

            m_time_of_probe = -1;
        }
        else if ((unsigned long)network_observer_time_since(m_time_of_probe) >= probe_time + m_time_of_probe_delay)
        {
            for (observer_index = 0; observer_index < 32; observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                {
                    if (observer->stream.probe_previous_bandwidth != -1)
                    {
                        observer->stream.has_completed_initial_probe = 1;
                        observer->stream.consecutive_probe_failures = 0;
                        observer->stream.consecutive_probe_successes++;
                        if (observer->stream.overprobe_bps != 0)
                        {
                            stream_set_bandwidth(observer_index, observer->stream.current_bandwidth_bps - observer->stream.overprobe_bps);
                            observer->stream.overprobe_bps = 0;
                        }
                        observer->stream.maximum_bandwidth_bps = MAX(observer->stream.maximum_bandwidth_bps, observer->stream.current_bandwidth_bps);
                        observer->stream.probe_previous_bandwidth = -1;
                        observer->stream.probe_maximum_rtt_msec = -1;
                    }
                    observer->stream.related_probe_maximum_rtt_msec = -1;
                }
            }
            m_probe_state = _observer_probe_state_none;
            m_time_of_probe = -1;
            m_time_of_end_of_last_probe = network_observer_time_get();
        }
        break;
    }

    case _observer_probe_state_settle:
    {
        bool settled = false;
        if (m_time_of_probe == -1)
            m_time_of_probe = network_observer_time_get();
        else if (network_observer_time_since(m_time_of_probe) >= settle_time)
            settled = true;

        if (settled)
        {
            for (observer_index = 0; observer_index < 32; observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                {
                    observer->last_acknowledgement_timestamp = network_observer_time_get();
                    if (observer->stream.probe_previous_bandwidth != -1)
                    {
                        stream_set_bandwidth(observer_index, observer->stream.probe_previous_bandwidth);
                        observer->stream.probe_previous_bandwidth = -1;
                    }
                    observer->stream.probe_maximum_rtt_msec = -1;
                    observer->stream.related_probe_maximum_rtt_msec = -1;
                }
            }
            m_probe_state = _observer_probe_state_recover;
            m_time_of_probe = -1;
        }
        else
        {
            for (observer_index = 0; observer_index < 32; observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active &&
                    (observer->stream.is_simulation || observer->stream.is_load_bearing) && observer->stream.probe_previous_bandwidth == -1)
                {
                    long current_bps = observer->stream.current_bandwidth_bps;
                    long bandwidth_bps = (long)(current_bps * settle_scale + 0.5f);
                    bandwidth_bps = MAX(bandwidth_bps, m_configuration->stream_minimum_bps);
                    bandwidth_bps = bandwidth_bps > observer->stream.allocated_bandwidth_bps ? observer->stream.allocated_bandwidth_bps : bandwidth_bps;
                    observer->stream.probe_previous_bandwidth = current_bps;
                    if (bandwidth_bps < current_bps)
                        observer->stream.recent_period_throughput_bps = -1;
                    stream_set_bandwidth(observer_index, bandwidth_bps);
                }
            }
        }
        break;
    }

    case _observer_probe_state_recover:
    {
        bool recovered = false;
        if (congested_streams != 0)
        {
            m_probe_state = _observer_probe_state_throttle;
            m_time_of_probe = -1;
        }
        else
        {
            if (!m_stream_abort_growth)
            {
                if (m_time_of_probe == -1)
                {
                    m_time_of_probe = network_observer_time_get();
                    break;
                }
                if (network_observer_time_since(m_time_of_probe) < stable_time / 2)
                {
                    m_streams_that_are_still_growing = active_streams;
                    if (!m_stream_all_streams_are_stable)
                        m_time_of_probe_delay = network_observer_time_since(m_time_of_probe);
                    break;
                }
                if (!m_stream_all_streams_are_stable || m_streams_that_are_still_growing != 0)
                {
                    m_time_of_probe_delay = network_observer_time_since(m_time_of_probe);
                    break;
                }
                if ((unsigned long)network_observer_time_since(m_time_of_probe) < m_time_of_probe_delay + stable_time)
                    break;
                recovered = congested_streams == 0;
            }
            else
                recovered = congested_streams == 0;
        }

        if (recovered)
        {
            for (observer_index = 0; observer_index < 32; observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active)
                    observer->stream.consecutive_congested_bandwidth_throttles = 0;
            }
            m_probe_state = _observer_probe_state_none;
            m_time_of_probe = -1;
            m_time_of_end_of_last_probe = network_observer_time_get();
            break;
        }
    }
        // fall through

    case _observer_probe_state_throttle:
        if (any_low_priority && congested_streams == active_streams)
        {
            if (m_bandwidth_congestion_bps == -1)
                m_bandwidth_congestion_bps = m_allocated_upstream_bandwidth;
            m_bandwidth_congestion_bps += (total_bandwidth_bps - m_bandwidth_congestion_bps) >> m_configuration->stream_congestion_bandwidth_average_gain_bits;
        }

        while (congested_streams != 0)
        {
            bool bandwidth_reduced = false;
            observer_mask = 1;
            for (observer_index = 0; observer_index < 32; observer_mask <<= 1, observer_index++)
            {
                s_channel_observer *observer = &m_channel_observers[observer_index];
                if (observer->state != _observer_state_none && observer->stream.active && (observer->stream.is_simulation || observer->stream.is_load_bearing))
                {
                    long acknowledged_bps = (long)(observer->acknowledged_bytes_statistics.average_values_per_second() * 8.0f);
                    long bandwidth_bps;
                    if (congested_streams & observer_mask)
                    {
                        bandwidth_bps = network_observer_clamp_bps_64((int64)observer->stream.current_bandwidth_bps * (int64)m_configuration->throttle_congested_stream_bandwidth_multiplier / 100);
                        bandwidth_bps = bandwidth_bps > acknowledged_bps ? acknowledged_bps : bandwidth_bps;
                        bandwidth_bps = bandwidth_bps > observer->stream.current_bandwidth_bps - backoff_bps
                            ? observer->stream.current_bandwidth_bps - backoff_bps : bandwidth_bps;
                        bandwidth_bps = MAX(bandwidth_bps, m_configuration->stream_minimum_bps);
                        bandwidth_bps = bandwidth_bps > observer->stream.allocated_bandwidth_bps ? observer->stream.allocated_bandwidth_bps : bandwidth_bps;
                        if (m_configuration->release_throttle_lock_on_first_congest)
                            observer->stream.congest_at_rtt_locked = false;
                        observer->stream.consecutive_probe_successes = 0;
                        observer->stream.consecutive_congested_bandwidth_throttles++;
                        observer->stream.consecutive_probe_failures = m_configuration->mark_throttled_stream_with_one_failure != false;
                    }
                    else
                    {
                        bandwidth_bps = network_observer_clamp_bps_64((int64)observer->stream.current_bandwidth_bps * (int64)m_configuration->throttle_noncongested_stream_bandwidth_multiplier / 100);
                        bandwidth_bps = MAX(bandwidth_bps, m_configuration->stream_minimum_bps);
                        bandwidth_bps = bandwidth_bps > observer->stream.allocated_bandwidth_bps ? observer->stream.allocated_bandwidth_bps : bandwidth_bps;
                    }

                    if (observer->stream.last_known_good_lost_packet_rate_bandwidth_bps != -1 &&
                        (bandwidth_bps <= observer->stream.last_known_good_lost_packet_rate_bandwidth_bps || bandwidth_bps <= m_configuration->stream_minimum_bps))
                    {
                        observer->stream.last_known_good_lost_packet_rate_bandwidth_bps = -1;
                    }

                    m_stream_period_restart_flag = true;
                    observer->stream.recent_period_throughput_bps = -1;
                    if (bandwidth_bps != observer->stream.current_bandwidth_bps)
                    {
                        if (m_configuration->generate_stream_events)
                            observer->transmitted_bytes_statistics.average_values_per_second();
                        stream_set_bandwidth(observer_index, bandwidth_bps);
                        bandwidth_reduced = true;
                    }
                    else if (congested_streams & observer_mask)
                    {
                        observer->stream.congest_at_rtt_locked = false;
                    }
                }
            }

            if (bandwidth_reduced || congested_streams == 0xFFFFFFFF || !m_configuration->do_collateral_last_resort_throttle)
                break;
            congested_streams = 0xFFFFFFFF;
        }

        m_stream_needs_rebalancing = true;
        m_probe_state = _observer_probe_state_settle;
        m_time_of_probe = -1;
        break;
    }

    if (streams_backed_off != 0)
    {
        observer_mask = 1;
        for (observer_index = 0; observer_index < 32; observer_mask *= 2, observer_index++)
        {
            s_channel_observer *observer = &m_channel_observers[observer_index];
            if ((streams_backed_off & observer_mask) && observer->state != _observer_state_none && observer->stream.active &&
                observer->stream.consecutive_probe_failures >= backoff_failures)
            {
                stream_backoff_update(observer_index, backoff_tolerance_bps, maximum_backoff_level, backoff_time);
            }
        }
    }
}

// 0x125e10
bool c_network_observer::stream_check_stream_channel_connections(bool *out_reset_streams)
{
    bool any_stream_changed = false;
    bool use_stream_control = m_online_network_environment;
    bool all_changed = true;
    bool simulation_attached = false;
    bool voice_changed = false;
    bool voice_disabled = !use_stream_control;

    for (long observer_index = 0; observer_index < 32; observer_index++)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (observer->state != _observer_state_none)
        {
            bool changed = false;
            bool was_attached = false;
            bool stream_control = use_stream_control;
            long priority = 0;
            for (long owner_index = 0; owner_index < 4; owner_index++)
            {
                if (observer->owner_flags & (1 << owner_index))
                {
                    c_network_observer_owner *owner = m_owners[owner_index].owner;
                    long owner_priority = owner->get_stream_priority(observer_index);
                    if (owner_priority > priority)
                        priority = owner_priority;
                }
            }

            bool client = priority >= 1;
            bool voice = priority >= 2;
            bool voice_active = priority >= 3;
            if (voice && !voice_active)
                stream_control = false;
            if (!stream_control)
                voice_disabled = true;

            c_network_channel *channel = &observer->channel;
            if (observer->stream.active)
            {
                was_attached = observer->stream.is_simulation;
                if (!stream_control || !channel->connected() ||
                    channel->simulation_attached() != observer->stream.is_simulation ||
                    channel->simulation_is_authority() != observer->stream.is_simulation_authority)
                {
                    stream_dispose(observer_index, !channel->connected(), "connection disconnected");
                    changed = true;
                }
            }
            if (channel->connected() && stream_control && !observer->stream.active)
            {
                stream_initialize(observer_index);
                changed = true;
            }

            if (observer->stream.active)
            {
                if (!was_attached && observer->stream.is_simulation)
                    simulation_attached = true;
                if (client != observer->stream.is_load_bearing)
                {
                    observer->stream.is_load_bearing = client;
                    if (!observer->stream.is_simulation)
                        changed = true;
                }
                if (voice != observer->stream.is_synchronous || voice_active != observer->stream.is_synchronous_joining)
                {
                    if (voice_active != observer->stream.is_synchronous_joining)
                        voice_changed = true;
                    changed = true;
                    observer->stream.is_synchronous = voice;
                    observer->stream.is_synchronous_joining = voice_active;
                    observer->stream.has_set_initial_bandwidth = false;
                }
            }

            if (changed)
                any_stream_changed = true;
            else
                all_changed = false;
        }
    }

    if (voice_disabled)
        network_observer_voice_set_outgoing_channel_count(15, 15);

    if (simulation_attached)
    {
        bool group_session = false;
        for (long owner_index = 0; owner_index <= 2; owner_index++)
        {
            long session_index = m_owners[owner_index].managed_session_index;
            if (session_index != -1 && network_observer_session_class_is_squad_established(session_index) && !network_observer_session_is_squad(session_index))
            {
                group_session = true;
                break;
            }
        }
        for (long observer_index = 0; observer_index < 32; observer_index++)
        {
            s_channel_observer *observer = &m_channel_observers[observer_index];
            if (observer->state != _observer_state_none && observer->stream.active && observer->stream.is_simulation)
            {
                if (!group_session)
                {
                    if (observer->stream.is_simulation_authority)
                        observer->badness_was_ever_game_squad_host = true;
                    else
                        observer->badness_was_ever_game_squad_client = true;
                }
                else
                {
                    if (observer->stream.is_simulation_authority)
                        observer->badness_was_ever_game_group_host = true;
                    else
                        observer->badness_was_ever_game_group_client = true;
                }
            }
        }
    }

    if (voice_changed)
    {
        for (long observer_index = 0; observer_index < 32; observer_index++)
        {
            s_channel_observer *observer = &m_channel_observers[observer_index];
            if (observer->state != _observer_state_none && observer->stream.active &&
                observer->stream.is_simulation && observer->stream.is_synchronous)
            {
                observer->stream.has_set_initial_bandwidth = false;
            }
        }
    }

    *out_reset_streams = all_changed;
    return any_stream_changed;
}

// 0x1265d8
void c_network_observer::record_throughput_bandwidth(long throughput_bps, long stream_count, long satiated_stream_count, long period_duration)
{
  if (stream_count > 0) {
    bool saturated = (float)satiated_stream_count > m_configuration->stream_throughput_satiated_stream_fraction * (float)stream_count;
    if (m_bandwidth_satiation_timestamp == -1 || m_bandwidth_satiation_setting != saturated) {
      m_bandwidth_satiation_setting = saturated;
      m_bandwidth_satiation_timestamp = network_observer_time_get();
    }
    if (network_observer_time_since(m_bandwidth_satiation_timestamp) >= m_configuration->stream_satiation_timeout_msec) {
      m_bandwidth_satiation_count[m_bandwidth_satiation_setting]++;
      m_bandwidth_satiation_timestamp = network_observer_time_get();
    }
  }
  if (throughput_bps > m_bandwidth_maximum_throughput_bps)
    m_bandwidth_maximum_throughput_bps = throughput_bps;
  if (m_bandwidth_congestion_bps != -1 && throughput_bps > m_bandwidth_congestion_bps)
    m_bandwidth_congestion_bps += (throughput_bps - m_bandwidth_congestion_bps) >>
        m_configuration->stream_congestion_bandwidth_average_gain_bits;
}

// 0x126758
void c_network_observer::update_voice_repeater_use()
{
    bool forced = false;
    bool host_use = false;
    bool client_use = false;
    long usage = _voice_repeater_usage_none;
    for (long observer_index = 0; observer_index < 32; observer_index++)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (observer->state != _observer_state_none && observer->stream.active)
        {
            host_use = host_use | (observer->stream.is_simulation && observer->stream.is_simulation_authority);
            client_use = client_use | (observer->stream.is_simulation && observer->stream.recent_period_bandwidth_restricted);
        }
    }
    if (host_use)
    {
        if (forced)
            usage = _voice_repeater_usage_forced;
        else
            usage = _voice_repeater_usage_preferred;
    }
    else if (g_network_configuration.clients_can_be_preferred_consumers_of_voice_repeater && (forced || client_use))
    {
        usage = _voice_repeater_usage_preferred;
    }
    network_observer_voice_set_repeater_use((e_voice_repeater_usage)usage);
}

// 0x3ca598
// Whether the owner's entry is past the game's time, or any of its four items is flagged 0x20. The
bool network_owner_entry_is_pending(c_network_session_membership *membership, long index)
{
  bool result = false;
  s_network_session_peer *entry = &membership->m_shared_network_membership.peers[index];
  if (entry->properties.client_badness_rating > g_network_configuration.observer.client_badness_rating_threshold)
    result = true;
  else {
    for (unsigned long i = 0; i < 4; i++) {
      long item_index = entry->user_player_indices[i];
      if (item_index != -1 && (membership->m_shared_network_membership.players[item_index].player_data.client.ban_flags & FLAG(_network_banhammer_bad_client_bit))) {
        result = true;
        break;
      }
    }
  }
  return result;
}

// Initialization uses the networking globals shared by the link and its message services.

// @address 0x3f1a80 ?initialize_observer@c_network_observer@@SA_NPAV1@PAVc_network_link@@PAVc_network_message_type_collection@@PAVc_network_message_gateway@@PAVc_network_message_handler@@PBUs_observer_configuration@@@Z
bool c_network_observer::initialize_observer(c_network_observer *observer, c_network_link *link,
    c_network_message_type_collection *message_types, c_network_message_gateway *message_gateway,
    c_network_message_handler *message_handler, const s_observer_configuration *configuration)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x3f1a80: the five interfaces load off the
    // g_network_message_handler base, not the argument registers
    c_network_message_handler **globals = (c_network_message_handler **)g_network_message_handler;
    message_handler = globals[0];
    message_gateway = ((c_network_message_gateway **)globals)[-1];
    message_types = ((c_network_message_type_collection **)globals)[-2];
    observer = ((c_network_observer **)globals)[1];
    link = ((c_network_link **)globals)[-3];
#endif
    observer->m_link = link;
    observer->m_message_types = message_types;
    observer->m_message_gateway = message_gateway;
    observer->m_message_handler = message_handler;
    observer->m_configuration = configuration;
    for (unsigned long owner_index = 0; owner_index < 4; owner_index++)
    {
        observer->m_owners[owner_index].owner = 0;
        observer->m_owners[owner_index].managed_session_index = -1;
    }
    observer->m_bandwidth_statistics.initialize(observer->m_configuration->bandwidth_interval);
    observer->m_stream_period_restart_flag = true;
    observer->m_stream_period_restart_abort_expansion_flag = false;
    observer->m_stream_period_restart_record_congestion_flag = false;
    observer->m_stream_period_start_timestamp = network_observer_time_get();
    observer->m_stream_mini_period_start_timestamp = network_observer_time_get();
    for (long observer_index = 0; observer_index < 32; observer_index++)
        observer->clear_observer(observer_index);
    observer->m_expansion_state = _observer_expansion_state_stable;
    observer->m_time_of_expansion = network_observer_time_get();
    observer->m_recently_probed_streams = 0;
    observer->m_probe_state = _observer_probe_state_none;
    observer->m_time_of_probe = -1;
    observer->m_allocated_upstream_bandwidth = -1;
    observer->m_bandwidth_congestion_bps = -1;
    observer->set_online_network_environment(false);
    return true;
}

// 0x3d8f98
void c_network_observer::reset_bandwidth()
{
    // match: 0x3f1c58: without it network_time_globals is reloaded (lbz/cmplwi) after self-> stores and the branch flips bne->beq
    c_network_observer *__restrict self = this;
    self->m_bandwidth_known_good_kbps = self->m_configuration->bandwidth_known_good_minimum_kbps;
    self->m_bandwidth_known_bad_kbps = 1024;
    self->m_bandwidth_maximum_throughput_bps = -1;
    self->m_bandwidth_satiation_timestamp = -1;
    self->m_bandwidth_satiation_setting = false;
    memset(self->m_bandwidth_satiation_count, 0, sizeof(self->m_bandwidth_satiation_count));
    self->m_bandwidth_statistics.reset();
    self->m_bandwidth_target_kbps = self->m_bandwidth_estimated_bps / 1024 - self->m_configuration->bandwidth_initial_backoff_kbps;
    self->m_bandwidth_target_kbps = self->m_bandwidth_target_kbps > self->m_bandwidth_known_good_kbps ? self->m_bandwidth_target_kbps : self->m_bandwidth_known_good_kbps;
    self->m_allocated_observer_count = 0;
    self->m_allocated_bandwidth_bps = 0;
    self->m_allocated_rate_authority = 0.0f;
    self->m_allocated_rate_client = 0.0f;
    self->m_stream_period_start_timestamp = network_observer_time_get();
    self->m_stream_mini_period_start_timestamp = network_observer_time_get();
    self->m_stream_period_restart_flag = true;
    self->m_stream_reset_timestamp = network_observer_time_get();
    for (long observer_index = 0; observer_index < 32; observer_index++)
    {
        s_channel_observer *observer = &self->m_channel_observers[observer_index];
        if (observer->state != _observer_state_none)
        {
            if (observer->stream.active)
                network_observer_stream_dispose(observer_index);
            memset(observer->bandwidth_event_counters, 0, sizeof(observer->bandwidth_event_counters));
        }
    }
}

// 0x3d91d0
void c_network_observer::quality_statistics_get_ratings(long *out_connectivity_badness_rating, long *out_host_badness_rating, long *out_client_badness_rating)
{
    long maximum_host_badness = 0;
    long maximum_client_badness = 0;
    long connectivity_count = 0;
    for (long word = 0; word < 2; ++word)
    {
        unsigned __int64 bits = m_quality_statistics.quality_statistics.connectivity[word];
        for (long bit = 0; bit < 64; ++bit)
        {
            if (bits & 1)
                ++connectivity_count;
            bits >>= 1;
        }
    }
    long connectivity_rating = connectivity_count * 100 / 128;
    for (long type = 0; type < 2; ++type)
    {
        s_network_quality_session_statistics *statistics = &m_quality_statistics.quality_statistics.type[type];
        long client_count = 0;
        for (long word = 0; word < 2; ++word)
        {
            unsigned __int64 bits = statistics->client_badness_history[word];
            for (long bit = 0; bit < 64; ++bit)
            {
                if (bits & 1)
                    ++client_count;
                bits >>= 1;
            }
        }
        long client_rating = client_count * 100 / 128;
        if (client_rating > maximum_client_badness)
            maximum_client_badness = client_rating;
        long host_count = 0;
        for (long word = 0; word < 2; ++word)
        {
            unsigned __int64 bits = statistics->host_badness_history[word];
            for (long bit = 0; bit < 64; ++bit)
            {
                if (bits & 1)
                    ++host_count;
                bits >>= 1;
            }
        }
        long host_rating = host_count * 100 / 128;
        if (host_rating > maximum_host_badness)
            maximum_host_badness = host_rating;
    }
    *out_connectivity_badness_rating = connectivity_rating;
    *out_host_badness_rating = maximum_host_badness;
    *out_client_badness_rating = maximum_client_badness;
}

// 0x3d9318
static __forceinline void network_observer_quality_connectivity_add(s_network_observer_quality_statistics_set *statistics, bool bad)
{
    for (long index = 1; index > 0; index--)
        statistics->connectivity[index] = (statistics->connectivity[index] << 1) | (statistics->connectivity[index - 1] >> 63);
    statistics->connectivity[0] = (statistics->connectivity[0] << 1) | (unsigned int)bad;
}

void c_network_observer::quality_statistics_notify_established_connectivity(long observer_index, bool connected)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (!observer->is_bad_client && !observer->badness_reported_connectivity)
    {
        network_observer_quality_connectivity_add(&m_quality_statistics.quality_statistics, !connected);
        observer->badness_reported_connectivity = true;
    }
}

// @address 0x3f1fd8 c_network_observer::quality_statistics_notify_peer_left (guessed name)
// TU2: a peer leaving with an active voice channel is still reported as a graceful leave,
// and its machine is now marked excluded in the current game results.
void c_network_observer::quality_statistics_notify_peer_left_gracefully(e_network_observer_owner owner_type, long observer_index)
{
    (void)owner_type;
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->stream.active && observer->stream.is_simulation) {
        quality_statistics_report_badness(find_observer_index_by_observer(observer), false, k_network_peer_leave_quality_reason);
        s_machine_identifier machine_identifier;
        memcpy(&machine_identifier, observer->remote_secure_address.identifier, sizeof(machine_identifier));
        game_results_notify_machine_left_gracefully(&machine_identifier);
    }
}

// 0x3d9388
void c_network_observer::quality_statistics_report_badness(long observer_index, bool bad_not_good, const char *reason)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->is_bad_client)
        return;
    if (!observer->badness_reported_squad_host && observer->badness_was_ever_game_squad_host)
    {
        network_observer_record_badness(m_quality_statistics.quality_statistics.type[0].host_badness_history, bad_not_good);
        observer->badness_reported_squad_host = true;
    }
    if (!observer->badness_reported_squad_client && observer->badness_was_ever_game_squad_client)
    {
        network_observer_record_badness(m_quality_statistics.quality_statistics.type[0].client_badness_history, bad_not_good);
        observer->badness_reported_squad_client = true;
    }
    if (!observer->badness_reported_group_host && observer->badness_was_ever_game_group_host)
    {
        network_observer_record_badness(m_quality_statistics.quality_statistics.type[1].host_badness_history, bad_not_good);
        observer->badness_reported_group_host = true;
    }
    if (!observer->badness_reported_group_client && observer->badness_was_ever_game_group_client)
    {
        network_observer_record_badness(m_quality_statistics.quality_statistics.type[1].client_badness_history, bad_not_good);
        observer->badness_reported_group_client = true;
    }
}

// 0x3d9518
long c_network_observer::observer_channel_find_by_network_channel(e_network_observer_owner owner_type, c_network_channel *channel) const
{
    long observer_index = -1;
    const s_channel_observer *observer = find_observer_by_channel(channel);
    if (observer->state != _observer_state_none && (observer->owner_flags & (1 << owner_type)) != 0)
        observer_index = observer - m_channel_observers;
    return observer_index;
}


// 0x3d9568
void c_network_observer::observer_channel_send_message(e_network_observer_owner owner_type, long observer_channel_index, bool out_of_band,
    e_network_message_type message_type, long message_size, const void *message_payload)
{
    s_channel_observer *observer = &m_channel_observers[observer_channel_index];
    if (out_of_band)
    {
        transport_address address;
        bool ready = false;
        if (transport_address_valid(&observer->secure_connection_address))
        {
            address = observer->secure_connection_address;
            ready = true;
        }
        else
        {
            ready = build_secure_connection(owner_type, (bool)(_rotl(observer->flags, 32 - _observer_use_new_security_bit) & 1), &observer->remote_secure_address, &address);
        }
        if (ready)
            m_message_gateway->send_message_directed(&address, message_type, message_size, message_payload);
    }
    else if (!observer->channel.closed())
    {
        if ((observer->message_backlog_mask & (1i64 << message_type)) != 0)
            observer->message_backlog_mask &= ~(1i64 << message_type);
        observer->channel.m_message_queue.send_message(message_type, message_size, message_payload);
    }
}


static __forceinline long network_observer_voice_get_observer_stream_index(long observer_index)
{
    return g_voice_interface_globals.observer_channel_peer_indices[observer_index];
}

static __forceinline bool network_voice_data_available(long peer_index)
{
    bool available = false;
    if (g_voice_interface_globals.initialized && voice_lifecycle_valid())
    {
        long stream_index = network_observer_voice_get_observer_stream_index(peer_index);
        if (stream_index != -1)
            available = g_voice_queue.has_packets_to_transmit(stream_index);
    }
    return available;
}

static __forceinline long network_voice_get_data_size(long peer_index)
{
    long data_size = 0;
    if (g_voice_interface_globals.initialized && voice_lifecycle_valid())
    {
        long stream_index = network_observer_voice_get_observer_stream_index(peer_index);
        if (stream_index != -1)
            data_size = g_voice_queue.get_peer_voice_stream_size(stream_index);
    }
    return data_size;
}

static __forceinline long network_voice_data_get(long peer_index, void *audio_data, long maximum_size)
{
    long voice_data_bytes = 0;
    if (g_voice_interface_globals.initialized && voice_lifecycle_valid())
    {
        long stream_index = network_observer_voice_get_observer_stream_index(peer_index);
        if (stream_index != -1)
            voice_data_bytes = g_voice_queue.encode_peer_voice_stream(stream_index, (unsigned char *)audio_data, maximum_size);
    }
    return voice_data_bytes;
}

inline bool c_network_observer::observer_desires_heartbeat(long observer_index) const
{
    bool desires_heartbeat = false;
    const s_channel_observer *observer = &m_channel_observers[observer_index];
    const c_network_channel *channel = &observer->channel;
    if (channel->established())
    {
        long time_since_receive = network_observer_time_since(channel->last_activity_time(_network_channel_activity_send_sequenced));
        if (time_since_receive >= m_configuration->heartbeat_send_timeout)
            desires_heartbeat = true;
    }
    return desires_heartbeat;
}

inline long c_network_observer::voice_data_build(long observer_index, long max_size, void *voice_data_buffer) const
{
    return network_voice_data_get(observer_index, voice_data_buffer, max_size);
}

// 0x3d9688
bool c_network_observer::channel_should_send_packet(c_network_channel *channel, bool immediate_data_available, bool delay_safe_data_available,
    bool data_requires_acknowledgement, bool *out_send_sequenced_packet, bool *out_force_fill_packet,
    long *out_game_data_size_bytes, long *out_voice_data_size_bytes, long voice_data_buffer_size, void *voice_data_buffer)
{
    s_channel_observer *observer = find_observer_by_channel(channel);
    long observer_index = find_observer_index_by_observer(observer);
    bool send_packet = false;
    bool force_fill_packet = false;
    long safe_packet_bytes = -1;
    bool heartbeat = false;
    if (observer_desires_heartbeat(observer_index))
    {
        delay_safe_data_available = true;
        data_requires_acknowledgement = true;
        heartbeat = true;
    }

    long voice_data_available_bytes;
    bool voice_available = voice_data_available(observer_index, false, &voice_data_available_bytes);
    unsigned long current_time = network_observer_time_get();
    long safe_packet_interval = -1;
    bool simulation = (channel->simulation_attached() || voice_available) && !heartbeat;
    bool stream_fill = false;
    float packet_rate = -1.0f;
    long stream_bandwidth_bps = -1;
    if (observer->stream.active && !heartbeat && observer->stream.saturate_stream)
    {
        stream_fill = true;
        simulation = true;
    }

    if (!heartbeat)
    {
        if (simulation)
        {
            if (observer->stream.active)
                packet_rate = observer->stream.current_packet_rate;
            else if (channel->simulation_attached())
            {
#if !defined(_XBOX) || defined(__clang__)
                // capped (from Summer's halo-3 port, v0.10.2): retail sends every frame, which floods at high FPS
                const float sim_rate = g_network_configuration.observer.voice_maximum_packet_rate;
                if (immediate_data_available)
                    packet_rate = sim_rate * 2.0f; // 60 Hz: 0ms added delay for 30 Hz ticks
                else if (voice_available)
                    packet_rate = sim_rate;        // 30 Hz
                else
                    packet_rate = sim_rate * 0.5f; // 15 Hz (67ms): no empty pkts between 33ms ticks
#else
                packet_rate = -1.0f;
#endif
            }
            else
                packet_rate = g_network_configuration.observer.voice_maximum_packet_rate;
        }
        else if (!immediate_data_available)
        {
            if (delay_safe_data_available && observer->stream.active && (observer->stream.is_load_bearing || observer->stream.is_simulation))
                packet_rate = 4.0f;
            else
                packet_rate = 0.0f;
        }
    }

    if (channel->connected() && !heartbeat)
    {
        long safety_range = channel->get_connection_safe_sequence_range();
        long safety_remaining = channel->get_connection_safe_sequence_range_remaining();
        float safety_fraction = (float)safety_remaining / ((float)safety_range * m_configuration->safety_window_threshold);
        if (safety_fraction < 1.0f)
        {
            float safe_packet_rate = m_configuration->safety_packet_interval +
                (1.0f - safety_fraction) * (m_configuration->safety_packet_maximum_interval - m_configuration->safety_packet_interval);
            if (packet_rate <= 0.0f || packet_rate >= 1.0f / safe_packet_rate)
                packet_rate = 1.0f / safe_packet_rate;
        }
    }

    if (simulation)
    {
        if (observer->stream.active)
            stream_bandwidth_bps = observer->stream.current_bandwidth_bps;
        else
            stream_bandwidth_bps = -1;
    }
    if (simulation)
        data_requires_acknowledgement = true;

    long elapsed_msec = (long)(current_time - observer->last_packet_slot_timestamp);
    if (elapsed_msec < 0)
    {
        elapsed_msec = 0;
        observer->last_packet_slot_timestamp = current_time;
    }

    bool send;
    if (packet_rate > 0.0f)
    {
        safe_packet_interval = (long)(1000.0f / packet_rate + 0.5f);
        send = elapsed_msec >= safe_packet_interval;
    }
    else if (packet_rate == 0.0f)
    {
        send = false;
    }
    else
    {
        send = true;
    }

    if (send && stream_bandwidth_bps >= 0)
    {
        long budget_elapsed_msec = elapsed_msec;
        if (budget_elapsed_msec > 1000)
            budget_elapsed_msec = 1000;
        int64 bits = (int64)budget_elapsed_msec * (int64)stream_bandwidth_bps / 1000;
        int64 safe_bytes_64 = bits / 8 - 45;
        if (safe_bytes_64 > 0x7fffffff)
            safe_packet_bytes = 0x7fffffff;
        else if (safe_bytes_64 < -0x7fffffff)
            safe_packet_bytes = -0x7fffffff;
        else
            safe_packet_bytes = (long)safe_bytes_64;
        if (safe_packet_bytes < 48)
            send = false;
    }

    if (send && safe_packet_interval >= 0)
    {
#if !defined(_XBOX) || defined(__clang__)
        if (safe_packet_interval > 0 && observer->stream.active)
#else
        if (safe_packet_interval > 0)
#endif
        {
            unsigned long next_time = observer->last_packet_slot_timestamp + (unsigned long)safe_packet_interval;
            if ((unsigned long)(current_time - next_time) >= (unsigned long)safe_packet_interval)
                observer->last_packet_slot_timestamp = current_time;
            else
                observer->last_packet_slot_timestamp = next_time;
        }
        else
        {
            observer->last_packet_slot_timestamp = current_time;
        }
    }
    if (send)
    {
        send_packet = true;
        if (stream_fill)
            force_fill_packet = true;
    }

    if (send_packet)
    {
        long voice_data_bytes;
        if (voice_available)
        {
            float voice_fraction = 1.0f;
            if (immediate_data_available)
            {
                c_network_channel_simulation_interface *const *simulation_storage = channel->simulation_interface_storage();
                if (*simulation_storage)
                {
                    bool authority = *simulation_storage && (*simulation_storage)->m_simulation_is_authority;
                    if (authority)
                        voice_fraction = m_configuration->voice_fraction_authority;
                    else
                        voice_fraction = m_configuration->voice_fraction_client;
                }
                else
                {
                    voice_fraction = m_configuration->voice_fraction_non_simulation;
                }
            }
            long voice_packet_size;
            if (safe_packet_bytes >= 0)
            {
                voice_packet_size = (long)((float)safe_packet_bytes * voice_fraction + 0.5f);
                if (voice_packet_size > 512)
                    voice_packet_size = 512;
            }
            else
            {
                voice_packet_size = 512;
            }
            if (observer->stream.active && voice_packet_size < voice_data_available_bytes)
                stream_packet_bandwidth_restricted(observer_index);
            voice_data_bytes = voice_data_build(observer_index, voice_packet_size, voice_data_buffer);
        }
        else
        {
            voice_data_bytes = 0;
        }

        long game_data_size_bytes;
        if (safe_packet_bytes >= 0)
        {
            game_data_size_bytes = safe_packet_bytes - voice_data_bytes;
            game_data_size_bytes = game_data_size_bytes > 48 ? game_data_size_bytes : 48;
        }
        else
            game_data_size_bytes = 1536;

        if (c_network_link::adjust_packet_size(false, voice_data_bytes, &game_data_size_bytes))
        {
            *out_send_sequenced_packet = data_requires_acknowledgement;
            *out_force_fill_packet = force_fill_packet;
            *out_game_data_size_bytes = game_data_size_bytes;
            *out_voice_data_size_bytes = voice_data_bytes;
        }
        else
        {
            send_packet = false;
        }
    }
    return send_packet;
}

// 0x3d9bf8
bool c_network_observer::voice_data_available(long observer_index, bool potentially_available, long *voice_bytes_available)
{
    bool result = false;
    if (network_voice_data_available(observer_index))
    {
        result = true;
        *voice_bytes_available = network_voice_get_data_size(observer_index);
    }
    return result;
}

// 0x3d9cd0
bool c_network_observer::observer_channel_backlogged(e_network_observer_owner owner_type, long observer_index, e_network_message_type message_type) const
{
    const c_network_observer::s_channel_observer *observer = get_observer(owner_type, observer_index);
    const c_network_channel *channel = &observer->channel;
    bool backlogged = false;
    if (channel->connected())
    {
        if (!(observer->message_backlog_mask & (1i64 << message_type)))
            backlogged = channel->get_message_space_available() * 4 < channel->get_message_space_maximum_size_bytes();
        else
            backlogged = channel->get_message_space_available() * 4 < channel->get_message_space_maximum_size_bytes() * 3;
    }
    return backlogged;
}

// 0x3d9d58
bool c_network_observer::observer_channel_currently_alive(e_network_observer_owner owner_type, long observer_index) const
{
    const s_channel_observer *observer = get_observer(owner_type, observer_index);
    const c_network_channel *channel = &observer->channel;
    bool alive = false;
    if (channel->connected())
    {
        long first_age = network_observer_time_since(channel->last_activity_time(_network_channel_activity_send_sequenced));
        long second_age = network_observer_time_since(channel->last_activity_time(_network_channel_activity_receive_acknowledgement));
        if (first_age < m_configuration->connection_alive_send_timeout && second_age >= m_configuration->connection_alive_receive_timeout)
            alive = false;
        else
            alive = true;
    }
    return alive;
}

long c_network_observer::allocate_observer(e_network_observer_owner owner_type, const s_transport_secure_address *remote_secure_address)
{
    long result = -1;
    for (long existing_index = 0; existing_index < 32; existing_index++)
    {
        s_channel_observer *observer = &m_channel_observers[existing_index];
        if (observer->state != _observer_state_none && transport_secure_address_compare(remote_secure_address, &observer->remote_secure_address))
        {
            result = existing_index;
            break;
        }
    }
    if (result == -1)
    {
        long index = -1;
        for (long unused_index = 0; unused_index < 32; unused_index++)
        {
            s_channel_observer *observer = &m_channel_observers[unused_index];
            if (observer->state == _observer_state_none)
            {
                index = unused_index;
                break;
            }
        }
        if (index == -1)
        {
            for (long reusable_index = 0; reusable_index < 32; reusable_index++)
            {
                s_channel_observer *observer = &m_channel_observers[reusable_index];
                if (observer->state != _observer_state_none && observer->owner_flags == 0)
                {
                    index = reusable_index;
                    release_observer(index);
                    break;
                }
            }
        }
        if (index != -1)
        {
        s_channel_observer *observer = &m_channel_observers[index];
        char name[256];
        const s_channel_configuration *channel_configuration = &g_network_configuration.delivery;
        transport_secure_address_to_string(remote_secure_address, name, 256, false, false);
        observer->channel.allocate(8, name, m_link, this, m_message_gateway, m_message_handler, m_message_types, channel_configuration);
        observer->channel.set_connection_packet_timeout(m_configuration->initial_timeout);
        observer->state = _observer_state_idle;
        observer->state_entry_timestamp = network_observer_time_get();
        observer->owner_connection_identifier = -1;
        observer->remote_secure_address = *remote_secure_address;
        observer->last_inactive_timestamp = network_observer_time_get();
        observer->undesired_connection_timestamp = 0;
        observer->undesired_connection_empty_timestamp = 0;
        observer->last_acknowledgement_timestamp = -1;
        observer->average_rtt_msec = -1;
        observer->average_rtt_interval_msec = 0;
        observer->average_rtt_deviation_msec = g_network_configuration.initial_latency_deviation_msec;
        observer->average_rtt_fast_deviation_msec = g_network_configuration.initial_latency_deviation_msec;
        long packet_timeout = m_configuration->initial_timeout;
        observer->current_timeout_msec = packet_timeout;
        observer->channel.set_connection_packet_timeout(packet_timeout);
        network_observer_statistics_initialize(&observer->received_bytes_statistics, m_configuration->bandwidth_interval);
        network_observer_statistics_initialize(&observer->transmitted_bytes_statistics, m_configuration->bandwidth_interval);
        network_observer_statistics_initialize(&observer->acknowledged_bytes_statistics, m_configuration->bandwidth_interval);
        observer->packet_loss_statistics.initialize(m_configuration->loss_detection_window_size);
        observer->packet_warning_statistics.initialize(m_configuration->loss_detection_window_size);
        observer->connection_attempts = 0;
        observer->secure_connection_discarded_owner_mask = 0;
        observer->secure_connection_owner = -1;
        discard_secure_connection(index, false, _network_channel_reason_none);
        observer->badness_reported_connectivity = false;
        observer->badness_reported_squad_host = false;
        result = index;
        observer->badness_reported_squad_client = false;
        observer->badness_reported_group_host = false;
        observer->badness_reported_group_client = false;
        observer->badness_was_ever_game_squad_host = false;
        observer->badness_was_ever_game_squad_client = false;
        observer->badness_was_ever_game_group_host = false;
        observer->badness_was_ever_game_group_client = false;
        }
    }
    if (result != -1)
    {
        s_channel_observer *found = &m_channel_observers[result];
        found->owner_flags |= (1 << owner_type);
        if ((found->flags & FLAG(_observer_owners_connected_bit)) != 0)
            m_owners[owner_type].owner->notify_observer_connection(result, found->owner_connection_identifier, true);
    }
    return result;
}

// @address 0x3f3050 ?release_observer@c_network_observer@@AAAXJ@Z
void c_network_observer::release_observer(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    quality_statistics_report_badness(observer_index, false, "connection closed");
    discard_secure_connection(observer_index, false, _network_channel_reason_observer_owners_released);
    if (observer->channel.allocated())
        observer->channel.deallocate();
    if (observer->qos_attempt_index != -1)
    {
        transport_qos_delete(observer->qos_attempt_index);
        observer->qos_attempt_index = -1;
    }
    clear_observer(observer_index);
}

// @address 0x3f30f0 ?update_observer_secure_state@c_network_observer@@AAAXJ@Z
void c_network_observer::update_observer_secure_state(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state != _observer_state_none)
    {
        switch (observer->state)
        {
        case _observer_state_dead:
        case _observer_state_idle:
            break;
        case _observer_state_securing:
        {
            e_transport_secure_connection status = get_secure_connection_status(observer_index);
            if (status == _transport_secure_connection_established)
                change_observer_state(observer_index, _observer_state_waiting);
            else if (status != _transport_secure_connection_connecting)
            {
                discard_secure_connection(observer_index, true, _network_channel_reason_none);
                change_observer_state(observer_index, _observer_state_idle);
                observer->connection_attempts++;
            }
            break;
        }
        default:
            if (get_secure_connection_status(observer_index) != _transport_secure_connection_established)
            {
                discard_secure_connection(observer_index, false, _network_channel_reason_observer_security_lost);
                change_observer_state(observer_index, _observer_state_idle);
                observer->connection_attempts = 0;
            }
            break;
        }
    }
}

// @address 0x3f31d8 ?update_observer_connection_state@c_network_observer@@AAAXJ@Z
void c_network_observer::update_observer_connection_state(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state != _observer_state_none)
    {
        c_network_channel *channel = &observer->channel;
        switch (observer->state)
        {
        case _observer_state_dead:
        case _observer_state_idle:
        case _observer_state_securing:
        case _observer_state_waiting:
        case _observer_state_connect_ready:
        case _observer_state_disconnected:
            break;
        case _observer_state_connecting:
        case _observer_state_reconnecting:
            if (channel->connected())
                change_observer_state(observer_index, _observer_state_connected);
            else if (channel->closed())
            {
                bool connection_failed = false;
                switch (channel->closure_reason())
                {
                case _network_channel_reason_link_destroyed:
                case _network_channel_reason_link_refused_listening:
                case _network_channel_reason_connect_refuse:
                    connection_failed = true;
                    break;
                case _network_channel_reason_destination_unreachable:
                    discard_secure_connection(observer_index, true, _network_channel_reason_none);
                    change_observer_state(observer_index, _observer_state_idle);
                    observer->connection_attempts = 0;
                    break;
                default:
                    break;
                }
                if (connection_failed)
                {
                    discard_secure_connection(observer_index, true, _network_channel_reason_observer_fatal_refusal);
                    change_observer_state(observer_index, _observer_state_dead);
                }
                else if (observer->state == _observer_state_connecting)
                {
                    change_observer_state(observer_index, _observer_state_connect_ready);
                    observer->connection_attempts++;
                }
                else
                {
                    change_observer_state(observer_index, _observer_state_disconnected);
                    observer->connection_attempts++;
                }
            }
            break;
        case _observer_state_connected:
            if (!channel->connected())
            {
                if (!channel->closed())
                    change_observer_state(observer_index, _observer_state_reconnecting);
                else
                {
                    change_observer_state(observer_index, _observer_state_disconnected);
                    observer->connection_attempts = 0;
                }
            }
            break;
        default:
            // match: 0x3f31d8: unreachable hint omits dead branch check
            __assume(0);
        }
        if ((observer->flags & FLAG(_observer_owners_connected_bit)) != 0 &&
            (!channel->connected() || channel->get_identifier() != observer->owner_connection_identifier))
        {
            for (long owner_index = 0; owner_index < 4; owner_index++)
            {
                if (observer->owner_flags & (1 << owner_index))
                {
                    c_network_observer_owner *owner = m_owners[owner_index].owner;
                    owner->notify_observer_connection(observer_index, observer->owner_connection_identifier, false);
                }
            }
            observer->flags &= ~FLAG(_observer_owners_connected_bit);
            observer->owner_connection_identifier = -1;
        }
        if ((observer->flags & FLAG(_observer_owners_connected_bit)) == 0 && observer->state == _observer_state_connected)
        {
            observer->last_inactive_timestamp = network_observer_time_get();
            observer->received_bytes_statistics.reset();
            observer->transmitted_bytes_statistics.reset();
            observer->acknowledged_bytes_statistics.reset();
            observer->packet_loss_statistics.reset();
            observer->packet_warning_statistics.reset();
            observer->last_packet_slot_timestamp = network_observer_time_get() - 1000;
            observer->flags |= FLAG(_observer_ever_connected_bit);
            observer->flags |= FLAG(_observer_owners_connected_bit);
            observer->owner_connection_identifier = channel->get_identifier();
            for (long owner_index = 0; owner_index < 4; owner_index++)
            {
                if (observer->owner_flags & (1 << owner_index))
                {
                    c_network_observer_owner *owner = m_owners[owner_index].owner;
                    owner->notify_observer_connection(observer_index, observer->owner_connection_identifier, true);
                }
            }
        }
    }
}

// 0x3da878
void c_network_observer::change_observer_state(long observer_index, e_observer_state new_state)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state != new_state)
    {
        observer->state = new_state;
        observer->state_entry_timestamp = network_observer_time_get();
        if (observer->state == _observer_state_dead)
        {
            for (long owner = 0; owner < 4; owner++)
            {
                if (observer->owner_flags & (1 << owner))
                    m_owners[owner].owner->observer_state_dead(observer_index);
            }
        }
    }
}

// 0x3da928
void c_network_observer::update_observer_timeout(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state != _observer_state_none)
    {
        bool active = false;
        c_network_channel *channel = &observer->channel;
        if (channel->connected())
        {
            long time_since_activity = network_observer_time_since(channel->last_activity_time(_network_channel_activity_send));
            if (time_since_activity < m_configuration->connection_active_send_timeout)
            {
                active = true;
                long time_since_inactivity = network_observer_time_since(observer->last_inactive_timestamp);
                long time_since_receive = network_observer_time_since(channel->last_activity_time(_network_channel_activity_receive));
                bool timed_out = false;
                if (observer->stream.active && (!observer->stream.is_simulation || !observer->stream.is_synchronous))
                {
                    if (time_since_inactivity >= m_configuration->connection_drop_minimum_active_time &&
                        time_since_receive >= m_configuration->connection_drop_receive_timeout)
                        timed_out = true;
                }
                else
                {
                    if (time_since_inactivity >= m_configuration->synchronous_connection_drop_minimum_active_time &&
                        time_since_receive >= m_configuration->synchronous_connection_drop_receive_timeout)
                        timed_out = true;
                }
                if (timed_out) {
#if !defined(_XBOX) || defined(__clang__)
                    // Give a campaign peer the simulation join window during map startup.
                    if (time_since_receive < g_network_configuration.simulation_join_timeout &&
                        simulation_campaign_starting_on_channel(channel))
                        return;
#endif
                    channel->close(_network_channel_reason_observer_timeout);
                }
            }
        }
        if (!active)
            observer->last_inactive_timestamp = network_observer_time_get();
    }
}

#define DATUM_INDEX_TO_IDENTIFIER(index) ((index) >> 16)
#define assert(expression) ((void)(expression))

static __forceinline void *observer_datum_try_and_get(const s_data_array *data, long index)
{
    void *result = 0;
    assert(data);
    assert(data->valid);
    if (index != -1)
    {
        long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(index);
        long identifier = DATUM_INDEX_TO_IDENTIFIER(index);
        if (absolute_index < data->count)
        {
            s_datum_header *header = (s_datum_header *)(data->data + absolute_index * data->size);
            if (header->identifier != 0 && header->identifier == identifier)
                result = header;
        }
    }
    assert(result == align_pointer(result, data->alignment_bits));
    return result;
}

static __forceinline bool observer_qos_attempt_is_complete(long qos_index)
{
    bool complete = true;
    if (transport_qos_globals.initialized)
    {
        s_transport_qos_attempt *qos = (s_transport_qos_attempt *)observer_datum_try_and_get(transport_qos_globals.qos_attempt_data, qos_index);
        assert(qos->qos);
        if (qos)
            complete = qos->qos->unresolved == 0;
    }
    return complete;
}

// @address 0x3f3818 ?update_observer_qos@c_network_observer@@AAAXJ@Z
void c_network_observer::update_observer_qos(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    bool qos_in_progress = false;
    for (unsigned long index = 0; index < NUMBEROF(m_channel_observers); index++)
    {
        if (m_channel_observers[index].state == _observer_state_connected && m_channel_observers[index].qos_attempt_index != -1)
        {
            qos_in_progress = true;
            break;
        }
    }

    if (TEST_BIT(observer->flags, _observer_qos_complete_bit) && !TEST_BIT(observer->flags, _observer_qos_successful_bit) &&
        observer->state == _observer_state_connected)
    {
        SET_BIT(observer->flags, _observer_qos_complete_bit, false);
    }
    if (TEST_BIT(observer->flags, _observer_qos_complete_bit) && TEST_BIT(observer->flags, _observer_qos_successful_bit) &&
        observer->state == _observer_state_dead)
    {
        SET_BIT(observer->flags, _observer_qos_successful_bit, false);
    }

    if (!qos_in_progress && observer->qos_attempt_index == -1 && !TEST_BIT(observer->flags, _observer_qos_complete_bit))
    {
        if (observer->state == _observer_state_connected)
        {
            bool target_found = false;
            s_transport_qos_target target;
            for (long owner_index = 0; owner_index < k_network_observer_owner_count; owner_index++)
            {
                s_transport_session_description description;
                if (TEST_BIT(observer->owner_flags, owner_index) && m_owners[owner_index].managed_session_index != -1 &&
                    ::managed_session_get_security_information(m_owners[owner_index].managed_session_index, false, &description, 0))
                {
                    target.id = description.id;
                    memcpy(&target.key, &description.key, sizeof(target.key));
                    memcpy(&target.address, &observer->remote_secure_address, sizeof(target.address));
                    target_found = true;
                    break;
                }
            }
            if (target_found)
                observer->qos_attempt_index = transport_qos_target_new(_transport_qos_type_default, 1, &target, -1);
        }
        else if (observer->state == _observer_state_dead)
        {
            quality_statistics_notify_established_connectivity(observer_index, false);
            SET_BIT(observer->flags, _observer_qos_successful_bit, false);
            SET_BIT(observer->flags, _observer_qos_complete_bit, true);
        }
    }

    if (observer->qos_attempt_index != -1 && observer_qos_attempt_is_complete(observer->qos_attempt_index))
    {
        bool success = transport_qos_get_result(observer->qos_attempt_index, 0, &observer->qos_result);
        if (success)
        {
            observer->qos_result.data_block = 0;
            observer->qos_result.data_block_size = 0;
            SET_BIT(observer->flags, _observer_qos_successful_bit, true);
        }
        if (!observer->is_bad_client && !observer->badness_reported_connectivity)
        {
            network_observer_quality_connectivity_add(&m_quality_statistics.quality_statistics, !success);
            observer->badness_reported_connectivity = true;
        }
        transport_qos_delete(observer->qos_attempt_index);
        observer->qos_attempt_index = -1;
        SET_BIT(observer->flags, _observer_qos_complete_bit, true);
    }
}

// @address 0x3f3b08 ?update_undesired_connection_timers@c_network_observer@@AAA_NJW4e_network_channel_closure_reason@@@Z
bool c_network_observer::update_undesired_connection_timers(long observer_index, e_network_channel_closure_reason closure_reason)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    bool drained = true;
    c_network_channel *channel = &observer->channel;
    if (channel->connected())
    {
        if (channel->get_message_space_available() < channel->get_message_space_maximum_size_bytes())
            drained = false;
        else
            channel->close(closure_reason);
    }
    if (observer->undesired_connection_timestamp == 0)
        observer->undesired_connection_timestamp = network_observer_time_get();
    long time_since_undesired = network_observer_time_since(observer->undesired_connection_timestamp);
    bool timed_out = time_since_undesired > g_network_configuration.observer.maximum_undesired_connection_timeout_msec;
    if (drained)
    {
        if (observer->undesired_connection_empty_timestamp == 0)
            observer->undesired_connection_empty_timestamp = network_observer_time_get();
        long time_since_drained = network_observer_time_since(observer->undesired_connection_empty_timestamp);
        timed_out = timed_out || time_since_drained > g_network_configuration.observer.minimum_undesired_connection_timeout_msec;
    }
    else
    {
        observer->undesired_connection_empty_timestamp = 0;
    }
    timed_out = timed_out || !transport_address_valid(&observer->secure_connection_address);
    return timed_out;
}

// 0x3db288
float c_network_observer::packet_rate_get_maximum_given_bandwidth_bps(long bandwidth_bps, bool is_simulation, bool is_client) const
{
    (void)is_client; // PC broadband: allow full packet rate on client->host streams
    float maximum_packet_rate = packet_rate_maximum();
    float packet_rate = 0.0f;
    long overhead = 45 + (is_simulation ? m_configuration->desired_payload_bytes_simulation : m_configuration->desired_payload_bytes_out_of_game);
    float ratio = (float)bandwidth_bps / (float)(overhead << 3);
    long count = m_configuration->packet_rate_multiplier_count;
    long index = 0;
    if (index < count - 1)
    {
        do
        {
            float threshold = maximum_packet_rate * m_configuration->packet_rate_multipliers[index];
            if (ratio >= threshold)
            {
                packet_rate = threshold;
                break;
            }
            index++;
        } while (index < count - 1);
    }
    if (packet_rate == 0.0f)
        packet_rate = maximum_packet_rate * m_configuration->packet_rate_multipliers[count - 1];
    return packet_rate;
}

// @address 0x3f40c8 ?acquire_secure_connection@c_network_observer@@AAA_NJ@Z
bool c_network_observer::acquire_secure_connection(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    bool acquired = false;
    e_transport_secure_connection status = get_secure_connection_status(observer_index);
    switch (status)
    {
    case _transport_secure_connection_connecting:
    case _transport_secure_connection_established:
        acquired = true;
        break;
    default:
        discard_secure_connection(observer_index, false, _network_channel_reason_none);
        break;
    }
    if (!acquired)
    {
        for (long owner_index = 0; owner_index < k_network_observer_owner_count; owner_index++)
        {
            if ((observer->owner_flags & (1 << owner_index)) != 0 &&
                (observer->secure_connection_discarded_owner_mask & (1 << owner_index)) == 0)
            {
                if (build_secure_connection((e_network_observer_owner)owner_index,
                    (bool)(_rotl(observer->flags, 32 - _observer_use_new_security_bit) & 1), &observer->remote_secure_address, &observer->secure_connection_address))
                {
                    observer->secure_connection_owner = owner_index;
                    acquired = true;
                    break;
                }
            }
        }
    }
    return acquired;
}

// 0x3db438
bool c_network_observer::build_secure_connection(e_network_observer_owner owner_type, bool use_new_security_key,
    const s_transport_secure_address *remote_secure_address, transport_address *secure_connection_address) const
{
    bool result = false;
    long session_index = m_owners[owner_type].managed_session_index;
    s_transport_session_description description;
    transport_address remote_address;
    if (session_index != -1 &&
        ::managed_session_get_security_information(
            session_index, use_new_security_key, &description, 0) &&
        transport_secure_address_decode(&description, remote_secure_address, 1000, &remote_address) &&
        transport_secure_connection_initiate(&remote_address))
    {
        memcpy(secure_connection_address, &remote_address, sizeof(remote_address));
        result = true;
    }
    if (!result)
        memset(secure_connection_address, 0, sizeof(*secure_connection_address));
    return result;
}

// 0x3db510
void c_network_observer::discard_secure_connection(long observer_index, bool connection_failed, e_network_channel_closure_reason channel_closure_reason)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    c_network_channel *channel = &observer->channel;
    if (!channel->closed())
        channel->close(channel_closure_reason);
    if (transport_address_valid(&observer->secure_connection_address))
    {
        m_message_gateway->send_pending_messages_to_address(&observer->secure_connection_address);
        if (connection_failed && observer->secure_connection_owner >= 0 && observer->secure_connection_owner < k_network_observer_owner_count)
            observer->secure_connection_discarded_owner_mask |= 1 << observer->secure_connection_owner;
        network_observer_secure_connection_terminate(&observer->secure_connection_address);
        memset(&observer->secure_connection_address, 0, sizeof(observer->secure_connection_address));
    }
}

// 0x3db698
void c_network_observer::handle_connect_request(const transport_address *incoming_address, const s_network_message_connect_request *message)
{
    long refuse_reason;
    if (transport_secure_connection_status(incoming_address) != _transport_secure_connection_established)
    {
        refuse_reason = _network_connect_refuse_reason_security_failed;
    }
    else
    {
        unsigned long request_flags = message->requested_channel_flags;
        unsigned long new_channel_flags = (request_flags >> _observer_owners_connected_bit) & 1;
        if ((request_flags & 1) != 0)
            new_channel_flags |= FLAG(_observer_owners_connected_bit);
        else
            new_channel_flags &= ~FLAG(_observer_owners_connected_bit);
        if ((request_flags & 4) != 0)
            new_channel_flags |= FLAG(_observer_ever_connected_bit);
        else
            new_channel_flags &= ~FLAG(_observer_ever_connected_bit);
        if ((request_flags & 8) != 0)
            new_channel_flags |= FLAG(_observer_qos_complete_bit);
        else
            new_channel_flags &= ~FLAG(_observer_qos_complete_bit);
        bool known_flags = (_CountLeadingZeros(new_channel_flags & ~15) >> 5) & 1;
        bool flags_valid = known_flags && ((new_channel_flags & 1) == 0 || (new_channel_flags & 2) == 0);
        if (!flags_valid)
        {
            refuse_reason = _network_connect_refuse_reason_invalid_channel_flags;
        }
        else
        {
            bool success = false;
            s_transport_secure_address incoming_secure_address;
            long session_index;
            {
                s_transport_session_description incoming_session_description;
                session_index = managed_session_retrieve_security_information(incoming_address, _transport_platform_xenon,
                    &incoming_session_description, &incoming_secure_address);
            }
            if (session_index != -1)
            {
                for (long observer_index = 0; observer_index < 32; observer_index++)
                {
                    s_channel_observer *observer = &m_channel_observers[observer_index];
                    if (observer->state == _observer_state_none ||
                        !transport_secure_address_compare(&incoming_secure_address, &observer->remote_secure_address) ||
                        observer->owner_flags == 0)
                    {
                        continue;
                    }

                    transport_address channel_address;
                    e_network_channel_state channel_state = observer->channel.get_state();
                    if (channel_state != _network_channel_state_none && channel_state != _network_channel_state_empty)
                        channel_address = observer->channel.m_remote_address;
                    unsigned long channel_remote_identifier = observer->channel.get_remote_identifier();
                    unsigned long identifier_delta = message->channel_identifier - channel_remote_identifier;
                    bool channel_closed = channel_state <= _network_channel_state_closed;
                    if (!channel_closed)
                    {
                        if (!transport_address_equivalent(&channel_address, incoming_address, false))
                        {
                            s_transport_secure_address existing_secure_address;
                            s_transport_session_description existing_session_description;
                            managed_session_retrieve_security_information(&channel_address, _transport_platform_xenon,
                                &existing_session_description, &existing_secure_address);
                            transport_secure_connection_status(&channel_address);
                            observer->channel.close(_network_channel_reason_connect_reinitiated);
                        }
                        else if (channel_remote_identifier != -1 && identifier_delta != 0)
                        {
                            observer->channel.close(_network_channel_reason_connect_reinitiated);
                        }
                    }
                    if (observer->channel.closed())
                    {
                        transport_secure_connection_initiate(incoming_address);
                        observer->secure_connection_address = *incoming_address;
                        observer->secure_connection_owner = -1;
                        for (long owner_index = 0; owner_index < k_network_observer_owner_count; owner_index++)
                        {
                            if (m_owners[owner_index].managed_session_index == session_index)
                            {
                                observer->secure_connection_owner = owner_index;
                                break;
                            }
                        }
                        observer->channel.open(incoming_address, false, 0xffffffff);
                        change_observer_state(observer_index, _observer_state_connecting);
                        observer->connection_attempts = 0;
                        update_observer_connection_state(observer_index);
                    }
                    observer->channel.establish(message->channel_identifier);
                    update_observer_secure_state(observer_index);
                    update_observer_connection_state(observer_index);
                    success = true;
                    break;
                }
                if (success)
                    return;
            }
            refuse_reason = _network_connect_refuse_reason_unknown_stranger;
        }
    }
    s_network_message_connect_refuse refuse;
    refuse.remote_channel_identifier = message->channel_identifier;
    refuse.connect_refuse_reason = refuse_reason;
    m_message_gateway->send_message_directed(incoming_address, _network_message_connect_refuse, sizeof(refuse), &refuse);
}
// 0x3db9b0
void c_network_observer::handle_packet_event(c_network_channel *channel, e_network_packet_event packet_event, long sequence_number,
    long packet_size_bytes, long round_trip_msec)
{
    s_channel_observer *observer = find_observer_by_channel(channel);
    long size = packet_size_bytes;

    if (round_trip_msec != -1 && (packet_event == _network_packet_event_acknowledged ||
        packet_event == _network_packet_event_retired_acknowledged || packet_event == _network_packet_event_acknowledged_after_lost))
    {
        observer->acknowledged_bytes_statistics.add_event(size);
        if (observer->stream.active)
            observer->stream.period_throughput_bytes += size;

        if (observer->last_acknowledgement_timestamp != -1)
        {
            long time_since_latency = network_observer_time_since(observer->last_acknowledgement_timestamp);
            long latency_change = round_trip_msec - observer->average_rtt_msec;
            long drift_change = time_since_latency - observer->average_rtt_interval_msec;
            observer->average_rtt_msec += latency_change >> m_configuration->stream_rtt_average_gain_bits;
            observer->average_rtt_fast_deviation_msec += (abs(latency_change) - observer->average_rtt_fast_deviation_msec) >>
                g_network_configuration.latency_deviation_gain_bits;
            observer->average_rtt_interval_msec += drift_change >> m_configuration->stream_rtt_average_gain_bits;

            long total_timeout;
            if (observer->stream.active)
            {
                long timeout_margin = g_network_configuration.timeout_deviations * observer->average_rtt_fast_deviation_msec;
                timeout_margin = timeout_margin > g_network_configuration.timeout_minimum_tolerance_msec
                    ? timeout_margin
                    : g_network_configuration.timeout_minimum_tolerance_msec;
                total_timeout = observer->average_rtt_msec + timeout_margin;
                total_timeout = total_timeout > g_network_configuration.timeout_minimum_msec
                    ? total_timeout
                    : g_network_configuration.timeout_minimum_msec;
            }
            else
            {
                long timeout_margin = g_network_configuration.inactive_timeout_deviations * observer->average_rtt_fast_deviation_msec;
                timeout_margin = timeout_margin > g_network_configuration.inactive_timeout_minimum_tolerance_msec
                    ? timeout_margin
                    : g_network_configuration.inactive_timeout_minimum_tolerance_msec;
                total_timeout = observer->average_rtt_msec + timeout_margin;
                total_timeout = total_timeout > g_network_configuration.inactive_timeout_minimum_msec
                    ? total_timeout
                    : g_network_configuration.inactive_timeout_minimum_msec;
            }
            long packet_timeout = total_timeout + observer->average_rtt_interval_msec;
            observer->current_timeout_msec = packet_timeout;
            observer->channel.set_connection_packet_timeout(packet_timeout);

            if (!observer->stream.active)
            {
                observer->average_rtt_deviation_msec = observer->average_rtt_fast_deviation_msec;
            }
            else
            {
                if (observer->average_rtt_msec > observer->stream.mini_period_maximum_average_rtt)
                    observer->stream.mini_period_maximum_average_rtt = observer->average_rtt_msec;
                if (observer->average_rtt_fast_deviation_msec > observer->stream.mini_period_maximum_average_rtt_fast_deviation)
                    observer->stream.mini_period_maximum_average_rtt_fast_deviation = observer->average_rtt_fast_deviation_msec;
                if (observer->average_rtt_msec < observer->stream.period_minimum_average_rtt_msec)
                    observer->stream.period_minimum_average_rtt_msec = observer->average_rtt_msec;
                if (observer->average_rtt_msec > observer->stream.period_maximum_average_rtt_msec)
                    observer->stream.period_maximum_average_rtt_msec = observer->average_rtt_msec;
            }
        }
        observer->last_acknowledgement_timestamp = network_observer_time_get();
    }

    if (packet_event == _network_packet_event_lost)
    {
        observer->stream.mini_period_lost_packet_count++;
        observer->packet_loss_statistics.add_event(1);
    }
    if (packet_event == _network_packet_event_retired_acknowledged || packet_event == _network_packet_event_retired)
    {
        observer->stream.mini_period_delivered_packet_count++;
        observer->packet_loss_statistics.add_event(0);
    }
}

// 0x3dbbe0
long network_observer_stream_balance_set_observer_bandwidth(c_network_observer *observer, long observer_index, long active_stream_count, long bandwidth_bps,
    long initial_bandwidth_bps, long maximum_bandwidth_bps, const char *who)
{
    c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
    long new_bandwidth_bps = channel_observer->stream.maximum_bandwidth_bps;
    if (new_bandwidth_bps > bandwidth_bps)
        new_bandwidth_bps = bandwidth_bps;
    if (maximum_bandwidth_bps > channel_observer->stream.allocated_bandwidth_bps)
        maximum_bandwidth_bps = channel_observer->stream.allocated_bandwidth_bps;
    if (new_bandwidth_bps > maximum_bandwidth_bps)
        maximum_bandwidth_bps = new_bandwidth_bps;
    channel_observer->stream.allocated_bandwidth_bps = maximum_bandwidth_bps;
    if (!channel_observer->stream.has_set_initial_bandwidth)
    {
        channel_observer->stream.has_set_initial_bandwidth = true;
        if (channel_observer->stream.is_simulation_client && channel_observer->remote_machine_downstream_bandwidth_bps && active_stream_count)
        {
            long estimated_bandwidth_bps = network_observer_clamp_bps_64(
                (int64)observer->m_configuration->remote_host_downstream_usage_multiplier *
                (int64)channel_observer->remote_machine_downstream_bandwidth_bps / 100 / (int64)active_stream_count);
            if (new_bandwidth_bps > estimated_bandwidth_bps)
                new_bandwidth_bps = estimated_bandwidth_bps;
        }
        else if (channel_observer->remote_machine_downstream_bandwidth_bps)
        {
            long estimated_bandwidth_bps = network_observer_clamp_bps_64(
                (int64)observer->m_configuration->remote_client_downstream_usage_multiplier *
                (int64)channel_observer->remote_machine_downstream_bandwidth_bps / 100);
            if (new_bandwidth_bps > estimated_bandwidth_bps)
                new_bandwidth_bps = estimated_bandwidth_bps;
        }
        if (new_bandwidth_bps > initial_bandwidth_bps)
            new_bandwidth_bps = initial_bandwidth_bps;
        observer->stream_set_bandwidth(observer_index, new_bandwidth_bps);
    }
    else if (channel_observer->stream.current_bandwidth_bps > new_bandwidth_bps)
        observer->stream_set_bandwidth(observer_index, new_bandwidth_bps);
    return new_bandwidth_bps;
}

class c_online_file_manager;


static __forceinline void network_observer_set_upload_quota(long bandwidth_bps)
{
    c_online_file_manager::get()->set_upstream_quota(bandwidth_bps);
}

// 0x3dbd08
long network_observer_stream_balance_all_stream_bandwidth(c_network_observer *observer, long total_used_upstream_bandwidth, long total_maximum_upstream_bandwidth, bool all_streams_are_maxed,
    bool some_stream_is_synchronous_joining, long active_stream_count, long simulation_stream_count, long load_bearing_stream_count, unsigned long streams_wants_to_grow, long streams_requires_initial_probe_count)
{
    long host_and_client_count = simulation_stream_count + load_bearing_stream_count;
    long bandwidth_cap;
    if (observer->m_bandwidth_estimate_reliable)
    {
        long initial_bps = network_observer_clamp_bps_64(
            (int64)observer->m_bandwidth_estimated_bps * (int64)observer->m_configuration->bandwidth_estimate_multiplier_reliable / 100);
        long maximum_bps = observer->m_configuration->stream_initial_total_bps_reliable;
        bandwidth_cap = initial_bps > maximum_bps ? maximum_bps : initial_bps;
    }
    else
    {
        long initial_bps = network_observer_clamp_bps_64(
            (int64)observer->m_bandwidth_estimated_bps * (int64)observer->m_configuration->bandwidth_estimate_multiplier_unreliable / 100);
        long maximum_bps = observer->m_configuration->stream_initial_total_bps_unreliable;
        bandwidth_cap = initial_bps > maximum_bps ? maximum_bps : initial_bps;
    }

    s_network_quality_data quality;
    long latency, loss, flags;
    if (network_session_interface_get_live_connection_info(&quality, &latency, &loss, &flags))
    {
        long scaled_upstream_bps = network_observer_clamp_bps_64(
            (int64)quality.bandwidth_upstream_bps * (int64)observer->m_configuration->bandwidth_estimate_multiplier_qos / 100);
        bandwidth_cap = bandwidth_cap > scaled_upstream_bps ? scaled_upstream_bps : bandwidth_cap;
    }
    if (observer->m_bandwidth_congestion_bps != -1)
        bandwidth_cap = observer->m_bandwidth_congestion_bps;
    else if (observer->m_bandwidth_maximum_throughput_bps > bandwidth_cap)
        bandwidth_cap = observer->m_bandwidth_maximum_throughput_bps;
    if (total_used_upstream_bandwidth > bandwidth_cap)
        bandwidth_cap = total_used_upstream_bandwidth;

    long observer_index;
    if (active_stream_count > 0)
    {
        long voice_bandwidth_bps = 0;
        bool low_priority_voice = false;
        for (observer_index = 0; observer_index < 32; ++observer_index)
        {
            c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
            if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_simulation &&
                channel_observer->stream.is_synchronous)
            {
                if (channel_observer->stream.is_simulation_authority)
                {
                    voice_bandwidth_bps += observer->m_configuration->stream_synchronous_host_minimum_upstream_bandwidth_bps;
                    low_priority_voice = true;
                }
                else
                    voice_bandwidth_bps += observer->m_configuration->stream_synchronous_client_minimum_upstream_bandwidth_bps;
            }
        }
        if (voice_bandwidth_bps != 0 && !low_priority_voice)
            voice_bandwidth_bps += g_network_configuration.voice_channel_bandwidth_bps;
        if (voice_bandwidth_bps > bandwidth_cap)
            bandwidth_cap = voice_bandwidth_bps;
    }
    observer->m_allocated_upstream_bandwidth = bandwidth_cap;
    if (active_stream_count > 0)
    {
        long reserved_voice_channels = 0;
        long allocated_stream_count = 0;
        long remaining_bandwidth_bps = bandwidth_cap;
        long minimum_primary_bandwidth = simulation_stream_count * observer->m_configuration->stream_initial_minimum_bps_per_stream;
        if (simulation_stream_count <= 0)
            minimum_primary_bandwidth = host_and_client_count * observer->m_configuration->stream_initial_minimum_bps_per_stream;
        long voice_channel_count = active_stream_count - host_and_client_count;
        if (simulation_stream_count > 0)
            voice_channel_count += load_bearing_stream_count;
        if (voice_channel_count > 0 && remaining_bandwidth_bps >= minimum_primary_bandwidth + g_network_configuration.voice_channel_bandwidth_bps)
        {
            ++reserved_voice_channels;
            for (observer_index = 0; observer_index < 32; ++observer_index)
            {
                c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                if (channel_observer->state != _observer_state_none && channel_observer->stream.active &&
                    (!channel_observer->stream.is_load_bearing || (channel_observer->stream.is_load_bearing && simulation_stream_count > 0)) &&
                    !channel_observer->stream.is_simulation)
                {
                    long bandwidth = channel_observer->stream.maximum_bandwidth_bps > g_network_configuration.voice_channel_bandwidth_bps
                        ? g_network_configuration.voice_channel_bandwidth_bps : channel_observer->stream.maximum_bandwidth_bps;
                    channel_observer->stream.allocated_bandwidth_bps = bandwidth;
                    observer->stream_set_bandwidth(observer_index, bandwidth);
                    if (allocated_stream_count == 0)
                        remaining_bandwidth_bps -= g_network_configuration.voice_channel_bandwidth_bps;
                    ++allocated_stream_count;
                }
            }
        }
        long remaining_stream_count = active_stream_count - allocated_stream_count;
        if (remaining_stream_count != 0)
        {
            if (simulation_stream_count == 0 && load_bearing_stream_count > 0)
            {
                long bandwidth = remaining_bandwidth_bps / host_and_client_count;
                if (bandwidth > observer->m_configuration->stream_out_of_game_upstream_bandwidth_bps)
                    bandwidth = observer->m_configuration->stream_out_of_game_upstream_bandwidth_bps;
                for (observer_index = 0; observer_index < 32; ++observer_index)
                {
                    c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                    if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_load_bearing)
                    {
                        remaining_bandwidth_bps -= network_observer_stream_balance_set_observer_bandwidth(observer, observer_index, active_stream_count, bandwidth,
                            observer->m_configuration->stream_initial_bps, observer->m_configuration->stream_out_of_game_upstream_bandwidth_bps, "load-bearing");
                        --remaining_stream_count;
                        ++voice_channel_count;
                    }
                }
            }
            if (remaining_stream_count != 0)
            {
                if (!g_network_configuration.observer.disable_bad_bandwidth_anticheating)
                {
                    long available_bandwidth_bps = remaining_bandwidth_bps / remaining_stream_count;
                    if (available_bandwidth_bps > observer->m_configuration->stream_distributed_client_upstream_bandwidth_bps)
                        available_bandwidth_bps = observer->m_configuration->stream_distributed_client_upstream_bandwidth_bps;
                    for (observer_index = 0; observer_index < 32; ++observer_index)
                    {
                        c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                        if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_simulation &&
                            channel_observer->stream.congest_at_rtt_msec != -1)
                        {
                            long minimum_bandwidth, minimum_budget, minimum_throughput;
                            if (channel_observer->stream.is_simulation_authority)
                            {
                                minimum_bandwidth = observer->m_configuration->badness_minimum_host_to_client_bandwidth;
                                minimum_budget = observer->m_configuration->badness_minimum_allocated_host_to_client_bandwidth;
                                minimum_throughput = observer->m_configuration->badness_minimum_client_to_host_bandwidth;
                            }
                            else
                            {
                                minimum_bandwidth = observer->m_configuration->badness_minimum_client_to_host_bandwidth;
                                minimum_budget = observer->m_configuration->badness_minimum_allocated_client_to_host_bandwidth;
                                minimum_throughput = observer->m_configuration->badness_minimum_host_to_client_bandwidth;
                            }
                            if (channel_observer->stream.current_bandwidth_bps < minimum_bandwidth && available_bandwidth_bps > minimum_budget)
                            {
                                if (++channel_observer->stream.upstream_bandwidth_failures == observer->m_configuration->consecutive_rate_failures_before_badness)
                                    observer->stream_report_bad(observer_index, "throttled upstream");
                            }
                            else
                                channel_observer->stream.upstream_bandwidth_failures = 0;
                            if ((long)(channel_observer->received_bytes_statistics.average_values_per_second() * 8.0f) < minimum_throughput)
                            {
                                if (++channel_observer->stream.downstream_bandwidth_failures == observer->m_configuration->consecutive_rate_failures_before_badness)
                                    observer->stream_report_bad(observer_index, "throttled downstream");
                            }
                            else
                                channel_observer->stream.downstream_bandwidth_failures = 0;
                            if (channel_observer->average_rtt_msec > observer->m_configuration->badness_maximum_latency_msec)
                            {
                                if (++channel_observer->stream.latency_failures == observer->m_configuration->consecutive_latency_failures_before_badness)
                                    observer->stream_report_bad(observer_index, "high latency");
                            }
                            else
                                channel_observer->stream.latency_failures = 0;
                            if (channel_observer->stream.average_lost_packet_rate > observer->m_configuration->badness_maximum_packet_loss_rate)
                            {
                                if (++channel_observer->stream.packet_loss_failures == observer->m_configuration->consecutive_packet_loss_failures_before_badness)
                                    observer->stream_report_bad(observer_index, "packet loss");
                            }
                            else
                                channel_observer->stream.packet_loss_failures = 0;
                            if (channel_observer->stream.packet_loss_spike_count >= observer->m_configuration->badness_maximum_packet_loss_spike_count)
                            {
                                if (++channel_observer->stream.packet_loss_spike_failures == observer->m_configuration->consecutive_packet_loss_spike_failures_before_badness)
                                    observer->stream_report_bad(observer_index, "packet loss spike");
                            }
                            else
                                channel_observer->stream.packet_loss_spike_failures = 0;
                            channel_observer->stream.packet_loss_spike_count = 0;
                        }
                    }
                }
                long bandwidth = remaining_bandwidth_bps / remaining_stream_count;
                for (observer_index = 0; observer_index < 32; ++observer_index)
                {
                    c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                    if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_simulation_client)
                    {
                        long minimum, desired;
                        if (channel_observer->stream.is_synchronous)
                        {
                            minimum = observer->m_configuration->stream_synchronous_client_initial_upstream_bandwidth_bps;
                            desired = observer->m_configuration->stream_synchronous_client_upstream_bandwidth_bps;
                        }
                        else
                        {
                            minimum = observer->m_configuration->stream_initial_bps;
                            desired = observer->m_configuration->stream_distributed_client_upstream_bandwidth_bps;
                        }
                        remaining_bandwidth_bps -= network_observer_stream_balance_set_observer_bandwidth(
                            observer, observer_index, active_stream_count, (bandwidth > desired ? desired : bandwidth), minimum, desired,
                            "client->host");
                        --remaining_stream_count;
                        ++voice_channel_count;
                    }
                }
                if (remaining_stream_count != 0)
                {
                    bandwidth = remaining_bandwidth_bps / remaining_stream_count;
                    for (observer_index = 0; observer_index < 32; ++observer_index)
                    {
                        c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                        if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_simulation_authority &&
                            (!channel_observer->stream.is_synchronous || !channel_observer->stream.is_synchronous_joining))
                        {
                            long minimum, desired;
                            if (channel_observer->stream.is_synchronous)
                            {
                                if (some_stream_is_synchronous_joining && !channel_observer->stream.is_synchronous_joining)
                                {
                                    desired = observer->m_configuration->stream_synchronous_non_joining_host_upstream_bandwidth_bps;
                                    minimum = observer->m_configuration->stream_initial_bps;
                                }
                                else
                                {
                                    minimum = observer->m_configuration->stream_synchronous_host_initial_upstream_bandwidth_bps;
                                    desired = observer->m_configuration->stream_synchronous_host_upstream_bandwidth_bps;
                                }
                            }
                            else
                            {
                                desired = observer->m_configuration->stream_distributed_host_upstream_bandwidth_bps;
                                minimum = observer->m_configuration->stream_initial_bps;
                            }
                            remaining_bandwidth_bps -= network_observer_stream_balance_set_observer_bandwidth(
                                observer, observer_index, active_stream_count, (bandwidth > desired ? desired : bandwidth), minimum, desired,
                                "host->client");
                            --remaining_stream_count;
                            ++voice_channel_count;
                        }
                    }
                    if (remaining_stream_count != 0)
                    {
                        bandwidth = remaining_bandwidth_bps / remaining_stream_count;
                        for (observer_index = 0; observer_index < 32; ++observer_index)
                        {
                            c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
                            if (channel_observer->state != _observer_state_none && channel_observer->stream.active && channel_observer->stream.is_simulation_authority &&
                                channel_observer->stream.is_synchronous && channel_observer->stream.is_synchronous_joining)
                            {
                                long desired = observer->m_configuration->stream_synchronous_joining_host_upstream_bandwidth_bps;
                                long minimum = observer->m_configuration->stream_synchronous_joining_host_initial_upstream_bandwidth_bps;
                                remaining_bandwidth_bps -= network_observer_stream_balance_set_observer_bandwidth(
                                    observer, observer_index, active_stream_count, (bandwidth > desired ? desired : bandwidth),
                                    minimum, desired, "host->client (joining)");
                                ++voice_channel_count;
                            }
                        }
                    }
                }
            }
        }
        if (remaining_bandwidth_bps >= g_network_configuration.voice_channel_bandwidth_bps &&
            voice_channel_count > reserved_voice_channels && !observer->m_prioritize_upload_bandwidth)
        {
            long affordable_channels = remaining_bandwidth_bps / g_network_configuration.voice_channel_bandwidth_bps;
            long extra_channels = voice_channel_count - reserved_voice_channels;
            if (extra_channels > affordable_channels)
                extra_channels = affordable_channels;
            remaining_bandwidth_bps -= extra_channels * g_network_configuration.voice_channel_bandwidth_bps;
            voice_channel_count += extra_channels;
        }
        if (g_voice_interface_globals.initialized)
        {
            g_voice_interface_globals.outgoing_channel_count_in_game = voice_channel_count;
            g_voice_interface_globals.outgoing_channel_count_out_of_game = voice_channel_count;
        }
        if (streams_wants_to_grow != 0 && !observer->m_prioritize_upload_bandwidth)
        {
            observer->m_allocated_upload_bandwidth = 0;
            network_observer_set_upload_quota(0);
        }
        else
        {
            observer->m_allocated_upload_bandwidth = remaining_bandwidth_bps;
            network_observer_set_upload_quota(remaining_bandwidth_bps);
        }
    }
    else
    {
        observer->m_allocated_upload_bandwidth = bandwidth_cap;
        network_observer_set_upload_quota(bandwidth_cap);
    }
    return (unsigned long)streams_requires_initial_probe_count > 0;
}

// 0x3dc780
void c_network_observer::stream_initialize(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    observer->last_acknowledgement_timestamp = -1;
    observer->average_rtt_msec = -1;
    observer->average_rtt_interval_msec = 0;
    observer->average_rtt_deviation_msec = g_network_configuration.initial_latency_deviation_msec;
    observer->average_rtt_fast_deviation_msec = g_network_configuration.initial_latency_deviation_msec;
    observer->current_timeout_msec = m_configuration->initial_timeout;
    observer->channel.set_connection_packet_timeout(observer->current_timeout_msec);
    memset(&observer->stream, 0, sizeof(observer->stream));
    observer->stream.active = true;
    observer->stream.is_load_bearing = false;
    observer->stream.is_simulation = observer->channel.simulation_attached();
    observer->stream.is_simulation_authority = observer->channel.simulation_is_authority();
    observer->stream.is_simulation_client = observer->channel.simulation_attached() && !observer->channel.simulation_is_authority();
    observer->stream.recent_period_throughput_bps = -1;
    observer->stream.period_minimum_average_rtt_msec = -1;
    observer->stream.period_maximum_average_rtt_msec = -1;
    observer->stream.period_start_average_rtt_msec = -1;
    observer->stream.mini_period_initial_rtt_msec = -1;
    observer->stream.mini_period_initial_lost_packet_rate = -1;
    observer->stream.mini_period_maximum_average_rtt_fast_deviation = -1;
    observer->stream.mini_period_maximum_average_rtt = -1;
    observer->stream.mini_period_last_maximum_average_rtt = -1;
    observer->stream.probe_maximum_rtt_msec = -1;
    observer->stream.related_probe_maximum_rtt_msec = -1;
    observer->stream.probe_previous_bandwidth = -1;
    observer->stream.consecutive_probe_failures = 0;
    observer->stream.consecutive_probe_successes = 0;
    observer->stream.allocated_bandwidth_bps = m_configuration->stream_minimum_bps;
    observer->stream.maximum_bandwidth_bps = m_configuration->stream_maximum_bps + 1024;
    observer->stream.stream_requires_more_bandwidth = false;
    observer->stream.current_bandwidth_bps = 0;
    if (observer->stream.is_simulation)
    {
        network_observer_bandwidth_monitor_start(observer_index);
        observer->bandwidth_monitor_throughput_minimum_bps = 0x7fffffff;
    }
    observer->stream.congest_at_rtt_msec = -1;
    observer->stream.congest_at_lost_packet_rate = -1;
    observer->stream.congest_at_rtt_locked = false;
    stream_set_bandwidth(observer_index, m_configuration->stream_minimum_bps);
    m_stream_period_restart_flag = true;
}

// 0x3dc918
void c_network_observer::stream_set_bandwidth(long observer_index, long stream_bandwidth_bps)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    long minimum_bandwidth_bps = m_configuration->stream_minimum_bps;
    long effective_bandwidth_bps = stream_bandwidth_bps <= minimum_bandwidth_bps ? minimum_bandwidth_bps : stream_bandwidth_bps;
    if (observer->stream.current_bandwidth_bps != effective_bandwidth_bps)
    {
        float packet_rate = packet_rate_get_maximum_given_bandwidth_bps(effective_bandwidth_bps, observer->stream.is_simulation, false);
        stream_set_parameters(observer_index, effective_bandwidth_bps, packet_rate);
        observer->stream.current_packet_rate_limiting = packet_rate_is_limiting(
            observer->stream.current_packet_rate, observer->stream.is_load_bearing, observer->stream.is_simulation, false);
    }
}

// 0x3dc9f8
void c_network_observer::bandwidth_monitor_events(long observer_index, long transmission_bps, long throughput_bps)
{

  s_channel_observer *observer = &m_channel_observers[observer_index];
  int minimum_bandwidth;
  int maximum_bandwidth;
  int interval_count;
  int max_sample;

  minimum_bandwidth = observer->bandwidth_monitor_throughput_minimum_bps > throughput_bps ? throughput_bps : observer->bandwidth_monitor_throughput_minimum_bps;
  observer->bandwidth_monitor_throughput_minimum_bps = minimum_bandwidth;

  if (observer->bandwidth_monitor_throughput_maximum_bps > throughput_bps)
    maximum_bandwidth = observer->bandwidth_monitor_throughput_maximum_bps;
  else
    maximum_bandwidth = throughput_bps;
  observer->bandwidth_monitor_throughput_maximum_bps = maximum_bandwidth;

  interval_count = observer->bandwidth_monitor_period_count + 1;
  observer->bandwidth_monitor_period_count = interval_count;
  if (interval_count < m_configuration->bandwidth_monitor_period_count)
    return;

  max_sample = observer->bandwidth_monitor_previous_maximum_bps;
  if (!(maximum_bandwidth <= max_sample))
    max_sample = maximum_bandwidth;

  if (observer->bandwidth_monitor_interval_count != 0) {
    if (minimum_bandwidth == 0) {
      observer->bandwidth_event_counters[_observer_bandwidth_event_interruption]++;
    } else if (max_sample <= m_configuration->bandwidth_monitor_limitation_bps) {
      observer->bandwidth_event_counters[_observer_bandwidth_event_limitation]++;
    } else if (minimum_bandwidth < m_configuration->bandwidth_monitor_constriction_fraction * (float)max_sample) {
      observer->bandwidth_event_counters[_observer_bandwidth_event_constriction]++;
    } else {
      observer->bandwidth_event_counters[_observer_bandwidth_event_none]++;
    }
  }

  observer->bandwidth_monitor_previous_maximum_bps = maximum_bandwidth;
  observer->bandwidth_monitor_interval_count++;
  observer->bandwidth_monitor_period_count = 0;
  observer->bandwidth_monitor_throughput_minimum_bps = 0x7fffffff;
  observer->bandwidth_monitor_throughput_maximum_bps = 0;
}

// @address 0x3f43a0 ?get_secure_connection_status@c_network_observer@@ABA?AW4e_transport_secure_connection@@J@Z
e_transport_secure_connection c_network_observer::get_secure_connection_status(long observer_index) const
{
    s_channel_observer *observer = (s_channel_observer *)&m_channel_observers[observer_index];
    e_transport_secure_connection result = _transport_secure_connection_none;
    if (transport_address_valid(&observer->secure_connection_address))
        result = transport_secure_connection_status(&observer->secure_connection_address);
    return result;
}

// @address 0x3f3c90 ?update_observer_connection_initiation@c_network_observer@@AAAXJ@Z
void c_network_observer::update_observer_connection_initiation(long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state == _observer_state_none)
        return;
    bool retry = false;
    if (observer->state == _observer_state_dead &&
        network_observer_time_since(observer->state_entry_timestamp) >= m_configuration->death_recovery_time)
    {
        change_observer_state(observer_index, _observer_state_idle);
        s_channel_observer *reset_observer = &m_channel_observers[observer_index];
        reset_observer->connection_attempts = 0;
        observer->secure_connection_discarded_owner_mask = 0;
        observer->secure_connection_owner = -1;
        discard_secure_connection(observer_index, false, _network_channel_reason_none);
        update_observer_secure_state(observer_index);
        update_observer_connection_state(observer_index);
        update_observer_connection_initiation(observer_index);
    }
    if (observer->state == _observer_state_waiting && (observer->flags & FLAG(_observer_initiate_connection_bit)) != 0)
    {
        change_observer_state(observer_index, _observer_state_connect_ready);
        observer->connection_attempts = 0;
    }
    if (observer->state != _observer_state_idle && observer->state != _observer_state_connect_ready &&
        observer->state != _observer_state_disconnected)
        return;
    bool proceed = false;
    long retry_count;
    const long *retry_timeouts;
    if (observer->state == _observer_state_idle)
    {
        retry_count = m_configuration->initiation_retry[_observer_retry_idle].retry_count;
        retry_timeouts = m_configuration->initiation_retry[_observer_retry_idle].retry_timeouts;
        // match: 0x3f3c90: value range assumption guides branch lowering
        __assume(retry_count >= 0);
    }
    else if ((observer->flags & FLAG(_observer_ever_connected_bit)) == 0)
    {
        retry_count = m_configuration->initiation_retry[_observer_retry_never_connected].retry_count;
        retry_timeouts = m_configuration->initiation_retry[_observer_retry_never_connected].retry_timeouts;
        // match: 0x3f3c90: value range assumption guides branch lowering
        __assume(retry_count >= 0);
    }
    else if (m_has_simulation_stream && observer->stream.active && !observer->stream.is_simulation)
    {
        retry_count = m_configuration->initiation_retry[_observer_retry_no_simulation_stream].retry_count;
        retry_timeouts = m_configuration->initiation_retry[_observer_retry_no_simulation_stream].retry_timeouts;
        // match: 0x3f3c90: value range assumption guides branch lowering
        __assume(retry_count >= 0);
    }
    else
    {
        retry_count = m_configuration->initiation_retry[_observer_retry_was_connected].retry_count;
        retry_timeouts = m_configuration->initiation_retry[_observer_retry_was_connected].retry_timeouts;
        // match: 0x3f3c90: value range assumption guides branch lowering
        __assume(retry_count >= 0);
    }
    if (observer->connection_attempts == 0 && (observer->flags & FLAG(_observer_ever_connected_bit)) == 0)
    {
        proceed = true;
    }
    else
    {
        for (long owner_index = 0; owner_index < 4; owner_index++)
        {
            if (observer->owner_flags & (1 << owner_index))
            {
                c_network_observer_owner *owner = m_owners[owner_index].owner;
                if (owner->should_initiate_connection(observer_index, (bool)(_rotl(observer->flags, 32 - _observer_ever_connected_bit) & 1)))
                    proceed = true;
            }
        }
    }
    if (!proceed)
    {
        if (update_undesired_connection_timers(observer_index, _network_channel_reason_none))
        {
            discard_secure_connection(observer_index, false, _network_channel_reason_none);
            change_observer_state(observer_index, _observer_state_dead);
        }
    }
    else
    {
        memset(&observer->undesired_connection_timestamp, 0, sizeof(observer->undesired_connection_timestamp) + sizeof(observer->undesired_connection_empty_timestamp));
        short retry_attempts = observer->connection_attempts;
        if ((observer->connection_attempts) < 0 || retry_attempts >= retry_count)
        {
            discard_secure_connection(observer_index, false, _network_channel_reason_none);
            change_observer_state(observer_index, _observer_state_dead);
        }
        else
        {
            long retry_timeout = retry_timeouts[retry_attempts];
            retry = network_observer_time_since(observer->state_entry_timestamp) >= retry_timeout;
        }
    }
    if (!retry)
        return;
    if (observer->state == _observer_state_idle)
    {
        if (acquire_secure_connection(observer_index))
            change_observer_state(observer_index, _observer_state_securing);
        else
            change_observer_state(observer_index, _observer_state_dead);
        return;
    }
    else
    {
        observer->channel.open(&observer->secure_connection_address, true, 0xffffffff);
        if (observer->state == _observer_state_connect_ready)
            change_observer_state(observer_index, _observer_state_connecting);
        else
            change_observer_state(observer_index, _observer_state_reconnecting);
    }
}


// @address 0x133790 ?monitor@c_network_observer@@SAXPAV1@@Z
void c_network_observer::monitor(c_network_observer *observer)
{
    observer = g_network_observer;
    for (long observer_index = 0; observer_index < 32; observer_index++)
    {
        s_channel_observer *channel_observer = &observer->m_channel_observers[observer_index];
        if (channel_observer->state != _observer_state_none)
        {
            if (!channel_observer->owner_flags &&
                observer->update_undesired_connection_timers(observer_index, _network_channel_reason_observer_owners_released))
                observer->release_observer(observer_index);
            if (channel_observer->state != _observer_state_none)
            {
                observer->update_observer_secure_state(observer_index);
                observer->update_observer_connection_state(observer_index);
                observer->update_observer_connection_initiation(observer_index);
                observer->update_observer_timeout(observer_index);
                observer->update_observer_qos(observer_index);
            }
        }
    }
    observer->stream_update();
    observer->update_voice_repeater_use();
}

// @address 0x3f2b90 ?observer_channel_initiate_connection@c_network_observer@@QAAXW4e_network_observer_owner@@J@Z
void c_network_observer::observer_channel_initiate_connection(e_network_observer_owner owner_type, long observer_index)
{
    s_channel_observer *observer = &m_channel_observers[observer_index];
    if (observer->state == _observer_state_dead)
    {
        change_observer_state(observer_index, _observer_state_idle);
        observer->connection_attempts = 0;
    }
    observer->flags |= FLAG(_observer_initiate_connection_bit);
    update_observer_secure_state(observer_index);
    update_observer_connection_state(observer_index);
    update_observer_connection_initiation(observer_index);
}
