#ifndef RENDER_WATER_INTERACTION_TLS_H
#define RENDER_WATER_INTERACTION_TLS_H

#include "math/real_math_types.h"
#include "memory/static_arrays.h"

struct s_new_interaction_event
{
    real_point3d position;
    real_vector3d object_velocity;
    real_vector3d water_velocity;
    long water_ripple_definition_index;
};

typedef char water_interaction_event_size[(sizeof(s_new_interaction_event) == 40) ? 1 : -1];

extern "C" {
extern __declspec(thread) s_new_interaction_event *g_water_new_interaction_events;
}

#endif
