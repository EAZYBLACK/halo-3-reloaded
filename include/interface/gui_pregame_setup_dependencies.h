#ifndef GUI_PREGAME_SETUP_DEPENDENCIES_H
#define GUI_PREGAME_SETUP_DEPENDENCIES_H

struct s_data_array;
#include "main/levels.h"
struct s_user_interface_session_privacy_request;
extern "C" unsigned char user_interface_global_string_get(int handle, unsigned short *text);
extern "C" short levels_get_campaign_level_index(long campaign_id, long map_id);
extern "C" long levels_get_default_multiplayer_map_id(void);
extern "C" char *levels_get_path(long campaign_id, long map_id, char *path, long maximum_characters);
extern "C" bool user_interface_squad_set_multiplayer_map(s_user_interface_session_privacy_request *variant);
extern "C" bool user_interface_squad_set_film_internal(void *description, bool needs_verification);
extern "C" bool user_interface_create_new_squad(int session_class);
extern "C" unsigned char map_variant_is_equal_to(const void *first, const void *second);

#endif // GUI_PREGAME_SETUP_DEPENDENCIES_H
