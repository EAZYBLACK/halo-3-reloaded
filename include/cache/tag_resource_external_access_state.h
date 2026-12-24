#ifndef CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_STATE_H
#define CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_STATE_H

#include <stddef.h>

struct s_tag_resource_cache_external_access_key {
    long value;
    long first;
    long second;
    long third;
};
struct s_tag_resource_cache_external_access_hash_table {
    long total_count;
    s_tag_resource_cache_external_access_key keys[8192];
    short hash_entry_count[8192];
    short original_hash_entry[8192];
};

struct s_range {
    unsigned short unused;
    unsigned short count;
    int offset;
};
struct s_range_set {
    unsigned short predicted_atom_count;
    short first_predicted_atom_index;
    unsigned short predicted_resource_count;
    short first_predicted_resource_index;
};
struct s_tag_resource_index_buffer { int *elements; };
struct s_ranges {
    int index_count;
    union { int *indices; s_tag_resource_index_buffer index_buffer; };
    int range_count;
    s_range *ranges;
    int range_index_count;
    int *range_indices;
    unsigned long set_count;
    s_range_set *sets;
};
struct tag_resource_external_access_key_list {
    long data[0x4000];
    long count;
};
struct s_hash_entry { int value, key0, key1, key2; };
struct s_tag_resource_cache_group_hash_table {
    int total_count;
    s_hash_entry entries[2048];
    short hash_entry_count[2048];
    short original_hash_entry[2048];
};
struct s_tag_resource_cache_external_access_pair { long count; void *elements; };
struct s_tag_resource_cache_external_access_allocation_slot { unsigned short predicted_atom_count; short first_predicted_atom_index; unsigned short predicted_resource_count; short first_predicted_resource_index; };
struct s_tag_resource_cache_external_access_group { short identifier; unsigned short predicted_resource_count; long first_prediction_index; };
template <typename t_type, long k_maximum_count>
struct t_tag_resource_cache_external_access_list {
    t_type elements[k_maximum_count];
    long count;
};
class c_tag_resource_cache_external_access_iterator;
struct s_tag_resource_cache_external_access_published_table {
    s_tag_resource_cache_external_access_hash_table molecule_index_table;
    union { s_tag_resource_cache_external_access_pair precomputed_prediction_pairs[4]; s_ranges precomputed_prediction_table; };
};
struct s_tag_resource_cache_external_access_state : s_tag_resource_cache_external_access_published_table {
    s_tag_resource_cache_group_hash_table tag_to_atom_table;
    c_tag_resource_cache_external_access_iterator *tag_atom_generator;
    unsigned short prediction_atom_salt_generator;
    tag_resource_external_access_key_list prediction_quanta;
    s_tag_resource_cache_external_access_group prediction_atoms[0x9000];
    long group_count;
    t_tag_resource_cache_external_access_list<long, 0x9000> prediction_molecule_atoms;
    struct s_slot_list {
        s_tag_resource_cache_external_access_allocation_slot slots[0x2000];
        long count;
    } prediction_molecules;
    unsigned char ever_ran_out_of_quanta;
    unsigned char ever_ran_out_of_atoms;
    unsigned char ever_ran_out_of_molecule_atoms;
    unsigned char ever_ran_out_of_molecules;
    unsigned char ran_out_of_quanta;
    unsigned char ran_out_of_atoms;
    unsigned char ran_out_of_molecule_atoms;
    unsigned char ran_out_of_molecules;
};

typedef char external_access_state_key_list_offset[
    (sizeof(void *) != 4 || ((offsetof(s_tag_resource_cache_external_access_state, prediction_quanta) == 0x32030))) ? 1 : -1];
typedef char external_access_state_groups_offset[
    (sizeof(void *) != 4 || ((offsetof(s_tag_resource_cache_external_access_state, prediction_atoms) == 0x42034))) ? 1 : -1];
typedef char external_access_state_slots_offset[
    (sizeof(void *) != 4 || ((offsetof(s_tag_resource_cache_external_access_state, prediction_molecules) == 0xae03c))) ? 1 : -1];
typedef char external_access_state_flags_offset[
    (sizeof(void *) != 4 || ((offsetof(s_tag_resource_cache_external_access_state, ever_ran_out_of_quanta) == 0xbe040))) ? 1 : -1];

typedef char external_access_state_overflow_offset[
    (sizeof(void *) != 4 || ((offsetof(s_tag_resource_cache_external_access_state, ran_out_of_quanta) == 0xbe044))) ? 1 : -1];
typedef char external_access_state_size[(sizeof(void *) != 4 || ((sizeof(s_tag_resource_cache_external_access_state) == 0xbe048))) ? 1 : -1];

#endif
