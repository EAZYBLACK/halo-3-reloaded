#ifndef EFFECTS_SCREEN_EFFECTS_H
#define EFFECTS_SCREEN_EFFECTS_H

// Functions defined in tu/graphicslibxbox/light_volume_gpu.cpp: the screen effect datum pool's life cycle.
extern "C" void screen_effect_initialize(void);
extern "C" void screen_effect_initialize_for_new_map(void);
extern "C" void screen_effect_dispose_from_old_map(void);
extern "C" void screen_effect_dispose(void);

#endif // EFFECTS_SCREEN_EFFECTS_H
