// interfacelibxbox/gui_screen_carnage_report.obj: from the records 0x2477e0 0x4d6c50 0x4d71d8 0x4d7588 0x4d7b28 0x4d7ba0 0x4d7ee8 0x4d7f58 0x4d8220 0x4d8460 0x4d87e8 0x4d8898 0x4d8920 0x4d89d8 0x4d8ac0 0x4d8b78 0x4d8c10 0x4d8d38 0x4f4a08 0x4f4b48 0x4f4d68 0x4f4ed8 0x4f53c8 0x4f5750 0x4f5800 0x4f5898 0x4f58a0 0x4f58f8 0x4f5a70 0x4f5b00 0x4f5c20 0x4f5cc0 0x4f5cd0 0x4f5d28 0x4f5f10 0x4f5f50 0x4f6088 0x4f6140 0x4f61e8 0x4f61f8 0x4f6400 0x4f6800 0x50ac68
#include "objects/object_change_color_types.h"
#include "interface/gui_render_data_size_types.h"
#include "ai/ai_math_constants.h"
#include "memory/tls_globals.h"
#include "interface/user_interface_matchmaking_progress.h"
#include "game/game_results_storage_types.h"
// @flags /TP /O2 /Oc
#include "game/campaign_metagame_globals.h"
#include "game/game_engine_display.h"
#include "interface/user_interface_time.h"
#include "game/game_results_medal_info.h"
#include "interface/gui_screen_widget_text.h"
#include "interface/gui_screens/player_select/gui_player_select_screen_widget.h"
#include "cseries/long_sort.h"
#include "memory/tls_data_arrays.h"
#include "scenario/scenario.h"
#include "math/real_math.h"
#include "math/real_math_types.h"
#include "interface/custom_map_image_types.h"
#include <stddef.h>
#include "memory/data_types.h"
#include "memory/datum_index.h"
#include "main/levels_globals.h"
#include "tag_files/tag_types.h"
#include "interface/gui_widget_types.h"
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "game/game_results_team_statistics_types.h"
#include "game/game_results_team_data_types.h"
// @address 0x4f0be8 ?get_current_page_name@c_gui_screen_carnage_report@@QAAJXZ
#include <stdlib.h>
#include <string.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "ai/ai_reference_frame.h"
#include "interface/user_interface_networking.h"
#include "interface/user_interface_utilities.h"
#include "networking/logic/network_life_cycle.h"
#include "ai/ai_script.h"
#include "interface/user_interface_session_dependencies.h"
#include "game/game_engine.h"
#include "game/game_results.h"
#include "main/levels.h"
#include "game/campaign_metagame.h"
#include "interface/gui_screens/carnage_report/gui_screen_carnage_report.h"
#include "tag_files/string_ids.h"
#include "memory/data.h"
#include "game/player_types.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_bitmap_widget.h"
#include "scenario/scenario_tag.h"
#include "interface/user_interface_sound_effect_types.h"
#include "interface/list_widget_definition.h"
#include "interface/gui_model_widget_types.h"
#include "interface/gui_animation_transform.h"
#include "interface/core_widget_definition.h"
#include "interface/c_gui_text_widget.h"
#include "interface/c_gui_group_widget.h"
#include "game/player_identifier_types.h"
#include "ai/ai_point3d.h"
#include "game/game_types.h"
#include "interface/user_interface_shared_globals.h"
#include "game/game_results_damage_statistic_types.h"
#include "game/game_results_damage_type_description_types.h"
#include "saved_games/saved_game_files_context_types.h"
#include "game/game_results_player_vs_player_statistic_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/game_results_statistic_shared_types.h"
#include "interface/ui_allocation_marker_types.h"
#include "networking/online/online_guide_xenon.h"
#include "interface/user_interface_allocation.h"
#include "game/game_results_statistics_types.h"
#include "game/game_options.h"
#include "ai/ai_script_dialogue.h"
#include "interface/gui_screens/player_select/player_select_screen_message.h"
#include "interface/gui_custom_bitmap_widget.h"
#include <new>

#include "interface/gui_screen_carnage_report_externs.h"
class c_gui_data;
class c_game_results;
class c_gui_selected_item;

#include "interface/gui_data.h"
struct s_group_widget_definition;
struct s_button_key_definition;
struct s_model_widget_block;
class c_font_cache_base;
class c_gui_button_key_widget;
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/c_gui_screen_widget.h"


#include "interface/c_gui_list_item_widget.h"







#include "game/game_results_types.h"
typedef char carnage_player_data_size[(sizeof(s_game_results_player_data) == 0x130) ? 1 : -1];
typedef char carnage_player_score_offset[(offsetof(s_game_results_player_data, score) == 0x12c) ? 1 : -1];

#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"


#include "saved_games/saved_game_files_globals.h"

#include "game/game_globals_storage.h"
#include "interface/user_interface_timespan_format_types.h"
#include "game/game_simulation_types.h"



class c_gui_campaign_results_data : public c_gui_ordered_data {
public:
    c_gui_campaign_results_data()
    {
        for (short i = 0; i < 4; i++)
            m_element_to_player[i] = -1;
    }
    virtual bool initialize(long name);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);

    long m_element_to_player[4];
    short m_player_count;

protected:
    virtual long get_current_item_count_internal();
};




// Picks the nearest points of the scenario point set, plays mission dialogue there,
// and returns the longest duration in ticks.



#include "ai/cs_scenario_definitions.h"
struct carnage_report_sort_entry { short index; short priority; };

static __forceinline bool carnage_results_finalized()
{
    const c_game_results *results = &g_current_game_results;
    return results->initialized && results->finalized;
}
static __forceinline const c_game_results *carnage_results_final()
{
    const c_game_results *results = 0;
    if (carnage_results_finalized())
        results = &g_current_game_results;
    return results;
}
static __forceinline const c_game_results *carnage_final_game_results()
{
    const c_game_results *result = 0;
    const c_game_results *final_results = carnage_results_final();
    if (final_results && final_results->finished)
        result = final_results;
    return result;
}
extern "C" {
// @address 0x80b964 g_pgcr_sort_game_results
}
// @address 0x258420 carnage_report_compare_teams_by_place
int carnage_report_compare_teams_by_place(const void *a, const void *b)
{
    long team_index_a = *(const long *)a;
    long team_index_b = *(const long *)b;
    const s_game_results_team_data *team_a = &g_pgcr_sort_game_results->teams.team[team_index_a];
    const s_game_results_team_data *team_b = &g_pgcr_sort_game_results->teams.team[team_index_b];
    int result = 0;
    if (team_a->standing < team_b->standing)
        result = -1;
    else if (team_a->standing > team_b->standing)
        result = 1;
    return result;
}

typedef bool (*t_magic_string_callback)(void *context, wchar_t *output, long capacity);
extern "C" {









}

// @address 0x4ef0d8 ?initialize@c_gui_screen_carnage_report@@UAAXXZ
void c_gui_screen_carnage_report::initialize()
{
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<current-page-name", this, parse_xml_current_page_name));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<rematch-timer", this, parse_xml_rematch_timer));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<game-variant", this, parse_xml_game_variant));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<map-name", this, parse_xml_map_name));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<mvp", this, parse_xml_most_valuable_player));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<save-film-reminder", this, parse_xml_save_film_reminder));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<lobby-campaign-level", this, parse_xml_level));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<lobby-campaign-difficulty", this, parse_xml_difficulty));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<time-completed", this, parse_xml_time_completed));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<difficulty-complete", this, parse_xml_difficulty));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<number-of-skulls", this, parse_xml_skulls));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<difficulty-multiplier-value", this, parse_xml_difficulty_multiplier));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<skulls-multiplier-value", this, parse_xml_skulls_multiplier));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<subtotal-value", this, parse_xml_subtotal));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<time-bonus-value", this, parse_xml_time_bonus));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<total-multipliers-value", this, parse_xml_total_multipliers));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<total-score-value", this, parse_xml_total_score));
}

extern "C" {
// @address 0x57d48 ??_7c_gui_game_results_data@@6B@
// @address 0x57dc0 ??_7c_gui_game_results_team_data@@6B@
// @address 0x57e30 ??_7c_gui_top_medals_data@@6B@
// @address 0x57ea0 ??_7c_gui_campaign_results_data@@6B@
}

static __forceinline void carnage_ui_track_delete(c_gui_data *object)
{
    object->~c_gui_data();
    user_interface_free(object);
}

static __forceinline void carnage_add_or_delete(c_gui_screen_carnage_report *screen, c_gui_data *datasource, long name)
{
    if (datasource->initialize(name))
        screen->m_datasource[screen->m_datasource_count++] = datasource;
    else
        carnage_ui_track_delete(datasource);
}

// @address 0x4ef660 ?initialize_datasource@c_gui_screen_carnage_report@@UAAXXZ
void c_gui_screen_carnage_report::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    if (m_mode == _mode_multiplayer)
    {
        c_gui_data *game_results = new(0, 0, _ui_allocation_marker_dummy) c_gui_game_results_data();
        if (game_results)
            carnage_add_or_delete(this, game_results, _string_id_gui__player_list);
        c_gui_data *team_results = new(0, 0, _ui_allocation_marker_dummy) c_gui_game_results_team_data();
        if (team_results)
            carnage_add_or_delete(this, team_results, _string_id_gui__teams_list);
        c_gui_data *top_medals = new(0, 0, _ui_allocation_marker_dummy) c_gui_top_medals_data();
        if (top_medals)
            carnage_add_or_delete(this, top_medals, _string_id_gui__top_medals);
    }
    else if (m_mode == _mode_campaign)
    {
        c_gui_data *subtitle = new(0, 0, _ui_allocation_marker_dummy) c_gui_campaign_results_data();
        if (subtitle)
            carnage_add_or_delete(this, subtitle, _string_id_gui__player_list);
    }
    setup_pages(carnage_final_game_results());
    c_gui_data *data = find_data(_string_id_gui__page, 0);
    if (data)
        m_current_page_element_handle = data->get_first_element_handle();
}

// @address 0x4f0358 ?setup_pages@c_gui_screen_carnage_report@@IAAXPBVc_game_results@@@Z
void c_gui_screen_carnage_report::setup_pages(const c_game_results *game_results)
{
    c_gui_data *pages = find_data(_string_id_gui__page, 0);
    if (pages) {
        struct s_engine_page { long type; long name; };
        s_engine_page engine_pages[9] = {
            {_game_engine_type_ctf, _string_id_gui__page_objectives_ctf},
            {_game_engine_type_slayer, _string_id_gui__page_objectives_slayer},
            {_game_engine_type_oddball, _string_id_gui__page_objectives_oddball},
            {_game_engine_type_king, _string_id_gui__page_objectives_koth},
            {_game_engine_type_vip, _string_id_gui__page_objectives_vip},
            {_game_engine_type_territories, _string_id_gui__page_objectives_territories},
            {_game_engine_type_assault, _string_id_gui__page_objectives_assault},
            {_game_engine_type_infection, _string_id_gui__page_objectives_infection},
            {_game_engine_type_juggernaut, _string_id_gui__page_objectives_juggernaut}
        };
        long team_pages[4] = {
            _string_id_gui__page_results, _string_id_gui__page_carnage,
            _string_id_gui__page_killbreakdown, _string_id_gui__page_fieldstats
        };
        long player_pages[5] = {
            _string_id_gui__campaign_results, _string_id_gui__campaign_carnage,
            _string_id_gui__campaign_enemies, _string_id_gui__campaign_vehicles,
            _string_id_gui__campaign_field_stats
        };
        if (m_mode == _mode_multiplayer) {
            long game_engine = _game_engine_type_slayer;
            if (game_results)
                game_engine = game_results->game_variant.get_game_engine_index();
            pages->clear_disabled_elements();
            for (unsigned long index = 0; index < 9; ++index) {
                if (engine_pages[index].type != game_engine)
                    pages->set_disabled_element(_string_id_global__name, engine_pages[index].name);
            }
            for (short index = 0; (unsigned short)index < 5; ++index)
                pages->set_disabled_element(_string_id_global__name, player_pages[index]);
        } else if (m_mode == _mode_campaign) {
            for (short index = 0; (unsigned short)index < 9; ++index)
                pages->set_disabled_element(_string_id_global__name, engine_pages[index].name);
            for (short index = 0; (unsigned short)index < 4; ++index)
                pages->set_disabled_element(_string_id_global__name, team_pages[index]);
        }
    }
}

long c_gui_screen_carnage_report::get_current_page_name()
{
    long result = -1;
    long data_count = this->m_datasource_count;
    long index = 0;
    if (data_count > 0) {
        do {
            c_gui_data *candidate = this->m_datasource[index];
            if (candidate->m_name == _string_id_gui__page) {
                c_gui_data *data = this->m_datasource[index];
                if (data != 0) {
                    long value;
                    if (data->get_string_id_value(this->m_current_page_element_handle, _string_id_global__name, &value))
                        result = value;
                }
                break;
            }
            index++;
        } while (index < data_count);
    }
    return result;
}

// @address 0x4f0c98 ?parse_xml_current_page_name@@YA_NPAXPA_WJ@Z
bool parse_xml_current_page_name(void *context, wchar_t *buffer, long buffer_length)
{
    c_gui_screen_carnage_report *screen = (c_gui_screen_carnage_report *)context;
    bool result = false;
    c_static_wchar_string<1024> string;
    if (screen->get_string_by_string_id(screen->get_current_page_name(), &string)) {
        string.copy_to(buffer, buffer_length);
        result = true;
    }
    return result;
}


// @address 0x4f0d20 ?parse_xml_rematch_timer@@YA_NPAXPA_WJ@Z
bool parse_xml_rematch_timer(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    if (network_life_cycle_in_matchmaking()) {
        s_life_cycle_matchmaking_progress progress;
        network_life_cycle_get_matchmaking_progress(&progress);
        g_user_interface_matchmaking_progress = progress;
        if (progress.type == _life_cycle_matchmaking_progress_post_match && progress.countdown_started) {
            c_static_wchar_string<1024> string;
            long seconds = progress.countdown_timer - 1 > 0 ? progress.countdown_timer - 1 : 0;
            string.print(L"%02d", seconds);
            string.copy_to(buffer, buffer_length);
            result = true;
        }
    }
    return result;
}
// @address 0x4f0dd8 ?parse_xml_game_variant@@YA_NPAXPA_WJ@Z
bool parse_xml_game_variant(void *context, wchar_t *output_buffer, long buffer_length)
{
    int game_engine_type;
    unsigned char results_finalized;
    const c_game_results *finalized_game_results;
    bool parse_succeeded;
    unsigned int copy_length;
    int game_variant[156];
    int multiplayer_string[514];
    finalized_game_results = 0;
    results_finalized = g_current_game_results.initialized && g_current_game_results.finalized;
    if (results_finalized) {
        if (g_current_game_results.finished)
            finalized_game_results = &g_current_game_results;
    }
    parse_succeeded = false;
    if (finalized_game_results != 0) {
        game_variant[0] = 0;
        memset(&game_variant[1], 0, sizeof(game_variant) - 4 * sizeof(int));
        memset(&game_variant[1], 0, sizeof(game_variant) - 4 * sizeof(int));
        game_engine_type = finalized_game_results->game_variant.m_game_engine_index;
        *(unsigned short *)multiplayer_string = 0;
        build_default_game_variant((c_game_variant *)game_variant, (e_game_engine_type)game_engine_type);
        typedef void ***t_dispatch_table;
#if defined(__clang__)
        // Slot 0 is get_game_engine_name_string_id, which takes the variant in ECX on x86.
        typedef long (__thiscall *t_get_game_engine_name_string_id)(int *);
#else
        typedef long (*t_get_game_engine_name_string_id)(int *);
#endif
        int *storage = &game_variant[1];
        void **functions = *(t_dispatch_table)storage;
        game_engine_get_multiplayer_string(((t_get_game_engine_name_string_id)functions[0])(storage),
            (c_static_wchar_string_1024 *)multiplayer_string);
        copy_length = buffer_length;
        if ((unsigned long)buffer_length > 0x400)
            copy_length = 0x400;
        ustrnzcpy(output_buffer, (const wchar_t *)multiplayer_string, copy_length);
        parse_succeeded = true;
    }
    return parse_succeeded;
}


// @address 0x4f0ec0 parse_xml_map_name
extern "C" bool parse_xml_map_name(void *context, wchar_t *buffer, long buffer_length)
{
    const c_game_results *results = carnage_final_game_results();
    bool result = false;
    if (results) {
        s_level_datum level;
        if (levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, results->map_id, &level)) {
            ustrnzcpy(buffer, level.name, buffer_length);
            result = true;
        }
    }
    return result;
}

// @address 0x4f0f78 parse_xml_most_valuable_player
extern "C" bool parse_xml_most_valuable_player(void *context, wchar_t *buffer, long buffer_length)
{
    c_gui_screen_carnage_report *screen = (c_gui_screen_carnage_report *)context;
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    if (results && screen->m_mvp_index != -1 && results->players[screen->m_mvp_index].exists) {
        ustrnzcpy(buffer, results->players[screen->m_mvp_index].configuration.host.player_name, buffer_length);
        result = true;
    }
    return result;
}

// @address 0x4f1010 parse_xml_save_film_reminder
extern "C" bool parse_xml_save_film_reminder(void *context, wchar_t *buffer, long buffer_length)
{
    c_gui_screen_carnage_report *screen = (c_gui_screen_carnage_report *)context;
    bool flag = (g_saved_game_files_globals.flags & FLAG(_last_game_film_saved_by_user_bit)) != 0;
    long string_id = flag ? _string_id_gui__film_reminder_saved : _string_id_gui__film_reminder;
    c_static_wchar_string<1024> string;
    screen->get_string_by_string_id(string_id, &string);
    string.copy_to(buffer, buffer_length);
    return true;
}

// @address 0x4f1138 parse_xml_difficulty
extern "C" bool parse_xml_difficulty(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    if (game_globals->options.game_mode == _game_mode_campaign) {
        long string_id = -1;
        switch (game_globals->options.campaign_difficulty) {
        case _campaign_difficulty_level_easy: string_id = _string_id_global__easy; break;
        case _campaign_difficulty_level_normal: string_id = _string_id_global__normal; break;
        case _campaign_difficulty_level_hard: string_id = _string_id_global__heroic; break;
        case _campaign_difficulty_level_impossible: string_id = _string_id_global__legendary; break;
        }
        if (string_id != -1) {
            c_static_wchar_string<1024> string;
            if (user_interface_global_string_get((int)string_id, (unsigned short *)string.m_string)) {
                string.copy_to(buffer, buffer_length);
                result = true;
            }
        }
    }
    return result;
}

// @address 0x50e988 ?get_column_names@c_gui_game_results_data@@UAAXQAJPAJ@Z
void c_gui_game_results_data::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = _string_id_global__name;
    column_names[(*column_count)++] = _string_id_gui__results_place;
    column_names[(*column_count)++] = _string_id_gui__results_score;
    column_names[(*column_count)++] = _string_id_gui__carnage_kills;
    column_names[(*column_count)++] = _string_id_gui__carnage_assists;
    column_names[(*column_count)++] = _string_id_gui__carnage_deaths;
    column_names[(*column_count)++] = _string_id_gui__carnage_kdspread;
    column_names[(*column_count)++] = _string_id_gui__killbreakdown_weapon;
    column_names[(*column_count)++] = _string_id_gui__killbreakdown_grenade;
    column_names[(*column_count)++] = _string_id_gui__killbreakdown_melee;
    column_names[(*column_count)++] = _string_id_gui__killbreakdown_other;
    column_names[(*column_count)++] = _string_id_gui__fieldstats_headshots;
    column_names[(*column_count)++] = _string_id_gui__fieldstats_bestspree;
    column_names[(*column_count)++] = _string_id_gui__fieldstats_averagelife;
    column_names[(*column_count)++] = _string_id_gui__fieldstats_medals;
    column_names[(*column_count)++] = _string_id_gui__objectives_1;
    column_names[(*column_count)++] = _string_id_gui__objectives_2;
    column_names[(*column_count)++] = _string_id_gui__objectives_3;
    column_names[(*column_count)++] = _string_id_gui__objectives_4;
}

// @address 0x50eba8 ?update@c_gui_game_results_data@@UAAXXZ
void c_gui_game_results_data::update()
{
    const c_game_results *results = carnage_final_game_results();
    player_count = 0;
    if (results) {
        for (unsigned long player_index = 0; player_index < 16; ++player_index) {
            if (results->players[player_index].exists) {
                m_element_handle_to_game_results_player_index_mapping[player_count] = player_index;
                ++player_count;
            }
        }
        g_pgcr_sort_game_results = results;
        qsort(m_element_handle_to_game_results_player_index_mapping, player_count, sizeof(long), post_game_carnage_players_sort_proc);
        g_pgcr_sort_game_results = 0;
    }
}


// @address 0x50ed18 ?get_integer_value@c_gui_game_results_data@@UAA_NJJPAJ@Z
bool c_gui_game_results_data::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    if (results && element_handle >= 0 && element_handle < player_count) {
        long player_index = m_element_handle_to_game_results_player_index_mapping[element_handle];
        if (player_index != -1) {
            const s_game_results_player_data *player = &results->players[player_index];
            const s_game_results_player_statistics *statistics = &results->statistics.player[player_index];
            switch (value_name) {
            case _string_id_gui__base_color:
                *value = player->configuration.client.appearance.change_color_index[_object_change_color_primary];
                result = true;
                break;
            case _string_id_gui__team_color:
                *value = player->configuration.host.team_index;
                result = true;
                break;
            case _string_id_gui__controller_index:
                *value = -1;
                result = true;
                if (user_interface_squad_exists()) {
                    long squad_player_index = user_interface_squad_get_player_index((const s_player_identifier *)&player->identifier);
                    if (squad_player_index != -1 && user_interface_squad_is_local_player(squad_player_index))
                        *value = user_interface_squad_get_controller_index(squad_player_index);
                }
                break;
            case _string_id_gui__carnage_kills:
                *value = statistics->statistics[_game_results_statistic_kills].value;
                result = true;
                break;
            case _string_id_gui__carnage_assists:
                *value = statistics->statistics[_game_results_statistic_assists].value;
                result = true;
                break;
            case _string_id_gui__carnage_deaths:
                *value = statistics->statistics[_game_results_statistic_deaths].value;
                result = true;
                break;
            case _string_id_gui__killbreakdown_weapon:
                *value = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills, _game_results_damage_breakdown_type_weapon);
                result = true;
                break;
            case _string_id_gui__killbreakdown_melee:
                *value = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills, _game_results_damage_breakdown_type_melee);
                result = true;
                break;
            case _string_id_gui__killbreakdown_grenade:
                *value = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills, _game_results_damage_breakdown_type_grenade);
                result = true;
                break;
            case _string_id_gui__killbreakdown_other:
                *value = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills,
                        _game_results_damage_breakdown_type_any)
                    - game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills,
                        _game_results_damage_breakdown_type_weapon)
                    - game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills,
                        _game_results_damage_breakdown_type_melee)
                    - game_results_count_damage_statistic(player_index, _game_results_damage_statistic_kills,
                        _game_results_damage_breakdown_type_grenade);
                result = true;
                break;
            case _string_id_gui__fieldstats_headshots:
                *value = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_headshots,
                    _game_results_damage_breakdown_type_any);
                result = true;
                break;
            case _string_id_gui__fieldstats_bestspree:
                *value = statistics->statistics[_game_results_statistic_most_kills_in_a_row].value;
                result = true;
                break;
            case _string_id_gui__fieldstats_medals:
                *value = 0;
                for (long medal_index = 0; medal_index < 58; medal_index++)
                    *value += statistics->medals[medal_index].value;
                result = true;
                break;
            case _string_id_gui__objectives_1:
                switch (results->game_variant.get_game_engine_index()) {
                case _game_engine_type_ctf:
                    *value = statistics->statistics[_game_results_statistic_ctf_flag_scores].value;
                    result = true;
                    break;
                case _game_engine_type_slayer:
                    *value = statistics->statistics[_game_results_statistic_kills].value;
                    result = true;
                    break;
                case _game_engine_type_oddball:
                case _game_engine_type_king:
                case _game_engine_type_sandbox:
                    break;
                case _game_engine_type_vip:
                    *value = statistics->statistics[_game_results_statistic_vip_takedowns].value;
                    result = true;
                    break;
                case _game_engine_type_territories:
                    *value = statistics->statistics[_game_results_statistic_territories_captured].value;
                    result = true;
                    break;
                case _game_engine_type_assault:
                    *value = statistics->statistics[_game_results_statistic_assault_bomb_detonations].value;
                    result = true;
                    break;
                case _game_engine_type_juggernaut:
                    *value = statistics->statistics[_game_results_statistic_juggernaut_juggernaut_kills].value;
                    result = true;
                    break;
                }
                break;
            case _string_id_gui__objectives_2:
                switch (results->game_variant.get_game_engine_index()) {
                case _game_engine_type_ctf:
                    *value = statistics->statistics[_game_results_statistic_ctf_flag_grabs].value;
                    result = true;
                    break;
                case _game_engine_type_slayer:
                    *value = statistics->statistics[_game_results_statistic_suicides].value;
                    result = true;
                    break;
                case _game_engine_type_oddball:
                    *value = statistics->statistics[_game_results_statistic_oddball_kills_with_ball].value;
                    result = true;
                    break;
                case _game_engine_type_king:
                case _game_engine_type_sandbox:
                    break;
                case _game_engine_type_vip:
                    *value = statistics->statistics[_game_results_statistic_vip_kills_as_vip].value;
                    result = true;
                    break;
                case _game_engine_type_territories:
                    *value = statistics->statistics[_game_results_statistic_territories_ousts].value;
                    result = true;
                    break;
                case _game_engine_type_assault:
                    *value = statistics->statistics[_game_results_statistic_assault_bomb_arms].value;
                    result = true;
                    break;
                case _game_engine_type_infection:
                    *value = statistics->statistics[_game_results_statistic_infection_zombie_kills].value;
                    result = true;
                    break;
                case _game_engine_type_juggernaut:
                    *value = statistics->statistics[_game_results_statistic_juggernaut_kills_as_juggernaut].value;
                    result = true;
                    break;
                }
                break;
            case _string_id_gui__objectives_3:
                switch (results->game_variant.get_game_engine_index()) {
                case _game_engine_type_ctf:
                    *value = statistics->statistics[_game_results_statistic_ctf_flag_returns].value;
                    result = true;
                    break;
                case _game_engine_type_slayer:
                    *value = statistics->statistics[_game_results_statistic_betrayals].value;
                    result = true;
                    break;
                case _game_engine_type_oddball:
                    *value = statistics->statistics[_game_results_statistic_oddball_ball_carrier_kills].value;
                    result = true;
                    break;
                case _game_engine_type_king:
                case _game_engine_type_sandbox:
                case _game_engine_type_vip:
                case _game_engine_type_juggernaut:
                case _game_engine_type_territories:
                    break;
                case _game_engine_type_assault:
                    *value = statistics->statistics[_game_results_statistic_assault_bomb_disarms].value;
                    result = true;
                    break;
                case _game_engine_type_infection:
                    *value = statistics->statistics[_game_results_statistic_infection_infections].value;
                    result = true;
                    break;
                }
                break;
            case _string_id_gui__objectives_4:
                if (results->game_variant.get_game_engine_index() == _game_engine_type_ctf) {
                    *value = statistics->statistics[_game_results_statistic_ctf_flag_carrier_kills].value;
                    result = true;
                }
                break;
            }
        }
    }
    return result;
}

// @address 0x50f208 ?get_text_value@c_gui_game_results_data@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_game_results_data::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    c_static_wchar_string<256> text;
    if (results && element_handle >= 0 && element_handle < player_count) {
        long player_index = m_element_handle_to_game_results_player_index_mapping[element_handle];
        if (player_index != -1) {
            const s_game_results_player_data *player = &results->players[player_index];
            const s_game_results_player_statistics *statistics = &results->statistics.player[player_index];
            if (value_name <= _string_id_gui__fieldstats_averagelife) {
                if (value_name != _string_id_gui__fieldstats_averagelife) {
                    if (value_name <= _string_id_gui__results_score) {
                        if (value_name == _string_id_gui__results_score) {
                            game_engine_get_score_string(player->score, &text);
                            buffer->set(text.m_string);
                            return true;
                        } else if (value_name != _string_id_global__name) {
                            if (value_name == _string_id_gui__results_place) {
                                game_engine_get_place_string(player->standing, &text);
                                buffer->set(text.m_string);
                                return true;
                            }
                        } else {
                            buffer->set(player->configuration.host.player_name);
                            result = true;
                        }
                    } else if (value_name == _string_id_gui__carnage_kdspread) {
                        int difference = (statistics->values[8] >> 1) - (statistics->values[10] >> 1);
                        if (difference == 0) {
                            buffer->set(L"  0");
                        } else if (difference > 0) {
                            buffer->print(L"+ %d", difference);
                        } else {
                            buffer->print(L"- %d", -difference);
                        }
                        result = true;
                    }
                } else {
                    return user_interface_get_timespan_string((statistics->values[14] >> 1) / ((statistics->values[10] >> 1) + 1), _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                }
            } else {
                long game_engine_index;
                switch (value_name - _string_id_gui__objectives_1) {
                case 0:
                    game_engine_index = results->game_variant.get_game_engine_index();
                    if (game_engine_index != _game_engine_type_oddball) {
                        if (game_engine_index != _game_engine_type_king) {
                            if (game_engine_index == _game_engine_type_infection) {
                                user_interface_get_timespan_string(statistics->values[50] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                                result = true;
                            }
                        } else {
                            user_interface_get_timespan_string(statistics->values[29] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                            result = true;
                        }
                    } else {
                        user_interface_get_timespan_string(statistics->values[23] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                        result = true;
                    }
                    break;
                case 1:
                    game_engine_index = results->game_variant.get_game_engine_index();
                    if (game_engine_index == _game_engine_type_king) {
                        user_interface_get_timespan_string(statistics->values[30] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                        result = true;
                    }
                    break;
                case 2:
                    switch (results->game_variant.get_game_engine_index() - 4) {
                    case 0:
                        game_engine_get_score_string(player->score, &text);
                        buffer->set(text.m_string);
                        return true;
                    case 2:
                        user_interface_get_timespan_string(statistics->values[37] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                        result = true;
                        break;
                    case 4:
                        user_interface_get_timespan_string(statistics->values[47] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                        result = true;
                        break;
                    case 3:
                        user_interface_get_timespan_string(statistics->values[41] >> 1, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
                        result = true;
                        break;
                    }
                    break;
                case 3:
                    switch (results->game_variant.get_game_engine_index() - 2) {
                    case 0:
                    case 1:
                    case 4:
                    case 5:
                    case 8:
                        game_engine_get_score_string(player->score, &text);
                        buffer->set(text.m_string);
                        return true;
                    case 2:
                    case 3:
                    case 6:
                    case 7:
                    default:
                        break;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }
    return result;
}

// @address 0x50f590 ?get_player_configuration_value@c_gui_game_results_data@@UAA_NJPAUs_player_configuration@@@Z
bool c_gui_game_results_data::get_player_configuration_value(long element_handle, s_player_configuration *player_configuration)
{
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    if (results && element_handle >= 0 && element_handle < player_count) {
        long player_index = m_element_handle_to_game_results_player_index_mapping[element_handle];
        if (player_index != -1) {
            const s_game_results_player_data * player = &results->players[player_index];
            memcpy(player_configuration, &player->configuration, sizeof(*player_configuration));
            result = true;
        }
    }
    return result;
}

// @address 0x50f640 ?get_player_appearance@c_gui_game_results_data@@UAA_NJPAUs_player_appearance@@@Z
bool c_gui_game_results_data::get_player_appearance(long element_handle, s_player_appearance *appearance)
{
    s_player_configuration configuration;
    if (get_player_configuration_value(element_handle, &configuration)) {
        *appearance = configuration.client.appearance;
        return true;
    }
    return false;
}

// @address 0x50f6d8 ?get_current_item_count_internal@c_gui_game_results_data@@MAAJXZ
long c_gui_game_results_data::get_current_item_count_internal()
{
    return player_count;
}

// @address 0x50f6e0 ?get_column_names@c_gui_game_results_team_data@@UAAXQAJPAJ@Z
void c_gui_game_results_team_data::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = _string_id_global__name;
    column_names[(*column_count)++] = _string_id_gui__results_place;
    column_names[(*column_count)++] = _string_id_gui__results_score;
}

// @address 0x50f738 ?update@c_gui_game_results_team_data@@UAAXXZ
void c_gui_game_results_team_data::update()
{
    const c_game_results *results = carnage_final_game_results();
    team_count = 0;
    if (results) {
        for (unsigned long team_index = 0; team_index < k_maximum_teams; ++team_index) {
            if (results->teams.team[team_index].exists) {
                element_handle_to_game_results_team_index_mapping[team_count] = team_index;
                ++team_count;
            }
        }
        if (team_count > 0) {
            g_pgcr_sort_game_results = results;
            qsort(element_handle_to_game_results_team_index_mapping, team_count, sizeof(long), carnage_report_compare_teams_by_place);
            g_pgcr_sort_game_results = 0;
        }
    }
}

// @address 0x50f8b0 ?get_integer_value@c_gui_game_results_team_data@@UAA_NJJPAJ@Z
bool c_gui_game_results_team_data::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    if (results && element_handle >= 0 && element_handle < team_count) {
        long team_index = element_handle_to_game_results_team_index_mapping[element_handle];
        if (team_index != -1) {
            switch (value_name) {
            case _string_id_gui__team_color:
                *value = team_index;
                result = true;
                break;
            }
        }
    }
    return result;
}
// @address 0x50f940 ?get_text_value@c_gui_game_results_team_data@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_game_results_team_data::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool result = false;
    const c_game_results *results = carnage_final_game_results();
    c_static_wchar_string<256> text;
    if (results && interface_get_global_datasource(_string_id_gui__teams) != 0 && element_handle >= 0 && element_handle < team_count) {
        long team_index = element_handle_to_game_results_team_index_mapping[element_handle];
        if (team_index != -1) {
            switch (value_name) {
            case _string_id_global__name:
                game_engine_get_team_name(team_index, &text);
                buffer->set(text.m_string);
                result = true;
                break;
            case _string_id_gui__results_score:
                game_engine_get_score_string(results->teams.team[team_index].score, &text);
                buffer->set(text.m_string);
                result = true;
                break;
            case _string_id_gui__results_place:
                game_engine_get_place_string(results->teams.team[team_index].standing, &text);
                buffer->set(text.m_string);
                result = true;
                break;
            }
        }
    }
    return result;
}


// @address 0x50fa60 ?medal_record_compare@@YA_NJJPAX@Z
bool medal_record_compare(long index1,long index2,void *ignored) {
const s_medal_record *record_a=(const s_medal_record *)&index1;
const s_medal_record *record_b=(const s_medal_record *)&index2;
bool result;
if(g_game_results_medal_info[record_a->m_medal_type].medal_class < g_game_results_medal_info[record_b->m_medal_type].medal_class) result=false;
else if(g_game_results_medal_info[record_a->m_medal_type].medal_class > g_game_results_medal_info[record_b->m_medal_type].medal_class) result=true;
else if(g_game_results_medal_info[record_a->m_medal_type].rank > g_game_results_medal_info[record_b->m_medal_type].rank) result=false;
else if(g_game_results_medal_info[record_a->m_medal_type].rank < g_game_results_medal_info[record_b->m_medal_type].rank) result=true;
else if(record_a->count > record_b->count) result=false;
else if(record_a->count < record_b->count) result=true;
else if(record_a->m_medal_type > record_b->m_medal_type) result=false;
else if(record_a->m_medal_type < record_b->m_medal_type) result=true;
else result=false;
return result;
}


// @address 0x50fb00 ?get_current_item_count_internal@c_gui_top_medals_data@@MAAJXZ
long c_gui_top_medals_data::get_current_item_count_internal()
{
    return medal_count;
}

// @address 0x50fb10 ?get_column_names@c_gui_top_medals_data@@UAAXQAJPAJ@Z
void c_gui_top_medals_data::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = _string_id_global__player_name;
    column_names[(*column_count)++] = _string_id_gui__player_medal;
    column_names[(*column_count)++] = _string_id_global__image;
}

static __forceinline void gui_screen_carnage_report_sort_medals(s_medal_record *records, unsigned long count)
{
    if (count >= 2)
        templated_sort<long>::qsort((long *)records, count, (templated_sort<long>::t_compare)medal_record_compare, 0);
}

// @address 0x50fb68 ?initialize@c_gui_top_medals_data@@UAA_NJ@Z
bool c_gui_top_medals_data::initialize(long name)
{
    short record_count = 0;
    this->m_name = name;
    bool result = true;
    const c_game_results *results = carnage_final_game_results();
    s_medal_record medal_records[16 * 58];
    if (results) {
        for (short player_index = 0; player_index < 16; ++player_index) {
            if (results->players[player_index].exists) {
                const s_game_results_player_statistics *statistics = &results->statistics.player[player_index];
                for (short medal_index = 0; medal_index < 58; ++medal_index) {
                    if (statistics->medals[medal_index].value > 0) {
                        medal_records[record_count].m_medal_type = (unsigned char)medal_index;
                        medal_records[record_count].m_player_index = (unsigned char)player_index;
                        medal_records[record_count].count = statistics->medals[medal_index].value;
                        ++record_count;
                    }
                }
            }
        }
    }
    gui_screen_carnage_report_sort_medals(medal_records, record_count);
    short previous_priority = -1;
    medal_count = 0;
    for (short index = 0; index < record_count && medal_count < 3; ++index) {
        short priority = (short)g_game_results_medal_info[medal_records[index].m_medal_type].medal_class;
        if (priority != previous_priority || priority >= _medal_class_finesse || priority < _medal_class_spree && 3 - medal_count >= record_count - index) {
            m_medal_records[medal_count] = medal_records[index];
            previous_priority = priority;
            ++medal_count;
        }
    }
    return result;
}
// @address 0x34210 g_game_results_medal_names
// @address 0x342f8 g_game_results_medal_descriptions
// @rdata 0x82034210..0x820343e0
extern "C" {
const long g_game_results_medal_names[58] = {
    _string_id_global__extermination,
    _string_id_global__perfection,
    _string_id_global__multiple_kill_2,
    _string_id_global__multiple_kill_3,
    _string_id_global__multiple_kill_4,
    _string_id_global__multiple_kill_5,
    _string_id_global__multiple_kill_6,
    _string_id_global__multiple_kill_7,
    _string_id_global__multiple_kill_8,
    _string_id_global__multiple_kill_9,
    _string_id_global__multiple_kill_10,
    _string_id_global__5_kills_in_a_row,
    _string_id_global__10_kills_in_a_row,
    _string_id_global__15_kills_in_a_row,
    _string_id_global__20_kills_in_a_row,
    _string_id_global__25_kills_in_a_row,
    _string_id_global__30_kills_in_a_row,
    _string_id_global__sniper_kill_5,
    _string_id_global__sniper_kill_10,
    _string_id_global__shotgun_kill_5,
    _string_id_global__shotgun_kill_10,
    _string_id_global__collision_kill_5,
    _string_id_global__collision_kill_10,
    _string_id_global__sword_kill_5,
    _string_id_global__sword_kill_10,
    _string_id_global__juggernaut_kill_5,
    _string_id_global__juggernaut_kill_10,
    _string_id_global__zombie_kill_human_5,
    _string_id_global__zombie_kill_human_10,
    _string_id_global__human_kill_zombie_5,
    _string_id_global__human_kill_zombie_10,
    _string_id_global__human_kill_zombie_15,
    _string_id_global__koth_kill_defence_5,
    _string_id_global__shotgun_kill_sword,
    _string_id_global__vehicle_impact_kill,
    _string_id_global__vehicle_hijack,
    _string_id_global__aircraft_hijack,
    _string_id_global__deadplayer_kill,
    _string_id_global__player_kill_spreeplayer,
    _string_id_global__spartanlaser_kill,
    _string_id_global__stickygrenade_kill,
    _string_id_global__sniper_kill,
    _string_id_global__bashbehind_kill,
    _string_id_global__bash_kill,
    _string_id_global__flame_kill,
    _string_id_global__driver_assist_gunner,
    _string_id_global__assault_bomb_planted,
    _string_id_global__assault_player_kill_carrier,
    _string_id_global__vip_player_kill_vip,
    _string_id_global__juggernaut_player_kill_juggernaut,
    _string_id_global__oddball_carrier_kill_player,
    _string_id_global__ctf_flag_captured,
    _string_id_global__ctf_flag_player_kill_carrier,
    _string_id_global__ctf_flag_carrier_kill_player,
    _string_id_global__infection_survive,
    _string_id_global__unused1,
    _string_id_global__unused2,
    _string_id_global__unused3,
};
const long g_game_results_medal_descriptions[58] = {
    _string_id_global__extermination_description,
    _string_id_global__perfection_description,
    _string_id_global__multiple_kill_2_description,
    _string_id_global__multiple_kill_3_description,
    _string_id_global__multiple_kill_4_description,
    _string_id_global__multiple_kill_5_description,
    _string_id_global__multiple_kill_6_description,
    _string_id_global__multiple_kill_7_description,
    _string_id_global__multiple_kill_8_description,
    _string_id_global__multiple_kill_9_description,
    _string_id_global__multiple_kill_10_description,
    _string_id_global__5_kills_in_a_row_description,
    _string_id_global__10_kills_in_a_row_description,
    _string_id_global__15_kills_in_a_row_description,
    _string_id_global__20_kills_in_a_row_description,
    _string_id_global__25_kills_in_a_row_description,
    _string_id_global__30_kills_in_a_row_description,
    _string_id_global__sniper_kill_5_description,
    _string_id_global__sniper_kill_10_description,
    _string_id_global__shotgun_kill_5_description,
    _string_id_global__shotgun_kill_10_description,
    _string_id_global__collision_kill_5_description,
    _string_id_global__collision_kill_10_description,
    _string_id_global__sword_kill_5_description,
    _string_id_global__sword_kill_10_description,
    _string_id_global__juggernaut_kill_5_description,
    _string_id_global__juggernaut_kill_10_description,
    _string_id_global__zombie_kill_human_5_description,
    _string_id_global__zombie_kill_human_10_description,
    _string_id_global__human_kill_zombie_5_description,
    _string_id_global__human_kill_zombie_10_description,
    _string_id_global__human_kill_zombie_15_description,
    _string_id_global__koth_kill_defence_5_description,
    _string_id_global__shotgun_kill_sword_description,
    _string_id_global__vehicle_impact_kill_description,
    _string_id_global__vehicle_hijack_description,
    _string_id_global__aircraft_hijack_description,
    _string_id_global__deadplayer_kill_description,
    _string_id_global__player_kill_spreeplayer_description,
    _string_id_global__spartanlaser_kill_description,
    _string_id_global__stickygrenade_kill_description,
    _string_id_global__sniper_kill_description,
    _string_id_global__bashbehind_kill_description,
    _string_id_global__bash_kill_description,
    _string_id_global__flame_kill_description,
    _string_id_global__driver_assist_gunner_description,
    _string_id_global__assault_bomb_planted_description,
    _string_id_global__assault_player_kill_carrier_description,
    _string_id_global__vip_player_kill_vip_description,
    _string_id_global__juggernaut_player_kill_juggernaut_description,
    _string_id_global__oddball_carrier_kill_player_description,
    _string_id_global__ctf_flag_captured_description,
    _string_id_global__ctf_flag_player_kill_carrier_description,
    _string_id_global__ctf_flag_carrier_kill_player_description,
    _string_id_global__infection_survive_description,
    _string_id_global__unused1_description,
    _string_id_global__unused2_description,
    _string_id_global__unused3_description
};
}
// @rdata-end

// @address 0x50fd50 ?get_integer_value@c_gui_top_medals_data@@UAA_NJJPAJ@Z
bool c_gui_top_medals_data::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if (value_name == _string_id_global__image && element_handle >= 0 && element_handle < medal_count) {
        *value = m_medal_records[element_handle].m_medal_type;
        result = true;
    }
    return result;
}

// @address 0x50fd90 ?get_text_value@c_gui_top_medals_data@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_top_medals_data::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    const c_game_results *results = carnage_final_game_results();
    bool success = false;
    if (results && element_handle >= 0 && element_handle < medal_count) {
        const s_medal_record *record = &m_medal_records[element_handle];
        switch (value_name) {
        case _string_id_global__player_name:
            if (results->players[record->m_player_index].exists)
                buffer->set(results->players[record->m_player_index].configuration.host.player_name);
            break;
        case _string_id_gui__player_medal:
            if (record->m_medal_type < 58) {
                const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
                if (globals && globals->ui_string_list.index != -1) {
                    string_list_get_interface_string(globals->ui_string_list.index, g_game_results_medal_names[record->m_medal_type], buffer);
                    buffer->append_print(L" x%i", record->count);
                    success = true;
                }
            }
            break;
        }
    }
    return success;
}

// @address 0x510028 ?get_current_item_count_internal@c_gui_campaign_results_data@@MAAJXZ
long c_gui_campaign_results_data::get_current_item_count_internal()
{
    return m_player_count;
}

// @address 0x510038 ?get_column_names@c_gui_campaign_results_data@@UAAXQAJPAJ@Z
void c_gui_campaign_results_data::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = _string_id_global__name;
    column_names[(*column_count)++] = _string_id_gui__campaign_score;
    column_names[(*column_count)++] = _string_id_gui__campaign_deaths;
    column_names[(*column_count)++] = _string_id_gui__campaign_betrayals;
    column_names[(*column_count)++] = _string_id_gui__campaign_friendlyfire;
    column_names[(*column_count)++] = _string_id_gui__campaign_kills;
    column_names[(*column_count)++] = _string_id_gui__campaign_infantry;
    column_names[(*column_count)++] = _string_id_gui__campaign_leader;
    column_names[(*column_count)++] = _string_id_gui__campaign_hero;
    column_names[(*column_count)++] = _string_id_gui__campaign_specialist;
    column_names[(*column_count)++] = _string_id_gui__campaign_light;
    column_names[(*column_count)++] = _string_id_gui__campaign_standard;
    column_names[(*column_count)++] = _string_id_gui__campaign_heavy;
    column_names[(*column_count)++] = _string_id_gui__campaign_giant;
    column_names[(*column_count)++] = _string_id_gui__campaign_medals;
    column_names[(*column_count)++] = _string_id_gui__campaign_style;
    column_names[(*column_count)++] = _string_id_gui__campaign_kill_percent;
    column_names[(*column_count)++] = _string_id_gui__campaign_points;
}

// @address 0x510240 ?get_integer_value@c_gui_campaign_results_data@@UAA_NJJPAJ@Z
bool c_gui_campaign_results_data::get_integer_value(long element_handle, long value_name, long *value)
{
    s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
    s_campaign_metagame_runtime_globals *metagame = 0;
    if (globals && (globals->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
        metagame = globals;
    s_campaign_metagame_runtime_globals_secondary *slots = 0;
    if (g_campaign_metagame_runtime_globals_secondary.initialized)
        slots = &g_campaign_metagame_runtime_globals_secondary;
    bool result = false;
    if (metagame && slots && element_handle >= 0 && element_handle < m_player_count) {
        long player_index = m_element_to_player[element_handle];
        if ((unsigned long)player_index <= 3) {
            const s_metagame_state *player = &metagame->stats[player_index];
            const s_metagame_state_secondary *slot = &slots->stats[player_index];
            int datum_index = player_identifier_to_player_index(player->player_identifier);
            if (datum_index != -1) {
                switch (value_name) {
                case _string_id_gui__controller_index:
                    *value = -1;
                    result = true;
                    if (user_interface_squad_exists()) {
                        long squad_player_index = user_interface_squad_get_player_index((const s_player_identifier *)player);
                        if (squad_player_index != -1 && user_interface_squad_is_local_player(squad_player_index))
                            *value = user_interface_squad_get_controller_index(squad_player_index);
                    }
                    break;
                case _string_id_gui__base_color:
                {
                    player_datum *players = (player_datum *)tls_player_data()->data;
                    *value = players[datum_index_to_absolute_index(datum_index)].configuration.client.appearance.change_color_index[_object_change_color_primary];
                    result = true;
                    break;
                }
                case _string_id_gui__campaign_score: *value = player->player_final_score; result = true; break;
                case _string_id_gui__campaign_deaths: *value = slot->score_without_bonus; result = true; break;
                case _string_id_gui__campaign_betrayals: *value = slot->bonus; result = true; break;
                case _string_id_gui__campaign_friendlyfire: *value = player->ai_betrayal_count; result = true; break;
                case _string_id_gui__campaign_kills: *value = player->kill_total_count; result = true; break;
                case _string_id_gui__campaign_infantry: *value = (short)player->class_totals[_campaign_metagame_bucket_type_infantry]; result = true; break;
                case _string_id_gui__campaign_leader: *value = (short)player->class_totals[_campaign_metagame_bucket_type_leader]; result = true; break;
                case _string_id_gui__campaign_hero: *value = (short)player->class_totals[_campaign_metagame_bucket_type_hero]; result = true; break;
                case _string_id_gui__campaign_specialist: *value = (short)player->class_totals[_campaign_metagame_bucket_type_specialist]; result = true; break;
                case _string_id_gui__campaign_light: *value = (short)player->class_totals[_campaign_metagame_bucket_type_light_vehicle]; result = true; break;
                case _string_id_gui__campaign_standard: *value = (short)player->class_totals[_campaign_metagame_bucket_type_standard_vehicle]; result = true; break;
                case _string_id_gui__campaign_heavy: *value = (short)player->class_totals[_campaign_metagame_bucket_type_heavy_vehicle]; result = true; break;
                case _string_id_gui__campaign_giant: *value = (short)player->class_totals[_campaign_metagame_bucket_type_giant_vehicle]; result = true; break;
                case _string_id_gui__campaign_medals: *value = player->style_total_count; result = true; break;
                case _string_id_gui__campaign_style: *value = player->style_subtotal; result = true; break;
                case _string_id_gui__campaign_kill_percent: *value = player->subtotal - player->style_subtotal; result = true; break;
                case _string_id_gui__campaign_points: *value = player->subtotal; result = true; break;
                }
            }
        }
    }
    return result;
}

// @address 0x510640 ?get_text_value@c_gui_campaign_results_data@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_campaign_results_data::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    s_campaign_metagame_runtime_globals *globals = 0;
    s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
    if (metagame && (metagame->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)))
        globals = metagame;
    bool result = false;
    if (globals && element_handle >= 0 && element_handle < m_player_count) {
        long player_index = m_element_to_player[element_handle];
        if ((unsigned long)player_index <= 3) {
            int index = player_identifier_to_player_index(globals->stats[player_index].player_identifier);
            if (index != -1 && value_name == _string_id_global__name) {
                s_data_array *players = tls_player_data();
                player_datum *player = &((player_datum *)players->data)[datum_index_to_absolute_index(index)];
                buffer->set(player->configuration.host.player_name);
                result = true;
            }
        }
    }
    return result;
}

static __forceinline void gui_screen_carnage_report_iterator_begin(c_data_iterator<player_datum> *it, s_data_array *data)
{
    it->m_iterator.data = data;
    it->m_iterator.index = it->m_iterator.absolute_index = -1;
}


// @address 0x4f02e8 ?dispose@c_gui_screen_carnage_report@@UAAXXZ
void c_gui_screen_carnage_report::dispose()
{
    bool metagame_finished = false;
    if (g_campaign_metagame_runtime_globals != 0) {
        long flags = g_campaign_metagame_runtime_globals->flags;
        if ((flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)) != 0)
            metagame_finished = (((unsigned long)flags >> s_campaign_metagame_runtime_globals::_postgame_in_progress_bit) & 1);
    }
    if (metagame_finished)
        metagame_postgame_end();
    c_gui_screen_widget::dispose();
}

// @address 0x50fec8 player_identifier_to_player_index
extern "C" int player_identifier_to_player_index(const unsigned char *player_id)
{
    int result = -1;
    c_data_iterator<player_datum> it;
    gui_screen_carnage_report_iterator_begin(&it, player_data);
    while ((it.m_datum = (player_datum *)data_iterator_next(&it.m_iterator)) != 0) {
        if (memcmp(it.m_datum->player_identifier.data, player_id, sizeof(it.m_datum->player_identifier)) == 0) {
            result = it.m_iterator.index;
            break;
        }
    }
    return result;
}

// @address 0x4eff28 ?update_render_state@c_gui_screen_carnage_report@@UAAXK@Z
void c_gui_screen_carnage_report::update_render_state(unsigned long current_milliseconds)
{
    c_gui_widget::update_render_state(current_milliseconds);
    c_gui_list_widget *first_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__player_list);
    c_gui_list_widget *second_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__teams_list);
    if (first_list != 0)
        update_render_state_for_list(first_list);
    if (second_list != 0)
        update_render_state_for_list(second_list);
}

// @address 0x4effa0 ?update_render_state_for_list@c_gui_screen_carnage_report@@IAAXPAVc_gui_list_widget@@@Z
void c_gui_screen_carnage_report::update_render_state_for_list(c_gui_list_widget *list_widget)
{
    c_gui_data *page_data = 0;
    long data_count = this->m_datasource_count;
    long index = 0;
    if (data_count > 0) {
        do {
            c_gui_data *candidate = m_datasource[index];
            if (candidate->m_name == _string_id_gui__page_columns) {
                page_data = (c_gui_data *)m_datasource[index];
                break;
            }
            index++;
        } while (index < data_count);
    }
    c_gui_data *list_data = (c_gui_data *)(list_widget)->get_data();
    c_gui_widget *next;
    long current_page = get_current_page_name();
    bool team_game = false;
    if (m_mode == _mode_multiplayer) {
        const c_game_results *results = user_interface_networking_get_final_game_results();
        if (results != 0)
            team_game = results->teams_enabled;
    }
    if (list_data != 0 && page_data != 0) {
        c_gui_widget *head = gui_widget_get_first_child_widget_by_type((c_gui_widget *)list_widget, _gui_list_item);
        if (head != 0) {
            do {
                c_gui_widget *item = head->get_children();
                if (item != 0) {
                    do {
                        bool visible = false;
                        bool colored = false;
                        long element = page_data->get_first_element_handle();
                        if (element != -1) {
                            do {
                                long name = -1;
                                if (page_data->get_string_id_value(element, _string_id_gui__widget_name, &name)
                                    && name == item->m_name) {
                                    long page = -1;
                                    long flags = -1;
                                    if (page_data->get_string_id_value(element, _string_id_gui__page, &page)) {
                                        visible = (unsigned char)(visible | (page == current_page || page == _string_id_global__all));
                                        if (page_data->get_integer_value(element, _string_id_gui__colors, &flags))
                                            colored = colored | (flags != 0);
                                    }
                                }
                                element = page_data->get_next_element_handle(element);
                            } while (element != -1);
                        }
                        item->set_visible(visible);
                        if (visible != 0 && colored != 0) {
                            if (team_game != 0) {
                                long color_index = -1;
                                if (list_data->get_integer_value(head->get_element_handle(), _string_id_gui__team_color, &color_index))
                                    tint_widget_to_change_color(item, color_index, true);
                            } else {
                                long color_index = -1;
                                if (list_data->get_integer_value(head->get_element_handle(), _string_id_gui__base_color, &color_index))
                                    tint_widget_to_change_color(item, color_index, false);
                            }
                        }
                        item = item->get_next();
                    } while (item != 0);
                }
                next = gui_widget_get_next_widget_of_type(head, _gui_list_item);
                if (next != 0 && next->get_element_handle() == -1)
                    next = 0;
                head = next;
            } while (next != 0);
        }
    }
}

// @address 0x50ff80 ?initialize@c_gui_campaign_results_data@@UAA_NJ@Z
bool c_gui_campaign_results_data::initialize(long name)
{
    s_campaign_metagame_runtime_globals *metagame = 0;
    if (g_campaign_metagame_runtime_globals != 0 && (g_campaign_metagame_runtime_globals->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit)) != 0)
        metagame = g_campaign_metagame_runtime_globals;
    bool result = false;
    if (metagame != 0) {
        result = true;
        m_name = name;
        short match_count = 0;
        short index = 0;
        do {
            if (player_identifier_to_player_index(metagame->stats[index].player_identifier) != -1) {
                short slot = match_count;
                match_count = (short)(slot + 1);
                m_element_to_player[slot] = index;
            }
            index = (short)(index + 1);
        } while (index < 4);
        m_player_count = match_count;
    }
    return result;
}


static __forceinline bool gui_screen_carnage_report_is_playback()
{
    bool playback = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client)
        playback = true;
    return playback;
}

// @address 0x4f0620 ?handle_controller_input_message@c_gui_screen_carnage_report@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_carnage_report::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    c_gui_data *pages = find_data(_string_id_gui__page, 0);
    if (pages && message->get_event_type() == _event_type_button_press) {
        switch (message->get_component()) {
        case _controller_component_button_left_shoulder:
            if (m_current_page_element_handle == pages->get_first_element_handle()) {
                while (pages->get_next_element_handle(m_current_page_element_handle) != -1)
                    m_current_page_element_handle = pages->get_next_element_handle(m_current_page_element_handle);
            } else {
                m_current_page_element_handle = pages->get_previous_element_handle(m_current_page_element_handle);
            }
            handled = true;
            break;
        case _controller_component_button_right_shoulder:
            if (pages->get_next_element_handle(m_current_page_element_handle) == -1)
                m_current_page_element_handle = pages->get_first_element_handle();
            else
                m_current_page_element_handle = pages->get_next_element_handle(m_current_page_element_handle);
            handled = true;
            break;
        case _controller_component_button_b:
            if (game_globals->options.game_mode == _game_mode_campaign && !gui_screen_carnage_report_is_playback()) {
                metagame_postgame_end();
                handled = true;
            }
            break;
        case _controller_component_button_start:
            if (game_globals->options.game_mode == _game_mode_campaign)
                handled = true;
            break;
        }
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}


static __forceinline long gui_screen_carnage_report_find_sorted_player(c_gui_game_results_data *data, const c_game_results *results, long team)
{
    long found = -1;
    for (long index = 0; index < data->player_count; ++index) {
        if (team == -1 || results->players[data->m_element_handle_to_mvp_player_index_mapping[index]].configuration.host.results_team_index == team) {
            found = index;
            break;
        }
    }
    return found;
}

// @address 0x50e848 gui_game_results_data_get_mvp_index
extern "C" short gui_game_results_data_get_mvp_index(c_gui_game_results_data *data, long team)
{
    long result = -1;
    long player_count = data->player_count;
    if (0 < player_count) {
        const c_game_results *results = user_interface_networking_get_final_game_results();
        if (results) {
            if (results->teams_enabled) {
                long count = 0;
                if (!data->mvp_sorted) {
                    for (unsigned long player = 0; player < 16; ++player) {
                        if (results->players[player].exists)
                            data->m_element_handle_to_mvp_player_index_mapping[count++] = player;
                    }
                    g_pgcr_sort_game_results = results;
                    qsort(data->m_element_handle_to_mvp_player_index_mapping, count, sizeof(long), post_game_carnage_mvp_sort_proc);
                    data->mvp_sorted = true;
                    g_pgcr_sort_game_results = 0;
                }
                long index = gui_screen_carnage_report_find_sorted_player(data, results, team);
                if (index != -1)
                    result = (short)data->m_element_handle_to_mvp_player_index_mapping[index];
            } else {
                short first = -1;
                if (player_count > 0)
                    first = (short)data->m_element_handle_to_game_results_player_index_mapping[0];
                result = first;
            }
        }
    }
    return (short)result;
}


static __forceinline cs_point_set *gui_screen_carnage_report_get_point_set(short index)
{
    return &((cs_point_set *)((cs_script_data *)global_scenario->cs_script_data.address)->point_sets.address)[index];
}

// @address 0x524aa8 ai_play_line_on_point_set2
extern "C" short ai_play_line_on_point_set2(long line_name, long point_set_ref, short count, long variant_name)
{
    scenario *scenario = global_scenario;
#if defined(_XBOX) && !defined(__clang__)
    float duration = AI_REAL_CONSTANTS[-553];
#else
    float duration = 0.0f;
#endif
    carnage_report_sort_entry entries[32];
    if (scenario->cs_script_data.count > 0) {
        short set_index = (short)(point_set_ref >> 16);
        if (set_index >= 0 && set_index < ((cs_script_data *)scenario->cs_script_data.address)->point_sets.count) {
            cs_point_set *set = gui_screen_carnage_report_get_point_set(set_index);
            if (count >= 5)
                count = 5;
            short limit = (short)(count <= set->point_data.count ? count : set->point_data.count);
            if (limit > 0) {
                for (short i = 0; i < set->point_data.count; i++) {
                    cs_point *source = &((cs_point *)set->point_data.address)[i];
                    entries[i].index = i;
                    entries[i].priority = point_distance(source);
                }
                if ((unsigned long)set->point_data.count >= 2)
                    templated_sort<long>::qsort((long *)entries, set->point_data.count, (templated_sort<long>::t_compare)point_compare, 0);
                for (short i = 0; i < limit; i++) {
                    if (entries[i].priority < 32767) {
                        cs_point *point = &((cs_point *)set->point_data.address)[entries[i].index];
                        real_point3d position;
                        real_vector3d forward;
                        ::ai_point_get_position(&point->position, &position);
                        vector3d_from_euler_angles2d(&forward, &point->facing);
                        ::ai_reference_frame_transform_vector(point->position.attachment_index, &forward, &forward);
                        float value = mission_dialogue_play_line_at_point(&position, &forward, line_name, variant_name);
                        if (duration <= value)
                            duration = value;
                    }
                }
            }
        }
    }
    return (short)(int)(duration * 30.0f + AI_REAL_CONSTANTS[0]);
}

// @address 0x4f0860 ?handle_list_item_chosen@c_gui_screen_carnage_report@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_screen_carnage_report::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (this->m_mode == _mode_campaign) {
        if (list_name == _string_id_gui__player_list) {
            c_gui_game_results_data *results_data = (c_gui_game_results_data *)find_data(_string_id_gui__player_list, 0);
            if (results_data) {
                s_campaign_metagame_runtime_globals *metagame = g_campaign_metagame_runtime_globals;
                if (metagame && (metagame->flags & FLAG(s_campaign_metagame_runtime_globals::_initialized_bit))) {
                    unsigned long slot = list_item_widget->get_element_handle();
                    if (slot <= 3) {
                        unsigned long player_index = results_data->m_element_handle_to_game_results_player_index_mapping[slot];
                        if (player_index <= 3) {
                            game_options *options = &game_globals->options;
                            const s_metagame_state *player = &metagame->stats[player_index];
                            if (options) {
                                for (short index = 0; index < 16; ++index) {
                                    const game_player_options *candidate = &options->players[index];
                                    if (!memcmp(&player->player_identifier, &candidate->player_identifier, sizeof(s_player_identifier))) {
                                        online_guide_show_gamer_card_ui(message->get_controller(), candidate->configuration_data.client.xuid);
                                        handled = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        const s_player_identifier *local_player = 0;
        const s_player_identifier *selected_player = 0;
        if (list_name == _string_id_gui__player_list || list_name == _string_id_gui__teams_list) {
            e_controller_index controller = message->get_controller();
            const c_game_results *results = user_interface_networking_get_final_game_results();
            if (results) {
                long squad_player = ::user_interface_squad_get_player_at_local_controller(controller);
                short result_player = -1;
                if (squad_player != -1)
                    local_player = ::user_interface_squad_get_player_identifier(squad_player);
                if (list_name == _string_id_gui__player_list) {
                    long slot = list_item_widget->get_element_handle();
                    short player = -1;
                    if (slot >= 0 && slot < ((c_gui_game_results_data *)datasource)->player_count)
                        player = (short)((c_gui_game_results_data *)datasource)->m_element_handle_to_game_results_player_index_mapping[slot];
                    result_player = player;
                } else if (list_name == _string_id_gui__teams_list && datasource) {
                    long team;
                    if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_gui__team_color, &team)) {
                        c_gui_game_results_data *results_data = (c_gui_game_results_data *)find_data(_string_id_gui__player_list, 0);
                        if (results_data)
                            result_player = gui_game_results_data_get_mvp_index(results_data, team);
                    }
                }
                if (result_player != -1)
                    selected_player = (const s_player_identifier *)&results->players[result_player].identifier;
            }
        }
        if (local_player && selected_player) {
            c_load_player_select_screen_message *load = (c_load_player_select_screen_message *)user_interface_malloc_tracked(sizeof(c_load_player_select_screen_message), 0, 0);
            if (load) {
                long layer = this->m_name;
                e_controller_index controller = message->get_controller();
                c_load_player_select_screen_message *posted = new (load) c_load_player_select_screen_message(
                    _string_id_gui__carnage_report_player_details, controller, this->get_render_window(), layer, local_player, selected_player, true);
                if (posted) {
                    posted->set_parent_screen_index(this->m_screen_index);
                    ::user_interface_messaging_post((c_message const *)posted);
                    handled = true;
                }
            }
        } else {
            ::user_interface_play_sound(_ui_global_sound_effect_failure, this->m_definition.sound_override_reference_index);
        }
    }
    if ((unsigned char)handled == 0)
        handled = false;
    return handled;
}

// @address 0x4b0488 ?get_render_data_size@c_gui_screen_carnage_report@@MAA?AW4e_render_data_size@@XZ
e_render_data_size c_gui_screen_carnage_report::get_render_data_size()
{
    return k_render_data_size_large;
}

// @address 0x4dffd8 ?create_bitmap_widget@c_gui_screen_carnage_report@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_screen_carnage_report::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__map_image)
        return new (0, 0, _ui_allocation_marker_dummy) c_gui_custom_bitmap_widget();
    return new (0, 0, _ui_allocation_marker_dummy) c_gui_bitmap_widget();
}

static __forceinline short carnage_report_get_campaign_difficulty()
{
    return game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

// @address 0x4ef988 ?update@c_gui_screen_carnage_report@@UAAXK@Z
void c_gui_screen_carnage_report::update(unsigned long current_milliseconds)
{
    if (!transitioning_out())
    {
        long current_page_name = get_current_page_name();
        long current_report_type = m_mode;
        if (current_report_type == _mode_none)
        {
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        }
        else if (current_report_type == _mode_multiplayer)
        {
            const c_game_results *results = user_interface_networking_get_final_game_results();
            c_gui_list_widget *players_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__player_list);
            c_gui_list_widget *teams_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__teams_list);
            c_gui_data *columns_data = find_data(_string_id_gui__page_columns, 0);
            c_gui_model_widget *model_widget = (c_gui_model_widget *)get_child_widget(_gui_model, _string_id_gui__player_model);
            if (results == 0)
            {
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            }
            else if (players_list != 0 && teams_list != 0 && columns_data != 0)
            {
                bool show_teams = results->teams_enabled && current_page_name == _string_id_gui__page_results;
                players_list->set_visible(!show_teams);
                teams_list->set_visible(show_teams);
                if (show_teams && !teams_list->within_focus_chain())
                {
                    c_gui_data *team_data = (teams_list)->get_data();
                    long first_handle = team_data != 0 ? team_data->get_first_element_handle() : -1;
                    (this)->transfer_focus_to_list(teams_list, first_handle, false, false);
                }
                else if (!show_teams && !players_list->within_focus_chain())
                {
                    c_gui_data *player_data = (players_list)->get_data();
                    long first_handle = player_data != 0 ? player_data->get_first_element_handle() : -1;
                    (this)->transfer_focus_to_list(players_list, first_handle, false, false);
                }
                c_gui_widget *header_group = get_child_widget(_gui_group, _string_id_gui__game_summary);
                if (header_group != 0)
                {
                    c_gui_widget *teams_header = header_group->get_child_widget(_gui_text, _string_id_gui__mvp);
                    c_gui_widget *players_header = header_group->get_child_widget(_gui_text, _string_id_gui__victor);
                    header_group->set_visible(current_page_name == _string_id_gui__page_results);
                    teams_header->set_visible(show_teams);
                    players_header->set_visible(!show_teams);
                }
                gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_default, current_page_name);
            }

            c_gui_game_results_data *results_data = (c_gui_game_results_data *)find_data(_string_id_gui__player_list, 0);
            long current_player_index = m_mvp_index;
            long target_player_index = results_data != 0 ? gui_game_results_data_get_mvp_index(results_data, -1) : -1;
            if (model_widget != 0 && results != 0 && target_player_index != -1 && target_player_index != current_player_index &&
                results->players[target_player_index].exists)
            {
                if (results->teams_enabled)
                    model_widget->set_player_appearance(
                        &results->players[target_player_index].configuration.client.appearance,
                        results->players[target_player_index].configuration.host.results_team_index);
                else
                    model_widget->set_player_appearance(
                        &results->players[target_player_index].configuration.client.appearance, -1);
                m_mvp_index = target_player_index;
            }

            bool show_rematch_timer = false;
            if (network_life_cycle_in_matchmaking())
            {
                s_life_cycle_matchmaking_progress progress;
                network_life_cycle_get_matchmaking_progress(&progress);
                g_user_interface_matchmaking_progress = progress;
                if (progress.type == _life_cycle_matchmaking_progress_post_match)
                    show_rematch_timer = progress.countdown_started;
            }
            c_gui_widget *rematch_widget = get_child_widget(_gui_text, _string_id_gui__timer_next_match);
            if (rematch_widget != 0)
                rematch_widget->set_visible(show_rematch_timer);

            bool button_key_set = false;
            if ((g_saved_game_files_globals.flags & FLAG(_last_game_film_saved_by_user_bit)) != 0)
            {
                gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_button_key, _string_id_gui__button_key_pgcr_user_saved_film);
                button_key_set = true;
            }
            if (!button_key_set)
                gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_button_key, _string_id_gui__button_key_default);
        }
        else if (current_report_type == _mode_campaign)
        {
            c_gui_list_widget *players_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__player_list);
            players_list->set_visible(true);
            gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_default, current_page_name);
            c_gui_widget *summary_group = get_child_widget(_gui_group, _string_id_gui__game_summary);
            if (summary_group != 0)
            {
                bool show_summary = current_page_name == _string_id_gui__campaign_results;
                summary_group->set_visible(show_summary);
                if (show_summary)
                {
                    c_gui_bitmap_widget *difficulty_bitmap = (c_gui_bitmap_widget *)get_child_widget(
                        _gui_bitmap, _string_id_gui__difficulty_image);
                    if (difficulty_bitmap != 0)
                        difficulty_bitmap->set_sprite_frame(carnage_report_get_campaign_difficulty());
                    c_gui_custom_bitmap_widget *map_bitmap = (c_gui_custom_bitmap_widget *)get_child_widget(
                        _gui_bitmap, _string_id_gui__map_image);
                    if (map_bitmap != 0)
                        map_bitmap->set_map_image(_custom_map_image_type_normal, (e_map_id)game_globals->options.map_id, true);
                }
            }
        }
    }
    c_gui_screen_widget::update(current_milliseconds);
}

typedef char carnage_countdown_timer_offset[(offsetof(s_life_cycle_matchmaking_progress, countdown_timer) == 0x54) ? 1 : -1];
typedef char carnage_progress_size[(sizeof(s_life_cycle_matchmaking_progress) == 248) ? 1 : -1];

typedef char carnage_scenario_cs_script_data_offset[(offsetof(scenario, cs_script_data) == 0x424) ? 1 : -1];
typedef char carnage_point_position_offset[(offsetof(cs_point, position) == 0x20) ? 1 : -1];
typedef char carnage_point_facing_offset[(offsetof(cs_point, facing) == 0x34) ? 1 : -1];
typedef char carnage_top_medals_allocation_size[(sizeof(void *) != 4 || ((sizeof(c_gui_top_medals_data) == 0x11c))) ? 1 : -1];
typedef char carnage_campaign_metagame_allocation_size[(sizeof(void *) != 4 || ((sizeof(c_gui_campaign_results_data) == 0x120))) ? 1 : -1];
