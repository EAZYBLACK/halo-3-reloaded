#ifndef INTERFACE_CHUD_CHUD_IMPULSE_MANAGER_H
#define INTERFACE_CHUD_CHUD_IMPULSE_MANAGER_H

struct c_chud_impulse_manager
{
    struct s_ammo_pickup { long definition_index; long count; };

    s_ammo_pickup m_ammo_pickups[3];
    long m_ammo_pickup_count;
    long m_grenade_pickups[4];

    static c_chud_impulse_manager *get(long user_index);
    void picked_up_grenade(long grenade_definition_index);
    long get_grenade_pickup_count(long grenade_index);
    long get_ammo_pickup_count(long weapon_index);
};

#endif
