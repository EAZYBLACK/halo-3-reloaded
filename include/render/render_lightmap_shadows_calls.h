#ifndef RENDER_RENDER_LIGHTMAP_SHADOWS_CALLS_H
#define RENDER_RENDER_LIGHTMAP_SHADOWS_CALLS_H

struct render_first_person_model;

extern "C" long first_person_weapon_build_models(long user_index, long first_person_object_index, long maximum_model_count,
    render_first_person_model *models);

#endif
