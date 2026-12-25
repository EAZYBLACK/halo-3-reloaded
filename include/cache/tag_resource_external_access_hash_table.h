#ifndef CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_HASH_TABLE_H
#define CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_HASH_TABLE_H

#include "cache/tag_resource_external_access_state.h"

extern "C" void tag_resource_cache_precompiled_predictor_setup(c_tag_resource_cache_precompiled_predictor *predictor,
    c_wrapped_array<const s_tag_resource_prediction_molecule_key> molecule_keys, c_wrapped_array<const long> prediction_quanta,
    c_wrapped_array<const s_tag_resource_prediction_atom> prediction_atoms, c_wrapped_array<const long> prediction_molecule_atoms,
    c_wrapped_array<const s_tag_resource_prediction_molecule> prediction_molecules);

#endif
