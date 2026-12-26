// interfacelibxbox/gui_pregame_setup_manager.obj: from the records 0x19f8a0 0x4790c8 0x4a1bb0 0x4a1e00 0x4a2a20 0x4a2b10 0x4a2d18 0x4a2f48 0x4c73d8 0x70a6e0 0x4a1f10
// @compiler xdk6130
// @flags /TP /O2
// @address 0x1af810 ?global_preferences_set_last_game_setup@@YAXPBUs_gui_game_setup_storage@@@Z
// @address 0x1af320 ??0c_global_preferences_scope_lock@@QAA@XZ
// @address 0x1af378 ??1c_global_preferences_scope_lock@@QAA@XZ

#include "main/levels_map_datum_types.h"
#include "networking/online/online_cached_user.h"
#include "saved_games/saved_film_description.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "interface/gui_pregame_setup_dependencies.h"
#include "interface/hopper_information_types.h"
#include "multithreading/thread_tls.h"
#include <stddef.h>
#include "networking/session/network_session_interface_types.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "game/player_types.h"
#include "interface/c_deletable.h"
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "cseries/bit_test.h"
#include <string.h>
#include <stdlib.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/gui_screens/pregame_lobby/gui_screen_pregame_lobby.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/session/network_game_start_mode_types.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "game/game_engine_variant.h"
#include "interface/gui_pregame_setup_manager.h"
#include "interface/user_interface_matchmaking.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/online/online_xenon.h"
#include "interface/user_interface_networking.h"
#include "main/game_preferences.h"
#include "saved_games/saved_film.h"
#include "saved_games/saved_game_files.h"
#include "saved_games/campaign_autosave.h"
#include "interface/user_interface_clock.h"
#include "game/map_variant.h"
#include "saved_games/game_state.h"
#include "interface/user_interface_error_manager.h"
#include "networking/session/network_session_class.h"
#include "multithreading/threads.h"
#include "interface/user_interface_controller.h"
#include "interface/controller_inline.h"
#include "multithreading/synchronized_value.h"
#include "memory/data_types.h"
#include "interface/user_interface_sound_effect_types.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_game_mode_types.h"
#include "interface/user_interface_sound.h"
#include "networking/logic/network_session_game_setup.h"
#include "interface/user_interface_session_game_setup.h"
#include "interface/gui_pregame_setup_types.h"
#include "main/global_preferences_scope_lock.h"
#include "main/game_preferences_types.h"
#include "main/game_preferences_defaults.h"
#include "main/global_preferences_scope_lock_inlines.h"
#include "interface/gui_selected_items.h"
#include "interface/gui_screens/game_browser/gui_game_browser.h"
#include "main/levels_globals.h"
#include "interface/gui_selected_items_difficulty.h"
#include "interface/gui_selected_items_map.h"
#include "interface/gui_selected_items_level.h"
#include "interface/gui_selected_items_hopper.h"
#include "interface/gui_selected_items_network_mode.h"
#include <new>
#include "interface/user_interface_window_manager.h"
#include "interface/gui_pregame_setup_manager_types.h"
#include "interface/controller_types.h"
#include "game/game_options.h"
#include "interface/gui_selected_items_game_variant.h"
#include "interface/gui_selected_items_saved_film.h"
#include "tag_files/string_ids.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"


struct s_saved_film_description;

class c_gui_selected_item;

struct s_user_interface_session_privacy_request;

struct s_map_variant_validation;


union u_options_buffer {
    char options_storage[sizeof(game_options)];
    __forceinline game_options &options() { return *(game_options *)options_storage; }
    char map_variant_space[63504];
};

struct s_pregame_setup_work {
    char map_name[256];                                      // +0
    union {
        char variant_storage[sizeof(c_game_variant)];          // +256
        s_level_datum level;
    };
    __forceinline c_game_variant &variant() { return *(c_game_variant *)variant_storage; }
    u_options_buffer options_buffer;                         // +1120
    s_gui_single_game_setup_storage request;                 // +64624
};

class c_gui_pregame_selected_item_calls
{
public:
    virtual ~c_gui_pregame_selected_item_calls();
    virtual long get_location() const;
    virtual void get_name(char *buffer, long buffer_size) const;
    virtual const wchar_t *get_description() const;
};

typedef char pregame_selected_item_type_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_simple_selected_item, m_selection_type) == 0x8))) ? 1 : -1];

typedef char pregame_selected_item_metadata_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_simple_selected_item, m_metadata) == 0x18))) ? 1 : -1];

typedef char pregame_selected_item_value_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_level_selected_item, m_campaign_id) == 0x190))) ? 1 : -1];

typedef char pregame_selected_item_map_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_level_selected_item, m_map_id) == 0x194))) ? 1 : -1];

typedef char pregame_selected_item_insertion_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_level_selected_item, m_insertion_point) == 0x19a))) ? 1 : -1];

typedef char pregame_selected_item_choice_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_network_mode_selected_item, m_network_choice) == 0x194))) ? 1 : -1];

typedef char pregame_selected_item_hopper_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_hopper_selected_item, m_information) + offsetof(s_hopper_information, hopper_identifier) == 0x1d0))) ? 1 : -1];

typedef char pregame_selected_item_film_category_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_saved_film_selected_item, m_category) == 0x2b0))) ? 1 : -1];

typedef char pregame_manager_size[(sizeof(c_gui_pregame_setup_manager) == 0xfa54) ? 1 : -1];

void global_preferences_set_last_game_setup(const s_gui_game_setup_storage *last_game_setup) {
 if(!global_preferences_should_use_defaults()) {
  c_global_preferences_scope_lock lock;
  s_global_preferences_internals_type *preferences=thread_global_preferences;
  memcpy(&preferences->current.data.last_game_setup,last_game_setup,sizeof(*last_game_setup));
  preferences->dirty=true;
 }
}

// @address 0x4b9108 ?get_selected_item_title@c_gui_pregame_setup_manager@@SA_NPA_WJW4e_gui_selected_item_type@@@Z
bool c_gui_pregame_setup_manager::get_selected_item_title(wchar_t *title, long buffer_count, e_gui_selected_item_type selection_type)
{
    c_static_wchar_string<1024> string;
    e_campaign_id campaign_id;
    e_map_id map_id;
    s_hopper_information hopper_information;
    s_level_datum level;
    switch (selection_type) {
    case _gui_selection_type_map: {
        const c_map_variant *map_variant =
            (const c_map_variant *)user_interface_game_settings_get_map_variant();
        if (map_variant != 0 && wcslen(map_variant->m_metadata.display_name) != 0)
            string.set(map_variant->m_metadata.display_name);
        else if (network_life_cycle_session_get_map(&campaign_id, &map_id)
                 && levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level))
            string.set(level.name);
        break;
    }
    case _gui_selection_type_level: {
        if (network_life_cycle_session_get_map(&campaign_id, &map_id)
            && levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level))
            string.set(level.name);
        break;
    }
    case _gui_selection_type_difficulty: {
        c_static_wchar_string<1024> title_string;
        c_static_wchar_string<1024> description;
        if (c_gui_difficulty_selected_item::find_title_and_description(
                user_interface_game_settings_get_campaign_difficulty(), &title_string, &description))
            string.set(title_string.m_string);
        break;
    }
    case _gui_selection_type_game_variant: {
        const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
        if (game_variant != 0)
            string.set(game_variant->get_name());
        break;
    }
    case _gui_selection_type_hopper: {
        unsigned short hopper = network_squad_session_get_hopper();
        if (hopper != 0xffff && ::user_interface_matchmaking_get_hopper_information(hopper, &hopper_information))
            string.set(reinterpret_cast<const wchar_t *>(hopper_information.name));
        break;
    }
    case _gui_selection_type_network_mode: {
        c_static_wchar_string<1024> advertisement_string;
        int string_id;
        switch (user_interface_networking_get_session_advertisement()) {
        case _network_advertise_xbox_live_public: string_id = _string_id_gui__network_mode_xbox_live_advertise_anyone; break;
        case _network_advertise_xbox_live_friends_only: string_id = _string_id_gui__network_mode_xbox_live_advertise_friends; break;
        case _network_advertise_xbox_live_invite_only: string_id = _string_id_gui__network_mode_xbox_live_advertise_invite_only; break;
        case _network_advertise_system_link: string_id = _string_id_gui__network_mode_system_link_advertise; break;
        case _network_advertise_nothing: string_id = _string_id_gui__network_mode_offline; break;
        // match: 0x4b9108: unreachable hint omits dead branch check
        default: __assume(0);
        }
        if (user_interface_global_string_get(string_id, (unsigned short *)advertisement_string.m_string))
            string.set(advertisement_string.get_string());
        break;
    }
    case _gui_selection_type_film: {
        s_saved_film_description *film = ((s_saved_film_description *)::user_interface_game_settings_get_film());
        if (film != 0 && film->category != _saved_film_category_none && film->category != _saved_film_category_invalid)
            string.set(film->film_name);
        break;
    }
    default:
        // match: 0x4b9108: unreachable hint omits dead branch check
        __assume(0);
    }
    string.copy_to(title, buffer_count);
    return true;
}

// @address 0x4b9358 ?get_selected_item_category_id@c_gui_pregame_setup_manager@@QAAJW4e_gui_selected_item_type@@@Z
long c_gui_pregame_setup_manager::get_selected_item_category_id(e_gui_selected_item_type selection_type)
{
    long result = -1;
    s_hopper_information hopper_information;
    if (m_selected_from_recent_list[selection_type] == 0) {
        switch (selection_type) {
        case _gui_selection_type_map: {
            e_campaign_id campaign;
            e_map_id map;
            if (network_life_cycle_session_get_map(&campaign, &map)) result = map;
            break;
        }
        case _gui_selection_type_film:
            break;
        case _gui_selection_type_level: {
            e_map_id map;
            e_campaign_id campaign;
            if (network_life_cycle_session_get_map(&campaign, &map)) result = campaign;
            break;
        }
        case _gui_selection_type_difficulty:
            result = user_interface_game_settings_get_campaign_difficulty();
            break;
        case _gui_selection_type_game_variant: {
            const c_game_variant *variant = user_interface_game_settings_get_game_variant();
            if (variant != 0) result = variant->get_game_engine_index();
            break;
        }
        case _gui_selection_type_hopper: {
            unsigned short hopper;
            result = -1;
            hopper = network_squad_session_get_hopper();
            if (hopper != 0xffff) {
                if (::user_interface_matchmaking_get_hopper_information(hopper, &hopper_information))
                    result = hopper_information.category_identifier;
            }
            break;
        }
        case _gui_selection_type_network_mode: {
            e_gui_network_session_advertisement_mode mode = user_interface_networking_get_session_advertisement();
            switch ((unsigned int)mode) {
            case _network_advertise_xbox_live_public:
            case _network_advertise_xbox_live_friends_only:
            case _network_advertise_xbox_live_invite_only: result = 0; break;
            case _network_advertise_system_link: result = 1; break;
            case _network_advertise_nothing: result = 2; break;
            // match: 0x4b9358: unreachable hint omits dead branch check
            default: __assume(0);
            }
            break;
        }
        default:
            // match: 0x4b9358: unreachable hint omits dead branch check
            __assume(0);
        }
    }
    return result;
}

// @address 0x4b9fc0 ?change_advertisement_mode@c_gui_pregame_setup_manager@@AAAXW4e_gui_network_session_advertisement_mode@@W4e_network_session_class@@1J@Z
void c_gui_pregame_setup_manager::change_advertisement_mode(e_gui_network_session_advertisement_mode advertisement_mode,
    e_network_session_class current_session_class, e_network_session_class desired_session_class, long source_screen_index_to_dispose)
{
    if (current_session_class != desired_session_class && user_interface_squad_get_machine_count() > 1) {
        void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
        if (memory == 0) return;
        c_load_dialog_screen_message *message = new (memory) c_load_dialog_screen_message(k_any_controller, _console_window, _string_id_gui__top_most, _string_id_gui_dialog__action_will_cause_leave_party, _string_id_gui__pregame_setup_manager);
        if (message == 0) return;
        message->set_dispose_on_success_screen_index(source_screen_index_to_dispose);
        m_network_mode_change_request = advertisement_mode;
        ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
        return;
    }
    user_interface_networking_set_session_advertisement(advertisement_mode);
    if (advertisement_mode == _network_advertise_xbox_live_public || advertisement_mode == _network_advertise_xbox_live_friends_only || advertisement_mode == _network_advertise_xbox_live_invite_only)
        global_preferences_set_xbox_live_private_privacy_setting(advertisement_mode);
    if (source_screen_index_to_dispose != -1) {
        c_gui_screen_widget *screen = g_window_manager.get_screen_by_screen_index(source_screen_index_to_dispose);
        if (screen) {
            screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        }
    }
}

static __forceinline bool gui_pregame_setup_manager_get_local_user_identifier(long index, s_player_identifier *key, bool any_state)
{
    s_player_slot *slots = g_network_session_interface_local_users;
    bool result = any_state ? slots[index].state != _network_session_interface_user_state_none : slots[index].state == _network_session_interface_user_state_exists;
    if (result)
        memcpy(key, slots[index].key, sizeof(slots[index].key));
    return result;
}

static __forceinline bool gui_pregame_setup_manager_is_local_user_online_enabled(long index)
{
    return g_network_session_interface_local_users[index].online_enabled;
}

static __forceinline bool gui_pregame_setup_manager_is_everyone_online_enabled()
{
    bool result = true;
    for (long index = 0; index < 4; index++)
    {
        s_player_identifier identifier;
        if (gui_pregame_setup_manager_get_local_user_identifier(index, &identifier, false) &&
            !gui_pregame_setup_manager_is_local_user_online_enabled(index))
        {
            result = false;
            break;
        }
    }
    return result;
}

// @address 0x4ba0b0 ?set_default_privacy@c_gui_pregame_setup_manager@@CAXW4e_gui_game_mode@@_N@Z
void c_gui_pregame_setup_manager::set_default_privacy(e_gui_game_mode, bool squad_is_new)
{
    bool everyone_online = gui_pregame_setup_manager_is_everyone_online_enabled() && online_is_connected_to_live();
    int mode = _network_advertise_nothing;
    if (squad_is_new) {
        if (everyone_online) mode = global_preferences_get_xbox_live_private_privacy_setting();
    } else {
        e_network_session_class session_class = network_squad_session_get_session_class();
        if (session_class == _network_session_class_xbox_live) mode = global_preferences_get_xbox_live_private_privacy_setting();
        else if (session_class == _network_session_class_system_link) mode = _network_advertise_system_link;
    }
    if (user_interface_networking_get_session_advertisement() != mode) user_interface_networking_set_session_advertisement(mode);
}

static __forceinline bool pregame_setup_controller_in_use(const c_controller_interface *controller)
{
    return ((const c_controller_interface *)controller)->is_signed_in_to_machine() || _rotl(controller->m_state_flags, 32 - _temporary_bit) & 1;
}
// @address 0x1aa7a8 ??0game_options@@QAA@XZ
// @address 0x1ac280 ?game_state_read_game_options_from_persistent_storage_blocking@@YA_NW4e_controller_index@@PAUgame_options@@@Z
// XDK C++03 unions cannot contain game_options or c_game_variant constructors.
// These overlapping buffers are filled by the storage and setup APIs.

// @address 0x4ba4e8 gui_pregame_setup_manager_restore_game_setup_internal
extern "C" void gui_pregame_setup_manager_restore_game_setup_internal(c_gui_pregame_setup_manager *manager, s_gui_single_game_setup_storage *storage)
{
    unsigned char *item_locked = manager->m_selected_from_recent_list;
    s_pregame_setup_work work_data;
    char (&map_name)[256] = work_data.map_name;
    c_game_variant &variant = work_data.variant();
    s_level_datum &level = work_data.level;
    u_options_buffer &options_buffer = work_data.options_buffer;
    s_gui_single_game_setup_storage &request = work_data.request;
    for (unsigned int remaining = 8; remaining != 0; --remaining)
        *item_locked++ = false;
    if (!network_squad_session_set_ui_game_mode((e_gui_game_mode)storage->game_mode))
        return;
    request.game_mode = storage->game_mode;
    switch (request.game_mode) {
    case _gui_game_setup_mode_campaign: {
        s_gui_game_setup_storage::s_campaign_settings *campaign = &storage->campaign();
        long campaign_id = _campaign_id_default;
        long map_id = 0xbbd;
        long difficulty = -1;
        long primary_skulls = 0;
        long secondary_skulls = 0;
        long metagame_scoring = _metagame_off;
        unsigned short insertion_point = 0;
        bool setup_valid = false;
        const long max_coop_players = saved_game_files_get_max_coop_players();
        long target_players = 0;
        if (user_interface_squad_exists()) {
            long total = user_interface_squad_get_player_count();
            if (total == 0) {
                for (long i = 0; i < 4; ++i) {
                    if (pregame_setup_controller_in_use(controller_get((e_controller_index)i)))
                        ++target_players;
                }
            } else if (total >= 1 && total <= max_coop_players && user_interface_squad_get_local_player_count() == total) {
                target_players = total;
            }
        } else {
            for (long i = 0; i < 4; ++i) {
                if (pregame_setup_controller_in_use(controller_get((e_controller_index)i)))
                    ++target_players;
            }
        }
        if (target_players >= 1 && target_players <= max_coop_players) {
            long preferred = g_user_interface_globals.m_reload_from_persistent_storage_controller_at_next_map_load.peek();
            if ((unsigned long)preferred < k_number_of_controllers &&
                pregame_setup_controller_in_use(controller_get((e_controller_index)preferred)) &&
                saved_game_files_controller_can_persist(preferred))
            {
                new (&options_buffer) game_options;
                if (saved_game_files_read_game_options_for_player_count(
                        (e_controller_index)preferred, target_players, (game_options *)&options_buffer))
                {
                    setup_valid = true;
                    campaign_id = options_buffer.options().campaign_id;
                    map_id = options_buffer.options().map_id;
                    difficulty = options_buffer.options().campaign_difficulty;
                    primary_skulls = options_buffer.options().campaign_active_primary_skulls;
                    secondary_skulls = options_buffer.options().campaign_active_secondary_skulls;
                    metagame_scoring = options_buffer.options().campaign_metagame_scoring;
                    insertion_point = options_buffer.options().campaign_insertion_point;
                }
            }
            for (long controller_index = 0; !setup_valid && controller_index < k_number_of_controllers; controller_index++) {
                if (controller_index == preferred)
                    continue;
                c_controller_interface *controller = controller_get((e_controller_index)controller_index);
                if (pregame_setup_controller_in_use(controller) &&
                    saved_game_files_controller_can_persist(controller_index))
                {
                    new (&options_buffer) game_options;
                    if (saved_game_files_read_game_options_for_player_count(
                            (e_controller_index)controller_index, target_players, (game_options *)&options_buffer))
                    {
                        setup_valid = true;
                        campaign_id = options_buffer.options().campaign_id;
                        map_id = options_buffer.options().map_id;
                        difficulty = options_buffer.options().campaign_difficulty;
                        primary_skulls = options_buffer.options().campaign_active_primary_skulls;
                        secondary_skulls = options_buffer.options().campaign_active_secondary_skulls;
                        metagame_scoring = options_buffer.options().campaign_metagame_scoring;
                        insertion_point = options_buffer.options().campaign_insertion_point;
                        break;
                    }
                }
            }
        }
        if (!setup_valid) {
            if (!(campaign->valid && campaign->campaign_id >= 0
                && campaign->difficulty >= 0 && campaign->difficulty < k_campaign_difficulty_levels_count && campaign->map_id >= 0)) {
                request.campaign().campaign_id = _campaign_id_default;
                request.campaign().map_id = _map_id_first;
                request.campaign().difficulty = _campaign_difficulty_level_normal;
                request.campaign().valid = 1;
                global_preferences_update_last_game_setup(&request);
                campaign = &request.campaign();
            }
            difficulty = campaign->difficulty;
            if (campaign->campaign_id == _campaign_id_default && campaign->map_id == _map_id_first) {
                campaign_id = _campaign_id_default;
                map_id = 0xbbd;
            }
            else if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, campaign->map_id, &level)
                && (bool)((level.flags >> _level_visible_in_ui) & 1)) {
                for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++) {
                    c_controller_interface *controller = controller_get((e_controller_index)controller_index);
                    if (controller->in_use()) {
                        short insertion = levels_get_campaign_level_index(campaign->campaign_id, campaign->map_id);
                        bool usable = false;
                        if (insertion >= 0 && insertion < 32)
                            usable = (((1 << (insertion & 31)) & ((unsigned long *)controller)[(insertion >> 5) + 41]) != 0);
                        if (usable) {
                            campaign_id = campaign->campaign_id;
                            map_id = campaign->map_id;
                            break;
                        }
                    }
                }
            }
        }
        user_interface_set_desired_multiplayer_mode(_network_session_class_offline);
        bool map_set = false;
        levels_get_path(campaign_id, map_id, map_name, 256);
        if (map_name[0])
            map_set = network_squad_session_set_map((e_campaign_id)campaign_id, (e_map_id)map_id, map_name);
        if (!map_set) {
            levels_get_path(_campaign_id_default, _map_id_first, map_name, 256);
            if (map_name[0])
                network_squad_session_set_map(_campaign_id_default, _map_id_first, map_name);
        }
        network_squad_session_set_campaign_difficulty((e_campaign_difficulty_level)difficulty);
        network_squad_session_set_campaign_metagame_scoring(metagame_scoring);
        network_squad_session_set_campaign_active_primary_skulls(primary_skulls);
        network_squad_session_set_campaign_active_secondary_skulls(secondary_skulls);
        network_squad_session_set_campaign_insertion_point(insertion_point);
        break;
    }
    case _gui_game_setup_mode_multiplayer: {
        s_gui_game_setup_storage::s_multiplayer_settings *multiplayer = &storage->multiplayer();
        bool valid = true;
        valid = valid && multiplayer->valid;
        if (valid && multiplayer->game_variant_settings.only_local.valid)
            valid = valid && (multiplayer->game_variant_settings.only_local.location == -1 || (multiplayer->game_variant_settings.only_local.location >= 0 && multiplayer->game_variant_settings.only_local.location < k_gui_stored_item_location_count));
        valid = valid && game_engine_variant_is_valid(&multiplayer->game_variant_settings.variant);
        if (valid && multiplayer->map_variant_settings.only_local.valid)
            valid = valid && (multiplayer->map_variant_settings.only_local.location == -1 || (multiplayer->map_variant_settings.only_local.location >= 0 && multiplayer->map_variant_settings.only_local.location < k_gui_stored_item_location_count));
        valid = valid && map_variant_is_valid((const s_map_variant_validation *)&multiplayer->map_variant_settings.map_variant);
        if (!valid) {
            if (game_engine_tag_defined_variant_get_default_variant_count(_game_engine_type_slayer) > 0)
                game_engine_tag_defined_variant_get_built_in_variant(_game_engine_type_slayer, 0, &request.multiplayer().game_variant_settings.variant);
            else
                build_default_game_variant(&request.multiplayer().game_variant_settings.variant, _game_engine_type_slayer);
            memset(&request.multiplayer().game_variant_settings.only_local, 0, sizeof(s_gui_game_setup_storage::s_only_local));
            request.multiplayer().game_variant_settings.only_local.valid = true;
            request.multiplayer().game_variant_settings.only_local.location = _gui_stored_item_location_built_in;
            long map = levels_get_default_multiplayer_map_id();

            request.multiplayer().map_variant_settings.map_variant.create_default((e_map_id)map);
            memset(&request.multiplayer().map_variant_settings.only_local, 0, sizeof(s_gui_game_setup_storage::s_only_local));
            request.multiplayer().map_variant_settings.only_local.valid = true;
            request.multiplayer().map_variant_settings.only_local.location = _gui_stored_item_location_none;
            request.multiplayer().valid = 1;
            global_preferences_update_last_game_setup(&request);
            multiplayer = &request.multiplayer();
        }
        user_interface_set_desired_multiplayer_mode(_network_session_class_system_link);
        if (!user_interface_squad_set_game_variant(&multiplayer->game_variant_settings.variant)) {
            variant.m_game_engine_index = _game_engine_type_none;
            memset(variant.m_variant_storage, 0, sizeof(variant.m_variant_storage));
            memset(variant.m_variant_storage, 0, sizeof(variant.m_variant_storage));
            if (game_engine_tag_defined_variant_get_default_variant_count(_game_engine_type_slayer) > 0)
                game_engine_tag_defined_variant_get_built_in_variant(_game_engine_type_slayer, 0, &variant);
            else
                build_default_game_variant(&variant, _game_engine_type_slayer);
            user_interface_squad_set_game_variant(&variant);
        }
        if (!user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)&multiplayer->map_variant_settings.map_variant)) {
            new (options_buffer.map_variant_space) c_map_variant();
            long map = levels_get_default_multiplayer_map_id();
            ((c_map_variant *)options_buffer.map_variant_space)->create_default((e_map_id)map);
            user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)options_buffer.map_variant_space);
        }
        break;
    }
    case _gui_game_setup_mode_matchmaking: {
        s_gui_game_setup_storage::s_matchmaking_settings *matchmaking = &storage->matchmaking();
        if (!matchmaking->valid) {
            request.matchmaking().valid = 1;
            request.matchmaking().hopper_id = 0xFFFF;
            global_preferences_update_last_game_setup(&request);
            matchmaking = &request.matchmaking();
        }
        long controller = _controller0;
        long next;
        const wchar_t *name;
        do {
            name = user_interface_controller_get_player_profile_name((e_controller_index)controller);
            if (name && wcslen(name)) {
                user_interface_session_set_name(name, name);
                break;
            }
            switch (controller + 1) {
            case 0: next = _controller0; break;
            case 1: next = _controller1; break;
            case 2: next = _controller2; break;
            case 3: next = _controller3; break;
            default: next = -1; break;
            }
            controller = next;
        } while (next != -1);
        ::user_interface_squad_set_start_mode(_network_game_start_mode_matchmaking);
        user_interface_matchmaking_set_hopper((short)matchmaking->hopper_id);
        break;
    }
    case _gui_game_setup_mode_mapeditor: {
        s_gui_game_setup_storage::s_mapeditor_settings *mapeditor = &storage->mapeditor();
        bool valid = true;
        valid = valid && mapeditor->valid;
        if (valid && mapeditor->map_variant_settings.only_local.valid)
            valid = valid && (mapeditor->map_variant_settings.only_local.location == -1 || (mapeditor->map_variant_settings.only_local.location >= 0 && mapeditor->map_variant_settings.only_local.location < k_gui_stored_item_location_count));
        valid = valid && map_variant_is_valid((const s_map_variant_validation *)&mapeditor->map_variant_settings.map_variant);
        if (!valid) {
            long map = levels_get_default_multiplayer_map_id();
            request.mapeditor().map_variant_settings.map_variant.create_default((e_map_id)map);
            memset(&request.mapeditor().map_variant_settings.only_local, 0, sizeof(s_gui_game_setup_storage::s_only_local));
            request.mapeditor().map_variant_settings.only_local.valid = true;
            request.mapeditor().map_variant_settings.only_local.location = _gui_stored_item_location_none;
            request.mapeditor().valid = 1;
            global_preferences_update_last_game_setup(&request);
            mapeditor = &request.mapeditor();
        }
        variant.m_game_engine_index = _game_engine_type_none;
        memset(variant.m_variant_storage, 0, sizeof(variant.m_variant_storage));
        memset(variant.m_variant_storage, 0, sizeof(variant.m_variant_storage));
        user_interface_set_desired_multiplayer_mode(_network_session_class_system_link);
        if (!user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)&mapeditor->map_variant_settings.map_variant)) {
            new (options_buffer.map_variant_space) c_map_variant();
            long map = levels_get_default_multiplayer_map_id();
            ((c_map_variant *)options_buffer.map_variant_space)->create_default((e_map_id)map);
            user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)options_buffer.map_variant_space);
        }
        if (game_engine_tag_defined_variant_get_default_variant_count(_game_engine_type_sandbox) > 0) {
            game_engine_tag_defined_variant_get_built_in_variant(_game_engine_type_sandbox, 0, &variant);
            user_interface_squad_set_game_variant(&variant);
        }
        else {
            build_default_game_variant(&variant, _game_engine_type_sandbox);
            user_interface_squad_set_game_variant(&variant);
        }
        break;
    }
    case _gui_game_setup_mode_theater: {
        memset(&request.theater().film_description, 0, sizeof(request.theater().film_description));
        request.theater().film_description.category = _saved_film_category_none;
        request.theater().film_description.campaign_id = -1;
        request.theater().film_description.map_id = -1;
        request.theater().film_description.difficulty = _campaign_difficulty_level_normal;
        request.theater().film_description.controller_index = -1;
        request.theater().valid = 1;
        global_preferences_update_last_game_setup(&request);
        long controller = _controller0;
        long next;
        const wchar_t *name;
        do {
            name = user_interface_controller_get_player_profile_name((e_controller_index)controller);
            if (name && wcslen(name)) {
                user_interface_session_set_name(name, name);
                break;
            }
            switch (controller + 1) {
            case 0: next = _controller0; break;
            case 1: next = _controller1; break;
            case 2: next = _controller2; break;
            case 3: next = _controller3; break;
            default: next = -1; break;
            }
            controller = next;
        } while (next != -1);
        ::user_interface_squad_set_start_mode(_network_game_start_mode_film);
        e_network_session_class session_class = network_squad_session_get_session_class();
        user_interface_squad_set_film_internal(&request.theater().film_description.category, session_class == _network_session_class_xbox_live);
        break;
    }
    // match: 0x4ba4e8: unreachable hint omits dead branch check
    default: __assume(0);
    }
    for (long controller = 0; controller < k_number_of_controllers; controller++)
        user_interface_controller_update_network_properties((e_controller_index)controller);
}

// @address 0x4df538 parse_xml_lobby_theater_map
extern "C" bool parse_xml_lobby_theater_map(void *context, wchar_t *buffer, long buffer_length)
{
    bool result = false;
    s_saved_film_description *film = ((s_saved_film_description *)::user_interface_game_settings_get_film());
    if (film)
    {
        if (film->category != _saved_film_category_none && film->category != _saved_film_category_invalid)
        {
            result = c_gui_pregame_setup_manager::get_selected_item_title(buffer, buffer_length, _gui_selection_type_map);
        }
    }
    return result;
}

// @address 0x9a3c0 ?ustrnzcpy@@YAPA_WPA_WPB_WJ@Z
// @address 0x505410 ?find_title_and_description@c_gui_difficulty_selected_item@@SA_NW4e_campaign_difficulty_level@@PAV?$c_static_wchar_string@$0EAA@@@1@Z
// @address 0x3cb2b0 ?network_life_cycle_session_get_map@@YA_NPAW4e_campaign_id@@PAW4e_map_id@@@Z
// @address 0x4ac720 ?network_squad_session_get_hopper@@YAGXZ
// @address 0x484620 ?user_interface_game_settings_get_campaign_difficulty@@YA?AW4e_campaign_difficulty_level@@XZ
// @address 0x3cb590 ?user_interface_game_settings_get_game_variant@@YAPBVc_game_variant@@XZ
// @address 0x3cb710 user_interface_game_settings_get_map_variant
// @address 0x1f7700 levels_try_and_get_by_map_id
// @address 0x1cfd40 ?set@?$c_static_wchar_string@$0EAA@@@QAAXPB_W@Z
// @address 0x49a850 user_interface_global_string_get
// @address 0x490570 ?user_interface_networking_get_session_advertisement@@YA?AW4e_gui_network_session_advertisement_mode@@XZ

// @address 0x490040 user_interface_networking_enter_pregame_location
bool user_interface_networking_enter_pregame_location(long lobby)
{
    bool success = true;
    bool is_new_session = false;
    if (!user_interface_squad_exists())
    {
        success = user_interface_create_new_squad(
            gui_pregame_setup_manager_is_everyone_online_enabled() && online_is_connected_to_live() ? _network_session_class_xbox_live : _network_session_class_offline);
        is_new_session = true;
    }
    if (success)
    {
        success = false;
        if (network_squad_session_set_ui_game_mode((e_gui_game_mode)lobby))
        {
            gui_pregame_setup_manager_restore_from_last(&g_gui_pregame_setup_manager, lobby);
            if (user_interface_squad_exists())
            {
                c_gui_pregame_setup_manager::set_default_privacy((e_gui_game_mode)lobby, is_new_session);
                success = true;
            }
        }
        g_gui_pregame_setup_manager.m_start_countdown_when_ready = false;
    }
    return success;
}

// @address 0x4ba2b8 gui_pregame_setup_manager_save_game_setup
extern "C" void gui_pregame_setup_manager_save_game_setup(
    long game_mode, const s_gui_game_setup_storage *previous_storage, s_gui_single_game_setup_storage *out_storage)
{
    switch (game_mode)
    {
    case _gui_game_setup_mode_campaign:
    {
        s_gui_game_setup_storage::s_campaign_settings *campaign = &out_storage->campaign();
        network_life_cycle_session_get_map((e_campaign_id *)&campaign->campaign_id, (e_map_id *)&campaign->map_id);
        campaign->difficulty = user_interface_game_settings_get_campaign_difficulty();
        campaign->valid = 1;
        break;
    }
    case _gui_game_setup_mode_multiplayer:
    {
        s_gui_game_setup_storage::s_multiplayer_settings *multiplayer = &out_storage->multiplayer();
        const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
        const c_map_variant *map_variant = (const c_map_variant *)user_interface_game_settings_get_map_variant();
        multiplayer->game_variant_settings.only_local.valid = false;
        if (game_variant != 0)
        {
            multiplayer->game_variant_settings.variant.copy_from_and_validate(game_variant);
            if (previous_storage->multiplayer.game_variant_settings.variant.is_equal_to(game_variant))
                memcpy(&multiplayer->game_variant_settings.only_local, &previous_storage->multiplayer.game_variant_settings.only_local,
                    sizeof(multiplayer->game_variant_settings.only_local));
        }
        multiplayer->map_variant_settings.only_local.valid = false;
        if (map_variant != 0)
        {
            memcpy(&multiplayer->map_variant_settings.map_variant, map_variant, sizeof(*map_variant));
            // The original compares the first map with itself, so this is always true.
            if (map_variant_is_equal_to(&previous_storage->multiplayer.map_variant_settings.map_variant, map_variant))
                memcpy(&multiplayer->map_variant_settings.only_local, &previous_storage->multiplayer.map_variant_settings.only_local,
                    sizeof(multiplayer->map_variant_settings.only_local));
        }
        else
        {
            multiplayer->map_variant_settings.map_variant.create_default((e_map_id)levels_get_default_multiplayer_map_id());
        }
        multiplayer->valid = 1;
        break;
    }
    case _gui_game_setup_mode_matchmaking:
    {
        s_gui_game_setup_storage::s_matchmaking_settings *matchmaking = &out_storage->matchmaking();
        matchmaking->hopper_id = network_squad_session_get_hopper();
        matchmaking->valid = 1;
        break;
    }
    case _gui_game_setup_mode_mapeditor:
    {
        s_gui_game_setup_storage::s_mapeditor_settings *mapeditor = &out_storage->mapeditor();
        const c_map_variant *map_variant = (const c_map_variant *)user_interface_game_settings_get_map_variant();
        mapeditor->map_variant_settings.only_local.valid = false;
        if (map_variant != 0)
        {
            memcpy(&mapeditor->map_variant_settings.map_variant, map_variant, sizeof(*map_variant));
            if (map_variant_is_equal_to(&previous_storage->mapeditor.map_variant_settings.map_variant, map_variant))
                memcpy(&mapeditor->map_variant_settings.only_local, &previous_storage->mapeditor.map_variant_settings.only_local,
                    sizeof(mapeditor->map_variant_settings.only_local));
        }
        else
        {
            mapeditor->map_variant_settings.map_variant.create_default((e_map_id)levels_get_default_multiplayer_map_id());
        }
        mapeditor->valid = 1;
        break;
    }
    case _gui_game_setup_mode_theater:
    {
        s_gui_game_setup_storage::s_theater_settings *theater = &out_storage->theater();
        const s_saved_film_description *film = ((s_saved_film_description *)::user_interface_game_settings_get_film());
        if (film != 0)
        {
            memcpy(&theater->film_description, film, sizeof(*film));
            theater->valid = 1;
        }
        break;
    }
    }
}

__forceinline e_gui_selected_item_type c_gui_selected_item::get_selection_type() const
{
    return m_selection_type;
}


static __forceinline bool gui_pregame_setup_manager_any_online_user()
{
    bool result = false;
    for (long user_index = 0; user_index < 4; user_index++)
    {
        if (online_cached_user_is_silver_or_gold(user_index))
        {
            result = true;
            break;
        }
    }
    return result;
}


// @address 0x4b9468 ?set_selected_item@c_gui_pregame_setup_manager@@QAAXW4e_controller_index@@PBVc_gui_selected_item@@_NJ@Z
void c_gui_pregame_setup_manager::set_selected_item(
    e_controller_index controller_index, const c_gui_selected_item *selected_item, bool selected_from_recent_list, long source_screen_index_to_dispose)
{
    const c_gui_simple_selected_item *selection = (const c_gui_simple_selected_item *)selected_item;
    const c_gui_pregame_selected_item_calls *calls = (const c_gui_pregame_selected_item_calls *)selected_item;
    const s_gui_game_setup_storage *last_setup = global_preferences_get_game_setup_storage();
    bool setup_changed = false;
    s_gui_single_game_setup_storage setup;
    setup.game_mode = network_life_cycle_squad_session_get_ui_game_mode();
    switch (selected_item->get_selection_type())
    {
    case _gui_selection_type_level:
    {
        s_level_datum level;
        if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, ((const c_gui_level_selected_item *)selected_item)->m_map_id, &level)
            && test_bit(level.flags, _level_visible_in_ui)
           
                && user_interface_squad_set_map(
                    (e_campaign_id)((const c_gui_level_selected_item *)selected_item)->m_campaign_id,
                    (e_map_id)((const c_gui_level_selected_item *)selected_item)->m_map_id))
        {
            setup.campaign() = last_setup->campaign;
            setup_changed = true;
            setup.campaign().campaign_id = ((const c_gui_level_selected_item *)selected_item)->m_campaign_id;
            setup.campaign().map_id = ((const c_gui_level_selected_item *)selected_item)->m_map_id;
            m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
            network_squad_session_set_campaign_insertion_point(((const c_gui_level_selected_item *)selected_item)->m_insertion_point);
        }
        else
        {
            user_interface_play_sound(_ui_global_sound_effect_failure, -1);
        }
        break;
    }
    case _gui_selection_type_difficulty:
        if (network_squad_session_set_campaign_difficulty((e_campaign_difficulty_level)((const c_gui_difficulty_selected_item *)selected_item)->m_difficulty))
        {
            setup.campaign() = last_setup->campaign;
            setup_changed = true;
            setup.campaign().difficulty = ((const c_gui_difficulty_selected_item *)selected_item)->m_difficulty;
            m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
        }
        else
        {
            user_interface_play_sound(_ui_global_sound_effect_failure, -1);
        }
        break;
    case _gui_selection_type_map:
    {
        s_gui_game_setup_storage::s_map_variant_settings *map_setup;
        if (setup.game_mode == _gui_game_setup_mode_multiplayer)
        {
            memcpy(setup.multiplayer_storage, &last_setup->multiplayer, sizeof(setup.multiplayer_storage));
            map_setup = &setup.multiplayer().map_variant_settings;
        }
        else
        {
            memcpy(setup.mapeditor_storage, &last_setup->mapeditor, sizeof(setup.mapeditor_storage));
            map_setup = &setup.mapeditor().map_variant_settings;
        }
        c_map_variant *map_variant = &map_setup->map_variant;
        setup_changed = true;
        memset(&map_setup->only_local, 0, sizeof(map_setup->only_local));
        map_setup->only_local.valid = true;
        map_setup->only_local.location = calls->get_location();
        switch (map_setup->only_local.location)
        {
        case _gui_stored_item_location_saved_game_file:
        case _gui_stored_item_location_autosave_queue:
            ((const c_gui_map_selected_item *)selected_item)->get_map_variant(map_variant);
            calls->get_name(map_setup->only_local.file_path, 256);
            break;
        default:
            map_variant->create_default((e_map_id)selection->m_metadata.map_id);
            map_setup->only_local.file_path[0] = 0;
            break;
        }
        controller_get((e_controller_index)controller_index)->get_player_identifier(&map_setup->only_local.owner);
        if (map_variant_is_valid((const s_map_variant_validation *)map_variant))
        {
            if (user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)map_variant))
            {
                m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
            }
            else
            {
                user_interface_play_sound(_ui_global_sound_effect_failure, -1);
            }
            break;
        }
        g_gui_error_manager.post_error(_string_id_gui_alert__pregame_selected_map_variant_invalid, k_any_controller, false);
        source_screen_index_to_dispose = -1;
        break;
    }
    case _gui_selection_type_game_variant:
    {
        c_game_variant game_variant;
        if (!((const c_gui_game_variant_selected_item *)selected_item)->get_game_variant(&game_variant))
            break;
        if (network_life_cycle_squad_local_peer_is_leader())
        {
            if (game_engine_variant_is_valid(&game_variant))
            {
                if (user_interface_squad_set_game_variant(&game_variant))
                {
                    setup.multiplayer() = last_setup->multiplayer;
                    setup_changed = true;
                    memset(&setup.multiplayer().game_variant_settings.only_local, 0, sizeof(setup.multiplayer().game_variant_settings.only_local));
                    setup.multiplayer().game_variant_settings.only_local.valid = true;
                    game_variant_copy_from_unsafe(&setup.multiplayer().game_variant_settings.variant, &game_variant);
                    setup.multiplayer().game_variant_settings.only_local.location = calls->get_location();
                    calls->get_name(setup.multiplayer().game_variant_settings.only_local.file_path, 256);
                    controller_get((e_controller_index)controller_index)->get_player_identifier(&setup.multiplayer().game_variant_settings.only_local.owner);
                    m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
                }
                else
                {
                    user_interface_play_sound(_ui_global_sound_effect_failure, -1);
                }
                break;
            }
            g_gui_error_manager.post_error(_string_id_gui_alert__pregame_selected_game_variant_invalid, k_any_controller, false);
            source_screen_index_to_dispose = -1;
            break;
        }
        user_interface_play_sound(_ui_global_sound_effect_failure, -1);
        break;
    }
    case _gui_selection_type_network_mode:
    {
        e_network_session_class session_class = network_squad_session_get_session_class();
        switch (((const c_gui_network_mode_selected_item *)selected_item)->m_network_choice)
        {
        case _network_mode_choice_xbox_live_advertise_public:
            if (gui_pregame_setup_manager_any_online_user() && !online_is_connected_to_live())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__switched_to_live_with_no_live_connection, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            change_advertisement_mode(_network_advertise_xbox_live_public, session_class, _network_session_class_xbox_live, source_screen_index_to_dispose);
            source_screen_index_to_dispose = -1;
            break;
        case _network_mode_choice_xbox_live_advertise_friends:
            if (gui_pregame_setup_manager_any_online_user() && !online_is_connected_to_live())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__switched_to_live_with_no_live_connection, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            change_advertisement_mode(_network_advertise_xbox_live_friends_only, session_class, _network_session_class_xbox_live, source_screen_index_to_dispose);
            source_screen_index_to_dispose = -1;
            break;
        case _network_mode_choice_xbox_live_advertise_invite_only:
            if (gui_pregame_setup_manager_any_online_user() && !online_is_connected_to_live())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__switched_to_live_with_no_live_connection, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            change_advertisement_mode(_network_advertise_xbox_live_invite_only, session_class, _network_session_class_xbox_live, source_screen_index_to_dispose);
            source_screen_index_to_dispose = -1;
            break;
        case _network_mode_choice_system_link_advertise:
            if (get_alpha_is_internal_beta())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__alpha_network_mode_disabled, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            change_advertisement_mode(_network_advertise_system_link, session_class, _network_session_class_system_link, source_screen_index_to_dispose);
            source_screen_index_to_dispose = -1;
            break;
        case _network_mode_choice_offline:
            if (get_alpha_is_internal_beta())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__alpha_network_mode_disabled, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            change_advertisement_mode(_network_advertise_nothing, session_class, _network_session_class_offline, source_screen_index_to_dispose);
            source_screen_index_to_dispose = -1;
            break;
        case _network_mode_choice_system_link_browse:
        {
            if (get_alpha_is_internal_beta())
            {
                g_gui_error_manager.post_error(_string_id_gui_alert__alpha_network_mode_disabled, controller_index, false);
                source_screen_index_to_dispose = -1;
                break;
            }
            void *memory = user_interface_malloc_tracked(sizeof(c_load_game_browser_screen_message), 0, 0);
            if (memory)
            {
                c_load_game_browser_screen_message *message = new (memory) c_load_game_browser_screen_message(_string_id_gui__game_browser,
                    controller_index, _console_window, _string_id_gui__top_most, 0, _browse_system_link);
                user_interface_messaging_post(message);
            }
            break;
        }
        }
        break;
    }
    case _gui_selection_type_hopper:
        if (user_interface_matchmaking_set_hopper(((const c_gui_hopper_selected_item *)selected_item)->m_information.hopper_identifier))
        {
            setup_changed = true;
            setup.matchmaking() = last_setup->matchmaking;
            user_interface_matchmaking_squad_set_search_preference(_matchmaking_search_preference_none);
            setup.matchmaking().hopper_id = ((const c_gui_hopper_selected_item *)selected_item)->m_information.hopper_identifier;
            m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
        }
        else
        {
            user_interface_play_sound(_ui_global_sound_effect_failure, -1);
        }
        break;
    case _gui_selection_type_film:
    {
        bool film_valid = true;
        setup.theater() = last_setup->theater;
        setup_changed = true;
        if (((const c_gui_saved_film_selected_item *)selected_item)
                ->get_film_details(&setup.theater().game_options, &setup.theater().length_in_ticks,
                    &setup.theater().start_tick))
        {
            setup.theater().location = calls->get_location();
            controller_get((e_controller_index)controller_index)->get_player_identifier(&setup.theater().owner);
            setup.theater().film_description.controller_index = controller_index;
            setup.theater().film_description.category = ((const c_gui_saved_film_selected_item *)selected_item)->get_saved_film_category();
            setup.theater().film_description.campaign_id = selection->m_metadata.campaign_id;
            setup.theater().film_description.difficulty = selection->m_metadata.campaign_difficulty;
            setup.theater().film_description.map_id = selection->m_metadata.map_id;
            setup.theater().film_description.length_seconds = selection->m_metadata.length_seconds;
            memset(setup.theater().film_description.film_path, 0, sizeof(setup.theater().film_description.film_path));
            calls->get_name(setup.theater().film_description.film_path, 256);
            memset(setup.theater().film_description.film_name, 0, sizeof(setup.theater().film_description.film_name));
            wchar_t *description = setup.theater().film_description.film_name;
            ustrnzcpy_inline(description, calls->get_description(), 128);
            m_selected_from_recent_list[selected_item->get_selection_type()] = selected_from_recent_list;
            if (saved_film_manager_film_valid(controller_index, setup.theater().film_description.film_path))
            {
                user_interface_squad_set_film_internal(&setup.theater().film_description, network_squad_session_get_session_class() == _network_session_class_xbox_live);
                network_squad_session_set_saved_film_game_options(setup.theater().length_in_ticks, setup.theater().start_tick, &setup.theater().game_options);
                if (setup.theater().game_options.campaign_id == -1)
                {
                    user_interface_squad_set_game_variant(&setup.theater().game_options.multiplayer_variant);
                    // TU2 (12070) 0x4b9468: a map variant that fails verification now fails the film.
                    if (setup.theater().game_options.map_variant.m_map_id != _map_id_none)
                    {
                        film_valid = user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)&setup.theater().game_options.map_variant);
                    }
                    else if (setup.theater().game_options.map_id != _map_id_none)
                    {
                        c_map_variant map_variant;
                        map_variant.create_default(setup.theater().game_options.map_id);
                        film_valid = user_interface_squad_set_multiplayer_map((s_user_interface_session_privacy_request *)&map_variant);
                    }
                    else
                    {
                        film_valid = false;
                    }
                }
                else
                {
                    user_interface_squad_set_map((e_campaign_id)setup.theater().game_options.campaign_id, setup.theater().game_options.map_id);
                    network_squad_session_set_campaign_difficulty((e_campaign_difficulty_level)setup.theater().game_options.campaign_difficulty);
                    network_squad_session_set_campaign_active_primary_skulls(setup.theater().game_options.campaign_active_primary_skulls);
                    network_squad_session_set_campaign_active_secondary_skulls(setup.theater().game_options.campaign_active_secondary_skulls);
                    network_squad_session_set_campaign_metagame_scoring(setup.theater().game_options.campaign_metagame_scoring);
                    network_squad_session_set_campaign_insertion_point(setup.theater().game_options.campaign_insertion_point);
                }
            }
            else
            {
                film_valid = false;
            }
        }
        else
        {
            film_valid = false;
        }
        if (!film_valid)
        {
            // TU2 (12070) 0x4b9468: a film that can't load is cleared from the squad (film type 6, empty),
            // and only the squad leader is shown the error.
            s_saved_film_description cleared_film;
            memset(&cleared_film, 0, sizeof(cleared_film));
            cleared_film.category = _saved_film_category_invalid;
            user_interface_squad_set_film_internal(&cleared_film, network_squad_session_get_session_class() == _network_session_class_xbox_live);
            if (::network_life_cycle_squad_local_peer_is_leader())
                g_gui_error_manager.post_error(_string_id_gui_alert__pregame_selected_film_invalid, k_any_controller, false);
            source_screen_index_to_dispose = -1;
        }
        break;
    }
    default:
        // match: 0x4b9468: unreachable hint omits dead branch check
        __assume(0);
    }
    if (setup_changed)
        global_preferences_update_last_game_setup(&setup);
    if (source_screen_index_to_dispose != -1)
    {
        c_gui_screen_widget *screen = g_window_manager.get_screen_by_screen_index(source_screen_index_to_dispose);
        if (screen)
        {
            screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        }
    }
}

c_gui_pregame_setup_manager g_gui_pregame_setup_manager;
