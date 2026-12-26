// blamlibxbox/cseries.obj: from the records 0x820d0 0x822a8 0x1858b8 0x1989e0 0x198c98 0x19a388 0x19a4a0 0x19a540 0x19a608 0x19a6c0 0x19a738 0x19a7c0 0x19a800 0x1bec80 0x1bed70 0x1bedb8 0x1beed0 0x1bf0a8 0x1bf5e8
// @flags /TP /O2 /Oc
// @address 0x920d0 ?csstrtok@@YAPADPADPBD_NPAUcsstrtok_data@@@Z
// @address 0x1aa4b0 ?csstricmp@@YAHPBD0@Z
// @address 0x1aa578 ?csstrnicmp@@YAHPBD0I@Z
// @address 0x1aa6a8 ?csnzappendf@@YAPADPADIPBDZZ
// @address 0x1ceb08 ?get_language_suffix@@YAPBDW4e_language@@_N@Z
// @address 0x1cec40 ?get_language_iso_639_1_name@@YAPBDW4e_language@@@Z
// @address 0x1cf470 ?get_e_language_from_xbox_language@@YA?AW4e_language@@K@Z
#include <xtl.h>
#include "game/game_globals.h"
#include "cseries/cseries.h"
#include "cseries/pointer_utilities.h"
#include <stddef.h>
#include "cseries/crt_xdk.h"
#include "scenario/scenario.h"
#include "cache/cache_files.h"
#include "cache/cache_file_allocation_range_types.h"
#include "multithreading/threads.h"
#include "multithreading/synchronization.h"
#include "memory/normal_allocation.h"
#include "tag_files/tag_groups.h"
#include "multithreading/synchronization_types.h"
#include "cache/cache_file_globals.h"
#include "cseries/language.h"
#include "scenario/scenario_tag.h"
#include "multithreading/synchronized_value.h"
#include "multithreading/thread_system_globals.h"

#include "cseries/locale.h"
#include "math/real_math_types.h"
#include "units/biped_globals.h"
#include "networking/online/online_gamer_region_types.h"

// @address 0x76b578 g_current_language
e_language g_current_language = static_cast<e_language>(-1);

// @address 0x76b57c g_current_locale
long g_current_locale = -1;

// @address 0x2681c k_biped_aiming_vector_minimum_magnitude
// @rdata 0x8202681c..0x82026820
const float k_biped_aiming_vector_minimum_magnitude = 0.9f;
// @rdata-end

// @address 0x3b2d0 k_argb_green
// @rdata 0x8203b2d0..0x8203b2e0
static const real_argb_color k_argb_green = { 1.0f, 0.0f, 1.0f, 0.0f };
// @rdata-end

// @address 0x3b2e0 k_argb_blue
// @rdata 0x8203b2e0..0x8203b2f0
static const real_argb_color k_argb_blue = { 1.0f, 0.0f, 0.0f, 1.0f };
// @rdata-end

// @address 0x3b310 k_argb_magenta
// @rdata 0x8203b310..0x8203b320
static const real_argb_color k_argb_magenta = { 1.0f, 1.0f, 0.0f, 1.0f };
// @rdata-end

// @address 0x3b320 k_argb_pink
// @rdata 0x8203b320..0x8203b330
static const real_argb_color k_argb_pink = { 1.0f, 1.0f, 0.41f, 0.7f };
// @rdata-end

// @address 0x3b340 k_argb_orange
// @rdata 0x8203b340..0x8203b350
static const real_argb_color k_argb_orange = { 1.0f, 1.0f, 0.5f, 0.0f };
// @rdata-end

// @address 0x76b78c ?global_real_argb_green@@3PBTreal_argb_color@@B
const real_argb_color *global_real_argb_green = &k_argb_green;
// @address 0x76b790 ?global_real_argb_blue@@3PBTreal_argb_color@@B
const real_argb_color *global_real_argb_blue = &k_argb_blue;
// @address 0x76b79c ?global_real_argb_magenta@@3PBTreal_argb_color@@B
const real_argb_color *global_real_argb_magenta = &k_argb_magenta;
// @address 0x76b7a0 ?global_real_argb_pink@@3PBTreal_argb_color@@B
const real_argb_color *global_real_argb_pink = &k_argb_pink;
// @address 0x76b7a8 ?global_real_argb_orange@@3PBTreal_argb_color@@B
const real_argb_color *global_real_argb_orange = &k_argb_orange;

// @address 0x757703 g_catch_exceptions
extern "C" {
bool g_catch_exceptions = true;
}

static unsigned char ascii_isupper(int character_code)
{
    return character_code >= 'A' && character_code <= 'Z';
}
static int ascii_tolower(int character_code)
{
    if (ascii_isupper(character_code)) return character_code + 32;
    return character_code;
}

char *csstrnlwr(char *string, unsigned int size)
{
    unsigned int remaining = 256;
    unsigned int *sizeAddress = &size;
    char *character = string;
    while (*character != 0 && remaining-- > 0) {
        char lowercase = *character;
        if (*character >= 'A' && *character <= 'Z')
            lowercase = lowercase - 'A' + 'a';
        *character = lowercase;
        character++;
    }
    return string;
}

/* csnzprintf: formats into a sized buffer and always terminates it. */
char *csnzprintf(char *buffer, unsigned int size, const char *format, ...)
{
  va_list args;
  va_start(args, format);
  _vsnprintf(buffer, size - 1, format, args);
  buffer[size - 1] = 0;
  return buffer;
}

// @address 0x1a8950 ??2@YAPAXI@Z
void *operator new(size_t size)
{
    return RtlAllocateHeap(GetProcessHeap(), 0, size);
}



// @address 0x1aa2f8 ?cseries_dispose@@YAXXZ
void cseries_dispose(void)
{
    for (long thread_index = 2; thread_index < 9; ++thread_index) {
        if (g_thread_globals.thread_handle[thread_index] != (void *)-1) {
            g_exit_thread_signal[thread_index].set(1);
            wait_for_single_object_internal(g_thread_globals.thread_handle[thread_index], 1000);
            CloseHandle(g_thread_globals.thread_handle[thread_index]);
            g_thread_globals.thread_handle[thread_index] = (void *)-1;
            g_thread_globals.thread_id[thread_index] = (unsigned long)-1;
        }
    }
    g_thread_system_initialized.set(0);

    g_synch_globals.initialized = false;
    for (long mutex_index = 0; mutex_index < 3; ++mutex_index) {
        CloseHandle(g_synch_globals.mutex[mutex_index].handle);
    }
    for (long event_index = 0; event_index < 7; ++event_index) {
        CloseHandle(g_synch_globals.sync_event[event_index].handle);
    }
    for (long semaphore_index = 0; semaphore_index < 5; ++semaphore_index) {
        CloseHandle(g_synch_globals.semaphore[semaphore_index].handle);
    }
}

int ascii_stricmp(const char *first, const char *second)
{
    int index;
    for (index = 0;; index++) {
        int firstCharacter = ascii_tolower(first[index]);
        int secondCharacter = ascii_tolower(second[index]);
        if (firstCharacter == 0) return secondCharacter != 0 ? -1 : 0;
        if (secondCharacter == 0) return firstCharacter != 0;
        if (firstCharacter != secondCharacter) {
            if (firstCharacter > secondCharacter) return 1;
            return -1;
        }
    }
}

e_locale get_e_locale_from_xbox_locale(long xbox_locale)
{
    e_locale result = k_locale_default;
    switch (xbox_locale) {
    case XC_LOCALE_AUSTRALIA: result = _locale_australia; break;
    case XC_LOCALE_AUSTRIA: result = _locale_austria; break;
    case XC_LOCALE_BELGIUM: result = _locale_belgium; break;
    case XC_LOCALE_BRAZIL: result = _locale_brazil; break;
    case XC_LOCALE_CANADA: result = _locale_canada; break;
    case XC_LOCALE_CHILE: result = _locale_chile; break;
    case XC_LOCALE_CHINA: result = _locale_china; break;
    case XC_LOCALE_COLOMBIA: result = _locale_colombia; break;
    case XC_LOCALE_CZECH_REPUBLIC: result = _locale_czechoslovakia; break;
    case XC_LOCALE_DENMARK: result = _locale_denmark; break;
    case XC_LOCALE_FINLAND: result = _locale_finland; break;
    case XC_LOCALE_FRANCE: result = _locale_france; break;
    case XC_LOCALE_GERMANY: result = _locale_germany; break;
    case XC_LOCALE_GREECE: result = _locale_greece; break;
    case XC_LOCALE_HONG_KONG: result = _locale_hong_kong; break;
    case XC_LOCALE_HUNGARY: result = _locale_hungary; break;
    case XC_LOCALE_INDIA: result = _locale_india; break;
    case XC_LOCALE_IRELAND: result = _locale_ireland; break;
    case XC_LOCALE_ITALY: result = _locale_italy; break;
    case XC_LOCALE_JAPAN: result = _locale_japan; break;
    case XC_LOCALE_KOREA: result = _locale_korea; break;
    case XC_LOCALE_MEXICO: result = _locale_mexico; break;
    case XC_LOCALE_NETHERLANDS: result = _local_netherlands; break;
    case XC_LOCALE_NEW_ZEALAND: result = _locale_new_zealand; break;
    case XC_LOCALE_NORWAY: result = _locale_norway; break;
    case XC_LOCALE_POLAND: result = _locale_poland; break;
    case XC_LOCALE_PORTUGAL: result = _locale_portugal; break;
    case XC_LOCALE_SINGAPORE: result = _locale_singapore; break;
    case XC_LOCALE_SLOVAK_REPUBLIC: result = _locale_slovakia; break;
    case XC_LOCALE_SOUTH_AFRICA: result = _locale_south_africa; break;
    case XC_LOCALE_SPAIN: result = _locale_spain; break;
    case XC_LOCALE_SWEDEN: result = _locale_sweden; break;
    case XC_LOCALE_SWITZERLAND: result = _locale_switzerland; break;
    case XC_LOCALE_TAIWAN: result = _locale_taiwan; break;
    case XC_LOCALE_GREAT_BRITAIN: result = _locale_great_britain; break;
    case XC_LOCALE_UNITED_STATES: result = k_locale_default; break;
    }
    return result;
}

int csstricmp(const char *s1, const char *s2)
{
    for (long i = 0; ; i++)
    {
        long c1 = towlower(s1[i]);
        long c2 = towlower(s2[i]);
        if (c1 == 0)
            return c2 ? -1 : 0;
        if (c2 == 0)
            return c1 != 0;
        if (c1 != c2)
            return c1 > c2 ? 1 : -1;
    }
}

int csstrnicmp(const char *s1, const char *s2, unsigned int count)
{
    for (unsigned int i = 0; ; i++)
    {
        if (i == count)
            return 0;
        long c1 = towlower(s1[i]);
        long c2 = towlower(s2[i]);
        if (c1 == 0)
            return c2 ? -1 : 0;
        if (c2 == 0)
            return c1 != 0;
        if (c1 != c2)
            return c1 > c2 ? 1 : -1;
    }
}


char *csstrtok(char *s, const char *delimiters, bool skip_multiple_delimiters, csstrtok_data *data)
{
    char *current;
    if (s == 0)
        current = data->next_string;
    else
        current = s;

    if (current != 0) {
        current += strspn(current, "\\");
        if (*current == 0)
            current = 0;
    }

    char *token = current;
    if (current != 0) {
        current = strpbrk(current, "\\");
        if (current != 0) {
            *current = 0;
            current++;
        }
    }
    data->next_string = current;
    return token;
}

// 0x19a6c0
char *csstrnzcat(char *destination, const char *source, unsigned int size)
{
    unsigned int length = csstrnlen(destination, size);
    char *result = strncpy(destination + length, source, size - length);
    destination[size - 1] = 0;
    return result;
}

char *csnzappendf(char *buffer, unsigned int size, const char *format, ...)
{
    va_list args;
    unsigned int length = strlen(buffer);
    unsigned int remaining = size - length;
    char *end = buffer + length;
    va_start(args, format);
    _vsnprintf(end, remaining - 1, format, args);
    end[remaining - 1] = 0;
    return buffer;
}

static __forceinline void *system_malloc(unsigned int size)
{
    return RtlAllocateHeap(GetProcessHeap(), 0, size);
}
static __forceinline void system_free(void *pointer)
{
    if (pointer)
        RtlFreeHeap(GetProcessHeap(), 0, pointer);
}

// 0x19a7c0
void c_normal_allocation::deallocate(void *ptr)
{
    system_free(ptr);
}

// 0x19a800
void *c_normal_allocation::allocate(unsigned int size, const char *name)
{
    return system_malloc(size);
}


const char *get_language_iso_639_1_name(e_language language)
{
    const char *result = "";
    switch (language)
    {
    case _language_english: result = "en-US"; break;
    case _language_japanese: result = "jp-JP"; break;
    case _language_german: result = "de-DE"; break;
    case _language_french: result = "fr-FR"; break;
    case _language_spanish: result = "es-ES"; break;
    case _language_mexican_spanish: result = "es-MX"; break;
    case _language_italian: result = "it-IT"; break;
    case _language_korean: result = "ko-KR"; break;
    case _language_traditional_chinese: result = "zh-TW"; break;
    case _language_simplified_chinese: result = "zh-CN"; break;
    case _language_portuguese: result = "pt-PT"; break;
    case _language_polish: result = "pl-PL"; break;
    }
    return result;
}

// @address 0x1cef30 get_dense_index_from_xbox_value
extern "C" int get_dense_index_from_xbox_value(int xbox_value)
{
    int result = _gamer_region_usa;
    switch (xbox_value) {
    case XONLINE_COUNTRY_UNITED_ARAB_EMIRATES: result = _gamer_region_uae; break;
    case XONLINE_COUNTRY_ALBANIA: result = _gamer_region_albania; break;
    case XONLINE_COUNTRY_ARMENIA: result = _gamer_region_armenia; break;
    case XONLINE_COUNTRY_ARGENTINA: result = _gamer_region_argentina; break;
    case XONLINE_COUNTRY_AUSTRIA: result = _gamer_region_austria; break;
    case XONLINE_COUNTRY_AUSTRALIA: result = _gamer_region_australia; break;
    case XONLINE_COUNTRY_AZERBAIJAN: result = _gamer_region_azerbaijan; break;
    case XONLINE_COUNTRY_BELGIUM: result = _gamer_region_belgium; break;
    case XONLINE_COUNTRY_BULGARIA: result = _gamer_region_bulgaria; break;
    case XONLINE_COUNTRY_BAHRAIN: result = _gamer_region_bahrain; break;
    case XONLINE_COUNTRY_BRUNEI_DARUSSALAM: result = _gamer_region_brunei; break;
    case XONLINE_COUNTRY_BOLIVIA: result = _gamer_region_bolivia; break;
    case XONLINE_COUNTRY_BRAZIL: result = _gamer_region_brazil; break;
    case XONLINE_COUNTRY_BELARUS: result = _gamer_region_belarus; break;
    case XONLINE_COUNTRY_BELIZE: result = _gamer_region_belize; break;
    case XONLINE_COUNTRY_CANADA: result = _gamer_region_canada; break;
    case XONLINE_COUNTRY_SWITZERLAND: result = _gamer_region_switzerland; break;
    case XONLINE_COUNTRY_CHILE: result = _gamer_region_chile; break;
    case XONLINE_COUNTRY_CHINA: result = _gamer_region_china; break;
    case XONLINE_COUNTRY_COLOMBIA: result = _gamer_region_colombia; break;
    case XONLINE_COUNTRY_COSTA_RICA: result = _gamer_region_costa_rica; break;
    case XONLINE_COUNTRY_CZECH_REPUBLIC: result = _gamer_region_czechoslovakia; break;
    case XONLINE_COUNTRY_GERMANY: result = _gamer_region_deutschland; break;
    case XONLINE_COUNTRY_DENMARK: result = _gamer_region_denmark; break;
    case XONLINE_COUNTRY_DOMINICAN_REPUBLIC: result = _gamer_region_dominican_republic; break;
    case XONLINE_COUNTRY_ALGERIA: result = _gamer_region_algeria; break;
    case XONLINE_COUNTRY_ECUADOR: result = _gamer_region_ecuador; break;
    case XONLINE_COUNTRY_ESTONIA: result = _gamer_region_estonia; break;
    case XONLINE_COUNTRY_EGYPT: result = _gamer_region_egypt; break;
    case XONLINE_COUNTRY_SPAIN: result = _gamer_region_espana; break;
    case XONLINE_COUNTRY_FINLAND: result = _gamer_region_finland; break;
    case XONLINE_COUNTRY_FAROE_ISLANDS: result = _gamer_region_faroe_islands; break;
    case XONLINE_COUNTRY_FRANCE: result = _gamer_region_france; break;
    case XONLINE_COUNTRY_GREAT_BRITAIN: result = _gamer_region_scotland; break;
    case XONLINE_COUNTRY_GEORGIA: result = _gamer_region_georgia; break;
    case XONLINE_COUNTRY_GREECE: result = _gamer_region_greece; break;
    case XONLINE_COUNTRY_GUATEMALA: result = _gamer_region_guatemala; break;
    case XONLINE_COUNTRY_HONG_KONG: result = _gamer_region_hong_kong; break;
    case XONLINE_COUNTRY_HONDURAS: result = _gamer_region_honduras; break;
    case XONLINE_COUNTRY_CROATIA: result = _gamer_region_croatia; break;
    case XONLINE_COUNTRY_HUNGARY: result = _gamer_region_hungary; break;
    case XONLINE_COUNTRY_INDONESIA: result = _gamer_region_indonesia; break;
    case XONLINE_COUNTRY_IRELAND: result = _gamer_region_ireland; break;
    case XONLINE_COUNTRY_ISRAEL: result = _gamer_region_israel; break;
    case XONLINE_COUNTRY_INDIA: result = _gamer_region_india; break;
    case XONLINE_COUNTRY_IRAQ: result = _gamer_region_iraq; break;
    case XONLINE_COUNTRY_IRAN: result = _gamer_region_iran; break;
    case XONLINE_COUNTRY_ICELAND: result = _gamer_region_iceland; break;
    case XONLINE_COUNTRY_ITALY: result = _gamer_region_italy; break;
    case XONLINE_COUNTRY_JAMAICA: result = _gamer_region_jamaica; break;
    case XONLINE_COUNTRY_JORDAN: result = _gamer_region_jordan; break;
    case XONLINE_COUNTRY_JAPAN: result = _gamer_region_nippon; break;
    case XONLINE_COUNTRY_KENYA: result = _gamer_region_kenya; break;
    case XONLINE_COUNTRY_KYRGYZSTAN: result = _gamer_region_kyrgyztan; break;
    case XONLINE_COUNTRY_KOREA: result = _gamer_region_korea; break;
    case XONLINE_COUNTRY_KUWAIT: result = _gamer_region_kuwait; break;
    case XONLINE_COUNTRY_KAZAKHSTAN: result = _gamer_region_boratzakhstan; break;
    case XONLINE_COUNTRY_LEBANON: result = _gamer_region_lebanon; break;
    case XONLINE_COUNTRY_LIECHTENSTEIN: result = _gamer_region_liechenstein; break;
    case XONLINE_COUNTRY_LITHUANIA: result = _gamer_region_lithuania; break;
    case XONLINE_COUNTRY_LUXEMBOURG: result = _gamer_region_luxembourg; break;
    case XONLINE_COUNTRY_LATVIA: result = _gamer_region_latvia; break;
    case XONLINE_COUNTRY_LIBYA: result = _gamer_region_libya; break;
    case XONLINE_COUNTRY_MOROCCO: result = _gamer_region_morocco; break;
    case XONLINE_COUNTRY_MONACO: result = _gamer_region_monaco; break;
    case XONLINE_COUNTRY_MACEDONIA: result = _gamer_region_macedonia; break;
    case XONLINE_COUNTRY_MONGOLIA: result = _gamer_region_mongolia; break;
    case XONLINE_COUNTRY_MACAU: result = _gamer_region_macau; break;
    case XONLINE_COUNTRY_MALDIVES: result = _gamer_region_maldives; break;
    case XONLINE_COUNTRY_MEXICO: result = _gamer_region_mexico; break;
    case XONLINE_COUNTRY_MALAYSIA: result = _gamer_region_malaysia; break;
    case XONLINE_COUNTRY_NICARAGUA: result = _gamer_region_nicaragua; break;
    case XONLINE_COUNTRY_NETHERLANDS: result = _gamer_region_netherlands; break;
    case XONLINE_COUNTRY_NORWAY: result = _gamer_region_norway; break;
    case XONLINE_COUNTRY_NEW_ZEALAND: result = _gamer_region_new_zealand; break;
    case XONLINE_COUNTRY_OMAN: result = _gamer_region_oman; break;
    case XONLINE_COUNTRY_PANAMA: result = _gamer_region_panama; break;
    case XONLINE_COUNTRY_PERU: result = _gamer_region_peru; break;
    case XONLINE_COUNTRY_PHILIPPINES: result = _gamer_region_philippines; break;
    case XONLINE_COUNTRY_PAKISTAN: result = _gamer_region_pakistan; break;
    case XONLINE_COUNTRY_POLAND: result = _gamer_region_poland; break;
    case XONLINE_COUNTRY_PUERTO_RICO: result = _gamer_region_puerto_rico; break;
    case XONLINE_COUNTRY_PORTUGAL: result = _gamer_region_portugal; break;
    case XONLINE_COUNTRY_PARAGUAY: result = _gamer_region_paraguay; break;
    case XONLINE_COUNTRY_QATAR: result = _gamer_region_qatar; break;
    case XONLINE_COUNTRY_ROMANIA: result = _gamer_region_romania; break;
    case XONLINE_COUNTRY_RUSSIAN_FEDERATION: result = _gamer_region_russia; break;
    case XONLINE_COUNTRY_SAUDI_ARABIA: result = _gamer_region_saudi_arabia; break;
    case XONLINE_COUNTRY_SWEDEN: result = _gamer_region_sweden; break;
    case XONLINE_COUNTRY_SINGAPORE: result = _gamer_region_singapore; break;
    case XONLINE_COUNTRY_SLOVENIA: result = _gamer_region_slovenia; break;
    case XONLINE_COUNTRY_SLOVAK_REPUBLIC: result = _gamer_region_slovakia; break;
    case XONLINE_COUNTRY_EL_SALVADOR: result = _gamer_region_el_salvador; break;
    case XONLINE_COUNTRY_SYRIA: result = _gamer_region_syria; break;
    case XONLINE_COUNTRY_THAILAND: result = _gamer_region_thailand; break;
    case XONLINE_COUNTRY_TUNISIA: result = _gamer_region_tunisia; break;
    case XONLINE_COUNTRY_TURKEY: result = _gamer_region_turkey; break;
    case XONLINE_COUNTRY_TRINIDAD_AND_TOBAGO: result = _gamer_region_trinidad_and_tobago; break;
    case XONLINE_COUNTRY_TAIWAN: result = _gamer_region_taiwan; break;
    case XONLINE_COUNTRY_UKRAINE: result = _gamer_region_ukraine; break;
    case XONLINE_COUNTRY_UNITED_STATES: result = _gamer_region_usa; break;
    case XONLINE_COUNTRY_URUGUAY: result = _gamer_region_uruguay; break;
    case XONLINE_COUNTRY_UZBEKISTAN: result = _gamer_region_uzbekistan; break;
    case XONLINE_COUNTRY_VENEZUELA: result = _gamer_region_venezuela; break;
    case XONLINE_COUNTRY_VIET_NAM: result = _gamer_region_viet_nam; break;
    case XONLINE_COUNTRY_YEMEN: result = _gamer_region_yemen; break;
    case XONLINE_COUNTRY_SOUTH_AFRICA: result = _gamer_region_south_africa; break;
    case XONLINE_COUNTRY_ZIMBABWE: result = _gamer_region_zimbabwe; break;
    }
    return result;
}

// 0x1bf5e8
e_language get_e_language_from_xbox_language(unsigned long xbox_language)
{
  switch (xbox_language) {
  case XC_LANGUAGE_ENGLISH:
    return _language_english;
  case XC_LANGUAGE_JAPANESE:
    return _language_japanese;
  case XC_LANGUAGE_GERMAN:
    return _language_german;
  case XC_LANGUAGE_FRENCH:
    return _language_french;
  case XC_LANGUAGE_SPANISH:
    if (g_current_locale == -1)
      g_current_locale = get_e_locale_from_xbox_locale((long)XGetLocale());
    switch (g_current_locale) {
    case _locale_canada:
    case _locale_chile:
    case _locale_colombia:
    case _locale_mexico:
    case k_locale_default:
      return _language_mexican_spanish;
    default:
      return _language_spanish;
    }
  case XC_LANGUAGE_ITALIAN:
    return _language_italian;
  case XC_LANGUAGE_KOREAN:
    return _language_korean;
  case XC_LANGUAGE_TCHINESE:
    return _language_traditional_chinese;
  case XC_LANGUAGE_SCHINESE:
    return _language_simplified_chinese;
  case XC_LANGUAGE_PORTUGUESE:
    return _language_portuguese;
  default:
    return _language_english;
  }
}

const char *get_language_suffix(e_language language, bool english_is_empty)
{
    switch (language)
    {
    case _language_english: return english_is_empty ? "" : "en";
    case _language_japanese: return "jpn";
    case _language_german: return "de";
    case _language_french: return "fr";
    case _language_spanish: return "sp";
    case _language_mexican_spanish: return "mx";
    case _language_italian: return "it";
    case _language_korean: return "kor";
    case _language_traditional_chinese: return "cht";
    case _language_simplified_chinese: return "chs";
    case _language_portuguese: return "pt";
    case _language_polish: return "pl";
    // match: 0x1ceb08: without __assume(0) the jump table gains a cmplwi r3,11 + bgtlr range check and the shared blr moves
    default: __assume(0);
    }
}

// @address 0x1cebf8 get_current_language_suffix
extern "C" const char *get_current_language_suffix(bool)
{
    e_language language = get_current_language();
    const char *(*suffix)(e_language, bool) = get_language_suffix;
    return suffix(language, false);
}

// @address 0x1a8c08 scenario_load
extern "C" unsigned char scenario_load(long campaign_id, long map_id, char const *scenario_path)
{
    bool result = false;
    if (scenario_tags_load(scenario_path)) {
        scenario *definition = TAG_GET('scnr', scenario, global_scenario_index);
        unsigned char campaign_matches;
        if (definition->campaign_id == campaign_id) goto campaign_true;
        if (campaign_id == -1) goto campaign_true;
        campaign_matches = 0; goto campaign_done;
campaign_true:
        campaign_matches = 1;
campaign_done:;
        unsigned char matches;
        if (campaign_matches != 0 && (definition->map_id == map_id || map_id == -1 || map_id == -2))
            matches = 1;
        else
            matches = 0;
        if (matches != 0) {
            scenario_tags_fixup();
            unsigned long address = (unsigned long)g_cache_file_globals.header.ranges[_cache_file_allocation_read_only].start;
            if (((((address >> 20) + 0x200) & 0x1000) + (address & 0x1fffffff) - 0x40000000) != address)
                XPhysicalProtect(pointer_from_address(address), (unsigned long)g_cache_file_globals.header.ranges[_cache_file_allocation_read_only].size, 2);
            address = (unsigned long)g_cache_file_globals.header.ranges[_cache_file_allocation_language_read_only].start;
            if (((((address >> 20) + 0x200) & 0x1000) + (address & 0x1fffffff) - 0x40000000) != address)
                XPhysicalProtect(pointer_from_address(address), (unsigned long)g_cache_file_globals.header.ranges[_cache_file_allocation_language_read_only].size, 2);
            result = true;
        }
        else
        {
            scenario_tags_unload();
            global_scenario_index = -1;
            global_scenario = 0;
            global_game_globals = 0;
            global_zone_set_index = -1;
            g_active_structure_bsp_mask = 0;
        }
    }
    return result;
}
