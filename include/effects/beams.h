#ifndef EFFECTS_BEAMS_H
#define EFFECTS_BEAMS_H

// Functions defined in tu/blamlibxbox/m_beams.cpp.

struct real_matrix4x3;
class c_beam_system;

void __tls_set_g_beam_system_allocator(void *new_address);
void __tls_set_g_beam_allocator(void *new_address);
extern "C" long beam_location_create(unsigned char priority, unsigned long parent_index, const real_matrix4x3 *matrix, unsigned long random_seed);
extern "C" void beam_system_submit(c_beam_system *system, long first_person_user_index, long pass);

#endif // EFFECTS_BEAMS_H
