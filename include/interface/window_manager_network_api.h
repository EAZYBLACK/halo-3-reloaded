#ifndef INTERFACE_WINDOW_MANAGER_NETWORK_API_H
#define INTERFACE_WINDOW_MANAGER_NETWORK_API_H

class c_window_manager;
enum e_controller_index;

extern "C" bool window_manager_non_dead_cam_ui_active_for_game_player_controller(c_window_manager *window_manager, e_controller_index controller_index);

#endif // INTERFACE_WINDOW_MANAGER_NETWORK_API_H
