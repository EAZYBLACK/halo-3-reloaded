#ifndef INTERFACE_CHUD_CHUD_NAVPOINTS_H
#define INTERFACE_CHUD_CHUD_NAVPOINTS_H

// Functions defined in tu/interfacelibxbox/chud_navpoints.cpp that other units call.

#include "interface/chud/chud_draw_types.h"

union real_rectangle2d;

extern "C" void chud_deactivate_team_nav_point_with_flag(short team_index, short flag_index);
extern "C" bool chud_build_text_geometry(s_widget_geometry *result_geometry, const wchar_t *text,
    long text_widget_font, unsigned char center, float character_scale, const real_rectangle2d *pixel_clip);

extern "C" long g_chud_navpoint_companion_search_timer;

class c_chud_navpoint_manager;

extern "C" void chud_navpoint_manager_draw(c_chud_navpoint_manager *manager, long user_index);

#endif // INTERFACE_CHUD_CHUD_NAVPOINTS_H
