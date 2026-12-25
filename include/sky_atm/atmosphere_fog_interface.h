#ifndef SKY_ATM_ATMOSPHERE_FOG_INTERFACE_H
#define SKY_ATM_ATMOSPHERE_FOG_INTERFACE_H

struct s_weighted_atmosphere_parameters;
struct s_cluster_reference;
struct s_game_cluster_bit_vectors;

class c_atmosphere_setting;

class c_atmosphere_fog_interface
{
public:
    static long m_last_custom_index;
    static s_weighted_atmosphere_parameters m_default_parameters;

    static void set_constant(const s_weighted_atmosphere_parameters *, bool, bool);
    static void disable_atmosphere();
    static void populate_atmosphere_parameters(s_cluster_reference starting_cluster_reference, s_weighted_atmosphere_parameters *atmosphere_parameters);
    static void initialize();
    static void dispose();
    static void initialize_for_new_map();
    static void dispose_from_old_map();
    static void initialize_for_new_structure_bsp(unsigned long structure_bsp_mask);
    static void dispose_from_old_structure_bsp(unsigned long structure_bsp_mask);
    static void change_pvs(const s_game_cluster_bit_vectors *old_pvs, const s_game_cluster_bit_vectors *new_cluster_activation, bool local);
    static c_atmosphere_setting *get_atmosphere_setting(s_cluster_reference starting_cluster_reference, const char **atmosphere_name);
};

#endif // SKY_ATM_ATMOSPHERE_FOG_INTERFACE_H
