# Animation, effect and sound file reviews

One entry per file for 66 files. [How animation, effects and sound work](animation-effects-sound.md) shows how they fit together.

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## Animation

### What a character's body is doing

**Understood** · [`c_animation_manager::execute_state_change`](../../tu/blamlibxbox/animation_manager.cpp#L560)

Every animated object has one manager. It holds a goal, such as "standing with a rifle, running", and finds the animation for it. Between two states a short linking animation may play; the moment to start it is chosen from four kinds of marks in the running animation, preferring the nearest one still to come ([`c_animation_manager::locate_transition_animation`](../../tu/blamlibxbox/animation_manager.cpp#L507)). Without one, the body is blended from the old position to the new. On top of that come layers for aiming, hits, vehicles and the face.

### One running animation

**Understood** · [`c_animation_channel::note_all_future_and_past_events`](../../tu/blamlibxbox/animation_channel.cpp#L663)

Keeps the position in one animation, its speed and whether it repeats. It may mix up to two more animations into the first by weight. It also tells which marked moments are still to come and which have passed, so that other code can ask "has the shot been fired yet?".

### What all channels have in common

**Understood** · [`c_channel_base::setup_channel_base`](../../tu/blamlibxbox/channel_base.cpp#L26)

Connects a channel to a set of animations and to one animation in it. An animation may say that it must not be blended out, and may be limited to one half of the body by a mask.

### Turning the upper body to aim

**Understood** · [`c_aiming_channel::set_yaw`](../../tu/blamlibxbox/aiming_channel.cpp#L27)

Bends the body between recorded aiming positions so that the weapon points where the player looks. The angle is kept inside what the animations allow. A small change is taken over at once, and a large one is followed step by step.

### Animations set by hand

**Understood** · [`c_auxilary_channel::set_frame_position`](../../tu/blamlibxbox/auxilary_channel.cpp#L25)

A channel that does not run with time. Something else sets its position, for example the weapon in a character's hands that follows what the weapon is doing.

### Faces

**Understood** · [`c_facial_animation_channel::update`](../../tu/blamlibxbox/facial_animation_channel.cpp#L400)

Mixes nine moods, mouth shapes for speech and a small movement, probably a blink, that comes back at random every few seconds. The mouth shapes come from data stored with each spoken line, with three sounds per moment and a soft change between two moments. When the line ends, the mouth closes within a few ticks.

### Animations as data, and their marked moments

**Understood** · [`check_animation_frame_range_for_events`](../../tu/blamlibxbox/animation_definitions.cpp#L213)

A set of animations can build on another set and only replace some. An animation has marked moments: footsteps, sounds, effects, spoken lines, or the instant in which a grenade leaves the hand. As time moves from one frame to another, everything marked in between is reported once. Where there are several versions of one movement, one is drawn at random by weight.

### Looking for the next best animation

**Understood** · [`c_animation_search_path_iterator::get_next_weapon_type`](../../tu/blamlibxbox/animation_search_path_iterator.cpp#L10)

If no animation exists for exactly this stance, weapon class and weapon, the search goes on with "any" in place of the weapon, then of the class, then of the stance. There are eight steps, so a new weapon still gets a usable movement.

### Shapes of a change

**Understood** · [`c_interpolator_control::get_ratio`](../../tu/blamlibxbox/animation_interpolation.cpp#L56)

Counts time forwards or backwards and turns it into a smooth value, with several curves: straight, soft at both ends, or fast at first and slow at the end.

### Movement stored with an animation

**Understood** · [`c_animation_data::get_pill_offset_for_frame`](../../tu/blamlibxbox/animation_data.cpp#L11)

Some animations carry how far the body moves in each frame, for example a dive or an assassination. This reads that value for a frame. It moves the real body, not only the picture.

### How animations are packed

**Understood** · [`g_codec_descriptions`](../../tu/blamlibxbox/animation_codecs.cpp#L1530)

There are several packed forms: every frame stored in full, only key moments with the rest worked out in between, and small numbers in place of large ones. Each form has its own unpacking code, and this table chooses it by the number in the data. Turning is packed smaller than moving. The interpolated versions, for a moment between two stored frames, are part of the original game.

### From animation to the angle of each bone

**Understood** · [`animation_compute_node_orientations`](../../tu/blamlibxbox/animation_compute_orientations.cpp#L998)

Works out turning, position and size of every bone at one moment, and adds the result by weight to what is there: replace, blend, or put on top. Bones that no animation touches keep their resting position. It can also keep a hand in the same place in space although the arm above it moved.

### Which version of each body part is shown

**Understood** · [`model_select_initial_permutation`](../../tu/blamlibxbox/models.cpp#L140)

A model has regions, such as helmet or door, and each has several versions: whole, damaged, gone. At creation a version is chosen by the variant, by the player's armour, or by chance. Damage moves a region to a later state and starts the effect that belongs to it; it does not go back unless forced ([`model_set_state_or_property_per_region`](../../tu/blamlibxbox/models.cpp#L213)).

### Bones handed to the graphics card

**Understood** · [`render_model_get_animated_node_matrices`](../../tu/blamlibxbox/model_skinning.cpp#L201)

Turns the bones of a model into the matrices that bend its surface. Some bones, such as those of the face, are not worked out in every tick. They are filled in only when the model is drawn, and only if it is near: 7.5 units, unless the model says otherwise.

### A stack of animation layers

**Understood** · [`mixing_board_get_blend_screen_bounds`](../../tu/blamlibxbox/mixing_board.cpp#L32)

Despite the name this has nothing to do with sound. A "mixing board" is the set of extra animation layers of a character, such as aiming, looking and the face, plus a few sliders that say how strongly some of them count. This file sets all layers to their starting state and finds how far an aiming pose may turn.

### How strongly a layer counts

**Understood** · [`c_mixing_board_slider::update`](../../tu/blamlibxbox/mixing_board_slider.cpp#L143)

A slider moves from where it is to a new strength over a set time, in one of seven ways: evenly, slow at the start, slow at the end or both. When it arrives it stays there.

## Effects: explosions, smoke, sparks and marks

### What an effect can do

**Understood** · [`event_generate_part`](../../tu/blamlibxbox/effects.cpp#L5632)

An effect is a small script from the map's data: a list of events, each with a delay, a length and a chance to be skipped. An event can start particles, sounds, lights, marks on walls, trails and beams. It can also do real things: [`event_generate_part`](../../tu/blamlibxbox/effects.cpp#L5632) causes damage in an area and puts objects or characters into the world. That is why effects that must be the same on every machine have their own half of the list (320 of 640 places) and are run first.

### Things touching things

**Understood** · [`update_state`](../../tu/blamlibxbox/impacts.cpp#L1770)

An "impact" is not one hit but a whole contact between two bodies that lasts. Every update the game compares how hard, how fast and how turning the contact is, and decides whether it is a hit, rolling or sliding. That decides which sound and which effect it gets. Each contact gets a score from its distance to the nearest camera. When there is no room for a new one, a contact that is further away gives up its place.

### Which sound and dust fit this surface

**Understood** · [`material_effect_find_effects`](../../tu/blamlibxbox/material_effects.cpp#L201)

Given what happened (a hit, a footstep, a landing, rolling…) and the material, this finds the right effect and sound. If there is nothing for that case it tries a related one: a ricochet falls back on a bounce, and that on a fizzle and then a plain impact. Nothing is looked up when no local player is near enough: 20 units for a melee hit and 70 for a bullet hit, for example.

### Materials have parents

**Understood** · [`global_material_is_type`](../../tu/blamlibxbox/materials.cpp#L21)

Materials form a family tree: each can name another material as its parent. The check asks if a material is the wanted one or has it as a parent. When an object or a point is under water, the material can be replaced by its underwater version.

### Marks on walls and floors

**Understood** · [`decal_system_create`](../../tu/blamlibxbox/decals.cpp#L2528)

Bullet holes, scorch marks and blood. The mark is thrown one unit forward from the hit. What it touches is cut to the shape of the walls and floors there, also around corners. There is room for 448 marks placed by the map and 256 made in play. Less important effects can have a lower limit. A mark is refused when too many of the same kind already overlap there.

### Trails behind moving things

**Understood** · [`c_contrail::pulse`](../../tu/blamlibxbox/contrails.cpp#L928)

A trail is a ribbon made of cross-sections. While the source moves, new sections are added at a rate from the map's data and spread evenly along the path since the last update. A fast rocket therefore leaves a smooth trail also at a low frame rate. Each section then ages and moves by itself.

### What a trail can react to

**Understood** · [`c_contrail_states::update_states`](../../tu/blamlibxbox/contrail_states.cpp#L101)

Collects the values that a trail's settings may depend on, such as its age, its speed and a few random numbers. Only values that are really used are worked out, and only once.

### Beams of light you can see

**Understood** · [`c_light_volume::frame_advance`](../../tu/blamlibxbox/light_volumes.cpp#L418)

Visible shafts of light, such as those of headlights. Length, density and shape can change over time. If the effect gives a second point, the shaft ends there, unless its own length is shorter. It is only drawn when the ball around it is in view.

### What a light shaft can react to

**Understood** · [`c_light_volume_states::update_states`](../../tu/blamlibxbox/light_volume_states.cpp#L60)

The same idea as for trails: age, distance detail, the strength of the effect, random numbers and the time within the current second.

### One cloud of particles

**Understood** · [`c_particle_system::frame_advance_all`](../../tu/blamlibxbox/particle_system.cpp#L229)

A particle system is one part of an effect, such as the smoke of an explosion. Every frame it asks its effect if it is still running, lets its emitters add particles and disappears when the last one is gone. Systems can fade with distance and can be made for the first-person view only or for everybody else only.

### Where a new particle starts

**Understood** · [`c_particle_emitter_definition::initialize_particle`](../../tu/blamlibxbox/particle_system_definitions.cpp#L73)

Emitters have shapes: a spray, a disc, a ball, and others that pull inwards or follow a line. The shape gives a new particle its place and direction. Its life, size, speed and turning come from settings that can depend on time and chance. A life is never shorter than a hundredth of a second.

### Making and moving particles

**Understood** · [`particle_emitter_update_particles`](../../tu/blamlibxbox/particle_emitter.cpp#L688)

New particles are spread along the path of the emitter since the last frame, so that fast emitters leave no gaps. An emitter has a highest number of particles. Each particle then ages, speeds up, moves and turns. After that they are passed to the graphics chip to be drawn. Some kinds can be left to the graphics chip altogether once they come to rest.

### A place where particles come out

**Understood** · [`particle_location_update`](../../tu/blamlibxbox/particle_location.cpp#L112)

One effect can give off particles at several places at once, such as all wheels of a vehicle. This keeps the emitters of one place together. It also keeps a ball around the particles that grows when the source moves, which is used to decide if they are in view.

### When a particle hits something

**Understood** · [`particle_handle_collision_event`](../../tu/blamlibxbox/particle.cpp#L377)

A particle can start a new effect or a sound when it hits a surface or when its life ends. The effect is either fixed or, for a hit, chosen by the kind of surface. That is how a burning piece leaves its own mark.

### How particles move

**Understood** · [`c_particle_controller::update_particles_collider`](../../tu/blamlibxbox/particle_movement_definitions.cpp#L366)

A particle can fall and slow down in air, bounce off walls, swarm around and be blown by wind, in any combination. When it bounces, part of the speed towards the wall and part of the speed along the wall is lost. Which things can be hit (walls, water, objects) is a setting. These are visual only and do not push anything.

### What particles can react to

**Understood** · [`c_particle_state_list::update_states_internal`](../../tu/blamlibxbox/particle_states.cpp#L48)

Values that particle settings may depend on: the age of the particle, eight random numbers fixed for its whole life, the age of the system, distance detail and more.

### Getting particles drawn

**Understood** · [`particle_emitter_render`](../../tu/blamlibxbox/particle_definitions.cpp#L56)

Checks if the ball around the particles is in view and then adds them to the list of see-through things, which are drawn from far to near. In first person the view check is skipped.

### Haze, sun and weather

**Understood** · [`c_atmosphere_fog_interface::change_pvs`](../../tu/blamlibxbox/atmosphere.cpp#L373)

Each area of a map can choose an atmosphere setting: haze, sunlight in the haze and a weather effect. When the visible areas change, the weather that is needed is started and the rest is stopped. Weather is only done when exactly one player uses the machine; in split screen it is left out.

### The colour of the sky

**Understood** · [`c_spectral_curve`](../../tu/blamlibxbox/sky_math.cpp#L78)

Tables of how the human eye sees each colour of light, from violet to deep red. They are used to turn light of many wavelengths into the red, green and blue of a screen.

### Light from all sides in nine numbers

**Understood** · [`sh_eval_directional_light`](../../tu/blamlibxbox/spherical_harmonics.cpp#L178)

Describes the light that reaches a point from every direction with nine numbers per colour. It can put a lamp or a cone of light into that form, add two such lights together and scale them. The lighting of moving objects is stored this way.

### Wind over plants

**Understood** · [`s_wind_definition::update`](../../tu/blamlibxbox/wind_definitions.cpp#L22)

Direction and speed of the wind change over time following curves in the map's data. From the speed the game works out how far plants bend and how fast the pattern of gusts moves over the map.

### A smooth curve through four points

**Understood** · [`wind_interpolate_vector`](../../tu/blamlibxbox/wind.cpp#L19)

Draws a smooth curve through four values. The only caller that was found in the source is not wind but the camera behind a player, which moves along such a curve. The two pieces of code were the same, so only one name survived.

## Sound: what plays, how loud and from where

### What the game asks for

**Understood** · [`game_sound_update_background_sounds`](../../tu/blamlibxbox/game_sound.cpp#L2903)

The link between the game and the sound engine. It starts sounds for objects, scripts, music and speech. Looping sounds, and kinds of sound that are marked for it, stop when their object goes away; the others play to their end. It also blends the background sound of the area you are in with that of nearby areas. The whizz of a passing bullet is made here as well: [`projectile_flyby_sound_try_new`](../../tu/blamlibxbox/game_sound.cpp#L2149) plays a sound at the point where the path came closest to your head. Your own bullets do not count while you are in first person.

### Who gets to be heard

**Understood** · [`prioritize_sounds`](../../tu/blamlibxbox/sound_manager.cpp#L2613)

There are only so many channels, so sounds compete. The priority comes from the class of the sound and rises when it is close by. A full channel is taken from the least important sound. If the same sound already plays too often, or too often on one object, it may replace the oldest one of its kind. A sound that is not yet loaded is dropped or waits a little, depending on its class. Sounds behind walls are made duller and softer.

### Groups of sounds, and turning them down

**Understood** · [`sound_class_update_ducking_gain`](../../tu/blamlibxbox/sound_classes.cpp#L137)

Every sound belongs to one of 54 classes, such as weapon fire, footsteps or speech. A class sets the priority, how many may play at once and how loud they are. When the console's guide is open, most classes drop to 15 percent of their volume. With the start menu open in a game that is not multiplayer they drop to 20 percent.

### Which version of a sound plays

**Understood** · [`sound_definition_next_permutation_deterministic`](../../tu/blamlibxbox/sound_definitions.cpp#L351)

Most sounds have several recordings. This picks the next one so that each gets its turn before any comes back, though a rare one can be passed over. When a sound was chosen but dropped because it was not loaded, that recording is used the next time. This file also knows how long each recording lasts in each language, and how far the mouth is open at each moment of speech.

### Choices that must be the same everywhere

**Understood** · [`game_sound_deterministic_pick_permutation`](../../tu/blamlibxbox/game_sound_deterministic.cpp#L152)

Some choices have an effect on the game: how long a character speaks decides what happens next. For those, every machine must pick the same recording, so the choice uses the shared random numbers and is remembered in the shared game state. One skull changes this choice.

### Background sound of the areas around you

**Understood** · [`game_sound_find_cluster_attributes`](../../tu/blamlibxbox/game_sound_spatialization.cpp#L52)

From the area where the listener stands, this looks through each opening to the neighbours. It finds which background sounds can be heard from here, how far away they are and through which opening they come.

### Sounds through walls and doors

**Understood** · [`game_sound_transmission_compute_source`](../../tu/blamlibxbox/game_sound_transmission.cpp#L104)

Decides how much a sound is held back. A line is drawn from the listener to the sound and, if something is in the way, another one back, which gives the thickness of the obstacle. Between areas the way round through openings counts, including how far doors are open. It also notes if the sound is under water.

### Ringing ears

**Understood** · [`game_sound_player_effects_update`](../../tu/blamlibxbox/game_sound_player_effects.cpp#L105)

When a player is hurt by something like an explosion, all sound can be changed for a while following a curve from the damage data. A script can do the same. There is one slot for each of the two.

### Loudness in decibels

**Understood** · [`real_gain_to_decibels`](../../tu/blamlibxbox/game_sound_definitions.cpp#L10)

Turns a loudness between nothing and full into decibels, where minus 64 is silence and 0 is full.

### Sounds that go on

**Understood** · [`process_looping_sounds`](../../tu/blamlibxbox/looping_sound_manager.cpp#L1904)

Engines, music and wind have a start, a loop and an end, and can have several layers and random extra sounds around them. The loops start and stop on the beat of the recordings. When too many of the same loop would play, only the nearest ones are heard and the others are marked as too far away.

### Sounds that bring other sounds

**Understood** · [`sound_effect_update_components_internal`](../../tu/blamlibxbox/sound_effect_manager.cpp#L448)

A sound can have companions that start with it, run along with it or play when it stops, and that can use another loudness. When it stops in an unusual way, another ending can be used.

### Where special sound treatment comes from

**Understood** · [`game_sound_get_platform_playback_definition`](../../tu/blamlibxbox/sound_manager_platform_playback.cpp#L28)

A sound can carry its own special treatment, or use a named one from the map or, if the map has none by that name, from the whole game. This finds the right one.

### Keeping layers together

**Understood** · [`sound_playback_controllers_synch_playback`](../../tu/blamlibxbox/sound_playback_controller.cpp#L144)

Sounds that belong together, such as the layers of one piece of music, share a controller. They start only when all of them are ready, so that they stay in step.

### Sound data in the map

**Understood** · [`sound_definition_try_and_get_platform_playback`](../../tu/blamlibxbox/sound_cache_file_definitions.cpp#L95)

Small helpers to find the extra data that belongs to a sound in the map file, and to remember which recordings have been used.

### Sounds placed in the map

**Understood** · [`sound_scenery_place`](../../tu/blamlibxbox/sound_scenery.cpp#L17)

Copies the settings of an invisible sound source placed by the map's makers: its shape, how far it reaches and whether it points in one direction.

### Softer with distance

**Understood** · [`calculate_simple_distance_attenuation`](../../tu/blamlibxbox/sound_math.cpp#L57)

Works out how loud a sound is at a distance and how it is shared between speakers. Close up it is full. Further away it drops, quickly at first and then more slowly, and at the end of its reach it is silent.

### Recordings in memory

**Understood** · [`sound_cache_allocate_and_read_block`](../../tu/blamlibxbox/xbox_sound_cache.cpp#L327)

Recordings are cut into pieces that are read from the map file when needed. They share a fixed block of 8 MB in steps of 16 KB. The piece that was not used for the longest time makes room, unless it is playing. On a change of map the game waits at most five seconds in all for pieces that are still in use. On PC it waits longer for a piece that is still being read from disk.

## Sound: the layer that talks to the hardware

### The way sound takes to the speakers

**Understood** · [`sound_xaudio_xenon_create_obstruction_voices`](../../tu/blamlibxbox/sound_xaudio_xenon.cpp#L237)

Sets up the Xbox 360 sound system: the stages that sounds pass through, with a filter for sounds behind obstacles, echo and a final step that keeps the loudness in bounds. It also fades the volume of the sound classes and runs the thread that keeps sounds supplied.

### One sound in space

**Understood** · [`c_xaudio_voice_speaker_datum::calculate`](../../tu/blamlibxbox/sound_xaudio_xenon_3d_voice.cpp#L41)

Asks the console's own library how a sound at a place should be shared between six speakers, with its change in pitch from speed and its dullness. The game then uses its own rule for the loudness over distance. A little of the left side is mixed into the right and the other way round, while the total stays the same.

### The final numbers for each sound

**Understood** · [`c_sound_xaudio_xenon_mix_master::update_source_hardware_output`](../../tu/blamlibxbox/sound_xaudio_xenon_mix_master.cpp#L262)

Brings together all that changes the loudness of a sound (its class, distance, walls, fades, echo) and sends the result for each speaker. Only values that changed are sent.

### The next piece of a recording

**Understood** · [`c_platform_source_packet_controller_default::acquire_packet`](../../tu/blamlibxbox/sound_xaudio_xenon_packet_controller_default.cpp#L12)

Prepares the next piece to be played, with the right start and end point inside it. It keeps the piece in memory until the hardware has finished with it.

### Echo of a room

**Understood** · [`c_xenon_audio_reverb_manager::update_reverb`](../../tu/blamlibxbox/sound_xaudio_xenon_reverb_manager.cpp#L47)

Gives the settings of a room's echo to the hardware and shares it over the four corner speakers, so that the echo of the next room can come from the direction of its opening.

### One playing channel

**Understood** · [`c_platform_source_datum::queue_sound`](../../tu/blamlibxbox/sound_xaudio_xenon_source.cpp#L240)

A channel holds at most two pieces of sound: the one that plays and the one that follows. As one ends the next is added, so there is no gap. If a sound is cut off, the pieces that never played are given back as if they had finished.

### All channels

**Understood** · [`c_xenon_audio_source_manager::initialize`](../../tu/blamlibxbox/sound_xaudio_xenon_source_manager.cpp#L16)

Makes the channels at the start: a fixed number each for sounds with one, two, four and six tracks. A sound can only use a channel of its own kind.

### A filter for all speakers

**Understood** · [`CStateVariableFilterEffect::Process`](../../tu/blamlibxbox/state_variable_filter_effect.cpp#L66)

Passes blocks of 256 samples for up to six speakers through one filter that can cut low or high tones. The filter is made by name for full surround, for one or for four bands.

### Speech in the headset

**Understood** · [`c_voice_headset_ring_buffer_effect::Process`](../../tu/blamlibxbox/voice_ring_buffer_effect.cpp#L14)

Takes a copy of the sound that goes to the headset at one place, and adds it back one block later at another.

### Voices of other players

**Understood** · [`c_remote_voice_ring_buffer_effect::Process`](../../tu/blamlibxbox/remote_voice_ring_buffer_effect.cpp#L16)

The same trick for the voices of other players, with a separate channel for each one. That lets a voice leave its normal route and come back at another stage.

### Passing sound between stages

**Understood** · [`c_xaudio_output_ring_buffer::accumulate_current_frame_output`](../../tu/blamlibxbox/xaudio_output_ring_buffer.cpp#L33)

A small rotating store with one block of 256 samples per channel. One stage fills the next block while another reads the last one. They swap at the start of each block.
