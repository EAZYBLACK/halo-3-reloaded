#ifndef EFFECTS_BEAMS_H
#define EFFECTS_BEAMS_H

// Functions defined in tu/blamlibxbox/m_beams.cpp.

struct real_matrix4x3;
class c_beam_system;

void __tls_set_g_light_volume_system_allocator(void *object);
void __tls_set_g_light_volume_allocator(void *object);
extern "C" long beam_location_new(unsigned char type, unsigned long handle, const real_matrix4x3 *matrix, unsigned long value);
extern "C" void beam_system_render(c_beam_system *system, long user_index, long pass);

#endif // EFFECTS_BEAMS_H
