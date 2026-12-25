#include "rasterizer/rasterizer_device_states.h"
#ifndef INCLUDE_INTERFACE_CHUD_CHUD_RENDER_DEPENDENCIES_H
#define INCLUDE_INTERFACE_CHUD_CHUD_RENDER_DEPENDENCIES_H

#include "rasterizer/rasterizer_floating_point_depth.h"
#include "game/player_control_globals.h"

struct s_widget_geometry;
struct s_saved_film_history_archive_record;
#include "game/campaign_metagame.h"
#include "game/players_global_data.h"
struct s_campaign_metagame_runtime_globals;
extern "C" void cortana_effect_draw_tentacle_geometry(long tentacle_index, long strip_count, float offset, float scale, s_widget_geometry *geometry);
extern "C" int saved_film_history_record_manager_chapter_count(const s_saved_film_history_archive_record *entries);
extern "C" bool campaign_metagame_is_enabled(void);
extern "C" float campaign_metagame_scenario_completion_multiplier_get(long tick_count, float *optional_threshold_minutes);
extern "C" float campaign_metagame_scenario_subtotal_multiplier_get(void);

// Shared renderer state and constant-pool anchors used by CHUD.
extern "C" {
extern long g_rasterizer_current_z_buffer_mode;
}

#endif // INCLUDE_INTERFACE_CHUD_CHUD_RENDER_DEPENDENCIES_H
