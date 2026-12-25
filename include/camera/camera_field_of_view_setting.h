#ifndef CAMERA_CAMERA_FIELD_OF_VIEW_SETTING_H
#define CAMERA_CAMERA_FIELD_OF_VIEW_SETTING_H

// PC: the Field of View setting ([display] field_of_view, HALO3_FOV; live: Start Menu > Settings > Gameplay / HUD).
//
// Halo 3's player view is 70 degrees wide (the biped's camera field of view, k_default_horizontal_field_of_view). The game
// measures it across a 4:3 frame (k_observer_default_aspect_ratio) and the renderer narrows the vertical by 0.785
// (render_camera_build), which comes to about 70 degrees across a 16:9 screen; the setting's 90 comes to
// about 89. The setting multiplies the player's horizontal view by degrees / 70, zoom levels included (a 2x zoom is
// 2x of the wider view):
// - first_person_camera.cpp: on foot and in first-person seats;
// - following_camera.cpp: the third-person vehicle camera.
// The weapon in hand widens with it, as Halo 3 draws it: its camera is the player's view narrowed by
// c_first_person_view::m_fov_scale (render_player_view_setup_first_person_camera), so a wider view shows it smaller.
// The reticle stays on the aim at any width: observer_result_compute_parameters places it by the view's tangent.
// Cinematics, the dead camera, Theater's and Forge's flying cameras are left as they were.

#if !defined(_XBOX) || defined(__clang__)
extern "C" float __cdecl port_config_field_of_view(void); // degrees, 70 .. 90

// The factor on the player's horizontal view: 1 at 70 degrees, 90/70 at 90.
static inline float camera_field_of_view_setting_scale(void)
{
    return port_config_field_of_view() / 70.0f;
}
#else
static inline float camera_field_of_view_setting_scale(void) { return 1.0f; }
#endif

#endif // CAMERA_CAMERA_FIELD_OF_VIEW_SETTING_H
