// interfacelibxbox/chud_navpoints.obj: from the records 0x132cd0 0x133240 0x133368 0x2902a0 0x2f2908 0x491a20 0x49de08 0x132640 0x132de8
// @flags /TP /O2
#include "camera/observer_globals_types.h"
// @address 0x12020cc ?g_observer_globals@@3PAUs_observer_globals@@A
#include "text/font_cache_types.h"
#include "game/player_mapping_types.h"
#include "units/unit_types.h"
#include "interface/chud/chud_globals_definitions.h"
#include "cseries/cseries_unicode.h"
#include "text/font_id_types.h"
#include "interface/chud/chud_user_data_types.h"
#include "scenario/scenario.h"
// @address 0x481d00 ??_Gc_draw_string@@UAAPAXI@Z
#include "math/real_math_types.h"
#include <string.h>
#include "game/game_globals_storage.h"
#include "math/real_math.h"
#include "objects/object_iterator.h"
// @address 0x1431b0 ?submit_navpoint@c_chud_navpoint_manager@@QAAXPAUs_chud_navpoint@@@Z
#include "memory/data.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "game/game.h"
#include "objects/objects.h"
#include "text/unicode.h"
#include "units/units.h"
#include "game/aim_assist.h"
#include "game/game_engine_util.h"
#include "networking/online/voice_xenon.h"
#include "text/draw_string.h"
#include "interface/chud/chud.h"
#include "interface/chud/chud_draw.h"
#include "game/game_engine_infection.h"
#include "interface/chud/chud_navpoints.h"
#include "game/player_in_game_iterator.h"
#include "interface/chud/utf32_types.h"
#include "game/game_engine_area_types.h"
#include "rasterizer/rasterizer_text_glyph_cache_types.h"
#include "game/players.h"
#include "memory/tls_globals.h"
#include "game/game_engine_scoring_globals.h"
#include "scenario/scenario_tag.h"
#include "interface/chud/chud_navpoint_types.h"
#include "scenario/scenario_cutscene_flag.h"
#include "game/game_engine_default.h"
#include "game/game_engine_area_set_types.h"
#include "game/game_engine_infection_globals.h"
#include "objects/object_header.h"
#include "text/font_cache_lock.h"
#include "game/game_engine_list.h"
#include <ppcintrinsics.h>
#include "game/game_engine_infection_types.h"
#include "text/font_character_types.h"
#include "interface/chud/chud_draw_string.h"
#include "interface/chud/chud_persistent_global_data.h"
struct biped_datum;

#include "game/player_mapping_inlines.h"
#include "rasterizer/rasterizer.h"

void c_chud_navpoint_manager::submit_scripted_navpoints(long user_index)
{
    long player_index = player_index_from_user_index_render(user_index);
    if (player_index != -1) {
        for (long scripted_navpoint_index = 0; scripted_navpoint_index < scripted_navpoint_count; scripted_navpoint_index++) {
            long cutscene_flag_index = m_scripted_navpoints[scripted_navpoint_index];
            if (cutscene_flag_index != -1) {
                const scenario_cutscene_flag *cutscene_flag =
                    &global_scenario->cutscene_flags[cutscene_flag_index];
                const real_point3d *position = &cutscene_flag->position;

                s_chud_navpoint navpoint;
                const real_vector3d up = { 0.0f, 0.0f, 1.0f };
                point_from_line3d(position, &up, m_scripted_navpoint_vertical_offsets[scripted_navpoint_index], &navpoint.position_worldspace);
                navpoint.navpoint_identifier = scripted_navpoint_index;
                navpoint.arrow_type = _chud_navpoint_arrow_type_objective;
                navpoint.icon_type = -1;
                navpoint.color_type = _chud_navpoint_color_type_normal;
                navpoint.flags = (FLAG(_chud_navpoint_draw_offscreen_bit) | FLAG(_chud_navpoint_show_on_motion_sensor_bit) | FLAG(_chud_navpoint_can_display_distance_bit));
                navpoint.alpha = 1.0f;
                navpoint.navpoint_text[0] = 0;

                submit_navpoint(&navpoint);
            }
        }
    }
}

// Stores key in the cache: refreshes the entry with the same id when there
// is one, else takes the first free slot, else evicts the oldestIndex entry.
void c_chud_navpoint_manager::submit_navpoint(s_chud_navpoint *navpoint)
{
  c_chud_navpoint_manager *manager = this;
  game_time_globals_definition *timeGlobals;
  int oldestIndex;
  int oldestTime;
  int entryIndex;
  c_chud_navpoint_manager::s_managed_navpoint *entry;

  for (entryIndex = 0; entryIndex < 20; entryIndex++) {
    if (manager->m_managed_navpoints[entryIndex].valid && manager->m_managed_navpoints[entryIndex].navpoint_identifier == navpoint->navpoint_identifier) {
      if (entryIndex != -1) {
        memcpy(&manager->m_managed_navpoints[entryIndex], navpoint, sizeof(*navpoint));
        manager->m_managed_navpoints[entryIndex].last_valid_tick = tls_game_time_globals()->time;
        return;
      }
      break;
    }
  }
  oldestIndex = -1;
  timeGlobals = tls_game_time_globals();
  oldestTime = timeGlobals->time;
  int newIndex = -1;
  for (entryIndex = 0; entryIndex < 20; entryIndex++) {
    if (!manager->m_managed_navpoints[entryIndex].valid) {
      newIndex = entryIndex;
      break;
    }
    if (manager->m_managed_navpoints[entryIndex].last_valid_tick < oldestTime) {
      oldestTime = manager->m_managed_navpoints[entryIndex].last_valid_tick;
      oldestIndex = entryIndex;
    }
  }
  if (newIndex == -1) {
    newIndex = oldestIndex;
    if (newIndex == manager->named_player_managed_navpoint_index) {
      manager->named_player_index = -1;
      manager->named_player_managed_navpoint_index = -1;
    }
  }
  entry = &manager->m_managed_navpoints[newIndex];
  memcpy(entry, navpoint, sizeof(*navpoint));
  entry->flash_type = -1;
  entry->valid = true;
  entry->flash_timer = 0;
  entry->last_valid_tick = timeGlobals->time;
}


long c_chud_navpoint_manager::determine_distanced_navpoint(long user_index)
{
    real_vector3d cameraForward = observer_get_camera(user_index)->forward;
    real_point3d cameraPosition = observer_get_camera(user_index)->position;
    float maximumAngle = 0.017453292f * 10.0f;
    long closestIndex = -1;
    float closestAngle = maximumAngle;
    for (long index = 0; index < 20; index++) {
        c_chud_navpoint_manager::s_managed_navpoint *entry = &m_managed_navpoints[index];
        if (entry->valid && ((long)entry->flags & FLAG(_chud_navpoint_can_display_distance_bit)) != 0) {
            real_vector3d direction;
            vector_from_points3d(&cameraPosition, &entry->position_worldspace, &direction);
            normalize3d(&direction);
            float angle = angle_between_vectors3d(&direction, &cameraForward);
            if (angle < closestAngle) {
                closestAngle = angle;
                closestIndex = index;
            }
        }
    }
    return closestIndex;
}

// @address 0x308750 ?submit_nav_points@c_infection_engine@@UBAXJJ@Z
// The direct debug body is 82e0d8e0; the automatic campaign-navpoints pairing is a false lead.


extern "C" {

}

void c_infection_engine::submit_nav_points(long user_index, long named_player_index) const
{
    long player_index = player_index_from_user_index_render(user_index);
    c_game_engine::submit_nav_points(user_index, named_player_index);
    if (!player_is_zombie(player_index))
    {
        c_area *selected_area = ((game_engine_infection_engine_globals *)tls_game_engine_globals())->infection.safe_havens.find_selected_area();
        if (selected_area)
        {
            s_chud_navpoint navpoint;
            navpoint.flags = FLAG(_chud_navpoint_draw_offscreen_bit);
            navpoint.navpoint_identifier = 0;
            navpoint.arrow_type = _chud_navpoint_arrow_type_objective;
            navpoint.icon_type = _chud_navpoint_icon_type_destination;
            navpoint.color_type = _chud_navpoint_color_type_normal;
            navpoint.alpha = 1.0f;
            navpoint.navpoint_text[0] = 0;
            selected_area->get_center(&navpoint.position_worldspace);
            if (user_index >= 0 && user_index < 4)
                chud_persistent_user_data()[user_index].m_navpoint_manager.submit_navpoint(&navpoint);
        }
    }
}

// Removes the navpoint with this id from every user's list (the lists are kept packed: the last entry moves into the hole).


// @address 0x4a8c98 chud_deactivate_team_nav_point_with_flag
extern "C" void chud_deactivate_team_nav_point_with_flag(short team_index, short flag_index)
{
  for (long list_index = 0; list_index < 4; list_index++) {
    c_chud_navpoint_manager *list = &chud_persistent_user_data()[list_index].m_navpoint_manager;
    if (team_index != -1) {
      if (flag_index != -1) {
        for (long index = 0; index < list->scripted_navpoint_count; index++) {
          if ((short)list->m_scripted_navpoints[index] == flag_index) {
            if (index + 1 < list->scripted_navpoint_count) {
              list->m_scripted_navpoints[index] = list->m_scripted_navpoints[list->scripted_navpoint_count - 1];
              list->m_scripted_navpoint_vertical_offsets[index] = list->m_scripted_navpoint_vertical_offsets[list->scripted_navpoint_count - 1];
            }
            list->scripted_navpoint_count = list->scripted_navpoint_count - 1;
          }
        }
      }
    }
  }
}
// 0x49de08 chud_build_text_geometry: measures a string into a widget geometry.
extern "C" {
}
// @address 0x7dc538 hardware_character_cache_globals
typedef char navpoints_draw_string_size[(sizeof(void *) != 4 || ((sizeof(c_draw_string) == 0x100))) ? 1 : -1];

// @address 0x4b5100 chud_build_text_geometry
extern "C" bool chud_build_text_geometry(s_widget_geometry *result_geometry, const wchar_t *text, long text_widget_font,
    unsigned char center, float character_scale, const real_rectangle2d *pixel_clip)
{
    result_geometry->quad_count = 0;
    bool result = false;
    c_chud_draw_string draw;
    c_font_cache_base cache;
    rectangle2d bounds;
    bounds.x0 = 0;
    bounds.y0 = 0;
    bounds.x1 = 1000;
    bounds.y1 = 1000;
    long font = (text_widget_font > _terminal_font ? text_widget_font : _terminal_font) < _main_menu_font ? (text_widget_font > _terminal_font ? text_widget_font : _terminal_font) : _main_menu_font;
    draw.m_font_id = (e_font_id)font;
    draw.m_styled_font_header = font_get_header(font);
    draw.m_style = _text_style_plain;
    draw.m_justification = center ? _text_justification_center : _text_justification_left;
    draw.m_widget_geometry = result_geometry;
    draw.set_bounds(&bounds);
    draw.m_character_scale = character_scale;
    if (pixel_clip != 0) {
        draw.m_pixel_clip = *pixel_clip;
    }
    if (draw.precache_wchar_string_for_font(&cache, text, (e_font_id)text_widget_font)) {
        rectangle2d text_bounds;
#if !defined(_XBOX) || defined(__clang__)
        draw.m_flags.set(c_draw_string::_text_flag_hud_line_bounds, true);
#endif
        draw.compute_wchar_string_bounds(&cache, text, &bounds, &text_bounds);
        draw.c_draw_string::draw(&cache, text);
        result_geometry->bounds.x0 = (float)(double)bounds.x0;
        result_geometry->bounds.x1 = (float)(double)bounds.x1;
        result_geometry->bounds.y0 = (float)(double)bounds.y0;
        result_geometry->bounds.y1 = (float)(double)bounds.y1;
        long invalid_texture;
        const long *active_font;
        const s_hardware_character_cache_globals *glyph_globals = &hardware_character_cache_globals;
        if (glyph_globals->initialized)
            active_font = &glyph_globals->hardware_format;
        else {
            invalid_texture = -1;
            active_font = &invalid_texture;
        }
        long texture_handle = *active_font;
        result_geometry->texture_address_mode = c_rasterizer::_sampler_address_border;
        result_geometry->texture_reference = texture_handle;
        result = true;
    }

    return result;
}

extern "C" {
// @address 0x11bccf0 g_chud_navpoint_companion_search_timer
long g_chud_navpoint_companion_search_timer;
}

// @address 0x142d58 chud_navpoint_manager_submit_campaign_navpoints
extern "C" void chud_navpoint_manager_submit_campaign_navpoints(c_chud_navpoint_manager *manager, long user_index, long named_player_index)
{
    long player_index = player_index_from_user_index_render(user_index);
    if (tls_game_globals()->options.game_mode == _game_mode_campaign && !game_is_cooperative() && manager->show_arbiter_ai_navpoint) {
        long object_index = manager->cached_arbiter_unit_index;
        if (object_index == -1 || !object_try_and_get_and_verify_type(object_index, _object_mask_unit) || !unit_is_arbiter(object_index))
            manager->cached_arbiter_unit_index = -1;
        if (manager->cached_arbiter_unit_index == -1) {
            if (!g_chud_navpoint_companion_search_timer) {
                c_object_iterator<biped_datum> objects;
                objects.begin(_object_mask_biped, FLAG(_object_header_active_bit));
                while (objects.next()) {
                    long candidate = objects.get_index();
                    if (unit_is_arbiter(candidate)) {
                        manager->cached_arbiter_unit_index = candidate;
                        break;
                    }
                }
                g_chud_navpoint_companion_search_timer = tls_game_time_globals()->tick_rate;
            } else {
                --g_chud_navpoint_companion_search_timer;
            }
        }
    } else {
        manager->cached_arbiter_unit_index = -1;
    }
    if (player_index != -1) {
        c_player_in_game_iterator players;
        players.begin();
        long team = (*datum_get<player_datum>(tls_player_data(), player_index)).configuration.host.team_index;
        long waypoint_index = 0;
        while (players.next()) {
            long other_player_index = players.m_player_iterator.m_iterator.index;
            if (other_player_index != player_index) {
                player_datum *player = players.m_player_iterator.m_datum;
                if (team == player->configuration.host.team_index) {
                    bool valid = false;
                    s_chud_navpoint navpoint;
                    navpoint.alpha = 1.0f;
                    navpoint.navpoint_identifier = other_player_index;
                    navpoint.arrow_type = _chud_navpoint_arrow_type_player;
                    navpoint.icon_type = -1;
                    navpoint.color_type = _chud_navpoint_color_type_normal;
                    navpoint.navpoint_text[0] = 0;
                    s_player_navpoint_data *waypoint = &c_chud_manager::x_persistent_global_data->m_campaign_player_navpoint_data[waypoint_index];
                    c_static_wchar_string<4> name;
                    navpoint.flags = (other_player_index == named_player_index) ? 32 : 0;
                    ustrnzcpy_inline(name.get_buffer(), player->configuration.client.appearance.service_tag, 4);
                    ustrnzcpy(navpoint.navpoint_text, name.get_string(), 4);
                    if (player->unit_index != -1) {
                        unit_get_head_position(player->unit_index, &navpoint.position_worldspace);
                        const real_vector3d up = { 0.0f, 0.0f, 1.0f };
            point_from_line3d(&navpoint.position_worldspace, &up, 0.075f, &navpoint.position_worldspace);
                        valid = true;
                        if (voice_lifecycle_in_game() && voice_player_is_talking((unsigned short)other_player_index)) {
                            navpoint.flags |= FLAG(_chud_navpoint_speaking_bit);
                        } else {
                            switch (waypoint->current_navpoint_action) {
                            case _player_navpoint_action_firing: navpoint.flags |= FLAG(_chud_navpoint_firing_bit); break;
                            case _player_navpoint_action_talking: navpoint.flags |= FLAG(_chud_navpoint_speaking_bit); break;
                            case _player_navpoint_action_taking_damage: navpoint.flags |= FLAG(_chud_navpoint_taking_damage_bit); break;
                            }
                        }
                    } else {
                        if (waypoint->last_living_location_valid && waypoint->total_time_to_respawn_in_ticks) {
                            navpoint.position_worldspace = waypoint->last_living_location;
                            valid = true;
                        } else if (player->dead_unit_index != -1 &&
                            game_time_get() - ((unit_datum *)object_get(player->dead_unit_index))->unit.time_of_death < game_seconds_to_ticks_integer(3))
                            {
                            unit_get_head_position(player->dead_unit_index, &navpoint.position_worldspace);
                            const real_vector3d up = { 0.0f, 0.0f, 1.0f };
                            point_from_line3d(&navpoint.position_worldspace, &up, 0.075f, &navpoint.position_worldspace);
                            valid = true;
                        }
                        navpoint.icon_type = _chud_navpoint_icon_type_dead_teammate;
                        navpoint.color_type = _chud_navpoint_color_type_dead;
                    }
                    if (valid) manager->submit_navpoint(&navpoint);
                }
            }
            ++waypoint_index;
        }
        if (manager->cached_arbiter_unit_index != -1) {
            s_chud_navpoint navpoint;
            navpoint.alpha = 1.0f;
            navpoint.navpoint_identifier = manager->cached_arbiter_unit_index;
            navpoint.arrow_type = _chud_navpoint_arrow_type_player;
            navpoint.icon_type = -1;
            navpoint.color_type = _chud_navpoint_color_type_normal;
            navpoint.flags = 0;
            navpoint.navpoint_text[0] = 0;
            unit_get_head_position(manager->cached_arbiter_unit_index, &navpoint.position_worldspace);
            const real_vector3d up = { 0.0f, 0.0f, 1.0f };
                        point_from_line3d(&navpoint.position_worldspace, &up, 0.075f, &navpoint.position_worldspace);
            manager->submit_navpoint(&navpoint);
        }
    }
}

// ---- 0x132640 c_chud_navpoint_manager::update ----

extern "C" {
// @address 0x1318 k_two_string_format
}
// @address 0x21368 k_minus_sign_string
// @rdata 0x82021368..0x8202136c
const wchar_t k_minus_sign_string[] = L"-";
// @rdata-end


// @address 0x1425b0 ?update@c_chud_navpoint_manager@@QAAXJ@Z
void c_chud_navpoint_manager::update(long user_index)
{
    long game_time = game_time_get();
    long target = -1;
    long player_index = player_index_from_user_index_render(user_index);
    if (player_index != -1) {
        long object_index = (*datum_get<player_datum>(tls_player_data(), player_index)).unit_index;
        if (object_index != -1) {
            unit_datum *object = (unit_datum *)object_get(object_index);
            if (object->unit.aim_assist_data.object_index != -1) {
                long candidate = object->unit.aim_assist_data.player_index;
                if (candidate != -1) {
                    target = candidate;
                }
            }
        }
    }
    if (target == -1)
        target = player_aim_assist_get_player_under_crosshair(user_index);
    long engine_index = tls_game_engine_globals()->game_engine_index;
    int invalid_engine_index = 0;
    if (engine_index < 1)
        invalid_engine_index = 1;
    else if (engine_index > _game_engine_type_infection)
        invalid_engine_index = 1;
    if (!invalid_engine_index && game_engines[engine_index] &&
        player_index_from_user_index_render(user_index) != -1)
        current_game_engine()->submit_nav_points(user_index, target);
    submit_scripted_navpoints(user_index);
    if (tls_game_globals()->options.game_mode == _game_mode_campaign)
        chud_navpoint_manager_submit_campaign_navpoints(this, user_index, target);
    long distanced = determine_distanced_navpoint(user_index);
    long first = -1;
    if (target != -1) {
        long scan_index = 0;
        c_chud_navpoint_manager::s_managed_navpoint *scan = m_managed_navpoints;
        do {
            if (scan->valid && ((long)scan->flags & FLAG(_chud_navpoint_name_bit)) != 0) {
                first = scan_index;
                break;
            }
            scan_index++;
            scan++;
        } while (scan_index < 20);
    }
    float fade_out_time = 0.25f;
    float label_fade_in_fast_time = 0.25f;
    float label_fade_in_slow_time = 0.125f;
    float label_fade_out_fast_time = 0.5f;
    float label_fade_out_slow_time = 0.25f;
    for (long i = 0; i < 20; i++) {
        c_chud_navpoint_manager::s_managed_navpoint *entry = &m_managed_navpoints[i];
        const float &entry_z = entry->position_worldspace.z;
        if (entry->valid) {
            bool fresh = game_time - entry->last_valid_tick <= 0;
            if (!fresh) {
                float tick = game_tick_length();
                entry->fade_alpha = entry->fade_alpha - tick / fade_out_time;
                if (entry->fade_alpha <= 0.0f) {
                    entry->valid = false;
                    if (i == named_player_managed_navpoint_index) {
                        named_player_index = -1;
                        named_player_managed_navpoint_index = -1;
                    }
                }
            } else {
                entry->fade_alpha = 1.0f;
            }
        }
        if (entry->valid) {
            if (target != -1 && i == first && named_player_managed_navpoint_index == -1) {
                unsigned short sort = entry->text[0];
                player_datum *player = datum_get<player_datum>(tls_player_data(), target);
                const wchar_t *alt = sort == 0 ? L"" : k_minus_sign_string;
                usnzprintf(named_player_name, 17, k_two_string_format, player->configuration.host.name, alt);
                float width = chud_get_string_width(6, named_player_name);
                named_player_name_width = width;
                if (width > 0.0f) {
                    name_theta = 0.0f;
                    named_player_index = target;
                    named_player_managed_navpoint_index = i;
                }
            }
            if (i == named_player_managed_navpoint_index) {
                if (first == i) {
                    if (entry->text[0] == 0)
                        name_theta += game_tick_length() / label_fade_in_slow_time;
                    else
                        name_theta += game_tick_length() / label_fade_in_fast_time;
                } else if (first == -1) {
                    name_theta -= game_tick_length() / label_fade_out_fast_time;
                } else {
                    name_theta -= game_tick_length() / label_fade_out_slow_time;
                }
                name_theta = PIN(name_theta, 0.0f, 1.0f);
                if (name_theta == 0.0f) {
                    named_player_index = -1;
                    named_player_managed_navpoint_index = -1;
                }
            }
        }
        if (entry->valid) {
            if (i == distanced && distanced_managed_navpoint_index == -1.0f) {
                distanced_theta = 0.0f;
                distanced_managed_navpoint_index = (float)i;
            }
            if ((float)i == distanced_managed_navpoint_index) {
                if (distanced == i) {
                    if (entry->text[0] == 0)
                        distanced_theta += game_tick_length() / label_fade_in_slow_time;
                    else
                        distanced_theta += game_tick_length() / label_fade_in_fast_time;
                } else if (distanced == -1) {
                    distanced_theta -= game_tick_length() / label_fade_out_fast_time;
                } else {
                    distanced_theta -= game_tick_length() / label_fade_out_slow_time;
                }
                distanced_theta = PIN(distanced_theta, 0.0f, 1.0f);
                {
                    const real_point3d *camera = &g_observer_globals->observers[user_index].result.position;
                    float dy = camera->y - entry->position_worldspace.y;
                    float dx = camera->x - entry->position_worldspace.x;
                    float dz = camera->z - entry_z;
                    double dist_feet = (double)(__fsqrts(dx * dx + dz * dz + dy * dy) * 3.048f);
                    usnzprintf(m_distanced_text, 10, L"%.1fm", dist_feet);
                    float width = chud_get_string_width(6, m_distanced_text);
                    m_distanced_text_width = width;
                    if (distanced_theta == 0.0f)
                        distanced_managed_navpoint_index = -1.0f;
                }
            }
        }
        if (entry->valid) {
            const s_chud_skin_info &limits = chud_globals->skins[chud_get_active_skin_index(user_index)];
            float dist = distance3d(&g_observer_globals->observers[user_index].result.position, &entry->position_worldspace);
            float min_scale = limits.waypoint_minimum_distance_scale;
            float max_scale = limits.waypoint_maximum_distance_scale;
            if (dist > 0.0001f)
                entry->scale = PIN(20.0f / dist, min_scale, max_scale);
            else
                entry->scale = max_scale;
            long flags = (long)entry->flags;
            long icon;
            if ((flags & FLAG(_chud_navpoint_speaking_bit)) != 0)
                icon = 4;
            else if ((flags & FLAG(_chud_navpoint_firing_bit)) != 0)
                icon = 2;
            else if ((flags & FLAG(_chud_navpoint_taking_damage_bit)) != 0)
                icon = 3;
            else if ((flags & FLAG(_chud_navpoint_standing_by_bit)) != 0)
                icon = 1;
            else
                icon = -1;
            if (icon != -1) {
                entry->flash_type = icon;
                entry->flash_timer = tls_game_time_globals()->tick_rate / 2;
            }
            else if (entry->flash_timer > 0 && --entry->flash_timer == 0)
                entry->flash_type = -1;
            if (entry->flash_type == 4 && entry->icon_type == -1)
                entry->icon_type = 0;
        }
    }
}
