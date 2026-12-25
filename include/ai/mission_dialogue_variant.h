#ifndef AI_MISSION_DIALOGUE_VARIANT_H
#define AI_MISSION_DIALOGUE_VARIANT_H

struct mission_dialogue_variant;

extern "C" { mission_dialogue_variant *mission_dialogue_get_variant(long id, long sub_id, long *out); }

#endif // AI_MISSION_DIALOGUE_VARIANT_H
