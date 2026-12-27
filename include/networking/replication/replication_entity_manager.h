#ifndef NETWORKING_REPLICATION_REPLICATION_ENTITY_MANAGER_H
#define NETWORKING_REPLICATION_REPLICATION_ENTITY_MANAGER_H
#include "cseries/cseries.h"
class c_replication_entity_manager_view;
struct s_replication_allocation_block;
class c_simulation_entity_database;
// bits of s_replication_entity_data::flags
enum e_replication_entity_flags
{
    _replication_entity_allocated_flag = 0,
    _replication_entity_marked_for_deletion_flag,
    _replication_entity_local_flag
};

struct s_replication_entity_data
{
    unsigned char flags;
    unsigned char seed;
    unsigned short deletion_mask;
    __forceinline bool allocated() const { return (flags & FLAG(_replication_entity_allocated_flag)) != 0; }
};
// Full storage and method declarations from replication_entity_manager.cpp.
class c_replication_entity_manager
{
public:
    __forceinline c_replication_entity_manager()
    {
        s_replication_entity_data *entity = m_entity_data;
        for (long remaining = 1023; remaining >= 0; --remaining, ++entity)
            entity->flags = 0;
    }
    __forceinline void initialize();

    c_simulation_entity_database *m_client;
    c_replication_entity_manager_view *m_views[15];
    unsigned long m_view_mask;
    s_replication_entity_data m_entity_data[1024];
    long m_entity_creation_start_position;
private:
    long preallocate_entity();
    long create_local_entity_internal(long absolute_index);
public:
    __forceinline s_replication_entity_data *get_entity(long entity_index) { return &m_entity_data[entity_index & 1023]; }
    __forceinline c_simulation_entity_database *get_client() { return m_client; }
private:
    unsigned char rotate_seed(unsigned char seed);
    void delete_entity_internal(long entity_index);
public:
    __forceinline void register_view(long view_index, c_replication_entity_manager_view *view);
    void reset();
    __forceinline void set_entity_dirty(long entity_index, unsigned long update_mask);
    __forceinline void notify_delete_remote_entity(long entity_index, bool deletion_from_entity_collision);
    __forceinline void process_creation(long entity_index, long entity_type, unsigned long initial_update_mask, long block_count,
        s_replication_allocation_block *blocks);
    long create_local_entity();
    void delete_local_entity(long entity_index);
    void make_all_local();
private:
    friend class c_replication_entity_manager_view;
    void acknowledge_entity_deletion(long view_index, long entity_index);
};
typedef char replication_entity_manager_size[(sizeof(void *) != 4 || sizeof(c_replication_entity_manager) == 0x1048) ? 1 : -1];
#endif
