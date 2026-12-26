#ifndef INTERFACE_GUI_SCREENS_TERMINALS_GUI_SCREEN_TERMINALS_H
#define INTERFACE_GUI_SCREENS_TERMINALS_GUI_SCREEN_TERMINALS_H

// Functions defined in tu/interfacelibxbox/gui_screen_terminals.cpp.

#include <stddef.h>
#include "interface/c_gui_screen_widget.h"
#include "memory/static_arrays.h"
#include "game/players_global_data.h"

// Each difficulty occupies 0x38 bytes: three tag references surround the image selectors.
struct terminal_difficulty_setting
{
    s_tag_reference dummy_strings;
    s_tag_reference story_strings;
    unsigned short dummy_content_flags;
    unsigned short story_content_flags;
    unsigned short dummy_image_frame_index;
    unsigned short story_image_frame_index;
    s_tag_reference error_strings;
};
typedef char terminal_difficulty_definition_size[(sizeof(terminal_difficulty_setting) == 0x38) ? 1 : -1];


class c_gui_screen_terminal : public c_gui_screen_widget {
public:
    // values of c_gui_screen_terminal::m_state
    enum e_screen_state
    {
        _clear = 0,
        _dummy,
        _error,
        _story,
        k_screen_state_count
    };

    __forceinline c_gui_screen_terminal(long name) : c_gui_screen_widget(name)
    {
        m_terminal_index = NONE;
        m_screen_index = 0;
        m_state = _dummy;
        m_state_timer = 0;
        m_screen_timer = 0;
        m_reset = false;
        m_reset_scroll_timer = false;
        m_error_window_complete = false;
        m_error_line_index = 0;
        m_prescreen_delay_ticks = 0;
        m_error_scroll_start_time = 0;
    }
    virtual ~c_gui_screen_terminal() {}
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    __forceinline void initialize(long terminal_index)
    {
        m_terminal_index = terminal_index;
        m_played_untranslation = false;
        m_reset = true;
    }
    float get_scroll_rate() const;
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update(unsigned long current_milliseconds);

    long m_terminal_index;
    unsigned short m_screen_index;
    long m_state;
    short m_state_timer;
    short m_screen_timer;
    unsigned char m_reset;
    unsigned char m_reset_scroll_timer;
    short m_prescreen_delay_ticks;
    short m_error_page_index;
    // Reset to NONE when entering the reading state or advancing a page.
    short m_error_line_index;
    bool m_error_window_complete;
    bool m_played_untranslation;
    unsigned long m_error_scroll_start_time;
    c_static_wchar_string<1024> m_current_text;
    c_static_wchar_string<1024> m_garbled_text;
};
typedef char gui_screen_terminal_text_start_time_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_terminal, m_error_scroll_start_time) == 0x1aa4))) ? 1 : -1];
typedef char gui_screen_terminal_size[(sizeof(void *) != 4 || ((sizeof(c_gui_screen_terminal) == 0x2aa8))) ? 1 : -1];

extern "C" int gui_screen_terminal_set_screen_index(c_gui_screen_terminal *terminal, short selected_index);
extern "C" void gui_screen_terminal_update_text_scroll(c_gui_screen_terminal *terminal, long current_time);
extern "C" void gui_screen_terminal_update_translation(c_gui_screen_terminal *terminal, float time);
extern "C" void gui_screen_terminal_set_state(c_gui_screen_terminal *terminal, long state);

// Data the terminal screen reads (defined in gui_screen_terminals.cpp).
extern "C" {
extern const char *g_terminal_image_filenames[];
extern float k_terminal_first_page_text_rate;
extern wchar_t garble_characters[];
extern float k_max_translation_chance;
extern float k_min_translation_chance;
}
extern const long *screen_state_names[];

#include "game/players_globals_types.h"
#endif // INTERFACE_GUI_SCREENS_TERMINALS_GUI_SCREEN_TERMINALS_H
