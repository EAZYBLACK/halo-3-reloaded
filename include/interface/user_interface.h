#ifndef INTERFACE_USER_INTERFACE_H
#define INTERFACE_USER_INTERFACE_H

// Functions defined in tu/interfacelibxbox/user_interface.cpp.

extern bool g_user_interface_is_alpha;
// TU2 (12070): 0x8e6935, guessed name; picks the "title" id of /gameapi/ URLs (see online_url_get_title_string)
extern bool g_user_interface_is_alternate_title;
extern bool g_eula_accepted;

class c_gui_data;
struct s_user_interface_shared_globals;
#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_user_interface_tag_globals
{
    s_tag_reference shared_globals;
    s_tag_reference multiplayer_variant_settings_interface_reference;
    s_tag_reference game_hopper_strings;
    c_typed_tag_block<s_tag_reference> gui_widget_blocks; // March 836761d4/836761ec: count at +0x30, references at +0x34.
};

typedef char user_interface_tag_globals_screens_offset[(offsetof(s_user_interface_tag_globals, gui_widget_blocks) == 0x30) ? 1 : -1];

void user_interface_update(float shell_seconds_elapsed);
const s_user_interface_tag_globals *user_interface_tag_globals_try_and_get(void);
c_gui_data *interface_get_global_datasource(long identifier);
bool get_alpha_is_locked_down(void);
bool get_alpha_is_internal_beta(void);

// Shared by tu/interfacelibxbox/user_interface.cpp and tu/networkinglibxbox/network_session.cpp.
static __forceinline bool get_alpha_is_internal()
{
    bool internal = false;
    if (!g_user_interface_is_alpha || g_eula_accepted)
        internal = true;
    return internal;
}
struct s_user_interface_shared_globals const * user_interface_shared_tag_globals_try_and_get(void);

union rectangle2d;

extern "C" void user_interface_update_toast_position(void);
extern "C" void user_interface_get_projection_plane_distances(float *near_clip_plane_distance, float *projection_plane_distance, float *far_clip_plane_distance);
extern "C" bool get_alpha_is_external_beta(void);
extern "C" bool get_alpha_custom_games_disabled(void);
extern "C" void user_interface_render(long controller, long user_index, long window,
    const rectangle2d *viewport_bounds, long rasterizer_render_surface, bool is_screenshot);
extern "C" bool attract_mode_should_start(void);
extern "C" void user_interface_get_number_of_render_windows(long user_index, long *horizontal_window_count, long *vertical_window_count);

void user_interface_initialize(void);
void user_interface_dispose(void);
void user_interface_initialize_for_new_map(void);
extern "C" void user_interface_dispose_from_old_map(void);

#endif // INTERFACE_USER_INTERFACE_H
