#ifndef INTERFACE_CHUD_CORTANA_GLOBALS_TYPES_H
#define INTERFACE_CHUD_CORTANA_GLOBALS_TYPES_H

// The Cortana (or Gravemind) moment playing over the screen, if any.
struct s_cortana_globals
{
    long cortana_effect_index;              // the effect's tag index, or -1
    long cortana_effect_start_game_tick;
    long cortana_effect_tick;               // in thirtieths of a second
    long cortana_effect_length;
};

typedef char cortana_globals_size[(sizeof(s_cortana_globals) == 0x10) ? 1 : -1];

extern "C" { extern __declspec(thread) s_cortana_globals *g_cortana_globals; }

static __forceinline s_cortana_globals *tls_cortana_globals() { return g_cortana_globals; }

#endif // INTERFACE_CHUD_CORTANA_GLOBALS_TYPES_H
