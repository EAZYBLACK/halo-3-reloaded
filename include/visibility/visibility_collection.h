#ifndef VISIBILITY_VISIBILITY_COLLECTION_H
#define VISIBILITY_VISIBILITY_COLLECTION_H

#include "math/real_math_types.h"
#include "visibility/visibility_projection_types.h"
#include "visibility/visibility_region_types.h"
#include "objects/object_reference_types.h"
#include "visibility/visibility_collection_types.h"
#include "visibility/visible_items.h"

// the default instance fade distances, in projected pixels
extern long instance_default_fade_start_pixels;
extern long instance_default_fade_end_pixels;

struct visibility_projection;
struct structure_instanced_geometry_instance;
struct s_object_cluster_payload;
struct s_visible_clusters;
struct s_visible_instances;
enum e_collection_shape
{
    _visibility_collection_shape_projections,
    _visibility_collection_shape_sphere,
    _visibility_collection_shape_pvs,
};
class c_visibility_collection
{
public:
    explicit c_visibility_collection(s_visibility_input *input) : m_input(input) {}
    ~c_visibility_collection() {}
    s_visibility_input *get_input() { return m_input; }
    __forceinline const s_visibility_region *get_region() const { return &m_input->region; }
    e_collection_type get_collection_type();
    static unsigned long *get_part_bitvector_space(long subpart_count);
    static void postprocess_filter_unlight_non_visible_items();
    static __forceinline void render_objects_generate_visible_subparts() { generate_objects_visible_subparts(); }
    static bool postprocess_filter_isolate_shadowing_object(long object_index, bool isolate);
    static void object_visibility_new(s_visible_object_render_visibility *visibility_object);
    static long add_root_object(long object_index, const real_point3d *object_center, float object_radius, long player_window_index,
        bool lit, bool shadow_casting, bool fully_contained, long region_cluster_memory, s_lod_transparency lod_transparency,
        bool calculate_lod, bool ignore_first_person_objects, long ignore_first_person_user_index);
    c_visibility_collection *compute(e_collection_type collection_type, long flags, const visibility_projection *projections,
        long projection_count, const real_point3d *sphere_center, float sphere_radius, long intersection_marker_index, s_cluster_reference initial_cluster_reference,
        long user_index, long player_window_index);
protected:
    static float compute_instance_alpha(structure_instanced_geometry_instance *instance, long structure_bsp_index);
    e_collection_shape prepare_collection_for_build(long flags, e_collection_type collection_type, const visibility_projection *projections,
        long projection_count, s_cluster_reference initial_cluster_reference, long intersection_marker_index, const real_point3d *sphere_center, float sphere_radius,
        long user_index, long player_window_index);
    void collect_structure_elements_from_regions();
    void collect_objects_and_lights_from_regions();
    void setup_sphere_region();
    s_visibility_region *get_sphere_region() { return &m_input->region; }
    bool sphere_is_visible(const real_point3d *center, float radius, short cluster_index, bool unused, bool *fully_contained, bool *lit, bool *shadow_casting);
    void object_try_and_add_to_collection(long object_index, long region_cluster_index, const s_object_cluster_payload *payload);
    void region_cluster_bitvector_add_index(short array_index, short region_cluster_index);
    bool object_is_visible(long object_index, long cluster_index, bool *lit, bool *shadow, bool *visible, bool *fully_contained,
        const s_object_cluster_payload *payload);
    static void generate_objects_visible_subparts();
    static long object_add_to_items(long object_index, long player_window_index, float lod_distance, float screen_pixels,
        unsigned short *object_count, bool perform_child_object_visibility, bool ignore_first_person_objects,
        long ignore_first_person_user_index);
    void light_try_and_add_to_collection(long p1, long region_cluster_index, bool force_visible);
    void generate_structure_visible_subparts();
    void generate_cluster_visible_parts(s_visible_clusters *visible);
    void generate_instance_visible_parts(s_visible_instances *visible);
public:
    static void expand_sky_object(long player_window_index);
protected:
private:
    s_visibility_input *m_input;
};

struct s_visibility_globals
{
    s_visibility_input g_camera_visibility_input;
    s_visibility_input *collection_input;
    char collection_storage[12];
    bool initialized;
};

void visibility_collection_initialize();
void visibility_collection_dispose();

#endif // VISIBILITY_VISIBILITY_COLLECTION_H
