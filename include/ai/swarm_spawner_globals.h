#ifndef AI_SWARM_SPAWNER_GLOBALS_H
#define AI_SWARM_SPAWNER_GLOBALS_H

// How many creatures the swarm spawners have alive (each machine counts its own).
struct s_spawner_globals
{
    short creatures_count;
};
extern "C" {
extern __declspec(thread) s_spawner_globals *g_spawner_globals;
}

#endif
