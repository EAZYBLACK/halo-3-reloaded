// objectslibxbox/crates.obj: from the records 0x35d258 0x35d3f0
// @flags /TP /O2 /Oc
#include "game/game_time_types.h"
#include "memory/tls_globals.h"
#include "objects/object_placement.h"
// @address 0x3732d0 ?crate_place@@YAXJPAUs_scenario_crate@@@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "tag_files/tag_types.h"
#include "objects/objects.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "physics/physics_models.h"
#include "render/views/render_player_view.h"
#include "objects/crates.h"
#include "objects/crate_definitions.h"
#include "models/model_types.h"
#include "physics/physics_model_types.h"
#include "scenario/scenario_objects.h"
#include "physics/physics_model_instance.h"
#include "render/render_texture_camera_globals.h"
#include "ai/ai_reference_frame.h"
#include "physics/havok_component_class.h"
#include "objects/scenery.h"

static __forceinline void crates_flags_set(unsigned long *flags, long bit, bool value)
{
    if (value) *flags |= 1 << bit;
    else *flags &= ~(1 << bit);
}

// @address 0x373138 ?crate_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool crate_new(long crate_index, object_placement_data *placement_data, bool *out_of_memory)
{
    bool result = false;
    crate_datum *crate = (crate_datum *)object_get_and_verify_type(crate_index, _object_mask_crate);
    crate->flags = 0;
    crate->self_destruction_timer = -1;
    if (placement_data->definition_index != -1)
    {
        crate_definition *definition = TAG_GET('bloc', crate_definition, placement_data->definition_index);
        if (definition->flags & FLAG(_crate_definition_does_not_block_aoe_bit))
            crates_flags_set(&crate->flags, _crate_does_not_block_aoe_bit, true);
        if (definition->flags & 2)
        {
            s_render_texture_camera_globals *camera = tls_render_texture_camera_globals();
            camera->active = true;
            camera->render_mode = _texture_camera_render_default;
            render_texture_camera_attach_to_object(crate_index, 0);
            camera->orientation_type = _texture_camera_orientation_attached_object_orient;
        }
        if (definition->object.model.index != -1)
        {
            s_model_definition *model = TAG_GET('hlmt', s_model_definition, definition->object.model.index);
            if (model->physics_model_index != -1)
            {
                s_physics_model_definition *physics_model = TAG_GET('phmo', s_physics_model_definition, model->physics_model_index);
                bool has_dynamic_body = false;
                for (long i = 0; i < physics_model->rigid_bodies.count(); i++)
                {
                    s_crate_rigid_body_definition *rigid_body = (s_crate_rigid_body_definition *)physics_model->rigid_bodies.address + i;
                    if (rigid_body->motion_type != _rigid_body_motion_type_stabilized_sphere && rigid_body->motion_type != _rigid_body_motion_type_box)
                        has_dynamic_body = true;
                }
                if (!has_dynamic_body)
                    crates_flags_set(&crate->flags, _crate_does_not_block_aoe_bit, true);
            }
        }
        if (definition->self_destruction_timer > 0)
            crate->self_destruction_timer = tls_game_time_globals()->tick_rate * definition->self_destruction_timer;
    }
    s_physics_model_instance instance;
    if (physics_model_instance_new(&instance, crate_index))
    {
        if (instance.physics_model->rigid_bodies.count() > 0)
            result = true;
    }
    return result;
}

void crate_place(long crate_index, s_scenario_crate *scenario_crate)
{
    crate_datum *crate = (crate_datum *)object_get_and_verify_type(crate_index, _object_mask_crate);
    crate->object.flag_bits.set(_object_static_pathfinding_bit, false);
    crate->object.flag_bits.set(_object_dynamic_pathfinding_disabled_bit, false);
    short policy = -1;
    switch (scenario_crate->pathfinding_policy)
    {
    case _scenario_scenery_pathfinding_default:
    case _scenario_scenery_pathfinding_dynamic:
        policy = _pathfinding_policy_dynamic;
        break;
    case _scenario_scenery_cut_out:
        policy = _pathfinding_policy_cut_out;
        break;
    case _scenario_scenery_pathfinding_static:
        policy = _pathfinding_policy_static;
        break;
    case _scenario_scenery_none:
        policy = _pathfinding_policy_none;
        break;
    }
    switch (policy)
    {
    case _pathfinding_policy_cut_out:
    case _pathfinding_policy_none:
        crate->object.flag_bits.set(_object_dynamic_pathfinding_disabled_bit, true);
        break;
    case _pathfinding_policy_static:
        crate->object.flag_bits.set(_object_static_pathfinding_bit, true);
        object_refresh_reference_frames(crate_index);
        crate->object.flag_bits.set(_object_dynamic_pathfinding_disabled_bit, true);
        break;
    }
    object_update_collision_culling(crate_index);
}
