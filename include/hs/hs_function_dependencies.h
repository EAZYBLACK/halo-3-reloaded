#ifndef HS_HS_FUNCTION_DEPENDENCIES_H
#define HS_HS_FUNCTION_DEPENDENCIES_H



extern "C" void render_animate_exposure_full(float a, float b, float c, float d, float e);
extern "C" unsigned char first_person_handle_raising_weapon(unsigned int user_index, int slot_index);
extern "C" int ai_scripting_flood_disperse(int, int);
extern "C" void actor_berserk(long actor_index, unsigned char berserk, unsigned char latch);

#endif // HS_HS_FUNCTION_DEPENDENCIES_H
