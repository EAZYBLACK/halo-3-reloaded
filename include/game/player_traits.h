#ifndef GAME_PLAYER_TRAITS_H
#define GAME_PLAYER_TRAITS_H

#include <string.h>
#include "cseries/cseries_wrapped.h"

class c_bitstream;
struct s_game_engine_player_traits;

enum e_damage_resistance_percentage_setting
{
    _damage_resistance_unchanged = 0,
    k_default_damage_resistance_percentage = 4,
    _damage_resistance_10_percent = 1,
    _damage_resistance_50_percent = 2,
    _damage_resistance_90_percent = 3,
    _damage_resistance_110_percent = 5,
    _damage_resistance_150_percent = 6,
    _damage_resistance_200_percent = 7,
    _damage_resistance_300_percent = 8,
    _damage_resistance_500_percent = 9,
    _damage_resistance_1000_percent = 10,
    _damage_resistance_2000_percent = 11,
    _damage_resistance_invulnerable = 12
};
enum e_shield_recharge_rate_percentage_setting
{
    _shield_recharge_rate_unchanged = 0,
    k_default_shield_recharge_rate_percentage = 7,
    _shield_recharge_rate_negative_25_percent = 1,
    _shield_recharge_rate_negative_10_percent = 2,
    _shield_recharge_rate_negative_5_percent = 3,
    _shield_recharge_rate_0_percent = 4,
    _shield_recharge_rate_50_percent = 5,
    _shield_recharge_rate_90_percent = 6,
    _shield_recharge_rate_100_percent = 7,
    _shield_recharge_rate_110_percent = 8,
    _shield_recharge_rate_200_percent = 9
};
enum e_vampirism_percentage_setting
{
    _vampirism_unchanged = 0,
    k_default_vampirism_percentage,
    _vampirism_10_percent,
    _vampirism_25_percent,
    _vampirism_50_percent,
    _vampirism_100_percent,
    k_vampirism_setting_count
};
enum e_headshot_immunity_setting
{
    _headshot_immunity_unchanged = 0,
    _headshot_immunity_on,
    k_default_headshot_immunity,
    k_number_of_headshot_immunity_settings
};
enum e_shield_multiplier_setting
{
    _shield_multiplier_unchanged = 0,
    _shield_multiplier_0x,
    k_default_shield_multiplier,
    _shield_multiplier_2x,
    _shield_multiplier_3x,
    _shield_multiplier_4x,
    k_number_of_shield_multiplier_levels
};
enum e_grenade_count_setting
{
    _grenade_count_unchanged = 0,
    _grenade_count_map_default,
    _grenade_count_0,
    k_default_grenade_count_setting = 1
};
enum e_damage_modifier_percentage_setting
{
    _damage_modifier_unchanged = 0,
    k_default_damage_modifier_percentage = 6,
    _damage_modifier_0_percent = 1,
    _damage_modifier_25_percent = 2,
    _damage_modifier_50_percent = 3,
    _damage_modifier_75_percent = 4,
    _damage_modifier_90_percent = 5,
    _damage_modifier_110_percent = 7,
    _damage_modifier_125_percent = 8,
    _damage_modifier_150_percent = 9,
    _damage_modifier_200_percent = 10,
    _damage_modifier_300_percent = 11,
    _damage_modifier_fatality = 12
};
enum e_recharging_grenades_setting
{
    _recharging_grenades_unchanged = 0,
    k_default_recharging_grenades_setting = 2
};
enum e_infinite_ammo_setting
{
    _infinite_ammo_unchanged = 0,
    k_default_infinite_ammo_setting,
    _infinite_ammo_on,
    k_number_of_infinite_ammo_settings
};
enum e_weapon_pickup_setting
{
    _weapon_pickup_unchanged = 0,
    _weapon_pickup_disallowed = 2,
    k_default_weapon_pickup_setting = 1
};
enum e_player_speed_setting
{
    _player_speed_unchanged = 0,
    k_default_player_speed = 5,
    _player_speed_25_percent = 1,
    _player_speed_50_percent = 2,
    _player_speed_75_percent = 3,
    _player_speed_90_percent = 4,
    _player_speed_110_percent = 6,
    _player_speed_125_percent = 7,
    _player_speed_150_percent = 8,
    _player_speed_200_percent = 9,
    _player_speed_300_percent = 10
};
enum e_player_gravity_setting
{
    _player_gravity_unchanged = 0,
    k_default_player_gravity = 3,
    _player_gravity_50_percent = 1,
    _player_gravity_75_percent = 2,
    _player_gravity_150_percent = 4,
    _player_gravity_200_percent = 5
};
enum e_vehicle_usage_setting
{
    _vehicle_use_unchanged = 0,
    _vehicle_use_none,
    _vehicle_use_passenger_only,
    k_vehicle_use_default,
    k_number_of_vehicle_usage_settings
};
enum e_active_camo_setting
{
    _active_camo_unchanged = 0,
    _active_camo_off = 1,
    k_default_active_camo_setting = _active_camo_off,
    _active_camo_poor = 2,
    _active_camo_good = 3,
    _active_camo_invisible = 4
};
enum e_waypoint_setting
{
    _waypoint_unchanged = 0,
    k_default_waypoint_setting = 2,
    _waypoint_allies = 2,
    _waypoint_all = 3
};
enum e_aura_setting
{
    _aura_unchanged = 0,
    k_default_aura_setting,
    _aura_team_color,
    _aura_black,
    _aura_white,
    k_number_of_aura_settings
};
enum e_forced_change_color_setting
{
    _forced_change_color_unchanged = 0,
    k_default_forced_change_color_setting,
    _forced_change_color_multiplayer_team_red,
    _forced_change_color_multiplayer_team_blue,
    _forced_change_color_multiplayer_team_green,
    _forced_change_color_multiplayer_team_yellow,
    _forced_change_color_multiplayer_team_purple,
    _forced_change_color_multiplayer_team_orange,
    _forced_change_color_multiplayer_team_brown,
    _forced_change_color_multiplayer_team_grey,
    _forced_change_color_extra1,
    _forced_change_color_extra2,
    _forced_change_color_extra3,
    _forced_change_color_extra4,
    k_number_of_forced_change_color_settings
};
enum e_motion_tracker_setting
{
    _motion_tracker_unchanged = 0,
    _motion_tracker_off,
    _motion_tracker_moving_friends_moving_neutral_vehicles,
    _motion_tracker_moving_friends_enemies_neutral_vehicles,
    _motion_tracker_all_friends_enemies_moving_neutral_vehicles,
    k_number_of_motion_tracker_settings,

    k_default_motion_tracker_setting = _motion_tracker_moving_friends_enemies_neutral_vehicles
};
enum e_motion_tracker_range_setting
{
    _motion_tracker_range_unchanged = 0,
    k_default_motion_tracker_range_setting = 3,
    _motion_tracker_range_10m = 1,
    _motion_tracker_range_15m = 2,
    _motion_tracker_range_25m = 3,
    _motion_tracker_range_50m = 4,
    _motion_tracker_range_75m = 5,
    _motion_tracker_range_100m = 6,
    _motion_tracker_range_150m = 7
};

struct s_player_trait_weapons {
    unsigned char damage_modifier_percentage_setting;
    unsigned char recharging_grenades_setting;
    unsigned char weapon_pickup_setting;
    unsigned char infinite_ammo_setting;
    long initial_primary_weapon;
    long initial_secondary_weapon;
    short initial_grenade_count_setting;
};

class c_player_trait_shield_vitality {
public:
    void set(const c_player_trait_shield_vitality *traits, bool force);
    float get_damage_resistance_percentage() const;
    float get_shield_recharge_rate_percentage() const;
    float get_maximum_shield_vitality() const;
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline bool equivalent(const c_player_trait_shield_vitality *traits) const {
        return (unsigned)m_damage_resistance_percentage_setting == (unsigned)traits->m_damage_resistance_percentage_setting
            && (unsigned)m_shield_recharge_rate_percentage_setting == (unsigned)traits->m_shield_recharge_rate_percentage_setting
            && (unsigned)m_vampirism_percentage_setting == (unsigned)traits->m_vampirism_percentage_setting
            && (unsigned)m_headshot_immunity_setting == (unsigned)traits->m_headshot_immunity_setting
            && (unsigned)m_shield_multiplier_setting == (unsigned)traits->m_shield_multiplier_setting;
    }
    __forceinline void initialize() {
        m_damage_resistance_percentage_setting = k_default_damage_resistance_percentage;
        m_shield_recharge_rate_percentage_setting = k_default_shield_recharge_rate_percentage;
        m_vampirism_percentage_setting = k_default_vampirism_percentage;
        m_headshot_immunity_setting = k_default_headshot_immunity;
        m_shield_multiplier_setting = k_default_shield_multiplier;
        memset(m_padding, 0, sizeof(m_padding));
    }
    __forceinline void set_damage_resistance_percentage_setting(long setting, bool force) {
        if ((unsigned long)setting <= _damage_resistance_invulnerable) { if (setting != _damage_resistance_unchanged || force) m_damage_resistance_percentage_setting = (e_damage_resistance_percentage_setting)setting; }
        else if (force) m_damage_resistance_percentage_setting = _damage_resistance_unchanged;
    }
    __forceinline void set_shield_recharge_rate_percentage_setting(long setting, bool force) {
        if ((unsigned long)setting <= _shield_recharge_rate_200_percent) { if (setting != _shield_recharge_rate_unchanged || force) m_shield_recharge_rate_percentage_setting = (e_shield_recharge_rate_percentage_setting)setting; }
        else if (force) m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_unchanged;
    }
    __forceinline void set_vampirism_percentage_setting(long setting, bool force) {
        if ((unsigned long)setting <= _vampirism_100_percent) { if (setting != _vampirism_unchanged || force) m_vampirism_percentage_setting = (e_vampirism_percentage_setting)setting; }
        else if (force) m_vampirism_percentage_setting = _vampirism_unchanged;
    }
    __forceinline void set_headshot_immunity_setting(long setting, bool force) {
        if ((unsigned long)setting <= 2) { if (setting != _headshot_immunity_unchanged || force) m_headshot_immunity_setting = (e_headshot_immunity_setting)setting; }
        else if (force) m_headshot_immunity_setting = _headshot_immunity_unchanged;
    }
    __forceinline void set_shield_multiplier_setting(long setting, bool force) {
        if ((unsigned long)setting <= _shield_multiplier_4x) { if (setting != _shield_multiplier_unchanged || force) m_shield_multiplier_setting = (e_shield_multiplier_setting)setting; }
        else if (force) m_shield_multiplier_setting = _shield_multiplier_unchanged;
    }
    __forceinline unsigned long get_damage_resistance_percentage_setting() const { return m_damage_resistance_percentage_setting; }
    __forceinline unsigned long get_shield_recharge_rate_percentage_setting() const { return m_shield_recharge_rate_percentage_setting; }
    __forceinline unsigned long get_vampirism_percentage_setting() const { return m_vampirism_percentage_setting; }
    __forceinline unsigned long get_headshot_immunity_setting() const { return m_headshot_immunity_setting; }
    __forceinline unsigned long get_shield_multiplier_setting() const { return m_shield_multiplier_setting; }
    __forceinline void clear() {
        m_damage_resistance_percentage_setting = _damage_resistance_unchanged;
        m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_unchanged;
        m_vampirism_percentage_setting = _vampirism_unchanged;
        m_headshot_immunity_setting = _headshot_immunity_unchanged;
        m_shield_multiplier_setting = _shield_multiplier_unchanged;
        memset(m_padding, 0, sizeof(m_padding));
    }

    c_enum<e_damage_resistance_percentage_setting, unsigned char, 0, 13> m_damage_resistance_percentage_setting;
    c_enum<e_shield_recharge_rate_percentage_setting, unsigned char, 0, 10> m_shield_recharge_rate_percentage_setting;
    c_enum<e_vampirism_percentage_setting, unsigned char, 0, 6> m_vampirism_percentage_setting;
    c_enum<e_headshot_immunity_setting, unsigned char, 0, 3> m_headshot_immunity_setting;
    c_enum<e_shield_multiplier_setting, unsigned char, 0, 6> m_shield_multiplier_setting;
    unsigned char m_padding[3];
};

class c_player_trait_weapons {
public:
    void set(const c_player_trait_weapons *traits, bool force);
    void set(const s_player_trait_weapons *traits, bool force);
    void set_initial_primary_weapon_absolute_index(char value, bool force);
    void set_initial_secondary_weapon_absolute_index(char value, bool force);
    void set_initial_primary_weapon(long value, bool force);
    void set_initial_secondary_weapon(long value, bool force);
    float get_damage_modifier_percentage() const;
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline bool get_weapon_pickup_allowed() const {
        e_weapon_pickup_setting setting = m_weapon_pickup_setting;
        return setting != _weapon_pickup_disallowed;
    }
    __forceinline bool equivalent(const c_player_trait_weapons *traits) const {
        return (unsigned)m_damage_modifier_percentage_setting == (unsigned)traits->m_damage_modifier_percentage_setting
            && (unsigned char)m_initial_primary_weapon_absolute_index == (unsigned char)traits->m_initial_primary_weapon_absolute_index
            && (unsigned char)m_initial_secondary_weapon_absolute_index == (unsigned char)traits->m_initial_secondary_weapon_absolute_index
            && (unsigned)m_initial_grenade_count_setting == (unsigned)traits->m_initial_grenade_count_setting
            && (unsigned)m_recharging_grenades_setting == (unsigned)traits->m_recharging_grenades_setting
            && (unsigned)m_infinite_ammo_setting == (unsigned)traits->m_infinite_ammo_setting
            && (unsigned)m_weapon_pickup_setting == (unsigned)traits->m_weapon_pickup_setting;
    }
    __forceinline void initialize() {
        m_damage_modifier_percentage_setting = k_default_damage_modifier_percentage;
        m_initial_primary_weapon_absolute_index = -1;
        m_initial_secondary_weapon_absolute_index = -1;
        m_initial_grenade_count_setting = k_default_grenade_count_setting;
        m_recharging_grenades_setting = k_default_recharging_grenades_setting;
        m_infinite_ammo_setting = k_default_infinite_ammo_setting;
        m_weapon_pickup_setting = k_default_weapon_pickup_setting;
    }
    __forceinline void clear() {
        m_damage_modifier_percentage_setting = _damage_modifier_unchanged;
        m_initial_primary_weapon_absolute_index = -2;
        m_initial_secondary_weapon_absolute_index = -2;
        m_initial_grenade_count_setting = _grenade_count_unchanged;
        m_recharging_grenades_setting = _recharging_grenades_unchanged;
        m_infinite_ammo_setting = _infinite_ammo_unchanged;
        m_weapon_pickup_setting = _weapon_pickup_unchanged;
    }
    __forceinline void set_damage_modifier_percentage_setting(long setting, bool force) {
        if ((unsigned long)setting <= _damage_modifier_fatality) { if (setting != _damage_modifier_unchanged || force) m_damage_modifier_percentage_setting = (e_damage_modifier_percentage_setting)setting; }
        else if (force) m_damage_modifier_percentage_setting = _damage_modifier_unchanged;
    }
    __forceinline void set_initial_grenade_count_setting(long setting, bool force) {
        if ((unsigned long)setting <= _grenade_count_0) { if (setting != _grenade_count_unchanged || force) m_initial_grenade_count_setting = (e_grenade_count_setting)setting; }
        else if (force) m_initial_grenade_count_setting = _grenade_count_unchanged;
    }
    __forceinline void set_infinite_ammo_setting(long setting, bool force) {
        if ((unsigned long)setting <= _infinite_ammo_on) { if (setting != _infinite_ammo_unchanged || force) m_infinite_ammo_setting = (e_infinite_ammo_setting)setting; }
        else if (force) m_infinite_ammo_setting = _infinite_ammo_unchanged;
    }
    __forceinline void set_recharging_grenades_setting(long setting, bool force) {
        if ((unsigned long)setting <= 2) { if (setting != _recharging_grenades_unchanged || force) m_recharging_grenades_setting = (e_recharging_grenades_setting)setting; }
        else if (force) m_recharging_grenades_setting = _recharging_grenades_unchanged;
    }
    __forceinline void set_weapon_pickup_allowed_setting(long setting, bool force) {
        if ((unsigned long)setting <= _weapon_pickup_disallowed) { if (setting != _weapon_pickup_unchanged || force) m_weapon_pickup_setting = (e_weapon_pickup_setting)setting; }
        else if (force) m_weapon_pickup_setting = _weapon_pickup_unchanged;
    }

    c_enum<e_grenade_count_setting, short, 0, 3> m_initial_grenade_count_setting;
    char m_initial_primary_weapon_absolute_index;
    char m_initial_secondary_weapon_absolute_index;
    c_enum<e_damage_modifier_percentage_setting, unsigned char, 0, 13> m_damage_modifier_percentage_setting;
    c_enum<e_recharging_grenades_setting, unsigned char, 0, 3> m_recharging_grenades_setting;
    c_enum<e_infinite_ammo_setting, unsigned char, 0, 3> m_infinite_ammo_setting;
    c_enum<e_weapon_pickup_setting, unsigned char, 0, 3> m_weapon_pickup_setting;
};

class c_player_trait_movement {
public:
    float get_speed() const;
    float get_gravity() const;
    void set(const c_player_trait_movement *traits, bool force);
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline bool equivalent(const c_player_trait_movement *traits) const {
        return (unsigned)m_speed_setting == (unsigned)traits->m_speed_setting
            && (unsigned)m_gravity_setting == (unsigned)traits->m_gravity_setting
            && (unsigned)m_vehicle_usage_setting == (unsigned)traits->m_vehicle_usage_setting;
    }
    __forceinline void set_speed_setting(long setting, bool force) {
        if ((unsigned long)setting <= _player_speed_300_percent) { if (setting != _player_speed_unchanged || force) m_speed_setting = (e_player_speed_setting)setting; }
        else if (force) m_speed_setting = _player_speed_unchanged;
    }
    __forceinline void set_gravity_setting(long setting, bool force) {
        if ((unsigned long)setting <= _player_gravity_200_percent) { if (setting != _player_gravity_unchanged || force) m_gravity_setting = (e_player_gravity_setting)setting; }
        else if (force) m_gravity_setting = _player_gravity_unchanged;
    }
    __forceinline void set_vehicle_usage_setting(long setting, bool force) {
        if ((unsigned long)setting <= 3) { if (setting != _vehicle_use_unchanged || force) m_vehicle_usage_setting = (e_vehicle_usage_setting)setting; }
        else if (force) m_vehicle_usage_setting = _vehicle_use_unchanged;
    }
    __forceinline void initialize() {
        m_speed_setting = k_default_player_speed;
        m_gravity_setting = k_default_player_gravity;
        m_vehicle_usage_setting = k_vehicle_use_default;
        m_padding = 0;
    }
    __forceinline void clear() {
        m_speed_setting = _player_speed_unchanged;
        m_gravity_setting = _player_gravity_unchanged;
        m_vehicle_usage_setting = _vehicle_use_unchanged;
        m_padding = 0;
    }

    c_enum<e_player_speed_setting, unsigned char, 0, 11> m_speed_setting;
    c_enum<e_player_gravity_setting, unsigned char, 0, 6> m_gravity_setting;
    c_enum<e_vehicle_usage_setting, unsigned char, 0, 4> m_vehicle_usage_setting;
    unsigned char m_padding;
};

class c_player_trait_appearance {
public:
    void set(const c_player_trait_appearance *traits, bool force);
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline bool equivalent(const c_player_trait_appearance *traits) const {
        return (unsigned)m_active_camo_setting == (unsigned)traits->m_active_camo_setting
            && (unsigned)m_waypoint_setting == (unsigned)traits->m_waypoint_setting
            && (unsigned)m_aura_setting == (unsigned)traits->m_aura_setting
            && (unsigned)m_forced_change_color_setting == (unsigned)traits->m_forced_change_color_setting;
    }
    __forceinline e_waypoint_setting get_waypoint_setting() const { return m_waypoint_setting; }
    __forceinline void set_active_camo_setting(long setting, bool force) {
        if ((unsigned long)setting <= _active_camo_invisible) { if (setting != _active_camo_unchanged || force) m_active_camo_setting = (e_active_camo_setting)setting; }
        else if (force) m_active_camo_setting = _active_camo_unchanged;
    }
    __forceinline void set_waypoint_setting(long setting, bool force) {
        if ((unsigned long)setting <= _waypoint_all) { if (setting != _waypoint_unchanged || force) m_waypoint_setting = (e_waypoint_setting)setting; }
        else if (force) m_waypoint_setting = _waypoint_unchanged;
    }
    __forceinline void set_aura_setting(long setting, bool force) {
        if ((unsigned long)setting <= _aura_white) { if (setting != _aura_unchanged || force) m_aura_setting = (e_aura_setting)setting; }
        else if (force) m_aura_setting = _aura_unchanged;
    }
    __forceinline void set_forced_change_color_setting(long setting, bool force) {
        if ((unsigned long)setting <= _forced_change_color_extra4) { if (setting != _forced_change_color_unchanged || force) m_forced_change_color_setting = (e_forced_change_color_setting)setting; }
        else if (force) m_forced_change_color_setting = _forced_change_color_unchanged;
    }
    __forceinline void initialize() {
        m_active_camo_setting = k_default_active_camo_setting;
        m_waypoint_setting = k_default_waypoint_setting;
        m_aura_setting = k_default_aura_setting;
        m_forced_change_color_setting = k_default_forced_change_color_setting;
    }
    __forceinline void clear() {
        m_active_camo_setting = _active_camo_unchanged;
        m_waypoint_setting = _waypoint_unchanged;
        m_aura_setting = _aura_unchanged;
        m_forced_change_color_setting = _forced_change_color_unchanged;
    }

    c_enum<e_active_camo_setting, unsigned char, 0, 5> m_active_camo_setting;
    c_enum<e_waypoint_setting, unsigned char, 0, 4> m_waypoint_setting;
    c_enum<e_aura_setting, unsigned char, 0, 5> m_aura_setting;
    c_enum<e_forced_change_color_setting, unsigned char, 0, 3> m_forced_change_color_setting;
};

class c_player_trait_sensors {
public:
    void set(const c_player_trait_sensors *traits, bool force);
    float get_motion_tracker_range_meters() const;
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline bool equivalent(const c_player_trait_sensors *traits) const {
        return (unsigned)m_motion_tracker_setting == (unsigned)traits->m_motion_tracker_setting
            && (unsigned)m_motion_tracker_range_setting == (unsigned)traits->m_motion_tracker_range_setting;
    }
    __forceinline void initialize() {
        m_motion_tracker_setting = k_default_motion_tracker_setting;
        m_motion_tracker_range_setting = k_default_motion_tracker_range_setting;
    }
    __forceinline void clear() {
        m_motion_tracker_setting = _motion_tracker_unchanged;
        m_motion_tracker_range_setting = _motion_tracker_range_unchanged;
    }
    __forceinline void set_motion_tracker_setting(long setting, bool force) {
        if ((unsigned long)setting <= _motion_tracker_all_friends_enemies_moving_neutral_vehicles) { if (setting != _motion_tracker_unchanged || force) m_motion_tracker_setting = (e_motion_tracker_setting)setting; }
        else if (force) m_motion_tracker_setting = _motion_tracker_unchanged;
    }
    __forceinline void set_motion_tracker_range_setting(long setting, bool force) {
        if ((unsigned long)setting <= _motion_tracker_range_150m) { if (setting != _motion_tracker_range_unchanged || force) m_motion_tracker_range_setting = (e_motion_tracker_range_setting)setting; }
        else if (force) m_motion_tracker_range_setting = _motion_tracker_range_unchanged;
    }

    c_enum<e_motion_tracker_setting, unsigned short, 0, 5> m_motion_tracker_setting;
    c_enum<e_motion_tracker_range_setting, unsigned short, 0, 8> m_motion_tracker_range_setting;
};

class c_player_traits {
public:
    void initialize();
    void set(const c_player_traits *traits, bool force);
    void set(const s_game_engine_player_traits *traits, bool force);
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

    __forceinline void clear() {
        m_shield_vitality.clear();
        m_weapons.clear();
        m_movement.clear();
        m_appearance.clear();
        m_sensors.clear();
    }
    // March inline getters (simulation_game_engine_player.obj): each returns its member's address
    __forceinline const c_player_trait_shield_vitality *get_shield_vitality_traits() const { return &m_shield_vitality; }
    __forceinline const c_player_trait_weapons *get_weapons_traits() const { return &m_weapons; }
    __forceinline const c_player_trait_movement *get_movement_traits() const { return &m_movement; }
    __forceinline const c_player_trait_appearance *get_appearance_traits() const { return &m_appearance; }
    __forceinline const c_player_trait_sensors *get_sensor_traits() const { return &m_sensors; }
    __forceinline c_player_trait_shield_vitality *get_shield_vitality_traits_writeable() { return &m_shield_vitality; }
    __forceinline c_player_trait_weapons *get_weapons_traits_writeable() { return &m_weapons; }
    __forceinline c_player_trait_movement *get_movement_traits_writeable() { return &m_movement; }
    __forceinline c_player_trait_appearance *get_appearance_traits_writeable() { return &m_appearance; }
    __forceinline c_player_trait_sensors *get_sensor_traits_writeable() { return &m_sensors; }

    c_player_trait_shield_vitality m_shield_vitality;
    c_player_trait_weapons m_weapons;
    c_player_trait_movement m_movement;
    c_player_trait_appearance m_appearance;
    c_player_trait_sensors m_sensors;
};

typedef char player_traits_size_shield[(sizeof(c_player_trait_shield_vitality) == 8) ? 1 : -1];
typedef char player_traits_size_weapons[(sizeof(c_player_trait_weapons) == 8) ? 1 : -1];
typedef char player_traits_size_movement[(sizeof(c_player_trait_movement) == 4) ? 1 : -1];
typedef char player_traits_size_appearance[(sizeof(c_player_trait_appearance) == 4) ? 1 : -1];
typedef char player_traits_size_sensors[(sizeof(c_player_trait_sensors) == 4) ? 1 : -1];
typedef char player_traits_size_all[(sizeof(c_player_traits) == 0x1c) ? 1 : -1];

#endif // GAME_PLAYER_TRAITS_H
