#ifndef RENDER_RENDER_WATER_H
#define RENDER_RENDER_WATER_H

// Functions defined in tu/graphicslibxbox/render_water.cpp.

void render_water_set_enabled_flags(bool interaction, bool refraction);
extern "C" void water_renderer_render_underwater_fog();
extern "C" void water_renderer_ripple_add(unsigned long valid_event_count);

// Data defined in tu/graphicslibxbox/render_water.cpp that other units use.
extern long g_water_new_interaction_event_count;
extern long g_water_render_structure_part_indices[];
#endif // RENDER_RENDER_WATER_H
