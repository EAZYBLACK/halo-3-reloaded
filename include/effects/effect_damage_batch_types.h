#ifndef EFFECTS_EFFECT_DAMAGE_BATCH_TYPES_H
#define EFFECTS_EFFECT_DAMAGE_BATCH_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"

struct s_damage_data;

// Collects the area-of-effect damage that one update of the effects causes, so that many small explosions close
// together are dealt out as one.
class c_aoe_damage_batchifier {
public:
    struct s_batch {
        long damage_effect_definition_index;
        s_damage_owner damage_owner;
        unsigned char damage_reporting_info;
        char pad11;
        short pad12;
        long instance_count;
        real_point3d origin;
        s_location location;
        short valid_clusters[4];
        long valid_cluster_count;
    };
    struct s_instance {
        real_point3d origin;
        long batch_index;
        float scale;
    };
    enum {
        k_maximum_batches = 8,
        k_maximum_instances = 128
    };

    __forceinline c_aoe_damage_batchifier() { m_instance_count = 0; m_batch_count = 0; }

    bool add_damage_instance(const s_damage_data *damage_data);
    void flush();
    bool get_closest_instance(const real_point3d *bounding_sphere_center, real_point3d *out_epicenter, float *out_composite_scale);

private:
    __forceinline long get_new_instance_index()
    {
        long instance_index = m_instance_count;
        if (instance_index < k_maximum_instances) {
            m_instance_count = instance_index + 1;
            return instance_index;
        }
        return -1;
    }
    __forceinline void undo_new_instance_index() { m_instance_count--; }
    long find_or_add_batch_index(const s_damage_data *damage_data);
    void add_damage_instance_internal(long instance_index, long batch_index, const s_damage_data *damage_data);

public:
    s_batch m_batches[k_maximum_batches];
    long m_batch_count;
    s_instance m_instances[k_maximum_instances];
    long m_instance_count;
    long m_flush_batch_index;
    float m_flush_batch_search_radius;
    float m_flush_batch_falloff;
    float m_flush_batch_cutoff;
};
typedef char effect_damage_batch_entry_size[(sizeof(c_aoe_damage_batchifier::s_batch) == 0x34) ? 1 : -1];
typedef char effect_damage_batch_size[(sizeof(c_aoe_damage_batchifier) == 0xbb8) ? 1 : -1];
typedef char effect_damage_batch_batch_count_offset[(offsetof(c_aoe_damage_batchifier, m_batch_count) == 0x1a0) ? 1 : -1];
typedef char effect_damage_batch_instances_offset[(offsetof(c_aoe_damage_batchifier, m_instances) == 0x1a4) ? 1 : -1];
typedef char effect_damage_batch_instance_count_offset[(offsetof(c_aoe_damage_batchifier, m_instance_count) == 0xba4) ? 1 : -1];

#endif
