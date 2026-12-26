// @address 0x8e62f8 ?g_camera_globals@@3Us_camera_globals@@A
// blamlibxbox/game_director.obj: from the records 0x9a3c8 0x12a728 0x12ac48 0x201b88 0x201c60 0x201e60 0x2020d8 0x202280 0x293668
// @flags /TP /O2 /Oc
#include "simulation/simulation_queue_player_event_data_types.h"
#include "camera/camera_globals.h"
#include "memory/data_types.h"
#include "units/unit_definitions.h"
#include "input/input_abstraction.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"
#include "items/weapon_definitions.h"
#include "shell/shell.h"
#include "game/game_options.h"
#include "game/game_globals_storage.h"
#include "interface/gui_widget.h"
#include "interface/user_interface_messages.h"
#include "game/game.h"
#include "game/players.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "motor/mover.h"
#include "camera/director.h"
#include "camera/game_director.h"
#include "interface/user_interface_controller.h"
#include "camera/observer_director.h"
#include "objects/object_datum.h"
#include "camera/camera.h"
#include "interface/controller_types.h"
#include "interface/c_window_manager.h"
#include "simulation/simulation_queue_player_event_types.h"
#include "cache/cache_files.h"
#include "simulation/simulation_queue_global_events.h"
#include "interface/c_deletable.h"
#include "input/input_abstraction_types.h"
class c_message;
class c_gui_list_widget;
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_widget_hierarchy.h"

#include <string.h>
#include <new>
#include "interface/gui_screens/director/gui_screen_observer_camera_list.h"
#include "camera/camera_mode_types.h"
#include "objects/object_reference_types.h"
#include "math/matrix_math.h"
#include "cseries/cseries.h"
#include "camera/orbiting_camera.h"
#include "camera/game_director_internals.h"
#include "memory/datum_index.h"
enum e_director_perspective;
// @address 0xaa1a0 ?director_game_desired_perspective@@YA?AW4e_director_perspective@@JPAW4e_seat_state@@@Z
// @address 0x13abb8 try_and_get_camera_list_screen_for_window
// @address 0x2122d0 ?player_set_desired_respawn_player@@YAXJJ@Z


#include "objects/object_header.h"
#include "units/unit_types.h"
#include "tag_files/tag_groups.h"
#include "animations/animation_manager.h"
#include "game/player_mapping_types.h"
#include "motor/motor_animation_state.h"
#include "interface/user_interface_window_manager.h"
#include "camera/saved_film_director_storage.h"
#include "units/unit_seat_flags.h"
#include "game/game_simulation_types.h"
// @address 0x120205c g_director_camera_scripted
enum { k_scoreboard_multiplayer_animation = 30, k_scoreboard_cooperative_animation = 31 };

__forceinline bool weapon_uses_3rd_person_camera(long weapon_index)
{
    weapon_definition *d = (weapon_definition *)tag_get(0, object_get(weapon_index)->definition_index);
    return (bool)((d->flags >> _weapon_uses_third_person_camera_bit) & 1);
}






// match: 0xaa1a0: seat_state stores keep global_tag_instances in r11; removal emits an extra lwz reload of it
enum e_director_perspective director_game_desired_perspective(long unit_index, enum e_seat_state * __restrict seat_state) {
 long perspective=_director_perspective_first_person;
 *((long *)seat_state)=_not_in_seat;
 if(unit_index!=-1) {
  unit_datum *unit=(unit_datum *)object_get(unit_index);
  if(unit->object.parent_object_index!=-1) {
   object_datum *parent=object_get(unit->object.parent_object_index);
   long animation_state=motor_animation_get_state(unit_index);
   bool special_seat=false;
   if(((1<<parent->type)&_object_mask_unit) && unit->unit.parent_seat_index!=-1) {
    unit_definition *definition=(unit_definition *)tag_get(0, parent->definition_index);
    unit_seat *s=&definition->seats[unit->unit.parent_seat_index];
    special_seat=(bool)((s->flags>>_unit_seat_third_person_on_enter_bit)&1);
    if((bool)((s->flags>>_unit_seat_has_third_person_camera_bit)&1)) perspective=_director_perspective_third_person;
   }
   if(special_seat && mover_is_in_entering_state(unit_index)) *((long *)seat_state)=_entering_seat;
   else if(special_seat && (animation_state==_string_id_global__exit || animation_state==_string_id_global__exit_and_detach)) *((long *)seat_state)=_exiting_seat;
   else *((long *)seat_state)=_seat_idle;
  }
  short slot=((unit_datum *)object_get(unit_index))->unit.current_weapon_index;
  long weapon=-1;
  if(slot!=-1) weapon=((unit_datum *)object_get(unit_index))->unit.weapon_object_indices[slot];
  if(weapon!=-1 && weapon_uses_3rd_person_camera(weapon)) *((long *)seat_state)=_support_weapon_seat;
 }
 if(*((long *)seat_state)==_entering_seat || *((long *)seat_state)==_exiting_seat || *((long *)seat_state)==_support_weapon_seat) perspective=_director_perspective_third_person;
 return (e_director_perspective)perspective;
}

extern "C" {
c_gui_screen_widget *try_and_get_camera_list_screen_for_window(e_window_index window_index)
{
    c_gui_screen_widget *screen = g_window_manager.get_screen_by_name(window_index, _string_id_gui__observer_camera_list_screen);
    if (!screen)
        screen = g_window_manager.get_screen_by_name(window_index, _string_id_gui__observer_camera_list_splitscreen);
    return screen;
}
}

static __forceinline bool game_director_is_multiplayer() { return tls_game_globals()->options.game_mode==_game_mode_multiplayer; }
static __forceinline bool game_director_is_networked()
{
    bool result = false;
    switch (tls_game_globals()->options.game_simulation)
    {
    case _game_simulation_distributed_client:
    case _game_simulation_distributed_server:
        result = true;
        break;
    }
    return result;
}
static __forceinline bool game_director_is_predicted()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}
void player_set_desired_respawn_player(long player_index, long target_index) {
 if(game_director_is_multiplayer() && !game_is_playback() && game_director_is_networked()) {
  if(game_director_is_predicted()) ::simulation_request_player_respawn_target(player_index, target_index);
  else {
   s_simulation_queue_player_event_data data;
   data.active_in_game = false;
   memset(&data.respawn_target_absolute_player_index, 0, sizeof(data.respawn_target_absolute_player_index));
   if (target_index != -1)
       data.respawn_target_absolute_player_index = datum_index_to_absolute_index(target_index);
   else
       data.respawn_target_absolute_player_index = -1;
   simulation_queue_player_event_insert(_simulation_queue_player_event_respawn_target,player_index,&data);
  }
 }
}

// @address 0x2125a8 director_player_switch_gui_update
extern "C" void director_player_switch_gui_update(c_director *director)
{
    long user_index = director->m_user_index;
    long controller_index = controller_index_from_user_index(user_index);
    if (controller_index == -1)
        return;
    c_gui_screen_widget *screen = try_and_get_camera_list_screen_for_window(
        (e_window_index)controller_globals().in_use_controller_game_window_indices[controller_index]);
    if (!screen || screen->m_suppress_focus)
        return;
    c_gui_widget *focused_widget = screen->m_current_focused_widget;
    if (!focused_widget || focused_widget->get_type() != _gui_list_item)
        return;
    c_gui_data *datasource = 0;
    for (long index = 0; index < screen->m_datasource_count; index++)
    {
        if (screen->m_datasource[index]->get_name() == _string_id_gui__camera_list_datasource)
        {
            datasource = screen->m_datasource[index];
            break;
        }
    }
    bool already_focused = false;
    long player_query_result[2] = { -1, 2 };
    if (datasource->get_element(focused_widget->get_element_handle(), player_query_result, sizeof(player_query_result)))
    {
        long current_player;
        if (director->get_camera()->get_type() == _camera_mode_authored)
        {
            current_player = -1;
            if (user_index != -1)
                current_player = tls_player_mapping_globals()->output_user_player_mapping[user_index];
        }
        else
            current_player = director->m_watched_player_index;
        if (player_query_result[1] == 2 && player_query_result[0] == current_player)
            already_focused = true;
    }
    if (already_focused)
        return;
    bool focus_updated = false;
    long element_handle = datasource->get_first_element_handle();
    while (element_handle != -1)
    {
        if (focus_updated)
            return;
        datasource->get_element(element_handle, player_query_result, sizeof(player_query_result));
        long wanted_player;
        if (director->get_camera()->get_type() == _camera_mode_authored)
            wanted_player = player_index_from_user_index(user_index);
        else
            wanted_player = director->m_watched_player_index;
        if (player_query_result[1] == 2 && player_query_result[0] != -1 && player_query_result[0] == wanted_player)
        {
            focused_widget->get_parent_screen()->transfer_focus_to_list(
                gui_widget_get_parent_list(focused_widget), element_handle, false, false);
            focus_updated = true;
        }
        element_handle = datasource->get_next_element_handle(element_handle);
    }
}

// @address 0x2129c8 director_player_switch_gui_button_pressed
extern "C" void director_player_switch_gui_button_pressed(c_director *director)
{
    long controller_index = controller_index_from_user_index(director->m_user_index);
    if (controller_index == -1)
        return;
    e_window_index window_index = (e_window_index)controller_globals().in_use_controller_game_window_indices[controller_index];
    c_gui_screen_widget *screen = try_and_get_camera_list_screen_for_window(window_index);
    if (!screen || game_is_playback())
        return;
    gui_widget_set_use_alternate_ambient_state(screen, true);
    screen->start_animation_at_time((e_animation_state)k_scoreboard_multiplayer_animation, -1, true);
}

// 0x2020d8
// @address 0x212820 director_player_switch_gui_create_or_update
extern "C" void director_player_switch_gui_create_or_update(c_director *director)
{
    if (tls_game_globals()->options.game_mode != _game_mode_multiplayer && tls_game_globals()->game_lost != 0) {
        director->player_switch_gui_destroy();
        return;
    }
    long user_index = director->m_user_index;
    long controller_index = controller_index_from_user_index(user_index);
    if (controller_index == -1)
        return;
    int screen_slot = controller_globals().in_use_controller_game_window_indices[controller_index];
    c_gui_screen_widget *screen = try_and_get_camera_list_screen_for_window((e_window_index)screen_slot);
    if (!screen) {
        long list_name;
        if (players_get_active_user_count() > 1)
            list_name = _string_id_gui__observer_camera_list_splitscreen;
        else
            list_name = _string_id_gui__observer_camera_list_screen;
        long controller = controller_index_from_user_index(user_index);
        if (controller != -1) {
#ifdef HALO3_64BIT
            void *memory = ::user_interface_malloc_tracked(sizeof(c_load_game_camera_list_screen_message), (char const *)(0), 0);
#else
            void *memory = ::user_interface_malloc_tracked(64, (char const *)(0), 0);
#endif
            if (memory) {
                c_load_game_camera_list_screen_message *message = new (memory) c_load_game_camera_list_screen_message(
                    list_name, (e_controller_index)controller,
                    (e_window_index)controller_globals().in_use_controller_game_window_indices[controller], _string_id_gui__bottom_most, user_index);
                ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
            }
        }
        director->m_player_switch_gui_activated = 0;
        return;
    }
    if (director->m_player_switch_gui_activated == 0) {
        bool done = false;
        long controller2 = controller_index_from_user_index(user_index);
        if (controller2 != -1) {
            int screen2_slot = controller_globals().in_use_controller_game_window_indices[controller2];
            c_gui_screen_widget *screen2 = try_and_get_camera_list_screen_for_window((e_window_index)screen2_slot);
            if (screen2) {
                long animation;
                if (game_is_playback()) {
                    gui_widget_set_use_alternate_ambient_state(screen2, 0);
                    animation = k_scoreboard_cooperative_animation;
                } else {
                    gui_widget_set_use_alternate_ambient_state(screen2, 1);
                    animation = k_scoreboard_multiplayer_animation;
                }
                screen2->start_animation_at_time((e_animation_state)animation, 0, true);
                done = true;
            }
        }
        director->m_player_switch_gui_activated = done;
    } else {
        director_player_switch_gui_update(director);
    }
}


// @address 0x2123a8 director_player_switch_update
extern "C" unsigned char director_player_switch_update(c_director *director)
{
    long user_index = director->m_user_index;
    long controller = controller_index_from_user_index(user_index);
    bool result = false;
    if (controller != -1)
    {
        long selected_player = director->m_watched_player_index;
        long local_player = -1;
        if (!game_is_playback())
        {
            long player = -1;
            if (user_index != -1)
                player = tls_player_mapping_globals()->input_user_player_mapping[user_index];
            local_player = player;
        }
        if (!camera_input_inhibited((e_controller_index)controller))
        {
            bool same_team = true;
            s_game_input_state *input_state = &input_abstraction_globals.input_state[controller];
            if (game_is_playback())
                same_team = false;
            if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up].down_frames() == 1)
            {
                selected_player = c_director::player_get_next_player_with_a_unit(-1,
                    selected_player, local_player, -1, same_team, false, true, 0);
                director_player_switch_gui_button_pressed(director);
            }
            else if (input_state->abstract_gamepad_buttons[_gamepad_binary_button_dpad_down].down_frames() == 1)
            {
                selected_player = c_director::player_get_next_player_with_a_unit(-1,
                    selected_player, local_player, 1, same_team, false, true, 0);
                director_player_switch_gui_button_pressed(director);
            }
        }
        if (selected_player != -1 && selected_player != director->m_watched_player_index)
        {
            player_datum *player_entry = &((player_datum *)tls_player_data()->data)[datum_index_to_absolute_index(selected_player)];
            long unit_index = player_entry->unit_index != -1 ? player_entry->unit_index : player_entry->dead_unit_index;
            director_set_watched_player(director, selected_player);
            if (unit_index != -1)
            {
                c_camera *camera = director->get_camera();
                object_header_datum *object_data = ((object_header_datum *)tls_object_header_data()->data);
                long root;
                long parent = unit_index;
                do
                {
                    root = parent;
                    parent = object_data[datum_index_to_absolute_index(root)].datum->parent_object_index;
                } while (parent != -1);
                camera->set_target(root);
                camera->m_move_instant_ticks = 5;
                camera->m_base_camera_flags.set(c_camera::_move_instantly, true);
            }
            if (local_player != -1 && selected_player != local_player && player_entry->unit_index != -1)
                player_set_desired_respawn_player(local_player, selected_player);
            result = true;
        }
    }
    return result;
}




// Facing follows the player's look override; a user with no player is held.
// @address 0x2a4ac0 ?inhibits_facing@c_game_director@@UBA_NXZ
bool c_game_director::inhibits_facing() const
{
    bool result = true;
    long user_index = m_user_index;
    if (user_index != -1) {
        long player_index = tls_player_mapping_globals()->output_user_player_mapping[user_index];
        if (player_index != -1)
            result = ((player_datum *)tls_player_data()->data)[datum_index_to_absolute_index(player_index)].player_locked_for_manipulation;
    }
    return result;
}

// @address 0x13a698 ?update@c_game_director@@UAAXM@Z
void c_game_director::update(float dt)
{
    long user_index = this->m_user_index;
    long player_index = -1;
    if (user_index != -1)
        player_index = tls_player_mapping_globals()->output_user_player_mapping[user_index];
    long unit_index = -1;
    if (user_index != -1)
        unit_index = tls_player_mapping_globals()->output_user_unit_mapping[user_index];

    if (player_index != -1)
        game_engine_is_player_in_edit_mode(player_index, 0, 0);

    if (!*g_director_camera_scripted && tls_game_globals()->options.game_mode != _game_mode_ui_shell)
    {

        if (unit_index == -1)
        {
            unit_index = get_camera()->get_target();
            c_camera *camera = get_camera();
            bool dead = false;
            if (unit_index != -1)
            {
                s_location target_location;
                object_get_location(unit_index, &target_location);
                if ((unsigned char)target_location.cluster_reference.bsp_index == 255)
                    dead = true;
            }
            if (unit_index == -1 || dead)
            {
                long new_target;
                player_get_next_player_with_a_unit(player_index, -1, -1, 1, 1, 1, 0, &new_target);
                camera->set_target(new_target);
                unit_index = new_target;
                camera->m_move_instant_ticks = 5;
                camera->m_base_camera_flags.set(c_camera::_move_instantly, true);
            }
            if (unit_index != -1 &&
                ((1 << ((object_header_datum *)tls_object_header_data()->data)[
                    datum_index_to_absolute_index(unit_index)].type) & _object_mask_unit) != 0)
            {
                e_camera_mode mode;
                if (
                    ((unit_datum *)((object_header_datum *)tls_object_header_data()->data)[
                        datum_index_to_absolute_index(unit_index)].datum)->unit.time_of_death != -1)
                    mode = (e_camera_mode)game_director_get_dead_desired_camera_mode(unit_index, user_index);
                else
                    mode = _camera_mode_orbiting;
                if (set_camera_mode((e_camera_mode)mode, 0.0f))
                {
                    if (mode != _camera_mode_orbiting)
                    {
                        camera->set_target(unit_index);
                        camera->set_forward(&get_last_observer_command()->forward);
                    }
                    else
                    {
                        camera->set_target(unit_index);
                        camera->set_forward(&get_last_observer_command()->forward);
                        ((c_orbiting_camera *)camera)->set_distance(get_last_observer_command()->focus_distance);
                    }
                }
            }
            else
            {
                set_camera_mode(_camera_mode_dead, 0.0f);
            }
            director_player_switch_update(this);
            director_player_switch_gui_create_or_update(this);
        }
        else
        {
            e_seat_state seat_state;
            enum e_director_perspective perspective = director_game_desired_perspective(unit_index, &seat_state);
            bool changed = false;
            director_set_watched_player(this, player_index);
            c_camera *camera = get_camera();
            if (get_camera()->get_target() != unit_index)
            {
                camera->set_target(unit_index);
                changed = true;
            }
            if (perspective == _director_perspective_first_person)
                set_camera_mode(_camera_mode_first_person, changed ? 0.0f : g_camera_globals.game_director_exit_vehicle_transition_time);
            else
                set_camera_mode(_camera_mode_following, changed ? 0.0f : g_camera_globals.game_director_enter_vehicle_transition_time);
            player_switch_gui_destroy();
        }

    }
    c_director::update(dt);
}
