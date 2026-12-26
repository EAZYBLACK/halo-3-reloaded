#ifndef AI_PATH_FLYING_H
#define AI_PATH_FLYING_H

// values of flight_hint_evaluation::evaluation
enum
{
    _flight_point_undefined = 0,
    _flight_point_clear,
    _flight_point_obstructed
};

// The flying-path areas already evaluated for one firing-position search (ai\path_flying.cpp: March 2007 debug
// flight_evaluation_cache_new and flight_evaluation_cache_add_area; add_area compares the count at +240 with 30).
struct flight_hint_evaluation { unsigned short structure_index; short flight_hint_index,point_index,evaluation; };
struct flight_evaluation_cache { flight_hint_evaluation evaluations[30]; short point_count; };

typedef char flight_evaluation_cache_size_must_be_242[(sizeof(flight_evaluation_cache) == 242) ? 1 : -1];


// Functions defined in tu/ailibxbox/path_flying.cpp.

union real_point3d;
class c_ai_point3d;
struct firing_position_ref;

void flight_evaluation_cache_add_area(flight_evaluation_cache *cache,short zone_index,short area_index);
bool flight_test_points(const real_point3d *point0,const real_point3d *point1,long first_ignore_object_index,long ignore_target_object_index);
short test_cache_entry_internal(const real_point3d *start_point,long first_ignore_object_index,short cache_entry_index,flight_evaluation_cache *flight_cache);
bool flight_hint_any_point_visible(long flight_hint_index,const real_point3d *start_point,long ignore_object_index,flight_evaluation_cache *flight_cache);
bool firing_position_path_3d_available(const real_point3d *start_point,long ignore_object_index,firing_position_ref firing_position_index,flight_evaluation_cache *flight_cache);
bool path_3d_available(const real_point3d *start_point,const c_ai_point3d *end_point,long ignore_object_index,firing_position_ref firing_position_index,flight_evaluation_cache *flight_cache);

class c_destination_orders;
class c_path_destination;
struct path_result;
bool path_3d_build_path(long actor_index, c_destination_orders *destination_orders, const real_point3d *start_point,
    const c_path_destination *raw_destination, firing_position_ref firing_position_index, flight_evaluation_cache *flight_cache,
    long ignore_target_object_index, path_result *path);

#endif
