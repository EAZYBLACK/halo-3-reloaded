// blamlibxbox/hs.obj: from the records 0xab9c0 0x241870 0x241940 0x241950 0x241a18 0x241a90 0x241ad0
// @flags /TP /O2
#include "geometry/geometry_sampling.h"
#include "rasterizer/rasterizer_performance_throttles.h"
#include "memory/data_types.h"
#include "memory/runtime_state_allocation.h"
// @address 0xbb7a0 ?hs_global_get_type@@YAFF@Z
#include "ai/ai_script.h"
#include "hs/hs.h"
#include "hs/hs_compile.h"
#include "hs/hs_runtime.h"
#include "hs/hs_runtime_data.h"
#include "memory/data.h"
#include "memory/datum_index_inlines.h"
#include "memory/normal_allocation.h"
#include "cseries/cseries.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "hs/hs.h"
#include "hs/hs_thread_types.h"
#include "hs/hs_thread_iterator_types.h"
#include "hs/object_lists.h"

// Index with the top bit (0x8000) set names a static entry in
// hs_external_globals; otherwise it is an entry of global_scenario's table.
short hs_global_get_type(short designator)
{
  if ((designator & 0x8000) != 0) {
    return (short)hs_external_globals[designator & 0x7fff]->type;
  }
  return ((hs_global_internal *)global_scenario->hs_globals.address)[designator & 0x7fff].type;
}

namespace {
static __forceinline void hs_runtime_dispose()
{
    tls_hs_global_data()->valid = false;
}
static __forceinline void object_lists_dispose()
{
}
static __forceinline void object_lists_dispose_from_old_map()
{
    tls_object_list_header_data()->valid = false;
    tls_list_object_reference_data()->valid = false;
}
}
// @address 0x76b844 g_runtime_state_allocation

#if !defined(_XBOX) || defined(__clang__)
// The identifier arrays are the shipped .data string tables (GAME-CHANGES F126), named as in the March build, where
// each belongs to the object noted; the Xbox table holds their addresses. Counts and order are the image's.
static const char *global_campaign_difficulty_level_names[4] = { // 0x8274b568, game.obj
    "easy", "normal", "heroic", "legendary",
};
static const char *global_campaign_team_names[16] = { // 0x82745cf0, game_allegiance.obj
    "default", "player", "human", "covenant", "flood", "sentinel", "heretic", "prophet", "guilty", "unused9",
    "unused10", "unused11", "unused12", "unused13", "unused14", "unused15",
};
static const char *global_multiplayer_team_names[8] = { // 0x82744c94, game_engine_team.obj
    "mp_team_red", "mp_team_blue", "mp_team_green", "mp_team_yellow", "mp_team_purple", "mp_team_orange",
    "mp_team_brown", "mp_team_grey",
};
static const char *global_controller_index_names[4] = { // 0x82730464, c_controller.obj
    "controller1", "controller2", "controller3", "controller4",
};
static const char *global_button_preset_names[6] = { // 0x82730474, c_controller.obj
    "standard", "south_paw", "boxer", "green_thumb", "professional", "walkie-talkie",
};
static const char *global_joystick_preset_names[4] = { // 0x8273048c, c_controller.obj
    "standard", "south_paw", "legacy", "legacy_south_paw",
};
static const char *global_player_color_index_names[32] = { // 0x827304a0, c_controller.obj
    "player_color_00", "player_color_01", "player_color_02", "player_color_03", "player_color_04",
    "player_color_05", "player_color_06", "player_color_07", "player_color_08", "player_color_09",
    "player_color_10", "player_color_11", "player_color_12", "player_color_13", "player_color_14",
    "player_color_15", "player_color_16", "player_color_17", "player_color_18", "player_color_19",
    "player_color_20", "player_color_21", "player_color_22", "player_color_23", "player_color_24",
    "player_color_25", "player_color_26", "player_color_27", "player_color_28", "player_color_29",
    "player_color_30", "player_color_31",
};
static const char *global_player_character_type_names[6] = { // 0x82730520, c_controller.obj
    "sp_masterchief", "sp_dervish", "mp_masterchief", "mp_elite", "co-op elite", "monitor",
};
static const char *global_voice_output_setting_names[2] = { // 0x82730538, c_controller.obj
    "default", "headset",
};
static const char *global_voice_mask_names[2] = { // 0x82730540, c_controller.obj
    "none", "anonymous",
};
static const char *global_subtitle_setting_names[3] = { // 0x8272fe2c, c_controller.obj
    "automatic", "enabled", "disabled",
};
static const char *global_actor_type_names[25] = { // 0x8272fb00, actor_types.obj
    "elite", "jackal", "grunt", "hunter", "engineer", "assassin", "player", "marine", "crew", "combat_form",
    "infection_form", "carrier_form", "monitor", "sentinel", "none", "mounted_weapon", "brute", "prophet", "bugger",
    "juggernaut", "pure_form_stealth", "pure_form_tank", "pure_form_ranged", "scarab", "guardian",
};
static const char *global_model_state_names[5] = { // 0x8273fe3c, model_definitions.obj
    "standard", "minor damage", "medium damage", "major damage", "destroyed",
};
static const char *k_event_level_names[7] = { // 0x8273e73c, cseries_events.obj
    "verbose", "status", "message", "warning", "error", "critical", "none",
};
static const char *global_character_physics_override_names[3] = { // 0x82744494, character_physics.obj
    "NONE", "player", "biped",
};
#endif

// The script-enum table: one entry per hs type from _hs_type_enum_game_difficulty (50) through
// _hs_type_enum_character_physics_override (64). Counts and identifier-array addresses are the shipped bytes.
// @rdata 0x82034978..0x820349f4
// @address 0x34978 ?hs_enum_table@@3QBUhs_enum_definition@@B
const hs_enum_definition hs_enum_table[] = {
#if defined(_XBOX) && !defined(__clang__)
    { 4, (const char **)0x8274b568 },
    { 16, (const char **)0x82745cf0 },
    { 8, (const char **)0x82744c94 },
    { 4, (const char **)0x82730464 },
    { 6, (const char **)0x82730474 },
    { 4, (const char **)0x8273048c },
    { 32, (const char **)0x827304a0 },
    { 6, (const char **)0x82730520 },
    { 2, (const char **)0x82730538 },
    { 2, (const char **)0x82730540 },
    { 3, (const char **)0x8272fe2c },
    { 25, (const char **)0x8272fb00 },
    { 5, (const char **)0x8273fe3c },
    { 7, (const char **)0x8273e73c },
    { 3, (const char **)0x82744494 },
#else
    { 4, global_campaign_difficulty_level_names },
    { 16, global_campaign_team_names },
    { 8, global_multiplayer_team_names },
    { 4, global_controller_index_names },
    { 6, global_button_preset_names },
    { 4, global_joystick_preset_names },
    { 32, global_player_color_index_names },
    { 6, global_player_character_type_names },
    { 2, global_voice_output_setting_names },
    { 2, global_voice_mask_names },
    { 3, global_subtitle_setting_names },
    { 25, global_actor_type_names },
    { 5, global_model_state_names },
    { 7, k_event_level_names },
    { 3, global_character_physics_override_names },
#endif
};
// @rdata-end

// The engine-globals table (March hs_globals_external.obj keeps its size in
// k_hs_external_global_count = 1098 there; this build has 1262). Entries are verbatim image bytes; the structs
// form one array at 0x8273ff10, so each entry is 8 past the last, except entry 1238, whose
// record is at 0x827c5f2c outside the array.
// @address 0x7626b0 ?hs_external_globals@@3PAPAUhs_global_external@@A
// tmp/probe (GAME-CHANGES F6): the retail records, filled from the retail image (tmp/probe/fill/hs_globals.spec).
#if defined(_XBOX) && !defined(__clang__)
extern "C" hs_global_external retail_73ff10[];
struct s_ai_debug_throttled_global;
extern s_ai_debug_throttled_global g_ai_debug_throttled_global;
hs_global_external *hs_external_globals[] = {
    &retail_73ff10[(0x73ff10 - 0x73ff10) / 8], &retail_73ff10[(0x73ff18 - 0x73ff10) / 8], &retail_73ff10[(0x73ff20 - 0x73ff10) / 8], &retail_73ff10[(0x73ff28 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ff30 - 0x73ff10) / 8], &retail_73ff10[(0x73ff38 - 0x73ff10) / 8], &retail_73ff10[(0x73ff40 - 0x73ff10) / 8], &retail_73ff10[(0x73ff48 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ff50 - 0x73ff10) / 8], &retail_73ff10[(0x73ff58 - 0x73ff10) / 8], &retail_73ff10[(0x73ff60 - 0x73ff10) / 8], &retail_73ff10[(0x73ff68 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ff70 - 0x73ff10) / 8], &retail_73ff10[(0x73ff78 - 0x73ff10) / 8], &retail_73ff10[(0x73ff80 - 0x73ff10) / 8], &retail_73ff10[(0x73ff88 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ff90 - 0x73ff10) / 8], &retail_73ff10[(0x73ff98 - 0x73ff10) / 8], &retail_73ff10[(0x73ffa0 - 0x73ff10) / 8], &retail_73ff10[(0x73ffa8 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ffb0 - 0x73ff10) / 8], &retail_73ff10[(0x73ffb8 - 0x73ff10) / 8], &retail_73ff10[(0x73ffc0 - 0x73ff10) / 8], &retail_73ff10[(0x73ffc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x73ffd0 - 0x73ff10) / 8], &retail_73ff10[(0x73ffd8 - 0x73ff10) / 8], &retail_73ff10[(0x73ffe0 - 0x73ff10) / 8], &retail_73ff10[(0x73ffe8 - 0x73ff10) / 8],
    &retail_73ff10[(0x73fff0 - 0x73ff10) / 8], &retail_73ff10[(0x73fff8 - 0x73ff10) / 8], &retail_73ff10[(0x740000 - 0x73ff10) / 8], &retail_73ff10[(0x740008 - 0x73ff10) / 8],
    &retail_73ff10[(0x740010 - 0x73ff10) / 8], &retail_73ff10[(0x740018 - 0x73ff10) / 8], &retail_73ff10[(0x740020 - 0x73ff10) / 8], &retail_73ff10[(0x740028 - 0x73ff10) / 8],
    &retail_73ff10[(0x740030 - 0x73ff10) / 8], &retail_73ff10[(0x740038 - 0x73ff10) / 8], &retail_73ff10[(0x740040 - 0x73ff10) / 8], &retail_73ff10[(0x740048 - 0x73ff10) / 8],
    &retail_73ff10[(0x740050 - 0x73ff10) / 8], &retail_73ff10[(0x740058 - 0x73ff10) / 8], &retail_73ff10[(0x740060 - 0x73ff10) / 8], &retail_73ff10[(0x740068 - 0x73ff10) / 8],
    &retail_73ff10[(0x740070 - 0x73ff10) / 8], &retail_73ff10[(0x740078 - 0x73ff10) / 8], &retail_73ff10[(0x740080 - 0x73ff10) / 8], &retail_73ff10[(0x740088 - 0x73ff10) / 8],
    &retail_73ff10[(0x740090 - 0x73ff10) / 8], &retail_73ff10[(0x740098 - 0x73ff10) / 8], &retail_73ff10[(0x7400a0 - 0x73ff10) / 8], &retail_73ff10[(0x7400a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7400b0 - 0x73ff10) / 8], &retail_73ff10[(0x7400b8 - 0x73ff10) / 8], &retail_73ff10[(0x7400c0 - 0x73ff10) / 8], &retail_73ff10[(0x7400c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7400d0 - 0x73ff10) / 8], &retail_73ff10[(0x7400d8 - 0x73ff10) / 8], &retail_73ff10[(0x7400e0 - 0x73ff10) / 8], &retail_73ff10[(0x7400e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7400f0 - 0x73ff10) / 8], &retail_73ff10[(0x7400f8 - 0x73ff10) / 8], &retail_73ff10[(0x740100 - 0x73ff10) / 8], &retail_73ff10[(0x740108 - 0x73ff10) / 8],
    &retail_73ff10[(0x740110 - 0x73ff10) / 8], &retail_73ff10[(0x740118 - 0x73ff10) / 8], &retail_73ff10[(0x740120 - 0x73ff10) / 8], &retail_73ff10[(0x740128 - 0x73ff10) / 8],
    &retail_73ff10[(0x740130 - 0x73ff10) / 8], &retail_73ff10[(0x740138 - 0x73ff10) / 8], &retail_73ff10[(0x740140 - 0x73ff10) / 8], &retail_73ff10[(0x740148 - 0x73ff10) / 8],
    &retail_73ff10[(0x740150 - 0x73ff10) / 8], &retail_73ff10[(0x740158 - 0x73ff10) / 8], &retail_73ff10[(0x740160 - 0x73ff10) / 8], &retail_73ff10[(0x740168 - 0x73ff10) / 8],
    &retail_73ff10[(0x740170 - 0x73ff10) / 8], &retail_73ff10[(0x740178 - 0x73ff10) / 8], &retail_73ff10[(0x740180 - 0x73ff10) / 8], &retail_73ff10[(0x740188 - 0x73ff10) / 8],
    &retail_73ff10[(0x740190 - 0x73ff10) / 8], &retail_73ff10[(0x740198 - 0x73ff10) / 8], &retail_73ff10[(0x7401a0 - 0x73ff10) / 8], &retail_73ff10[(0x7401a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7401b0 - 0x73ff10) / 8], &retail_73ff10[(0x7401b8 - 0x73ff10) / 8], &retail_73ff10[(0x7401c0 - 0x73ff10) / 8], &retail_73ff10[(0x7401c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7401d0 - 0x73ff10) / 8], &retail_73ff10[(0x7401d8 - 0x73ff10) / 8], &retail_73ff10[(0x7401e0 - 0x73ff10) / 8], &retail_73ff10[(0x7401e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7401f0 - 0x73ff10) / 8], &retail_73ff10[(0x7401f8 - 0x73ff10) / 8], &retail_73ff10[(0x740200 - 0x73ff10) / 8], &retail_73ff10[(0x740208 - 0x73ff10) / 8],
    &retail_73ff10[(0x740210 - 0x73ff10) / 8], &retail_73ff10[(0x740218 - 0x73ff10) / 8], &retail_73ff10[(0x740220 - 0x73ff10) / 8], &retail_73ff10[(0x740228 - 0x73ff10) / 8],
    &retail_73ff10[(0x740230 - 0x73ff10) / 8], &retail_73ff10[(0x740238 - 0x73ff10) / 8], &retail_73ff10[(0x740240 - 0x73ff10) / 8], &retail_73ff10[(0x740248 - 0x73ff10) / 8],
    &retail_73ff10[(0x740250 - 0x73ff10) / 8], &retail_73ff10[(0x740258 - 0x73ff10) / 8], &retail_73ff10[(0x740260 - 0x73ff10) / 8], &retail_73ff10[(0x740268 - 0x73ff10) / 8],
    &retail_73ff10[(0x740270 - 0x73ff10) / 8], &retail_73ff10[(0x740278 - 0x73ff10) / 8], &retail_73ff10[(0x740280 - 0x73ff10) / 8], &retail_73ff10[(0x740288 - 0x73ff10) / 8],
    &retail_73ff10[(0x740290 - 0x73ff10) / 8], &retail_73ff10[(0x740298 - 0x73ff10) / 8], &retail_73ff10[(0x7402a0 - 0x73ff10) / 8], &retail_73ff10[(0x7402a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7402b0 - 0x73ff10) / 8], &retail_73ff10[(0x7402b8 - 0x73ff10) / 8], &retail_73ff10[(0x7402c0 - 0x73ff10) / 8], &retail_73ff10[(0x7402c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7402d0 - 0x73ff10) / 8], &retail_73ff10[(0x7402d8 - 0x73ff10) / 8], &retail_73ff10[(0x7402e0 - 0x73ff10) / 8], &retail_73ff10[(0x7402e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7402f0 - 0x73ff10) / 8], &retail_73ff10[(0x7402f8 - 0x73ff10) / 8], &retail_73ff10[(0x740300 - 0x73ff10) / 8], &retail_73ff10[(0x740308 - 0x73ff10) / 8],
    &retail_73ff10[(0x740310 - 0x73ff10) / 8], &retail_73ff10[(0x740318 - 0x73ff10) / 8], &retail_73ff10[(0x740320 - 0x73ff10) / 8], &retail_73ff10[(0x740328 - 0x73ff10) / 8],
    &retail_73ff10[(0x740330 - 0x73ff10) / 8], &retail_73ff10[(0x740338 - 0x73ff10) / 8], &retail_73ff10[(0x740340 - 0x73ff10) / 8], &retail_73ff10[(0x740348 - 0x73ff10) / 8],
    &retail_73ff10[(0x740350 - 0x73ff10) / 8], &retail_73ff10[(0x740358 - 0x73ff10) / 8], &retail_73ff10[(0x740360 - 0x73ff10) / 8], &retail_73ff10[(0x740368 - 0x73ff10) / 8],
    &retail_73ff10[(0x740370 - 0x73ff10) / 8], &retail_73ff10[(0x740378 - 0x73ff10) / 8], &retail_73ff10[(0x740380 - 0x73ff10) / 8], &retail_73ff10[(0x740388 - 0x73ff10) / 8],
    &retail_73ff10[(0x740390 - 0x73ff10) / 8], &retail_73ff10[(0x740398 - 0x73ff10) / 8], &retail_73ff10[(0x7403a0 - 0x73ff10) / 8], &retail_73ff10[(0x7403a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7403b0 - 0x73ff10) / 8], &retail_73ff10[(0x7403b8 - 0x73ff10) / 8], &retail_73ff10[(0x7403c0 - 0x73ff10) / 8], &retail_73ff10[(0x7403c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7403d0 - 0x73ff10) / 8], &retail_73ff10[(0x7403d8 - 0x73ff10) / 8], &retail_73ff10[(0x7403e0 - 0x73ff10) / 8], &retail_73ff10[(0x7403e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7403f0 - 0x73ff10) / 8], &retail_73ff10[(0x7403f8 - 0x73ff10) / 8], &retail_73ff10[(0x740400 - 0x73ff10) / 8], &retail_73ff10[(0x740408 - 0x73ff10) / 8],
    &retail_73ff10[(0x740410 - 0x73ff10) / 8], &retail_73ff10[(0x740418 - 0x73ff10) / 8], &retail_73ff10[(0x740420 - 0x73ff10) / 8], &retail_73ff10[(0x740428 - 0x73ff10) / 8],
    &retail_73ff10[(0x740430 - 0x73ff10) / 8], &retail_73ff10[(0x740438 - 0x73ff10) / 8], &retail_73ff10[(0x740440 - 0x73ff10) / 8], &retail_73ff10[(0x740448 - 0x73ff10) / 8],
    &retail_73ff10[(0x740450 - 0x73ff10) / 8], &retail_73ff10[(0x740458 - 0x73ff10) / 8], &retail_73ff10[(0x740460 - 0x73ff10) / 8], &retail_73ff10[(0x740468 - 0x73ff10) / 8],
    &retail_73ff10[(0x740470 - 0x73ff10) / 8], &retail_73ff10[(0x740478 - 0x73ff10) / 8], &retail_73ff10[(0x740480 - 0x73ff10) / 8], &retail_73ff10[(0x740488 - 0x73ff10) / 8],
    &retail_73ff10[(0x740490 - 0x73ff10) / 8], &retail_73ff10[(0x740498 - 0x73ff10) / 8], &retail_73ff10[(0x7404a0 - 0x73ff10) / 8], &retail_73ff10[(0x7404a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7404b0 - 0x73ff10) / 8], &retail_73ff10[(0x7404b8 - 0x73ff10) / 8], &retail_73ff10[(0x7404c0 - 0x73ff10) / 8], &retail_73ff10[(0x7404c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7404d0 - 0x73ff10) / 8], &retail_73ff10[(0x7404d8 - 0x73ff10) / 8], &retail_73ff10[(0x7404e0 - 0x73ff10) / 8], &retail_73ff10[(0x7404e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7404f0 - 0x73ff10) / 8], &retail_73ff10[(0x7404f8 - 0x73ff10) / 8], &retail_73ff10[(0x740500 - 0x73ff10) / 8], &retail_73ff10[(0x740508 - 0x73ff10) / 8],
    &retail_73ff10[(0x740510 - 0x73ff10) / 8], &retail_73ff10[(0x740518 - 0x73ff10) / 8], &retail_73ff10[(0x740520 - 0x73ff10) / 8], &retail_73ff10[(0x740528 - 0x73ff10) / 8],
    &retail_73ff10[(0x740530 - 0x73ff10) / 8], &retail_73ff10[(0x740538 - 0x73ff10) / 8], &retail_73ff10[(0x740540 - 0x73ff10) / 8], &retail_73ff10[(0x740548 - 0x73ff10) / 8],
    &retail_73ff10[(0x740550 - 0x73ff10) / 8], &retail_73ff10[(0x740558 - 0x73ff10) / 8], &retail_73ff10[(0x740560 - 0x73ff10) / 8], &retail_73ff10[(0x740568 - 0x73ff10) / 8],
    &retail_73ff10[(0x740570 - 0x73ff10) / 8], &retail_73ff10[(0x740578 - 0x73ff10) / 8], &retail_73ff10[(0x740580 - 0x73ff10) / 8], &retail_73ff10[(0x740588 - 0x73ff10) / 8],
    &retail_73ff10[(0x740590 - 0x73ff10) / 8], &retail_73ff10[(0x740598 - 0x73ff10) / 8], &retail_73ff10[(0x7405a0 - 0x73ff10) / 8], &retail_73ff10[(0x7405a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7405b0 - 0x73ff10) / 8], &retail_73ff10[(0x7405b8 - 0x73ff10) / 8], &retail_73ff10[(0x7405c0 - 0x73ff10) / 8], &retail_73ff10[(0x7405c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7405d0 - 0x73ff10) / 8], &retail_73ff10[(0x7405d8 - 0x73ff10) / 8], &retail_73ff10[(0x7405e0 - 0x73ff10) / 8], &retail_73ff10[(0x7405e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7405f0 - 0x73ff10) / 8], &retail_73ff10[(0x7405f8 - 0x73ff10) / 8], &retail_73ff10[(0x740600 - 0x73ff10) / 8], &retail_73ff10[(0x740608 - 0x73ff10) / 8],
    &retail_73ff10[(0x740610 - 0x73ff10) / 8], &retail_73ff10[(0x740618 - 0x73ff10) / 8], &retail_73ff10[(0x740620 - 0x73ff10) / 8], &retail_73ff10[(0x740628 - 0x73ff10) / 8],
    &retail_73ff10[(0x740630 - 0x73ff10) / 8], &retail_73ff10[(0x740638 - 0x73ff10) / 8], &retail_73ff10[(0x740640 - 0x73ff10) / 8], &retail_73ff10[(0x740648 - 0x73ff10) / 8],
    &retail_73ff10[(0x740650 - 0x73ff10) / 8], &retail_73ff10[(0x740658 - 0x73ff10) / 8], &retail_73ff10[(0x740660 - 0x73ff10) / 8], &retail_73ff10[(0x740668 - 0x73ff10) / 8],
    &retail_73ff10[(0x740670 - 0x73ff10) / 8], &retail_73ff10[(0x740678 - 0x73ff10) / 8], &retail_73ff10[(0x740680 - 0x73ff10) / 8], &retail_73ff10[(0x740688 - 0x73ff10) / 8],
    &retail_73ff10[(0x740690 - 0x73ff10) / 8], &retail_73ff10[(0x740698 - 0x73ff10) / 8], &retail_73ff10[(0x7406a0 - 0x73ff10) / 8], &retail_73ff10[(0x7406a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7406b0 - 0x73ff10) / 8], &retail_73ff10[(0x7406b8 - 0x73ff10) / 8], &retail_73ff10[(0x7406c0 - 0x73ff10) / 8], &retail_73ff10[(0x7406c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7406d0 - 0x73ff10) / 8], &retail_73ff10[(0x7406d8 - 0x73ff10) / 8], &retail_73ff10[(0x7406e0 - 0x73ff10) / 8], &retail_73ff10[(0x7406e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7406f0 - 0x73ff10) / 8], &retail_73ff10[(0x7406f8 - 0x73ff10) / 8], &retail_73ff10[(0x740700 - 0x73ff10) / 8], &retail_73ff10[(0x740708 - 0x73ff10) / 8],
    &retail_73ff10[(0x740710 - 0x73ff10) / 8], &retail_73ff10[(0x740718 - 0x73ff10) / 8], &retail_73ff10[(0x740720 - 0x73ff10) / 8], &retail_73ff10[(0x740728 - 0x73ff10) / 8],
    &retail_73ff10[(0x740730 - 0x73ff10) / 8], &retail_73ff10[(0x740738 - 0x73ff10) / 8], &retail_73ff10[(0x740740 - 0x73ff10) / 8], &retail_73ff10[(0x740748 - 0x73ff10) / 8],
    &retail_73ff10[(0x740750 - 0x73ff10) / 8], &retail_73ff10[(0x740758 - 0x73ff10) / 8], &retail_73ff10[(0x740760 - 0x73ff10) / 8], &retail_73ff10[(0x740768 - 0x73ff10) / 8],
    &retail_73ff10[(0x740770 - 0x73ff10) / 8], &retail_73ff10[(0x740778 - 0x73ff10) / 8], &retail_73ff10[(0x740780 - 0x73ff10) / 8], &retail_73ff10[(0x740788 - 0x73ff10) / 8],
    &retail_73ff10[(0x740790 - 0x73ff10) / 8], &retail_73ff10[(0x740798 - 0x73ff10) / 8], &retail_73ff10[(0x7407a0 - 0x73ff10) / 8], &retail_73ff10[(0x7407a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7407b0 - 0x73ff10) / 8], &retail_73ff10[(0x7407b8 - 0x73ff10) / 8], &retail_73ff10[(0x7407c0 - 0x73ff10) / 8], &retail_73ff10[(0x7407c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7407d0 - 0x73ff10) / 8], &retail_73ff10[(0x7407d8 - 0x73ff10) / 8], &retail_73ff10[(0x7407e0 - 0x73ff10) / 8], &retail_73ff10[(0x7407e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7407f0 - 0x73ff10) / 8], &retail_73ff10[(0x7407f8 - 0x73ff10) / 8], &retail_73ff10[(0x740800 - 0x73ff10) / 8], &retail_73ff10[(0x740808 - 0x73ff10) / 8],
    &retail_73ff10[(0x740810 - 0x73ff10) / 8], &retail_73ff10[(0x740818 - 0x73ff10) / 8], &retail_73ff10[(0x740820 - 0x73ff10) / 8], &retail_73ff10[(0x740828 - 0x73ff10) / 8],
    &retail_73ff10[(0x740830 - 0x73ff10) / 8], &retail_73ff10[(0x740838 - 0x73ff10) / 8], &retail_73ff10[(0x740840 - 0x73ff10) / 8], &retail_73ff10[(0x740848 - 0x73ff10) / 8],
    &retail_73ff10[(0x740850 - 0x73ff10) / 8], &retail_73ff10[(0x740858 - 0x73ff10) / 8], &retail_73ff10[(0x740860 - 0x73ff10) / 8], &retail_73ff10[(0x740868 - 0x73ff10) / 8],
    &retail_73ff10[(0x740870 - 0x73ff10) / 8], &retail_73ff10[(0x740878 - 0x73ff10) / 8], &retail_73ff10[(0x740880 - 0x73ff10) / 8], &retail_73ff10[(0x740888 - 0x73ff10) / 8],
    &retail_73ff10[(0x740890 - 0x73ff10) / 8], &retail_73ff10[(0x740898 - 0x73ff10) / 8], &retail_73ff10[(0x7408a0 - 0x73ff10) / 8], &retail_73ff10[(0x7408a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7408b0 - 0x73ff10) / 8], &retail_73ff10[(0x7408b8 - 0x73ff10) / 8], &retail_73ff10[(0x7408c0 - 0x73ff10) / 8], &retail_73ff10[(0x7408c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7408d0 - 0x73ff10) / 8], &retail_73ff10[(0x7408d8 - 0x73ff10) / 8], &retail_73ff10[(0x7408e0 - 0x73ff10) / 8], &retail_73ff10[(0x7408e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7408f0 - 0x73ff10) / 8], &retail_73ff10[(0x7408f8 - 0x73ff10) / 8], &retail_73ff10[(0x740900 - 0x73ff10) / 8], &retail_73ff10[(0x740908 - 0x73ff10) / 8],
    &retail_73ff10[(0x740910 - 0x73ff10) / 8], &retail_73ff10[(0x740918 - 0x73ff10) / 8], &retail_73ff10[(0x740920 - 0x73ff10) / 8], &retail_73ff10[(0x740928 - 0x73ff10) / 8],
    &retail_73ff10[(0x740930 - 0x73ff10) / 8], &retail_73ff10[(0x740938 - 0x73ff10) / 8], &retail_73ff10[(0x740940 - 0x73ff10) / 8], &retail_73ff10[(0x740948 - 0x73ff10) / 8],
    &retail_73ff10[(0x740950 - 0x73ff10) / 8], &retail_73ff10[(0x740958 - 0x73ff10) / 8], &retail_73ff10[(0x740960 - 0x73ff10) / 8], &retail_73ff10[(0x740968 - 0x73ff10) / 8],
    &retail_73ff10[(0x740970 - 0x73ff10) / 8], &retail_73ff10[(0x740978 - 0x73ff10) / 8], &retail_73ff10[(0x740980 - 0x73ff10) / 8], &retail_73ff10[(0x740988 - 0x73ff10) / 8],
    &retail_73ff10[(0x740990 - 0x73ff10) / 8], &retail_73ff10[(0x740998 - 0x73ff10) / 8], &retail_73ff10[(0x7409a0 - 0x73ff10) / 8], &retail_73ff10[(0x7409a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7409b0 - 0x73ff10) / 8], &retail_73ff10[(0x7409b8 - 0x73ff10) / 8], &retail_73ff10[(0x7409c0 - 0x73ff10) / 8], &retail_73ff10[(0x7409c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7409d0 - 0x73ff10) / 8], &retail_73ff10[(0x7409d8 - 0x73ff10) / 8], &retail_73ff10[(0x7409e0 - 0x73ff10) / 8], &retail_73ff10[(0x7409e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7409f0 - 0x73ff10) / 8], &retail_73ff10[(0x7409f8 - 0x73ff10) / 8], &retail_73ff10[(0x740a00 - 0x73ff10) / 8], &retail_73ff10[(0x740a08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740a10 - 0x73ff10) / 8], &retail_73ff10[(0x740a18 - 0x73ff10) / 8], &retail_73ff10[(0x740a20 - 0x73ff10) / 8], &retail_73ff10[(0x740a28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740a30 - 0x73ff10) / 8], &retail_73ff10[(0x740a38 - 0x73ff10) / 8], &retail_73ff10[(0x740a40 - 0x73ff10) / 8], &retail_73ff10[(0x740a48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740a50 - 0x73ff10) / 8], &retail_73ff10[(0x740a58 - 0x73ff10) / 8], &retail_73ff10[(0x740a60 - 0x73ff10) / 8], &retail_73ff10[(0x740a68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740a70 - 0x73ff10) / 8], &retail_73ff10[(0x740a78 - 0x73ff10) / 8], &retail_73ff10[(0x740a80 - 0x73ff10) / 8], &retail_73ff10[(0x740a88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740a90 - 0x73ff10) / 8], &retail_73ff10[(0x740a98 - 0x73ff10) / 8], &retail_73ff10[(0x740aa0 - 0x73ff10) / 8], &retail_73ff10[(0x740aa8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740ab0 - 0x73ff10) / 8], &retail_73ff10[(0x740ab8 - 0x73ff10) / 8], &retail_73ff10[(0x740ac0 - 0x73ff10) / 8], &retail_73ff10[(0x740ac8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740ad0 - 0x73ff10) / 8], &retail_73ff10[(0x740ad8 - 0x73ff10) / 8], &retail_73ff10[(0x740ae0 - 0x73ff10) / 8], &retail_73ff10[(0x740ae8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740af0 - 0x73ff10) / 8], &retail_73ff10[(0x740af8 - 0x73ff10) / 8], &retail_73ff10[(0x740b00 - 0x73ff10) / 8], &retail_73ff10[(0x740b08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740b10 - 0x73ff10) / 8], &retail_73ff10[(0x740b18 - 0x73ff10) / 8], &retail_73ff10[(0x740b20 - 0x73ff10) / 8], &retail_73ff10[(0x740b28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740b30 - 0x73ff10) / 8], &retail_73ff10[(0x740b38 - 0x73ff10) / 8], &retail_73ff10[(0x740b40 - 0x73ff10) / 8], &retail_73ff10[(0x740b48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740b50 - 0x73ff10) / 8], &retail_73ff10[(0x740b58 - 0x73ff10) / 8], &retail_73ff10[(0x740b60 - 0x73ff10) / 8], &retail_73ff10[(0x740b68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740b70 - 0x73ff10) / 8], &retail_73ff10[(0x740b78 - 0x73ff10) / 8], &retail_73ff10[(0x740b80 - 0x73ff10) / 8], &retail_73ff10[(0x740b88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740b90 - 0x73ff10) / 8], &retail_73ff10[(0x740b98 - 0x73ff10) / 8], &retail_73ff10[(0x740ba0 - 0x73ff10) / 8], &retail_73ff10[(0x740ba8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740bb0 - 0x73ff10) / 8], &retail_73ff10[(0x740bb8 - 0x73ff10) / 8], &retail_73ff10[(0x740bc0 - 0x73ff10) / 8], &retail_73ff10[(0x740bc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740bd0 - 0x73ff10) / 8], &retail_73ff10[(0x740bd8 - 0x73ff10) / 8], &retail_73ff10[(0x740be0 - 0x73ff10) / 8], &retail_73ff10[(0x740be8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740bf0 - 0x73ff10) / 8], &retail_73ff10[(0x740bf8 - 0x73ff10) / 8], &retail_73ff10[(0x740c00 - 0x73ff10) / 8], &retail_73ff10[(0x740c08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740c10 - 0x73ff10) / 8], &retail_73ff10[(0x740c18 - 0x73ff10) / 8], &retail_73ff10[(0x740c20 - 0x73ff10) / 8], &retail_73ff10[(0x740c28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740c30 - 0x73ff10) / 8], &retail_73ff10[(0x740c38 - 0x73ff10) / 8], &retail_73ff10[(0x740c40 - 0x73ff10) / 8], &retail_73ff10[(0x740c48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740c50 - 0x73ff10) / 8], &retail_73ff10[(0x740c58 - 0x73ff10) / 8], &retail_73ff10[(0x740c60 - 0x73ff10) / 8], &retail_73ff10[(0x740c68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740c70 - 0x73ff10) / 8], &retail_73ff10[(0x740c78 - 0x73ff10) / 8], &retail_73ff10[(0x740c80 - 0x73ff10) / 8], &retail_73ff10[(0x740c88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740c90 - 0x73ff10) / 8], &retail_73ff10[(0x740c98 - 0x73ff10) / 8], &retail_73ff10[(0x740ca0 - 0x73ff10) / 8], &retail_73ff10[(0x740ca8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740cb0 - 0x73ff10) / 8], &retail_73ff10[(0x740cb8 - 0x73ff10) / 8], &retail_73ff10[(0x740cc0 - 0x73ff10) / 8], &retail_73ff10[(0x740cc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740cd0 - 0x73ff10) / 8], &retail_73ff10[(0x740cd8 - 0x73ff10) / 8], &retail_73ff10[(0x740ce0 - 0x73ff10) / 8], &retail_73ff10[(0x740ce8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740cf0 - 0x73ff10) / 8], &retail_73ff10[(0x740cf8 - 0x73ff10) / 8], &retail_73ff10[(0x740d00 - 0x73ff10) / 8], &retail_73ff10[(0x740d08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740d10 - 0x73ff10) / 8], &retail_73ff10[(0x740d18 - 0x73ff10) / 8], &retail_73ff10[(0x740d20 - 0x73ff10) / 8], &retail_73ff10[(0x740d28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740d30 - 0x73ff10) / 8], &retail_73ff10[(0x740d38 - 0x73ff10) / 8], &retail_73ff10[(0x740d40 - 0x73ff10) / 8], &retail_73ff10[(0x740d48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740d50 - 0x73ff10) / 8], &retail_73ff10[(0x740d58 - 0x73ff10) / 8], &retail_73ff10[(0x740d60 - 0x73ff10) / 8], &retail_73ff10[(0x740d68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740d70 - 0x73ff10) / 8], &retail_73ff10[(0x740d78 - 0x73ff10) / 8], &retail_73ff10[(0x740d80 - 0x73ff10) / 8], &retail_73ff10[(0x740d88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740d90 - 0x73ff10) / 8], &retail_73ff10[(0x740d98 - 0x73ff10) / 8], &retail_73ff10[(0x740da0 - 0x73ff10) / 8], &retail_73ff10[(0x740da8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740db0 - 0x73ff10) / 8], &retail_73ff10[(0x740db8 - 0x73ff10) / 8], &retail_73ff10[(0x740dc0 - 0x73ff10) / 8], &retail_73ff10[(0x740dc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740dd0 - 0x73ff10) / 8], &retail_73ff10[(0x740dd8 - 0x73ff10) / 8], &retail_73ff10[(0x740de0 - 0x73ff10) / 8], &retail_73ff10[(0x740de8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740df0 - 0x73ff10) / 8], &retail_73ff10[(0x740df8 - 0x73ff10) / 8], &retail_73ff10[(0x740e00 - 0x73ff10) / 8], &retail_73ff10[(0x740e08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740e10 - 0x73ff10) / 8], &retail_73ff10[(0x740e18 - 0x73ff10) / 8], &retail_73ff10[(0x740e20 - 0x73ff10) / 8], &retail_73ff10[(0x740e28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740e30 - 0x73ff10) / 8], &retail_73ff10[(0x740e38 - 0x73ff10) / 8], &retail_73ff10[(0x740e40 - 0x73ff10) / 8], &retail_73ff10[(0x740e48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740e50 - 0x73ff10) / 8], &retail_73ff10[(0x740e58 - 0x73ff10) / 8], &retail_73ff10[(0x740e60 - 0x73ff10) / 8], &retail_73ff10[(0x740e68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740e70 - 0x73ff10) / 8], &retail_73ff10[(0x740e78 - 0x73ff10) / 8], &retail_73ff10[(0x740e80 - 0x73ff10) / 8], &retail_73ff10[(0x740e88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740e90 - 0x73ff10) / 8], &retail_73ff10[(0x740e98 - 0x73ff10) / 8], &retail_73ff10[(0x740ea0 - 0x73ff10) / 8], &retail_73ff10[(0x740ea8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740eb0 - 0x73ff10) / 8], &retail_73ff10[(0x740eb8 - 0x73ff10) / 8], &retail_73ff10[(0x740ec0 - 0x73ff10) / 8], &retail_73ff10[(0x740ec8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740ed0 - 0x73ff10) / 8], &retail_73ff10[(0x740ed8 - 0x73ff10) / 8], &retail_73ff10[(0x740ee0 - 0x73ff10) / 8], &retail_73ff10[(0x740ee8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740ef0 - 0x73ff10) / 8], &retail_73ff10[(0x740ef8 - 0x73ff10) / 8], &retail_73ff10[(0x740f00 - 0x73ff10) / 8], &retail_73ff10[(0x740f08 - 0x73ff10) / 8],
    &retail_73ff10[(0x740f10 - 0x73ff10) / 8], &retail_73ff10[(0x740f18 - 0x73ff10) / 8], &retail_73ff10[(0x740f20 - 0x73ff10) / 8], &retail_73ff10[(0x740f28 - 0x73ff10) / 8],
    &retail_73ff10[(0x740f30 - 0x73ff10) / 8], &retail_73ff10[(0x740f38 - 0x73ff10) / 8], &retail_73ff10[(0x740f40 - 0x73ff10) / 8], &retail_73ff10[(0x740f48 - 0x73ff10) / 8],
    &retail_73ff10[(0x740f50 - 0x73ff10) / 8], &retail_73ff10[(0x740f58 - 0x73ff10) / 8], &retail_73ff10[(0x740f60 - 0x73ff10) / 8], &retail_73ff10[(0x740f68 - 0x73ff10) / 8],
    &retail_73ff10[(0x740f70 - 0x73ff10) / 8], &retail_73ff10[(0x740f78 - 0x73ff10) / 8], &retail_73ff10[(0x740f80 - 0x73ff10) / 8], &retail_73ff10[(0x740f88 - 0x73ff10) / 8],
    &retail_73ff10[(0x740f90 - 0x73ff10) / 8], &retail_73ff10[(0x740f98 - 0x73ff10) / 8], &retail_73ff10[(0x740fa0 - 0x73ff10) / 8], &retail_73ff10[(0x740fa8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740fb0 - 0x73ff10) / 8], &retail_73ff10[(0x740fb8 - 0x73ff10) / 8], &retail_73ff10[(0x740fc0 - 0x73ff10) / 8], &retail_73ff10[(0x740fc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740fd0 - 0x73ff10) / 8], &retail_73ff10[(0x740fd8 - 0x73ff10) / 8], &retail_73ff10[(0x740fe0 - 0x73ff10) / 8], &retail_73ff10[(0x740fe8 - 0x73ff10) / 8],
    &retail_73ff10[(0x740ff0 - 0x73ff10) / 8], &retail_73ff10[(0x740ff8 - 0x73ff10) / 8], &retail_73ff10[(0x741000 - 0x73ff10) / 8], &retail_73ff10[(0x741008 - 0x73ff10) / 8],
    &retail_73ff10[(0x741010 - 0x73ff10) / 8], &retail_73ff10[(0x741018 - 0x73ff10) / 8], &retail_73ff10[(0x741020 - 0x73ff10) / 8], &retail_73ff10[(0x741028 - 0x73ff10) / 8],
    &retail_73ff10[(0x741030 - 0x73ff10) / 8], &retail_73ff10[(0x741038 - 0x73ff10) / 8], &retail_73ff10[(0x741040 - 0x73ff10) / 8], &retail_73ff10[(0x741048 - 0x73ff10) / 8],
    &retail_73ff10[(0x741050 - 0x73ff10) / 8], &retail_73ff10[(0x741058 - 0x73ff10) / 8], &retail_73ff10[(0x741060 - 0x73ff10) / 8], &retail_73ff10[(0x741068 - 0x73ff10) / 8],
    &retail_73ff10[(0x741070 - 0x73ff10) / 8], &retail_73ff10[(0x741078 - 0x73ff10) / 8], &retail_73ff10[(0x741080 - 0x73ff10) / 8], &retail_73ff10[(0x741088 - 0x73ff10) / 8],
    &retail_73ff10[(0x741090 - 0x73ff10) / 8], &retail_73ff10[(0x741098 - 0x73ff10) / 8], &retail_73ff10[(0x7410a0 - 0x73ff10) / 8], &retail_73ff10[(0x7410a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7410b0 - 0x73ff10) / 8], &retail_73ff10[(0x7410b8 - 0x73ff10) / 8], &retail_73ff10[(0x7410c0 - 0x73ff10) / 8], &retail_73ff10[(0x7410c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7410d0 - 0x73ff10) / 8], &retail_73ff10[(0x7410d8 - 0x73ff10) / 8], &retail_73ff10[(0x7410e0 - 0x73ff10) / 8], &retail_73ff10[(0x7410e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7410f0 - 0x73ff10) / 8], &retail_73ff10[(0x7410f8 - 0x73ff10) / 8], &retail_73ff10[(0x741100 - 0x73ff10) / 8], &retail_73ff10[(0x741108 - 0x73ff10) / 8],
    &retail_73ff10[(0x741110 - 0x73ff10) / 8], &retail_73ff10[(0x741118 - 0x73ff10) / 8], &retail_73ff10[(0x741120 - 0x73ff10) / 8], &retail_73ff10[(0x741128 - 0x73ff10) / 8],
    &retail_73ff10[(0x741130 - 0x73ff10) / 8], &retail_73ff10[(0x741138 - 0x73ff10) / 8], &retail_73ff10[(0x741140 - 0x73ff10) / 8], &retail_73ff10[(0x741148 - 0x73ff10) / 8],
    &retail_73ff10[(0x741150 - 0x73ff10) / 8], &retail_73ff10[(0x741158 - 0x73ff10) / 8], &retail_73ff10[(0x741160 - 0x73ff10) / 8], &retail_73ff10[(0x741168 - 0x73ff10) / 8],
    &retail_73ff10[(0x741170 - 0x73ff10) / 8], &retail_73ff10[(0x741178 - 0x73ff10) / 8], &retail_73ff10[(0x741180 - 0x73ff10) / 8], &retail_73ff10[(0x741188 - 0x73ff10) / 8],
    &retail_73ff10[(0x741190 - 0x73ff10) / 8], &retail_73ff10[(0x741198 - 0x73ff10) / 8], &retail_73ff10[(0x7411a0 - 0x73ff10) / 8], &retail_73ff10[(0x7411a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7411b0 - 0x73ff10) / 8], &retail_73ff10[(0x7411b8 - 0x73ff10) / 8], &retail_73ff10[(0x7411c0 - 0x73ff10) / 8], &retail_73ff10[(0x7411c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7411d0 - 0x73ff10) / 8], &retail_73ff10[(0x7411d8 - 0x73ff10) / 8], &retail_73ff10[(0x7411e0 - 0x73ff10) / 8], &retail_73ff10[(0x7411e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7411f0 - 0x73ff10) / 8], &retail_73ff10[(0x7411f8 - 0x73ff10) / 8], &retail_73ff10[(0x741200 - 0x73ff10) / 8], &retail_73ff10[(0x741208 - 0x73ff10) / 8],
    &retail_73ff10[(0x741210 - 0x73ff10) / 8], &retail_73ff10[(0x741218 - 0x73ff10) / 8], &retail_73ff10[(0x741220 - 0x73ff10) / 8], &retail_73ff10[(0x741228 - 0x73ff10) / 8],
    &retail_73ff10[(0x741230 - 0x73ff10) / 8], &retail_73ff10[(0x741238 - 0x73ff10) / 8], &retail_73ff10[(0x741240 - 0x73ff10) / 8], &retail_73ff10[(0x741248 - 0x73ff10) / 8],
    &retail_73ff10[(0x741250 - 0x73ff10) / 8], &retail_73ff10[(0x741258 - 0x73ff10) / 8], &retail_73ff10[(0x741260 - 0x73ff10) / 8], &retail_73ff10[(0x741268 - 0x73ff10) / 8],
    &retail_73ff10[(0x741270 - 0x73ff10) / 8], &retail_73ff10[(0x741278 - 0x73ff10) / 8], &retail_73ff10[(0x741280 - 0x73ff10) / 8], &retail_73ff10[(0x741288 - 0x73ff10) / 8],
    &retail_73ff10[(0x741290 - 0x73ff10) / 8], &retail_73ff10[(0x741298 - 0x73ff10) / 8], &retail_73ff10[(0x7412a0 - 0x73ff10) / 8], &retail_73ff10[(0x7412a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7412b0 - 0x73ff10) / 8], &retail_73ff10[(0x7412b8 - 0x73ff10) / 8], &retail_73ff10[(0x7412c0 - 0x73ff10) / 8], &retail_73ff10[(0x7412c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7412d0 - 0x73ff10) / 8], &retail_73ff10[(0x7412d8 - 0x73ff10) / 8], &retail_73ff10[(0x7412e0 - 0x73ff10) / 8], &retail_73ff10[(0x7412e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7412f0 - 0x73ff10) / 8], &retail_73ff10[(0x7412f8 - 0x73ff10) / 8], &retail_73ff10[(0x741300 - 0x73ff10) / 8], &retail_73ff10[(0x741308 - 0x73ff10) / 8],
    &retail_73ff10[(0x741310 - 0x73ff10) / 8], &retail_73ff10[(0x741318 - 0x73ff10) / 8], &retail_73ff10[(0x741320 - 0x73ff10) / 8], &retail_73ff10[(0x741328 - 0x73ff10) / 8],
    &retail_73ff10[(0x741330 - 0x73ff10) / 8], &retail_73ff10[(0x741338 - 0x73ff10) / 8], &retail_73ff10[(0x741340 - 0x73ff10) / 8], &retail_73ff10[(0x741348 - 0x73ff10) / 8],
    &retail_73ff10[(0x741350 - 0x73ff10) / 8], &retail_73ff10[(0x741358 - 0x73ff10) / 8], &retail_73ff10[(0x741360 - 0x73ff10) / 8], &retail_73ff10[(0x741368 - 0x73ff10) / 8],
    &retail_73ff10[(0x741370 - 0x73ff10) / 8], &retail_73ff10[(0x741378 - 0x73ff10) / 8], &retail_73ff10[(0x741380 - 0x73ff10) / 8], &retail_73ff10[(0x741388 - 0x73ff10) / 8],
    &retail_73ff10[(0x741390 - 0x73ff10) / 8], &retail_73ff10[(0x741398 - 0x73ff10) / 8], &retail_73ff10[(0x7413a0 - 0x73ff10) / 8], &retail_73ff10[(0x7413a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7413b0 - 0x73ff10) / 8], &retail_73ff10[(0x7413b8 - 0x73ff10) / 8], &retail_73ff10[(0x7413c0 - 0x73ff10) / 8], &retail_73ff10[(0x7413c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7413d0 - 0x73ff10) / 8], &retail_73ff10[(0x7413d8 - 0x73ff10) / 8], &retail_73ff10[(0x7413e0 - 0x73ff10) / 8], &retail_73ff10[(0x7413e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7413f0 - 0x73ff10) / 8], &retail_73ff10[(0x7413f8 - 0x73ff10) / 8], &retail_73ff10[(0x741400 - 0x73ff10) / 8], &retail_73ff10[(0x741408 - 0x73ff10) / 8],
    &retail_73ff10[(0x741410 - 0x73ff10) / 8], &retail_73ff10[(0x741418 - 0x73ff10) / 8], &retail_73ff10[(0x741420 - 0x73ff10) / 8], &retail_73ff10[(0x741428 - 0x73ff10) / 8],
    &retail_73ff10[(0x741430 - 0x73ff10) / 8], &retail_73ff10[(0x741438 - 0x73ff10) / 8], &retail_73ff10[(0x741440 - 0x73ff10) / 8], &retail_73ff10[(0x741448 - 0x73ff10) / 8],
    &retail_73ff10[(0x741450 - 0x73ff10) / 8], &retail_73ff10[(0x741458 - 0x73ff10) / 8], &retail_73ff10[(0x741460 - 0x73ff10) / 8], &retail_73ff10[(0x741468 - 0x73ff10) / 8],
    &retail_73ff10[(0x741470 - 0x73ff10) / 8], &retail_73ff10[(0x741478 - 0x73ff10) / 8], &retail_73ff10[(0x741480 - 0x73ff10) / 8], &retail_73ff10[(0x741488 - 0x73ff10) / 8],
    &retail_73ff10[(0x741490 - 0x73ff10) / 8], &retail_73ff10[(0x741498 - 0x73ff10) / 8], &retail_73ff10[(0x7414a0 - 0x73ff10) / 8], &retail_73ff10[(0x7414a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7414b0 - 0x73ff10) / 8], &retail_73ff10[(0x7414b8 - 0x73ff10) / 8], &retail_73ff10[(0x7414c0 - 0x73ff10) / 8], &retail_73ff10[(0x7414c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7414d0 - 0x73ff10) / 8], &retail_73ff10[(0x7414d8 - 0x73ff10) / 8], &retail_73ff10[(0x7414e0 - 0x73ff10) / 8], &retail_73ff10[(0x7414e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7414f0 - 0x73ff10) / 8], &retail_73ff10[(0x7414f8 - 0x73ff10) / 8], &retail_73ff10[(0x741500 - 0x73ff10) / 8], &retail_73ff10[(0x741508 - 0x73ff10) / 8],
    &retail_73ff10[(0x741510 - 0x73ff10) / 8], &retail_73ff10[(0x741518 - 0x73ff10) / 8], &retail_73ff10[(0x741520 - 0x73ff10) / 8], &retail_73ff10[(0x741528 - 0x73ff10) / 8],
    &retail_73ff10[(0x741530 - 0x73ff10) / 8], &retail_73ff10[(0x741538 - 0x73ff10) / 8], &retail_73ff10[(0x741540 - 0x73ff10) / 8], &retail_73ff10[(0x741548 - 0x73ff10) / 8],
    &retail_73ff10[(0x741550 - 0x73ff10) / 8], &retail_73ff10[(0x741558 - 0x73ff10) / 8], &retail_73ff10[(0x741560 - 0x73ff10) / 8], &retail_73ff10[(0x741568 - 0x73ff10) / 8],
    &retail_73ff10[(0x741570 - 0x73ff10) / 8], &retail_73ff10[(0x741578 - 0x73ff10) / 8], &retail_73ff10[(0x741580 - 0x73ff10) / 8], &retail_73ff10[(0x741588 - 0x73ff10) / 8],
    &retail_73ff10[(0x741590 - 0x73ff10) / 8], &retail_73ff10[(0x741598 - 0x73ff10) / 8], &retail_73ff10[(0x7415a0 - 0x73ff10) / 8], &retail_73ff10[(0x7415a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7415b0 - 0x73ff10) / 8], &retail_73ff10[(0x7415b8 - 0x73ff10) / 8], &retail_73ff10[(0x7415c0 - 0x73ff10) / 8], &retail_73ff10[(0x7415c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7415d0 - 0x73ff10) / 8], &retail_73ff10[(0x7415d8 - 0x73ff10) / 8], &retail_73ff10[(0x7415e0 - 0x73ff10) / 8], &retail_73ff10[(0x7415e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7415f0 - 0x73ff10) / 8], &retail_73ff10[(0x7415f8 - 0x73ff10) / 8], &retail_73ff10[(0x741600 - 0x73ff10) / 8], &retail_73ff10[(0x741608 - 0x73ff10) / 8],
    &retail_73ff10[(0x741610 - 0x73ff10) / 8], &retail_73ff10[(0x741618 - 0x73ff10) / 8], &retail_73ff10[(0x741620 - 0x73ff10) / 8], &retail_73ff10[(0x741628 - 0x73ff10) / 8],
    &retail_73ff10[(0x741630 - 0x73ff10) / 8], &retail_73ff10[(0x741638 - 0x73ff10) / 8], &retail_73ff10[(0x741640 - 0x73ff10) / 8], &retail_73ff10[(0x741648 - 0x73ff10) / 8],
    &retail_73ff10[(0x741650 - 0x73ff10) / 8], &retail_73ff10[(0x741658 - 0x73ff10) / 8], &retail_73ff10[(0x741660 - 0x73ff10) / 8], &retail_73ff10[(0x741668 - 0x73ff10) / 8],
    &retail_73ff10[(0x741670 - 0x73ff10) / 8], &retail_73ff10[(0x741678 - 0x73ff10) / 8], &retail_73ff10[(0x741680 - 0x73ff10) / 8], &retail_73ff10[(0x741688 - 0x73ff10) / 8],
    &retail_73ff10[(0x741690 - 0x73ff10) / 8], &retail_73ff10[(0x741698 - 0x73ff10) / 8], &retail_73ff10[(0x7416a0 - 0x73ff10) / 8], &retail_73ff10[(0x7416a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7416b0 - 0x73ff10) / 8], &retail_73ff10[(0x7416b8 - 0x73ff10) / 8], &retail_73ff10[(0x7416c0 - 0x73ff10) / 8], &retail_73ff10[(0x7416c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7416d0 - 0x73ff10) / 8], &retail_73ff10[(0x7416d8 - 0x73ff10) / 8], &retail_73ff10[(0x7416e0 - 0x73ff10) / 8], &retail_73ff10[(0x7416e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7416f0 - 0x73ff10) / 8], &retail_73ff10[(0x7416f8 - 0x73ff10) / 8], &retail_73ff10[(0x741700 - 0x73ff10) / 8], &retail_73ff10[(0x741708 - 0x73ff10) / 8],
    &retail_73ff10[(0x741710 - 0x73ff10) / 8], &retail_73ff10[(0x741718 - 0x73ff10) / 8], &retail_73ff10[(0x741720 - 0x73ff10) / 8], &retail_73ff10[(0x741728 - 0x73ff10) / 8],
    &retail_73ff10[(0x741730 - 0x73ff10) / 8], &retail_73ff10[(0x741738 - 0x73ff10) / 8], &retail_73ff10[(0x741740 - 0x73ff10) / 8], &retail_73ff10[(0x741748 - 0x73ff10) / 8],
    &retail_73ff10[(0x741750 - 0x73ff10) / 8], &retail_73ff10[(0x741758 - 0x73ff10) / 8], &retail_73ff10[(0x741760 - 0x73ff10) / 8], &retail_73ff10[(0x741768 - 0x73ff10) / 8],
    &retail_73ff10[(0x741770 - 0x73ff10) / 8], &retail_73ff10[(0x741778 - 0x73ff10) / 8], &retail_73ff10[(0x741780 - 0x73ff10) / 8], &retail_73ff10[(0x741788 - 0x73ff10) / 8],
    &retail_73ff10[(0x741790 - 0x73ff10) / 8], &retail_73ff10[(0x741798 - 0x73ff10) / 8], &retail_73ff10[(0x7417a0 - 0x73ff10) / 8], &retail_73ff10[(0x7417a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7417b0 - 0x73ff10) / 8], &retail_73ff10[(0x7417b8 - 0x73ff10) / 8], &retail_73ff10[(0x7417c0 - 0x73ff10) / 8], &retail_73ff10[(0x7417c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7417d0 - 0x73ff10) / 8], &retail_73ff10[(0x7417d8 - 0x73ff10) / 8], &retail_73ff10[(0x7417e0 - 0x73ff10) / 8], &retail_73ff10[(0x7417e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7417f0 - 0x73ff10) / 8], &retail_73ff10[(0x7417f8 - 0x73ff10) / 8], &retail_73ff10[(0x741800 - 0x73ff10) / 8], &retail_73ff10[(0x741808 - 0x73ff10) / 8],
    &retail_73ff10[(0x741810 - 0x73ff10) / 8], &retail_73ff10[(0x741818 - 0x73ff10) / 8], &retail_73ff10[(0x741820 - 0x73ff10) / 8], &retail_73ff10[(0x741828 - 0x73ff10) / 8],
    &retail_73ff10[(0x741830 - 0x73ff10) / 8], &retail_73ff10[(0x741838 - 0x73ff10) / 8], &retail_73ff10[(0x741840 - 0x73ff10) / 8], &retail_73ff10[(0x741848 - 0x73ff10) / 8],
    &retail_73ff10[(0x741850 - 0x73ff10) / 8], &retail_73ff10[(0x741858 - 0x73ff10) / 8], &retail_73ff10[(0x741860 - 0x73ff10) / 8], &retail_73ff10[(0x741868 - 0x73ff10) / 8],
    &retail_73ff10[(0x741870 - 0x73ff10) / 8], &retail_73ff10[(0x741878 - 0x73ff10) / 8], &retail_73ff10[(0x741880 - 0x73ff10) / 8], &retail_73ff10[(0x741888 - 0x73ff10) / 8],
    &retail_73ff10[(0x741890 - 0x73ff10) / 8], &retail_73ff10[(0x741898 - 0x73ff10) / 8], &retail_73ff10[(0x7418a0 - 0x73ff10) / 8], &retail_73ff10[(0x7418a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7418b0 - 0x73ff10) / 8], &retail_73ff10[(0x7418b8 - 0x73ff10) / 8], &retail_73ff10[(0x7418c0 - 0x73ff10) / 8], &retail_73ff10[(0x7418c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7418d0 - 0x73ff10) / 8], &retail_73ff10[(0x7418d8 - 0x73ff10) / 8], &retail_73ff10[(0x7418e0 - 0x73ff10) / 8], &retail_73ff10[(0x7418e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7418f0 - 0x73ff10) / 8], &retail_73ff10[(0x7418f8 - 0x73ff10) / 8], &retail_73ff10[(0x741900 - 0x73ff10) / 8], &retail_73ff10[(0x741908 - 0x73ff10) / 8],
    &retail_73ff10[(0x741910 - 0x73ff10) / 8], &retail_73ff10[(0x741918 - 0x73ff10) / 8], &retail_73ff10[(0x741920 - 0x73ff10) / 8], &retail_73ff10[(0x741928 - 0x73ff10) / 8],
    &retail_73ff10[(0x741930 - 0x73ff10) / 8], &retail_73ff10[(0x741938 - 0x73ff10) / 8], &retail_73ff10[(0x741940 - 0x73ff10) / 8], &retail_73ff10[(0x741948 - 0x73ff10) / 8],
    &retail_73ff10[(0x741950 - 0x73ff10) / 8], &retail_73ff10[(0x741958 - 0x73ff10) / 8], &retail_73ff10[(0x741960 - 0x73ff10) / 8], &retail_73ff10[(0x741968 - 0x73ff10) / 8],
    &retail_73ff10[(0x741970 - 0x73ff10) / 8], &retail_73ff10[(0x741978 - 0x73ff10) / 8], &retail_73ff10[(0x741980 - 0x73ff10) / 8], &retail_73ff10[(0x741988 - 0x73ff10) / 8],
    &retail_73ff10[(0x741990 - 0x73ff10) / 8], &retail_73ff10[(0x741998 - 0x73ff10) / 8], &retail_73ff10[(0x7419a0 - 0x73ff10) / 8], &retail_73ff10[(0x7419a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7419b0 - 0x73ff10) / 8], &retail_73ff10[(0x7419b8 - 0x73ff10) / 8], &retail_73ff10[(0x7419c0 - 0x73ff10) / 8], &retail_73ff10[(0x7419c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7419d0 - 0x73ff10) / 8], &retail_73ff10[(0x7419d8 - 0x73ff10) / 8], &retail_73ff10[(0x7419e0 - 0x73ff10) / 8], &retail_73ff10[(0x7419e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7419f0 - 0x73ff10) / 8], &retail_73ff10[(0x7419f8 - 0x73ff10) / 8], &retail_73ff10[(0x741a00 - 0x73ff10) / 8], &retail_73ff10[(0x741a08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741a10 - 0x73ff10) / 8], &retail_73ff10[(0x741a18 - 0x73ff10) / 8], &retail_73ff10[(0x741a20 - 0x73ff10) / 8], &retail_73ff10[(0x741a28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741a30 - 0x73ff10) / 8], &retail_73ff10[(0x741a38 - 0x73ff10) / 8], &retail_73ff10[(0x741a40 - 0x73ff10) / 8], &retail_73ff10[(0x741a48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741a50 - 0x73ff10) / 8], &retail_73ff10[(0x741a58 - 0x73ff10) / 8], &retail_73ff10[(0x741a60 - 0x73ff10) / 8], &retail_73ff10[(0x741a68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741a70 - 0x73ff10) / 8], &retail_73ff10[(0x741a78 - 0x73ff10) / 8], &retail_73ff10[(0x741a80 - 0x73ff10) / 8], &retail_73ff10[(0x741a88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741a90 - 0x73ff10) / 8], &retail_73ff10[(0x741a98 - 0x73ff10) / 8], &retail_73ff10[(0x741aa0 - 0x73ff10) / 8], &retail_73ff10[(0x741aa8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741ab0 - 0x73ff10) / 8], &retail_73ff10[(0x741ab8 - 0x73ff10) / 8], &retail_73ff10[(0x741ac0 - 0x73ff10) / 8], &retail_73ff10[(0x741ac8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741ad0 - 0x73ff10) / 8], &retail_73ff10[(0x741ad8 - 0x73ff10) / 8], &retail_73ff10[(0x741ae0 - 0x73ff10) / 8], &retail_73ff10[(0x741ae8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741af0 - 0x73ff10) / 8], &retail_73ff10[(0x741af8 - 0x73ff10) / 8], &retail_73ff10[(0x741b00 - 0x73ff10) / 8], &retail_73ff10[(0x741b08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741b10 - 0x73ff10) / 8], &retail_73ff10[(0x741b18 - 0x73ff10) / 8], &retail_73ff10[(0x741b20 - 0x73ff10) / 8], &retail_73ff10[(0x741b28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741b30 - 0x73ff10) / 8], &retail_73ff10[(0x741b38 - 0x73ff10) / 8], &retail_73ff10[(0x741b40 - 0x73ff10) / 8], &retail_73ff10[(0x741b48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741b50 - 0x73ff10) / 8], &retail_73ff10[(0x741b58 - 0x73ff10) / 8], &retail_73ff10[(0x741b60 - 0x73ff10) / 8], &retail_73ff10[(0x741b68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741b70 - 0x73ff10) / 8], &retail_73ff10[(0x741b78 - 0x73ff10) / 8], &retail_73ff10[(0x741b80 - 0x73ff10) / 8], &retail_73ff10[(0x741b88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741b90 - 0x73ff10) / 8], &retail_73ff10[(0x741b98 - 0x73ff10) / 8], &retail_73ff10[(0x741ba0 - 0x73ff10) / 8], &retail_73ff10[(0x741ba8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741bb0 - 0x73ff10) / 8], &retail_73ff10[(0x741bb8 - 0x73ff10) / 8], &retail_73ff10[(0x741bc0 - 0x73ff10) / 8], &retail_73ff10[(0x741bc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741bd0 - 0x73ff10) / 8], &retail_73ff10[(0x741bd8 - 0x73ff10) / 8], &retail_73ff10[(0x741be0 - 0x73ff10) / 8], &retail_73ff10[(0x741be8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741bf0 - 0x73ff10) / 8], &retail_73ff10[(0x741bf8 - 0x73ff10) / 8], &retail_73ff10[(0x741c00 - 0x73ff10) / 8], &retail_73ff10[(0x741c08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741c10 - 0x73ff10) / 8], &retail_73ff10[(0x741c18 - 0x73ff10) / 8], &retail_73ff10[(0x741c20 - 0x73ff10) / 8], &retail_73ff10[(0x741c28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741c30 - 0x73ff10) / 8], &retail_73ff10[(0x741c38 - 0x73ff10) / 8], &retail_73ff10[(0x741c40 - 0x73ff10) / 8], &retail_73ff10[(0x741c48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741c50 - 0x73ff10) / 8], &retail_73ff10[(0x741c58 - 0x73ff10) / 8], &retail_73ff10[(0x741c60 - 0x73ff10) / 8], &retail_73ff10[(0x741c68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741c70 - 0x73ff10) / 8], &retail_73ff10[(0x741c78 - 0x73ff10) / 8], &retail_73ff10[(0x741c80 - 0x73ff10) / 8], &retail_73ff10[(0x741c88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741c90 - 0x73ff10) / 8], &retail_73ff10[(0x741c98 - 0x73ff10) / 8], &retail_73ff10[(0x741ca0 - 0x73ff10) / 8], &retail_73ff10[(0x741ca8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741cb0 - 0x73ff10) / 8], &retail_73ff10[(0x741cb8 - 0x73ff10) / 8], &retail_73ff10[(0x741cc0 - 0x73ff10) / 8], &retail_73ff10[(0x741cc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741cd0 - 0x73ff10) / 8], &retail_73ff10[(0x741cd8 - 0x73ff10) / 8], &retail_73ff10[(0x741ce0 - 0x73ff10) / 8], &retail_73ff10[(0x741ce8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741cf0 - 0x73ff10) / 8], &retail_73ff10[(0x741cf8 - 0x73ff10) / 8], &retail_73ff10[(0x741d00 - 0x73ff10) / 8], &retail_73ff10[(0x741d08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741d10 - 0x73ff10) / 8], &retail_73ff10[(0x741d18 - 0x73ff10) / 8], &retail_73ff10[(0x741d20 - 0x73ff10) / 8], &retail_73ff10[(0x741d28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741d30 - 0x73ff10) / 8], &retail_73ff10[(0x741d38 - 0x73ff10) / 8], &retail_73ff10[(0x741d40 - 0x73ff10) / 8], &retail_73ff10[(0x741d48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741d50 - 0x73ff10) / 8], &retail_73ff10[(0x741d58 - 0x73ff10) / 8], &retail_73ff10[(0x741d60 - 0x73ff10) / 8], &retail_73ff10[(0x741d68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741d70 - 0x73ff10) / 8], &retail_73ff10[(0x741d78 - 0x73ff10) / 8], &retail_73ff10[(0x741d80 - 0x73ff10) / 8], &retail_73ff10[(0x741d88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741d90 - 0x73ff10) / 8], &retail_73ff10[(0x741d98 - 0x73ff10) / 8], &retail_73ff10[(0x741da0 - 0x73ff10) / 8], &retail_73ff10[(0x741da8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741db0 - 0x73ff10) / 8], &retail_73ff10[(0x741db8 - 0x73ff10) / 8], &retail_73ff10[(0x741dc0 - 0x73ff10) / 8], &retail_73ff10[(0x741dc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741dd0 - 0x73ff10) / 8], &retail_73ff10[(0x741dd8 - 0x73ff10) / 8], &retail_73ff10[(0x741de0 - 0x73ff10) / 8], &retail_73ff10[(0x741de8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741df0 - 0x73ff10) / 8], &retail_73ff10[(0x741df8 - 0x73ff10) / 8], &retail_73ff10[(0x741e00 - 0x73ff10) / 8], &retail_73ff10[(0x741e08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741e10 - 0x73ff10) / 8], &retail_73ff10[(0x741e18 - 0x73ff10) / 8], &retail_73ff10[(0x741e20 - 0x73ff10) / 8], &retail_73ff10[(0x741e28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741e30 - 0x73ff10) / 8], &retail_73ff10[(0x741e38 - 0x73ff10) / 8], &retail_73ff10[(0x741e40 - 0x73ff10) / 8], &retail_73ff10[(0x741e48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741e50 - 0x73ff10) / 8], &retail_73ff10[(0x741e58 - 0x73ff10) / 8], &retail_73ff10[(0x741e60 - 0x73ff10) / 8], &retail_73ff10[(0x741e68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741e70 - 0x73ff10) / 8], &retail_73ff10[(0x741e78 - 0x73ff10) / 8], &retail_73ff10[(0x741e80 - 0x73ff10) / 8], &retail_73ff10[(0x741e88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741e90 - 0x73ff10) / 8], &retail_73ff10[(0x741e98 - 0x73ff10) / 8], &retail_73ff10[(0x741ea0 - 0x73ff10) / 8], &retail_73ff10[(0x741ea8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741eb0 - 0x73ff10) / 8], &retail_73ff10[(0x741eb8 - 0x73ff10) / 8], &retail_73ff10[(0x741ec0 - 0x73ff10) / 8], &retail_73ff10[(0x741ec8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741ed0 - 0x73ff10) / 8], &retail_73ff10[(0x741ed8 - 0x73ff10) / 8], &retail_73ff10[(0x741ee0 - 0x73ff10) / 8], &retail_73ff10[(0x741ee8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741ef0 - 0x73ff10) / 8], &retail_73ff10[(0x741ef8 - 0x73ff10) / 8], &retail_73ff10[(0x741f00 - 0x73ff10) / 8], &retail_73ff10[(0x741f08 - 0x73ff10) / 8],
    &retail_73ff10[(0x741f10 - 0x73ff10) / 8], &retail_73ff10[(0x741f18 - 0x73ff10) / 8], &retail_73ff10[(0x741f20 - 0x73ff10) / 8], &retail_73ff10[(0x741f28 - 0x73ff10) / 8],
    &retail_73ff10[(0x741f30 - 0x73ff10) / 8], &retail_73ff10[(0x741f38 - 0x73ff10) / 8], &retail_73ff10[(0x741f40 - 0x73ff10) / 8], &retail_73ff10[(0x741f48 - 0x73ff10) / 8],
    &retail_73ff10[(0x741f50 - 0x73ff10) / 8], &retail_73ff10[(0x741f58 - 0x73ff10) / 8], &retail_73ff10[(0x741f60 - 0x73ff10) / 8], &retail_73ff10[(0x741f68 - 0x73ff10) / 8],
    &retail_73ff10[(0x741f70 - 0x73ff10) / 8], &retail_73ff10[(0x741f78 - 0x73ff10) / 8], &retail_73ff10[(0x741f80 - 0x73ff10) / 8], &retail_73ff10[(0x741f88 - 0x73ff10) / 8],
    &retail_73ff10[(0x741f90 - 0x73ff10) / 8], &retail_73ff10[(0x741f98 - 0x73ff10) / 8], &retail_73ff10[(0x741fa0 - 0x73ff10) / 8], &retail_73ff10[(0x741fa8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741fb0 - 0x73ff10) / 8], &retail_73ff10[(0x741fb8 - 0x73ff10) / 8], &retail_73ff10[(0x741fc0 - 0x73ff10) / 8], &retail_73ff10[(0x741fc8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741fd0 - 0x73ff10) / 8], &retail_73ff10[(0x741fd8 - 0x73ff10) / 8], &retail_73ff10[(0x741fe0 - 0x73ff10) / 8], &retail_73ff10[(0x741fe8 - 0x73ff10) / 8],
    &retail_73ff10[(0x741ff0 - 0x73ff10) / 8], &retail_73ff10[(0x741ff8 - 0x73ff10) / 8], &retail_73ff10[(0x742000 - 0x73ff10) / 8], &retail_73ff10[(0x742008 - 0x73ff10) / 8],
    &retail_73ff10[(0x742010 - 0x73ff10) / 8], &retail_73ff10[(0x742018 - 0x73ff10) / 8], &retail_73ff10[(0x742020 - 0x73ff10) / 8], &retail_73ff10[(0x742028 - 0x73ff10) / 8],
    &retail_73ff10[(0x742030 - 0x73ff10) / 8], &retail_73ff10[(0x742038 - 0x73ff10) / 8], &retail_73ff10[(0x742040 - 0x73ff10) / 8], &retail_73ff10[(0x742048 - 0x73ff10) / 8],
    &retail_73ff10[(0x742050 - 0x73ff10) / 8], &retail_73ff10[(0x742058 - 0x73ff10) / 8], &retail_73ff10[(0x742060 - 0x73ff10) / 8], &retail_73ff10[(0x742068 - 0x73ff10) / 8],
    &retail_73ff10[(0x742070 - 0x73ff10) / 8], &retail_73ff10[(0x742078 - 0x73ff10) / 8], &retail_73ff10[(0x742080 - 0x73ff10) / 8], &retail_73ff10[(0x742088 - 0x73ff10) / 8],
    &retail_73ff10[(0x742090 - 0x73ff10) / 8], &retail_73ff10[(0x742098 - 0x73ff10) / 8], &retail_73ff10[(0x7420a0 - 0x73ff10) / 8], &retail_73ff10[(0x7420a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7420b0 - 0x73ff10) / 8], &retail_73ff10[(0x7420b8 - 0x73ff10) / 8], &retail_73ff10[(0x7420c0 - 0x73ff10) / 8], &retail_73ff10[(0x7420c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7420d0 - 0x73ff10) / 8], &retail_73ff10[(0x7420d8 - 0x73ff10) / 8], &retail_73ff10[(0x7420e0 - 0x73ff10) / 8], &retail_73ff10[(0x7420e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7420f0 - 0x73ff10) / 8], &retail_73ff10[(0x7420f8 - 0x73ff10) / 8], &retail_73ff10[(0x742100 - 0x73ff10) / 8], &retail_73ff10[(0x742108 - 0x73ff10) / 8],
    &retail_73ff10[(0x742110 - 0x73ff10) / 8], &retail_73ff10[(0x742118 - 0x73ff10) / 8], &retail_73ff10[(0x742120 - 0x73ff10) / 8], &retail_73ff10[(0x742128 - 0x73ff10) / 8],
    &retail_73ff10[(0x742130 - 0x73ff10) / 8], &retail_73ff10[(0x742138 - 0x73ff10) / 8], &retail_73ff10[(0x742140 - 0x73ff10) / 8], &retail_73ff10[(0x742148 - 0x73ff10) / 8],
    &retail_73ff10[(0x742150 - 0x73ff10) / 8], &retail_73ff10[(0x742158 - 0x73ff10) / 8],
    // tmp/probe: the 164 retail entries after the 1098 the source has (GAME-CHANGES F22)
    &retail_73ff10[(0x742160 - 0x73ff10) / 8],
    &retail_73ff10[(0x742168 - 0x73ff10) / 8],
    &retail_73ff10[(0x742170 - 0x73ff10) / 8],
    &retail_73ff10[(0x742178 - 0x73ff10) / 8],
    &retail_73ff10[(0x742180 - 0x73ff10) / 8],
    &retail_73ff10[(0x742188 - 0x73ff10) / 8],
    &retail_73ff10[(0x742190 - 0x73ff10) / 8],
    &retail_73ff10[(0x742198 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421a0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421b0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421b8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421c0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421d0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421d8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421e0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421f0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7421f8 - 0x73ff10) / 8],
    &retail_73ff10[(0x742200 - 0x73ff10) / 8],
    &retail_73ff10[(0x742208 - 0x73ff10) / 8],
    &retail_73ff10[(0x742210 - 0x73ff10) / 8],
    &retail_73ff10[(0x742218 - 0x73ff10) / 8],
    &retail_73ff10[(0x742220 - 0x73ff10) / 8],
    &retail_73ff10[(0x742228 - 0x73ff10) / 8],
    &retail_73ff10[(0x742230 - 0x73ff10) / 8],
    &retail_73ff10[(0x742238 - 0x73ff10) / 8],
    &retail_73ff10[(0x742240 - 0x73ff10) / 8],
    &retail_73ff10[(0x742248 - 0x73ff10) / 8],
    &retail_73ff10[(0x742250 - 0x73ff10) / 8],
    &retail_73ff10[(0x742258 - 0x73ff10) / 8],
    &retail_73ff10[(0x742260 - 0x73ff10) / 8],
    &retail_73ff10[(0x742268 - 0x73ff10) / 8],
    &retail_73ff10[(0x742270 - 0x73ff10) / 8],
    &retail_73ff10[(0x742278 - 0x73ff10) / 8],
    &retail_73ff10[(0x742280 - 0x73ff10) / 8],
    &retail_73ff10[(0x742288 - 0x73ff10) / 8],
    &retail_73ff10[(0x742290 - 0x73ff10) / 8],
    &retail_73ff10[(0x742298 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422a0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422b0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422b8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422c0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422d0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422d8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422e0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422f0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7422f8 - 0x73ff10) / 8],
    &retail_73ff10[(0x742300 - 0x73ff10) / 8],
    &retail_73ff10[(0x742308 - 0x73ff10) / 8],
    &retail_73ff10[(0x742310 - 0x73ff10) / 8],
    &retail_73ff10[(0x742318 - 0x73ff10) / 8],
    &retail_73ff10[(0x742320 - 0x73ff10) / 8],
    &retail_73ff10[(0x742328 - 0x73ff10) / 8],
    &retail_73ff10[(0x742330 - 0x73ff10) / 8],
    &retail_73ff10[(0x742338 - 0x73ff10) / 8],
    &retail_73ff10[(0x742340 - 0x73ff10) / 8],
    &retail_73ff10[(0x742348 - 0x73ff10) / 8],
    &retail_73ff10[(0x742350 - 0x73ff10) / 8],
    &retail_73ff10[(0x742358 - 0x73ff10) / 8],
    &retail_73ff10[(0x742360 - 0x73ff10) / 8],
    &retail_73ff10[(0x742368 - 0x73ff10) / 8],
    &retail_73ff10[(0x742370 - 0x73ff10) / 8],
    &retail_73ff10[(0x742378 - 0x73ff10) / 8],
    &retail_73ff10[(0x742380 - 0x73ff10) / 8],
    &retail_73ff10[(0x742388 - 0x73ff10) / 8],
    &retail_73ff10[(0x742390 - 0x73ff10) / 8],
    &retail_73ff10[(0x742398 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423a0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423b0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423b8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423c0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423d0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423d8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423e0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423f0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7423f8 - 0x73ff10) / 8],
    &retail_73ff10[(0x742400 - 0x73ff10) / 8],
    &retail_73ff10[(0x742408 - 0x73ff10) / 8],
    &retail_73ff10[(0x742410 - 0x73ff10) / 8],
    &retail_73ff10[(0x742418 - 0x73ff10) / 8],
    &retail_73ff10[(0x742420 - 0x73ff10) / 8],
    &retail_73ff10[(0x742428 - 0x73ff10) / 8],
    &retail_73ff10[(0x742430 - 0x73ff10) / 8],
    &retail_73ff10[(0x742438 - 0x73ff10) / 8],
    &retail_73ff10[(0x742440 - 0x73ff10) / 8],
    &retail_73ff10[(0x742448 - 0x73ff10) / 8],
    &retail_73ff10[(0x742450 - 0x73ff10) / 8],
    &retail_73ff10[(0x742458 - 0x73ff10) / 8],
    &retail_73ff10[(0x742460 - 0x73ff10) / 8],
    &retail_73ff10[(0x742468 - 0x73ff10) / 8],
    &retail_73ff10[(0x742470 - 0x73ff10) / 8],
    &retail_73ff10[(0x742478 - 0x73ff10) / 8],
    &retail_73ff10[(0x742480 - 0x73ff10) / 8],
    &retail_73ff10[(0x742488 - 0x73ff10) / 8],
    &retail_73ff10[(0x742490 - 0x73ff10) / 8],
    &retail_73ff10[(0x742498 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424a0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424b0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424b8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424c0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424d0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424d8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424e0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424f0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7424f8 - 0x73ff10) / 8],
    &retail_73ff10[(0x742500 - 0x73ff10) / 8],
    &retail_73ff10[(0x742508 - 0x73ff10) / 8],
    &retail_73ff10[(0x742510 - 0x73ff10) / 8],
    &retail_73ff10[(0x742518 - 0x73ff10) / 8],
    &retail_73ff10[(0x742520 - 0x73ff10) / 8],
    &retail_73ff10[(0x742528 - 0x73ff10) / 8],
    &retail_73ff10[(0x742530 - 0x73ff10) / 8],
    &retail_73ff10[(0x742538 - 0x73ff10) / 8],
    &retail_73ff10[(0x742540 - 0x73ff10) / 8],
    &retail_73ff10[(0x742548 - 0x73ff10) / 8],
    &retail_73ff10[(0x742550 - 0x73ff10) / 8],
    &retail_73ff10[(0x742558 - 0x73ff10) / 8],
    &retail_73ff10[(0x742560 - 0x73ff10) / 8],
    &retail_73ff10[(0x742568 - 0x73ff10) / 8],
    &retail_73ff10[(0x742570 - 0x73ff10) / 8],
    &retail_73ff10[(0x742578 - 0x73ff10) / 8],
    &retail_73ff10[(0x742580 - 0x73ff10) / 8],
    &retail_73ff10[(0x742588 - 0x73ff10) / 8],
    &retail_73ff10[(0x742590 - 0x73ff10) / 8],
    &retail_73ff10[(0x742598 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425a0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425a8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425b0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425b8 - 0x73ff10) / 8],
    // PC port: retail 0x827c5f2c is g_ai_debug_throttled_global (ai.cpp), 548 KB past retail_73ff10's 10,088 B slab.
    (hs_global_external *)&g_ai_debug_throttled_global,
    &retail_73ff10[(0x7425c0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425c8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425d0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425d8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425e0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425e8 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425f0 - 0x73ff10) / 8],
    &retail_73ff10[(0x7425f8 - 0x73ff10) / 8],
    &retail_73ff10[(0x742600 - 0x73ff10) / 8],
    &retail_73ff10[(0x742608 - 0x73ff10) / 8],
    &retail_73ff10[(0x742610 - 0x73ff10) / 8],
    &retail_73ff10[(0x742618 - 0x73ff10) / 8],
    &retail_73ff10[(0x742620 - 0x73ff10) / 8],
    &retail_73ff10[(0x742628 - 0x73ff10) / 8],
    &retail_73ff10[(0x742630 - 0x73ff10) / 8],
    &retail_73ff10[(0x742638 - 0x73ff10) / 8],
    &retail_73ff10[(0x742640 - 0x73ff10) / 8],
    &retail_73ff10[(0x742648 - 0x73ff10) / 8],
    &retail_73ff10[(0x742650 - 0x73ff10) / 8],
    &retail_73ff10[(0x742658 - 0x73ff10) / 8],
    &retail_73ff10[(0x742660 - 0x73ff10) / 8],
    &retail_73ff10[(0x742668 - 0x73ff10) / 8],
    &retail_73ff10[(0x742670 - 0x73ff10) / 8],
};
#else
#include "hs/hs_types.h"
#include "camera/camera_globals.h"
#include "rasterizer/hue_saturation_control.h"
#include "rasterizer/rasterizer.h"
#include "render/camera_fx_values.h"
#include "render/views/simple_view_types.h"

extern "C" {
extern signed char g_skies_delete_on_zone_set_switch_enable;
extern float minimum_havok_object_acceleration;
extern float minimum_havok_biped_object_acceleration;
extern bool effects_corpse_nonviolent;
extern bool g_minidump_always_force_regular_minidumps_with_ui;
extern bool g_enable_better_cpu_gpu_sync_hs_setting;
extern bool g_cinematic_prediction_enable;
extern bool enable_first_person_prediction;
extern bool enable_cluster_objects_prediction;
extern bool enable_entire_pvs_prediction;
extern bool enable_structure_prediction;
extern signed char clear_command_buffer_cache;
extern bool enable_tag_resource_prediction;
extern float g_motion_blur_center_falloff;
extern float g_motion_blur_expected_dt;
extern float g_motion_blur_max_x;
extern float g_motion_blur_max_y;
extern float g_motion_blur_scale_x;
extern float g_motion_blur_scale_y;
extern long g_motion_blur_taps;
extern bool g_force_buffer_2_frames;
extern bool g_reduce_widescreen_fov_during_cinematics;
extern float global_z_far;
extern bool use_command_buffers;
extern unsigned char g_disable_render_state_cache_optimization;
extern float sound_global_room_gain[];
extern bool enable_sound_transmission;
extern float g_texture_cam_exposure;
extern float g_texture_cam_illum_scale;
extern float g_texture_camera_near_plane;
extern float water_physics_velocity_maximum;
extern float water_physics_velocity_minimum;
extern long render_debug_depth_render;
extern long g_motion_blur_max_viewport_count;
extern bool disable_expensive_physics_rebuilding;
}

extern bool breakable_surface_effect_enabled;
extern bool g_morph_disallowed;
extern bool g_render_enable_screen_flashes;
extern float global_z_near;
extern long instance_default_fade_end_pixels;
extern long instance_default_fade_start_pixels;
extern bool render_lightmap_shadows_enabled;
extern float render_debug_depth_render_scale_r;
extern float render_debug_depth_render_scale_g;
extern float render_debug_depth_render_scale_b;

struct s_ai_debug_throttled_global;
extern s_ai_debug_throttled_global g_ai_debug_throttled_global;
extern bool render_lightmap_shadows_enabled;
extern float render_debug_depth_render_scale_r;
extern float render_debug_depth_render_scale_g;
extern float render_debug_depth_render_scale_b;

static short g_ai_number_values[54] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53,
};
static short g_movement_mode_numbers[7] = { 0, 1, 2, 3, 4, 5, 6 };
static short g_morph_form_values[3] = { 0, 1, 2 };
static bool g_render_true_gamma = true;
static bool lruv_lirp_enabled = true;
static float morph_time_ranged_tank = 1.5f;
static float morph_time_ranged_stealth = 1.5f;
static float morph_time_tank_ranged = 1.5f;
static float morph_time_tank_stealth = 1.5f;
static float morph_time_stealth_ranged = 1.5f;
static float morph_time_stealth_tank = 1.5f;
static long command_buffer_invalidate_rate = 16;
static bool debug_speaker_output_peak = false;
static bool sound_cache_graph = false;
static bool g_use_temporary_directory = false;
static bool debug_sound_mute_effect_sub_mix = false;
static bool debug_controller_latency = false;
static bool e3 = false;

static hs_global_external s_hs_global_external_records[1261] = {
    { _hs_type_boolean, 0 }, // debug_no_drawing
    { _hs_type_boolean, 0 }, // debug_force_all_player_views_to_default_player
    { _hs_type_boolean, 0 }, // debug_render_freeze
    { _hs_type_boolean, 0 }, // debug_render_horizontal_splitscreen
    { _hs_type_boolean, 0 }, // debug_load_panic_to_main_menu
    { _hs_type_boolean, 0 }, // display_framerate
    { _hs_type_boolean, 0 }, // display_pulse_rates
    { _hs_type_boolean, 0 }, // display_throttle_rates
    { _hs_type_boolean, 0 }, // display_lag_times
    { _hs_type_boolean, 0 }, // display_frame_deltas
    { _hs_type_boolean, 0 }, // console_status_string_render
    { _hs_type_boolean, 0 }, // console_pauses_game
    { _hs_type_boolean, 0 }, // framerate_infinite
    { _hs_type_boolean, 0 }, // framerate_debug
    { _hs_type_boolean, 0 }, // framerate_use_system_time
    { _hs_type_boolean, 0 }, // framerate_stabilization
    { _hs_type_boolean, &debug_controller_latency }, // debug_controller_latency
    { _hs_type_boolean, 0 }, // debug_physical_memory
    { _hs_type_boolean, 0 }, // terminal_render
    { _hs_type_boolean, 0 }, // events_debug_spam_render
    { _hs_type_boolean, 0 }, // console_dump_to_debug_display
    { _hs_type_real, &g_camera_globals.camera_field_of_view_scale }, // camera_fov_scale
    { _hs_type_real, 0 }, // camera_yaw_scale
    { _hs_type_real, 0 }, // camera_pitch_scale
    { _hs_type_real, 0 }, // camera_forward_scale
    { _hs_type_real, 0 }, // camera_side_scale
    { _hs_type_real, 0 }, // camera_up_scale
    { _hs_type_real, 0 }, // flying_camera_maximum_boost_speed
    { _hs_type_real, 0 }, // flying_camera_movement_delay
    { _hs_type_boolean, 0 }, // flying_camera_has_collision
    { _hs_type_boolean, 0 }, // flying_camera_use_old_controls
    { _hs_type_boolean, 0 }, // editor_director_mouse_wheel_speed_enabled
    { _hs_type_boolean, 0 }, // async_display_statistics
    { _hs_type_boolean, 0 }, // async_record_statistics
    { _hs_type_boolean, 0 }, // suppress_upload_debug
    { _hs_type_boolean, 0 }, // lightmap_pointsample
    { _hs_type_boolean, 0 }, // debug_no_frustum_clip
    { _hs_type_boolean, 0 }, // debug_camera_projection
    { _hs_type_boolean, 0 }, // debug_bink
    { _hs_type_boolean, 0 }, // game_paused
    { _hs_type_real, 0 }, // game_speed
    { _hs_type_boolean, 0 }, // game_time_lock
    { _hs_type_boolean, 0 }, // game_time_statistics
    { _hs_type_boolean, 0 }, // debug_game_save
    { _hs_type_boolean, 0 }, // recover_saved_games_hack
    { _hs_type_boolean, 0 }, // game_state_verify_on_write
    { _hs_type_boolean, 0 }, // game_state_verify_on_read
    { _hs_type_boolean, 0 }, // debug_globals_empty
    { _hs_type_boolean, 0 }, // dont_load_material_effects
    { _hs_type_boolean, 0 }, // debug_structure_sampling
    { _hs_type_boolean, 0 }, // display_precache_progress
    { _hs_type_boolean, 0 }, // log_precache_progress
    { _hs_type_long_integer, 0 }, // fake_precache_percentage
    { _hs_type_boolean, 0 }, // force_aligned_utility_drive
    { _hs_type_boolean, 0 }, // debug_object_garbage_collection
    { _hs_type_boolean, 0 }, // debug_object_dump_log
    { _hs_type_boolean, 0 }, // allow_all_sounds_on_player
    { _hs_type_boolean, 0 }, // disable_player_rotation
    { _hs_type_real, 0 }, // player_rotation_scale
    { _hs_type_boolean, 0 }, // debug_player_respawn
    { _hs_type_long_integer, 0 }, // g_synchronous_client_maximum_catchup_chunk_size
    { _hs_type_real, 0 }, // g_editor_maximum_edited_object_speed
    { _hs_type_real, 0 }, // g_editor_edited_object_spring_constant
    { _hs_type_real, 0 }, // g_editor_maximum_rotation_speed
    { _hs_type_boolean, 0 }, // chud_enabled
    { _hs_type_boolean, 0 }, // chud_debug_grid
    { _hs_type_boolean, 0 }, // chud_debug_messages
    { _hs_type_boolean, 0 }, // chud_cortana_debug
    { _hs_type_boolean, 0 }, // chud_debug_crosshair
    { _hs_type_boolean, 0 }, // chud_debug_metagame
    { _hs_type_boolean, 0 }, // debug_unit_all_animations
    { _hs_type_boolean, 0 }, // debug_unit_animations
    { _hs_type_boolean, 0 }, // debug_unit_illumination
    { _hs_type_real, 0 }, // debug_unit_active_camo_frequency_modulator
    { _hs_type_real, 0 }, // debug_unit_active_camo_frequency_modulator_bias
    { _hs_type_boolean, 0 }, // debug_player_melee_attack
    { _hs_type_boolean, 0 }, // debug_boarding_force_enemy
    { _hs_type_boolean, 0 }, // enable_animation_influenced_flight
    { _hs_type_boolean, 0 }, // enable_flight_noise
    { _hs_type_boolean, 0 }, // enable_player_transitions
    { _hs_type_boolean, 0 }, // disable_node_interpolation
    { _hs_type_boolean, 0 }, // disable_analog_movement
    { _hs_type_boolean, 0 }, // disable_transition_animations
    { _hs_type_boolean, 0 }, // cheat_deathless_player
    { _hs_type_boolean, 0 }, // cheat_valhalla
    { _hs_type_boolean, 0 }, // cheat_jetpack
    { _hs_type_boolean, 0 }, // cheat_infinite_ammo
    { _hs_type_boolean, 0 }, // cheat_bottomless_clip
    { _hs_type_boolean, 0 }, // cheat_bump_possession
    { _hs_type_boolean, 0 }, // cheat_super_jump
    { _hs_type_boolean, 0 }, // cheat_reflexive_damage_effects
    { _hs_type_boolean, 0 }, // cheat_medusa
    { _hs_type_boolean, 0 }, // cheat_omnipotent
    { _hs_type_boolean, 0 }, // cheat_controller
    { _hs_type_boolean, 0 }, // cheat_chevy
    { _hs_type_boolean, &effects_corpse_nonviolent }, // effects_corpse_nonviolent
    { _hs_type_boolean, 0 }, // debug_effects_nonviolent
    { _hs_type_boolean, 0 }, // debug_effects_locations
    { _hs_type_boolean, 0 }, // effects_enable
    { _hs_type_boolean, 0 }, // debug_effects_allocation
    { _hs_type_boolean, 0 }, // debug_effects_play_distances
    { _hs_type_boolean, 0 }, // debug_effects_lightprobe_sampling
    { _hs_type_boolean, 0 }, // player_effects_enabled
    { _hs_type_real, &sound_global_room_gain[0] }, // sound_global_room_gain
    { _hs_type_real, 0 }, // sound_direct_path_gain
    { _hs_type_boolean, 0 }, // enable_pc_sound
    { _hs_type_boolean, 0 }, // debug_sound_cache
    { _hs_type_boolean, 0 }, // debug_sound_cache_status
    { _hs_type_boolean, 0 }, // debug_sound_manager_channels
    { _hs_type_boolean, 0 }, // debug_sound_manager_channels_status
    { _hs_type_boolean, 0 }, // debug_sound
    { _hs_type_boolean, 0 }, // debug_looping_sound
    { _hs_type_boolean, 0 }, // debug_sound_channels
    { _hs_type_boolean, 0 }, // debug_sound_reverb
    { _hs_type_boolean, &sound_cache_graph }, // sound_cache_graph
    { _hs_type_boolean, &debug_speaker_output_peak }, // debug_speaker_output_peak
    { _hs_type_boolean, 0 }, // debug_speaker_output_rms
    { _hs_type_boolean, 0 }, // debug_display_levels_data
    { _hs_type_boolean, 0 }, // debug_display_preformance_data
    { _hs_type_boolean, 0 }, // debug_display_sources_data_state
    { _hs_type_boolean, 0 }, // debug_display_sources_data
    { _hs_type_boolean, 0 }, // debug_display_mix_data
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_final_mix
    { _hs_type_boolean, &debug_sound_mute_effect_sub_mix }, // debug_sound_mute_effect_sub_mix
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_occlusion
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_obstruction
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_radio
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_reverb_first
    { _hs_type_boolean, 0 }, // debug_sound_mute_effect_reverb_second
    { _hs_type_boolean, 0 }, // debug_sound_mute_music
    { _hs_type_boolean, 0 }, // debug_sound_mute_dialog
    { _hs_type_boolean, 0 }, // debug_sound_mute_ambient
    { _hs_type_real, 0 }, // havok_collision_tolerance
    { _hs_type_long_integer, 0 }, // havok_debug_mode
    { _hs_type_long_integer, 0 }, // havok_thread_count
    { _hs_type_long_integer, 0 }, // havok_environment_type
    { _hs_type_real, 0 }, // havok_shape_radius
    { _hs_type_boolean, 0 }, // havok_jumping_beans
    { _hs_type_boolean, 0 }, // havok_disable_deactivation
    { _hs_type_boolean, 0 }, // havok_weld_environment
    { _hs_type_boolean, 0 }, // havok_batch_add_entities_disabled
    { _hs_type_boolean, 0 }, // havok_shape_cache
    { _hs_type_boolean, 0 }, // havok_shape_cache_debug
    { _hs_type_boolean, 0 }, // havok_enable_back_stepping
    { _hs_type_boolean, 0 }, // havok_enable_sweep_shapes
    { _hs_type_boolean, 0 }, // havok_display_stats
    { _hs_type_boolean, 0 }, // havok_initialize_profiling
    { _hs_type_boolean, 0 }, // impacts_debug
    { _hs_type_boolean, 0 }, // proxies_debug
    { _hs_type_boolean, 0 }, // collision_damage_debug
    { _hs_type_boolean, 0 }, // havok_play_impact_effects
    { _hs_type_boolean, 0 }, // havok_play_biped_impact_effects
    { _hs_type_boolean, 0 }, // physics_debug
    { _hs_type_boolean, 0 }, // havok_cleanup_inactive_agents
    { _hs_type_boolean, 0 }, // havok_memory_always_system
    { _hs_type_boolean, &disable_expensive_physics_rebuilding }, // disable_expensive_physics_rebuilding
    { _hs_type_real, &minimum_havok_object_acceleration }, // minimum_havok_object_acceleration
    { _hs_type_real, &minimum_havok_biped_object_acceleration }, // minimum_havok_biped_object_acceleration
    { _hs_type_boolean, 0 }, // debug_object_scheduler
    { _hs_type_boolean, 0 }, // render_debug_cache_state
    { _hs_type_boolean, 0 }, // render_environment
    { _hs_type_boolean, 0 }, // render_objects
    { _hs_type_boolean, 0 }, // visibility_debug_use_old_sphere_test
    { _hs_type_boolean, &render_lightmap_shadows_enabled }, // render_lightmap_shadows
    { _hs_type_boolean, 0 }, // render_lightmap_shadows_apply
    { _hs_type_boolean, 0 }, // render_lights
    { _hs_type_boolean, 0 }, // render_water_tessellated
    { _hs_type_boolean, 0 }, // render_water_wireframe
    { _hs_type_boolean, 0 }, // render_water_interaction
    { _hs_type_boolean, 0 }, // render_water
    { _hs_type_boolean, 0 }, // render_first_person
    { _hs_type_short_integer, 0 }, // render_debug_mode
    { _hs_type_boolean, 0 }, // render_debug_safe_frame_bounds
    { _hs_type_short_integer, 0 }, // render_debug_colorbars
    { _hs_type_real, 0 }, // render_debug_aspect_ratio_scale
    { _hs_type_boolean, 0 }, // render_debug_force_4x3_aspect_ratio
    { _hs_type_boolean, 0 }, // render_debug_transparents
    { _hs_type_boolean, 0 }, // render_debug_slow_transparents
    { _hs_type_boolean, 0 }, // render_transparents
    { _hs_type_boolean, 0 }, // render_debug_transparent_cull
    { _hs_type_boolean, 0 }, // render_debug_transparent_cull_flip
    { _hs_type_short_integer, 0 }, // render_debug_transparent_sort_method
    { _hs_type_boolean, 0 }, // render_debug_lens_flares
    { _hs_type_boolean, 0 }, // render_instanced_geometry
    { _hs_type_boolean, 0 }, // render_sky
    { _hs_type_boolean, 0 }, // render_lens_flares
    { _hs_type_boolean, 0 }, // render_decorators
    { _hs_type_boolean, 0 }, // light_decorators
    { _hs_type_boolean, 0 }, // render_decorator_bounds
    { _hs_type_boolean, 0 }, // render_decorator_spheres
    { _hs_type_boolean, 0 }, // render_muffins
    { _hs_type_boolean, 0 }, // render_debug_muffins
    { _hs_type_boolean, 0 }, // render_debug_force_cinematic_lights
    { _hs_type_boolean, 0 }, // render_debug_pix_events
    { _hs_type_boolean, 0 }, // render_atmosphere_cluster_blend_data
    { _hs_type_boolean, 0 }, // render_pc_specular
    { _hs_type_boolean, 0 }, // render_pc_albedo_lighting
    { _hs_type_long_integer, 0 }, // render_debug_save_surface
    { _hs_type_boolean, 0 }, // render_disable_screen_effects_not_first_person
    { _hs_type_boolean, &g_render_enable_screen_flashes }, // render_screen_flashes
    { _hs_type_real, &g_texture_camera_near_plane }, // texture_camera_near_plane
    { _hs_type_real, &g_texture_cam_exposure }, // texture_camera_exposure
    { _hs_type_real, &g_texture_cam_illum_scale }, // texture_camera_illum_scale
    { _hs_type_real, &global_z_near }, // render_near_clip_distance
    { _hs_type_real, &global_z_far }, // render_far_clip_distance
    { _hs_type_real, 0 }, // render_exposure_stops
    { _hs_type_boolean, 0 }, // display_exposure
    { _hs_type_real, &c_camera_fx_values::g_HDR_target_stops }, // render_HDR_target_stops
    { _hs_type_long_integer, &c_rasterizer::g_LDR_render_mode }, // render_surface_LDR_mode
    { _hs_type_long_integer, &c_rasterizer::g_HDR_render_mode }, // render_surface_HDR_mode
    { _hs_type_real, &c_first_person_view::m_fov_scale }, // render_first_person_fov_scale
    { _hs_type_long_integer, &c_rasterizer::g_trilinear_threshold }, // rasterizer_triliner_threshold
    { _hs_type_long_integer, &c_rasterizer::g_present_immediate_threshold }, // rasterizer_present_immediate_threshold
    { _hs_type_long_integer, &c_rasterizer::g_tiling_configuration_debug }, // tiling
    { _hs_type_long_integer, &c_rasterizer::g_screen_resolution_debug }, // render_screen_res
    { _hs_type_boolean, &c_rasterizer::g_tiling_force_tiling_debug }, // render_force_tiling
    { _hs_type_long_integer, &c_rasterizer::g_tiling_resolve_fragment_index }, // render_tiling_resolve_fragment_index
    { _hs_type_real, &c_rasterizer::g_tiling_viewport_offset.i }, // render_tiling_viewport_offset_x
    { _hs_type_real, &c_rasterizer::g_tiling_viewport_offset.j }, // render_tiling_viewport_offset_y
    { _hs_type_boolean, &g_render_true_gamma }, // render_true_gamma
    { _hs_type_boolean, 0 }, // render_shadow_bounds
    { _hs_type_boolean, 0 }, // render_shadow_bounds_solid
    { _hs_type_boolean, 0 }, // render_shadow_opaque
    { _hs_type_boolean, 0 }, // render_shadow_screenspace
    { _hs_type_boolean, 0 }, // render_shadow_histencil
    { _hs_type_boolean, 0 }, // render_shadow_hires
    { _hs_type_boolean, 0 }, // render_shadow_objectspace_stencil_clip
    { _hs_type_boolean, 0 }, // render_shadow_force_fancy
    { _hs_type_boolean, 0 }, // render_shadow_force_old
    { _hs_type_boolean, 0 }, // render_postprocess
    { _hs_type_long_integer, 0 }, // render_accum
    { _hs_type_long_integer, 0 }, // render_bloom_source
    { _hs_type_boolean, 0 }, // render_persist
    { _hs_type_long_integer, 0 }, // render_bloom
    { _hs_type_long_integer, 0 }, // render_bling
    { _hs_type_long_integer, 0 }, // render_downsample
    { _hs_type_long_integer, 0 }, // render_show_alpha
    { _hs_type_real, 0 }, // render_postprocess_exposure
    { _hs_type_long_integer, 0 }, // render_accum_filter
    { _hs_type_boolean, 0 }, // render_tone_curve
    { _hs_type_real, 0 }, // render_tone_curve_white
    { _hs_type_boolean, 0 }, // render_exposure_lock
    { _hs_type_real, &c_hue_saturation_control::x_exposed_to_hs.m_current_hue }, // render_postprocess_hue
    { _hs_type_real, &c_hue_saturation_control::x_exposed_to_hs.m_current_saturation }, // render_postprocess_saturation
    { _hs_type_real, &c_hue_saturation_control::x_exposed_to_hs.m_current_filter_red }, // render_postprocess_red_filter
    { _hs_type_real, &c_hue_saturation_control::x_exposed_to_hs.m_current_filter_green }, // render_postprocess_green_filter
    { _hs_type_real, &c_hue_saturation_control::x_exposed_to_hs.m_current_filter_blue }, // render_postprocess_blue_filter
    { _hs_type_real, 0 }, // render_screenspace_center
    { _hs_type_real, &c_geometry_sampler::g_bounce_light_scale }, // render_bounce_light_intensity
    { _hs_type_boolean, &c_geometry_sampler::g_bounce_light_only }, // render_bounce_light_only
    { _hs_type_boolean, 0 }, // render_disable_prt
    { _hs_type_long_integer, 0 }, // screenshot_anisotropic_level
    { _hs_type_real, 0 }, // screenshot_gamma
    { _hs_type_real, 0 }, // render_light_intensity
    { _hs_type_long_integer, 0 }, // render_light_clip_planes
    { _hs_type_boolean, 0 }, // render_light_opaque
    { _hs_type_boolean, 0 }, // cubemap_debug
    { _hs_type_boolean, 0 }, // render_debug_cloth
    { _hs_type_boolean, 0 }, // render_debug_antennas
    { _hs_type_boolean, 0 }, // render_debug_leaf_systems
    { _hs_type_boolean, 0 }, // render_debug_object_lighting
    { _hs_type_boolean, 0 }, // render_debug_object_lighting_refresh
    { _hs_type_boolean, 0 }, // render_debug_use_cholocate_mountain
    { _hs_type_boolean, 0 }, // render_debug_object_lighting_use_scenery_probe
    { _hs_type_boolean, 0 }, // render_debug_object_lighting_use_device_probe
    { _hs_type_boolean, 0 }, // render_debug_object_lighting_use_air_probe
    { _hs_type_boolean, 0 }, // render_debug_show_air_probes
    { _hs_type_boolean, 0 }, // render_debug_infinite_framerate
    { _hs_type_long_integer, 0 }, // render_debug_toggle_default_lightmaps_texaccum
    { _hs_type_long_integer, &render_debug_depth_render }, // render_debug_depth_render
    { _hs_type_real, &render_debug_depth_render_scale_r }, // render_debug_depth_render_scale_r
    { _hs_type_real, &render_debug_depth_render_scale_g }, // render_debug_depth_render_scale_g
    { _hs_type_real, &render_debug_depth_render_scale_b }, // render_debug_depth_render_scale_b
    { _hs_type_boolean, 0 }, // render_debug_show_4x3_bounds
    { _hs_type_boolean, 0 }, // render_weather_bounds
    { _hs_type_boolean, 0 }, // render_debug_cinematic_clip
    { _hs_type_real, 0 }, // render_buffer_gamma
    { _hs_type_real, 0 }, // render_screen_gamma
    { _hs_type_long_integer, 0 }, // render_buffer_gamma_curve
    { _hs_type_real, 0 }, // render_color_balance_red
    { _hs_type_real, 0 }, // render_color_balance_green
    { _hs_type_real, 0 }, // render_color_balance_blue
    { _hs_type_real, 0 }, // render_black_level_red
    { _hs_type_real, 0 }, // render_black_level_green
    { _hs_type_real, 0 }, // render_black_level_blue
    { _hs_type_boolean, 0 }, // debug_volume_samples
    { _hs_type_boolean, 0 }, // decal_create
    { _hs_type_boolean, 0 }, // decal_frame_advance
    { _hs_type_boolean, 0 }, // decal_render
    { _hs_type_boolean, 0 }, // decal_render_debug
    { _hs_type_boolean, 0 }, // decal_render_latest_debug
    { _hs_type_boolean, 0 }, // decal_cull
    { _hs_type_boolean, 0 }, // decal_fade
    { _hs_type_boolean, 0 }, // decal_dump
    { _hs_type_real, 0 }, // decal_z_bias
    { _hs_type_real, 0 }, // decal_slope_z_bias
    { _hs_type_boolean, 0 }, // particle_create
    { _hs_type_boolean, 0 }, // particle_frame_advance
    { _hs_type_boolean, 0 }, // particle_render
    { _hs_type_boolean, 0 }, // particle_render_debug
    { _hs_type_boolean, 0 }, // particle_render_debug_spheres
    { _hs_type_boolean, 0 }, // particle_cull
    { _hs_type_boolean, 0 }, // particle_dump
    { _hs_type_boolean, 0 }, // particle_force_cpu
    { _hs_type_boolean, 0 }, // particle_force_gpu
    { _hs_type_long_integer, 0 }, // effect_priority_cutoff
    { _hs_type_real, 0 }, // weather_occlusion_max_height
    { _hs_type_boolean, 0 }, // render_method_debug
    { _hs_type_real, 0 }, // render_debug_viewport_scale
    { _hs_type_long_integer, 0 }, // render_debug_light_probes
    { _hs_type_boolean, 0 }, // effect_property_culling
    { _hs_type_boolean, 0 }, // contrail_create
    { _hs_type_boolean, 0 }, // contrail_pulse
    { _hs_type_boolean, 0 }, // contrail_frame_advance
    { _hs_type_boolean, 0 }, // contrail_submit
    { _hs_type_boolean, 0 }, // contrail_dump
    { _hs_type_boolean, 0 }, // light_volume_create
    { _hs_type_boolean, 0 }, // light_volume_frame_advance
    { _hs_type_boolean, 0 }, // light_volume_submit
    { _hs_type_boolean, 0 }, // light_volume_dump
    { _hs_type_boolean, 0 }, // beam_create
    { _hs_type_boolean, 0 }, // beam_frame_advance
    { _hs_type_boolean, 0 }, // beam_submit
    { _hs_type_boolean, 0 }, // beam_dump
    { _hs_type_boolean, 0 }, // debug_inactive_objects
    { _hs_type_boolean, 0 }, // debug_pvs
    { _hs_type_boolean, 0 }, // debug_pvs_render_all
    { _hs_type_boolean, 0 }, // debug_pvs_activation
    { _hs_type_boolean, 0 }, // debug_pvs_editor_mode
    { _hs_type_boolean, 0 }, // render_default_lighting
    { _hs_type_boolean, 0 }, // visibility_debug_portals
    { _hs_type_boolean, 0 }, // visibility_debug_audio_clusters
    { _hs_type_boolean, 0 }, // visibility_debug_visible_clusters
    { _hs_type_long_integer, 0 }, // visibility_debug_portals_structure_bsp_index
    { _hs_type_long_integer, 0 }, // visibility_debug_portals_cluster_index
    { _hs_type_boolean, 0 }, // error_geometry_draw_names
    { _hs_type_long_integer, 0 }, // error_geometry_tangent_space
    { _hs_type_long_integer, 0 }, // error_geometry_lightmap_lights
    { _hs_type_boolean, 0 }, // debug_objects
    { _hs_type_boolean, 0 }, // debug_objects_position_velocity
    { _hs_type_boolean, 0 }, // debug_objects_origin
    { _hs_type_boolean, 0 }, // debug_objects_root_node
    { _hs_type_boolean, 0 }, // debug_objects_bounding_spheres
    { _hs_type_boolean, 0 }, // debug_objects_attached_bounding_spheres
    { _hs_type_boolean, 0 }, // debug_objects_dynamic_render_bounding_spheres
    { _hs_type_boolean, 0 }, // debug_objects_render_models
    { _hs_type_boolean, 0 }, // debug_objects_collision_models
    { _hs_type_boolean, 0 }, // debug_objects_early_movers
    { _hs_type_boolean, 0 }, // debug_objects_contact_points
    { _hs_type_boolean, 0 }, // debug_objects_constraints
    { _hs_type_boolean, 0 }, // debug_objects_vehicle_physics
    { _hs_type_boolean, 0 }, // debug_objects_mass
    { _hs_type_boolean, 0 }, // debug_objects_physics_models
    { _hs_type_boolean, 0 }, // debug_objects_expensive_physics
    { _hs_type_boolean, 0 }, // debug_objects_water_physics
    { _hs_type_real, &water_physics_velocity_minimum }, // water_physics_velocity_minimum
    { _hs_type_real, &water_physics_velocity_maximum }, // water_physics_velocity_maximum
    { _hs_type_boolean, 0 }, // debug_objects_names
    { _hs_type_boolean, 0 }, // debug_objects_names_full
    { _hs_type_boolean, 0 }, // debug_objects_indices
    { _hs_type_boolean, 0 }, // debug_objects_functions
    { _hs_type_boolean, 0 }, // debug_objects_functions_all
    { _hs_type_boolean, 0 }, // debug_objects_model_targets
    { _hs_type_boolean, 0 }, // debug_objects_pathfinding
    { _hs_type_boolean, 0 }, // debug_objects_profile_times
    { _hs_type_boolean, 0 }, // debug_objects_node_bounds
    { _hs_type_boolean, 0 }, // debug_objects_unit_vectors
    { _hs_type_boolean, 0 }, // debug_objects_unit_seats
    { _hs_type_boolean, 0 }, // debug_objects_unit_mouth_apeture
    { _hs_type_boolean, 0 }, // debug_objects_unit_firing
    { _hs_type_boolean, 0 }, // debug_objects_unit_lipsync
    { _hs_type_boolean, 0 }, // debug_objects_unit_lipsync_verbose
    { _hs_type_boolean, 0 }, // debug_objects_unit_emotion
    { _hs_type_boolean, 0 }, // debug_objects_unit_acceleration
    { _hs_type_boolean, 0 }, // debug_objects_unit_camera
    { _hs_type_boolean, 0 }, // debug_objects_biped_autoaim_pills
    { _hs_type_boolean, 0 }, // debug_objects_biped_melee_in_range
    { _hs_type_boolean, 0 }, // debug_objects_physics_control_node
    { _hs_type_boolean, 0 }, // debug_objects_ground_plane
    { _hs_type_boolean, 0 }, // debug_objects_movement_mode
    { _hs_type_boolean, 0 }, // debug_objects_unit_pathfinding_surface
    { _hs_type_boolean, 0 }, // debug_objects_devices
    { _hs_type_boolean, 0 }, // debug_objects_machines
    { _hs_type_boolean, 0 }, // debug_objects_garbage
    { _hs_type_long_integer, 0 }, // debug_objects_type_mask
    { _hs_type_boolean, 0 }, // debug_objects_sound_spheres
    { _hs_type_boolean, 0 }, // debug_objects_active_nodes
    { _hs_type_boolean, 0 }, // debug_objects_animation_times
    { _hs_type_boolean, 0 }, // debug_objects_animation
    { _hs_type_boolean, 0 }, // debug_objects_spawn_timers
    { _hs_type_boolean, 0 }, // debug_objects_freeze_ragdolls
    { _hs_type_boolean, 0 }, // debug_objects_disable_relaxation
    { _hs_type_boolean, 0 }, // debug_objects_sentinel_physics_ignore_lag
    { _hs_type_boolean, 0 }, // debug_objects_ignore_node_masks
    { _hs_type_boolean, 0 }, // debug_objects_force_awake
    { _hs_type_boolean, 0 }, // debug_objects_disable_node_animation
    { _hs_type_boolean, 0 }, // debug_objects_dump_memory_stats
    { _hs_type_object, 0 }, // debug_objects_object
    { _hs_type_long_integer, 0 }, // debug_objects_by_index
    { _hs_type_boolean, 0 }, // debug_objects_player_only
    { _hs_type_boolean, 0 }, // debug_objects_vehicle_suspension
    { _hs_type_boolean, 0 }, // debug_objects_skeletons
    { _hs_type_boolean, 0 }, // render_model_nodes
    { _hs_type_boolean, 0 }, // render_model_point_counts
    { _hs_type_boolean, 0 }, // render_model_vertex_counts
    { _hs_type_boolean, 0 }, // render_model_names
    { _hs_type_boolean, 0 }, // render_model_triangle_counts
    { _hs_type_boolean, 0 }, // render_model_collision_vertex_counts
    { _hs_type_boolean, 0 }, // render_model_collision_surface_counts
    { _hs_type_boolean, 0 }, // render_model_texture_usage
    { _hs_type_boolean, 0 }, // render_model_geometry_usage
    { _hs_type_boolean, 0 }, // render_model_cost
    { _hs_type_boolean, 0 }, // render_model_markers
    { _hs_type_boolean, 0 }, // render_model_no_geometry
    { _hs_type_boolean, 0 }, // render_model_skinning_disable
    { _hs_type_boolean, 0 }, // debug_damage
    { _hs_type_boolean, 0 }, // debug_player_damage
    { _hs_type_boolean, 0 }, // debug_damage_verbose
    { _hs_type_boolean, 0 }, // debug_damage_radius
    { _hs_type_boolean, 0 }, // hs_verbose
    { _hs_type_boolean, 0 }, // breakpoints_enabled
    { _hs_type_boolean, 0 }, // debug_trigger_volumes
    { _hs_type_boolean, 0 }, // debug_point_physics
    { _hs_type_boolean, 0 }, // water_physics_debug
    { _hs_type_boolean, 0 }, // collision_debug
    { _hs_type_boolean, 0 }, // collision_debug_water_proxy
    { _hs_type_boolean, 0 }, // collision_debug_spray
    { _hs_type_boolean, 0 }, // collision_debug_features
    { _hs_type_boolean, 0 }, // collision_debug_phantom_bsp
    { _hs_type_boolean, 0 }, // collision_debug_lightmaps
    { _hs_type_boolean, 0 }, // collision_debug_geometry_sampling
    { _hs_type_long_integer, 0 }, // collision_debug_flags
    { _hs_type_boolean, 0 }, // collision_debug_flag_structure
    { _hs_type_boolean, 0 }, // collision_debug_flag_media
    { _hs_type_boolean, 0 }, // collision_debug_flag_instanced_geometry
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_bipeds
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_giants
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_effect_scenery
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_vehicles
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_weapons
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_equipment
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_terminals
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_projectiles
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_scenery
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_machines
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_controls
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_sound_scenery
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_crates
    { _hs_type_boolean, 0 }, // collision_debug_flag_objects_creatures
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_child_objects
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_nonpathfindable_objects
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_cinematic_objects
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_dead_bipeds
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_passthrough_bipeds
    { _hs_type_boolean, 0 }, // collision_debug_flag_front_facing_surfaces
    { _hs_type_boolean, 0 }, // collision_debug_flag_back_facing_surfaces
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_two_sided_surfaces
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_invisible_surfaces
    { _hs_type_boolean, 0 }, // collision_debug_flag_ignore_breakable_surfaces
    { _hs_type_boolean, 0 }, // collision_debug_flag_allow_early_out
    { _hs_type_boolean, 0 }, // collision_debug_flag_try_to_keep_location_valid
    { _hs_type_boolean, 0 }, // collision_debug_repeat
    { _hs_type_real, 0 }, // collision_debug_point_x
    { _hs_type_real, 0 }, // collision_debug_point_y
    { _hs_type_real, 0 }, // collision_debug_point_z
    { _hs_type_real, 0 }, // collision_debug_vector_i
    { _hs_type_real, 0 }, // collision_debug_vector_j
    { _hs_type_real, 0 }, // collision_debug_vector_k
    { _hs_type_real, 0 }, // collision_debug_length
    { _hs_type_real, 0 }, // collision_debug_width
    { _hs_type_real, 0 }, // collision_debug_height
    { _hs_type_long_integer, 0 }, // collision_debug_ignore_object_index
    { _hs_type_boolean, 0 }, // debug_obstacle_path
    { _hs_type_boolean, 0 }, // debug_obstacle_path_on_failure
    { _hs_type_real, 0 }, // debug_obstacle_path_start_point_x
    { _hs_type_real, 0 }, // debug_obstacle_path_start_point_y
    { _hs_type_real, 0 }, // debug_obstacle_path_goal_point_x
    { _hs_type_real, 0 }, // debug_obstacle_path_goal_point_y
    { _hs_type_boolean, 0 }, // suppress_pathfinding_generation
    { _hs_type_boolean, 0 }, // enable_pathfinding_generation_xbox
    { _hs_type_boolean, 0 }, // ai_generate_flood_sector_wrl
    { _hs_type_boolean, 0 }, // ai_pathfinding_generate_stats
    { _hs_type_boolean, 0 }, // debug_zone_set_critical_portals
    { _hs_type_boolean, 0 }, // debug_camera
    { _hs_type_boolean, 0 }, // debug_tangent_space
    { _hs_type_boolean, 0 }, // debug_player
    { _hs_type_boolean, 0 }, // debug_player_control_autoaim_always_active
    { _hs_type_boolean, 0 }, // debug_structure
    { _hs_type_boolean, 0 }, // debug_structure_complexity
    { _hs_type_boolean, 0 }, // debug_structure_water
    { _hs_type_boolean, 0 }, // debug_structure_invisible
    { _hs_type_boolean, 0 }, // debug_structure_cluster_skies
    { _hs_type_boolean, 0 }, // debug_structure_slip_surfaces
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings_biped
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings_vehicle
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings_huge_vehicle
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings_camera
    { _hs_type_boolean, 0 }, // debug_structure_soft_ceilings_test_observer
    { _hs_type_boolean, 0 }, // soft_ceilings_disable
    { _hs_type_boolean, 0 }, // debug_structure_soft_kill
    { _hs_type_boolean, 0 }, // debug_structure_seam_edges
    { _hs_type_boolean, 0 }, // debug_structure_seams
    { _hs_type_boolean, 0 }, // debug_structure_automatic
    { _hs_type_boolean, 0 }, // debug_structure_unique_colors
    { _hs_type_boolean, 0 }, // debug_instanced_geometry
    { _hs_type_boolean, 0 }, // debug_instanced_geometry_bounding_spheres
    { _hs_type_boolean, 0 }, // debug_instanced_geometry_names
    { _hs_type_boolean, 0 }, // debug_instanced_geometry_vertex_counts
    { _hs_type_boolean, 0 }, // debug_instanced_geometry_collision_geometry
    { _hs_type_boolean, 0 }, // debug_structure_surface_references
    { _hs_type_boolean, 0 }, // debug_structure_markers
    { _hs_type_boolean, 0 }, // debug_bsp
    { _hs_type_long_integer, 0 }, // debug_plane_index
    { _hs_type_long_integer, 0 }, // debug_surface_index
    { _hs_type_boolean, 0 }, // debug_input
    { _hs_type_long_integer, 0 }, // debug_leaf0_index
    { _hs_type_long_integer, 0 }, // debug_leaf1_index
    { _hs_type_long_integer, 0 }, // debug_leaf_connection_index
    { _hs_type_long_integer, 0 }, // debug_cluster_index
    { _hs_type_boolean, 0 }, // debug_first_person_weapons
    { _hs_type_boolean, 0 }, // debug_first_person_models
    { _hs_type_boolean, &breakable_surface_effect_enabled }, // breakable_surfaces
    { _hs_type_boolean, 0 }, // debug_lights
    { _hs_type_boolean, 0 }, // debug_light_passes
    { _hs_type_boolean, 0 }, // debug_biped_landing
    { _hs_type_boolean, 0 }, // debug_biped_throttle
    { _hs_type_boolean, 0 }, // debug_collision_skip_instanced_geometry
    { _hs_type_boolean, 0 }, // debug_collision_skip_objects
    { _hs_type_boolean, 0 }, // debug_collision_skip_vectors
    { _hs_type_boolean, 0 }, // debug_collision_object_payload_collision
    { _hs_type_boolean, 0 }, // debug_material_effects
    { _hs_type_boolean, 0 }, // debug_material_default_effects
    { _hs_type_boolean, 0 }, // player_training_debug
    { _hs_type_boolean, 0 }, // player_training_disable
    { _hs_type_boolean, 0 }, // game_engine_debug_statborg
    { _hs_type_boolean, 0 }, // jaime_control_hack
    { _hs_type_boolean, 0 }, // bertone_control_hack
    { _hs_type_boolean, 0 }, // motor_system_debug
    { _hs_type_boolean, 0 }, // ai_profile_disable
    { _hs_type_boolean, 0 }, // ai_profile_random
    { _hs_type_boolean, 0 }, // ai_show
    { _hs_type_boolean, 0 }, // ai_show_stats
    { _hs_type_boolean, 0 }, // ai_show_actors
    { _hs_type_boolean, 0 }, // ai_show_swarms
    { _hs_type_boolean, 0 }, // ai_show_paths
    { _hs_type_boolean, 0 }, // ai_show_line_of_sight
    { _hs_type_boolean, 0 }, // ai_show_prop_types
    { _hs_type_boolean, 0 }, // ai_show_sound_distance
    { _hs_type_boolean, 0 }, // ai_render
    { _hs_type_boolean, 0 }, // ai_render_all_actors
    { _hs_type_boolean, 0 }, // ai_render_inactive_actors
    { _hs_type_boolean, 0 }, // ai_render_lineoffire_crouching
    { _hs_type_boolean, 0 }, // ai_render_lineoffire
    { _hs_type_boolean, 0 }, // ai_render_lineofsight
    { _hs_type_boolean, 0 }, // ai_render_ballistic_lineoffire
    { _hs_type_boolean, 0 }, // ai_render_vision_cones
    { _hs_type_boolean, 0 }, // ai_render_current_state
    { _hs_type_boolean, 0 }, // ai_render_detailed_state
    { _hs_type_boolean, 0 }, // ai_render_props
    { _hs_type_boolean, 0 }, // ai_render_props_web
    { _hs_type_boolean, 0 }, // ai_render_props_no_friends
    { _hs_type_boolean, 0 }, // ai_render_props_unreachable
    { _hs_type_boolean, 0 }, // ai_render_props_unopposable
    { _hs_type_boolean, 0 }, // ai_render_props_stimulus
    { _hs_type_boolean, 0 }, // ai_render_props_dialogue
    { _hs_type_boolean, 0 }, // ai_render_props_salience
    { _hs_type_boolean, 0 }, // ai_render_props_update
    { _hs_type_boolean, 0 }, // ai_render_idle_look
    { _hs_type_boolean, 0 }, // ai_render_support_surfaces
    { _hs_type_boolean, 0 }, // ai_render_recent_damage
    { _hs_type_boolean, 0 }, // ai_render_current_damage
    { _hs_type_boolean, 0 }, // ai_render_threats
    { _hs_type_boolean, 0 }, // ai_render_emotions
    { _hs_type_boolean, 0 }, // ai_render_audibility
    { _hs_type_boolean, 0 }, // ai_render_aiming_vectors
    { _hs_type_boolean, 0 }, // ai_render_secondary_looking
    { _hs_type_boolean, 0 }, // ai_render_targets
    { _hs_type_boolean, 0 }, // ai_render_targets_all
    { _hs_type_boolean, 0 }, // ai_render_targets_last_visible
    { _hs_type_boolean, 0 }, // ai_render_states
    { _hs_type_boolean, 0 }, // ai_render_vitality
    { _hs_type_boolean, 0 }, // ai_render_evaluations
    { _hs_type_boolean, 0 }, // ai_render_evaluations_detailed
    { _hs_type_boolean, 0 }, // ai_render_evaluations_text
    { _hs_type_short_integer, 0 }, // ai_render_evaluations_shading
    { _hs_type_short_integer, 0 }, // ai_render_evaluations_shading_type
    { _hs_type_boolean, 0 }, // ai_render_pursuit
    { _hs_type_boolean, 0 }, // ai_render_shooting
    { _hs_type_boolean, 0 }, // ai_render_trigger
    { _hs_type_boolean, 0 }, // ai_render_projectile_aiming
    { _hs_type_boolean, 0 }, // ai_render_aiming_validity
    { _hs_type_boolean, 0 }, // ai_render_speech
    { _hs_type_boolean, 0 }, // ai_render_leadership
    { _hs_type_boolean, 0 }, // ai_render_status_flags
    { _hs_type_boolean, 0 }, // ai_render_goal_state
    { _hs_type_boolean, 0 }, // ai_render_behavior_debug
    { _hs_type_boolean, 0 }, // ai_render_active_camo
    { _hs_type_boolean, 0 }, // ai_render_vehicle_attachment
    { _hs_type_boolean, 0 }, // ai_render_vehicle_reservations
    { _hs_type_boolean, 0 }, // ai_render_actor_blinddeaf
    { _hs_type_boolean, 0 }, // ai_render_morphing
    { _hs_type_boolean, 0 }, // ai_render_look_orders
    { _hs_type_boolean, 0 }, // ai_render_character_names
    { _hs_type_boolean, 0 }, // ai_render_dialogue
    { _hs_type_boolean, 0 }, // ai_render_dialogue_queue
    { _hs_type_boolean, 0 }, // ai_render_dialogue_records
    { _hs_type_boolean, 0 }, // ai_render_dialogue_player_weights
    { _hs_type_boolean, 0 }, // ai_dialogue_test_mode
    { _hs_type_boolean, 0 }, // ai_dialogue_datamine_enable
    { _hs_type_boolean, 0 }, // ai_render_teams
    { _hs_type_boolean, 0 }, // ai_render_player_ratings
    { _hs_type_boolean, 0 }, // ai_render_spatial_effects
    { _hs_type_boolean, 0 }, // ai_render_firing_positions
    { _hs_type_boolean, 0 }, // ai_render_firing_position_statistics
    { _hs_type_boolean, 0 }, // ai_render_firing_position_obstacles
    { _hs_type_boolean, 0 }, // ai_render_mission_critical
    { _hs_type_boolean, 0 }, // ai_render_gun_positions
    { _hs_type_boolean, 0 }, // ai_render_aiming_positions
    { _hs_type_boolean, 0 }, // ai_render_burst_geometry
    { _hs_type_boolean, 0 }, // ai_render_vehicle_avoidance
    { _hs_type_boolean, 0 }, // ai_render_vehicles_enterable
    { _hs_type_boolean, 0 }, // ai_render_melee_check
    { _hs_type_boolean, 0 }, // ai_render_dialogue_variants
    { _hs_type_boolean, 0 }, // ai_render_grenades
    { _hs_type_boolean, 0 }, // ai_render_danger_zones
    { _hs_type_boolean, 0 }, // ai_render_control
    { _hs_type_boolean, 0 }, // ai_render_activation
    { _hs_type_boolean, 0 }, // ai_render_paths
    { _hs_type_boolean, 0 }, // ai_render_paths_selected_only
    { _hs_type_boolean, 0 }, // ai_render_paths_destination
    { _hs_type_boolean, 0 }, // ai_render_paths_raw
    { _hs_type_boolean, 0 }, // ai_render_paths_current
    { _hs_type_boolean, 0 }, // ai_render_paths_failed
    { _hs_type_boolean, 0 }, // ai_render_paths_smoothed
    { _hs_type_boolean, 0 }, // ai_render_paths_avoided
    { _hs_type_boolean, 0 }, // ai_render_paths_error_thresholds
    { _hs_type_short_integer, 0 }, // ai_render_paths_avoidance_segment
    { _hs_type_boolean, 0 }, // ai_render_paths_avoidance_obstacles
    { _hs_type_boolean, 0 }, // ai_render_paths_avoidance_search
    { _hs_type_boolean, 0 }, // ai_render_paths_nodes
    { _hs_type_boolean, 0 }, // ai_render_paths_nodes_all
    { _hs_type_boolean, 0 }, // ai_render_paths_nodes_polygons
    { _hs_type_boolean, 0 }, // ai_render_paths_nodes_costs
    { _hs_type_boolean, 0 }, // ai_render_paths_nodes_closest
    { _hs_type_boolean, 0 }, // ai_render_paths_distance
    { _hs_type_boolean, 0 }, // ai_render_player_aiming_blocked
    { _hs_type_boolean, 0 }, // ai_render_deceleration_obstacles
    { _hs_type_boolean, 0 }, // ai_render_recent_obstacles
    { _hs_type_boolean, 0 }, // ai_render_combat_range
    { _hs_type_boolean, 0 }, // ai_render_dynamic_firing_positions
    { _hs_type_boolean, 0 }, // ai_render_clumps
    { _hs_type_boolean, 0 }, // ai_render_clump_props
    { _hs_type_boolean, 0 }, // ai_render_clump_props_all
    { _hs_type_boolean, 0 }, // ai_render_clump_dialogue
    { _hs_type_boolean, 0 }, // ai_render_sectors
    { _hs_type_boolean, 0 }, // ai_render_sector_bsps
    { _hs_type_boolean, 0 }, // ai_render_giant_sector_bsps
    { _hs_type_boolean, 0 }, // ai_render_sector_link_errors
    { _hs_type_boolean, 0 }, // ai_render_intersection_links
    { _hs_type_boolean, 0 }, // ai_render_non_walkable_sectors
    { _hs_type_boolean, 0 }, // ai_render_threshold_links
    { _hs_type_boolean, 0 }, // ai_render_sector_geometry_errors
    { _hs_type_boolean, 0 }, // ai_pathfinding_generation_verbose
    { _hs_type_long_integer, 0 }, // ai_render_sectors_range_max
    { _hs_type_long_integer, 0 }, // ai_render_sectors_range_min
    { _hs_type_long_integer, 0 }, // ai_render_link_specific
    { _hs_type_boolean, 0 }, // ai_render_links
    { _hs_type_boolean, 0 }, // ai_render_user_hints
    { _hs_type_boolean, 0 }, // ai_render_area_flight_hints
    { _hs_type_boolean, 0 }, // ai_render_hints
    { _hs_type_boolean, 0 }, // ai_render_hints_detailed
    { _hs_type_boolean, 0 }, // ai_render_object_hints
    { _hs_type_boolean, 0 }, // ai_render_object_hints_all
    { _hs_type_boolean, 0 }, // ai_render_object_properties
    { _hs_type_boolean, 0 }, // ai_render_hints_movement
    { _hs_type_boolean, 0 }, // ai_orders_print_entries
    { _hs_type_boolean, 0 }, // ai_orders_print_entries_verbose
    { _hs_type_boolean, 0 }, // ai_render_orders
    { _hs_type_boolean, 0 }, // ai_render_suppress_combat
    { _hs_type_boolean, 0 }, // ai_render_objectives
    { _hs_type_boolean, 0 }, // ai_render_strength
    { _hs_type_ai, 0 }, // ai_render_ai_iterator
    { _hs_type_boolean, 0 }, // ai_render_child_stack
    { _hs_type_boolean, 0 }, // ai_render_behavior_stack
    { _hs_type_boolean, 0 }, // ai_render_behavior_stack_all
    { _hs_type_boolean, 0 }, // ai_render_stimuli
    { _hs_type_boolean, 0 }, // ai_render_combat_status
    { _hs_type_boolean, 0 }, // ai_render_decisions
    { _hs_type_boolean, 0 }, // ai_render_decisions_all
    { _hs_type_boolean, 0 }, // ai_render_command_scripts
    { _hs_type_boolean, 0 }, // ai_hide_actor_errors
    { _hs_type_boolean, 0 }, // ai_debug_tracking_data
    { _hs_type_boolean, 0 }, // ai_debug_perception_data
    { _hs_type_boolean, 0 }, // ai_debug_combat_status
    { _hs_type_boolean, 0 }, // ai_render_tracked_props
    { _hs_type_boolean, 0 }, // ai_render_tracked_props_all
    { _hs_type_boolean, 0 }, // ai_debug_vignettes
    { _hs_type_boolean, 0 }, // ai_render_joint_behaviors
    { _hs_type_boolean, 0 }, // ai_render_swarm
    { _hs_type_boolean, 0 }, // ai_render_flocks
    { _hs_type_boolean, 0 }, // ai_render_vehicle_interest
    { _hs_type_boolean, 0 }, // ai_render_player_battle_vector
    { _hs_type_boolean, 0 }, // ai_render_player_needs_vehicle
    { _hs_type_boolean, 0 }, // ai_debug_prop_refresh
    { _hs_type_boolean, 0 }, // ai_debug_all_disposable
    { _hs_type_ai, &global_script_context.current_squad_index }, // ai_current_squad
    { _hs_type_ai, &global_script_context.current_actor_index }, // ai_current_actor
    { _hs_type_boolean, 0 }, // ai_render_vehicle_turns
    { _hs_type_boolean, 0 }, // ai_render_discarded_firing_positions
    { _hs_type_boolean, 0 }, // ai_render_firing_positions_all
    { _hs_type_boolean, 0 }, // ai_render_firing_position_info
    { _hs_type_boolean, 0 }, // ai_inspect_avoidance_failure
    { _hs_type_boolean, 0 }, // ai_render_action_selection_failure
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_combat_status_asleep
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_combat_status_idle
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_combat_status_alert
    { _hs_type_short_integer, &g_ai_number_values[3] }, // ai_combat_status_active
    { _hs_type_short_integer, &g_ai_number_values[4] }, // ai_combat_status_uninspected
    { _hs_type_short_integer, &g_ai_number_values[5] }, // ai_combat_status_definite
    { _hs_type_short_integer, &g_ai_number_values[6] }, // ai_combat_status_certain
    { _hs_type_short_integer, &g_ai_number_values[7] }, // ai_combat_status_visible
    { _hs_type_short_integer, &g_ai_number_values[8] }, // ai_combat_status_clear_los
    { _hs_type_short_integer, &g_ai_number_values[9] }, // ai_combat_status_dangerous
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_task_status_never
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_task_status_occupied
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_task_status_empty
    { _hs_type_short_integer, &g_ai_number_values[3] }, // ai_task_status_inactive
    { _hs_type_short_integer, &g_ai_number_values[4] }, // ai_task_status_exhausted
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_evaluator_preference
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_evaluator_avoidance
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_evaluator_sum
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_evaluator_pathfinding
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_evaluator_preferred_group
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_evaluator_pursuit_walkdistance
    { _hs_type_short_integer, &g_ai_number_values[3] }, // ai_evaluator_pursuit_targetdistance
    { _hs_type_short_integer, &g_ai_number_values[4] }, // ai_evaluator_pursuit_targethint
    { _hs_type_short_integer, &g_ai_number_values[5] }, // ai_evaluator_pursuit_visible
    { _hs_type_short_integer, &g_ai_number_values[6] }, // ai_evaluator_pursuit_examined_us
    { _hs_type_short_integer, &g_ai_number_values[7] }, // ai_evaluator_pursuit_examined_total
    { _hs_type_short_integer, &g_ai_number_values[8] }, // ai_evaluator_pursuit_available
    { _hs_type_short_integer, &g_ai_number_values[9] }, // ai_evaluator_panic_walkdistance
    { _hs_type_short_integer, &g_ai_number_values[10] }, // ai_evaluator_panic_targetdistance
    { _hs_type_short_integer, &g_ai_number_values[11] }, // ai_evaluator_panic_closetotarget
    { _hs_type_short_integer, &g_ai_number_values[12] }, // ai_evaluator_guard_walkdistance
    { _hs_type_short_integer, &g_ai_number_values[13] }, // ai_evaluator_attack_weaponrange
    { _hs_type_short_integer, &g_ai_number_values[14] }, // ai_evaluator_attack_idealrange
    { _hs_type_short_integer, &g_ai_number_values[15] }, // ai_evaluator_attack_visible
    { _hs_type_short_integer, &g_ai_number_values[16] }, // ai_evaluator_attack_dangerousenemy
    { _hs_type_short_integer, &g_ai_number_values[17] }, // ai_evaluator_combatmove_walkdistance
    { _hs_type_short_integer, &g_ai_number_values[18] }, // ai_evaluator_combatmove_lineoffire
    { _hs_type_short_integer, &g_ai_number_values[19] }, // ai_evaluator_hide_cover
    { _hs_type_short_integer, &g_ai_number_values[20] }, // ai_evaluator_hide_exposed
    { _hs_type_short_integer, &g_ai_number_values[21] }, // ai_evaluator_uncover_pre_evaluate
    { _hs_type_short_integer, &g_ai_number_values[22] }, // ai_evaluator_uncover_visible
    { _hs_type_short_integer, &g_ai_number_values[23] }, // ai_evaluator_uncover_blocked
    { _hs_type_short_integer, &g_ai_number_values[24] }, // ai_evaluator_previously_discarded
    { _hs_type_short_integer, &g_ai_number_values[25] }, // ai_evaluator_danger_zone
    { _hs_type_short_integer, &g_ai_number_values[26] }, // ai_evaluator_move_into_danger_zone
    { _hs_type_short_integer, &g_ai_number_values[27] }, // ai_evaluator_3d_path_available
    { _hs_type_short_integer, &g_ai_number_values[28] }, // ai_evaluator_point_avoidance
    { _hs_type_short_integer, &g_ai_number_values[30] }, // ai_evaluator_directional_driving
    { _hs_type_short_integer, &g_ai_number_values[31] }, // ai_evaluator_favor_former_firing_position
    { _hs_type_short_integer, &g_ai_number_values[32] }, // ai_evaluator_hide_pre_evaluation
    { _hs_type_short_integer, &g_ai_number_values[33] }, // ai_evaluator_pursuit
    { _hs_type_short_integer, &g_ai_number_values[34] }, // ai_evaluator_pursuit_area_discarded
    { _hs_type_short_integer, &g_ai_number_values[35] }, // ai_evaluator_flag_preferences
    { _hs_type_short_integer, &g_ai_number_values[36] }, // ai_evaluator_perch_preferences
    { _hs_type_short_integer, &g_ai_number_values[37] }, // ai_evaluator_combatmove_lineoffire_occluded
    { _hs_type_short_integer, &g_ai_number_values[38] }, // ai_evaluator_attack_same_frame_of_reference
    { _hs_type_short_integer, &g_ai_number_values[39] }, // ai_evaluator_wall_leanable
    { _hs_type_short_integer, &g_ai_number_values[40] }, // ai_evaluator_cover_near_friends
    { _hs_type_short_integer, &g_ai_number_values[41] }, // ai_evaluator_combat_move_near_follow_unit
    { _hs_type_short_integer, &g_ai_number_values[42] }, // ai_evaluator_goal_preferences
    { _hs_type_short_integer, &g_ai_number_values[43] }, // ai_evaluator_hint_plane
    { _hs_type_short_integer, &g_ai_number_values[44] }, // ai_evaluator_postsearch_prefer_original
    { _hs_type_short_integer, &g_ai_number_values[45] }, // ai_evaluator_leadership
    { _hs_type_short_integer, &g_ai_number_values[46] }, // ai_evaluator_flee_to_leader
    { _hs_type_short_integer, &g_ai_number_values[47] }, // ai_evaluator_goal_points_only
    { _hs_type_short_integer, &g_ai_number_values[48] }, // ai_evaluator_attack_leader_distance
    { _hs_type_short_integer, &g_ai_number_values[49] }, // ai_evaluator_too_far_from_leader
    { _hs_type_short_integer, &g_ai_number_values[50] }, // ai_evaluator_guard_preference
    { _hs_type_short_integer, &g_ai_number_values[51] }, // ai_evaluator_guard_wall_preference
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_action_berserk
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_action_surprise_front
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_action_surprise_back
    { _hs_type_short_integer, &g_ai_number_values[3] }, // ai_action_evade_left
    { _hs_type_short_integer, &g_ai_number_values[4] }, // ai_action_evade_right
    { _hs_type_short_integer, &g_ai_number_values[5] }, // ai_action_dive_forward
    { _hs_type_short_integer, &g_ai_number_values[6] }, // ai_action_dive_back
    { _hs_type_short_integer, &g_ai_number_values[7] }, // ai_action_dive_left
    { _hs_type_short_integer, &g_ai_number_values[8] }, // ai_action_dive_right
    { _hs_type_short_integer, &g_ai_number_values[9] }, // ai_action_advance
    { _hs_type_short_integer, &g_ai_number_values[10] }, // ai_action_cheer
    { _hs_type_short_integer, &g_ai_number_values[11] }, // ai_action_fallback
    { _hs_type_short_integer, &g_ai_number_values[12] }, // ai_action_hold
    { _hs_type_short_integer, &g_ai_number_values[13] }, // ai_action_point
    { _hs_type_short_integer, &g_ai_number_values[14] }, // ai_action_posing
    { _hs_type_short_integer, &g_ai_number_values[15] }, // ai_action_shakefist
    { _hs_type_short_integer, &g_ai_number_values[16] }, // ai_action_signal_attack
    { _hs_type_short_integer, &g_ai_number_values[17] }, // ai_action_signal_move
    { _hs_type_short_integer, &g_ai_number_values[18] }, // ai_action_taunt
    { _hs_type_short_integer, &g_ai_number_values[19] }, // ai_action_warn
    { _hs_type_short_integer, &g_ai_number_values[20] }, // ai_action_wave
    { _hs_type_short_integer, &g_ai_number_values[0] }, // ai_activity_none
    { _hs_type_short_integer, &g_ai_number_values[1] }, // ai_activity_patrol
    { _hs_type_short_integer, &g_ai_number_values[2] }, // ai_activity_stand
    { _hs_type_short_integer, &g_ai_number_values[3] }, // ai_activity_crouch
    { _hs_type_short_integer, &g_ai_number_values[4] }, // ai_activity_stand_drawn
    { _hs_type_short_integer, &g_ai_number_values[5] }, // ai_activity_crouch_drawn
    { _hs_type_short_integer, &g_ai_number_values[6] }, // ai_activity_corner
    { _hs_type_short_integer, &g_ai_number_values[7] }, // ai_activity_corner_open
    { _hs_type_short_integer, &g_ai_number_values[8] }, // ai_activity_bunker
    { _hs_type_short_integer, &g_ai_number_values[9] }, // ai_activity_bunker_open
    { _hs_type_short_integer, &g_ai_number_values[10] }, // ai_activity_combat
    { _hs_type_short_integer, &g_ai_number_values[11] }, // ai_activity_backup
    { _hs_type_short_integer, &g_ai_number_values[12] }, // ai_activity_guard
    { _hs_type_short_integer, &g_ai_number_values[13] }, // ai_activity_guard_crouch
    { _hs_type_short_integer, &g_ai_number_values[14] }, // ai_activity_guard_wall
    { _hs_type_short_integer, &g_ai_number_values[15] }, // ai_activity_typing
    { _hs_type_short_integer, &g_ai_number_values[16] }, // ai_activity_kneel
    { _hs_type_short_integer, &g_ai_number_values[17] }, // ai_activity_gaze
    { _hs_type_short_integer, &g_ai_number_values[18] }, // ai_activity_poke
    { _hs_type_short_integer, &g_ai_number_values[19] }, // ai_activity_sniff
    { _hs_type_short_integer, &g_ai_number_values[20] }, // ai_activity_track
    { _hs_type_short_integer, &g_ai_number_values[21] }, // ai_activity_watch
    { _hs_type_short_integer, &g_ai_number_values[22] }, // ai_activity_examine
    { _hs_type_short_integer, &g_ai_number_values[23] }, // ai_activity_sleep
    { _hs_type_short_integer, &g_ai_number_values[24] }, // ai_activity_at_ease
    { _hs_type_short_integer, &g_ai_number_values[25] }, // ai_activity_cower
    { _hs_type_short_integer, &g_ai_number_values[26] }, // ai_activity_tai_chi
    { _hs_type_short_integer, &g_ai_number_values[27] }, // ai_activity_pee
    { _hs_type_short_integer, &g_ai_number_values[28] }, // ai_activity_doze
    { _hs_type_short_integer, &g_ai_number_values[29] }, // ai_activity_eat
    { _hs_type_short_integer, &g_ai_number_values[30] }, // ai_activity_medic
    { _hs_type_short_integer, &g_ai_number_values[31] }, // ai_activity_work
    { _hs_type_short_integer, &g_ai_number_values[32] }, // ai_activity_cheering
    { _hs_type_short_integer, &g_ai_number_values[33] }, // ai_activity_injured
    { _hs_type_short_integer, &g_ai_number_values[34] }, // ai_activity_captured
    { _hs_type_boolean, &g_morph_disallowed }, // morph_disallowed
    { _hs_type_real, &morph_time_ranged_tank }, // morph_time_ranged_tank
    { _hs_type_real, &morph_time_ranged_stealth }, // morph_time_ranged_stealth
    { _hs_type_real, &morph_time_tank_ranged }, // morph_time_tank_ranged
    { _hs_type_real, &morph_time_tank_stealth }, // morph_time_tank_stealth
    { _hs_type_real, &morph_time_stealth_ranged }, // morph_time_stealth_ranged
    { _hs_type_real, &morph_time_stealth_tank }, // morph_time_stealth_tank
    { _hs_type_short_integer, &g_morph_form_values[0] }, // morph_form_ranged
    { _hs_type_short_integer, &g_morph_form_values[1] }, // morph_form_tank
    { _hs_type_short_integer, &g_morph_form_values[2] }, // morph_form_stealth
    { _hs_type_short_integer, &g_movement_mode_numbers[0] }, // ai_movement_patrol
    { _hs_type_short_integer, &g_movement_mode_numbers[1] }, // ai_movement_asleep
    { _hs_type_short_integer, &g_movement_mode_numbers[2] }, // ai_movement_combat
    { _hs_type_short_integer, &g_movement_mode_numbers[3] }, // ai_movement_flee
    { _hs_type_short_integer, &g_movement_mode_numbers[4] }, // ai_movement_flaming
    { _hs_type_short_integer, &g_movement_mode_numbers[5] }, // ai_movement_stunned
    { _hs_type_short_integer, &g_movement_mode_numbers[6] }, // ai_movement_berserk
    { _hs_type_boolean, 0 }, // ai_print_major_upgrade
    { _hs_type_boolean, 0 }, // ai_print_evaluation_statistics
    { _hs_type_boolean, 0 }, // ai_print_communication
    { _hs_type_boolean, 0 }, // ai_print_communication_player
    { _hs_type_boolean, 0 }, // ai_print_vocalizations
    { _hs_type_boolean, 0 }, // ai_print_placement
    { _hs_type_boolean, 0 }, // ai_print_speech
    { _hs_type_boolean, 0 }, // ai_print_allegiance
    { _hs_type_boolean, 0 }, // ai_print_lost_speech
    { _hs_type_boolean, 0 }, // ai_print_migration
    { _hs_type_boolean, 0 }, // ai_print_scripting
    { _hs_type_boolean, 0 }, // ai_print_disposal
    { _hs_type_boolean, 0 }, // ai_print_killing_sprees
    { _hs_type_boolean, 0 }, // ai_naimad_spew
    { _hs_type_boolean, 0 }, // ai_maxd_spew
    { _hs_type_boolean, 0 }, // ai_debug_fast_los
    { _hs_type_boolean, 0 }, // ai_debug_evaluate_all_positions
    { _hs_type_boolean, 0 }, // ai_debug_path
    { _hs_type_boolean, 0 }, // ai_debug_path_start_freeze
    { _hs_type_boolean, 0 }, // ai_debug_path_end_freeze
    { _hs_type_boolean, 0 }, // ai_debug_path_flood
    { _hs_type_real, 0 }, // ai_debug_path_maximum_radius
    { _hs_type_boolean, 0 }, // ai_debug_path_attractor
    { _hs_type_real, 0 }, // ai_debug_path_attractor_radius
    { _hs_type_real, 0 }, // ai_debug_path_attractor_weight
    { _hs_type_real, 0 }, // ai_debug_path_accept_radius
    { _hs_type_real, 0 }, // ai_debug_path_radius
    { _hs_type_boolean, 0 }, // ai_debug_path_destructible
    { _hs_type_boolean, 0 }, // ai_debug_path_giant
    { _hs_type_boolean, 0 }, // ai_debug_ballistic_lineoffire_freeze
    { _hs_type_boolean, 0 }, // ai_debug_path_naive_estimate
    { _hs_type_boolean, 0 }, // ai_debug_blind
    { _hs_type_boolean, 0 }, // ai_debug_deaf
    { _hs_type_boolean, 0 }, // ai_debug_invisible_player
    { _hs_type_boolean, 0 }, // ai_debug_ignore_player
    { _hs_type_boolean, 0 }, // ai_debug_force_all_active
    { _hs_type_boolean, 0 }, // ai_debug_path_disable_smoothing
    { _hs_type_boolean, 0 }, // ai_debug_path_disable_obstacle_avoidance
    { _hs_type_long_integer, 0 }, // net_bitstream_debug
    { _hs_type_boolean, 0 }, // net_bitstream_display_errors
    { _hs_type_boolean, 0 }, // net_bitstream_capture_structure
    { _hs_type_boolean, 0 }, // net_never_timeout
    { _hs_type_boolean, 0 }, // net_use_local_time
    { _hs_type_boolean, 0 }, // net_traffic_warnings
    { _hs_type_boolean, 0 }, // net_traffic_print
    { _hs_type_boolean, 0 }, // net_messages_print
    { _hs_type_boolean, 0 }, // net_replication_requests_print
    { _hs_type_boolean, 0 }, // net_packet_print_mask
    { _hs_type_boolean, 0 }, // net_experimental
    { _hs_type_boolean, 0 }, // net_rate_unlimited
    { _hs_type_long_integer, 0 }, // net_rate_server
    { _hs_type_long_integer, 0 }, // net_rate_client
    { _hs_type_boolean, 0 }, // net_window_unlimited
    { _hs_type_long_integer, 0 }, // net_window_size
    { _hs_type_boolean, 0 }, // net_bandwidth_unlimited
    { _hs_type_long_integer, 0 }, // net_bandwidth_per_channel
    { _hs_type_boolean, 0 }, // net_skip_countdown
    { _hs_type_boolean, 0 }, // net_host_delegation_disable
    { _hs_type_boolean, 0 }, // net_speculative_host_migration_disable
    { _hs_type_boolean, 0 }, // net_streams_disable
    { _hs_type_boolean, 0 }, // net_disable_flooding
    { _hs_type_boolean, 0 }, // net_ignore_version
    { _hs_type_boolean, 0 }, // net_ignore_join_checking
    { _hs_type_boolean, 0 }, // net_ignore_migration_checking
    { _hs_type_long_integer, 0 }, // net_maximum_machine_count
    { _hs_type_long_integer, 0 }, // net_maximum_player_count
    { _hs_type_boolean, 0 }, // net_debug_random_seeds
    { _hs_type_boolean, 0 }, // net_allow_out_of_sync
    { _hs_type_boolean, 0 }, // net_distributed_always
    { _hs_type_boolean, 0 }, // net_distributed_never
    { _hs_type_boolean, 0 }, // net_matchmaking_force_gather
    { _hs_type_boolean, 0 }, // net_matchmaking_force_search
    { _hs_type_boolean, 0 }, // net_matchmaking_fail_arbitration
    { _hs_type_boolean, 0 }, // net_connectivity_model_enabled
    { _hs_type_long_integer, 0 }, // net_nat_override
    { _hs_type_boolean, 0 }, // net_matchmaking_nat_check_enabled
    { _hs_type_long_integer, 0 }, // net_matchmaking_hopper_id_adjustment
    { _hs_type_boolean, 0 }, // net_matchmaking_use_last_map_and_game
    { _hs_type_boolean, 0 }, // net_matchmaking_allow_early_start
    { _hs_type_boolean, 0 }, // net_matchmaking_skip_host_migration
    { _hs_type_boolean, 0 }, // net_matchmaking_force_disband
    { _hs_type_long_integer, 0 }, // net_enable_host_migration_loop
    { _hs_type_long_integer, 0 }, // net_matchmaking_fake_progress
    { _hs_type_boolean, 0 }, // net_matchmaking_force_no_joining
    { _hs_type_boolean, 0 }, // net_matchmaking_allow_idle_controllers
    { _hs_type_long_integer, 0 }, // net_simulation_set_stream_bandwidth
    { _hs_type_long_integer, 0 }, // net_set_channel_disconnect_interval
    { _hs_type_long_integer, 0 }, // net_enable_block_detection
    { _hs_type_long_integer, 0 }, // net_override_base_xp
    { _hs_type_long_integer, 0 }, // net_override_ranked_games_played
    { _hs_type_long_integer, 0 }, // net_matchmaking_mask_maps
    { _hs_type_boolean, 0 }, // net_disable_detatched_controller_check
    { _hs_type_boolean, 0 }, // net_status_memory
    { _hs_type_boolean, 0 }, // net_status_link
    { _hs_type_boolean, 0 }, // net_status_sim
    { _hs_type_boolean, 0 }, // net_status_channels
    { _hs_type_boolean, 0 }, // net_status_connections
    { _hs_type_boolean, 0 }, // net_status_message_queues
    { _hs_type_boolean, 0 }, // net_status_observer
    { _hs_type_boolean, 0 }, // net_status_sessions
    { _hs_type_boolean, 0 }, // net_status_leaderboard
    { _hs_type_long_integer, 0 }, // net_status_leaderboard_mask
    { _hs_type_boolean, 0 }, // net_sim
    { _hs_type_long_integer, 0 }, // net_sim_latency
    { _hs_type_long_integer, 0 }, // net_sim_latency_wander
    { _hs_type_long_integer, 0 }, // net_sim_latency_period
    { _hs_type_long_integer, 0 }, // net_sim_latency_random
    { _hs_type_long_integer, 0 }, // net_sim_spike_chance
    { _hs_type_long_integer, 0 }, // net_sim_spike_amount
    { _hs_type_long_integer, 0 }, // net_sim_spike_duration
    { _hs_type_long_integer, 0 }, // net_sim_drop
    { _hs_type_long_integer, 0 }, // net_sim_dropspike_chance
    { _hs_type_long_integer, 0 }, // net_sim_dropspike_amount
    { _hs_type_long_integer, 0 }, // net_sim_dropspike_duration
    { _hs_type_long_integer, 0 }, // net_sim_bandwidth_down_rate
    { _hs_type_long_integer, 0 }, // net_sim_bandwidth_up_rate
    { _hs_type_long_integer, 0 }, // net_sim_bandwidth_down_buffer
    { _hs_type_long_integer, 0 }, // net_sim_bandwidth_up_buffer
    { _hs_type_boolean, 0 }, // net_test
    { _hs_type_long_integer, 0 }, // net_test_rate
    { _hs_type_boolean, 0 }, // net_test_update_server
    { _hs_type_boolean, 0 }, // net_test_update_client
    { _hs_type_boolean, 0 }, // net_test_replication_scheduler
    { _hs_type_boolean, 0 }, // net_test_debug_spheres
    { _hs_type_long_integer, 0 }, // net_test_matchmaking_playlist_index
    { _hs_type_boolean, 0 }, // net_voice_diagnostics
    { _hs_type_real, 0 }, // net_http_failure_ratio
    { _hs_type_boolean, 0 }, // net_show_network_quality
    { _hs_type_boolean, 0 }, // net_fake_network_quality
    { _hs_type_boolean, 0 }, // sim_status_world
    { _hs_type_boolean, 0 }, // sim_status_views
    { _hs_type_boolean, 0 }, // sim_entity_validate
    { _hs_type_boolean, 0 }, // sim_disable_aim_assist
    { _hs_type_long_integer, 0 }, // sim_bandwidth_eater
    { _hs_type_boolean, 0 }, // debug_player_teleport
    { _hs_type_boolean, 0 }, // debug_players
    { _hs_type_boolean, 0 }, // debug_player_input
    { _hs_type_boolean, 0 }, // display_rumble_status_lines
    { _hs_type_boolean, 0 }, // enable_pc_joystick
    { _hs_type_boolean, 0 }, // texture_cache_show_mipmap_bias
    { _hs_type_boolean, 0 }, // texture_cache_graph
    { _hs_type_boolean, 0 }, // texture_cache_list
    { _hs_type_boolean, 0 }, // texture_cache_force_low_detail
    { _hs_type_boolean, 0 }, // texture_cache_force_medium_detail
    { _hs_type_boolean, 0 }, // texture_cache_force_high_detail
    { _hs_type_boolean, 0 }, // texture_cache_status
    { _hs_type_boolean, 0 }, // texture_cache_usage
    { _hs_type_boolean, 0 }, // texture_cache_block_warning
    { _hs_type_boolean, 0 }, // texture_cache_lod_bias
    { _hs_type_boolean, 0 }, // texture_cache_dynamic_low_detail_texture
    { _hs_type_boolean, 0 }, // render_debug_low_res_textures
    { _hs_type_boolean, 0 }, // geometry_cache_graph
    { _hs_type_boolean, 0 }, // geometry_cache_list
    { _hs_type_boolean, 0 }, // geometry_cache_status
    { _hs_type_boolean, 0 }, // geometry_cache_block_warning
    { _hs_type_boolean, 0 }, // geometry_cache_never_block
    { _hs_type_boolean, 0 }, // geometry_cache_debug_display
    { _hs_type_boolean, 0 }, // director_camera_switch_fast
    { _hs_type_boolean, 0 }, // director_camera_switch_disable
    { _hs_type_real, 0 }, // director_camera_speed_scale
    { _hs_type_boolean, 0 }, // director_disable_first_person
    { _hs_type_boolean, 0 }, // director_use_dt
    { _hs_type_boolean, 0 }, // observer_collision_enabled
    { _hs_type_boolean, 0 }, // observer_collision_anticipation_enabled
    { _hs_type_long_integer, 0 }, // observer_collision_water_flags
    { _hs_type_real, 0 }, // g_observer_wave_height
    { _hs_type_boolean, 0 }, // debug_recording
    { _hs_type_short_integer, 0 }, // debug_recording_newlines
    { _hs_type_long_integer, 0 }, // cinematic_letterbox_style
    { _hs_type_boolean, 0 }, // run_game_scripts
    { _hs_type_boolean, 0 }, // vehicle_status_display
    { _hs_type_boolean, 0 }, // vehicle_disable_suspension_animations
    { _hs_type_boolean, 0 }, // vehicle_disable_acceleration_screens
    { _hs_type_boolean, 0 }, // biped_meter_display
    { _hs_type_boolean, 0 }, // display_verbose_disk_usage
    { _hs_type_boolean, 0 }, // display_disk_usage
    { _hs_type_long_integer, 0 }, // default_scenario_ai_type
    { _hs_type_boolean, 0 }, // debug_menu_enabled
    { _hs_type_boolean, 0 }, // catch_exceptions
    { _hs_type_boolean, 0 }, // debug_first_person_hide_base
    { _hs_type_boolean, 0 }, // debug_first_person_hide_movement
    { _hs_type_boolean, 0 }, // debug_first_person_hide_jitter
    { _hs_type_boolean, 0 }, // debug_first_person_hide_overlay
    { _hs_type_boolean, 0 }, // debug_first_person_hide_pitch_turn
    { _hs_type_boolean, 0 }, // debug_first_person_hide_ammo
    { _hs_type_boolean, 0 }, // debug_first_person_hide_ik
    { _hs_type_boolean, 0 }, // global_playtest_mode
    { _hs_type_boolean, 0 }, // g_override_logon_task
    { _hs_type_long_integer, 0 }, // g_logon_task_override_result_code
    { _hs_type_real, 0 }, // ui_time_scale
    { _hs_type_boolean, 0 }, // ui_display_memory
    { _hs_type_boolean, 0 }, // ui_memory_verify
    { _hs_type_boolean, 0 }, // xov_display_memory
    { _hs_type_boolean, 0 }, // gui_debug_text_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_bitmap_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_model_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_list_item_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_list_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_group_bounds_global
    { _hs_type_boolean, 0 }, // gui_debug_screen_bounds_global
    { _hs_type_boolean, 0 }, // render_comment_flags
    { _hs_type_boolean, 0 }, // render_comment_flags_text
    { _hs_type_boolean, 0 }, // render_comment_flags_look_at
    { _hs_type_boolean, 0 }, // enable_controller_flag_drop
    { _hs_type_boolean, 0 }, // sapien_keyboard_toggle_for_camera_movement
    { _hs_type_long_integer, 0 }, // override_player_character_type
    { _hs_type_boolean, &e3 }, // e3
    { _hs_type_boolean, 0 }, // debug_tag_dependencies
    { _hs_type_boolean, 0 }, // disable_network_hopper_download
    { _hs_type_boolean, 0 }, // disable_network_configuration_download
    { _hs_type_boolean, 0 }, // check_system_heap
    { _hs_type_boolean, 0 }, // editor_strip_dialogue_sounds
    { _hs_type_long_integer, 0 }, // data_mine_player_update_interval
    { _hs_type_long_integer, 0 }, // data_mine_mp_player_update_interval
    { _hs_type_long_integer, 0 }, // data_mine_debug_menu_interval
    { _hs_type_long_integer, 0 }, // data_mine_spam_enabled
    { _hs_type_long_integer, 0 }, // webstats_file_zip_writes_per_frame
    { _hs_type_boolean, 0 }, // debug_projectiles
    { _hs_type_boolean, 0 }, // debug_damage_effects
    { _hs_type_boolean, 0 }, // debug_damage_effect_obstacles
    { _hs_type_boolean, 0 }, // force_player_walking
    { _hs_type_boolean, 0 }, // unit_animation_report_missing_animations
    { _hs_type_boolean, 0 }, // font_cache_status
    { _hs_type_boolean, 0 }, // font_cache_debug_texture
    { _hs_type_boolean, 0 }, // font_cache_debug_graph
    { _hs_type_boolean, 0 }, // font_cache_debug_list
    { _hs_type_boolean, &lruv_lirp_enabled }, // lruv_lirp_enabled
    { _hs_type_boolean, 0 }, // allow_sound_cache_file_editing
    { _hs_type_boolean, 0 }, // halt_on_stack_overflow
    { _hs_type_boolean, 0 }, // disable_progress_screen
    { _hs_type_boolean, 0 }, // render_thread_enable
    { _hs_type_enum_character_physics_override, 0 }, // character_force_physics
    { _hs_type_boolean, 0 }, // enable_new_ik_method
    { _hs_type_real, 0 }, // animation_throttle_dampening_scale
    { _hs_type_real, 0 }, // animation_blend_change_scale
    { _hs_type_boolean, 0 }, // biped_fitting_enable
    { _hs_type_boolean, 0 }, // biped_fitting_root_offset_enable
    { _hs_type_boolean, 0 }, // biped_pivot_enable
    { _hs_type_boolean, 0 }, // biped_pivot_allow_player
    { _hs_type_long_integer, 0 }, // giant_hunt_player
    { _hs_type_real, 0 }, // giant_hunting_min_radius
    { _hs_type_real, 0 }, // giant_hunting_max_radius
    { _hs_type_real, 0 }, // giant_hunting_throttle_scale
    { _hs_type_long_integer, 0 }, // giant_weapon_wait_time
    { _hs_type_long_integer, 0 }, // giant_weapon_trigger_time
    { _hs_type_boolean, 0 }, // giant_ik
    { _hs_type_boolean, 0 }, // giant_foot_ik
    { _hs_type_boolean, 0 }, // giant_ankle_ik
    { _hs_type_boolean, 0 }, // giant_elevation_control
    { _hs_type_boolean, 0 }, // giant_force_buckle
    { _hs_type_boolean, 0 }, // giant_force_crouch
    { _hs_type_boolean, 0 }, // giant_force_death
    { _hs_type_boolean, 0 }, // giant_buckle_rotation
    { _hs_type_boolean, 0 }, // debug_objects_giant_feet
    { _hs_type_boolean, 0 }, // debug_objects_giant_buckle
    { _hs_type_boolean, 0 }, // enable_xsync_timings
    { _hs_type_boolean, 0 }, // allow_restricted_tag_groups_to_load
    { _hs_type_boolean, 0 }, // xsync_restricted_tag_groups
    { _hs_type_boolean, 0 }, // enable_cache_build_resources
    { _hs_type_long_integer, 0 }, // xma_compression_level_default
    { _hs_type_boolean, 0 }, // enable_console_window
    { _hs_type_boolean, 0 }, // display_colors_in_banded_gamma
    { _hs_type_boolean, 0 }, // use_tool_command_legacy
    { _hs_type_long_integer, 0 }, // maximum_tool_command_history
    { _hs_type_boolean, 0 }, // disable_unit_aim_screens
    { _hs_type_boolean, 0 }, // disable_unit_look_screens
    { _hs_type_boolean, 0 }, // disable_unit_eye_tracking
    { _hs_type_boolean, 0 }, // enable_tag_resource_xsync
    { _hs_type_boolean, 0 }, // dont_recompile_shaders
    { _hs_type_boolean, &g_use_temporary_directory }, // use_temp_directory_for_files
    { _hs_type_boolean, 0 }, // scenario_load_all_tags
    { _hs_type_boolean, 0 }, // scenario_load_fast
    { _hs_type_boolean, 0 }, // scenario_load_fast_and_playable
    { _hs_type_boolean, 0 }, // synchronization_debug
    { _hs_type_boolean, 0 }, // profiler_pulse_rates
    { _hs_type_long_integer, 0 }, // profiler_collection_interval
    { _hs_type_boolean, 0 }, // debug_objects_scenery
    { _hs_type_boolean, 0 }, // disable_switch_zone_sets
    { _hs_type_boolean, 0 }, // facial_animation_testing_enabled
    { _hs_type_boolean, 0 }, // profiler_datamine_uploads_enabled
    { _hs_type_boolean, 0 }, // dont_load_lightmaps
    { _hs_type_boolean, 0 }, // debug_object_recycling
    { _hs_type_boolean, 0 }, // enable_sound_over_network
    { _hs_type_boolean, 0 }, // lsp_allow_lsp_connections
    { _hs_type_boolean, 0 }, // lsp_allow_raw_connections
    { _hs_type_long_integer, 0 }, // lsp_service_id_override
    { _hs_type_boolean, 0 }, // shared_files_enable
    { _hs_type_boolean, 0 }, // sound_manager_debug_suppression
    { _hs_type_boolean, 0 }, // serialize_update_and_render
    { _hs_type_boolean, 0 }, // minidump_use_retail_provider
    { _hs_type_boolean, 0 }, // scenario_use_non_bsp_zones
    { _hs_type_boolean, 0 }, // allow_restricted_active_zone_reloads
    { _hs_type_boolean, 0 }, // debug_cinematic_controls_enable
    { _hs_type_boolean, 0 }, // debug_campaign_metagame
    { _hs_type_boolean, 0 }, // campaign_metagame_datamine
    { _hs_type_real, 0 }, // aiming_interpolation_stop_delta
    { _hs_type_real, 0 }, // aiming_interpolation_start_delta
    { _hs_type_real, 0 }, // aiming_interpolation_rate
    { _hs_type_boolean, 0 }, // airborne_arc_enabled
    { _hs_type_real, 0 }, // airborne_descent_test_duration
    { _hs_type_long_integer, 0 }, // airborne_descent_test_count
    { _hs_type_boolean, &enable_tag_resource_prediction }, // enable_tag_resource_prediction
    { _hs_type_boolean, &enable_entire_pvs_prediction }, // enable_entire_pvs_prediction
    { _hs_type_boolean, &enable_cluster_objects_prediction }, // enable_cluster_objects_prediction
    { _hs_type_boolean, 0 }, // disable_main_loop_throttle
    { _hs_type_boolean, 0 }, // force_unit_walking
    { _hs_type_boolean, 0 }, // leap_force_start_rotation
    { _hs_type_boolean, 0 }, // leap_force_end_rotation
    { _hs_type_boolean, 0 }, // leap_force_flight_start_rotation
    { _hs_type_boolean, 0 }, // leap_force_flight_end_rotation
    { _hs_type_real, 0 }, // leap_flight_path_scale
    { _hs_type_real, 0 }, // leap_departure_power
    { _hs_type_real, 0 }, // leap_departure_scale
    { _hs_type_real, 0 }, // leap_arrival_power
    { _hs_type_real, 0 }, // leap_arrival_scale
    { _hs_type_real, 0 }, // leap_twist_power
    { _hs_type_real, 0 }, // leap_cannonball_power
    { _hs_type_real, 0 }, // leap_cannonball_scale
    { _hs_type_real, 0 }, // leap_idle_power
    { _hs_type_real, 0 }, // leap_idle_scale
    { _hs_type_real, 0 }, // leap_overlay_power
    { _hs_type_real, 0 }, // leap_overlay_scale
    { _hs_type_real, 0 }, // leap_interpolation_limit
    { _hs_type_boolean, 0 }, // biped_fake_soft_landing
    { _hs_type_boolean, 0 }, // biped_fake_hard_landing
    { _hs_type_real, 0 }, // biped_soft_landing_recovery_scale
    { _hs_type_real, 0 }, // biped_hard_landing_recovery_scale
    { _hs_type_real, 0 }, // biped_landing_absorbtion
    { _hs_type_boolean, 0 }, // debug_player_network_aiming
    { _hs_type_boolean, 0 }, // aim_assist_disable_target_lead_vector
    { _hs_type_boolean, 0 }, // enable_tag_edit_sync
    { _hs_type_boolean, 0 }, // cache_file_builder_allow_sharing
    { _hs_type_long_integer, &instance_default_fade_start_pixels }, // instance_default_fade_start_pixels
    { _hs_type_long_integer, &instance_default_fade_end_pixels }, // instance_default_fade_end_pixels
    { _hs_type_boolean, 0 }, // render_debug_dont_flash_low_res_textures
    { _hs_type_boolean, 0 }, // debug_objects_pendulum
    { _hs_type_boolean, 0 }, // ui_alpha
    { _hs_type_long_integer, 0 }, // ui_alpha_lockdown
    { _hs_type_boolean, 0 }, // ui_alpha_eula_accepted
    { _hs_type_long_integer, 0 }, // ui_alpha_custom_games_enabled
    { _hs_type_long_integer, 0 }, // net_config_client_badness_rating_threshold_override
    { _hs_type_long_integer, 0 }, // net_config_disable_bad_client_anticheating_override
    { _hs_type_long_integer, 0 }, // net_config_disable_bad_connectivity_anticheating_override
    { _hs_type_long_integer, 0 }, // net_config_disable_bad_bandwidth_anticheating_override
    { _hs_type_long_integer, 0 }, // net_config_maximum_multiplayer_split_screen_override
    { _hs_type_long_integer, 0 }, // net_config_crash_handling_minidump_type_override
    { _hs_type_long_integer, 0 }, // net_config_crash_handling_ui_display_override
    { _hs_type_long_integer, 0 }, // online_files_slowdown
    { _hs_type_boolean, 0 }, // debug_trace_main_events
    { _hs_type_boolean, 0 }, // force_xsync_memory_buyback
    { _hs_type_boolean, 0 }, // bitmaps_trim_unused_pixels
    { _hs_type_boolean, 0 }, // bitmaps_interleave_compressed_bitmaps
    { _hs_type_boolean, &c_performance_throttles::m_ignore_predefined_performance_throttles }, // ignore_predefined_performance_throttles
    { _hs_type_boolean, &enable_first_person_prediction }, // enable_first_person_prediction
    { _hs_type_boolean, &enable_structure_prediction }, // enable_structure_prediction
    { _hs_type_boolean, 0 }, // enable_structure_audibility
    { _hs_type_boolean, 0 }, // debug_sound_transmission
    { _hs_type_boolean, 0 }, // cache_file_builder_dump_tag_sections
    { _hs_type_boolean, &g_minidump_always_force_regular_minidumps_with_ui }, // minidump_force_regular_minidump_with_ui
    { _hs_type_real, 0 }, // giant_custom_anim_recovery_time
    { _hs_type_boolean, 0 }, // facial_animation_enable_lipsync
    { _hs_type_boolean, 0 }, // facial_animation_enable_gestures
    { _hs_type_boolean, 0 }, // facial_animation_enable_noise
    { _hs_type_boolean, &c_rasterizer::g_use_alpha_to_coverage }, // render_alpha_to_coverage
    { _hs_type_boolean, &use_command_buffers }, // use_command_buffers
    { _hs_type_boolean, &clear_command_buffer_cache }, // clear_command_buffer_cache
    { _hs_type_long_integer, &command_buffer_invalidate_rate }, // command_buffer_invalidate_rate
    { _hs_type_boolean, &enable_sound_transmission }, // enable_sound_transmission
    { _hs_type_boolean, 0 }, // disable_audibility_generation
    { _hs_type_long_integer, &g_motion_blur_taps }, // motion_blur_taps
    { _hs_type_real, &g_motion_blur_expected_dt }, // motion_blur_expected_dt
    { _hs_type_real, &g_motion_blur_max_x }, // motion_blur_max_x
    { _hs_type_real, &g_motion_blur_max_y }, // motion_blur_max_y
    { _hs_type_real, &g_motion_blur_scale_x }, // motion_blur_scale_x
    { _hs_type_real, &g_motion_blur_scale_y }, // motion_blur_scale_y
    { _hs_type_real, &g_motion_blur_center_falloff }, // motion_blur_center_falloff
    { _hs_type_boolean, 0 }, // unicode_warn_on_truncation
    { _hs_type_long_integer, 0 }, // debug_determinism_version
    { _hs_type_long_integer, 0 }, // debug_determinism_compatible_version
    { _hs_type_boolean, 0 }, // debug_objects_unit_melee
    { _hs_type_boolean, 0 }, // motion_blur_in_cinematics
    { _hs_type_boolean, &g_force_buffer_2_frames }, // force_buffer_2_frames
    { _hs_type_boolean, &g_disable_render_state_cache_optimization }, // disable_render_state_cache_optimization
    { _hs_type_boolean, 0 }, // utility_drive_enabled
    { _hs_type_boolean, 0 }, // debug_objects_root_node_print
    { _hs_type_boolean, &g_enable_better_cpu_gpu_sync_hs_setting }, // enable_better_cpu_gpu_sync
    { _hs_type_short_integer, &g_ai_number_values[29] }, // ai_evaluator_point_preference
    { _hs_type_short_integer, &g_ai_number_values[52] }, // ai_evaluator_obstacle
    { _hs_type_short_integer, &g_ai_number_values[53] }, // ai_evaluator_facing
    { _hs_type_boolean, 0 }, // require_secure_cache_files
    { _hs_type_boolean, 0 }, // debug_aim_assist_targets_enabled
    { _hs_type_long_integer, &g_motion_blur_max_viewport_count }, // motion_blur_max_viewport_count
    { _hs_type_boolean, &g_cinematic_prediction_enable }, // cinematic_prediction_enable
    { _hs_type_boolean, 0 }, // render_debug_cortana_ticks
    { _hs_type_boolean, &g_skies_delete_on_zone_set_switch_enable }, // skies_delete_on_zone_set_switch_enable
    { _hs_type_boolean, &g_reduce_widescreen_fov_during_cinematics }, // reduce_widescreen_fov_during_cinematics
    { _hs_type_boolean, 0 }, // cinematic_debugging_enable
    { _hs_type_boolean, 0 }, // import_sound_write_diagnostic_files
    { _hs_type_boolean, 0 }, // game_state_allow_insecure
    { _hs_type_boolean, 0 }, // dump_cache_builder_determinism_log
    { _hs_type_boolean, 0 }, // dump_cache_builder_determinism_log_full
    { _hs_type_boolean, 0 }, // allow_insecure_resources
    { _hs_type_boolean, 0 }, // show_ddode
    { _hs_type_boolean, 0 }, // use_new_dialogue_stripping
};

hs_global_external *hs_external_globals[] = {
    &s_hs_global_external_records[0], &s_hs_global_external_records[1], &s_hs_global_external_records[2], &s_hs_global_external_records[3],
    &s_hs_global_external_records[4], &s_hs_global_external_records[5], &s_hs_global_external_records[6], &s_hs_global_external_records[7],
    &s_hs_global_external_records[8], &s_hs_global_external_records[9], &s_hs_global_external_records[10], &s_hs_global_external_records[11],
    &s_hs_global_external_records[12], &s_hs_global_external_records[13], &s_hs_global_external_records[14], &s_hs_global_external_records[15],
    &s_hs_global_external_records[16], &s_hs_global_external_records[17], &s_hs_global_external_records[18], &s_hs_global_external_records[19],
    &s_hs_global_external_records[20], &s_hs_global_external_records[21], &s_hs_global_external_records[22], &s_hs_global_external_records[23],
    &s_hs_global_external_records[24], &s_hs_global_external_records[25], &s_hs_global_external_records[26], &s_hs_global_external_records[27],
    &s_hs_global_external_records[28], &s_hs_global_external_records[29], &s_hs_global_external_records[30], &s_hs_global_external_records[31],
    &s_hs_global_external_records[32], &s_hs_global_external_records[33], &s_hs_global_external_records[34], &s_hs_global_external_records[35],
    &s_hs_global_external_records[36], &s_hs_global_external_records[37], &s_hs_global_external_records[38], &s_hs_global_external_records[39],
    &s_hs_global_external_records[40], &s_hs_global_external_records[41], &s_hs_global_external_records[42], &s_hs_global_external_records[43],
    &s_hs_global_external_records[44], &s_hs_global_external_records[45], &s_hs_global_external_records[46], &s_hs_global_external_records[47],
    &s_hs_global_external_records[48], &s_hs_global_external_records[49], &s_hs_global_external_records[50], &s_hs_global_external_records[51],
    &s_hs_global_external_records[52], &s_hs_global_external_records[53], &s_hs_global_external_records[54], &s_hs_global_external_records[55],
    &s_hs_global_external_records[56], &s_hs_global_external_records[57], &s_hs_global_external_records[58], &s_hs_global_external_records[59],
    &s_hs_global_external_records[60], &s_hs_global_external_records[61], &s_hs_global_external_records[62], &s_hs_global_external_records[63],
    &s_hs_global_external_records[64], &s_hs_global_external_records[65], &s_hs_global_external_records[66], &s_hs_global_external_records[67],
    &s_hs_global_external_records[68], &s_hs_global_external_records[69], &s_hs_global_external_records[70], &s_hs_global_external_records[71],
    &s_hs_global_external_records[72], &s_hs_global_external_records[73], &s_hs_global_external_records[74], &s_hs_global_external_records[75],
    &s_hs_global_external_records[76], &s_hs_global_external_records[77], &s_hs_global_external_records[78], &s_hs_global_external_records[79],
    &s_hs_global_external_records[80], &s_hs_global_external_records[81], &s_hs_global_external_records[82], &s_hs_global_external_records[83],
    &s_hs_global_external_records[84], &s_hs_global_external_records[85], &s_hs_global_external_records[86], &s_hs_global_external_records[87],
    &s_hs_global_external_records[88], &s_hs_global_external_records[89], &s_hs_global_external_records[90], &s_hs_global_external_records[91],
    &s_hs_global_external_records[92], &s_hs_global_external_records[93], &s_hs_global_external_records[94], &s_hs_global_external_records[95],
    &s_hs_global_external_records[96], &s_hs_global_external_records[97], &s_hs_global_external_records[98], &s_hs_global_external_records[99],
    &s_hs_global_external_records[100], &s_hs_global_external_records[101], &s_hs_global_external_records[102], &s_hs_global_external_records[103],
    &s_hs_global_external_records[104], &s_hs_global_external_records[105], &s_hs_global_external_records[106], &s_hs_global_external_records[107],
    &s_hs_global_external_records[108], &s_hs_global_external_records[109], &s_hs_global_external_records[110], &s_hs_global_external_records[111],
    &s_hs_global_external_records[112], &s_hs_global_external_records[113], &s_hs_global_external_records[114], &s_hs_global_external_records[115],
    &s_hs_global_external_records[116], &s_hs_global_external_records[117], &s_hs_global_external_records[118], &s_hs_global_external_records[119],
    &s_hs_global_external_records[120], &s_hs_global_external_records[121], &s_hs_global_external_records[122], &s_hs_global_external_records[123],
    &s_hs_global_external_records[124], &s_hs_global_external_records[125], &s_hs_global_external_records[126], &s_hs_global_external_records[127],
    &s_hs_global_external_records[128], &s_hs_global_external_records[129], &s_hs_global_external_records[130], &s_hs_global_external_records[131],
    &s_hs_global_external_records[132], &s_hs_global_external_records[133], &s_hs_global_external_records[134], &s_hs_global_external_records[135],
    &s_hs_global_external_records[136], &s_hs_global_external_records[137], &s_hs_global_external_records[138], &s_hs_global_external_records[139],
    &s_hs_global_external_records[140], &s_hs_global_external_records[141], &s_hs_global_external_records[142], &s_hs_global_external_records[143],
    &s_hs_global_external_records[144], &s_hs_global_external_records[145], &s_hs_global_external_records[146], &s_hs_global_external_records[147],
    &s_hs_global_external_records[148], &s_hs_global_external_records[149], &s_hs_global_external_records[150], &s_hs_global_external_records[151],
    &s_hs_global_external_records[152], &s_hs_global_external_records[153], &s_hs_global_external_records[154], &s_hs_global_external_records[155],
    &s_hs_global_external_records[156], &s_hs_global_external_records[157], &s_hs_global_external_records[158], &s_hs_global_external_records[159],
    &s_hs_global_external_records[160], &s_hs_global_external_records[161], &s_hs_global_external_records[162], &s_hs_global_external_records[163],
    &s_hs_global_external_records[164], &s_hs_global_external_records[165], &s_hs_global_external_records[166], &s_hs_global_external_records[167],
    &s_hs_global_external_records[168], &s_hs_global_external_records[169], &s_hs_global_external_records[170], &s_hs_global_external_records[171],
    &s_hs_global_external_records[172], &s_hs_global_external_records[173], &s_hs_global_external_records[174], &s_hs_global_external_records[175],
    &s_hs_global_external_records[176], &s_hs_global_external_records[177], &s_hs_global_external_records[178], &s_hs_global_external_records[179],
    &s_hs_global_external_records[180], &s_hs_global_external_records[181], &s_hs_global_external_records[182], &s_hs_global_external_records[183],
    &s_hs_global_external_records[184], &s_hs_global_external_records[185], &s_hs_global_external_records[186], &s_hs_global_external_records[187],
    &s_hs_global_external_records[188], &s_hs_global_external_records[189], &s_hs_global_external_records[190], &s_hs_global_external_records[191],
    &s_hs_global_external_records[192], &s_hs_global_external_records[193], &s_hs_global_external_records[194], &s_hs_global_external_records[195],
    &s_hs_global_external_records[196], &s_hs_global_external_records[197], &s_hs_global_external_records[198], &s_hs_global_external_records[199],
    &s_hs_global_external_records[200], &s_hs_global_external_records[201], &s_hs_global_external_records[202], &s_hs_global_external_records[203],
    &s_hs_global_external_records[204], &s_hs_global_external_records[205], &s_hs_global_external_records[206], &s_hs_global_external_records[207],
    &s_hs_global_external_records[208], &s_hs_global_external_records[209], &s_hs_global_external_records[210], &s_hs_global_external_records[211],
    &s_hs_global_external_records[212], &s_hs_global_external_records[213], &s_hs_global_external_records[214], &s_hs_global_external_records[215],
    &s_hs_global_external_records[216], &s_hs_global_external_records[217], &s_hs_global_external_records[218], &s_hs_global_external_records[219],
    &s_hs_global_external_records[220], &s_hs_global_external_records[221], &s_hs_global_external_records[222], &s_hs_global_external_records[223],
    &s_hs_global_external_records[224], &s_hs_global_external_records[225], &s_hs_global_external_records[226], &s_hs_global_external_records[227],
    &s_hs_global_external_records[228], &s_hs_global_external_records[229], &s_hs_global_external_records[230], &s_hs_global_external_records[231],
    &s_hs_global_external_records[232], &s_hs_global_external_records[233], &s_hs_global_external_records[234], &s_hs_global_external_records[235],
    &s_hs_global_external_records[236], &s_hs_global_external_records[237], &s_hs_global_external_records[238], &s_hs_global_external_records[239],
    &s_hs_global_external_records[240], &s_hs_global_external_records[241], &s_hs_global_external_records[242], &s_hs_global_external_records[243],
    &s_hs_global_external_records[244], &s_hs_global_external_records[245], &s_hs_global_external_records[246], &s_hs_global_external_records[247],
    &s_hs_global_external_records[248], &s_hs_global_external_records[249], &s_hs_global_external_records[250], &s_hs_global_external_records[251],
    &s_hs_global_external_records[252], &s_hs_global_external_records[253], &s_hs_global_external_records[254], &s_hs_global_external_records[255],
    &s_hs_global_external_records[256], &s_hs_global_external_records[257], &s_hs_global_external_records[258], &s_hs_global_external_records[259],
    &s_hs_global_external_records[260], &s_hs_global_external_records[261], &s_hs_global_external_records[262], &s_hs_global_external_records[263],
    &s_hs_global_external_records[264], &s_hs_global_external_records[265], &s_hs_global_external_records[266], &s_hs_global_external_records[267],
    &s_hs_global_external_records[268], &s_hs_global_external_records[269], &s_hs_global_external_records[270], &s_hs_global_external_records[271],
    &s_hs_global_external_records[272], &s_hs_global_external_records[273], &s_hs_global_external_records[274], &s_hs_global_external_records[275],
    &s_hs_global_external_records[276], &s_hs_global_external_records[277], &s_hs_global_external_records[278], &s_hs_global_external_records[279],
    &s_hs_global_external_records[280], &s_hs_global_external_records[281], &s_hs_global_external_records[282], &s_hs_global_external_records[283],
    &s_hs_global_external_records[284], &s_hs_global_external_records[285], &s_hs_global_external_records[286], &s_hs_global_external_records[287],
    &s_hs_global_external_records[288], &s_hs_global_external_records[289], &s_hs_global_external_records[290], &s_hs_global_external_records[291],
    &s_hs_global_external_records[292], &s_hs_global_external_records[293], &s_hs_global_external_records[294], &s_hs_global_external_records[295],
    &s_hs_global_external_records[296], &s_hs_global_external_records[297], &s_hs_global_external_records[298], &s_hs_global_external_records[299],
    &s_hs_global_external_records[300], &s_hs_global_external_records[301], &s_hs_global_external_records[302], &s_hs_global_external_records[303],
    &s_hs_global_external_records[304], &s_hs_global_external_records[305], &s_hs_global_external_records[306], &s_hs_global_external_records[307],
    &s_hs_global_external_records[308], &s_hs_global_external_records[309], &s_hs_global_external_records[310], &s_hs_global_external_records[311],
    &s_hs_global_external_records[312], &s_hs_global_external_records[313], &s_hs_global_external_records[314], &s_hs_global_external_records[315],
    &s_hs_global_external_records[316], &s_hs_global_external_records[317], &s_hs_global_external_records[318], &s_hs_global_external_records[319],
    &s_hs_global_external_records[320], &s_hs_global_external_records[321], &s_hs_global_external_records[322], &s_hs_global_external_records[323],
    &s_hs_global_external_records[324], &s_hs_global_external_records[325], &s_hs_global_external_records[326], &s_hs_global_external_records[327],
    &s_hs_global_external_records[328], &s_hs_global_external_records[329], &s_hs_global_external_records[330], &s_hs_global_external_records[331],
    &s_hs_global_external_records[332], &s_hs_global_external_records[333], &s_hs_global_external_records[334], &s_hs_global_external_records[335],
    &s_hs_global_external_records[336], &s_hs_global_external_records[337], &s_hs_global_external_records[338], &s_hs_global_external_records[339],
    &s_hs_global_external_records[340], &s_hs_global_external_records[341], &s_hs_global_external_records[342], &s_hs_global_external_records[343],
    &s_hs_global_external_records[344], &s_hs_global_external_records[345], &s_hs_global_external_records[346], &s_hs_global_external_records[347],
    &s_hs_global_external_records[348], &s_hs_global_external_records[349], &s_hs_global_external_records[350], &s_hs_global_external_records[351],
    &s_hs_global_external_records[352], &s_hs_global_external_records[353], &s_hs_global_external_records[354], &s_hs_global_external_records[355],
    &s_hs_global_external_records[356], &s_hs_global_external_records[357], &s_hs_global_external_records[358], &s_hs_global_external_records[359],
    &s_hs_global_external_records[360], &s_hs_global_external_records[361], &s_hs_global_external_records[362], &s_hs_global_external_records[363],
    &s_hs_global_external_records[364], &s_hs_global_external_records[365], &s_hs_global_external_records[366], &s_hs_global_external_records[367],
    &s_hs_global_external_records[368], &s_hs_global_external_records[369], &s_hs_global_external_records[370], &s_hs_global_external_records[371],
    &s_hs_global_external_records[372], &s_hs_global_external_records[373], &s_hs_global_external_records[374], &s_hs_global_external_records[375],
    &s_hs_global_external_records[376], &s_hs_global_external_records[377], &s_hs_global_external_records[378], &s_hs_global_external_records[379],
    &s_hs_global_external_records[380], &s_hs_global_external_records[381], &s_hs_global_external_records[382], &s_hs_global_external_records[383],
    &s_hs_global_external_records[384], &s_hs_global_external_records[385], &s_hs_global_external_records[386], &s_hs_global_external_records[387],
    &s_hs_global_external_records[388], &s_hs_global_external_records[389], &s_hs_global_external_records[390], &s_hs_global_external_records[391],
    &s_hs_global_external_records[392], &s_hs_global_external_records[393], &s_hs_global_external_records[394], &s_hs_global_external_records[395],
    &s_hs_global_external_records[396], &s_hs_global_external_records[397], &s_hs_global_external_records[398], &s_hs_global_external_records[399],
    &s_hs_global_external_records[400], &s_hs_global_external_records[401], &s_hs_global_external_records[402], &s_hs_global_external_records[403],
    &s_hs_global_external_records[404], &s_hs_global_external_records[405], &s_hs_global_external_records[406], &s_hs_global_external_records[407],
    &s_hs_global_external_records[408], &s_hs_global_external_records[409], &s_hs_global_external_records[410], &s_hs_global_external_records[411],
    &s_hs_global_external_records[412], &s_hs_global_external_records[413], &s_hs_global_external_records[414], &s_hs_global_external_records[415],
    &s_hs_global_external_records[416], &s_hs_global_external_records[417], &s_hs_global_external_records[418], &s_hs_global_external_records[419],
    &s_hs_global_external_records[420], &s_hs_global_external_records[421], &s_hs_global_external_records[422], &s_hs_global_external_records[423],
    &s_hs_global_external_records[424], &s_hs_global_external_records[425], &s_hs_global_external_records[426], &s_hs_global_external_records[427],
    &s_hs_global_external_records[428], &s_hs_global_external_records[429], &s_hs_global_external_records[430], &s_hs_global_external_records[431],
    &s_hs_global_external_records[432], &s_hs_global_external_records[433], &s_hs_global_external_records[434], &s_hs_global_external_records[435],
    &s_hs_global_external_records[436], &s_hs_global_external_records[437], &s_hs_global_external_records[438], &s_hs_global_external_records[439],
    &s_hs_global_external_records[440], &s_hs_global_external_records[441], &s_hs_global_external_records[442], &s_hs_global_external_records[443],
    &s_hs_global_external_records[444], &s_hs_global_external_records[445], &s_hs_global_external_records[446], &s_hs_global_external_records[447],
    &s_hs_global_external_records[448], &s_hs_global_external_records[449], &s_hs_global_external_records[450], &s_hs_global_external_records[451],
    &s_hs_global_external_records[452], &s_hs_global_external_records[453], &s_hs_global_external_records[454], &s_hs_global_external_records[455],
    &s_hs_global_external_records[456], &s_hs_global_external_records[457], &s_hs_global_external_records[458], &s_hs_global_external_records[459],
    &s_hs_global_external_records[460], &s_hs_global_external_records[461], &s_hs_global_external_records[462], &s_hs_global_external_records[463],
    &s_hs_global_external_records[464], &s_hs_global_external_records[465], &s_hs_global_external_records[466], &s_hs_global_external_records[467],
    &s_hs_global_external_records[468], &s_hs_global_external_records[469], &s_hs_global_external_records[470], &s_hs_global_external_records[471],
    &s_hs_global_external_records[472], &s_hs_global_external_records[473], &s_hs_global_external_records[474], &s_hs_global_external_records[475],
    &s_hs_global_external_records[476], &s_hs_global_external_records[477], &s_hs_global_external_records[478], &s_hs_global_external_records[479],
    &s_hs_global_external_records[480], &s_hs_global_external_records[481], &s_hs_global_external_records[482], &s_hs_global_external_records[483],
    &s_hs_global_external_records[484], &s_hs_global_external_records[485], &s_hs_global_external_records[486], &s_hs_global_external_records[487],
    &s_hs_global_external_records[488], &s_hs_global_external_records[489], &s_hs_global_external_records[490], &s_hs_global_external_records[491],
    &s_hs_global_external_records[492], &s_hs_global_external_records[493], &s_hs_global_external_records[494], &s_hs_global_external_records[495],
    &s_hs_global_external_records[496], &s_hs_global_external_records[497], &s_hs_global_external_records[498], &s_hs_global_external_records[499],
    &s_hs_global_external_records[500], &s_hs_global_external_records[501], &s_hs_global_external_records[502], &s_hs_global_external_records[503],
    &s_hs_global_external_records[504], &s_hs_global_external_records[505], &s_hs_global_external_records[506], &s_hs_global_external_records[507],
    &s_hs_global_external_records[508], &s_hs_global_external_records[509], &s_hs_global_external_records[510], &s_hs_global_external_records[511],
    &s_hs_global_external_records[512], &s_hs_global_external_records[513], &s_hs_global_external_records[514], &s_hs_global_external_records[515],
    &s_hs_global_external_records[516], &s_hs_global_external_records[517], &s_hs_global_external_records[518], &s_hs_global_external_records[519],
    &s_hs_global_external_records[520], &s_hs_global_external_records[521], &s_hs_global_external_records[522], &s_hs_global_external_records[523],
    &s_hs_global_external_records[524], &s_hs_global_external_records[525], &s_hs_global_external_records[526], &s_hs_global_external_records[527],
    &s_hs_global_external_records[528], &s_hs_global_external_records[529], &s_hs_global_external_records[530], &s_hs_global_external_records[531],
    &s_hs_global_external_records[532], &s_hs_global_external_records[533], &s_hs_global_external_records[534], &s_hs_global_external_records[535],
    &s_hs_global_external_records[536], &s_hs_global_external_records[537], &s_hs_global_external_records[538], &s_hs_global_external_records[539],
    &s_hs_global_external_records[540], &s_hs_global_external_records[541], &s_hs_global_external_records[542], &s_hs_global_external_records[543],
    &s_hs_global_external_records[544], &s_hs_global_external_records[545], &s_hs_global_external_records[546], &s_hs_global_external_records[547],
    &s_hs_global_external_records[548], &s_hs_global_external_records[549], &s_hs_global_external_records[550], &s_hs_global_external_records[551],
    &s_hs_global_external_records[552], &s_hs_global_external_records[553], &s_hs_global_external_records[554], &s_hs_global_external_records[555],
    &s_hs_global_external_records[556], &s_hs_global_external_records[557], &s_hs_global_external_records[558], &s_hs_global_external_records[559],
    &s_hs_global_external_records[560], &s_hs_global_external_records[561], &s_hs_global_external_records[562], &s_hs_global_external_records[563],
    &s_hs_global_external_records[564], &s_hs_global_external_records[565], &s_hs_global_external_records[566], &s_hs_global_external_records[567],
    &s_hs_global_external_records[568], &s_hs_global_external_records[569], &s_hs_global_external_records[570], &s_hs_global_external_records[571],
    &s_hs_global_external_records[572], &s_hs_global_external_records[573], &s_hs_global_external_records[574], &s_hs_global_external_records[575],
    &s_hs_global_external_records[576], &s_hs_global_external_records[577], &s_hs_global_external_records[578], &s_hs_global_external_records[579],
    &s_hs_global_external_records[580], &s_hs_global_external_records[581], &s_hs_global_external_records[582], &s_hs_global_external_records[583],
    &s_hs_global_external_records[584], &s_hs_global_external_records[585], &s_hs_global_external_records[586], &s_hs_global_external_records[587],
    &s_hs_global_external_records[588], &s_hs_global_external_records[589], &s_hs_global_external_records[590], &s_hs_global_external_records[591],
    &s_hs_global_external_records[592], &s_hs_global_external_records[593], &s_hs_global_external_records[594], &s_hs_global_external_records[595],
    &s_hs_global_external_records[596], &s_hs_global_external_records[597], &s_hs_global_external_records[598], &s_hs_global_external_records[599],
    &s_hs_global_external_records[600], &s_hs_global_external_records[601], &s_hs_global_external_records[602], &s_hs_global_external_records[603],
    &s_hs_global_external_records[604], &s_hs_global_external_records[605], &s_hs_global_external_records[606], &s_hs_global_external_records[607],
    &s_hs_global_external_records[608], &s_hs_global_external_records[609], &s_hs_global_external_records[610], &s_hs_global_external_records[611],
    &s_hs_global_external_records[612], &s_hs_global_external_records[613], &s_hs_global_external_records[614], &s_hs_global_external_records[615],
    &s_hs_global_external_records[616], &s_hs_global_external_records[617], &s_hs_global_external_records[618], &s_hs_global_external_records[619],
    &s_hs_global_external_records[620], &s_hs_global_external_records[621], &s_hs_global_external_records[622], &s_hs_global_external_records[623],
    &s_hs_global_external_records[624], &s_hs_global_external_records[625], &s_hs_global_external_records[626], &s_hs_global_external_records[627],
    &s_hs_global_external_records[628], &s_hs_global_external_records[629], &s_hs_global_external_records[630], &s_hs_global_external_records[631],
    &s_hs_global_external_records[632], &s_hs_global_external_records[633], &s_hs_global_external_records[634], &s_hs_global_external_records[635],
    &s_hs_global_external_records[636], &s_hs_global_external_records[637], &s_hs_global_external_records[638], &s_hs_global_external_records[639],
    &s_hs_global_external_records[640], &s_hs_global_external_records[641], &s_hs_global_external_records[642], &s_hs_global_external_records[643],
    &s_hs_global_external_records[644], &s_hs_global_external_records[645], &s_hs_global_external_records[646], &s_hs_global_external_records[647],
    &s_hs_global_external_records[648], &s_hs_global_external_records[649], &s_hs_global_external_records[650], &s_hs_global_external_records[651],
    &s_hs_global_external_records[652], &s_hs_global_external_records[653], &s_hs_global_external_records[654], &s_hs_global_external_records[655],
    &s_hs_global_external_records[656], &s_hs_global_external_records[657], &s_hs_global_external_records[658], &s_hs_global_external_records[659],
    &s_hs_global_external_records[660], &s_hs_global_external_records[661], &s_hs_global_external_records[662], &s_hs_global_external_records[663],
    &s_hs_global_external_records[664], &s_hs_global_external_records[665], &s_hs_global_external_records[666], &s_hs_global_external_records[667],
    &s_hs_global_external_records[668], &s_hs_global_external_records[669], &s_hs_global_external_records[670], &s_hs_global_external_records[671],
    &s_hs_global_external_records[672], &s_hs_global_external_records[673], &s_hs_global_external_records[674], &s_hs_global_external_records[675],
    &s_hs_global_external_records[676], &s_hs_global_external_records[677], &s_hs_global_external_records[678], &s_hs_global_external_records[679],
    &s_hs_global_external_records[680], &s_hs_global_external_records[681], &s_hs_global_external_records[682], &s_hs_global_external_records[683],
    &s_hs_global_external_records[684], &s_hs_global_external_records[685], &s_hs_global_external_records[686], &s_hs_global_external_records[687],
    &s_hs_global_external_records[688], &s_hs_global_external_records[689], &s_hs_global_external_records[690], &s_hs_global_external_records[691],
    &s_hs_global_external_records[692], &s_hs_global_external_records[693], &s_hs_global_external_records[694], &s_hs_global_external_records[695],
    &s_hs_global_external_records[696], &s_hs_global_external_records[697], &s_hs_global_external_records[698], &s_hs_global_external_records[699],
    &s_hs_global_external_records[700], &s_hs_global_external_records[701], &s_hs_global_external_records[702], &s_hs_global_external_records[703],
    &s_hs_global_external_records[704], &s_hs_global_external_records[705], &s_hs_global_external_records[706], &s_hs_global_external_records[707],
    &s_hs_global_external_records[708], &s_hs_global_external_records[709], &s_hs_global_external_records[710], &s_hs_global_external_records[711],
    &s_hs_global_external_records[712], &s_hs_global_external_records[713], &s_hs_global_external_records[714], &s_hs_global_external_records[715],
    &s_hs_global_external_records[716], &s_hs_global_external_records[717], &s_hs_global_external_records[718], &s_hs_global_external_records[719],
    &s_hs_global_external_records[720], &s_hs_global_external_records[721], &s_hs_global_external_records[722], &s_hs_global_external_records[723],
    &s_hs_global_external_records[724], &s_hs_global_external_records[725], &s_hs_global_external_records[726], &s_hs_global_external_records[727],
    &s_hs_global_external_records[728], &s_hs_global_external_records[729], &s_hs_global_external_records[730], &s_hs_global_external_records[731],
    &s_hs_global_external_records[732], &s_hs_global_external_records[733], &s_hs_global_external_records[734], &s_hs_global_external_records[735],
    &s_hs_global_external_records[736], &s_hs_global_external_records[737], &s_hs_global_external_records[738], &s_hs_global_external_records[739],
    &s_hs_global_external_records[740], &s_hs_global_external_records[741], &s_hs_global_external_records[742], &s_hs_global_external_records[743],
    &s_hs_global_external_records[744], &s_hs_global_external_records[745], &s_hs_global_external_records[746], &s_hs_global_external_records[747],
    &s_hs_global_external_records[748], &s_hs_global_external_records[749], &s_hs_global_external_records[750], &s_hs_global_external_records[751],
    &s_hs_global_external_records[752], &s_hs_global_external_records[753], &s_hs_global_external_records[754], &s_hs_global_external_records[755],
    &s_hs_global_external_records[756], &s_hs_global_external_records[757], &s_hs_global_external_records[758], &s_hs_global_external_records[759],
    &s_hs_global_external_records[760], &s_hs_global_external_records[761], &s_hs_global_external_records[762], &s_hs_global_external_records[763],
    &s_hs_global_external_records[764], &s_hs_global_external_records[765], &s_hs_global_external_records[766], &s_hs_global_external_records[767],
    &s_hs_global_external_records[768], &s_hs_global_external_records[769], &s_hs_global_external_records[770], &s_hs_global_external_records[771],
    &s_hs_global_external_records[772], &s_hs_global_external_records[773], &s_hs_global_external_records[774], &s_hs_global_external_records[775],
    &s_hs_global_external_records[776], &s_hs_global_external_records[777], &s_hs_global_external_records[778], &s_hs_global_external_records[779],
    &s_hs_global_external_records[780], &s_hs_global_external_records[781], &s_hs_global_external_records[782], &s_hs_global_external_records[783],
    &s_hs_global_external_records[784], &s_hs_global_external_records[785], &s_hs_global_external_records[786], &s_hs_global_external_records[787],
    &s_hs_global_external_records[788], &s_hs_global_external_records[789], &s_hs_global_external_records[790], &s_hs_global_external_records[791],
    &s_hs_global_external_records[792], &s_hs_global_external_records[793], &s_hs_global_external_records[794], &s_hs_global_external_records[795],
    &s_hs_global_external_records[796], &s_hs_global_external_records[797], &s_hs_global_external_records[798], &s_hs_global_external_records[799],
    &s_hs_global_external_records[800], &s_hs_global_external_records[801], &s_hs_global_external_records[802], &s_hs_global_external_records[803],
    &s_hs_global_external_records[804], &s_hs_global_external_records[805], &s_hs_global_external_records[806], &s_hs_global_external_records[807],
    &s_hs_global_external_records[808], &s_hs_global_external_records[809], &s_hs_global_external_records[810], &s_hs_global_external_records[811],
    &s_hs_global_external_records[812], &s_hs_global_external_records[813], &s_hs_global_external_records[814], &s_hs_global_external_records[815],
    &s_hs_global_external_records[816], &s_hs_global_external_records[817], &s_hs_global_external_records[818], &s_hs_global_external_records[819],
    &s_hs_global_external_records[820], &s_hs_global_external_records[821], &s_hs_global_external_records[822], &s_hs_global_external_records[823],
    &s_hs_global_external_records[824], &s_hs_global_external_records[825], &s_hs_global_external_records[826], &s_hs_global_external_records[827],
    &s_hs_global_external_records[828], &s_hs_global_external_records[829], &s_hs_global_external_records[830], &s_hs_global_external_records[831],
    &s_hs_global_external_records[832], &s_hs_global_external_records[833], &s_hs_global_external_records[834], &s_hs_global_external_records[835],
    &s_hs_global_external_records[836], &s_hs_global_external_records[837], &s_hs_global_external_records[838], &s_hs_global_external_records[839],
    &s_hs_global_external_records[840], &s_hs_global_external_records[841], &s_hs_global_external_records[842], &s_hs_global_external_records[843],
    &s_hs_global_external_records[844], &s_hs_global_external_records[845], &s_hs_global_external_records[846], &s_hs_global_external_records[847],
    &s_hs_global_external_records[848], &s_hs_global_external_records[849], &s_hs_global_external_records[850], &s_hs_global_external_records[851],
    &s_hs_global_external_records[852], &s_hs_global_external_records[853], &s_hs_global_external_records[854], &s_hs_global_external_records[855],
    &s_hs_global_external_records[856], &s_hs_global_external_records[857], &s_hs_global_external_records[858], &s_hs_global_external_records[859],
    &s_hs_global_external_records[860], &s_hs_global_external_records[861], &s_hs_global_external_records[862], &s_hs_global_external_records[863],
    &s_hs_global_external_records[864], &s_hs_global_external_records[865], &s_hs_global_external_records[866], &s_hs_global_external_records[867],
    &s_hs_global_external_records[868], &s_hs_global_external_records[869], &s_hs_global_external_records[870], &s_hs_global_external_records[871],
    &s_hs_global_external_records[872], &s_hs_global_external_records[873], &s_hs_global_external_records[874], &s_hs_global_external_records[875],
    &s_hs_global_external_records[876], &s_hs_global_external_records[877], &s_hs_global_external_records[878], &s_hs_global_external_records[879],
    &s_hs_global_external_records[880], &s_hs_global_external_records[881], &s_hs_global_external_records[882], &s_hs_global_external_records[883],
    &s_hs_global_external_records[884], &s_hs_global_external_records[885], &s_hs_global_external_records[886], &s_hs_global_external_records[887],
    &s_hs_global_external_records[888], &s_hs_global_external_records[889], &s_hs_global_external_records[890], &s_hs_global_external_records[891],
    &s_hs_global_external_records[892], &s_hs_global_external_records[893], &s_hs_global_external_records[894], &s_hs_global_external_records[895],
    &s_hs_global_external_records[896], &s_hs_global_external_records[897], &s_hs_global_external_records[898], &s_hs_global_external_records[899],
    &s_hs_global_external_records[900], &s_hs_global_external_records[901], &s_hs_global_external_records[902], &s_hs_global_external_records[903],
    &s_hs_global_external_records[904], &s_hs_global_external_records[905], &s_hs_global_external_records[906], &s_hs_global_external_records[907],
    &s_hs_global_external_records[908], &s_hs_global_external_records[909], &s_hs_global_external_records[910], &s_hs_global_external_records[911],
    &s_hs_global_external_records[912], &s_hs_global_external_records[913], &s_hs_global_external_records[914], &s_hs_global_external_records[915],
    &s_hs_global_external_records[916], &s_hs_global_external_records[917], &s_hs_global_external_records[918], &s_hs_global_external_records[919],
    &s_hs_global_external_records[920], &s_hs_global_external_records[921], &s_hs_global_external_records[922], &s_hs_global_external_records[923],
    &s_hs_global_external_records[924], &s_hs_global_external_records[925], &s_hs_global_external_records[926], &s_hs_global_external_records[927],
    &s_hs_global_external_records[928], &s_hs_global_external_records[929], &s_hs_global_external_records[930], &s_hs_global_external_records[931],
    &s_hs_global_external_records[932], &s_hs_global_external_records[933], &s_hs_global_external_records[934], &s_hs_global_external_records[935],
    &s_hs_global_external_records[936], &s_hs_global_external_records[937], &s_hs_global_external_records[938], &s_hs_global_external_records[939],
    &s_hs_global_external_records[940], &s_hs_global_external_records[941], &s_hs_global_external_records[942], &s_hs_global_external_records[943],
    &s_hs_global_external_records[944], &s_hs_global_external_records[945], &s_hs_global_external_records[946], &s_hs_global_external_records[947],
    &s_hs_global_external_records[948], &s_hs_global_external_records[949], &s_hs_global_external_records[950], &s_hs_global_external_records[951],
    &s_hs_global_external_records[952], &s_hs_global_external_records[953], &s_hs_global_external_records[954], &s_hs_global_external_records[955],
    &s_hs_global_external_records[956], &s_hs_global_external_records[957], &s_hs_global_external_records[958], &s_hs_global_external_records[959],
    &s_hs_global_external_records[960], &s_hs_global_external_records[961], &s_hs_global_external_records[962], &s_hs_global_external_records[963],
    &s_hs_global_external_records[964], &s_hs_global_external_records[965], &s_hs_global_external_records[966], &s_hs_global_external_records[967],
    &s_hs_global_external_records[968], &s_hs_global_external_records[969], &s_hs_global_external_records[970], &s_hs_global_external_records[971],
    &s_hs_global_external_records[972], &s_hs_global_external_records[973], &s_hs_global_external_records[974], &s_hs_global_external_records[975],
    &s_hs_global_external_records[976], &s_hs_global_external_records[977], &s_hs_global_external_records[978], &s_hs_global_external_records[979],
    &s_hs_global_external_records[980], &s_hs_global_external_records[981], &s_hs_global_external_records[982], &s_hs_global_external_records[983],
    &s_hs_global_external_records[984], &s_hs_global_external_records[985], &s_hs_global_external_records[986], &s_hs_global_external_records[987],
    &s_hs_global_external_records[988], &s_hs_global_external_records[989], &s_hs_global_external_records[990], &s_hs_global_external_records[991],
    &s_hs_global_external_records[992], &s_hs_global_external_records[993], &s_hs_global_external_records[994], &s_hs_global_external_records[995],
    &s_hs_global_external_records[996], &s_hs_global_external_records[997], &s_hs_global_external_records[998], &s_hs_global_external_records[999],
    &s_hs_global_external_records[1000], &s_hs_global_external_records[1001], &s_hs_global_external_records[1002], &s_hs_global_external_records[1003],
    &s_hs_global_external_records[1004], &s_hs_global_external_records[1005], &s_hs_global_external_records[1006], &s_hs_global_external_records[1007],
    &s_hs_global_external_records[1008], &s_hs_global_external_records[1009], &s_hs_global_external_records[1010], &s_hs_global_external_records[1011],
    &s_hs_global_external_records[1012], &s_hs_global_external_records[1013], &s_hs_global_external_records[1014], &s_hs_global_external_records[1015],
    &s_hs_global_external_records[1016], &s_hs_global_external_records[1017], &s_hs_global_external_records[1018], &s_hs_global_external_records[1019],
    &s_hs_global_external_records[1020], &s_hs_global_external_records[1021], &s_hs_global_external_records[1022], &s_hs_global_external_records[1023],
    &s_hs_global_external_records[1024], &s_hs_global_external_records[1025], &s_hs_global_external_records[1026], &s_hs_global_external_records[1027],
    &s_hs_global_external_records[1028], &s_hs_global_external_records[1029], &s_hs_global_external_records[1030], &s_hs_global_external_records[1031],
    &s_hs_global_external_records[1032], &s_hs_global_external_records[1033], &s_hs_global_external_records[1034], &s_hs_global_external_records[1035],
    &s_hs_global_external_records[1036], &s_hs_global_external_records[1037], &s_hs_global_external_records[1038], &s_hs_global_external_records[1039],
    &s_hs_global_external_records[1040], &s_hs_global_external_records[1041], &s_hs_global_external_records[1042], &s_hs_global_external_records[1043],
    &s_hs_global_external_records[1044], &s_hs_global_external_records[1045], &s_hs_global_external_records[1046], &s_hs_global_external_records[1047],
    &s_hs_global_external_records[1048], &s_hs_global_external_records[1049], &s_hs_global_external_records[1050], &s_hs_global_external_records[1051],
    &s_hs_global_external_records[1052], &s_hs_global_external_records[1053], &s_hs_global_external_records[1054], &s_hs_global_external_records[1055],
    &s_hs_global_external_records[1056], &s_hs_global_external_records[1057], &s_hs_global_external_records[1058], &s_hs_global_external_records[1059],
    &s_hs_global_external_records[1060], &s_hs_global_external_records[1061], &s_hs_global_external_records[1062], &s_hs_global_external_records[1063],
    &s_hs_global_external_records[1064], &s_hs_global_external_records[1065], &s_hs_global_external_records[1066], &s_hs_global_external_records[1067],
    &s_hs_global_external_records[1068], &s_hs_global_external_records[1069], &s_hs_global_external_records[1070], &s_hs_global_external_records[1071],
    &s_hs_global_external_records[1072], &s_hs_global_external_records[1073], &s_hs_global_external_records[1074], &s_hs_global_external_records[1075],
    &s_hs_global_external_records[1076], &s_hs_global_external_records[1077], &s_hs_global_external_records[1078], &s_hs_global_external_records[1079],
    &s_hs_global_external_records[1080], &s_hs_global_external_records[1081], &s_hs_global_external_records[1082], &s_hs_global_external_records[1083],
    &s_hs_global_external_records[1084], &s_hs_global_external_records[1085], &s_hs_global_external_records[1086], &s_hs_global_external_records[1087],
    &s_hs_global_external_records[1088], &s_hs_global_external_records[1089], &s_hs_global_external_records[1090], &s_hs_global_external_records[1091],
    &s_hs_global_external_records[1092], &s_hs_global_external_records[1093], &s_hs_global_external_records[1094], &s_hs_global_external_records[1095],
    &s_hs_global_external_records[1096], &s_hs_global_external_records[1097], &s_hs_global_external_records[1098], &s_hs_global_external_records[1099],
    &s_hs_global_external_records[1100], &s_hs_global_external_records[1101], &s_hs_global_external_records[1102], &s_hs_global_external_records[1103],
    &s_hs_global_external_records[1104], &s_hs_global_external_records[1105], &s_hs_global_external_records[1106], &s_hs_global_external_records[1107],
    &s_hs_global_external_records[1108], &s_hs_global_external_records[1109], &s_hs_global_external_records[1110], &s_hs_global_external_records[1111],
    &s_hs_global_external_records[1112], &s_hs_global_external_records[1113], &s_hs_global_external_records[1114], &s_hs_global_external_records[1115],
    &s_hs_global_external_records[1116], &s_hs_global_external_records[1117], &s_hs_global_external_records[1118], &s_hs_global_external_records[1119],
    &s_hs_global_external_records[1120], &s_hs_global_external_records[1121], &s_hs_global_external_records[1122], &s_hs_global_external_records[1123],
    &s_hs_global_external_records[1124], &s_hs_global_external_records[1125], &s_hs_global_external_records[1126], &s_hs_global_external_records[1127],
    &s_hs_global_external_records[1128], &s_hs_global_external_records[1129], &s_hs_global_external_records[1130], &s_hs_global_external_records[1131],
    &s_hs_global_external_records[1132], &s_hs_global_external_records[1133], &s_hs_global_external_records[1134], &s_hs_global_external_records[1135],
    &s_hs_global_external_records[1136], &s_hs_global_external_records[1137], &s_hs_global_external_records[1138], &s_hs_global_external_records[1139],
    &s_hs_global_external_records[1140], &s_hs_global_external_records[1141], &s_hs_global_external_records[1142], &s_hs_global_external_records[1143],
    &s_hs_global_external_records[1144], &s_hs_global_external_records[1145], &s_hs_global_external_records[1146], &s_hs_global_external_records[1147],
    &s_hs_global_external_records[1148], &s_hs_global_external_records[1149], &s_hs_global_external_records[1150], &s_hs_global_external_records[1151],
    &s_hs_global_external_records[1152], &s_hs_global_external_records[1153], &s_hs_global_external_records[1154], &s_hs_global_external_records[1155],
    &s_hs_global_external_records[1156], &s_hs_global_external_records[1157], &s_hs_global_external_records[1158], &s_hs_global_external_records[1159],
    &s_hs_global_external_records[1160], &s_hs_global_external_records[1161], &s_hs_global_external_records[1162], &s_hs_global_external_records[1163],
    &s_hs_global_external_records[1164], &s_hs_global_external_records[1165], &s_hs_global_external_records[1166], &s_hs_global_external_records[1167],
    &s_hs_global_external_records[1168], &s_hs_global_external_records[1169], &s_hs_global_external_records[1170], &s_hs_global_external_records[1171],
    &s_hs_global_external_records[1172], &s_hs_global_external_records[1173], &s_hs_global_external_records[1174], &s_hs_global_external_records[1175],
    &s_hs_global_external_records[1176], &s_hs_global_external_records[1177], &s_hs_global_external_records[1178], &s_hs_global_external_records[1179],
    &s_hs_global_external_records[1180], &s_hs_global_external_records[1181], &s_hs_global_external_records[1182], &s_hs_global_external_records[1183],
    &s_hs_global_external_records[1184], &s_hs_global_external_records[1185], &s_hs_global_external_records[1186], &s_hs_global_external_records[1187],
    &s_hs_global_external_records[1188], &s_hs_global_external_records[1189], &s_hs_global_external_records[1190], &s_hs_global_external_records[1191],
    &s_hs_global_external_records[1192], &s_hs_global_external_records[1193], &s_hs_global_external_records[1194], &s_hs_global_external_records[1195],
    &s_hs_global_external_records[1196], &s_hs_global_external_records[1197], &s_hs_global_external_records[1198], &s_hs_global_external_records[1199],
    &s_hs_global_external_records[1200], &s_hs_global_external_records[1201], &s_hs_global_external_records[1202], &s_hs_global_external_records[1203],
    &s_hs_global_external_records[1204], &s_hs_global_external_records[1205], &s_hs_global_external_records[1206], &s_hs_global_external_records[1207],
    &s_hs_global_external_records[1208], &s_hs_global_external_records[1209], &s_hs_global_external_records[1210], &s_hs_global_external_records[1211],
    &s_hs_global_external_records[1212], &s_hs_global_external_records[1213], &s_hs_global_external_records[1214], &s_hs_global_external_records[1215],
    &s_hs_global_external_records[1216], &s_hs_global_external_records[1217], &s_hs_global_external_records[1218], &s_hs_global_external_records[1219],
    &s_hs_global_external_records[1220], &s_hs_global_external_records[1221], &s_hs_global_external_records[1222], &s_hs_global_external_records[1223],
    &s_hs_global_external_records[1224], &s_hs_global_external_records[1225], &s_hs_global_external_records[1226], &s_hs_global_external_records[1227],
    &s_hs_global_external_records[1228], &s_hs_global_external_records[1229], &s_hs_global_external_records[1230], &s_hs_global_external_records[1231],
    &s_hs_global_external_records[1232], &s_hs_global_external_records[1233], &s_hs_global_external_records[1234], &s_hs_global_external_records[1235],
    &s_hs_global_external_records[1236], &s_hs_global_external_records[1237], (hs_global_external *)&g_ai_debug_throttled_global, &s_hs_global_external_records[1238],
    &s_hs_global_external_records[1239], &s_hs_global_external_records[1240], &s_hs_global_external_records[1241], &s_hs_global_external_records[1242],
    &s_hs_global_external_records[1243], &s_hs_global_external_records[1244], &s_hs_global_external_records[1245], &s_hs_global_external_records[1246],
    &s_hs_global_external_records[1247], &s_hs_global_external_records[1248], &s_hs_global_external_records[1249], &s_hs_global_external_records[1250],
    &s_hs_global_external_records[1251], &s_hs_global_external_records[1252], &s_hs_global_external_records[1253], &s_hs_global_external_records[1254],
    &s_hs_global_external_records[1255], &s_hs_global_external_records[1256], &s_hs_global_external_records[1257], &s_hs_global_external_records[1258],
    &s_hs_global_external_records[1259], &s_hs_global_external_records[1260],
};
#endif

// @address 0x80b960 ?g_hs_syntax_data@@3PAUs_data_array@@A
s_data_array *g_hs_syntax_data;

// @address 0x252420 ?hs_initialize@@YAXXZ
void hs_initialize(void)
{
    char name[256];

    g_hs_syntax_data = (s_data_array *)data_new_disconnected("script node", 0xf000, 0x18, 0, &g_runtime_state_allocation);
    tls_object_list_header_data() = data_new("object list header", 0x30, 0xc, 0, (c_allocation_base *)&g_hs_object_list_header_allocator);
    csnzprintf(name, sizeof(name), "%s reference", "list object");
    tls_list_object_reference_data() = data_new(name, 0x80, 0xc, 0, (c_allocation_base *)&g_hs_object_list_reference_allocator);
    hs_runtime_initialize();
    hs_initialize_for_new_map(false, true);
}


static __forceinline void hs_object_lists_initialize_for_new_map()
{
    s_data_array *headers = tls_object_list_header_data();
    headers->valid = true;
    data_delete_all(headers);
    s_data_array *objects = tls_list_object_reference_data();
    objects->valid = true;
    data_delete_all(objects);
}

static __forceinline bool hs_scenario_has_only_source_files(const scenario *definition)
{
    return definition->hs_scripts.count == 0 && definition->hs_source_files.count > 0;
}

// @address 0x2524f0 ?hs_initialize_for_new_map@@YAXXZ
void hs_initialize_for_new_map()
{
    hs_initialize_for_new_map(false, true);
}

// @address 0x252500 ?hs_initialize_for_new_map@@YAX_N0@Z
void hs_initialize_for_new_map(bool, bool)
{
    scenario *definition = global_scenario;
    if (definition != 0) {
        if ((g_hs_syntax_data->flags & FLAG(_data_array_disconnected_bit)) != 0)
            ::data_connect(g_hs_syntax_data, definition->hs_syntax_datums.count, (void *)(definition->hs_syntax_datums.address));
        if (!hs_scenario_has_only_source_files(definition)) {
            hs_compile_postprocess_fast();
            ai_handle_script_verification(true);
        }
    }
    hs_object_lists_initialize_for_new_map();
    hs_runtime_initialize_for_new_map();
}

// @address 0x2525c8 ?hs_dispose_from_old_map@@YAXXZ
void hs_dispose_from_old_map()
{
    hs_node_gc();
    if ((g_hs_syntax_data->flags & FLAG(_data_array_disconnected_bit)) == 0)
        data_disconnect(g_hs_syntax_data);
    hs_runtime_dispose_from_old_map();
    object_lists_dispose_from_old_map();
}

// @address 0x252640 ?hs_dispose@@YAXXZ
void hs_dispose()
{
    data_dispose(g_hs_syntax_data);
    hs_runtime_dispose();
    object_lists_dispose();
}

// @address 0x252680 ?hs_node_gc@@YAXXZ
void hs_node_gc(void)
{
    if (hs_runtime_initialized()) {
        s_hs_thread_iterator iterator;
        ((void (*)(s_hs_thread_iterator *, bool, bool))hs_thread_iterator_new)(&iterator, true, true);
        long thread_index;
        while ((thread_index = hs_thread_iterator_next(&iterator)) != -1) {
            hs_thread *thread = datum_get<hs_thread>(tls_hs_thread_deterministic_data(), thread_index);
            if (thread->type == _hs_thread_type_runtime_evaluate)
                hs_thread_delete(thread_index, true);
        }
    }

    s_data_array *array = g_hs_syntax_data;
    if ((array->flags & FLAG(_data_array_disconnected_bit)) == 0) {
        for (long index = ::data_next_index(array, -1); index != -1; index = inl_data_next_index(array, index)) {
            hs_syntax_node *datum = (hs_syntax_node *)(array->data + (index & 0xffff) * sizeof(hs_syntax_node));
            if ((datum->flags & FLAG(_hs_syntax_node_permanent_bit)) == 0)
                ::datum_delete(array, index);
        }
    }
}
