# How the menus and the in-game display work

This page follows a player from the main menu to a lobby, into a match and out again, across the 117 files in `tu/interfacelibxbox/`. Look up a single file in [the interface file reviews](interface-reviews.md). The [scoreboard](slayer-reviews.md) has its own page.

A **screen** is anything that opens: a menu, a question box, the scoreboard. A **widget** is one piece of a screen, such as a text, a picture or a list. The **layout** is the part of a screen that comes from the map file: positions, colours, fonts, words and animations. The **HUD** is the in-game display: crosshair, shields, motion sensor, medals.

## The short version

1. Nothing opens a screen directly. Code posts a message, and the menu system acts on it at its next update.
2. The main menu, lobby, search, match found and after-match screens follow the state of the network session. The button only changes that state.
3. Layouts and most words are data. The code supplies the values, decides which rows can be used, and acts on the choice.
4. Menus do not change a game by themselves. They ask the party, the shared action queue or the player's profile to change.
5. The HUD takes one snapshot of the player on every update. Each piece shows itself when its conditions fit that snapshot.

## One pass of the menus

[`user_interface_update`](../../tu/interfacelibxbox/user_interface.cpp#L174) runs once per pass of the main loop while a map is active:

| Order | Step | Start at |
| --- | --- | --- |
| 1 | Read the controllers and turn buttons and sticks into menu events | [`event_manager_update`](../../tu/interfacelibxbox/user_interface_controller.cpp#L533) |
| 2 | Saved files and messages from the platform, such as a sign-in or an accepted invite | [`update_xenon_messages`](../../tu/interfacelibxbox/user_interface_messages.cpp#L329) |
| 3 | Compare the network state with the open screen, and change the screen if they differ | [`c_gui_location_manager::update`](../../tu/interfacelibxbox/gui_location_manager.cpp#L161) |
| 4 | Give each open screen its messages, act on those that nobody took, then update every screen | [`c_window_manager::update`](../../tu/interfacelibxbox/user_interface_window_manager.cpp#L2109) |
| 5 | Choose which error or warning to show | [`gui_error_manager_update`](../../tu/interfacelibxbox/user_interface_error_manager.cpp#L328) |
| 6 | Start games that were waiting, joins, and the "please wait" box | [`user_interface_networking_join_update`](../../tu/interfacelibxbox/user_interface_networking.cpp#L433) |

There are five stacks of screens: one for each of four players, and one shared by the whole console. Each holds up to ten. The newest screen in a stack gets a button first.

All screens share one fixed block of memory. When it is full, a new screen does not appear and nothing crashes. A missing screen is therefore worth checking against that limit.

## Where the player is decides the screen

[`user_interface_networking_get_current_location`](../../tu/interfacelibxbox/user_interface_networking.cpp#L557) gives one of six answers, or none while a game is starting:

| Place | Screen |
| --- | --- |
| Main menu | Main menu |
| Lobby | The lobby of the present mode: campaign, matchmaking, custom games, Forge or theater |
| Searching | Search progress |
| Match found | Players, map, veto and countdown |
| In game | None of these. The Start menu and the HUD take over |
| After a match | The lobby shown between two matches |

A change waits until half a second after the last one. This is why choosing "Matchmaking" on the main menu does not open a lobby screen in the code: it sets the mode of the party, and the menu follows. It is also why a menu that seems stuck is usually waiting for the [network session](network.md#sessions).

## From a list row to an action

1. The screen loads its layout and its **data sources**. A data source is a table: rows, each with named values. [`c_gui_data_array::get_element`](../../tu/interfacelibxbox/user_interface_data.cpp#L219) answers "what is the value called X in row 3".
2. A list shows a part of that table. Each entry looks up its row again every time, with [`c_gui_list_item_widget::get_element_handle`](../../tu/interfacelibxbox/c_gui_list_item_widget.cpp#L124).
3. Options the player may not use are switched off in the table, so the list skips them.
4. A press goes to the piece in focus, then to the screen. The screen's own code gets the chosen row and acts on its name.
5. If a question is needed, the screen asks for a box by name. [`c_gui_dialog_screen_widget::set_dialog_name`](../../tu/interfacelibxbox/gui_screen_dialog.cpp#L174) finds its words and choices in the data, and the answer comes back as a message.

To find what a menu option does, search for its name in the function that ends in `handle_list_item_chosen` for that screen. To find why it is missing, look where that screen switches rows off.

## Words on screen

Text can hold two kinds of blanks. Special characters stand for things such as a button or the map name ([`user_interface_parse_string`](../../tu/interfacelibxbox/user_interface_text.cpp#L537)). Tags in angle brackets belong to one screen or to all of them ([`c_user_interface_text_parse_manager::register_parser`](../../tu/interfacelibxbox/user_interface_text_parser.cpp#L93)). Both are filled in again each time the text is drawn, so a countdown or a name inside a sentence stays right without rebuilding the screen.

## The lobby

All five lobbies share [`c_gui_screen_pregame_lobby::update`](../../tu/interfacelibxbox/gui_screen_pregame_lobby.cpp#L1183). The menus read the shared settings of the party. Only the matchmaking lobby also shows downloaded data: the description of the playlist, the number of players and the world map. Every change goes through [`user_interface_squad_set_multiplayer_map_internal`](../../tu/interfacelibxbox/user_interface_session.cpp#L1635) and its neighbours, and only the leader can make one.

- **Setup.** Each mode except the theater remembers its last setup. [`gui_pregame_setup_manager_restore_game_setup_internal`](../../tu/interfacelibxbox/gui_pregame_setup_manager.cpp#L363) puts it back and replaces what no longer exists.
- **Choosing.** Level, difficulty, map, game type, playlist, film and network all use one two-column chooser, [`c_gui_screen_pregame_selection::set_current_category`](../../tu/interfacelibxbox/gui_screen_pregame_selection.cpp#L742).
- **Starting.** When a game cannot start, [`get_start_status_text`](../../tu/interfacelibxbox/gui_screen_pregame_lobby.cpp#L407) picks one of about 60 reasons.
- **Names.** On Live, a name that a player made up is replaced by a neutral one until it has been checked.
- **Changing network.** Going from offline to system link or Live ends the party and makes a new one with the same setup.

## The Start menu

[`c_start_menu_screen_widget::load_pane`](../../tu/interfacelibxbox/gui_screen_start_menu.cpp#L276) is a frame around smaller pages, up to eight deep. Its first page depends on what is running: Headquarters on the main menu, or the page for campaign, multiplayer, Forge or a film.

| Choice | What really happens |
| --- | --- |
| Restart level, last checkpoint | A request goes into the [shared action queue](network.md#one-frame), so that every machine does it at the same step |
| Forge edits, map reset, edit mode | The same queue |
| Leave, end game | A question first, then the network session changes and the menu follows |
| Controls, display, appearance | Written to the player's profile at once, saved in the background |
| File Share transfers | Put in a line that only moves on the main menu |

Most control settings reach the game in one place: [`c_player_profile_interface::propagate_settings`](../../tu/interfacelibxbox/c_player_profile.cpp#L965) passes the profile to the input system. The ten look sensitivity steps are defined there, from 80 to 260 degrees per second across and 40 to 130 up and down.

## The in-game display

1. [`c_chud_update_user_data`](../../tu/interfacelibxbox/chud.cpp#L4132) gathers the snapshot: weapons, shields, health, zoom, grenades, equipment, vehicle, game type, team, voice and network state.
2. [`compute_desired_widget_state`](../../tu/interfacelibxbox/chud.cpp#L1611) tests each piece against it: hidden, shown, flashing or a single pulse.
3. [`chud_compute_anchor_basis`](../../tu/interfacelibxbox/chud_draw.cpp#L2564) places the piece, cuts it into tiles and bends it into the curved shape.

Because the conditions are data, most questions such as "why is this icon not shown" have their answer in the snapshot or the layout and not in code for that icon.

| Part | Limits found in the code |
| --- | --- |
| Pieces | 128 for each player |
| Motion sensor | 20 targets, a trail of ten updates. A player shows when moving faster than 5% above sneaking speed |
| Navigation markers | 20 for each player. The oldest gives way |
| Medals | Four at once, five seconds each |
| First-person weapon | Follows the real weapon. The length of its melee and reload animation sets the timing of the real action |

In the last row, something on screen also decides something in the game. [`weapon_get_deterministic_first_person_animation_duration_ticks`](../../tu/interfacelibxbox/first_person_weapons.cpp#L768) is where that happens.

## Where to look

| Question | Start at |
| --- | --- |
| Why did this screen open or close by itself? | [`c_gui_location_manager::update`](../../tu/interfacelibxbox/gui_location_manager.cpp#L161), then the session state |
| Why does a new screen not open? | [`c_window_manager::named_screen_defined_in_code`](../../tu/interfacelibxbox/user_interface_window_manager.cpp#L1141), then [`user_interface_memory_initialize`](../../tu/interfacelibxbox/user_interface_memory.cpp#L62) |
| Why is an option grey or missing? | The part of that screen's file that switches rows off, such as [`c_start_menu_game_campaign::initialize_datasource`](../../tu/interfacelibxbox/start_menu_game_campaign.cpp#L178) |
| Why can we not start the game? | [`get_start_status_text`](../../tu/interfacelibxbox/gui_screen_pregame_lobby.cpp#L407) |
| Where does this error text come from? | [`gui_error_manager_update`](../../tu/interfacelibxbox/user_interface_error_manager.cpp#L328) |
| Why does a prompt show the wrong button? | [`user_interface_parse_string`](../../tu/interfacelibxbox/user_interface_text.cpp#L537) |
| Why is a HUD piece not shown? | [`c_chud_update_user_data`](../../tu/interfacelibxbox/chud.cpp#L4132) |
| Why did someone not appear on the motion sensor? | [`c_chud_motion_sensor::object_should_be_tracked`](../../tu/interfacelibxbox/chud_motion_sensor.cpp#L339), then [`c_chud_motion_sensor::entity_create_blip`](../../tu/interfacelibxbox/chud_motion_sensor.cpp#L631) |
| Why does "pick up" not appear? | [`chud_post_action_response`](../../tu/interfacelibxbox/chud_messaging.cpp#L627) |
| Why is this armour locked? | [`c_player_profile_interface::get_unlockable_unlocked`](../../tu/interfacelibxbox/c_player_profile.cpp#L676) |
| Why did a setting not stay? | [`write_player_profile_interface_to_xenon_profile`](../../tu/interfacelibxbox/c_player_profile_storage.cpp#L523) |
| Why is an upload not moving? | [`online_file_manager_is_running`](../../tu/networkinglibxbox/online_files.cpp#L705) |
| What decides the pages of a match report? | [`c_gui_screen_carnage_report::setup_pages`](../../tu/interfacelibxbox/gui_screen_carnage_report.cpp#L291) |
| What decides its top medals? | [`c_gui_top_medals_data::initialize`](../../tu/interfacelibxbox/gui_screen_carnage_report.cpp#L1002) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `gui_screen_campaign_options.cpp` | The screenshot browser |
| `c_gui_screen_forge_legal` | The box before the first Forge save, kept in the file of the test version's message of the day |

## Left in the source

These parts exist but do nothing useful in this version:

- An [overhead map](interface-reviews.md#an-overhead-map-that-was-never-finished) that is only cleared, and a [caption display](interface-reviews.md#an-unused-caption-display) that can only print test lines.
- Text blanks that always give the same answer: [`parse_hud_quantity_string`](../../tu/interfacelibxbox/user_interface_text.cpp#L370) says 42, and [`parse_matchmaking_game_countdown_string`](../../tu/interfacelibxbox/user_interface_text.cpp#L339) says ":00".
- Locks and notices of the public test versions.
- Three switches for saving films automatically. They are stored, and nothing else in this source reads them.
- A debug display for campaign scoring and a table of made-up test rows.

## Oddities of the original game

These look like mistakes, but the console game does exactly the same, so they belong to Halo 3 and not to this port. They were compared by reading the code, not in play.

- [`c_gui_group_widget::contains_submenu_control_definition`](../../tu/interfacelibxbox/c_gui_group_widget.cpp#L127) looks up the template of a sub-list but never stores it, so a sub-list that takes its name from its template is not found.
- The connection quality in the list of open games is always zero, so sorting by it puts games that can be joined first and then sorts by player count ([`c_games_datasource::update`](../../tu/interfacelibxbox/gui_game_browser.cpp#L684)).
- The check that a File Share owner is a friend still handles its result, but nothing starts it ([`gui_start_menu_hq_service_record_file_share_item_selected_update_prepare_to_download`](../../tu/interfacelibxbox/gui_start_menu_hq_service_record_file_share_item_selected.cpp#L634)).
- The text for the largest party of a playlist is always empty ([`parse_xml_hopper_maximum_party_size`](../../tu/interfacelibxbox/gui_screen_pregame_selection.cpp#L598)).

## Evidence limits

All of this comes from reading the source at this revision, on the PC branch. No menu was opened and no layout from a map file was examined for this page, so what a screen looks like and which pieces the HUD contains are not described. Where a limit or time comes from the game's data, the page says so and does not give the value. The port's own menu pages and settings under `port/` are outside `tu/` and are not covered by these ratings.
