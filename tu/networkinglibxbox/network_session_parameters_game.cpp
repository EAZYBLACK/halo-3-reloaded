// networkinglibxbox/network_session_parameters_game.obj: from the records 0x4111a8 0x411360 0x411370 0x4114d0 0x411528 0x411610 0x4116c0 0x4117b8 0x4117d0 0x411938 0x4119a0 0x411ab0 0x411ba0 0x411c98 0x411d68 0x411e68 0x412240 0x4122c0 0x4122d0 0x412370 0x412380 0x412408 0x412418 0x4124c8 0x4124d8 0x412598 0x4125a8 0x4125b8 0x412638 0x412640 0x412698 0x4127a8 0x412858 0x412868 0x412920 0x412958 0x412a08 0x412a50 0x412b10 0x412bf0 0x412c98 0x412dc8 0x413400 0x413550 0x413678 0x413680 0x4135a0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/player_types.h"
#include "game/game_options_encoding.h"
#include "networking/session/network_game_countdown_delayed_reason_types.h"
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x231e28 ?read_bits_internal@c_bitstream@@AAAXPAEJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x427cb0 ?set@c_network_session_parameter_matchmaking_hopper_statistics@@QAA_NPBUs_matchmaking_single_hopper_statistics@@@Z
// @address 0x428440 ?countdown_timer_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x428d48 ?game_instance_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x428870 ?initial_participants_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x3dec58 player_configuration_client_encode
// @address 0x3df2a0 ?player_configuration_host_encode@@YAXPAVc_bitstream@@PBUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
// @address 0x429f08 network_session_parameter_saved_film_game_options_request_change
// @address 0x42a058 game_options_encode_function
#include "cseries/cseries.h"
#include "game/game.h"
#include "networking/session/network_session_parameters_game.h"
#include "memory/bitstream.h"
#include "networking/player_configuration_encoding_types.h"
#include "networking/network_game_definitions.h"
#include "networking/session/network_session_parameters.h"
#include "game/game_options.h"


// @address 0x427e68 matchmaking_tip_encode_function
extern "C" void matchmaking_tip_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const long *value = (const long *)update_message;
    bitstream->write_integer("tip_text", *value, 6);
}

// @address 0x427e78 matchmaking_tip_decode_function
extern "C" bool matchmaking_tip_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *value = (long *)update_message;
    bool success = true;
    *value = bitstream->read_integer("tip_text", 6);
    success = success && !bitstream->error_occurred();
    return success;
}

bool c_network_session_parameter_matchmaking_hopper_statistics::set(const s_matchmaking_single_hopper_statistics *hopper_statistics)
{
    bool result = false;
    if (set_allowed()) {
        // match: 0x427cb0: __restrict lets the m_flags load (lwz 0x28) schedule before the 8-byte m_data copy instead of reloading after it
        s_matchmaking_single_hopper_statistics *__restrict current = &m_data;
        if (memcmp(hopper_statistics, current, sizeof(m_data)) != 0 || (m_flags & FLAG(_network_session_parameter_valid_bit)) == 0) {
            memcpy(current, hopper_statistics, sizeof(m_data));
            set_update_required();
        }
        result = true;
    }
    return result;
}

void game_start_status_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_game_start_status *status = (const s_network_session_parameter_game_start_status *)update_message;
    bitstream->write_integer("game_start_status", status->game_start_status, 3);
    bitstream->write_integer("game_start_error", status->game_start_error, 6);
    bitstream->write_integer("player_error_mask", status->player_error_mask, 16);
    bitstream->write_integer("map_load_progress", status->map_load_progress, 7);
}

bool game_start_status_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    s_network_session_parameter_game_start_status *status = (s_network_session_parameter_game_start_status *)update_message;
    status->game_start_status = bitstream->read_integer("game_start_status", 3);
    status->game_start_error = bitstream->read_integer("game_start_error", 6);
    status->player_error_mask = (unsigned short)bitstream->read_integer("player_error_mask", 16);
    status->map_load_progress = (unsigned short)bitstream->read_integer("map_load_progress", 7);
    success = success && status->map_load_progress >= 0 && status->map_load_progress <= 100;
    success = success && !bitstream->error_occurred();
    return success;
}


bool c_network_session_parameter_countdown_timer::set(
    bool countdown_timer_running, long countdown_timer, e_network_game_countdown_delayed_reason delayed_reason, const s_player_identifier *responsible_player)
{
    bool result = false;
    if (set_allowed()) {
        set_internal(countdown_timer_running, countdown_timer, m_data.countdown_delayed_timer, delayed_reason, responsible_player);
        if (!(m_flags & FLAG(_network_session_parameter_valid_bit)))
            set_update_required();
        result = true;
    }
    return result;
}

bool c_network_session_parameter_countdown_timer::request_change(
    bool countdown_timer_running, long countdown_timer, e_network_game_countdown_delayed_reason delayed_reason, const s_player_identifier *responsible_player)
{
    bool result = false;
    if (set_allowed())
        result = set(countdown_timer_running, countdown_timer, delayed_reason, responsible_player);
    else if (change_request_allowed()) {
        s_network_session_parameter_countdown_timer change;
        memset(&change, 0, sizeof(change));
        change.countdown_timer_running = countdown_timer_running;
        change.countdown_timer = countdown_timer;
        change.countdown_delayed_reason = delayed_reason;
        change.countdown_delayed_timer = -1;
        if (responsible_player)
            change.countdown_delayed_culprit = *responsible_player;
        m_requested_data = change;
        set_desires_change_request();
        result = true;
    }
    return result;
}

bool c_network_session_parameter_countdown_timer::handle_change_request_payload(const void *payload)
{
    const s_network_session_parameter_countdown_timer *change = (const s_network_session_parameter_countdown_timer *)payload;
    return set_internal(change->countdown_timer_running, change->countdown_timer, change->countdown_delayed_timer, change->countdown_delayed_reason, &change->countdown_delayed_culprit);
}

bool c_network_session_parameter_countdown_timer::set_internal(bool countdown_timer_running, long countdown_timer, long countdown_delayed_timer,
    e_network_game_countdown_delayed_reason delayed_reason, const s_player_identifier *responsible_player)
{
    bool delay = false;
    bool update = false;
    if (m_data.countdown_delayed_reason != _network_game_countdown_delayed_reason_none && m_data.countdown_delayed_timer > countdown_timer) {
        m_data.countdown_delayed_reason = _network_game_countdown_delayed_reason_none;
        m_data.countdown_delayed_timer = -1;
        memset(&m_data.countdown_delayed_culprit, 0, sizeof(m_data.countdown_delayed_culprit));
        update = true;
    }
    if (delayed_reason != _network_game_countdown_delayed_reason_none && countdown_timer_running && m_data.countdown_timer_running)
        delay = true;
    if (m_data.countdown_timer_running != countdown_timer_running || m_data.countdown_timer != countdown_timer || m_data.countdown_delayed_reason != delayed_reason) {
        m_data.countdown_timer_running = countdown_timer_running;
        m_data.countdown_timer = countdown_timer;
        if (delay) {
            m_data.countdown_delayed_reason = delayed_reason;
            m_data.countdown_delayed_timer = countdown_timer;
            if (delayed_reason == _network_game_countdown_delayed_reason_player)
                m_data.countdown_delayed_culprit = *responsible_player;
            else
                memset(&m_data.countdown_delayed_culprit, 0, sizeof(m_data.countdown_delayed_culprit));
        } else {
            m_data.countdown_delayed_reason = _network_game_countdown_delayed_reason_none;
            m_data.countdown_delayed_timer = -1;
            memset(&m_data.countdown_delayed_culprit, 0, sizeof(m_data.countdown_delayed_culprit));
        }
        update = true;
    }
    if (update)
        set_update_required();
    return true;
}

void countdown_timer_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_countdown_timer *countdown = (const s_network_session_parameter_countdown_timer *)update_message;
    bitstream->write_bool("countdown-running", countdown->countdown_timer_running);
    bitstream->write_integer("countdown-timer", countdown->countdown_timer, 6);
    bitstream->write_integer("delayed-reason", countdown->countdown_delayed_reason, 2);
    bitstream->write_integer("countdown-delayed-timer", countdown->countdown_delayed_timer + 1, 6);
    bitstream->write_raw_data("responsible-identifier", countdown->countdown_delayed_culprit.identifier, 64);
}

bool countdown_timer_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_countdown_timer *countdown = (s_network_session_parameter_countdown_timer *)update_message;
    bool success = true;
    countdown->countdown_timer_running = bitstream->read_bool("countdown-running");
    countdown->countdown_timer = bitstream->read_integer("countdown-timer", 6);
    countdown->countdown_delayed_reason = (e_network_game_countdown_delayed_reason)bitstream->read_integer("delayed-reason", 2);
    countdown->countdown_delayed_timer = bitstream->read_integer("countdown-delayed-timer", 6) - 1;
    bitstream->read_raw_data("responsible-identifier", countdown->countdown_delayed_culprit.identifier, 64);
    success = success && !bitstream->error_occurred();
    success = success && countdown->countdown_timer >= 0;
    success = success && countdown->countdown_delayed_reason >= 0 && countdown->countdown_delayed_reason < k_network_game_countdown_delayed_reason_count;
    return success;
}



void map_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_map *map = (const s_network_session_parameter_map *)update_message;
    bitstream->write_integer("campaign-id", map->campaign_id, 32);
    bitstream->write_integer("map-id", map->map_id, 32);
    bitstream->write_string("scenario-path", map->scenario_path, 128);
    game_campaign_armaments_encode(bitstream, map->campaign_armaments);
}

bool map_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_map *map = (s_network_session_parameter_map *)update_message;
    map->campaign_id = (e_campaign_id)bitstream->read_integer("campaign-id", 32);
    map->map_id = (e_map_id)bitstream->read_integer("map-id", 32);
    char *buffer = map->scenario_path;
    bitstream->read_string("scenario-path", buffer, 128);
    bool success = true;
    success = success && game_campaign_armaments_decode(bitstream, map->campaign_armaments);
    success = success && !bitstream->error_occurred();
    return success;
}


bool c_network_session_parameter_initial_participants::set(const game_machine_options *machine_options, const game_player_options *player_options) {
    bool result = false;
    if (set_allowed()) {
        if (machine_options) {
            m_data.initial_participants_exist = true;
            memcpy(&m_data.initial_machines, machine_options, sizeof(m_data.initial_machines));
            memcpy(m_data.initial_players, player_options, sizeof(m_data.initial_players));
        } else {
            m_data.initial_participants_exist = false;
            memset(&m_data.initial_machines, 0, sizeof(m_data.initial_machines));
            memset(m_data.initial_players, 0, sizeof(m_data.initial_players));
        }
        set_update_required();
        result = true;
    }
    return result;
}

struct s_network_game_definitions_client_configuration;

void initial_participants_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_initial_participants *message = (const s_network_session_parameter_initial_participants *)update_message;
    bitstream->write_bool("initial-participants-exist", message->initial_participants_exist);
    if (message->initial_participants_exist) {
        bitstream->write_integer("machine-valid-mask", message->initial_machines.machine_valid_mask, 16);
        for (long machine_index = 0; machine_index < 16; ++machine_index) {
            if (message->initial_machines.machine_valid_mask & (1 << machine_index))
                bitstream->write_raw_data("machine-identifier", message->initial_machines.machine_identifiers[machine_index].identifier, 48);
        }
        for (long player_index = 0; player_index < 16; ++player_index) {
            const game_player_options *player = &message->initial_players[player_index];
            bitstream->write_bool("player-valid", player->valid);
            if (player->valid) {
                bitstream->write_bool("player-left-game", player->player_left_game);
                if (!player->player_left_game) {
                    bitstream->write_raw_data("player-machine-identifier", player->machine_identifier.identifier, 48);
                    bitstream->write_integer("player-user-index", player->user_index, 2);
                    bitstream->write_integer("player-controller-index", player->controller_index, 2);
                }
                bitstream->write_raw_data("player-identifier", player->player_identifier.identifier, 64);
                player_configuration_client_encode(bitstream,
                    (const s_network_game_definitions_client_configuration *)&player->configuration_data.client,
                    _player_configuration_encoding_type_full);
                player_configuration_host_encode(
                    bitstream, (const s_player_configuration_from_host *)&player->configuration_data.host, _player_configuration_encoding_type_full);
            }
        }
    }
}

bool random_seed_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    unsigned long *seed = (unsigned long *)update_message;
    *seed = bitstream->read_integer("random-seed", 32);
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x428dd0 language_encode_function
extern "C" void language_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const long *value = (const long *)update_message;
    bitstream->write_integer("language", *value, 4);
}

// @address 0x428de0 language_decode_function
extern "C" bool language_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *index = (long *)update_message;
    bool success = true;
    *index = bitstream->read_integer("language", 4);
    success = success && !bitstream->error_occurred();
    success = success && *index >= 0 && *index < 12;
    return success;
}

// @address 0x428e80 determinism_version_encode_function
extern "C" void determinism_version_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const long *index = (const long *)update_message;
    bitstream->write_integer("determinism-version", *index + 1, 9);
}

// @address 0x428e90 determinism_version_decode_function
extern "C" bool determinism_version_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *value = (long *)update_message;
    bool success = true;
    *value = bitstream->read_integer("determinism-version", 9) - 1;
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x428f18 simulation_protocol_encode_function
extern "C" void simulation_protocol_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const long *value = (const long *)update_message;
    bitstream->write_integer("simulation-protocol", *value, 2);
}

bool simulation_protocol_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    long *protocol = (long *)update_message;
    *protocol = bitstream->read_integer("simulation-protocol", 2);
    success = success && *protocol >= 0 && *protocol < 3;
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x4298c0 campaign_difficulty_encode_function
extern "C" void campaign_difficulty_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const long *value = (const long *)update_message;
    bitstream->write_integer("campaign-difficulty", *value + 1, 3);
}

bool campaign_difficulty_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    long *difficulty = (long *)update_message;
    *difficulty = bitstream->read_integer("campaign-difficulty", 3) - 1;
    success = success && (*difficulty == -1 || (*difficulty >= 0 && *difficulty < 4));
    success = success && !bitstream->error_occurred();
    return success;
}

void random_seed_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const unsigned long *seed = (const unsigned long *)update_message;
    bitstream->write_integer("random-seed", *seed, 32);
}

// @address 0x429118 campaign_metagame_scoring_encode_function
extern "C" void campaign_metagame_scoring_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const short *value = (const short *)update_message;
    bitstream->write_integer("campaign-metagame-scoring", *value, 2);
}

// @address 0x429128 campaign_metagame_scoring_decode_function
extern "C" bool campaign_metagame_scoring_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    unsigned short *value = (unsigned short *)update_message;
    bool success = true;
    *value = bitstream->read_integer("campaign-metagame-scoring", 2);
    success = success && !bitstream->error_occurred();
    return success;
}

void end_game_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const bool *end_game = (const bool *)update_message;
    bitstream->write_bool("end-game", *end_game);
}

// @address 0x4291a8 privacy_mode_encode_function
extern "C" void privacy_mode_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_privacy_mode *parameter = (const s_network_session_privacy_mode *)update_message;
    bitstream->write_integer("privacy-mode", parameter->privacy_mode, 2);
    bitstream->write_integer("closed-mode", parameter->closed_mode, 2);
    bitstream->write_integer("maximum-player-count", parameter->maximum_player_count, 4);
    bitstream->write_bool("is-closed-by-user", parameter->is_closed_by_user);
}

// @address 0x429200 privacy_mode_decode_function
extern "C" bool privacy_mode_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_privacy_mode *parameter = (s_network_session_privacy_mode *)update_message;
    parameter->privacy_mode = (e_network_session_privacy)bitstream->read_integer("privacy-mode", 2);
    parameter->closed_mode = bitstream->read_integer("closed-mode", 2);
    parameter->maximum_player_count = bitstream->read_integer("maximum-player-count", 4);
    parameter->is_closed_by_user = bitstream->read_bool("is-closed-by-user");
    bool success = parameter->privacy_mode >= 0 && parameter->privacy_mode < 3;
    success = success && parameter->closed_mode >= 0 && parameter->closed_mode < 4;
    success = success && !bitstream->error_occurred();
    return success;
}

bool start_mode_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *start_mode = (long *)update_message;
    bool success = true;
    *start_mode = bitstream->read_integer("start-mode", 2);
    success = success && *start_mode >= 0 && *start_mode < 4;
    success = success && !bitstream->error_occurred();
    return success;
}

void voice_repeater_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_voice_repeater *parameter = (const s_network_session_parameter_voice_repeater *)update_message;
    bitstream->write_integer("voice-repeater-peer-index", parameter->peer_index + 1, 5);
}

bool voice_repeater_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_voice_repeater *parameter = (s_network_session_parameter_voice_repeater *)update_message;
    bool success = true;
    parameter->peer_index = bitstream->read_integer("voice-repeater-peer-index", 5) - 1;
    success = success && ((parameter->peer_index >= 0 && parameter->peer_index < 16) || parameter->peer_index == -1);
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x429488 synchronous_out_of_sync_encode_function
extern "C" void synchronous_out_of_sync_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const bool *flags = (const bool *)update_message;
    bitstream->write_bool("out-of-sync", flags[0]);
    bitstream->write_bool("determinism-failure", flags[1]);
}

// @address 0x4294c0 synchronous_out_of_sync_decode_function
extern "C" int synchronous_out_of_sync_decode_function(c_bitstream *stream, bool *flags)
{
    flags[0] = stream->read_bool("out-of-sync");
    flags[1] = stream->read_bool("determinism-failure");
    bool success = true;
    success = success && !stream->error_occurred();
    success = success && (flags[0] || !flags[1]);
    return success;
}

// @address 0x429570 request_campaign_quit_encode_function
extern "C" void request_campaign_quit_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_request_campaign_quit *parameter = (const s_network_session_parameter_request_campaign_quit *)update_message;
    bitstream->write_integer("quit-request-type", parameter->quit_reason, 2);
    bitstream->write_integer("quit-request-peer-index", parameter->quitting_peer + 1, 5);
}

// @address 0x4295b8 request_campaign_quit_decode_function
extern "C" bool request_campaign_quit_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_request_campaign_quit *parameter = (s_network_session_parameter_request_campaign_quit *)update_message;
    bool success = true;
    parameter->quit_reason = bitstream->read_integer("quit-request-type", 2);
    parameter->quitting_peer = bitstream->read_integer("quit-request-peer-index", 5) - 1;
    success = success && !bitstream->error_occurred();
    success = success && parameter->quit_reason >= 0 && parameter->quit_reason < k_campaign_quit_reason_count;
    return success;
}

// @address 0x429678 leader_properties_encode_function
extern "C" void leader_properties_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_leader_properties *parameter = (const s_network_session_parameter_leader_properties *)update_message;
    bitstream->write_string("name", parameter->override_hopper_directory, sizeof(parameter->override_hopper_directory));
}

// @address 0x429758 leader_properties_decode_function
extern "C" bool leader_properties_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_leader_properties *parameter = (s_network_session_parameter_leader_properties *)update_message;
    bool success = true;
    bitstream->read_string("name", parameter->override_hopper_directory, sizeof(parameter->override_hopper_directory));
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x42af60 end_game_decode_function
extern "C" bool end_game_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool *value = (bool *)update_message;
    bool success = true;
    *value = bitstream->read_bool("end-game");
    success = success && !bitstream->error_occurred();
    return success;
}

// @address 0x4298d0 ui_game_mode_param_decode_function
extern "C" bool ui_game_mode_param_decode_function(c_bitstream *stream, void *data, long size)
{
    long *value = (long *)data;
    bool success = true;
    *value = stream->read_integer("ui-game-mode", 3) - 1;
    success = success && !stream->error_occurred();
    return success;
}

void game_instance_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    bitstream->write_raw_data("game-instance", update_message, 64);
}

bool game_instance_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    unsigned __int64 *instance = (unsigned __int64 *)update_message;
    bool success = true;
    bitstream->read_raw_data("game-instance", instance, 64);
    success = success && !bitstream->error_occurred();
    return success;
}

extern "C" bool network_session_parameter_saved_film_game_options_request_change(c_network_session_parameter_saved_film_game_options *view,
    long length_in_ticks, long start_tick, const void *data)
{
    const game_options *options = (const game_options *)data;
    c_generic_network_session_parameter_data<s_network_session_parameter_saved_film_game_options> *parameter =
        (c_generic_network_session_parameter_data<s_network_session_parameter_saved_film_game_options> *)view;
    bool success = false;
    if (parameter->set_allowed()) {
        if (!game_options_verify(options, 0, 0)) {
            for (long index = 0; index < 16; index++)
                parameter->m_transmitted_peer_updates[index] = 0;
            parameter->m_flags = 0;
            static_cast<c_network_session_parameter_base *>(parameter)->notify_clear();
        } else {
            if (!(parameter->m_flags & FLAG(_network_session_parameter_valid_bit)) || parameter->m_data.length_in_ticks != length_in_ticks || parameter->m_data.start_tick != start_tick
                || memcmp(&parameter->m_data.options, options, sizeof(parameter->m_data.options)) != 0) {
                parameter->m_data.length_in_ticks = length_in_ticks;
                parameter->m_data.start_tick = start_tick;
                memcpy(&parameter->m_data.options, options, sizeof(parameter->m_data.options));
                parameter->m_flags |= FLAG(_network_session_parameter_valid_bit);
                for (long index = 0; index < 16; index++)
                    parameter->m_transmitted_peer_updates[index] = 0;
                parameter->notify_set_update_required();
            }
            success = true;
        }
    }
    return success;
}


extern "C" void game_options_encode_function(void *unused, c_bitstream *stream, const game_options *options)
{
    const s_network_session_parameter_saved_film_game_options *values = (const s_network_session_parameter_saved_film_game_options *)options;
    stream->write_integer("length-in-ticks", values->length_in_ticks, 32);
    stream->write_integer("start-ticks", values->start_tick, 32);
    game_options_encode(stream, &values->options);
}

static __forceinline void read_machine_identifier(c_bitstream *stream, s_machine_identifier *identifier)
{
    unsigned char *destination = identifier->identifier;
    unsigned __int64 value = bitstream_read_accumulator_from_memory(stream, 48) << 16;
    unsigned long remaining = 6;
    do {
        *destination++ = (unsigned char)(value >> 56);
        value <<= 8;
        --remaining;
    } while (remaining != 0);
}

// @address 0x428970 ?initial_participants_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
bool initial_participants_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_initial_participants *message = (s_network_session_parameter_initial_participants *)update_message;
    bool success = true;
    message->initial_participants_exist = bitstream->read_bool("initial-participants-exist");
    if (message->initial_participants_exist) {
        message->initial_machines.machine_valid_mask = bitstream->read_integer("machine-valid-mask", 16);
        for (long machine_index = 0; machine_index < 16; ++machine_index) {
            if (message->initial_machines.machine_valid_mask & (1 << machine_index)) {
                read_machine_identifier(bitstream, &message->initial_machines.machine_identifiers[machine_index]);
                for (long prior = 0; prior < machine_index; ++prior) {
                    if ((message->initial_machines.machine_valid_mask & (1 << prior)) &&
                        !memcmp(&message->initial_machines.machine_identifiers[machine_index], &message->initial_machines.machine_identifiers[prior], sizeof(s_machine_identifier)))
                        success = false;
                }
            }
        }
        for (long player_index = 0; player_index < 16; ++player_index) {
            message->initial_players[player_index].valid = bitstream->read_bool("player-valid");
            if (message->initial_players[player_index].valid) {
                message->initial_players[player_index].player_left_game = bitstream->read_bool("player-left-game");
                if (message->initial_players[player_index].player_left_game) {
                    message->initial_players[player_index].user_index = -1;
                    message->initial_players[player_index].controller_index = -1;
                } else {
                    read_machine_identifier(bitstream, &message->initial_players[player_index].machine_identifier);
                    message->initial_players[player_index].user_index = (short)bitstream->read_integer("player-user-index", 2);
                    message->initial_players[player_index].controller_index = bitstream->read_integer("player-controller-index", 2);
                }
                bitstream->read_raw_data("player-identifier", message->initial_players[player_index].player_identifier.identifier, 64);
                bool client_decoded = player_configuration_client_decode(bitstream,
                    (s_player_configuration_from_client *)&message->initial_players[player_index].configuration_data.client,
                    _player_configuration_encoding_type_full);
                success = success && client_decoded;
                bool host_decoded = player_configuration_host_decode(bitstream,
                    (s_player_configuration_from_host *)&message->initial_players[player_index].configuration_data.host,
                    _player_configuration_encoding_type_full);
                success = success && host_decoded;
                if (!success)
                    continue;
                if (!message->initial_players[player_index].player_left_game) {
                    long machine_index = -1;
                    for (long index = 0; index < 16; ++index)
                        if ((message->initial_machines.machine_valid_mask & (1 << index)) &&
                            !memcmp(&message->initial_machines.machine_identifiers[index], &message->initial_players[player_index].machine_identifier,
                                sizeof(s_machine_identifier)))
                            machine_index = index;
                    success = success && machine_index != -1;
                }
                for (long prior = 0; prior < player_index; ++prior) {
                    if (message->initial_players[prior].valid) {
                        success = success &&
                            memcmp(&message->initial_players[player_index].player_identifier, &message->initial_players[prior].player_identifier,
                                sizeof(s_player_identifier)) != 0;
                        if (!message->initial_players[player_index].player_left_game &&
                            !memcmp(&message->initial_players[player_index].machine_identifier, &message->initial_players[prior].machine_identifier,
                                sizeof(s_machine_identifier)))
                        {
                            success = success && message->initial_players[player_index].user_index != message->initial_players[prior].user_index;
                            success = success && message->initial_players[player_index].controller_index != message->initial_players[prior].controller_index;
                        }
                    }
                }
            }
        }
    }
    return success;
}


// @address 0x42a0a8 game_options_decode_function
extern "C" bool game_options_decode_function(long unused, c_bitstream *stream, void *data)
{
    s_network_session_parameter_saved_film_game_options *values = (s_network_session_parameter_saved_film_game_options *)data;
    values->length_in_ticks = stream->read_integer("length-in-ticks", 32);
    values->start_tick = stream->read_integer("start-ticks", 32);
    bool result = true;
    unsigned char decoded = game_options_decode(stream, &values->options);
    result = result && decoded != 0;
    result = result && !stream->error_occurred();
    return result;
}
