#ifndef HS_HS_FUNCTION_DEPENDENCIES_H
#define HS_HS_FUNCTION_DEPENDENCIES_H



extern "C" void render_animate_exposure_full(float initial_exposure_stops, float target_exposure_stops, float initial_exposure_blend, float target_exposure_blend, float e);
extern "C" unsigned char first_person_handle_raising_weapon(unsigned int user_index, int hs_ticks);
extern "C" int ai_scripting_flood_disperse(int, int);
extern "C" void actor_berserk(long actor_index, unsigned char berserk, unsigned char immediate);

#endif // HS_HS_FUNCTION_DEPENDENCIES_H
