// networkinglibxbox/network_session_parameters_session.obj: from the records 0x3ed080 0x3ed118 0x3ed1e8 0x3ed2a0 0x3ed500 0x3ed5a0 0x3ed5e0 0x3ed6c8 0x3ed798 0x3ed808 0x3ed810 0x3ed860 0x3ed950 0x4151f0
// @flags /TP /O2
// @address 0x405d88 ?request_change@c_network_session_parameter_requested_remote_join_data@@QAA_NPBUs_network_session_remote_session_join_data@@@Z
// 0x3ed118: set of requested_remote_join_data and remote_join_data is one body, folded by the linker (ICF)
// @address 0x405e20 ?set@c_network_session_parameter_requested_remote_join_data@@QAA_NPBUs_network_session_remote_session_join_data@@@Z
// @address 0x406208 ?set_max_player_count@c_network_session_parameter_session_size@@QAA_NJ@Z
// @address 0x4062a8 ?session_size_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x4062e8 ?session_size_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
// @address 0x4063d0 ?set@c_network_session_parameter_session_mode@@QAA_NW4e_network_session_mode@@@Z
// @address 0x4064a0 ?handle_update_payload@c_network_session_parameter_session_mode@@EAA_NPBX@Z
// @address 0x406510 ?handle_change_request_payload@c_network_session_parameter_session_mode@@EAA_NPBX@Z
// @address 0x406518 ?session_mode_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x406568 ?session_mode_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
// @address 0x406658 ?host_frame_quality_decode_function@@YA_NPAVc_bitstream@@PAK@Z
// @address 0x42bcf8 network_session_parameter_matchmaking_messaging_set
// @address 0x405ef0 ?remote_join_data_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
#include <string.h>
#include "cseries/cseries_types.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "networking/session/network_session_parameters_session.h"

#include "networking/session/network_session_parameter_access.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session.h"
#include "memory/bitstream.h"
#include "networking/session/network_session_parameter_session_types.h"
#include "networking/network_time_types.h"
// Takes new settings (104 bytes) while the game is active: when they differ or
// none were set yet, keeps them, clears the pending bytes and notifies the
// block. Returns whether the game was active.

#include "networking/network_time_access.h"
#include "networking/logic/network_join.h"
#include "networking/transport/transport_platform_types.h"
// @address 0x8e64d8 network_time_globals

struct s_network_session_remote_join_decode
{
    long state;
    long from;
    long to;
    long target;
    unsigned char nonce[8];
    long platform;
    unsigned char id[8];
    unsigned char key[16];
    unsigned char address[36];
    long session_class;
    long result;
    bool public_slots;
};

// 0x4151f0


bool c_network_session_parameter_requested_remote_join_data::request_change(const s_network_session_remote_session_join_data *join_data)
{
    bool result = false;
    if (set_allowed())
        result = set(join_data);
    else if (change_request_allowed()) {
        memcpy(&m_requested_data, join_data, sizeof(m_requested_data));
        set_desires_change_request();
        result = true;
    }
    return result;
}

bool c_network_session_parameter_requested_remote_join_data::set(const s_network_session_remote_session_join_data *join_data)
{
    bool success = false;
    if (set_allowed()) {
        if (memcmp(join_data, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            memcpy(&m_data, join_data, sizeof(m_data));
            set_update_required();
        }
        success = true;
    }
    return success;
}

// @address 0x405e20 ?set@c_network_session_parameter_remote_join_data@@QAA_NPBUs_network_session_remote_session_join_data@@@Z
// PC build only: on Xbox the image holds one body for this name, the requested_remote_join_data twin above.
#if !defined(_XBOX) || defined(__clang__)
bool c_network_session_parameter_remote_join_data::set(const s_network_session_remote_session_join_data *new_settings)
{
    bool success = false;
    if (set_allowed()) {
        if (memcmp(new_settings, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            memcpy(&m_data, new_settings, sizeof(m_data));
            set_update_required();
        }
        success = true;
    }
    return success;
}
#endif

bool remote_join_data_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_remote_join_decode *join = (s_network_session_remote_join_decode *)update_message;
    bool success = true;

    join->state = bitstream->read_integer("join-state", 3);
    join->from = bitstream->read_integer("join-from", 1);
    join->to = bitstream->read_integer("join-to", 1);
    join->target = bitstream->read_integer("join-target", 1);
    join->platform = bitstream->read_integer("platform", 1);
    bitstream->read_raw_data("session-id", join->id, 64);
    bitstream->read_raw_data("session-key", join->key, 128);
    bitstream->read_raw_data("host-secure-address", join->address, 288);
    join->session_class = bitstream->read_integer("session-class", 2);
    bitstream->read_raw_data("join-nonce", join->nonce, 64);
    join->result = bitstream->read_integer("join-result", 5);
    join->public_slots = bitstream->read_bool("join-to-public-slots");

    success = success && join->state >= 0 && join->state < k_join_remote_state_count;
    success = success && join->from >= 0 && join->from < 2;
    success = success && join->to >= 0 && join->to < 2;
    success = success && join->result >= 0 && join->result < k_life_cycle_join_result_count;
    success = success && join->result >= 0 && join->result < k_life_cycle_join_result_count;
    success = success && join->platform >= 0 && join->platform < k_transport_platform_count;
    success = success && join->session_class >= 0 && join->session_class < k_network_session_class_count;
    success = success && !bitstream->error_occurred();
    return success;
}

void remote_join_data_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_remote_join_decode *join = (const s_network_session_remote_join_decode *)update_message;

    bitstream->write_integer("join-state", join->state, 3);
    bitstream->write_integer("join-from", join->from, 1);
    bitstream->write_integer("join-to", join->to, 1);
    bitstream->write_integer("join-target", join->target, 1);
    bitstream->write_integer("platform", join->platform, 1);
    bitstream->write_raw_data("session-id", join->id, 64);
    bitstream->write_raw_data("session-key", join->key, 128);
    bitstream->write_raw_data("host-secure-address", join->address, 288);
    bitstream->write_integer("session-class", join->session_class, 2);
    bitstream->write_raw_data("join-nonce", join->nonce, 64);
    bitstream->write_integer("join-result", join->result, 5);
    bitstream->write_bool("join-to-public-slots", join->public_slots);
}

bool c_network_session_parameter_session_size::set_max_player_count(long maximum_player_count)
{
    bool result = false;
    if (set_allowed())
    {
        if (maximum_player_count != m_data.maximum_player_count || !get_allowed())
        {
            m_data.maximum_player_count = maximum_player_count;
            set_update_required();
        }
        result = true;
    }
    return result;
}

void session_size_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_session_size *session_size = (const s_network_session_parameter_session_size *)update_message;
    bitstream->write_integer("maximum-peer-count", session_size->maximum_peer_count, 5);
    bitstream->write_integer("maximum-player-count", session_size->maximum_player_count, 5);
}

bool session_size_decode_function(c_bitstream *bitstream,void *update_message,long update_message_size) {
 bool success=true;
 s_network_session_parameter_session_size *session_size=(s_network_session_parameter_session_size *)update_message;
 session_size->maximum_peer_count=bitstream->read_integer("maximum-peer-count",5);
 session_size->maximum_player_count=bitstream->read_integer("maximum-player-count",5);
 success=success && session_size->maximum_peer_count>=0 && session_size->maximum_peer_count<=16;
 success=success && session_size->maximum_player_count>=0 && session_size->maximum_player_count<=16;
 success=success && !bitstream->error_occurred();
 return success;
}

bool c_network_session_parameter_session_mode::set(e_network_session_mode session_mode)
{
    int value = (int)session_mode;
    bool result = false;
    if (set_allowed()) {
        if (m_data.session_mode != value || (m_flags & FLAG(_network_session_parameter_valid_bit)) == 0) {
            m_data.session_mode = (e_network_session_mode)value;
            m_data.session_mode_sequence_number++;
            m_data.session_mode_timestamp = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
            set_update_required();
        }
        result = true;
    }
    return result;
}

bool c_network_session_parameter_session_mode::handle_update_payload(const void *payload)
{
    bool success = true;
    const s_network_session_parameter_session_mode *mode = (const s_network_session_parameter_session_mode *)payload;
    m_data = *mode;
    m_data.session_mode_timestamp = network_time_get();
    return success;
}

bool c_network_session_parameter_session_mode::handle_change_request_payload(const void *payload)
{
    const s_network_session_parameter_session_mode *requested = (const s_network_session_parameter_session_mode *)payload;
    return set((e_network_session_mode)requested->session_mode);
}

// 0x3ed810
void session_mode_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_session_mode *session_mode = (const s_network_session_parameter_session_mode *)update_message;
    bitstream->write_integer("session-mode-sequence", session_mode->session_mode_sequence_number, 32);
    bitstream->write_integer("session-mode", session_mode->session_mode, 5);
    bitstream->write_integer("session-mode-timestamp", session_mode->session_mode_timestamp, 32);
}

// 0x3ed860
bool session_mode_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    s_network_session_parameter_session_mode *session_mode = (s_network_session_parameter_session_mode *)update_message;
    session_mode->session_mode_sequence_number = bitstream->read_integer("session-mode-sequence", 32);
    session_mode->session_mode = (e_network_session_mode)bitstream->read_integer("session-mode", 5);
    session_mode->session_mode_timestamp = bitstream->read_integer("session-mode-timestamp", 32);
    success = success && !bitstream->error_occurred();
    success = success && session_mode->session_mode > _network_session_mode_none && session_mode->session_mode < k_network_session_mode_count;
    success = success && session_mode->session_mode_sequence_number >= 0;
    return success;
}

bool host_frame_quality_decode_function(c_bitstream *stream, unsigned long *out)
{
    bool success = true;
    *out = stream->read_integer("host-frame-quality", 2);
    success = success && !stream->error_occurred();
    return success;
}




bool network_session_parameter_matchmaking_messaging_set(
    c_generic_network_session_parameter<s_network_session_parameter_matchmaking_messaging> *parameter, long message_type)
{
    bool result = false;
    if (parameter->set_allowed()) {
        const c_network_session *session = parameter->m_session;
        long display_cookie = parameter->m_data.display_cookie + 1;
        unsigned long flags = parameter->m_flags;
        parameter->m_data.type = message_type;
        parameter->m_data.display_cookie = display_cookie % 16;
        long player_sequence_number = session->get_session_membership()->get_current_membership()->player_sequence_number;
        parameter->m_flags = flags | FLAG(_network_session_parameter_valid_bit);
        parameter->m_data.player_sequence_number = player_sequence_number;
        parameter->m_transmitted_peer_updates.set_all(false);
        parameter->notify_set_update_required();
        result = true;
    }
    return result;
}

// @address 0x3cbf38 ?set@?$c_generic_network_session_parameter@J@@QAA_NPBJ@Z
// PC build only: on Xbox the image holds one body for this name, the <e_campaign_difficulty_level> twin
// in network_session_interface.cpp.
#if !defined(_XBOX) || defined(__clang__)
template<>
bool c_generic_network_session_parameter<long>::set(const long *parameter)
{
    bool result = false;
    if (this->set_allowed()) {
        if (memcmp(&m_data, parameter, sizeof(m_data)) != 0 || !get_allowed()) {
            m_data = *parameter;
            set_update_required();
        }
        result = true;
    }
    return result;
}
#endif
