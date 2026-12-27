// blamlibxbox/game_engine_sandbox.obj: from the records 0xa15c0 0x1d0ec8 0x1d18f0 0x1d25e0 0x1d41d0 0x26d048 0x26d0d8 0x26d188 0x26d250 0x26d2f8 0x26d358 0x26d3f8 0x26d5e0 0x26d710 0x26d7e8 0x26d880 0x26da98 0x26dba8 0x26dca0 0x26de28 0x26de88 0x26e160 0x26e270 0x26e350 0x26e638 0x26e9e0 0x26ec98 0x26eeb8 0x26f008 0x26f448 0x26f530 0x26f958 0x26f968 0x26fb80 0x26fc58 0x26fc70 0x26fd60 0x26fe18 0x26fe50 0x2700c8 0x270680 0x270f60 0x271120 0x271458 0x2714e8 0x2716b8 0x271890 0x271910 0x271c30 0x271de8 0x271e30 0x271ed8 0x2721b8 0x272230 0x2722b0 0x2723a0 0x272528 0x272608 0x272768 0x2728d0 0x272c50 0x272cc0 0x2731d8 0x273298 0x428ad0 0x4313c8
// @address 0x119f700 g_window_manager
// @flags /TP /O2 /Oc
#include "interface/controller_types.h"
#include "math/real_math_constants.h"
#include "physics/collision_test_vector.h"
#include "memory/tls_globals.h"
#include "simulation/simulation_queue_event_types.h"
#include "math/matrix_math.h"
#include <new>
#include "memory/data_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "cseries/cseries.h"
#include "cseries/cseries_wrapped.h"
#include "game/player_types.h"
#include "shell/shell.h"
#include "objects/object_iterator.h"
#include "objects/object_types.h"
#include "objects/object_placement.h"
#include "units/unit_types.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "game/game_engine_sandbox.h"
#include "game/game_engine_util.h"
#include "game/game_engine_current_entry.h"
#include "networking/logic/network_life_cycle.h"
#include "objects/damage_owner.h"
#include "physics/havok.h"
#include "simulation/simulation_encoding.h"
#include "simulation/simulation_entity_types.h"
#include "units/bipeds.h"
#include "ai/behavior.h"
#include "game/game_engine_candy_monitor.h"
#include "interface/user_interface_controller.h"
#include "motor/action_system.h"
#include "objects/damage.h"
#include "objects/object_early_movers.h"
#include "physics/breakable_surfaces.h"
#include "physics/character_physics_globals.h"
#include "scenario/scenario_map_variant.h"
#include "scenario/scenario_soft_ceilings.h"
#include "tag_files/tag_types.h"
#include "objects/object_reference_types.h"
#include "interface/c_gui_screen_widget.h"
#include "scenario/scenario_trigger_volumes.h"
#include "game/game_engine_teleporters.h"
#include "game/game_engine_vip.h"
#include "objects/object_datum.h"
#include "game/game_engine_default.h"
#include "interface/c_window_manager.h"
#include "game/game_engine_event_data.h"
#include "cache/cache_files.h"
#include "camera/observer.h"
#include "input/input_abstraction.h"
#include "interface/user_interface_window_manager.h"
#include "physics/havok_component.h"
#include "physics/havok_component_class.h"
#include "game/player_mapping_types.h"
#include "input/input_abstraction_types.h"
#include "game/map_variant.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "game/game_globals.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "game/game_engine_sandbox_variant.h"
#include "game/game_globals_storage.h"
#include "game/game_engine_interface_state_types.h"
#include "game/game_engine_sandbox_globals.h"
#include "game/game_time_types.h"
#include "physics/physics_constants_tls.h"
#include "math/real_math_globals.h"
#include "cseries/global_real_argb_colors.h"
#include "camera/saved_film_director_storage.h"
#include "physics/havok_group_types.h"
#include <ppcintrinsics.h>
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_list.h"
#include "game/game_engine_sandbox_engine.h"
#include "game/game_engine_sandbox_dependencies.h"
#include "tag_files/string_ids.h"
#include "simulation/game_interface/simulation_game_engine_sandbox.h"
#include "effects/effect_deterministic_types.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "../../port/sdk/input/port_input.h"

// A client learns a new placement's datum only when the simulation grants the grab.
// Remember which slots were empty so a delayed or denied spawn cannot edit an existing object.
static struct {
  long source, player, unit, tick;
  unsigned occupied[(NUMBEROF(((c_map_variant *)0)->m_variant_objects) + 31) / 32];
  bool pending;
} g_keyboard_duplicate;
#endif

#include "game/game_engine_kill_handler.h"
#include "objects/multiplayer_object_types.h"
#include "game/game_engine_sandbox_state_types.h"
#include "physics/havok_utilities.h"
#include "game/game_engine_end_condition.h"
#include "cseries/read_write_barrier.h"
#include "game/player_in_game_iterator.h"
#include "game/map_variant_object_properties_types.h"
#include "game/multiplayer_constants.h"
#include "scenario/scenario.h"
#include "game/player_machine.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
#include "camera/camera_types.h"
#include "camera/director_notification_types.h"
#include "math/matrix_math_noalias.h"
#include "physics/collision_types.h"
#include "tag_files/tag_index.h"
#include "effects/effect_creation.h"
#include "memory/datum_index.h"
#include "memory/datum_index_inlines.h"
#include "objects/object_header.h"
#include "game/player_access.h"
#include "physics/havok_component_datum_access.h"

struct s_sandbox_player_event {
  union {
    struct {
      long event_type;
      short player_index;
      long variant_object_index;
      real_point3d player_position;
      real_vector3d player_forward;
      real_vector3d player_up;
      real_point3d position;
      real_vector3d forward;
      real_vector3d up;
      float time;
      long edited_object_id;
      unsigned char minimum_count;
      unsigned char maximum_count;
      bool flags;
      unsigned short game_engine_flags;
      unsigned char placement_flags;
      unsigned char team_designator;
      unsigned char spare_clips;
      unsigned char spawn_rate;
      char teleporter_channel;
      char boundary_shape;
      float boundary_width;
      float boundary_box_length;
      float boundary_positive_height;
      float boundary_negative_height;
    };
    unsigned __int64 words[15];
  };
};

union u_sandbox_datum_event_scratch {
  unsigned long datum_storage[sizeof(s_variant_object_datum) / sizeof(unsigned long)];
  s_sandbox_player_event event;
  unsigned __int64 force_size[16];
};



struct s_variant_multiplayer_object_properties_definition;
class c_teleporter_area;
// @address 0xb13a0 ?game_engine_is_object_being_edited@@YA_NJPAJ@Z
// @address 0x1e0d20 game_engine_sandbox_compute_budget_total
// @address 0x1e1748 ?update_scenario_object_properties@c_map_variant@@QBA_NJ@Z
// @address 0x27e5a0 player_in_edit_mode
// @address 0x27e668 ?get_player_who_is_editing_object@@YAJJ@Z
// @address 0x27eb28 game_engine_sandbox_is_object_being_tracked
// @address 0x27ec00 game_engine_is_sandbox
// @address 0x27f240 game_engine_sandbox_toggle_player_mode
// @address 0x27f578 game_engine_object_is_fixed
// @address 0x280d70 ?dispose_from_old_map@c_sandbox_engine@@UBAXXZ
// @address 0x281070 ?game_starting@c_sandbox_engine@@UBAXXZ
// @address 0x282cb8 ?apply_game_engine_traits_for_player@c_sandbox_engine@@UBAXJPAVc_player_traits@@@Z
// @address 0x283258 ?player_killed_player@c_sandbox_engine@@UBAXJJJ_NV?$c_flags@W4e_game_engine_kill_flags@@J$0BI@@@J@Z
// @address 0x283210 ?adjust_object_gravity@c_sandbox_engine@@UBAXJPATreal_vector3d@@@Z
// @address 0x2835e0 get_object_bounding_radius
// @address 0x283658 object_needs_soft_ceiling_check
// @address 0x283950 start_tracking_object
// @address 0x2837c8 ?sandbox_update_object_position@@YAX_NJPBTreal_point3d@@PBTreal_vector3d@@2@Z
// @address 0x283300 ?player_hump@c_sandbox_engine@@UBAXJ@Z
// @address 0x2802d0 ?player_delete_object@c_sandbox_engine@@SAXJJ@Z
// @address 0x27f0b8 game_engine_sandbox_update_variant_object_properties
// @address 0x27f2a0 game_engine_sandbox_set_object_definition_index
// @address 0x9b070 controller_index_from_user_index
// @address 0x9b2f8 player_get_user_from_controller
// @address 0x9db58 ?get_screen_by_name@c_window_manager@@QAAPAVc_gui_screen_widget@@W4e_window_index@@J@Z
// @address 0x281088 ?player_added@c_sandbox_engine@@UBAXJ@Z
// @address 0x280860 ?handle_deleted_object@c_sandbox_engine@@UBAXJ@Z
// @address 0x1e1f10 ?get_variant_object_datum@c_map_variant@@QBA_NJPAUs_variant_object_datum@@@Z
// @address 0x1e25b0 ?set_variant_object_datum@c_map_variant@@QAAXJPBUs_variant_object_datum@@_N@Z
// @address 0xf29c8 ?object_set_velocities@@YAXJPBTreal_vector3d@@0@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x261480 ?game_engine_get_game_object_definition_index@@YAJJ@Z
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0xb07f0 ?current_game_engine@@YAPBVc_game_engine@@XZ
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z
// @address 0x3bfbd0 ?simulation_action_game_engine_globals_update@@YAXK@Z
// @address 0x218ea8 ?game_engine_end_round_with_winner@@YAXJ_NW4e_game_engine_end_condition@@@Z
// @address 0x3c2b10 ?simulation_request_player_event@@YAXPBUs_player_editor_request_event_data@@@Z
// @address 0x3c5280 ?simulation_encoding_get_world_bounds@@YAXPATreal_rectangle3d@@@Z
// @address 0xac960 ?object_get_velocities@@YAXJPATreal_vector3d@@0@Z
// @address 0xaa480 ?unit_get_camera_position@@YAXJPATreal_point3d@@@Z


static __forceinline c_game_variant *game_engine_sandbox_variant_get(void)
{
  game_options *options = &game_globals->options;
  return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}

static __forceinline short game_engine_sandbox_variant_type(void)
{
  short type = _game_engine_type_none;
  c_game_variant *variant = game_engine_sandbox_variant_get();
  if (variant)
    type = (short)variant->m_game_engine_index;
  return type;
}

bool game_engine_is_object_being_edited(long object_index, long * editing_player_index)
{
  bool result = false;
  if (current_game_engine_entry() && game_globals->options.game_mode == _game_mode_multiplayer && game_engine_sandbox_variant_type() == _game_engine_type_sandbox) {
    long index = get_player_who_is_editing_object(object_index);
    result = index != -1;
    if (editing_player_index)
      *editing_player_index = index;
  }
  return result;
}


static __forceinline unsigned char game_engine_sandbox_placement_is_active(unsigned short flags)
{
  return (flags >> _map_variant_object_edited) & 1;
}

static __forceinline long game_engine_sandbox_object_root(long object_index, object_header_datum *headers)
{
  long root_index = -1;
  while (object_index != -1) {
    root_index = object_index;
    object_index = ((object_datum *)headers[datum_index_to_absolute_index(object_index)].datum)->parent_object_index;
  }
  return root_index;
}

// 0x1d18f0


// 0x26d188
bool player_in_edit_mode(unsigned long player_index)
{
  long absolute_index = datum_index_to_absolute_index(player_index);
  bool result = (((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array & (1 << absolute_index)) != 0;
  if (result) {
    long unit_index = ((player_datum *)((s_data_array *)player_data)->data)[absolute_index].unit_index;
    if (unit_index == -1 ||
        ((object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(unit_index)].datum)->definition_index !=
        game_engine_get_game_object_definition_index(_game_engine_editor_biped_object))
      return false;
  }
  return result;
}

long get_player_who_is_editing_object(long object_index)
{
  long result = -1;
  if (object_index != -1) {
    object_datum *object = object_get(object_index);
    if (object) {
      short owner_index = object->map_variant_index;
      if (owner_index != -1) {
        for (long i = 0; i < 16; i++) {
          if (((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[i] == owner_index) {
            result = datum_absolute_index_to_index(player_data, i);
            break;
          }
        }
      }
    }
  }
  return result;
}


// @address 0x27e710 ?stop_editing_object@@YAXJ@Z
void stop_editing_object(long map_variant_index)
{
  for (long i = 0; i < 16; i++) {
    if (((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[i] == map_variant_index) {
      ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[i] = -1;
      simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_edited_object_ids));
    }
  }
}


// 0x26de28
void game_engine_sandbox_toggle_player_mode(unsigned long player_index)
{
  if (player_index != -1 && player_get(player_index)->unit_index != -1) {
    const c_game_engine *engine = current_game_engine();
    if (engine)
      ((const c_sandbox_engine *)engine)->toggle_player_mode(player_index);
  }
}

// @address 0x8e62c4 sandbox_variant
c_game_engine_sandbox_variant *sandbox_variant;


bool c_map_variant::update_scenario_object_properties(long object_index) const
{
  bool result = false;
  object_header_datum *headers = ((object_header_datum *)object_header_data->data);
  object_datum *object = (object_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
  long type = object->type;
  bool eligible = type == _object_type_scenery || type == _object_type_crate || type == _object_type_vehicle || type == _object_type_weapon || type == _object_type_equipment;
  if (eligible) {
    long start_index = m_object_type_start_index[type];
    if (start_index != -1) {
      long placement_index = object->scenario_datum_index + start_index;
      const s_variant_object_datum *placement = &m_variant_objects[placement_index];
      if (game_engine_sandbox_placement_is_active(placement->flags)) {
        if (game_engine_sandbox_object_root(object_index, headers) == object_index)
          ::object_set_position_direct(object_index, &placement->position,
              &placement->forward, &placement->up, 0, false);
        apply_multiplayer_properties/*0x1d4480*/(placement_index, object_index);
        result = true;
      }
    }
  }
  return result;
}

// @address 0x764fb4 g_editor_default_object_distance
float g_editor_default_object_distance = 5.0f;
static __forceinline short sandbox_current_game_engine_index()
{
  short result = _game_engine_type_none;
  if (game_globals->options.game_mode != _game_mode_campaign) {
    c_game_variant *variant = game_engine_sandbox_variant_get();
    if (variant)
      result = (short)variant->m_game_engine_index;
  }
  return result;
}
static __forceinline bool sandbox_game_is_playback()
{
  bool result = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    result = true;
  return result;
}
static __forceinline unsigned long game_engine_sandbox_multiplayer_is_selected(unsigned long flags)
{
  return _rotl(flags, 32 - _object_tracked_in_sandbox) & 1;
}
static __forceinline s_multiplayer_object_properties *game_engine_sandbox_multiplayer_properties(object_datum *object)
{
  short offset = object->multiplayer_data_offset;
  return offset == -1 ? 0 : (s_multiplayer_object_properties *)((char *)object + offset);
}
static __forceinline bool game_engine_sandbox_object_has_parent(long object_index)
{
  bool result = false;
  if (sandbox_game_is_playback()) {
    long root = game_engine_sandbox_object_root(object_index, ((object_header_datum *)object_header_data->data));
    if (root != object_index)
      result = true;
  }
  return result;
}
// @address 0x1e2438 map_variant_update
extern "C" void map_variant_update(c_map_variant *variant)
{
  for (long index = 0; index < variant->m_number_of_variant_objects; ++index) {
    s_variant_object_datum *entry = &variant->m_variant_objects[index];
    if (index >= variant->m_number_of_scenario_objects) {
      if (entry->reuse_timeout > 0)
        --entry->reuse_timeout;
      else
        entry->reuse_timeout = 0;
    }
    long object_index = entry->object_index;
    if (object_index != -1 && game_is_predicted()) {
      object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, -1);
      if (object) {
        s_multiplayer_object_properties *properties = game_engine_sandbox_multiplayer_properties(object);
        if (properties && game_engine_sandbox_multiplayer_is_selected((unsigned short)properties->flags.get_unsafe()) &&
            game_engine_is_sandbox()) {
          if (!game_engine_sandbox_object_has_parent(object_index))
            snapshot_object_position(false, object_index);
        }
      }
    }
    update_helper_position(index);
  }
}

// @address 0x27e810 ?game_engine_sandbox_start_editing_object@@YAXJJ@Z
static __forceinline long game_engine_sandbox_variant_object_get_object_index(long variant_object_index)
{
    s_variant_object_datum variant_object;
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.get_variant_object_datum(variant_object_index, &variant_object);
    return variant_object.object_index;
}
void game_engine_sandbox_start_editing_object(long player_index, long map_variant_index)
{
    if (sandbox_current_game_engine_index() == _game_engine_type_sandbox && player_index != -1) {
        long absolute_player_index = player_index & 0xffff;
        player_datum *player = &((player_datum *)((s_data_array *)player_data)->data)[absolute_player_index];
        long object_index = game_engine_sandbox_variant_object_get_object_index(map_variant_index);
        if (object_index != -1) {
            object_datum *object = object_get(object_index);
            if (object->type == _object_type_vehicle) {
                long child_unit_index = -1;
                if (vehicle_player_occupant(object_index, &child_unit_index, true) != -1)
                    action_submit(child_unit_index, _action_vehicle_exit);
            }
            c_sandbox_engine::player_lock_object_for_edit(player_index, object_index);
            real_point3d aim_position;
            unit_get_aim_position(player->unit_index, &aim_position);
            if (absolute_player_index != -1) {
                real_vector3d offset;
                ::get_offset_to_bounding_sphere_center(object_index, &offset);
                s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
                real_point3d *edit_position = &globals->sandbox.cursor_position[absolute_player_index];
                real_point3d position;
                position.x = edit_position->x + offset.i;
                position.y = edit_position->y + offset.j;
                position.z = edit_position->z + offset.k;
                float dx = position.x - aim_position.x;
                float dy = position.y - aim_position.y;
                float dz = position.z - aim_position.z;
                float *distance = &globals->sandbox.cursor_distance_from_camera[absolute_player_index];
                *distance = __fsqrts(dx * dx + dy * dy + dz * dz);
                globals->sandbox.cursor_distance_from_camera[absolute_player_index] = PIN(globals->sandbox.cursor_distance_from_camera[absolute_player_index], 2.0f, 10.0f);
            }
            force_object_physics_to_dynamic(object_index, 1);
        }
    }
}
// @address 0x27e9f8 ?game_engine_sandbox_stop_editing_object@@YAXJM_N@Z
void game_engine_sandbox_stop_editing_object(long map_variant_index, float throw_force, bool skip_object_update)
{
  if (sandbox_current_game_engine_index() == _game_engine_type_sandbox) {
    s_variant_object_datum variant_object;
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.get_variant_object_datum(map_variant_index, &variant_object);
    if (variant_object.object_index != -1) {
      object_datum *object = object_get(variant_object.object_index);
      if ((unsigned short)object->map_variant_index != 65535) {
        long player_index = get_player_who_is_editing_object(variant_object.object_index);
        if (player_index != -1) {
          c_sandbox_engine::player_unlock_object(player_index, throw_force, skip_object_update);
          if (!sandbox_game_is_playback()) {
            stop_editing_object(object->map_variant_index);
            ((s_game_engine_globals *)game_engine_globals)->sandbox.cursor_distance_from_camera[datum_index_to_absolute_index(player_index)] = g_editor_default_object_distance;
          }
        }
      }
    }
  }
}

// 0x26d710
unsigned char game_engine_sandbox_is_object_being_tracked(long object_index)
{
  bool result = false;
  if (current_game_engine_entry() && game_globals->options.game_mode == _game_mode_multiplayer && game_engine_sandbox_variant_type() == _game_engine_type_sandbox) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    for (long i = 0; i < globals->sandbox.number_of_tracked_objects; i++) {
      if (globals->sandbox.tracked_edited_objects[i] == object_index) {
        result = true;
        break;
      }
    }
  }
  return result;
}

// 0x26d7e8
extern "C" bool game_engine_is_sandbox(void)
{
  return current_game_engine_entry() && game_globals->options.game_mode == _game_mode_multiplayer && game_engine_sandbox_variant_type() == _game_engine_type_sandbox;
}


static __forceinline bool game_engine_sandbox_havok_rigid_body_is_movable(const c_havok_component *component, long index)
{
  unsigned char motion_type = component->m_rigid_bodies[index].m_rigid_body->m_motion.m_type;
  return !(motion_type == 7 || motion_type == 6);
}

static __forceinline bool game_engine_sandbox_havok_component_is_flag7(const c_havok_component *component)
{
  return (unsigned char)((component->m_flags >> c_havok_component::_is_constrained_to_world_bit) & 1);
}

// 0x26e160
bool game_engine_object_is_fixed(long object_index)
{
  object_datum *object = object_get(object_index);
  bool result = false;
  if (((1 << object->type) & _object_mask_physically_simulated) && (unsigned char)((object->physics_flags >> _object_connected_to_physics_bit) & 1) && object->havok_component_index != -1) {
    c_havok_component *component = havok_component_get(object->havok_component_index);
    bool all_fixed = true;
    for (long index = 0; index < component->m_rigid_bodies.getSize(); index++)
      all_fixed = all_fixed && game_engine_sandbox_havok_rigid_body_is_movable(component, index) &&
          !game_engine_sandbox_havok_component_is_flag7(component);
    if (!all_fixed)
      result = true;
  }
  else {
    result = true;
  }
  return result;
}

void c_sandbox_engine::dispose_from_old_map(void) const
{
  sandbox_variant = 0;
}


void c_sandbox_engine::game_starting(void) const
{
  simulation_encoding_get_world_bounds(&game_engine_globals->runtime_map_variant.m_variant_scenario_bounds);
}

void c_sandbox_engine::player_added(long player_index) const
{
  if (game_is_playback())
    return;
  player_hump(-1);
  bool active = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    active = true;
  if (active != 0)
    return;
  c_map_variant *players = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
  for (int i = 0; i < players->m_number_of_variant_objects; i++) {
    unsigned short flags = players->m_variant_objects[i].flags.m_storage;
    unsigned char a = (flags >> _map_variant_object_suspended) & 1;
    unsigned char b = (flags >> _map_variant_object_edited) & 1;
    if (a != 0 && b != 0)
      simulation_action_game_map_variant_update_internal(i, FLAG(_simulation_map_variant_update_position), 0);
    simulation_action_game_map_variant_update_internal(i, FLAG(_simulation_map_variant_update_budget), 0);
  }
}

void c_sandbox_engine::apply_game_engine_traits_for_player(long player_index, c_player_traits *traits) const
{
  if (game_engine_sandbox_variant_get() && player_in_edit_mode(player_index))
    traits->set(&sandbox_variant->m_player_traits, false);
}


// 0x271de8
void c_sandbox_engine::adjust_object_gravity(long object_index, real_vector3d *in_out_gravity) const
{
  if (::game_engine_is_object_being_edited(object_index, (long *)(0))) {
    in_out_gravity->i = 0.0f;
    in_out_gravity->j = 0.0f;
    in_out_gravity->k = 0.0f;
  }
}


void c_sandbox_engine::handle_deleted_object(long object_index) const
{
  long player_index = get_player_who_is_editing_object(object_index);
  if (player_index != -1 && sandbox_game_is_playback())
    ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)] = -1;
  for (short i = 0; i < 16; i++) {
    if (((s_game_engine_globals *)game_engine_globals)->sandbox.object_under_cursor[i] == object_index)
      ((s_game_engine_globals *)game_engine_globals)->sandbox.object_under_cursor[i] = -1;
  }
  if (!sandbox_game_is_playback())
    stop_tracking_object(object_index, -1, 1);
}

typedef char sandbox_event_size[(sizeof(s_sandbox_player_event) == 0x78) ? 1 : -1];

// Delete the edited object, or request deletion when predicted.
void c_sandbox_engine::player_delete_object(long player_index, long map_variant_index)
{
  if (map_variant_index == -1)
    return;
  bool predicted = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    predicted = true;
  if (predicted == 0) {
    stop_editing_object(map_variant_index);
    s_variant_object_datum datum;
    s_game_engine_globals *edit_globals = (s_game_engine_globals *)game_engine_globals;
    c_map_variant *map_variant = &edit_globals->runtime_map_variant;
    map_variant->get_variant_object_datum(map_variant_index, &datum);
    if ((datum.flags & 0x3ff) == 0)
      return;
    if ((((unsigned char)(((unsigned short)datum.flags >> 5) & 0x7ff)) & 1) != 0)
      return;
    long edited_object_index = edit_globals->runtime_map_variant.m_variant_objects[map_variant_index].object_index;
    if (edited_object_index != -1) {
      map_variant->remove_object(map_variant_index, _map_variant_object_removed_from_editor);
      object_delete(edited_object_index);
    }
    simulation_action_game_map_variant_update_internal(map_variant_index, FLAG(_simulation_map_variant_update_budget), 0);
    return;
  }
  s_sandbox_player_event event;
  float zero = k_real_zero_storage;
  event.game_engine_flags = 0;
  event.boundary_shape = 0;
  event.spawn_rate = 0;
  event.spare_clips = 0;
  event.teleporter_channel = 0;
  event.boundary_negative_height = zero;
  event.boundary_positive_height = zero;
  event.boundary_box_length = zero;
  event.boundary_width = zero;
  event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
  event.team_designator = _multiplayer_team_designator_invalid;
  for (int i = 15; i != 0; i--)
    event.words[15 - i] = 0;
  event.player_index = player_index;
  event.variant_object_index = map_variant_index;
  event.event_type = _sandbox_event_grab_object;
  simulation_request_player_event((const s_player_editor_request_event_data *)&event);
}

// Transition the sandbox screens for the selected player.
static __forceinline void game_engine_sandbox_update_player_screens(long player_index)
{
  c_gui_screen_widget *screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_objects_menu);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
  screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_objects_menu_splitscreen);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
  screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_object_properties_panel);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
  screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_object_properties_panel_splitscreen);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
  screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_budget_screen);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
  screen = g_window_manager.get_screen_by_name((e_window_index)player_index, _string_id_gui__sandbox_budget_screen_splitscreen);
  if (screen)
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

void c_sandbox_engine::player_hump(long user_index) const
{
  if (user_index != -1) {
    long controller_index = controller_index_from_user_index(user_index);
    long player_index = player_get_user_from_controller(controller_index);
    if (player_index == 4)
      return;
    game_engine_sandbox_update_player_screens(player_index);
  } else {
    for (long player = 0; player < 4; player++)
      game_engine_sandbox_update_player_screens(player);
  }
}

// 0x272230

static __forceinline s_multiplayer_object_properties *multiplayer_block_from_object(char *object)
{
  short offset = ((object_datum *)object)->multiplayer_data_offset;
  return offset != -1 ? (s_multiplayer_object_properties *)(object + offset) : 0;
}

bool object_needs_soft_ceiling_check(long object_index)
{
  char *object = (char *)object_try_and_get_and_verify_type(object_index, _object_mask_all);
  s_multiplayer_object_properties *block = object ? multiplayer_block_from_object(object) : 0;
  bool result = false;
  if (block) {
    char type = block->type;
    if (type == _teleporter_2way || type == _teleporter_sender || type == _teleporter_receiver || type == _player_spawn_location)
      result = true;
  }
  return result;
}



// @address 0x27e460 ?get_offset_to_bounding_sphere_center@@YAXJPATreal_vector3d@@@Z
void get_offset_to_bounding_sphere_center(long object_index, union real_vector3d * offset)
{
    real_point3d center;
    float radius;
    real_point3d origin;

    object_get_bounding_sphere(object_index, &center, &radius);
    object_get_origin(object_index, &origin);
    vector_from_points3d(&origin, &center, offset);
}

// tag instance table: global_tag_instances, 8 bytes per entry, the data pointer at +4
extern "C" {

}

// 0x26d358
// @address 0x27e770 force_object_physics_to_dynamic
void force_object_physics_to_dynamic(unsigned long object_index, long force)
{
  object_datum *object = object_get(object_index);
  unsigned long index = ((const _object_definition *)global_tag_instances[(unsigned short)object->definition_index].definition)->model.index;
  if (index != 0xffffffff &&
      ((const s_model_definition *)global_tag_instances[datum_index_to_absolute_index(index)].definition)->physics_model_index != -1 &&
#if !defined(_XBOX) || defined(__clang__)
      (object_physics_dynamic_force(object_index, static_cast<unsigned char>(force)), object->havok_component_index == -1))
#else
      // Xbox enters this call with object_index and force still in r3 and r4.
      (object_physics_dynamic_force(), object->havok_component_index == -1))
#endif
  {
    ::havok_component_aquire(object_index, 1, 1);
    object_physics_dynamic_force(object_index, force);
  }
}

// 0x272c50

// @address 0x284078 ?snapshot_object_position@@YAX_NJ@Z
void snapshot_object_position(bool reset_velocity, long object_index)
{
  if (object_index != -1) {
    real_vector3d up;
    real_vector3d forward;
    real_point3d origin;
    ::object_get_orientation(object_index, &forward, &up);
    object_get_origin(object_index, &origin);
    ::sandbox_update_object_position(
        reset_velocity, object_index, &origin, &forward, &up);
  }
}
static __forceinline real_vector3d *game_engine_sandbox_monitor_cross_product(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
  float k = a->i * b->j - a->j * b->i;
  float j = a->k * b->i - a->i * b->k;
  result->i = a->j * b->k - a->k * b->j;
  result->j = j;
  result->k = k;
  return result;
}
// @address 0x2840e8 detach_biped_from_player
extern "C" bool detach_biped_from_player(long player_index)
{
  long unit_index = player_get(player_index)->unit_index;
  bool result = false;
  if (unit_index != -1) {
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    float saved_shield_vitality = unit->object.shield_vitality;
    float saved_body_vitality = unit->object.body_vitality;
    real_point3d camera;
    real_point3d offset;
    real_point3d new_camera;
    object_placement_data placement;
    object_placement_data_new(&placement, game_engine_get_game_object_definition_index(_game_engine_editor_biped_object), -1, 0);
    unit_get_camera_position(unit_index, &camera);
    unit_datum *camera_unit = (unit_datum *)object_get(unit_index);
    float zero = k_real_zero_storage;
    placement.forward = camera_unit->unit.aiming_vector;
    placement.up.i = zero;
    placement.up.k = placement.forward.i * zero - placement.forward.j * zero;
    placement.up.i = placement.forward.j - placement.forward.k * zero;
    placement.up.j = placement.forward.k * zero - placement.forward.i;
    normalize3d(&placement.up);
    game_engine_sandbox_monitor_cross_product(&placement.forward, &placement.up, &placement.up);
    normalize3d(&placement.up);
    object_get_origin(unit_index, &placement.position);
    long new_object = object_new(&placement);
    if (new_object != -1) {
      action_submit(unit_index, _action_vehicle_exit_immediate);
      if (unit->object.parent_object_index != -1)
        object_detach(unit_index);
      unit->unit.map_editor_helper_flags.m_storage |= FLAG(_unit_map_editor_detached_from_world);
      simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_map_editor_flags_bit));
      object_deactivate(unit_index, false);
      object_disconnect_from_physics(unit_index);
      object_set_hidden(unit_index, true);
      player_set_unit_index(player_index, new_object);
      simulation_action_object_create(new_object);
      unit_get_camera_position(new_object, &new_camera);
      real_vector3d camera_offset;
      vector_from_points3d(&new_camera, &placement.position, &camera_offset);
      point_from_line3d(&camera, &camera_offset, 1.0f, &offset);
      object_set_position_direct(new_object, &offset, &placement.forward, &placement.up, 0, 0);
      simulation_action_object_update(new_object, FLAG(_simulation_object_update_position_bit));
      if (!sandbox_game_is_playback()) {
        unit_datum *new_unit = (unit_datum *)object_get(new_object);
        new_unit->object.shield_vitality = saved_shield_vitality;
        new_unit->object.body_vitality = saved_body_vitality;
        simulation_action_object_update(unit_index, FLAG(_simulation_object_update_body_vitality_bit) | FLAG(_simulation_object_update_shield_vitality_bit));
      }
      result = true;
    }
  }
  return result;
}
// 0x1d0ec8: the quota price cap, unless the game mode is 4


static __forceinline unsigned char game_engine_sandbox_quota_maximum(unsigned char a, unsigned char b)
{
  return a > b ? a : b;
}
extern "C" {
}

void game_engine_sandbox_compute_budget_total(c_map_variant *state)
{
  unsigned int tr11 = 0;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    tr11 = 1;
  if ((tr11 & 255) == 0) {
    float threshold = k_real_zero_storage;
    float total = threshold;
    if (state->m_number_of_placeable_object_quotas > 0) {
      for (int index = 0; index < state->m_number_of_placeable_object_quotas; index++) {
        s_variant_quota *quota = &state->quotas[index];
        float price = quota->price_per_item;
        if (price > threshold) {
          tr11 = game_engine_sandbox_quota_maximum(quota->maximum_count, quota->placed_on_map);
          total = (float)(double)(tr11 & 255) * price + total;
        }
      }
    }
    if (total > state->m_maximum_budget)
      total = state->m_maximum_budget;
    state->m_spent_budget = total;
  }
}

// 0x271458: clear the state block, call its initialize slot, then set the sentinel fields

typedef char sandbox_update_size[(sizeof(s_sandbox_engine_state_data) == 0x88) ? 1 : -1];
typedef char sandbox_update_edited_object_ids_offset[(offsetof(s_sandbox_engine_state_data, edited_object_ids) == 0x38) ? 1 : -1];
// @address 0x282880 ?build_simulation_baseline@c_sandbox_engine@@UBAXJPAX@Z
void c_sandbox_engine::build_simulation_baseline(long state_data_size, void *state_data) const
{
  memset(state_data, 0, sizeof(s_sandbox_engine_state_data));
  build_global_baseline((s_game_engine_state_data *)state_data);
  ((s_sandbox_engine_state_data *)state_data)->player_role_bit_array = 0;
  for (int i = 0; i < 16; i++)
    ((s_sandbox_engine_state_data *)state_data)->edited_object_ids[i] = -1;
  ((s_sandbox_engine_state_data *)state_data)->edited_map_variant_index = -1;
  ((s_sandbox_engine_state_data *)state_data)->currently_spent_budget = 0;
  ((s_sandbox_engine_state_data *)state_data)->game_engine_subtype = k_scenario_game_engine_type_count;
}

// 0x2721b8: the larger of the object's own radius and its extra's radius, floored at the constant

float get_object_bounding_radius(unsigned long object_index)
{
  _object_definition *object = (_object_definition *)global_tag_instances[datum_index_to_absolute_index(object_index)].definition;
  float result = object->bounding_radius;
  unsigned long index = object->model.index;
  if (index != 0xffffffff) {
    s_model_definition *other = (s_model_definition *)global_tag_instances[datum_index_to_absolute_index(index)].definition;
    if (other->model_object_data.count() > 0) {
      s_model_object_data *extra = (s_model_object_data *)other->model_object_data.address;
      if (extra != 0) {
        float limit = extra->radius;
        if (result <= limit)
          result = limit;
      }
    }
  }
  if (result >= 0.0001f)
    return result;
  return 1.0f;
}


// @address 0x2836d8 can_place_object_at
extern "C" bool can_place_object_at(long object_definition_index, real_point3d *position, long ignore_object_index)
{
  float radius = get_object_bounding_radius(object_definition_index);
  real_point3d fixed_point;
  bool result = calculate_sphere_fixed_position(radius, radius, _havok_group_environment, 4, ignore_object_index, position, 0, -1, &fixed_point, false);
  if (result)
    *position = fixed_point;
  long quota_index = map_variant_get_map_variant_index_for_definition_index(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant, object_definition_index);
  if (quota_index != -1) {
    s_variant_quota *quota = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.quotas[quota_index];
    if (quota && quota->placed_on_map >= quota->maximum_allowed)
      result = false;
  } else {
    result = false;
  }
  return result;
}

// @address 0x43f820 ?get_type@c_sandbox_engine@@UBAJXZ
long c_sandbox_engine::get_type(void) const
{
  return _game_engine_type_sandbox;
}

// @address 0x233de8 ?player_activated@c_sandbox_engine@@UBAXJ@Z
void c_sandbox_engine::player_activated(long player_index) const
{
}

// @address 0x2ff9e0 ?score_header_string@c_sandbox_engine@@UBAXPAV?$c_static_wchar_string@$0BAA@@@@Z
void c_sandbox_engine::score_header_string(c_static_wchar_string<256> *text) const
{
  game_engine_get_universal_string(_string_id_global__mp_time, text);
}

// @address 0x43dbb0 ?get_simulation_entity_type@c_sandbox_engine@@UBA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_sandbox_engine::get_simulation_entity_type(void) const
{
  return _simulation_entity_type_sandbox_engine_globals;
}

// @address 0x40d68 ??_7c_sandbox_engine@@6B@
// @address 0x7a33b8 ?internal_sandbox_engine@@3Vc_sandbox_engine@@A
c_sandbox_engine internal_sandbox_engine;

// Update the object's variant transform and gravity velocity, then notify the simulation.


void sandbox_update_object_position(
    bool reset_velocity, long object_index, union real_point3d const *origin, union real_vector3d const *forward, union real_vector3d const *up)
{
  object_datum *object = object_get(object_index);
  s_variant_object_datum variant_object;
  long variant_index = object->map_variant_index;
  c_map_variant *map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
  map_variant->get_variant_object_datum(variant_index, &variant_object);
  if (origin)
    variant_object.position = *origin;
  if (forward)
    variant_object.forward = *forward;
  if (up)
    variant_object.up = *up;
  map_variant->set_variant_object_datum(variant_index, &variant_object, true);
  if (reset_velocity) {
    real_vector3d velocity;
    velocity.i = 0.0f;
    velocity.j = 0.0f;
    velocity.k = game_time_globals->tick_length * g_physics_constants->gravity;
    object_set_velocities(object_index, &velocity, &k_real_math_zero_vector3d_storage);
  }
  ::object_set_position_direct(object_index, origin, forward,
      up, 0, true);
  bool simulation_mode_4 = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    simulation_mode_4 = true;
  if (!simulation_mode_4)
    ::simulation_action_object_update(object_index, FLAG(_simulation_object_update_position_bit));
}

// 0x272528


void start_tracking_object(int object_index)
{
    if ((unsigned char)game_engine_sandbox_is_object_being_tracked(object_index) == 0) {
        s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
        // match: 0x283950: the count address is materialized before loading the count.
        long *object_count = &globals->sandbox.number_of_tracked_objects;
        long count = *object_count;
        if (count < 64) {
            int index = globals->sandbox.number_of_tracked_objects++;
            globals->sandbox.tracked_edited_objects[index] = object_index;
            set_real_vector3d(&globals->sandbox.tracked_edited_objects_last_soft_ceiling_position[index], 65536.0f, 65536.0f, 65536.0f);
            object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, -1);
            if (object) {
                s_multiplayer_object_properties *properties = game_engine_sandbox_multiplayer_properties(object);
                if (properties) {
                    properties->flags.set_unsafe(properties->flags.get_unsafe() | FLAG(_object_tracked_in_sandbox));
                    ::simulation_action_object_update(object_index, FLAG(_simulation_object_update_multiplayer_properties_bit));
                }
            }
        }
    }
    return;
}

// @address 0x2846c0 game_engine_sandbox_recalculate_budget_for_newly_placed_object
static __forceinline bool game_engine_sandbox_game_simulation_is_4(const game_globals_storage *game_globals)
{
  bool result = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    result = true;
  return result;
}
static __forceinline void game_engine_sandbox_quota_clamp(s_variant_quota *quota)
{
  unsigned char b = quota->placed_on_map;
  unsigned char a = quota->maximum_count;
  quota->maximum_count = MIN(MAX(a, b), quota->maximum_allowed);
  quota->minimum_count = MIN(MAX(quota->minimum_count, 0), b);
}
void game_engine_sandbox_recalculate_budget_for_newly_placed_object(int definition_index, int number_of_placed_objects)
{
  if (game_engine_is_sandbox()) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    game_globals_storage *game = game_globals;
    s_variant_quota *quota = &globals->runtime_map_variant.quotas[definition_index];
    unsigned char placed_after = quota->placed_on_map + number_of_placed_objects;
    quota->maximum_count += number_of_placed_objects;
    quota->placed_on_map = placed_after;
    if (!game_engine_sandbox_game_simulation_is_4(game) && quota->placed_on_map == 0)
      quota->maximum_count = 0;
    game_engine_sandbox_quota_clamp(&globals->runtime_map_variant.quotas[definition_index]);
    if (!game_engine_sandbox_game_simulation_is_4(game)) {
      game_engine_sandbox_compute_budget_total(&globals->runtime_map_variant);
      simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_budget_modified));
      simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_variant_object_count_updated));
    }
  }
}


// @address 0x27efc0 game_engine_sandbox_change_gametype
extern "C" void game_engine_sandbox_change_gametype(int player_index, int selected_gametype)
{
  if (!game_engine_sandbox_game_simulation_is_4(game_globals)) {
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_game_engine_subtype = selected_gametype;
    simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_gametype_changed));
    game_engine_end_round_with_winner(-1, false, _game_engine_round_end_editor_change_mode);
    return;
  }
  if (player_index != -1) {
    s_sandbox_player_event event;
    event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
    event.game_engine_flags = 0;
    event.boundary_shape = 0;
    event.spawn_rate = 0;
    event.spare_clips = 0;
    event.teleporter_channel = 0;
    event.boundary_negative_height = 0.0f;
    event.boundary_positive_height = 0.0f;
    event.boundary_box_length = 0.0f;
    event.boundary_width = 0.0f;
    event.team_designator = _multiplayer_team_designator_invalid;
    for (int i = 15; i != 0; i--)
      event.words[15 - i] = 0;
    event.player_index = (short)player_index;
    event.edited_object_id = selected_gametype;
    event.event_type = _sandbox_event_drop_object;
    simulation_request_player_event((const s_player_editor_request_event_data *)&event);
  }
}


// @address 0x27ec98 ?game_engine_sandbox_update_budget_quotas@@YAXJJJJ@Z
void game_engine_sandbox_update_budget_quotas(long player_index, long object_definition_index, long new_maximum_count, long new_minimum_count)
{
  s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
  c_map_variant *map_variant = &globals->runtime_map_variant;
  long quota_index = map_variant_get_map_variant_index_for_definition_index(map_variant, object_definition_index);
  s_variant_quota *quota = &globals->runtime_map_variant.quotas[quota_index];
  if (quota->minimum_count == new_minimum_count && quota->maximum_count == new_maximum_count)
    return;
  if (!game_engine_sandbox_game_simulation_is_4(game_globals)) {
    unsigned char current_maximum = quota->maximum_count;
    if (new_maximum_count > current_maximum) {
      if ((float)(new_maximum_count - current_maximum) * quota->price_per_item + map_variant->m_spent_budget >= map_variant->m_maximum_budget)
        new_maximum_count = current_maximum;
    }
    quota->maximum_count = PIN(new_maximum_count, quota->placed_on_map, quota->maximum_allowed);
    quota->minimum_count = PIN(new_minimum_count, 0, quota->placed_on_map);
    long variant_index = -1;
    for (long i = 0; i < map_variant->m_number_of_variant_objects; i++) {
      if (map_variant->m_variant_objects[i].definition_index == quota_index)
        variant_index = i;
    }
    if (variant_index != -1)
      simulation_action_game_map_variant_update_internal(variant_index, FLAG(_simulation_map_variant_update_budget), 0);
    game_engine_sandbox_compute_budget_total(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant);
    simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_budget_modified));
  } else {
    s_sandbox_player_event event;
    event.game_engine_flags = 0;
    event.boundary_shape = 0;
    event.spawn_rate = 0;
    event.spare_clips = 0;
    event.teleporter_channel = 0;
    event.boundary_negative_height = 0.0f;
    event.boundary_positive_height = 0.0f;
    event.boundary_box_length = 0.0f;
    event.boundary_width = 0.0f;
    event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
    event.team_designator = _multiplayer_team_designator_invalid;
    for (int i = 15; i != 0; i--)
      event.words[15 - i] = 0;
    event.player_index = (short)player_index;
    event.variant_object_index = object_definition_index;
    event.maximum_count = (unsigned char)new_maximum_count;
    event.minimum_count = (unsigned char)new_minimum_count;
    event.event_type = _sandbox_event_change_gametype;
    simulation_request_player_event((const s_player_editor_request_event_data *)&event);
  }
}


// @address 0x283258 ?player_killed_player@c_sandbox_engine@@UBAXJJJ_NV?$c_flags@W4e_game_engine_kill_flags@@J$0BI@@@J@Z
void c_sandbox_engine::player_killed_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire,
    c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count) const
{
  bool predicted;
  int killer_value;
  int victim_value;
  game_engine_player_killed_player((void *)this, killing_player_index, killing_object_index, dead_player_index, friendly_fire, special_kill_flags, consecutive_kill_count);
  predicted = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    predicted = true;
  if (predicted != 0)
    return;
  if (killing_player_index == -1)
    return;
  if (killing_player_index == dead_player_index)
    return;
  killer_value = get_player_team_designator(killing_player_index);
  victim_value = get_player_team_designator(dead_player_index);
  if (killer_value == victim_value)
    return;
  game_engine_adjust_player_score(killing_player_index, 1);
}

struct s_variant_multiplayer_object_properties_definition;

// 0x26dca0: authoritative property sync, or a placement request event when predicted
extern "C" void game_engine_sandbox_update_variant_object_properties(long player_index, long map_variant_index,
    const s_variant_multiplayer_object_properties_definition *properties)
{
  bool predicted = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    predicted = true;
  u_sandbox_datum_event_scratch local;
  if (predicted == 0) {
    s_variant_object_datum &datum = *new (local.datum_storage) s_variant_object_datum;
    // match: 0x27f0b8: reuse the stack address for the datum and properties instead of saving the constructor result and field pointer.
    __assume(&datum == static_cast<void *>(local.datum_storage));
    c_map_variant *map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
    map_variant->get_variant_object_datum(map_variant_index, &datum);
    memcpy(&datum.multiplayer_game_object_properties, properties, sizeof(datum.multiplayer_game_object_properties));
    map_variant->set_variant_object_datum(map_variant_index, &datum, true);
    map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
    new (local.datum_storage) s_variant_object_datum;
    map_variant->get_variant_object_datum(map_variant_index, &datum);
    long object_index = datum.object_index;
    if (object_index != -1)
      map_variant->apply_multiplayer_properties(&datum.multiplayer_game_object_properties, object_index);
    simulation_action_game_map_variant_update_internal(map_variant_index, FLAG(_simulation_map_variant_update_properties), 0);
    return;
  }
  local.event.game_engine_flags = 0;
  local.event.boundary_shape = 0;
  local.event.spawn_rate = 0;
  local.event.spare_clips = 0;
  local.event.teleporter_channel = 0;
  local.event.boundary_negative_height = 0.0f;
  local.event.boundary_positive_height = 0.0f;
  local.event.boundary_box_length = 0.0f;
  local.event.boundary_width = 0.0f;
  local.event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
  local.event.team_designator = _multiplayer_team_designator_invalid;
  _ReadWriteBarrier();
  for (int i = 15; i != 0; i--)
    local.event.words[15 - i] = 0;
  local.event.player_index = player_index;
  local.event.variant_object_index = map_variant_index;
  local.event.event_type = _sandbox_event_edit_budget;
  int *edst = (int *)&local.event.game_engine_flags;
  memcpy(edst, properties, sizeof(s_variant_multiplayer_object_properties_definition));
  simulation_request_player_event((const s_player_editor_request_event_data *)&local.event);
}

// @address 0x284600 game_engine_sandbox_get_player_chief_biped_unit_index
extern "C" int game_engine_sandbox_get_player_chief_biped_unit_index(int player_index)
{
    int result = -1;
    c_object_iterator<unit_datum> iterator;
    iterator.begin(_object_mask_biped, 0);
    while (iterator.next()) {
        unit_datum *object = iterator.get_datum();
        if (object->unit.player_index == -1 &&
            object->unit.last_player_index == player_index &&
            object->unit.time_of_death == -1) {
            result = iterator.get_index();
            break;
        }
    }
    return result;
}


// @address 0x27eeb0 game_engine_sandbox_variant_properties_change_enqueue
void game_engine_sandbox_variant_properties_change_enqueue(long player_index, long map_variant_index, const int *properties)
{
  s_variant_object_datum datum;
  ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.get_variant_object_datum(map_variant_index, &datum);
  if (memcmp(properties, &datum, sizeof(s_variant_multiplayer_object_properties_definition)) != 0) {
    typedef char editor_action_storage_size[(sizeof(datum) >= sizeof(s_simulation_queue_sandbox_event_data)) ? 1 : -1];
    typedef char editor_action_storage_alignment[(__alignof(s_variant_object_datum) >= __alignof(s_simulation_queue_sandbox_event_data)) ? 1 : -1];
    // The editor action reuses the datum slot after the comparison.
    s_simulation_queue_sandbox_event_data &action = *new (&datum) s_simulation_queue_sandbox_event_data;
    action.properties.game_engine_flags = 0;
    action.properties.flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
    action.properties.shape = _shape_unused;
    action.properties.spawn_time_in_seconds = 0;
    action.properties.shared_storage = _channel_alpha;
    action.properties.boundary_negative_height = k_real_zero_storage;
    action.properties.cached_object_type = _ordinary_object;
    action.properties.boundary_positive_height = k_real_zero_storage;
    action.properties.boundary_box_length = k_real_zero_storage;
    action.properties.boundary_width_or_radius = k_real_zero_storage;
    action.properties.team_affiliation = _map_variant_team_designator_invalid;
    __int64 *p = (__int64 *)&action;
    unsigned int count = 8;
    do { *p++ = 0; } while (--count);
    action.type = _sandbox_event_edit_properties;
    action.map_variant_index = map_variant_index;
    action.player_absolute_index = player_index & 0xffff;
    int *dst = (int *)&action.properties.game_engine_flags;
    memcpy(dst, properties, sizeof(s_variant_multiplayer_object_properties_definition));
    simulation_queue_sandbox_event_insert(&action);
  }
}

// @address 0x27f688 ?prepare_for_new_state@c_sandbox_engine@@UBAXJ@Z

void c_sandbox_engine::prepare_for_new_state(long new_state) const
{
  if (!sandbox_game_is_playback() && new_state == _game_engine_state_post_round) {
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next()) {
      long object_index = -1;
      if (game_engine_is_player_in_edit_mode(iterator.get_index(), &object_index, 0) && object_index != -1)
        player_drop_object(object_index, 0.0f);
    }
  }
}


// match: noalias declaration preserves caller live registers

static __forceinline bool game_engine_sandbox_variant_flag_test(unsigned short flags, long bit)
{
  return ((flags >> bit) & 1) != 0;
}
// @address 0x1e4028 map_variant_reset_objects
extern "C" void map_variant_reset_objects(c_map_variant *map_variant)
{
  for (long index = 0; index < map_variant->m_number_of_variant_objects; index++) {
    s_variant_object_datum *variant_object = &map_variant->m_variant_objects[index];
    if ((variant_object->flags & 0x3ff) == 0)
      continue;
    if (game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_scenario_object_removed) || game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_never_created_scenario_object))
      continue;
    if (variant_object->object_index != -1 && !game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_object_suspended)) {
      if (game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_spawns_attached) && game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_hard_attachment))
        object_detach(variant_object->object_index);
      if ((object_get(variant_object->object_index))->parent_object_index == -1) {
        if (game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_spawns_attached))
          map_variant_handle_local_physics_attachment(map_variant, index);
        else
          object_set_position_direct(variant_object->object_index, &variant_object->position, &variant_object->forward, &variant_object->up, 0, false);
      }
    }
    const s_variant_multiplayer_object_properties_definition *properties =
        (const s_variant_multiplayer_object_properties_definition *)&variant_object->multiplayer_game_object_properties;
    unsigned short game_engine_flags = properties->game_engine_flags.get_unsafe();
    if ((game_engine_flags & k_all_scenario_game_engine_types) == 0)
      continue;
    if (game_engine_flags != k_all_scenario_game_engine_types && (map_variant->m_game_engine_subtype == k_scenario_game_engine_type_count || !((1 << map_variant->m_game_engine_subtype) & game_engine_flags))) {
      if (game_engine_sandbox_variant_flag_test(variant_object->flags, _map_variant_object_suspended))
        continue;
      long object_index = variant_object->object_index;
      if (object_index == -1)
        continue;
      object_datum *object = object_get(object_index);
      s_variant_object_datum datum;
      c_map_variant *edit_map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
      long variant_object_index = object->map_variant_index;
      edit_map_variant->get_variant_object_datum(variant_object_index, &datum);
      datum.flags.set_unsafe(datum.flags.get_unsafe() | FLAG(_map_variant_object_suspended));
      edit_map_variant->set_variant_object_datum(variant_object_index, &datum, false);
      ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.remove_object(object->map_variant_index, _map_variant_object_removed_from_editor);
      object_delete(object_index);
    } else {
      unsigned short flags = variant_object->flags;
      if (!game_engine_sandbox_variant_flag_test(flags, _map_variant_object_suspended) && variant_object->object_index != -1)
        continue;
      long scenario_index = -1;
      e_object_type object_type = _object_type_none;
      if (game_engine_sandbox_variant_flag_test(flags, _map_variant_scenario_object_bit))
        map_variant->get_object_scenario_properties(index, &object_type, &scenario_index);
      variant_object->flags.set_unsafe(flags & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_object_suspended)));
      map_variant_create_object(map_variant, map_variant->quotas[variant_object->definition_index].object_definition_index, _map_variant_object_created_by_engine, index,
          &variant_object->position, &variant_object->forward, &variant_object->up, scenario_index, object_type, properties, 0);
    }
  }
}


// @address 0x764fc0 local_effect_definition_index
long local_effect_definition_index = -1;
static __forceinline void game_engine_sandbox_set_all_real(float (&array)[16], const float &value)
{
  for (long i = 0; i < 16; i++)
    array[i] = value;
}


struct s_multiplayer_object_boundary_geometry_data;


// @address 0x282910 ?build_simulation_update@c_sandbox_engine@@UBAXPAKJPAX@Z
void c_sandbox_engine::build_simulation_update(unsigned long *update_mask, long state_data_size, void *state_data) const
{
  s_sandbox_engine_state_data *data = (s_sandbox_engine_state_data *)state_data;
  unsigned long changed = 0;
  if (*update_mask & k_simulation_game_engine_update_mask)
    build_global_update(*update_mask & k_simulation_game_engine_update_mask, &changed, (s_game_engine_state_data *)data);
  if (*update_mask & FLAG(_simulation_sandbox_update_player_roles_bit)) {
    short active_player_flags = ((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array;
    if (data->player_role_bit_array != active_player_flags) {
      changed |= FLAG(_simulation_sandbox_update_player_roles_bit);
      data->player_role_bit_array = active_player_flags;
    }
  }
  if (*update_mask & FLAG(_simulation_sandbox_update_edited_object_ids)) {
    for (short i = 0; i < 16; i++) {
      long owner = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[i];
      if (data->edited_object_ids[i] != owner) {
        changed |= FLAG(_simulation_sandbox_update_edited_object_ids);
        data->edited_object_ids[i] = owner;
      }
    }
  }
  if (*update_mask & FLAG(_simulation_sandbox_budget_modified)) {
    short round_time = (short)((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_spent_budget;
    if (data->currently_spent_budget != round_time) {
      changed |= FLAG(_simulation_sandbox_budget_modified);
      data->currently_spent_budget = round_time;
    }
  }
  if (*update_mask & FLAG(_simulation_sandbox_variant_object_count_updated)) {
    long value = (short)((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_number_of_variant_objects;
    if (data->number_of_variant_objects != value) {
      changed |= FLAG(_simulation_sandbox_variant_object_count_updated);
      data->number_of_variant_objects = value;
    }
  }
  if (*update_mask & FLAG(_simulation_sandbox_gametype_changed)) {
    long round_value = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_game_engine_subtype;
    if (data->game_engine_subtype != round_value) {
      changed |= FLAG(_simulation_sandbox_gametype_changed);
      data->game_engine_subtype = round_value;
    }
  }
  *update_mask = changed;
}


// @address 0x282ae0 ?apply_simulation_update@c_sandbox_engine@@UBA_NKJPBX@Z
bool c_sandbox_engine::apply_simulation_update(unsigned long update_mask, long state_data_size, const void *state_data) const
{
  const s_sandbox_engine_state_data *data = (const s_sandbox_engine_state_data *)state_data;
  bool result = true;
  unsigned long base_flags = update_mask & k_simulation_game_engine_update_mask;
  if (base_flags != 0) {
    unsigned char applied = apply_global_update(base_flags, (const s_game_engine_state_data *)data);
    result = result && applied != 0;
  }
  if (update_mask & FLAG(_simulation_sandbox_update_player_roles_bit)) {
    if (data->player_role_bit_array != ((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array)
      ((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array = data->player_role_bit_array;
  }
  if (update_mask & FLAG(_simulation_sandbox_update_edited_object_ids)) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    for (short i = 0; i < 16; i++) {
      if (globals->sandbox.edited_object_ids[i] != data->edited_object_ids[i]) {
        if (data->edited_object_ids[i] == -1) {
          long player_index = datum_absolute_index_to_index(player_data, i);
          if (player_index != -1 && player_is_on_local_machine(player_index))
            globals->sandbox.cursor_distance_from_camera[i] = g_editor_default_object_distance;
        }
        globals->sandbox.edited_object_ids[i] = data->edited_object_ids[i];
      }
    }
  }
  if (update_mask & FLAG(_simulation_sandbox_budget_modified)) {
    if (data->currently_spent_budget != (short)((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_spent_budget)
      ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_spent_budget = (float)data->currently_spent_budget;
  }
  if (update_mask & FLAG(_simulation_sandbox_variant_object_count_updated))
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_number_of_variant_objects = (short)data->number_of_variant_objects;
  if (update_mask & FLAG(_simulation_sandbox_gametype_changed))
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_game_engine_subtype = data->game_engine_subtype;
  return result;
}


static __forceinline long game_engine_sandbox_tracked_object_index(long object_index)
{
  s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
  long count = globals->sandbox.number_of_tracked_objects;
  for (long i = 0; i < count; i++) {
    if (globals->sandbox.tracked_edited_objects[i] == object_index)
      return i;
  }
  return -1;
}

// @address 0x27e4f0 player_drop_object
void player_drop_object(long object_index, float throw_force)
{
  s_simulation_queue_sandbox_event_data action;
  action.properties.game_engine_flags = 0;
  action.properties.boundary_negative_height = k_real_zero_storage;
  action.properties.boundary_positive_height = k_real_zero_storage;
  action.properties.shape = _shape_unused;
  action.properties.boundary_box_length = k_real_zero_storage;
  action.properties.spawn_time_in_seconds = 0;
  action.properties.boundary_width_or_radius = k_real_zero_storage;
  action.properties.shared_storage = _channel_alpha;
  action.properties.flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
  action.properties.cached_object_type = _ordinary_object;
  action.properties.team_affiliation = _map_variant_team_designator_invalid;
  __int64 *p = (__int64 *)&action;
  unsigned int count = 8;
  do { *p++ = 0; } while (--count);
  action.type = _sandbox_event_drop_object;
  action.throw_force = k_real_zero_storage;
  action.map_variant_index = (object_get(object_index))->map_variant_index;
  simulation_queue_sandbox_event_insert(&action);
}


// @address 0x280d80 ?initialize_for_new_map@c_sandbox_engine@@UBA_NXZ
bool c_sandbox_engine::initialize_for_new_map() const
{
#if !defined(_XBOX) || defined(__clang__)
  g_keyboard_duplicate.pending = false;
#endif
  s_sandbox_globals *sandbox = &((s_game_engine_globals *)game_engine_globals)->sandbox;
  if (sandbox)
    sandbox->edited_object_properties.s_variant_multiplayer_object_properties_definition::s_variant_multiplayer_object_properties_definition();
  memset(sandbox, 0, sizeof(*sandbox));
  c_game_variant *object = game_engine_sandbox_variant_get();
  ((const c_game_engine_base_variant *)object->m_variant_storage)->can_be_cast_to(_game_engine_type_sandbox, (const void **)&sandbox_variant);
  ((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array = 0;
  long *owner = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids;
  long count = 16;
  do { *owner++ = -1; } while (--count);
  long *handle = ((s_game_engine_globals *)game_engine_globals)->sandbox.object_under_cursor;
  count = 16;
  do { *handle++ = -1; } while (--count);
  bool *rotated = ((s_game_engine_globals *)game_engine_globals)->sandbox.rotating_object;
  count = 16;
  do { *rotated++ = false; } while (--count);
  long *index = ((s_game_engine_globals *)game_engine_globals)->sandbox.tracked_edited_objects;
  count = 64;
  do { *index++ = -1; } while (--count);
  ((s_game_engine_globals *)game_engine_globals)->sandbox.number_of_tracked_objects = 0;
  ((s_game_engine_globals *)game_engine_globals)->sandbox.legal_accepted = false;
  ((s_game_engine_globals *)game_engine_globals)->sandbox.last_rendered_boundary_object_index = -1;
  game_engine_sandbox_set_all_real(((s_game_engine_globals *)game_engine_globals)->sandbox.cursor_distance_from_camera, g_editor_default_object_distance);
  if (((s_game_globals *)global_game_globals) != 0) {
    const cache_file_tag_instance *instance = &global_tag_instances[(unsigned short)((s_game_globals *)global_game_globals)->multiplayer_globals_index];
    s_multiplayer_globals_definition *globals = (s_multiplayer_globals_definition *)instance->definition;
    if (globals != 0) {
      s_multiplayer_runtime_globals_definition *group = (s_multiplayer_runtime_globals_definition *)globals->runtime.address;
      if (group != 0) {
        s_multiplayer_constants *settings = (s_multiplayer_constants *)group->multiplayer_constants.address;
        if (settings != 0)
          local_effect_definition_index = settings->sandbox_effect.index;
      }
    }
  }
  return true;
}


// @address 0x282538 ?update@c_sandbox_engine@@UBAXXZ
void c_sandbox_engine::update(void) const
{
  map_variant_update(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant);
  if (sandbox_game_is_playback()) {
    for (long i = 0; i < 16; i++) {
      if (((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[i] == -1)
        continue;
      long player_index = datum_absolute_index_to_index(player_data, i);
      if (player_index == -1)
        continue;
      long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
      if (variant_index == -1)
        continue;
      long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
      if (object_index == -1)
        continue;
      object_datum *object = object_get(object_index);
      bool connected = (object->physics_flags >> _object_physics_force_dynamic) & 1;
      if (!connected)
        force_object_physics_to_dynamic(object_index, 1);
      if (player_is_on_local_machine(player_index))
        continue;
      real_vector3d forward;
      real_point3d origin;
      real_vector3d up;
      object_get_origin(object_index, &origin);
      ::object_get_orientation(object_index, &forward, &up);
      long object_variant_index = object->map_variant_index;
      if (object_variant_index == -1)
        continue;
      s_variant_object_datum *variant_object = 0;
      if (object_variant_index >= 0 && object_variant_index < 640)
        variant_object = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[object_variant_index];
      float radius = get_object_bounding_radius(object->definition_index);
      real_vector3d delta;
      vector_from_points3d(&origin, &variant_object->position, &delta);
      float forward_dot = dot_product3d(&variant_object->forward, &forward);
      float up_dot = dot_product3d(&up, &variant_object->up);
      real_vector3d linear_velocity;
      real_vector3d angular_velocity;
      object_get_velocities(object_index, &linear_velocity, &angular_velocity);
      if ((float)sqrt(delta.i * delta.i + delta.j * delta.j + delta.k * delta.k) > radius * 0.5f) {
        linear_velocity.k = 0.0f;
        linear_velocity.j = 0.0f;
        linear_velocity.i = 0.0f;
      }
      if (forward_dot < 0.95f || up_dot < 0.95) {
        angular_velocity.k = 0.0f;
        angular_velocity.j = 0.0f;
        angular_velocity.i = 0.0f;
      }
      object_set_velocities(object_index, &linear_velocity, &angular_velocity);
    }
  }
  s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
  long *preview_object_index = &globals->sandbox.last_rendered_boundary_object_index;
  long object_index = *preview_object_index;
  if (object_index != -1) {
    object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, -1);
    if (object) {
      if ((unsigned short)(object_get(object_index))->multiplayer_data_offset != 0xffff) {
        if ((unsigned short)object->map_variant_index != 0xffff) {
          s_variant_object_datum variant_object;
          globals->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
          if (variant_object.multiplayer_game_object_properties.shape.get() != _shape_unused) {
            multiplayer_object_calculate_boundary_geometry(object_index, &variant_object, 0);
            multiplayer_object_submit_boundary((const s_multiplayer_object_boundary_geometry_data *)&variant_object,
                &global_real_argb_colors[_global_color_white], object_index);
          }
        }
      }
      else
        *preview_object_index = -1;
    }
  }
}


// @address 0x27fdf8 ?player_unlock_object@c_sandbox_engine@@SAXJM_N@Z
void c_sandbox_engine::player_unlock_object(long player_index, float throw_force, bool skip_object_update)
{
  if (player_index == -1)
    return;
  if (!sandbox_game_is_playback()) {
    long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
    if (variant_index != -1) {
      long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
      if (object_index != -1) {
        bool attached = false;
        if (skip_object_update || (object_get(object_index))->parent_object_index != -1)
          attached = true;
        if (!attached) {
          snapshot_object_position(false, object_index);
          ::object_set_at_rest(object_index, false);
          if (throw_force > 0.0001f) {
            player_datum *player = player_get(player_index);
            real_point3d origin;
            object_get_origin(object_index, &origin);
            if (player->unit_index) {
              real_point3d camera;
              unit_get_camera_position(player->unit_index, &camera);
              float speed = 0.0f;
              real_vector3d direction;
              direction.i = origin.x - camera.x;
              direction.j = origin.y - camera.y;
              direction.k = origin.z - camera.z;
              normalize3d(&direction);
              speed = throw_force * 15.0f;
              direction.i *= speed;
              direction.j *= speed;
              direction.k *= speed;
              real_vector3d linear_velocity;
              real_vector3d angular_velocity;
              object_get_velocities(object_index, &linear_velocity, &angular_velocity);
              linear_velocity = direction;
              object_set_velocities(object_index, &linear_velocity, &angular_velocity);
              ::simulation_action_object_update(object_index, FLAG(_simulation_object_update_translational_velocity_bit));
            }
          }
          start_tracking_object(object_index);
        }
      }
    }
    ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)] = -1;
    simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_edited_object_ids));
    return;
  }
  s_sandbox_player_event event;
  float zero = 0.0f;
  event.game_engine_flags = 0;
  event.boundary_shape = 0;
  event.spawn_rate = 0;
  event.spare_clips = 0;
  event.teleporter_channel = 0;
  event.boundary_negative_height = zero;
  event.boundary_positive_height = zero;
  event.boundary_box_length = zero;
  event.boundary_width = zero;
  event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
  event.team_designator = _multiplayer_team_designator_invalid;
  for (int i = 15; i != 0; i--)
    event.words[15 - i] = 0;
  event.time = throw_force;
  event.player_index = (short)player_index;
  event.event_type = _sandbox_event_switch_mode;
  long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
  if (variant_index != -1) {
    long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
    if (object_index != -1) {
      object_get_origin(object_index, &event.position);
      ::object_get_orientation(object_index, &event.forward, &event.up);
      simulation_request_player_event((const s_player_editor_request_event_data *)&event);
    }
  }
}
static __forceinline bool game_engine_sandbox_physics_flag_test(const object_datum *object, long bit)
{
  return (object->physics_flags >> bit) & 1;
}
static __forceinline long game_engine_sandbox_object_get_early_mover(const object_datum *object)
{
  long result = -1;
  if (game_engine_sandbox_physics_flag_test(object, _object_was_in_local_physics_bit) || game_engine_sandbox_physics_flag_test(object, _object_in_local_physics_bit))
    result = object->local_physics_space_object_index;
  return result;
}
// @address 0x2800b0 ?player_lock_object_for_edit@c_sandbox_engine@@SAXJJ@Z
void c_sandbox_engine::player_lock_object_for_edit(long player_index, long object_index)
{
  if (object_index == -1)
    return;
  if (!player_in_edit_mode(player_index))
    return;
  object_datum *object = object_get(object_index);
  short variant_object_index = object->map_variant_index;
  bool can_lock = true;
  if (variant_object_index == -1)
    can_lock = false;
  s_game_engine_globals *engine_globals = (s_game_engine_globals *)game_engine_globals;
  for (short i = 0; i < 16; i++) {
    if (engine_globals->sandbox.edited_object_ids[i] == variant_object_index) {
      can_lock = false;
      break;
    }
  }
  if (!can_lock)
    return;
  if (!sandbox_game_is_playback()) {
    s_variant_object_datum variant_object;
    ((s_game_engine_globals *)engine_globals)->runtime_map_variant.get_variant_object_datum(variant_object_index, &variant_object);
    long root_index = game_engine_sandbox_object_root(object_index, ((object_header_datum *)object_header_data->data));
    object_datum *root_object = object_get(object_index);
    if (game_engine_sandbox_object_get_early_mover(root_object) != -1 || object_is_valid_early_mover(root_index, false)) {
      if (root_index != object_index) {
        object_detach(object_index);
        object->flags &= ~FLAG(_object_created_with_parent_bit);
        ::simulation_action_object_update(object_index, FLAG(_simulation_object_update_parent_bit));
      }
      variant_object.flags.set_unsafe(variant_object.flags.get_unsafe() & ~(FLAG(_map_variant_spawns_attached) | FLAG(_map_variant_hard_attachment)));
      variant_object.spawn_attached_to.clear();
      ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.set_variant_object_datum(variant_object_index, &variant_object, true);
      simulation_action_game_map_variant_update_internal(variant_object_index, FLAG(_simulation_map_variant_update_object_indices), false);
    }
    snapshot_object_position(false, object_index);
    ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)] = variant_object_index;
    simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_edited_object_ids));
    remove_object_from_tracking_queue(object_index, -1);
  } else {
    simulation_request_player_editor(player_index, _player_editor_request_edit_object, true, variant_object_index);
  }
}

// @address 0x281178 ?player_just_spawned@c_sandbox_engine@@UBAXJ@Z
void c_sandbox_engine::player_just_spawned(long player_index) const
{
  if ((((s_game_engine_globals *)game_engine_globals)->sandbox.player_role_bit_array & (1 << (player_index & 0xffff))) != 0) {
    if (!sandbox_game_is_playback() && !detach_biped_from_player(player_index))
      ::sandbox_engine_set_player_mode((c_teleporter_area *)this, player_index, _sandbox_player_mode_play);
  }
}
// @address 0x281230 ?player_left@c_sandbox_engine@@UBAXJ@Z
void c_sandbox_engine::player_left(long player_index) const
{
  if (!sandbox_game_is_playback())
    ::sandbox_engine_set_player_mode((c_teleporter_area *)this, player_index, _sandbox_player_mode_play);
}


// @address 0x280420 ?toggle_player_mode@c_sandbox_engine@@QBAXJ@Z
void c_sandbox_engine::toggle_player_mode(long player_index) const
{
  bool predicted = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    predicted = true;
  if (predicted == 0) {
    if (player_in_edit_mode(player_index))
      ::sandbox_engine_set_player_mode((c_teleporter_area *)(const c_game_engine *)this, player_index, _sandbox_player_mode_play);
    else
      ::sandbox_engine_set_player_mode((c_teleporter_area *)(const c_game_engine *)this, player_index, _sandbox_player_mode_edit);
    return;
  }
  long absolute_index = datum_index_to_absolute_index(player_index);
  long unit_index = ((player_datum *)((s_data_array *)player_data)->data)[absolute_index].unit_index;
  if (unit_index != -1) {
    s_sandbox_player_event event;
    event.game_engine_flags = 0;
    event.boundary_shape = 0;
    event.spawn_rate = 0;
    event.spare_clips = 0;
    event.teleporter_channel = 0;
    event.boundary_negative_height = 0.0f;
    event.boundary_positive_height = 0.0f;
    event.boundary_box_length = 0.0f;
    event.boundary_width = 0.0f;
    event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
    event.team_designator = _multiplayer_team_designator_invalid;
    const object_datum *unit = object_get(unit_index);
    for (int i = 15; i != 0; i--)
      event.words[15 - i] = 0;
    for (int i = 15; i != 0; i--)
      event.words[15 - i] = 0;
    event.player_index = (short)player_index;
    event.flags = !player_in_edit_mode(player_index);
    event.event_type = _sandbox_event_create_object;
    object_get_origin(unit_index, &event.player_position);
    event.player_forward = unit->forward;
    event.player_up = unit->up;
    long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[absolute_index];
    if (variant_index != -1) {
      long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
      if (object_index != -1) {
        object_get_origin(object_index, &event.position);
        ::object_get_orientation(object_index, &event.forward, &event.up);
      }
    }
    simulation_request_player_event((const s_player_editor_request_event_data *)&event);
  }
}


static __forceinline float game_engine_sandbox_get_budget_fraction(const c_map_variant *budget, float *current_budget, float *limit)
{
  if (current_budget)
    *current_budget = budget->m_spent_budget;
  if (limit)
    *limit = budget->m_maximum_budget;
  float result;
  if (!(budget->m_maximum_budget <= 0.0001f))
    result = budget->m_spent_budget / budget->m_maximum_budget;
  else
    result = 0.0f;
  return result;
}


// @address 0x282d38 ?promote_to_simulation_authority@c_sandbox_engine@@UBAXXZ
void c_sandbox_engine::promote_to_simulation_authority(void) const
{
  for (long i = 0; i < 80; i++) {
    if (((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_gamestate_indices[i] == -1)
      simulation_action_game_map_variant_create_for_chunk(i);
  }
  map_variant_reset_objects(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant);
  for (long i = 0; i < ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_number_of_variant_objects; i++)
    simulation_action_game_map_variant_update_internal(i, FLAG(_simulation_map_variant_update_budget), 0);
  {
    c_player_in_game_iterator players;
    players.begin();
    while (players.next()) {
      long player_index = players.get_index();
      int owner = game_engine_sandbox_get_player_chief_biped_unit_index(player_index);
      if (owner == -1) {
        if (player_in_edit_mode(player_index)) {
          long unit_index = players.get_datum()->unit_index;
          if (unit_index != -1) {
            player_set_unit_index(player_index, -1);
            object_delete(unit_index);
            simulation_action_object_delete(unit_index);
          }
          {
            s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
            globals->sandbox.player_role_bit_array &= ~(1 << (short)player_index);
          }
          simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_player_roles_bit));
        }
      } else if (!player_in_edit_mode(player_index)) {
        object_delete(owner);
        long unit_index = players.get_datum()->unit_index;
        if (unit_index != -1) {
          player_set_unit_index(player_index, -1);
          object_delete(unit_index);
        }
        {
          s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
          globals->sandbox.player_role_bit_array &= ~(1 << (short)player_index);
        }
        simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_player_roles_bit));
      } else {
        ::sandbox_engine_set_player_mode((c_teleporter_area *)this, player_index, _sandbox_player_mode_play);
      }
    }
  }
  {
    c_object_iterator<unit_datum> objects;
    objects.begin(_object_mask_biped, 0);
    if (objects.next()) {
      do {
        unit_datum *object = objects.get_datum();
        if (object->unit.player_index == -1 && object->unit.last_player_index == -1) {
          long handle = objects.get_index();
          if (object_is_hidden(handle))
            object_delete(handle);
        }
      } while (objects.next());
    }
  }
  {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    for (long i = 0; i < 16; i++) {
      if (globals->sandbox.edited_object_ids[i] != -1) {
        long player_index = datum_absolute_index_to_index(player_data, i);
        if (player_index == -1 || player_get(player_index)->unit_index == -1 ||
            (player_get(player_index)->flags & FLAG(_player_left_game_bit)) != 0)
          globals->sandbox.edited_object_ids[i] = -1;
      }
    }
  }
  simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_update_edited_object_ids));
  ((s_game_engine_globals *)game_engine_globals)->sandbox.last_rendered_boundary_object_index = -1;
}

// @address 0x283058 ?get_hud_interface_state@c_sandbox_engine@@UBAXJPAUgame_engine_interface_state@@@Z
void c_sandbox_engine::get_hud_interface_state(long player_index, struct game_engine_interface_state *interface_state) const
{
  if (player_in_edit_mode(player_index)) {
    c_map_variant *variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
    const c_map_variant *budget = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
    ((game_engine_interface_state *)interface_state)->budget_fraction = game_engine_sandbox_get_budget_fraction(
        budget, &((game_engine_interface_state *)interface_state)->budget_spent, &((game_engine_interface_state *)interface_state)->budget_total);
    s_game_engine_globals *sandbox = (s_game_engine_globals *)game_engine_globals;
    if (sandbox->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)] != -1) {
      ((game_engine_interface_state *)interface_state)->crosshair_state = _sandbox_crosshair_manipulation;
    } else {
      long object_index = -1;
      if (player_index != -1)
        object_index = sandbox->sandbox.object_under_cursor[datum_index_to_absolute_index(player_index)];
      if (object_index == -1) {
        ((game_engine_interface_state *)interface_state)->crosshair_state = _sandbox_crosshair_default;
      } else {
        bool invalid = false;
        object_datum *object = object_get(object_index);
        long variant_index = object->map_variant_index;
        if (variant_index != -1) {
          s_variant_object_datum datum;
          variant_index = object->map_variant_index;
          variant->get_variant_object_datum(variant_index, &datum);
          if (object_index == datum.helper_object_index) {
            if (datum.object_index == -1)
              invalid = true;
            else if ((object_get(datum.object_index))->parent_object_index != -1)
              invalid = true;
          }
        } else {
          invalid = true;
        }
        if ((bool)((((object_datum *)object)->damage_flags >> _object_dead_bit) & 1))
          invalid = true;
        long editing_state;
        if (!invalid && get_player_who_is_editing_object(object_index) == -1 && variant_index != -1)
          editing_state = _sandbox_crosshair_active;
        else
          editing_state = _sandbox_crosshair_not_allowed;
        ((game_engine_interface_state *)interface_state)->crosshair_state = editing_state;
      }
    }
  }
}


// @address 0x283a30 update_tracked_objects
extern "C" void update_tracked_objects(void)
{
  for (long tracked_index = 0; tracked_index < ((s_game_engine_globals *)game_engine_globals)->sandbox.number_of_tracked_objects; tracked_index++) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    long object_index = globals->sandbox.tracked_edited_objects[tracked_index];
    bool remove = false;
    object_datum *object = object_get(object_index);
    real_point3d origin;
    object_get_origin(object_index, &origin);
    if (!scenario_position_inside_safe_zone(&origin))
      remove = true;
    if ((unsigned char)((object_get(object_index)->physics_flags >> _object_at_rest_bit) & 1) || object->parent_object_index != -1)
      remove = true;
    if (remove) {
      stop_tracking_object(object_index, tracked_index, false);
      if (object->map_variant_index != -1)
        simulation_action_game_map_variant_update_internal(object->map_variant_index, FLAG(_simulation_map_variant_update_position), false);
      tracked_index--;
    } else {
      if (object_needs_soft_ceiling_check(object_index))
        object_update_soft_ceiling(object_index, &globals->sandbox.tracked_edited_objects_last_soft_ceiling_position[tracked_index]);
      if ((unsigned short)object->map_variant_index != 0xffff)
        snapshot_object_position(false, object_index);
    }
  }
}
// @address 0x283b90 remove_object_from_tracking_queue
bool remove_object_from_tracking_queue(long object_index, long tracking_index)
{
  bool result = false;
  if (tracking_index == -1)
    tracking_index = game_engine_sandbox_tracked_object_index(object_index);
  if (tracking_index != -1) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    long last = --globals->sandbox.number_of_tracked_objects;
    if (tracking_index != last) {
      s_sandbox_globals *sandbox_pointer = &((s_game_engine_globals *)game_engine_globals)->sandbox;
      s_sandbox_globals *sandbox = tracking_index != last ? sandbox_pointer : sandbox_pointer;
      globals->sandbox.tracked_edited_objects[tracking_index] = globals->sandbox.tracked_edited_objects[last];
      globals->sandbox.tracked_edited_objects_last_soft_ceiling_position[tracking_index] = sandbox->tracked_edited_objects_last_soft_ceiling_position[last];
    }
    object_datum *object = (object_datum *)object_try_and_get_and_verify_type(object_index, -1);
    if (object) {
      short *flags = (short *)game_engine_sandbox_multiplayer_properties(object);
      if (flags) {
        *flags &= ~FLAG(_object_tracked_in_sandbox);
        ::simulation_action_object_update(object_index, FLAG(_simulation_object_update_multiplayer_properties_bit));
      }
    }
    result = true;
  }
  return result;
}


// @address 0x283cf8 stop_tracking_object
extern "C" void stop_tracking_object(long object_index, long tracking_index, bool being_deleted)
{
  if (remove_object_from_tracking_queue(object_index, tracking_index) && !game_engine_object_is_item_in_inventory(object_index)) {
    if (!being_deleted)
      force_object_physics_to_dynamic(object_index, 0);
    game_engine_sandbox_process_early_mover_attachment(object_index, -1);
    if (object_index != -1 && !being_deleted) {
      real_point3d origin;
      object_get_origin(object_index, &origin);
      if (scenario_soft_ceilings_object_is_on_kill_surface(object_index) || !scenario_position_inside_safe_zone(&origin)) {
        object_datum *object = object_get(object_index);
        ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.remove_object(object->map_variant_index, _map_variant_object_removed_from_editor);
        object_delete(object_index);
      }
    }
  }
}


// @address 0x280f98 ?initialize_for_new_round@c_sandbox_engine@@UBA_NXZ
bool c_sandbox_engine::initialize_for_new_round(void) const
{
  if (!game_engine_sandbox_game_simulation_is_4(game_globals)) {
    map_variant_reset_objects(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant);
    game_engine_sandbox_compute_budget_total(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant);
    simulation_action_game_engine_globals_update(FLAG(_simulation_sandbox_budget_modified));
  }
  map_variant_show_helpers(&((s_game_engine_globals *)game_engine_globals)->runtime_map_variant, false);
  long *index = ((s_game_engine_globals *)game_engine_globals)->sandbox.tracked_edited_objects;
  long count = 64;
  do { *index++ = -1; } while (--count);
  ((s_game_engine_globals *)game_engine_globals)->sandbox.number_of_tracked_objects = 0;
  ((s_game_engine_globals *)game_engine_globals)->sandbox.last_rendered_boundary_object_index = -1;
  return true;
}

// 0x26de88: spawn an object of the given definition for a player at a point (authoritative), or ask the host to (predicted)
static __forceinline void game_engine_sandbox_initialize_event(long type, long event, s_game_engine_event_data *event_data)
{
  event_data->event_type = type;
  event_data->event = event;
  event_data->event_identifier = -1;
  event_data->audience_player_index = -1;
  event_data->cause_player_index = -1;
  event_data->cause_team_index = -1;
  event_data->effect_player_index = -1;
  event_data->effect_team_index = -1;
  event_data->event_quantity = 0;
  event_data->territory_index = -1;
}


extern "C" void game_engine_sandbox_set_object_definition_index(long object_definition_index, long player_index, const real_point3d *point)
{
  if (!game_engine_sandbox_game_simulation_is_4(game_globals)) {
    ((s_game_engine_globals *)game_engine_globals)->sandbox.current_object_definition_index = object_definition_index;
    real_point3d position;
    if (point)
      position = *point;
    if (can_place_object_at(object_definition_index, &position, player_get(player_index)->unit_index)) {
      c_map_variant *map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
      long object_index = map_variant_create_object(map_variant, object_definition_index, _map_variant_object_created_by_player, -1, &position, 0, 0, -1, _object_type_none, 0, 0);
      if (object_index != -1) {
        object_datum *object = object_get(object_index);
        if (object->map_variant_index != -1) {
          game_engine_sandbox_start_editing_object(player_index, object->map_variant_index);
          c_map_variant *map_variant = &((s_game_engine_globals *)game_engine_globals)->runtime_map_variant;
          long quota_index = map_variant_get_map_variant_index_for_definition_index(map_variant, object->definition_index);
          if (quota_index != -1) {
            map_variant->recalculate_quota(quota_index, 1);
            simulation_action_game_map_variant_update_internal(object->map_variant_index, FLAG(_simulation_map_variant_update_budget), 0);
          }
        }
      } else {
        s_game_engine_event_data event_data;
        game_engine_sandbox_initialize_event(_game_engine_event_type_flavor, _game_engine_flavor_forge_theoretical_object_limit_reached, &event_data);
        event_data.cause_player_index = player_index;
        game_engine_send_event(&event_data);
      }
    } else {
      s_game_engine_event_data event_data;
      game_engine_sandbox_initialize_event(_game_engine_event_type_flavor, _game_engine_flavor_forge_cannot_place_object, &event_data);
      event_data.cause_player_index = player_index;
      game_engine_send_event(&event_data);
    }
  } else {
    s_sandbox_player_event event;
    event.game_engine_flags = 0;
    event.boundary_shape = 0;
    event.spawn_rate = 0;
    event.spare_clips = 0;
    event.teleporter_channel = 0;
    event.boundary_negative_height = 0.0f;
    event.boundary_positive_height = 0.0f;
    event.boundary_box_length = 0.0f;
    event.boundary_width = 0.0f;
    event.placement_flags = (FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
    event.team_designator = _multiplayer_team_designator_invalid;
    for (int i = 15; i != 0; i--)
      event.words[15 - i] = 0;
    event.player_index = (short)player_index;
    event.event_type = _sandbox_event_edit_properties;
    event.variant_object_index = object_definition_index;
    event.position = *point;
    simulation_request_player_event((const s_player_editor_request_event_data *)&event);
  }
  if (player_index != -1) {
    long user_index = player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
    if (user_index != -1 && !game_is_playback()) {
      long controller_index = controller_index_from_user_index(user_index);
      if (controller_index != -1) {
        s_game_input_state *gamepad = &input_abstraction_globals.input_state[controller_index];
        gamepad->abstract_gamepad_buttons[_gamepad_binary_button_a].latch();
        gamepad->abstract_gamepad_buttons[_gamepad_binary_button_b].latch();
      }
    }
  }
}


// --- 0x26f530: consume a simulation player-editor request event ---


// @address 0x280948 ?handle_incoming_simulation_event@c_sandbox_engine@@UBA_NW4e_simulation_event_type@@PBX@Z
bool c_sandbox_engine::handle_incoming_simulation_event(e_simulation_event_type event_type, const void *payload) const
{
  bool result = false;
  if (event_type == _simulation_event_type_player_edit_request) {
    const s_player_editor_request_event_data *data = (const s_player_editor_request_event_data *)payload;
    long player_index = player_try_and_get_player_index_from_absolute_player_index(data->requesting_player_absolute_index);
    if (player_index != -1) {
      switch (data->type) {
      case _player_editor_request_change_mode:
        {
          bool editing = player_in_edit_mode(player_index);
          if (editing == data->player_in_edit_mode)
            break;
          if (editing) {
            long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
            if (variant_index != -1) {
              const real_vector3d *velocity = &data->placement_forward;
              if (velocity->i * velocity->i + velocity->j * velocity->j + velocity->k * velocity->k > 0.0001f) {
                long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
                if (object_index != -1)
                  sandbox_update_object_position(false, object_index, &data->placement_location, velocity, &data->placement_up);
              }
            }
          }
          player_datum *player = player_get(player_index);
          if (player->unit_index != -1 && !data->player_in_edit_mode) {
            real_point3d position;
            real_point3d camera_position;
            real_point3d origin;
            real_vector3d up;
            real_vector3d forward;
            position = data->player_location;
            forward = data->player_forward;
            up = data->player_up;
            unit_get_camera_position(player->unit_index, &camera_position);
            object_get_origin(player->unit_index, &origin);
            position.x += (origin.x - camera_position.x) * 0.5f;
            position.y += (origin.y - camera_position.y) * 0.5f;
            position.z += (origin.z - camera_position.z) * 0.5f;
            object_set_position_direct(player->unit_index, &position, &forward, &up, 0, false);
            biped_fix_position(player->unit_index, -1, &position, &position, 0, 0.0f, 1.0f, true, false);
          }
          sandbox_engine_set_player_mode((c_teleporter_area *)this, player_index, data->player_in_edit_mode == 0);
        }
        break;
      case _player_editor_request_edit_object:
        if (player_in_edit_mode(player_index))
          game_engine_sandbox_start_editing_object(player_index, data->edit_object_id);
        break;
      case _player_editor_place_object:
        if (player_in_edit_mode(player_index)) {
          long variant_index = ((s_game_engine_globals *)game_engine_globals)->sandbox.edited_object_ids[datum_index_to_absolute_index(player_index)];
          if (variant_index != -1) {
            long object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_index].object_index;
            if (object_index != -1) {
              const real_vector3d *velocity = &data->placement_forward;
              if (velocity->i * velocity->i + velocity->j * velocity->j + velocity->k * velocity->k > 0.0001f) {
                sandbox_update_object_position(false, object_index, &data->placement_location, velocity, &data->placement_up);
                c_sandbox_engine::player_unlock_object(player_index, data->throw_force, false);
              }
            }
          }
        }
        break;
      case _player_editor_delete_object_at_variant_index:
        if (player_in_edit_mode(player_index))
          c_sandbox_engine::player_delete_object(player_index, data->edit_object_id);
        break;
      case _player_editor_reset_map:
        game_engine_sandbox_change_gametype(player_index, data->selected_gametype);
        break;
      case _player_editor_create_object:
        if (player_in_edit_mode(player_index))
          game_engine_sandbox_set_object_definition_index(data->edit_object_id, player_index, &data->placement_location);
        break;
      case _player_editor_edit_object_properties:
        if (player_in_edit_mode(player_index))
          game_engine_sandbox_variant_properties_change_enqueue(player_index, data->edit_object_id, (const int *)&data->object_properties);
        break;
      case _player_editor_edit_budget:
        if (player_in_edit_mode(player_index))
          game_engine_sandbox_update_budget_quotas(player_index, data->edit_object_id, data->maximum, data->minimum);
        break;
      default:
        break;
      }
      result = true;
    }
  }
  return result;
}

// 0x2700c8: sandbox editor input: the edit button grabs/drops, the two manipulation buttons nudge the edited object, the
// delete button asks the simulation to delete the held or edited object
typedef char sandbox_editor_event_properties_offset[(offsetof(s_simulation_queue_sandbox_event_data, properties) == 0x28) ? 1 : -1];
typedef char sandbox_editor_action_position_offset[(offsetof(s_simulation_queue_sandbox_event_data, position) == 0x18) ? 1 : -1];
static __forceinline void game_engine_sandbox_editor_action_clear(s_simulation_queue_sandbox_event_data *event)
{
  __int64 *p = (__int64 *)event;
  unsigned int count = 8;
  do { *p++ = 0; } while (--count);
}
static __forceinline s_sandbox_globals *game_engine_sandbox_globals_get()
{
  return &((s_game_engine_globals *)game_engine_globals)->sandbox;
}
static __forceinline bool game_engine_sandbox_player_is_editing(long player_index)
{
  return game_engine_sandbox_globals_get()->edited_object_ids[datum_index_to_absolute_index(player_index)] != -1;
}
static __forceinline long game_engine_sandbox_edited_object_get(long player_index)
{
  long object_index = -1;
  long variant_object_index = game_engine_sandbox_globals_get()->edited_object_ids[datum_index_to_absolute_index(player_index)];
  if (variant_object_index != -1)
    object_index = ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.m_variant_objects[variant_object_index].object_index;
  return object_index;
}
static __forceinline long game_engine_sandbox_player_get_controller(long player_index)
{
  return player_mapping_globals->player_input_controller_mapping[datum_index_to_absolute_index(player_index)];
}
static __forceinline long game_engine_sandbox_player_get_user(long player_index)
{
  return player_mapping_globals->player_input_user_mapping[datum_index_to_absolute_index(player_index)];
}
static __forceinline c_director *director_for_user(long user_index)
{
  return ((s_director_globals *)g_director_globals)->directors[user_index].get_director();
}
static __forceinline void game_engine_sandbox_director_camera_reset(c_director *director)
{
  if (director) {
    director->get_camera()->enable_orientation(true);
    director->get_camera()->enable_movement(true);
  }
}
#if !defined(_XBOX) || defined(__clang__)
static void sandbox_finish_keyboard_duplicate(long player_index, bool cancel)
{
  if (!g_keyboard_duplicate.pending)
    return;
  long elapsed = game_time_globals->time - g_keyboard_duplicate.tick;
  if (cancel || player_index != g_keyboard_duplicate.player || player_get(player_index)->unit_index != g_keyboard_duplicate.unit ||
      elapsed < 0 || elapsed > 3 * game_time_globals->tick_rate) {
    g_keyboard_duplicate.pending = false;
    return;
  }
  long held = game_engine_sandbox_edited_object_get(player_index);
  if (held == NONE || held == g_keyboard_duplicate.source)
    return;
  g_keyboard_duplicate.pending = false;
  object_datum *copy = object_get(held);
  long slot = copy->map_variant_index;
  c_map_variant &map = tls_game_engine_globals()->runtime_map_variant;
  object_datum *source = (object_datum *)object_try_and_get_and_verify_type(g_keyboard_duplicate.source, -1);
  if (!source || slot < 0 || slot >= map.m_number_of_variant_objects || source->map_variant_index == NONE ||
      (g_keyboard_duplicate.occupied[slot / 32] & (1u << (slot % 32))))
    return;
  const s_variant_object_datum &original = map.m_variant_objects[source->map_variant_index];
  if (original.definition_index != map.m_variant_objects[slot].definition_index)
    return;
  game_engine_sandbox_variant_properties_change_enqueue(player_index, slot, (const int *)&original.multiplayer_game_object_properties);
  sandbox_update_object_position(false, held, &copy->relative_position, &original.forward, &original.up);
}

// Reuse the palette's create request. Looking at a placement selects its palette entry,
// including when the reticle hits its helper object. The simulation owns placement and replication.
static void sandbox_repeat_placement(long player_index, long aimed_object)
{
  long held = game_engine_sandbox_edited_object_get(player_index);
  if (held != NONE)
    aimed_object = held;
  if (aimed_object == NONE || g_keyboard_duplicate.pending)
    return;
  c_map_variant &map = tls_game_engine_globals()->runtime_map_variant;
  long variant_index = object_get(aimed_object)->map_variant_index;
  if (variant_index < 0 || variant_index >= map.m_number_of_variant_objects)
    return;
  long quota_index = map.m_variant_objects[variant_index].definition_index;
  if (quota_index < 0 || quota_index >= map.m_number_of_placeable_object_quotas)
    return;
  const s_variant_quota &quota = map.quotas[quota_index];
  if (quota.price_per_item < 0 || quota.placed_on_map >= quota.maximum_allowed ||
      (quota.placed_on_map >= quota.maximum_count && map.m_spent_budget + quota.price_per_item > map.m_maximum_budget))
    return;
  g_keyboard_duplicate.source = map.m_variant_objects[variant_index].object_index;
  if (g_keyboard_duplicate.source == NONE)
    return;
  g_keyboard_duplicate.player = player_index;
  g_keyboard_duplicate.unit = player_get(player_index)->unit_index;
  g_keyboard_duplicate.tick = game_time_globals->time;
  memset(g_keyboard_duplicate.occupied, 0, sizeof(g_keyboard_duplicate.occupied));
  for (long i = 0; i < map.m_number_of_variant_objects; ++i)
    if (map.m_variant_objects[i].object_index != NONE)
      g_keyboard_duplicate.occupied[i / 32] |= 1u << (i % 32);
  g_keyboard_duplicate.pending = true;
  if (held != NONE)
    player_drop_object(held, 0.0f);
  s_simulation_queue_sandbox_event_data action;
  game_engine_sandbox_editor_action_clear(&action);
  action.type = _sandbox_event_create_object;
  action.object_definition_index = quota.object_definition_index;
  action.player_absolute_index = datum_index_to_absolute_index(player_index);
  action.position = game_engine_sandbox_globals_get()->cursor_position[action.player_absolute_index];
  simulation_queue_sandbox_event_insert(&action);
}
#endif

// @address 0x2814e0 sandbox_engine_update_live_player
void sandbox_engine_update_live_player(const c_game_engine *unused, long player_index)
{
  c_window_manager *window_manager = &g_window_manager;
  long controller_index = game_engine_sandbox_player_get_controller(player_index);
  long user_index = game_engine_sandbox_player_get_user(player_index);
  c_director *director = director_for_user(user_index);
  player_datum *player = player_get(player_index);
  s_game_input_state *input_state = &input_abstraction_globals.input_state[controller_index];
  c_abstract_button *delete_button = &input_state->abstract_gamepad_buttons[_gamepad_binary_button_y];
  c_abstract_button *edit_button = &input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up];
  c_abstract_button *grab_button = &input_state->abstract_gamepad_buttons[_gamepad_binary_button_a];
  c_abstract_button *rotate_button = &input_state->abstract_gamepad_buttons[_gamepad_binary_button_b];
  bool ui_locked = window_manager_controller_input_should_be_suppressed(window_manager, (e_controller_index)controller_index);
  bool locked = !game_engine_in_round() | game_is_playback() | ui_locked;
#if !defined(_XBOX) || defined(__clang__)
  const unsigned keyboard_presses = port_input_take_editor_presses(controller_index);
  const bool key_toggle = (keyboard_presses & PORT_XINPUT_DPAD_UP) != 0;
  const bool key_grab = (keyboard_presses & PORT_XINPUT_A) != 0;
  const bool key_delete = (keyboard_presses & PORT_XINPUT_Y) != 0;
  if (controller_index == _controller0 && g_keyboard_duplicate.pending) {
    bool interrupted = key_grab || key_delete || key_toggle || grab_button->down_frames() || delete_button->down_frames() ||
      edit_button->get_down_frames() || input_state->abstract_gamepad_buttons[_gamepad_binary_button_x].down_frames();
    sandbox_finish_keyboard_duplicate(player_index, locked || interrupted || !player_in_edit_mode(player_index));
  }
#else
  const bool key_toggle = false, key_grab = false, key_delete = false;
#endif
  if (edit_button->get_down_frames() >= 1 || key_toggle) {
    if (network_life_cycle_squad_local_peer_is_leader() || sandbox_variant->m_edit_mode.get() != c_game_engine_sandbox_variant::_sandbox_edit_mode_leader_only) {
      edit_button->latch();
      if (!locked && player->unit_index != -1) {
        s_simulation_queue_sandbox_event_data action;
        game_engine_sandbox_editor_action_clear(&action);
        action.type = _sandbox_event_switch_mode;
        action.player_absolute_index = datum_index_to_absolute_index(player_index);
        simulation_queue_sandbox_event_insert(&action);
      }
    }
  }
  if (player_in_edit_mode(player_index)) {
    long held_object_index = game_engine_sandbox_globals_get()->object_under_cursor[datum_index_to_absolute_index(player_index)];
#if !defined(_XBOX) || defined(__clang__)
    if ((keyboard_presses & k_kbm_repeat_placement) && !locked)
      sandbox_repeat_placement(player_index, held_object_index);
#endif
    if (!game_engine_sandbox_player_is_editing(player_index) && (grab_button->down_frames() >= 1 || key_grab) && !locked && held_object_index != -1) {
      grab_button->latch();
      s_simulation_queue_sandbox_event_data action;
      game_engine_sandbox_editor_action_clear(&action);
      action.type = _sandbox_event_grab_object;
      action.player_absolute_index = datum_index_to_absolute_index(player_index);
      action.map_variant_index = (object_get(held_object_index))->map_variant_index;
      simulation_queue_sandbox_event_insert(&action);
    }
    if (game_engine_sandbox_player_is_editing(player_index)) {
      long object_index = game_engine_sandbox_edited_object_get(player_index);
      if (object_index != -1) {
        bool moved = false;
        object_datum *object = object_get(object_index);
        unsigned long grab_frames = grab_button->down_frames();
        if (key_grab)
          grab_frames = 1;
        if (grab_frames || rotate_button->down_frames()) {
          if (!locked) {
            if (grab_frames >= 1) {
              moved = true;
              grab_button->latch();
            }
#if !defined(_XBOX) || defined(__clang__)
            if (input_abstraction_button_down_input_frames(controller_index, *rotate_button) >=
                (long)((float)game_time_globals->tick_rate * 0.4f + 0.5f))
#else
            if (rotate_button->down_frames() >= (long)((float)game_time_globals->tick_rate * 0.4f + 0.5f))
#endif
            {
              moved = true;
              rotate_button->latch();
            }
          }
        }
        if ((bool)((object->damage_flags >> _object_dead_bit) & 1))
          moved = true;
        if (moved)
          player_drop_object(object_index, 0.0f);
        if (!player->player_locked_for_manipulation)
          game_engine_sandbox_director_camera_reset(director);
      }
    } else {
      game_engine_sandbox_director_camera_reset(director);
    }
    if ((held_object_index != -1 || game_engine_sandbox_player_is_editing(player_index)) &&
      (delete_button->down_frames() >= 1 || key_delete) && !locked) {
      long object_index = held_object_index == -1 ? game_engine_sandbox_edited_object_get(player_index) : held_object_index;
#if !defined(_XBOX) || defined(__clang__)
      // A duplicate can overlap its source. Delete acts on the placement in the mouse grab.
      if (key_delete && game_engine_sandbox_player_is_editing(player_index))
        object_index = game_engine_sandbox_edited_object_get(player_index);
#endif
      long editor_index = get_player_who_is_editing_object(object_index);
      if (object_index != -1 && (editor_index == -1 || editor_index == player_index)) {
        object_datum *object = object_get(object_index);
        delete_button->latch();
        s_simulation_queue_sandbox_event_data action;
        game_engine_sandbox_editor_action_clear(&action);
        action.type = _sandbox_event_delete_object;
        action.player_absolute_index = datum_index_to_absolute_index(player_index);
        action.map_variant_index = object->map_variant_index;
        simulation_queue_sandbox_event_insert(&action);
        c_gui_screen_widget *screen = window_manager->get_screen_by_name(_console_window, _string_id_gui__sandbox_object_properties_panel);
        if (screen)
          screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
      }
    }
  }
}

// @address 0x282378 ?player_update@c_sandbox_engine@@UBAXJ@Z
void c_sandbox_engine::player_update(long player_index) const
{
  c_game_engine::player_update(player_index);
  if (player_get(player_index)->unit_index != -1) {
    update_player(player_index);
    if (game_engine_sandbox_player_get_user(player_index) != -1)
      sandbox_engine_update_live_player(this, player_index);
  }
  bool simulated = false;
  if (game_globals->options.game_simulation == _game_simulation_distributed_client)
    simulated = true;
  if (simulated == 0 && player_in_edit_mode(player_index)) {
    long object_index = game_engine_sandbox_get_player_chief_biped_unit_index(player_index);
    if (object_index != -1) {
      object_header_datum *headers = ((object_header_datum *)object_header_data->data);
      long child_index = object_index;
      long root_index;
      do {
        root_index = child_index;
        child_index = ((object_datum *)headers[datum_index_to_absolute_index(child_index)].datum)->parent_object_index;
      } while (child_index != -1);
      if (root_index != object_index) {
        if (headers[datum_index_to_absolute_index(root_index)].type == _object_type_vehicle)
          action_submit(object_index, _action_vehicle_exit_immediate);
        else
          object_detach(object_index);
      }
      object_datum *object = object_get(object_index);
      if (((unsigned char)((unit_datum *)object_get(object_index))->unit.map_editor_helper_flags.m_storage & FLAG(_unit_map_editor_detached_from_world)) == 0) {
        ((unit_datum *)object)->unit.map_editor_helper_flags.m_storage |= FLAG(_unit_map_editor_detached_from_world);
        simulation_action_object_update(object_index, FLAG(_simulation_unit_update_map_editor_flags_bit));
      }
      if ((object->flags & FLAG(_object_hidden_bit)) == 0)
        object_set_hidden(object_index, true);
      if (((*object_header_get(object_index)).flags & FLAG(_object_header_active_bit)) != 0)
        object_deactivate(object_index, false);
      if (game_engine_sandbox_physics_flag_test(object, _object_connected_to_physics_bit))
        object_disconnect_from_physics(object_index);
    }
  }
}


static __forceinline s_sandbox_globals *game_engine_sandbox_edit_state_get()
{
  return &game_engine_globals->sandbox;
}
static __forceinline void cross_product_from_components(float ai, float aj, float ak, float bi, float bj, float bk, real_vector3d *result)
{
  float i = aj * bk - ak * bj;
  float k = ai * bj - aj * bi;
  float j = ak * bi - ai * bk;
  result->i = i;
  result->j = j;
  result->k = k;
}
// @rdata 0x82039de4
static const float game_engine_sandbox_maximum_speed = 7.0f;

// @address 0x27fa50 ?manipulate_object@c_sandbox_engine@@SAXJJ@Z
void c_sandbox_engine::manipulate_object(long player_index, long object_index)
{
  object_datum *object = object_get(object_index);
  float new_speed = 0.0f;
  real_vector3d angular_velocity;
  real_point3d origin;
  real_vector3d forward;
  real_vector3d up;
  real_vector3d offset;
  real_point3d target;
  real_vector3d linear_velocity;

  angular_velocity.i = 0.0f;
  angular_velocity.j = 0.0f;
  float scale = 0.0f;
  angular_velocity.k = 0.0f;
  object_get_origin(object_index, &origin);
  ::object_get_orientation(object_index, &forward, &up);
  ::get_offset_to_bounding_sphere_center(object_index, &offset);
  target = game_engine_sandbox_edit_state_get()->cursor_position[(unsigned short)player_index];
  target.x -= offset.i;
  target.y -= offset.j;
  target.z -= offset.k;
  if (object_needs_soft_ceiling_check(object_index))
    scenario_soft_ceilings_pin_camera_position(&target, get_object_bounding_radius(object->definition_index),
        game_engine_sandbox_edit_state_get()->cursor_distance_from_camera[(unsigned short)player_index]);
  offset.i = target.x - origin.x;
  offset.j = target.y - origin.y;
  offset.k = target.z - origin.z;
  if (!game_engine_object_is_fixed(object_index)) {
    float distance = magnitude3d(&offset);
    s_variant_object_datum variant_object;
    ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
    float up_i = 0.0f, up_j = 0.0f, up_k = 0.0f;
    float variant_up_i = 0.0f, variant_up_j = 0.0f, variant_up_k = 0.0f;
    float forward_i = 0.0f, variant_forward_i = 0.0f;
    float variant_forward_j = 0.0f, forward_j = 0.0f;
    float forward_k = 0.0f, variant_forward_k = 0.0f;
    up_i = up.i;
    up_j = up.j;
    up_k = up.k;
    variant_up_i = variant_object.up.i;
    variant_up_j = variant_object.up.j;
    variant_up_k = variant_object.up.k;
    forward_i = forward.i;
    variant_forward_i = variant_object.forward.i;
    variant_forward_j = variant_object.forward.j;
    forward_j = forward.j;
    forward_k = forward.k;
    variant_forward_k = variant_object.forward.k;
    real_vector3d forward_torque;
    cross_product_from_components(variant_up_i, variant_up_j, variant_up_k, up_i, up_j, up_k, &angular_velocity);
    angular_velocity.i = -angular_velocity.i;
    angular_velocity.j = -angular_velocity.j;
    angular_velocity.k = -angular_velocity.k;
    cross_product_from_components(forward_i, forward_j, forward_k, variant_forward_i, variant_forward_j, variant_forward_k, &forward_torque);
    angular_velocity.i = angular_velocity.i + forward_torque.i;
    angular_velocity.j = angular_velocity.j + forward_torque.j;
    angular_velocity.k = angular_velocity.k + forward_torque.k;
    float magnitude = magnitude3d(&angular_velocity);
    normalize3d(&angular_velocity);
    float sign = (float)((magnitude != 0.0f) ? ((magnitude < 0.0f) ? -1 : 1) : 0);
    float alignment;
    if ((float)fabs(up_i * variant_up_i + up_j * variant_up_j + up_k * variant_up_k) >
        (float)fabs(forward_i * variant_forward_i + forward_j * variant_forward_j + forward_k * variant_forward_k))
      alignment = (float)fabs(forward_i * variant_forward_i + forward_j * variant_forward_j + forward_k * variant_forward_k);
    else
      alignment = (float)fabs(up_i * variant_up_i + up_j * variant_up_j + up_k * variant_up_k);
    const float &desired_speed = (distance + 1.0f) * distance;
    scale = (1.0f - alignment) * sign;
    scale *= 10.0f;
    angular_velocity.i = scale * angular_velocity.i;
    angular_velocity.j = scale * angular_velocity.j;
    angular_velocity.k = scale * angular_velocity.k;
    real_vector3d current_angular_velocity;
    object_get_velocities(object_index, &linear_velocity, &current_angular_velocity);
    float speed_x = linear_velocity.i;
    float speed_z = linear_velocity.k;
    float speed_y = linear_velocity.j;
    float speed = __fsqrts(speed_x * speed_x + speed_y * speed_y + speed_z * speed_z);
    new_speed = (desired_speed - speed) * 0.2f + speed;
    if (new_speed > game_engine_sandbox_maximum_speed)
      new_speed = game_engine_sandbox_maximum_speed;
    normalize3d(&offset);
    offset.i *= new_speed;
    offset.j *= new_speed;
    offset.k *= new_speed;
    object_set_velocities(object_index, &offset, &angular_velocity);
  } else {
    origin.x = offset.i * 0.3f + origin.x;
    origin.y = offset.j * 0.3f + origin.y;
    origin.z = offset.k * 0.3f + origin.z;
  }
  ::sandbox_update_object_position(false, object_index, &origin, 0, 0);
}

static __forceinline s_sandbox_globals *game_engine_sandbox_rotation_globals_get()
{
    return &((s_game_engine_globals *)game_engine_globals)->sandbox;
}
// @address 0x27f768 ?rotate_object@c_sandbox_engine@@QBAXJJMMM@Z
void c_sandbox_engine::rotate_object(long player_index, long object_index, float yaw, float pitch, float roll) const
{
    real_vector3d axis1;
    real_vector3d axis2;
    real_vector3d axis3;
    real_vector3d forward;
    real_vector3d up;
    real_matrix4x3 matrix_temp;
    real_matrix4x3 matrix_120;
    real_matrix4x3 matrix_e0;
    real_matrix4x3 matrix_a0;
    manipulate_object(player_index, object_index);
    object_get_orientation(object_index, &forward, &up);
    real_vector3d *player_axis = &game_engine_sandbox_rotation_globals_get()->cursor_vector[(unsigned short)player_index];
    float zero = 0.0f;
    real_vector3d vertical = { zero, zero, 1.0f };
    cross_product3d(&vertical, player_axis, &axis1);
    normalize3d(&axis1);
    cross_product3d(&axis1, &game_engine_sandbox_rotation_globals_get()->cursor_vector[(unsigned short)player_index], &axis2);
    normalize3d(&axis2);
    axis3 = game_engine_sandbox_rotation_globals_get()->cursor_vector[(unsigned short)player_index];
    normalize3d(&axis3);
    if (!game_engine_object_is_fixed(object_index))
    {
        real_vector3d velocity;
        real_vector3d angular_velocity;
        object_get_velocities(object_index, &velocity, &angular_velocity);
        pitch = fabsf(pitch) * pitch;
        yaw = fabsf(yaw) * yaw;
        roll = fabsf(roll) * roll;
        scale_vector3d(&axis1, pitch * 5.0f, &axis1);
        scale_vector3d(&axis2, yaw * 5.0f, &axis2);
        scale_vector3d(&axis3, roll * 5.0f, &axis3);
        add_vectors3d(&axis1, &axis2, &angular_velocity);
        add_vectors3d(&angular_velocity, &axis3, &angular_velocity);
        object_set_velocities(object_index, &velocity, &angular_velocity);
        return;
    }
    float z_control = roll;
    roll = 0.1f;
    float angle1 = pitch * roll;
    float cos_angle1 = (float)cos(angle1);
    float sin_angle1 = (float)sin(angle1);
    matrix4x3_rotation_from_axis_and_angle(&matrix_e0, &axis1, sin_angle1, cos_angle1);
    float angle2 = yaw * roll;
    float cos_angle2 = (float)cos(angle2);
    float sin_angle2 = (float)sin(angle2);
    matrix4x3_rotation_from_axis_and_angle(&matrix_120, &axis2, sin_angle2, cos_angle2);
    float angle3 = z_control * roll;
    float cos_angle3 = (float)cos(angle3);
    float sin_angle3 = (float)sin(angle3);
    matrix4x3_rotation_from_axis_and_angle(&matrix_a0, &axis3, sin_angle3, cos_angle3);
    matrix4x3_multiply(&matrix_e0, &matrix_120, &matrix_temp);
    matrix4x3_multiply(&matrix_temp, &matrix_a0, &matrix_temp);
    matrix4x3_transform_vector(&matrix_temp, &forward, &forward);
    matrix4x3_transform_vector(&matrix_temp, &up, &up);
    sandbox_update_object_position(false, object_index, 0, &forward, &up);
}


static __forceinline s_sandbox_globals *game_engine_sandbox_probe_globals_get()
{
  return &game_engine_globals->sandbox;
}
static __forceinline void game_engine_sandbox_probe_unit_get_aiming_vector(long unit_index, real_vector3d *aiming)
{
  *aiming = ((unit_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(unit_index)].datum)->unit.aiming_vector;
}
// @address 0x281268 ?shoot_probe_for_player@c_sandbox_engine@@SA_NJPAJ@Z
bool c_sandbox_engine::shoot_probe_for_player(long player_index, long *hit_object_index)
{
  bool result = false;
  player_datum *player = player_get(player_index);
  collision_result collision;
  s_collision_test_flags flags = { 0x100009, 0x99d };
  real_point3d camera;
  const long &direction_index = player_index & 0xffff;
  unit_get_camera_position(player->unit_index, &camera);
  real_vector3d aiming;
  game_engine_sandbox_probe_unit_get_aiming_vector(player->unit_index, &aiming);
  real_vector3d vector;
  scale_vector3d(&aiming, ((s_game_engine_globals *)game_engine_globals)->sandbox.cursor_distance_from_camera[datum_index_to_absolute_index(player_index)], &vector);
  game_engine_sandbox_probe_globals_get()->cursor_vector[direction_index] = aiming;
  long first_ignore_object_index = game_engine_sandbox_edited_object_get(player_index);
  long second_ignore_object_index = -1;
  if (first_ignore_object_index != -1) {
    object_datum *object = object_get(first_ignore_object_index);
    s_variant_object_datum variant_object;
    if (object->map_variant_index != -1) {
      ((s_game_engine_globals *)game_engine_globals)->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
      second_ignore_object_index = variant_object.helper_object_index;
    }
  }
  if (collision_test_vector(flags, false, &camera, &vector, first_ignore_object_index, second_ignore_object_index, -1, &collision)) {
    game_engine_sandbox_probe_globals_get()->cursor_position[datum_index_to_absolute_index(player_index)] = collision.point;
    game_engine_sandbox_probe_globals_get()->cursor_normal[datum_index_to_absolute_index(player_index)] = collision.plane.normal;
    result = true;
    if (hit_object_index)
      *hit_object_index = collision.object_index;
  } else {
    point_from_line3d(&camera, &vector, 1.0f, &game_engine_sandbox_probe_globals_get()->cursor_position[datum_index_to_absolute_index(player_index)]);
    game_engine_sandbox_probe_globals_get()->cursor_normal[datum_index_to_absolute_index(player_index)] = *global_up3d;
  }
  return result;
}


static __forceinline long game_engine_sandbox_local_player_root(long object_index)
{
  long root_index = -1;
  while (object_index != -1) {
    root_index = object_index;
    object_index = (object_get(object_index))->parent_object_index;
  }
  return root_index;
}
static __forceinline float game_engine_sandbox_local_player_distance_squared(const real_point3d *a, const real_point3d *b)
{
  float dy = 0.0f;
  float dz = 0.0f;
  float dx = 0.0f;
  dx = b->x - a->x;
  dy = b->y - a->y;
  dz = b->z - a->z;
  return dx * dx + dy * dy + dz * dz;
}

// @address 0x281a98 ?update_player@c_sandbox_engine@@QBAXJ@Z
void c_sandbox_engine::update_player(long player_index) const
{
  player_datum *player = player_get(player_index);
  if (player_in_edit_mode(player_index)) {
    long object_index = -1;
    if (shoot_probe_for_player(player_index, &object_index) && object_index != -1) {
      object_datum *object = object_get(object_index);
      if (object->parent_object_index != -1) {
        long root_index = game_engine_sandbox_local_player_root(object_index);
        if (!object_is_valid_early_mover(root_index, false)) {
          object_index = root_index;
          object = object_get(object_index);
        }
      }
      bool valid = true;
      if ((unsigned short)object->map_variant_index != 0xffff) {
        s_variant_object_datum variant_object;
        s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
        globals->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
        if (object_index == variant_object.helper_object_index) {
          if (variant_object.object_index == -1) {
            valid = false;
          } else {
            object_index = variant_object.object_index;
            object = object_get(object_index);
          }
        }
        if (object->parent_object_index != -1) {
          long root_index = game_engine_sandbox_local_player_root(object_index);
          if (!object_is_valid_early_mover(root_index, false))
            valid = false;
        }
        if (valid && variant_object.definition_index != -1 && globals->runtime_map_variant.quotas[variant_object.definition_index].price_per_item < 0.0f)
          valid = false;
        if (variant_object.multiplayer_game_object_properties.shape.get() != _shape_unused && (object_get(object_index))->multiplayer_data_offset != -1)
          ((s_game_engine_globals *)globals)->sandbox.last_rendered_boundary_object_index = object_index;
      } else {
        valid = false;
      }
      if ((bool)((object->damage_flags >> _object_dead_bit) & 1))
        valid = false;
      long type = object->type;
      bool collect = type == _object_type_scenery || type == _object_type_crate || type == _object_type_vehicle || type == _object_type_weapon || type == _object_type_equipment;
      if (!collect || !valid)
        object_index = -1;
    }
    game_engine_sandbox_globals_get()->object_under_cursor[datum_index_to_absolute_index(player_index)] = object_index;
    if (player->unit_index != -1 && !sandbox_game_is_playback()) {
      unit_datum *unit = (unit_datum *)object_get(player->unit_index);
      for (long weapon = 0; weapon < 4; weapon++) {
        if (unit->unit.weapon_object_indices[weapon] != -1)
          unit_force_drop_weapon(player->unit_index, unit->unit.weapon_object_indices[weapon], false, 0);
      }
    }
  } else {
    game_engine_sandbox_globals_get()->object_under_cursor[datum_index_to_absolute_index(player_index)] = -1;
  }
  long object_index = game_engine_sandbox_edited_object_get(player_index);
  if (object_index != -1) {
    object_datum *object = object_get(object_index);
    if ((unsigned short)object->map_variant_index != 0xffff) {
      s_variant_object_datum variant_object;
      s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
      globals->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
      if (variant_object.multiplayer_game_object_properties.shape.get() != _shape_unused)
        ((s_game_engine_globals *)globals)->sandbox.last_rendered_boundary_object_index = object_index;
    }
    if (!sandbox_game_is_playback() && player->unit_index != -1) {
      s_damage_owner owner;
      damage_compute_damage_owner_from_object_index(player->unit_index, &owner);
      object_set_damage_owner(object_index, &owner, false);
    }
    if (player_is_on_local_machine(player_index) && (!sandbox_game_is_playback() || object->parent_object_index == -1)) {
      if (!game_engine_object_is_fixed(object_index)) {
        real_point3d center;
        float radius;
        object_get_bounding_sphere(object_index, &center, &radius);
        real_vector3d forward;
        real_vector3d up;
        object_get_orientation(object_index, &forward, &up);
        real_point3d target = game_engine_sandbox_edit_state_get()->cursor_position[datum_index_to_absolute_index(player_index)];
        float maximum_distance_squared = MAX(radius * radius * 9.0f, 1.0f);
        if (object_needs_soft_ceiling_check(object_index))
          scenario_soft_ceilings_pin_camera_position(&target, radius,
              game_engine_sandbox_edit_state_get()->cursor_distance_from_camera[datum_index_to_absolute_index(player_index)]);
        float distance_squared = game_engine_sandbox_local_player_distance_squared(&center, &target);
        if (distance_squared > maximum_distance_squared) {
          bool reposition = true;
          real_vector3d linear_velocity;
          real_vector3d angular_velocity;
          object_get_velocities(object_index, &linear_velocity, &angular_velocity);
          float velocity_k = linear_velocity.k;
          float velocity_j = linear_velocity.j;
          float velocity_i = linear_velocity.i;
          if (__fsqrts(velocity_i * velocity_i + velocity_j * velocity_j + velocity_k * velocity_k) > 0.2f) {
            real_vector3d direction;
            vector_from_points3d(&center, &target, &direction);
            normalize3d(&direction);
            normalize3d(&linear_velocity);
            float direction_k = direction.k;
            float direction_j = direction.j;
            float direction_i = direction.i;
            if (direction_i * linear_velocity.i + direction_j * linear_velocity.j + direction_k * linear_velocity.k > 0.6f &&
                distance_squared < g_editor_default_object_distance * g_editor_default_object_distance * 2.0f)
              reposition = false;
          }
          if (reposition && can_place_object_at(object->definition_index, &target, -1))
            sandbox_update_object_position(false, object_index, &target, &forward, &up);
        }
      }
      manipulate_object(player_index, object_index);
      if (player->player_locked_for_manipulation) {
        rotate_object(player_index, object_index, player->editor_rotation_x, player->editor_rotation_y, -player->editor_rotation_z);
        game_engine_sandbox_edit_state_get()->cursor_distance_from_camera[datum_index_to_absolute_index(player_index)] += player->editor_distance * 0.3f;
        game_engine_sandbox_edit_state_get()->cursor_distance_from_camera[datum_index_to_absolute_index(player_index)] = PIN(
            game_engine_sandbox_edit_state_get()->cursor_distance_from_camera[datum_index_to_absolute_index(player_index)],
                2.0f, 10.0f);
        game_engine_sandbox_globals_get()->rotating_object[datum_index_to_absolute_index(player_index)] = true;
      } else if (game_engine_sandbox_globals_get()->rotating_object[datum_index_to_absolute_index(player_index)]) {
        snapshot_object_position(true, object_index);
        game_engine_sandbox_globals_get()->rotating_object[datum_index_to_absolute_index(player_index)] = false;
      }
    }
  }
  if (player_in_edit_mode(player_index) && local_effect_definition_index != -1) {
    real_point3d point = game_engine_sandbox_edit_state_get()->cursor_position[datum_index_to_absolute_index(player_index)];
    real_vector3d normal;
    negate_vector3d(&game_engine_sandbox_probe_globals_get()->cursor_vector[datum_index_to_absolute_index(player_index)], &normal);
    point_from_line3d(&point, &normal, 0.1f, &point);
    normalize3d(&normal);
    effect_new_from_point_vector(local_effect_definition_index, &point, global_up3d, &normal, _match_all_markers, _effect_deterministic, 0, 0);
  }
  if (sandbox_game_is_playback() && player_in_edit_mode(player_index) && player_is_on_local_machine(player_index)) {
    s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
    if (!globals->runtime_map_variant.m_showing_helpers)
      map_variant_show_helpers(&globals->runtime_map_variant, true);
  }
  if (!sandbox_game_is_playback())
    update_tracked_objects();
}
