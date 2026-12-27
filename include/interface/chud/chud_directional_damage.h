#ifndef INTERFACE_CHUD_CHUD_DIRECTIONAL_DAMAGE_H
#define INTERFACE_CHUD_CHUD_DIRECTIONAL_DAMAGE_H

#include "interface/chud/chud_point_tracker_types.h"
#include "game/game_time_inline.h"

class c_chud_directional_damage {
public:
    struct s_instance
    {
        c_chud_point_tracker point_tracker;
        real_vector3d direction;
        long end_time;
        long creation_time;
        short fade_function;
        float size;
        float fade_alpha;
        float inner_scale;
        float outer_scale;
        real_argb_color color;
        float arrow_yaw;
        float arrow_behind_us_yaw_sign;
        float arrow_alpha;
    };

    s_instance m_instances[4];
    bool something_to_draw(long user_index);
    void reset();
    void draw(long user_index);
    bool generate_damage_flash_texture(long user_index);
    void update(long user_index, float dt);
    void start(const real_vector3d *direction, float duration, short fade_function, float size,
        float inner_scale, float outer_scale, real_argb_color *color);
    __forceinline long get_oldest_index() {
        long result=-1;
        long oldest=game_time_get();
        for(long i=0;i<4;++i) {
            s_instance *damage=&m_instances[i];
            if(damage->creation_time<=oldest || result==-1) { result=i; oldest=damage->creation_time; }
        }
        return result;
    }
};

#endif
