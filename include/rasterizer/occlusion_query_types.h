#ifndef RASTERIZER_OCCLUSION_QUERY_TYPES_H
#define RASTERIZER_OCCLUSION_QUERY_TYPES_H

enum occlusion_query_rendering_flags
{
    _occlusion_query_rendering_type_occlusion_bit = 0,
    _occlusion_query_rendering_type_conditional_bit,
    _occlusion_query_dont_cull_geometry,
    _occlusion_query_rendering_type_all_flags
};

enum e_occlusion_query_types
{
    k_occlusion_query_type_lens_flare = 0,
    k_occlusion_query_type_distortion,
};

#endif // RASTERIZER_OCCLUSION_QUERY_TYPES_H
