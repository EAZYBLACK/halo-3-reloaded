#ifndef UNITS_UNIT_FACING_H
#define UNITS_UNIT_FACING_H

#include "math/real_math_types.h"

// The two directions stored by unit_set_aiming_vectors.
extern "C" void unit_set_aiming_vectors(long unit_index, const real_vector3d *aiming_vector, const real_vector3d *looking_vector);

#endif // UNITS_UNIT_FACING_H
