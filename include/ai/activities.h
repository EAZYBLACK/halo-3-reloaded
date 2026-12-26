#ifndef AI_ACTIVITIES_H
#define AI_ACTIVITIES_H

// Functions defined in tu/ailibxbox/activities.cpp that other units call.

struct s_posture_info;
s_posture_info *posture_info_get_by_name(int key);

// values of s_activity_info::default_behavior
enum e_default_behavior
{
    _activity_default_stand = 0,
    _activity_default_crouch,
    k_activity_default_count
};

// values of s_activity_info::type
enum e_activity_type
{
    _activity_type_none = 0,
    _activity_type_behavior,
    _activity_type_posture,
    k_activity_type_count
};

struct s_activity_info {
    long type;
    long default_behavior;
    long data[2];
};
extern const s_activity_info g_activity_info[];
extern short g_activity_exit_combat_status[];

struct s_tag_block;

extern "C" unsigned char activity_index_get_by_name(int activity_name, short *activity_index_ref, short *variant_index_ref);
bool actor_activity_set(long actor_datum_index, short new_activity_index, short variant_index,
    short point_set_index, bool starting_location_activity);
s_tag_block *actor_get_patrol_block(long actor_index, short *mode_ref);

#endif // AI_ACTIVITIES_H
