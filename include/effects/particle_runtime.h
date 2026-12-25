#ifndef INCLUDE_EFFECTS_PARTICLE_RUNTIME_H
#define INCLUDE_EFFECTS_PARTICLE_RUNTIME_H

class c_particle;
class c_particle_location;
class c_particle_state_list;

extern "C" int particle_location_pulse(::c_particle_location *location, float delta_time, c_particle_state_list *particle_states);
extern "C" void particle_set_scales(
    const c_particle *particle, long valid_states, unsigned char primary_scale_index, unsigned char secondary_scale_index, float *primary_scale, float *secondary_scale);

#endif // INCLUDE_EFFECTS_PARTICLE_RUNTIME_H
