#ifndef AI_AI_INFORMATION_DATA_H
#define AI_AI_INFORMATION_DATA_H

#include "ai/joint_behavior_types.h"

enum e_ai_information_type
{
    _ai_information_none,
    _ai_information_allegiance,
    _ai_information_combat_stimulus,
    _ai_information_target_knowledge,
    _ai_information_flee,
    _ai_information_death_scream,
    k_number_of_ai_information_types
};

// An allegiance incident between two teams, passed to game_allegiance_incident.
struct ai_allegiance_information_data
{
    short team1_index;
    short team2_index;
    short type;
};

struct ai_combat_stimulus_information_data
{
    long unused;
};

struct ai_information_target_knowledge_data
{
    long object_index;
};

// What one character passes on to another by speaking.
struct ai_information_data
{
    long information_type; // e_ai_information_type
    long prop_ref_index;
    union
    {
        invitation_data invitation;
        ai_allegiance_information_data allegiance;
        ai_combat_stimulus_information_data combat_stimulus;
        ai_information_target_knowledge_data target_knowledge;
    };
};

typedef char ai_information_data_size_check[(sizeof(void *) != 4 || (sizeof(ai_information_data) == 24)) ? 1 : -1];

#endif // AI_AI_INFORMATION_DATA_H
