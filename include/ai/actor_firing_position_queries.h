#ifndef AI_ACTOR_FIRING_POSITION_QUERIES_H
#define AI_ACTOR_FIRING_POSITION_QUERIES_H

struct firing_position_evaluation_context;
struct firing_position_ref;

extern "C++" void actor_discard_firing_position(long actor_index, firing_position_ref firing_position_index, bool temporary);
extern "C" void actor_set_current_firing_position(int actor_index, int fpindex);

extern "C" int firing_position_get_owner(int fp_ref);
extern "C" void actor_move_to_firing_position_update_status(long actor_index, firing_position_ref firing_position_index);
extern "C" bool dynamic_firing_positions_find(
    long actor_index, firing_position_evaluation_context *evaluation_context, bool allow_corner_markers, bool allow_automatic);
extern "C" bool pursuit_area_discarded(long prop_index, short zone_index, short area_index);

#endif // AI_ACTOR_FIRING_POSITION_QUERIES_H
