#ifndef INTERFACE_CHUD_CHUD_MESSAGING_MANAGER_H
#define INTERFACE_CHUD_CHUD_MESSAGING_MANAGER_H

#include <stddef.h>
#include "interface/chud/chud_message_types.h"
#include "game/game_time_types.h"
#include "interface/chud/chud_message_context_types.h"

enum { k_medal_count = 4 };
enum { k_normal_message_count = 5 };
enum { k_normal_message_buffer_size = 96 };

struct s_state_message
{
    wchar_t text[k_normal_message_buffer_size];
    long : 32;
    long active_ticks;
    unsigned char precached;
    long precached_time;
    bool valid;
    float character_scale;
    float alpha;
    float flash;
};

struct c_chud_messaging_manager
{
    enum e_chud_state_text_placement
    {
        _chud_state_text_right = 0,
        _chud_state_text_left,
        _chud_state_text_bottom_state,
        _chud_state_text_bottom_primary,
        k_chud_state_placement_count
    };

    struct s_medal
    {
        bool valid;
        long medal_index;
        long post_time;
        long update_time;
        unsigned char updated;
        float desired_slot_index;
        float current_slot_index;
        float horizontal_offset;
        float alpha;
    };

    s_medal m_medals[k_medal_count];
    s_normal_message m_normal_messages[k_normal_message_count];
    s_state_message m_state_messages[4];

    __forceinline long get_new_message_index()
    {
        long index = -1;
        long oldest_time = game_time_globals->time + 1;
        long oldest_index = -1;
        for (long message_index = 0; message_index < k_normal_message_count; message_index++)
        {
            s_normal_message *message = &m_normal_messages[message_index];
            if (!message->valid)
            {
                index = message_index;
                break;
            }
            else if (message->post_time < oldest_time)
            {
                oldest_time = message->post_time;
                oldest_index = message_index;
            }
        }
        if (index == -1)
        {
            index = oldest_index;
        }
        return index;
    }

    void post(const wchar_t *buffer, e_chud_message_context context);
    void post_medal(long skin_index, long medal_value);
private:
    void update_medals(long);
public:
    void clear_messages();
    void draw(long user_index);
    __forceinline void clear_medals()
    {
        for (long i = 0; i < 4; i++)
            m_medals[i].valid = false;
    }
    __forceinline void reset()
    {
        clear_messages();
        clear_medals();
    }
    __forceinline void update(long user_index);
private:
    void update_state_messages(long user_index);
public:
    void set_state_text_from_buffer(const wchar_t *text, long value, long unused, long index);
private:

};

typedef char chud_text_entry_size[(sizeof(s_state_message) == 0xe0) ? 1 : -1];
typedef char chud_text_entry_valid_offset[(offsetof(s_state_message, valid) == 0xd0) ? 1 : -1];
typedef char chud_manager_state_messages_offset[(offsetof(c_chud_messaging_manager, m_state_messages) == 0x518) ? 1 : -1];
typedef char chud_messaging_manager_size[(sizeof(c_chud_messaging_manager) == 0x898) ? 1 : -1];

#endif
