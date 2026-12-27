// blamlibxbox/game_engine_util.obj: from the records 0xa0a10 0x24ef98 0x24f120 0x24f198 0x24fb40 0x24fc40 0x24fce0 0x24fdd8 0x24fe90 0x250040 0x250160 0x250188 0x250230 0x277c80 0x278088
// @flags /TP /O2
#include "memory/data_types.h"
#include "memory/datum_index.h"
#include "objects/object_header_access.h"
#include "math/random_math_range.h"
#include "cseries/maximum.h"
#include "memory/tls_globals.h"
#include "game/game_globals.h"
#include "memory/static_arrays.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "tag_files/tag_types.h"
#include "cseries/cseries.h"
#include "game/game_engine.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_engine_current_entry.h"
#include "interface/user_interface_text.h"
#include "game/game_engine_simulation.h"
#include "objects/object_datum.h"
#include "text/unicode.h"
#include <wchar.h>
#include "game/weapon_set_types.h"
#include "game/statborg_entry_types.h"
#include "cache/cache_files.h"
#include "game/game_results.h"
#include "game/game_engine_event_data.h"
#include "scenario/scenario_tag.h"
#include "game/game_engine_default.h"
#include "game/game_engine_list.h"
#include "scenario/scenario.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "scenario/scenario_starting_profile.h"
#include "items/weapon_definitions.h"
#include "units/unit_types.h"
#include "tag_files/tag_groups.h"
#include "game/game_results_statistic_types.h"
#include "game/game_results_statistic_globals.h"
#include "game/game_results_storage_types.h"
#include "game/game_engine_display.h"
#include "game/game_simulation_types.h"
#include "game/game_engine_kill_flags_types.h"
// @address 0x9a410 wcslen

// @address 0xb07f0 ?current_game_engine@@YAPBVc_game_engine@@XZ
// @address 0x260560 ustrnfullcmp
// @address 0x260f80 ?game_engine_get_player_name@@YAXJPAV?$c_static_wchar_string@$0BAA@@@@Z
// @address 0x2612d0 ?game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index@@YAJFW4e_weapon_set@@@Z
// @address 0x2615a0 game_engine_get_current_variant
// @address 0x261120 ?game_engine_get_multiplayer_weapon_selection_absolute_index@@YAFJ@Z
// @address 0x261480 ?game_engine_get_game_object_definition_index@@YAJJ@Z
// @address 0x2615c8 ?game_engine_get_carried_multiplayer_weapon_index@@YAJJJ@Z
// @address 0x261218 ?game_engine_get_multiplayer_weapon_selection_name@@YAJF@Z
// @address 0x2894b0 game_engine_get_available_teams
// @address 0x2603d8 ?build_multiplayer_string@@YAXJPB_WPBUs_game_engine_event_data@@JPA_W@Z
// @address 0x261080 ?game_engine_send_event@@YAXPAUs_game_engine_event_data@@@Z
// @address 0x2890a8 ?game_engine_award_medal@@YAXHHJJPAH@Z
// @address 0x261670 ?player_get_composite_score@@YAJJ@Z
// @address 0x5a5710 wcschr



static __forceinline s_game_globals *scenario_try_and_get_game_globals() { return global_game_globals; }
static __forceinline s_multiplayer_globals_definition *multiplayer_globals_get()
{
    s_multiplayer_globals_definition *result = 0;
    s_game_globals *g = scenario_try_and_get_game_globals();
    if (g && g->multiplayer_globals_index != -1)
        result = (s_multiplayer_globals_definition *)tag_get(0x6d756c67, g->multiplayer_globals_index);
    return result;
}
static __forceinline s_multiplayer_globals_definition *scenario_definition_get(void)
{
    s_multiplayer_globals_definition *definition = 0;
    if (((s_game_globals *)global_game_globals) && ((s_game_globals *)global_game_globals)->multiplayer_globals_index != -1)
        definition = (s_multiplayer_globals_definition *)global_tag_instances[
            datum_index_to_absolute_index(global_game_globals->multiplayer_globals_index)].definition;
    return definition;
}

const c_game_engine *current_game_engine(void)
{
  if (((s_game_engine_globals *)tls_game_engine_globals())->game_engine_index >= _game_engine_type_ctf &&
      ((s_game_engine_globals *)tls_game_engine_globals())->game_engine_index <= _game_engine_type_infection) {
    return game_engines[((s_game_engine_globals *)tls_game_engine_globals())->game_engine_index];
  }
  return 0;
}



static __forceinline void game_engine_util_copy_variant(wchar_t *dest, const wchar_t *source, long count) {
for (long i=0; i<=count; ++i) { wchar_t c=*source; dest[i]=c; if (!c) break; ++source; }
}
void build_multiplayer_string(long player_index, wchar_t const * raw_string, struct s_game_engine_event_data const * event_data, long buffer_size, wchar_t * buffer)
{
    const wchar_t *source_ptr = raw_string;
    wchar_t *dest_ptr = buffer;
    bool done = false;
    long remaining = buffer_size - 1;
    while (!done) {
        const wchar_t *token = wcschr(source_ptr, L'#');
        if (!token) {
            long length = wcslen(source_ptr);
            game_engine_util_copy_variant(dest_ptr, source_ptr, length > remaining ? remaining : length);
            dest_ptr += length;
            remaining -= length;
            done = true;
        } else {
            long prefix_length = token - source_ptr;
            const wchar_t *end = token + 1;
            while ((*end >= L'a' && *end <= L'z') || *end == L'_')
                ++end;
            long token_length = !end ? wcslen(token) : end - token;
            long copy_length = prefix_length > remaining ? remaining : prefix_length;
            game_engine_util_copy_variant(dest_ptr, source_ptr, copy_length);
            dest_ptr += copy_length;
            remaining -= copy_length;
            long written = parse_multiplayer_string_token(player_index, token, token_length, event_data, dest_ptr, remaining);
            dest_ptr += written;
            remaining -= written;
            if (!end) {
                done = true;
            } else {
                source_ptr = end;
                if (!written)
                    ++source_ptr;
            }
        }
    }
    *dest_ptr = 0;
}

// Compares a token (not null-terminated) against a name: the token's characters first, then the lengths.
extern "C" long ustrnfullcmp(const wchar_t *string1, const wchar_t *string2, long token_length)
{
  long name_length = wcslen(string1);
  long result = wcsncmp(string1, string2, token_length);
  if (result == 0 && token_length != name_length) {
    if (token_length - name_length != 0) {
      if (token_length - name_length < 0)
        return -1;
      return 1;
    }
    result = 0;
  }
  return result;
}


namespace {
// match: 0x260f80: typed validation keeps the original player-load register allocation.
static __forceinline player_datum *game_engine_util_try_player(const s_data_array *array, long player_index)
{
    player_datum *result = 0;
    if (player_index != -1) {
        long absolute_index = (unsigned short)player_index;
        if (absolute_index < array->count) {
            player_datum *player = (player_datum *)((char *)array->data + absolute_index * array->size);
            if (player->identifier != 0 && player->identifier == (player_index >> 16))
                result = player;
        }
    }
    return result;
}

static __forceinline void game_engine_util_copy_string(wchar_t *destination, const wchar_t *source, long count)
{
    const wchar_t *read = source;
    for (long index = 0; index <= count - 1; ++index) {
        wchar_t character = *read;
        destination[index] = character;
        if (character == 0)
            break;
        ++read;
    }
    destination[count - 1] = 0;
}
static __forceinline void user_interface_parse_interface_string(long user_index, c_static_wchar_string<1024> *text)
{
    wchar_t buffer[256];
    game_engine_util_copy_string(buffer, text->get_string(), 256);
    user_interface_parse_string(user_index, buffer, 256);
    text->set(buffer);
}
}
void game_engine_get_player_name(long player_index, c_static_wchar_string<256> *text)
{
    player_datum *player = game_engine_util_try_player(tls_player_data(), player_index);
    if (player) {
        long user_index = -1;
        c_static_wchar_string<1024> player_name;
        player_name.set(player->configuration.host.name);
        user_interface_parse_interface_string(user_index, &player_name);
        text->set(player_name.get_string());
    } else {
        text->m_string[0] = 0;
    }
}

static __forceinline bool game_engine_util_simulation_is_predicted(char simulation)
{
  bool result = false;
  switch (simulation) {
  case _game_simulation_distributed_client:
    result = true;
    break;
  }
  return result;
}
void game_engine_send_event(s_game_engine_event_data *event_data)
{
  if (!game_engine_util_simulation_is_predicted(tls_game_globals()->options.game_simulation)) {
    s_game_engine_globals *globals = (s_game_engine_globals *)tls_game_engine_globals();
    event_data->event_identifier = globals->game_engine_event_identifier;
    globals->game_engine_event_identifier = (globals->game_engine_event_identifier + 1) % 64;
    simulation_action_multiplayer_event(event_data);
    game_engine_handle_event(event_data, true);
  }
}

short game_engine_get_multiplayer_weapon_selection_absolute_index(long weapon_name)
{
    short result = -1;
    switch(weapon_name) {
    case -1: case 0: result = -1; break;
    case _string_id_gui__unchanged: result = -2; break;
    case _string_id_game_engine__random: result = -3; break;
    default:
        s_multiplayer_globals_definition *m = multiplayer_globals_get();
        if (m && m->universal.count > 0) {
            s_multiplayer_universal_globals_definition *s = (s_multiplayer_universal_globals_definition *)m->universal.address;
            for (short index = 0; index < s->weapon_selection_count; ++index) {
                s_multiplayer_weapon_selection *e = &s->weapon_selections[index];
                if (e->weapon_name == weapon_name && e->weapon_reference.index != -1) { result = index; break; }
            }
        }
        break;
    }
    return result;
}

long game_engine_get_multiplayer_weapon_selection_name(short absolute_index)
{
    long result = -1;
    if (absolute_index == -3)
        result = _string_id_game_engine__random;
    else if (absolute_index == -1)
        result = _string_id_global__default;
    else if (absolute_index == -2)
        result = _string_id_gui__unchanged;
    else {
        s_multiplayer_globals_definition *multiplayer_globals = multiplayer_globals_get();
        if (multiplayer_globals && multiplayer_globals->universal.count > 0) {
            s_multiplayer_universal_globals_definition *weapon_selections =
                (s_multiplayer_universal_globals_definition *)multiplayer_globals->universal.address;
            if (absolute_index >= 0 && absolute_index < weapon_selections->weapon_selection_count) {
                s_multiplayer_weapon_selection *selection = &weapon_selections->weapon_selections[absolute_index];
                result = selection->weapon_name;
            }
        }
    }
    return result;
}

long game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(short absolute_index, e_weapon_set weapon_set)
{
    long result = -1;
    s_multiplayer_globals_definition *multiplayer_globals = multiplayer_globals_get();
    if (multiplayer_globals && multiplayer_globals->universal.count > 0) {
        s_multiplayer_universal_globals_definition *weapon_selections =
                (s_multiplayer_universal_globals_definition *)multiplayer_globals->universal.address;
        if (absolute_index == -3) {
            for (long attempt = 0; attempt < 100; attempt++) {
                absolute_index = random_range(tls_random_seed(), 0, (short)weapon_selections->weapon_selection_count);
                s_multiplayer_weapon_selection *selection = &weapon_selections->weapon_selections[absolute_index];
                if (selection->weapon_reference.index != -1 && selection->random_weapon_set_weight > 0.0f)
                    break;
            }
        } else if (absolute_index == -1) {
            struct scenario *scenario = ((struct scenario *)global_scenario);
            scenario_starting_profile *profile = scenario->starting_profiles.count > 0
                ? (scenario_starting_profile *)scenario->starting_profiles.address : 0;
            if (profile) {
                long weapon = profile->starting_weapons[weapon_set].weapon.index;
                for (long index = 0; index < weapon_selections->weapon_selection_count; index++) {
                    if (weapon_selections->weapon_selections[index].weapon_reference.index == weapon) {
                        absolute_index = (short)index;
                        break;
                    }
                }
            }
        }
        if (absolute_index >= 0 && absolute_index < weapon_selections->weapon_selection_count) {
            s_multiplayer_weapon_selection *selection = &weapon_selections->weapon_selections[absolute_index];
            if (selection->weapon_reference.index != -1)
                result = selection->weapon_reference.index;
        }
    }
    return result;
}

long game_engine_get_game_object_definition_index(long game_object_index)
{
    long result = -1;
    if (game_engine_running()) {
        s_multiplayer_globals_definition *definition = scenario_definition_get();
        if (definition) {
            s_multiplayer_runtime_globals_definition *references = (s_multiplayer_runtime_globals_definition *)definition->runtime.address;
            switch (game_object_index) {
            // match: 0x261480: default __assume(0) omits the cmplwi type,5 / bgt default guard before the jump table
            default: __assume(0);
            case _game_engine_game_object_ball: result = references->ball_reference.index; break;
            case _game_engine_game_object_flag: result = references->flag_reference.index; break;
            case _game_engine_game_object_bomb: result = references->assault_bomb_reference.index; break;
            case _game_engine_game_object_influence_area: result = references->vip_influence_area_reference.index; break;
            case _game_engine_editor_biped_object: result = references->editor_biped_reference.index; break;
            case _game_engine_editor_helper_object: result = references->editor_helper_reference.index; break;
            }
        }
    }
    return result;
}

// The game options' session when the game mode is the session one (2), else null.
extern "C" c_game_variant *game_engine_get_current_variant(void)
{
  game_options *options = &tls_game_globals()->options;
  return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}

// The first weapon the player's unit carries whose definition has this type.
long game_engine_get_carried_multiplayer_weapon_index(long player_index, long multiplayer_type)
{
  long result = -1;
  long unit_index = (*datum_get<player_datum>(tls_player_data(), player_index)).unit_index;
  if (unit_index != -1) {
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    for (long i = 0; i < 4; i++) {
      long weapon_index = unit->unit.weapon_object_indices[i];
      if (weapon_index != -1 &&
          TAG_GET(0, weapon_definition, object_get(weapon_index)->definition_index)->multiplayer_weapon_type == multiplayer_type) {
        result = weapon_index;
        break;
      }
    }
  }
  return result;
}

static __forceinline c_game_engine *game_engine_util_running_engine(void)
{
  s_game_engine_globals *globals = (s_game_engine_globals *)tls_game_engine_globals();
  if (globals->game_engine_index >= _game_engine_type_ctf && globals->game_engine_index <= _game_engine_type_infection)
    return game_engines[globals->game_engine_index];
  return 0;
}

extern "C" unsigned short game_engine_get_available_teams(void)
{
  unsigned short result = 0;
  if (game_engine_util_running_engine() && game_engine_has_teams())
    result = ((s_game_engine_globals *)tls_game_engine_globals())->valid_teams;
  return result;
}

static __forceinline int game_engine_util_range_check(int x) { if (x < 1) return 1; if (x > 10) return 1; return 0; }
static __forceinline int game_engine_util_bit_out_of_range(int x) { if (x < 0) return 1; if (x >= 25) return 1; return 0; }
class c_game_results;
extern "C" {
// @address 0x764d18 g_game_engine_medal_events
s_lookup g_game_engine_medal_events[55] =
{
    { _game_results_medal_extermination, _game_engine_flavor_event_extermination, _game_engine_special_extermination },
    { _game_results_medal_perfection, _game_engine_flavor_event_perfection, _game_engine_special_perfection },
    { _game_results_medal_multiple_kill_10, _game_engine_flavor_event_multikill_10, _game_engine_special_kill_multikill_10_bit },
    { _game_results_medal_multiple_kill_9, _game_engine_flavor_event_multikill_9, _game_engine_special_kill_multikill_9_bit },
    { _game_results_medal_multiple_kill_8, _game_engine_flavor_event_multikill_8, _game_engine_special_kill_multikill_8_bit },
    { _game_results_medal_multiple_kill_7, _game_engine_flavor_event_multikill_7, _game_engine_special_kill_multikill_7_bit },
    { _game_results_medal_multiple_kill_6, _game_engine_flavor_event_multikill_6, _game_engine_special_kill_multikill_6_bit },
    { _game_results_medal_multiple_kill_5, _game_engine_flavor_event_multikill_5, _game_engine_special_kill_multikill_5_bit },
    { _game_results_medal_multiple_kill_4, _game_engine_flavor_event_multikill_4, _game_engine_special_kill_multikill_4_bit },
    { _game_results_medal_multiple_kill_3, _game_engine_flavor_event_multikill_3, _game_engine_special_kill_multikill_3_bit },
    { _game_results_medal_multiple_kill_2, _game_engine_flavor_event_multikill_2, _game_engine_special_kill_multikill_2_bit },
    { _game_results_medal_30_kills_in_a_row, _game_engine_flavor_event_30_kills_in_a_row, _game_engine_special_kill_30_in_a_row_bit },
    { _game_results_medal_25_kills_in_a_row, _game_engine_flavor_event_25_kills_in_a_row, _game_engine_special_kill_25_in_a_row_bit },
    { _game_results_medal_20_kills_in_a_row, _game_engine_flavor_event_20_kills_in_a_row, _game_engine_special_kill_20_in_a_row_bit },
    { _game_results_medal_15_kills_in_a_row, _game_engine_flavor_event_15_kills_in_a_row, _game_engine_special_kill_15_in_a_row_bit },
    { _game_results_medal_10_kills_in_a_row, _game_engine_flavor_event_10_kills_in_a_row, _game_engine_special_kill_10_in_a_row_bit },
    { _game_results_medal_5_kills_in_a_row, _game_engine_flavor_event_5_kills_in_a_row, _game_engine_special_kill_5_in_a_row_bit },
    { _game_results_medal_sniper_kill_10, _game_engine_flavor_event_sniper_10, -1 },
    { _game_results_medal_sniper_kill_5, _game_engine_flavor_event_sniper_5, -1 },
    { _game_results_medal_shotgun_kill_10, _game_engine_flavor_event_shotgun_10, -1 },
    { _game_results_medal_shotgun_kill_5, _game_engine_flavor_event_shotgun_5, -1 },
    { _game_results_medal_collision_kill_10, _game_engine_flavor_event_vehicle_10, -1 },
    { _game_results_medal_collision_kill_5, _game_engine_flavor_event_vehicle_5, -1 },
    { _game_results_medal_sword_kill_10, _game_engine_flavor_event_sword_10, -1 },
    { _game_results_medal_sword_kill_5, _game_engine_flavor_event_sword_5, -1 },
    { _game_results_medal_juggernaut_kill_10, _game_engine_flavor_event_juggernaut_10, -1 },
    { _game_results_medal_juggernaut_kill_5, _game_engine_flavor_event_juggernaut_5, -1 },
    { _game_results_medal_zombie_kill_human_10, _game_engine_flavor_event_zombie_10, -1 },
    { _game_results_medal_zombie_kill_human_5, _game_engine_flavor_event_zombie_5, -1 },
    { _game_results_medal_human_kill_zombie_15, _game_engine_flavor_event_human_15, -1 },
    { _game_results_medal_human_kill_zombie_10, _game_engine_flavor_event_human_10, -1 },
    { _game_results_medal_human_kill_zombie_5, _game_engine_flavor_event_human_5, -1 },
    { _game_results_medal_koth_kill_defence_5, _game_engine_flavor_event_koth_5, -1 },
    { _game_results_medal_shotgun_kill_sword, _game_engine_flavor_event_shotgun_kill_sword, -1 },
    { _game_results_medal_vehicle_impact_kill, _game_engine_flavor_event_vehicle_impact_kill, -1 },
    { _game_results_medal_vehicle_hijack, _game_engine_flavor_event_vehicle_hijack, -1 },
    { _game_results_medal_aircraft_hijack, _game_engine_flavor_event_aircraft_hijack, -1 },
    { _game_results_medal_deadplayer_kill, _game_engine_flavor_event_deadplayer_kill, -1 },
    { _game_results_medal_player_kill_spreeplayer, _game_engine_flavor_event_player_kill_spreeplayer, -1 },
    { _game_results_medal_spartanlaser_kill, _game_engine_flavor_event_spartanlaser_kill, -1 },
    { _game_results_medal_stickygrenade_kill, _game_engine_flavor_event_stickygrenade_kill, -1 },
    { _game_results_medal_sniper_kill, _game_engine_flavor_event_sniper_kill, -1 },
    { _game_results_medal_bashbehind_kill, _game_engine_flavor_event_bashbehind_kill, -1 },
    { _game_results_medal_bash_kill, _game_engine_flavor_event_bash_kill, -1 },
    { _game_results_medal_flame_kill, _game_engine_flavor_event_flame_kill, -1 },
    { _game_results_medal_driver_assist_gunner, _game_engine_flavor_event_driver_assist_gunner, -1 },
    { _game_results_medal_assault_bomb_planted, _game_engine_flavor_event_assault_bomb_planted, -1 },
    { _game_results_medal_assault_player_kill_carrier, _game_engine_flavor_event_assault_player_kill_carrier, -1 },
    { _game_results_medal_vip_player_kill_vip, _game_engine_flavor_event_vip_player_kill_vip, -1 },
    { _game_results_medal_juggernaut_player_kill_juggernaut, _game_engine_flavor_event_juggernaut_player_kill_juggernaut, -1 },
    { _game_results_medal_oddball_carrier_kill_player, _game_engine_flavor_event_oddball_carrier_kill_player, -1 },
    { _game_results_medal_ctf_flag_captured, _game_engine_flavor_event_ctf_flag_captured, -1 },
    { _game_results_medal_ctf_flag_player_kill_carrier, _game_engine_flavor_event_ctf_flag_player_kill_carrier, -1 },
    { _game_results_medal_ctf_flag_carrier_kill_player, _game_engine_flavor_event_ctf_flag_carrier_kill_player, -1 },
    { _game_results_medal_infection_survive, _game_engine_flavor_event_infection_survive, -1 },
};
}
// @address 0x7654b8 ?g_game_results_medal_statistic_definitions@@3PAUs_integer_statistic_definition@@A

void game_engine_award_medal(
    int medal, int player_absolute_index, long cause_player_index, long effect_player_index, int *kill_flags)
{
    bool ok = true;
    int engine = ((s_game_engine_globals *)tls_game_engine_globals())->game_engine_index;
    if (!game_engine_util_range_check(engine)) {
        c_game_engine *e = game_engines[engine];
        if (e != 0) ok = e->is_medal_allowed(medal);
    }
    if (!ok) return;
    int found = -1;
    if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
        s_integer_statistic *cell = &g_current_game_results.statistics.player[player_absolute_index].medals[medal];
        int lo = g_game_results_medal_statistic_definitions[medal].minimum_value;
        int hi = g_game_results_medal_statistic_definitions[medal].maximum_value;
        int value = cell->value + 1;
        value = MIN(MAX(value, lo), hi);
        cell->value = value;
    }
    {
        unsigned int n = 55;
        int i = 0;
        s_lookup *p = g_game_engine_medal_events;
        do {
            if (p->key == medal) found = i;
            n--;
            i++;
            p++;
        } while (n != 0);
    }
    if (found == -1) return;
    int word = g_game_engine_medal_events[found].value;
    int bit = g_game_engine_medal_events[found].bit;
    if (!game_engine_util_bit_out_of_range(bit)) *kill_flags |= 1 << bit;
    if (word == -1) return;
    bool mode4 = false;
    if ((unsigned char)tls_game_globals()->options.game_simulation == _game_simulation_distributed_client) mode4 = true;
    if (mode4) return;
    s_game_engine_event_data d;
    d.event_type = _game_engine_event_type_flavor;
    d.event = word;
    d.event_identifier = -1;
    d.audience_player_index = -1;
    d.cause_player_index = -1;
    d.cause_team_index = -1;
    d.effect_player_index = -1;
    d.effect_team_index = -1;
    d.event_quantity = mode4;
    d.territory_index = -1;
    if (cause_player_index != -1) {
        d.cause_player_index = cause_player_index;
        d.cause_team_index = (*datum_get<player_datum>(tls_player_data(), cause_player_index)).configuration.host.team_index;
    }
    if (effect_player_index != -1) {
        d.effect_player_index = effect_player_index;
        d.effect_team_index = (*datum_get<player_datum>(tls_player_data(), effect_player_index)).configuration.host.team_index;
    }
    game_engine_send_event(&d);
}

static __forceinline c_game_variant *game_engine_util_current_session(void)
{
  game_options *options = &tls_game_globals()->options;
  return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}

#define GAME_ENGINE_UTIL_COPY_VALUE(result, buffer, buffer_size, value, value_length) \
  { long length = (value_length); result = (buffer_size) > length ? length : (buffer_size); \
    const wchar_t *s = (value); for (long i = 0; i <= result; ++s, ++i) { wchar_t c = *s; (buffer)[i] = c; if (!c) break; } }


// @address 0x2605d8 ?parse_multiplayer_string_token@@YAJJPB_WJPBUs_game_engine_event_data@@PA_WJ@Z
long parse_multiplayer_string_token(long player_index, const wchar_t *token, long token_length, const s_game_engine_event_data *event_data,
                             wchar_t *destination, long available_characters_to_write)
{
  long result = 0;
  if (!ustrnfullcmp(L"#cause_player", token, token_length) && event_data && event_data->cause_player_index != -1) {
    c_static_wchar_string<256> name;
    game_engine_get_player_name(event_data->cause_player_index, &name);
    GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
  } else if (!ustrnfullcmp(L"#effect_player", token, token_length) && event_data && event_data->effect_player_index != -1) {
    c_static_wchar_string<256> name;
    game_engine_get_player_name(event_data->effect_player_index, &name);
    GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
  } else if (!ustrnfullcmp(L"#cause_team", token, token_length) && event_data) {
    if ((event_data->event_type == _game_engine_event_type_general && (event_data->event == _game_engine_general_event_game_start_team_notification || event_data->event == _game_engine_general_event_player_switched_team)) || event_data->cause_team_index != -1) {
      c_static_wchar_string<256> name;
      game_engine_get_team_name(event_data->cause_team_index, &name);
      GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
    }
  } else if (!ustrnfullcmp(L"#effect_team", token, token_length) && event_data) {
    if ((event_data->event_type == _game_engine_event_type_general && (event_data->event == _game_engine_general_event_game_start_team_notification || event_data->event == _game_engine_general_event_player_switched_team)) || event_data->effect_team_index != -1) {
      c_static_wchar_string<256> name;
      game_engine_get_team_name(event_data->effect_team_index, &name);
      GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
    }
  } else if (!ustrnfullcmp(L"#winning_team", token, token_length)) {
    c_static_wchar_string<256> name;
    long team = game_engine_get_winning_team();
    if (team == 8)
      team = 0;
    game_engine_get_team_name(team, &name);
    GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
  } else if (!ustrnfullcmp(L"#winning_player", token, token_length)) {
    c_static_wchar_string<256> name;
    long player = game_engine_get_winning_player();
    game_engine_get_player_name(player, &name);
    GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, name.get_string(), wcslen(name.get_string()));
  } else if (!ustrnfullcmp(L"#current_round", token, token_length)) {
    c_static_wchar_string<256> text;
    text.print(L"%d", game_engine_get_round() + 1);
    result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
    if (result < 0)
      result = available_characters_to_write;
  } else if (!ustrnfullcmp(L"#total_rounds", token, token_length)) {
    if (game_engine_util_current_session()) {
      c_static_wchar_string<256> text;
      text.print(L"%d", game_engine_util_current_session()->round_limit);
      result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
      if (result < 0)
        result = available_characters_to_write;
    }
  } else if (!ustrnfullcmp(L"#cause_team_score", token, token_length) && event_data && event_data->cause_team_index != -1) {
    c_static_wchar_string<256> text;
    game_engine_get_score_string(game_engine_get_team_score((e_game_team)event_data->cause_team_index), &text);
    result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
    if (result < 0)
      result = available_characters_to_write;
  } else if (!ustrnfullcmp(L"#cause_team_opponent_score", token, token_length) && game_engine_has_teams() && event_data) {
    c_static_wchar_string<256> text;
    long best = 0x80000000;
    for (long team = 0; team < 8; team++) {
      if (game_engine_is_team_active((e_game_team)team) && team != event_data->cause_team_index) {
        long score = game_engine_get_team_score((e_game_team)team);
        best = maximum(best, score);
      }
    }
    game_engine_get_score_string(best, &text);
    result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
    if (result < 0)
      result = available_characters_to_write;
  } else if (!ustrnfullcmp(L"#local_player_score", token, token_length)) {
    if (player_index != -1) {
      c_static_wchar_string<256> text;
      game_engine_get_score_string(game_engine_get_player_score(player_index), &text);
      result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
      if (result < 0)
        result = available_characters_to_write;
    }
  } else if (!ustrnfullcmp(L"#local_team_score", token, token_length) && game_engine_has_teams()) {
    if (player_index != -1) {
      player_datum *player = &(*datum_get<player_datum>(tls_player_data(), player_index));
      if (player->configuration.host.team_index != -1) {
        c_static_wchar_string<256> text;
        game_engine_get_score_string(game_engine_get_team_score((e_game_team)player->configuration.host.team_index), &text);
        result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
        if (result < 0)
          result = available_characters_to_write;
      }
    }
  } else if (!ustrnfullcmp(L"#score_to_win", token, token_length)) {
    c_static_wchar_string<256> text;
    game_engine_get_score_string(game_engine_get_score_to_win_round(), &text);
    result = usnprintf(destination, available_characters_to_write, L"%s", text.get_string());
    if (result < 0)
      result = available_characters_to_write;
  } else if (!ustrnfullcmp(L"#local_spawn_time", token, token_length)) {
    if (player_index != -1) {
      player_datum *player = &(*datum_get<player_datum>(tls_player_data(), player_index));
      result = usnprintf(destination, available_characters_to_write, L"%d", player->respawn_timer_seconds);
      if (result < 0)
        result = available_characters_to_write;
    }
  } else if (!ustrnfullcmp(L"#local_lives_remaining", token, token_length)) {
    if (player_index != -1) {
      player_datum *player = &(*datum_get<player_datum>(tls_player_data(), player_index));
      result = usnprintf(destination, available_characters_to_write, L"%d", player->remaining_lives);
      if (result < 0)
        result = available_characters_to_write;
    }
  } else if (!ustrnfullcmp(L"#switch_side_time", token, token_length)) {
    result = usnprintf(destination, available_characters_to_write, L"%d", ((s_game_engine_globals *)tls_game_engine_globals())->round_timer_in_seconds);
    if (result < 0)
      result = available_characters_to_write;
  } else {
    const c_game_engine *engine = current_game_engine();
    long length;
    if (engine && (length = engine->parse_multiplayer_string_token(player_index, token, token_length, event_data, destination, available_characters_to_write)) != 0)
      result = length;
    else
      GAME_ENGINE_UTIL_COPY_VALUE(result, destination, available_characters_to_write, token, token_length);
  }
  return result;
}

static __forceinline c_game_statborg *game_engine_util_get_statborg()
{
    c_game_statborg *result = 0;
    if (current_game_engine_entry())
        result = &((s_game_engine_globals *)tls_game_engine_globals())->stats;
    return result;
}
static __forceinline short game_engine_util_get_team_stat(const c_game_statborg *statborg, e_game_team team_index, e_statborg_entry statistic)
{
    return statborg->m_team_stats[team_index][statistic];
}
static __forceinline short game_engine_util_get_player_stat(const c_game_statborg *statborg, long player_index, e_statborg_entry statistic)
{
    return statborg->m_player_stats[datum_index_to_absolute_index(player_index)][statistic];
}
long player_get_composite_score(long player_index)
{
    c_game_statborg *statborg = game_engine_util_get_statborg();
    long score = 0;
    if (statborg)
    {
        player_datum *player = datum_get<player_datum>(tls_player_data(), player_index);
        if (game_engine_has_teams())
        {
            if (player->configuration.host.team_index != -1)
                score = game_engine_util_get_team_stat(statborg, (e_game_team)player->configuration.host.team_index, _statborg_entry_round_score);
        }
        else
            score = game_engine_util_get_player_stat(statborg, player_index, _statborg_entry_round_score);
    }
    return score;
}
