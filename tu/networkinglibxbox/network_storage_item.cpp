// networkinglibxbox/network_storage_item.obj: from the records 0x4461b0 0x446288 0x446308
// @flags /TP /O2 /J /Oc
#include "networking/logic/storage/network_storage_queue.h"
#include "networking/logic/storage/network_storage_item.h"
#include "cseries/cseries.h"
// @address 0x45cee0 ?notify_task_completed@c_network_storage_item_interface@@QAAXW4e_network_storage_queue_task_result@@@Z

// @address 0x11bcc2c g_network_storage_default_data_failures
extern "C" {
long g_network_storage_default_data_failures;
}
static __forceinline void set_flag(c_network_storage_item_interface *item, unsigned short mask, bool value) {
    if (value) item->m_state_flags |= mask; else item->m_state_flags &= ~mask;
}
__forceinline bool c_network_storage_item_interface::use_default_data_proc() {
    bool result = false;
    if (m_definition != 0 && m_definition->default_data_func != 0) {
        result = m_definition->default_data_func(this);
        set_flag(this, FLAG(_network_storage_item_state_ready_bit), result);
        set_flag(this, FLAG(_network_storage_item_state_default_bit), result);
    }
    return result;
}

// @address 0x45cd88 ?begin_download@c_network_storage_item_interface@@QAA_NW4e_controller_index@@_KJ@Z
bool c_network_storage_item_interface::begin_download(
    e_controller_index controller_index, unsigned __int64 source_xuid, long online_action_flags)
{
    bool result = false;
    if ((short)get_current_action() == _network_storage_item_idle) {
        m_controller_index = controller_index;
        m_source_xuid = source_xuid;
        m_online_action_flags = (unsigned short)online_action_flags;
        if (ready() != 0 && (m_state_flags & FLAG(_network_storage_item_state_default_bit)) == 0) {
            result = true;
        } else {
            m_queue_id = network_storage_queue_download_item(this, m_buffer, m_buffer_size);
            if (m_queue_id != -1) {
                m_current_action = _network_storage_item_downloading;
                if (m_type != _network_storage_item_temp_buffer) {
                    m_state_flags = (unsigned short)(m_state_flags & ~FLAG(_network_storage_item_state_ready_bit));
                }
                result = true;
            }
        }
    }
    return result;
}

// @address 0x45ce60 ?begin_upload@c_network_storage_item_interface@@QAA_NW4e_controller_index@@_KJ@Z
bool c_network_storage_item_interface::begin_upload(e_controller_index controller_index, unsigned __int64 source_xuid, long online_action_flags)
{
    bool result = false;
    if (m_current_action == _network_storage_item_idle) {
        m_controller_index = controller_index;
        m_source_xuid = source_xuid;
        m_online_action_flags = (unsigned short)online_action_flags;
        m_queue_id = network_storage_queue_upload_item(this, m_buffer, m_buffer_size);
        if (m_queue_id != -1) {
            m_current_action = _network_storage_item_uploading;
            result = true;
        }
    }
    return result;
}

void c_network_storage_item_interface::notify_task_completed(enum e_network_storage_queue_task_result _sym_p1) {
    bool succeeded = false;
    this->m_last_action = this->m_current_action;
    this->m_last_result = (short)((int)_sym_p1);
    this->m_current_action = _network_storage_item_idle;
    this->m_queue_id = -1;
    int old_flags = this->m_state_flags;
    if (((int)_sym_p1) == _network_storage_queue_task_result_success) {
        succeeded = true;
        if (this->m_last_action == _network_storage_item_uploading) {
            this->m_state_flags &= ~FLAG(_network_storage_item_state_modified_bit);
            this->m_state_flags &= ~FLAG(_network_storage_item_state_no_file_bit);
        } else if (this->m_last_action == _network_storage_item_downloading) {
            this->m_state_flags &= ~FLAG(_network_storage_item_state_default_bit);
            this->m_state_flags &= ~FLAG(_network_storage_item_state_no_file_bit);
            this->m_state_flags &= ~FLAG(_network_storage_item_state_modified_bit);
            this->m_state_flags |= FLAG(_network_storage_item_state_ready_bit);
        }
    } else {
        if (this->m_last_action == _network_storage_item_downloading && ((int)_sym_p1) == _network_storage_queue_task_result_file_not_found) {
            this->m_state_flags |= FLAG(_network_storage_item_state_no_file_bit);
        }
        if (((int)_sym_p1) == _network_storage_queue_task_result_communication_failed && (this->m_online_action_flags & FLAG(_network_storage_transmission_no_auto_retry_bit)) == 0) {
            if (this->m_last_action == _network_storage_item_downloading) {
                begin_download(this->m_controller_index,
                    this->m_source_xuid, this->m_online_action_flags);
            } else if (this->m_last_action == _network_storage_item_uploading) {
                begin_upload(this->m_controller_index,
                    this->m_source_xuid, this->m_online_action_flags);
            }
        }
    }
    if (this->m_definition != 0) {
        int merged = old_flags | (this->m_state_flags & FLAG(_network_storage_item_state_no_file_bit));
        if (this->m_last_action == _network_storage_item_uploading) {
            if (this->m_definition->upload_completed_func != 0 &&
                this->m_definition->upload_completed_func(this) == 0)
            {
                this->m_state_flags = (unsigned short)merged;
                succeeded = false;
            }
        } else if (this->m_last_action == _network_storage_item_downloading) {
            if (this->m_definition->download_completed_func != 0 &&
                this->m_definition->download_completed_func(this) == 0)
            {
                this->m_state_flags = (unsigned short)merged;
                succeeded = false;
            }
        }
    }
    if (succeeded == false && (this->m_online_action_flags & FLAG(_network_storage_transmission_no_defaults_on_download_error_bit)) == 0) {
        bool used = use_default_data_proc();
        if (used == false) {
            if (this->m_last_action == _network_storage_item_downloading) {
                g_network_storage_default_data_failures = g_network_storage_default_data_failures + 1;
                begin_download(this->m_controller_index,
                    this->m_source_xuid, this->m_online_action_flags);
            } else if (this->m_last_action == _network_storage_item_uploading) {
                g_network_storage_default_data_failures = g_network_storage_default_data_failures + 1;
                begin_upload(this->m_controller_index,
                    this->m_source_xuid, this->m_online_action_flags);
            } else {
                g_network_storage_default_data_failures = g_network_storage_default_data_failures + 1;
            }
        }
    }
}
