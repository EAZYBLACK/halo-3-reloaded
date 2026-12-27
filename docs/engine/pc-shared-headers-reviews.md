# Shared header files the port adds

The headers in `include/` describe the records, lists and functions that many files of the engine share. This project adds 47 of its own there. This page says what each one is for; the headers that were already there and were changed are on [a page of their own](pc-header-changes.md).

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Between the engine and the rest of the program

### Calling across from the engine to the port

**Understood** · [`PORT_ENGINE_CALL`](../../include/platform/abi.h#L7), [`port_cache_swap_tags`](../../include/platform/map_data.h#L15), [`port_renderer_frame_rate`](../../include/platform/renderer.h#L12), [`port_cache_io_submit`](../../include/cache/native_streaming.h#L26), [`cache_files_windows_dispose_files`](../../include/cache/cache_file_lifecycle.h#L8), [`port_request_game_exit`](../../include/main/port_game_exit.h#L10)

The engine and the port's own code are built with different rules for how one function calls another. A call with the wrong rule crashes or passes nonsense. [`PORT_ENGINE_CALL`](../../include/platform/abi.h#L7) names the right rule on both sides.

The other files are short lists of the calls that cross over, one for each subject:

- **Map data:** turning a map's numbers around, because the console stored them in the other byte order.
- **Drawing:** the frame rate, soft shadows, corner shading, and taking reflection pictures again. The engine never sees the graphics card itself.
- **Reading files:** the engine keeps count of what it asked for, and the port does the reading and reports each read as done or failed exactly once.
- **Leaving the game** in order.

The header for closing map files is different: it only lets one part of the engine call another.

### Is this packed animation whole?

**Understood** · [`animation_codec_bounds`](../../include/animations/animation_codec_bounds.h#L7)

Animations are stored in eight packed forms. [`validate`](../../include/animations/animation_codec_bounds.h#L58) works out where each table of one should lie and checks that all of it is inside the data. [`validate_pose`](../../include/animations/animation_codec_bounds.h#L122) also checks that the skeleton does not ask for more moving parts than the animation has.

Two places use the same check: the code that converts a map's data after it is read, and the code that works out a pose from it. If each had its own idea of the limits, one could accept what the other cannot read.

## Settings that reach into the engine

### How a setting reaches the original code

**Understood** · [`camera_field_of_view_setting_scale`](../../include/camera/camera_field_of_view_setting.h#L22), [`camera_crosshair_setting_vertical_offset`](../../include/camera/camera_crosshair_setting.h#L23), [`camera_show_current_multiplayer_tick`](../../include/camera/camera_motion_setting.h#L9), [`sound_volume_setting_gain`](../../include/sound/sound_volume_settings.h#L19), [`render_quality_shadow_mode`](../../include/render/render_quality_settings.h#L26)

Each of these small files gives the engine one question to ask, such as "how wide is the view?" The answer for the console is built in, so the original code stays the same there. This is the pattern to copy for a new setting.

- **Field of View** widens the view of a player on foot and the camera behind a vehicle. 70 degrees is the console's, 90 the most. Zoom is widened with it.
- **Crosshair Position** moves the aim from below the middle to the middle. The weapon in the player's hands is then drawn a little lower, because its model was made for the original view.
- **Multiplayer Motion** picks between blended pictures and the latest step of the game. It only changes what is drawn.
- **The volume settings** multiply the volume of each sound by the setting for its kind. Videos follow the main volume only. Voice chat has its own setting elsewhere.
- **Soft shadows, corner shading and reflections** are all off by default.

### Reflection pictures that are taken again

**Understood** · [`s_reflection_note`](../../include/render/reflection_capture.h#L9)

For the Reflections setting. It keeps a list of up to 64 stored reflection pictures that recent frames have used, with the place each one was taken from. The drawing code takes them again at a higher size, one side at a time. Each side is drawn in eight frames before it is used. Only the level is drawn in them, not players, vehicles or weapons.

### Blending a camera shake between two steps

**Understood** · [`s_camera_effect_interpolation`](../../include/camera/camera_effect_interpolation.h#L8)

The game moves 30 times a second, and so do the shakes it gives the camera. This record keeps the last two positions of such a shake, so that pictures in between can show a blend of both. Weapon movements and damage use it.

### The extra player colors

**Understood** · [`profile_swatch`](../../include/game/extended_player_colors.h#L12), [`player_colors_to_wire`](../../include/game/player_color_wire.h#L20)

The setting is off by default and adds three choices: Jet Black, Black and Zombie. The number of Jet Black lies inside the console's list, which has 32 places. Those of Black and Zombie lie outside it, and an older version refuses a player with an unknown number.

[`player_colors_to_wire`](../../include/game/player_color_wire.h#L20) solves this. It sends an ordinary color in its place, black or white, and hides a mark in the part of the message that describes the body the player has not chosen. A version that knows the mark puts the real color back. Others see the ordinary color. The player's saved look is not touched.

### Settings inside the original menus

**Understood** · [`pc_context_settings`](../../include/interface/pc_context_settings.h#L14)

Adds lines of the port to lists that Bungie made: aiming, vibration and the Guide shortcut on the controller page, one line in the campaign lobby, for up to four players on one PC or over System Link, and one in the matchmaking lobby, for filling matches with bots. [`c_rows`](../../include/interface/pc_context_settings.h#L46) stands in front of the original list. It answers for the new lines itself and passes every other question on, so the original lines keep working unchanged.

### Small links from the menus

**Understood** · [`port_mythic_menu_active`](../../include/interface/main_menu_scene.h#L5), [`matchmaking_sample_population`](../../include/interface/matchmaking_population.h#L9), [`port_guide_startup_motd_update`](../../include/interface/user_interface_startup_motd.h#L6)

Three single questions or calls. The first asks which of the two main menu backgrounds is in use. The second recognizes a sample file with made-up player numbers, which an old server hands out, by comparing it entry by entry; a real server with the same total of 32 keeps its own numbers. The third tells the port when the main menu is ready to show an announcement.

## Controls

### Keyboard and controller at the same time

**Understood** · [`c_input_action`](../../include/input/input_abstraction_keyboard.h#L39)

On the console, a button layout says which of 16 buttons stands for each of the game's 28 actions. A keyboard has room for a key of its own for each action, so it does not go through that layout. [`c_input_action`](../../include/input/input_abstraction_keyboard.h#L39) joins the two: for every action, the game takes whichever of the button and the key is pressed further or longer.

That is why both work at once, and why changing the button layout never changes what a key does. The keyboard belongs to the first controller. The rules that stop one press from doing two things act on both devices.

## Custom games and bots

### Ready-made game types

**Understood** · [`custom_presets`](../../include/game/custom_game_presets.h#L6), [`presets`](../../include/game/custom_game_presets.inl#L104), [`custom_game_bots`](../../include/interface/custom_game_bots.h#L10)

The port offers 86 ready-made game types, such as Team SWAT, Fiesta, MLG and Grifball. They hold rules only, no maps, so a few need a matching map to make sense.

Each one is written out in the same form as a saved game type and then read by the game's own code ([`write_rules`](../../include/game/custom_game_presets.h#L90)). The result is an ordinary game type. It can be changed and saved, and other players receive normal settings.

The number of bots in a custom game, 0 to 15, is a choice of the host. It is kept apart from the game type, so it is never saved in it or sent with it.

### Where campaign bots join in

**Understood** · [`campaign_bot_user`](../../include/game/campaign_bots_hooks.h#L21)

A campaign bot is a player on the host's machine whose moves come from the bot code and not from a controller. This file lists the few places where the engine has to know about it: its moves replace those of a controller, the screen is only split between people, and in a campaign lobby bots fill the empty places.

### When bots may fill a search

**Understood** · [`port_matchmaking_backfill_due`](../../include/networking/logic/port_matchmaking_search.h#L23)

The clock for a search in matchmaking. It runs on when the game tries again, because the player sees that as one search. With the default setting, bots may fill in after 8 seconds of looking for a game, or after 3 seconds once a group is being gathered. If the group already holds bots, there is no wait. With "Delay" it is 45 seconds, and with "Off" never.

## Hits

### Bullets and players who move into them

**Understood** · [`hit_registration`](../../include/items/hit_registration.h#L12), [`embedded_contact`](../../include/physics/projectile_contact.h#L16)

In multiplayer, a bullet moves in steps. A player can move over the tip of a bullet between two steps. The next step then starts inside the body and sees only the way out, so the hit was lost.

For the Battle Rifle, Carbine, Sniper Rifle and Beam Rifle, [`embedded_contact`](../../include/physics/projectile_contact.h#L16) now looks back a quarter of a unit, about 75 centimeters. It counts a hit only when the tip is inside the same part of the body that the bullet would have entered. A near miss or another limb does not count, and the bullet gets no extra reach. A player who has just started a life or come out of a teleporter is left out.

The first file also holds the test for a second repair: when the host fires a Battle Rifle or Carbine itself, the spread is no longer added twice.

### Writing down what each shot did

**Understood** · [`hit_evidence`](../../include/items/hit_evidence.h#L5), [`HITREG_TRACE`](../../include/items/hit_registration_trace.h#L27)

The first file sets the form of the records about shots: who fired, where the shot went, what it met and what damage was done. A program outside the game reads the same form. Players appear only as their place in the match. The second file writes similar facts as lines of text, only with a switch for testing. The game never reads any of it back.

## Diagnostics

### The list of things that can be recorded

**Understood** · [`e_port_diag_event`](../../include/main/port_diagnostics.h#L13), [`s_port_diag_world`](../../include/main/port_world_diagnostics.h#L8)

Every kind of record has a number in one long list, and new ones are added at the end, so that old recordings can still be read. Records hold numbers only: no names, no paths, no text and no voice. When diagnostics are not built in, all these calls turn into nothing.

[`s_port_diag_world`](../../include/main/port_world_diagnostics.h#L8) adds up the kind, place, speed, direction, health and shield of the objects in a game into two numbers. One is for movement. The other is for health, but it also changes when an object is in a different place. When two machines that should agree get different numbers, it is known which of the two to look at first.

### How well an online game runs

**Understood** · [`simulation_netstats_update`](../../include/networking/simulation_netstats.h#L70), [`NETWORK_TRACE`](../../include/networking/network_trace.h#L14)

In every online campaign game, a line about how it runs goes into the log every 10 seconds: hitches, connection quality, and how often this machine was corrected by the host. A summary follows at the end. It is the first place to look after a report of lag in the campaign. The second file writes single events of the online code. Most need a switch for testing, but a few short notes are always written.

## Saves and files

### Saving a campaign while playing

**Understood** · [`saved_game_files_prepare_async_autosave`](../../include/saved_games/campaign_autosave.h#L25), [`s_checkpoint_array_owners`](../../include/memory/checkpoint_array_owners.h#L10)

The console wrote a campaign to disk only when a lone player chose Save and Quit. Here every checkpoint of a campaign on one PC is also written in the background, for one to four players, with a save of its own for each number of players. The first file lists the calls between the parts that do this: the checkpoint, the files and the menus.

A checkpoint is a plain copy of memory, and it contains addresses of helpers that belong to the running program. After a restart those would point nowhere. [`s_checkpoint_array_owners`](../../include/memory/checkpoint_array_owners.h#L10) remembers the right ones outside the copy and puts them back after loading.

### Files in the console's form

**Understood** · [`variant_layout`](../../include/platform/variant_layout.h#L10), [`port_console_blf_inspect`](../../include/saved_games/console_saved_content.h#L19), [`port_forge_read`](../../include/saved_games/forge_files.h#L12)

A game type in memory begins with an address, which takes 8 bytes here and 4 on the console. [`variant_layout`](../../include/platform/variant_layout.h#L10) knows the difference, so saved game types keep the console's form. Films keep the PC's form, with the address left blank.

The other two are the way in for files from an Xbox 360. One finds the parts of a game type or screenshot, checks the whole file, and only then converts it. The other reads and writes Forge maps, which the game always sees under the same name.

### Maps that players have changed

**Understood** · [`cache_file_mod_layout_error`](../../include/cache/cache_file_mods.h#L32), [`map_mod_blf`](../../include/cache/map_mod_catalog.h#L30), [`port_custom_map_image_check_raw_image`](../../include/interface/custom_map_image_port.h#L13)

Only used with Modded Maps on, which is off by default and keeps the game offline. A changed map no longer carries a valid signature, so other checks take its place. [`cache_file_mod_layout_error`](../../include/cache/cache_file_mods.h#L32) makes sure that the level data lies inside the file and that its six ranges fit together, and gives the reason when they do not. [`map_mod_blf`](../../include/cache/map_mod_catalog.h#L30) does the same for the small file with the map's name and description. A map's picture may be a PNG or JPEG.

## The campaign online, with each player moving at once

### Who can play it together

**Understood** · [`campaign_peer_supports_predicted`](../../include/networking/campaign_netcode_setting.h#L41)

The Campaign Netcode setting is off by default. With it, the campaign uses the way multiplayer works: each machine moves its own player at once. Every machine must be able to do this, so each one in a campaign lobby says so, whatever its own setting is. It uses a mix of three marks that can never appear together in the original game, followed by a version number. The host waits up to one and a half seconds for the answers. If one is missing, the game runs in step, as on the console.

### Passing the mission's script on

**Understood** · [`simulation_campaign_state_record_call`](../../include/networking/simulation_campaign_state.h#L50), [`campaign_protocol`](../../include/networking/simulation_campaign_protocol.h#L10)

The way multiplayer works sends characters, vehicles and weapons, but it knows nothing about missions. Only the host runs the mission's script, so others would miss cutscenes, titles, goals and music. The host therefore writes down those calls of its script that the others need, from a fixed list, and sends them in order. The other machines make the same calls.

An object has a different number on each machine, so [`translate_entities`](../../include/networking/simulation_campaign_protocol.h#L143) changes it to one that both know. A machine that is far behind still does what leaves a lasting change, but skips sounds and titles that are over ([`command_is_history`](../../include/networking/simulation_campaign_protocol.h#L167)). When the host goes back to a checkpoint, everything after it is cut from the list and the others start again from there.

### The small rules of that mode

**Understood** · [`campaign_gameplay`](../../include/networking/campaign_gameplay.h#L8)

Rules that were kept apart from the engine so they can be tested alone. [`pose_period`](../../include/networking/campaign_gameplay.h#L39) decides how often a character's pose is sent: several times a second when it is close, in view or in a fight, and once a second when it is far away. [`needs_refresh`](../../include/networking/campaign_gameplay.h#L97) asks the host again about something that is moving and has not been heard of for over a second, or that has just left a vehicle. [`nearby_in_loaded_section`](../../include/networking/campaign_gameplay.h#L16) lets a player who is close by stay where they are when the mission moves on.

### A name kept for older code

**Understood** · [`NETWORKING_TOOLS_NETWORK_BLF_PAYLOAD_H`](../../include/networking/tools/network_blf_payload.h#L1)

Only passes on to another file. What it once held is now in the original engine's own header.
