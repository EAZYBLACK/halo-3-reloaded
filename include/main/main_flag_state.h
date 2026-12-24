#ifndef MAIN_MAIN_FLAG_STATE_H
#define MAIN_MAIN_FLAG_STATE_H

#include <stddef.h>
#include <string.h>

// Shared runtime request state, preserved from main.obj.
struct s_main_globals
{
    s_main_globals()
    {
        startup_sequence = 0;
        memset(&startup_sequence_performed, 0,
            offsetof(s_main_globals, core_file_name) - offsetof(s_main_globals, startup_sequence_performed));
        core_file_name[0] = 0;
        memset(&reset_map, 0, sizeof(*this) - offsetof(s_main_globals, reset_map));
    }
    unsigned char startup_sequence;
    unsigned char startup_sequence_performed;
    signed char halted_with_errors;
    unsigned char run_xdemos;
    unsigned char exit_game;
    unsigned char save_core;
    unsigned char load_core;
    char core_file_name[64];
    unsigned char reset_map;
    bool reset_map_random_seed;
    unsigned char revert_map;
    unsigned char save_map;
    unsigned char save_map_and_exit;
    unsigned char skip_cinematic;
    unsigned char prepare_to_switch_zone_set;
    unsigned char switch_zone_set;
    unsigned char reverted_by_scripting;
    unsigned char keep_playing_cinematic_outros_on_revert;
    bool ui_saving_files;
    unsigned char modify_zone_activation;
    unsigned char drop_cheat_tag;
    unsigned char gamestate_decompression_pending;
    unsigned char reset_zone_resources;
    unsigned char reload_active_zone_set;
    unsigned char activating_cinematic_tag;
    unsigned char modify_active_cinematic_tag;
    int prepare_to_switch_to_zone_set_index;
    int switch_to_zone_set_index;
    unsigned int deactivating_designer_zone_mask;
    unsigned int activating_designer_zone_mask;
    unsigned int deactivating_cinematic_zone_mask;
    unsigned int activating_cinematic_zone_mask;
    int cheat_tag_index;
    unsigned int main_loop_pregame_entered;
    unsigned int main_loop_pregame_last_time;
};

typedef char main_globals_halted_offset[(offsetof(s_main_globals, halted_with_errors) == 2) ? 1 : -1];
typedef char main_globals_core_file_name_offset[(offsetof(s_main_globals, core_file_name) == 7) ? 1 : -1];
typedef char main_globals_reset_map_random_seed_offset[(offsetof(s_main_globals, reset_map_random_seed) == 0x48) ? 1 : -1];
typedef char main_globals_save_map_offset[(offsetof(s_main_globals, save_map) == 0x4a) ? 1 : -1];
typedef char main_globals_ui_saving_files_offset[(offsetof(s_main_globals, ui_saving_files) == 0x51) ? 1 : -1];
typedef char main_globals_zone_set_index_offset[(offsetof(s_main_globals, prepare_to_switch_to_zone_set_index) == 0x5c) ? 1 : -1];
typedef char main_globals_zone_mask_offset[(offsetof(s_main_globals, deactivating_designer_zone_mask) == 0x64) ? 1 : -1];
typedef char main_globals_size[(sizeof(s_main_globals) == 0x80) ? 1 : -1];

extern s_main_globals main_globals;

#endif
