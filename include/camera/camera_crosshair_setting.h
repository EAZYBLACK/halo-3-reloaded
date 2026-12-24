#ifndef CAMERA_CAMERA_CROSSHAIR_SETTING_H
#define CAMERA_CAMERA_CROSSHAIR_SETTING_H

// PC: the Crosshair Position setting ([display] crosshair_position, HALO3_CROSSHAIR_POSITION; live: Start Menu >
// Settings > Gameplay / HUD).
//
// Retail Halo 3 places the first-person reticle below center by setting command->focus_offset.j (observer view_offset
// vertical) to global_game_globals->player_control[0].crosshair_location.y in c_first_person_camera::update. That
// single offset drives the camera's upward pitch tilt and direction_error (observer_result_compute_parameters), the
// CHUD crosshair/reticle/damage-indicator projection (chud_draw.cpp), the first-person weapon viewmodel downward pitch
// (first_person_weapons_compute_view_offset_matrix), and motion blur's radial center. Zeroing command->focus_offset.j
// centers the camera, aim, and reticle while keeping focus_offset.i (1.0f, CHUD first_person_theta) intact.
//
// Halo 3's first-person weapon and arm meshes were authored assuming that downward pitch rotation: zeroing it on the
// viewmodel pitches the gun up into the middle of the screen and lifts unfinished left forearm/elbow geometry into view
// (especially at wider PC FOVs). Keep 0 deg pitch when Centered (so both the barrel and first-person firing/muzzle
// markers remain 100% parallel to the centered aim vector) and apply a pure vertical Z drop in camera space, which
// drops the close-up left elbow off-screen while keeping the gun aimed straight at center.

#if !defined(_XBOX) || defined(__clang__)
extern "C" int __cdecl port_config_centered_crosshair(void); // 0 lowered (Halo 3's own), 1 centered

static inline float camera_crosshair_setting_vertical_offset(float lowered_y)
{
    return port_config_centered_crosshair() ? 0.0f : lowered_y;
}

static inline float camera_crosshair_setting_viewmodel_z_offset(void)
{
    return port_config_centered_crosshair() ? -0.018f : 0.0f;
}
#else
static inline float camera_crosshair_setting_vertical_offset(float lowered_y) { return lowered_y; }
static inline float camera_crosshair_setting_viewmodel_z_offset(void) { return 0.0f; }
#endif

#endif // CAMERA_CAMERA_CROSSHAIR_SETTING_H
