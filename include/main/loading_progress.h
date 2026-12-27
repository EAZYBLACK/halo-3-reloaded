#ifndef MAIN_LOADING_PROGRESS_H
#define MAIN_LOADING_PROGRESS_H

// values of loading_progress_globals::stage
enum e_basic_loading_phase
{
    _basic_loading_phase_none = -1,
    _basic_loading_phase_map_copy,
    _basic_loading_phase_tag_load,
    _basic_loading_phase_resource_load,
    k_basic_loading_phase_count
};

struct loading_progress_globals
{
    const char *scenario_path;
    // March main\loading.cpp:515 ASSERT("!loading_globals.tag_load_in_progress"); byte at base+4.
    bool tag_load_in_progress;
    // Genuine gap: March has no field between the bool and the timestamp; aligns +8.
    char alignment[3];
    // March main_tag_load_begin stores system_milliseconds() here; main_tag_load_end reads it for elapsed time.
    unsigned long tag_load_start_time;
    bool visible;
    long stage;
    float maximum[3];
    float current[3];
    float progress;
    char pad30;
    bool active;
};

extern "C" loading_progress_globals loading_globals;

#endif // MAIN_LOADING_PROGRESS_H
