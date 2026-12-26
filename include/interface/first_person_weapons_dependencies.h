#include "effects/decal_message_queue_tls.h"
#ifndef FIRST_PERSON_WEAPONS_DEPENDENCIES_H
#define FIRST_PERSON_WEAPONS_DEPENDENCIES_H
#include "game/player_control_globals.h"
#include "interface/interface_globals.h"
#include "camera/saved_film_director_storage.h"
#include "render/object_render_message_queue_tls.h"
#include "units/biped_globals.h"

struct first_person_weapon;
struct s_director_globals;
#include "game/game_time_types.h"
struct s_player_control_globals;

struct real_matrix4x3;
extern "C" void render_model_apply_two_bone_ik(long hand_render_model_index, long hand_node_index, real_matrix4x3 *hand_marker_matrix,
                             real_matrix4x3 *grip_marker_matrix, float scale, long node_matrices_count, real_matrix4x3 *unit_nodes);

#endif // FIRST_PERSON_WEAPONS_DEPENDENCIES_H
