#ifndef RENDER_DEPTH_OF_FIELD_TYPES_H
#define RENDER_DEPTH_OF_FIELD_TYPES_H

#include <stddef.h>

struct s_observer_depth_of_field;

struct s_depth_of_field {
  bool enabled;
  bool animate;
  float speed;
  float focus_distance_near;
  float focus_distance_far;
  float aperture;
  float blur_start;
  float blur_target;
  long blur_start_time;
  long blur_end_time;
  long animation_start_time;
  long animation_end_time;
  float animation_last_alpha;
  float actual_blur;
  float actual_focus_distance_near;
  float actual_focus_distance_far;
  float actual_aperture;
  __forceinline void update() { update_internal(); }
  static void initialize(void);
  static void initialize_for_new_map(void);
  static void dispose(void);
  static void dispose_from_old_map(void);
private:
  void update_internal(void);
public:
  bool get_current_depth_of_field_parameters(const s_observer_depth_of_field *observer_depth_of_field, float *focus_distance,
      float *aperture, float *focus_half_width, float *__restrict depth_of_field_blur) const;
  static float get_depth_of_field_blur_sigma(const s_observer_depth_of_field *observer_depth_of_field);
};

typedef char depth_of_field_speed_offset[(offsetof(s_depth_of_field, speed) == 4) ? 1 : -1];
typedef char depth_of_field_actual_blur_offset[(offsetof(s_depth_of_field, actual_blur) == 0x30) ? 1 : -1];
typedef char depth_of_field_size[(sizeof(s_depth_of_field) == 0x40) ? 1 : -1];


#endif
