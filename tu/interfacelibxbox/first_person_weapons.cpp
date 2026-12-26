#include "game/weapon_set_types.h"
#include "game/campaign_bots_hooks.h"
#include "effects/effect_creation.h"
#include "animations/animation_node_flags.h"
#include "effects/effect_deterministic_types.h"
#include "game/director_perspective_types.h"
#include "animations/animation_playback_flags.h"
#include "motor/state_change_flag_bits_types.h"
#include "items/weapon_part_index_types.h"
// @address 0x12020d4 g_first_person_weapon_orientation_data
// interfacelibxbox/first_person_weapons.obj: from the records 0x111620 0x1538e0 0x22e628 0x2dd4c0 0x2dd548 0x2dd5c0 0x317478 0x320aa8 0x4731d8 0x4731e8 0x4731f8 0x4733b8 0x473418 0x4735a0 0x473750 0x473768 0x473780 0x4738c0 0x4739b8 0x473b48 0x473ba0 0x473da8 0x474178 0x474c00 0x474c60 0x474d58 0x474f30 0x474ff0 0x475c10 0x475ce0 0x476988 0x476ca0 0x476d28 0x476f50 0x477600 0x477868 0x477980 0x477c88 0x477ce8 0x477d50 0x477e90 0x478078 0x478170 0x4782d0 0x478448 0x4784e8 0x478500 0x478520 0x4785c0 0x4785d8 0x57a920
// @flags /TP /O2
extern "C" {
__declspec(thread) void *g_first_person_weapon_orientation_data;
}
// @address 0x12020d8 g_first_person_weapon_data
// @address 0x1201f0c g_director_globals
// @address 0x1202078 g_object_message_queue
#include "game/player_control_globals.h"
#include "camera/observer_globals_types.h"
#include "scenario/scenario.h"
#include "interface/first_person_weapons_dependencies.h"
#include "main/main_loop_globals.h"
#include "memory/tls_data_arrays.h"
#include "memory/data_types.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "objects/object_placement.h"
#include "objects/object_types.h"
// @address 0x48a150 ?__tls_set_g_first_person_weapons_allocator@@YAXPAX@Z
// @address 0x48a160 ?__tls_set_g_first_person_weapon_orientations_allocator@@YAXPAX@Z
// @address 0x48f550 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapon_orientations_allocator@@YAXPAX@Z@@UAAXPAX@Z
// @address 0x48e7e0 ?first_person_weapon_build_model@@YAXJJKPBUreal_matrix4x3@@J0PAJPAUrender_first_person_model@@@Z
// @address 0x23f1d8 ?__tls_set_g_decal_message_queue_allocator@@YAXPAX@Z
// @address 0x32d2b0 ?__tls_set_g_object_message_queue_allocator@@YAXPAX@Z
// @address 0x48a330 ?first_person_weapon_find_user_index_from_weapon@@YAJJ@Z
// @address 0x48aac0 ?first_person_weapon_get_weapon_slot@@YAJJJ@Z
// @address 0x48a6f8 ?weapon_get_deterministic_first_person_animation@@YAPBVc_model_animation@@JJPAJ@Z
// @address 0x48bb78 ?first_person_weapon_reset_sound@@YAXJJ@Z
// @address 0x163950 ?weapon_get_deterministic_first_person_animation_duration_ticks@@YAFJJF@Z
// @address 0x311908 ?get_frames_remaining@c_animation_channel@@QBAMXZ
// @address 0x2a0448 ?set_playback_speed@c_animation_channel@@QAAXM@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x25ef00 ?hs_arguments_evaluate@@YAPAJJFPBF_N@Z
// @address 0x75e770 ?hs_function_table@@3PAPBUhs_function_definition@@A
// @address 0xbb680 ?hs_return@@YAXJJ@Z
#include "cseries/cseries.h"
#include "tag_files/tag_groups.h"
#include "game/game_globals.h"
#include "units/unit_types.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "camera/observer.h"
#include "effects/effects.h"
#include "game/player_control.h"
#include "hs/hs_runtime.h"
#include "interface/first_person_weapons.h"
#include "interface/user_interface_memory_allocation.h"
#include "units/unit_messages.h"
#include "tag_files/string_ids.h"
#include "items/weapon_definitions.h"
#include "math/real_math_types.h"
#include "cache/restricted_memory.h"
#include "items/weapons.h"
#include "math/random_math.h"
#include "models/render_models.h"
#include "motor/motor_system.h"
#include "motor/weapon_actions.h"
#include "objects/damage_owner.h"
#include "sound/sound_manager.h"
#include "math/matrix_math.h"
#include "animations/animation_manager.h"
#include "animations/animation_definition_types.h"
#include "animations/mixing_board/mixing_board_slider.h"
#include "sound/game_sound.h"
#include "animations/animation_id.h"
#include "animations/mixing_board/channels/channel_base.h"
#include "tag_files/tag_index.h"
#include "objects/object_datum.h"
#include "game/game_time_types.h"
#include "units/slider_movement_pattern_types.h"
#include "models/render_model_marker_types.h"
#include "render/render_first_person_model_types.h"
#include "objects/weapon_first_person_interface_definition_types.h"
#include "models/render_model_marker_group_types.h"
#include "cache/cache_files.h"
#include "hs/hs_function.h"
#include "units/slider_target_position_types.h"
#include "hs/hs_value_types.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "models/render_model_definitions.h"
#include "animations/animation_interpolation.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_regions_inline.h"
#include "multithreading/thread_tls.h"

#include "ai/weapon_datum_types.h"
#include "game/player_control_types.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "interface/first_person_weapons_externs.h"


#include "interface/first_person_weapon_runtime_types.h"
#include "camera/director_storage_types.h"
#include "hs/hs_function_definition.h"
#include "hs/hs_macro_function.h"
#include "physics/walker_leg_definitions.h"
#include "physics/walker_physics_definitions.h"
#include "animations/ik_point_iterator.h"
#include "animations/animation_event_data.h"
#include "animations/animation_graph_node_types.h"
#include "game/player_information_definition.h"
#include "objects/object_header.h"
#include "objects/object_node_matrices_inline.h"
#include "camera/camera_crosshair_setting.h"

struct first_person_weapon;

void __tls_set_g_decal_message_queue_allocator(void *new_address)
{
    g_decal_message_queue = (t_message_queue<s_decal_message, 256> *)new_address;
}

void __tls_set_g_object_message_queue_allocator(void *new_address)
{
    g_object_message_queue = (t_message_queue<s_object_render_thread_message, 2048> *)new_address;
}

// @address 0x48ab18 ?first_person_weapon_state_from_message@@YAJF@Z
long first_person_weapon_state_from_message(short message_type)
{
    int result = -1;
    switch (message_type) {
    case _unit_message_weapon_idle:
        return _string_id_global__idle;
    case _unit_message_weapon_primary_fire:
        return _string_id_global__fire_1;
    case _unit_message_weapon_secondary_fire:
        return _string_id_global__fire_2;
    case _unit_message_weapon_primary_misfire:
        return _string_id_global__misfire_1;
    case _unit_message_weapon_secondary_misfire:
        return _string_id_global__misfire_2;
    case _unit_message_weapon_light_on:
        return _string_id_global__light_on;
    case _unit_message_weapon_light_off:
        return _string_id_global__light_off;
    case _unit_message_weapon_reload_while_empty:
        return _string_id_global__reload_empty;
    case _unit_message_weapon_reload_while_full:
        return _string_id_global__reload_full;
    case _unit_message_weapon_charged:
        return _string_id_global__overcharged;
    case _unit_message_weapon_overheating:
        return _string_id_global__overheating;
    case _unit_message_weapon_overheated_exit:
        return _string_id_global__o_h_exit;
    case _unit_message_weapon_reload_continuous_enter:
        return _string_id_global__reload_enter;
    case _unit_message_weapon_reload_continuous_while_empty:
        return _string_id_global__reload_continue_empty;
    case _unit_message_weapon_reload_continuous_while_full:
        return _string_id_global__reload_continue_full;
    case _unit_message_weapon_reload_continuous_exit:
        return _string_id_global__reload_exit;
    case _unit_message_melee:
        return _string_id_global__melee;
    case _unit_message_put_away_primary:
    case _unit_message_put_away_secondary:
        return _string_id_global__put_away;
    case _unit_message_ready_primary:
    case _unit_message_ready_secondary:
        return _string_id_global__ready;
    case _unit_message_ready_primary_overheated:
    case _unit_message_ready_secondary_overheated:
        return _string_id_global__ready_overheated;
    case _unit_message_throw_grenade:
        return _string_id_global__throw_grenade;
    case _unit_message_throw_grenade_overheated:
        return _string_id_global__throw_overheated;
    case _unit_message_throw_equipment:
        return _string_id_global__throw_equipment;
    case _unit_message_melee_1sthit:
        return _string_id_global__melee_1sthit;
    case _unit_message_melee_1sthit2idle:
        return _string_id_global__melee_1sthit2idle;
    case _unit_message_melee_2ndhit:
        return _string_id_global__melee_2ndhit;
    case _unit_message_melee_2ndhit2idle:
        return _string_id_global__melee_2ndhit2idle;
    case _unit_message_melee_3rdhit:
        return _string_id_global__melee_3rdhit;
    case _unit_message_melee_strike_1:
        return _string_id_global__melee_strike_1;
    case _unit_message_melee_strike_2:
        return _string_id_global__melee_strike_2;
    case _unit_message_melee_strike_3:
        return _string_id_global__melee_strike_3;
    case _unit_message_melee_strike_4:
        return _string_id_global__melee_strike_4;
    case _unit_message_melee_dash:
        return _string_id_global__melee_dash;
    case _unit_message_melee_lunge:
        return _string_id_global__melee_lunge;
    case _unit_message_melee_dash_airborne:
        return _string_id_global__melee_dash_airborne;
    case _unit_message_melee_lunge_airborne:
        return _string_id_global__melee_lunge_airborne;
    case _unit_message_melee_lunge_unaimed:
        return _string_id_global__melee_lunge_unaimed;
    case _unit_message_melee_lunge_unaimed_airborne:
        result = _string_id_global__melee_lunge_unaimed_airborne;
    }
    return result;
}





extern "C" {

      // this thread's base of each layout
}

void __tls_set_g_first_person_weapons_allocator(void *new_address)
{
  g_first_person_weapon_data = (first_person_weapon *)new_address;
}

void __tls_set_g_first_person_weapon_orientations_allocator(void *new_address)
{
  g_first_person_weapon_orientation_data = new_address;
}

// @address 0x48f3c0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapons_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapons_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, 0, __tls_set_g_first_person_weapons_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_first_person_weapon_data = (first_person_weapon *)address;
  return restricted_region_get_base_address(k_game_state_shared_region) + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// @address 0x48f498 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapon_orientations_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapon_orientations_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = g_restricted_regions[k_game_state_shared_region].add_member(name, type, size, alignment_bits, __tls_set_g_first_person_weapon_orientations_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_first_person_weapon_orientation_data = address;
  return restricted_region_get_base_address(k_game_state_shared_region) + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}

// @address 0x48f460 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapons_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapons_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
// @address 0x48f478 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapons_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapons_allocator>::deallocate(void *allocation)
{
    int value = m_member_index;
    g_first_person_weapon_data = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}
// @address 0x48f538 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_first_person_weapon_orientations_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapon_orientations_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}


// @address 0x3368d0 ?deallocate@?$t_restricted_allocation_manager@$02$1?adopt_old_object_render_message_queue@@YAXPAX@Z$0A@$1?__tls_set_g_object_message_queue_allocator@@YAX0@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<
    3, &adopt_old_object_render_message_queue, static_cast<void (*)(void *)>(0),
    &__tls_set_g_object_message_queue_allocator>::deallocate(void *allocation)
{
    g_object_message_queue = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

template<>
void t_restricted_allocation_manager<
    3, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_first_person_weapon_orientations_allocator>::deallocate(void *allocation)
{
    long member_index = m_member_index;
    __tls_set_g_first_person_weapon_orientations_allocator(0);
    restricted_region_free_member(k_game_state_shared_region, member_index);
}


extern "C" {
 // @address 0x7bd824 k_mixing_board_slider_targets
}
__forceinline first_person_weapon *fpw_first_person_get(long user){return &g_first_person_weapon_data[user];}
__forceinline first_person_weapon_data *fpw_weapon_get(first_person_weapon*fp,long slot){return &fp->weapon[slot];}
long first_person_weapon_find_user_index_from_weapon(long weapon_index)
{
    long result = -1;
    for (long user_index = 0; user_index < 4; ++user_index)
    {
        first_person_weapon *user = fpw_first_person_get(user_index);
        for (long slot = 0; slot < 2; ++slot)
        {
            first_person_weapon_data *weapon = fpw_weapon_get(user, slot);
            if (weapon_index == weapon->attachment.weapon_index)
            {
                result = user_index;
                break;
            }
        }
    }
    return result;
}

long first_person_weapon_get_weapon_slot(long user_index, long weapon_index)
{
    long result = -1;
    if (user_index != -1)
    {
        first_person_weapon *user = fpw_first_person_get(user_index);
        for (long slot = 0; slot < 2; ++slot)
        {
            first_person_weapon_data *weapon = fpw_weapon_get(user, slot);
            if (weapon->attachment.weapon_index == weapon_index)
            {
                result = slot;
                break;
            }
        }
    }
    return result;
}

__forceinline void transition_reset(fpw_transition *value)
{
    unsigned short *c = &value->previous;
    unsigned short *n = &value->count;
    unsigned short *e = &value->elapsed;
    unsigned char *f = &value->flags;
    *c = value->current;
    *n = 0;
    *e = 0;
    *f = 0;
}
__forceinline void transition_set_type(fpw_transition *value, const t_short_fixed<13> *types)
{
    unsigned char *f = &value->flags;
    unsigned short *c = &value->current;
    *f = 3;
    *c = types[3].m_value;
}
// @address 0x48a170 first_person_weapons_initialize_for_new_map
extern "C" void first_person_weapons_initialize_for_new_map(){
 const t_short_fixed<13> *transition_types=k_mixing_board_slider_targets;
 for(long user=0;user<4;++user){
  first_person_weapon *fp=fpw_first_person_get(user);
  (*(void *(*)(void *, int, unsigned int))&memset)(fp,0,sizeof(*fp));
  fp->unit_index=-1;
  memset(&fp->attachment,-1,sizeof(fp->attachment));
  fp->estimated_root_matrix=(*global_identity4x3);
  for(long slot=0;slot<2;++slot){
   first_person_weapon_data *w=fpw_weapon_get(fp,slot);
   memset(&w->attachment,-1,sizeof(w->attachment));
   w->current_sound_index=-1;w->current_sound_state=-1;w->camera_control_node=-1;
   w->animation_manager.initialize(-1,-1);
   (&w->moving_channel)->initialize();(&w->jitter_channel)->initialize();
   w->overlays_id.clear();w->ammunition_id.clear();w->pitch_and_turn_id.clear();w->pending_state=-1;
  }
  c_interpolator_control *control = (c_interpolator_control *)&fp->seconds_elapsed;
  control->disable();
  control->set_interpolation_type(k_light_ease_in_out_interpolation);
  fp->custom_animation_graph_index=-1;fp->custom_animation_name=-1;fp->custom_animation_id.clear();
  fpw_transition *t=(fpw_transition *)fp->ik_slider; transition_reset(t);transition_set_type(t,transition_types);
 }
}

// match: 0x48cc58: this setup path inlines here; the shared setup method remains out of line.
static __forceinline bool first_person_weapons_internal_setup_animation_channel_by_index(
    const c_animation_manager *manager, c_animation_channel *anim_channel, c_animation_id animation_id, unsigned long playback_flags)
{
    bool result = false;
    if (manager->get_graph_tag_index() != -1)
    {
        c_animation_channel_settings settings;
        settings.m_graph_index = manager->get_graph_tag_index();
        settings.m_primary_animation_id = animation_id;
        settings.m_playback_flags.set_unsafe((unsigned short)playback_flags);
        result = manager->internal_setup_animation_channel(anim_channel, &settings);
    }
    return result;
}

static __forceinline char *first_person_weapons_orientations_get(long user_index, long slot_index)
{
    return (char *)g_first_person_weapon_orientation_data + (user_index << 13) + (slot_index << 12);
}

static __forceinline long first_person_weapons_find_user_index_from_unit(long unit_index)
{
    long result = -1;
    for (long user_index = 0; user_index < 4; ++user_index) {
        if (fpw_first_person_get(user_index)->unit_index == unit_index) {
            result = user_index;
            break;
        }
    }
    return result;
}


void first_person_weapon_reset_sound(long user_index, long weapon_slot)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), weapon_slot);
    if (weapon->current_sound_index != -1) {
        sound_stop_impulse(weapon->current_sound_index);
        weapon->current_sound_index = -1;
        weapon->current_sound_state = -1;
    }
}

// @address 0x48bbd8 ?first_person_weapon_start_interpolation@@YAXJJM@Z
void first_person_weapon_start_interpolation(long user_index, long weapon_slot, float interpolation_time)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    if (first_person->flags & FLAG(_first_person_node_orientations_valid_bit)) {
        char *orientations = first_person_weapons_orientations_get(user_index, weapon_slot);
        memcpy(orientations + 2048, orientations, weapon->node_orientations_count << 5);
        if (((const c_animation_manager *)&weapon->animation_manager)->valid()) {
            c_interpolator_control *interpolator = (c_interpolator_control *)&weapon->animation_manager.elapsed;
            if (interpolation_time >= interpolator->get_time_remaining())
                interpolator->set_status(true, interpolation_time);
        }
    }
}


static __forceinline const real_matrix4x3 *first_person_weapons_get_adjustment(long user_index)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, 0);
    const real_matrix4x3 *result = 0;
    if (weapon->camera_control_node != -1 && (weapon->flags & FLAG(_first_person_camera_matrix_ready_bit)) != 0)
        result = &weapon->camera_control_offset_matrix;
    return result;
}
void first_person_weapons_update_camera_estimate(long user_index)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    const s_observer_result *camera = observer_try_and_get_camera(user_index);
    if (camera) {
        matrix4x3_from_point_and_vectors(&first_person->estimated_root_matrix, &camera->position, &camera->forward, &camera->up);
        const real_matrix4x3 *adjustment = first_person_weapons_get_adjustment(user_index);
        if (adjustment)
            matrix4x3_multiply(&first_person->estimated_root_matrix, adjustment, &first_person->estimated_root_matrix);
    } else {
        first_person->estimated_root_matrix = (*global_identity4x3);
    }
}



// @address 0x48dc18 first_person_weapon_clear_animations
void first_person_weapon_clear_animations(long user_index, long weapon_slot)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), weapon_slot);
    weapon->jitter_channel.reset();
    weapon->moving_channel.reset();
    weapon->overlays_id.clear();
    weapon->ammunition_id.clear();
    weapon->pitch_and_turn_id.clear();
    weapon->animation_manager.reset_state_channels();
}

void first_person_weapon_build_model(long object_index, long render_model_index, unsigned long flags, const real_matrix4x3 *root_matrix,
    long animation_graph_node_count, const real_matrix4x3 *animation_graph_node_matrices, long *model_node_indices_to_animation_node_indices, render_first_person_model *model)
{
    model->object_index = object_index;
    model->render_model_index = render_model_index;
    model->flags = flags;
    if (model_node_indices_to_animation_node_indices) {
        render_model_definition *definition = (render_model_definition *)tag_get('mode', render_model_index);
        real_matrix4x3 *model_nodes = model->node_matrices;
        long model_node_count = definition->nodes.count;
        if (model_node_count > 64)
            model_node_count = 64;
        for (long node_index = 0; node_index < model_node_count; ++node_index) {
            long mapped_node_index = model_node_indices_to_animation_node_indices[node_index];
            if (mapped_node_index != -1) {
                if (root_matrix)
                    matrix4x3_multiply(root_matrix, &animation_graph_node_matrices[mapped_node_index], &model_nodes[node_index]);
                else
                    memcpy(&model_nodes[node_index], &animation_graph_node_matrices[mapped_node_index], sizeof(real_matrix4x3));
            }
        }
    } else {
        if ((unsigned long)animation_graph_node_count > 64)
            animation_graph_node_count = 64;
        if (root_matrix) {
            for (long node_index = 0; node_index < animation_graph_node_count; ++node_index)
                matrix4x3_multiply(root_matrix, &animation_graph_node_matrices[node_index], &model->node_matrices[node_index]);
        } else {
            memcpy(model->node_matrices, animation_graph_node_matrices, animation_graph_node_count * sizeof(real_matrix4x3));
        }
    }
}


// @address 0x48e8f8 first_person_weapon_state_makes_weapon_busy
bool first_person_weapon_state_makes_weapon_busy(long animation_name)
{
    bool result = false;
    switch (animation_name) {
    case _string_id_global__melee:
    case _string_id_global__reload_empty:
    case _string_id_global__reload_full:
    case _string_id_global__melee_1sthit:
    case _string_id_global__melee_2ndhit:
    case _string_id_global__melee_3rdhit:
    case _string_id_global__reload_enter:
    case _string_id_global__melee_lunge:
    case _string_id_global__melee_lunge_airborne:
    case _string_id_global__melee_lunge_unaimed:
    case _string_id_global__melee_lunge_unaimed_airborne:
    case _string_id_global__melee_strike_1:
    case _string_id_global__melee_strike_2:
    case _string_id_global__melee_strike_3:
    case _string_id_global__melee_strike_4:
        result = true;
        break;
    }
    return result;
}

// @address 0x48ec00 first_person_custom_animation_running_on_unit
bool first_person_custom_animation_running_on_unit(long unit_index)
{
    bool result = false;
    if (unit_index != -1) {
        long user_index = first_person_weapons_find_user_index_from_unit(unit_index);
        if (user_index != -1)
            result = (fpw_first_person_get(user_index)->flags & FLAG(_first_person_waiting_for_custom_animation_bit)) != 0;
    }
    return result;
}

extern "C" {

}

// @address 0x48ec60 first_person_end_custom_animation_on_unit
extern "C" void first_person_end_custom_animation_on_unit(long unit_index)
{
    if (unit_index == -1)
        return;
    long user_index = first_person_weapons_find_user_index_from_unit(unit_index);
    if (user_index < 0 || user_index >= 4)
        return;
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person->flags &= ~FLAG(_first_person_waiting_for_custom_animation_bit);
    first_person_handle_raising_weapon(user_index, 0);
}




// @address 0x2f2e10 first_person_setup_custom_animation_on_unit_evaluate
extern "C" void first_person_setup_custom_animation_on_unit_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_value result;
    result.long_value = 0;
    hs_value *arguments = (hs_value *)hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (arguments) {
        result.boolean_value = first_person_setup_custom_animation_on_unit(
            arguments[0].long_value, arguments[1].long_value, arguments[2].long_value, arguments[3].boolean_value);
        hs_return(thread_index, result.long_value);
    }
}

// @address 0x2f2e98 first_person_custom_animation_running_on_unit_evaluate
extern "C" void first_person_custom_animation_running_on_unit_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_value result;
    result.long_value = 0;
    hs_value *arguments = (hs_value *)hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (arguments) {
        result.boolean_value = first_person_custom_animation_running_on_unit(arguments[0].long_value);
        hs_return(thread_index, result.long_value);
    }
}

// @address 0x2f2f10 first_person_end_custom_animation_on_unit_evaluate
extern "C" void first_person_end_custom_animation_on_unit_evaluate(short function_index, long thread_index, bool initialize)
{
    hs_value *arguments = (hs_value *)hs_macro_function_evaluate(function_index, thread_index, initialize);
    if (arguments) {
        first_person_end_custom_animation_on_unit(arguments[0].long_value);
        hs_return(thread_index, 0);
    }
}



// @address 0x48a390 ?first_person_weapon_get_markers_by_string_id@@YAFJJPAUobject_marker@@F@Z
short first_person_weapon_get_markers_by_string_id(long weapon_index, long marker_name, struct object_marker * markers, short maximum_marker_count)
{
    short marker_count = 0;
    void *weapon = object_try_and_get_and_verify_type(weapon_index, _object_mask_weapon);
    if (weapon)
    {
        long user_index = first_person_weapon_find_user_index_from_weapon(weapon_index);
        if (user_index != -1)
        {
            long weapon_slot = first_person_weapon_get_weapon_slot(user_index, weapon_index);
            if (weapon_slot != -1)
            {
                first_person_weapon *user = fpw_first_person_get(user_index);
                first_person_weapon_data *first_person_weapon = &user->weapon[weapon_slot];
                if (marker_name != _string_id_global__flashlight && (first_person_weapon->flags & FLAG(_weapon_node_table_valid_bit)) &&
                    first_person_weapon->attachment.weapon_render_model_index != -1 &&
                    first_person_weapon->attachment.weapon_animation_graph_index != -1)
                {
                    long render_model_index = first_person_weapon->attachment.weapon_render_model_index;
                    long node_remap_count = first_person_weapon->weapon_node_remapping_table_count;
                    long marker_group_index = render_model_find_marker_group_by_name(render_model_index, marker_name);
                    marker_count = (short)render_model_get_markers_by_group_index(render_model_index, marker_group_index, 0,
                        node_remap_count, first_person_weapon->weapon_node_remapping_table, 64,
                        first_person_weapon->node_matrices, false, markers, maximum_marker_count);
                }
                if (marker_count == 0 && (first_person_weapon->flags & FLAG(_arm_node_table_valid_bit)) &&
                    first_person_weapon->attachment.hands_render_model_index != -1)
                {
                    long render_model_index = first_person_weapon->attachment.hands_render_model_index;
                    long node_remap_count = first_person_weapon->hands_node_remapping_table_count;
                    long marker_group_index = render_model_find_marker_group_by_name(render_model_index, marker_name);
                    marker_count = (short)render_model_get_markers_by_group_index(render_model_index, marker_group_index, 0,
                        node_remap_count, first_person_weapon->hands_node_remapping_table, 64,
                        first_person_weapon->node_matrices, false, markers, maximum_marker_count);
                }
                for (long marker_index = 0; marker_index < marker_count; ++marker_index)
                    matrix4x3_multiply(&user->estimated_root_matrix, &markers[marker_index].matrix, &markers[marker_index].matrix);
            }
        }
    }
    return marker_count;
}

extern "C" {
}
static __forceinline long first_person_weapons_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)game_time_globals->tick_rate + 0.5f);
}


// @address 0x48cb88 first_person_weapon_update_visibility
extern "C" bool first_person_weapon_update_visibility(long user_index, long weapon_slot)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), weapon_slot);
    bool result = false;
    if (weapon->flags & FLAG(_weapon_attached_bit)) {
        bool inside = g_director_globals->director_info[user_index].perspective == _director_perspective_first_person && ((const c_animation_manager *)&weapon->animation_manager)->valid();
        result = inside;
    }
    // match: 0x48cb88: reload the weapon flags at 0x475c9c after valid(). Keeping them in r31 grows the frame from 96 to 112 bytes.
    const volatile unsigned long &updated_flags = weapon->flags;
    unsigned long flags = updated_flags;
    if (result != ((flags >> _weapon_visible_bit) & 1)) {
        if (result != 0)
            flags = flags | FLAG(_weapon_visible_bit);
        else
            flags = flags & -3;
        weapon->flags = flags;
    }
    return result;
}






static __forceinline bool first_person_weapons_unit_is_dual_wielding(long unit_index)
{
    unit_datum *unit = (unit_datum *)
        object_get_and_verify_type(unit_index, _object_mask_unit);
    bool result = false;
    if ((unsigned char)unit->unit.current_weapon_indices[_unit_weapon_set_primary] != 255 && (unsigned char)unit->unit.current_weapon_indices[_unit_weapon_set_secondary] != 255)
        result = true;
    return result;
}

const c_model_animation *weapon_get_deterministic_first_person_animation(long weapon_index, long animation_name, long *out_sound_definition_index)
{
    const c_model_animation *result = 0;
    if (weapon_index != -1)
    {
        weapon_datum *weapon = (weapon_datum *)
            object_get_and_verify_type(weapon_index, _object_mask_weapon);
        long unit_index = weapon->item.inventory_unit_index;
        const weapon_definition *definition = (const weapon_definition *)tag_get('weap', weapon->definition_index);
        if (unit_index != -1)
        {
            unit_datum *unit = (unit_datum *)
                object_get_and_verify_type(unit_index, _object_mask_unit);
            long player_index = unit->unit.player_index;
            if (player_index != -1)
            {
                const weapon_first_person_interface_definition *interface =
                    weapon_definition_get_first_person_interface_by_character(definition, player_get_character_type(player_index));
                if (interface && interface->animations.index != -1)
                {
                    c_animation_manager manager;
                    if (manager.reset_graph(interface->animations.index, -1, true))
                    {
                        long weapon_class = _string_id_global__current;
                        long dual_wield_unit_index = weapon->item.inventory_unit_index;
                        if (dual_wield_unit_index != -1 && first_person_weapons_unit_is_dual_wielding(dual_wield_unit_index))
                            weapon_class = _string_id_global__dual;
                        result = animation_manager_find_impulse_or_state_animation(&manager, weapon_class, _string_id_global__current, animation_name);
                    }
                }
            }
        }
    }
    return result;
}

short weapon_get_deterministic_first_person_animation_duration_ticks(long weapon_index, long animation_name, short mode)
{
    short duration_ticks = 0;
    const c_model_animation *model_animation = weapon_get_deterministic_first_person_animation(weapon_index, animation_name, 0);
    if (model_animation)
    {
        long frame_count = model_animation->get_frame_count();
        long last_frame = model_animation->find_first_key_of_type(_animation_frame_event_allow_interruption_bit);
        long frame_duration = 0;
        switch (mode)
        {
        case 0:
            frame_duration = frame_count;
            break;
        case 1:
            frame_duration = last_frame != -1 ? (frame_count > last_frame ? last_frame : frame_count) : frame_count;
            break;
        case 2:
            frame_duration = model_animation->get_primary_key_frame_index();
            break;
        case 3:
            frame_duration = model_animation->get_primary_key_frame_index();
            if (frame_duration <= 0)
                frame_duration = frame_count;
            break;
        default:
            // match: 0x163950: __assume(0) omits the mode<=3 jump-table range check; removal adds cmplwi+bgt and swaps r9/r10
            __assume(0);
        }
        if (frame_duration == -1)
            duration_ticks = -1;
        else if (frame_duration > 0)
        {
            duration_ticks = (short)first_person_weapons_seconds_to_ticks_round((float)frame_duration / 30.0f);
            duration_ticks = (short)(duration_ticks > 1 ? duration_ticks : 1);
        }
    }
    return duration_ticks;
}

static __forceinline void first_person_weapon_reset_interpolation(long user_index, long weapon_slot)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), weapon_slot);
    ((c_interpolator_control *)&weapon->animation_manager.elapsed)->disable();
}

// @address 0x48b0f0 ?first_person_weapon_set_state@@YA_NJJJ_N@Z
bool first_person_weapon_set_state(long user_index, long weapon_slot, long new_state, bool reset_sounds)
{
    bool result = false;
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    if (first_person->unit_index != -1) {
        if (first_person->flags & FLAG(_first_person_attachment_suspended_bit)) {
            weapon->pending_state = new_state;
            weapon->pending_reset_sounds |= reset_sounds;
        } else if (weapon->flags & FLAG(_weapon_attached_bit)) {
            c_animation_manager *manager = (c_animation_manager *)&weapon->animation_manager;
            c_animation_channel *state_channel = (c_animation_channel *)&weapon->animation_manager.channels[0];
            long current_state = weapon->animation_manager.current.state;
            long weapon_class = weapon->attachment.weapon_class;
            void *object = object_get_and_verify_type(weapon->attachment.weapon_index, _object_mask_weapon);
            const weapon_definition *definition =
                (const weapon_definition *)tag_get('weap', *(long *)object);
            bool finished = true;
            if (state_channel->valid())
                finished = ((state_channel->m_state_flags >> (1)) & 1) != 0;
            finished = finished || manager->state_channel_finished();
            switch (new_state) {
            case _string_id_global__ready:
                if (current_state == _string_id_global__ready)
                    new_state = -1;
                break;
            case _string_id_global__ready_overheated:
                if (current_state == _string_id_global__ready_overheated)
                    new_state = -1;
                break;
            case _string_id_global__overheating:
                if (((short)definition->weapon_type == _weapon_type_plasma_pistol || (short)definition->weapon_type == _weapon_type_spartan_laser) &&
                    current_state == _string_id_global__fire_2 && !finished)
                    new_state = -1;
                break;
            case _string_id_global__overcharged:
                if (definition->weapon_type == _weapon_type_spartan_laser && current_state == _string_id_global__fire_1)
                    new_state = -1;
                break;
            case _string_id_global__light_off:
            case _string_id_global__light_on:
                if (current_state != _string_id_global__idle && current_state != _string_id_global__posing)
                    new_state = -1;
                break;
            case _string_id_global__fire_1:
            case _string_id_global__fire_2:
                if (weapon->ticks_until_automatic_firing_may_stop > 0)
                    new_state = -1;
                break;
            case _string_id_global__o_h_exit:
                if (current_state != _string_id_global__idle && current_state != _string_id_global__posing && current_state != _string_id_global__overcharged &&
                    current_state != _string_id_global__overheated && current_state != _string_id_global__overheating &&
                    current_state != _string_id_global__ready_overheated && (!finished || current_state != _string_id_global__throw_overheated))
                    new_state = -1;
                break;
            case _string_id_global__idle:
                if (definition->weapon_type == _weapon_type_spartan_laser &&
                    (current_state == _string_id_global__throw_grenade || current_state == _string_id_global__throw_overheated) && !finished)
                    new_state = -1;
                if ((current_state == _string_id_global__fire_1 || current_state == _string_id_global__fire_2 ||
                    current_state == _string_id_global__throw_grenade || current_state == _string_id_global__throw_overheated) && !finished)
                    new_state = -1;
                break;
            }
            if (new_state != -1) {
                bool reset_interpolation = false;
                float interpolation_time = 0.26666668f;
                switch (new_state) {
                case _string_id_global__fire_1:
                case _string_id_global__fire_2:
                case _string_id_global__ready:
                case _string_id_global__overheated:
                case _string_id_global__misfire_1:
                case _string_id_global__misfire_2:
                case _string_id_global__ready_overheated:
                case _string_id_global__reload_exit:
                    interpolation_time = 0.0f;
                    break;
                case _string_id_global__melee:
                case _string_id_global__reload_empty:
                case _string_id_global__reload_full:
                case _string_id_global__melee_1sthit:
                case _string_id_global__reload_enter:
                case _string_id_global__melee_strike_1:
                case _string_id_global__melee_strike_2:
                case _string_id_global__melee_strike_3:
                case _string_id_global__melee_strike_4:
                    interpolation_time = 0.13333334f;
                    break;
                }
                switch (new_state) {
                case _string_id_global__fire_1:
                    if (current_state == _string_id_global__reload_empty || current_state == _string_id_global__reload_full || current_state == _string_id_global__reload_enter ||
                        current_state == _string_id_global__reload_continue_empty || current_state == _string_id_global__reload_continue_full ||
                        current_state == _string_id_global__reload_exit) {
                        interpolation_time = 0.0f;
                        reset_interpolation = true;
                    }
                    break;
                case _string_id_global__melee:
                case _string_id_global__ready:
                case _string_id_global__ready_overheated:
                case _string_id_global__melee_1sthit:
                case _string_id_global__melee_2ndhit:
                case _string_id_global__melee_3rdhit:
                case _string_id_global__melee_strike_1:
                case _string_id_global__melee_strike_2:
                case _string_id_global__melee_strike_3:
                case _string_id_global__melee_strike_4:
                    reset_interpolation = true;
                    break;
                }
                if (reset_interpolation)
                    first_person_weapon_reset_interpolation(user_index, weapon_slot);
                if (interpolation_time > 0.0f)
                    ::first_person_weapon_start_interpolation(user_index, weapon_slot, interpolation_time);
                unsigned long playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
                    FLAG(_animation_playback_allow_random_variation));
                switch (new_state) {
                case _string_id_global__fire_1:
                case _string_id_global__fire_2:
                    if (_rotl(definition->flags, 32 - _weapon_loop_first_person_firing_animation) & 1)
                        playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_loop_bit) | FLAG(_animation_playback_allow_random_start) |
                                FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
                    break;
                case _string_id_global__idle:
                case _string_id_global__overheated:
                case _string_id_global__overcharged:
                case _string_id_global__overheating:
                case _string_id_global__reload_continue_empty:
                case _string_id_global__reload_continue_full:
                    playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_loop_bit) | FLAG(_animation_playback_allow_random_start) |
                            FLAG(_animation_playback_allow_random_speed) | FLAG(_animation_playback_allow_random_variation));
                    break;
                }
                if (weapon_class == _string_id_global__dual) {
                    if (weapon_slot == 0)
                        playback_flags |= FLAG(_animation_playback_right_arm_sounds_allowed);
                    else
                        playback_flags |= FLAG(_animation_playback_left_arm_sounds_allowed);
                }
                if (reset_sounds && weapon->current_sound_index != -1 && weapon->current_sound_state == _string_id_global__overheating)
                    reset_sounds = false;
                if (((const c_animation_manager *)&weapon->animation_manager)->valid() &&
                    manager->set_goal(_string_id_global__current, weapon_class, _string_id_global__default, new_state, FLAG(_allow_default_state) | FLAG(_stop_current_animation) | FLAG(_ignore_weapon), playback_flags)) {
                    result = true;
                    weapon->ticks_until_automatic_firing_may_stop = 0;
                    if (manager != 0 && state_channel->valid() && state_channel->m_impulse_name == new_state &&
                        (new_state == _string_id_global__fire_1 || new_state == _string_id_global__fire_2)) {
                        if (_rotl(definition->flags, 32 - _weapon_hold_first_person_firing_animation) & 1)
                            weapon->ticks_until_automatic_firing_may_stop = (short)weapon->animation_manager.channels[0].get_frames_remaining();
                        else if (_rotl(definition->flags, 32 - _weapon_loop_first_person_firing_animation) & 1)
                            weapon->ticks_until_automatic_firing_may_stop = 4;
                    }
                    if (reset_sounds)
                        first_person_weapon_reset_sound(user_index, weapon_slot);
                }
            }
        }
    }
    return result;
}


void first_person_weapon_suspend_weapon_attachment(long unit_index, bool suspend)
{
    for (long user_index = 0; user_index < 4; ++user_index)
    {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        if (first_person->unit_index == unit_index && suspend != (bool)(((unsigned long)first_person->flags >> _first_person_attachment_suspended_bit) & 1))
        {
            if (suspend)
                first_person->flags |= FLAG(_first_person_attachment_suspended_bit);
            else
                first_person->flags &= ~FLAG(_first_person_attachment_suspended_bit);
            if (!suspend)
            {
                if (((first_person->flags >> (_first_person_attachment_pending_bit)) & 1))
                {
                    first_person_weapon_attach(user_index, first_person->unit_index, false);
                    first_person->flags &= ~FLAG(_first_person_attachment_pending_bit);
                }
                for (long slot_index = 0; slot_index < 2; ++slot_index)
                {
                    first_person_weapon_data *weapon = fpw_weapon_get(first_person, slot_index);
                    if (weapon->pending_state != -1)
                    {
                        first_person_weapon_set_state(user_index, slot_index, weapon->pending_state, weapon->pending_reset_sounds);
                        weapon->pending_state = -1;
                        weapon->pending_reset_sounds = false;
                    }
                }
            }
        }
    }
}

// @address 0x48ecc8 ?first_person_handle_lowering_weapon_on_unit@@YA_NKJ@Z
bool first_person_handle_lowering_weapon_on_unit(unsigned long user_index, long hs_ticks)
{
    bool result = false;
    bool ret;
    if (user_index <= 3) {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        if (!(first_person->flags & FLAG(_first_person_weapon_lowered_bit)) && !(first_person->flags & FLAG(_first_person_lowering_weapon_bit)) &&
            !(first_person->flags & FLAG(_first_person_raising_weapon_bit))) {
            result = true;
            bool any_set = false;
            for (long slot = 0; slot < 2; ++slot) {
                c_animation_channel *channel = &first_person->weapon[slot].animation_manager.channels[0];
                if (first_person_weapon_set_state(user_index, slot, _string_id_global__put_away, false)) {
                    any_set = result;
                    if (hs_ticks > 0) {
                        float speed;
                        if (!(channel->get_frames_remaining() <= 1.0f))
                            speed = channel->get_frames_remaining();
                        else
                            speed = 1.0f;
                        channel->set_playback_speed(speed / (float)(double)(int)hs_ticks);
                    }
                }
            }
            if (any_set) {
                first_person->flags = (((first_person->flags & ~FLAG(_first_person_lowering_weapon_bit)) | (_rotl((unsigned long)result, 4) & 0x10)) & ~0x40) |
                    (_rotl((unsigned long)result, 4) & 0x40);
                ret = result;
                goto done;
            }
            first_person->flags = (((first_person->flags & ~FLAG(_first_person_lowering_weapon_bit)) | (_rotl((unsigned long)result, 6) & 0x10)) & ~0x40) |
                (_rotl((unsigned long)result, 6) & 0x40);
        }
    }
    ret = result;
done:
    return ret;
}


// @address 0x48a518 ?first_person_weapon_adjust_light@@YA_NJJPATreal_point3d@@PATreal_vector3d@@1@Z
bool first_person_weapon_adjust_light(long object_index, long marker_name, real_point3d *position, real_vector3d *forward, real_vector3d *vector2)
{
    // Ultimate parent walk, expanded inline (the out-of-line copy lives in objects.obj).
    long parent_candidate = object_index;
    long parent_index = -1;
    while (parent_candidate != -1)
    {
        parent_index = parent_candidate;
        parent_candidate = ((object_datum *)object_get_and_verify_type(parent_candidate, -1))->parent_object_index;
    }
    bool result = false;
    object_header_datum *header = object_header_get(parent_index);
    if (((1 << header->type) & _object_mask_unit) != 0)
    {
        long player_index = ((unit_datum *)header->datum)->unit.player_index;
        long perspective = -1;
        for (;;)
        {
            if (player_index != -1)
                perspective = player_mapping_get_next_output_user(player_index, perspective);
            if (perspective == -1)
                break;
            first_person_weapon *user = fpw_first_person_get(perspective);
            long found = -1;
            for (long i = 0; i < 2; i++)
            {
                if (fpw_weapon_get(user, i)->attachment.weapon_index == object_index)
                {
                    found = i;
                    break;
                }
            }
            long slot = found;
            if (found < 0 || found >= 2)
                slot = 0;
            first_person_weapon_data *weapon = fpw_weapon_get(user, slot);
            if ((weapon->flags & FLAG(_weapon_visible_bit)) == 0)
                continue;
            object_marker marker;
            if ((short)::first_person_weapon_get_markers_by_string_id(weapon->attachment.weapon_index, marker_name, &marker, 1) == 0)
                continue;
            *position = marker.matrix.position;
            *forward = marker.matrix.matrix3x3.forward;
            *vector2 = marker.matrix.matrix3x3.up;
            result = true;
            break;
        }
    }
    return result;
}
// @address 0x100698 ?matrix4x3_rotation_from_vectors@@YAXPAUreal_matrix4x3@@PBTreal_vector3d@@1@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0x98cd0 ?observer_try_and_get_camera@@YAPBUs_observer_result@@J@Z
// @address 0xacdd8 ?render_model_find_marker_group_by_name@@YAJJJ@Z
// @address 0xeb378 ?reset@c_animation_channel@@QAAXXZ
// @address 0x29f658 ?reset_graph@c_animation_manager@@QAA_NJJ_N@Z
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x2a13c0 ?set_goal@c_animation_manager@@QAA_NJJJJJK@Z
// @address 0x12a1b0 ?set_status@c_interpolator_control@@QAAX_NM@Z
// @address 0x1b3580 ?sound_stop_impulse@@YAXJ@Z
// @address 0x12a100 ?state_channel_finished@c_animation_manager@@QBA_NXZ
// @address 0xec5c0 ?valid@c_animation_manager@@QBA_NXZ
// @address 0x129ec8 ?weapon_definition_get_first_person_interface_by_character@@YAPBUweapon_first_person_interface_definition@@PBUweapon_definition@@J@Z
// @address 0x29f528 ??0c_animation_manager@@QAA@XZ
// @address 0x35f6d0 ??1c_animation_manager@@QAA@XZ

// @address 0x48dca0 ?first_person_weapon_setup_animations@@YAXJJ_N@Z
void first_person_weapon_setup_animations(long user_index, long weapon_slot, bool transfer_animation_state)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    weapon->jitter_channel.reset();
    weapon->moving_channel.reset();
    weapon->overlays_id.clear();
    weapon->ammunition_id.clear();
    weapon->pitch_and_turn_id.clear();
    c_animation_manager *manager = (c_animation_manager *)&weapon->animation_manager;
    manager->setup_animation_channel_by_parallel_impulse(&weapon->jitter_channel, weapon->attachment.weapon_class,
        _string_id_global__current, _string_id_global__overcharged_jitter, k_animation_playback_looping_flags);
    weapon->overlays_id = manager->find_parallel_impulse_animation_id(weapon->attachment.weapon_class, _string_id_global__current, _string_id_global__overlays);
    weapon->ammunition_id = manager->find_parallel_impulse_animation_id(weapon->attachment.weapon_class, _string_id_global__current, _string_id_global__ammunition);
    weapon->pitch_and_turn_id = manager->find_parallel_impulse_animation_id(weapon->attachment.weapon_class, _string_id_global__current, _string_id_global__pitch_and_turn);
    bool result = false;
    if (transfer_animation_state) {
        float playback_ratio = animation_channel_get_playback_ratio((const c_animation_channel *)manager);
        long weapon_class = weapon->attachment.weapon_class;
        unsigned long playback_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
            FLAG(_animation_playback_allow_random_variation));
        if (weapon_class == _string_id_global__dual)
            playback_flags = 0x101d + (weapon_slot != 0 ? 0x1000 : 0);
        if (manager->set_goal(_string_id_global__current, weapon_class, _string_id_global__default, _string_id_global__current,
            FLAG(_allow_default_state) | FLAG(_stop_current_animation) | FLAG(_ignore_weapon), playback_flags)) {
            result = true;
            if (((c_animation_channel *)manager)->valid())
                ((c_animation_channel *)manager)->set_frame_position_from_playback_ratio(playback_ratio);
            ::first_person_weapon_start_interpolation(user_index, weapon_slot, k_standard_interpolation_time);
        }
    }
    if (!result) {
        first_person_weapon_set_state(user_index, weapon_slot, _string_id_global__idle, true);
        if (weapon_slot == 0) {
            fpw_transition *transition = (fpw_transition *)first_person->ik_slider;
            transition_reset(transition);
            transition_set_type(transition, k_mixing_board_slider_targets);
        }
    }
}

// @address 0x48ee08 first_person_handle_raising_weapon
extern "C" bool first_person_handle_raising_weapon(unsigned long user_index, long hs_ticks)
{
    bool result = false;
    if (user_index <= 3) {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        bool immediate = hs_ticks < 0;
        long flags = first_person->flags;
        if ((flags & FLAG(_first_person_lowering_weapon_bit) || flags & FLAG(_first_person_weapon_lowered_bit)) && (immediate || !(flags & FLAG(_first_person_raising_weapon_bit))) &&
            !(flags & FLAG(_first_person_waiting_for_custom_animation_bit)) && !(flags & FLAG(_first_person_waiting_for_scripting_bit)) && !(flags & FLAG(_first_person_waiting_for_claw_bit))) {
            first_person->flags = flags & ~(FLAG(_first_person_lowering_weapon_bit) | FLAG(_first_person_raising_weapon_bit) | FLAG(_first_person_weapon_lowered_bit));
            first_person_weapon_attach(user_index, first_person->unit_index, true);
            bool any_set = false;
            for (long slot_index = 0; slot_index < 2; ++slot_index) {
                first_person_weapon_data *weapon = fpw_weapon_get(first_person, slot_index);
                c_animation_channel *channel = &weapon->animation_manager.channels[0];
                if ((weapon->flags & FLAG(_weapon_visible_bit)) && (weapon->flags & FLAG(_weapon_attached_bit))) {
                    first_person_weapon_setup_animations(user_index, slot_index, false);
                    if (first_person_weapon_set_state(user_index, slot_index, _string_id_global__ready, false)) {
                        any_set = true;
                        if (immediate) {
                            if (((c_animation_channel *)channel)->valid())
                                channel->set_frame_position_from_playback_ratio(1.0f);
                        } else if (hs_ticks > 0) {
                            float speed;
                            if (!(channel->get_frames_remaining() <= 1.0f))
                                speed = channel->get_frames_remaining();
                            else
                                speed = 1.0f;
                            channel->set_playback_speed(speed / (float)(double)(int)hs_ticks);
                        }
                    }
                }
            }
            if (any_set)
                first_person->flags |= FLAG(_first_person_raising_weapon_bit);
            result = true;
        }
    }
    return result;
}

struct s_animation_event_data;

// @address 0x48a6c8 ?first_person_primary_animation_event_callback@@YAXPBUs_animation_event_data@@J@Z
void first_person_primary_animation_event_callback(const s_animation_event_data *event_data, long user_param)
{
    handle_first_person_animation_event_callback(user_param, event_data, 0);
}

// @address 0x48a6e0 ?first_person_secondary_animation_event_callback@@YAXPBUs_animation_event_data@@J@Z
void first_person_secondary_animation_event_callback(const s_animation_event_data *event_data, long user_param)
{
    handle_first_person_animation_event_callback(user_param, event_data, 1);
}

// @address 0x48f248 first_person_handle_weapon_down_state
extern "C" bool first_person_handle_weapon_down_state(unsigned long user_index)
{
    bool result = false;
    if (user_index <= 3) {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        if (first_person->flags & FLAG(_first_person_weapon_lowered_bit)) {
            result = true;
            if (first_person->flags & FLAG(_first_person_waiting_for_custom_animation_bit)) {
                first_person_weapon_data *weapon = fpw_weapon_get(first_person, 0);
                bool playing = false;
                c_animation_manager *manager = (c_animation_manager *)&weapon->animation_manager;
                if (manager->valid()) {
                    char *orientations = first_person_weapons_orientations_get(user_index, 0);
                    if (manager->update_state_animation(first_person_primary_animation_event_callback, user_index, weapon->node_orientations_count,
                            (real_orientation *)orientations + 64, (real_orientation *)orientations))
                    {
                        c_animation_channel *state_channel = (c_animation_channel *)&weapon->animation_manager.channels[0];
                        bool finished = true;
                        if (state_channel->valid())
                            finished = ((state_channel->m_state_flags >> (1)) & 1) != 0;
                        if (!finished && !manager->state_channel_finished())
                            playing = true;
                    }
                    animation_manager_update_interpolators(manager);
                    first_person_weapon_build_node_matrices(user_index, 0);
                }
                if (!playing) {
                    first_person->custom_animation_graph_index = -1;
                    first_person->custom_animation_name = -1;
                    first_person->flags &= ~FLAG(_first_person_waiting_for_custom_animation_bit);
                    first_person->custom_animation_id.clear();
                }
            }
            if (first_person_handle_raising_weapon(user_index, 0))
                result = false;
        }
    }
    return result;
}

static __forceinline bool first_person_weapons_next_overheated(const weapon_datum *weapon)
{
    bool result;
    if (weapon->triggers[_weapon_trigger_primary].state == _trigger_state_charging || weapon->triggers[_weapon_trigger_primary].state == _trigger_state_charged)
        result = true;
    else
        result = false;
    return result;
}
// @address 0x48ad20 ?first_person_weapon_next_state@@YAXJJ@Z
void first_person_weapon_next_state(long user_index, long weapon_slot)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    weapon_datum *object = (weapon_datum *)object_get_and_verify_type(weapon->attachment.weapon_index, _object_mask_weapon);
    const weapon_definition *definition = (const weapon_definition *)tag_get('weap', object->definition_index);
    long state = weapon->animation_manager.current.state;
    long next = _string_id_global__idle;
    if (state <= _string_id_global__melee_1sthit) {
      if (state != _string_id_global__melee_1sthit) {
      switch (state) {
    case _string_id_global__fire_1: case _string_id_global__fire_2:
        if (weapon->ticks_until_automatic_firing_may_stop > 0)
            return;
        next = _string_id_global__idle;
        if (((short)definition->weapon_type == _weapon_type_plasma_pistol || (short)definition->weapon_type == _weapon_type_spartan_laser) && state == _string_id_global__fire_2) {
            next = _string_id_global__overheated;
            break;
        }
        break;
    case _string_id_global__throw_overheated: case _string_id_global__overheating: case _string_id_global__ready_overheated:
        next = unit_weapon_in_overheated_loop(first_person->unit_index, weapon_slot) ? _string_id_global__overheated : _string_id_global__o_h_exit;
        first_person_weapon_set_state(user_index, weapon_slot, next, false);
        return;
    case _string_id_global__overheated:
        if (unit_weapon_in_overheated_loop(first_person->unit_index, weapon_slot))
            return;
        next = _string_id_global__o_h_exit;
        break;
    case _string_id_global__overcharged:
        if (first_person_weapons_next_overheated(object))
            return;
        next = _string_id_global__idle;
    default:
        break;
    case _string_id_global__put_away:
        weapon->animation_manager.pause_playback(true);
        return;
      }
      } else
        next = _string_id_global__melee_1sthit2idle;
    } else {
      if (state <= _string_id_global__melee_dash) {
        if (state != _string_id_global__melee_dash) {
          if (state != _string_id_global__melee_2ndhit) {
            if ((unsigned long)(state - _string_id_global__reload_enter) <= 2) {
            if (!weapon->animation_manager.paused()) {
                weapon->animation_manager.pause_playback(true);
                return;
            }
            next = _string_id_global__reload_exit;
            }
          } else
            next = _string_id_global__melee_2ndhit2idle;
        } else
            next = _string_id_global__melee_lunge;
      } else if (state == _string_id_global__melee_dash_airborne)
          next = _string_id_global__melee_lunge_airborne;
    }
    if (next == _string_id_global__idle && first_person_weapons_next_overheated(object))
        next = _string_id_global__overcharged;
    first_person_weapon_set_state(user_index, weapon_slot, next, false);
}

// 0x57a920


// c_walker_physics::calculate_foot_matrix
// @address 0x5946e8 walker_physics_calculate_foot_matrix
extern "C" void walker_physics_calculate_foot_matrix(const s_walker_physics_definition *walker_physics_definition, long object_index,
    long leg_index, bool use_foot_marker_position, real_matrix4x3 *foot_matrix)
{
    use_foot_marker_position = false;
    const s_walker_physics_leg *leg = &walker_physics_definition->legs[leg_index];
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, _object_mask_all);
    const _object_definition *object_definition = (const _object_definition *)tag_get(
        'obje', object->definition_index);
    const s_model_definition *model = (const s_model_definition *)tag_get(
        'hlmt', object_definition->model.index);
    const render_model_definition *render_model =
        (const render_model_definition *)tag_get('mode', model->render_model_index);
    long marker_group_index = render_model_find_marker_group_by_name(model->render_model_index, leg->foot_marker_group_name);
    const render_model_marker_group *marker_group = &((const render_model_marker_group *)render_model->marker_groups.address)[marker_group_index];
    const render_model_marker *marker = &((const render_model_marker *)marker_group->markers.address)[leg->runtime_foot_marker_group_index];
    const real_matrix4x3 *node_matrix = object_get_node_matrix(object_index, leg->runtime_foot_node_index);
    real_orientation orientation;
    orientation.rotation = marker->rotation;
    orientation.scale = marker->scale;
    if (use_foot_marker_position || !(((long)leg->flags >> (s_walker_physics_leg::_flag_physically_constrained_plant_bit)) & 1))
        orientation.translation = marker->translation;
    else
        orientation.translation = leg->plant_constraint_position;
    real_matrix4x3 marker_matrix;
    // match: 0x5946e8: expanded inline (the image calls only the inner quaternion/product routines); the shared function stays out of line.
    matrix3x3_rotation_from_quaternion(&marker_matrix.matrix3x3, &orientation.rotation);
    marker_matrix.position = orientation.translation;
    marker_matrix.scale = orientation.scale;
    matrix4x3_multiply(node_matrix, &marker_matrix, foot_matrix);
}
// @address 0x1214e8 ?first_person_weapons_handle_deleted_object@@YAXJ@Z
void first_person_weapons_handle_deleted_object(long object_index)
{
    for (long user_index = 0; user_index < 4; user_index++)
    {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        for (long slot_index = 0; slot_index < 2; slot_index++)
        {
            first_person_weapon_data *weapon = fpw_weapon_get(first_person, slot_index);
            if (weapon->attachment.weapon_index == object_index)
            {
                first_person_weapon_attachment attachment;
                memcpy(&attachment, &weapon->attachment, sizeof(attachment));
                attachment.weapon_index = NONE;
                first_person_weapon_attach_weapon_slot(user_index, slot_index, &attachment, true);
            }
        }
        if (first_person->unit_index == object_index)
            first_person_weapon_attach(user_index, NONE, true);
    }
}

static __forceinline bool first_person_weapons_restore_user(long user_index)
{
    bool result;
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    if (((first_person->flags >> (_first_person_waiting_for_custom_animation_bit)) & 1))
    {
        for (long slot_index = 0; slot_index < 2; slot_index++)
        {
            first_person_weapon_clear_animations(user_index, slot_index);
            first_person_weapon_attachment attachment = fpw_weapon_get(first_person, slot_index)->attachment;
            attachment.weapon_render_model_index = NONE;
            attachment.weapon_animation_graph_index = first_person->custom_animation_graph_index;
            first_person_weapon_attach_weapon_slot(user_index, slot_index, &attachment, true);
        }
        first_person_weapon_data *weapon = fpw_weapon_get(first_person, 0);
        result = weapon->animation_manager.graph != NONE;
        if (result)
        {
            result = ((c_animation_manager *)&weapon->animation_manager)->set_custom_goal(first_person->custom_animation_id, FLAG(_allow_weapon_change));
            ::first_person_weapon_start_interpolation(user_index, 0, k_standard_interpolation_time);
        }
        if (!result)
        {
            fpw_first_person_get(user_index)->flags &= ~FLAG(_first_person_waiting_for_custom_animation_bit);
            first_person_handle_raising_weapon(user_index, 0);
            return result;
        }
    }
    else
    {
        for (long slot_index = 0; slot_index < 2; slot_index++)
            ((c_animation_manager *)&fpw_weapon_get(first_person, slot_index)->animation_manager)->set_state_position_to_last_frame();
        result = true;
    }
    return result;
}

// @address 0x48f0e8 first_person_handle_weapon_lowering_complete
extern "C" bool first_person_handle_weapon_lowering_complete(long user_index)
{
    bool result = false;
    if (VALID_INDEX(user_index, 4))
        result = first_person_weapons_restore_user(user_index);
    return result;
}

static __forceinline bool first_person_weapons_set_custom_animation_for_user(
    first_person_weapon *users, long user_index, long graph_index, long animation_name, unsigned char start)
{
    bool result = false;
    const c_model_animation_graph *graph = (const c_model_animation_graph *)global_tag_instances[(unsigned short)graph_index].definition;
    if (graph)
    {
        c_animation_id animation = graph->find_animation(animation_name);
        if (animation.valid())
        {
            first_person_weapon *first_person = &users[user_index];
            result = true;
            first_person->flags |= FLAG(_first_person_waiting_for_custom_animation_bit);
            first_person->custom_animation_graph_index = graph_index;
            first_person->custom_animation_id = animation;
            if (!start || !first_person_handle_lowering_weapon_on_unit(user_index, 0))
                result = first_person_handle_weapon_lowering_complete(user_index);
        }
    }
    return result;
}

// @address 0x48eff0 first_person_setup_custom_animation_on_unit
extern "C" bool first_person_setup_custom_animation_on_unit(long unit_index, long animation_graph_index, long animation_name_id, unsigned char put_away_weapon)
{
    first_person_weapon *users = (first_person_weapon *)g_first_person_weapon_data;
    long user_index = first_person_weapons_find_user_index_from_unit(unit_index);
    bool result = false;
    if (VALID_INDEX(user_index, 4))
    {
        const c_model_animation_graph *graph = (const c_model_animation_graph *)global_tag_instances[(unsigned short)animation_graph_index].definition;
        if (graph)
        {
            c_animation_id animation = graph->find_animation(animation_name_id);
            if (animation.valid())
            {
                first_person_weapon *first_person = &users[user_index];
                result = true;
                first_person->flags |= FLAG(_first_person_waiting_for_custom_animation_bit);
                first_person->custom_animation_graph_index = animation_graph_index;
                first_person->custom_animation_id = animation;
                if (!put_away_weapon || !first_person_handle_lowering_weapon_on_unit(user_index, 0))
                    result = first_person_handle_weapon_lowering_complete(user_index);
            }
        }
    }
    switch (result)
    {
    case false:
    case true:
        return result;
    default:
        // match: 0x48eff0: unreachable hint omits dead branch check
        __assume(0);
    }
}
// @address 0x48e578 process_first_person_weapon_ik
extern "C" void process_first_person_weapon_ik(long user_index, render_first_person_model *first_person_arms_model, render_first_person_model *first_person_weapon_model)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *primary = fpw_weapon_get(first_person, 0);
    first_person_weapon_data *secondary = fpw_weapon_get(first_person, 1);
    if ((primary->flags & FLAG(_weapon_visible_bit)) != 0 && (secondary->flags & FLAG(_weapon_visible_bit)) == 0 &&
        primary->attachment.weapon_index != -1 && primary->attachment.weapon_class != _string_id_global__dual)
    {
        object_header_datum *header = object_header_get(first_person->unit_index);
        if (((1 << header->type >> (0)) & 1) != 0)
        {
            fpw_manager *animations = &primary->animation_manager;
            if (((const c_animation_manager *)animations)->valid())
            {
                t_short_fixed<13> slider_value;
                memcpy(&slider_value, first_person->ik_slider, sizeof(slider_value));
                if (slider_value.m_value > 0)
                {
                    float blend = slider_value.export_real();
                    ik_point_iterator iterator;
                    iterator.marker_name = -1;
                    iterator.attach_to_marker_name = -1;
                    iterator.index = -1;
                    iterator.pass = ik_point_iterator::_source_mode_and_weapon;
                    iterator.mode_name = animations->current.mode;
                    const c_model_animation_graph *graph =
                        (const c_model_animation_graph *)tag_get('jmad', animations->graph);
                    iterator.weapon_class_name = animations->current.weapon_class;
                    if (graph->find_next_weapon_ik_point(&iterator))
                    {
                        do
                        {
                            long attach_marker = iterator.attach_to_marker_name;
                            if (attach_marker != -1 && attach_marker != 0)
                            {
                                long unit_render_model = primary->attachment.hands_render_model_index;
                                long weapon_render_model = primary->attachment.weapon_render_model_index;
                                if (unit_render_model != -1 && weapon_render_model != -1)
                                {
                                    render_model_definition *unit_render =
                                        (render_model_definition *)tag_get('mode', unit_render_model);
                                    long unit_group =
                                        render_model_find_marker_group_by_name(unit_render_model, iterator.marker_name);
                                    long weapon_group =
                                        render_model_find_marker_group_by_name(weapon_render_model, attach_marker);
                                    if (unit_group != -1 && weapon_group != -1)
                                    {
                                        render_model_marker_group *unit_markers =
                                            (render_model_marker_group *)unit_render->marker_groups.address + unit_group;
                                        render_model_definition *weapon_render =
                                            (render_model_definition *)tag_get('mode', weapon_render_model);
                                        render_model_marker_group *weapon_markers =
                                            (render_model_marker_group *)weapon_render->marker_groups.address + weapon_group;
                                        if (unit_markers->markers.count > 0 && weapon_markers->markers.count > 0)
                                        {
                                            render_model_marker *unit_marker =
                                                (render_model_marker *)unit_markers->markers.address;
                                            render_model_marker *weapon_marker =
                                                (render_model_marker *)weapon_markers->markers.address;
                                            real_matrix4x3 unit_marker_matrix;
                                            real_matrix4x3 weapon_marker_matrix;
                                            matrix4x3_from_point_and_quaternion(
                                                &unit_marker_matrix, &unit_marker->translation, &unit_marker->rotation);
                                            matrix4x3_from_point_and_quaternion(
                                                &weapon_marker_matrix, &weapon_marker->translation, &weapon_marker->rotation);
                                            matrix4x3_multiply(&first_person_weapon_model->node_matrices[weapon_marker->node_index],
                                                         &weapon_marker_matrix, &weapon_marker_matrix);
                                            render_model_apply_two_bone_ik(unit_render_model, unit_marker->node_index,
                                                         &unit_marker_matrix, &weapon_marker_matrix,
                                                         blend, unit_render->nodes.count, first_person_arms_model->node_matrices);
                                        }
                                    }
                                }
                            }
                            iterator.mode_name = animations->current.mode;
                            graph = (const c_model_animation_graph *)tag_get('jmad', animations->graph);
                            iterator.weapon_class_name = animations->current.weapon_class;
                        } while (graph->find_next_weapon_ik_point(&iterator));
                    }
                }
            }
        }
    }
}

struct effect_vector_field;

// @address 0x48bcd0 handle_first_person_animation_event_callback
extern "C" void handle_first_person_animation_event_callback(long user_index, const s_animation_event_data *event_data, long weapon_slot)
{
    if (g_director_globals->director_info[user_index].perspective == _director_perspective_first_person)
    {
        first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), weapon_slot);
        long weapon_index = weapon->attachment.weapon_index;
        if (weapon_index != -1)
        {
            if (event_data->event_type == _animation_event_sound_trigger)
            {
                long sound_index = event_data->event_tag_index;
#if !defined(_XBOX) || defined(__clang__)
                // PC: a Campaign bot's own first-person sounds are not played (game/campaign_bots_hooks.h).
                if (campaign_bot_user(user_index))
                    sound_index = -1;
#endif
                if (sound_index != -1)
                {
                    bool play = true;
                    if (((event_data->event_flags >> (_key_event_fp_no_aged_weapons)) & 1))
                    {
                        weapon_datum *weapon_data = (weapon_datum *)
                            object_get_and_verify_type(weapon_index, _object_mask_weapon);
                        if (weapon_is_age_based(weapon_data->definition_index)
                            && fabsf(weapon_data->age - 1.0f) < 0.0001f)
                            play = false;
                    }
                    if (!play)
                        return;
                    long sound_result = object_impulse_sound_new(weapon_index, sound_index, -1,
                        global_origin3d, global_forward3d, 1.0f);
                    weapon->current_sound_index = sound_result;
                    weapon->current_sound_state = weapon->animation_manager.current.state;
                    return;
                }
            }
            if (event_data->event_type == _animation_event_effect_trigger)
            {
                long effect_index = event_data->event_tag_index;
                if (effect_index != -1)
                {
                    s_damage_owner owner;
                    damage_compute_damage_owner_from_object_index(weapon_index, &owner);
                    long marker = event_data->marker_name;
                    if (marker != -1 && marker != 0)
                    {
                        effect_new_attached_from_marker_name(effect_index, &owner, _string_id_global__reload_empty, weapon_index, -1, marker, 0.0f, 0.0f, 0, 0, 0, _effect_not_deterministic);
                        return;
                    }
                    effect_new_from_object(effect_index, &owner, 104, weapon_index, 0.0f, 0.0f, 0, 0, _effect_not_deterministic);
                }
            }
        }
    }
}

enum e_unit_messages;
// @address 0x48a930 ?first_person_weapon_handle_message@@YAXJJW4e_unit_messages@@J@Z
void first_person_weapon_handle_message(long unit_index, long weapon_index, e_unit_messages unit_message, long weapon_slot)
{
    long state = first_person_weapon_state_from_message((short)unit_message);
    for (long user_index = 0; user_index < 4; ++user_index)
    {
        first_person_weapon *first_person = fpw_first_person_get(user_index);
        if (first_person->unit_index == unit_index)
        {
            first_person_weapon *user = fpw_first_person_get(user_index);
            first_person_weapon_data *weapon = fpw_weapon_get(user, weapon_slot);
            switch (unit_message)
            {
            case _unit_message_ready_primary:
            case _unit_message_ready_secondary:
            case _unit_message_unready_primary:
            case _unit_message_unready_secondary:
                first_person_weapon_attach(user_index, user->attachment.unit_index, false);
                break;
            case _unit_message_weapon_primary_fire:
            case _unit_message_weapon_secondary_fire:
                weapon->firing_push_back_velocity += 0.05f;
                break;
            }
            bool suppress = weapon->current_sound_index != -1 && weapon->current_sound_state != state;
            long message_value = unit_message;
            if (message_value >= _unit_message_weapon_reload_continuous_while_empty && message_value <= _unit_message_weapon_reload_continuous_exit)
                suppress = false;
            if (state != -1)
                first_person_weapon_set_state(user_index, weapon_slot, state, suppress);
        }
    }
    if (weapon_index != -1)
        weapon_setup_first_person_emulation(weapon_index, state);
}


extern "C" {
}

static __forceinline const c_model_animation_graph *first_person_weapons_get_graph(long graph_tag_index)
{
    return (const c_model_animation_graph *)tag_get('jmad', graph_tag_index);
}
static __forceinline c_animation_id first_person_weapons_channel_get_animation_id(const c_animation_channel *channel)
{
    return channel->m_animation_id;
}
static __forceinline const c_model_animation *first_person_weapons_channel_get_animation(const c_animation_channel *channel)
{
    const c_model_animation *animation = NULL;
    if (channel->m_animation_id.valid())
        animation = first_person_weapons_get_graph(channel->m_graph_index)->get_animation(channel->m_animation_id);
    return animation;
}
static __forceinline const c_model_animation *first_person_weapons_channel_find_animation(const c_animation_channel *channel)
{
    const c_model_animation *animation = NULL;
    if (first_person_weapons_channel_get_animation_id(channel).valid())
        first_person_weapons_get_graph(channel->m_graph_index)->get_graph_and_animation(channel->m_animation_id, NULL, &animation);
    return animation;
}
static __forceinline const c_model_animation *first_person_weapons_get_state_animation(const fpw_manager *animations)
{
    const c_animation_channel *state_channel = (const c_animation_channel *)&animations->channels[0];
    const c_model_animation *animation = NULL;
    if (state_channel->m_animation_id.valid())
        animation = first_person_weapons_channel_find_animation(state_channel);
    return animation;
}
static __forceinline short first_person_weapons_graph_get_node_count(const c_model_animation_graph *graph)
{
    return (short)graph->m_node_list.count;
}
static __forceinline long first_person_weapons_get_node_count(const fpw_manager *animations)
{
    const c_model_animation_graph *graph = first_person_weapons_get_graph(animations->graph);
    long node_count = 0;
    if (graph)
        node_count = first_person_weapons_graph_get_node_count(graph);
    return node_count;
}
static __forceinline bool first_person_weapons_animations_valid_goals(const fpw_manager *animations)
{
    bool valid_goals = ((animations->flags >> (_animation_manager_valid_goals_underway)) & 1);
    return valid_goals;
}
static __forceinline bool first_person_weapons_animations_valid(const fpw_manager *animations)
{
    return animations->graph != -1 && first_person_weapons_animations_valid_goals(animations) &&
        animations->channels[0].valid();
}
static const float k_interpolation_ratio_epsilon = 0.0001f;
static __forceinline void first_person_weapons_interpolate_node_orientations(
    const c_interpolator_control *control, short node_count, const real_orientation *orientations, real_orientation *result_orientations)
{
    if (control->enabled())
    {
        float ratio = control->get_ratio();
        if (fabsf(ratio - 1.0f) >= k_interpolation_ratio_epsilon)
        {
            for (short node_index = 0; node_index < node_count; node_index++, orientations++, result_orientations++)
                orientations_interpolate(orientations, result_orientations, ratio, result_orientations);
        }
    }
}
static __forceinline void first_person_weapons_matrix4x3_translation(real_matrix4x3 *matrix, const real_point3d *translation)
{
    matrix->scale = 1.0f;
    matrix->forward.i = 1.0f;
    matrix->forward.j = 0.0f;
    matrix->forward.k = 0.0f;
    matrix->left.i = 0.0f;
    matrix->left.j = 1.0f;
    matrix->left.k = 0.0f;
    matrix->up.i = 0.0f;
    matrix->up.j = 0.0f;
    matrix->up.k = 1.0f;
    matrix->position = *translation;
}
static __forceinline void first_person_weapons_compute_view_offset_matrix(long user_index, real_matrix4x3 *view_matrix)
{
    const s_observer *observer = &g_observer_globals->observers[user_index];
    float tangent = tan(0.5f * observer->result.vertical_field_of_view);
    float yaw = atan(0.0f);
    float pitch = atan(tangent * observer->view_offset.j);
    matrix3x3_from_angles(&view_matrix->matrix3x3, -yaw, -pitch, 0.0f);
    view_matrix->position = *global_origin3d;
    // PC: drop the viewmodel slightly in Z when Crosshair Position is Centered (0 deg pitch) so the gun and muzzle
    // markers stay dead-aligned with center without exposing unfinished left-arm geometry.
    view_matrix->position.z = camera_crosshair_setting_viewmodel_z_offset();
    view_matrix->scale = 1.0f;
}
static __forceinline long first_person_weapons_get_rounds_total(long weapon_index, short magazine_index)
{
    const weapon_datum *weapon =
        (const weapon_datum *)object_get_and_verify_type(weapon_index, _object_mask_weapon);
    return weapon->magazines[_weapon_magazine_primary].rounds_loaded + weapon_get_rounds_inventory(weapon_index, magazine_index, false);
}
template <typename t_type>
static __forceinline const t_type &first_person_weapons_pin(const t_type &value, const t_type &minimum, const t_type &maximum)
{
    const t_type &bounded = value > minimum ? value : minimum;
    return bounded < maximum ? bounded : maximum;
}


// @address 0x48cc58 ?first_person_weapon_build_node_matrices@@YAXJJ@Z
void first_person_weapon_build_node_matrices(long user_index, long weapon_slot)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    long weapon_index = weapon->attachment.weapon_index;
    if (((weapon->flags >> (_weapon_node_table_valid_bit)) & 1) && ((weapon->flags >> (_arm_node_table_valid_bit)) & 1) && weapon_index != -1 && weapon->attachment.hands_render_model_index != -1)
    {
        long weapon_model_index = weapon->attachment.weapon_render_model_index;
        const weapon_datum *weapon_object =
            (const weapon_datum *)object_get_and_verify_type(weapon_index, _object_mask_weapon);
        const weapon_definition *weapon_tag = (const weapon_definition *)tag_get('weap', weapon_object->definition_index);
        fpw_manager *animations = &weapon->animation_manager;
        const render_model_definition *hands_model = (const render_model_definition *)tag_get('mode', weapon->attachment.hands_render_model_index);
        const render_model_definition *weapon_model = NULL;
        c_animation_manager *animation_manager = (c_animation_manager *)animations;
        c_animation_channel channel;
        if (weapon_model_index != -1)
            weapon_model = (const render_model_definition *)tag_get('mode', weapon->attachment.weapon_render_model_index);

        weapon->node_orientations_count = first_person_weapons_get_node_count(&weapon->animation_manager);
        real_orientation *orientations = (real_orientation *)first_person_weapons_orientations_get(user_index, weapon_slot);
        for (long node_index = 0; node_index < weapon->node_orientations_count; node_index++)
            orientations[node_index] = *global_identity_orientation;

        if (weapon_model)
        {
            for (short node_index = 0; node_index < weapon_model->nodes.count; node_index++)
            {
                short orientation_index = (short)weapon->weapon_node_remapping_table[node_index];
                const render_model_node *node = TAG_BLOCK_GET_ELEMENT(&weapon_model->nodes, node_index, render_model_node);
                if (orientation_index != -1)
                {
                    orientations[orientation_index].rotation = node->default_rotation;
                    orientations[orientation_index].translation = node->default_translation;
                    orientations[orientation_index].scale = 1.0f;
                }
            }
        }
        for (short node_index = 0; node_index < hands_model->nodes.count; node_index++)
        {
            short orientation_index = (short)weapon->hands_node_remapping_table[node_index];
            const render_model_node *node = TAG_BLOCK_GET_ELEMENT(&hands_model->nodes, node_index, render_model_node);
            if (orientation_index != -1)
            {
                orientations[orientation_index].rotation = node->default_rotation;
                orientations[orientation_index].translation = node->default_translation;
                orientations[orientation_index].scale = 1.0f;
            }
        }

        if (first_person_weapons_animations_valid(animations))
        {
            bool interpolate = true;
            animation_manager->get_node_orientations(NULL, 1.0f, NULL, weapon->node_orientations_count, orientations, 0, 0);
            if (weapon_model)
                object_apply_function_overlay_node_orientations(weapon_index, weapon_model, animation_manager, NULL, weapon->node_orientations_count, orientations);
            const c_model_animation *state_animation = first_person_weapons_get_state_animation(animations);
            if (state_animation && ((state_animation->playback_flags >> (_disable_weapon_aiming_screen)) & 1))
                interpolate = false;

            ((c_interpolator_control *)&first_person->seconds_elapsed)->set_status(interpolate, interpolate ? 0.4f : 0.2f);
            if (((c_interpolator_control *)&first_person->seconds_elapsed)->enabled())
            {
                float ratio = ((c_interpolator_control *)&first_person->seconds_elapsed)->get_ratio();
                if (ratio > 0.0001f)
                {
                    if ((&weapon->moving_channel)->valid())
                        weapon->moving_channel.apply_weighted_node_orientations(NULL, ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                    if ((&weapon->jitter_channel)->valid())
                        weapon->jitter_channel.apply_weighted_node_orientations(
                            NULL, ratio * (0.5f + weapon_object->overcharged), NULL, weapon->node_orientations_count, orientations, NULL, 0);

                    bool blend_screen_applied = false;
                    if (weapon->pitch_and_turn_id.valid() && animation_manager->setup_animation_channel_by_index(&channel, weapon->pitch_and_turn_id, 0))
                    {
                        channel.apply_weighted_blend_screen_node_orientations(
                            first_person->turning.i, first_person->aim_pitch, ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                        blend_screen_applied = true;
                    }
                    if (weapon->overlays_id.valid() && animation_manager->setup_animation_channel_by_index(&channel, weapon->overlays_id, 0))
                    {
                        if (first_person_weapons_channel_get_animation((const c_animation_channel *)&channel)->get_frame_count() >= 9)
                        {
                            if (first_person->position.i > 0.0f)
                            {
                                channel.set_frame_position(0.0f);
                                channel.apply_weighted_node_orientations(
                                    NULL, first_person->position.i *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                            }
                            else if (first_person->position.i < 0.0f)
                            {
                                channel.set_frame_position(1.0f);
                                channel.apply_weighted_node_orientations(
                                    NULL, -first_person->position.i *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                            }
                            if (first_person->position.j > 0.0f)
                            {
                                channel.set_frame_position(3.0f);
                                channel.apply_weighted_node_orientations(
                                    NULL, first_person->position.j *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                            }
                            else if (first_person->position.j < 0.0f)
                            {
                                channel.set_frame_position(2.0f);
                                channel.apply_weighted_node_orientations(
                                    NULL, -first_person->position.j *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                            }
                            if (!blend_screen_applied)
                            {
                                if (first_person->turning.i > 0.0f)
                                {
                                    channel.set_frame_position(4.0f);
                                    channel.apply_weighted_node_orientations(
                                        NULL, first_person->turning.i *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                                }
                                else if (first_person->turning.i < 0.0f)
                                {
                                    channel.set_frame_position(5.0f);
                                    channel.apply_weighted_node_orientations(
                                        NULL, -first_person->turning.i *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                                }
                                if (first_person->turning.j > 0.0f)
                                {
                                    channel.set_frame_position(7.0f);
                                    channel.apply_weighted_node_orientations(
                                        NULL, first_person->turning.j *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                                }
                                else if (first_person->turning.j < 0.0f)
                                {
                                    channel.set_frame_position(6.0f);
                                    channel.apply_weighted_node_orientations(
                                        NULL, -first_person->turning.j *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                                }
                            }
                            if (weapon->firing_push_back > 0.0f)
                            {
                                channel.set_frame_position(8.0f);
                                channel.apply_weighted_node_orientations(
                                    NULL, weapon->firing_push_back *ratio, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                            }
                        }
                        else
                        {
                            weapon->overlays_id.clear();
                        }
                    }
                }
            }

            if (weapon->ammunition_id.valid() && first_person_weapons_internal_setup_animation_channel_by_index(animation_manager, &channel, weapon->ammunition_id, 0))
            {
                const c_model_animation *animation = first_person_weapons_channel_get_animation((const c_animation_channel *)&channel);
                if (weapon_tag->weapon_type == _weapon_type_needler && (animations->current.state == _string_id_global__reload_empty ||
                    animations->current.state == _string_id_global__reload_full))
                {
                    short frame = weapon_object->magazines[_weapon_magazine_primary].rounds_loaded;
                    short ticks = weapon_object->magazines[_weapon_magazine_primary].original_time - weapon_object->magazines[_weapon_magazine_primary].state_timer;
                    if (ticks >= 44)
                    {
                        const weapon_magazine_definition *magazine = TAG_BLOCK_GET_ELEMENT(&weapon_tag->magazines, 0, weapon_magazine_definition);
                        float scale = MIN((float)(ticks - 44) / 5.0f, 1.0f);
                        short rounds = (short)first_person_weapons_get_rounds_total(weapon_index, _weapon_magazine_primary);
                        short maximum = MIN(rounds, magazine->rounds_loaded_maximum);
                        frame += (short)((float)(maximum - frame) * scale);
                    }
                    channel.set_frame_position((float)frame);
                    channel.apply_weighted_node_orientations(NULL, 1.0f, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                }
                else
                {
                    channel.set_frame_position(
                        (float)first_person_weapons_pin<long>(weapon_object->magazines[_weapon_magazine_primary].rounds_loaded, 0, animation->get_frame_count() - 1));
                    channel.apply_weighted_node_orientations(NULL, 1.0f, NULL, weapon->node_orientations_count, orientations, NULL, 0);
                }
            }

            if (((first_person->flags >> (_first_person_node_orientations_valid_bit)) & 1) && ((c_interpolator_control *)&animations->elapsed)->enabled())
                first_person_weapons_interpolate_node_orientations(
                    (c_interpolator_control *)&animations->elapsed, (short)weapon->node_orientations_count, orientations + 64, orientations);
        }

        first_person->flags |= FLAG(_first_person_node_orientations_valid_bit);
        real_matrix4x3 base_matrix;
        first_person_weapons_matrix4x3_translation(&base_matrix, &weapon_tag->first_person_weapon_offset);
        weapon->node_matrices_count = weapon->node_orientations_count;
        if (weapon->weapon_root_node_index != -1 && weapon->opposite_hand_node_index != -1)
            first_person_weapons_get_graph(animations->graph)
                ->node_matrices_from_orientations_with_gun_hand_swap(
                    weapon->node_matrices, orientations, &base_matrix, weapon->weapon_root_node_index, weapon->opposite_hand_node_index);
        else
            first_person_weapons_get_graph(animations->graph)->node_matrices_from_orientations(weapon->node_matrices, orientations, &base_matrix);

        if (weapon->camera_control_node != -1)
        {
            weapon->camera_control_offset_matrix = weapon->node_matrices[weapon->camera_control_node];
            weapon->camera_control_offset_matrix.position.x -= weapon_tag->first_person_weapon_offset.x;
            weapon->camera_control_offset_matrix.position.y -= weapon_tag->first_person_weapon_offset.y;
            weapon->camera_control_offset_matrix.position.z -= weapon_tag->first_person_weapon_offset.z;
            weapon->flags |= FLAG(_first_person_camera_matrix_ready_bit);
        }
        else
        {
            weapon->flags &= ~FLAG(_first_person_camera_matrix_ready_bit);
        }

        real_matrix4x3 view_offset_matrix;
        first_person_weapons_compute_view_offset_matrix(user_index, &view_offset_matrix);
        long node_count = first_person_weapons_get_node_count(animations);
        for (long node_index = 0; node_index < node_count; node_index++)
        {
            if (node_index != weapon->camera_control_node)
                matrix4x3_multiply(&view_offset_matrix, &weapon->node_matrices[node_index], &weapon->node_matrices[node_index]);
        }
        channel.initialize();
    }
}

// ---- 0x476f50 first_person_weapon_attach_weapon_slot ----

static __forceinline void first_person_weapons_set_weapon_visible(long user_index, long slot_index, bool visible)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), slot_index);
    if (visible != ((weapon->flags >> (_weapon_visible_bit)) & 1))
    {
        if (visible)
            weapon->flags |= FLAG(_weapon_visible_bit);
        else
            weapon->flags &= ~FLAG(_weapon_visible_bit);
    }
}
static __forceinline void first_person_weapons_set_weapon_attached(long user_index, long slot_index, bool attached)
{
    first_person_weapon_data *weapon = fpw_weapon_get(fpw_first_person_get(user_index), slot_index);
    if (attached != (((long)weapon->flags >> (_weapon_attached_bit)) & 1))
    {
        if (attached)
            weapon->flags |= FLAG(_weapon_attached_bit);
        else
            weapon->flags &= ~FLAG(_weapon_attached_bit);
        effects_notify_first_person(user_index, weapon->attachment.weapon_index, attached);
    }
}
static __forceinline long first_person_weapons_graph_find_node(const c_model_animation_graph *graph, long node_name)
{
    for (long node_index = 0; node_index < graph->m_node_list.count; node_index++)
    {
        if (((const animation_graph_node *)graph->m_node_list.address)[node_index].name == node_name)
            return node_index;
    }
    return NONE;
}
static __forceinline long first_person_weapons_graph_find_node_with_flags(const c_model_animation_graph *graph, unsigned long flags)
{
    for (long node_index = 0; node_index < graph->m_node_list.count; node_index++)
    {
        if ((((const animation_graph_node *)graph->m_node_list.address)[node_index].model_flags & flags) == flags)
            return node_index;
    }
    return NONE;
}

// @address 0x48dec8 ?first_person_weapon_attach_weapon_slot@@YAXJJPBUfirst_person_weapon_attachment@@_N@Z
// match: 0x48dec8: pointer __restrict qualifier prevents alias reload
void first_person_weapon_attach_weapon_slot(long user_index, long weapon_slot, const first_person_weapon_attachment *__restrict attachment, bool force_rebuild)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    first_person_weapon_data *weapon = fpw_weapon_get(first_person, weapon_slot);
    bool was_visible = ((weapon->flags >> (_weapon_visible_bit)) & 1);
    bool attached = true;
    first_person_weapons_set_weapon_visible(user_index, weapon_slot, false);
    first_person_weapons_set_weapon_attached(user_index, weapon_slot, false);
    first_person_weapon_attachment previous_attachment = weapon->attachment;
    bool unit_changed = weapon->attachment.unit_index != attachment->unit_index;
    bool models_changed =
        weapon->attachment.player_character_type != attachment->player_character_type ||
        weapon->attachment.weapon_render_model_index != attachment->weapon_render_model_index ||
        weapon->attachment.weapon_animation_graph_index != attachment->weapon_animation_graph_index ||
        weapon->attachment.hands_render_model_index != attachment->hands_render_model_index ||
        weapon->attachment.body_render_model_index != attachment->body_render_model_index ||
        weapon->attachment.weapon_node_count != attachment->weapon_node_count ||
        weapon->weapon_node_remapping_table_count != attachment->weapon_node_count ||
        weapon->attachment.hands_node_count != attachment->hands_node_count ||
        weapon->hands_node_remapping_table_count != attachment->hands_node_count;
    if (force_rebuild || unit_changed)
    {
        matrix4x3_identity(&weapon->camera_control_offset_matrix);
        weapon->flags &= ~FLAG(_first_person_camera_matrix_ready_bit);
        attached = attached && attachment->unit_index != NONE;
    }

    bool valid = attached;
    if (!attached || force_rebuild || models_changed)
    {
        valid = false;
        first_person->flags &= ~FLAG(_first_person_node_orientations_valid_bit);
        weapon->node_matrices_count = 0;
        weapon->flags &= ~FLAG(_arm_node_table_valid_bit);
        weapon->flags &= ~FLAG(_weapon_node_table_valid_bit);
        if (attachment->unit_index != NONE && attachment->weapon_index != NONE)
        {
            if (attachment->weapon_animation_graph_index != NONE)
            {
                if (attachment->weapon_animation_graph_index != weapon->attachment.weapon_animation_graph_index)
                    ((c_animation_manager *)&weapon->animation_manager)->reset_graph(attachment->weapon_animation_graph_index, NONE, false);
                weapon->camera_control_node = first_person_weapons_graph_find_node(first_person_weapons_get_graph(weapon->animation_manager.graph), _string_id_global__camera_control);
                if (attachment->hands_render_model_index != NONE)
                {
                    if (((c_animation_manager *)&weapon->animation_manager)
                            ->build_model_mapping_table(attachment->hands_render_model_index, &weapon->hands_node_remapping_table_count,
                                weapon->hands_node_remapping_table, NUMBEROF(weapon->hands_node_remapping_table)))
                    {
                        weapon->flags |= FLAG(_arm_node_table_valid_bit);
                        memcpy(weapon->hands_matrix_remapping_table, weapon->hands_node_remapping_table, sizeof(weapon->hands_node_remapping_table));
                        if (weapon_slot != 0)
                        {
                            const c_model_animation_graph *graph = first_person_weapons_get_graph(weapon->animation_manager.graph);
                            for (long node_index = 0; node_index < weapon->hands_node_remapping_table_count; node_index++)
                            {
                                long graph_node_index = weapon->hands_node_remapping_table[node_index];
                                if (graph_node_index != NONE && !((((const animation_graph_node *)graph->m_node_list.address)[graph_node_index].model_flags >> (k_animation_node_model_left_arm_bit)) & 1))
                                    weapon->hands_matrix_remapping_table[node_index] = NONE;
                            }
                        }
                    }
                }
                else
                {
                    weapon->flags |= FLAG(_arm_node_table_valid_bit);
                    memset(weapon->hands_node_remapping_table, NONE, sizeof(weapon->hands_node_remapping_table));
                    weapon->hands_node_remapping_table_count = 0;
                }
                if (attachment->weapon_render_model_index != NONE)
                {
                    if (((c_animation_manager *)&weapon->animation_manager)
                            ->build_model_mapping_table(attachment->weapon_render_model_index, &weapon->weapon_node_remapping_table_count,
                                weapon->weapon_node_remapping_table, NUMBEROF(weapon->weapon_node_remapping_table)))
                    {
                        weapon->flags |= FLAG(_weapon_node_table_valid_bit);
                        weapon->weapon_root_node_index = NONE;
                        weapon->opposite_hand_node_index = NONE;
                        if (weapon_slot != 0 && weapon->weapon_node_remapping_table_count > 0)
                        {
                            const c_model_animation_graph *graph = first_person_weapons_get_graph(weapon->animation_manager.graph);
                            long root_node_index = weapon->weapon_node_remapping_table[0];
                            if (root_node_index != NONE)
                            {
                                short parent_node_index = ((const animation_graph_node *)graph->m_node_list.address)[root_node_index].parent_node_index;
                                if (parent_node_index != NONE)
                                {
                                    if (((((const animation_graph_node *)graph->m_node_list.address)[parent_node_index].model_flags >> (k_animation_node_model_left_hand_bit)) & 1))
                                        weapon->opposite_hand_node_index = (short)first_person_weapons_graph_find_node_with_flags(graph, FLAG(k_animation_node_model_right_hand_bit));
                                    else
                                        weapon->opposite_hand_node_index = (short)first_person_weapons_graph_find_node_with_flags(graph, FLAG(k_animation_node_model_left_hand_bit));
                                    if (weapon->opposite_hand_node_index != NONE)
                                        weapon->weapon_root_node_index = (short)root_node_index;
                                }
                            }
                        }
                    }
                }
                else
                {
                    weapon->flags |= FLAG(_weapon_node_table_valid_bit);
                    memset(weapon->weapon_node_remapping_table, NONE, sizeof(weapon->weapon_node_remapping_table));
                    weapon->weapon_node_remapping_table_count = 0;
                    weapon->weapon_root_node_index = NONE;
                    weapon->opposite_hand_node_index = NONE;
                }
                valid = ((weapon->flags >> (_weapon_node_table_valid_bit)) & 1) && ((weapon->flags >> (_arm_node_table_valid_bit)) & 1);
            }
        }
        else
        {
            attached = false;
        }
    }

    weapon->firing_push_back = 0.0f;
    weapon->firing_push_back_velocity = 0.0f;
    weapon->ticks_idle = 0;
    memcpy(&weapon->attachment, attachment, sizeof(*attachment));
    first_person_weapon_reset_sound(user_index, weapon_slot);
    first_person_weapon_reset_interpolation(user_index, weapon_slot);
    ((c_interpolator_control *)&first_person->seconds_elapsed)->disable();
    if (attached)
    {
        first_person_weapons_set_weapon_attached(user_index, weapon_slot, true);
        bool same_weapon = (previous_attachment.weapon_class == weapon->attachment.weapon_class && !models_changed) ||
            previous_attachment.weapon_index == weapon->attachment.weapon_index;
        bool update_goal = valid && same_weapon && !unit_changed && !force_rebuild;
        first_person_weapon_setup_animations(user_index, weapon_slot, update_goal);
        if (was_visible)
            first_person_weapons_set_weapon_visible(user_index, weapon_slot, true);
        if (force_rebuild || models_changed)
            first_person_weapon_build_node_matrices(user_index, weapon_slot);
    }
    else
    {
        first_person_weapon_clear_animations(user_index, weapon_slot);
    }
}

static __forceinline long first_person_weapon_render_model_node_count(long render_model_index)
{
    return TAG_GET('mode', render_model_definition, render_model_index)->nodes.count;
}

// @address 0x48d900 ?first_person_weapon_attach@@YA_NJJ_N@Z
bool first_person_weapon_attach(long user_index, long unit_index, bool force_rebuild)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    if (first_person->unit_index != unit_index)
    {
        force_rebuild = true;
        first_person->unit_index = unit_index;
        first_person->flags &= ~FLAG(_first_person_facing_valid_bit);
    }
    if (force_rebuild || first_person->unit_index != NONE)
    {
        if (((first_person->flags >> (_first_person_attachment_suspended_bit)) & 1))
        {
            first_person->flags |= FLAG(_first_person_attachment_pending_bit);
        }
        else
        {
            first_person_weapon_attachment attachment;
            memset(&attachment, NONE, sizeof(attachment));
            attachment.unit_index = first_person->unit_index;
            if (attachment.unit_index != NONE)
            {
                const unit_datum *unit = (const unit_datum *)object_get_and_verify_type(attachment.unit_index, _object_mask_unit);
                attachment.weapon_class = first_person_weapons_unit_is_dual_wielding(attachment.unit_index) ? _string_id_global__dual : _string_id_global__any;
                if (unit->unit.player_index != NONE)
                {
                    const s_game_globals *game_globals = (const s_game_globals *)global_game_globals;
                    attachment.player_character_type = player_get_character_type(unit->unit.player_index);
                    if (VALID_INDEX(attachment.player_character_type, game_globals->player_representation.count()))
                    {
                        const s_game_globals_player_representation *representation = &game_globals->player_representation[attachment.player_character_type];
                        if (representation->first_person_hands.index != NONE)
                        {
                            attachment.hands_render_model_index = representation->first_person_hands.index;
                            attachment.body_render_model_index = representation->first_person_body.index;
                            attachment.hands_node_count = first_person_weapon_render_model_node_count(representation->first_person_hands.index);
                        }
                    }
                }
            }
            memcpy(&first_person->attachment, &attachment, sizeof(attachment));
            if (attachment.player_character_type != 5)
            {
                for (long slot_index = 0; slot_index < 2; slot_index++)
                {
                    attachment.weapon_index = NONE;
                    attachment.weapon_render_model_index = NONE;
                    attachment.weapon_animation_graph_index = NONE;
                    attachment.weapon_node_count = NONE;
                    if (attachment.unit_index != NONE)
                    {
                        const unit_datum *unit = (const unit_datum *)object_get_and_verify_type(attachment.unit_index, _object_mask_unit);
                        long weapon_index = NONE;
                        signed char weapon_slot = unit->unit.current_weapon_indices[slot_index];
                        if (weapon_slot != NONE)
                            weapon_index = unit->unit.weapon_object_indices[weapon_slot];
                        attachment.weapon_index = weapon_index;
                        if (attachment.weapon_index != NONE)
                        {
                            const weapon_datum *weapon =
                                (const weapon_datum *)object_get_and_verify_type(
                                    attachment.weapon_index, _object_mask_weapon);
                            const weapon_first_person_interface_definition *first_person_interface =
                                weapon_definition_get_first_person_interface_by_character(
                                    TAG_GET('weap', const weapon_definition, weapon->definition_index), attachment.player_character_type);
                            if (first_person_interface && first_person_interface->model.index != NONE)
                            {
                                attachment.weapon_render_model_index = first_person_interface->model.index;
                                attachment.weapon_animation_graph_index = first_person_interface->animations.index;
                                attachment.weapon_node_count = first_person_weapon_render_model_node_count(first_person_interface->model.index);
                            }
                        }
                    }
                    if (((first_person->flags >> (_first_person_weapon_lowered_bit)) & 1) && ((first_person->flags >> (_first_person_waiting_for_custom_animation_bit)) & 1))
                    {
                        attachment.weapon_render_model_index = NONE;
                        attachment.weapon_animation_graph_index = first_person->custom_animation_graph_index;
                    }
                    if (force_rebuild || memcmp(&attachment, &fpw_weapon_get(first_person, slot_index)->attachment, sizeof(attachment)) != 0)
                        first_person_weapon_attach_weapon_slot(user_index, slot_index, &attachment, force_rebuild);
                }
            }
        }
    }
    return first_person->unit_index != NONE;
}

extern "C" {
}

static __forceinline float first_person_weapons_tick_length()
{
    return game_time_globals->tick_length;
}
static __forceinline unsigned long first_person_weapons_flags_get(const first_person_weapon *first_person)
{
    return first_person->flags;
}
static __forceinline s_player_control_output_state *first_person_weapons_control_get(long user_index)
{
    return &player_control_globals->output_state[user_index];
}
static __forceinline const real_euler_angles2d *first_person_weapons_facing_get(long user_index)
{
    s_player_control_output_state *state = first_person_weapons_control_get(user_index);
    return &state->output.desired_angles;
}
static __forceinline float first_person_weapons_signed_angular_difference(float from, float to)
{
    float difference = to - from;
    if (difference >= biped_half_turn_angle())
        difference -= biped_full_turn_angle();
    if (difference <= -biped_half_turn_angle())
        difference += biped_full_turn_angle();
    return difference;
}
static __forceinline bool first_person_weapons_reached_last_frame(const fpw_manager *manager)
{
    bool result = true;
    const c_animation_channel *channel = (const c_animation_channel *)&manager->channels[0];
    if (channel->valid())
        result = (channel->m_state_flags >> _animation_state_reached_last_frame_bit) & 1;
    return result;
}
static inline void first_person_weapons_set_channel_speed(c_animation_channel *channel, float speed)
{
    const float playback_speed = (float)(double)speed;
    ((c_animation_channel *)channel)->m_playback_speed = MAX(playback_speed, 0.0001f);
}
static __forceinline long first_person_weapons_channel_impulse_name(const c_animation_channel *channel)
{
    return ((const c_animation_channel *)channel)->m_impulse_name;
}
static __forceinline bool first_person_weapons_flying_through_air(long unit_index)
{
    const unit_datum *unit = (const unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    bool result = false;
    if (unit->object.object_identifier.get_type() == _object_type_biped)
        result = motor_system_in_airborne_state(unit_index);
    return result;
}
static __forceinline void first_person_weapons_update_interpolators(fpw_manager *manager)
{
    c_interpolator_control *control = (c_interpolator_control *)&manager->elapsed;
    control->update();
    if ((bool)(((unsigned short)manager->control_flags >> c_interpolator_control::k_finished) & 1))
        control->disable();
}
static inline bool first_person_weapons_slider_active(const c_animation_manager *manager)
{
    const fpw_manager *board = (const fpw_manager *)manager;
    const c_mixing_board_definition *definition = NULL;
    if ((unsigned long)board->board <= 2)
        definition = &g_mixing_board_definition_list[board->board];
    t_short_fixed<13> value = manager->get_slider_value_from_chain(_biped_slider_weapon_ik, _mixing_board_parent_slider_regular);
    const unsigned char *slider = (const unsigned char *)manager + definition->m_component_data[_mixing_board_slider].offset
        + (c_mixing_board_definition::get_component_size(_mixing_board_slider) + 37) * _biped_slider_weapon_ik;
    // match: 0x48bf68: u64/u32 ref pair pins register colors; plain values recolor r25/r26, r20-r23, r19/r28
    const unsigned __int64 &wide_slider_state = (unsigned char)*slider;
    // match: 0x48bf68: u64/u32 ref pair pins register colors; plain values recolor r25/r26, r20-r23, r19/r28
    const unsigned long &slider_state = (unsigned long)wide_slider_state;
    return slider_state != 1 && value > 0;
}
static __forceinline const c_animation_channel *first_person_weapons_primary_channel_get(first_person_weapon *first_person)
{
    first_person_weapon_data *const &weapon = fpw_weapon_get(first_person, 0);
    BLAM_ASSUME(weapon != NULL);
    return &weapon->animation_manager.channels[0];
}
static __forceinline bool first_person_weapons_unit_slider_active(long unit_index, const long &type_bit)
{
    bool active = true;
    const object_header_datum *header = object_header_get(unit_index);
    const unit_datum *unit = (const unit_datum *)header->datum;
    const c_animation_manager *manager = (const c_animation_manager *)((const char *)unit + unit->object.animation.offset);
    const unsigned long &object_type = header->type;
    if (((type_bit << object_type) & _object_mask_biped) != 0)
        active = first_person_weapons_slider_active(manager);
    return active;
}
static __forceinline bool first_person_weapons_camera_channel_valid(const c_animation_channel *channel)
{
    // match: 0x48bf68: u64 ref pins the r27/r28 colors in the channel-valid check; a plain value swaps them
    const unsigned __int64 &wide_enabled = (unsigned char)channel->m_initialized;
    const unsigned long enabled = (unsigned long)wide_enabled;
    return enabled != 0 && channel->m_graph_index != NONE && channel->m_animation_id.m_index >= 0;
}

// @rdata 0x8202b4d4
static const float first_person_weapons_authored_rate = 30.0f;

// @address 0x48bf68 ?first_person_weapon_update@@YAXJ@Z
void first_person_weapon_update(long user_index)
{
    first_person_weapon *first_person = fpw_first_person_get(user_index);
    const unit_datum *unit = (const unit_datum *)object_get_and_verify_type(first_person->unit_index, _object_mask_unit);
    bool any_visible = false;
    first_person_weapons_update_camera_estimate(user_index);
    if (!first_person_handle_weapon_down_state(user_index))
    {
        float movement_acceleration = 72.0f;
        float movement_deceleration = 15.0f;
        float turning_acceleration = 27.0f;
        float turning_deceleration = 6.0f;
        first_person_weapon_data *primary_weapon = fpw_weapon_get(first_person, 0);
        BLAM_ASSUME(primary_weapon != NULL);
        if (primary_weapon->attachment.weapon_index != NONE)
        {
            const weapon_datum *weapon =
                (const weapon_datum *)object_get_and_verify_type(
                    primary_weapon->attachment.weapon_index, _object_mask_weapon);
            const weapon_definition *definition = TAG_GET('weap', const weapon_definition, weapon->definition_index);
            if (definition->first_person_movement_max_acceleration != 0.0f)
                movement_acceleration = definition->first_person_movement_max_acceleration;
            if (definition->first_person_movement_max_velocity != 0.0f)
                movement_deceleration = definition->first_person_movement_max_velocity;
            if (definition->first_person_turning_max_acceleration != 0.0f)
                turning_acceleration = definition->first_person_turning_max_acceleration;
            if (definition->first_person_turning_max_velocity != 0.0f)
                turning_deceleration = definition->first_person_turning_max_velocity;
        }
        accelerate_to_position(&first_person->position.i, &first_person->position_velocity.i, unit->unit.throttle.i,
            first_person_weapons_tick_length(), movement_acceleration, movement_deceleration, -1.0f, 1.0f, false);
        accelerate_to_position(&first_person->position.j, &first_person->position_velocity.j, unit->unit.throttle.j,
            first_person_weapons_tick_length(), movement_acceleration, movement_deceleration, -1.0f, 1.0f, false);
        float yaw = PIN(first_person->facing_angles_delta.yaw / first_person_weapons_tick_length(), -1.0f, 1.0f);
        float pitch = PIN(-(first_person->facing_angles_delta.pitch / first_person_weapons_tick_length()), -1.0f, 1.0f);
        accelerate_to_position(&first_person->turning.i, &first_person->turning_velocity.i, yaw, first_person_weapons_tick_length(),
            turning_acceleration, turning_deceleration, -1.0f, 1.0f, false);
        accelerate_to_position(&first_person->turning.j, &first_person->turning_velocity.j, pitch, first_person_weapons_tick_length(),
            turning_acceleration, turning_deceleration, -1.0f, 1.0f, false);
        // match: 0x48bf68: zero-bit rotate preserves 32-bit GPR value
        const long &object_type_bit = _rotl(1, 0);
        const real_euler_angles2d *player_facing = first_person_weapons_facing_get(user_index);
        BLAM_ASSUME(player_facing != NULL);
        if (((first_person->flags >> (_first_person_facing_valid_bit)) & 1))
        {
            first_person->facing_angles_delta.yaw = first_person_weapons_signed_angular_difference(first_person->facing_angles.yaw, player_facing->yaw);
            first_person->facing_angles_delta.pitch = first_person_weapons_signed_angular_difference(first_person->facing_angles.pitch, player_facing->pitch);
        }
        else
        {
            first_person->facing_angles_delta = *global_zero_angles2d;
        }
        first_person->facing_angles = *player_facing;
        first_person->flags |= FLAG(_first_person_facing_valid_bit);
        for (long slot_index = 0; slot_index < 2; slot_index++)
        {
            first_person_weapon_data *weapon = fpw_weapon_get(first_person, slot_index);
            long weapon_class = weapon->attachment.weapon_class;
            if (weapon->ticks_until_automatic_firing_may_stop > 0)
                weapon->ticks_until_automatic_firing_may_stop--;
            any_visible |= first_person_weapon_update_visibility(user_index, slot_index);
            if (((weapon->flags >> (_weapon_attached_bit)) & 1))
            {
                c_animation_manager *manager = (c_animation_manager *)&weapon->animation_manager;
                const weapon_datum *weapon_data =
                    (const weapon_datum *)object_get_and_verify_type(
                        weapon->attachment.weapon_index, _object_mask_weapon);
                if (manager->valid())
                {
                    real_orientation *orientations = (real_orientation *)g_first_person_weapon_orientation_data + (user_index * 2 + slot_index) * 128;
                    void (*callback)(const s_animation_event_data *, long) = slot_index == 0
                        ? first_person_primary_animation_event_callback
                        : first_person_secondary_animation_event_callback;
                    if (!manager->update_state_animation(callback, user_index, weapon->node_orientations_count, orientations + 64, orientations) ||
                        first_person_weapons_reached_last_frame(&weapon->animation_manager) || manager->state_channel_finished())
                    {
                        if (((first_person->flags >> (_first_person_lowering_weapon_bit)) & 1))
                        {
                            first_person->flags &= ~FLAG(_first_person_lowering_weapon_bit);
                            first_person->flags |= FLAG(_first_person_weapon_lowered_bit);
                            first_person_handle_weapon_lowering_complete(user_index);
                        }
                        else
                        {
                            if (((first_person->flags >> (_first_person_raising_weapon_bit)) & 1))
                                first_person->flags &= ~(FLAG(_first_person_lowering_weapon_bit) | FLAG(_first_person_raising_weapon_bit) | FLAG(_first_person_weapon_lowered_bit) | FLAG(_first_person_waiting_for_custom_animation_bit) | FLAG(_first_person_waiting_for_scripting_bit));
                            first_person_weapon_next_state(user_index, slot_index);
                        }
                    }
                }
                float speed = magnitude3d(&unit->unit.throttle);
                bool moving = speed > 0.1f;
                if (first_person_weapons_flying_through_air(first_person->unit_index))
                    moving = false;
                if (((c_animation_channel *)&weapon->moving_channel)->valid())
                {
                    if (moving)
                    {
                        float playback_speed = PIN(speed, 0.5f, 1.0f);
                        first_person_weapons_set_channel_speed(&weapon->moving_channel, playback_speed);
                    }
                    manager->update_animation_channel(&weapon->moving_channel, NULL, 0);
                    bool reset = false;
                    if (!moving)
                    {
                        reset = true;
                    }
                    else
                    {
                        long impulse_name = first_person_weapons_channel_impulse_name(&weapon->moving_channel);
                        if (impulse_name == _string_id_global__sprint)
                            reset = true;
                    }
                    if (reset)
                    {
                        weapon->moving_channel.reset();
                        if (!moving && weapon->animation_manager.current.state == _string_id_global__idle)
                            first_person_weapon_start_interpolation(user_index, slot_index, k_standard_interpolation_time);
                    }
                }
                if (moving)
                {
                    if (!((c_animation_channel *)&weapon->moving_channel)->valid() && manager->valid())
                    {
                        // match: 0x48bf68: zero-bit rotate preserves 32-bit GPR value
                        const unsigned long &channel_flags = _rotl(31, 0);
                        manager->setup_animation_channel_by_parallel_impulse(&weapon->moving_channel, weapon_class,
                            _string_id_global__current, _string_id_global__moving, channel_flags);
                        first_person_weapon_start_interpolation(user_index, slot_index, 0.13333334f);
                    }
                }
                if (((c_animation_channel *)&weapon->jitter_channel)->valid())
                {
                    if (weapon->animation_manager.current.state == _string_id_global__overcharged)
                    {
                        manager->setup_animation_channel_by_parallel_impulse(&weapon->jitter_channel, weapon_class,
                            _string_id_global__current, _string_id_global__overcharged_jitter, k_animation_playback_looping_flags);
                        float time = ((c_animation_channel *)&weapon->jitter_channel)->m_frame_position * (1.0f / 30.0f);
                        time += (weapon_data->overcharged + 1.0f) * game_time_globals->tick_length * 2.0f;
                        time = (float)fmod(time, ((c_channel_base *)&weapon->jitter_channel)->get_authored_duration());
                        weapon->jitter_channel.set_frame_position(time * first_person_weapons_authored_rate);
                    }
                    else
                        weapon->jitter_channel.reset();
                }
                float firing_acceleration = 9.0f;
                float firing_deceleration = 6.0f;
                accelerate_to_position(&weapon->firing_push_back, &weapon->firing_push_back_velocity, 0.0f, game_time_globals->tick_length,
                    firing_acceleration, firing_deceleration, 0.0f, 1.0f, false);
                if (weapon->firing_push_back == 1.0f)
                    weapon->firing_push_back_velocity = 0.0f;
                first_person_weapons_update_interpolators((fpw_manager *)manager);
                if (player_control_get_target_autoaim_level(user_index) == 0.0f && player_control_get_zoom_level(user_index) == NONE &&
                    weapon->firing_push_back == 0.0f && first_person->position.i == 0.0f && first_person->position.j == 0.0f &&
                    first_person->turning.i == 0.0f && first_person->turning.j == 0.0f)
                {
                    if (weapon->animation_manager.current.state == _string_id_global__idle)
                    {
                        const s_game_globals_player_information *idle = (const s_game_globals_player_information *)global_game_globals->player_information.address;
                        if (weapon->ticks_until_pose == 0)
                        {
                            float fraction = 0.0f;
                            float minimum = idle->first_person_idle_time.lower;
                            float range = idle->first_person_idle_time.upper - minimum;
                            unsigned long *seed = get_local_random_seed_address();
                            fraction = _real_random(seed);
                            weapon->ticks_until_pose = (short)(long)((minimum + range * fraction) * (float)game_time_globals->tick_rate + 0.5f);
                        }
                        weapon->ticks_idle++;
                        if (weapon->ticks_idle > weapon->ticks_until_pose)
                        {
                            weapon->ticks_until_pose = 0;
                            if (_real_random(get_local_random_seed_address()) >= idle->first_person_idle_skip_fraction)
                                first_person_weapon_set_state(user_index, slot_index, _string_id_global__posing, true);
                        }
                    }
                    else
                        weapon->ticks_idle = 0;
                }
                else
                {
                    weapon->ticks_idle = 0;
                    if (weapon->animation_manager.current.state == _string_id_global__posing)
                        first_person_weapon_set_state(user_index, slot_index, _string_id_global__idle, true);
                }
                if (((weapon->flags >> (_weapon_visible_bit)) & 1))
                    first_person_weapon_build_node_matrices(user_index, slot_index);
            }
            weapon->ticks_until_predict--;
        }
        if (!any_visible)
            first_person->flags = first_person_weapons_flags_get(first_person) & ~FLAG(_first_person_facing_valid_bit);
        if (((c_interpolator_control *)&first_person->seconds_elapsed)->enabled())
            ((c_interpolator_control *)&first_person->seconds_elapsed)->update();
        // match: 0x48bf68: zero-bit rotate preserves 32-bit GPR value
        const first_person_weapon_data *const &camera_weapon = fpw_weapon_get(first_person, _rotl(0, 0));
        BLAM_ASSUME(camera_weapon != NULL);
        if (camera_weapon->get_weapon_class() != _string_id_global__dual && first_person->unit_index != NONE)
        {
            const c_animation_channel *channel = first_person_weapons_primary_channel_get(first_person);
            bool slider_active = first_person_weapons_unit_slider_active(first_person->unit_index, object_type_bit);
            bool animation_allows = false;
            bool immediate = false;
            // match: 0x48bf68: const reference binding preserves temporary lifetime
            const unsigned long &channel_valid = (unsigned char)first_person_weapons_camera_channel_valid((const c_animation_channel *)channel);
            if (channel_valid)
            {
                const c_model_animation *animation = channel->get_dominant_animation();
                animation_allows = !animation || !((animation->playback_flags >> (_disable_weapon_ik)) & 1);
                if (((c_animation_channel *)channel)->m_impulse_name == _string_id_global__ready &&
                    channel->get_playback_time_remaining() < k_standard_interpolation_time)
                    immediate = true;
                if (((animation->playback_flags >> (_force_weapon_ik)) & 1))
                {
                    animation_allows = true;
                    immediate = true;
                }
            }
            if ((animation_allows && (unsigned char)slider_active) || immediate)
            {
                c_mixing_board_slider *slider = (c_mixing_board_slider *)first_person->ik_slider;
                slider->move_to_target(_slider_target_on, _movement_pattern_full_ease_in, 0.13333334f);
                mixing_board_slider_update(slider);
                return;
            }
            else
            {
                c_mixing_board_slider *slider = (c_mixing_board_slider *)first_person->ik_slider;
                slider->move_to_target(_slider_target_off, _movement_pattern_light_ease_out, 0.06666667f);
                mixing_board_slider_update(slider);
                return;
            }
        }
        else
        {
            fpw_transition *transition = (fpw_transition *)first_person->ik_slider;
            transition_reset(transition);
            transition->flags = 1;
            transition->current = k_mixing_board_slider_targets[1].m_value;
            mixing_board_slider_update((c_mixing_board_slider *)transition);
        }
    }
}

first_person_weapons_allocation_manager g_first_person_weapons_allocator;
first_person_weapon_orientations_allocation_manager g_first_person_weapon_orientations_allocator;

extern "C" {
// @address 0x7e25e8 g_user_interface_allocation
c_user_interface_allocation g_user_interface_allocation;
}

