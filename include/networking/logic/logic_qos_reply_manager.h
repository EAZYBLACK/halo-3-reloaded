#ifndef NETWORKING_LOGIC_LOGIC_QOS_REPLY_MANAGER_H
#define NETWORKING_LOGIC_LOGIC_QOS_REPLY_MANAGER_H

#include "networking/logic/network_search_types.h"
#include "networking/online/online_guide_xenon.h"
#include "networking/transport/transport_qos_types.h"

struct s_session_qos_status : s_network_squad_status_data
{
};

// match: 0x71fe50: novtable drops the dead abstract-base vfptr store across the status ctor
class __declspec(novtable) c_session_qos_reply_manager
{
public:
    void update();
protected:
    virtual bool get_session_id(s_transport_secure_identifier *session_id) = 0;
    virtual bool desires_qos_reply_block_set() = 0;
    virtual bool get_qos_status(s_network_squad_status_data *status) = 0;
    virtual long get_qos_reply_bandwidth_limit() = 0;
    virtual void notify_qos_reply_block_set() {}

public:
    bool m_initialized;
    unsigned long m_qos_listener_update_timestamp;
    s_session_qos_status saved_qos_status;
};

class c_squad_session_qos_reply_manager : public c_session_qos_reply_manager
{
protected:
    virtual bool get_session_id(s_transport_secure_identifier *session_id_out);
    virtual bool desires_qos_reply_block_set();
    virtual bool get_qos_status(s_network_squad_status_data *qos_status_out);
    virtual long get_qos_reply_bandwidth_limit();
};

class c_group_session_qos_reply_manager : public c_session_qos_reply_manager
{
protected:
    virtual bool get_session_id(s_transport_secure_identifier *session_id_out);
    virtual bool desires_qos_reply_block_set();
    virtual bool get_qos_status(s_network_squad_status_data *qos_status_out);
    virtual long get_qos_reply_bandwidth_limit();
    virtual void notify_qos_reply_block_set();
};


struct s_live_service_qos_flags
{
    unsigned char bits;
    bool test(long bit) const
    {
        return (bits & (1 << bit)) != 0;
    }
    void set(long bit, bool enabled)
    {
        if (enabled)
            bits = (unsigned char)(bits | (1 << bit));
        else
            bits = (unsigned char)(bits & ~(1 << bit));
    }
};
// bits of c_live_service_qos_manager::flags
enum e_live_service_qos_manager_flags
{
    _live_service_qos_manager_qos_in_progress_bit = 0,
    _live_service_qos_manager_qos_completed_bit,
    _live_service_qos_manager_qos_failed_bit
};

class c_live_service_qos_manager
{
public:
    void update();
    s_transport_qos_result live_service_qos;
    s_live_service_qos_flags flags;
    long m_live_service_qos_index;
    unsigned long m_last_attempt_time;
};

struct s_logic_qos_reply_manager_globals
{
    bool initialized;
    c_live_service_qos_manager live_service_qos;
    c_squad_session_qos_reply_manager squad_qos_reply_manager;
    c_group_session_qos_reply_manager group_qos_reply_manager;
};

extern s_logic_qos_reply_manager_globals g_logic_qos_reply_manager_globals;

#endif
