#ifndef AI_AI_HINT_JUMP_H
#define AI_AI_HINT_JUMP_H

class c_sector_ref;
union real_point3d;
struct hint_jump_data;
extern "C" unsigned char ai_hint_get_jump_destination_rail(short structure_index, hint_jump_data *jump, const real_point3d *anchor,
    real_point3d *point_ref0, real_point3d *point_ref1, c_sector_ref *destination_sector_ref, short *destination_reference_frame);

#endif // AI_AI_HINT_JUMP_H
