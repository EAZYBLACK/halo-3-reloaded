#ifndef OBJECTS_DAMAGE_SECTION_RESPONSE_H
#define OBJECTS_DAMAGE_SECTION_RESPONSE_H

struct s_model_damage_info;
struct s_damage_owner;
struct s_damage_response_data;

extern "C" void damage_section_response_fire(const s_model_damage_info *model_damage_info, long object_index,
    const s_damage_owner *damage_owner, unsigned char damage_reporting_info, long damage_section_index, long response_index,
    s_damage_response_data *response_data);

#endif
