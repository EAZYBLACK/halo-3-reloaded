#ifndef CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_STATE_H
#define CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_STATE_H

#include <stddef.h>
#include "memory/wrapped_arrays.h"

// The resource predictor knows which resources are needed together, so they can be loaded before they are asked for.
//   quantum:  one resource (its handle)
//   atom:     a run of quanta, everything one tag needs
//   molecule: what one drawn or simulated thing needs, a run of atoms plus a run of quanta of its own; found by a key of three numbers
// The precompiled predictor comes ready-made with the map; the dynamic one learns while the map is played.

// c_simple_hash_table<long, 8192, 3307, 3, 337>: molecule key to molecule index.
struct c_prediction_molecule_hash_table {
    struct s_data { long entry, key_a, key_b, key_c; };
    long m_total_count;
    s_data data[8192];
    short m_hash_entry_count[8192];
    short m_original_hash_entry[8192];
};
// c_simple_hash_table<long, 2048, 3307, 0, 0>: tag index to atom.
struct c_tag_index_hash_table {
    struct s_data { int entry, key_a, key_b, key_c; };
    int m_total_count;
    s_data data[2048];
    short m_hash_entry_count[2048];
    short m_original_hash_entry[2048];
};

struct s_tag_resource_prediction_atom {
    short identifier;
    unsigned short predicted_resource_count;
    long first_prediction_index;
};
struct s_tag_resource_prediction_molecule {
    unsigned short predicted_atom_count;
    short first_predicted_atom_index;
    unsigned short predicted_resource_count;
    short first_predicted_resource_index;
};
struct s_tag_resource_prediction_molecule_key { long index_a, index_b, index_c; };

struct c_tag_resource_cache_prediction_table {
    c_wrapped_array<const long> m_prediction_quanta;
    c_wrapped_array<const s_tag_resource_prediction_atom> m_prediction_atoms;
    c_wrapped_array<const long> m_prediction_molecule_atoms;
    c_wrapped_array<const s_tag_resource_prediction_molecule> m_prediction_molecules;
};
template <typename t_type, long k_maximum_count>
struct t_tag_resource_prediction_list {
    t_type elements[k_maximum_count];
    long count;
};

// Receives each resource a tag needs.
class c_tag_resource_prediction_atom_collector {
public:
    virtual bool add_resource(long prediction_atom, long resource_handle) = 0;
};
// Lists the resources a tag, and the tags it depends on, need.
class c_tag_resource_prediction_atom_generator {
public:
    virtual bool collect_tag_resources(long tag_index, long prediction_atom, c_tag_resource_prediction_atom_collector *collector) = 0;
};

struct c_tag_resource_cache_precompiled_predictor {
    c_prediction_molecule_hash_table m_molecule_index_table;
    c_tag_resource_cache_prediction_table m_precomputed_prediction_table;
};
struct c_tag_resource_cache_dynamic_predictor : c_tag_resource_cache_precompiled_predictor {
    c_tag_index_hash_table m_tag_to_atom_table;
    c_tag_resource_prediction_atom_generator *m_tag_atom_generator;
    unsigned short m_prediction_atom_salt_generator;
    t_tag_resource_prediction_list<long, 0x4000> m_prediction_quanta;
    t_tag_resource_prediction_list<s_tag_resource_prediction_atom, 0x9000> m_prediction_atoms;
    t_tag_resource_prediction_list<long, 0x9000> m_prediction_molecule_atoms;
    t_tag_resource_prediction_list<s_tag_resource_prediction_molecule, 0x2000> m_prediction_molecules;
    unsigned char m_ever_ran_out_of_quanta;
    unsigned char m_ever_ran_out_of_atoms;
    unsigned char m_ever_ran_out_of_molecule_atoms;
    unsigned char m_ever_ran_out_of_molecules;
    unsigned char m_ran_out_of_quanta;
    unsigned char m_ran_out_of_atoms;
    unsigned char m_ran_out_of_molecule_atoms;
    unsigned char m_ran_out_of_molecules;
    unsigned long m_last_reset_time;
};

typedef char external_access_state_key_list_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_dynamic_predictor, m_prediction_quanta) == 0x32030))) ? 1 : -1];
typedef char external_access_state_groups_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_dynamic_predictor, m_prediction_atoms) == 0x42034))) ? 1 : -1];
typedef char external_access_state_slots_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_dynamic_predictor, m_prediction_molecules) == 0xae03c))) ? 1 : -1];
typedef char external_access_state_flags_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_dynamic_predictor, m_ever_ran_out_of_quanta) == 0xbe040))) ? 1 : -1];

typedef char external_access_state_overflow_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_dynamic_predictor, m_ran_out_of_quanta) == 0xbe044))) ? 1 : -1];
typedef char external_access_state_size[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_cache_dynamic_predictor) == 0xbe04c))) ? 1 : -1];

#endif
