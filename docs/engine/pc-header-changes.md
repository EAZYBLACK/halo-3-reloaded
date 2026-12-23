# What the PC version changes in the shared headers

The headers in `include/` describe the records, lists and functions that many files of the original engine share. There are 3,694 of them. 47 were added by this project and are described in [the notes on added headers](pc-shared-headers-reviews.md). Of the others, 335 hold something that differs between the console and the PC, and this page says what. What happens inside the source files is on the page [What the PC version changes inside the original engine](pc-changes.md).

Most of the changes do not alter the game. They are there because a PC has a different processor and a different compiler: its memory addresses are twice as long, it keeps the parts of a number in the opposite order, and it does not lay out the finished program the way the console's compiler did. The changes that do alter something come first.

Two small differences occur in many more headers and are not listed one by one. Where a map holds an address, about 60 other headers write `TAG_POINTER`, which is a short address on PC and an ordinary one on the console. And about 370 others check the size of a record only where addresses take 32 bits.

These notes were made by reading the source, not by comparing the two versions while they run.

## What the game gains or does differently

Each of these headers makes room for a change in the source files. In the "Kind" column, **Different** means that the game behaves or looks different from the console. **Fix** puts something right. **Added** is something that the console version does not have.

| File | Kind | What the PC version does |
| --- | --- | --- |
| render_transparents.h<br>[`k_maximum_transparent_count`](../../include/render/render_transparents.h#L106) | Different | One view can hold 2,048 see-through parts, such as smoke, glass and glows. The console stops at 1,024. |
| render_object_globals_types.h<br>[`contexts`](../../include/render/render_object_globals_types.h#L43) | Different | One view can hold 2,048 objects made of 16,384 parts, twice as many as on the console. |
| render_visibility_cached_state_types.h<br>[`last_access_frame`](../../include/render/render_visibility_cached_state_types.h#L33) | Fix | The stored light of an object remembers the picture it was last used in, so an entry that is in use is not given to another object. |
| camera_fx_values.h<br>[`last_update_interval`](../../include/render/camera_fx_values.h#L17) | Fix | Remembers the thirtieth of a second in which the brightness last moved. That is how the eye gets used to light and dark at the console's speed at any frame rate. |
| rasterizer_globals.h<br>[`port_d3d_vertical_blank_rate`](../../include/rasterizer/rasterizer_globals.h#L15) | Added | Gives the game the PC's own timing: how often the screen refreshes, and an exact clock. |
| rasterizer_vertex_buffer.h<br>[`rasterizer_set_vertex_stream_with_offset`](../../include/rasterizer/rasterizer_vertex_buffer.h#L50) | Added | Drawing can start partway into a list of points. The PC uses it to draw many copies of the small decorations in a level at once. |
| rasterizer_dynamic_render_target_types.h<br>[`dispose_global_temporary_buffers`](../../include/rasterizer/rasterizer_dynamic_render_target_types.h#L48) | Added | The extra pictures can be thrown away and made again, for when the size of the window changes. |
| rasterizer_dynamic_screen_calls.h<br>[`rasterizer_draw_dynamic_screen_triangles`](../../include/rasterizer/dx9/rasterizer_dynamic_screen_calls.h#L10) | Added | Menu shapes with more than four corners can be drawn. |
| main_time.h<br>[`main_time_wait_for_frame`](../../include/main/main_time.h#L13) | Added | The wait for the next picture can come before the controls are read. |
| restricted_memory.h<br>[`has_unclaimed_mirror`](../../include/cache/restricted_memory.h#L199) | Added | The game hands the drawing thread a copy of what to draw. The drawing thread can now be woken for it, can take the copy without waiting, and the game can ask whether one is still unused. |
| sound_cache_file_reader.h<br>[`cancel_pending_reads`](../../include/cache/sound_cache_file_reader.h#L25) | Fix | Reads that are still under way can be called off before their memory is used for something else. |
| following_camera.h<br>[`get_acceleration_offset`](../../include/camera/following_camera.h#L29) | Added | Lets the pictures between two steps know how far the camera behind a vehicle lags, so that it moves smoothly at high frame rates. |
| input_abstraction.h<br>[`input_abstraction_button_down_input_frames`](../../include/input/input_abstraction.h#L15) | Added | Tells how long a button has been held, at most 60 counts a second, so a high frame rate does not make it run faster. Forge uses it. |
| weapons.h<br>[`weapon_redraw_lowered_sword`](../../include/items/weapons.h#L48) | Fix | An energy sword that is raised again lights up again. |
| draw_string_types.h<br>[`_text_flag_hud_line_bounds`](../../include/text/draw_string_types.h#L42) | Added | A way of measuring text for the names above players and markers. With the sharper letters it counts the full height of a line, so the text stays in its place. |
| user_interface_text_render.h<br>[`user_interface_text_fit_single_line`](../../include/interface/user_interface_text_render.h#L45) | Added | A line of menu text that is too long for its panel can be made to fit. Also lets the game draw text for the pages that lie over the picture. |
| gui_screen_main_menu.h<br>[`get_string_by_string_id`](../../include/interface/gui_screens/main_menu/gui_screen_main_menu.h#L44) | Added | The entry that leaves the game is called "QUIT". |
| gui_screen_pregame_lobby.h<br>[`get_string_by_string_id`](../../include/interface/gui_screens/pregame_lobby/gui_screen_pregame_lobby.h#L158) | Added | The lobby can show the names and values of PC settings. |
| gui_screen_game_options.h<br>[`get_string_by_string_id`](../../include/interface/gui_screens/game_options/gui_screen_game_options.h#L106) | Added | Holds the texts of the "Bot Count" option. |
| gui_screen_scoreboard_types.h<br>[`get_emblem_info_for_widget`](../../include/interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h#L130) | Added | The scoreboard draws the Bungie.net mark on the row of a person. |
| start_menu_settings.h<br>[`e_pc_reset_state`](../../include/interface/gui_screens/start_menu/panes/settings/start_menu_settings.h#L45) | Added | The settings page holds the PC settings and "Reset to defaults", which asks before it does anything. |
| start_menu_settings_controls.h<br>[`handle_list_item_chosen`](../../include/interface/gui_screens/start_menu/panes/settings_controls/start_menu_settings_controls.h#L108) | Added | The controls page can show PC settings, and changes one when it is chosen. |
| start_menu_settings_appearance_colors.h<br>[`update_render_state`](../../include/interface/gui_screens/start_menu/panes/settings_appearance_colors/start_menu_settings_appearance_colors.h#L17) | Added | The frame around the chosen color takes on that color, including the extra armor colors, which are off by default. |
| gui_start_menu_hq_service_record_file_share.h<br>[`update_slots`](../../include/interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share.h#L70) | Added | The file share page can be built upon by the pages of the Blam Network menu. |
| life_cycle_handler_pre_game.h<br>[`LIFE_CYCLE_PRE_GAME_MAXIMUM_CAMPAIGN_LOCAL_PLAYERS`](../../include/networking/logic/life_cycle/life_cycle_handler_pre_game.h#L11) | Different | Up to four players on one PC can start a campaign, a setting that is on by default. The console allows two. |
| simulation.h<br>[`simulation_campaign_starting_on_channel`](../../include/simulation/simulation.h#L26) | Added | For the predicted campaign: tells that a machine is still loading, so the wait for it is not taken for a lost connection. |
| simulation_view.h<br>[`reopen`](../../include/simulation/simulation_view.h#L119) | Added | For the predicted campaign: after a checkpoint is loaded, the host sends everything to the other machines again, without a new connection. |
| scenario.h<br>[`scenario_try_commit_zone_resources`](../../include/scenario/scenario.h#L46) | Fix | Loading a part of a level can report that it failed, so the game can go back to the menu. |
| game_state.h<br>[`game_state_header_valid`](../../include/saved_games/game_state.h#L63) | Added | A save can be checked before "Resume" is offered. |
| saved_film_runtime.h<br>[`saved_film_is_recording_to_file`](../../include/saved_games/saved_film_runtime.h#L24) | Fix | Tells whether a film file is being written at this moment, so the clean-up leaves it alone. |

## Same result, built differently

### The order of bytes and halves

The files of the game hold their numbers the way the console's processor keeps them, with the largest part first. A PC keeps the smallest part first. These headers hold the places where numbers are turned round. Two of them also repeat how the console's processor shifts a number.

| File | What it holds |
| --- | --- |
| cache_file_byte_swap.h<br>[`cache_file_tags_to_host`](../../include/cache/cache_file_byte_swap.h#L21) | The one place where the data of a map is turned round: the start of the file and the level data once when a map is loaded, and each piece that is read later once when it arrives. A piece with a damaged animation is refused. |
| bitstream.h<br>[`bitstream_load_word`](../../include/memory/bitstream.h#L33) | Messages to other players and films keep the console's order. Also makes a shift by 64 places give zero, as the console's processor does. A PC's would leave old bits in the message. |
| network_blf.h<br>[`network_blf_payload_unsigned_long`](../../include/networking/tools/network_blf.h#L8) | Numbers in files from the online service are turned round when they are read. |
| random_math.h<br>[`random_seed_high_half`](../../include/math/random_math.h#L31) | Random numbers are taken from the upper half of the seed, as on the console. The same line of code would take the lower half on a PC, which repeats after a few draws. |
| phys_half.h<br>[`phys_half`](../../include/phys/phys_half.h#L6) | A number is cut to half its length in a way that every compiler reads the same. |
| saved_game_files_blf_variant.h<br>[`s_blf_game_variant_payload`](../../include/saved_games/saved_game_files_blf_variant.h#L9) | Game types are saved the way the console saves them, whatever their size in memory is on PC. |
| cseries.h<br>[`BIG_ENDIAN_VIEW_INDEX`](../../include/cseries/cseries.h#L25) | Gives the place of the largest part of a number that is also read piece by piece. |
| phys_schema.h<br>[`PHYS_SCHEMA_TAG_OFFSET`](../../include/phys/phys_schema.h#L10) | The kind of a physics record lies in the smallest quarter of its first number. That is the last quarter on the console and the first on PC. |
| sound_cache_file_definitions.h<br>[`SOUND_PERMUTATION_BIT`](../../include/sound/sound_cache_file_definitions.h#L56) | The game notes which versions of a sound were played in a number with 32 places, although a sound can have up to 63 versions. On the console, noting one past the end does nothing. On PC that has to be said. |
| file_last_modification_date.h<br>[`s_file_last_modification_date`](../../include/tag_files/file_last_modification_date.h#L6) | The date of a file is one number in two halves, and Windows hands over the smaller half first. |

### Small numbers packed into one

To save room, the game often packs several small numbers into one large one. The console's compiler fills it from the top, and the PC's from the bottom. These headers list the small numbers in the opposite order on PC, so that each one stands for the same thing.

- `ai`: [actor_datum.h](../../include/ai/actor_datum.h), [pathfinding_geometry.h](../../include/ai/pathfinding_geometry.h), [prop_ref_datum.h](../../include/ai/prop_ref_datum.h)
- `cache`: [cache_file_bulk_reader_set_bits_types.h](../../include/cache/cache_file_bulk_reader_set_bits_types.h), [cache_file_bulk_reader_slot_bits_types.h](../../include/cache/cache_file_bulk_reader_slot_bits_types.h)
- `game`: [game_results_statistic_shared_types.h](../../include/game/game_results_statistic_shared_types.h)
- `items`: [projectile_definitions.h](../../include/items/projectile_definitions.h)
- `models`: [model_damage_info.h](../../include/models/model_damage_info.h)
- `networking`: [simulation_event_definition.h](../../include/networking/simulation/simulation_event_definition.h)
- `phys`: [phys_chain_schema_types.h](../../include/phys/phys_chain_schema_types.h), [phys_island.h](../../include/phys/phys_island.h), [phys_shift_solver_results_schema.h](../../include/phys/phys_shift_solver_results_schema.h)
- `physics`: [bsp3d.h](../../include/physics/bsp3d.h)
- `rasterizer`: [rasterizer_xenon_memory_request_types.h](../../include/rasterizer/xenon/rasterizer_xenon_memory_request_types.h)
- `shell`: [shell_xenon.h](../../include/shell/shell_xenon.h)
- `simulation`: [packed_value_types.h](../../include/simulation/game_interface/packed_value_types.h)
- `sound`: [sound_cache_file_gestalt.h](../../include/sound/sound_cache_file_gestalt.h), [sound_playback_controller_types.h](../../include/sound/sound_playback_controller_types.h), [sound_source_types.h](../../include/sound/sound_source_types.h)
- `structures`: [structure_portal_reference_types.h](../../include/structures/structure_portal_reference_types.h)
- `text`: [font_cache_character_types.h](../../include/text/font_cache_character_types.h)
- `units`: [unit_definitions.h](../../include/units/unit_definitions.h)

### True or false values that also hold numbers

In some records the same place was described as a true or false value and as a number. The PC's compiler may treat every value other than 0 and 1 in such a place as an error of the program, and cut it down. In these headers the place is always a number on PC.

| File | What it holds |
| --- | --- |
| effect_datum.h<br>[`first_person`](../../include/effects/effect_datum.h#L62) | Which of the four players see an effect as their own. As a true/false value it only worked for the first: players 2 to 4 in split screen had no muzzle flash. |
| weapon_datum_types.h<br>[`prediction_ticks`](../../include/ai/weapon_datum_types.h#L76) | A number of steps. |
| actor_type_grunt_types.h<br>[`active`](../../include/ai/actor_type_grunt_types.h#L51) | The stage of an action that several characters do together, from 0 to 3. |
| path_types.h<br>[`allow_broken_sectors`](../../include/ai/path_types.h#L25) | The kind of route a character looks for. |
| observer_globals_types.h<br>[`updated`](../../include/camera/observer_globals_types.h#L78) | The state of each player's camera. |
| impact.h<br>[`sound_only`](../../include/physics/impact.h#L25) | What is known about a collision between objects, and for how long it was not used. |
| unit_types.h<br>[`seat_exit_queued`](../../include/units/unit_types.h#L165) | A number of steps, used when a character gets into or out of a seat. |
| saved_film_globals.h<br>[`initialized`](../../include/saved_games/saved_film_globals.h#L26) | The first letter of a film's name lies in the same place. |

### Room for longer addresses

A memory address takes 64 bits on PC and 32 on the console. Records that hold addresses grow, and everything that has to hold those records grows with them.

| File | What it holds |
| --- | --- |
| havok_runtime_pool_class.h<br>[`k_runtime_pool_page_size`](../../include/physics/havok_runtime_pool_class.h#L12) | The memory for moving things in the physics: 512 blocks of 16,384 bytes. The console has 450 of 8,192. |
| havok_memory_globals.h<br>[`k_runtime_pool_size`](../../include/physics/havok_memory_globals.h#L14) | The whole of the physics memory, more than twice the console's. |
| havok_memory_class.h<br>[`k_havok_stack_area_size`](../../include/physics/havok_memory_class.h#L11) | Working memory of the physics, twice the console's. |
| havok_tag_unpack_64.h<br>[`havok_unpack_alloc_64`](../../include/physics/havok_tag_unpack_64.h#L38) | Collision shapes in a map have places for short addresses only. The first time they are used they are copied into larger records, and the original is marked so it happens once. |
| rasterizer_memory_types.h<br>[`buffer`](../../include/rasterizer/rasterizer_memory_types.h#L11) | Working memory for drawing one picture: 1 megabyte in place of 164 kilobytes. |
| chud_dispose_state_types.h<br>[`chud_dispose_state`](../../include/interface/chud/chud_dispose_state_types.h#L11) | An address that was never used made this record too long, and its neighbor wrote over the end. The screen effects of Cortana and the Gravemind stopped at once. |
| network_storage_cache.h<br>[`m_write_buffer`](../../include/networking/logic/storage/network_storage_cache.h#L47) | One byte more, because the record that is copied into it is one byte longer than the place the original code keeps for it. |
| tag_types.h<br>[`s_tag_pointer`](../../include/tag_files/tag_types.h#L12) | A map stores addresses in 32 bits. This type reads and writes them, and stops the game if an address does not fit. |
| pointer_utilities.h<br>[`address_from_pointer`](../../include/cseries/pointer_utilities.h#L9) | Does this for addresses that the game keeps in ordinary numbers, but does not stop the game when one does not fit. On Macs with Apple chips the addresses are moved, because the system does not give out low ones. |
| rasterizer_textures_cache.h<br>[`c_rasterizer_texture_ref`](../../include/rasterizer/rasterizer_textures_cache.h#L19) | Does this for pictures. Only the version for Macs with Apple chips checks that the address fits. |
| network_leaderboard_globals_types.h<br>[`query_downloader_storage`](../../include/networking/logic/network_leaderboard_globals_types.h#L46) | The record of a player's rank has room for the longer download record. Without it, each player's data ran over into the next. |
| network_http_request_queue_internals.h<br>[`http_request_queue_layout_check`](../../include/networking/logic/storage/network_http_request_queue_internals.h#L149) | Two descriptions of the same list of downloads are checked against each other when the game is built. |
| phys_collide.h<br>[`m_user_data`](../../include/phys/phys_collide.h#L29) | The other way round: a value is kept short, so that the record does not grow. |
| zlib_types.h<br>[`uLong`](../../include/zlib/zlib_types.h#L11) | Also the other way round: on Linux and macOS this kind of number would be twice as long. It is kept as short as on Windows and the console. |

In these headers a record, or the place that holds it, is larger on PC, or an address that was kept as an ordinary number is kept as an address:

- `animations`: [animation_manager.h](../../include/animations/animation_manager.h), [animation_manager_mixing_board_inline.h](../../include/animations/animation_manager_mixing_board_inline.h), [animation_manager_queries.h](../../include/animations/animation_manager_queries.h), [mixing_board.h](../../include/animations/mixing_board/mixing_board.h)
- `bink`: [bink_playback_types.h](../../include/bink/bink_playback_types.h), [binkxa.h](../../include/bink/binkxa.h)
- `cache`: [asynchronous_io_marker_types.h](../../include/cache/asynchronous_io_marker_types.h), [cache_file_tag_resource_runtime_interface.h](../../include/cache/cache_file_tag_resource_runtime_interface.h), [cache_files_windows.h](../../include/cache/cache_files_windows.h), [geometry_storage.h](../../include/cache/geometry_storage.h), [sound_cache_hash_source.h](../../include/cache/sound_cache_hash_source.h), [tag_resource_cache_thread_lock.h](../../include/cache/tag_resource_cache_thread_lock.h), [tag_resource_paging_decoder.h](../../include/cache/tag_resource_paging_decoder.h), [tag_resource_paging_task.h](../../include/cache/tag_resource_paging_task.h)
- `camera`: [director_storage_types.h](../../include/camera/director_storage_types.h), [director_vtables.h](../../include/camera/director_vtables.h)
- `cseries`: [async_helpers.h](../../include/cseries/async_helpers.h), [create_file_task_types.h](../../include/cseries/create_file_task_types.h), [xdk_async_io.h](../../include/cseries/xdk_async_io.h), [xdk_memory.h](../../include/cseries/xdk_memory.h), [xenon_platform_api.h](../../include/cseries/xenon_platform_api.h)
- `game`: [game_engine_assault_variant.h](../../include/game/game_engine_assault_variant.h), [game_engine_ctf_variant.h](../../include/game/game_engine_ctf_variant.h), [game_engine_message_queue_types.h](../../include/game/game_engine_message_queue_types.h), [game_engine_oddball_variant.h](../../include/game/game_engine_oddball_variant.h), [game_engine_slayer.h](../../include/game/game_engine_slayer.h), [game_variant.h](../../include/game/game_variant.h), [multiplayer_game_hopper_download_storage.h](../../include/game/multiplayer_game_hopper_download_storage.h)
- `interface`: [gui_custom_bitmap_storage_item.h](../../include/interface/gui_custom_bitmap_storage_item.h), [gui_widget_types.h](../../include/interface/gui_widget_types.h), [screenshot_capture_storage_types.h](../../include/interface/screenshot_capture_storage_types.h)
- `memory`: [game_state_globals.h](../../include/memory/game_state_globals.h)
- `multithreading`: [interlocked_slist_push.h](../../include/multithreading/interlocked_slist_push.h)
- `networking`: [network_channel.h](../../include/networking/delivery/network_channel.h), [network_session.h](../../include/networking/session/network_session.h), [simulation_entity_database_operations.h](../../include/networking/simulation/simulation_entity_database_operations.h), [transport_qos_types.h](../../include/networking/transport/transport_qos_types.h)
- `phys`: [phys_limited_hinge_data.h](../../include/phys/phys_limited_hinge_data.h), [phys_scalar_types.h](../../include/phys/phys_scalar_types.h), [phys_thread_memory.h](../../include/phys/phys_thread_memory.h)
- `physics`: [character_physics_definitions_internals.h](../../include/physics/character_physics_definitions_internals.h), [character_physics_shape_types.h](../../include/physics/character_physics_shape_types.h), [collision_bsp_physics_definitions.h](../../include/physics/collision_bsp_physics_definitions.h), [collision_instanced_geometry_definition_types.h](../../include/physics/collision_instanced_geometry_definition_types.h), [collision_model_bsp_iterator_internals.h](../../include/physics/collision_model_bsp_iterator_internals.h), [collision_model_definitions.h](../../include/physics/collision_model_definitions.h), [havok_component_inline.h](../../include/physics/havok_component_inline.h), [havok_monitor_storage.h](../../include/physics/havok_monitor_storage.h), [physics_model_definition_types.h](../../include/physics/physics_model_definition_types.h), [water_physics_queries.h](../../include/physics/water_physics_queries.h)
- `rasterizer`: [rasterizer_timing_types.h](../../include/rasterizer/rasterizer_timing_types.h)
- `render`: [render_objects_static_lighting_setup_types.h](../../include/render/render_objects_static_lighting_setup_types.h)
- `saved_games`: [saved_film_recording_types.h](../../include/saved_games/saved_film_recording_types.h), [saved_film_stream_compressor.h](../../include/saved_games/saved_film_stream_compressor.h)
- `sound`: [sound_datum.h](../../include/sound/sound_datum.h), [sound_effect_manager_internals.h](../../include/sound/sound_effect_manager_internals.h), [sound_impulse_definition.h](../../include/sound/sound_impulse_definition.h)
- `tag_files`: [tag_resource_cache_external_access.h](../../include/tag_files/tag_resource_cache_external_access.h)

### Things that had a fixed place in the console's program

In the finished console program, some values lie at a known distance from others, and the original reads them that way. On PC every value has a name and a place of its own.

- `ai`: [ai_debug_throttled_global.h](../../include/ai/ai_debug_throttled_global.h), [ai_math_constants.h](../../include/ai/ai_math_constants.h)
- `cache`: [cache_file_runtime_globals.h](../../include/cache/cache_file_runtime_globals.h), [cache_files_globals_types.h](../../include/cache/cache_files_globals_types.h)
- `gpu_particle`: [contrail_layout_types.h](../../include/gpu_particle/contrail_layout_types.h), [light_volume_gpu_globals.h](../../include/gpu_particle/light_volume_gpu_globals.h)
- `interface`: [user_interface_window_manager.h](../../include/interface/user_interface_window_manager.h)
- `main`: [main_render_globals.h](../../include/main/main_render_globals.h)
- `math`: [function_definitions_constants.h](../../include/math/function_definitions_constants.h), [real_constant_pool_access.h](../../include/math/real_constant_pool_access.h)
- `networking`: [network_banhammer_dependencies.h](../../include/networking/logic/network_banhammer_dependencies.h), [network_globals.h](../../include/networking/network_globals.h), [voice_filter.h](../../include/networking/online/voice_filter.h), [network_session_runtime_bindings.h](../../include/networking/session/network_session_runtime_bindings.h), [transport_qos_globals.h](../../include/networking/transport/transport_qos_globals.h)
- `objects`: [object_animation.h](../../include/objects/object_animation.h)
- `phys`: [phys_rigid_body.h](../../include/phys/phys_rigid_body.h)
- `physics`: [havok_dependencies.h](../../include/physics/havok_dependencies.h)
- `rasterizer`: [rasterizer_dynamic_render_targets.h](../../include/rasterizer/rasterizer_dynamic_render_targets.h), [rasterizer_viewport_state.h](../../include/rasterizer/rasterizer_viewport_state.h), [rasterizer_xenon_device_caps.h](../../include/rasterizer/xenon/rasterizer_xenon_device_caps.h)
- `sound`: [sound_xaudio_xenon_imports.h](../../include/sound/sound_xaudio_xenon_imports.h), [state_variable_filter_effect.h](../../include/sound/xenon/dsp/state_variable_filter_effect.h)

### Values that must be ready before the game starts

The tables of the particle effects are part of the console's finished program. On PC these headers let the compiler work them out in advance, so they are ready before anything uses them.

- `gpu_particle`: [common_gpu.h](../../include/gpu_particle/common_gpu.h), [constant_table_types.h](../../include/gpu_particle/constant_table_types.h), [gpu_buffer.h](../../include/gpu_particle/gpu_buffer.h), [shader_slot_types.h](../../include/gpu_particle/shader_slot_types.h)

### Functions the console's program shares

Where two functions do exactly the same, the console's program holds only one of them. On PC each class names its own, so that a call by position reaches the right one.

- `cache`: [cache_file_tag_resource_runtime_manager_storage.h](../../include/cache/cache_file_tag_resource_runtime_manager_storage.h), [cache_file_tag_resource_runtime_types.h](../../include/cache/cache_file_tag_resource_runtime_types.h), [tag_resource_cache_file_datum_handler.h](../../include/cache/tag_resource_cache_file_datum_handler.h), [tag_resource_runtime_interfaces.h](../../include/cache/tag_resource_runtime_interfaces.h)
- `interface`: [gui_custom_bitmap_widget.h](../../include/interface/gui_custom_bitmap_widget.h), [gui_screen_start_menu.h](../../include/interface/gui_screens/start_menu/gui_screen_start_menu.h), [gui_selected_items_map.h](../../include/interface/gui_selected_items_map.h)
- `physics`: [havok_collision_geometry_shape.h](../../include/physics/havok_collision_geometry_shape.h)
- `simulation`: [simulation_game_generics.h](../../include/simulation/game_interface/simulation_game_generics.h), [simulation_game_object_entity_definition.h](../../include/simulation/game_interface/simulation_game_object_entity_definition.h)

### How a function or value is announced

A header tells other files what a function takes and gives back. In these, the PC version says it more exactly, leaves out what only the console's compiler needs, or splits off a small helper. `phys_dynamics.h` makes sure that the right kind of movement is asked, because the PC's compiler would pick the wrong one. `game_achievements_types.h` only puts names in the right order.

- `animations`: [animation_codec_flags.h](../../include/animations/animation_codec_flags.h), [animation_codecs.h](../../include/animations/codecs/animation_codecs.h)
- `cache`: [cache_file_bulk_reader_types.h](../../include/cache/cache_file_bulk_reader_types.h), [cache_file_tag_resource_runtime.h](../../include/cache/cache_file_tag_resource_runtime.h), [tag_resource_external_access_calls.h](../../include/cache/tag_resource_external_access_calls.h)
- `cseries`: [crt_xdk.h](../../include/cseries/crt_xdk.h), [minidump_writer.h](../../include/cseries/minidump_writer.h), [read_write_barrier.h](../../include/cseries/read_write_barrier.h)
- `effects`: [particle_location_runtime_api.h](../../include/effects/particle_location_runtime_api.h)
- `game`: [game_achievements_types.h](../../include/game/game_achievements_types.h), [game_engine_sandbox_dependencies.h](../../include/game/game_engine_sandbox_dependencies.h)
- `interface`: [chud_update_user_data_types.h](../../include/interface/chud/chud_update_user_data_types.h), [gui_roster_data.h](../../include/interface/gui_roster_data.h), [gui_screen_in_progress_externs.h](../../include/interface/gui_screen_in_progress_externs.h), [gui_screen_boot_betrayer.h](../../include/interface/gui_screens/boot_betrayer/gui_screen_boot_betrayer.h), [marketplace_ui.h](../../include/interface/marketplace_ui.h), [user_interface_global_string_inlines.h](../../include/interface/user_interface_global_string_inlines.h)
- `main`: [main_crash_support.h](../../include/main/main_crash_support.h)
- `multithreading`: [registered_thread_index.h](../../include/multithreading/registered_thread_index.h)
- `networking`: [network_http_buffer_downloader.h](../../include/networking/logic/storage/network_http_buffer_downloader.h), [online_session_search_tasks.h](../../include/networking/online/online_session_search_tasks.h)
- `phys`: [phys_dynamics.h](../../include/phys/phys_dynamics.h), [phys_math_value_types.h](../../include/phys/phys_math_value_types.h), [phys_simplex_agent.h](../../include/phys/phys_simplex_agent.h)
- `rasterizer`: [rasterizer_sampler_texture_calls.h](../../include/rasterizer/rasterizer_sampler_texture_calls.h), [rasterizer_shader_parameter_calls.h](../../include/rasterizer/rasterizer_shader_parameter_calls.h)
- `render`: [screen_postprocess_blur.h](../../include/render/screen_postprocess_blur.h), [player_view_types.h](../../include/render/views/player_view_types.h)
- `saved_games`: [autosave_queue.h](../../include/saved_games/autosave_queue.h)
- `xapi`: [pix.h](../../include/xapi/pix.h)

### Checks of size and place

These headers check, while the game is built, that a record has the size and layout it has on the console. The checks are for the console's build, or for 32-bit addresses. The code in these headers does not differ, but a record that holds addresses is larger on PC.

- `ai`: [command_script_types.h](../../include/ai/command_script_types.h), [objective_runtime.h](../../include/ai/objective_runtime.h), [prop_type_info.h](../../include/ai/prop_type_info.h), [squad_iterator_types.h](../../include/ai/squad_iterator_types.h)
- `animations`: [animation_control_data.h](../../include/animations/animation_control_data.h), [animation_data.h](../../include/animations/animation_data.h), [animation_inheritence.h](../../include/animations/animation_inheritence.h), [animation_search_path_iterator.h](../../include/animations/animation_search_path_iterator.h), [mixing_board_definition.h](../../include/animations/mixing_board/mixing_board_definition.h)
- `bink`: [bink_file.h](../../include/bink/bink_file.h)
- `bitmaps`: [bitmap_data.h](../../include/bitmaps/bitmap_data.h), [bitmap_group_definitions.h](../../include/bitmaps/bitmap_group_definitions.h), [s3tc.h](../../include/bitmaps/s3tc/s3tc.h)
- `cache`: [cache_file_globals.h](../../include/cache/cache_file_globals.h), [cache_file_tag_resource_relocation.h](../../include/cache/cache_file_tag_resource_relocation.h)
- `camera`: [authored_camera.h](../../include/camera/authored_camera.h), [camera_types.h](../../include/camera/camera_types.h), [dead_camera.h](../../include/camera/dead_camera.h), [orbiting_camera.h](../../include/camera/orbiting_camera.h), [static_camera.h](../../include/camera/static_camera.h)
- `creatures`: [creature_definitions.h](../../include/creatures/creature_definitions.h)
- `cseries`: [async_xoverlapped_types.h](../../include/cseries/async_xoverlapped_types.h)
- `d3d9`: [device.h](../../include/d3d9/device.h)
- `effects`: [effect_budget_limits.h](../../include/effects/effect_budget_limits.h), [effect_definitions.h](../../include/effects/effect_definitions.h), [effect_pending_pool.h](../../include/effects/effect_pending_pool.h), [effect_vector_types.h](../../include/effects/effect_vector_types.h), [particle_location_limits.h](../../include/effects/particle_location_limits.h)
- `game`: [game_engine_oddball_definition.h](../../include/game/game_engine_oddball_definition.h), [game_engine_variant_definitions.h](../../include/game/game_engine_variant_definitions.h), [game_tuning_types.h](../../include/game/game_tuning_types.h), [platform_source_packet_types.h](../../include/game/platform_source_packet_types.h), [universal_types.h](../../include/game/universal_types.h)
- `geometry`: [render_geometry_types.h](../../include/geometry/render_geometry_types.h)
- `interface`: [chud_draw_globals.h](../../include/interface/chud_draw_globals.h), [start_menu_settings_appearance.h](../../include/interface/gui_screens/start_menu/panes/settings_appearance/start_menu_settings_appearance.h), [start_menu_settings_appearance_model.h](../../include/interface/gui_screens/start_menu/panes/settings_appearance_model/start_menu_settings_appearance_model.h), [hopper_information_types.h](../../include/interface/hopper_information_types.h), [multiplayer_variant_settings_interface_definition.h](../../include/interface/multiplayer_variant_settings_interface_definition.h), [sandbox_object_properties.h](../../include/interface/sandbox_object_properties.h), [text_value_pair_types.h](../../include/interface/text_value_pair_types.h)
- `memory`: [hashtable_types.h](../../include/memory/hashtable_types.h), [lruv_cache_types.h](../../include/memory/lruv_cache_types.h), [no_allocation.h](../../include/memory/no_allocation.h), [normal_allocation.h](../../include/memory/normal_allocation.h)
- `models`: [render_model_definitions.h](../../include/models/render_model_definitions.h)
- `motor`: [action_system.h](../../include/motor/action_system.h), [motor_program_definition.h](../../include/motor/motor_program_definition.h)
- `multithreading`: [semaphore_definitions.h](../../include/multithreading/semaphore_definitions.h), [thread_system_globals.h](../../include/multithreading/thread_system_globals.h)
- `networking`: [network_link.h](../../include/networking/delivery/network_link.h), [life_cycle_handler_matchmaking_prepare_map.h](../../include/networking/logic/life_cycle/life_cycle_handler_matchmaking_prepare_map.h), [life_cycle_handler_types.h](../../include/networking/logic/life_cycle/life_cycle_handler_types.h), [dynamic_matchmaking_hopper_statistics_types.h](../../include/networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h), [network_message_handler.h](../../include/networking/messages/network_message_handler.h), [network_messages_session_protocol_types.h](../../include/networking/messages/network_messages_session_protocol_types.h), [network_memory_types.h](../../include/networking/network_memory_types.h), [network_time_types.h](../../include/networking/network_time_types.h), [online_arbitration_types.h](../../include/networking/online/online_arbitration_types.h), [online_friend_xenon.h](../../include/networking/online/online_friend_xenon.h), [online_managed_session_task.h](../../include/networking/online/online_managed_session_task.h), [online_managed_session_types.h](../../include/networking/online/online_managed_session_types.h), [online_search_parameters.h](../../include/networking/online/online_search_parameters.h), [online_session_types.h](../../include/networking/online/online_session_types.h), [voice_interface_types.h](../../include/networking/online/voice_interface_types.h), [voice_observer_types.h](../../include/networking/online/voice_observer_types.h), [voice_queue_types.h](../../include/networking/online/voice_queue_types.h), [replication_event.h](../../include/networking/replication/replication_event.h), [replication_event_manager.h](../../include/networking/replication/replication_event_manager.h), [replication_event_manager_view.h](../../include/networking/replication/replication_event_manager_view.h), [replication_scheduler.h](../../include/networking/replication/replication_scheduler.h), [simulation_game_engine_globals.h](../../include/networking/simulation/simulation_game_engine_globals.h), [simulation_type_collection.h](../../include/networking/simulation/simulation_type_collection.h), [transport_types.h](../../include/networking/transport/transport_types.h)
- `objects`: [model_customization_types.h](../../include/objects/model_customization_types.h), [muffin_definitions.h](../../include/objects/widgets/muffin_definitions.h), [muffins.h](../../include/objects/widgets/muffins.h)
- `phys`: [phys_batch_agent_machine.h](../../include/phys/phys_batch_agent_machine.h), [phys_bvh_embedded_shape.h](../../include/phys/phys_bvh_embedded_shape.h), [phys_bvh_modify_vm.h](../../include/phys/phys_bvh_modify_vm.h), [phys_continuous_simulation.h](../../include/phys/phys_continuous_simulation.h), [phys_cylinder_shape.h](../../include/phys/phys_cylinder_shape.h), [phys_default_toi_resource_manager.h](../../include/phys/phys_default_toi_resource_manager.h), [phys_multithreaded_simulation.h](../../include/phys/phys_multithreaded_simulation.h), [phys_pair_agent_entry.h](../../include/phys/phys_pair_agent_entry.h), [phys_ragdoll_data.h](../../include/phys/phys_ragdoll_data.h), [phys_toi_event.h](../../include/phys/phys_toi_event.h), [phys_world_op_queue_types.h](../../include/phys/phys_world_op_queue_types.h)
- `physics`: [character_physics_capsule_types.h](../../include/physics/character_physics_capsule_types.h), [character_physics_definition_types.h](../../include/physics/character_physics_definition_types.h), [character_physics_move_input.h](../../include/physics/character_physics_move_input.h), [collision_bsp.h](../../include/physics/collision_bsp.h), [collision_bsp_query_types.h](../../include/physics/collision_bsp_query_types.h), [collision_bsp_test_context.h](../../include/physics/collision_bsp_test_context.h), [collision_bsp_types.h](../../include/physics/collision_bsp_types.h), [collision_instanced_geometry.h](../../include/physics/collision_instanced_geometry.h), [collision_models.h](../../include/physics/collision_models.h), [collision_types.h](../../include/physics/collision_types.h), [havok_memory_pool.h](../../include/physics/havok_memory_pool.h), [physics_constants_types.h](../../include/physics/physics_constants_types.h), [point_physics.h](../../include/physics/point_physics.h)
- `rasterizer`: [rasterizer_global_definitions.h](../../include/rasterizer/rasterizer_global_definitions.h), [rasterizer_occlusion_query_globals.h](../../include/rasterizer/rasterizer_occlusion_query_globals.h), [xenon_d3d_library.h](../../include/rasterizer/xenon_d3d_library.h)
- `saved_games`: [saved_film_description.h](../../include/saved_games/saved_film_description.h)
- `scenario`: [scenario_lightmap_types.h](../../include/scenario/scenario_lightmap_types.h), [scenario_objects.h](../../include/scenario/scenario_objects.h), [scenario_pvs_types.h](../../include/scenario/scenario_pvs_types.h), [wind_definitions.h](../../include/scenario/wind_definitions.h)
- `simulation`: [simulation_event_handler_types.h](../../include/simulation/simulation_event_handler_types.h)
- `sound`: [game_sound_impulse_parameters.h](../../include/sound/game_sound_impulse_parameters.h), [game_sound_message_queue.h](../../include/sound/game_sound_message_queue.h), [sound_cache_inline.h](../../include/sound/sound_cache_inline.h), [sound_manager_types.h](../../include/sound/sound_manager_types.h), [sound_permutation_chunk.h](../../include/sound/sound_permutation_chunk.h), [sound_xaudio_xenon_packet_events.h](../../include/sound/sound_xaudio_xenon_packet_events.h), [sound_xaudio_xenon_source_manager_types.h](../../include/sound/sound_xaudio_xenon_source_manager_types.h), [voice_ring_buffer_effect.h](../../include/sound/xenon/dsp/voice_ring_buffer_effect.h)
- `structures`: [cluster_partition_types.h](../../include/structures/cluster_partition_types.h), [structure_bsp_tag.h](../../include/structures/structure_bsp_tag.h), [structure_cluster_portal.h](../../include/structures/structure_cluster_portal.h)
- `tag_files`: [tag_vertex_buffer_types.h](../../include/tag_files/tag_vertex_buffer_types.h)
- `units`: [biped_definitions.h](../../include/units/biped_definitions.h), [vehicle_engine.h](../../include/units/vehicle_engine.h), [vehicle_type_turret.h](../../include/units/vehicle_type_turret.h)
- `xgraphics`: [texture_codec.h](../../include/xgraphics/texture_codec.h)
