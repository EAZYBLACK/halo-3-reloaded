#ifndef NETWORKING_SIMULATION_SIMULATION_ENTITY_DATABASE_OPERATIONS_H
#define NETWORKING_SIMULATION_SIMULATION_ENTITY_DATABASE_OPERATIONS_H
#include "networking/delivery/network_delivery_types.h"
#include "simulation/simulation_entity_types.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/replication/replication_types.h"
#include "networking/simulation/simulation_type_collection.h"
class c_simulation_entity_definition;
class c_simulation_world;
class c_replication_entity_manager;
class c_bitstream;
class c_replication_outgoing_event;

class c_simulation_entity_database {
public:
  bool m_initialized;
  bool m_resetting;
  c_simulation_world *m_world;
  c_replication_entity_manager *m_entity_manager;
  c_simulation_type_collection *m_type_collection;
  s_simulation_entity m_entity_data[1024];

  __forceinline c_simulation_entity_database() {
    m_initialized = false;
    m_world = 0;
    m_entity_manager = 0;
    m_type_collection = 0;
  }
  __forceinline void initialize(c_simulation_world *world, c_replication_entity_manager *entity_manager,
      c_simulation_type_collection *type_collection);
  __forceinline void destroy();
  __forceinline s_simulation_entity *entity_get(long entity_index) { return &m_entity_data[entity_index & 0x3ff]; }
  __forceinline s_simulation_entity *entity_try_and_get(long entity_index) {
    s_simulation_entity *entity = 0;
    if (entity_index != -1) {
      long absolute_index = entity_index & 0x3ff;
      if (m_entity_data[absolute_index].entity_index == entity_index)
        entity = &m_entity_data[absolute_index];
    }
    return entity;
  }
  __forceinline void event_reference_remove(long entity_index, const c_replication_outgoing_event *event);
  __forceinline void event_reference_add(long entity_index, const c_replication_outgoing_event *event);
  __forceinline c_simulation_entity_definition *get_entity_definition(long entity_type) { return m_type_collection->get_entity_definition(entity_type); }
  __forceinline void entity_create_internal(long entity_index, e_simulation_entity_type entity_type, long creation_data_size,
      void *creation_data, long state_data_size, void *state_data);
  __forceinline bool entity_allocate_creation_data(e_simulation_entity_type entity_type, long *out_creation_data_size, void **out_creation_data);
  __forceinline bool entity_allocate_state_data(e_simulation_entity_type entity_type, long *out_state_data_size, void **out_state_data);
  e_network_read_result read_creation_from_packet(long, long *, unsigned long *, long, long *, s_replication_allocation_block *, c_bitstream *);
  e_network_read_result read_update_from_packet(long, unsigned long *, long, long *, s_replication_allocation_block *, c_bitstream *);
  long entity_create(e_simulation_entity_type entity_type);
  void reset();
  void process_pending_updates();
  void entity_capture_creation_data(long entity_index);
  void entity_update(long entity_index, unsigned long update_mask, bool force_update);
  bool write_creation_to_packet(
      long entity_index, unsigned long update_mask, const void *in_telemetry_data, c_bitstream *packet, long must_leave_space_bits, unsigned long *out_update_mask);
  unsigned long generate_current_entity_update_mask(long entity_index);
  long calculate_creation_requirements(long entity_index, unsigned long update_mask, const void *in_telemetry_data, long *fixed_priority);
  void notify_mark_entity_for_deletion(long entity_index, bool deletion_from_entity_collision);
  void process_creation(long entity_index, long entity_type, unsigned long initial_update_mask, long block_count, s_replication_allocation_block *blocks);

private:
  friend class c_replication_entity_manager;
  void entity_delete_internal(long entity_index);
};
#endif
