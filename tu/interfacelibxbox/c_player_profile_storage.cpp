#include "game/extended_player_colors.h"
// interfacelibxbox/c_player_profile_storage.obj: from the records 0x4a4988 0x4a4998 0x4a4a20 0x4a4c80 0x4a4da0 0x4a4e68 0x4a4e78 0x4a4ef0 0x4a4f20 0x4a5018 0x4a5158 0x4a52a8 0x4a55f8 0x4a57b8 0x4a5ce0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "interface/controller_types.h"
#include "game/player_types.h"
#include <stddef.h>
#include "cseries/cseries_wrapped.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include <xtl.h>
#include "multithreading/thread_tls.h"
#include <string.h>
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_types.h"
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_memory.h"
#include "interface/c_player_profile_storage.h"
#include "cseries/cseries.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_inline.h"
#include "interface/look_sensitivity_types.h"
#include "networking/online/overlapped_allocation_marker_types.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/player_profile_types.h"
#include "interface/player_model_choice.h"
#include "interface/c_player_profile_storage_scope_lock.h"

typedef char profile_setting_size[(sizeof(void *) != 4 || ((sizeof(XUSER_PROFILE_SETTING) == 40) )) ? 1 : -1];
typedef char profile_setting_id_offset[(offsetof(XUSER_PROFILE_SETTING, dwSettingId) == 16) ? 1 : -1];
typedef char profile_setting_data_offset[(offsetof(XUSER_PROFILE_SETTING, data) == 24) ? 1 : -1];
typedef char profile_settings_result_size[(sizeof(void *) != 4 || ((sizeof(XUSER_READ_PROFILE_SETTING_RESULT) == 8) )) ? 1 : -1];

#include "interface/c_player_profile.h"

// The title-specific profile setting blob (setting 0x63e83fff), version 15.
#pragma pack(push, 4)
struct s_storage_block_version15
{
    long version;
    bool controller_look_inverted;
    bool controller_flight_stick_aircraft_controls;
    bool controller_auto_center_look;
    bool controller_crouch_lock_enabled;
    unsigned char button_preset;
    unsigned char joystick_preset;
    unsigned char look_sensitivity;
    long camera_attached_horizontal;
    long camera_panning;
    long camera_look_sensitivity;
    long camera_flying_movement;
    long camera_flying_thrust;
    long campaign_difficulty;
    long last_campaign_map_played_absolute_index;
    unsigned char maps_completed[2][32];
    unsigned __int64 last_campaign_played_time[2];
    unsigned long campaign_map_flags;
    unsigned char campaign_insertion_point_flags[32];
    long primary_skulls_found;
    long secondary_skulls_found;
    short terminals_read_level1_bitvector;
    short terminals_read_level2_bitvector;
    long last_network_game_hopper_played;
    long last_custom_multiplayer_map_played;
    long last_variant_type;
    long last_variant_checksum;
    bool female_voice_enabled;
    long primary_change_color;
    long secondary_change_color;
    long tertiary_change_color;
    long player_model_choice;
    s_emblem_info emblem_info;
    wchar_t service_tag_validated[4];
    wchar_t desired_service_tag[4];
    bool service_tag_was_randomly_generated;
    bool service_tag_failed_verification;
    long voice_mute_setting;
    long voice_output_setting;
    long voice_matchmaking_setting;
    long voice_mask;
    char model_customization_selections[2][4];
    s_player_training_profile_data training_data;
    bool film_auto_save_campaign;
    bool film_auto_save_multiplayer;
    bool film_auto_save_editor;
    long spartan_program_best_milestone;
    long unused_128;   // TU0 (11855): unknown_setting_c4. TU2 (12070) leaves it 0 and ignores it on read.
    long reserved;
};

// TU2 (12070): the second title-specific setting (0x63e83ffe), the per-playlist ranks.
struct s_storage_block_hopper_rank
{
    short hopper_identifier;
    short pad;
    long rank_grade;
};
struct s_storage_block_hopper_ranks
{
    long version;   // 0
    long reserved;
    s_storage_block_hopper_rank hopper_ranks[32];
    long last_shown_popup_message_index_halo3;
    long last_shown_popup_message_index_halo3_blue;
};
#pragma pack(pop)

#include "cseries/async_xoverlapped_allocation.h"

class c_profile_read_overlapped_task : public c_overlapped_task {
public:
    __forceinline c_profile_read_overlapped_task(const char *file, long line) : c_overlapped_task(file, line) {}
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *overlapped);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete();
    __forceinline void initialize(unsigned long title, int controller, XUSER_READ_PROFILE_SETTING_RESULT *buffer, unsigned long size)
    {
        title_id = title;
        controller_index = controller;
        results = buffer;
        buffer_size = size;
    }
    unsigned long title_id;
    long controller_index;
    XUSER_READ_PROFILE_SETTING_RESULT *results;
    unsigned long buffer_size;
};
class c_profile_write_overlapped_task : public c_overlapped_task {
public:
    __forceinline c_profile_write_overlapped_task(const char *file, long line) : c_overlapped_task(file, line) {}
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *overlapped);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete();
    long controller_index;
    XUSER_PROFILE_SETTING *settings;
    long setting_count;   // TU2 (12070): 2
};

struct s_async_profile_io_storage {
    XUSER_READ_PROFILE_SETTING_RESULT *read_results_buffer;
    c_profile_read_overlapped_task *read_overlapped_task;
    c_profile_write_overlapped_task *write_overlapped_task;
    XUSER_PROFILE_SETTING write_request[2];   // TU2 (12070): 2; TU0: 1
    s_storage_block_version15 write_storage;
    s_storage_block_hopper_ranks write_storage_hopper_ranks;
};
typedef char profile_version15_size[(sizeof(s_storage_block_version15) == 0x130) ? 1 : -1];
typedef char profile_version15_emblem_offset[(offsetof(s_storage_block_version15, emblem_info) == 0xcc) ? 1 : -1];
typedef char profile_version15_voice_mute_offset[(offsetof(s_storage_block_version15, voice_mute_setting) == 0xe8) ? 1 : -1];
typedef char profile_version15_unused_128_offset[(offsetof(s_storage_block_version15, unused_128) == 0x128) ? 1 : -1];
typedef char profile_hopper_ranks_size[(sizeof(s_storage_block_hopper_ranks) == 0x110) ? 1 : -1];
typedef char profile_hopper_ranks_210_offset[(offsetof(s_storage_block_hopper_ranks, last_shown_popup_message_index_halo3) == 0x108) ? 1 : -1];
typedef char profile_write_task_count_offset[(sizeof(void *) != 4 || ((offsetof(c_profile_write_overlapped_task, setting_count) == 0x10))) ? 1 : -1];
typedef char profile_io_write_request_offset[(sizeof(void *) != 4 || ((offsetof(s_async_profile_io_storage, write_request) == 0x10))) ? 1 : -1];
typedef char profile_io_write_storage_offset[(sizeof(void *) != 4 || ((offsetof(s_async_profile_io_storage, write_storage) == 0x60))) ? 1 : -1];
typedef char profile_io_storage_size[(sizeof(void *) != 4 || ((sizeof(s_async_profile_io_storage) == 0x2a0))) ? 1 : -1];
typedef char profile_io_hopper_ranks_offset[(sizeof(void *) != 4 || ((offsetof(s_async_profile_io_storage, write_storage_hopper_ranks) == 0x190))) ? 1 : -1];

// @address 0x246e0 g_xenon_profile_setting_ids
// @address 0x8b93d8 g_async_profile_io_storage
extern "C" {
s_async_profile_io_storage g_async_profile_io_storage[k_number_of_controllers];
}
const char *c_profile_read_overlapped_task::get_context_string() const
{
    return "XUserReadProfileSettings";
}
unsigned long c_profile_read_overlapped_task::start(void *overlapped)
{
    unsigned long result;
    if (controller_get((e_controller_index)controller_index)->is_signed_in_to_machine())
        result = XUserReadProfileSettings(title_id, controller_index, 15, g_xenon_profile_setting_ids,
            &buffer_size, results, (XOVERLAPPED *)overlapped);
    else
        result = 0x80004005;
    return result;
}
namespace {
static __forceinline s_async_profile_io_storage &profile_io_storage(e_controller_index controller_index)
{
    return g_async_profile_io_storage[controller_index];
}
static __forceinline unsigned long get_profile_read_buffer_size(e_controller_index controller_index,
    unsigned long count, const unsigned long *settings)
{
    unsigned long buffer_size = 0;
    unsigned long title_id = 0;
    unsigned long result = XUserReadProfileSettings(title_id, controller_index, count,
        settings, &buffer_size, 0, 0);
    if (result != ERROR_INSUFFICIENT_BUFFER) buffer_size = 0;
    return buffer_size;
}
}
void player_profile_interface_apply_storage_blocks(c_player_profile_interface *profile, const void *const *blocks,
    const unsigned long *blob_sizes, XUSER_READ_PROFILE_SETTING_RESULT *results, const unsigned long *setting_ids, long setting_count);
// TU2 (12070): rewritten for two blocks; TU0 0x4a4a20.
// @address 0x4bc0a0 ?success@c_profile_read_overlapped_task@@UAAXK@Z
void c_profile_read_overlapped_task::success(unsigned long return_result)
{
    c_player_profile_storage_scope_lock lock;
    XUSER_READ_PROFILE_SETTING_RESULT *results
        = (XUSER_READ_PROFILE_SETTING_RESULT *)profile_io_storage((e_controller_index)controller_index).read_results_buffer;
    profile_io_storage((e_controller_index)controller_index).read_results_buffer = 0;
    c_player_profile_interface *profile = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
    // TU2 (12070): two title-specific blocks, 0 = settings (0x63e83fff), 1 = per-playlist ranks (0x63e83ffe).
    unsigned long blob_sizes[2] = { 0, 0 };
    const void *blocks[2] = { 0, 0 };
    bool found_blob[2] = { false, false };
    bool valid_blob[2] = { false, false };
    bool no_settings = results->dwSettingsLen == 0;
    bool valid_settings = results->dwSettingsLen >= 14;
    bool previously_retrieved = profile->get_title_specific_settings_previously_retrieved();
    if (valid_settings)
        profile->set_unsafe_to_save(false);
    for (unsigned int index = 0; index < results->dwSettingsLen; ++index) {
        XUSER_PROFILE_SETTING *setting = &results->pSettings[index];
        long block_index;
        if (setting->dwSettingId == XPROFILE_TITLE_SPECIFIC1)
            block_index = 0;
        else if (setting->dwSettingId == XPROFILE_TITLE_SPECIFIC2)
            block_index = 1;
        else
            continue;
        if (setting->source == XSOURCE_TITLE && setting->data.type == XUSER_DATA_TYPE_BINARY) {
            blob_sizes[block_index] = setting->data.binary.cbData;
            found_blob[block_index] = true;
            if ((long)blob_sizes[block_index] > 0) {
                blocks[block_index] = setting->data.binary.pbData;
                if (blocks[block_index] != 0)
                    valid_blob[block_index] = true;
                else
                    blob_sizes[block_index] = 0;
            }
        }
    }
    if (previously_retrieved && (!found_blob[0] || !valid_blob[0]))
        profile->set_unsafe_to_save(true);
    bool blobs_valid = true;
    for (long block_index = 0; block_index < 2; block_index++) {
        if (found_blob[block_index] && !valid_blob[block_index])
            blobs_valid = false;
    }
    if (!blobs_valid)
        profile->set_unsafe_to_save(true);
    if (valid_settings) {
        player_profile_interface_apply_storage_blocks(profile, blocks, blob_sizes, results, g_xenon_profile_setting_ids, 15);
    } else if (no_settings) {
        profile->set_unsafe_to_save(true);
    } else {
        profile->set_unsafe_to_save(true);
    }
    overlapped_free(results);
}

// @address 0x4bc2f8 ?failure@c_profile_read_overlapped_task@@UAAXKKK@Z
void c_profile_read_overlapped_task::failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    long error_name;
    switch (controller_index)
    {
    case _controller0:
        error_name = _string_id_gui_alert__player_profile_read_failed_controller0;
        break;
    case _controller1:
        error_name = _string_id_gui_alert__player_profile_read_failed_controller1;
        break;
    case _controller2:
        error_name = _string_id_gui_alert__player_profile_read_failed_controller2;
        break;
    case _controller3:
        error_name = _string_id_gui_alert__player_profile_read_failed_controller3;
        break;
    default:
        error_name = _string_id_gui_alert__player_profile_read_failed_controller0;
        break;
    }
    g_gui_error_manager.post_error_with_custom_message(error_name, 0, 0, (e_controller_index)controller_index, false, true);
    c_player_profile_storage_scope_lock lock;
    XUSER_READ_PROFILE_SETTING_RESULT *read_results = profile_io_storage((e_controller_index)controller_index).read_results_buffer;
    profile_io_storage((e_controller_index)controller_index).read_results_buffer = 0;
    c_controller_interface *controller = controller_get((e_controller_index)controller_index);
    c_player_profile_interface *profile = controller->get_player_profile_interface();
    profile->set_unsafe_to_save(true);
    overlapped_free(read_results);
}

const char *c_profile_write_overlapped_task::get_context_string() const
{
    return "XUserWriteProfileSettings";
}
unsigned long c_profile_write_overlapped_task::start(void *overlapped)
{
    unsigned long result;
    if (controller_get((e_controller_index)controller_index)->is_signed_in_to_machine())
        result = XUserWriteProfileSettings(controller_index, setting_count, settings, (XOVERLAPPED *)overlapped);
    else
        result = 0x80004005;
    return result;
}

// Empty body: the base failure is empty and March's event block compiles out in release.
// @address 0x233de8 ?failure@c_profile_write_overlapped_task@@UAAXKKK@Z
void c_profile_write_overlapped_task::failure(unsigned long, unsigned long, unsigned long)
{
}

// @tu0-address 0x4a4ef0 ?complete@c_profile_write_overlapped_task@@UAAXXZ
void c_profile_write_overlapped_task::complete()
{
    c_player_profile_interface *profile = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
#if !defined(_XBOX) || defined(__clang__)
    // Clear only async_io_busy (0x100), not dirty (0x20) or pending-read (0x40), so any profile mutations
    // made after write_storage was snapshotted in write_player_profile_interface_to_xenon_profile are flushed.
    profile->set_async_io_busy(false);
#else
    profile->synchronization_with_storage_complete();
#endif
    profile->propagate_settings();
}

// @address 0x4bc418 ?complete@c_profile_read_overlapped_task@@UAAXXZ
void c_profile_read_overlapped_task::complete()
{
    c_player_profile_storage_scope_lock lock;
    if (profile_io_storage((e_controller_index)controller_index).read_results_buffer) {
        overlapped_free(profile_io_storage((e_controller_index)controller_index).read_results_buffer);
        profile_io_storage((e_controller_index)controller_index).read_results_buffer = 0;
    }
    c_player_profile_interface *profile = controller_get((e_controller_index)controller_index)->get_player_profile_interface();
    profile->synchronization_with_storage_complete();
    profile->propagate_settings();
}

void xenon_player_profile_storage_initialize()
{
    c_player_profile_storage_scope_lock lock;
    memset(g_async_profile_io_storage, 0, k_number_of_controllers * sizeof(s_async_profile_io_storage));
    for (unsigned long controller_index = 0; controller_index < k_number_of_controllers; controller_index++) {
        profile_io_storage((e_controller_index)controller_index).read_overlapped_task =
            new ("..\\interface\\c_player_profile_storage.cpp", 870, _overlapped_allocation_marker)
            c_profile_read_overlapped_task("..\\interface\\c_player_profile_storage.cpp", 870);
        profile_io_storage((e_controller_index)controller_index).write_overlapped_task =
            new ("..\\interface\\c_player_profile_storage.cpp", 872, _overlapped_allocation_marker)
            c_profile_write_overlapped_task("..\\interface\\c_player_profile_storage.cpp", 872);
    }
}
void xenon_player_profile_storage_dispose()
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller;
        controller_index = next_controller(controller_index)) {
        c_player_profile_storage_inline_scope_lock lock;
        if (profile_io_storage(controller_index).read_results_buffer) {
            overlapped_free(profile_io_storage(controller_index).read_results_buffer);
            profile_io_storage(controller_index).read_results_buffer = 0;
        }
        if (profile_io_storage(controller_index).read_overlapped_task) {
            overlapped_track_delete(profile_io_storage(controller_index).read_overlapped_task);
            profile_io_storage(controller_index).read_overlapped_task = 0;
        }
        if (profile_io_storage(controller_index).write_overlapped_task) {
            overlapped_track_delete(profile_io_storage(controller_index).write_overlapped_task);
            profile_io_storage(controller_index).write_overlapped_task = 0;
        }
    }
}
void read_player_profile_interface_from_xenon_profile(e_controller_index controller_index,
    c_player_profile_interface *profile)
{
    if (controller_index >= 0 && controller_index < k_number_of_controllers) {
        if (!profile_io_storage(controller_index).read_results_buffer) {
            unsigned long title_id = 0;
            unsigned long buffer_size = get_profile_read_buffer_size(controller_index, 15, g_xenon_profile_setting_ids);
            if (buffer_size > 0) {
                c_player_profile_storage_scope_lock lock;
                profile->set_async_io_busy(true);
                profile_io_storage(controller_index).read_results_buffer =
                    (XUSER_READ_PROFILE_SETTING_RESULT *)::overlapped_malloc_tracked(buffer_size, (char const *)(0), 0);
                if (profile_io_storage(controller_index).read_results_buffer) {
                    memset(profile_io_storage(controller_index).read_results_buffer, 0, buffer_size);
                    profile_io_storage(controller_index).read_overlapped_task->initialize(title_id, controller_index,
                        profile_io_storage(controller_index).read_results_buffer, buffer_size);
                    if (!overlapped_task_start_internal(profile_io_storage(controller_index).read_overlapped_task,
                        "..\\interface\\c_player_profile_storage.cpp", 687)) {
                        overlapped_free(profile_io_storage(controller_index).read_results_buffer);
                        profile_io_storage(controller_index).read_results_buffer = 0;
                        profile->set_async_io_busy(false);
                    }
                } else {
                    profile->set_unsafe_to_save(true);
                    profile->set_async_io_busy(false);
                }
            }
        }
    }
}

// @address 0x4bcef0 player_profile_interface_apply_settings
void player_profile_interface_apply_settings(c_player_profile_interface *profile, XUSER_READ_PROFILE_SETTING_RESULT *results, const unsigned long *setting_ids)
{
    for (unsigned int index = 0; index < results->dwSettingsLen; ++index) {
        XUSER_PROFILE_SETTING *setting = &results->pSettings[index];
        if (setting->source == XSOURCE_DEFAULT) {
            switch (g_xenon_profile_setting_ids[index]) {
            case XPROFILE_GAMERCARD_ZONE:
                if (setting->data.type == XUSER_DATA_TYPE_INT32) {
                    int value = _gamer_zone_rr;
                    switch (setting->data.nData) {
                    case 0: value = _gamer_zone_xbox1; break;
                    case 1: value = _gamer_zone_rr; break;
                    case 2: value = _gamer_zone_pro; break;
                    case 3: value = _gamer_zone_family; break;
                    case 4: value = _gamer_zone_underground; break;
                    }
                    profile->m_gamer_zone = value;
                }
                break;
            case XPROFILE_GAMERCARD_REGION:
                if (setting->data.type == XUSER_DATA_TYPE_INT32)
                    profile->m_gamer_region = get_dense_index_from_xbox_value(setting->data.nData);
                break;
            case XPROFILE_OPTION_VOICE_MUTED:
                if (setting->data.type == XUSER_DATA_TYPE_INT32)
                    profile->voice.guide_voice_muted = setting->data.nData != 0;
                break;
            case XPROFILE_OPTION_VOICE_THRU_SPEAKERS:
                if (setting->data.type == XUSER_DATA_TYPE_INT32) {
                    switch (setting->data.nData) {
                    case 0: profile->voice.guide_voice_through_speakers = _guide_voice_through_speakers_off; break;
                    case 1: profile->voice.guide_voice_through_speakers = _guide_voice_through_speakers_on; break;
                    case 2: profile->voice.guide_voice_through_speakers = _guide_voice_through_speakers_both; break;
                    }
                }
                break;
            }
        }
    }
}

// @address 0x4bd5c8 ?initialize_saved_game_block_from_profile_interface@@YAXPBVc_player_profile_interface@@PAUs_storage_block_version15@@@Z
void initialize_saved_game_block_from_profile_interface(const c_player_profile_interface *profile,
    s_storage_block_version15 *block)
{
    memset(block, 0, sizeof(*block));
    block->version = 15;
    block->controller_look_inverted = (bool)(profile->m_flags & FLAG(c_player_profile_interface::_look_inverted_bit));
    block->controller_flight_stick_aircraft_controls = (bool)(_rotl(profile->m_flags, 32 - c_player_profile_interface::_flight_stick_aircraft_controls_bit) & 1);
    block->controller_auto_center_look = (bool)(_rotl(profile->m_flags, 32 - c_player_profile_interface::_auto_center_look_bit) & 1);
    block->controller_crouch_lock_enabled = (bool)(_rotl(profile->m_flags, 32 - c_player_profile_interface::_crouch_lock_bit) & 1);
    block->button_preset = (unsigned char)profile->m_controls.button_preset;
    block->joystick_preset = (unsigned char)profile->m_controls.joystick_preset;
    block->look_sensitivity = (unsigned char)profile->m_controls.look_sensitivity;
    block->camera_attached_horizontal = profile->m_camera.attached_horizontal;
    block->camera_panning = profile->m_camera.panning;
    block->camera_look_sensitivity = profile->m_camera.look_sensitivity;
    block->camera_flying_movement = profile->m_camera.flying_movement;
    block->camera_flying_thrust = profile->m_camera.flying_thrust;
    block->campaign_difficulty = profile->m_campaign.current_difficulty;
    block->last_campaign_map_played_absolute_index = profile->m_campaign.last_campaign_map_played_absolute_index;
    for (long game_mode = 0; game_mode < 2; ++game_mode)
    {
        for (long map_index = 0; map_index < 32; ++map_index)
        {
            for (long difficulty = 0; difficulty < 4; ++difficulty)
            {
                if (profile->get_map_completed_at_difficulty_level_inline(game_mode, map_index, (e_campaign_difficulty_level)difficulty))
                    block->maps_completed[game_mode][map_index] |= 1 << difficulty;
                else
                    block->maps_completed[game_mode][map_index] &= ~(1 << difficulty);
            }
        }
        block->last_campaign_played_time[game_mode] = profile->m_campaign.last_campaign_played_time[game_mode];
    }
    for (long map_index = 0; map_index < 32; ++map_index)
    {
        if (profile->player_campaign_progress_test_map((short)map_index))
            block->campaign_map_flags |= 1 << map_index;
        else
            block->campaign_map_flags &= ~(1 << map_index);
        for (long difficulty = 0; difficulty < 4; ++difficulty)
        {
            if (profile->player_campaign_progress_test_insertion_point_inline((short)map_index, difficulty))
                block->campaign_insertion_point_flags[map_index] |= 1 << difficulty;
            else
                block->campaign_insertion_point_flags[map_index] &= ~(1 << difficulty);
        }
    }
    block->primary_skulls_found = profile->m_campaign.awarded_primary_skull_bitvector;
    block->secondary_skulls_found = profile->m_campaign.awarded_secondary_skull_bitvector;
    block->terminals_read_level1_bitvector = profile->m_campaign.terminals_read_level1_bitvector;
    block->terminals_read_level2_bitvector = profile->m_campaign.terminals_read_level2_bitvector;
    block->last_network_game_hopper_played = (unsigned short)profile->m_multiplayer.last_hopper_identifier;
    profile->get_last_variant_played(&block->last_variant_type, &block->last_variant_checksum);
    block->last_custom_multiplayer_map_played = profile->m_multiplayer.last_custom_multiplayer_map_played;
    block->female_voice_enabled = (bool)(_rotl(profile->m_flags, 32 - c_player_profile_interface::_voice_female_bit) & 1);
    block->primary_change_color = profile->m_appearance.primary_change_color;
    block->secondary_change_color = profile->m_appearance.secondary_change_color;
    block->tertiary_change_color = profile->m_appearance.tertiary_change_color;
    block->player_model_choice = profile->get_player_model_choice();
    block->emblem_info = profile->get_emblem_info();
    memcpy(block->service_tag_validated, profile->get_service_tag_validated(), sizeof(block->service_tag_validated));
    memcpy(block->desired_service_tag, profile->get_desired_service_tag(), sizeof(block->desired_service_tag));
    block->service_tag_was_randomly_generated = profile->m_appearance.service_tag_was_randomly_generated;
    block->service_tag_failed_verification = profile->m_appearance.service_tag_failed_verification;
    for (unsigned long model = 0; model < 2; ++model)
    {
        for (unsigned long selection = 0; selection < 4; ++selection)
            block->model_customization_selections[model][selection] = profile->get_model_customization_selection_inline(model, selection);
    }
    block->voice_output_setting = profile->voice.output_setting;
    block->voice_mask = profile->voice.voice_mask;
    memcpy(&block->training_data, &profile->m_training_data, sizeof(block->training_data));
    block->film_auto_save_campaign = profile->film_auto_save_campaign;
    block->film_auto_save_multiplayer = profile->film_auto_save_multiplayer;
    block->film_auto_save_editor = profile->film_auto_save_editor;
    block->spartan_program_best_milestone = profile->m_multiplayer.spartan_program_best_milestone;
}


// @address 0x4bc9c0 ?write_player_profile_interface_to_xenon_profile@@YAXW4e_controller_index@@PAVc_player_profile_interface@@@Z
void write_player_profile_interface_to_xenon_profile(e_controller_index controller_index, c_player_profile_interface *profile)
{
    c_player_profile_storage_scope_lock lock;
    XUSER_PROFILE_SETTING *request = profile_io_storage(controller_index).write_request;
    s_storage_block_version15 *block = &profile_io_storage(controller_index).write_storage;
    initialize_saved_game_block_from_profile_interface(profile, block);
    // TU2 (12070): the per-playlist ranks go out as a second setting.
    s_storage_block_hopper_ranks *ranks = &profile_io_storage(controller_index).write_storage_hopper_ranks;
    memset(ranks, 0, sizeof(*ranks));
    ranks->version = 0;
    ranks->reserved = 0;
    for (long index = 0; index < 32; index++) {
        ranks->hopper_ranks[index].rank_grade = profile->m_multiplayer.spartan_program_best_rank[index].best_rank_index;
        ranks->hopper_ranks[index].hopper_identifier = profile->m_multiplayer.spartan_program_best_rank[index].hopper_id;
    }
    ranks->last_shown_popup_message_index_halo3 = profile->last_shown_popup_message_index_halo3;
    ranks->last_shown_popup_message_index_halo3_blue = profile->last_shown_popup_message_index_halo3_blue;
    profile->set_async_io_busy(true);
    request[0].source = XSOURCE_TITLE;
    request[0].user.dwUserIndex = controller_index;
    request[0].dwSettingId = XPROFILE_TITLE_SPECIFIC1;
    request[0].data.type = XUSER_DATA_TYPE_BINARY;
    request[0].data.binary.cbData = sizeof(*block);
    request[0].data.binary.pbData = (unsigned char *)block;
    request[1].source = XSOURCE_TITLE;
    request[1].user.dwUserIndex = controller_index;
    request[1].dwSettingId = XPROFILE_TITLE_SPECIFIC2;
    request[1].data.type = XUSER_DATA_TYPE_BINARY;
    request[1].data.binary.cbData = sizeof(*ranks);
    request[1].data.binary.pbData = (unsigned char *)ranks;
    c_profile_write_overlapped_task *write_task = profile_io_storage(controller_index).write_overlapped_task;
    write_task->controller_index = controller_index;
    write_task->settings = request;
    write_task->setting_count = 2;
#if !defined(_XBOX) || defined(__clang__)
    if (overlapped_task_start_internal(profile_io_storage(controller_index).write_overlapped_task, "..\\interface\\c_player_profile_storage.cpp", 758))
        profile->m_flags &= ~FLAG(c_player_profile_interface::_settings_need_written_bit);
    else
        profile->set_async_io_busy(false);
#else
    if (!overlapped_task_start_internal(profile_io_storage(controller_index).write_overlapped_task, "..\\interface\\c_player_profile_storage.cpp", 758))
        profile->set_async_io_busy(false);
#endif
}

// TU2 (12070): applies the two title-specific blocks the read found, then the gamercard settings.
// @address 0x4bcb40 player_profile_interface_apply_storage_blocks
void player_profile_interface_apply_storage_blocks(c_player_profile_interface *profile, const void *const *blocks,
    const unsigned long *blob_sizes, XUSER_READ_PROFILE_SETTING_RESULT *results, const unsigned long *setting_ids, long setting_count)
{
    bool initialized = false;
    const s_storage_block_version15 *block = (const s_storage_block_version15 *)blocks[0];
    if (block) {
        if (blob_sizes[0] >= sizeof(block->version)) {
            if (block->version == 15) {
                if (blob_sizes[0] == sizeof(*block)) {
                    initialize_interface_with_xenon_global_gamercard_settings(block, profile);
                    initialized = true;
                } else {
                    profile->set_unsafe_to_save(true);
                }
            }
        } else {
            profile->set_unsafe_to_save(true);
        }
    }
    if (initialized)
        profile->set_title_specific_settings_previously_retrieved(true);
    else
        player_profile_interface_apply_global_settings(profile, (const start_menu_settings_result *)results, g_xenon_profile_setting_ids, 15);
    const s_storage_block_hopper_ranks *ranks = (const s_storage_block_hopper_ranks *)blocks[1];
    if (ranks) {
        if (blob_sizes[1] >= 8) {
            if (ranks->version == 0) {
                if (blob_sizes[1] <= sizeof(*ranks)) {
                    for (long index = 0; index < 32; index++)
                        profile->set_spartan_program_best_rank(index, ranks->hopper_ranks[index].hopper_identifier, ranks->hopper_ranks[index].rank_grade, false);
                    profile->set_last_shown_popup_message_index_halo3(ranks->last_shown_popup_message_index_halo3, false);
                    profile->set_last_shown_popup_message_index_halo3_blue(ranks->last_shown_popup_message_index_halo3_blue, false);
                } else {
                    profile->set_unsafe_to_save(true);
                }
            }
        } else {
            profile->set_unsafe_to_save(true);
        }
    }
    player_profile_interface_apply_settings(profile, results, g_xenon_profile_setting_ids);
}

// @address 0x4bd0b0 initialize_interface_with_xenon_global_gamercard_settings
void initialize_interface_with_xenon_global_gamercard_settings(const s_storage_block_version15 *block, c_player_profile_interface *profile)
{
    profile->set_controller_look_inverted(block->controller_look_inverted, false);
    bool flight_stick_aircraft_controls = block->controller_flight_stick_aircraft_controls;
    profile->dirty_or_from_gamercard(false);
    if (flight_stick_aircraft_controls)
        profile->m_flags |= FLAG(c_player_profile_interface::_flight_stick_aircraft_controls_bit);
    else
        profile->m_flags &= ~FLAG(c_player_profile_interface::_flight_stick_aircraft_controls_bit);
    profile->set_controller_auto_center_look(block->controller_auto_center_look, false);
    profile->set_controller_crouch_lock_enabled(block->controller_crouch_lock_enabled, false);
    int button_preset = block->button_preset;
    if (button_preset >= 0)
        profile->set_button_preset((e_button_presets)button_preset, false);
    int joystick_preset = block->joystick_preset;
    if (joystick_preset >= 0)
        profile->set_joystick_preset((e_joystick_presets)joystick_preset, false);
    int look_sensitivity = block->look_sensitivity;
    if (look_sensitivity >= 0)
        profile->set_look_sensitivity((e_look_sensitivity)look_sensitivity, false);
    if (block->camera_attached_horizontal >= 0)
        profile->set_camera_attached_horizontal(block->camera_attached_horizontal, false);
    if (block->camera_panning >= 0)
        profile->set_camera_panning(block->camera_panning, false);
    if (block->camera_look_sensitivity >= 0)
        profile->set_camera_look_sensitivity(block->camera_look_sensitivity, false);
    if (block->camera_flying_movement >= 0)
        profile->set_camera_flying_movement(block->camera_flying_movement, false);
    if (block->camera_flying_thrust >= 0)
        profile->set_camera_flying_thrust(block->camera_flying_thrust, false);
    if (block->campaign_difficulty >= 0)
        profile->set_campaign_difficulty((e_campaign_difficulty_level)block->campaign_difficulty, false);
    profile->set_last_campaign_map_played_absolute_index((short)block->last_campaign_map_played_absolute_index, false);
    for (long mode = 0; mode < k_campaign_game_mode_count; mode++) {
        for (long level = 0; level < 32; level++) {
            for (long difficulty = 0; difficulty < k_campaign_difficulty_levels_count; difficulty++) {
                profile->set_map_completed_at_difficulty_level(mode, level, (e_campaign_difficulty_level)difficulty,
                    ((block->maps_completed[mode][level] & (1 << difficulty)) != 0), false);
            }
        }
        profile->set_last_campaign_played_time((e_campaign_game_mode)mode, block->last_campaign_played_time[mode], false);
    }
    profile->dirty_or_from_gamercard(false);
    memset(profile->m_campaign.map_flags, 0, sizeof(profile->m_campaign.map_flags));
    memset(profile->m_campaign.insertion_point_flags, 0, sizeof(profile->m_campaign.insertion_point_flags));
    for (long map = 0; map < 32; map++) {
        short short_map = (short)map;
        profile->player_campaign_progress_set_map(short_map, (((1 << map) & block->campaign_map_flags) != 0), false);
        for (long difficulty = 0; difficulty < k_campaign_difficulty_levels_count; difficulty++) {
            short short_insertion_point = (short)difficulty;
            profile->player_campaign_progress_set_insertion_point(short_map, short_insertion_point,
                (((1 << difficulty) & block->campaign_insertion_point_flags[map]) != 0), false);
        }
    }
    long primary_skulls_found = block->primary_skulls_found;
    profile->dirty_or_from_gamercard(false);
    profile->m_campaign.awarded_primary_skull_bitvector = primary_skulls_found;
    long secondary_skulls_found = block->secondary_skulls_found;
    profile->dirty_or_from_gamercard(false);
    profile->m_campaign.awarded_secondary_skull_bitvector = secondary_skulls_found;
    short terminals_read_level1_bitvector = block->terminals_read_level1_bitvector;
    profile->dirty_or_from_gamercard(false);
    profile->m_campaign.terminals_read_level1_bitvector = terminals_read_level1_bitvector;
    short terminals_read_level2_bitvector = block->terminals_read_level2_bitvector;
    profile->dirty_or_from_gamercard(false);
    profile->m_campaign.terminals_read_level2_bitvector = terminals_read_level2_bitvector;
    unsigned short last_network_game_hopper_played = (unsigned short)block->last_network_game_hopper_played;
    profile->dirty_or_from_gamercard(false);
    profile->m_multiplayer.last_hopper_identifier = last_network_game_hopper_played;
    long last_variant_type = block->last_variant_type;
    long last_variant_checksum = block->last_variant_checksum;
    if ((unsigned long)last_variant_type <= 10) {
        profile->dirty_or_from_gamercard((profile->m_multiplayer.last_variant_checksum - last_variant_checksum) != 0);
        profile->m_multiplayer.last_variant_type = last_variant_type;
        profile->m_multiplayer.last_variant_checksum = last_variant_checksum;
    }
    long last_custom_multiplayer_map_played = block->last_custom_multiplayer_map_played;
    if (last_custom_multiplayer_map_played == -1 || last_custom_multiplayer_map_played >= 0) {
        profile->dirty_or_from_gamercard(false);
        profile->m_multiplayer.last_custom_multiplayer_map_played = last_custom_multiplayer_map_played;
    }
    profile->set_female_voice_enabled(block->female_voice_enabled, false);
    long primary_change_color = block->primary_change_color;
#if !defined(_XBOX) || defined(__clang__)
    if (primary_change_color == k_old_white) primary_change_color = 2;
#endif
    if (primary_change_color >= 0 && primary_change_color < k_profile_color_limit) {
        profile->dirty_or_from_gamercard(false);
        profile->m_appearance.primary_change_color = (e_player_color_index)primary_change_color;
    }
    long secondary_change_color = block->secondary_change_color;
#if !defined(_XBOX) || defined(__clang__)
    if (secondary_change_color == k_old_white) secondary_change_color = 2;
#endif
    if (secondary_change_color >= 0 && secondary_change_color < k_profile_color_limit) {
        profile->dirty_or_from_gamercard(false);
        profile->m_appearance.secondary_change_color = (e_player_color_index)secondary_change_color;
    }
    long tertiary_change_color = block->tertiary_change_color;
#if !defined(_XBOX) || defined(__clang__)
    if (tertiary_change_color == k_old_white) tertiary_change_color = 2;
#endif
    if (tertiary_change_color >= 0 && tertiary_change_color < k_profile_color_limit) {
        profile->dirty_or_from_gamercard(false);
        profile->m_appearance.tertiary_change_color = (e_player_color_index)tertiary_change_color;
    }
    profile->set_player_model_choice_inline((e_player_model_choice)block->player_model_choice, false);
#if !defined(_XBOX) || defined(__clang__)
    s_emblem_info emblem = block->emblem_info;
    if (emblem.primary_color_index == k_old_white) emblem.primary_color_index = 2;
    if (emblem.secondary_color_index == k_old_white) emblem.secondary_color_index = 2;
    if (emblem.background_color_index == k_old_white) emblem.background_color_index = 2;
    profile->set_emblem_info(&emblem, false);
#else
    profile->set_emblem_info(&block->emblem_info, false);
#endif
    profile->set_desired_service_tag(block->desired_service_tag, false);
    profile->set_service_tag_validated(block->service_tag_validated, false);
    bool service_tag_was_randomly_generated = block->service_tag_was_randomly_generated;
    profile->dirty_or_from_gamercard(false);
    profile->m_appearance.service_tag_was_randomly_generated = service_tag_was_randomly_generated;
    bool service_tag_failed_verification = block->service_tag_failed_verification;
    profile->dirty_or_from_gamercard(false);
    profile->m_appearance.service_tag_failed_verification = service_tag_failed_verification;
    for (unsigned long model = 0; model < k_player_model_choice_count; model++) {
        for (unsigned long part = 0; part < 4; part++)
            profile->set_model_customization_selection((e_player_model_choice)model, part, block->model_customization_selections[model][part], false);
    }
    long voice_output_setting = block->voice_output_setting;
    if (voice_output_setting >= 0 && voice_output_setting < k_voice_output_setting_count) {
        profile->dirty_or_from_gamercard(false);
        profile->voice.output_setting = (e_voice_output_setting)voice_output_setting;
    }
    long voice_mask = block->voice_mask;
    if (voice_mask >= 0 && voice_mask < k_voice_mask_count) {
        profile->dirty_or_from_gamercard(false);
        profile->voice.voice_mask = voice_mask;
    }
    profile->set_training_data(&block->training_data, false);
    for (long index = 0; index < 3; index++) {
        bool value = (&block->film_auto_save_campaign)[index];
        if (index >= 0 && index < 3) {
            profile->dirty_or_from_gamercard(false);
            (&profile->film_auto_save_campaign)[index] = value;
        }
    }
    long spartan_program_best_milestone = block->spartan_program_best_milestone;
    if (spartan_program_best_milestone >= 0 && spartan_program_best_milestone < k_experience_milestone_count) {
        profile->dirty_or_from_gamercard(false);
        profile->m_multiplayer.spartan_program_best_milestone = (e_experience_milestone)spartan_program_best_milestone;
    }
}
