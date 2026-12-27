# Reviews of the controls and window files

How a controller, a keyboard and a mouse reach the game on each system, and how the game gets a window to draw in.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Controllers

### How the game asks for a controller, and what answers

**Understood** · [`XInputGetState`](../../port/sdk/input/xinput.c#L11), [`port_input_gamepad`](../../port/sdk/input/port_input.h#L62)

On the console, the game reads controllers through three functions: read the state, ask what the controller can do, and set the rumble. The port keeps those three names, so the original game code did not have to change. Each one passes the call on to the port's version of the console's system software.

`port_input.h` is the agreement between all the parts in this area. It gives the shape of a controller's state, which is the same 12 bytes as on the console, and the functions each operating system must supply. There is room for four controllers. The keyboard and mouse always belong to the first one and are added to whatever that controller is doing.

The game asks once each time it goes around its main loop, at least 60 times per second in normal play. A very quick press could still begin and end between two questions. Where the system reports each press, the port remembers it and shows it once at the next question. A press is dropped instead if the game had not asked for more than a tenth of a second. Standard Xbox controllers on Windows only report their current state, so a press that short can still be missed there.

### Controllers on Windows

**Understood** · [`rumble_worker_main`](../../port/sdk/runtime/input_windows.c#L212), [`port_dualsense_decode`](../../port/sdk/input/dualsense.h#L19)

Windows already has the console's controller system, called XInput. The port loads it when the game starts and tries three versions, newest first. An empty place is checked again only once per second, because asking about a missing controller can be slow.

A PlayStation 5 controller (DualSense or DualSense Edge) does not speak XInput. For a place with no XInput controller, the port reads the raw messages such a controller sends, and [`port_dualsense_decode`](../../port/sdk/input/dualsense.h#L19) turns them into the console's buttons and sticks. This works over USB and Bluetooth. It covers input only: a DualSense read this way does not rumble.

Rumble commands can take a while over Bluetooth. Each vibrating controller therefore gets its own helper thread, started at its first rumble, so the game never waits for one. The motors are stopped when the game closes.

### Controllers on Linux through the system's joystick files

**Understood** · [`update_pad`](../../port/sdk/runtime/input_linux.c#L695), [`port_js_should_open`](../../port/sdk/input/linux_pad.h#L64)

On Linux, builds that include the SDL library ask it first (see the note about SDL). The code here is the fallback, and it is used while SDL has no controller to offer. It looks for joystick devices every two seconds and reads them directly.

Controllers number their buttons in different ways, so the port goes by the code the driver gives each button, and knows the two layouts PlayStation controllers can have. Devices that are not controllers are opened once and then left alone. A device that cannot be opened is tried five times, then ignored until it changes. When the game is started from Steam, Steam's own virtual controller is tried first, because Steam may have taken the real one for itself.

Rumble runs on its own thread. If the system does not permit it yet, the port tries again ten times, one second apart. After a lasting error, rumble stays off and the controller keeps working. Setting `HALO3_NO_GAMEPAD=1` turns controllers off.

### Controllers on Linux through SDL

**Understood** · [`scan_devices`](../../port/sdk/runtime/gamepad_sdl_linux.c#L79), [`port_sdl_gamepad_state`](../../port/sdk/runtime/gamepad_sdl_linux.h#L9)

SDL is a widely used library that knows the button layout of a great many controllers. Builds that include it read controllers here, on a separate thread that updates every 4 thousandths of a second, or ten times per second while nothing is connected.

[`scan_devices`](../../port/sdk/runtime/gamepad_sdl_linux.c#L79) decides who gets which place. A player number given by Steam comes first. On a Steam Deck, a DualSense or the only controller present becomes player one. After that, a controller keeps the place it had, and new ones take the first free place. This keeps players from swapping when somebody reconnects.

A rumble is sent for one second and renewed before it runs out, so a controller cannot keep shaking if the game stops. When SDL knows none of the connected controllers, it says so, and the older Linux code gets its turn.

### Controllers on macOS

**Understood** · [`attach_controller`](../../port/sdk/runtime/input_macos.m#L141)

macOS has its own controller system, which knows Xbox, PlayStation, Switch and other certified controllers. The port takes them in the order they connect, up to four, and turns each state into the console's layout. Quick presses between two questions are kept.

Rumble uses Apple's vibration system, with one engine for each side of the controller. The effect lasts 30 seconds and is started again after 25 if the game still wants it. A controller without vibration support works normally and does not shake. Unlike on Windows and Linux, rumble changes go out directly, without the filter that thins them out.

### Sending fewer rumble messages

**Understood** · [`port_rumble_next_action`](../../port/sdk/input/rumble_filter.h#L63)

The game can change the rumble strength at every step. Sent as is, that is far more messages than a wireless controller handles well. This filter sits in between on Windows and Linux.

Starting and stopping always go out at once, so a shot is felt right away and the shaking ends on time. While the motors are running, changes go out at most every 50 thousandths of a second, and tiny ones, under about 2 percent, are skipped. If a message fails, it is tried again after the same short wait, with the newest strength. The total strength follows the Vibration setting, which is 100 percent by default.

### Modern controller aiming

**Understood** · [`port_modern_stick`](../../port/sdk/input/modern_stick.h#L24)

A thumbstick never rests exactly in the middle, so games ignore small movements. Halo 3 ignores each direction separately, which makes a cross-shaped area where slow diagonal aiming catches on the straight lines.

This is the port's alternative, used only when Controller Aiming is set to Modern. The setting starts on the original. The ignored area is a circle of 12 percent of the stick's travel, movement grows smoothly from its edge, and full speed is reached slightly before the rim. A narrow band still helps to aim perfectly level or straight up. The two Legacy stick layouts always keep the original reading.

## Keyboard and mouse

### The list of actions and the keys that do them

**Understood** · [`port_kbm_assign`](../../port/sdk/input/kbm_bindings.c#L349), [`PORT_KBM_ACTIONS`](../../port/sdk/input/kbm_bindings.h#L89)

On the console, Halo 3 is played with a controller. For the keyboard and mouse, the port adds 26 actions, such as Jump, Reload and Zoom, each with up to two keys or mouse buttons. There are two ready-made sets, Modern (the default) and Classic, and players can change them in the settings or in `halo3.ini`.

Keys drive actions, not controller buttons. That allows things a controller cannot do: Reload can be its own key that never picks up a weapon or enters a vehicle, while the Action key does both jobs. Changing the controller's button layout has no effect on the keyboard.

[`port_kbm_assign`](../../port/sdk/input/kbm_bindings.c#L349) handles a new choice. Two actions may share a key if they can never matter at the same moment, such as one used only in a vehicle seat. Otherwise the other action loses the key and gets the old one in exchange, if that is free. Escape always opens the pause menu and cannot be given away. A line in the file with an unknown key name is not accepted.

### What each key means on the current screen

**Understood** · [`port_kbm_build_layout`](../../port/sdk/input/kbm_context.c#L248), [`e_kbm_context`](../../port/sdk/input/kbm_context.h#L8)

The same key has to do different jobs in a fight, in a menu and in Forge. The port knows eleven situations, listed in [`e_kbm_context`](../../port/sdk/input/kbm_context.h#L8), and builds a table for each: this key, that action or button.

On foot, in vehicles and when playing in Forge, the player's own keys are used. Menus, Theater, the Forge editor and the Guide have fixed keys. The keys the player chose for the Guide and the Start Menu work there too, but the Start Menu key gives way if the screen already uses that key. In most menus Enter accepts, Escape goes back and the arrow keys move. Where a player's key and a fixed key clash, the player's choice wins during play, and the fixed key wins while editing in Forge.

If Zoom and Vehicle Boost share a key, a driver gets boost and an armed passenger gets zoom. The same tables also work in reverse, to find which key to show in an on-screen hint.

### Turning key presses into game input

**Understood** · [`port_input_keyboard_state`](../../port/sdk/input/keyboard_mouse.c#L1078)

This is the center of keyboard and mouse support. The window reports every press, release and mouse movement here. When the game asks for input, the code works out which situation applies, looks up what the held keys mean, and hands over actions and stick positions.

A few rules keep it from surprising the player. A key held while its meaning changes, for example when a menu opens, does nothing until it is let go. When the window loses focus, all keys count as released. Each notch of the mouse wheel counts as one short press, and at most three per direction wait in line. If crouching is set to toggle, jumping or getting a new body makes the player stand up again.

In the Forge editor, movement runs at about two thirds of full speed unless Shift is held, and Alt slows it to a quarter for precise work.

### Mouse look

Part of [`port_input_mouse_look`](../../port/sdk/input/keyboard_mouse.c#L50).

The console turns the view with a stick, which sets a speed. A mouse is different: moving it a certain distance should turn the view by a certain angle. [`port_input_mouse_look`](../../port/sdk/input/keyboard_mouse.c#L50) does exactly that. At sensitivity 1.0, each step the mouse reports turns the view by 0.022 degrees, a scale known from other PC shooters. There is no ignored area and no curve, and fractions are kept, so slow movements are not lost.

Acceleration is off by default. Separate multipliers exist for zoomed aiming and for vehicles, both 1.0 at first. If the look stick of a controller is pushed at the same time, the stick wins and the mouse movement is dropped. With Raw Mouse turned off, the mouse acts like the right stick instead.

### Deciding whether the player is using a mouse or a controller

Part of [`port_input_mouse_aiming`](../../port/sdk/input/keyboard_mouse.c#L447).

Two things depend on the device in use. The first is aim assist. On a controller, the original game slows and pulls the view a little near an enemy. With Raw Mouse on, as it is by default, [`port_input_mouse_aiming`](../../port/sdk/input/keyboard_mouse.c#L447) reports that a mouse is aiming while the mouse turns the view and for half a second after, and the pull is left out. With Raw Mouse off, the mouse counts as a stick and the pull stays. After controller use, the mouse must move clearly in one direction first, so a bumped desk does not count.

The second is the hints on screen. [`port_input_last_source_is_kbm`](../../port/sdk/input/keyboard_mouse.c#L1315) remembers the device used last. A key, a click, the wheel or a real mouse movement shows keyboard hints, and using the controller brings its button pictures back.

### Pointing and clicking in menus

Part of [`queue_ui_event`](../../port/sdk/input/keyboard_mouse.c#L175).

Halo 3's menus were made for a controller. When a menu is open, the port shows a mouse pointer and keeps a short list of what the mouse did, which the menu code then reads. Left click chooses, right click goes back and the wheel scrolls.

The list holds 32 entries. Several movements in a row are joined into one, because only the last position matters. Fast wheel turning is limited to three steps at a time, so a list does not race away.

### Choosing a new key in the settings

Part of [`port_settings_listen`](../../port/sdk/input/keyboard_mouse.c#L255).

When a player picks an action to change, the settings screen starts listening. The next key, mouse button or wheel notch goes to that screen and not to the game, so choosing a new key for Fire does not also press something in the menu. The screen can also stop listening without a choice.

### Playing back scripted input for tests

Part of [`script_active`](../../port/sdk/input/keyboard_mouse.c#L433).

For automatic tests, the variable `HALO3_INPUT_SCRIPT` can hold a timed list of presses: controller buttons for any of the four players, keys, typed text, clicks and mouse movement. The entries go through the same code as real input and work even without a window. There is room for 64 button entries and 64 keyboard and mouse entries. The clock can also be told to wait until play begins. Nothing here is active in normal play.

### Pictures of keys in on-screen hints

**Understood** · [`port_keycap_character`](../../port/sdk/input/keycap.c#L13), [`k_keycap_first`](../../port/sdk/input/keycap.h#L21), [`pack`](../../port/sdk/input/keycaps_pack.h#L4), [`port_kbm_glyph_control`](../../port/sdk/input/kbm_glyph.h#L8)

Halo 3's hints contain small button pictures, such as the green A. With a keyboard and mouse, the port shows a picture of the right key instead. The game treats those button pictures as letters of its font, so the port does the same: [`port_keycap_character`](../../port/sdk/input/keycap.c#L13) turns a name like "Enter" into one special letter.

`kbm_glyph.h` knows which control each original picture stands for. `keycaps_pack.h` is a large generated file with 90 keys drawn at six sizes. The port takes the biggest size that fits the line of text. Those pictures set the spacing and serve as a fallback, and the renderer draws a sharp version at the screen's resolution. A key without a picture is written in square brackets.

### Finding the mouse inside the game picture

**Understood** · [`port_pointer_in_frame`](../../port/sdk/input/pointer_viewport.h#L6)

The game picture does not always fill the window. If the shapes differ, there are black bars at the sides or at the top and bottom. This small function takes the mouse position in the window and works out where that is inside the picture, as a share of its width and height. Over a black bar, it reports that the mouse is outside. The menus and the in-game Guide both use it, so a click lands on what the player sees.

## The game window

### What every window must be able to do

**Understood** · [`PORT_WINDOW_SYSTEM_WAYLAND`](../../port/sdk/runtime/port_window.h#L21)

The console has no windows: the game owns the whole television. On a PC the game needs one, and each system makes it differently. This header lists the shared functions: open, close, read waiting events, report the size and report whether the window has focus. The rest of the port uses only these.

There is one window. If there is no display to open it on, opening fails and the game keeps drawing without showing anything, which automatic tests also use.

### The window on Windows

**Understood** · [`window_thread`](../../port/sdk/runtime/window_windows.c#L1159)

The window lives on its own thread. Loading a level can keep the game busy for a while, and Windows marks a window as "not responding" if nobody answers its messages. With its own thread, the window always answers.

Keys, clicks, pointer movement and typed text go into a waiting line with room for 1024 events, and the game empties it each time it asks for input. If the line fills up, further events are dropped. When the window loses focus, all keys are released.

The window asks Windows not to turn off the screen or go to sleep, because playing with a controller does not count as activity on a PC. It also reports the screen's refresh rate. A few Windows habits are handled here: AltGr does not also count as Ctrl, and Alt+F4 keeps its usual meaning.

### Windowed, borderless and full screen on Windows

Part of [`window_mode_apply`](../../port/sdk/runtime/window_windows.c#L1061).

There are three modes. Windowed has a normal frame. Borderless has no frame and fills the screen except for the taskbar. Full screen covers everything. It does not change the screen's own resolution, so switching to another program is quick. Full screen is the default on Windows and Linux.

F11 or Alt+Enter switches between a window and the last large mode, and the choice is saved. If the mode was fixed when the game was started, the switch lasts only until the game closes. A window size too large for the screen is reduced to four fifths of the free space.

### Holding the mouse during play on Windows

Part of [`mouse_capture_follow`](../../port/sdk/runtime/window_windows.c#L1319).

With Raw Mouse on, as it is by default, the pointer is hidden and kept inside the window while the player aims. Otherwise it could leave the game and a click would land in another program. The turning itself then uses the mouse's raw movement, which has no screen edge and is not changed by the pointer speed set in Windows. With Raw Mouse off, the pointer stays visible and can leave the window.

The pointer is set free when a menu opens, when the window loses focus and while the player drags the window by its title bar. It is also hidden while a controller is in use, so it does not sit in the middle of a menu.

### Typing text in the Guide

Part of [`handle_input`](../../port/sdk/runtime/window_windows.c#L423).

With a controller, text is entered on a keyboard drawn on the screen, as on the console. The port has one in its Guide, and a real keyboard works there too. While the Guide is open, keys, typed letters, clicks and the pointer go to it, and the game sees none of them. Ctrl+V pastes. Linux and macOS do the same, and on macOS Command+V pastes too.

When the Guide closes, a key that is still held down does nothing until it is released. The Escape or Enter that closed the Guide therefore does not also act in the menu behind it.

### The window on Linux

**Understood** · [`port_window_open`](../../port/sdk/runtime/window_linux.c#L3599)

Linux has two window systems, the newer Wayland and the older X11, and this file supports both. Wayland is used when the desktop offers it. If that does not work, the port falls back to X11. `HALO3_WINDOW_SYSTEM` can force one of them, and a forced Wayland does not fall back.

The libraries for both are loaded while the game runs, so a machine needs only the ones it uses. Unlike on Windows, there is no separate window thread. Events are read when the game asks for input and when it shows a new picture.

F11 switches between a window and the last large mode. Alt+Enter does not, and F11 does nothing if the mode was fixed when the game was started. Borderless means a maximized window without a frame.

### Linux on Wayland

Part of [`wayland_window_open`](../../port/sdk/runtime/window_linux.c#L2648).

On Wayland the desktop has the last word. The port asks for a size, a frame or full screen, and then follows the answer. It does not draw a title bar of its own, so on a desktop that does not supply one the window has none.

To aim with Raw Mouse on, as it is by default, the port asks the desktop to hold the pointer in place and report raw movement. If the desktop cannot hold the pointer, or if Raw Mouse is off, the view stops turning when the mouse reaches the edge. Wayland also leaves repeated letters from a held key to the program, so the port makes them itself for the Guide, at the speed set on the desktop.

### Linux on X11

Part of [`x11_window_open`](../../port/sdk/runtime/window_linux.c#L3359).

X11 is the older system and still common. The port opens a normal window and asks for raw mouse movement through an extra library. Without that library, it uses the movement of the pointer instead. With Raw Mouse on, as it is by default, the pointer is hidden and kept in the window while the player aims. X11 reports the mouse wheel as extra mouse buttons, and the port turns those back into wheel notches.

### Keeping a Linux screen awake

Part of [`sleep_inhibit_begin`](../../port/sdk/runtime/window_linux.c#L518).

Linux has no single way to say "do not go to sleep", so the port asks several desktop services and remembers which ones agreed. Inside a Flatpak package it tries the service made for such packages first. Each question waits at most half a second, so a silent service cannot hold up the game. On Wayland the window itself also asks the screen to stay on, and on X11 the screen saver's timer is reset every 30 seconds.

### Copy and paste on Wayland

Part of [`port_window_wayland_clipboard_get`](../../port/sdk/runtime/window_linux.c#L2845).

On Wayland, copied text stays with the program it was copied from, and other programs ask for it when they paste. This part can do both sides. The Guide only uses the pasting side at the moment. A paste takes up to about one thousand bytes and waits at most 0.4 seconds for the other program. Longer text is cut at a whole letter.

### The window on macOS

**Understood** · [`port_macos_main_loop`](../../port/sdk/runtime/window_macos.m#L767)

macOS insists that windows are handled by a program's first thread. The port therefore gives that thread to the window and runs the game on another one. The window holds a drawing surface for Metal, Apple's graphics system.

The three modes exist here as well, but the default is windowed. Full screen covers the Dock and the menu bar. There is no key to switch: the mode is changed in the settings. The pointer has the system's normal look. With Raw Mouse on, as it is by default, it is hidden while the player aims.

Some Mac habits are handled too. Scrolling keeps its usual direction whatever the system's scrolling setting is. Command+Q and the close button ask the game to quit, and pressing Command releases all game keys. The screen is kept awake only while the window is visible. If the graphics cannot start, a message tells the player.

### Finding the screen's size and refresh rate on Linux

**Understood** · [`port_config_host_display_mode`](../../port/sdk/runtime/display_linux.c#L260), [`linux_output`](../../port/sdk/runtime/display_linux.h#L10)

At the first start, the port sets the resolution and the frame rate limit to suit the main screen. The settings menu uses the same information for its list of resolutions. This file finds it on Linux: the size of the main screen and the highest refresh rate it has at that size.

It asks Wayland or X11 and, where needed, reads the list of modes from the system's graphics driver. A screen turned on its side has its width and height swapped.

Asking can go wrong in ways the port does not control. The work is therefore done in a separate small process that is stopped after two seconds. If there is no answer, nothing is filled in and the game starts anyway.

### The mouse pointer picture

**Understood** · [`k_port_cursor_64_argb`](../../port/sdk/runtime/halo3_cursor_icon.h#L19)

The pointer shown in the menus, stored as plain color values in two sizes, 64 and 32 pixels. The file is generated from a drawing. Windows uses the size set for the system's pointer and scales the picture to match. Linux uses the small one. macOS keeps its own arrow. If the picture cannot be used, the normal system arrow appears.
