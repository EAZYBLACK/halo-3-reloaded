#ifndef MATH_ORIENTED_BOUNDING_BOX_H
#define MATH_ORIENTED_BOUNDING_BOX_H

#include "math/matrix_math_types.h"

// A box turned any way: its placement and half its size along forward, left and up.
struct s_oriented_bounding_box
{
    real_matrix4x3 m_transform;
    real_vector3d m_extents;
};

#endif // MATH_ORIENTED_BOUNDING_BOX_H
