#ifndef AI_FLOCK_RUNTIME_TYPES_H
#define AI_FLOCK_RUNTIME_TYPES_H
#include "ai/ai_flocks.h"
#include "ai/flock_instance_types.h"

struct boid_state {
  long flock_index;
  long next_boid_index;
  unsigned char erase;
  unsigned char moving;
  bool active;
  unsigned char perched;
  unsigned short inactive_ticks;
  unsigned short source_index;
  short sink_index;
  short want_to_move_ticks;
  short target_update_ticks;
  float scale;
  long danger_object;
  long target_object_index;
  short danger_ticks;
  short target_shooting_ticks;
  s_perlin_state perlin;
};

struct flock_datum {
  short identifier, instance_index;
  long definition_index;
  long first_boid_index;
  short boid_count;
  short boid_creation_delay_ticks;
  bool active;
  bool emitting;
  bool spewing;
  short spew_threshold;
  short spew_source_index;
  short active_sources;
  short used_source_mask;
  unsigned short threatening_players;
  real_point3d danger_point;
  float danger_scale;
  short danger_ticks;
  real_rectangle3d bounding_box;
};

struct boid_flock_definition {
  float forward_scale;
  float leveling_force_scale;
  float sink_scale;
  float ave_throttle;
  float max_throttle;
  float weight_movement_threshold;
  float danger_radius;
  float danger_scale;
  float target_scale;
  float target_distance_max;
  float target_delay_time;
  float target_kill_chance;
  float random_offset_scale;
  float random_offset_period_min;
  float random_offset_period_max;
  float neighbor_radius;
  float perception_angle;
  float avoidance_scale;
  float avoidance_radius;
  float alignment_scale;
  float position_scale;
  float position_min_radius;
  float position_max_radius;
};
#endif
