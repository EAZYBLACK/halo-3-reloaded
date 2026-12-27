#ifndef GAME_CAMPAIGN_METAGAME_GLOBALS_H
#define GAME_CAMPAIGN_METAGAME_GLOBALS_H

#include <stddef.h>
#include "memory/static_arrays.h"

// The classes of enemy the campaign scoring counts; indexes s_metagame_state::class_totals.
enum e_campaign_metagame_bucket_class
{
    _campaign_metagame_bucket_type_infantry = 0,
    _campaign_metagame_bucket_type_leader,
    _campaign_metagame_bucket_type_hero,
    _campaign_metagame_bucket_type_specialist,
    _campaign_metagame_bucket_type_light_vehicle,
    _campaign_metagame_bucket_type_heavy_vehicle,
    _campaign_metagame_bucket_type_giant_vehicle,
    _campaign_metagame_bucket_type_standard_vehicle,
    k_campaign_metagame_bucket_class_count
};

// match: 0x229f10: byte alignment keeps the identifier copy as a byte loop instead of two word copies.
#pragma pack(push, 1)
struct s_metagame_state
{
  unsigned char player_identifier[8];
  long transient_subtotal;
  long subtotal;
  long style_subtotal;
  long scripted_points;
  union {
    long values[28][8];
    c_static_array<c_static_array<long, 8>, 28> kill_count;
  };
  c_static_array<long, 8> style_counts;
  long ai_betrayal_count;
  long multikill_display_timer;
  long negative_toast_amount;
  long negative_toast_timer;
  long transient_scripted_points_amount;
  long transient_scripted_points_timer;
  unsigned short class_totals[k_campaign_metagame_bucket_class_count];
  long kill_total_count;
  long style_total_count;
  unsigned char finalized;
  unsigned char : 8;
  unsigned char : 8;
  unsigned char : 8;
  long player_final_score;
};

#pragma pack(pop)

// bits of s_campaign_metagame_bucket::flags
enum e_campaign_metagame_bucket_flag
{
    _campaign_metagame_bucket_flag_only_counts_with_riders_bit = 0,
    k_campaign_metagame_bucket_flag_count
};

// The first eight bytes are copied from the object's metagame tag definition.
struct s_campaign_metagame_bucket
{
  unsigned char flags;
  signed char campaign_metagame_bucket_type;
  signed char campaign_metagame_bucket_class;
  char reserved3;
  short point_count;
  short reserved6;
};


struct s_campaign_metagame_damage_event {
  union {
    s_campaign_metagame_bucket metagame_bucket;
    struct {
      unsigned char flags; signed char category; signed char kind; char reserved3;
      short score; short reserved6;
    };
  };
  long game_time;
  long damage_owner_player_index;
  signed char style_type;
  char reserved11;
  bool emp_kill;
};

struct s_campaign_metagame_runtime_globals
{
    // bits of s_campaign_metagame_runtime_globals::flags
    enum
    {
        _time_paused_bit = 0,
        _initialized_bit,
        _finalized_bit,
        _postgame_in_progress_bit,
        _disabled_due_to_saved_game_bit,
        _suppressed_due_to_no_gameplay_bit
    };

    char saved_secondary_globals[0x68];
    s_metagame_state stats[4];
    c_static_array<s_campaign_metagame_damage_event, 256> damage_stack;
    long damage_stack_count;
    long flags;
    float time_bonus;
    float final_total_score;
};

typedef char campaign_metagame_damage_definition_size[(sizeof(s_campaign_metagame_bucket) == 8) ? 1 : -1];
typedef char campaign_metagame_damage_event_size[(sizeof(s_campaign_metagame_damage_event) == 0x14) ? 1 : -1];
typedef char campaign_metagame_event_emp_kill_offset[(offsetof(s_campaign_metagame_damage_event, emp_kill) == 0x12) ? 1 : -1];
typedef char campaign_metagame_player_scripted_points_offset[(offsetof(s_metagame_state, scripted_points) == 0x14) ? 1 : -1];
typedef char campaign_metagame_player_buckets_offset[(offsetof(s_metagame_state, kill_count) == 0x18) ? 1 : -1];
typedef char campaign_metagame_player_timer_offset[(offsetof(s_metagame_state, transient_scripted_points_timer) == 0x3cc) ? 1 : -1];
typedef char campaign_metagame_player_player_final_score_offset[(offsetof(s_metagame_state, player_final_score) == 0x3ec) ? 1 : -1];
typedef char campaign_metagame_player_size[(sizeof(s_metagame_state) == 0x3f0) ? 1 : -1];
typedef char campaign_metagame_damage_stack_offset[(offsetof(s_campaign_metagame_runtime_globals, damage_stack) == 0x1028) ? 1 : -1];
typedef char campaign_metagame_flags_offset[(offsetof(s_campaign_metagame_runtime_globals, flags) == 0x242c) ? 1 : -1];
typedef char campaign_metagame_globals_size[(sizeof(s_campaign_metagame_runtime_globals) == 0x2438) ? 1 : -1];

extern "C" __declspec(thread) s_campaign_metagame_runtime_globals *g_campaign_metagame_runtime_globals;

#endif
