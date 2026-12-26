// interfacelibxbox/gui_game_browser_search_criteria.obj: from the records 0x4e8238
// @flags /TP /O2
// @address 0x501eb8 ?get_camera_settings_block@c_gui_model_widget@@QAAPAUs_model_widget_camera_settings_block@@XZ

#include "tag_files/string_ids.h"
#include "interface/gui_screens/game_browser/gui_game_browser_search_criteria.h"
#include "interface/gui_model_widget_types.h"
#include "interface/player_model_choice.h"
__forceinline s_model_widget_camera_settings_block *c_gui_model_widget::find_model_element(long key)
{
  s_model_widget_camera_settings_block *result = 0;
  for (unsigned long i = 0; i < 2; i++) {
    if (m_definition.camera_settings[i].name == key) {
      result = &m_definition.camera_settings[i];
      break;
    }
  }
  return result;
}

// The slot whose identifier matches the mode's key (197, 198 or the stored one), else the first slot.
s_model_widget_camera_settings_block *c_gui_model_widget::get_camera_settings_block()
{
  long key;
  switch (m_player_appearance.player_model_choice) {
  case _player_model_choice_spartan:
    key = _string_id_global__masterchief;
    break;
  case _player_model_choice_elite:
    key = _string_id_global__dervish;
    break;
  default:
    key = m_name;
    break;
  }
  s_model_widget_camera_settings_block *result = m_definition.camera_settings;
  s_model_widget_camera_settings_block *slot = find_model_element(key);
  if (slot)
    result = slot;
  return result;
}
