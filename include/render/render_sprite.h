#ifndef RENDER_RENDER_SPRITE_H
#define RENDER_RENDER_SPRITE_H

enum
{
    _build_sprite_normal = 0,
    _build_sprite_parallel,
    _build_sprite_perpendicular,
    k_number_of_build_sprite_orientations
};

// Functions defined in tu/graphicslibxbox/render_sprite.cpp that other units call.

union real_argb_color;
union real_point3d;
union real_vector3d;

void build_sprite(long bitmap_group_index, short orientation, short sequence_index, short sprite_index,
	const real_point3d *untransformed_origin, const real_vector3d *untransformed_direction, float rotation, float scale, unsigned long flags, real_argb_color *color);

#endif // RENDER_RENDER_SPRITE_H
