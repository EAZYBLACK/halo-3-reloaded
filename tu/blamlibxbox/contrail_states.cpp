// blamlibxbox/contrail_states.obj: from the records 0x14bc18 0x14bcf0 0x2b42b0 0x2b4450
// @flags /TP /O2 /Oc
// @address 0x15bc88 light_volume_states_set_system
// @address 0x15bd60 light_volume_states_update_states
// @address 0x2c9bf0 ?update_states@c_contrail_states@@QAAXK@Z
// @address 0x2c9d90 ?set_contrail_system@c_contrail_states@@QAAXPBVc_contrail_system@@@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "effects/light_volume_states.h"
#include "effects/light_volume_types.h"
#include "effects/light_volume_definition_types.h"
#include "effects/contrail_states_types.h"
#include "tag_files/tag_groups.h"
#include "memory/tls_globals.h"

#include "effects/contrail_system.h"
#include "effects/contrail.h"
#include "effects/contrail_location.h"
#include "effects/contrail_profile.h"
#include "effects/contrail_definition_types.h"

static __forceinline unsigned long object_element_flags(const c_contrail_system *system)
{
  unsigned long flags = 0;
  if (system) {
    const c_contrail_system *object = system;
    c_contrail_system_definition *definition = TAG_GET('cntl', c_contrail_system_definition, object->definition_index);
    for (long i = 0; i < definition->contrails_count; i++)
      flags |= definition->contrails[i].m_used_states;
  }
  return flags;
}

void light_volume_states_set_system(c_light_volume_states *states, c_light_volume_system *system)
{
  c_light_volume_system *old = states->m_light_volume_system;
  if (system == old)
    return;

  unsigned long old_flags = 0;
  const cache_file_tag_instance *instances = global_tag_instances;
  if (old) {
    c_light_volume_system_definition *definition = (c_light_volume_system_definition *)instances[(unsigned short)old->m_definition_index].definition;
    int count = definition->m_light_volumes.count();
    if (count > 0) {
      c_light_volume_definition *entry = definition->m_light_volumes.begin();
      do {
        old_flags |= entry->m_used_states;
        entry++;
      } while (--count != 0U);
    }
  }

  unsigned long kept = states->m_used_states & ~old_flags;
  states->m_light_volume_system = system;
  unsigned long new_flags = 0;
  states->m_used_states = kept;
  states->m_valid_states = states->m_valid_states & ~FLAG(c_light_volume_states::_system_age) & ~(FLAG(c_light_volume_states::_system_lod) | FLAG(c_light_volume_states::_effect_a_scale) | FLAG(c_light_volume_states::_effect_b_scale));
  if (system) {
    c_light_volume_system_definition *definition = (c_light_volume_system_definition *)instances[(unsigned short)system->m_definition_index].definition;
    int count = definition->m_light_volumes.count();
    if (count > 0) {
      c_light_volume_definition *entry = definition->m_light_volumes.begin();
      do {
        new_flags |= entry->m_used_states;
        entry++;
      } while (--count != 0U);
    }
  }
  states->m_used_states |= new_flags;
  light_volume_states_update_states(states, FLAG(c_light_volume_states::_game_time) | FLAG(c_light_volume_states::_system_age) | FLAG(c_light_volume_states::_system_lod) | FLAG(c_light_volume_states::_effect_a_scale) | FLAG(c_light_volume_states::_effect_b_scale) | FLAG(c_light_volume_states::_invalid));
}

void light_volume_states_update_states(c_light_volume_states *states, unsigned long mask)
{
  unsigned long update = states->m_used_states & ~states->m_valid_states & mask;
  if (update) {
    if (update & (FLAG(c_light_volume_states::_light_volume_correlation_1) | FLAG(c_light_volume_states::_light_volume_correlation_2))) {
      c_light_volume *light_volume = states->m_light_volume;
      states->m_state_values[c_light_volume_states::_light_volume_correlation_1] = light_volume->m_random_seed[0];
      states->m_state_values[c_light_volume_states::_light_volume_correlation_2] = light_volume->m_random_seed[1];
    }
    if (update & (FLAG(c_light_volume_states::_system_age) | FLAG(c_light_volume_states::_system_lod) | FLAG(c_light_volume_states::_effect_a_scale) | FLAG(c_light_volume_states::_effect_b_scale))) {
      c_light_volume_system *system = states->m_light_volume_system;
      states->m_state_values[c_light_volume_states::_system_age] = system->m_age;
      states->m_state_values[c_light_volume_states::_system_lod] = (float)system->m_lod;
      states->m_state_values[c_light_volume_states::_effect_a_scale] = system->m_effect_scale_a;
      states->m_state_values[c_light_volume_states::_effect_b_scale] = system->m_effect_scale_b;
    }
    if (update & FLAG(c_light_volume_states::_game_time)) {
      game_time_globals_definition *game_time = tls_game_time_globals();
      float seconds = game_time->tick_length;
      long ticks = game_time->time;
      short rate = game_time->tick_rate;
      states->m_state_values[c_light_volume_states::_game_time] = (float)(ticks % rate) * seconds;
    }
  }
  states->m_valid_states |= update;
}

void c_contrail_states::update_states(unsigned long states)
{
    unsigned long previous_flags;
    unsigned long pending_update;
    const c_contrail_profile *contrail_profile;
    const c_contrail *definition;
    const c_contrail_location *contrail_location;
    float velocity_y;
    float velocity_x;
    float velocity_z;
    const c_contrail_system *contrail_system;
    game_time_globals_definition *time_globals;
    short tick_rate;
    float tick_seconds;
    int tick_count;
    pending_update = used_states & ~valid_states & states;
    previous_flags = valid_states;
    if (pending_update) {
        if (pending_update & (FLAG(_profile_age) | FLAG(_profile_correlation_1) | FLAG(_profile_correlation_2) | FLAG(_profile_correlation_3) | FLAG(_profile_correlation_4))) {
            contrail_profile = m_contrail_profile;
            m_state_values[_profile_age] = contrail_profile->age;
            { int first_random_seed = contrail_profile->m_random_seed[0]; m_state_values[_profile_correlation_1] = (float)first_random_seed; }
            { int second_random_seed = contrail_profile->m_random_seed[1]; m_state_values[_profile_correlation_2] = (float)second_random_seed; }
            { int third_random_seed = contrail_profile->m_random_seed[2]; m_state_values[_profile_correlation_3] = (float)third_random_seed; }
            { int fourth_random_seed = contrail_profile->m_random_seed[3]; m_state_values[_profile_correlation_4] = (float)fourth_random_seed; }
        }
        if (pending_update & (FLAG(_contrail_correlation_1) | FLAG(_contrail_correlation_2))) {
            definition = contrail;
            m_state_values[_contrail_correlation_1] = definition->random_seed[0];
            m_state_values[_contrail_correlation_2] = definition->random_seed[1];
        }
        if (pending_update & FLAG(_location_speed)) {
            contrail_location = m_contrail_location;
            velocity_y = contrail_location->velocity.j;
            velocity_x = contrail_location->velocity.i;
            velocity_z = contrail_location->velocity.k;
            m_state_values[_location_speed] = sqrtf(((velocity_z * velocity_z) + ((velocity_x * velocity_x) + (velocity_y * velocity_y))));
        }
        if (pending_update & (FLAG(_system_age) | FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale))) {
            contrail_system = m_contrail_system;
            m_state_values[_system_age] = contrail_system->m_age;
            m_state_values[_system_lod] = (float)contrail_system->m_lod;
            m_state_values[_effect_a_scale] = contrail_system->m_effect_scale_a;
            m_state_values[_effect_b_scale] = contrail_system->m_effect_scale_b;
        }
        if (pending_update & FLAG(_game_time)) {
            time_globals = tls_game_time_globals();
            tick_rate = time_globals->tick_rate;
            tick_seconds = time_globals->tick_length;
            tick_count = time_globals->time;
            valid_states = previous_flags | pending_update;
            m_state_values[_game_time] = (float)(tick_count % tick_rate) * tick_seconds;
            return;
        }
    }
    valid_states = previous_flags | pending_update;
}

void c_contrail_states::set_contrail_system(class c_contrail_system const * contrail_system)
{
  if (contrail_system != m_contrail_system) {
    unsigned long old_flags = object_element_flags(m_contrail_system);
    m_contrail_system = contrail_system;
    used_states &= ~old_flags;
    valid_states &= ~FLAG(_system_age);
    valid_states &= ~(FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale));
    used_states |= object_element_flags(contrail_system);
    update_states(FLAG(_game_time) | FLAG(_system_age) | FLAG(_system_lod) | FLAG(_effect_a_scale) | FLAG(_effect_b_scale) | FLAG(_invalid));
  }
}
