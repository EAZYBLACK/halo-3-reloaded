#ifndef CAMERA_OBSERVER_DEPTH_OF_FIELD_TYPES_H
#define CAMERA_OBSERVER_DEPTH_OF_FIELD_TYPES_H

#include "memory/data_types.h"

struct s_observer_depth_of_field {
    // bits of s_observer_depth_of_field::flags
    enum
    {
        _active_bit = 0
    };

  int flags;
  float near_focal_plane_distance;
  float far_focal_plane_distance;
  float focal_depth;
  float blur_amount;
};

#endif // CAMERA_OBSERVER_DEPTH_OF_FIELD_TYPES_H
