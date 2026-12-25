// networkinglibxbox/network_bandwidth.obj: from the records 0x903a8 0x3dcb18 0x3dcba8 0x3dcc78 0x3dcdc0 0x3dcfd0
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
// @address 0xa0278 ?network_bandwidth_update@@YAXXZ
// @address 0x3f5880 ?network_bandwidth_get_estimated_maximum_machine_capacity_of_bandwidth@@YAJJ@Z
// @address 0x3f59e0 ?network_bandwidth_compute_average@@YAJJPBJ@Z
// @address 0x3f5d38 ?network_bandwidth_update_estimate@@YAXXZ
#include <string.h>
#include "memory/tls_globals.h"
#include "cseries/cseries_types.h"
#include "game/game_globals_storage.h"

#include "game/game.h"
#include "game/game_simulation_predicates.h"
#include "game/game_state_accessors.h"
#include "cseries/crt_xdk.h"
#include "simulation/simulation.h"
#include "networking/logic/network_bandwidth.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/transport/transport_qos_types.h"
#include "networking/network_time_types.h"
// reset_bandwidth is c_network_observer's member (0x3d8f98): the observer is its this.
#include "networking/session/network_session_parameter_observer.h"
#include "networking/logic/network_bandwidth_globals.h"
static s_network_bandwidth_globals network_bandwidth_globals;

void network_bandwidth_dispose()
{
  network_bandwidth_globals.initialized = false;
}

// 0x903a8 helpers and callees
// @address 0x8e64d8 g_network_time_globals

void network_bandwidth_update(void)
{
  bool tracking = false;
  bool restricted = false;
  if (network_bandwidth_globals.online_environment && game_in_progress() &&
      game_simulation::game_is_distributed() && game_simulation::game_is_server() && !game_is_playback())
    tracking = true;
  if (!game_in_progress_inline()) {
    restricted = network_bandwidth_globals.in_game;
  } else if (tls_game_globals()->options.game_mode != 3) {
    restricted = true;
  }
  c_network_observer *observer = network_bandwidth_globals.observer;
  if (restricted && !network_bandwidth_globals.in_game) {
    network_bandwidth_globals.in_game = true;
    observer->m_bandwidth_congestion_bps = -1;
  } else if (!restricted && network_bandwidth_globals.in_game) {
    network_bandwidth_globals.in_game = false;
    observer->m_bandwidth_congestion_bps = -1;
  }
  if (tracking && !network_bandwidth_globals.tracking_bandwidth) {
    if (network_bandwidth_globals.initialized) {
      observer->reset_bandwidth();
      network_bandwidth_globals.tracking_bandwidth = true;
      long now;
      if (g_network_time_globals.time_locked)
        now = g_network_time_globals.time_locked_timestamp;
      else
        now = GetTickCount();
      network_bandwidth_globals.tracking_start_timestamp = now;
    }
  } else if (!tracking && network_bandwidth_globals.tracking_bandwidth) {
    network_bandwidth_tracking_end();
  }
}

long network_bandwidth_get_estimated_maximum_machine_capacity_of_bandwidth(long bandwidth)
{
  long level;
  for (level = 16; level > 0; level--) {
    if (bandwidth >= g_network_configuration.machine_capacity_bandwidth_thresholds[level])
      break;
  }
  return MIN(MAX(level, 1), 16);
}

// 0x3dcba8
void network_bandwidth_notify_live_service_qos_measurement(const s_transport_qos_result *transport_qos_result)
{
  s_network_bandwidth_persistent_data *history = network_bandwidth_globals.history;
  if (history) {
    if (history->qos_sample_count >= 8) {
      history->qos_sample_count = 7;
      memmove(history->qos_sample_bps, history->qos_sample_bps + 1, sizeof(history->qos_sample_bps) - sizeof(history->qos_sample_bps[0]));
      history = network_bandwidth_globals.history;
    }
    history->qos_sample_bps[history->qos_sample_count] = transport_qos_result->bandwidth_upstream_bps;
    history->qos_sample_count++;
    ::network_bandwidth_update_estimate();
    if (network_bandwidth_globals.estimate_based_on_measurement &&
        (int64)transport_qos_result->bandwidth_upstream_bps >
            (int64)network_bandwidth_globals.estimated_bps + (int64)network_bandwidth_globals.configuration->bandwidth_dispute_threshold_bps)
    {
      network_bandwidth_globals.history->bandwidth_dispute_count++;
      ::network_bandwidth_update_estimate();
    }
  }
}

long network_bandwidth_compute_average(long sample_count, const long *samples)
{
    if (sample_count <= 0)
        return 0;
    if (sample_count > 128)
        sample_count = 128;

    long sorted[128];
    long sorted_count;
    long trim_count = (long)((float)sample_count * network_bandwidth_globals.configuration->bandwidth_outlier_discard_fraction);
    if (trim_count > 0) {
        sorted_count = 0;
        for (long sample_index = 0; sample_index < sample_count; sample_index++) {
            for (long insertion_index = sorted_count; insertion_index >= 0; insertion_index--) {
                if (insertion_index > 0 && sorted[insertion_index - 1] > samples[sample_index]) {
                    sorted[insertion_index] = sorted[insertion_index - 1];
                } else {
                    sorted[insertion_index] = samples[sample_index];
                    break;
                }
            }
            sorted_count++;
        }
        if (trim_count * 2 >= sorted_count)
            trim_count = (sorted_count - 1) / 2;
        sorted_count = sorted_count - trim_count * 2;
        if (trim_count > 0 && sorted_count > 0)
            memmove(sorted, sorted + trim_count, sorted_count * 4);
    } else {
        memcpy(sorted, samples, sample_count * 4);
        sorted_count = sample_count;
    }
    if (sorted_count <= 0)
        return 0;
    int64 sum = 0;
    for (long sorted_index = 0; sorted_index < sorted_count; sorted_index++)
        sum += (int64)sorted[sorted_index];
    int64 avg = sum / (int64)sorted_count;
    if (avg > 0x7fffffff)
        return 0x7fffffff;
    if (avg < 0)
        return 0;
    return (long)avg;
}

static __forceinline long network_bandwidth_system_time() {
  if (g_network_time_globals.time_locked)
    return g_network_time_globals.time_locked_timestamp;
  return GetTickCount();
}

static __forceinline bool network_bandwidth_sample_get(c_network_observer *observer, float *ratio, long *first, long *second) {
  bool result = false;
  if (observer->m_bandwidth_maximum_throughput_bps != -1 && observer->m_bandwidth_congestion_bps != -1 &&
      observer->m_bandwidth_satiation_count[1] + observer->m_bandwidth_satiation_count[0] > 0) {
    *first = observer->m_bandwidth_maximum_throughput_bps;
    *second = observer->m_bandwidth_congestion_bps;
    result = true;
    *ratio = (float)observer->m_bandwidth_satiation_count[1] / (float)(observer->m_bandwidth_satiation_count[1] + observer->m_bandwidth_satiation_count[0]);
  }
  return result;
}

// @address 0x3f5b28 ?network_bandwidth_tracking_end@@YAXXZ
void network_bandwidth_tracking_end(void)
{
  long first;
  long second;
  float ratio;
  if (network_bandwidth_globals.tracking_bandwidth) {
    if (network_bandwidth_sample_get(network_bandwidth_globals.observer, &ratio, &first, &second) && network_bandwidth_globals.history) {
      long start = network_bandwidth_globals.tracking_start_timestamp;
      bool due = (long)((unsigned long)network_bandwidth_system_time() - (unsigned long)start) >= network_bandwidth_globals.configuration->bandwidth_tracking_minimum_duration_msec;
      bool low = ratio < network_bandwidth_globals.configuration->bandwidth_tracking_maximum_satiation;
      if (due && !low && (first < network_bandwidth_globals.estimated_bps || second < network_bandwidth_globals.estimated_bps))
        due = false;
      if (due) {
        s_network_bandwidth_persistent_data *history = network_bandwidth_globals.history;
        if (history->bandwidth_measurement_count >= 8) {
          history->bandwidth_measurement_count = 7;
          memmove(history->bandwidth_measurement_successful_bps, history->bandwidth_measurement_successful_bps + 1, sizeof(history->bandwidth_measurement_successful_bps) - sizeof(history->bandwidth_measurement_successful_bps[0]));
          memmove(network_bandwidth_globals.history->bandwidth_measurement_unsafe_bps, network_bandwidth_globals.history->bandwidth_measurement_unsafe_bps + 1,
              network_bandwidth_globals.history->bandwidth_measurement_count * 4);
          history = network_bandwidth_globals.history;
        }
        history->bandwidth_measurement_successful_bps[history->bandwidth_measurement_count] = first;
        history->bandwidth_measurement_unsafe_bps[history->bandwidth_measurement_count] = second;
        history->bandwidth_measurement_count++;
        memset(&history->bandwidth_dispute_count, 0, sizeof(history->bandwidth_dispute_count));
        ::network_bandwidth_update_estimate();
      }
    }
    ((c_network_observer *)network_bandwidth_globals.observer)->reset_bandwidth();
    network_bandwidth_globals.tracking_bandwidth = false;
  }
}

static __forceinline void network_bandwidth_set_estimated_bandwidth(c_network_observer *observer, long bandwidth, bool estimated)
{
  if (!observer->m_allow_bandwidth_estimate_override) {
    if (bandwidth == -1) {
      observer->m_bandwidth_estimated_bps = 0x200000; // Conservative 2 Mbps default until measured (still 16p-capable, avoids fake 16 Mbps)
      observer->m_bandwidth_estimate_reliable = true;
    } else {
      observer->m_bandwidth_estimated_bps = MIN(MAX(bandwidth, observer->m_configuration->minimum_bandwidth_bps), 0x1000000);
      observer->m_bandwidth_estimate_reliable = estimated;
    }
    observer->reset_bandwidth();
    observer->m_allow_bandwidth_estimate_override = false;
  }
}

void network_bandwidth_update_estimate(void)
{
  long capacity = 16;
  long bandwidth = -1;
  bool estimated = false;
  if (network_bandwidth_globals.history && network_bandwidth_globals.online_environment) {
    long good = 0, unsafe = 0, qos = 0;
    if (network_bandwidth_globals.history->bandwidth_measurement_count >= network_bandwidth_globals.configuration->bandwidth_minimum_measurement_count) {
      good = network_bandwidth_compute_average(network_bandwidth_globals.history->bandwidth_measurement_count, network_bandwidth_globals.history->bandwidth_measurement_successful_bps);
      unsafe = network_bandwidth_compute_average(network_bandwidth_globals.history->bandwidth_measurement_count, network_bandwidth_globals.history->bandwidth_measurement_unsafe_bps);
    }
    if (network_bandwidth_globals.history->qos_sample_count > 0)
      qos = network_bandwidth_compute_average(network_bandwidth_globals.history->qos_sample_count, network_bandwidth_globals.history->qos_sample_bps);
    if (good > 0) {
      int64 safe_unsafe = (int64)unsafe - (int64)network_bandwidth_globals.configuration->bandwidth_safety_margin_bps;
      long safe_unsafe_bps = safe_unsafe > 0x7fffffff ? 0x7fffffff : (long)safe_unsafe;
      bandwidth = (good <= safe_unsafe_bps ? good : safe_unsafe_bps);
      bandwidth = MAX(bandwidth, network_bandwidth_globals.configuration->bandwidth_minimum_known_good_bps);
      estimated = true;
      if (qos > bandwidth && network_bandwidth_globals.history->bandwidth_dispute_count > network_bandwidth_globals.configuration->bandwidth_dispute_minimum_count) {
        long excess = network_bandwidth_globals.history->bandwidth_dispute_count - network_bandwidth_globals.configuration->bandwidth_dispute_minimum_count;
        int64 disputed_64 = (int64)bandwidth + (int64)excess * (int64)network_bandwidth_globals.configuration->bandwidth_dispute_increase_bps;
        long disputed = disputed_64 > (int64)qos ? qos : (disputed_64 > 0x7fffffff ? 0x7fffffff : (long)disputed_64);
        bandwidth = disputed;
      }
    } else if (qos > 0) {
      bandwidth = MAX(qos, network_bandwidth_globals.configuration->bandwidth_minimum_known_good_bps);
    }
  }
  if (bandwidth != -1)
    capacity = network_bandwidth_get_estimated_maximum_machine_capacity_of_bandwidth(bandwidth);
  network_bandwidth_globals.estimated_bps = bandwidth;
  network_bandwidth_globals.estimate_based_on_measurement = estimated;
  network_bandwidth_globals.estimated_max_machine_count = capacity;
  network_bandwidth_set_estimated_bandwidth(network_bandwidth_globals.observer, network_bandwidth_globals.estimated_bps, network_bandwidth_globals.estimate_based_on_measurement);
}
