// blamlibxbox/animation_search_path_iterator.obj: from the records 0xe8a20
// @flags /TP /O2 /Oc

#include "tag_files/string_ids.h"
#include "cseries/cseries.h"
#include "animations/animation_search_path_iterator.h"

// @address 0xf8878 ?get_next_weapon_type@c_animation_search_path_iterator@@QAAPBVc_weapon_type@@PAJ00@Z
const c_weapon_type *c_animation_search_path_iterator::get_next_weapon_type(
    long *result_mode, long *result_weapon_class, long *result_weapon_type)
{
    const c_weapon_type *result = 0;
    while (!result && m_search_bit_flags < 8)
    {
        unsigned long state = m_search_bit_flags;
        if (!m_current_mode)
        {
            bool skip = false;
            if (TEST_BIT(state, _animation_mode_bit))
            {
                if (m_desired_mode_name != _string_id_global__any)
                    *result_mode = _string_id_global__any;
                else
                    skip = true;
            }
            else
            {
                *result_mode = m_desired_mode_name;
            }
            if (!skip)
            {
                m_current_mode = m_graph->find_mode(*result_mode);
                m_current_weapon_class = 0;
            }
        }
        const c_animation_mode *mode = m_current_mode;
        if (mode)
        {
            if (!m_current_weapon_class)
            {
                bool skip = false;
                if (TEST_BIT(state, _weapon_class_bit))
                {
                    if (m_desired_weapon_class != _string_id_global__any)
                        *result_weapon_class = _string_id_global__any;
                    else
                        skip = true;
                }
                else
                {
                    *result_weapon_class = m_desired_weapon_class;
                }
                if (!skip)
                    m_current_weapon_class = mode->find_class(*result_weapon_class);
            }
            const c_weapon_class *weapon_class = m_current_weapon_class;
            if (weapon_class)
            {
                bool skip = false;
                if (TEST_BIT(state, _weapon_name_bit))
                {
                    if (m_desired_weapon_type != _string_id_global__any)
                        *result_weapon_type = _string_id_global__any;
                    else
                        skip = true;
                }
                else
                {
                    *result_weapon_type = m_desired_weapon_type;
                }
                if (!skip)
                    result = weapon_class->find_type(*result_weapon_type);
                m_search_bit_flags = state + 1;
                if (!TEST_BIT(m_search_bit_flags, _weapon_name_bit))
                {
                    m_current_weapon_class = 0;
                    if (!TEST_BIT(m_search_bit_flags, _weapon_class_bit))
                        m_current_mode = 0;
                }
            }
            else
            {
                m_search_bit_flags = state + 2;
                m_search_bit_flags &= ~FLAG(_weapon_name_bit);
                if (!TEST_BIT(m_search_bit_flags, _weapon_class_bit))
                    m_current_mode = 0;
            }
        }
        else
        {
            m_search_bit_flags = state + 4;
            m_search_bit_flags &= ~FLAG(_weapon_class_bit);
            m_search_bit_flags &= ~FLAG(_weapon_name_bit);
            m_current_weapon_class = 0;
        }
    }
    return result;
}
