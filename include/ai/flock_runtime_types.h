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
  float speed_factor;
  float sink_factor;
  float perch_weight;
  float fallback_weight;
  float far_weight;
  float max_speed;
  float danger_radius;
  float danger_scale;
  float target_base;
  float attraction_distance;
  float attack_duration;
  float attack_chance;
  float perlin_magnitude;
  float perlin_minimum;
  float perlin_maximum;
  float neighbor_radius;
  float view_angle;
  float separation_multiplier;
  float separation_radius;
  float separation_force;
  float cohesion_weight;
  float cohesion_minimum;
  float cohesion_maximum;
};
#endif
