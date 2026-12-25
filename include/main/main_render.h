#ifndef MAIN_MAIN_RENDER_H
#define MAIN_MAIN_RENDER_H

#include "objects/object_reference_types.h"

// Functions defined in tu/blamlibxbox/main_render.cpp.

void main_render_purge_pending_messages();
void main_render_process_messages();
void main_render();
void reset_effect_render_message_queue(bool flush_pending);
void main_render_update_last_milliseconds();
extern "C" void rasterizer_loading_screen_set_completion_remainder(float absolute_completion_remainder);
extern "C" unsigned char main_render_test_loading_buttons(void);
extern "C" void main_render_status_message(const wchar_t *message);
extern "C" void main_render_first_frame(void);   // TU2 (12070) 0x21d980
extern "C" void main_render_draw_loading_screen();

class c_tag_resource_page_table_io_listener;
class c_tag_resource_address_cache_control_interface;
class c_tag_resource_cache_controller;
class c_tag_resource_collector;

extern "C" void predicted_resources_add_resources_from_specific_bitmap(c_tag_resource_collector *resource_collector, unsigned long bitmap_tag_index, long bitmap_data_index);
extern "C" void tag_resource_cache_controller_demand_resource(c_tag_resource_cache_controller *controller, long external_resource_handle, long resource_lod,
	c_tag_resource_address_cache_control_interface *address_cache_control, c_tag_resource_page_table_io_listener *page_io_listener, bool *out_allocation_succeeded);
void main_render_game();


extern "C" void predicted_resources_add_attachment_resources_from_object_definition(c_tag_resource_collector *resource_collector, long object_definition_index);

extern "C" void predicted_resources_add_resources_from_cluster_decals(c_tag_resource_collector *resource_collector, long scenario_definition_index, s_cluster_reference cluster_reference);



#endif // MAIN_MAIN_RENDER_H
