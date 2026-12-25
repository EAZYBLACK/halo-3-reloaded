#ifndef INTERFACE_ACHIEVEMENT_GLOBALS_TYPES_H
#define INTERFACE_ACHIEVEMENT_GLOBALS_TYPES_H

#include "interface/controller_achievements_types.h"

class c_achievement_write_overlapped_task;
class c_achievements_enumerate_overlapped_task;

struct s_achievement_globals
{
    c_achievements_enumerate_overlapped_task *enumeration_task;
    c_achievement_write_overlapped_task *achievement_write_task;
    unsigned char pending_enumerations[4];
    s_launch_and_dlc_achievement_bit_vector pending_achievement_writes[4];
    float achievement_wait_for_cinematics_finished_timer;
};

extern "C" s_achievement_globals g_achievement_globals;

#endif // INTERFACE_ACHIEVEMENT_GLOBALS_TYPES_H
