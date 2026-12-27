#ifndef INTERFACE_GUI_SCREENS_START_MENU_GUI_SCREEN_START_MENU_H
#define INTERFACE_GUI_SCREENS_START_MENU_GUI_SCREEN_START_MENU_H

// The start menu screen (Bungie's interface\gui_screens\start_menu\gui_screen_start_menu.cpp; the March 2007 debug
// build).
// load_pane takes the outgoing pane's translation and rotation, and
// load_start_menu_internal takes a trailing bool. The constructor, reconstruct
// and the pane load at
// 0x498880, which hands the four leading fields to every pane (c_start_menu_pane_screen_widget::setup).

#include "interface/c_gui_screen_widget.h"
#if !defined(_XBOX) || defined(__clang__)
#include "interface/gui_render_data_size_types.h"
#endif
#include "interface/screen_transition_types.h"
#include "memory/static_arrays.h"
#include "networking/online/online_service_record.h"
#include "shell/shell_types.h"

extern "C" long start_menu_screen_widget_get_current_game_pane_name(void);

class c_controller_input_message;

struct s_start_menu_breadcrumb
{
    long screen_id;
    long element_handle;

    __forceinline s_start_menu_breadcrumb() : screen_id(-1), element_handle(-1) {}
    __forceinline s_start_menu_breadcrumb(long screen_name, long item_index) : screen_id(screen_name), element_handle(item_index) {}
    __forceinline void reset() { screen_id = -1; element_handle = -1; }
};

class c_start_menu_screen_widget : public c_gui_screen_widget {
public:
    c_start_menu_screen_widget(long name);
    virtual ~c_start_menu_screen_widget() {}
    virtual void initialize(); // slot 2
    virtual void post_initialize(); // slot 3
    virtual void dispose(); // slot 4
    virtual void update(unsigned long current_milliseconds); // slot 23
    virtual void update_render_state(unsigned long current_milliseconds); // slot 24
    virtual void reconstruct(); // slot 34
    virtual void initialize_datasource(); // slot 35
    virtual bool process_message(const c_message *message); // slot 40
    virtual bool handle_controller_input_message(const c_controller_input_message *message); // slot 43
    virtual void transition_out_with_transition_type(long transition_out_type, e_screen_transition_type transition_type); // slot 48
#if !defined(_XBOX) || defined(__clang__)
protected:
    // Shares the alert screens' body (0x4c0e90): alert-sized render data.
    virtual e_render_data_size get_render_data_size() { return k_render_data_size_small; }
public:
#endif
    // Both loaders take a trailing bool; every caller passes 1 in it (online_guide_xenon,
    // gui_screen_pregame_selection). The bodies at 0x498ef0 / 0x499030 do not read it; both pass
    // load_start_menu_internal a constant true in its new last bool.
    static bool load_start_menu_for_service_record(e_controller_index controller_index, const s_player_identifier *target_player_identifier,
        const unsigned __int64 *target_player_xuid, const s_service_record_identity *service_record_identity, bool immediate);
    static bool load_start_menu_for_file_share(e_controller_index controller_index, const s_player_identifier *target_player_identifier,
        const unsigned __int64 *target_player_xuid, const s_service_record_identity *service_record_identity, long slot_index, bool immediate);
    static bool handle_global_start_button_press(const c_controller_input_message *controller_input_message);
    void back_out_current_pane();
    void load_pane_direct(long pane_to_load, e_screen_transition_type transition_type, long focus_on_load_list_name, long focus_on_load_element_handle, float camera_zoom, float camera_yaw);
    void load_pane(long pane_to_load, bool is_top_level_pane, e_screen_transition_type transition_type, long focus_on_load_list_name, long focus_on_load_element_handle,
        float appearance_camera_zoom, float appearance_camera_yaw);

    // Small helpers kept inline in their callers.
    __forceinline void set_target_player_id(const s_player_identifier *target_player_id) { m_owner_player_id = *target_player_id; }
    __forceinline void set_target_player_xuid(const unsigned __int64 *target_player_xuid) { m_target_player_xuid = *target_player_xuid; }
    __forceinline void set_service_record_identity(const s_service_record_identity *service_record_identity) { m_service_record_identity = *service_record_identity; }
    __forceinline void add_breadcrumb(const s_start_menu_breadcrumb *breadcrumb)
    {
        if (m_breadcrumbs.count() < 7)
            m_breadcrumbs.push_back(*breadcrumb);
    }

private:
    static bool load_start_menu_internal(e_controller_index controller_index, const s_player_identifier *target_player_identifier,
        const unsigned __int64 *target_player_xuid, const s_service_record_identity *service_record_identity,
        const s_start_menu_breadcrumb *initial_breadcrumbs, long initial_breadcrumb_count, bool load_even_if_already_present, bool show_transition);
    void update_pane();
    void clean_up_old_panes();

public:
    // Units read some of these directly; Bungie's access for data members is not attested.
    s_player_identifier m_owner_player_identifier;          // pane setup()'s first argument
    s_player_identifier m_owner_player_id;         // March: set_target_player_id
    unsigned __int64 m_target_player_xuid;                         // March: set_target_player_xuid
    s_service_record_identity m_service_record_identity;    // March: set_service_record_identity
    float m_old_film_playback_speed;                      // use: saved by initialize, restored by dispose
    c_static_stack<s_start_menu_breadcrumb, 8> m_breadcrumbs;
    long m_requested_pane;                                            // name of the current pane, -1 for none
    bool m_breadcrumb_to_load_valid;                                       // use: set by the back handler with m_breadcrumb_to_load
    s_start_menu_breadcrumb m_breadcrumb_to_load;
    bool m_is_rooted;                                 // use: update_pane found no breadcrumb (sidebar pane)
    bool m_wants_to_pause_game_time;                                      // use: update() pauses game time once, then clears it
};

typedef char start_menu_screen_widget_size[(sizeof(void *) != 4 || ((sizeof(c_start_menu_screen_widget) == 0x1b58) )) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/gui_screen_start_menu.cpp.


#endif // INTERFACE_GUI_SCREENS_START_MENU_GUI_SCREEN_START_MENU_H
