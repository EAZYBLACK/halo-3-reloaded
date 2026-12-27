// port/sdk/input (all hosts): the line being typed into the text chat (text_chat.h).
#include "text_chat.h"

#include "../xam/guide.h"

static struct {
    volatile int lock;
    int allowed;                                   // PORT_TEXT_CHAT_* bits
    int typing, team;
    int fresh;                                     // no key pressed yet: the opening key may still auto-repeat
    int length;
    unsigned short text[PORT_TEXT_CHAT_LENGTH + 1];
    int sent_length, sent_team;                    // the line Enter sent, until the game takes it
    unsigned short sent[PORT_TEXT_CHAT_LENGTH + 1];
} g_chat;

static void chat_lock(void)
{
    while (__atomic_exchange_n(&g_chat.lock, 1, __ATOMIC_ACQUIRE))
        ;
}

static void chat_unlock(void) { __atomic_store_n(&g_chat.lock, 0, __ATOMIC_RELEASE); }

// Under the lock.
static void chat_close(void)
{
    __atomic_store_n(&g_chat.typing, 0, __ATOMIC_RELEASE);
    g_chat.length = 0;
    g_chat.text[0] = 0;
}

static int copy_line(unsigned short *out, int capacity, const unsigned short *text, int length)
{
    if (capacity <= 0)
        return 0;
    if (length > capacity - 1)
        length = capacity - 1;
    for (int i = 0; i < length; i++)
        out[i] = text[i];
    out[length] = 0;
    return length;
}

PORT_MS_ABI void port_text_chat_allow(int chats)
{
    chat_lock();
    g_chat.allowed = chats;
    if (g_chat.typing && !(chats & (g_chat.team ? PORT_TEXT_CHAT_TEAM : PORT_TEXT_CHAT_ALL)))
        chat_close();
    if (chats == 0)
        g_chat.sent_length = 0;
    chat_unlock();
}

PORT_MS_ABI int port_text_chat_entry(unsigned short *text, int capacity, int *team)
{
    chat_lock();
    const int typing = g_chat.typing;
    if (typing) {
        copy_line(text, capacity, g_chat.text, g_chat.length);
        *team = g_chat.team;
    }
    chat_unlock();
    return typing;
}

PORT_MS_ABI int port_text_chat_take(unsigned short *text, int capacity, int *team)
{
    chat_lock();
    const int length = g_chat.sent_length > 0 ? copy_line(text, capacity, g_chat.sent, g_chat.sent_length) : 0;
    *team = g_chat.sent_team;
    g_chat.sent_length = 0;
    chat_unlock();
    return length;
}

void port_text_chat_open(int team)
{
    chat_lock();
    team = team && (g_chat.allowed & PORT_TEXT_CHAT_TEAM);
    if (!g_chat.typing && (g_chat.allowed & (team ? PORT_TEXT_CHAT_TEAM : PORT_TEXT_CHAT_ALL))) {
        g_chat.team = team != 0;
        g_chat.fresh = 1;
        g_chat.length = 0;
        g_chat.text[0] = 0;
        __atomic_store_n(&g_chat.typing, 1, __ATOMIC_RELEASE);
    }
    chat_unlock();
}

int port_text_chat_in_menus(void)
{
    chat_lock();
    const int in_menus = (g_chat.allowed & PORT_TEXT_CHAT_IN_MENUS) != 0;
    chat_unlock();
    return in_menus;
}

void port_text_chat_cancel(void)
{
    chat_lock();
    chat_close();
    chat_unlock();
}

int port_text_chat_typing(void) { return __atomic_load_n(&g_chat.typing, __ATOMIC_ACQUIRE); }

// Characters a message may hold, as the game keeps them (text_chat_clean): | starts an escape where Halo 3 draws text.
static int chat_character(unsigned long c)
{
    return c != '|' && ((c >= 0x20 && c < 0x7f) || (c >= 0xa0 && c < 0x100));
}

int port_text_chat_key(int key, unsigned long character, int action)
{
    if (!port_text_chat_typing())
        return 0;
    if (action == GUIDE_KEY_RELEASED)
        return 1;
    chat_lock();
    if (g_chat.typing && !(action == GUIDE_KEY_REPEATED && g_chat.fresh)) {
        g_chat.fresh = 0;
        switch (key) {
        case GUIDE_KEY_CHARACTER:
            if (chat_character(character) && g_chat.length < PORT_TEXT_CHAT_LENGTH) {
                g_chat.text[g_chat.length++] = (unsigned short)character;
                g_chat.text[g_chat.length] = 0;
            }
            break;
        case GUIDE_KEY_ERASE:
            if (g_chat.length > 0)
                g_chat.text[--g_chat.length] = 0;
            break;
        case GUIDE_KEY_ACCEPT:
            if (action != GUIDE_KEY_PRESSED)
                break;
            while (g_chat.length > 0 && g_chat.text[g_chat.length - 1] == ' ')
                g_chat.length--;
            if (g_chat.length > 0) {
                g_chat.sent_length = copy_line(g_chat.sent, PORT_TEXT_CHAT_LENGTH + 1, g_chat.text, g_chat.length);
                g_chat.sent_team = g_chat.team;
            }
            chat_close();
            break;
        case GUIDE_KEY_BACK:
        case GUIDE_KEY_CLOSE:
            chat_close();
            break;
        default:
            break;
        }
    }
    chat_unlock();
    return 1;
}
