#ifndef EFFECTS_EFFECT_LIGHTPROBE_MEMORY_H
#define EFFECTS_EFFECT_LIGHTPROBE_MEMORY_H

struct s_effect_lightprobe;

extern "C++" {
void __tls_set_g_effect_lightprobe_data_allocator(void *new_address);
}
extern "C" {
extern __declspec(thread) s_effect_lightprobe *effect_lightprobe_data;
}

#endif
