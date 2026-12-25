#include "interface/user_interface_matchmaking_progress.h"
#include "game/campaign_metagame_globals.h"
#ifndef INTERFACE_GUI_SCREEN_CARNAGE_REPORT_EXTERNS_H
#define INTERFACE_GUI_SCREEN_CARNAGE_REPORT_EXTERNS_H

#include "cseries/cseries_unicode.h"

// External dependencies used by gui_screen_carnage_report.
#include "math/real_math_types.h"
template<long k_maximum_count> class c_static_wchar_string;
class c_gui_widget;
struct cs_point;

extern "C" bool parse_xml_level(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_time_completed(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_skulls(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_difficulty_multiplier(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_skulls_multiplier(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_subtotal(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_time_bonus(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_total_multipliers(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_total_score(void *context, wchar_t *buffer, long buffer_length);
extern "C" void string_list_get_interface_string(long tag_index, long string_id, c_static_wchar_string<1024> *string);
extern "C" c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
extern "C" c_gui_widget *gui_widget_get_next_widget_of_type(c_gui_widget *widget, long type);
extern "C" short point_distance(const cs_point *);
extern "C" float mission_dialogue_play_line_at_point(const real_point3d *, const real_vector3d *, long, long);

class c_gui_screen_widget;
#include "game/game_globals_storage.h"
struct s_campaign_metagame_runtime_globals;

#endif // INTERFACE_GUI_SCREEN_CARNAGE_REPORT_EXTERNS_H
