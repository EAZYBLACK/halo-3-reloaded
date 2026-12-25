#ifndef AI_AI_VEHICLE_QUERIES_H
#define AI_AI_VEHICLE_QUERIES_H

// match: 0x51db48, 0x557e70, 0x5580e8: callers pass a full datum index;
// the vehicle implementation narrows it when indexing the actor array.
extern "C" unsigned char ai_vehicle_enterable(long actor_index, int vehicle_index, float entry_distance, unsigned char check_distance);

#endif
