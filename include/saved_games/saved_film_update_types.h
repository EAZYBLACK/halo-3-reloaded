#ifndef SAVED_GAMES_SAVED_FILM_UPDATE_TYPES_H
#define SAVED_GAMES_SAVED_FILM_UPDATE_TYPES_H

#include "memory/data_types.h"

// values of s_saved_film_update::update_type
enum e_saved_film_update_type
{
    k_saved_film_update_type_none = -1,
    _saved_film_update_type_simulation_update,
    _saved_film_update_type_gamestate,
    k_saved_film_update_type_count
};

struct s_saved_film_update { long update_type; long update_size; };

#endif // SAVED_GAMES_SAVED_FILM_UPDATE_TYPES_H
