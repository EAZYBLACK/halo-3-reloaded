// blamlibxbox/data_mining.obj: from the records 0x2197a0
// @flags /TP /O2
#include "cseries/data_mining_event_types.h"

// @address 0x22a290 ??0c_datamine@@QAA@JPBDJZZ
c_datamine::c_datamine(long priority, const char *event_name, long category_count, ...)
{
    this->m_priority = priority;
    this->m_category_count = 0;
    format = 0;
    m_external_game_info = 0;
    m_event_buffer = 0;
    position = 0;
}
