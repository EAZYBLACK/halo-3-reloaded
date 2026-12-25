#ifndef SAVED_GAMES_GAME_STATE_H
#define SAVED_GAMES_GAME_STATE_H

#include "shell/shell.h"
#include "saved_games/game_state_lock.h"
#include "saved_games/game_state_procs_types.h"

// Functions defined in tu/blamlibxbox/game_state.cpp.

class c_restricted_memory;

// Game-state proc listener of the async save buffer (slot 3, vtable 0x3cb88).
class c_game_state_saving_optional_cache_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

// Game-state proc listener of the slot load buffer (slot 4, vtable 0x3cb94).
class c_game_state_loading_optional_cache_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

// Game-state proc listener of the compressed game-state buffer (slot 5, vtable 0x3ae74).
class c_game_state_compressor_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *out_memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

class c_game_state_compressor
{
};
bool runtime_data_decompress(const void *compressed_buffer, unsigned long compressed_size, void *decompressed_buffer, unsigned long *decompressed_size,
    long maximum_decompressed_size, long scratch_size, void *scratch_buffer);
struct game_state_header;

void game_state_save();
void game_state_prepare_for_revert();
void game_state_set_revert_time(long revert_time);
bool game_state_header_matches(const game_state_header *current_header, game_state_header *file_header);
void game_state_shell_dispose(void);
void game_state_revert(unsigned long flags);
void game_state_shell_initialize(void);
extern "C" void game_state_save_core(const char *name);
extern "C" bool game_state_security_verify_signature_internal(game_state_header *optional_base_address, bool allow_insecure_signature);
extern "C" void game_state_call_before_load_procs(int game_state_proc_flags);
extern "C" unsigned char game_state_header_prepare_to_load(game_state_header *header, bool allow_networking, bool allow_change_maps, bool *out_changed_maps);

extern "C" void game_state_shell_gobble_first_physical_allocation(void);
extern "C" bool game_state_header_valid_for_saving(const game_state_header *header);
bool game_state_header_valid(game_state_header *header);
extern "C" void game_state_security_write_signature(unsigned char insecure, void *optional_base_address);
extern "C" bool game_state_header_matches_current_network_session_settings(const game_state_header *header);
extern "C" int game_state_compute_hash_async(void);
extern "C" void game_state_reset_async_state(void);
extern "C" void game_state_handle_null_callback(void);
extern "C" void game_state_update_async_save(void *);
extern "C" void game_state_wait_for_async_save(void *buffer);
extern "C" void game_state_write_to_file(int p0);
extern "C" bool game_state_read_from_file(long index, unsigned long flags);
extern "C" void saved_film_manager_notify_gamestate_decompression_after_load_procs(void);

struct game_options;

bool game_state_read_game_options_from_persistent_storage_blocking(e_controller_index controller_index, game_options *options);
void game_state_try_and_load_from_persistent_storage(e_controller_index controller_index);


// Shared declarations used by game_state.cpp.
struct s_game_state_memory_mapping;
class c_restricted_memory_callbacks;
extern "C" s_game_state_memory_mapping g_game_state_async_file_state;
extern c_game_state_saving_optional_cache_callback g_game_state_saving_optional_cache_callback;
extern c_game_state_loading_optional_cache_callback g_game_state_loading_optional_cache_callback;
struct s_game_state_proc_globals;

extern "C" s_game_state_proc_globals g_game_state_proc_globals;
extern "C" void (*before_load_procs[5])(long);
extern "C" c_game_state_compressor_callback g_game_state_compressor_optional_cache_callback;

class c_synchronized_long;
class c_restricted_section;
extern c_restricted_section g_restricted_section[];

void game_state_initialize();
void game_state_dispose();
void game_state_initialize_for_new_map();
void game_state_dispose_from_old_map();
void game_state_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
void game_state_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
struct s_game_non_bsp_zone_set;
void game_state_initialize_for_new_designer_zone_set(const s_game_non_bsp_zone_set *new_zone_set);
void game_state_dispose_from_old_designer_zone_set(const s_game_non_bsp_zone_set *old_zone_set);

#endif // SAVED_GAMES_GAME_STATE_H
