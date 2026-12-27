#ifndef INTERFACE_USER_INTERFACE_UTILITIES_H
#define INTERFACE_USER_INTERFACE_UTILITIES_H

// Functions defined in tu/interfacelibxbox/user_interface_utilities.cpp.

#include "interface/user_interface_sound.h"

class c_gui_widget;
struct s_player_appearance;
enum e_experience_rank;
enum e_experience_grade;
template<long k_maximum_count> class c_static_wchar_string;

bool user_interface_get_player_rank_string(e_experience_rank experience_rank, e_experience_grade experience_grade, c_static_wchar_string<1024> *text);
bool user_interface_get_player_grade_string(e_experience_rank experience_rank, e_experience_grade experience_grade, bool use_short_string, bool succeeds_on_gradeless_rank,
    c_static_wchar_string<1024> *text);
bool user_interface_get_player_rank_and_grade_string(e_experience_rank experience_rank, e_experience_grade experience_grade, bool use_short_string,
    c_static_wchar_string<1024> *text);
bool user_interface_get_player_total_xp(long total_xp, c_static_wchar_string<1024> *text);
bool user_interface_get_bytes_size_string(long size_bytes, c_static_wchar_string<1024> *text);
bool user_interface_get_date_string(__int64 date, c_static_wchar_string<1024> *text);
bool user_interface_get_percentage_string(float ratio_value, c_static_wchar_string<1024> *text);

void tint_widget_to_change_color(c_gui_widget *widget, long change_color_index, bool change_color_is_team_color);
void user_interface_update_main_menu_character_model(const s_player_appearance *player_appearance);
extern "C" bool user_interface_global_string_get_and_parse_xml(long user_index, long screen_index, long id, wchar_t *parsed_text_buffer, long maximum_characters);
extern "C" long user_interface_get_player_appearance_biped(const s_player_appearance *player_appearance);
extern "C" int user_interface_precache_common_characters(long font);
extern "C" bool parse_timestamp(void *context, wchar_t *buffer, long buffer_length);

struct game_player_options;
union real_argb_color;
struct s_machine_identifier;

extern "C" real_argb_color *get_tint_color(int tint_color_type, int change_color_index, real_argb_color *tint_color);
extern "C" bool user_interface_global_string_get(int handle, unsigned short *text);
extern "C" bool user_interface_get_day_number(void *context, wchar_t *output, long capacity);
extern "C" bool user_interface_get_month_number(void *context, wchar_t *output, long capacity);
extern "C" bool user_interface_get_year_number(void *context, wchar_t *output, long capacity);
extern "C" void user_interface_build_local_machine_and_players(s_machine_identifier *local_machine_identifier, long *local_player_count,
    game_player_options *local_players);

extern "C" bool parse_day_of_week(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_day(void *context, wchar_t *buffer, long buffer_length);

#include "interface/experience_rank_types.h"
#include "interface/experience_grade_types.h"

enum e_tint_color_type
{
    k_tint_color_type_none = -1,
    _tint_color_type_text_widget_player,
    _tint_color_type_text_widget_team,
    _tint_color_type_bitmap_widget_player,
    _tint_color_type_bitmap_widget_team,
    k_tint_color_type_count
};

extern "C" {
extern long g_experience_rank_icon_element_handles[k_experience_rank_count][k_experience_grade_count];
}

#endif // INTERFACE_USER_INTERFACE_UTILITIES_H
