#ifndef HS_HS_LIBRARY_EXTERNAL_H
#define HS_HS_LIBRARY_EXTERNAL_H

// Functions defined in tu/blamlibxbox/hs_library_external.cpp that other units call.

union real_point3d;
union real_vector3d;

void hs_teleport_players_not_in_trigger_volume(short trigger_volume_index, short flag_index);
float hs_objects_distance_to_object(long object_list_index, long target_object_index);
extern "C" float hs_objects_distance_to_flag(long object_list_index, short flag_index);
void hs_object_destroy_by_name(short object_name_index);
void hs_object_create_anew(short object_name_index);
void hs_object_create(short object_name_index);
void hs_object_create_clone(short object_name_index);
void hs_object_destroy_all_type_mask(long type_mask);
void hs_object_iterate_names_containing(const char *name_string,void (*iterator)(short));
extern "C" void hs_object_orient(long object_index, const real_point3d *position, const real_vector3d *forward, const real_vector3d *up,
	bool set_position, bool);
extern "C" void hs_object_teleport(long object_index, short flag_index);
void hs_objects_predict(long object_list_index,bool low_detail);
extern "C" void hs_effect_new_from_object_marker(long definition_index, long object_index, long marker_id);
void hs_damage_object_effect(long definition_index, long object_index);
void hs_damage_object(long object_index, long region_name, float damage_amount);
void hs_effect_new_on_ground(long definition_index, long object_index);
void hs_damage_players(long definition_index);
extern "C" void hs_object_create_folder(int folder_index);
bool hs_objects_can_see_object(long object_list_index, long target_object_index, float degrees);
bool hs_objects_can_see_flag(long object_list_index, short flag_index, float degrees);
extern "C" void hs_object_destroy_folder(int folder_index);
void hs_damage_new(long definition_index, short flag_index);
void hs_effect_new(long definition_index, short flag_index);
void hs_effect_new_at_ai_point(long definition_index, long point_ref);

#include "objects/object_lifecycle.h"

#endif // HS_HS_LIBRARY_EXTERNAL_H
