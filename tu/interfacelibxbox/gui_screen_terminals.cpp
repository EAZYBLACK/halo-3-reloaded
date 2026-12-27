// interfacelibxbox/gui_screen_terminals.obj: from the records 0x495dc8 0x495e50 0x495f90 0x4964c0 0x4969f8 0x496c30 0x496fe8 0x497108 0x497388 0x497418
// @flags /TP /O2 /Oc
#include "interface/gui_widget_types.h"
#include "interface/gui_screen_widget_legacy.h"
// @address 0x1201e7c players_globals
// @address 0x49d280 ?update@c_gui_screen_widget@@UAAXK@Z
#include <new>
#include "interface/gui_custom_bitmap_widget.h"
#include "game/game_time_inline.h"
#include <stddef.h>
#include <string.h>
#include "game/game_globals_storage.h"
#include "interface/gui_widget.h"
// @address 0x4adce8 ?update@c_gui_screen_terminal@@UAAXK@Z
// @address 0x4ae2d8 gui_screen_terminal_test_screen_index
// @address 0x4ad140 get_error_text
// @address 0x4ae678 ?handle_controller_input_message@c_gui_screen_terminal@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4ae708 ?apply_initial_state@c_load_start_menu_pane_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
// @address 0x4ad0b8 ?create_bitmap_widget@c_gui_screen_terminal@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
// @address 0x5000a8 ??0c_gui_bitmap_widget@@QAA@XZ
// @address 0x4a9128 ??0c_gui_custom_bitmap_widget@@QAA@XZ
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x4a0b10 ?set_visible@c_gui_widget@@QAAX_N@Z
// @address 0x20d7c0 ?unspatialized_impulse_sound_new@@YAJJM@Z
// @address 0x49d400 ?handle_controller_input_message@c_gui_screen_widget@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x20e1d8 ?game_sound_impulse_new_internal@@YAJJPAUs_game_sound_impulse_internal_parameters@@@Z
#include "cseries/cseries.h"
#include <math.h>
#include <stdlib.h>
#include <ppcintrinsics.h>
#include "interface/user_interface_messages.h"
// Bungie's bit-vector macros (March: BIT_VECTOR_SET_FLAG / BIT_VECTOR_TEST_FLAG inside c_static_flags_no_init).
// Declaration debt: they belong in cseries/cseries.h beside FLAG/TEST_BIT; unit-local until that header takes them.
#define BIT_VECTOR_SIZE_IN_LONGS(count) (((count) + 31) >> 5)
#define BIT_VECTOR_SIZE_IN_BYTES(count) (BIT_VECTOR_SIZE_IN_LONGS(count) * sizeof(unsigned long))
#define BIT_VECTOR_SET_FLAG(vector, bit, enable) ((enable) ? ((vector)[(bit) >> 5] |= FLAG((bit) & 31)) : ((vector)[(bit) >> 5] &= ~FLAG((bit) & 31)))
#define BIT_VECTOR_TEST_FLAG(vector, bit) (((vector)[(bit) >> 5] & FLAG((bit) & 31)) != 0)
#include "interface/user_interface_memory.h"
#include "sound/game_sound.h"
#include "text/unicode.h"
#include "tag_files/tag_types.h"
#include "interface/gui_screens/terminals/gui_screen_terminals.h"
#include "text/text_group.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/c_gui_text_widget.h"
#include "cache/cache_files.h"
#include "objects/object_header.h"
#include "devices/device_terminals.h"
#include "tag_files/tag_groups.h"
#include "sound/game_sound_impulse_parameters.h"


#include "interface/c_gui_screen_widget.h"


// The source payload follows the 0x3c-byte load-screen message prefix.
#include "interface/gui_screens/start_menu/load_start_menu_pane_message.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "tag_files/string_ids.h"

typedef c_static_wchar_string<1024> c_static_wchar_string_1024;

// @rdata 0x82024774..0x82024880
static const long k_gui_screen_terminals_progress_names[5] = {_string_id_gui__error_window0, _string_id_gui__error_window1, _string_id_gui__error_window2, _string_id_gui__error_window3, _string_id_gui__error_window4};
static const long k_gui_screen_terminals_text_names[5] = {_string_id_gui__error_text0, _string_id_gui__error_text1, _string_id_gui__error_text2, _string_id_gui__error_text3, _string_id_gui__error_text4};
static const bool k_gui_screen_terminals_bottom_aligned[8] = {true, true, false, true, false, true, false, false};
static const long k_gui_screen_terminals_string_names_a[11] = {
    _string_id_gui__error0, _string_id_gui__error1, _string_id_gui__error2, _string_id_gui__error3, _string_id_gui__error4, _string_id_gui__error5, _string_id_gui__error6, _string_id_gui__error7, _string_id_gui__error8, _string_id_gui__error9, _string_id_gui__error10};
static const long k_gui_screen_terminals_string_names_b[29] = {
    _string_id_gui__window0, _string_id_gui__window1, _string_id_gui__window2, _string_id_gui__window3, _string_id_gui__window4, _string_id_gui__window5, _string_id_gui__window6, _string_id_gui__window7, _string_id_gui__window8, _string_id_gui__window9,
    _string_id_gui__window10, _string_id_gui__window11, _string_id_gui__window12, _string_id_gui__window13, _string_id_gui__story0, _string_id_gui__story1, _string_id_gui__story2, _string_id_gui__story3, _string_id_gui__story4, _string_id_gui__story5,
    _string_id_gui__story6, _string_id_gui__story7, _string_id_gui__story8, _string_id_gui__story9, _string_id_gui__story10, _string_id_gui__story11, _string_id_gui__story12, _string_id_gui__story13, _string_id_gui__story14};
static const long k_gui_screen_terminals_icon_names_a[3] = {_string_id_gui__military, _string_id_gui__public, _string_id_gui__private};
static const long k_gui_screen_terminals_icon_names_b[10] = {
    _string_id_gui__military, _string_id_gui__public, _string_id_gui__private, _string_id_gui__librarian, _string_id_gui__didact, _string_id_gui__mendicant, _string_id_gui__offensive, _string_id_gui__gravemind, _string_id_gui__fleet, _string_id_gui__spark};
static const short k_gui_screen_terminals_string_counts[4] = {0, 5, 11, 15};
// @rdata-end









c_gui_bitmap_widget *c_gui_screen_terminal::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__terminals_images) {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_custom_bitmap_widget), 0, 0);
        if (memory != 0) {
            return new (memory) c_gui_custom_bitmap_widget();
        }
    } else {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_bitmap_widget), 0, 0);
        if (memory != 0) {
            return new (memory) c_gui_bitmap_widget();
        }
    }
    return 0;
}

extern "C" bool get_error_text(long tag_index, short index, short page_index, c_static_wchar_string_1024 *text)
{
    bool result = false;
    const long *table;
    long slot;
    long string_id;
    do
    {
        if (tag_index == -1) {
            break;
        }
        if (page_index == 0) {
            if (index < 0 || index >= 11) {
                break;
            }
            table = k_gui_screen_terminals_string_names_a;
            slot = index;
        } else {
            if (page_index < 0 || page_index >= 14 || index != 0) {
                break;
            }
            table = k_gui_screen_terminals_string_names_b;
            slot = page_index;
        }
        string_id = table[slot];
        if (string_id == -1 || !multilingual_unicode_string_list_test_string(tag_index, string_id)) {
            break;
        }
        if (text != 0) {
            result = string_list_get_interface_string(tag_index, string_id, text);
        } else {
            result = true;
        }
    } while (false);
    return result;
}

// @address 0x74fe18 ?screen_state_names@@3PAPBJA
#if !defined(_XBOX) || defined(__clang__)
static const long k_gui_screen_terminals_state_1_string_names[5] = {_string_id_gui__dummy0, _string_id_gui__dummy1, _string_id_gui__dummy2, _string_id_gui__dummy3, _string_id_gui__dummy4};
// State 3 reads the fifteen names that follow the fourteen string_names_b entries.
const long *screen_state_names[4] = {
    NULL,
    k_gui_screen_terminals_state_1_string_names,
    k_gui_screen_terminals_string_names_a,
    k_gui_screen_terminals_string_names_b + 14,
};
#endif

// @address 0x7e98a0 k_terminal_first_page_text_rate
float k_terminal_first_page_text_rate = 0.065f;

// @rdata 0x82022894
static const float k_gui_screen_terminals_text_rate = 0.05f;
// @rdata 0x820222ec
static const float k_gui_screen_terminals_one = 1.0f;

static const wchar_t *next_newline(const wchar_t *start, const wchar_t *current, short length)
{
    const wchar_t *result = 0;
    while (current - start < length - 1)
    {
        if (current[0] == L'|' && current[1] == L'n')
        {
            result = current;
            break;
        }
        current++;
    }
    return result;
}

static short terminal_page_index(short page_number)
{
    return (short)((page_number - 1) % 4 + 1);
}

static c_gui_widget *terminal_get_child_group_widget(c_gui_screen_terminal *terminal, long name)
{
    return ((c_gui_widget *)terminal)->get_child_widget(_gui_group, name);
}

static c_gui_text_widget *terminal_get_child_text_widget(c_gui_screen_terminal *terminal, long name)
{
    return (c_gui_text_widget *)((c_gui_widget *)terminal)->get_child_widget(_gui_text, name);
}

// @address 0x4ad280 gui_screen_terminal_update_text_scroll
void gui_screen_terminal_update_text_scroll(c_gui_screen_terminal *terminal, long current_time)
{
    long string_list = -1;
    game_globals_storage *game_globals = tls_game_globals();
    terminal_definition *definition = (terminal_definition *)tag_get('term', object_get(terminal->m_terminal_index)->definition_index);
    long campaign_difficulty;
    if (game_globals->options.game_mode == _game_mode_campaign)
        campaign_difficulty = game_globals->options.campaign_difficulty;
    else
        campaign_difficulty = _campaign_difficulty_level_normal;
    short difficulty = (short)campaign_difficulty;
    if (difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count)
        string_list = definition->settings[difficulty].error_strings.index;

    if (terminal->m_error_window_complete && string_list != -1)
    {
        short next_page = terminal->m_error_page_index + 1;
        if (get_error_text(string_list, 0, next_page, 0))
        {
            c_gui_widget *progress = terminal_get_child_group_widget(terminal, k_gui_screen_terminals_progress_names[terminal_page_index(next_page)]);
            if (progress)
            {
                progress->set_visible(true);
                current_time = 0;
                terminal->m_error_page_index = next_page;
                terminal->m_error_window_complete = 0;
                terminal->m_error_line_index = -1;
                terminal->m_reset_scroll_timer = 1;
                if (next_page > 2)
                {
                    c_gui_text_widget *title = terminal_get_child_text_widget(terminal, _string_id_gui__error_text0);
                    if (title)
                        title->set_visible(false);
                }
            }
        }
    }

    short page = terminal_page_index(terminal->m_error_page_index);
    short max_lines = page != 0 ? 19 : 29;
    if (page > 0)
    {
        c_gui_text_widget *body = terminal_get_child_text_widget(terminal, _string_id_gui__main);
        body->set_visible(false);
    }
    bool bottom_aligned = k_gui_screen_terminals_bottom_aligned[page];
    c_gui_text_widget *text_widget = terminal_get_child_text_widget(terminal, k_gui_screen_terminals_text_names[page]);
    if (!text_widget || string_list == -1)
        return;

    wchar_t *text = terminal->m_current_text.get_buffer();
    c_static_wchar_string<1024> string;
    bool changed = false;
    if (!terminal->m_error_window_complete)
    {
        text[0] = 0;
        short start_line = -1;
        short last_line = -1;
        for (short pass = 0; pass < 2; pass++)
        {
            if (!get_error_text(string_list, 0, terminal->m_error_page_index, &string))
                continue;

            wchar_t *line_start = string.get_buffer();
            long length = string.length();
            long remaining = current_time;
            short string_index = 0;
            short line = 0;
            if (pass == 1 && bottom_aligned && last_line != -1)
            {
                short padding = max_lines - last_line - 1;
                for (short i = 0; i < padding; i++)
                    ustrnzcat(text, L"|n", 1024);
            }
            while (true)
            {
                wchar_t *newline = (wchar_t *)next_newline(string.get_string(), line_start, (short)length);
                if (newline)
                    newline[0] = 0;
                if (start_line != -1 && line >= start_line)
                {
                    ustrnzcat(text, line_start, 1024);
                    if (newline)
                        ustrnzcat(text, L"|n", 1024);
                }
                float delay;
                if (newline)
                {
                    float rate;
                    short page_number = terminal->m_error_page_index;
                    if (page_number == 0)
                        rate = k_terminal_first_page_text_rate;
                    else
                        rate = k_gui_screen_terminals_text_rate - __fsqrts((float)page_number * 0.07692308f) * 0.0425f;
                    short line_length = (short)wcslen(line_start);
                    delay = ((float)sin(6.2831855f * ((float)line_length * 0.025f)) * 0.75f + k_gui_screen_terminals_one) * rate * 1000.0f;
                }
                else
                {
                    delay = 0.0f;
                }
                remaining -= (long)delay;
                if (remaining < 0)
                {
                    last_line = line;
                    start_line = MAX(line - max_lines + 1, 0);
                    changed = true;
                    break;
                }
                if (newline)
                {
                    line_start = newline + 2;
                }
                else
                {
                    string_index++;
                    if (!get_error_text(string_list, string_index, terminal->m_error_page_index, &string))
                    {
                        last_line = line;
                        start_line = MAX(line - max_lines + 1, 0);
                        changed = true;
                        terminal->m_error_window_complete = 1;
                        break;
                    }
                    length = string.length();
                    line_start = string.get_buffer();
                }
                line++;
            }
        }
    }
    if (changed)
        text_widget->set_text(text);
}

// @address 0x7e98a8 garble_characters
wchar_t garble_characters[24] = {
    0xe033, 0xe034, 0xe035, 0xe036, 0xe037, 0xe038, 0xe039, 0xe040,
    0xe041, 0xe042, 0xe043, 0xe044, 0xe045, 0xe046, 0xe047, 0xe048,
    0xe049, 0xe050, 0xe051, 0xe052, 0xe053, 0xe054, 0xe055, 0,
};
// @address 0x7e98d8 k_max_translation_chance
float k_max_translation_chance = 0.9997f;
// @address 0x11bccf4 k_min_translation_chance
float k_min_translation_chance;


static __forceinline long gui_terminal_impulse_sound_new(long sound_index, float scale)
{
    s_game_sound_impulse_internal_parameters parameters;
    parameters.valid_overrides = 0;
    parameters.source.volume_type_value = _sound_volume_sphere;
    parameters.source.flags = 0;
    parameters.source.spatialization = 0;
    parameters.source.scale = scale;
    parameters.source.gain_db = 0;
    parameters.object_index = -1;
    parameters.playback_designator = -1;
    parameters.attachment_data = 0;
    parameters.tracker = 0;
    parameters.deterministic_permutation = 0;
    return game_sound_impulse_new_internal(sound_index, &parameters);
}

static __forceinline _terminal_datum *gui_terminal_object_get(long terminal_index)
{
    return (_terminal_datum *)object_get(terminal_index);
}

static __forceinline unsigned short gui_terminal_get_screen_state(long terminal_index)
{
    return gui_terminal_object_get(terminal_index)->screen_state;
}

static __forceinline terminal_definition *gui_terminal_definition_get(long definition_index)
{
    return (terminal_definition *)tag_get('term', definition_index);
}

// @rdata 0x820266e4
static const float k_gui_screen_terminals_exit_fade_seconds = 1.5f;
// @rdata 0x82032ef4
static const float k_gui_screen_terminals_exit_seconds = 20.0f;

// @address 0x4ad7b0 gui_screen_terminal_update_translation
void gui_screen_terminal_update_translation(c_gui_screen_terminal *terminal, float time)
{
    c_static_wchar_string<1024> display_text(terminal->m_current_text.get_string());
    wchar_t *translated = terminal->m_garbled_text.get_buffer();
    if (time == 0.0f)
    {
        terminal->m_garbled_text.set(terminal->m_current_text.get_string());

        unsigned long protected_characters[BIT_VECTOR_SIZE_IN_LONGS(1024)];
        memset(protected_characters, 0, BIT_VECTOR_SIZE_IN_BYTES(1024));
        const wchar_t *tag_starts[2] = { L"<color", L"</color>" };
        const wchar_t *tag_ends[2] = { L">", L"" };
        for (short tag_index = 0; tag_index < NUMBEROF(tag_starts); tag_index++)
        {
            const wchar_t *search = terminal->m_garbled_text.get_string();
            while (translated && search)
            {
                const wchar_t *tag_start = wcsstr(search, tag_starts[tag_index]);
                if (!tag_start)
                    break;
                short first = (short)(tag_start - translated);
                short last = (short)(first + wcslen(tag_starts[tag_index]) - 1);
                if (wcslen(tag_ends[tag_index]) != 0)
                {
                    const wchar_t *tag_end = wcsstr(translated + last + 1, tag_ends[tag_index]);
                    if (!tag_end)
                        break;
                    last = (short)(tag_end - translated);
                }
                if (first >= last)
                    break;
                for (short character_index = first; character_index <= last; character_index++)
                    BIT_VECTOR_SET_FLAG(protected_characters, character_index, true);
                search = translated + last + 1;
                if (!search)
                    break;
            }
        }

        long length = terminal->m_garbled_text.length();
        for (short character_index = 0; character_index < length; character_index++)
        {
            if (translated[character_index] != L' ')
            {
                bool translated_character = false;
                if (translated[character_index] == L'|')
                {
                    character_index++;
                }
                else if (!BIT_VECTOR_TEST_FLAG(protected_characters, character_index) && translated[character_index] >= L'A' &&
                    translated[character_index] <= L'z')
                {
                    while (!translated_character)
                    {
                        short glyph_index = (short)((float)rand() / 32767.0f * 23.0f);
                        if (VALID_INDEX(glyph_index, 23u))
                        {
                            translated_character = true;
                            translated[character_index] = garble_characters[glyph_index];
                        }
                    }
                }
            }
        }
    }

    long display_length = display_text.length();
    if (display_length > 0)
    {
        float width = 250.0f / (float)display_length;
        float offset = (1.0f + width) * time - width;
        for (short character_index = 0; character_index < display_length; character_index++)
        {
            float position = (float)character_index / (float)display_length;
            float random = (float)rand() / 32767.0f;
            float threshold = 1.0f - (position - offset) / width;
            threshold = PIN(threshold, k_min_translation_chance, k_max_translation_chance);

            _terminal_datum *object = gui_terminal_object_get(terminal->m_terminal_index);
            if (object->screen_state == _terminal_screen_dummy &&
                gui_terminal_get_screen_state(terminal->m_terminal_index) == _terminal_screen_dummy && !object->screen_flags.test(_terminal_disallow_error_bit))
            {
                long ticks_remaining = game_seconds_to_ticks_round(k_gui_screen_terminals_exit_seconds) - object->screen_state_timer;
                float seconds_remaining;
                if ((float)ticks_remaining >= 0.0f)
                    seconds_remaining = tls_game_time_globals()->tick_length * (float)ticks_remaining;
                else
                    seconds_remaining = 0.0f;
                if (seconds_remaining < k_gui_screen_terminals_exit_fade_seconds)
                {
                    if (!terminal->m_played_untranslation)
                    {
                        terminal_definition *definition = gui_terminal_definition_get(object->definition_index);
                        if (definition->untranslation_sound.index != -1)
                            gui_terminal_impulse_sound_new(definition->untranslation_sound.index, 1.0f);
                        terminal->m_played_untranslation = true;
                    }
                    float fade = (k_gui_screen_terminals_exit_fade_seconds - seconds_remaining) / 1.5f;
                    float fade_limit = 1.0f - fade * fade;
                    if (threshold > fade_limit)
                        threshold = fade_limit;
                }
            }

            if (random > threshold)
                display_text.get_buffer()[character_index] = translated[character_index];
        }
    }

    c_gui_text_widget *text_widget = terminal_get_child_text_widget(terminal, _string_id_gui__main);
    if (text_widget)
        text_widget->set_text(display_text.get_string());
}

extern "C" bool gui_screen_terminal_test_screen_index(c_gui_screen_terminal *terminal, short string_index)
{
    bool result = false;
    if (string_index >= 0) {
        long state = terminal->m_state;
        if (string_index < k_gui_screen_terminals_string_counts[state]) {
            game_globals_storage *game_globals = tls_game_globals();
            terminal_definition *definition = (terminal_definition *)tag_get('term', object_get(terminal->m_terminal_index)->definition_index);
            long campaign_difficulty;
            if (game_globals->options.game_mode == _game_mode_campaign) {
                campaign_difficulty = game_globals->options.campaign_difficulty;
            } else {
                campaign_difficulty = _campaign_difficulty_level_normal;
            }
            short difficulty = (short)campaign_difficulty;
            if (difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count) {
                terminal_difficulty_setting *entry = &definition->settings[difficulty];
                long string_list;
                switch (state) {
                case c_gui_screen_terminal::_dummy:
                    string_list = entry->dummy_strings.index;
                    break;
                case c_gui_screen_terminal::_story:
                    string_list = entry->story_strings.index;
                    break;
                default:
                    string_list = -1;
                    break;
                }
                if (string_list != -1) {
                    if (multilingual_unicode_string_list_test_string(string_list, screen_state_names[state][string_index])) {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x4ae3f8 gui_screen_terminal_set_screen_index
extern "C" int gui_screen_terminal_set_screen_index(c_gui_screen_terminal *terminal, short selected_index)
{
    int result = 0;
    game_globals_storage *game_globals;
    terminal_definition *definition;
    long campaign_difficulty;
    short difficulty;
    terminal_difficulty_setting *entry;
    long string_list;
    long string_id;
    int text_id;
    c_static_wchar_string_1024 *text;
    c_gui_widget *child;
    c_gui_widget *widget_a;
    c_gui_widget *widget_b;
    bool visible_a;
    bool visible_b;

    do
    {
        if (selected_index < 0) break;
        if (selected_index >= k_gui_screen_terminals_string_counts[terminal->m_state]) break;
        game_globals = tls_game_globals();
        definition = (terminal_definition *)tag_get('term', object_get(terminal->m_terminal_index)->definition_index);
        if (game_globals->options.game_mode == _game_mode_campaign) {
            campaign_difficulty = game_globals->options.campaign_difficulty;
        } else {
            campaign_difficulty = _campaign_difficulty_level_normal;
        }
        difficulty = (short)campaign_difficulty;
        if (difficulty < 0 || difficulty >= k_campaign_difficulty_levels_count) break;
        entry = &definition->settings[difficulty];
        switch (terminal->m_state) {
        case c_gui_screen_terminal::_dummy:
            string_list = entry->dummy_strings.index;
            break;
        case c_gui_screen_terminal::_error:
            string_list = entry->error_strings.index;
            break;
        case c_gui_screen_terminal::_story:
            string_list = entry->story_strings.index;
            break;
        default:
            string_list = -1;
            break;
        }
        if (string_list == -1) break;
        string_id = screen_state_names[terminal->m_state][selected_index];
        if (!multilingual_unicode_string_list_test_string(string_list, string_id)) break;
        text = &terminal->m_current_text;
        if (!string_list_get_interface_string(string_list, string_id, text)) break;
        if (terminal->m_state == c_gui_screen_terminal::_error) {
            text_id = _string_id_gui__error_text0;
        } else {
            text_id = _string_id_gui__main;
        }
        child = ((c_gui_widget *)terminal)->get_child_widget(_gui_text, text_id);
        if (child == 0) break;
        if (terminal->m_state == c_gui_screen_terminal::_story || terminal->m_state == c_gui_screen_terminal::_dummy) {
            long sound_index = definition->translation_sound.index;
            if (sound_index != -1) {
                unspatialized_impulse_sound_new(sound_index, 1.0f);
            }
        }
        ((c_gui_text_widget *)child)->set_text(text->get_string());
        result = 1;
        terminal->m_screen_index = selected_index;
        terminal->m_screen_timer = 0;
    } while (false);
    widget_a = ((c_gui_widget *)terminal)->get_child_widget(_gui_bitmap, _string_id_gui__a_next);
    widget_b = ((c_gui_widget *)terminal)->get_child_widget(_gui_bitmap, _string_id_gui__b_done);
    visible_a = false;
    visible_b = false;
    if (terminal->m_state == c_gui_screen_terminal::_dummy) {
        visible_a = true;
    }
    else if (terminal->m_state == c_gui_screen_terminal::_story) {
        if (gui_screen_terminal_test_screen_index(terminal, (short)(terminal->m_screen_index + 1))) {
            visible_a = true;
        } else {
            visible_b = true;
        }
    }
    if (widget_a != 0) {
        widget_a->set_visible(visible_a);
    }
    if (widget_b != 0) {
        widget_b->set_visible(visible_b);
    }
    return result;
}

// @address 0x74fdf8 g_terminal_image_filenames
const char *g_terminal_image_filenames[8] = {
    "d:\\maps\\images\\term_1.blf",
    "d:\\maps\\images\\term_2.blf",
    "d:\\maps\\images\\term_3.blf",
    "d:\\maps\\images\\term_4.blf",
    "d:\\maps\\images\\term_5.blf",
    "d:\\maps\\images\\term_6.blf",
    "d:\\maps\\images\\term_7.blf",
    "d:\\maps\\images\\term_8.blf",
};

// @rdata 0x82022e1c
static const float k_gui_screen_terminals_rounding_bias = 0.5f;

// @address 0x4adf20 gui_screen_terminal_set_state
void gui_screen_terminal_set_state(c_gui_screen_terminal *terminal, long state)
{
    short i;
    terminal_difficulty_setting *display;
    game_globals_storage *game_globals;
    terminal_definition *definition;
    long campaign_difficulty;
    short difficulty;
    bool show_text;
    bool show_progress;
    bool show_icons;
    c_gui_widget *child;
    unsigned long icon_flags;
    short icon_mask;
    long unmasked;
    c_gui_custom_bitmap_widget *image_widget;
    short image_index;
    unsigned short image_id;

    if (terminal->m_state == state)
        return;
    display = 0;
    game_globals = tls_game_globals();
    // match: 0x4adf20: in-place read holds objhdr in r8, globals in r11; object_get swaps to r10/r8, sinks lwz/cmpwi
    definition = (terminal_definition *)global_tag_instances[
        DATUM_INDEX_TO_ABSOLUTE_INDEX(((object_header_datum *)object_header_data->data)[
            DATUM_INDEX_TO_ABSOLUTE_INDEX(terminal->m_terminal_index)].datum->definition_index)].definition;
    if (game_globals->options.game_mode == _game_mode_campaign)
        campaign_difficulty = game_globals->options.campaign_difficulty;
    else
        campaign_difficulty = _campaign_difficulty_level_normal;
    difficulty = (short)campaign_difficulty;
    if (difficulty >= 0 && difficulty < k_campaign_difficulty_levels_count)
        display = &definition->settings[difficulty];
    terminal->m_state = state;
    terminal->m_screen_index = 0;
    terminal->m_state_timer = 0;
    gui_screen_terminal_set_screen_index(terminal, 0);
    show_text = true;
    show_progress = false;
    show_icons = false;
    switch (state) {
    case c_gui_screen_terminal::_error:
        terminal->m_error_window_complete = 0;
        show_progress = true;
        terminal->m_error_page_index = 0;
        terminal->m_reset_scroll_timer = 1;
        terminal->m_error_line_index = -1;
        break;
    case c_gui_screen_terminal::_dummy:
    case c_gui_screen_terminal::_story:
        show_icons = true;
        terminal->m_prescreen_delay_ticks = (short)(long)((float)tls_game_time_globals()->tick_rate + k_gui_screen_terminals_rounding_bias);
        // fall through
    case c_gui_screen_terminal::_clear:
        show_text = false;
        break;
    default:
        // match: 0x4adf20: unreachable hint omits dead branch check
        __assume(0);
    }
    child = ((c_gui_widget *)terminal)->get_child_widget(_gui_text, _string_id_gui__main);
    child->set_visible(show_text);
    if (state != c_gui_screen_terminal::_error) {
        child = ((c_gui_widget *)terminal)->get_child_widget(_gui_bitmap, _string_id_gui__start_icon);
        icon_flags = 0;
        if (show_icons && display) {
            if (state == c_gui_screen_terminal::_dummy)
                icon_flags = display->dummy_content_flags;
            else
                icon_flags = display->story_content_flags;
        }
        if (child)
            child->set_visible(show_icons);
        for (i = 0; i < 3; i++) {
            child = ((c_gui_widget *)terminal)->get_child_widget(_gui_group, k_gui_screen_terminals_icon_names_a[i]);
            if (child)
                child->set_visible(((1 << i) & (short)icon_flags) != 0);
        }
        unmasked = (short)icon_flags;
        if (state != c_gui_screen_terminal::_dummy)
            unmasked = icon_flags & 0x3f8;
        icon_mask = (short)unmasked;
        for (i = 0; i < 10; i++) {
            child = ((c_gui_widget *)terminal)->get_child_widget(_gui_bitmap, k_gui_screen_terminals_icon_names_b[i]);
            if (child)
                child->set_visible(((1 << i) & icon_mask) != 0);
        }
    }
    if (show_progress) {
        child = ((c_gui_widget *)terminal)->get_child_widget(_gui_group, _string_id_gui__error_window0);
        if (child)
            child->set_visible(true);
    } else {
        for (i = 0; i < 5; i++) {
            child = ((c_gui_widget *)terminal)->get_child_widget(_gui_group, k_gui_screen_terminals_progress_names[i]);
            if (child)
                child->set_visible(false);
        }
    }
    if (!display)
        return;
    child = ((c_gui_widget *)terminal)->get_child_widget(_gui_bitmap, _string_id_gui__terminals_images);
    if (!child)
        return;
    image_widget = (c_gui_custom_bitmap_widget *)child;
    image_index = -1;
    if (state == c_gui_screen_terminal::_dummy) {
        image_id = display->dummy_image_frame_index;
        if (image_id == 0xffff)
            child->set_visible(false);
        else
            image_index = (short)image_id;
    } else if (state == c_gui_screen_terminal::_story) {
        image_id = display->story_image_frame_index;
        if (image_id == 0xffff)
            child->set_visible(false);
        else
            image_index = (short)image_id;
    } else if (state != c_gui_screen_terminal::_error) {
        child->set_visible(false);
    }
    if (image_index >= 0 && image_index < 8) {
        strncpy(image_widget->m_desired_async_file_to_display, g_terminal_image_filenames[image_index], 0x100);
        image_widget->m_use_compressed_format = false;
        image_widget->m_desired_aspect_ratio = _custom_bitmap_desired_aspect_ratio_stretch_to_fit;
        child->set_visible(true);
    }
}

bool c_gui_screen_terminal::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (m_state != _error && message->get_event_type() == _event_type_button_press)
    {
        if (message->get_component() != _controller_component_button_a)
        {
            if (message->get_component() == _controller_component_button_x)
            {
                gui_screen_terminal_set_screen_index(this, m_screen_index - 1);
                handled = true;
            }
        }
        else
        {
            gui_screen_terminal_set_screen_index(this, m_screen_index + 1);
            handled = true;
        }
    }
    if (!handled) {
        c_gui_screen_widget::handle_controller_input_message(message);
    }
    return handled;
}

void c_load_start_menu_pane_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    c_start_menu_pane_screen_widget *pane = static_cast<c_start_menu_pane_screen_widget *>(screen_widget);
    float rotation = m_appearance_camera_yaw;
    float translation = m_appearance_camera_zoom;
    pane->m_owner_player_id = m_owner_player_id;
    pane->m_target_player_id = m_target_player_id;
    pane->m_target_player_xuid = m_target_player_xuid;
    pane->m_service_record_identity = m_service_record_identity;
    pane->m_appearance_camera_zoom = translation;
    pane->m_appearance_camera_yaw = rotation;
}

void c_gui_screen_terminal::update(unsigned long current_milliseconds)
{
    if (m_reset)
    {
        gui_screen_terminal_set_state(this, _clear);
        m_reset = 0;
        m_played_untranslation = 0;
        c_gui_widget *widget = this->get_child_widget(_gui_bitmap, _string_id_gui__start_icon);
        if (widget != 0)
            widget->set_visible(true);
    }

    switch (m_state)
    {
    case _dummy:
    case _story:
    {
        short countdown = m_prescreen_delay_ticks;
        if (countdown > 0)
        {
            countdown = (short)(countdown - 1);
            m_prescreen_delay_ticks = countdown;
            if (countdown == 0)
            {
                c_gui_widget *widget = this->get_child_widget(_gui_text, _string_id_gui__main);
                widget->set_visible(true);
            }
        }
        if (m_prescreen_delay_ticks <= 0)
        {
            float fraction = (float)m_screen_timer / (float)game_seconds_to_ticks_round(2.0f);
            fraction = PIN(fraction, 0.0f, 1.0f);
            gui_screen_terminal_update_translation(this, fraction);
        }
        break;
    }
    case _error:
        if (m_reset_scroll_timer)
        {
            m_error_scroll_start_time = current_milliseconds;
            m_reset_scroll_timer = 0;
        }
        {
            unsigned long elapsed = current_milliseconds - m_error_scroll_start_time > 0x7fffffff
                ? 0x7fffffff : current_milliseconds - m_error_scroll_start_time;
            gui_screen_terminal_update_text_scroll(this, elapsed);
        }
        break;
    }

    if (m_state_timer < 0x7fff)
        m_state_timer++;
    if (m_prescreen_delay_ticks <= 0 && m_screen_timer < 0x7fff)
        m_screen_timer++;

    c_gui_screen_widget::update(current_milliseconds);

    if (!players_globals->reading_terminal)
    {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
    }
}


