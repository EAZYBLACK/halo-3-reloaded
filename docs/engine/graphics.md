# How the picture is drawn

This page follows one picture from the game's numbers to the screen: what is drawn, in which order, how light and shadow work, and what limits there are. Look up a single file in [the graphics file reviews](graphics-reviews.md). Smoke, sparks and other effects start in [animation, effects and sound](animation-effects-sound.md); the HUD and menus have [their own page](interface.md).

A **surface** is a picture that the game draws into, not yet the one on the screen. A **shader** is a small program that runs on the graphics hardware. A **room** is one of the pieces a level is divided into to decide what can be seen.

## The short version

1. Drawing has its own thread. It works from a copy of the game, so a slow picture does not disturb the game step that is being worked out.
2. The solid world is drawn twice: first its colours, then the same again with light on it.
3. Light on walls is stored in the map. Light on a moving object is measured at its place and slides to the new value.
4. Shadows of characters and vehicles, moving lights, water, fog and glass are added on top, in a fixed order.
5. Almost everything has a budget. When it is used up, the game fades out or leaves out the least important part.

## From game step to screen

| Step | What happens | Where |
| --- | --- | --- |
| 1 | The game finishes a step and publishes a copy | [`publish_waiting_gamestate`](../../tu/blamlibxbox/main.cpp#L497) |
| 2 | The drawing thread claims that copy | [`rasterizer_main_try_render_frame`](../../tu/graphicslibxbox/rasterizer_main.cpp#L346) |
| 3 | One view is drawn for each player on this screen | [`player_view_render_frame`](../../tu/graphicslibxbox/render_player_view.cpp#L1810) |
| 4 | The views are placed in their part of the screen | [`render_view_compute_window_bounds`](../../tu/graphicslibxbox/render_cameras.cpp#L194) |
| 5 | The finished picture is shown | [`end_frame`](../../tu/graphicslibxbox/rasterizer_xenon_main.cpp#L331) |

## The order inside one view

The whole list is in [`c_player_view::render`](../../tu/graphicslibxbox/render_objects.cpp#L2342).

1. Find the rooms that can be seen from the camera, then the objects in them.
2. Draw solid things with only their colours and the direction each point faces.
3. Draw them again with their light.
4. Add the shadows of objects, then moving lights.
5. Add the player's own hands and weapon.
6. Add water, drifting fog and everything see-through, from back to front.
7. Add motion blur and distortion, then lens flares.
8. Add glow, exposure and colour changes.
9. Draw the HUD, text and menus.

A player's own weapon has its own camera ([`render_player_view_setup_first_person_camera`](../../tu/graphicslibxbox/render_player_view.cpp#L1137)). Its size can therefore be set apart from the rest of the view, and in a wide split-screen window it gets a smaller field of view.

## Light and shadow

| Light on | Comes from | Changes when |
| --- | --- | --- |
| The level | Pictures and numbers stored in the map | Never |
| Most scenery and doors | Numbers stored for that object | Never |
| Characters, vehicles, weapons | The level around them, measured in the game | They move far enough |
| Reflections | Recorded pictures in each room | The object gets nearer to another one |

- A moving object that fills much of the screen can be measured again after 3 frames, a tiny one only after about 60 ([`render_objects_refresh_lighting`](../../tu/graphicslibxbox/render_objects_static_lighting.cpp#L1900)).
- Each object casts one soft shadow along the main direction of its own light, so two objects next to each other can have shadows in slightly different directions ([`object_shadow_visible`](../../tu/graphicslibxbox/render_lightmap_shadows.cpp#L143)).
- When too many shadows are needed, all of them fade out nearer to the camera ([`render`](../../tu/graphicslibxbox/render_lightmap_shadows.cpp#L1176)).

## Limits that can be seen

| What | Limit | What happens above it |
| --- | --- | --- |
| Moving lights | 16 compete, a set number is drawn | The weaker ones fade out |
| Object shadows | A set number for each view | The fade distance shrinks |
| Remembered object lighting | 384, or 2,048 on PC | One that has not been used for a long time is replaced |
| Visible pieces of rooms | 512 | Further pieces are not listed |
| See-through things | 1,024, or 2,048 on PC | Further ones are not listed |
| Lens flares | 256 | New ones are not added |
| Splashes in one frame | 128 | Further ones are ignored |
| Ripples | 2,048 | A new one replaces the oldest |
| Particles, trails and beams | A share for each kind of effect | New ones are left out |

## Where to look

| Question | Start here |
| --- | --- |
| Why does an object vanish far away? | [`render_object_compute_fade`](../../tu/graphicslibxbox/render_objects_static_lighting.cpp#L1209) |
| Why is a shadow blocky or missing? | [`render_lightmap_shadow_calculate_radius`](../../tu/graphicslibxbox/render_lightmap_shadows.cpp#L108) |
| Why does the picture get brighter or darker? | [`c_camera_fx_values`](../../tu/graphicslibxbox/camera_fx_settings.cpp#L150) |
| Why does glass or smoke look wrong behind something? | [`render_transparents_test_sort_order`](../../tu/graphicslibxbox/render_transparents.cpp#L33) |
| How does camouflage bend the background? | [`render_active_camo_object_context`](../../tu/graphicslibxbox/render_objects.cpp#L1422) |
| How does a material move or change colour? | [`evaluate_function`](../../tu/graphicslibxbox/render_method_submit.cpp#L1114) |
| How wide is each window in split screen? | [`render_view_compute_window_bounds`](../../tu/graphicslibxbox/render_cameras.cpp#L194) |
| What changes when the resolution changes? | [`rasterizer_xenon_main_check_live_resolution`](../../tu/graphicslibxbox/rasterizer_xenon_main.cpp#L524) |
| How are letters kept? | [`rasterizer_text_try_and_get_glyph`](../../tu/graphicslibxbox/rasterizer_text.cpp#L472) |

## What is different on PC

The files here still speak the console's drawing language. A separate layer in `port/sdk/d3d` turns those calls into Vulkan or Direct3D. That layer is not part of this page.

- The size of the picture, the shadows and the extra views can be larger.
- More object lighting is remembered, and a result used in the present picture is never replaced.
- Automatic brightness runs 30 times a second whatever the frame rate.
- Draw distance, sharper text, smoother edges, softer shadows and retaken reflections are settings.

## Names that mislead

| Name | What it does |
| --- | --- |
| `c_contrail_gpu::spawn_all` | Starts new particles. `c_particle_emitter_gpu::spawn_all` starts new trail points. Both run each frame, so the swapped names do no harm |
| `render_static_lighting` for objects | Also used to draw objects into a shadow picture |
| `lens_flares_update` | Also empties the memory for bones at the start of a frame |
| `render_mesh_game_paused` | Tells whether a cutscene is playing |
| `rasterizer_resolve_accumulation_targets` | Draws the whole view again for one tile of a big screenshot |
| `c_occlusion_view` | The picture from above that stops rain at a roof, not a test of what is hidden |

## Left in the source

- [`calculate_and_set_ravi_constants`](../../tu/graphicslibxbox/lighting_interface.cpp#L114) has test modes that light everything from one side or from a recorded place. Nothing found in the source switches them on.
- Shadows can be shown as coloured boxes, and water as a wire frame. Both are switches for the developers.
- The tiled screenshot can make a picture far larger than the screen.

## Open questions

These look odd but were not tested. None is a confirmed bug.

- In [`compute_LUT`](../../tu/graphicslibxbox/rasterizer_LUT_control.cpp#L102) the last step of green and blue uses the red value. With equal colours, the normal case, the result is the same.
- [`create_texture`](../../tu/graphicslibxbox/rasterizer_d3d_allocations.cpp#L72) reports success when there was no memory for a picture.
- [`submit_visibility`](../../tu/graphicslibxbox/render_structure.cpp#L1894) stops listing room pieces at 512 without a warning. Whether a PC view with a larger field of view can reach this is not known.

## Evidence limits

Everything here was read from the source. No picture was taken and nothing was measured. Shaders are not part of the source, so what they do with the numbers they receive is inferred from the names and from how the results are used. The limits set by the game's tuning data were not looked up.
