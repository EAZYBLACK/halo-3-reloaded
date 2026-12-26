#ifndef AI_OBJECTIVES_H
#define AI_OBJECTIVES_H

enum
{
    _task_status_never = 0,
    _task_status_occupied,
    _task_status_empty,
    _task_status_inactive,
    _task_status_exhausted,
    k_task_status_count
};

enum
{
    _leadership_update_attach = 0,
    _leadership_update_detach,
    _leadership_update_death
};

enum e_task_movement
{
    _task_movement_default = 0,
    _task_movement_run,
    _task_movement_walk,
    _task_movement_crouch,
    k_task_movement_count
};

extern "C" short g_record_count;

// Functions defined in tu/ailibxbox/objectives.cpp.

union real_vector3d;
struct squad_datum;

void objectives_update(void);
bool squad_valid_task(struct squad_datum * _sym_p0);
void objective_update_leadership(short objective_index, short task_index, short action, long actor_index);
void objective_task_break(short objective_index, short task_index);
void objective_task_request_engage(short objective_index, short task_index, bool force);
void objective_task_request_group_grenade(short objective_index, short task_index);
bool objective_task_get_direction(short objective_index, short task_index, real_vector3d *direction);
bool ai_scripting_set_task_condition(long ai_index, bool active);
bool ai_scripting_leadership(long ai_index);
bool ai_scripting_leadership_all(long ai_index);
short ai_task_count(long ai_index);
bool objective_task_is_vehicle_task(long objective_index, long task_index);
bool squad_set_objective(long squad_index, short objective_index, short task_index, bool temporary);
void objectives_initialize_for_new_map();

struct s_task;
struct c_clump_behavior_state;

extern "C" long objective_task_get_movement(short campaign_team, s_task *task);
extern "C" short group_state_update(c_clump_behavior_state *group, float *member_state_array, float *cumulative_state_array);
extern "C" void objective_handle_death(short objective_index,short task_index,long actor_index);
extern "C" short ai_scripting_task_status(long ai_index);
extern "C" bool ai_scripting_set_task(long ai_index,long objective_name,long task_name);

union real_point3d;
struct s_squad_info;
struct s_task_info;
struct s_task_record;

void __tls_set_g_havok_game_state_allocator(void *new_address);
bool objective_decide(long objective_index);
bool decide_task_group(short objective_index, short root_task_index, s_task_info *task_info, float *score_cache, long *score_valid_flags);
bool decide_tasks_priority_group(short objective_index, short root_task_index, short priority_task_index,
	short priority_group_count, short low_priority_task_index, s_task_info *info, float *score_cache, long *score_valid_flags);
void disallowed_tasks_unassign_squads(short objective_index, short root_task_index, s_task_info *task_info,
	unsigned long *disallow_list, s_squad_info *squad_list, short *squad_count);
float task_score(short objective_index, short task_index, short squad_index, short highest_rank, s_task_info *task_info_list, float *score_cache, long *score_valid_flags);
bool find_assignment(short objective_index, short first_task_index, short task_count, short highest_rank,
	s_squad_info *squad_list, short squad_count, s_task_info *task_info, unsigned long *disallow_list, float *score_cache, long *score_valid_flags);
void objective_task_break_nearby(short objective_index, short task_index, short team_index, short highest_rank);
const real_point3d *objective_task_get_position(short objective_index, short task_index);
void finalize_task_change(long squad_index);
void disallow_task(short objective_index, short task_index, unsigned long *disallow_list);
bool test_filter(long squad_index, s_task *task, s_task_info *task_info, s_task_record *task_record, short highest_rank, bool already_part_this_task, bool *squad_filter_success);
void task_update(short objective_index, short task_index);
bool objective_task_test_activation(short objective_index, short task_index, struct s_task_info const * task_info, bool update, bool * exhausted_ref);
void objective_update(long objective_index);

struct actor_datum;
struct s_task_squad_iterator;
struct task_actor_iterator;

void task_actor_iterator_new(short objective_index, short task_index, task_actor_iterator *iterator);
squad_datum *task_squad_iterator_next(s_task_squad_iterator *iterator);
actor_datum *task_actor_iterator_next(task_actor_iterator *iterator);
void task_squad_iterator_new(s_task_squad_iterator *iterator, short objective_index, short task_index, bool include_child_tasks, bool include_something);
extern "C" squad_datum *task_actor_iterator_get_next_squad(task_actor_iterator *iterator);

enum e_squad_source;
bool squad_list_add(short, e_squad_source, s_task_info *, s_squad_info *, short *);

struct s_task_iterator;
s_task *task_iterator_next(s_task_iterator *iterator);

#endif // AI_OBJECTIVES_H
