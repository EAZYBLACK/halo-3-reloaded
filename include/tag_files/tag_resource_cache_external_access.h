#ifndef TAG_FILES_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_H
#define TAG_FILES_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_H

// Functions defined in tu/blamlibxbox/tag_resource_cache_external_access.cpp.



#include "cache/tag_resource_cache_file_datum_handler.h"
class c_tag_resource_cache_new;
class c_io_result;

extern "C" void tag_resource_cache_new_prepare_page_for_delete(c_tag_resource_cache_new *self, long page_handle);
extern "C" void tag_resource_cache_new_prepare_page_for_move(c_tag_resource_cache_new *self, long page_handle);
extern "C" void tag_resource_cache_new_gobble_up_memory(c_tag_resource_cache_new *cache);
extern "C" void tag_resource_cache_new_load_required_data_blocking_internal(c_tag_resource_cache_new *cache, long try_to_load_optional_data, bool load_pending_data,
    c_io_result *out_io_result);
extern "C" void tag_resource_cache_new_idle(c_tag_resource_cache_new *cache);

struct c_tag_index_hash_table;
struct c_tag_resource_cache_prediction_table;
struct s_tag_resource_cache_external_access_bit_iterator;
struct s_tag_resource_cache_external_access_bit_source;
struct c_tag_resource_cache_dynamic_predictor;
class c_tag_resource_cache_controller;

extern "C" unsigned char tag_resource_cache_find_next_mismatch(s_tag_resource_cache_external_access_bit_iterator *iterator,
    s_tag_resource_cache_external_access_bit_source *source,
    long *bit_index);
extern "C" long tag_resource_cache_dynamic_predictor_find_or_create_prediction_molecule(c_tag_resource_cache_dynamic_predictor *state, long index_a, long index_b, long index_c);
extern "C" bool tag_index_hash_table_find_tag_entry(c_tag_index_hash_table *table, int tag_index, int *out_user_data);
extern "C" void tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum(c_tag_resource_cache_dynamic_predictor *table, long first_quantum_index, unsigned short *in_out_quantum_count, long external_resource_handle, long lod);
extern "C" long tag_index_hash_table_add_entry(c_tag_index_hash_table *table, long key, long key1, long key2);
extern "C" long tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_atom(c_tag_resource_cache_dynamic_predictor *state, long first_atom_index, unsigned short *in_out_atom_count, long prediction_atom);
extern "C" void tag_resource_cache_dynamic_predictor_end_prediction_molecule(c_tag_resource_cache_dynamic_predictor *state, long prediction_molecule_handle);
extern "C" long tag_resource_cache_dynamic_predictor_find_identical_atomic_prediction_group(c_tag_resource_cache_dynamic_predictor *state, long prediction_atom_handle);
extern "C" void tag_resource_cache_new_allocate_necessary_space(c_tag_resource_cache_new *cache, bool try_to_load_optional_data);
extern "C" void tag_resource_cache_dynamic_predictor_add_tag(c_tag_resource_cache_dynamic_predictor *state, long prediction_molecule, long tag_index);
struct s_bit_vector;

#ifdef HALO3_64BIT
extern "C" unsigned char tag_resource_cache_prediction_table_predict_from_molecule(c_tag_resource_cache_prediction_table *ranges, long prediction_molecule_handle, s_bit_vector out_predicted_atoms, s_bit_vector out_predicted_resources);
#else
extern "C" unsigned char tag_resource_cache_prediction_table_predict_from_molecule(c_tag_resource_cache_prediction_table *ranges, long index, __int64 first, __int64 second);
#endif

extern "C" void tag_resource_cache_prediction_table_predict_from_atom(c_tag_resource_cache_prediction_table *object, int prediction_atom, s_bit_vector out_predicted_resources);
struct c_prediction_molecule_hash_table;
class c_tag_resource_runtime_listener;
class c_tag_resource_cache_file_reader;
class c_tag_resource_cache_file_datum_handler;
class c_tag_resource_cache_file_location_handler;
class c_tag_resource_page_range_allocator;
class c_allocation_base;
extern "C" inline long prediction_molecule_hash_table_find_entry(c_prediction_molecule_hash_table *table, long first, long second, long third);
extern "C" inline long prediction_molecule_hash_table_add_entry(c_prediction_molecule_hash_table *table, long first, long second, long third);

class c_tag_resource_page_table;
class c_tag_resource_page_table_io_listener;

extern "C" bool tag_resource_page_table_load_required_pages_nonblocking_io(c_tag_resource_page_table *table,
    c_tag_resource_page_table_io_listener *async_io_listener, bool load_optional_too, bool load_pending_data,
    c_io_result *out_io_error);

#endif // TAG_FILES_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_H
