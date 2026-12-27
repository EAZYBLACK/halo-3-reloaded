#ifndef GAME_GAME_ENGINE_INFECTION_SERVICES_H
#define GAME_GAME_ENGINE_INFECTION_SERVICES_H

class c_game_engine_ctf_variant;
struct s_game_engine_ctf_variant_definition;
extern "C" void game_engine_base_variant_set(c_game_engine_ctf_variant *variant,
    const s_game_engine_ctf_variant_definition *definition, bool force);

#endif
