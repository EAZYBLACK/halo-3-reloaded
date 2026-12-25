#ifndef TAG_FILES_TAG_RESOURCE_CACHE_CONTROLLER_DEMAND_COLLECTOR_H
#define TAG_FILES_TAG_RESOURCE_CACHE_CONTROLLER_DEMAND_COLLECTOR_H

#include <string.h>

struct s_tag_resource;
struct c_tag_resource_cache_dynamic_predictor;
struct c_tag_resource_cache_precompiled_predictor;

// The two external-access tables a demand pass reads: the published table and the one being built.
struct c_fixed_or_dynamic_resource_predictor
{
    c_tag_resource_cache_precompiled_predictor *m_fixed_predictor;
    c_tag_resource_cache_dynamic_predictor *m_dynamic_predictor;
};

// The interface a demand pass hands to each demand callback.
class c_tag_resource_demand_collector
{
public:
    virtual long get_slot_from_lookup(long first, long second, long third) = 0;
    virtual unsigned char test_active_bit(long index) = 0;
    virtual void set_active_slot(long index) = 0;
    virtual void demand_resource(const s_tag_resource *tag_resource) = 0;
    virtual void set_key_bits(int key) = 0;
    virtual void update_active_slot() = 0;
    virtual void demand_required_resource(const s_tag_resource *tag_resource) = 0;
};

// Collects the resources one demand pass asks for. Methods are defined in
// tu/blamlibxbox/tag_resource_cache_external_access.cpp; the vftable is placed from main.cpp, which builds it.
class c_tag_resource_cache_controller_demand_collector : public c_tag_resource_demand_collector
{
public:
    __forceinline c_tag_resource_cache_controller_demand_collector(c_fixed_or_dynamic_resource_predictor *tables)
        : m_actual_predictor(tables), m_prediction_count(0), m_unique_prediction_count(0), m_active_predicted_resource_molecule(-1)
    {
        memset(m_demanded_resources, 0, sizeof(m_demanded_resources));
        memset(m_prediction_atoms, 0, sizeof(m_prediction_atoms));
        memset(m_prediction_molecules, 0, sizeof(m_prediction_molecules));
    }

    virtual long get_slot_from_lookup(long first, long second, long third);
    virtual unsigned char test_active_bit(long index);
    virtual void set_active_slot(long index);
    virtual void demand_resource(const s_tag_resource *tag_resource);
    virtual void set_key_bits(int key);
    virtual void update_active_slot();
    virtual void demand_required_resource(const s_tag_resource *tag_resource);

    c_fixed_or_dynamic_resource_predictor *m_actual_predictor;
    long m_prediction_count;
    long m_unique_prediction_count;
    unsigned long m_demanded_resources[2048];
    unsigned long m_prediction_atoms[2048];
    unsigned long m_prediction_molecules[2048];
    long m_active_predicted_resource_molecule;

private:
    void predict_resource(long resource_handle, long lod);
};

#endif // TAG_FILES_TAG_RESOURCE_CACHE_CONTROLLER_DEMAND_COLLECTOR_H
