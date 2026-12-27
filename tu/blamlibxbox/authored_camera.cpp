// blamlibxbox/authored_camera.obj: from the records 0x297e30 0x297e78 0x2980f0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "math/matrix_math_types.h"
#include "camera/camera_globals.h"
#include "math/real_math.h"
#include "cseries/cseries.h"
#include "memory/tls_globals.h"
#include "game/players.h"
#include "game/player_types.h"
#include "camera/observer.h"
#include "camera/authored_camera.h"
// @address 0x781494 ?k_default_horizontal_field_of_view@@3MA
#include "game/director_perspective_types.h"






#include "camera/camera_mode_types.h"
#include "camera/observer_command.h"
#include "camera/camera_types.h"
#include "saved_games/saved_film_timer_globals.h"
// @address 0x96ce0 ?get_target@c_camera@@UBAJXZ
// @address 0x970410 saved_film_manager_globals

// @address 0x8e62f8 ?g_camera_globals@@3Us_camera_globals@@A
#if !defined(_XBOX) || defined(__clang__)
s_camera_globals g_camera_globals;
#endif

// @address 0x2a9288 ?get_perspective@c_authored_camera@@UBA?AW4e_director_perspective@@XZ
e_director_perspective c_authored_camera::get_perspective() const
{
    return m_last_update_first_person ? _director_perspective_first_person : _director_perspective_neutral;
}


static __forceinline float authored_camera_suggested_field_of_view()
{
    return k_default_horizontal_field_of_view;
}

static __forceinline player_datum *authored_camera_player_try_and_get_absolute(long absolute_index)
{
    player_datum *result = 0;
    if (absolute_index != -1)
    {
        s_data_array *array = tls_player_data();
        if (absolute_index >= 0 && absolute_index < array->count)
        {
            player_datum *player = (player_datum *)(array->data + absolute_index * array->size);
            if (player->identifier != 0)
                result = player;
        }
    }
    return result;
}

static __forceinline long authored_camera_player_index_from_absolute(long absolute_index)
{
    s_data_array *array = tls_player_data();
    const player_datum *player = (const player_datum *)(array->data + array->size * absolute_index);
    return ((unsigned long)player->identifier << 16) | absolute_index;
}

// @address 0x2a92d0 ?update@c_authored_camera@@UAAXJMPAUs_observer_command@@@Z
void c_authored_camera::update(long user_index, float elapsed_time, s_observer_command *command)
{
    bool sub_camera_active = false;
    bool sub_camera_following = false;
    if (TEST_BIT(saved_film_manager_globals.valid_camera_mask, 0))
    {
        s_simulation_camera_update metadata = saved_film_manager_globals.camera_updates;
        long unit_index = -1;
        if (saved_film_manager_globals.camera_updates.camera_type != _simulation_update_camera_none)
        {
            long absolute_player_index = saved_film_manager_globals.camera_updates.target_absolute_player_index;
            player_datum *player = authored_camera_player_try_and_get_absolute(absolute_player_index);
            if (player && !TEST_BIT(player->flags, _player_left_game_bit))
            {
                player_mapping_attach_output_user(user_index, authored_camera_player_index_from_absolute(absolute_player_index));
                unit_index = player->unit_index;
            }
        }
        if (metadata.camera_type == _simulation_update_camera_first_person)
        {
            m_first_person_camera.set_target(unit_index);
            m_first_person_camera.update(user_index, elapsed_time, command);
            sub_camera_active = true;
        }
        else if (metadata.camera_type == _simulation_update_camera_third_person_or_flying)
        {
            m_target_object_index = unit_index;
            m_position = metadata.position;
            m_forward = metadata.forward;
            command->focus_position = m_position;
            command->forward = m_forward;
            generate_up_vector3d(&command->forward, &command->up);
            bool following = metadata.zoomed;
            float field_of_view;
            if (following)
                field_of_view = g_camera_globals.flying_camera_zoomed_field_of_view * 0.017453292f;
            else
                field_of_view = authored_camera_suggested_field_of_view();
            command->horizontal_field_of_view = field_of_view;
            if (m_last_zoomed != following)
            {
                command->parameter_timers[_observer_field_of_view] = g_camera_globals.flying_camera_zoom_transition_time;
                command->parameter_flags[_observer_field_of_view] = FLAG(_observer_time_valid_bit);
            }
            command->timer = (unit_index == -1) ? 0.033333335f : 0.0f;
            sub_camera_following = following;
            command->flags = (FLAG(_observer_command_valid_bit) | FLAG(_observer_command_can_modify_fov_bit));
        }
    }
    m_last_update_first_person = sub_camera_active;
    m_last_zoomed = sub_camera_following;
}



// @address 0x2a9548 authored_camera_handle_deleted_object
void authored_camera_handle_deleted_object(c_authored_camera *camera, long object_index)
{
    if (camera->m_first_person_camera.get_target() == object_index)
    {
        camera->m_first_person_camera.set_target(-1);
    }
    if (camera->m_target_object_index == object_index)
    {
        camera->m_target_object_index = -1;
    }
}
