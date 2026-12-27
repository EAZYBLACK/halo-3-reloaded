// Linux only. Initialize SDL on the main thread, then keep device discovery,
// event processing and rumble I/O off the game's frame path. No SDL window.
#ifdef HALO3_SDL3_GAMEPAD
#include "gamepad_sdl_linux.h"
#include "port_runtime.h"
#include "../input/rumble_filter.h"
#include <SDL3/SDL.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const unsigned short button_bits[] = {
    [SDL_GAMEPAD_BUTTON_SOUTH] = PORT_XINPUT_A,
    [SDL_GAMEPAD_BUTTON_EAST] = PORT_XINPUT_B,
    [SDL_GAMEPAD_BUTTON_WEST] = PORT_XINPUT_X,
    [SDL_GAMEPAD_BUTTON_NORTH] = PORT_XINPUT_Y,
    [SDL_GAMEPAD_BUTTON_BACK] = PORT_XINPUT_BACK,
    [SDL_GAMEPAD_BUTTON_GUIDE] = PORT_XINPUT_GUIDE,
    [SDL_GAMEPAD_BUTTON_START] = PORT_XINPUT_START,
    [SDL_GAMEPAD_BUTTON_LEFT_STICK] = PORT_XINPUT_LEFT_THUMB,
    [SDL_GAMEPAD_BUTTON_RIGHT_STICK] = PORT_XINPUT_RIGHT_THUMB,
    [SDL_GAMEPAD_BUTTON_LEFT_SHOULDER] = PORT_XINPUT_LEFT_SHOULDER,
    [SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER] = PORT_XINPUT_RIGHT_SHOULDER,
    [SDL_GAMEPAD_BUTTON_DPAD_UP] = PORT_XINPUT_DPAD_UP,
    [SDL_GAMEPAD_BUTTON_DPAD_DOWN] = PORT_XINPUT_DPAD_DOWN,
    [SDL_GAMEPAD_BUTTON_DPAD_LEFT] = PORT_XINPUT_DPAD_LEFT,
    [SDL_GAMEPAD_BUTTON_DPAD_RIGHT] = PORT_XINPUT_DPAD_RIGHT,
};

typedef struct {
    SDL_JoystickID id;
    SDL_Gamepad *pad;
    bool rumble;
} device;

typedef struct {
    port_input_gamepad state;
    unsigned short pressed;
    unsigned char pulled[2];
    Uint64 last_poll;
    unsigned short left, right;
} snapshot;

// The input worker owns SDL handles and motor history. The game reads IDs
// and snapshots under the lock. Never hold it over device I/O.
static device pads[PORT_INPUT_USER_COUNT];
static port_rumble_slot motors[PORT_INPUT_USER_COUNT];
static snapshot slots[PORT_INPUT_USER_COUNT];
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_t worker;
static bool running, stopping, mapped;
static Uint64 next_scan;

static int steam_slot(SDL_JoystickID id)
{
    // Steam Input's uinput device can present as an Xbox 360 controller.
    // Older clients encode their player number only in the kernel name.
    const char *name = SDL_GetJoystickNameForID(id);
    int number;
    if (name && sscanf(name, "Microsoft X-Box 360 pad %d", &number) == 1 && number >= 0)
        return number;
    // Steam can replace the displayed vendor and name with the real pad's.
    // The underlying joystick GUID still identifies Valve's virtual device.
    Uint16 vendor, product;
    SDL_GetJoystickGUIDInfo(SDL_GetJoystickGUIDForID(id), &vendor, &product, NULL, NULL);
    if (vendor == 0x28de && product == 0x11ff)
        return SDL_GetGamepadPlayerIndexForID(id);
    return -1;
}

static bool is_dualsense(SDL_JoystickID id)
{
    const Uint16 product = SDL_GetGamepadProductForID(id);
    return SDL_GetGamepadTypeForID(id) == SDL_GAMEPAD_TYPE_PS5 ||
        (SDL_GetGamepadVendorForID(id) == 0x054c && (product == 0x0ce6 || product == 0x0df2));
}

static void scan_devices(unsigned short pressed[PORT_INPUT_USER_COUNT])
{
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    if (!ids)
        return;
    device next[PORT_INPUT_USER_COUNT] = {0};
    // Reserve Steam's numbered players first. With Steam Input disabled a
    // directly connected DualSense can appear after the Deck's internal pad.
    // Keep existing split-screen players in their slots across disconnects.
    const char *deck = getenv("SteamDeck");
    const bool on_deck = deck && *deck == '1';
    enum { steam_order, deck_primary, keep_slot, first_free };
    for (int pass = steam_order; pass <= first_free; ++pass) {
        for (int i = 0; i < count; ++i) {
            const SDL_JoystickID id = ids[i];
            if (!id)
                continue;
            unsigned old = 0;
            while (old < PORT_INPUT_USER_COUNT && pads[old].id != id)
                ++old;
            const int steam = steam_slot(id);
            unsigned user = old;
            if (pass == steam_order) {
                user = (unsigned)steam;
            } else if (pass == deck_primary) {
                if (!on_deck || steam >= 0 || (count > 1 && !is_dualsense(id)))
                    continue;
                user = 0;
            } else if (pass == first_free) {
                user = 0;
                while (user < PORT_INPUT_USER_COUNT && next[user].id)
                    ++user;
            }
            if (user >= PORT_INPUT_USER_COUNT || next[user].id)
                continue;
            SDL_Gamepad *pad = old < PORT_INPUT_USER_COUNT ? pads[old].pad : SDL_OpenGamepad(id);
            if (!pad) {
                if (pass == first_free) {
                    char line[384];
                    snprintf(line, sizeof(line), "port: input: SDL3 could not open %u: %s\n", id, SDL_GetError());
                    port_write_error(line);
                }
                continue;
            }
            ids[i] = 0;
            next[user] = (device){id, pad, SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad),
                                                                  SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false)};
            if (old != user) {
                char line[384];
                const char *name = SDL_GetGamepadName(pad);
                snprintf(line, sizeof(line), "port: input: SDL3 controller %u: %s (%04x:%04x, SDL player %d, Steam slot %d)\n",
                         user, name ? name : "unknown", SDL_GetGamepadVendor(pad), SDL_GetGamepadProduct(pad),
                         SDL_GetGamepadPlayerIndex(pad), steam);
                port_write_error(line);
            }
        }
    }
    SDL_free(ids);
    bool any = false;
    for (unsigned i = 0; i < PORT_INPUT_USER_COUNT; ++i) {
        any |= next[i].id != 0;
        if (!pads[i].id || pads[i].id == next[i].id)
            continue;
        if (!next[i].id) {
            char line[80];
            snprintf(line, sizeof(line), "port: input: SDL3 controller %u disconnected\n", i);
            port_write_error(line);
        }
        if (pads[i].rumble)
            SDL_RumbleGamepad(pads[i].pad, 0, 0, 0);
        unsigned j = 0;
        while (j < PORT_INPUT_USER_COUNT && next[j].id != pads[i].id)
            ++j;
        if (j == PORT_INPUT_USER_COUNT)
            SDL_CloseGamepad(pads[i].pad);
    }
    pthread_mutex_lock(&lock);
    for (unsigned i = 0; i < PORT_INPUT_USER_COUNT; ++i) {
        if (pads[i].id != next[i].id) {
            pressed[i] = 0;
            slots[i] = (snapshot){0};
            port_rumble_reset(&motors[i]);
        }
        pads[i] = next[i];
    }
    mapped = any;
    pthread_mutex_unlock(&lock);
}

static short flip_y(short y)
{
    return y == -32768 ? 32767 : (short)-y;
}

static unsigned char trigger(short value)
{
    return value > 0 ? (unsigned char)((value * 255 + 16383) / 32767) : 0;
}

static void update_devices(void)
{
    SDL_UpdateGamepads();
    const Uint64 now = SDL_GetTicks();
    // Keep rising edges even when a down/up pair arrives in one update.
    unsigned short pressed[PORT_INPUT_USER_COUNT] = {0};
    SDL_Event events[32];
    int n;
    while ((n = SDL_PeepEvents(events, SDL_arraysize(events), SDL_GETEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST)) > 0) {
        for (int e = 0; e < n; ++e) {
            SDL_Event *ev = &events[e];
            if (ev->type == SDL_EVENT_GAMEPAD_ADDED || ev->type == SDL_EVENT_GAMEPAD_REMOVED ||
                ev->type == SDL_EVENT_GAMEPAD_REMAPPED || ev->type == SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED)
                next_scan = 0;
            if (ev->type != SDL_EVENT_GAMEPAD_BUTTON_DOWN || ev->gbutton.button >= SDL_arraysize(button_bits))
                continue;
            for (unsigned i = 0; i < PORT_INPUT_USER_COUNT; ++i) {
                if (pads[i].id == ev->gbutton.which)
                    pressed[i] |= button_bits[ev->gbutton.button];
            }
        }
    }
    if (now >= next_scan) {
        scan_devices(pressed);
        next_scan = now + 2000;
    }
    for (unsigned i = 0; i < PORT_INPUT_USER_COUNT; ++i) {
        SDL_Gamepad *pad = pads[i].pad;
        if (!pad)
            continue;
        port_input_gamepad state = {0};
        for (unsigned b = 0; b < SDL_arraysize(button_bits); ++b)
            if (SDL_GetGamepadButton(pad, (SDL_GamepadButton)b))
                state.buttons |= button_bits[b];
        state.thumb_lx = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
        state.thumb_ly = flip_y(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY));
        state.thumb_rx = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX);
        state.thumb_ry = flip_y(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY));
        state.left_trigger = trigger(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
        state.right_trigger = trigger(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));
        pthread_mutex_lock(&lock);
        snapshot *s = &slots[i];
        s->pressed |= pressed[i];
        if ((!s->state.left_trigger || s->pulled[0]) && state.left_trigger > s->pulled[0])
            s->pulled[0] = state.left_trigger;
        if ((!s->state.right_trigger || s->pulled[1]) && state.right_trigger > s->pulled[1])
            s->pulled[1] = state.right_trigger;
        s->state = state;
        port_rumble_slot *m = &motors[i];
        port_rumble_set_target(m, s->left, s->right);
        pthread_mutex_unlock(&lock);
        long long wait;
        if (pads[i].rumble && port_rumble_next_action(m, now, 750, &wait)) {
            if (SDL_RumbleGamepad(pad, m->target_left, m->target_right, 1000))
                port_rumble_mark_sent(m, m->target_left, m->target_right, now);
            else
                port_rumble_mark_failed(m, now);
        }
    }
}

static void *run_gamepads(void *arg)
{
    (void)arg;
    while (!__atomic_load_n(&stopping, __ATOMIC_ACQUIRE)) {
        update_devices();
        SDL_Delay(mapped ? 4 : 100);
    }
    return NULL;
}

void port_sdl_gamepads_init(void)
{
    const char *window = getenv("HALO3_WINDOW"), *disabled = getenv("HALO3_NO_GAMEPAD");
    if ((window && !strcmp(window, "0")) || (disabled && disabled[0] == '1'))
        return;
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    // SDL reads its udev monitor only in SDL_PumpEvents, which is for the main thread and is never called here, so a
    // controller connected later would not be found. Without udev SDL watches /dev/input from SDL_UpdateGamepads.
    SDL_SetHint("SDL_JOYSTICK_DISABLE_UDEV", "1");
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        char line[384];
        snprintf(line, sizeof(line), "port: input: SDL3 init failed (%s), using joydev\n", SDL_GetError());
        port_write_error(line);
        return;
    }
    stopping = false;
    next_scan = 0;
    running = pthread_create(&worker, NULL, run_gamepads, NULL) == 0;
    if (!running) {
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
        port_write_error("port: input: SDL3 worker unavailable, using joydev\n");
        return;
    }
    port_write_error("port: input: SDL3 gamepads enabled (joydev fallback)\n");
}

void port_sdl_gamepads_quit(void)
{
    if (!running)
        return;
    __atomic_store_n(&stopping, true, __ATOMIC_RELEASE);
    pthread_join(worker, NULL);
    for (unsigned i = 0; i < PORT_INPUT_USER_COUNT; ++i) {
        if (pads[i].rumble)
            SDL_RumbleGamepad(pads[i].pad, 0, 0, 0);
        if (pads[i].pad)
            SDL_CloseGamepad(pads[i].pad);
    }
    pthread_mutex_lock(&lock);
    memset(pads, 0, sizeof(pads));
    mapped = running = false;
    pthread_mutex_unlock(&lock);
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
}

int port_sdl_gamepad_state(unsigned long user, port_input_gamepad *out, int poll)
{
    pthread_mutex_lock(&lock);
    int result = mapped ? 0 : -1;
    if (pads[user].id) {
        snapshot *s = &slots[user];
        *out = s->state;
        if (poll) {
            const Uint64 now = SDL_GetTicks();
            if (s->last_poll && now - s->last_poll <= PORT_INPUT_TAP_WINDOW_MS) {
                out->buttons |= s->pressed;
                if (s->pulled[0] > out->left_trigger)
                    out->left_trigger = s->pulled[0];
                if (s->pulled[1] > out->right_trigger)
                    out->right_trigger = s->pulled[1];
            }
            s->last_poll = now;
            s->pressed = s->pulled[0] = s->pulled[1] = 0;
        }
        result = 1;
    }
    pthread_mutex_unlock(&lock);
    return result;
}

int port_sdl_gamepad_vibration(unsigned long user, unsigned short left, unsigned short right)
{
    pthread_mutex_lock(&lock);
    int result = mapped ? 0 : -1;
    if (pads[user].id) {
        slots[user].left = left;
        slots[user].right = right;
        result = 1;
    }
    pthread_mutex_unlock(&lock);
    return result;
}
#endif
