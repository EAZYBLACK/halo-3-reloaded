#ifndef EFFECTS_DECAL_SYSTEM_TYPES_H
#define EFFECTS_DECAL_SYSTEM_TYPES_H

#include "effects/decals.h"
#include "effects/decal_definition_types.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_index.h"
#include "memory/static_arrays.h"
#include "objects/cluster_reference.h"
#include "structures/cluster_bit_vectors.h"
#include <stddef.h>

struct c_decal_system_definition;
struct s_decal_collision_result;

class c_decal_system {
    friend long decal_system_create_at_index(unsigned char, long, long, long, bool, const real_point3d *, const real_vector3d *, const real_vector3d *);
public:
    // bits of c_decal_system::m_flags
    enum
    {
        _preplaced_bit = 0,
        _u_mirror_bit,
        _v_mirror_bit
    };

    static const c_decal_system *x_latest_created_decal_system;
    static bool x_change_pvs_via_callback;
    static void initialize();
    static void initialize_for_new_map();
    static void initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
    static void dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
    static void adopt_old_render_message_queue(void *);
    static void dispose_from_old_map();
    static void dispose();
    static void prepare_for_non_bsp_zone_set_switch(const struct s_game_non_bsp_zone_set *old_zone_set, const s_game_non_bsp_zone_set *new_zone_set,
        class c_scenario_resource_registry *pending_zone_registry);
    static void initialize_after_load_saved_game(long flags);
    static void add_cluster_to_pvs(const s_cluster_reference *cluster_ref);
    static __forceinline void reset_render_message_queue();
    static void change_pvs(const s_game_cluster_bit_vectors *old_cluster_activation, const s_game_cluster_bit_vectors *new_cluster_activation, bool local);
    static void destroy(long datum_index);
    static void frame_advance_all(float delta_time);
private:
    bool check_overlap(const real_point3d *);
    bool collide(const real_point3d *origin, const real_vector3d *velocity, long ignore_object_index,
        c_static_sized_dynamic_array<s_decal_collision_result, 16> *collisions);
    __forceinline const c_decal_system_definition *get_definition() const;
    __forceinline const real_matrix4x3 *get_projection() const { return &m_projection; }
    __forceinline const real_point3d *get_center() const { return &m_projection.position; }
    __forceinline void set_center(const real_point3d *center) { m_projection.position = *center; }
    __forceinline void set_preplaced(bool preplaced)
    {
        if (preplaced) m_flags |= FLAG(_preplaced_bit);
        else m_flags &= ~FLAG(_preplaced_bit);
    }
    __forceinline void set_projection_forward(const real_vector3d *projection_forward) { m_projection.matrix3x3.forward = *projection_forward; }
    __forceinline void set_projection_up(const real_vector3d *projection_up) { m_projection.matrix3x3.up = *projection_up; }
public:
    long m_datum_header;
    c_tag_index m_definition_index;
    long m_first_decal_index;
    unsigned long m_flags;
    c_static_array<s_cluster_reference, 4> m_cluster_refs;
    real_matrix4x3 m_projection;
    float m_rotation;
public:
    static void render_all(c_decal_definition::e_pass pass);
    float get_distance_fade() const;
};

typedef char decal_system_types_size[(sizeof(c_decal_system) == 0x50) ? 1 : -1];
typedef char decal_system_types_projection_offset[(offsetof(c_decal_system, m_projection) == 0x18) ? 1 : -1];

#endif // EFFECTS_DECAL_SYSTEM_TYPES_H
