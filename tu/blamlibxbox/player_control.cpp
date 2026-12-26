#include "game/weapon_set_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "tag_files/string_ids.h"
#include "main/port_diagnostics.h"
#endif
// blamlibxbox/player_control.obj: from the records 0x89438 0x98900 0x98a78 0x992b8 0x11a288 0x11a2b8 0x211cf8 0x211d70 0x211e28 0x211ea8 0x214700 0x2147b0 0x215130 0x215358 0x2153b8 0x215458 0x215568 0x216068 0x2166d8 0x216868 0x216970 0x216a40 0x216b08 0x216be8 0x216c80 0x216d90 0x216e40 0x216eb0 0x216f50 0x216f68 0x216f88 0x217028 0x217040 0x217640 0x219400 0x232d10 0x707f40 0x707f50
#include "memory/datum_index.h"
#if !defined(_XBOX) || defined(__clang__)
#include "input/input_abstraction_keyboard.h" // (port_input_mouse_aiming, the keyboard's game actions)
#endif
#include "networking/simulation_netstats.h"
#include "memory/data_inline.h"
#include "game/player_control_deterministic_globals.h"
#include "game/player_control_globals.h"
#include "game/campaign_bots_hooks.h"
#include "game/players_globals_types.h"
#include "game/players_global_data.h"
#include "game/campaign_metagame_globals.h"
#include "memory/tls_data_arrays.h"
#include "math/matrix_math_types.h"
#include "interface/c_player_profile.h"
#include "interface/controller_types.h"
#include "math/real_math.h"
#include "shell/shell.h"
#include "objects/object_reference_types.h"
#include "game/game_globals_storage.h"
#include "game/game_state_accessors.h"
#include "units/unit_inventory_inline.h"
#include "objects/object_types.h"
#include "units/biped_types.h"
#include "units/vehicle_types.h"
#include <math.h>
#include <string.h>
#include "game/game_globals.h"
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "game/players.h"
#include "objects/objects.h"
#include "units/units.h"
#include "game/player_control.h"
#include "interface/user_interface_objectives.h"
#include "items/weapons.h"
#include "motor/motor_system.h"
#include "objects/object_early_movers.h"
#include "units/bipeds.h"
#include "ai/cl_engine.h"
#include "cutscene/cinematics.h"
#include "game/game_time.h"
#include "game/game_time_access.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_controller.h"
#include "main/main.h"
#include "math/matrix_math.h"
#include "units/vehicles.h"
#include "units/unit_control.h"
#include "units/unit_camera.h"
#include "units/unit_definitions.h"
#include "memory/data_types.h"
#include "game/player_masks_types.h"
#include "cache/cache_files.h"
#include "input/input_abstraction.h"
#include "input/input_abstraction_types.h"
#include "game/player_control_constants.h"
#include "interface/user_interface_window_manager.h"
#include "multithreading/threads.h"
#include "game/player_mapping_types.h"
#include "interface/user_interface_utilities.h"
#include "game/campaign_metagame.h"
#include "render/render_objects_static_lighting.h"
#include "simulation/simulation_world_types.h"
#include "game/player_control_types.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "multithreading/thread_tls.h"
#include "cache/restricted_memory_regions_inline.h"
#include "effects/effect_counts.h"
#include "memory/gameplay_tls_globals.h"
#include "cseries/crt_xdk.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "game/player_control_director_types.h"
#include "simulation/simulation_globals.h"
#include "main/main_time_globals.h"
#include "game/aim_assist_control.h"
#include "game/player_information_definition.h"
#include "game/player_types.h"
#include "objects/object_early_movers_tls.h"
#include "animations/animation_manager.h"
#include "items/weapon_definitions.h"
#include "cutscene/cinematic_globals_types.h"
#include "scenario/scenario_game_globals.h"
#include "game/game_time_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header_access.h"
#include "memory/data.h"
#include "interface/user_interface_sound.h"
#include "units/unit_animation.h"
#include "game/director_perspective_types.h"
#include "units/unit_seat_flags.h"
enum { _aim_assist_compute_only_for_target_lead_vector_bit = 0, _aim_assist_compute_target_lead_vector_bit = 1 };
struct s_player_control_aim_assist_angles
{
    float yaw;
    float pitch;
    float scale;
};
// @address 0x1201f48 g_player_control_globals_deterministic
__declspec(thread) s_player_control_globals_deterministic *g_player_control_globals_deterministic;
// @address 0x1201e78 player_control_globals
__declspec(thread) s_player_control_globals *player_control_globals;
// @address 0x8295e0 g_simulation_globals
// @address 0x119cb88 g_controller_globals
// @flags /TP /O2
// @address 0x12a150 ?player_control_get_target_autoaim_level@@YAMJ@Z
// @address 0x12a180 ?player_control_get_zoom_level@@YAFJ@Z

enum e_user_interface_sound_effect;
const float k_radians_per_degree = 0.017453292f;
// @address 0xa9090 ?evaluate_piecewise_linear_function@@YAMFQAMM@Z
// @address 0x228000 ?__tls_set_g_campaing_metagame_allocator@@YAXPAX@Z
// @address 0x243930 ?__tls_set_g_effect_counts_allocator@@YAXPAX@Z

typedef real_vector2d vector2;
typedef real_point3d point3;
typedef s_unit_weapon_set s_weapons;
struct s_player_control_user_offset { long value; };

#if !defined(_XBOX) || defined(__clang__)
struct s_player_control_tap_latch
{
    bool recorded;
    long time;
    long flags;
    unsigned short buttons;
    float primary;
    float secondary;
    long latched_flags;
    unsigned short latched_buttons;
    float latched_primary;
    float latched_secondary;
    float latched_seconds;
};

static s_player_control_tap_latch g_player_control_tap_latches[NUMBEROF(player_control_globals->input_state)];
#endif

static __forceinline s_player_control_output_state *player_control_get_state(long player_index)
{
    return &player_control_globals->output_state[player_index];
}

// @address 0x99438 ?down_frames@c_abstract_button@@QBAEXZ

class c_restricted_memory;

namespace {
static __forceinline long restricted_region_add_player_control_member(const char *name, const char *type,
    unsigned int size, long alignment_bits)
{
    long member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment_bits, __tls_set_g_player_control_globals_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member_index);
    player_control_globals = (s_player_control_globals *)address;
    return member_index;
}
static __forceinline long restricted_region_add_player_control_deterministic_member(const char *name,
    const char *type, unsigned int size, long alignment_bits)
{
    long member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment_bits, __tls_set_g_player_control_globals_deterministic_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_shared_region, member_index);
    g_player_control_globals_deterministic = (s_player_control_globals_deterministic *)address;
    return member_index;
}
}

// @address 0x227870 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z

// @address 0x227948 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_deterministic_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z

// match: 0x222868: inline lets player_control_get_controller_input inline down_frames; out of line r29/r25 shift to r7/r9/r26
#if defined(_XBOX) && !defined(__clang__)
inline unsigned char c_abstract_button::down_frames() const
#else
unsigned char c_abstract_button::down_frames() const
#endif
{
    uint8 frames = 0;
    if (!latched() && access_valid()) {
        frames = m_down_frames;
    }
    return frames;
}

// @address 0x2226b8 ?down_amount@c_abstract_button@@QAAMXZ
inline float c_abstract_button::down_amount()
{
    float amount = 0.0f;
    if (!latched() && access_valid()) {
        amount = m_down_amount;
    }
    return amount;
}

// The March release map folds these empty game-system callbacks into the shared blr at 0x5bec98.
// @address 0x233de8 ?player_control_dispose@@YAXXZ
void player_control_dispose()
{
}

// @address 0x233de8 ?player_control_dispose_from_old_map@@YAXXZ
void player_control_dispose_from_old_map()
{
}

// @address 0xa8850 ?player_control_initialize_for_new_map@@YAXXZ
void player_control_initialize_for_new_map()
{
    player_control_globals->testing_for_action_flags = 0;
    player_control_globals->action_test_flags = 0;
    player_control_globals->inhibit_button_flags = 0;
    player_control_globals->control_flags = 0;
    g_player_control_globals_deterministic->deterministic_action_test_flags = 0;
    for (long input_user_index = 0; input_user_index < 4; input_user_index++) {
        player_control_input_set_unit_index(input_user_index, -1);
        if (input_user_index != -1) {
            s_player_control_globals *globals = player_control_globals;
            s_player_control_output_state *state = &globals->output_state[input_user_index];
            if (!globals->initialized || state->unit_index != -1) {
                state->unit_index = -1;
                player_control_copy_state_from_unit(-1, &state->output);
            }
        }
    }
    player_control_globals->initialized = true;
    player_control_globals->current_input_scale = 1.0f;
    player_control_globals->current_input_scale_target = 1.0f;
    player_control_globals->current_input_scale_time_remaining = 0.0f;
    player_control_globals->player_input_scale_in_progress = false;
    player_control_globals->maximum_down_pitch_allowed = 0.0f;
    player_control_globals->maximum_up_pitch_allowed = 0.0f;
#if !defined(_XBOX) || defined(__clang__)
    memset(g_player_control_tap_latches, 0, sizeof(g_player_control_tap_latches));
#endif
}

float evaluate_piecewise_linear_function(short sample_count, float samples[], float input)
{
  bool input_is_negative = input < k_real_zero;
  long last_sample_index = sample_count - 1;
  float sample_position = MIN(MAX(fabsf(input) * (float)last_sample_index, k_real_zero), (float)sample_count - k_real_one);
  short sample_index = (short)sample_position;
  sample_index = MIN(MAX(sample_index, 0), last_sample_index);
  short next_sample_index = MIN(sample_index + 1, last_sample_index);
  float value = samples[sample_index] + (samples[next_sample_index] - samples[sample_index]) * (sample_position - (float)sample_index);
  if (input_is_negative)
    value = -value;
  return value;
}

float player_control_get_target_autoaim_level(long output_user_index)
{
    return MAX(player_control_get_state(output_user_index)->output.aim_assist_targeting.primary_autoaim_level,
               player_control_get_state(output_user_index)->output.aim_assist_targeting.secondary_autoaim_level);
}

short player_control_get_zoom_level(long output_user_index)
{
    short zoom_level = -1;
    if (output_user_index != -1) {
        s_player_control_output_state *state = player_control_get_state(output_user_index);
        zoom_level = state->output.desired_zoom_level;
    }
    return zoom_level;
}

void __tls_set_g_player_control_globals_allocator(void *new_address);
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x227870: without this the add_member call drops the li r7,0 that materializes the known-zero alignment_bits
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_add_player_control_member(name, type, size, alignment_bits);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_deterministic_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x227948: without this the deterministic add_member call drops the li r7,0 materializing alignment_bits
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_add_player_control_deterministic_member(name, type, size, alignment_bits);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

void __tls_set_g_campaing_metagame_allocator(void *allocator)
{
    g_campaign_metagame_runtime_globals = (s_campaign_metagame_runtime_globals *)allocator;
}

// @address 0x1201f30 g_effect_counts
void __tls_set_g_effect_counts_allocator(void *new_address)
{
    g_effect_counts = (s_effect_counts *)new_address;
}

extern "C" {
// @address 0x3e91c k_player_control_globals_allocation_name
// @address 0x3e934 k_player_control_deterministic_allocation_name
// @rdata 0x8203e91c..0x8203e95c
const char k_player_control_globals_allocation_name[24] = "player control globals";
const char k_player_control_deterministic_allocation_name[40] = "player control globals deterministic";
}
// @rdata-end
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z

// @address 0x222730 ?player_control_initialize@@YAXXZ
void player_control_initialize()
{
    player_control_globals = (s_player_control_globals *)g_player_control_globals_allocator.reserve_memory(k_player_control_globals_allocation_name,
        0,
        1420,
        0);
    g_player_control_globals_deterministic =
        (s_player_control_globals_deterministic *)
        g_player_control_globals_deterministic_allocator.reserve_memory(k_player_control_deterministic_allocation_name,
            0,
            4,
            0);
    player_control_globals->initialized = false;
    player_control_globals->current_input_scale = 1.0f;
    player_control_globals->current_input_scale_target = 1.0f;
    player_control_globals->current_input_scale_time_remaining = 0.0f;
    player_control_globals->player_input_scale_in_progress = false;
    player_control_globals->maximum_down_pitch_allowed = 0.0f;
    player_control_globals->maximum_up_pitch_allowed = 0.0f;
}

// @address 0x2227e8 player_control_machinima_available
extern "C" bool player_control_machinima_available(void)
{
    return game_in_progress_inline() && game_globals->options.game_mode != _game_mode_ui_shell && game_globals->options.game_network_type != _game_network_type_xbox_live;
}

struct s_input_abstraction_globals;

// @address 0x225af0 player_control_update_machinima
extern "C" void player_control_update_machinima(void)
{
    int mapped_user_index;
    s_game_input_state *user_button_state;
    unsigned char first_modifier_slot;
    unsigned char first_modifier_reload;
    c_abstract_button *first_modifier_button;
    signed char button_locked_by;
    unsigned char second_modifier_slot;
    unsigned char second_modifier_reload;
    unsigned char first_toggle_slot;
    unsigned char first_toggle_reload;
    s_player_control_globals *first_toggle_globals;
    unsigned char second_toggle_slot;
    unsigned char second_toggle_reload;
    s_player_control_globals *second_toggle_globals;
    unsigned char debug_controls_ready;
    unsigned char button_access_allowed;
    unsigned char modifier_down_frames;
    int debug_controller_index;
    debug_controls_ready = !((((unsigned char)player_control_machinima_available()) == 0)) &&
        (((unsigned int)player_control_globals->machinima_camera_enabled != 0));
    if ((((unsigned char)debug_controls_ready) != 0))
    {
        debug_controller_index = 0;
        do
        {
            mapped_user_index = controller_index_from_user_index(debug_controller_index);
            if (((unsigned int)mapped_user_index > 3))
                continue;
            user_button_state = &input_abstraction_globals.input_state[mapped_user_index];
            if ((user_button_state == 0))
                continue;
            first_modifier_slot = user_button_state->button_remap[_button_crouch];
            modifier_down_frames = 0;
            user_button_state->abstract_gamepad_buttons[first_modifier_slot].m_button_accessor_index = _button_crouch;
            first_modifier_reload = user_button_state->button_remap[_button_crouch];
            first_modifier_button = &user_button_state->abstract_gamepad_buttons[first_modifier_reload];
            if (((unsigned int)(first_modifier_button->m_flags & FLAG(c_abstract_button::_abstract_button_latch_bit)) == 0))
            {
                button_locked_by = first_modifier_button->m_button_locked_index;
                button_access_allowed = !(!((button_locked_by == -1)) && ((button_locked_by != first_modifier_button->m_button_accessor_index)));
                if ((((unsigned char)button_access_allowed) != 0))
                    modifier_down_frames = first_modifier_button->m_down_frames;
            }
            if ((((unsigned char)modifier_down_frames) == 0))
                continue;
            second_modifier_slot = user_button_state->button_remap[_button_scope_zoom];
            user_button_state->abstract_gamepad_buttons[second_modifier_slot].m_button_accessor_index = _button_scope_zoom;
            second_modifier_reload = user_button_state->button_remap[_button_scope_zoom];
            if ((((unsigned char)((c_abstract_button *)&user_button_state->abstract_gamepad_buttons[second_modifier_reload])
                         ->down_frames()) == 0))
                continue;
            first_toggle_slot = user_button_state->button_remap[_button_machinima_camera_control_toggle];
            user_button_state->abstract_gamepad_buttons[first_toggle_slot].m_button_accessor_index = _button_machinima_camera_control_toggle;
            first_toggle_reload = user_button_state->button_remap[_button_machinima_camera_control_toggle];
            if ((((unsigned char)((c_abstract_button *)&user_button_state->abstract_gamepad_buttons[first_toggle_reload])
                         ->down_frames()) == 1))
            {
                first_toggle_globals = player_control_globals;
                first_toggle_globals->machinima_camera_old_controls = (first_toggle_globals->machinima_camera_old_controls == 0);
                ::user_interface_play_sound(_ui_global_sound_effect_button_x, -1);
            }
            second_toggle_slot = user_button_state->button_remap[_button_machinima_camera_debug_toggle];
            user_button_state->abstract_gamepad_buttons[second_toggle_slot].m_button_accessor_index = _button_machinima_camera_debug_toggle;
            second_toggle_reload = user_button_state->button_remap[_button_machinima_camera_debug_toggle];
            if ((((unsigned char)((c_abstract_button *)&user_button_state->abstract_gamepad_buttons[second_toggle_reload])
                         ->down_frames()) != 1))
                continue;
            second_toggle_globals = player_control_globals;
            second_toggle_globals->machinima_camera_debug = (second_toggle_globals->machinima_camera_debug == 0);
            ::user_interface_play_sound(_ui_global_sound_effect_button_x, -1);
        } while (++debug_controller_index < 4);
    }
}


// @address 0x225d18 player_control_get_machinima_camera_use_old_controls
extern "C" bool player_control_get_machinima_camera_use_old_controls(void)
{
    return player_control_machinima_available() && player_control_globals->machinima_camera_enabled &&
        player_control_globals->machinima_camera_old_controls;
}

// @address 0x227910 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_allocator>::allocate(unsigned int size,
    const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x2279e8 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_deterministic_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_deterministic_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x227a00 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_deterministic_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_deterministic_allocator>::deallocate(void *address)
{
    g_player_control_globals_deterministic = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// @address 0x229ef0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_campaing_metagame_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_campaing_metagame_allocator>::deallocate(void *address)
{
    int value = m_member_index;
    g_campaign_metagame_runtime_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

// @address 0xb1750 ?player_action_clear@@YAXPAUplayer_action@@@Z

// @address 0x225d78 player_control_input_set_unit_index
extern "C" void player_control_input_set_unit_index(long input_user_index, long unit_index)
{
    if (input_user_index != -1) {
        s_player_control_globals *globals = player_control_globals;
        s_player_control_input_state *user = &globals->input_state[input_user_index];
        if (!globals->initialized || user->unit_index != unit_index) {
            memset(user, 0, sizeof(*user));
            user->unit_index = unit_index;
            player_control_state_clear(&user->state);
            user->pitch_maximum = 1.4922565f;
            user->last_local_physics_object_index = -1;
            user->pitch_minimum = -1.4922565f;
            player_control_copy_state_from_unit(user->unit_index, &user->state);
        }
    }
}

// @address 0x225e18 ?player_control_set_external_action@@YAXJPBUplayer_action@@@Z
void player_control_set_external_action(long output_user_index, const player_action *action)
{
    s_player_control_state *state = &player_control_get_state(output_user_index)->output;
    state->desired_angles = action->desired_facing_angles;
    state->action_flags = action->action_flags;
    state->control_flags = action->control_flags;
    state->desired_weapon_set = action->desired_weapon_set;
    state->desired_grenade_index = action->desired_grenade_index;
    state->desired_zoom_level = action->desired_zoom_level;
    state->throttle = action->throttle;
    state->primary_trigger = action->primary_trigger;
    state->secondary_trigger = action->secondary_trigger;
    state->action_context = action->action_context;
    state->map_editor_data.rotation_valid = action->map_editor_data.rotation_valid;
    state->map_editor_data.rotation_yaw_pitch = action->map_editor_data.rotation_yaw_pitch;
    state->map_editor_data.flags = action->map_editor_data.flags;
    memcpy(&state->aim_assist_targeting, &action->aim_assist_data, sizeof(state->aim_assist_targeting));
}

#define PLAYER_CONTROL_TEST_BIT(flags, bit) (((flags) >> (bit)) & 1)
static __forceinline void player_control_flags_set(unsigned long *flags, long bit, bool enable)
{
    if (enable)
        *flags |= (1 << bit);
    else
        *flags &= ~(1 << bit);
}

// @address 0x226a28 player_control_action_test_input
extern "C" void player_control_action_test_input(s_game_input_state *input_state, s_player_control_input *input)
{
    if (input->player_action_flags & (1 << _player_action_primary_initiate_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_action_bit);
    if (input->unit_control_flags & (1 << _unit_control_jump_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_jump_bit);
    if (input->unit_control_flags & (1 << _unit_control_throw_grenade_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_grenade_trigger_bit);
    if (input->unit_control_flags & (1 << _unit_control_vision_mode_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_vision_trigger_bit);
    if (input->unit_control_flags & (1 << _unit_control_melee_attack_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_melee_bit);
    if (input->player_control_flags & (1 << _player_control_accept_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_accept_bit);
    if (input->player_control_flags & (1 << _player_control_cancel_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_cancel_bit);
    if (input->player_control_flags & (1 << _player_control_zoom_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_zoom_bit);
    if (input->player_control_flags & (1 << _player_control_rotate_weapons_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_rotate_weapons_bit);
    if (input->player_control_flags & (1 << _player_control_rotate_grenades_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_rotate_grenades_bit);
    if (input->player_action_flags & (1 << _player_action_skip_cinematic_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_cinematic_skip_bit);
    if (input->player_action_flags & (1 << _player_action_dismiss_ui_bit))
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_dismiss_ui_bit);
    if (input->primary_trigger > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_primary_trigger_bit);
    if (input_state->get_button(11).get_down_frames())
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_start_bit);
    if (input_state->get_button(12).get_down_frames())
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_back_bit);
    if (input->facing_delta.pitch > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_look_positive_pitch_bit);
    else if (input->facing_delta.pitch < 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_look_negative_pitch_bit);
    if (input->facing_delta.yaw > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_look_positive_yaw_bit);
    else if (input->facing_delta.yaw < 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_look_negative_yaw_bit);
    if (input->throttle.i > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_move_forward_bit);
    else if (input->throttle.i < 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_move_backward_bit);
    if (input->throttle.j > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_move_right_bit);
    else if (input->throttle.j < 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_move_left_bit);
    if (input->lookstick_pitch > 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_lookstick_forward_bit);
    else if (input->lookstick_pitch < 0.0f)
        player_control_globals->action_test_flags |= FLAG(_player_control_action_test_lookstick_backward_bit);
    s_player_control_globals *globals = player_control_globals;
    if (flag_test((unsigned long)globals->testing_for_action_flags, (long)_player_control_action_test_action_bit)) {
        input->player_action_flags = (input->player_action_flags & 0xfff1) | FLAG(_player_action_primary_release_bit);
    } else if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_action_bit)) {
        player_control_flags_set(&globals->inhibit_button_flags, _player_control_action_test_action_bit, flag_test((unsigned long)input->player_action_flags, (long)_player_action_primary_initiate_bit));
        input->player_action_flags = (input->player_action_flags & 0xfff1) | FLAG(_player_action_primary_release_bit);
    }
    if (flag_test((unsigned long)globals->testing_for_action_flags, (long)_player_control_action_test_accept_bit)) {
        input->player_control_flags &= ~FLAG(_player_control_accept_bit);
    } else if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_accept_bit)) {
        player_control_flags_set(&globals->inhibit_button_flags, _player_control_action_test_accept_bit, flag_test((unsigned long)input->player_control_flags, (long)_player_control_accept_bit));
        input->player_control_flags &= ~FLAG(_player_control_accept_bit);
    }
    if (flag_test((unsigned long)globals->testing_for_action_flags, (long)_player_control_action_test_cancel_bit)) {
        input->player_control_flags &= ~FLAG(_player_control_cancel_bit);
    } else if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_cancel_bit)) {
        player_control_flags_set(&globals->inhibit_button_flags, _player_control_action_test_cancel_bit, flag_test((unsigned long)input->player_control_flags, (long)_player_control_cancel_bit));
        input->player_control_flags &= ~FLAG(_player_control_cancel_bit);
    }
    if (flag_test((unsigned long)globals->action_test_flags, (long)_player_control_action_test_look_up_training_bit))
        input->facing_delta.pitch = (float)fabs(input->facing_delta.pitch);
    else if (flag_test((unsigned long)globals->action_test_flags, (long)_player_control_action_test_look_down_training_bit))
        input->facing_delta.pitch = -(float)fabs(input->facing_delta.pitch);
    if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_look_positive_yaw_bit))
        input->facing_delta.yaw = input->facing_delta.yaw > 0.0f ? 0.0f : input->facing_delta.yaw;
    if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_look_negative_yaw_bit))
        input->facing_delta.yaw = input->facing_delta.yaw > 0.0f ? input->facing_delta.yaw : 0.0f;
    if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_look_positive_pitch_bit))
        input->facing_delta.pitch = input->facing_delta.pitch > 0.0f ? 0.0f : input->facing_delta.pitch;
    if (flag_test((unsigned long)globals->inhibit_button_flags, (long)_player_control_action_test_look_negative_pitch_bit))
        input->facing_delta.pitch = input->facing_delta.pitch > 0.0f ? input->facing_delta.pitch : 0.0f;
}

static __forceinline long player_control_first_active_input_user()
{
    long result = -1;
    for (long user_index = 0; user_index < 4; user_index++) {
        if (player_mapping_globals->input_user_player_mapping[user_index] != -1) {
            result = user_index;
            break;
        }
    }
    return result;
}

// @address 0x227098 player0_get_looking_pitch
extern "C" float player0_get_looking_pitch(void)
{
    long input_user_index = player_control_first_active_input_user();
    float pitch = 0.0f;
    if (input_user_index != -1)
        pitch = player_control_globals->input_state[input_user_index].state.desired_angles.pitch;
    return pitch;
}

struct cache_file_tag_instance;
// @address 0xb9328 ?vehicle_get_type@@YA?AW4e_vehicle_type@@J@Z
namespace {
static __forceinline bool player_control_object_is_vehicle(long object_index)
{
    unit_datum *object = ((unit_datum *)object_get(object_index));
    return ((1 << object->object.object_identifier.m_type) & _object_mask_vehicle) != 0;
}
}
// @address 0x227228 ?user_currently_piloting_aircraft@@YA_NJ@Z
bool user_currently_piloting_aircraft(long input_user_index)
{
    bool piloting_aircraft = false;
    long unit_index = player_control_globals->input_state[input_user_index].unit_index;
    if (unit_index != -1) {
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit_non_giant);
        if (unit->object.parent_object_index != -1 &&
            unit->unit.parent_seat_index != -1 &&
            player_control_object_is_vehicle(unit->object.parent_object_index)) {
            long vehicle_index = ((unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit_non_giant))->object.parent_object_index;
            short seat_index = unit->unit.parent_seat_index;
            if (((1 << vehicle_get_type(vehicle_index)) & (FLAG(_vehicle_type_human_plane) | FLAG(_vehicle_type_alien_fighter) | FLAG(_vehicle_type_vtol))) != 0) {
                unit_datum *vehicle = (unit_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
                unit_definition *definition =
                    (unit_definition *)tag_get(0, vehicle->object.definition_index);
                if (definition->seats.begin()[seat_index].is_driver_seat())
                    piloting_aircraft = true;
            }
        }
    }
    return piloting_aircraft;
}

// @address 0x227400 player_control_scale_all_input
extern "C" void player_control_scale_all_input(float target_scale, float transition_seconds)
{
    s_player_control_globals *globals;
    target_scale = MIN(MAX(target_scale, 0.0f), 1.0f);
    globals = player_control_globals;
    globals->current_input_scale_target = target_scale;
    if (transition_seconds > 0.0f) {
        transition_seconds = MIN(MAX(transition_seconds, k_real_epsilon), 60.0f);
        globals->current_input_scale_time_remaining = transition_seconds;
        globals->player_input_scale_in_progress = true;
    } else {
        float &current = globals->current_input_scale;
        float &time = globals->current_input_scale_time_remaining;
        current = target_scale;
        time = 0.0f;
        globals->player_input_scale_in_progress = fabsf(target_scale - 1.0f) >= k_real_epsilon;
    }
}

static __forceinline float player_control_clamp_angle(float angle)
{
    return MIN(MAX(angle, k_real_epsilon), 5000.0f);
}
// @address 0x2274c8 player_control_lock_gaze
extern "C" void player_control_lock_gaze(long input_user_index, long point_ref, float max_velocity)
{
    s_player_control_input_state *user = &player_control_globals->input_state[input_user_index];
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    if (point_ref != -1 && point_ref_get_position_and_orientation(point_ref, &position, &forward, &up)) {
        max_velocity = player_control_clamp_angle(max_velocity);
        user->gaze_max_velocity = max_velocity * k_radians_per_degree;
        user->gaze_at_point = 1;
        user->gaze_target = position;
    }
}

static __forceinline void player_control_aim_assist_clear(s_aim_assist_targeting_result *result)
{
    memset(result, 0, sizeof(*result));
    result->object_index = -1;
    result->model_target_index = -1;
    result->player_index = -1;
}

// @address 0x2275a8 player_control_state_clear
extern "C" void player_control_state_clear(s_player_control_state *action)
{
    memset(action, 0, sizeof(*action));
    action->desired_weapon_set.set_identifier = -1;
    action->desired_weapon_set.weapon_indices[0] = -1;
    action->desired_weapon_set.weapon_indices[1] = -1;
    action->desired_grenade_index = -1;
    action->desired_zoom_level = -1;
    player_control_aim_assist_clear(&action->aim_assist_targeting);
    memset(&action->action_context, 0, sizeof(action->action_context));
    memset(&action->action_context.interaction, 0, sizeof(action->action_context.interaction));
    action->action_context.interaction.object_index = -1;
    action->action_context.melee_target_unit_index = -1;
}

// @address 0x227640 player_control_state_build_action
extern "C" void player_control_state_build_action(const s_player_control_state *state, player_action *action)
{
    player_action_clear(action);
    action->desired_facing_angles = state->desired_angles;
    action->throttle = state->throttle;
    action->action_flags = state->action_flags;
    action->control_flags = state->control_flags;
    action->desired_weapon_set = state->desired_weapon_set;
    action->desired_grenade_index = state->desired_grenade_index;
    action->desired_zoom_level = state->desired_zoom_level;
    action->primary_trigger = state->primary_trigger;
    action->secondary_trigger = state->secondary_trigger;
    action->action_context = state->action_context;
    action->map_editor_data.rotation_valid = state->map_editor_data.rotation_valid;
    action->map_editor_data.rotation_yaw_pitch = state->map_editor_data.rotation_yaw_pitch;
    action->map_editor_data.flags = state->map_editor_data.flags;
    memcpy(&action->aim_assist_data, &state->aim_assist_targeting, sizeof(action->aim_assist_data));
}

struct s_data_array;
union real_euler_angles2d;
union real_vector3d;
// @address 0xd18b8 ?euler_angles2d_from_vector3d@@YAPATreal_euler_angles2d@@PAT1@PBTreal_vector3d@@@Z

// @address 0x227750 player_control_copy_state_from_unit
extern "C" void player_control_copy_state_from_unit(long unit_index, s_player_control_state *action)
{
    player_control_state_clear(action);
    if (unit_index == -1)
        return;
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    euler_angles2d_from_vector3d(&action->desired_angles, &unit->unit.desired_aiming_vector);
    if (action->desired_angles.yaw < 0.0f)
        action->desired_angles.yaw = action->desired_angles.yaw + 6.2831855f;
    action->desired_weapon_set = unit->unit.desired_weapon_set;
    action->desired_grenade_index = unit->unit.desired_grenade_index;
    action->desired_zoom_level = unit->unit.desired_zoom_level;
}

// @address 0x227800 player_control_propagate_output
extern "C" void player_control_propagate_output(long input_user_index)
{
    s_player_control_input_state *user = &player_control_globals->input_state[input_user_index];
    if (user->unit_index != -1) {
        for (long i = 0; i < 4; i++) {
            s_player_control_output_state *state = &player_control_globals->output_state[i];
            if (state->unit_index == user->unit_index)
                memcpy(&state->output, &user->state, sizeof(user->state));
        }
    }
}

// @address 0x227928 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_control_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_control_globals_allocator>::deallocate(void *address)
{
    int value = m_member_index;
    player_control_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

class c_window_manager;

// @address 0x227330 process_user_interface_input
extern "C" bool process_user_interface_input(e_controller_index input_controller_index, s_player_control_input *optional_input)
{
    c_gui_screen_scoreboard *scoreboard = c_gui_screen_scoreboard::get_scoreboard_screen(input_controller_index);
    bool suppress = scoreboard && gui_screen_scoreboard_get_is_interactive(scoreboard);
    if (suppress && optional_input)
    {
        optional_input->primary_trigger = 0.0f;
        optional_input->secondary_trigger = 0.0f;
        memset(&optional_input->facing_delta, 0, sizeof(optional_input->facing_delta));
        optional_input->lookstick_pitch = 0.0f;
        optional_input->player_control_flags = 0;
        optional_input->player_action_flags = 0;
        optional_input->unit_control_flags &= (FLAG(_unit_control_crouch_modifier_bit) | FLAG(_unit_control_walk_bit));
        long *actions = optional_input->suppressed_actions;
        for (long index = 0; index < 9; ++index)
            actions[index] = 0;
        actions[1] = -1;
        actions[2] = -1;
        actions[0] = -1;
    }
    return window_manager_controller_input_should_be_suppressed(&g_window_manager, input_controller_index);
}

// 0x214700: true when anything (director, scoreboard, ui, player control globals, cinematics) blocks this user's input

struct s_game_input_state;
// @address 0x2250c0 player_control_compute_input_inhibition
extern "C" unsigned char player_control_compute_input_inhibition(
    long user_index, e_controller_index controller_index, s_game_input_state *optional_input_state, s_player_control_input *optional_input)
{
    unsigned char inhibited = tls_director_globals()->directors[user_index].get_director()->inhibits_input();
    inhibited |= process_user_interface_input(controller_index, optional_input);
    inhibited |= main_events_pending();
    bool globals_inhibited = false;
    s_campaign_metagame_runtime_globals *globals = g_campaign_metagame_runtime_globals;
    if (globals)
    {
        long flags = globals->flags;
        if ((flags & (1 << s_campaign_metagame_runtime_globals::_initialized_bit)) != 0)
            globals_inhibited = (flags & (1 << s_campaign_metagame_runtime_globals::_postgame_in_progress_bit)) != 0;
    }
    return players_globals->reading_terminal | globals_inhibited | inhibited;
}

static __forceinline long player_index_from_user_index_inline(long user_index)
{
    long player_index = -1;
    if (user_index != -1)
        player_index = player_mapping_globals->input_user_player_mapping[user_index];
    return player_index;
}
static __forceinline void player_control_simulation_process_input(unsigned long mask, const player_action *actions, unsigned long flags)
{
    if (!g_simulation_globals.simulation_aborted && g_simulation_globals.world->exists())
    {
#if !defined(_XBOX) || defined(__clang__)
        if (mask) simulation_netstats_input_submit();
#endif
        g_simulation_globals.world->process_input(mask, actions, flags);
    }
}
static __forceinline void player_control_main_time_mark_input_collection_time()
{
    __int64 milliseconds = GetTickCount();
    milliseconds |= g_main_time_globals->last_milliseconds & 0xffffffff00000000ui64;
    if (milliseconds < g_main_time_globals->last_milliseconds)
        milliseconds += 1i64 << 32;
    g_main_time_globals->last_input_timestamp = milliseconds;
}

// ---- player_control_get_controller_input ----
#define PLAYER_CONTROL_SET_FLAG(flags, bit, value) ((value) ? ((flags) |= (1 << (bit))) : ((flags) &= ~(1 << (bit))))

static __forceinline unit_seat *player_control_unit_seat_get(const unit_datum *unit)
{
    unit_datum *parent = ((unit_datum *)object_get(unit->object.parent_object_index));
    unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
    return &definition->seats.begin()[unit->unit.parent_seat_index];
}

static __forceinline long player_control_unit_get_current_primary_weapon(unit_datum *unit)
{
    long result = -1;
    if (unit->unit.current_weapon_indices[_unit_weapon_set_primary] != -1)
        result = unit->unit.weapon_object_indices[unit->unit.current_weapon_indices[_unit_weapon_set_primary]];
    return result;
}

static __forceinline long player_control_unit_get_primary_weapon(const long &unit_index)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    return unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_indices[_unit_weapon_set_primary]);
}

static __forceinline bool player_control_object_is_biped(long object_index)
{
    s_object_header *header = object_header_get(object_index);
    long type_mask = 1;
    return ((1 << header->object_type) & type_mask) != 0;
}

static __forceinline bool player_control_unit_is_dual_wielding(unit_datum *unit)
{
    bool result = false;
    if (unit->unit.current_weapon_indices[_unit_weapon_set_primary] != -1 && unit->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
        result = true;
    return result;
}

static __forceinline bool player_control_unit_is_hard_pinging(unit_datum *unit)
{
    bool result = false;
    c_animation_manager *animation = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
    if (flag_test((unsigned long)animation->m_flags, (long)_animation_manager_valid_goals_underway) && animation->m_goal_settings.state == _string_id_global__h_ping)
        result = true;
    return result;
}

static __forceinline bool player_control_object_get_early_mover_transform(long object_index, real_matrix4x3 *transform)
{
    long mover_index = object_early_mover_local_space_index(object_index);
    bool result = false;
    if (mover_index != -1 && g_object_early_movers_globals->meta[mover_index].valid_frame_transform)
    {
        memcpy(transform, &g_object_early_movers_globals->meta[mover_index].frame_transform, sizeof(*transform));
        result = true;
    }
    return result;
}

static __forceinline bool player_control_look_allowed()
{
    bool input_enabled = !PLAYER_CONTROL_TEST_BIT(player_control_globals->control_flags, _player_control_camera_off_bit);
    return input_enabled && !game_time_get_paused();
}

static __forceinline long object_get_ultimate_parent_unchecked_inline(long object_index)
{
    long ultimate_parent_index;
    do
    {
        unit_datum *object = ((unit_datum *)object_get(object_index));
        ultimate_parent_index = object_index;
        object_index = object->object.parent_object_index;
    }
    while (object_index != -1);
    return ultimate_parent_index;
}

static __forceinline bool player_control_unit_is_airborne(long unit_index)
{
    if (unit_index != -1)
    {
        if (player_control_object_is_biped(unit_index))
        {
            if (motor_system_in_airborne_state(unit_index))
                return true;
        }
    }
    return false;
}

static inline s_player_control_user_offset player_control_get_input_user_offset(long input_user_index)
{
    s_player_control_user_offset offset;
    offset.value = input_user_index * sizeof(s_player_control_input_state);
    return offset;
}

static __forceinline s_player_control_input_state *player_control_get_input_user_state(long input_user_index)
{
    ASSERT(input_user_index >= 0 && input_user_index < 4);
    s_player_control_user_offset user_offset = player_control_get_input_user_offset(input_user_index);
    return (s_player_control_input_state *)((char *)((s_player_control_globals *)player_control_globals)->input_state + user_offset.value);
}

#if !defined(_XBOX) || defined(__clang__)
// GAME-CHANGES "Keyboard and mouse": an action read as both devices press it (input_abstraction_keyboard.h); the
// console reads the controller's button alone (#else)
typedef c_input_action player_control_action;

// Where the player is, as the keyboard's bindings ask (kbm_bindings.h: PORT_KBM_CONTEXT_*): dual wielding, in a
// vehicle's seat with or without a weapon in hand (what a tap of the action button does there: reload, or leave the
// seat; players.cpp player_submit_actions), or on foot.
unsigned player_control_keyboard_context(long unit_index)
{
    if (unit_index == -1)
        return PORT_KBM_CONTEXT_FOOT;
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    if (player_control_unit_is_dual_wielding(unit))
        return PORT_KBM_CONTEXT_DUAL;
    if (unit->unit.parent_seat_index != -1 && unit->object.parent_object_index != -1)
        return player_control_unit_get_current_primary_weapon(unit) != -1 ? PORT_KBM_CONTEXT_SEAT_ARMED
                                                                          : PORT_KBM_CONTEXT_SEAT;
    return PORT_KBM_CONTEXT_FOOT;
}

// The trigger action `trigger` (_button_fire_primary: the right hand's, or the left's) of a player whose
// controller's triggers the Southpaw preset swaps (`swap_triggers`, dual wielding): the controller's other trigger, but
// the keyboard's own binding (Fire, Fire Left), which no button preset changes. Dual wielding with Dual Wield Buttons
// By Hand (port_input_dual_wield_by_hand), the keyboard's are swapped instead: Fire (left click) the left hand's.
static player_control_action player_control_trigger(c_input_actions &actions, bool swap_triggers, long trigger)
{
    const long other = trigger == _button_fire_primary ? _button_fire_secondary : _button_fire_primary;
    return actions.get_button(swap_triggers ? other : trigger, actions.keyboard_triggers_swapped() ? other : trigger);
}
#else
typedef c_abstract_button &player_control_action;

static player_control_action player_control_trigger(s_game_input_state *actions, bool swap_triggers, long trigger)
{
    const long other = trigger == _button_fire_primary ? _button_fire_secondary : _button_fire_primary;
    return actions->get_button(swap_triggers ? other : trigger);
}
#endif

#if !defined(_XBOX) || defined(__clang__)
// GAME-CHANGES "Controller aiming" (port_input_modern_aiming): the turn rates of a look stick read the Modern way
// (input_abstraction_modern_look: one direction, one distance). Halo 3 itself runs each axis through the response
// curve and the turn acceleration on its own, after stretching the stick to a square and boosting the diagonals:
// the view pulls towards the axes, and a diagonal reaches the acceleration long before the stick is pushed over.
// Here the curve takes how far the stick is pushed and the turn keeps the stick's direction, and one clock runs
// the acceleration of both axes while the stick is pushed past the threshold, whichever way it points. Straight
// left, right, up and down at full deflection turn exactly as fast, and accelerate exactly as, the original.
static bool player_control_modern_look_rates(e_controller_index controller_index, bool aircraft,
    const s_game_globals_player_control *constants, s_player_control_input_state *state, float yaw_speed, float pitch_speed,
    float world_seconds_elapsed, float *yaw_rate, float *pitch_rate)
{
    float yaw, pitch;
    if (!input_abstraction_modern_look(controller_index, aircraft, &yaw, &pitch))
        return false;
    float amount = sqrtf(yaw * yaw + pitch * pitch);
    amount = PIN(amount, 0.0f, 1.0f);
    float rate = 0.0f;
    if (amount > 0.0f)
        rate = evaluate_piecewise_linear_function((short)constants->look_function.count,
            (float *)constants->look_function.address, amount) / amount;
    *yaw_rate = yaw * rate * yaw_speed;
    *pitch_rate = pitch * rate * pitch_speed;
    if (amount >= constants->look_pegging_threshold && constants->look_yaw_acceleration_time > 0.0f &&
        constants->look_pitch_acceleration_time > 0.0f)
    {
        float yaw_t = state->look_yaw_acceleration_time / constants->look_yaw_acceleration_time;
        float pitch_t = state->look_yaw_acceleration_time / constants->look_pitch_acceleration_time;
        *yaw_rate *= 1.0f + PIN(yaw_t, 0.0f, 1.0f) * (constants->look_yaw_acceleration_scale - 1.0f);
        *pitch_rate *= 1.0f + PIN(pitch_t, 0.0f, 1.0f) * (constants->look_pitch_acceleration_scale - 1.0f);
        state->look_yaw_acceleration_time += world_seconds_elapsed;
    }
    else
    {
        state->look_yaw_acceleration_time = 0.0f;
    }
    state->look_pitch_acceleration_time = state->look_yaw_acceleration_time;
    return true;
}
#endif

// @address 0x222868 ?player_control_get_controller_input@@YAXJW4e_controller_index@@MMPAPAUs_game_input_state@@PAUs_player_control_input@@@Z
void player_control_get_controller_input(long input_user_index, e_controller_index input_controller_index, float world_seconds_elapsed,
    float game_seconds_elapsed, s_game_input_state **out_input_state, s_player_control_input *input)
{
    s_game_globals *const &game_globals = scenario_get_game_globals();
    s_game_globals_player_control *constants = game_globals->player_control.begin();
    s_player_control_input_state *state = player_control_get_input_user_state(input_user_index);
    long player_index = -1;
    if (input_user_index != -1)
        player_index = player_mapping_globals->input_user_player_mapping[input_user_index];
    s_game_input_state *input_state = NULL;
    bool input_state_valid = false;

    memset(input, 0, sizeof(*input));
    player_control_aim_assist_clear(&input->aim_assist_targeting);

    if (input_controller_index >= 0 && input_controller_index < k_number_of_controllers)
    {
        input_state = &input_abstraction_globals.input_state[input_controller_index];
        *out_input_state = input_state;
        input_state_valid = true;
    }
    if (!input_state_valid)
        return;
#if !defined(_XBOX) || defined(__clang__)
    // GAME-CHANGES "Keyboard and mouse": each game action as the controller's button preset and the keyboard's own
    // bindings press it
    c_input_actions actions(input_controller_index, input_state);
    if (input_controller_index == _controller0)
        port_input_keyboard_report_zoom(state->unit_index != -1 && state->state.desired_zoom_level >= 0);
#else
    s_game_input_state *actions = input_state;
#endif

    bool crouch_lock_enabled = g_controller_globals.controller[input_controller_index].get_player_profile_interface()->get_controller_crouch_lock_enabled();

    bool look_override = false;
    if (player_index != -1)
        look_override = datum_get<player_datum>(player_data, player_index)->player_locked_for_manipulation;
    if (look_override)
    {
        state->state.map_editor_data.rotation_valid = true;
        state->state.map_editor_data.rotation_yaw_pitch.i = input_state->look.i;
        state->state.map_editor_data.rotation_yaw_pitch.j = input_state->look.j;
#if !defined(_XBOX) || defined(__clang__)
        input_abstraction_editor_mouse(input_controller_index, world_seconds_elapsed, &state->state.map_editor_data.rotation_yaw_pitch.i, &state->state.map_editor_data.rotation_yaw_pitch.j);
#endif
    }
    else
    {
        state->state.map_editor_data.rotation_valid = false;
    }

    if (actions->get_button(_button_lift_editor).down_frames())
        input->player_control_flags |= FLAG(_player_control_lift_bit);
    else
        input->player_control_flags &= ~FLAG(_player_control_lift_bit);
    if (actions->get_button(_button_drop_editor).down_frames())
        input->player_control_flags |= FLAG(_player_control_drop_bit);
    else
        input->player_control_flags &= ~FLAG(_player_control_drop_bit);

    float yaw_speed = input_abstraction_globals.player_controller_settings[input_controller_index].preferences.yaw_rate * 0.017453292f;
    float pitch_speed = input_abstraction_globals.player_controller_settings[input_controller_index].preferences.pitch_rate * 0.017453292f;
    if (state->unit_index != -1)
    {
        unit_datum *unit = ((unit_datum *)object_get(state->unit_index));
        if (unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1)
        {
            unit_datum *parent = ((unit_datum *)object_get(unit->object.parent_object_index));
            unit_seat *seat =
                &((unit_definition *)tag_get(0, parent->object.definition_index))->seats.begin()[unit->unit.parent_seat_index];
            float t = 0.0f;
            float range = seat->speed_reference_bounds[1] - seat->speed_reference_bounds[0];
            if (range > 0.0f)
            {
                real_vector3d *velocity = &parent->object.translational_velocity;
                float speed = sqrtf(velocity->i * velocity->i + velocity->j * velocity->j + velocity->k * velocity->k);
                t = (speed - seat->speed_reference_bounds[0]) / range;
                t = PIN(t, 0.0f, 1.0f);
            }
            if (seat->speed_exponent != 0.0f)
                t = (float)pow(t, seat->speed_exponent);
            if (seat->yaw_rate_bounds[0] > 0.0f || seat->yaw_rate_bounds[1] > 0.0f)
                yaw_speed = ((seat->yaw_rate_bounds[1] - seat->yaw_rate_bounds[0]) * t + seat->yaw_rate_bounds[0]) * 0.017453292f;
            if (seat->pitch_rate_bounds[0] > 0.0f || seat->pitch_rate_bounds[1] > 0.0f)
                pitch_speed = ((seat->pitch_rate_bounds[1] - seat->pitch_rate_bounds[0]) * t + seat->pitch_rate_bounds[0]) * 0.017453292f;
        }

        float throttling = pitch_speed;
        for (long weapon_slot = 0; weapon_slot < 2; weapon_slot++)
        {
            unit_datum *unit = ((unit_datum *)object_get(state->unit_index));
            signed char weapon = unit->unit.current_weapon_indices[weapon_slot];
            if (weapon != -1 && unit->unit.weapon_object_indices[weapon] != -1)
            {
                float weapon_throttling = weapon_get_pitch_throttling(unit->unit.weapon_object_indices[weapon]);
                if (throttling > weapon_throttling)
                    throttling = weapon_throttling;
            }
        }
        if (pitch_speed > throttling)
            pitch_speed = throttling;
        if (yaw_speed > throttling * 2.0f)
            yaw_speed = throttling * 2.0f;
    }

    input->throttle.i = input_state->throttle.i;
    input->throttle.j = input_state->throttle.j;
    if (state->unit_index != -1)
    {
        long weapon_index = player_control_unit_get_current_primary_weapon(((unit_datum *)object_get(state->unit_index)));
        if (weapon_index != -1)
        {
            input->throttle.i = (1.0f - weapon_compute_movement_penalty(weapon_index, true, state->state.desired_zoom_level != -1)) * input->throttle.i;
            input->throttle.j = (1.0f - weapon_compute_movement_penalty(weapon_index, false, state->state.desired_zoom_level != -1)) * input->throttle.j;
        }
    }

    bool look_allowed = player_control_look_allowed();
    if (look_allowed)
    {
        float yaw_rate;
        float pitch_rate;
        float look_pitch = user_currently_piloting_aircraft(input_user_index) ? input_state->aircraft_pitch : input_state->look.j;
        if (input_state->aim_instantaneously)
        {
            float yaw;
            float pitch;
            if (world_seconds_elapsed > 0.0f)
            {
                float inverse = 1.0f / world_seconds_elapsed;
                yaw = input_state->look.i * inverse;
                pitch = inverse * look_pitch;
            }
            else
            {
                pitch = 0.0f;
                yaw = 0.0f;
            }
            yaw_rate = yaw * yaw_speed * 0.47746482f;
            pitch_rate = pitch * pitch_speed * 0.95492965f;
        }
#if !defined(_XBOX) || defined(__clang__)
        else if (player_control_modern_look_rates(input_controller_index, user_currently_piloting_aircraft(input_user_index),
                     constants, state, yaw_speed, pitch_speed, world_seconds_elapsed, &yaw_rate, &pitch_rate))
        {
        }
#endif
        else
        {
            float scale;
            float abs_pitch = fabsf(look_pitch);
            float abs_yaw = fabsf(input_state->look.i);
            if (abs_pitch > 0.1f && abs_yaw > 0.1f)
            {
                vector2 corner;
                corner.i = 0.0f;
                corner.j = 0.0f;
                if (abs_pitch > abs_yaw)
                {
                    corner.j = abs_yaw / abs_pitch;
                    corner.i = 1.0f;
                }
                else
                {
                    corner.i = abs_pitch / abs_yaw;
                    corner.j = 1.0f;
                }
                scale = magnitude2d(&corner);
            }
            else
            {
                scale = 1.0f;
            }
            float yaw = PIN(input_state->look.i * scale, -1.0f, 1.0f);
            float pitch = PIN(scale * look_pitch, -1.0f, 1.0f);
            ASSERT(constants->look_function.count > 1);
            yaw_rate = evaluate_piecewise_linear_function((short)constants->look_function.count,
                (float *)constants->look_function.address, yaw) * yaw_speed;
            pitch_rate = evaluate_piecewise_linear_function((short)constants->look_function.count,
                (float *)constants->look_function.address, pitch) * pitch_speed;
            ASSERT(constants->look_yaw_acceleration_time > 0.0f);
            if (fabsf(yaw) >= constants->look_pegging_threshold)
            {
                float t = state->look_yaw_acceleration_time / constants->look_yaw_acceleration_time;
                yaw_rate *= 1.0f + PIN(t, 0.0f, 1.0f) * (constants->look_yaw_acceleration_scale - 1.0f);
                state->look_yaw_acceleration_time += world_seconds_elapsed;
            }
            else
            {
                state->look_yaw_acceleration_time = 0.0f;
            }
            ASSERT(constants->look_pitch_acceleration_time > 0.0f);
            if (fabsf(pitch) >= constants->look_pegging_threshold)
            {
                float t = state->look_pitch_acceleration_time / constants->look_pitch_acceleration_time;
                pitch_rate *= 1.0f + PIN(t, 0.0f, 1.0f) * (constants->look_pitch_acceleration_scale - 1.0f);
                state->look_pitch_acceleration_time += world_seconds_elapsed;
            }
            else
            {
                state->look_pitch_acceleration_time = 0.0f;
            }
        }

        if (state->unit_index != -1 && state->state.desired_zoom_level != -1)
        {
            float inverse = 1.0f / unit_get_zoom_magnification(state->unit_index, state->state.desired_zoom_level);
            yaw_rate = inverse * yaw_rate;
            pitch_rate = inverse * pitch_rate;
        }
        if (state->unit_index != -1)
        {
            unit_datum *unit = ((unit_datum *)object_get(state->unit_index));
            float factor = 1.0f - unit->unit.movement_stun * global_game_globals->player_information.begin()->stun_turning_penalty;
            yaw_rate = factor * yaw_rate;
            pitch_rate = factor * pitch_rate;
        }

        {
            c_aim_assist_flags aim_assist_flags;
            aim_assist_flags.clear();
            if ((::game_globals->options.game_mode == _game_mode_multiplayer))
                aim_assist_flags.set(_aim_assist_compute_target_lead_vector_bit, true);
            real_vector3d aiming_vector;
            s_player_control_aim_assist_angles aim_angles;
            player_build_aiming_vector_from_facing(player_index, &state->state.desired_angles, &aiming_vector);
            player_aim_assist(input_user_index, aim_assist_flags, &aiming_vector, state->state.desired_zoom_level,
                (real_euler_angles2d *)&aim_angles, &input->aim_assist_targeting);
            if ((::game_globals->options.game_mode == _game_mode_multiplayer) && input->aim_assist_targeting.object_index == -1)
            {
                player_control_aim_assist_clear(&input->aim_assist_targeting);
                s_aim_assist_targeting_result secondary;
                s_player_control_aim_assist_angles secondary_angles;
                aim_assist_flags.set(_aim_assist_compute_only_for_target_lead_vector_bit, true);
                player_aim_assist(input_user_index, aim_assist_flags, &aiming_vector, state->state.desired_zoom_level,
                    (real_euler_angles2d *)&secondary_angles, &secondary);
                if (secondary.object_index != -1)
                {
                    input->aim_assist_targeting.object_index = secondary.object_index;
                    input->aim_assist_targeting.model_target_index = secondary.model_target_index;
                    input->aim_assist_targeting.flags = secondary.flags;
                    input->aim_assist_targeting.target_lead_vector = secondary.target_lead_vector;
                }
            }

            bool aim_assist_active = aim_angles.scale > 0.0f;
            state->magnetism_active = aim_assist_active;
#if !defined(_XBOX) || defined(__clang__)
            if (aim_assist_active && world_seconds_elapsed > 0.0f && !input_state->aim_instantaneously &&
                !port_input_mouse_aiming(input_controller_index) &&
#else
            if (aim_assist_active && world_seconds_elapsed > 0.0f &&
#endif
                (fabsf(yaw_rate) > 0.0001f || fabsf(pitch_rate) > 0.0001f || fabsf(input->throttle.i) > 0.0001f || fabsf(input->throttle.j) > 0.0001f))
            {
                float time_scale = game_seconds_elapsed / world_seconds_elapsed;
                float magnetism = 1.0f - PIN(constants->magnetism_friction, 0.0f, 1.0f) * aim_angles.scale;
                float limit = PIN(constants->magnetism_adhesion, 0.0f, 1.0f) * aim_angles.scale;
                float yaw_delta = aim_angles.yaw * time_scale;
                float pitch_delta = aim_angles.pitch * time_scale;
                yaw_delta = PIN(yaw_delta, -3.1415927f, 3.1415927f);
                pitch_delta = PIN(pitch_delta, -1.5707964f, 1.5707964f);
#if !defined(_XBOX) || defined(__clang__)
                if (port_diag_enabled()) {
                    PD_ADD(PM_ASSIST_ADJUSTMENTS, 1);
                    PD_EVENT(PD_ASSIST_DELTA, input_user_index, pd_scaled(aim_angles.scale, 1000),
                             pd_scaled(yaw_delta * limit + magnetism * yaw_rate - yaw_rate, 1000000),
                             pd_scaled(pitch_delta * limit + magnetism * pitch_rate - pitch_rate, 1000000));
                }
#endif
                yaw_rate = yaw_delta * limit + magnetism * yaw_rate;
                pitch_rate = pitch_delta * limit + magnetism * pitch_rate;
            }
        }

        input->facing_delta.yaw = yaw_rate * world_seconds_elapsed;
        input->facing_delta.pitch = pitch_rate * world_seconds_elapsed;
        input->lookstick_pitch = input_state->lookstick_pitch;

        long unit_index = state->unit_index;
        if (unit_index != -1)
        {
            s_object_header *header = object_header_get(unit_index);
            if ((1 << header->object_type) & _object_mask_biped)
            {
                unit_datum *unit = (unit_datum *)header->object;
                long physics_object = object_accepted_local_physics_object_get(object_get_ultimate_parent_unchecked_inline(unit_index));
                real_matrix4x3 transform;
                if (physics_object != -1 && player_control_object_get_early_mover_transform(
                        object_get_ultimate_parent_unchecked_inline(unit_index), &transform))
                {
                    if (physics_object == state->last_local_physics_object_index)
                    {
                        real_matrix4x3 inverse;
                        real_matrix4x3 delta;
                        real_euler_angles2d new_angles;
                        real_vector3d *forward = &unit->object.forward;
                        matrix4x3_inverse(&state->last_local_physics_transform, &inverse);
                        matrix4x3_multiply(&transform, &inverse, &delta);
                        {
                            real_vector3d facing;
                            matrix4x3_transform_vector(&delta, forward, &facing);
                            euler_angles2d_from_vector3d(&new_angles, &facing);
                        }
                        {
                            real_euler_angles2d old_angles;
                            euler_angles2d_from_vector3d(&old_angles, forward);
                            input->facing_delta.yaw = (new_angles.yaw - old_angles.yaw) + input->facing_delta.yaw;
                            input->facing_delta.pitch = (new_angles.pitch - old_angles.pitch) + input->facing_delta.pitch;
                        }
                    }
                    memcpy(&state->last_local_physics_transform, &transform, sizeof(transform));
                    state->last_local_physics_object_index = physics_object;
                }
                else
                {
                    state->last_local_physics_object_index = -1;
                }
            }
        }
    }
    else
    {
        input->facing_delta.yaw = 0.0f;
        input->facing_delta.pitch = 0.0f;
        input->lookstick_pitch = 0.0f;
    }

    unsigned char crouch_input_suppressed = player_control_compute_input_inhibition(input_user_index, input_controller_index, 0, NULL);
    bool airborne = player_control_unit_is_airborne(state->unit_index);
    bool weapon_prevents_crouching = false;
    if (state->unit_index != -1)
    {
        long weapon_index = player_control_unit_get_current_primary_weapon(((unit_datum *)object_get(state->unit_index)));
        if (weapon_index != -1)
            weapon_prevents_crouching =
                (((weapon_definition *)tag_get(0, ((unit_datum *)object_get(weapon_index))->object.definition_index))
                        ->flags >>
                    _weapon_prevents_crouching_bit) &
                1;
    }
#if !defined(_XBOX) || defined(__clang__)
    // GAME-CHANGES "Keyboard and mouse": a crouch starts only with the move stick under half way, which a stick eases
    // to but keys never do (their throttle is always full); a press of the keyboard's Crouch counts as eased.
    const bool keyboard_crouch = actions->get_button(_button_crouch).keyboard_down_frames() == 1;
#else
    const bool keyboard_crouch = false;
#endif
    if (!crouch_input_suppressed)
    {
        if (weapon_prevents_crouching)
        {
            state->crouching = false;
        }
        else if (!crouch_lock_enabled || airborne)
        {
            if (actions->get_button(_button_crouch).down_frames() == 1 &&
                (airborne || keyboard_crouch || input->throttle.j * input->throttle.j + input->throttle.i * input->throttle.i < 0.25f))
                state->crouching = true;
            if (!actions->get_button(_button_crouch).down_frames())
                state->crouching = false;
        }
        else
        {
            if (actions->get_button(_button_crouch).down_frames() == 1 &&
                (state->crouching || keyboard_crouch ||
                 input->throttle.j * input->throttle.j + input->throttle.i * input->throttle.i < 0.25f))
                state->crouching = !state->crouching;
            if (!actions->get_button(_button_crouch).down_frames() && state->tracking_crouch_ticks >= 15)
                state->crouching = false;
            if (actions->get_button(_button_crouch).down_frames())
#if !defined(_XBOX) || defined(__clang__)
            {
                if (actions->get_button(_button_crouch).down_frames() == 1 || input_abstraction_input_frame_advanced())
                    state->tracking_crouch_ticks++;
            }
#else
                state->tracking_crouch_ticks++;
#endif
            else
                state->tracking_crouch_ticks = 0;
        }
    }
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_crouch_modifier_bit, state->crouching);

    bool zoom = actions->get_button(_button_scope_zoom).get_down_frames() == 1;
    if (zoom && state->state.desired_zoom_level == -1)
    {
        long weapon_index = state->unit_index != -1 ? player_control_unit_get_current_primary_weapon(((unit_datum *)object_get(state->unit_index))) : -1;
        if (state->unit_index != -1)
        {
            unit_datum *unit = ((unit_datum *)object_get(state->unit_index));
            if (unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1 &&
                flag_test((unsigned long)((unit_definition *)tag_get(0,
                    ((unit_datum *)object_get(unit->object.parent_object_index))->object.definition_index))
                    ->seats.begin()[unit->unit.parent_seat_index].flags, (long)_unit_seat_is_gunner_bit))
            {
                weapon_index = player_control_unit_get_primary_weapon(unit->object.parent_object_index);
            }
        }
        if (input_state->abstract_gamepad_buttons[_gamepad_analog_button_left_trigger].down_amount() > 127.0f || input_state->abstract_gamepad_buttons[_gamepad_analog_button_right_trigger].down_amount() > 127.0f)
            zoom = false;
        if (weapon_index != -1 && weapon_rotate_zoom_level(weapon_index, -1) == -1)
        {
            float deadzone;
            if (global_game_globals->player_control.begin()->pegged_zoom_suppression_threshold == 0.0f)
                deadzone = 0.8f;
            else
                deadzone = global_game_globals->player_control.begin()->pegged_zoom_suppression_threshold;
            float yaw = input_state->look.i;
            float pitch = input_state->look.j;
            if (yaw * yaw + pitch * pitch > deadzone * deadzone)
                zoom = false;
        }
    }
    PLAYER_CONTROL_SET_FLAG(input->player_control_flags, _player_control_zoom_bit, zoom);
    PLAYER_CONTROL_SET_FLAG(input->player_control_flags, _player_control_zoom_down_bit, actions->get_button(_button_scope_zoom).get_down_frames());

    bool swap_triggers = false;
    if (state->unit_index != -1 && player_control_unit_is_dual_wielding(((unit_datum *)object_get(state->unit_index))))
    {
        c_player_profile_interface *profile = g_controller_globals.controller[input_controller_index].get_player_profile_interface();
        if (profile && profile->get_button_preset() == _button_preset_south_paw)
            swap_triggers = true;
#if !defined(_XBOX) || defined(__clang__)
        actions.swap_keyboard_triggers(input_controller_index == _controller0 && port_input_dual_wield_by_hand());
#endif
    }
    input->primary_trigger = player_control_trigger(actions, swap_triggers, _button_fire_primary).get_down_amount();
    input->secondary_trigger = player_control_trigger(actions, swap_triggers, _button_fire_secondary).get_down_amount();

    if (state->unit_index != -1 && player_control_unit_is_dual_wielding(((unit_datum *)object_get(state->unit_index))) &&
        !(player_index != -1 && game_engine_is_player_in_edit_mode(player_index, NULL, NULL)))
    {
        actions->get_button(_button_fire_secondary).unlock_to_access();
    }
    else
    {
        actions->get_button(_button_fire_secondary).lock();
    }

    if (!game_is_playback())
    {
        player_control_action skip = actions->get_button(_button_cinematic_skip);
        if (skip.access_valid())
        {
            bool skip_allowed = false;
            if (cinematic_globals)
                skip_allowed = cinematic_globals->cinematic_in_progress;
            if (skip_allowed && skip.down_frames())
            {
                if (cinematic_can_be_skipped())
                {
                    input->player_action_flags |= FLAG(_player_action_skip_cinematic_bit);
                    skip.set_unlocked();
                }
            }
            else
            {
                skip.set_locked();
            }
        }
        if (players_globals->reading_terminal)
        {
            player_control_action button = actions->get_button(_button_cancel);
            if (button.down_frames())
            {
                button.latch();
                input->player_action_flags |= FLAG(_player_action_dismiss_ui_bit);
            }
        }
    }

    bool in_seat = false;
    if (state->unit_index != -1)
    {
        unit_datum *unit = ((unit_datum *)object_get(state->unit_index));
        if (unit->unit.parent_seat_index != -1 && unit->object.parent_object_index != -1)
            in_seat = true;
    }
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_primary_weapon_primary_trigger_bit,
        player_control_trigger(actions, swap_triggers, _button_fire_primary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_secondary_weapon_primary_trigger_bit,
        player_control_trigger(actions, swap_triggers, _button_fire_secondary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_primary_weapon_secondary_trigger_bit,
        player_control_trigger(actions, swap_triggers, _button_fire_secondary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_boost_bit, actions->get_button(_button_fire_secondary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_e_brake_bit, in_seat ? actions->get_button(_button_fire_secondary).down_frames() : false);
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_tertiary_weapon_bit, in_seat ? actions->get_button(_button_fire_tertiary).down_frames() : false);
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_throw_grenade_bit, actions->get_button(_button_throw_grenade).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_lean_left_bit, actions->get_button(_button_lean_left).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_lean_right_bit, actions->get_button(_button_lean_right).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_vision_mode_bit, actions->get_button(_button_integrated_flashlight).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_primary_weapon_power_toggle_bit, actions->get_button(_button_integrated_flashlight).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_secondary_weapon_power_toggle_bit, actions->get_button(_button_integrated_flashlight).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_jump_bit, actions->get_button(_button_jump).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_use_equipment_bit, actions->get_button(_button_equipment).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_melee_attack_bit, actions->get_button(_button_melee_attack).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->unit_control_flags, _unit_control_melee_lunge_bit, actions->get_button(_button_fire_primary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->player_control_flags, _player_control_accept_bit, actions->get_button(_button_accept).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->player_control_flags, _player_control_cancel_bit, actions->get_button(_button_cancel).get_down_frames());

    if (actions->get_button(_button_action_weapon_primary).get_down_frames() &&
        actions->get_button(_button_action_weapon_secondary).down_frames() &&
        actions->get_button(_button_crouch).down_frames() &&
        actions->get_button(_button_jump).down_frames())
    {
#if !defined(_XBOX) || defined(__clang__)
        // Only fire on the pass that reaches 90 input frames.
        const long first_frames = input_abstraction_action_down_input_frames(input_controller_index, _button_machinima_lower_weapon_toggle);
        const long second_frames = input_abstraction_action_down_input_frames(input_controller_index, _button_machinima_camera_enable_toggle);
        if (first_frames == 90 && input_abstraction_input_frame_advanced())
            input->player_control_flags |= FLAG(_player_control_machinima_weapon_down_toggle_bit);
        if (second_frames == 90 && input_abstraction_input_frame_advanced())
            input->player_control_flags |= FLAG(_player_control_machinima_camera_enable_toggle_bit);
#else
        long first_frames = actions->get_button(_button_machinima_lower_weapon_toggle).down_frames();
        long second_frames = actions->get_button(_button_machinima_camera_enable_toggle).down_frames();
        if (first_frames == 90)
            input->player_control_flags |= FLAG(_player_control_machinima_weapon_down_toggle_bit);
        if (second_frames == 90)
            input->player_control_flags |= FLAG(_player_control_machinima_camera_enable_toggle_bit);
#endif
    }
#if !defined(_XBOX) || defined(__clang__)
    // D-pad down (the keyboard's Down arrow) lowers or raises the weapon in one press, in every game: Bungie's toggle
    // above wants the debug combo held 3 seconds and is off over Live. Not while that combo is held, or it would toggle
    // twice.
    else
    {
        static bool lower_weapon_held[k_number_of_controllers];
        const bool held = input_abstraction_action_down_input_frames(input_controller_index, _button_machinima_lower_weapon_toggle) != 0;
        if (held && !lower_weapon_held[input_controller_index])
            input->player_control_flags |= FLAG(_player_control_pc_lower_weapon_bit);
        lower_weapon_held[input_controller_index] = held;
    }
#endif

    bool switch_grenade = actions->get_button(_button_switch_grenade).get_down_frames() > 0;
    PLAYER_CONTROL_SET_FLAG(input->player_control_flags, _player_control_rotate_grenades_bit, !switch_grenade && state->switch_grenade_button_was_down);
    state->switch_grenade_button_was_down = switch_grenade;

    if (crouch_lock_enabled && state->crouching)
    {
        if (PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_jump_bit))
            state->crouching = false;
        long unit_index = state->unit_index;
        if (unit_index != -1)
        {
            if (unit_animation_is_running_damage_overlay(unit_index) || player_control_unit_is_hard_pinging(((unit_datum *)object_get(unit_index))))
                state->crouching = false;
            if (PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_melee_lunge_bit))
            {
                long weapon_index = player_control_unit_get_current_primary_weapon(((unit_datum *)object_get(unit_index)));
                if (weapon_index != -1 && weapon_is_melee_only(weapon_index))
                    state->crouching = false;
            }
        }
    }

    long minimum_hold_msec = (long)(constants->minimum_action_hold_time * 1000.0f);
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_primary_press_bit, actions->get_button(_button_action_weapon_primary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_primary_held_bit, actions->get_button(_button_action_weapon_primary).get_down_msec() >= minimum_hold_msec);
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_secondary_press_bit, actions->get_button(_button_action_weapon_secondary).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_secondary_held_bit, actions->get_button(_button_action_weapon_secondary).get_down_msec() >= minimum_hold_msec);
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_tertiary_press_bit, actions->get_button(_button_switch_weapon).get_down_frames());
    PLAYER_CONTROL_SET_FLAG(input->player_action_flags, _player_action_tertiary_held_bit, actions->get_button(_button_switch_weapon).get_down_msec() >= minimum_hold_msec);
    if (actions->get_button(_button_switch_weapon).get_down_frames())
    {
        state->rotate_weapons_in_progress = true;
    }
    else
    {
        if (state->rotate_weapons_in_progress && !state->rotate_weapons_suppress)
            input->player_control_flags |= FLAG(_player_control_rotate_weapons_bit);
        state->rotate_weapons_in_progress = false;
        state->rotate_weapons_suppress = false;
    }

#if !defined(_XBOX) || defined(__clang__)
    input_abstraction_trace_actions(input_controller_index);
#endif
    player_control_action_test_input((s_game_input_state *)input_state, input);
}

#if !defined(_XBOX) || defined(__clang__)
// HALO3_DIAG_BUTTON_PRESET / HALO3_DIAG_JOYSTICK_PRESET (diagnostics, port_input.h): controller 0's profile switched to
// that button / joystick layout through the game's own setters and propagate_settings, as its Settings menu does, so
// headless runs can show the keyboard's bindings do not follow it.
static void player_control_diag_presets()
{
    const long button = port_input_keyboard_diag_preset(0), joystick = port_input_keyboard_diag_preset(1);
    if (button < 0 && joystick < 0)
        return;
    c_player_profile_interface *profile = g_controller_globals.controller[_controller0].get_player_profile_interface();
    if (!profile)
        return;
    bool changed = false;
    if (button >= 0 && profile->get_button_preset() != (e_button_presets)button)
    {
        profile->set_button_preset((e_button_presets)button, false);
        changed = true;
    }
    if (joystick >= 0 && profile->get_joystick_preset() != (e_joystick_presets)joystick)
    {
        profile->set_joystick_preset((e_joystick_presets)joystick, false);
        changed = true;
    }
    if (changed)
        profile->propagate_settings();
}
#endif

// @address 0xa86d8 ?player_control_update@@YAXMM@Z
void player_control_update(float world_seconds_elapsed, float game_seconds_elapsed)
{
#if !defined(_XBOX) || defined(__clang__)
    player_control_diag_presets();
#endif
    unsigned long user_mask = 0;
    player_action actions[4];
    for (long user_index = 0; user_index < 4; user_index++) {
        long player_index = player_index_from_user_index_inline(user_index);
        if (player_index != -1) {
            player_control_update_player(player_index, user_index,
                player_mapping_globals->player_input_controller_mapping[datum_index_to_absolute_index(player_index)],
                world_seconds_elapsed, game_seconds_elapsed);
            player_action *action = &actions[user_index];
            s_player_control_input_state *user = &player_control_globals->input_state[user_index];
            player_control_state_build_action(&user->state, action);
            if (user->unit_index != -1) {
                action->control_context = _player_action_control_context_unit;
                action->control_context_identifier = ((unit_datum *)object_get(user->unit_index))->unit.control_context_identifier;
            }
#if !defined(_XBOX) || defined(__clang__)
            // PC: a Campaign bot's action replaces its controller's (game/campaign_bots_hooks.h).
            if (campaign_bot_user(user_index))
                campaign_bot_action(user_index, player_index, action);
#endif
            player_control_propagate_output(user_index);
            user_mask |= 1 << user_index;
        }
    }
    player_control_simulation_process_input(user_mask, actions, player_control_globals->action_test_flags);
    player_control_main_time_mark_input_collection_time();
    player_control_update_machinima();
}

// @address 0x78151c k_player_control_full_turn
// @address 0x781520 k_player_control_half_turn
float k_player_control_full_turn = 6.28318530717958647692f;
float k_player_control_half_turn = 3.14159265358979323846f;
static __forceinline float player_control_signed_angular_difference(float a, float b)
{
    float difference = b - a;
    if (difference >= k_player_control_half_turn)
        difference -= k_player_control_full_turn;
    if (difference <= -k_player_control_half_turn)
        difference += k_player_control_full_turn;
    return difference;
}
static __forceinline unit_seat *player_control_desired_seat_get(long index, short seat)
{
    object_datum *object = object_get(index);
    unit_definition *definition =
        (unit_definition *)tag_get(0, object->definition_index);
    return &definition->seats.begin()[seat];
}

static __forceinline void interpolate_scalar_inline(float *value, float target, float rate)
{
    float difference = target - *value;
    float lower_bound = -rate;
    *value = MIN(MAX(difference, lower_bound), rate) + *value;
}

static void player_control_modify_desired_angles_internal(long user_index, float yaw_delta, float pitch_delta, float frame_time)
{
    s_player_control_input_state *state = (s_player_control_input_state *)&player_control_globals->input_state[user_index];
    s_game_globals_player_control *tuning = global_game_globals->player_control.begin();
    float lower = -1.492256522f, upper = 1.492256522f;
    s_unit_camera_info camera;
    real_point3d position;
    real_vector3d axis;
    unit_get_camera_info(state->unit_index, &camera);
    const float two_pi = 6.283185482f;
    if (state->gaze_at_point) {
        position = camera.unit_origin;
        unit_get_camera_position(camera.unit_index, &position);
        real_vector3d direction;
        vector_from_points3d(&position, &state->gaze_target, &direction);
        if (fabs(normalize3d(&direction)) >= 0.0001f) {
            real_euler_angles2d target;
            euler_angles2d_from_vector3d(&target, &direction);
            float yaw = player_control_signed_angular_difference(state->state.desired_angles.yaw, target.yaw);
            float pitch = player_control_signed_angular_difference(state->state.desired_angles.pitch, target.pitch);
            float yaw_abs = fabsf(yaw), pitch_abs = fabsf(pitch);
            float speed = state->gaze_max_velocity * 0.75f, base = state->gaze_max_velocity * 0.25f;
            float yaw_speed = (yaw_abs * 0.318309873f) * speed + base;
            float pitch_speed = (pitch_abs * 0.318309873f) * speed + base;
            if (yaw_abs > 1.57079637f) pitch_speed = 0.0f;
            else if (yaw_abs > 0.785398185f) {
                float scale = (yaw_abs-0.785398185f)*1.2732395f;
                scale = PIN(scale, 0.0f, 1.0f);
                pitch_speed = scale * pitch_speed;
            }
            float tick = MAX(game_time_globals->tick_length, k_real_epsilon);
            float inverse_tick = 1.0f / tick;
            float yaw_step = inverse_tick * yaw_abs;
            float pitch_step = inverse_tick * pitch_abs;
            if (yaw_step > yaw_speed) yaw_step = yaw_speed;
            if (pitch_step > pitch_speed) pitch_step = pitch_speed;
            float yaw_change = yaw_step * tick;
            float pitch_change = pitch_step * tick;
            pitch_delta = pitch > 0.0f ? pitch_change : -pitch_change;
            yaw_delta = yaw > 0.0f ? yaw_change : -yaw_change;
        } else {
            yaw_delta = 0.0f;
            pitch_delta = 0.0f;
        }
    }
    state->state.desired_angles.yaw += yaw_delta;
    if (camera.seat_index != -1) {
        unit_seat *seat = player_control_desired_seat_get(camera.unit_index, camera.seat_index);
        if (seat->yaw_minimum != 0.0f || seat->yaw_maximum != 0.0f) {
        real_matrix4x3 *nodes;
        object_datum *object = object_get(camera.unit_index);
        if (object->parent_object_index == -1 || object->parent_node_index == -1 || !(unsigned char)flag_test((unsigned long)seat->flags, (long)_unit_seat_bounds_relative_to_attachment_bit)) {
            long current = camera.unit_index, root = -1;
            while (current != -1) { root = current; current = object_get(current)->parent_object_index; }
            object = object_get(root);
            nodes = (real_matrix4x3 *)((char *)object + object->node_matrices.offset);
        } else {
            nodes = (real_matrix4x3 *)((char *)object + object->node_matrices.offset);
        }
        real_euler_angles2d orientation;
        euler_angles2d_from_vector3d(&orientation, &nodes->forward);
        float min_yaw = seat->yaw_minimum + orientation.yaw, max_yaw = seat->yaw_maximum + orientation.yaw;
        float range = player_control_signed_angular_difference(min_yaw, max_yaw);
        float from_max = player_control_signed_angular_difference(state->state.desired_angles.yaw, max_yaw);
        float from_min = player_control_signed_angular_difference(min_yaw, state->state.desired_angles.yaw);
        if (range < 0.0f) range += two_pi;
        if ((from_max < 0.0f || from_max >= range) && (from_min < 0.0f || from_min >= range)) {
            if (fabsf(from_min) < fabsf(from_max)) state->state.desired_angles.yaw = min_yaw;
            else state->state.desired_angles.yaw = max_yaw;
        }
    }
    }
    while (state->state.desired_angles.yaw < 0.0f) state->state.desired_angles.yaw += two_pi;
    while (state->state.desired_angles.yaw > two_pi) state->state.desired_angles.yaw -= two_pi;
    if (camera.unit_camera) {
        float neutral = camera.unit_camera->pitch_autolevel;
        if (camera.unit_camera->pitch_range.upper != 0.0f || camera.unit_camera->pitch_range.lower != 0.0f) {
            lower = camera.unit_camera->pitch_range.lower;
            upper = camera.unit_camera->pitch_range.upper;
            lower = PIN(lower, -1.492256522f, 1.492256522f);
            upper = PIN(upper, -1.492256522f, 1.492256522f);
        }
        if (neutral != 0.0f || state->use_autolevel) {
            float error = fabsf(state->state.desired_angles.pitch-neutral) * 0.63661975f;
            real_point3d origin; real_vector3d velocity, mover_velocity;
            object_get_origin(camera.unit_index, &origin);
            object_get_velocities(camera.unit_index, &velocity, 0);
            if (object_get_early_mover_local_space_velocity(camera.unit_index, &origin, &mover_velocity, &axis, false, false)) {
                velocity.i -= mover_velocity.i; velocity.j -= mover_velocity.j; velocity.k -= mover_velocity.k;
            }
            float magnitude = sqrtf((velocity.j*velocity.j + velocity.k*velocity.k) + velocity.i*velocity.i);
            magnitude = MIN(magnitude, 3.0f);
            magnitude *= frame_time;
            if (neutral != 0.0f) interpolate_scalar(&state->state.desired_angles.pitch, neutral, magnitude * error * 0.08f);
            else interpolate_scalar(&state->state.desired_angles.pitch, neutral, tuning->look_autolevel_scale * magnitude * error);
        }
    }
    if (camera.support_weapon_index != -1) {
        object_datum *weapon = object_get(camera.support_weapon_index);
        if (weapon->definition_index != -1) {
            weapon_definition *definition =
                (weapon_definition *)tag_get(0, weapon->definition_index);
            if (definition->support_third_person_camera_bounds.lower != 0.0f || definition->support_third_person_camera_bounds.upper != 0.0f) {
                lower = MAX(lower, definition->support_third_person_camera_bounds.lower*k_radians_per_degree);
                float maximum = definition->support_third_person_camera_bounds.upper*k_radians_per_degree;
                if (upper > maximum) upper = maximum;
                lower = PIN(lower, -1.492256522f, 1.492256522f);
                upper = PIN(upper, -1.492256522f, 1.492256522f);
            }
        }
    }
    s_player_control_globals *globals = player_control_globals;
    if ((unsigned char)flag_test((unsigned long)globals->action_test_flags, (long)_player_control_action_test_look_up_training_bit) || (unsigned char)flag_test((unsigned long)globals->action_test_flags, (long)_player_control_action_test_look_down_training_bit)) {
        lower = globals->maximum_down_pitch_allowed*k_radians_per_degree;
        upper = globals->maximum_up_pitch_allowed*k_radians_per_degree;
        lower = PIN(lower, -1.492256522f, 1.492256522f);
        upper = PIN(upper, -1.492256522f, 1.492256522f);
    }
    float inverse_ticks = 0.001953125f;
    if (camera.seat_index != -1)
    {
        long ticks =
            (long)(player_control_desired_seat_get(camera.unit_index, camera.seat_index)->pitch_interpolation_seconds * game_time_globals->tick_rate +
                0.5f);
        if (ticks > 0)
            inverse_ticks = 1.0f / (float)ticks;
    }
    interpolate_scalar_inline(&state->pitch_minimum, lower, inverse_ticks * two_pi);
    interpolate_scalar_inline(&state->pitch_maximum, upper, inverse_ticks * two_pi);
    state->state.desired_angles.pitch = pitch_delta + state->state.desired_angles.pitch;
    state->state.desired_angles.pitch = PIN(state->state.desired_angles.pitch, state->pitch_minimum, state->pitch_maximum);
    if (pitch_delta == 0.0f && camera.unit_camera) {
        float lower_soft = camera.unit_camera->pitch_minimum_spring + lower, upper_soft = upper - camera.unit_camera->pitch_maximum_spring;
        if (state->state.desired_angles.pitch < lower_soft) {
            float distance = fabsf(state->state.desired_angles.pitch-lower_soft)*0.63661975f;
            float rate = game_time_globals->tick_length*camera.unit_camera->spring_velocity;
            interpolate_scalar(&state->state.desired_angles.pitch, lower_soft, distance*rate);
        }
        if (state->state.desired_angles.pitch > upper_soft) {
            float distance = fabsf(state->state.desired_angles.pitch-upper_soft)*0.63661975f;
            float rate = game_time_globals->tick_length*camera.unit_camera->spring_velocity;
            interpolate_scalar(&state->state.desired_angles.pitch, upper_soft, distance*rate);
        }
    }
    if (camera.unit_camera && !(camera.unit_camera->flags & FLAG(_unit_camera_flag_pitch_bounds_in_absolute_space)) && state->unit_index != camera.unit_index &&
        (camera.unit_camera->pitch_range.upper != 0.0f || camera.unit_camera->pitch_range.lower != 0.0f))
    {
        real_vector3d view;
        real_matrix4x3 basis;
        {
        real_vector3d forward, up;
        object_get_orientation(camera.unit_index, &forward, &up);
        vector3d_from_euler_angles2d(&view, &state->state.desired_angles);
        matrix4x3_rotation_from_vectors(&basis, &forward, &up);
        basis.position = *global_origin3d;
        }
        matrix4x3_inverse_transform_vector(&basis, &view, &view);
        real_euler_angles2d local;
        euler_angles2d_from_vector3d(&local, &view);
        if (local.pitch > camera.unit_camera->pitch_range.upper || local.pitch < camera.unit_camera->pitch_range.lower) {
            local.pitch = PIN(local.pitch, camera.unit_camera->pitch_range.lower, camera.unit_camera->pitch_range.upper);
            vector3d_from_euler_angles2d(&view, &local);
            matrix4x3_transform_vector(&basis, &view, &view);
            euler_angles2d_from_vector3d(&state->state.desired_angles, &view);
            if (state->state.desired_angles.yaw < 0.0f) state->state.desired_angles.yaw += two_pi;
            state->state.desired_angles.pitch = PIN(state->state.desired_angles.pitch, -1.492256522f, 1.492256522f);
        }
    }
    if (state->scripted_set_pitch_ticks > 0) {
        state->state.desired_angles.pitch = state->scripted_set_pitch_velocity + state->state.desired_angles.pitch;
        --state->scripted_set_pitch_ticks;
        state->state.desired_angles.pitch = PIN(state->state.desired_angles.pitch, -1.492256522f, 1.492256522f);
    }
}

// @address 0x225f28 ?player_control_modify_desired_angles@@YAXJMMMM@Z
void player_control_modify_desired_angles(long user_index, float delta_yaw, float delta_pitch, float world_seconds_elapsed, float game_seconds_elapsed)
{
#if !defined(_XBOX) || defined(__clang__)
    // The barrel's permanent impulse enters here. Per-pass input calls the implementation directly.
    void observer_record_weapon_recoil(long user_index, long unit_index, float pitch);
    const s_player_control_input_state &state = player_control_globals->input_state[user_index];
    const float previous_pitch = state.state.desired_angles.pitch;
#endif
    player_control_modify_desired_angles_internal(user_index, delta_yaw, delta_pitch, world_seconds_elapsed);
#if !defined(_XBOX) || defined(__clang__)
    if (delta_pitch != 0.0f)
        observer_record_weapon_recoil(user_index, state.unit_index, state.state.desired_angles.pitch - previous_pitch);
#endif
}

typedef float (c_abstract_button::*player_control_button_amount_member)();
player_control_button_amount_member player_control_down_amount_odr_use() { return &c_abstract_button::down_amount; }

static __forceinline short player_control_unit_get_grenade_count(long unit_index, short grenade_index)
{
    short count;
    if (grenade_index != -1)
        count = ((unit_datum *)object_get(unit_index))->unit.grenade_counts[grenade_index];
    else
        count = 0;
    return count;
}

static __forceinline bool player_control_unit_is_dual_wielding(long unit_index)
{
    unit_datum *unit = ((unit_datum *)object_get(unit_index));
    bool dual_wielding = false;
    if (unit->unit.current_weapon_indices[_unit_weapon_set_primary] != -1 && unit->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
        dual_wielding = true;
    return dual_wielding;
}

static __forceinline bool player_control_controller_auto_center_look(long controller_index)
{
    bool auto_center_look = false;
    c_controller_interface *controller = &g_controller_globals.controller[controller_index];
    bool in_use = controller->is_signed_in_to_machine() || controller->is_unsigned_in_user();
    if (in_use)
        auto_center_look = controller->get_player_profile_interface()->get_controller_auto_center_look();
    return auto_center_look;
}

static __forceinline s_player_control_globals *player_control_globals_get()
{
    return player_control_globals;
}

static __forceinline void player_control_input_apply_scale(s_player_control_input *input)
{
    float scale = PIN(player_control_globals_get()->current_input_scale, 0.0f, 1.0f);
    input->throttle.i *= scale;
    input->throttle.j *= scale;
    input->facing_delta.yaw *= scale;
    input->facing_delta.pitch *= scale;
    player_control_globals_get()->current_input_scale = scale;
    if (scale < k_real_epsilon)
    {
        input->primary_trigger = 0.0f;
        input->secondary_trigger = 0.0f;
        input->unit_control_flags = 0;
        input->player_control_flags = 0;
        input->player_action_flags &= (FLAG(_player_action_skip_cinematic_bit) | FLAG(_player_action_dismiss_ui_bit));
    }
}

#if !defined(_XBOX) || defined(__clang__)
static void player_control_clear_tap_latch(s_player_control_tap_latch *latch)
{
    latch->latched_flags = 0;
    latch->latched_buttons = 0;
    latch->latched_primary = 0.0f;
    latch->latched_secondary = 0.0f;
    latch->latched_seconds = 0.0f;
}

static void player_control_latch_trigger(float current, float previous, float &latched)
{
    if ((previous <= 0.0f || latched > 0.0f) && current > latched)
        latched = current;
}

static void player_control_latch_taps(long input_user_index, s_player_control_state *action, float world_seconds_elapsed)
{
    s_player_control_tap_latch *latch = &g_player_control_tap_latches[input_user_index];
    const long time = game_time_globals->time;
    const bool paused = game_time_get_paused();
    if (time != latch->time || paused)
    {
        // A tick consumed the previous action, or the pause menu owns input.
        player_control_clear_tap_latch(latch);
    }
    else if (latch->latched_flags || latch->latched_buttons || latch->latched_primary > 0.0f || latch->latched_secondary > 0.0f)
    {
        latch->latched_seconds += world_seconds_elapsed;
        if (latch->latched_seconds > 0.1f)
            player_control_clear_tap_latch(latch);
    }

    // Capture new presses from the raw action, then carry them to the next tick.
    if (latch->recorded && !paused)
    {
        latch->latched_flags |= action->control_flags & ~latch->flags;
        latch->latched_buttons |= action->action_flags & ~latch->buttons;
        player_control_latch_trigger(action->primary_trigger, latch->primary, latch->latched_primary);
        player_control_latch_trigger(action->secondary_trigger, latch->secondary, latch->latched_secondary);
    }
    latch->recorded = true;
    latch->time = time;
    latch->flags = action->control_flags;
    latch->buttons = action->action_flags;
    latch->primary = action->primary_trigger;
    latch->secondary = action->secondary_trigger;

    action->control_flags |= latch->latched_flags;
    action->action_flags |= latch->latched_buttons;
    if (latch->latched_primary > action->primary_trigger)
        action->primary_trigger = latch->latched_primary;
    if (latch->latched_secondary > action->secondary_trigger)
        action->secondary_trigger = latch->latched_secondary;
}
#endif

// @address 0x225170 player_control_update_player
#if !defined(_XBOX) || defined(__clang__)
// D-pad down's lowered weapon (control flag 10, set above): the state and action flag Bungie's debug toggle uses
// (user->hud_toggled -> action flag 14, the unit's lowered weapon), in every game. Firing, melee, a grenade, the action
// button and the like raise it again, as they end Bungie's.
static void player_control_lower_weapon_toggle(s_player_control_input_state *user, s_player_control_input *input)
{
    if (PLAYER_CONTROL_TEST_BIT(input->player_control_flags, _player_control_pc_lower_weapon_bit))
        user->weapon_is_lowered = !user->weapon_is_lowered;
    if (PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_melee_attack_bit) || PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_melee_lunge_bit) ||
        PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_lunge_bit) || PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_primary_weapon_primary_trigger_bit) ||
        PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_primary_weapon_secondary_trigger_bit) || PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_secondary_weapon_primary_trigger_bit) ||
        PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_secondary_weapon_secondary_trigger_bit) || PLAYER_CONTROL_TEST_BIT(input->unit_control_flags, _unit_control_throw_grenade_bit))
    {
        user->weapon_is_lowered = false;
    }
    if (user->weapon_is_lowered)
        input->unit_control_flags |= FLAG(_unit_control_lower_weapon_bit);
    else
        input->unit_control_flags &= ~FLAG(_unit_control_lower_weapon_bit);
}
#endif

extern "C" void player_control_update_player(
    long player_index, long input_user_index, long input_controller_index, float world_seconds_elapsed, float game_seconds_elapsed)
{
    s_game_input_state *input_states = NULL;
    s_game_globals_player_control *constants = global_game_globals->player_control.begin();
    s_player_control_input_state *user = &player_control_globals->input_state[input_user_index];
    s_player_control_input input;

    player_control_get_controller_input(
        input_user_index, (e_controller_index)input_controller_index, world_seconds_elapsed, game_seconds_elapsed, &input_states, &input);
    if (player_control_compute_input_inhibition(input_user_index, (e_controller_index)input_controller_index, input_states, &input))
    {
        unsigned short button_flags = input.player_action_flags & (FLAG(_player_action_skip_cinematic_bit) | FLAG(_player_action_dismiss_ui_bit));
        bool primary_action = PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_crouch_modifier_bit);
        memset(&input, 0, sizeof(input));
        player_control_aim_assist_clear(&input.aim_assist_targeting);
        input.player_action_flags = button_flags;
        PLAYER_CONTROL_SET_FLAG(input.unit_control_flags, _unit_control_crouch_modifier_bit, primary_action);
    }
    else if (player_control_globals_get()->player_input_scale_in_progress)
    {
        float tick_length = game_time_globals->tick_length;
        if (tick_length > k_real_epsilon)
        {
            float &current = player_control_globals_get()->current_input_scale;
            float &time = player_control_globals_get()->current_input_scale_time_remaining;
            if (time > tick_length)
            {
                current += (player_control_globals_get()->current_input_scale_target - current) * (tick_length / time);
                time -= tick_length;
            }
            else
            {
                current = player_control_globals_get()->current_input_scale_target;
                time = 0.0f;
            }
        }
        if (fabsf(player_control_globals_get()->current_input_scale - 1.0f) < k_real_epsilon && fabsf(player_control_globals_get()->current_input_scale_target - 1.0f) < k_real_epsilon)
            player_control_globals_get()->player_input_scale_in_progress = false;

        player_control_input_apply_scale(&input);
    }

    if (user->unit_index != -1)
    {
        unit_datum *unit = ((unit_datum *)object_get(user->unit_index));
        if (user->state.desired_weapon_set.set_identifier != unit->unit.desired_weapon_set.set_identifier)
        {
            user->state.desired_weapon_set = unit->unit.desired_weapon_set;
        }

        user->state.map_editor_data.flags = 0;
        PLAYER_CONTROL_SET_FLAG(user->state.map_editor_data.flags, _player_action_map_editor_flag_moving_up, PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_lift_bit));
        PLAYER_CONTROL_SET_FLAG(user->state.map_editor_data.flags, _player_action_map_editor_flag_moving_down, PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_drop_bit));

        bool dual_wield = PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_rotate_weapons_bit);
        signed char weapon_index = user->state.desired_weapon_set.weapon_indices[0];
        if (unit->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
            dual_wield = false;
        if (weapon_index == -1)
            weapon_index = unit->unit.current_weapon_indices[_unit_weapon_set_primary];
        if (dual_wield || weapon_index == -1)
            user->state.desired_weapon_set.weapon_indices[0] = (signed char)unit_weapon_next_index(user->unit_index, -1, weapon_index, dual_wield);

        long unit_index = user->unit_index;
        short readied_weapon_index = unit_inventory_get_must_be_readied_weapon(unit_index);
        if (readied_weapon_index != -1 && unit->unit.current_weapon_indices[_unit_weapon_set_primary] != readied_weapon_index)
        {
            user->state.desired_weapon_set.weapon_indices[0] = (signed char)readied_weapon_index;
            user->state.desired_weapon_set.weapon_indices[1] = -1;
        }
        if (user->state.desired_weapon_set.weapon_indices[0] == user->state.desired_weapon_set.weapon_indices[1] && user->state.desired_weapon_set.weapon_indices[0] != -1)
            user->state.desired_weapon_set.weapon_indices[1] = -1;

        if (user->state.desired_grenade_index == -1 || player_control_unit_get_grenade_count(unit_index, user->state.desired_grenade_index) == 0)
            user->state.desired_grenade_index = unit->unit.desired_grenade_index;
        if ((input.player_control_flags & FLAG(_player_control_rotate_grenades_bit)) != 0 || user->state.desired_grenade_index == -1 ||
            player_control_unit_get_grenade_count(unit_index, user->state.desired_grenade_index) == 0)
        {
            if ((input.player_control_flags & FLAG(_player_control_rotate_grenades_bit)) == 0 || !player_control_unit_is_dual_wielding(unit_index))
                user->state.desired_grenade_index = unit_inventory_next_grenade(unit_index, user->state.desired_grenade_index, 1);
        }

        bool cinematic_active = false;
        if (cinematic_globals)
            cinematic_active = cinematic_globals->cinematic_in_progress;
        if (!cinematic_active &&
            tls_director_globals()->director_info[input_user_index].perspective == _director_perspective_first_person &&
            unit_index != -1 &&
            unit_can_zoom(unit_index))
        {
            if (PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_zoom_bit))
            {
                user->saved_zoom_level = user->state.desired_zoom_level;
                user->state.desired_zoom_level = unit_rotate_zoom_level(user->unit_index, user->state.desired_zoom_level);
                if (user->state.desired_zoom_level != -1)
                {
                    user->tracking_temporary_zoom = true;
                    user->tracking_temporary_zoom_ticks = 0;
                }
            }
            else if (PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_zoom_down_bit))
            {
#if !defined(_XBOX) || defined(__clang__)
                if (user->tracking_temporary_zoom && user->tracking_temporary_zoom_ticks < 127 && input_abstraction_input_frame_advanced())
#else
                if (user->tracking_temporary_zoom && user->tracking_temporary_zoom_ticks < 127)
#endif
                    user->tracking_temporary_zoom_ticks++;
            }
            else
            {
                if (user->tracking_temporary_zoom && user->tracking_temporary_zoom_ticks > 15)
                    user->state.desired_zoom_level = user->saved_zoom_level;
                user->tracking_temporary_zoom = false;
            }
        }
        else
        {
            user->state.desired_zoom_level = -1;
            user->tracking_temporary_zoom = false;
        }

        if (!tls_director_globals()->directors[input_user_index].get_director()->inhibits_facing())
            player_control_modify_desired_angles_internal(input_user_index, input.facing_delta.yaw, input.facing_delta.pitch, world_seconds_elapsed);

        if (unit->object.parent_object_index == -1)
        {
            bool auto_center_look = input_controller_index != -1 && player_control_controller_auto_center_look(input_controller_index);
            if (auto_center_look && fabsf(user->state.throttle.i) > 0.5f && input.facing_delta.pitch < k_real_epsilon && !user->magnetism_active)
            {
                float autolevel_time = user->autolevel_time + world_seconds_elapsed;
                float maximum_time = game_time_globals->tick_length * (float)constants->minimum_autolevel_enabled_ticks;
                autolevel_time = PIN(autolevel_time, 0.0f, maximum_time);
                user->autolevel_time = autolevel_time;
                user->use_autolevel = autolevel_time == maximum_time;
            }
            else
            {
                user->autolevel_time = 0.0f;
                user->use_autolevel = false;
            }
        }
        else
        {
            user->use_autolevel = false;
        }

        if (player_control_machinima_available())
        {
            if (PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_machinima_weapon_down_toggle_bit))
            {
                user->weapon_is_lowered = !user->weapon_is_lowered;
                user_interface_play_sound(_ui_global_sound_effect_button_x, -1);
            }
            if (PLAYER_CONTROL_TEST_BIT(input.player_control_flags, _player_control_machinima_camera_enable_toggle_bit))
            {
                player_control_globals_get()->machinima_camera_enabled = !player_control_globals_get()->machinima_camera_enabled;
                player_control_globals_get()->machinima_camera_old_controls = false;
                player_control_globals_get()->machinima_camera_debug = player_control_globals_get()->machinima_camera_enabled;
                user_interface_play_sound(_ui_global_sound_effect_button_x, -1);
            }
            if (PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_melee_attack_bit) || PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_melee_lunge_bit) ||
                PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_lunge_bit) || PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_primary_weapon_primary_trigger_bit) ||
                PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_primary_weapon_secondary_trigger_bit) || PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_secondary_weapon_primary_trigger_bit) ||
                PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_secondary_weapon_secondary_trigger_bit) || PLAYER_CONTROL_TEST_BIT(input.unit_control_flags, _unit_control_throw_grenade_bit))
            {
                user->weapon_is_lowered = false;
            }
            if (user->weapon_is_lowered)
                input.unit_control_flags |= FLAG(_unit_control_lower_weapon_bit);
        }
#if !defined(_XBOX) || defined(__clang__)
        player_control_lower_weapon_toggle(user, &input);
#endif
    }
    else
    {
        if (!tls_director_globals()->directors[input_user_index].get_director()->inhibits_facing())
            player_control_modify_desired_angles_internal(input_user_index, input.facing_delta.yaw, input.facing_delta.pitch, world_seconds_elapsed);
    }

    if (!game_engine_is_player_in_edit_mode(player_index, NULL, NULL))
        player_find_action_context(player_index, &user->state.action_context);
    user->state.aim_assist_targeting = input.aim_assist_targeting;
    user->state.control_flags = input.unit_control_flags;
    user->state.action_flags = input.player_action_flags;
    user->state.throttle = input.throttle;
    user->state.primary_trigger = input.primary_trigger;
    user->state.secondary_trigger = input.secondary_trigger;
#if !defined(_XBOX) || defined(__clang__)
    player_control_latch_taps(input_user_index, &user->state, world_seconds_elapsed);
#endif

    if (user->unit_index != -1 && player_control_object_is_biped(user->unit_index))
    {
        biped_datum *biped = (biped_datum *)((unit_datum *)object_get(user->unit_index));
        if ((biped->biped.flags & FLAG(_biped_player_accept_melee_aiming_from_unit_bit)) != 0)
        {
            real_vector3d aiming_vector = biped->unit.aiming_vector;
            biped_calculate_melee_aiming(user->unit_index, &aiming_vector);
            euler_angles2d_from_vector3d(&user->state.desired_angles, &aiming_vector);
            user->state.desired_angles.yaw = fmodf(user->state.desired_angles.yaw + 6.2831855f, 6.2831855f);
            user->state.desired_angles.pitch = fmodf(user->state.desired_angles.pitch + 9.424778f, 6.2831855f) - 3.1415927f;
            biped->biped.flags &= ~FLAG(_biped_player_accept_melee_aiming_from_unit_bit);
        }
    }
}

t_player_control_globals_allocator g_player_control_globals_allocator;
t_player_control_globals_deterministic_allocator g_player_control_globals_deterministic_allocator;

