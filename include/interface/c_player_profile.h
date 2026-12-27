#ifndef INTERFACE_C_PLAYER_PROFILE_H
#define INTERFACE_C_PLAYER_PROFILE_H

#include "networking/online/online_gamer_region_types.h"
#include "interface/look_sensitivity_types.h"

#include "interface/voice_output_setting_types.h"

#include "interface/player_model_choice.h"

#include "cseries/language_types.h"

#include "shell/shell.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "cseries/async_xoverlapped_types.h"
#include <stddef.h>

#include "interface/player_profile_types.h"
#include "cseries/cseries.h"
#include "interface/voice_mute_setting_types.h"

enum e_customization_area
{
    _customization_area_helmet = 0,
    _customization_area_leftshoulder,
    _customization_area_rightshoulder,
    _customization_area_body
};

enum e_voice_mask
{
    _voice_mask_none = 0,
    _voice_mask_anonymous,
    k_voice_mask_count
};

enum e_voice_matchmaking_setting
{
    _voice_matchmaking_setting_everyone = 0,
    _voice_matchmaking_setting_team_only,
    k_voice_matchmaking_setting_count
};

enum e_camera_flying_thrust
{
    _camera_flying_thrust_slow = 0,
    _camera_flying_thrust_normal,
    _camera_flying_thrust_fast,
    k_number_of_camera_flying_thrust_settings
};

enum e_camera_flying_movement
{
    _camera_flying_movement_slow = 0,
    _camera_flying_movement_normal,
    _camera_flying_movement_fast,
    _camera_flying_movement_faster,
    k_number_of_camera_flying_movement_settings
};

enum e_camera_look_sensitivity
{
    _camera_look_sensitivity_slow = 0,
    _camera_look_sensitivity_normal,
    _camera_look_sensitivity_fast,
    _camera_look_sensitivity_very_fast,
    k_number_of_camera_look_sensitivity_settings
};

enum e_camera_panning
{
    _camera_panning_hold_to_pan = 0,
    _camera_panning_toggle,
    k_number_of_camera_panning_settings
};

enum e_camera_attached_horizontal
{
    _camera_attached_horizontal_normal = 0,
    _camera_attached_horizontal_inverted,
    k_number_of_camera_attached_horizontal_settings
};
enum e_player_color_index;
enum e_voice_mute_setting;
struct game_state_header;

extern "C" void campaign_metagame_award_secondary_skull(long object_index, short secondary_skull_index);
extern "C" void campaign_metagame_award_primary_skull(long object_index, short primary_skull_index);

// The spartan milestone last shown to the player.
enum e_experience_milestone
{
    _experience_milestone_none,
    _experience_milestone_recruit,
    _experience_milestone_training,
    _experience_milestone_spartan,
    _experience_milestone_officer,
    k_experience_milestone_count
};

// Thirty-two bytes, persisted in the player profile.
struct s_player_training_profile_data
{
    unsigned long training_blob_bitvector_low[2];
    unsigned long training_blob_bitvector_high[2];
    // The profile merge ORs these bits without counting them as completion changes.
    unsigned long expansion[4];
};

class c_string_verify_task : public c_overlapped_task
{
public:
    c_string_verify_task();
    c_string_verify_task(const char *file, long line);
    __forceinline virtual ~c_string_verify_task() {}
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *platform_handle);
    virtual void success(unsigned long return_result);
    virtual void reset();

    void initialize(e_language language, const wchar_t **strings, long count);

    long get_strings_to_verify_count() const { return m_strings_to_verify_count; }
    const wchar_t *get_string_to_verify(long string_index) const { return m_strings_to_verify[string_index]; }
    bool string_verify_succeeded(long string_index) const { return m_results[string_index]; }

private:
    void initialize_strings();

public:
    long m_language;
    wchar_t m_strings_to_verify[4][256];
    long m_strings_to_verify_count;
    bool m_results[4];
    s_player_profile_string_data m_string_data[4];
    char m_verify_results[22];
};

typedef char string_verify_task_size[(sizeof(void *) != 4 || ((sizeof(c_string_verify_task) == 0x844) )) ? 1 : -1];
typedef char string_verify_task_string_data_offset[(sizeof(void *) != 4 || ((offsetof(c_string_verify_task, m_string_data) == 0x814) )) ? 1 : -1];

// The profile keeps its settings in plain records: the constructor
// value-initializes each one and initialize_to_default_settings clears each
// with a single memset.
struct s_player_profile_campaign
{
    e_campaign_difficulty_level current_difficulty;
    short last_campaign_played_absolute_index;
    short last_campaign_map_played_absolute_index;
    unsigned char map_difficulties_completed[2][32];
    unsigned __int64 last_campaign_played_time[2];
    long awarded_primary_skull_bitvector;
    long awarded_secondary_skull_bitvector;
    short terminals_read_level1_bitvector;
    short terminals_read_level2_bitvector;
    unsigned long map_flags[1];
    unsigned long insertion_point_flags[4];
};

// TU2 (12070): the rank and grade last shown for a playlist (rank * 4 + grade), one per profile slot.
struct s_hopper_best_rank
{
    short hopper_id;
    long best_rank_index;
};

struct s_player_profile_last_played
{
    short last_hopper_identifier;
    long last_custom_multiplayer_map_played;
    long last_variant_type;
    long last_variant_checksum;
    e_experience_milestone spartan_program_best_milestone;
    // TU2 (12070): 32 per-playlist ranks at 0xc4..0x1c4. TU0 (11855) kept one rank_grade here (unknown_setting_c4).
    s_hopper_best_rank spartan_program_best_rank[32];
};

struct s_player_profile_customization
{
    e_player_color_index primary_change_color;
    e_player_color_index secondary_change_color;
    e_player_color_index tertiary_change_color;
    unsigned int player_model_choice;
    s_emblem_info emblem_info;
    char model_area_selections[2][4];
    wchar_t service_tag[4];
    wchar_t desired_service_tag[4];
    bool service_tag_was_randomly_generated;
    bool service_tag_failed_verification;
};

// values of s_player_profile_voice_settings::guide_voice_through_speakers
enum e_guide_voice_through_speakers
{
    _guide_voice_through_speakers_off = 0,
    _guide_voice_through_speakers_on,
    _guide_voice_through_speakers_both,
    k_guide_voice_through_speakers_count
};

struct s_player_profile_voice_settings
{
    e_voice_mute_setting mute_setting;
    e_voice_output_setting output_setting;
    int matchmaking_setting;
    int voice_mask;
    // Cached XPROFILE_OPTION_VOICE_THRU_SPEAKERS / XPROFILE_OPTION_VOICE_MUTED.
    long guide_voice_through_speakers;
    bool guide_voice_muted;
};

// The controller presets. The profile's copy assignment moves them as one record.
struct s_player_profile_controls
{
    s_player_profile_controls() :
        button_preset(_button_preset_standard),
        joystick_preset(_joystick_preset_standard),
        look_sensitivity(0)
    {
    }

    e_button_presets button_preset;
    e_joystick_presets joystick_preset;
    int look_sensitivity;
};

// The start menu camera settings: horizontal inversion, panning, look sensitivity, speed and
// thrust. initialize_to_default_settings clears them with one memset.
struct s_player_profile_camera_settings
{
    int attached_horizontal;
    int panning;
    int look_sensitivity;
    int flying_movement;
    int flying_thrust;
};

class c_player_profile_interface { public:
    // bits of c_player_profile_interface::m_flags
    enum
    {
        _look_inverted_bit = 0,
        _flight_stick_aircraft_controls_bit,
        _auto_center_look_bit,
        _crouch_lock_bit,
        _voice_female_bit,
        _settings_need_written_bit,
        _settings_need_retrieval_bit,
        _settings_need_propagated_bit,
        _settings_io_busy_bit,
        _title_specific_settings_previously_retrieved_bit,
        _settings_unsafe_to_save_bit
    };

    c_player_profile_interface();

    unsigned int m_flags;
    long m_settings_read_retry_count;
    long m_next_settings_read_retry_time_milliseconds;
    int m_controller_index;
    unsigned char m_achievements_report_as_obtained;
    s_player_profile_controls m_controls;
    s_player_profile_camera_settings m_camera;
    s_player_profile_campaign m_campaign;
    s_player_profile_last_played m_multiplayer;
    s_player_profile_customization m_appearance;
    s_player_profile_voice_settings voice;
    // TU2 (12070): two values saved after the per-playlist ranks (XPROFILE_TITLE_SPECIFIC2 0x108/0x10c).
    long last_shown_popup_message_index_halo3;
    long last_shown_popup_message_index_halo3_blue;
    bool film_auto_save_campaign;   // TU2 0x218; the name keeps the TU0 offset
    bool film_auto_save_multiplayer;
    bool film_auto_save_editor;
    long m_gamer_region;
    long m_gamer_zone;
    s_player_training_profile_data m_training_data;
    c_string_verify_task m_string_verify_task;

    void set_controller_look_inverted(bool invert, bool set_by_user);
    void set_controller_crouch_lock_enabled(bool crouch_lock, bool set_by_user);
    void set_controller_auto_center_look(bool auto_center, bool set_by_user);
    void set_female_voice_enabled(bool female, bool set_by_user);
    void set_button_preset(e_button_presets preset, bool set_by_user);
    void set_joystick_preset(e_joystick_presets preset, bool set_by_user);
    void set_campaign_difficulty(e_campaign_difficulty_level difficulty, bool set_by_user);
    void set_spartan_program_best_milestone(e_experience_milestone setting, bool set_by_user);
    void set_primary_change_color(e_player_color_index color, bool set_by_user);
    void set_secondary_change_color(e_player_color_index color, bool set_by_user);
    void set_tertiary_change_color(e_player_color_index color, bool set_by_user);
    void set_service_tag_failed_verification(bool failed, bool set_by_user);
    void set_training_data(const s_player_training_profile_data *training_data, bool set_by_user);
    __forceinline void dirty_or_from_gamercard(bool force) { dirty_or(force); }
    void propagate_settings();
    void update(e_controller_index controller_index);
    long get_total_achievement_points() const;
    // TU2 (12070): also takes the model, region and permutation being checked (see the default case).
    bool get_unlockable_unlocked(long unlockable_name, long model_choice, long area_index, char model_area_selection) const;
    // match: 0x495028: existing inline twin of the placed out-of-line getter.
    __forceinline bool get_map_completed_at_difficulty_level_inline(long table, long level, e_campaign_difficulty_level difficulty) const
    {
        bool result = false;
        if ((level == -1 || level >= 0 && level < sizeof(m_campaign.map_difficulties_completed[table])) && difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count)
            result = level != -1 ? (m_campaign.map_difficulties_completed[table][level] & (1 << difficulty)) != 0 : false;
        return result;
    }
    __forceinline long get_skulls_found_count() const
    {
        long count = 0;
        long primary = m_campaign.awarded_primary_skull_bitvector;
        long secondary = m_campaign.awarded_secondary_skull_bitvector;
        for (long skull = 0; skull < 32; skull++) {
            if (primary & (1 << skull))
                count++;
            if (secondary & (1 << skull))
                count++;
        }
        return count;
    }

    bool get_controller_look_inverted() const { return (m_flags & FLAG(_look_inverted_bit)) != 0; }
    bool get_controller_auto_center_look() const { return (m_flags & FLAG(_auto_center_look_bit)) != 0; }
    bool get_controller_crouch_lock_enabled() const { return (m_flags & FLAG(_crouch_lock_bit)) != 0; }
    bool get_female_voice_enabled() const { return (m_flags & FLAG(_voice_female_bit)) != 0; }
    // match: 0x222868: player_control inlines this; a direct controls read swaps the operands of its fmuls at +0x5d8.
    e_button_presets get_button_preset() const
    {
        const s_player_profile_controls *profile_controls = &m_controls;
        return profile_controls->button_preset;
    }
    e_joystick_presets get_joystick_preset() const { return m_controls.joystick_preset; }
    e_campaign_difficulty_level get_campaign_difficulty() const { return m_campaign.current_difficulty; }
    e_experience_milestone get_spartan_program_best_milestone() const { return m_multiplayer.spartan_program_best_milestone; }
    e_player_color_index get_primary_change_color() const { return m_appearance.primary_change_color; }
    e_player_color_index get_secondary_change_color() const { return m_appearance.secondary_change_color; }
    e_player_color_index get_tertiary_change_color() const { return m_appearance.tertiary_change_color; }
    bool get_service_tag_failed_verification() const { return m_appearance.service_tag_failed_verification; }
    bool get_controller_flight_stick_aircraft_controls() const { return (m_flags & FLAG(_flight_stick_aircraft_controls_bit)) != 0; }
    e_controller_index get_controller_index() const { return (e_controller_index)m_controller_index; }
    short get_last_campaign_played_absolute_index() const { return m_campaign.last_campaign_played_absolute_index; }
    short get_last_campaign_map_played_absolute_index() const { return m_campaign.last_campaign_map_played_absolute_index; }
    unsigned short get_last_network_game_hopper_played() const { return m_multiplayer.last_hopper_identifier; }
    void set_last_campaign_played_time(e_campaign_game_mode campaign_game_mode, unsigned __int64 last_campaign_played_time, bool set_by_user)
    {
        if (campaign_game_mode >= 0 && campaign_game_mode < sizeof(m_campaign.last_campaign_played_time) / sizeof(m_campaign.last_campaign_played_time[0]))
        {
            dirty_or(set_by_user && m_campaign.last_campaign_played_time[campaign_game_mode] != get_last_campaign_played_time(campaign_game_mode));
            m_campaign.last_campaign_played_time[campaign_game_mode] = last_campaign_played_time;
        }
    }
    unsigned __int64 get_last_campaign_played_time(e_campaign_game_mode campaign_game_mode) const { return m_campaign.last_campaign_played_time[campaign_game_mode]; }
    __forceinline bool player_campaign_progress_test_map(short map_index) const
    {
        bool enabled = false;
        if (map_index >= 0 && map_index < 32)
            enabled = ((1 << (map_index & 31)) & m_campaign.map_flags[map_index >> 5]) != 0;
        return enabled;
    }
    // match: 0x4bd5c8: inline twin of the placed out-of-line getter (difficulty unchecked).
    __forceinline bool player_campaign_progress_test_insertion_point_inline(short map, long insertion_point) const
    {
        bool reached = false;
        if (map >= 0 && map < 32)
        {
            long bit = map * 4 + insertion_point;
            reached = (m_campaign.insertion_point_flags[bit >> 5] & (1 << (bit & 31))) != 0;
        }
        return reached;
    }
    __forceinline void get_last_variant_played(long *game_engine, long *checksum) const
    {
        if (game_engine && checksum)
        {
            *game_engine = m_multiplayer.last_variant_type;
            *checksum = m_multiplayer.last_variant_checksum;
        }
    }
    __forceinline long get_player_model_choice() const
    {
        long choice = m_appearance.player_model_choice;
        if ((unsigned long)choice >= k_player_model_choice_count)
            choice = _player_model_choice_spartan;
        return choice;
    }
    // match: 0x4bd5c8: inline twin of the placed out-of-line getter (no tag lookup).
    __forceinline long get_model_customization_selection_inline(long model, long part) const
    {
        if (model >= 0 && (unsigned long)model < 2 && part >= 0 && (unsigned long)part < 4)
            return m_appearance.model_area_selections[model][part];
        else
            return 0;
    }
    const wchar_t *get_desired_service_tag() const { return m_appearance.desired_service_tag; }
    const wchar_t *get_service_tag_validated() const { return m_appearance.service_tag; }
    short get_campaign_terminal_read_level1_bitvector() const { return m_campaign.terminals_read_level1_bitvector; }
    short get_campaign_terminal_read_level2_bitvector() const { return m_campaign.terminals_read_level2_bitvector; }
    bool get_async_io_busy() const { return (m_flags & FLAG(_settings_io_busy_bit)) != 0; }
    bool get_unsafe_to_save() const { return (m_flags & FLAG(_settings_unsafe_to_save_bit)) != 0; }
    bool get_title_specific_settings_previously_retrieved() const { return (m_flags & FLAG(_title_specific_settings_previously_retrieved_bit)) != 0; }
    void mark_for_update_from_storage() { m_flags |= FLAG(_settings_need_retrieval_bit); }
    __forceinline void synchronization_with_storage_complete()
    {
        m_flags &= ~FLAG(_settings_need_written_bit);
        m_flags &= ~FLAG(_settings_need_retrieval_bit);
        m_flags &= ~FLAG(_settings_io_busy_bit);
    }
    void set_async_io_busy(bool busy) { if (busy) m_flags |= FLAG(_settings_io_busy_bit); else m_flags &= ~FLAG(_settings_io_busy_bit); }
    void set_unsafe_to_save(bool unsafe) { if (unsafe) m_flags |= FLAG(_settings_unsafe_to_save_bit); else m_flags &= ~FLAG(_settings_unsafe_to_save_bit); }
    void set_title_specific_settings_previously_retrieved(bool retrieved) { if (retrieved) m_flags |= FLAG(_title_specific_settings_previously_retrieved_bit); else m_flags &= ~FLAG(_title_specific_settings_previously_retrieved_bit); }
    void set_controller_flight_stick_aircraft_controls(bool aircraft_controls, bool set_by_user)
    {
        dirty_or(set_by_user && aircraft_controls != get_controller_flight_stick_aircraft_controls());
        if (aircraft_controls)
            m_flags |= FLAG(_flight_stick_aircraft_controls_bit);
        else
            m_flags &= ~FLAG(_flight_stick_aircraft_controls_bit);
    }
    void set_last_campaign_played_absolute_index(short absolute_campaign_index, bool set_by_user)
    {
        dirty_or(set_by_user && absolute_campaign_index != m_campaign.last_campaign_played_absolute_index);
        m_campaign.last_campaign_played_absolute_index = absolute_campaign_index;
    }
    void set_last_network_game_hopper_played(short hopper_identifier, bool set_by_user)
    {
        dirty_or(set_by_user && hopper_identifier != m_multiplayer.last_hopper_identifier);
        m_multiplayer.last_hopper_identifier = hopper_identifier;
    }
    void set_last_variant_played(long game_engine, long checksum, bool set_by_user)
    {
        if (game_engine >= 0 && game_engine < 11) {
            dirty_or(set_by_user && game_engine != m_multiplayer.last_variant_type || checksum != m_multiplayer.last_variant_checksum);
            m_multiplayer.last_variant_type = game_engine;
            m_multiplayer.last_variant_checksum = checksum;
        }
    }
    void set_last_custom_multiplayer_map_played(long map, bool set_by_user)
    {
        if (map == -1 || map >= 0) {
            dirty_or(set_by_user && map != m_multiplayer.last_custom_multiplayer_map_played);
            m_multiplayer.last_custom_multiplayer_map_played = map;
        }
    }
    void set_voice_mask(int mask, bool set_by_user)
    {
        dirty_or(set_by_user && mask != voice.voice_mask);
        voice.voice_mask = mask;
    }
    // match: 0x4957c0,0x4bf678: these shared setters must inline into their callers.
    __forceinline void set_film_auto_save_campaign(bool value, bool dirty)
    {
        dirty_or(dirty && value != film_auto_save_campaign);
        film_auto_save_campaign = value;
    }
    // match: 0x4957c0,0x4bf678: these shared setters must inline into their callers.
    __forceinline void set_film_auto_save_multiplayer(bool value, bool dirty)
    {
        dirty_or(dirty && value != film_auto_save_multiplayer);
        film_auto_save_multiplayer = value;
    }
    // match: 0x4957c0,0x4bf678: these shared setters must inline into their callers.
    __forceinline void set_film_auto_save_editor(bool value, bool dirty)
    {
        dirty_or(dirty && value != film_auto_save_editor);
        film_auto_save_editor = value;
    }
    void player_campaign_progress_set_insertion_point(short map_index, short insertion_point_index, bool reached, bool set_by_user);
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_button_preset_inline(e_button_presets value, bool dirty)
    {
        if (value < k_button_presets_count) {
            dirty_or(dirty && value != m_controls.button_preset);
            m_controls.button_preset = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_joystick_preset_inline(e_joystick_presets value, bool dirty)
    {
        if (value < k_joystick_presets_count) {
            dirty_or(dirty && value != m_controls.joystick_preset);
            m_controls.joystick_preset = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_look_sensitivity_inline(e_look_sensitivity value, bool dirty)
    {
        if (value < k_number_of_look_sensitivity_settings) {
            dirty_or(dirty && value != m_controls.look_sensitivity);
            m_controls.look_sensitivity = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_camera_attached_horizontal_inline(int value, bool dirty)
    {
        if (value < k_number_of_camera_attached_horizontal_settings) {
            dirty_or(dirty && value != m_camera.attached_horizontal);
            m_camera.attached_horizontal = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_camera_panning_inline(int value, bool dirty)
    {
        if (value < k_number_of_camera_panning_settings) {
            dirty_or(dirty && value != m_camera.panning);
            m_camera.panning = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_camera_look_sensitivity_inline(int value, bool dirty)
    {
        if (value < k_number_of_camera_look_sensitivity_settings) {
            dirty_or(dirty && value != m_camera.look_sensitivity);
            m_camera.look_sensitivity = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_camera_flying_movement_inline(int value, bool dirty)
    {
        if (value < k_number_of_camera_flying_movement_settings) {
            dirty_or(dirty && value != m_camera.flying_movement);
            m_camera.flying_movement = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_camera_flying_thrust_inline(int value, bool dirty)
    {
        if (value < k_number_of_camera_flying_thrust_settings) {
            dirty_or(dirty && value != m_camera.flying_thrust);
            m_camera.flying_thrust = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_campaign_difficulty_inline(e_campaign_difficulty_level value, bool dirty)
    {
        if (value < k_campaign_difficulty_levels_count) {
            dirty_or(dirty && value != m_campaign.current_difficulty);
            m_campaign.current_difficulty = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_primary_change_color_inline(e_player_color_index value, bool dirty)
    {
        if (value < 32) {
            dirty_or(dirty && value != m_appearance.primary_change_color);
            m_appearance.primary_change_color = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_secondary_change_color_inline(e_player_color_index value, bool dirty)
    {
        if (value < 32) {
            dirty_or(dirty && value != m_appearance.secondary_change_color);
            m_appearance.secondary_change_color = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_tertiary_change_color_inline(e_player_color_index value, bool dirty)
    {
        if (value < 32) {
            dirty_or(dirty && value != m_appearance.tertiary_change_color);
            m_appearance.tertiary_change_color = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_voice_mute_setting_inline(e_voice_mute_setting value, bool dirty)
    {
        if (value < k_voice_mute_setting_count) {
            dirty_or(dirty && value != voice.mute_setting);
            voice.mute_setting = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_voice_output_setting_inline(e_voice_output_setting value, bool dirty)
    {
        if (value < k_voice_output_setting_count) {
            dirty_or(dirty && value != voice.output_setting);
            voice.output_setting = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_voice_matchmaking_setting_inline(int value, bool dirty)
    {
        if (value < k_voice_matchmaking_setting_count) {
            dirty_or(dirty && value != voice.matchmaking_setting);
            voice.matchmaking_setting = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_spartan_program_best_milestone_inline(e_experience_milestone value, bool dirty)
    {
        if (value < k_experience_milestone_count) {
            dirty_or(dirty && value != m_multiplayer.spartan_program_best_milestone);
            m_multiplayer.spartan_program_best_milestone = value;
        }
    }
    // match: 0x4957c0: existing inline twin of a placed out-of-line setter.
    __forceinline void set_player_model_choice_inline(e_player_model_choice choice, bool dirty)
    {
        if (choice != _player_model_choice_spartan && choice != _player_model_choice_elite) {
            return;
        }
        unsigned int mode = m_appearance.player_model_choice;
        if (k_player_model_choice_count <= mode) {
            mode = _player_model_choice_spartan;
        }
        dirty_or(dirty && choice != mode);
        m_appearance.player_model_choice = choice;
    }

    void set_look_sensitivity(e_look_sensitivity sensitivity, bool set_by_user);
    void set_camera_attached_horizontal(int value, bool set_by_user);
    void set_camera_panning(int value, bool set_by_user);
    void set_camera_look_sensitivity(int value, bool set_by_user);
    void set_camera_flying_movement(int value, bool set_by_user);
    void set_camera_flying_thrust(int value, bool set_by_user);
    bool player_campaign_progress_test_insertion_point(short map_index, short insertion_point_index) const;
    bool get_map_completed_at_difficulty_level(long campaign_game_mode, long absolute_map_index, e_campaign_difficulty_level difficulty) const;
    void set_map_completed_at_difficulty_level(long campaign_game_mode, long absolute_map_index, e_campaign_difficulty_level difficulty, bool complete, bool set_by_user);
    void player_campaign_progress_set_map(short map_index, bool enabled, bool set_by_user);
    void set_campaign_terminal_read_level1_bitvector(short level1_bitvector, bool set_by_user);
    void set_campaign_terminal_read_level2_bitvector(short level2_bitvector, bool set_by_user);
    void set_voice_mute_setting(e_voice_mute_setting setting, bool set_by_user);
    void set_voice_output_setting(e_voice_output_setting setting, bool set_by_user);
    void set_spartan_program_best_rank(long hopper_index, short hopper_id, long best_rank, bool set_by_user);
    __forceinline void set_last_shown_popup_message_index_halo3(long value, bool dirty) { dirty_or(dirty && value != last_shown_popup_message_index_halo3); last_shown_popup_message_index_halo3 = value; }
    __forceinline void set_last_shown_popup_message_index_halo3_blue(long value, bool dirty) { dirty_or(dirty && value != last_shown_popup_message_index_halo3_blue); last_shown_popup_message_index_halo3_blue = value; }
    void set_voice_matchmaking_setting(int setting, bool set_by_user);
    void set_last_campaign_map_played_absolute_index(short absolute_map_index, bool set_by_user);
    void set_player_model_choice(e_player_model_choice player_model_choice, bool set_by_user);
    void set_emblem_info(const s_emblem_info *emblem_info, bool set_by_user);
    s_emblem_info get_emblem_info() const { return m_appearance.emblem_info; }
    void get_player_appearance(s_player_appearance *player_appearance);
    char get_model_customization_selection(e_player_model_choice player_model_choice, long area_index) const;
    void set_model_customization_selection(e_player_model_choice player_model_choice, long area_index, char selection_index, bool set_by_user);
    static bool is_service_tag_validly_formatted(const wchar_t *value);

    void set_desired_service_tag(const wchar_t *value, bool set_by_user);
    void set_service_tag_validated(const wchar_t *value, bool set_by_user);

private:
    friend struct c_controller_interface;
    friend void campaign_metagame_award_secondary_skull(long object_index, short skull);
    friend void campaign_metagame_award_primary_skull(long object_index, short skull);
    friend void saved_game_files_write_saved_game_state(const game_state_header *header, long header_size, const void *buffer, long buffer_size);
    static void generate_random_service_tag(wchar_t *const service_tag_buffer);
    void initialize_to_default_settings();
    void update_service_tag();
    void dirty_or(bool force);
};

typedef char player_profile_size_check[(sizeof(void *) != 4 || ((sizeof(c_player_profile_interface) == 0xa88) )) ? 1 : -1];
// 32-bit only: on 64-bit the task's vtable pointer aligns it to 0x248.
typedef char player_profile_verify_task_offset_check[(sizeof(void *) != 4 || ((offsetof(c_player_profile_interface, m_string_verify_task) == 0x244))) ? 1 : -1];
typedef char player_m_settings_read_retry_count_offset[(offsetof(c_player_profile_interface, m_settings_read_retry_count) == 0x4) ? 1 : -1];
typedef char player_m_next_settings_read_retry_time_milliseconds_offset[(offsetof(c_player_profile_interface, m_next_settings_read_retry_time_milliseconds) == 0x8) ? 1 : -1];
typedef char player_profile_map_unlocked_offset[(offsetof(c_player_profile_interface, m_campaign.map_flags) == 0x9c) ? 1 : -1];
typedef char player_profile_custom_map_offset[(offsetof(c_player_profile_interface, m_multiplayer.last_custom_multiplayer_map_played) == 0xb4) ? 1 : -1];
typedef char player_profile_voice_output_offset[(offsetof(c_player_profile_interface, voice.mute_setting) == 0x1f8) ? 1 : -1];
typedef char player_profile_m_gamer_region_offset[(offsetof(c_player_profile_interface, m_gamer_region) == 0x21c) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/c_player_profile.cpp that other units call.

extern "C" void player_profile_set_global_value(long value);

typedef char player_profile_xbox_voice_output_offset[(offsetof(c_player_profile_interface, voice.guide_voice_through_speakers) == 0x208) ? 1 : -1];
typedef char player_profile_guide_voice_muted_offset[(offsetof(c_player_profile_interface, voice.guide_voice_muted) == 0x20c) ? 1 : -1];
typedef char player_profile_following_settings_offset[(offsetof(c_player_profile_interface, film_auto_save_campaign) == 0x218) ? 1 : -1];
typedef char player_profile_hopper_ranks_offset[(offsetof(c_player_profile_interface, m_multiplayer.spartan_program_best_rank) == 0xc4) ? 1 : -1];
typedef char player_profile_m_appearance_offset[(offsetof(c_player_profile_interface, m_appearance) == 0x1c4) ? 1 : -1];
typedef char player_profile_unknown_setting_210_offset[(offsetof(c_player_profile_interface, last_shown_popup_message_index_halo3) == 0x210) ? 1 : -1];
typedef char player_profile_m_training_data_offset[(offsetof(c_player_profile_interface, m_training_data) == 0x224) ? 1 : -1];

#endif // INTERFACE_C_PLAYER_PROFILE_H
