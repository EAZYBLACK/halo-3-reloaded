// port/probe/extra (port/GAME-CHANGES.md, "The Guide's menu sounds and hold-to-repeat"): the Guide's link to Halo 3's
// own menus, once per UI update (update_xenon_messages, on the game's thread, just after user_interface_controller_update
// has run the game's own menus' input). PC-only game code, compiled like a game unit; the console build has no such
// unit (on the console the system's Guide has sounds of its own).
//
//   - the menus' hold-to-repeat timing, the user interface shared globals' hold_delay, repeat_delay and
//     repeat_interval (event_manager_tab's), passed to the guide (guide_menu_timing) whenever they change: the guide's
//     lists repeat at the game's own pace (325, 500 and 100 ms in retail's tag);
//   - the sounds the guide queued since the last update (port/sdk/xam/guide.h: guide_sound_take), played as the
//     game's menus play theirs: user_interface_play_sound(effect, -1), the user interface sound effects tag's
//     references (no screen of the guide's overrides them), unspatialized at full volume.
#include <xtl.h>
#include "cseries/cseries.h"
#include "interface/user_interface.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/user_interface_sound.h"
#include "interface/user_interface_sound_effect_types.h"
#include "xam/guide.h"

// The guide's sounds are the game's effects (guide.h's enum guide_sound, by value).
#define GUIDE_MENU_SAME(guide, game) ((int)(guide) == (int)(game))
typedef char guide_menu_sound_check[
    (GUIDE_MENU_SAME(GUIDE_SOUND_ERROR, _ui_global_sound_effect_failure) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_VERTICAL_NAVIGATION, _ui_global_sound_effect_cursor_up_down) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_HORIZONTAL_NAVIGATION, _ui_global_sound_effect_cursor_left_right) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_A_BUTTON, _ui_global_sound_effect_button_a) && GUIDE_MENU_SAME(GUIDE_SOUND_B_BUTTON, _ui_global_sound_effect_button_b) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_START_BUTTON, _ui_global_sound_effect_button_start) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_LEFT_BUMPER, _ui_global_sound_effect_button_left_shoulder) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_RIGHT_BUMPER, _ui_global_sound_effect_button_right_shoulder) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_LEFT_TRIGGER, _ui_global_sound_effect_button_left_trigger) &&
     GUIDE_MENU_SAME(GUIDE_SOUND_RIGHT_TRIGGER, _ui_global_sound_effect_button_right_trigger) &&
     // effect 18 (the header's _ui_global_sound_effect_rank_up) is what gui_screen_spartan_rank_dialog_initialize plays
     GUIDE_MENU_SAME(GUIDE_SOUND_RANK_UP, _ui_global_sound_effect_rank_up) && GUIDE_SOUND_PARTY_UP == 19 && GUIDE_SOUNDS > 0)
        ? 1
        : -1];
#undef GUIDE_MENU_SAME

extern "C" void guide_menu_update(void)
{
    const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
    if (globals == NULL)
        return; // no UI globals (between maps): nothing can play; a sound waiting goes stale (guide_sound_take)
    static long s_hold_delay = -1;
    static unsigned long s_repeat_delay, s_repeat_interval;
    if (globals->navigation_tab_delay != s_hold_delay || globals->navigation_tab_fast_wait != s_repeat_delay ||
        globals->navigation_tab_fast_delay != s_repeat_interval) {
        s_hold_delay = globals->navigation_tab_delay;
        s_repeat_delay = globals->navigation_tab_fast_wait;
        s_repeat_interval = globals->navigation_tab_fast_delay;
        guide_menu_timing(s_hold_delay > 0 ? (unsigned long)s_hold_delay : 0, s_repeat_delay, s_repeat_interval);
    }
    const unsigned long now = GetTickCount();
    for (int sound = guide_sound_take(now); sound >= 0; sound = guide_sound_take(now))
        ::user_interface_play_sound((e_user_interface_sound_effect)sound, -1);
}
