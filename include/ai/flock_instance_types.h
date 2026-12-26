#ifndef AI_FLOCK_INSTANCE_TYPES_H
#define AI_FLOCK_INSTANCE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "objects/cluster_reference.h"
#include "tag_files/tag_types.h"

struct flock_source {
  long flags;
  real_point3d position;
  float yaw;
  float pitch;
  float radius;
  float weight;
  s_cluster_reference cluster_ref;
};
struct boid_perch_entry_b;

// bits of s_flock_instance::flags
enum
{
    _flock_initially_not_created_bit = 0,
    _flock_volume_solid_bit,
    _flock_initially_stopped,
    _flock_initially_perched,
    _flock_one_creature_per_source_bit,
    _flock_scared_by_ai_bit
};

struct s_flock_instance {
  long name;
  short flock_palette_index;
  short bsp_index;
  short bounding_volume_index;
  unsigned short flags;
  float ecology_margin;
  long source_count;
  TAG_POINTER(flock_source) sources;
  long source_definition;
  long sink_count;
  TAG_POINTER(boid_perch_entry_b) sinks;
  long destination_definition;
  float production_frequency_min;
  float production_frequency_max;
  float scale_min;
  float scale_max;
  float scale_to_zero_source_radius;
  float scale_to_zero_sink_radius;
  short creature_index;
  short boid_count_min;
  short boid_count_max;
  short enemy_flock;
};
typedef char ai_flocks_instance_size[(sizeof(s_flock_instance) == 0x48) ? 1 : -1];
typedef char ai_flocks_instance_sources[(offsetof(s_flock_instance, sources) == 0x14) ? 1 : -1];
typedef char ai_flocks_instance_minimum_count[(offsetof(s_flock_instance, boid_count_min) == 0x42) ? 1 : -1];
typedef char ai_flocks_instance_target[(offsetof(s_flock_instance, enemy_flock) == 0x46) ? 1 : -1];

#endif
