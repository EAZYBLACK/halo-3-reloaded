// interfacelibxbox/user_interface_objectives.obj: from the records 0x211d60 0x495878 0x495888 0x4959c8 0x495b10 0x495c00 0x495cf0 0x495d90 0x495da8
// @compiler xdk6130
#include "scenario/scenario.h"
#include "multithreading/thread_tls.h"
// @flags /TP /O2
#include "memory/static_arrays.h"
#include "cache/restricted_memory_regions.h"
#include "text/unicode.h"
#include "interface/user_interface_objectives.h"
#include "game/player_control_deterministic_globals.h"
#include "interface/gui_location_manager.h"
#include "interface/user_interface_objectives_allocator.h"
#include "scenario/scenario_tag.h"
#include "cseries/language.h"
#include "text/text_group.h"
#include "memory/tls_data_arrays.h"
#include "cache/restricted_memory_layout.h"

#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"
#include "tag_files/string_ids.h"

// @address 0x120203c g_objectives
extern "C" {
__declspec(thread) s_current_objective_state *g_objectives;
}

// @address 0x1bafe8 ?ustrnzcat@@YAPA_WPA_WPB_WJ@Z
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z


// @address 0x50568 k_objectives_line_break
// @rdata 0x82050568..0x82050570
const wchar_t k_objectives_line_break[] = { 0x000d, 0x000a, 0x0000, 0x0000 };
// @rdata-end

static __forceinline scenario *user_interface_objectives_scenario() { return global_scenario; }

void __tls_set_g_player_control_globals_deterministic_allocator(void *new_address)
{
    g_player_control_globals_deterministic = (s_player_control_globals_deterministic *)new_address;
}

// @address 0x4acb68 __tls_set_g_objectives_allocator
void __tls_set_g_objectives_allocator(void *new_address)
{
    g_objectives = (s_current_objective_state *)new_address;
}

// @address 0x4ace00 ?primary_objectives_string_id_from_index@@YAJJ@Z
long primary_objectives_string_id_from_index(long index)
{
    long result = _string_id_empty_string;
    switch (index) {
    case 0:
        result = _string_id_gui__primary_objective_1;
        break;
    case 1:
        result = _string_id_gui__primary_objective_2;
        break;
    case 2:
        result = _string_id_gui__primary_objective_3;
        break;
    case 3:
        result = _string_id_gui__primary_objective_4;
        break;
    case 4:
        result = _string_id_gui__primary_objective_5;
        break;
    case 5:
        result = _string_id_gui__primary_objective_6;
        break;
    case 6:
        result = _string_id_gui__primary_objective_7;
        break;
    case 7:
        result = _string_id_gui__primary_objective_8;
        break;
    case 8:
        result = _string_id_gui__primary_objective_9;
        break;
    case 9:
        result = _string_id_gui__primary_objective_10;
        break;
    }
    return result;
}

// @address 0x4acef0 ?secondary_objectives_string_id_from_index@@YAJJ@Z
long secondary_objectives_string_id_from_index(long index)
{
    long result = _string_id_empty_string;
    switch (index) {
    case 0:
        result = _string_id_gui__secondary_objective_1;
        break;
    case 1:
        result = _string_id_gui__secondary_objective_2;
        break;
    case 2:
        result = _string_id_gui__secondary_objective_3;
        break;
    case 3:
        result = _string_id_gui__secondary_objective_4;
        break;
    case 4:
        result = _string_id_gui__secondary_objective_5;
        break;
    case 5:
        result = _string_id_gui__secondary_objective_6;
        break;
    case 6:
        result = _string_id_gui__secondary_objective_7;
        break;
    case 7:
        result = _string_id_gui__secondary_objective_8;
        break;
    case 8:
        result = _string_id_gui__secondary_objective_9;
        break;
    case 9:
        result = _string_id_gui__secondary_objective_10;
        break;
    }
    return result;
}

// @address 0x4acfe0 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_objectives_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_objectives_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, type, size, 0,
      __tls_set_g_objectives_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_update_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_update_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_objectives = (s_current_objective_state *)address;
  return restricted_region_get_member_address(k_game_state_update_region, member_index);
}


// @address 0x4ad098 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_objectives_allocator@@YAXPAX@Z@@UAAXPAX@Z
template <> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_objectives_allocator>::deallocate(void *memory)
{
    long value = m_member_index;
    g_objectives = 0;
    restricted_region_free_member(k_game_state_update_region, value);
}

// @address 0x4ad080 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_objectives_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_objectives_allocator>::allocate(unsigned int size, const char *name)
{
    return (void *)reserve_memory(name, "", size, 0);
}

// @address 0x4accb8 ?user_interface_build_secondary_objectives_text@@YAXPAV?$c_static_wchar_string@$0BAA@@@@Z
void user_interface_build_secondary_objectives_text(c_static_wchar_string<256> *objective_text)
{
    long list = user_interface_objectives_scenario()->objectives.index;
    objective_text->clear();
    if (list != -1)
    {
        long index = 0;
        e_language language = g_current_language;
        e_language call_language = g_current_language;
        do
        {
            if ((unsigned long)index <= 9)
            {
                int state = g_objectives->secondary_objective_states[index];
                if (state != _objective_state_hidden)
                {
                    c_static_wchar_string<256> line;
                    line.clear();
                    if (state == _objective_state_shown)
                    {
                        wchar_t s[3] = { 0x2610, 32, 0 };
                        objective_text->append(s);
                    }
                    else if (state == _objective_state_unavailable)
                    {
                        wchar_t s[3] = { 0x2717, 32, 0 };
                        objective_text->append(s);
                    }
                    else
                    {
                        wchar_t s[3] = { 0x2611, 32, 0 };
                        objective_text->append(s);
                    }
                    int string_id = secondary_objectives_string_id_from_index(index);
                    if (call_language == -1)
                    {
                        unsigned long xbox_language = XTLGetLanguage();
                        language = ::get_e_language_from_xbox_language(xbox_language);
                        g_current_language = language;
                        call_language = language;
                    }
                    call_language = language;
                    string_list_get_normal_string_by_language(list, string_id, language, &line);
                    wchar_t *line_end = ustrnzcat(objective_text->m_string, line.m_string, 256);
                    objective_text->m_string[255] = 0;
                    ustrnzcat(line_end, k_objectives_line_break, 256);
                    objective_text->m_string[255] = 0;
                }
            }
            index++;
        } while (index < 10);
    }
}

// @address 0x4acb78 ?user_interface_build_primary_objectives_text@@YAXPAV?$c_static_wchar_string@$0BAA@@@@Z
void user_interface_build_primary_objectives_text(c_static_wchar_string<256> *objective_text)
{
    long list = user_interface_objectives_scenario()->objectives.index;
    objective_text->clear();
    if (list != -1)
    {
        long index = 0;
        e_language language = g_current_language;
        e_language call_language = g_current_language;
        do
        {
            if ((unsigned long)index <= 9)
            {
                int state = g_objectives->primary_objective_states[index];
                if (state != _objective_state_hidden)
                {
                    c_static_wchar_string<256> line;
                    line.clear();
                    if (state == _objective_state_shown)
                    {
                        wchar_t s[3] = { 0x2610, 32, 0 };
                        objective_text->append(s);
                    }
                    else if (state == _objective_state_unavailable)
                    {
                        wchar_t s[3] = { 0x2717, 32, 0 };
                        objective_text->append(s);
                    }
                    else
                    {
                        wchar_t s[3] = { 0x2611, 32, 0 };
                        objective_text->append(s);
                    }
                    int string_id = primary_objectives_string_id_from_index(index);
                    if (call_language == -1)
                    {
                        language = ::get_e_language_from_xbox_language(XTLGetLanguage());
                        g_current_language = language;
                        call_language = language;
                    }
                    string_list_get_normal_string_by_language(list, string_id, language, &line);
                    wchar_t *line_end = ustrnzcat(objective_text->m_string, line.m_string, 256);
                    objective_text->m_string[255] = 0;
                    ustrnzcat(line_end, k_objectives_line_break, 256);
                    objective_text->m_string[255] = 0;
                }
            }
            index++;
        } while (index < 10);
    }
}


c_objectives_allocation_manager g_objectives_allocator;

// 0x827c341c bytes: 01 00 00 00 00 00 00 00 00 00 00 00 FF FF FF FF 00 00 00 1E
// @address 0x7e3e7c g_lobby_location_manager
c_gui_location_manager g_lobby_location_manager = { true, c_gui_location_manager::_location_mode_unset, false, 0xFFFFFFFF, 30 };
