// blamlibxbox/shell.obj: from the records 0x1980f0
// @flags /TP /O2 /Oc

#include <string.h>

#include "shell/shell.h"

// TU2 (12070) accepts content from four builds: itself, TU1 (11902), the disc (11855) and 12065. The three older
// strings sit together in .rdata (12065, 11855, 11902); its own is the one the disc build had alone.
// @address 0x212a0 shell_compatible_build_string_12065
// @rdata 0x820212a0..0x820212c0
static const char shell_compatible_build_string_12065[32] = "12065.08.08.26.0819.halo3_ship";
// @rdata-end
// @address 0x212c0 shell_compatible_build_string_11855
// @rdata 0x820212c0..0x820212e0
static const char shell_compatible_build_string_11855[32] = "11855.07.08.20.2317.halo3_ship";
// @rdata-end
// @address 0x212e0 shell_compatible_build_string_11902
// @rdata 0x820212e0..0x82021300
static const char shell_compatible_build_string_11902[32] = "11902.08.01.16.1426.halo3_ship";
// @rdata-end
// @address 0x3b3c4 shell_compatible_build_string
// @rdata 0x8203b3c4..0x8203b3e4
static const char shell_compatible_build_string[32] = "12070.08.09.05.2031.halo3_ship";
// @rdata-end

// @address 0x7e678c k_compatible_builds
shell_name_table k_compatible_builds = { {
    { 12070, shell_compatible_build_string },
    { 11902, shell_compatible_build_string_11902 },
    { 11855, shell_compatible_build_string_11855 },
    { 12065, shell_compatible_build_string_12065 },
} };

// @address 0x8c3f04 g_shell_application_paused
bool g_shell_application_paused;


// @address 0x1a8060 shell_build_string_is_compatible
extern "C" unsigned char shell_build_string_is_compatible(const char *build_string)
{
  unsigned int i;
  bool result = false;

  for (i = 0; i < 4; i++) {
    if (strcmp(build_string, k_compatible_builds.entries[i].build_string) == 0) {
      result = true;
      break;
    }
  }
  return result;
}
