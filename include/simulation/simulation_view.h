#ifndef SIMULATION_SIMULATION_VIEW_H
#define SIMULATION_SIMULATION_VIEW_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "memory/data_types.h"
#include "game/player_identifier_types.h"
#include "networking/delivery/network_channel.h"
#include "networking/messages/network_message_synchronous_gamestate.h"
#include "simulation/simulation_view_establishment_mode_types.h"
#include "simulation/simulation_view_reason_types.h"
#include "simulation/simulation_world.h"

class c_screenshots_file_share_previewer_screen_widget;
class c_network_observer;
class c_replication_control_view;
class c_simulation_view;
struct c_simulation_distributed_view;
struct s_transport_secure_address;
struct s_player_identifier;
struct player_action;
enum e_network_message_type;

extern "C" void simulation_view_send_establishment_message(c_simulation_view *view);
extern "C" void simulation_view_failed_to_join(c_simulation_view *view);
extern "C" void simulation_view_synchronous_catchup_send_data(c_simulation_view *view);
extern "C" unsigned char simulation_view_distributed_join_in_progress(c_simulation_view *self);
extern "C" void screenshots_file_share_previewer_screen_widget_update_download(c_screenshots_file_share_previewer_screen_widget *screen);
extern "C" bool simulation_view_establishment_verify_cache_file_signature(c_simulation_view *view, unsigned long foreign_signature_size, const void *foreign_signature_bytes);
extern "C" void set_joining_view_establishment(c_simulation_view *, e_simulation_view_establishment_mode, long);

// c_simulation_view::m_view_type
enum e_simulation_view_type
{
    _simulation_view_type_none = 0,
    _simulation_view_type_synchronous_to_remote_authority,
    _simulation_view_type_synchronous_to_remote_client,
    _simulation_view_type_distributed_to_remote_authority,
    _simulation_view_type_distributed_to_remote_client
};

// values of c_simulation_view::m_synchronous_catchup_stage
enum e_simulation_view_synchronous_catchup_stage
{
    _synchronous_catchup_not_in_progress = 0,
    _synchronous_catchup_intiate,
    _synchronous_catchup_preparing_for_gamestate,
    _synchronous_catchup_in_progress,
    _synchronous_catchup_finish,
    _synchronous_catchup_client_decompressing_gamestate,
    k_synchronous_catchup_stage_count
};

class c_simulation_view
{
public:
    s_datum_header m_header;
    long m_view_type;
    long m_view_datum_index;
    c_simulation_distributed_view *m_distributed_view;
    c_simulation_world *m_world;
    long m_world_view_index;
    s_machine_identifier m_remote_machine_identifier;
    long m_remote_machine_index;
    c_network_observer *m_observer;
    long m_observer_channel_index;
    long m_view_death_reason;
    e_simulation_view_establishment_mode m_view_establishment_mode;
    long m_view_establishment_identifier;
    long m_remote_establishment_mode;
    long m_remote_establishment_identifier;
    c_network_channel *m_channel;
    unsigned long m_channel_connection_identifier;
    c_network_channel_simulation_interface m_channel_interface;
    bool m_simulation_active;
    unsigned long m_simulation_player_acknowledged_mask;
    long m_synchronous_received_action_number;
    long m_synchronous_acknowledged_update_number;
    long m_synchronous_catchup_attempt_count;
    long m_synchronous_catchup_start_update;
    long m_synchronous_catchup_time_of_last_activity;
    long m_synchronous_catchup_finish_time;
    long m_synchronous_catchup_buffer_offset;
    long m_synchronous_catchup_stage;
    s_network_message_synchronous_gamestate m_checksum_message;
    long m_synchronous_next_action_number;
    void attach_observer_channel(c_network_observer *observer, long observer_channel_index, const s_transport_secure_address *remote_address);
    void detach_observer_channel();
    void send_message(e_network_message_type message_type, long message_size, const void *message_payload, bool check_for_backlog) const;
    void update();
    void set_view_establishment(e_simulation_view_establishment_mode mode, long identifier);
    bool handle_remote_establishment(e_simulation_view_establishment_mode mode, long identifier, long signature_size_bytes, const void *signature_data);
    bool handle_player_acknowledge(unsigned long player_valid_mask, unsigned long player_in_game_mask, const s_player_identifier *player_identifiers);
    bool handle_synchronous_actions(long action_number, long client_update_number, unsigned long valid_user_mask, const player_action *user_actions, unsigned long action_test_flags);
    void dispatch_synchronous_actions(unsigned long valid_user_mask, const player_action *user_actions, unsigned long action_test_flags);
    bool synchronous_catchup_initiate(void);
    void synchronous_catchup_complete();
    bool handle_synchronous_gamestate(const s_network_message_synchronous_gamestate *message, const void *gamestate_data);

    bool exists() const { return m_view_type != _simulation_view_type_none; }
    bool active() const { return m_simulation_active; }
    bool established() const { bool result = false; if (m_channel) result = m_channel_interface.established(); return result; }
    bool is_distributed() const { return m_view_type == _simulation_view_type_distributed_to_remote_authority || m_view_type == _simulation_view_type_distributed_to_remote_client; }
    bool is_client_view() const { return ((1 << m_view_type) & (FLAG(_simulation_view_type_synchronous_to_remote_client) | FLAG(_simulation_view_type_distributed_to_remote_client))) != 0; }
    bool is_dead(long *death_reason = 0) const { if (death_reason) *death_reason = m_view_death_reason; return m_view_death_reason != _simulation_view_reason_none; }
    c_simulation_world *get_world() const { return m_world; }
    long get_world_view_index() const { return m_world_view_index; }
    long get_machine_index() const { return m_remote_machine_index; }
    void get_machine_identifier(s_machine_identifier *identifier) const { *identifier = m_remote_machine_identifier; }
    c_network_channel *get_channel() const { return m_channel; }
    long get_observer_channel() const { return m_observer_channel_index; }
    unsigned long get_connection_identifier() const { return m_channel_connection_identifier; }
    e_simulation_view_establishment_mode get_view_establishment_mode() const { return m_view_establishment_mode; }
    long get_view_establishment_identifier() const { return m_view_establishment_identifier; }
    bool synchronous_catchup_in_progress() const { return m_synchronous_catchup_buffer_offset != -1; }
    unsigned long get_acknowledged_player_mask() const { return m_simulation_player_acknowledged_mask; }
    void force_unacknowledge_player(long player_index) { m_simulation_player_acknowledged_mask &= ~(1 << player_index); }
    bool client_in_game() const
    {
        bool result;
        if (m_view_type == _simulation_view_type_synchronous_to_remote_client)
            result = m_view_establishment_mode >= _simulation_view_establishment_mode_active;
        else
            result = m_view_establishment_mode >= _simulation_view_establishment_mode_ready;
        return result;
    }
    void notify_closed() { kill_view(_simulation_view_reason_channel_disconnect); detach_observer_channel(); }
    c_replication_control_view *get_control_view();
    bool observer_channel_backlogged(e_network_message_type message_type) const;
    void observer_channel_set_waiting_on_backlog(e_network_message_type message_type);
#if !defined(_XBOX) || defined(__clang__)
    // Back to where a view starts, with the other machine still connected: both ends establish it again and the
    // authority sends everything again. For a checkpoint load in a predicted campaign game (simulation_campaign_state.h).
    void reopen();
#endif
private:
    void kill_view(e_simulation_view_reason death_reason);
    friend class c_simulation_watcher;
    friend class c_simulation_world;
    friend void set_joining_view_establishment(c_simulation_view *, e_simulation_view_establishment_mode, long);
    friend void simulation_world_update_establishing_view(c_simulation_world *, c_simulation_view *);
    friend void simulation_world_update_authority_handoff(c_simulation_world *);
    friend void simulation_view_failed_to_join(c_simulation_view *view);
    friend void simulation_view_synchronous_catchup_send_data(c_simulation_view *view);
public:
    bool client_join_is_finished(void) const;
private:
    void update_view_activation_state(void);
};

typedef char simulation_view_size[(sizeof(void *) != 4 || sizeof(c_simulation_view) == 0xb8) ? 1 : -1];
typedef char simulation_view_datum_offset[(sizeof(void *) != 4 || offsetof(c_simulation_view, m_view_datum_index) == 8) ? 1 : -1];
typedef char simulation_view_interface_offset[(sizeof(void *) != 4 || offsetof(c_simulation_view, m_channel_interface) == 0x48) ? 1 : -1];
typedef char simulation_view_machine_offset[(sizeof(void *) != 4 || offsetof(c_simulation_view, m_remote_machine_identifier) == 0x18) ? 1 : -1];
typedef char simulation_view_active_offset[(sizeof(void *) != 4 || offsetof(c_simulation_view, m_simulation_active) == 0x7c) ? 1 : -1];
typedef char simulation_view_catchup_offset[(sizeof(void *) != 4 || offsetof(c_simulation_view, m_synchronous_catchup_buffer_offset) == 0x9c) ? 1 : -1];

#include "networking/session/network_session_parameter_observer.h"

__forceinline bool c_simulation_view::observer_channel_backlogged(e_network_message_type message_type) const
{
    if (m_observer_channel_index != NONE)
        return m_observer->observer_channel_backlogged(_network_observer_owner_simulation, m_observer_channel_index, message_type);
    return true;
}
__forceinline void c_simulation_view::observer_channel_set_waiting_on_backlog(e_network_message_type message_type)
{
    if (m_observer_channel_index != NONE)
        m_observer->observer_channel_set_waiting_on_backlog(_network_observer_owner_simulation, m_observer_channel_index, message_type);
}

#endif // SIMULATION_SIMULATION_VIEW_H
