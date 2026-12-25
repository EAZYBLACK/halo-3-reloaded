#ifndef AI_AI_MISSION_DIALOGUE_H
#define AI_AI_MISSION_DIALOGUE_H

// Functions defined in tu/ailibxbox/ai_mission_dialogue.cpp that other units call.

extern "C" bool mission_dialogue_play_line(long actor_index, long cs_index, bool blocking, long line_name, float *duration_ref);
void __tls_set_g_scenario_soft_ceilings_allocator(void *new_address);

#endif // AI_AI_MISSION_DIALOGUE_H
