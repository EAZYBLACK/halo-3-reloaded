# How animation, effects and sound work

This page explains how a character's body gets its movement, how explosions, marks and smoke are made, and how the game decides what you hear. Look up a single file in [the animation, effect and sound file reviews](animation-effects-sound-reviews.md).

A **layer** is one running animation of several that are mixed. An **effect** is a small script in the map's data that makes particles, sounds and more. A **class** is a group of sounds, such as footsteps.

## The short version

1. An animation is asked for by situation ("standing, rifle, running"). If it does not exist, the search goes on with something more general.
2. Animations are not only pictures. Marked moments in them decide, for example, when a grenade leaves the hand.
3. An effect can do real things. It can cause damage and create objects.
4. The material of a surface decides which sound and dust something makes.
5. Sounds compete for channels. The class and the distance decide who is heard.

## A character's body

| Order | Step | Start at |
| --- | --- | --- |
| 1 | The game says what the body is doing | [`c_animation_manager::execute_state_change`](../../tu/blamlibxbox/animation_manager.cpp#L560) |
| 2 | Look for the animation, from exact to general, in eight steps | [`c_animation_search_path_iterator::get_next_weapon_type`](../../tu/blamlibxbox/animation_search_path_iterator.cpp#L10) |
| 3 | Go over with a linking animation, or blend | [`c_animation_manager::locate_transition_animation`](../../tu/blamlibxbox/animation_manager.cpp#L507) |
| 4 | Report every marked moment that was passed | [`check_animation_frame_range_for_events`](../../tu/blamlibxbox/animation_definitions.cpp#L213) |
| 5 | Add the layers: aiming, being hit, vehicle, face | [`c_animation_channel::note_all_future_and_past_events`](../../tu/blamlibxbox/animation_channel.cpp#L663) |
| 6 | Work out the angle of every bone | [`animation_compute_node_orientations`](../../tu/blamlibxbox/animation_compute_orientations.cpp#L998) |
| 7 | Hand the bones to the graphics side | [`render_model_get_animated_node_matrices`](../../tu/blamlibxbox/model_skinning.cpp#L201) |

Two things here belong to the rules of the game and not to the picture:

- **Marked moments.** A mark is reported when the animation passes it. If the animation is cut off before, it is not reported.
- **Movement in the animation.** A dive or a lunge can carry the distance the body moves in each frame ([`c_animation_data::get_pill_offset_for_frame`](../../tu/blamlibxbox/animation_data.cpp#L11)). It moves the real body.

The face is worked out only when the character is drawn and within 7.5 units, unless the model says otherwise. A mouth that does not move far away is therefore normal.

Damage to a body part changes which version of that part is shown ([`model_set_state_or_property_per_region`](../../tu/blamlibxbox/models.cpp#L213)). It does not go back unless something forces it.

## Effects

1. Something happens: a hit, a footstep, a landing. [`material_effect_find_effects`](../../tu/blamlibxbox/material_effects.cpp#L201) looks for the effect for that event and material, then for a related event. If no local player is near enough, it stops here.
2. The effect starts as a list of events with delays and chances.
3. [`event_generate_part`](../../tu/blamlibxbox/effects.cpp#L5632) carries out each: particles, light, sound, mark, trail, damage or a new object.

| Limit | Value found in the code |
| --- | --- |
| Effects at one time | 640. Half are kept for effects that must be the same on every machine |
| Marks on walls and floors | 448 placed by the map, 256 made in play |
| Contacts that make a sound or dust | 32 for each object |
| Weather | Only when one player uses the machine |

Contacts are followed as long as they last: the game keeps deciding between hit, roll and slide ([`update_state`](../../tu/blamlibxbox/impacts.cpp#L1770)). That is why a rolling barrel has a steady sound and not a row of hits.

New particles and trail sections are spread along the path since the last frame. A fast thing leaves an even trail also at a low frame rate.

## From an event to your ears

The steps below run in roughly this order. Some, such as the walls in between, are worked out again while the sound plays.

| Order | Step | Start at |
| --- | --- | --- |
| 1 | Something asks for a sound | [`game_sound_update_background_sounds`](../../tu/blamlibxbox/game_sound.cpp#L2903) and its neighbours |
| 2 | Choose one of its recordings. Each gets its turn before any comes back, but a rare one can be passed over | [`sound_definition_next_permutation_deterministic`](../../tu/blamlibxbox/sound_definitions.cpp#L351) |
| 3 | Is the recording loaded? If not, wait a little or drop it | [`sound_cache_allocate_and_read_block`](../../tu/blamlibxbox/xbox_sound_cache.cpp#L327) |
| 4 | Is there room? The least important sound gives way | [`prioritize_sounds`](../../tu/blamlibxbox/sound_manager.cpp#L2613) |
| 5 | Walls, doors and water between you and it | [`game_sound_transmission_compute_source`](../../tu/blamlibxbox/game_sound_transmission.cpp#L104) |
| 6 | Loudness: class, distance, walls, fades, echo | [`c_sound_xaudio_xenon_mix_master::update_source_hardware_output`](../../tu/blamlibxbox/sound_xaudio_xenon_mix_master.cpp#L262) |
| 7 | Share it over the speakers | [`c_xaudio_voice_speaker_datum::calculate`](../../tu/blamlibxbox/sound_xaudio_xenon_3d_voice.cpp#L41) |

- **Background sound** comes from the area you stand in and those next to it, through the openings ([`game_sound_find_cluster_attributes`](../../tu/blamlibxbox/game_sound_spatialization.cpp#L52)).
- **Loops** such as engines and music start and stop on the beat of the recording. Layers of one piece wait until all are ready ([`sound_playback_controllers_synch_playback`](../../tu/blamlibxbox/sound_playback_controller.cpp#L144)).
- **Speech with consequences.** The length of a spoken line can decide what comes next. Its recording is picked with the shared random numbers, so every machine picks the same ([`game_sound_deterministic_pick_permutation`](../../tu/blamlibxbox/game_sound_deterministic.cpp#L152)).
- **Turned down.** With the console's guide open most classes fall to 15 percent. With the Start menu open outside multiplayer they fall to 20 percent.

## Where to look

| Question | Start at |
| --- | --- |
| Why did I not hear that? | [`prioritize_sounds`](../../tu/blamlibxbox/sound_manager.cpp#L2613), then [`game_sound_transmission_compute_source`](../../tu/blamlibxbox/game_sound_transmission.cpp#L104) |
| Why did I not hear a bullet pass? | [`projectile_flyby_sound_try_new`](../../tu/blamlibxbox/game_sound.cpp#L2149) |
| Why does everything ring after a grenade? | [`game_sound_player_effects_update`](../../tu/blamlibxbox/game_sound_player_effects.cpp#L105) |
| Why did the bullet hole disappear? | [`decal_system_create`](../../tu/blamlibxbox/decals.cpp#L2528) and its limits |
| Why is this the wrong sound for this floor? | [`material_effect_find_effects`](../../tu/blamlibxbox/material_effects.cpp#L201), then [`global_material_is_type`](../../tu/blamlibxbox/materials.cpp#L21) |
| Why did this explosion hurt, or make nothing? | [`event_generate_part`](../../tu/blamlibxbox/effects.cpp#L5632), then [blast reach and cover](explosions.md) |
| Why does this weapon look wrong in the hands? | [`c_animation_search_path_iterator::get_next_weapon_type`](../../tu/blamlibxbox/animation_search_path_iterator.cpp#L10) |
| Why did the action not happen although the animation started? | [`check_animation_frame_range_for_events`](../../tu/blamlibxbox/animation_definitions.cpp#L213) |
| Why is there no snow or rain? | [`c_atmosphere_fog_interface::change_pvs`](../../tu/blamlibxbox/atmosphere.cpp#L373) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `mixing_board` | A stack of animation layers. Nothing to do with sound |
| `impact` | A contact that lasts, not one hit |
| `wind_interpolate_vector` | The curve that the camera behind a player follows |
| `_effect_definition_first_person_visibility_bit` | The effect must be the same on every machine |
| `auxilary_channel` | An animation whose position is set by something else |
| `contrail` | Any trail, such as that of a rocket |

## Open questions

This looks odd in the source. It was not compared with the Xbox code or heard, so it is not a confirmed bug.

- When speech is fed back into the headset and there is no earlier block, [`c_voice_headset_ring_buffer_effect::Process`](../../tu/blamlibxbox/voice_ring_buffer_effect.cpp#L14) adds a fixed number to every sample. With an earlier block it makes the sample louder by that number and adds the block.

## Evidence limits

This comes from reading the source at this revision. No sound was played and no effect was watched for it. Which effect, sound or animation belongs to a certain weapon or character is data from the map and not described. The files about the sound hardware describe the Xbox 360. The PC version puts its own layer under them, which is outside `tu/` and not covered.
