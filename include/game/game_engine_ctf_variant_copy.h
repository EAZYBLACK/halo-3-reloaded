#ifndef GAME_GAME_ENGINE_CTF_VARIANT_COPY_H
#define GAME_GAME_ENGINE_CTF_VARIANT_COPY_H

// Copies a capture the flag variant from source to destination.
// Keep that accepted two-register call signature.
extern "C" void game_engine_ctf_variant_copy(void *destination, const void *source);

#endif // GAME_GAME_ENGINE_CTF_VARIANT_COPY_H
