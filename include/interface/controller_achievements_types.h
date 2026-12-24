#ifndef INTERFACE_CONTROLLER_ACHIEVEMENTS_TYPES_H
#define INTERFACE_CONTROLLER_ACHIEVEMENTS_TYPES_H

#include "memory/data_types.h"

struct s_launch_and_dlc_achievement_bit_vector
{
    unsigned long flags[3];   // TU2 (12070): 79 achievements in 3 words; TU0 (11855): 49 in 2
};

#endif // INTERFACE_CONTROLLER_ACHIEVEMENTS_TYPES_H
