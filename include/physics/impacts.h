#ifndef PHYSICS_IMPACTS_H
#define PHYSICS_IMPACTS_H

#include "math/real_math_types.h"
#include "sound/game_sound_types.h"
#include "sound/game_sound_impulse_parameters.h"
#include "objects/object_reference_types.h"

// Impact-domain shared types (resolved effects, sound submission, spatial sound fixup).

union s_material_effects_result {
    long indices[7];
    struct {
        long sound_definition_indices[3];
        long effect_definition_indices[3];
        long water_ripple_definition_index;
    };
};

struct __declspec(align(16)) impacts_sound_submission_parameters : s_game_sound_impulse_internal_parameters {};

struct impacts_sound_context {
    impacts_sound_submission_parameters sound_parameters;
    real_plane3d contact_plane;
};

struct impacts_spatial_location { s_sound_location sound; s_location location; };

// Functions defined in tu/blamlibxbox/impacts.cpp.

class c_havok_contact_point;

void __tls_set_g_game_allegiance_globals_allocator(void *new_address);
void __tls_set_g_effect_location_data_allocator(void *new_address);
void impacts_notify_object_deleted(long object_index);
void impacts_disconnect_from_physics();
void impacts_reconnect_to_physics();
void impacts_quicksort(void);
void impact_delete(long impact_datum_index);
void impacts_create_orphaned_impacts(void);
void impacts_create_orphaned_impact(long object_index, c_havok_contact_point *contact_point, bool create_new_impacts);
void impacts_merge();
bool impacts_score_compare(long impact_index_a, long impact_index_b, void *);
extern "C" void impacts_create_constraint_impacts_for_havok_component(long object_index);

union real_point3d;
union real_vector3d;

extern "C" void impact_get_material_effects(long object_index, long vehicle_friction_point_index, const real_vector3d *normal,
    long sweetener_size, bool between_pair_of_dynamic_rigid_bodies, const real_point3d *origin, unsigned short object_material_type,
    unsigned short surface_material_type, long state, long *effects);

void __tls_set_g_impact_globals_allocator(void *new_address);

#endif // PHYSICS_IMPACTS_H
