#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_ITEM_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_ITEM_H

#include <stddef.h>
#include "shell/shell.h"
#include "networking/logic/storage/network_storage_queue.h"
#include "cseries/cseries.h"

class c_network_storage_item_interface;

enum e_network_storage_queue_task_result
{
    _network_storage_queue_task_result_invalid = 0,
    _network_storage_queue_task_result_success,
    _network_storage_queue_task_result_unknown_error,
    _network_storage_queue_task_result_service_error,
    _network_storage_queue_task_result_permission_error,
    _network_storage_queue_task_result_location_error,
    _network_storage_queue_task_result_file_not_found,
    _network_storage_queue_task_result_communication_failed,
    _network_storage_queue_task_result_crc_failed,
    _network_storage_queue_task_result_buffer_size_mismatch,
    _network_storage_queue_task_result_header_invalid,
    _network_storage_queue_task_result_old_version,
    _network_storage_queue_task_result_new_version,
    _network_storage_queue_task_result_aborted
};

struct s_network_storage_file_header
{
    unsigned long network_storage_crc_value;
};

// Incremented when notify_task_completed cannot build default data, before retrying.
extern "C" long g_network_storage_default_data_failures;

// March initialize (8266fef8) stores a definition pointer, not a vfptr.
struct s_network_storage_item_definition {
    const char *online_location;
    const wchar_t *online_filename;
    void *current_version;
    void *local_directory;
    bool (*default_data_func)(c_network_storage_item_interface *);
    bool (*upload_completed_func)(c_network_storage_item_interface *);
    bool (*download_completed_func)(c_network_storage_item_interface *);
};
// bits of c_network_storage_item_interface::m_state_flags
enum e_network_storage_item_state_bits
{
    _network_storage_item_state_static = 0,
    _network_storage_item_state_ready_bit,
    _network_storage_item_state_no_file_bit,
    _network_storage_item_state_default_bit,
    _network_storage_item_state_modified_bit
};

// bits of c_network_storage_item_interface::m_online_action_flags
enum e_network_storage_item_online_action_flags
{
    _network_storage_transmission_no_auto_retry_bit = 0,
    _network_storage_transmission_no_defaults_on_download_error_bit
};

// values of c_network_storage_item_interface::m_type
enum e_network_storage_item_type
{
    _network_storage_item_invalid_type = 0,
    _network_storage_item_read_only_buffer,
    _network_storage_item_read_write_buffer,
    _network_storage_item_package_file,
    _network_storage_item_temp_buffer,
    k_total_network_storage_item_types
};

// values of c_network_storage_item_interface::m_last_action, c_network_storage_item_interface::m_current_action
enum e_network_storage_item_current_action
{
    _network_storage_item_idle = 0,
    _network_storage_item_downloading,
    _network_storage_item_uploading,
    k_network_storage_item_online_status_count
};

class c_network_storage_item_interface {
public:
    s_network_storage_item_definition *m_definition;
    unsigned short m_state_flags;
    unsigned short m_online_action_flags;
    short m_type;
    short m_current_action;
    short m_last_action;
    short m_last_result;
    e_controller_index m_controller_index;
    unsigned __int64 m_source_xuid;
    long m_queue_id;
    s_network_storage_file_header *m_buffer;
    long m_buffer_size;
    __forceinline bool valid() const { return (short)m_type != _network_storage_item_invalid_type; }
    __forceinline bool ready() const { return valid() && (m_state_flags & FLAG(_network_storage_item_state_ready_bit)) != 0; }
    __forceinline short get_current_action() const { return m_current_action; }
    bool use_default_data_proc();
    short get_type(void) const { return m_type; }
    long get_queue_id(void) const { return m_queue_id; }
    void abort_online_task(void)
    {
        if (get_type() != _network_storage_item_invalid_type && get_queue_id() != -1)
            network_storage_queue_dispose_member(get_queue_id(), _network_storage_queue_task_result_aborted);
    }
    void dispose_temp_buffer(long clear_value)
    {
        const long store_value = (long)clear_value;
        if (m_buffer != 0)
        {
            m_buffer = (s_network_storage_file_header *)(ptrdiff_t)store_value;
            m_buffer_size = store_value;
        }
    }
    bool begin_download(e_controller_index controller_index, unsigned __int64 source_xuid, long online_action_flags);
    bool begin_upload(e_controller_index controller_index, unsigned __int64 source_xuid, long online_action_flags);
    void notify_task_completed(enum e_network_storage_queue_task_result result);
};

#endif
