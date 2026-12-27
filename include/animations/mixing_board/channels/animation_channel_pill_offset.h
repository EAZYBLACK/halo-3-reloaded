#ifndef ANIMATIONS_ANIMATION_CHANNEL_PILL_OFFSET_H
#define ANIMATIONS_ANIMATION_CHANNEL_PILL_OFFSET_H
class c_animation_data;
union real_point3d;
union real_vector3d;
// Gets the pill offset position and delta for an animation frame.
extern "C" void animation_data_get_pill_offset_for_frame(const c_animation_data *animation,
    long frame_index, real_point3d *position, real_vector3d *position_delta);
#endif
