// blamlibxbox/camera.obj: from the records 0x12a658 0x498d20
// @flags /TP /O2 /J
#include "shell/shell.h"
#include "main/main.h"
#include "camera/camera.h"



#include "interface/user_interface_window_manager.h"
#include "interface/c_gui_screen_widget.h"
#include "tag_files/string_ids.h"


static __forceinline long camera_get_screen_name(c_gui_screen_widget *screen)
{
#ifdef HALO3_64BIT
    return screen->get_name();
#else
    return *reinterpret_cast<long *>(reinterpret_cast<char *>(screen) + 64);
#endif
}


// @address 0x13a5c8 ?camera_input_inhibited@@YAEW4e_controller_index@@@Z
unsigned char camera_input_inhibited(e_controller_index controller_index)
{
    c_gui_screen_widget *responding_screen = g_window_manager.get_responding_screen(controller_index, 0);
    c_gui_screen_widget *named_screen = g_window_manager.get_screen_by_name(static_cast<e_window_index>(4), _string_id_gui__start_menu);
    int named_screen_ok = (named_screen != 0 && named_screen->transitioning_out() == 0);
    unsigned char named_screen_done = (unsigned char)named_screen_ok;
    int responding_unlisted;
    if (responding_screen == 0) {
        responding_unlisted = 0;
    } else {
        long screen_type = camera_get_screen_name(responding_screen);
        responding_unlisted = (screen_type != _string_id_gui__observer_camera_list_screen && screen_type != _string_id_gui__observer_camera_list_splitscreen && screen_type != _string_id_gui__saved_film_control_pad);
    }
    return (unsigned char)(((unsigned char)main_events_pending()) | named_screen_done | responding_unlisted);
}

// @address 0x4b0010 start_menu_screen_widget_close_start_menu
extern "C" void start_menu_screen_widget_close_start_menu(void)
{
    c_gui_screen_widget *screen = g_window_manager.get_screen_by_name(static_cast<e_window_index>(4), _string_id_gui__start_menu);
    if (screen != 0) {
        if (screen->transitioning_out() == 0) {
            screen->transition_out_with_transition_type(1, _screen_transition_type_normal);
        }
    }
}
