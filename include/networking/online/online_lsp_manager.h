#ifndef NETWORKING_ONLINE_ONLINE_LSP_MANAGER_H
#define NETWORKING_ONLINE_ONLINE_LSP_MANAGER_H

#include "memory/static_arrays.h"
#include "multithreading/synchronization.h"
#include "multithreading/critical_section_scope.h"
#include "networking/online_lsp_server_acquire_result_types.h"
#include "networking/online/online_lsp.h"

#include "networking/online/online_lsp_service_type.h"
#include "cache/critical_sections_types.h"

// March networking\online\online_lsp.cpp (asserts at lines 145..609). The public and private
// out-of-line methods are declared below; the layout is the one the manager implementation
// defines. March's other inline helpers (anyone_connecting, anyone_connected, has_had_recent_activity,
// search_results_still_fresh, find_empty_slot_index, get_recommended_retry_count, go_into_crash_mode)
// join the class with their owner unit.
class c_online_lsp_manager
{
public:
    // values of c_online_lsp_manager::s_lsp_connection::client_state
    enum e_client_state
    {
        _client_state_none = 0,
        _client_state_connecting,
        _client_state_connected
    };

    c_online_lsp_manager();
    static c_online_lsp_manager *get();
    void update();
    __forceinline void go_into_crash_mode()
    {
        internal_critical_section_enter(k_crit_section_lsp_manager);
        reset();
        m_crash_mode = true;
        internal_critical_section_leave(k_crit_section_lsp_manager);
    }
    e_online_lsp_server_acquire_result acquire_server(e_online_lsp_service_type service_type,
        long *out_connection_token, long *ip_address, unsigned short *port, const char *system_description);
    void server_connected(long connection_token);
    void disconnect_from_server(long connection_token, bool client_completed_successfully);
private:
    struct s_activated_server
    {
        long currently_activated_server_index;
        unsigned long currently_activated_server_ip;
        unsigned short currently_activated_server_port;
    };
    struct s_lsp_connection
    {
        long client_state;
        long service_type;
        long connection_token;
        c_static_string<48> client_description;
    };
    __forceinline void clear_client(long client_index)
    {
        m_current_clients[client_index].client_state = _client_state_none;
        m_current_clients[client_index].service_type = -1;
        m_current_clients[client_index].connection_token = -1;
        m_current_clients[client_index].client_description.clear();
    }
    __forceinline long find_slot_index_from_token(long connection_token) const
    {
        long slot_index = -1;
        for (long client_index = 0; client_index < 16; client_index++)
        {
            if (m_current_clients[client_index].client_state != _client_state_none && m_current_clients[client_index].connection_token == connection_token)
            {
                slot_index = client_index;
                break;
            }
        }
        return slot_index;
    }
    bool anyone_connecting(long service_type);
    bool anyone_connected(long service_type);
    bool has_had_recent_activity();
    void clear_activated_servers();
    void reset();
    bool register_best_server(e_online_lsp_service_type service_type, long service_id, long *ip_address, unsigned short *port);
    long get_best_server_index(e_online_lsp_service_type service_type, long *best_server_failure_count);
    static bool service_type_in_list(const c_static_string<4> *service_requested, const c_static_string<200> *server_description);

    bool m_last_online_state;
    bool m_crash_mode;
    s_activated_server m_activated_servers[5];
    long m_last_search_start_time;
    unsigned long m_last_use_time;
    long m_lsp_server_count;
    long m_raw_server_count;
    long m_server_failure_counts[20];
    s_lsp_connection m_current_clients[16];
    long m_next_client_token;
};

extern c_online_lsp_manager g_online_lsp_manager;

// March: static c_online_lsp_manager::get() returns the single manager.
__forceinline c_online_lsp_manager *c_online_lsp_manager::get()
{
    return &g_online_lsp_manager;
}

#endif // NETWORKING_ONLINE_ONLINE_LSP_MANAGER_H
