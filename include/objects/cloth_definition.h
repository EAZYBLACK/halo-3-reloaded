#ifndef OBJECTS_CLOTH_DEFINITION_H
#define OBJECTS_CLOTH_DEFINITION_H

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// Serialized clwd layout; ClothProperties ends with 24 padding bytes.
// Evidence: TheGuardians/TagTool, TagTool/Tags/Definitions/Cloth.cs.
struct cloth_vertex_definition {
    real_point3d initial_position;
    real_point2d uvs;
};
struct s_cloth_attachment_edge {
    short vertex_index_a;
    short vertex_index_b;
    float rest_length;
};
// bits of cloth_definition::flags
enum cloth_flags
{
    _cloth_doesnt_use_wind_bit = 0,
    _cloth_uses_grid_attach_top,
    k_number_of_cloth_flags
};

struct cloth_definition {
    long flags;
    long marker_attach_name;
    long secondary_axis_attach_name;
    s_tag_reference render_method;
    short grid_x_dimension;
    short grid_y_dimension;
    float grid_spacing_x;
    float grid_spacing_y;
    s_tag_block collision_spheres;
    short integration_type;
    short number_iterations;
    float gravity_multiplier;
    float drag;
    float wind_scale;
    float wind_flappiness_scale;
    float longest_relative_rod;
    // TagTool Cloth.cs: 24 Padding bytes after LongestRod.
    char longest_rod_padding[24];
    s_tag_block vertices;
    s_tag_block indices;
    s_tag_block strip_indices;
    s_tag_block links;
};

#endif // OBJECTS_CLOTH_DEFINITION_H
