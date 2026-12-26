#ifndef CACHE_SECURITY_FUNCTIONS_H
#define CACHE_SECURITY_FUNCTIONS_H

enum e_secure_memory_region
{
    _secure_memory_region_cache_files = 0,
    _secure_memory_region_signature_manifest,
    k_secure_memory_region_count
};

// Functions defined in tu/blamlibxbox/security_functions.cpp that other units call.

struct s_network_http_request_hash;
struct _XHASH_STATE;

bool security_calculate_hash(const char *buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash *hash);
extern "C" void security_get_working_memory(long region, const void **out_working_memory, unsigned long *out_working_memory_size);
extern "C" void *security_get_module_handle(const char *module_name);
extern "C" bool security_incremental_hash_begin(_XHASH_STATE *state, int size, bool salted);

#endif // CACHE_SECURITY_FUNCTIONS_H
