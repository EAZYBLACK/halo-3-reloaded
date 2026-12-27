#ifndef EFFECTS_EFFECT_COUNTS_H
#define EFFECTS_EFFECT_COUNTS_H

struct s_effect_counts
{
    long allocated_effects;
    long allocated_events;
    long allocated_locations;
};

extern "C" { extern __declspec(thread) s_effect_counts *g_effect_counts; }

#endif // EFFECTS_EFFECT_COUNTS_H
