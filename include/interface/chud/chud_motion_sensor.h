#ifndef INTERFACE_CHUD_CHUD_MOTION_SENSOR_H
#define INTERFACE_CHUD_CHUD_MOTION_SENSOR_H

// Functions defined in tu/interfacelibxbox/chud_motion_sensor.cpp that other units call.

bool object_velocity_exceeds_threshold(long object_index);

#include "math/real_math_types.h"

class c_chud_persistent_user_data;
struct s_widget_geometry_quad_fancy;
extern "C" void chud_persistent_user_data_initialize(c_chud_persistent_user_data *data, long user_index);

class c_chud_motion_sensor {
    friend void ::chud_persistent_user_data_initialize(c_chud_persistent_user_data *data, long user_index);
    enum e_blip_type
    {
        _blip_type_none = 0,
        _blip_type_self,
        _blip_type_friend,
        _blip_type_enemy,
        _blip_type_neutral,
        _blip_type_custom_onscreen,
        _blip_type_custom_offscreen,
        _blip_type_ping,
        k_blip_type_count
    };
    e_blip_type object_get_blip_type(long object_index);
    struct s_motion_sensor_tracked_entity { long tracked_object_index; float squared_distance; long ping_timer; };
    struct s_motion_sensor_blip { union { float x; long x_bits; }; union { float y; long y_bits; }; long : 32;
        unsigned char blip_type; unsigned char blip_size; unsigned char blip_shape; };
    s_motion_sensor_tracked_entity m_tracked_entities[20];
    struct s_motion_sensor_history { int blip_count; s_motion_sensor_blip blips[16]; };
    s_motion_sensor_history m_histories[10];
    s_motion_sensor_blip m_custom_blips[20];
    float m_custom_blip_alphas[20];
    unsigned long m_multiplayertracking_flags;
    long m_custom_blip_count;
    long m_user_index;
    __forceinline bool get_sensor_origin(real_point3d *sensor_origin);
    __forceinline void invalidate_tracked_entity(long tracked_entity_index) { m_tracked_entities[tracked_entity_index].tracked_object_index = -1; }
    void update_tracked_entities(bool);
    void update_tracked_entity(long tracked_entity_index, const real_point3d *sensor_origin);
    bool object_should_be_tracked(long object_index, const real_point3d *sensor_origin);
    long new_tracked_entity(long object_index);
    long m_recent_history_index;
    float m_tracking_distance;
    float m_radar_distance;
    float m_oo_radar_distance;
    enum e_blip_size { _blip_size_normal };
    __forceinline e_blip_size object_get_blip_size(long object_index);
    __forceinline bool object_is_moving(long object_index);
    bool entity_create_blip(long tracked_entity_index, s_motion_sensor_blip *dest_blip, real_point3d *sensor_origin, real_point2d *optional_position,
        float user_yaw_sine, float user_yaw_cosine);
    bool create_custom_blip(const real_point3d *custom_point, s_motion_sensor_blip *dest_blip, real_point3d *sensor_origin, float user_yaw_sine, float user_yaw_cosine);
    void build_new_history(class c_chud_navpoint_manager *chud_navpoint_manager);
    bool tracking_flag_test(long bit) const { return (m_multiplayertracking_flags >> bit) & 1; }
    __forceinline void set_radar_distance(float radar_distance) { m_radar_distance = radar_distance; m_oo_radar_distance = radar_distance > 0.0f ? 1.0f / radar_distance : 0.0f; }
    __forceinline void set_tracking_distance(float tracking_distance) { m_tracking_distance = tracking_distance; }
    void update_user_properties();
public:
    // values of c_chud_motion_sensor::s_motion_sensor_blip::blip_shape
    enum e_blip_shape
    {
        _blip_shape_normal = 0,
        _blip_shape_waypoint_onscreen,
        _blip_shape_waypoint_offscreen,
        _blip_shape_ping,
        k_blip_shape_count
    };

    // bits of c_chud_motion_sensor::m_multiplayertracking_flags
    enum e_multiplayer_tracking_flags
    {
        _track_moving_friendlies_bit = 0,
        _track_moving_enemies_bit,
        _track_stationary_friendlies_bit,
        _track_stationary_enemies_bit,
        _track_moving_neutral_vehicles_bit
    };

    __forceinline void reset() { invalidate(); }
    __forceinline void update(bool find_new_objects, c_chud_navpoint_manager *navpoint_manager)
    {
        update_user_properties();
        update_tracked_entities(find_new_objects);
        build_new_history(navpoint_manager);
    }
    void draw();
    bool enemies_nearby();
    bool slow_moving_boardable_enemy_vehicles_nearby();
private:
    __forceinline void invalidate()
    {
        for (long i = 0; i < 20; ++i)
            invalidate_tracked_entity(i);
        for (long i = 0; i < 10; ++i)
            m_histories[i].blip_count = 0;
        m_recent_history_index = 0;
    }
    long history_build_geometry(long history_index, float age_t, s_widget_geometry_quad_fancy *quads, long);
    void blip_build_geometry(s_widget_geometry_quad_fancy *quad, s_motion_sensor_blip *blip, unsigned long age_alpha, float age_size_scale,
        float blip_radius, real_point2d *sensor_center, float sensor_radius);
};

typedef char chud_motion_sensor_size_check[(sizeof(c_chud_motion_sensor) == 0xcc4) ? 1 : -1];

#endif // INTERFACE_CHUD_CHUD_MOTION_SENSOR_H
