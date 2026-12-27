// graphicslibxbox/depth_of_field.obj: from the records 0x112d48 0x44a490 0x44a4a0 0x44a560 0x44a578 0x44a788 0x44a900 0x44a9a0 0x44a9b8
// @flags /TP /O2
#include <math.h>
#include "render/depth_of_field.h"
#include "objects/object_recycling_storage.h"
#include "multithreading/thread_tls.h"
#include "cache/restricted_memory_regions.h"

#include "render/depth_of_field_types.h"
#include "game/game_time_types.h"


#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"


#include "cache/restricted_memory_registration.h"
#include "memory/tls_globals.h"
#include "camera/observer_depth_of_field_types.h"
// @address 0x4a790 k_depth_of_field_globals_name
// @rdata 0x8204a790..0x8204a79c
extern "C" {
const char k_depth_of_field_globals_name[] = "DOF globals";
}
// @rdata-end
// @address 0x1201f64 g_depth_of_field_game_globals
extern "C" {
__declspec(thread) s_depth_of_field *g_depth_of_field_game_globals;
}


// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z

// Allocator of the restricted-memory template family (region 1, layout 1, thread-local depth of field globals).


struct s_depth_of_field_fraction {
    float value;
};

void __tls_set_g_recycling_volumes_allocator(void *new_address)
{
    g_recycling_volumes = new_address;
}

// @address 0x4612a8 __tls_set_g_depth_of_field_game_globals_allocator
void __tls_set_g_depth_of_field_game_globals_allocator(void *new_address)
{
    g_depth_of_field_game_globals = (s_depth_of_field *)new_address;
}


// Sets the defaults of a freshly reserved depth of field block (inlined into s_depth_of_field::initialize).
static __forceinline void depth_of_field_set_default_values(s_depth_of_field *dof)
{
  dof->enabled = false;
  dof->speed = 0.95f;
  dof->focus_distance_near = 2.0f;
  dof->focus_distance_far = 2.0f;
  dof->aperture = 0.7f;
  dof->blur_start = 10.124f;
  dof->blur_target = 10.124f;
  dof->blur_start_time = 0;
  dof->blur_end_time = 0;
  dof->animate = false;
  dof->animation_start_time = 0;
  dof->animation_end_time = 0;
  dof->animation_last_alpha = 0.0f;
  dof->actual_blur = 0.0f;
  dof->actual_focus_distance_near = -5.0f;
  dof->actual_focus_distance_far = -5.0f;
  dof->actual_aperture = 8.0f;
  dof->actual_blur = 0.0f;
  dof->actual_focus_distance_near = -5.0f;
  dof->actual_focus_distance_far = -5.0f;
  dof->actual_aperture = 8.0f;
}


// @address 0x4612b8 ?initialize@s_depth_of_field@@SAXXZ
void s_depth_of_field::initialize(void)
{
  g_depth_of_field_game_globals = (s_depth_of_field *)g_depth_of_field_game_globals_allocator.reserve_memory(
      k_depth_of_field_globals_name, 0, 64, 0);
  depth_of_field_set_default_values(g_depth_of_field_game_globals);
}

// @address 0x233de8 ?dispose@s_depth_of_field@@SAXXZ
void s_depth_of_field::dispose(void)
{
}

// @address 0x461378 ?initialize_for_new_map@s_depth_of_field@@SAXXZ
void s_depth_of_field::initialize_for_new_map(void)
{
    *(unsigned char *)g_depth_of_field_game_globals = 0;
}

// @address 0x233de8 ?dispose_from_old_map@s_depth_of_field@@SAXXZ
void s_depth_of_field::dispose_from_old_map(void)
{
}

// @address 0x4615a0 ?get_depth_of_field_blur_sigma@s_depth_of_field@@SAMPBUs_observer_depth_of_field@@@Z
float s_depth_of_field::get_depth_of_field_blur_sigma(const s_observer_depth_of_field *observer_depth_of_field)
{
    float distance = g_depth_of_field_game_globals->actual_blur;
    if (observer_depth_of_field != 0 && (observer_depth_of_field->flags & FLAG(s_observer_depth_of_field::_active_bit)) != 0) distance = observer_depth_of_field->blur_amount * 10.124f;
    float square = distance * distance;
    if (sqrtf(distance * distance - 2.5f) <= 0.004f) return 0.004f;
    return sqrtf(square - 2.5f);
}

// Registers a member of field layout 3 and publishes its per-thread address; the update callback is __tls_set_g_depth_of_field_game_globals_allocator.
// @address 0x461718 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_depth_of_field_game_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_depth_of_field_game_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0, __tls_set_g_depth_of_field_game_globals_allocator, 0, 0);
  unsigned int offset = restricted_region_get_member_offset(k_game_state_shared_region, member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_depth_of_field_game_globals = (s_depth_of_field *)address;
  return restricted_region_get_base_address(k_game_state_shared_region) + restricted_region_get_member_offset(k_game_state_shared_region, member_index);
}

// @address 0x4617b8 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_depth_of_field_game_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    __tls_set_g_depth_of_field_game_globals_allocator>::allocate(unsigned int size, const char *name)
{
  return reserve_memory(name, "", size, 0);
}

// Frees the member of region 3 that the allocation holds and clears the thread's slot.
// @address 0x4617d0 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_depth_of_field_game_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template <>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    __tls_set_g_depth_of_field_game_globals_allocator>::deallocate(void *memory)
{
  long value = m_member_index;
  g_depth_of_field_game_globals = 0;
  restricted_region_free_member(k_game_state_shared_region, value);
}


// @address 0xc68 literal_3_0
// @address 0x1248 k_depth_of_field_smoothstep_two

#define DEPTH_OF_FIELD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define DEPTH_OF_FIELD_MAX(a, b) ((a) > (b) ? (a) : (b))
#define DEPTH_OF_FIELD_PIN(x, lo, hi) DEPTH_OF_FIELD_MIN(DEPTH_OF_FIELD_MAX(x, lo), hi)

static __forceinline s_depth_of_field_fraction depth_of_field_smooth_fraction(long start, long end, long now)
{
    long span = end - start;
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x461390: decl-only values keep the 3.0/2.0 lis/lfd loads hoisted above subf; visible values sink them and cascade r10->r9, fr11->fr12
    double two = k_depth_of_field_smoothstep_two;
    double three = literal_3_0;
#else
    double two = 2.0;
    double three = 3.0;
#endif
    float t = (float)(now - start) / (float)(span > 1 ? span : 1);
    {
        s_depth_of_field_fraction result;
        result.value = ((float)((three - two * t) * t * t));
        return result;
    }
}

// @address 0x461390 ?update_internal@s_depth_of_field@@AAAXXZ
void s_depth_of_field::update_internal(void)
{
    if (!enabled) return;

    long time = tls_game_time_globals()->time;
    if (time < blur_start_time)
    {
        actual_blur = blur_target;
        blur_end_time = time - 1;
        blur_start_time = blur_end_time;
    }

    float focus;
    if (time < blur_end_time)
    {
        float fraction = depth_of_field_smooth_fraction(blur_start_time, blur_end_time, time).value;
        focus = blur_target * fraction + blur_start * (1.0f - fraction);
    }
    else
    {
        focus = blur_target;
    }

    float blend = 0.0f;
    actual_blur = focus;
    if (animate)
    {
        if (time < animation_start_time)
        {
            animate = false;
            enabled = false;
            animation_end_time = time - 1;
            animation_start_time = animation_end_time;
            animation_last_alpha = 0.0f;
        }

        float alpha = 1.0f;
        if (time < animation_end_time)
        {
            alpha = depth_of_field_smooth_fraction(animation_start_time, animation_end_time, time).value;
            if (alpha < 1.0f && animation_last_alpha < 1.0f) blend = (1.0f - alpha) / (1.0f - animation_last_alpha);
            animation_last_alpha = alpha;
        }
        else
        {
            animate = false;
        }
    }
    else
    {
        blend = DEPTH_OF_FIELD_PIN(speed, blend, 1.0f);
    }

    float inverse = 1.0f - blend;
    actual_focus_distance_near = actual_focus_distance_near * blend + focus_distance_near * inverse;
    actual_focus_distance_far = actual_focus_distance_far * blend + focus_distance_far * inverse;
    actual_aperture = actual_aperture * blend + aperture * inverse;
}

depth_of_field_allocation_manager g_depth_of_field_game_globals_allocator;

