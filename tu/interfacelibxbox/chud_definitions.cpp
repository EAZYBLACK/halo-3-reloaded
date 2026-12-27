// interfacelibxbox/chud_definitions.obj: from the records 0x136268 0x4a3998 0x4a3a30
// @flags /TP /O2 /J /Oc
#include "tag_files/tag_groups.h"
#include "interface/chud/chud_definitions.h"
#include "interface/chud/chud_draw_types.h"

long s_chud_widget_animation_data::compute_type_duration_msec(long type_index, bool ignore_loops)
{
    int duration_msec = 0;
    int handle = animations[type_index].animation_tag.index;
    if (handle != -1) {
        s_chud_animation_definition *definition = (s_chud_animation_definition *)tag_get('chad', handle);
        duration_msec = definition->runtime_period_msec;
        if (ignore_loops && !(definition->flags & 2) && !(definition->flags & 4))
            duration_msec = -1;
        if (!ignore_loops && ((definition->flags & 2) || (definition->flags & 4)))
            duration_msec = -1;
    }
    return duration_msec;
}

static __forceinline long chud_animation_duration(s_chud_widget_animation_data *anim, long index, bool unused)
{
    if (anim) return anim->compute_type_duration_msec(index, unused);
    return 0;
}
// @address 0x1461d8 ?compute_state_duration_msec@s_chud_widget_base@@QAAJJ_N@Z
long s_chud_widget_base::compute_state_duration_msec(long state_index, bool ignore_loops)
{
    s_chud_widget_animation_data *anim = animation_data.count ? (s_chud_widget_animation_data *)animation_data.address : 0;
    long result = 0;
    switch (state_index) {
    case _widget_state_off: result = -1; break;
    case _widget_state_initializing: result = chud_animation_duration(anim, _chud_widget_animation_type_initializing, ignore_loops); break;
    case _widget_state_active: result = anim ? anim->compute_type_duration_msec(_chud_widget_animation_type_active, ignore_loops) : -1; break;
    case _widget_state_flashing: result = chud_animation_duration(anim, _chud_widget_animation_type_flashing, ignore_loops); break;
    case _widget_state_readying: result = chud_animation_duration(anim, _chud_widget_animation_type_readying, ignore_loops); break;
    case _widget_state_unreadying: result = chud_animation_duration(anim, _chud_widget_animation_type_unreadying, ignore_loops); break;
    case _widget_state_impulse: result = chud_animation_duration(anim, _chud_widget_animation_type_impulse, ignore_loops); break;
    }
    return result;
}

// @address 0x4bafd0 chud_animation_interpolate_reals
void chud_animation_interpolate_reals(const float *a, const float *b, float t, float *result, long count)
{
    for (long i = 0; i < count; i++)
        result[i] = a[i] + (b[i] - a[i]) * t;
}
