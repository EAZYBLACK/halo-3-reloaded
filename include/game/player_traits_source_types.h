#ifndef GAME_PLAYER_TRAITS_SOURCE_TYPES_H
#define GAME_PLAYER_TRAITS_SOURCE_TYPES_H

struct s_player_trait_shield_vitality
{
    unsigned char damage_resistance_percentage_setting;
    unsigned char shield_multiplier_setting;
    unsigned char shield_recharge_rate_percentage_setting;
    unsigned char headshot_immunity_setting;
    unsigned char vampirism_percentage_setting;
};
struct s_player_trait_movement
{
    unsigned char speed_setting;
    unsigned char gravity_setting;
    unsigned char vehicle_usage_setting;
};
struct s_player_trait_sensors
{
    long motion_tracker_setting;
    long motion_tracker_range_setting;
};

#endif
