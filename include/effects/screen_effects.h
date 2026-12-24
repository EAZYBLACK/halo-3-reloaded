#ifndef EFFECTS_SCREEN_EFFECTS_H
#define EFFECTS_SCREEN_EFFECTS_H

// Functions defined in tu/graphicslibxbox/light_volume_gpu.cpp: the screen effect datum pool's life cycle.
extern "C" void screen_effects_initialize(void);
extern "C" void screen_effects_reset(void);
extern "C" void screen_effects_make_invalid(void);
extern "C" void screen_effects_dispose(void);

#endif // EFFECTS_SCREEN_EFFECTS_H
