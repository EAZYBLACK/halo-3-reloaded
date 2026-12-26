// networkinglibxbox/online_lsp.obj: from the records 0x96988 0x3a3070 0x3a3490 0x3a3530 0x3a3610 0x3a3668 0x3a36e8 0x3a3850 0x3a3a10 0x3a3c30
// @compiler xdk6130
// @flags /TP /O2
#include "cseries/crt_xdk.h"
#include "cseries/cseries.h"
#include "multithreading/synchronization_types.h"
#include "networking/network_configuration_types.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "memory/static_arrays.h"
#include <string.h>
#include "multithreading/synchronization.h"
#include "multithreading/critical_section_scope.h"
#include "networking/online/online_lsp_xenon.h"
#include "networking/online/online_lsp_search_task.h"
#include "networking/online/online_xenon.h"
#include "networking/online_lsp_server_acquire_result_types.h"
#include "networking/online/online_lsp.h"
#include "networking/online/xtitle_server_info_types.h"
#include "xbox/xnet_services.h"
// @address 0x3b9310 ?server_connected@c_online_lsp_manager@@QAAXJ@Z
// @address 0x3b93b0 ?disconnect_from_server@c_online_lsp_manager@@QAAXJ_N@Z
// @address 0x3b9490 ?clear_activated_servers@c_online_lsp_manager@@AAAXXZ
// @address 0x3b94e8 ?reset@c_online_lsp_manager@@AAAXXZ
// @address 0x3b9568 ?get_best_server_index@c_online_lsp_manager@@AAAJW4e_online_lsp_service_type@@PAJ@Z
// @address 0x3b96d0 ?service_type_in_list@c_online_lsp_manager@@CA_NPBV?$c_static_string@$03@@PBV?$c_static_string@$0MI@@@@Z
// @address 0x3b9ac0 ?length@?$c_static_string@$0MI@@@QBAJXZ
// @address 0xa6738 ?update@c_online_lsp_manager@@QAAXXZ
#include "networking/network_configuration.h"
namespace {
class c_online_lsp_update_scope {
public:
    long m_critical_section;
public:
    __forceinline c_online_lsp_update_scope(long critical_section)
        : m_critical_section(critical_section)
    {
        internal_critical_section_enter(m_critical_section);
    }
    __forceinline ~c_online_lsp_update_scope()
    {
        // match: volatile pointer cast preserves memory access order
        _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_lsp_manager].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_lsp_manager].critical_section);
    }
};
}
#include "networking/online/online_lsp_manager.h"
struct s_server_connect_info {
    c_static_string<16> ip;
    unsigned short port;
    c_static_string<200> services_supported;
};
// match: 0x71f520: constructor is inlined into global initialization.
__forceinline c_online_lsp_manager::c_online_lsp_manager()
{
    m_next_client_token = 0;
    memset(m_server_failure_counts, 0, sizeof(m_server_failure_counts));
    clear_activated_servers();
}
__forceinline bool c_online_lsp_manager::anyone_connecting(long service_type)
{
    bool result = false;
    for (long i = 0; i < 16; i++) {
        if (m_current_clients[i].service_type == service_type && m_current_clients[i].client_state == _client_state_connecting) {
            result = true;
            break;
        }
    }
    return result;
}
__forceinline bool c_online_lsp_manager::anyone_connected(long service_type)
{
    bool result = false;
    for (long i = 0; i < 16; i++) {
        if (m_current_clients[i].service_type == service_type && m_current_clients[i].client_state == _client_state_connected) {
            result = true;
            break;
        }
    }
    return result;
}
__forceinline bool c_online_lsp_manager::has_had_recent_activity()
{
    bool result = false;
    unsigned long now = GetTickCount();
    long elapsed = now - m_last_use_time;
    if (elapsed < g_network_configuration.lsp_configuration.recent_activity_milliseconds)
        result = true;
    return result;
}
c_online_lsp_manager g_online_lsp_manager;
const s_server_connect_info k_additional_raw_upload_address_list[1] = { { "0.0.0.0", 0, "" } };
const c_static_string<4> g_server_descriptions[5] = { "ttl", "usr", "shr", "web", "dbg" };

void c_online_lsp_manager::server_connected(long connection_token) {
    c_critical_section_scope lock(k_crit_section_lsp_manager);
    long slot_index = find_slot_index_from_token(connection_token);
    if (slot_index != -1 && m_current_clients[slot_index].client_state == _client_state_connecting)
        m_current_clients[slot_index].client_state = _client_state_connected;
}
void c_online_lsp_manager::disconnect_from_server(long connection_token, bool client_completed_successfully) {
    c_critical_section_scope lock(k_crit_section_lsp_manager);
    long slot_index = find_slot_index_from_token(connection_token);
    if (slot_index != -1) {
        if (!client_completed_successfully) {
            long entry_index = m_current_clients[slot_index].service_type;
            m_server_failure_counts[m_activated_servers[entry_index].currently_activated_server_index]++;
        }
        clear_client(slot_index);
        m_last_use_time = GetTickCount();
    }
}
void c_online_lsp_manager::clear_activated_servers() {
    for (long service_index = 0; service_index < 5; service_index++) {
        m_activated_servers[service_index].currently_activated_server_index = -1;
        m_activated_servers[service_index].currently_activated_server_ip = 0;
        m_activated_servers[service_index].currently_activated_server_port = 0;
    }
    for (long client_index = 0; client_index < 16; client_index++) {
        clear_client(client_index);
    }
}
void c_online_lsp_manager::reset() {
    m_lsp_server_count = 0;
    m_raw_server_count = 0;
    memset(m_server_failure_counts, 0, sizeof(m_server_failure_counts));
    online_lsp_deactivate();
    clear_activated_servers();
    m_last_search_start_time = 0;
}
void c_online_lsp_manager::update() {
    bool idle = true;
    bool service_available = online_lsp_service_available();
    c_online_lsp_update_scope lock(k_crit_section_lsp_manager);
    for (long type = 0; type < 5; type++) {
        idle &= !anyone_connecting(type);
        idle &= !anyone_connected(type);
    }
    bool currently_available = online_lsp_service_available();
    if (currently_available != m_last_online_state) {
        reset();
        m_last_online_state = currently_available;
    }
    if (idle && !has_had_recent_activity() && service_available && g_online_lsp_globals.desired_state == _online_lsp_state_search_succeeded) {
        online_lsp_deactivate();
        clear_activated_servers();
    }
    ::online_lsp_update();
}
long c_online_lsp_manager::get_best_server_index(e_online_lsp_service_type service_type, long *best_server_failure_count) {
    long best_index = -1;
    long best_score = g_network_configuration.lsp_configuration.server_retry_count;
    long server_index;
    for (server_index = 0; server_index < m_lsp_server_count; server_index++) {
        char description[200];
        bool description_valid = false;
        XTITLE_SERVER_INFO *server = g_online_lsp_globals.search_task->get_found_server(server_index);
        description[0] = 0;
        if (server) {
            strncpy(description, server->description, 200);
            description[199] = 0;
            description_valid = true;
        }
        if (description_valid && service_type_in_list(&g_server_descriptions[(long)service_type], (const c_static_string<200> *)description) &&
            m_server_failure_counts[server_index] < best_score) {
            best_index = server_index;
            best_score = m_server_failure_counts[best_index];
        }
    }
    for (server_index = 0; server_index < m_raw_server_count; server_index++) {
        if (service_type_in_list(&g_server_descriptions[(long)service_type], &k_additional_raw_upload_address_list[server_index].services_supported) &&
            m_server_failure_counts[server_index + m_lsp_server_count] < best_score) {
            best_index = server_index + m_lsp_server_count;
            best_score = m_server_failure_counts[best_index];
        }
    }
    if (best_server_failure_count)
        *best_server_failure_count = best_score;
    return best_index;
}
bool c_online_lsp_manager::service_type_in_list(const c_static_string<4> *service_requested, const c_static_string<200> *server_description) {
    char remaining[208];
    char entry[200];
    const char *first_hit;
    const char *second_hit;
    bool done;
    long separator_offset;
    long rest_start;
    long rest_length;
    long copy_length;
    strncpy((char *)remaining, server_description->m_string, 200);
    remaining[199] = 0;
    entry[0] = 0;
    done = (server_description->length() == 0);
    while (!(unsigned char)done) {
        if (((const c_static_string<200> *)remaining)->length() <= 0)
            break;
        first_hit = strstr((char *)remaining, ",");
        if (first_hit == 0 || (long)(first_hit - remaining) == -1)
            break;
        separator_offset = -1;
        if (((const c_static_string<200> *)remaining)->length() > 0) {
            second_hit = strstr((char *)remaining, ",");
            if (second_hit != 0) {
                separator_offset = (long)(second_hit - remaining);
                if (separator_offset > 0 && separator_offset <= ((const c_static_string<200> *)remaining)->length()) {
                    copy_length = separator_offset + 1;
                    if (copy_length > 200)
                        copy_length = 200;
                    strncpy((char *)entry, (char *)remaining, copy_length);
                    entry[copy_length - 1] = 0;
                }
            }
        }
        done = (strncmp((char *)entry, service_requested->m_string, 200) == 0) | done;
        strncpy((char *)entry, (char *)remaining, 200);
        entry[199] = 0;
        rest_start = separator_offset + 1;
        // TU2 (12070): stop once the separator was the last character (TU0 could loop forever on a trailing ',')
        if (rest_start >= ((const c_static_string<200> *)entry)->length())
            break;
        rest_length = ((const c_static_string<200> *)entry)->length() - separator_offset - 1;
        if (rest_start >= 0 && rest_length > 0 && rest_start + rest_length <= ((const c_static_string<200> *)entry)->length()) {
            copy_length = rest_length + 1;
            if (copy_length > 200)
                copy_length = 200;
            strncpy((char *)remaining, (char *)entry + rest_start, copy_length);
            remaining[copy_length - 1] = 0;
        }
    }
    return (strncmp((char *)remaining, service_requested->m_string, 200) == 0) | done;
}
template<long k_maximum_count>
long c_static_string<k_maximum_count>::length() const {
    return csstrnlen(this->m_string, k_maximum_count);
}
template long c_static_string<200>::length() const;

static __forceinline bool online_lsp2_translate_server(XTITLE_SERVER_INFO *server, long *ip_address)
{
    bool result = false;
    if (online_is_connected_to_live()) {
        long translated_address;
        if (XNetServerToInAddr(server->address, 0x4d530064, &translated_address) == 0) {
            result = true;
            *ip_address = translated_address;
        }
    }
    return result;
}
static __forceinline bool online_lsp2_activate_and_retrieve_server(long server_index, long *ip_address)
{
    bool result = false;
    XTITLE_SERVER_INFO *server = g_online_lsp_globals.search_task->get_found_server(server_index);
    if (g_online_lsp_globals.registered_servers[server_index].registered) {
        *ip_address = g_online_lsp_globals.registered_servers[server_index].ip_address;
        result = true;
    } else if (online_lsp2_translate_server(server, ip_address)) {
        g_online_lsp_globals.registered_servers[server_index].registered = true;
        g_online_lsp_globals.registered_servers[server_index].ip_address = *ip_address;
        result = true;
    }
    return result;
}
// @address 0x3b98a0 ?register_best_server@c_online_lsp_manager@@AAA_NW4e_online_lsp_service_type@@JPAJPAG@Z
bool c_online_lsp_manager::register_best_server(e_online_lsp_service_type service_type, long service_id, long *ip_address, unsigned short *port)
{
    bool result = false;
    if (anyone_connected(service_type)) {
        *ip_address = m_activated_servers[service_type].currently_activated_server_ip;
        *port = m_activated_servers[service_type].currently_activated_server_port;
        result = true;
    } else {
        long best_score = g_network_configuration.lsp_configuration.server_retry_count;
        long best_server_index = get_best_server_index(service_type, &best_score);
        if (best_server_index != -1) {
            if (best_server_index == m_activated_servers[service_type].currently_activated_server_index) {
                *ip_address = m_activated_servers[service_type].currently_activated_server_ip;
                *port = m_activated_servers[service_type].currently_activated_server_port;
                result = true;
            } else if (best_server_index < m_lsp_server_count) {
                if (online_lsp2_activate_and_retrieve_server(best_server_index, ip_address)) {
                    *port = (unsigned short)service_id;
                    result = true;
                }
            } else {
                *ip_address = inet_addr(k_additional_raw_upload_address_list[best_server_index - m_lsp_server_count].ip.get_string());
                *port = k_additional_raw_upload_address_list[best_server_index - m_lsp_server_count].port;
                result = true;
            }
        }
        if (result) {
            m_activated_servers[service_type].currently_activated_server_index = best_server_index;
            m_activated_servers[service_type].currently_activated_server_ip = *ip_address;
            m_activated_servers[service_type].currently_activated_server_port = *port;
        }
    }
    return result;
}

static __forceinline unsigned short online_lsp3_random_port()
{
    s_lsp_configuration *configuration = &g_network_configuration.lsp_configuration;
    short lower = (short)configuration->port_range_start;
    long upper = configuration->port_range_start + configuration->port_range_count;
    return (unsigned short)random_range(get_local_random_seed_address(), (short)lower, (short)upper);
}
static __forceinline void online_lsp3_initialize_configuration()
{
    s_lsp_configuration empty;
    memset(&empty, 0, sizeof(empty));
    s_lsp_configuration *configuration = &g_network_configuration.lsp_configuration;
    if (memcmp(configuration, &empty, sizeof(empty)) == 0) {
        configuration->port_range_start = 1001;
        configuration->port_range_count = 2;
        configuration->server_retry_count = 3;
        configuration->search_results_fresh_milliseconds = 300000;
        configuration->recent_activity_milliseconds = 60000;
    }
}
// @address 0x3b8ef0 ?acquire_server@c_online_lsp_manager@@QAA?AW4e_online_lsp_server_acquire_result@@W4e_online_lsp_service_type@@PAJ1PAGPBD@Z
e_online_lsp_server_acquire_result c_online_lsp_manager::acquire_server(
    e_online_lsp_service_type service_type, long *out_connection_token, long *ip_address, unsigned short *port, const char *system_description)
{
    e_online_lsp_server_acquire_result result = _online_lsp_server_acquire_result_failure;
    long slot_index = -1;
    for (long client_index = 0; client_index < 16; client_index++) {
        if (m_current_clients[client_index].client_state == _client_state_none) {
            slot_index = client_index;
            break;
        }
    }
    long random_port = online_lsp3_random_port();
    c_online_lsp_update_scope lock(k_crit_section_lsp_manager);
    online_lsp3_initialize_configuration();
    if (slot_index != -1) {
        if (!m_crash_mode && anyone_connecting(service_type)) {
            result = _online_lsp_server_acquire_result_pending;
        } else {
            bool currently_available = online_lsp_service_available();
            if (currently_available != m_last_online_state) {
                reset();
                m_last_online_state = currently_available;
            }
            if (online_lsp_service_available()) {
                long state = g_online_lsp_globals.desired_state;
                bool connected = false;
                for (long type = 0; type < 5; type++)
                    connected |= anyone_connected(type);
                if (!connected && state == _online_lsp_state_search_succeeded) {
                    bool fresh = false;
                    long elapsed = GetTickCount() - m_last_search_start_time;
                    if (elapsed < g_network_configuration.lsp_configuration.search_results_fresh_milliseconds)
                        fresh = true;
                    if (!fresh) {
                        reset();
                        state = _online_lsp_state_none;
                    }
                }
                switch (state) {
                case _online_lsp_state_none:
                    g_online_lsp_globals.desired_state = _online_lsp_state_searching;
                    memset(m_server_failure_counts, 0, sizeof(m_server_failure_counts));
                    m_last_search_start_time = GetTickCount();
                    result = _online_lsp_server_acquire_result_pending;
                    break;
                case _online_lsp_state_searching:
                    result = _online_lsp_server_acquire_result_pending;
                    break;
                case _online_lsp_state_search_failed:
                    online_lsp_deactivate();
                    clear_activated_servers();
                    m_lsp_server_count = 0;
                    if (m_raw_server_count > 0 && register_best_server(service_type, random_port, ip_address, port))
                        result = _online_lsp_server_acquire_result_success;
                    break;
                case _online_lsp_state_search_succeeded:
                    m_lsp_server_count = g_online_lsp_globals.search_task->get_found_server_count();
                    m_raw_server_count = 0;
                    if (register_best_server(service_type, random_port, ip_address, port)) {
                        result = _online_lsp_server_acquire_result_success;
                    } else {
                        online_lsp_deactivate();
                        clear_activated_servers();
                    }
                    break;
                default:
                    // match: 0x3b8ef0: unreachable hint omits dead branch check
                    __assume(0);
                }
            } else if (register_best_server(service_type, random_port, ip_address, port)) {
                result = _online_lsp_server_acquire_result_success;
            }
        }
    }
    if (result == _online_lsp_server_acquire_result_success) {
        m_current_clients[slot_index].client_state = _client_state_connecting;
        m_current_clients[slot_index].service_type = service_type;
        m_current_clients[slot_index].connection_token = m_next_client_token;
        m_next_client_token++;
        m_current_clients[slot_index].client_description.set(system_description);
        *out_connection_token = m_current_clients[slot_index].connection_token;
    }
    m_last_use_time = GetTickCount();
    return result;
}
