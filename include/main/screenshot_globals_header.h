#ifndef MAIN_SCREENSHOT_GLOBALS_HEADER_H
#define MAIN_SCREENSHOT_GLOBALS_HEADER_H

// The part of the screenshot settings that needs no graphics types.
struct s_screenshot_globals_header
{
    bool simple_screenshot;
    long screenshot_width, screenshot_height;
    long num_screenshots;
    long num_screenshots_taken;
    bool in_progress;
    bool disable_hud;
    bool render_ui;
    bool take_screenshot;
};

typedef char screenshot_globals_header_size[(sizeof(s_screenshot_globals_header) == 0x18) ? 1 : -1];

struct s_screenshot_globals;

extern "C" volatile s_screenshot_globals *screenshot_globals_get();
const volatile s_screenshot_globals_header *screenshot_globals_get_header();

#endif // MAIN_SCREENSHOT_GLOBALS_HEADER_H
