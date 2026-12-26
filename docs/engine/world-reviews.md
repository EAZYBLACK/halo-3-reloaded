# World, player and camera file reviews

One entry per file for 88 files about the map, walls, sight, the player, cameras and the link to physics. [How the world and the camera work](world.md) shows how they fit together. Mission scripts and the main loop are rated in [the gameplay reviews](gameplay-reviews.md).

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## The map: what is loaded and where things are

### Which maps and missions exist

**Understood** · [`levels_add_level_from_configuration_file`](../../tu/blamlibxbox/levels.cpp#L732)

Reads the small information files next to the maps and builds the lists of campaigns, missions and multiplayer maps: name in the player's language, description, picture, number of players and the starting points of a mission. A downloaded map whose number is already in the multiplayer list is not added twice. The lists also say which mission comes next ([`levels_get_campaign_next_map_id`](../../tu/blamlibxbox/levels.cpp#L507)).

### Which sky a room can see

**Understood** · [`scenario_zone_set_structure_bsp_cluster_visible_sky_index_get`](../../tu/blamlibxbox/scenario_definitions.cpp#L12)

Looks up, for one cluster of the world, the sky that is visible from it. The answer was worked out when the map was built.

### What can be seen from where

**Understood** · [`scenario_zone_set_pvs_get_row`](../../tu/blamlibxbox/scenario_pvs.cpp#L19)

For each cluster, meaning a room or part of an open area, the map holds a ready-made list of all other clusters that could ever be seen from it. There is a second list for the case that all doors are closed. The game uses these lists to skip work for things nobody can see or hear.

### Baked light for a piece of the world

**Understood** · [`scenario_lightmap_find_bsp_data_index`](../../tu/blamlibxbox/scenario_lightmap_definitions.cpp#L11)

The light in a map was calculated beforehand and is stored for each piece of the world. This finds the stored light that belongs to one piece by its number.

### Slow changes over the whole map

**Understood** · [`scenario_interpolators_frame_update`](../../tu/blamlibxbox/scenario_interpolators.cpp#L81)

Values that a mission script moves from one number to another over some seconds. Surfaces can use them, so a script can for example make a light panel fade in. One value may use another as its speed or as its strength.

### Places that kill

**Understood** · [`scenario_kill_trigger_volume_test_object`](../../tu/blamlibxbox/scenario_kill_trigger_volumes.cpp#L22)

Boxes in the map that kill characters and small creatures that enter them. Each of these is tested against just one box in a tick and moves to the next box in the next tick, so on a map with many boxes death can come a few ticks late. The second answer says whether the object has left all the areas where it is allowed to be.

### The sky is an object

**Understood** · [`c_scenerio_sky_objects_helper::create_sky_object`](../../tu/blamlibxbox/scenario_sky.cpp#L54)

Each sky is placed in the world as ordinary scenery, once, when a part of the map that uses it is loaded. The map says which rooms it belongs to, and it is drawn when one of those rooms is in view.

### Invisible walls and ceilings

**Understood** · [`scenario_soft_ceilings_pin_camera_position`](../../tu/blamlibxbox/scenario_soft_ceilings.cpp#L400)

Limits made of triangles that nobody sees. A camera or a Forge object that has gone past one is moved straight back, away from its face or its edge. A free-flying camera also slides along them. Players and vehicles are held back in another way: their speed is changed. A script can switch each named limit on or off.

### A Forge map

**Understood** · [`map_variant_recover_from_promotion_to_simulation_authority`](../../tu/blamlibxbox/scenario_map_variant.cpp#L2092)

A Forge map is a list with room for 640 objects: those of the original map, changed or not, and the added ones, with their place and spawn settings, and a budget for each kind. At the start of a match what was removed is not created ([`map_variant_can_place_scenario_object`](../../tu/blamlibxbox/scenario_map_variant.cpp#L450)), the rest is put in its place, and added objects are created. The function named above runs later, when another machine takes over as host: it compares the objects in the world with the list and creates the added ones again. The budget is counted again ([`c_map_variant::recalculate_quota`](../../tu/blamlibxbox/scenario_map_variant.cpp#L817)), and objects over the limit are taken out.

### Start of a recorded movement

**Understood** · [`recorded_animation_initialize_unit_control`](../../tu/blamlibxbox/recorded_animation_initialize.cpp#L46)

Reads the starting state of a recording from the map. There are four versions of the layout, and each newer one adds a field to the earlier ones.

### Replaying a recorded flight or walk

**Understood** · [`recorded_animations_update`](../../tu/blamlibxbox/recorded_animations.cpp#L211)

Missions can hold recordings of what a character or vehicle did with its controls. While one plays, its inputs are fed to the unit each tick in place of the AI. The physics is not recorded, so the unit still has to move by itself. At the end control returns, or the unit is deleted or left hovering, as the script asked.

### Reading a recording

**Understood** · [`recorded_animation_apply_event_stream`](../../tu/blamlibxbox/recorded_animation_playback.cpp#L101)

A recording is a list of changes: turn a little, press this, wait so many ticks. The waiting time takes zero, one or two bytes, so quiet parts cost nearly nothing. Turning is stored as small steps from the last direction.

### The older kind of recording

**Understood** · [`recorded_animation_apply_event_stream_v1`](../../tu/blamlibxbox/recorded_animation_playback_v1.cpp#L106)

Reads the first version of the format, in which every change holds the full value.

## Walls, floors and the shape of the world

### What does this line hit?

**Understood** · [`collision_test_vector`](../../tu/blamlibxbox/collisions.cpp#L1955)

The question behind every bullet, camera and sight test. The line first goes through the active pieces of the world, nearest first. Then the separate building parts and objects in the rooms it passed are tested, also in rooms joined to them. The nearest hit wins, unless the caller only wants to know if there is any. The answer says what was hit, where, which way the surface faces and what it is made of. A second set of functions gives all surfaces near a point: cameras use it to stay out of walls, and teleporters to see if the exit is free. Walking uses the physics library instead.

### A line through the walls of a level

**Understood** · [`collision_bsp_test_vector_recursive`](../../tu/blamlibxbox/collision_bsp.cpp#L300)

The walls are stored as a tree of planes that cuts space into cells. The line walks down the tree from front to back, and when it goes from an open cell into a solid one, the surface at that place is looked up. Broken glass counts as gone. This makes a test cheap even in a very large level.

### Which cell is this point in?

**Understood** · [`bsp3d_test_point`](../../tu/blamlibxbox/bsp3d.cpp#L21)

Goes down the tree of planes, at each step to the side on which the point lies, until it arrives at a cell. "None" means inside a wall or outside the world.

### Which surface of a wall?

**Understood** · [`bsp2d_test_point`](../../tu/blamlibxbox/bsp2d.cpp#L15)

The same idea in two dimensions: several surfaces can lie in one plane, and this finds the one at the given place.

### Rounded surfaces near a point

**Understood** · [`collision_features_from_line`](../../tu/blamlibxbox/collision_features.cpp#L169)

For something with a certain height and width, corners, edges and faces near it are turned into balls, cylinders and slabs. It can then be treated as a single point that slides along them. Cameras and the check for a free teleporter exit use this; walking does not. The rounding means that a small edge has no sharp corner to get caught on. Surfaces on the seam between two loaded pieces of the world are left out ([`structure_bsp_surface_is_active`](../../tu/blamlibxbox/collision_features.cpp#L708)).

### A line against a character or vehicle

**Understood** · [`collision_model_test_vector`](../../tu/blamlibxbox/collision_models.cpp#L88)

An object's collision shape is a small set of solid parts, one or more for each bone. The line is moved into the space of each bone and tested there. The answer names the bone and the region, which is how a headshot is known.

### Preparing collision shapes after loading

**Understood** · [`collision_model_fixup`](../../tu/blamlibxbox/collision_model_definitions.cpp#L72)

Connects the parts of a loaded collision shape with each other. On PC, records from the console file are rewritten in a larger form first, because addresses are twice as long.

### Collision shapes for the physics library

**Understood** · [`collision_bsp_physics_fixup`](../../tu/blamlibxbox/collision_bsp_physics_definitions.cpp#L15)

Joins a set of walls with the search tree that lets the physics library use them.

### Lines against repeated building parts

**Understood** · [`c_instanced_geometry_ray_hit_collector::add_ray_hit`](../../tu/blamlibxbox/collision_instanced_geometry.cpp#L22)

Pillars, crates and other parts that appear many times are stored once. When the physics search finds one near a line, this tests it exactly, and only once per line.

### Preparing repeated building parts

**Understood** · [`collision_instanced_geometry_definition_fixup`](../../tu/blamlibxbox/collision_instanced_geometry_definitions.cpp#L101)

Does the preparation after loading for the parts that are stored once and placed many times.

### Is a point inside a simple shape?

**Understood** · [`collision_point_in_pill`](../../tu/blamlibxbox/collisions_simple.cpp#L68)

Tests for a ball, cylinder, pill, cone and box. Goal areas and other game zones use them.

### Overlap of flat shapes

**Understood** · [`convex_hull2d_intersect_new`](../../tu/blamlibxbox/convex_hulls.cpp#L204)

Cuts one flat shape with the edges of another and gives what is left. It is used to find out how much of a doorway can be seen through another.

### Glass that breaks

**Understood** · [`breakable_surface_break`](../../tu/blamlibxbox/breakable_surfaces.cpp#L657)

Each pane has one bit: whole or broken. When it breaks, an event is stored with the place, the direction and what hit it, so that the drawing side can make the pieces. There can be 64 such events. Panes that touch are found by walking along shared edges. Collision asks the same bit, so a shot passes as soon as the pane is gone.

### Lists of what is in each room

**Understood** · [`cluster_partition_reconnect`](../../tu/blamlibxbox/cluster_partitions.cpp#L125)

Every object and light is in the lists of all rooms it touches. Moving one takes it out of the old lists and puts it into the new ones. It can be in up to 256 rooms at once. Searches near a point only need to look at a few of these lists.

### Which rooms does this ball reach?

**Understood** · [`structure_clusters_in_sphere`](../../tu/blamlibxbox/structures.cpp#L334)

Starts in one room and goes on through every opening that the ball touches, so something next door behind a wall is not counted unless an opening is near.

### What can be seen, with doors

**Understood** · [`structure_bsp_compute_cluster_active_pvs`](../../tu/blamlibxbox/structure_bsp_definitions.cpp#L125)

Takes the list "visible if all doors are closed" and adds what each open door makes visible, again and again until nothing new comes. The result never goes beyond the list for "all doors open".

### Joining two loaded pieces of world

**Understood** · [`structure_seams_connect`](../../tu/blamlibxbox/structure_seams.cpp#L312)

Where two pieces of a mission meet, both contain the same seam. When both are loaded, the rooms on each side are matched by position and the edges by a ready-made list in the map, and from then on sight, collision and sound go across. When one is taken away, the seam is solid again.

### How far sound has to travel

**Understood** · [`structure_audibility_lookup`](../../tu/blamlibxbox/structure_audibility.cpp#L34)

A ready-made table with the distance between any two rooms along the way sound would go, packed into one byte per pair. The highest value means "cannot be heard". The AI's hearing uses it as well.

### What light falls on this place?

**Understood** · [`calculate_dominant_light_from_lightprobe`](../../tu/blamlibxbox/geometry_sampling.cpp#L372)

For an object standing in the world it reads the baked light of the floor below, or of points stored in the air. From that it works out the main direction and colour of the light, which is used for shading and for the shadow. It can also name the surface material at a point.

### Lists of objects for scripts

**Understood** · [`object_list_new`](../../tu/blamlibxbox/object_lists.cpp#L75)

Mission scripts use lists such as "all living enemies of this group". The lists are cleaned up by themselves when no script holds them any more.

## What is visible

### Collecting what to draw

**Understood** · [`c_visibility_collection::compute`](../../tu/blamlibxbox/visibility_collection.cpp#L281)

For one view it makes the list of rooms, building parts, objects and lights that can be seen. It works in one of three ways: through the openings from the camera, from the ready-made list of rooms, or everything within a ball around a light. The main picture, each shadow and each light use their own collection.

### Looking through doorways

**Understood** · [`build_working_portal_stack_traverse_portals`](../../tu/blamlibxbox/visibility_portal_traversal.cpp#L767)

Starts in the camera's room with the whole screen. For each opening to the next room, the visible area is cut down to the shape of that opening. If nothing is left, everything behind it is skipped. A room seen through two openings gets both areas.

### Doors that block the view

**Understood** · [`portal_activation_door_portal_search_for_doors`](../../tu/blamlibxbox/visibility_portal_activation.cpp#L153)

When a part of the map is loaded, each door object is matched with the opening it closes. A closed door then hides the room behind it. Doors in rooms that are already active are woken up at the same time.

### From screen area to space

**Understood** · [`visibility_volume_build`](../../tu/blamlibxbox/visibility_projections_and_volumes.cpp#L113)

Turns a rectangle on the screen into the walls of the pyramid behind it, with a box around it, so that things in space can be tested.

### Fast test: outside, touching or inside

**Understood** · [`visibility_volume_test_sphere_vmx`](../../tu/blamlibxbox/visibility_test.cpp#L27)

Compares one ball with six planes at the same time and answers outside, partly inside or fully inside. This runs very often: for most objects in the visible rooms, in most views.

### Is this object visible?

**Understood** · [`c_visibility_collection::object_try_and_add_to_collection`](../../tu/blamlibxbox/visibility_collection_objects.cpp#L161)

Each object is added only once, even when it is in several rooms. Until it is found visible it is tested again for each room, because each room is seen through a different opening. An object outside the view is still kept if its shadow falls into it. Objects that are far away fade out and are then left out.

### Which pieces of the level are visible?

**Understood** · [`c_visibility_collection::collect_structure_elements_from_regions`](../../tu/blamlibxbox/visibility_collection_structure.cpp#L207)

Does the same for the level itself, down to small parts of a room, using a search tree that comes with the map.

### Leaving out what the camera does not see

**Understood** · [`c_visibility_collection::postprocess_filter_unlight_non_visible_items`](../../tu/blamlibxbox/visibility_collection_filters.cpp#L10)

A light collects everything it reaches. This goes through that list and removes the light from every object and repeated building part the camera did not collect, because nobody would see it. The walls of the rooms stay in.

### How detailed an object is drawn

**Understood** · [`visibility_render_objects_compute_level_of_detail`](../../tu/blamlibxbox/visibility_render_objects.cpp#L280)

Chooses between a detailed and a simple model by distance. Zoom counts as being nearer, and there is half a unit of slack so that a model does not flicker between the two. Cutscenes always use the detailed one. The player's own arms and weapon are added to the list here.

## Between the game and the physics library

### Who can bump into whom

**Understood** · [`havok_initialize_collision_filter`](../../tu/blamlibxbox/havok_collision_filter.cpp#L532)

A table of 32 kinds of body says which pairs can touch: for example, one kind of small loose object never touches characters, vehicles or its own kind. The filter also handles the exceptions that the table cannot express, such as walls that only stop players or vehicles.

### Going through all touches of an object

**Understood** · [`c_havok_contact_point_iterator::next`](../../tu/blamlibxbox/havok_contact_points.cpp#L23)

Lists every place where an object touches something, for all its parts, and normally skips the ones marked as not real.

### Going through all bodies

**Understood** · [`c_havok_entity_iterator::next`](../../tu/blamlibxbox/havok_entity_iterator.cpp#L9)

Lists the bodies in the physics world: first those that move, then those at rest, or only one of the two.

### Is this address ours?

**Understood** · [`halo_managed_memory_address`](../../tu/blamlibxbox/havok_halo_external.cpp#L10)

Tells the physics library if a piece of memory belongs to the loaded map, because the library must not free such parts.

### When physics runs out of memory

**Understood** · [`havok_memory_garbage_collect`](../../tu/blamlibxbox/havok_memory.cpp#L271)

Physics has a fixed amount of memory. At 74, 78 and 82 percent it reports growing trouble. From the second step on, the game removes objects from large groups that touch each other, going from mild to harsh, until there is room again. There is one emergency pool behind the normal one. The code has a place for a second, but it is never made.

### Wall surfaces as physics shapes

**Understood** · [`havok_runtime_pool_cache_try_and_get`](../../tu/blamlibxbox/havok_runtime_pool.cpp#L166)

The physics library asks for one wall surface at a time. This builds the shape on request and keeps recent ones, because the same surfaces are asked for again and again. A pane that broke is reported as switched off. The pool of memory for running physics is in the same file.

### Memory for starting physics

**Understood** · [`allocate_chunk_batch`](../../tu/blamlibxbox/havok_startup_pool.cpp#L35)

A simple store of memory for the time in which physics is being set up. It keeps a sorted list of the stretches in use, and gives out the first gap that is large enough.

### The level as a physics shape

**Understood** · [`c_environment_mopp_bv_tree_shape::query_sphere`](../../tu/blamlibxbox/havok_shapes.cpp#L243)

Presents the whole level to the physics library as one shape with many parts. A search near a point first finds building parts and then the surfaces in each. Every surface has a number made from its kind, its building part and its place there, and the rest of the game can read that number back.

### Questions to the physics world

**Understood** · [`havok_ray_cast`](../../tu/blamlibxbox/havok_utilities.cpp#L337)

Rays, "would this shape fit here?", closest points and the speed of a point on a moving body, asked in the game's own terms. This is where the game's bones and the physics bodies are matched to each other.

### Solid doubles of vehicles and characters

**Understood** · [`havok_proxies_update`](../../tu/blamlibxbox/havok_proxies.cpp#L463)

A unit can get an invisible double that is steered, with limited speed, towards where the unit will be at the end of the tick. It touches only certain larger objects that are specially marked in their data. There are only 16. When they run short, players keep theirs and others lose them after a second.

### Preparing the physics search trees

**Understood** · [`havok_mopp_code_definitions_fixup`](../../tu/blamlibxbox/havok_mopp_code_definitions.cpp#L18)

The search trees come ready-made with the map. After loading, they only have to be connected; on PC they are first copied into a larger form.

### Preparing the shapes of vehicles

**Understood** · [`havok_vehicle_physics_definition_fixup`](../../tu/blamlibxbox/havok_vehicle_physics_definitions.cpp#L74)

Prepares the extra shapes that vehicles use to feel the ground around them. If a vehicle has such a shape, its outer box can be asked for as well.

### Preparing the physics shapes of objects

**Understood** · [`physics_model_fixup`](../../tu/blamlibxbox/physics_model_definitions.cpp#L776)

Every movable object has a set of simple shapes, such as boxes, balls and pills, with their weights and joints. This connects them after loading. It also reports when something enters or leaves an area shape such as a gravity lift.

### Gravity and friends

**Understood** · [`physics_constants_reset`](../../tu/blamlibxbox/physics_constants.cpp#L94)

Holds gravity, the density of air and water, and the steepest slope one can stand on. They go back to their normal values with every map; scripts can change gravity. The rules of a match only change how strongly it pulls on each player.

### Values that speed up and slow down

**Understood** · [`physics_variable_speed_update`](../../tu/blamlibxbox/physics_variables.cpp#L17)

Moves a value such as an engine's speed towards a wish, with different rates for going up and coming down.

### Movement of small things

**Understood** · [`point_physics_update`](../../tu/blamlibxbox/point_physics.cpp#L63)

Moves a single point with gravity, air drag and up to three bounces in a tick, always in steps of 0.0333 seconds. In this source only the antennas on vehicles call it; particles have their own movement.

### Floating and swimming in water

**Understood** · [`water_physics_update`](../../tu/blamlibxbox/water_physics.cpp#L674)

For each body part of an object it works out how much is under water, and adds lift, drag and the current of a river. Going in makes a splash with a size that fits the object, if it was out of the water for at least half a second. Moving makes ripples. Coming out makes no splash here. After some time in the water the next value in a list of densities is used, so how well something floats can change with time.

### The legs of a walking vehicle

**Understood** · [`c_walker_physics::keyframe_leg`](../../tu/blamlibxbox/walker_physics.cpp#L155)

Moves the legs of the vehicle kind that the source calls [mantis](vehicle-reviews.md). The place for each foot is chosen, and the joints are driven towards it with motors, not by an animation. A foot that touches something is marked, and when enough feet do, the body is held steady. The Scarab does not use this; it has its own code.

### The body shape of a character

**Understood** · [`character_physics_definition_get_shape`](../../tu/blamlibxbox/character_physics_definitions.cpp#L87)

Gives the shape used for standing, crouching or lying dead: a pill or a ball. The shapes come from the character's data and are prepared after loading.

### The body right after death

**Understood** · [`c_character_physics_mode_dead_datum::update`](../../tu/blamlibxbox/character_physics_mode_dead.cpp#L54)

Slides to a halt on the ground, falls in the air and is carried along by whatever it lies on. The body shape starts small and grows in steps when there is room. The time at rest is counted, so that the game can stop working on it.

### Flying characters

**Understood** · [`c_character_physics_mode_flying_datum::update`](../../tu/blamlibxbox/character_physics_mode_flying.cpp#L24)

Turns the wish to move into a change of speed, limited by the acceleration in the character's data. Whether "up" is the world's or the body's depends on the character.

### Characters moved by their animation

**Understood** · [`c_character_physics_mode_sentinel_datum::update`](../../tu/blamlibxbox/character_physics_mode_sentinel.cpp#L73)

Follows the path that an animation gives, but only changes speed by a limited amount per tick. If the body gets too far from where the animation wants it, this is reported and the movement can be broken off.

### Turning and leaning in flight

**Understood** · [`character_physics_flying_update_turning`](../../tu/blamlibxbox/character_physics_utilities.cpp#L33)

Turns a flying character towards its aim and leans it into the curve. Going into a lean and coming out of it take different times.

## The player: controls, aim help and feedback

### From controller to action

**Understood** · [`player_control_update_player`](../../tu/blamlibxbox/player_control.cpp#L2062)

Turns sticks and buttons into one action record per player: move, look, fire, grenade, chosen weapon and zoom. This record is the main thing the simulation gets from a player, and it is also what goes over the network and into films. Online, a few actions, such as grenades and melee hits, are also sent as separate requests. A short press on the zoom button changes the zoom; one held for more than 15 ticks goes back when released. On foot, with automatic centring switched on, the view levels out after the player has moved for a while without looking up or down. In a vehicle it can level out at once, if the vehicle's data asks for it. The port holds a quick tap until the next tick has seen it, because it may draw several pictures in one tick ([`player_control_latch_taps`](../../tu/blamlibxbox/player_control.cpp#L1998)).

### Help with aiming

**Understood** · [`aim_assist_compute`](../../tu/blamlibxbox/aim_assist.cpp#L302)

Looks for up to 64 targets near the line of aim and picks the one with the best score that is not behind a wall. The score falls from one at half of the weapon's help angle to zero at its edge, and in the same way with distance. A target has three scores: two for bending shots, called autoaim, and one for slowing the view, called magnetism. A player who is more than 90 percent invisible is never a target, and neither is a dead one. When a shot is fired, its direction is bent towards the target and ahead of its movement by at most the time set for that projectile ([`player_aim_projectile`](../../tu/blamlibxbox/aim_assist.cpp#L1111)).

### Hints for new players

**Understood** · [`player_training_update_player`](../../tu/blamlibxbox/player_training.cpp#L1222)

Decides when to show a hint such as "press this to reload". A hint needs the right situation for a set time, and ends when the player has done it. Each success is counted in the profile, and a hint that was done often enough does not return. No hints are shown in the campaign on Heroic or Legendary.

### What a hit looks and feels like

**Understood** · [`player_effect_start_response`](../../tu/blamlibxbox/player_effects.cpp#L308)

One hit can start a coloured flash, arrows towards the attacker, a tint, controller rumble and two kinds of camera movement. Which of them, and how strong, comes from data attached to the damage, with separate sets for shields up and shields down. A less important flash does not replace a more important one that would last longer. The port smooths the camera movement between ticks.

### Controller vibration

**Understood** · [`rumble_calculate`](../../tu/blamlibxbox/player_rumble.cpp#L159)

Adds up to eight running effects for each player, plus one from a mission script and one from a cutscene effect, and sends the sum to the two motors. The motors stop when the game is paused and while a film plays.

### Buttons with a meaning

**Understood** · [`input_abstraction_update`](../../tu/blamlibxbox/input_abstraction.cpp#L377)

Reads the real buttons and turns them into meanings such as "jump" using the player's chosen layout. For each it counts how long it has been held, so other code can tell a press from a hold. The keyboard and mouse of the port join here, and depend on what the player is doing, for example walking, driving or editing in Forge.

### Controllers of the machine

**Understood** · [`input_update`](../../tu/blamlibxbox/input_xenon.cpp#L39)

Reads four controllers once per frame and keeps the last state of each. It also starts and stops their motors.

### Cleaning up the raw input

**Understood** · [`input_xinput_update_gamepad`](../../tu/blamlibxbox/input_xinput.cpp#L59)

Turns the raw values of a controller into the game's own form: a dead zone in the middle of each stick, a threshold for the triggers, and counts of how long each button has been down.

## Kinds of camera

### Who chooses the camera

**Understood** · [`c_director::update`](../../tu/blamlibxbox/director.cpp#L1112)

Each player has one director, and the director holds one camera. The director decides which kind of camera is needed; the camera only says where it wants to be. The release uses two of them: one for normal play and one for saved films. Three more exist, for watching others, for testing and for an editor; the one for films is built on the one for watching. When the kind of camera changes, the director gives a blend time, and the weapon in the player's hands is shown again only after the blend is over.

### The camera in normal play

**Understood** · [`c_game_director::update`](../../tu/blamlibxbox/game_director.cpp#L379)

Alive on foot means first person; most vehicles, and weapons that ask for it, mean the camera behind. Dead means the death camera, and after a while an orbiting one around the body. If the player has no body or it left the world, the next living teammate is shown. The scoreboard while dead is opened here too.

### Smooth movement of every camera

**Understood** · [`observer_update`](../../tu/blamlibxbox/observer.cpp#L1749)

Takes the place where the camera wants to be and moves the real one there. Position, distance, direction and field of view each have their own remaining time and follow a curve that starts with the present speed, so there is no jerk even if the target changes on the way. After that the shake from hits is added, and the camera is pulled in if a wall is in between ([`observer_perform_collision`](../../tu/blamlibxbox/observer.cpp#L1692)). Everything that draws or plays sound uses this result.

### Watching other players

**Understood** · [`c_observer_director::update`](../../tu/blamlibxbox/observer_director.cpp#L603)

For films and for watching a game. The player can go through three views: attached to somebody, orbiting and flying free. When the watched player dies, the camera goes to the body. If there is nothing left to look at, it looks for another player.

### Left over from an editor

**Understood** · [`c_editor_director::c_editor_director`](../../tu/blamlibxbox/editor_director.cpp#L38)

Starts a flying camera at the place where the last one was, or at the first starting point of the map. Nothing in this source switches to it. It is not the camera of Forge: there the player controls a flying monitor with the ordinary camera.

### A camera for testing

**Understood** · [`c_debug_director::update`](../../tu/blamlibxbox/debug_director.cpp#L80)

A free camera for developers; a long press changes between it and the normal camera behind the character. Another button fixes the free camera in its place. Aiming the free camera at a character and pressing a button makes it orbit that character.

### First person view

**Understood** · [`c_first_person_camera::update`](../../tu/blamlibxbox/first_person_camera.cpp#L216)

Sits at the head marker of the unit and looks where the player aims. The field of view comes from the unit, the zoom of the weapon, the cutscene effect and the player's setting in the port, and is kept inside fixed limits. Changing the zoom takes 0.18 seconds unless the weapon says something else.

### The camera behind a vehicle

**Understood** · [`c_following_camera::update`](../../tu/blamlibxbox/following_camera.cpp#L352)

Moves on a track of points around the vehicle: looking down puts it higher, looking up lower. The faster the vehicle goes, the further the camera falls back, up to a limit. Changing seat, crouching and changing the track each take at least half a second.

### The view after dying

**Understood** · [`c_dead_camera::update`](../../tu/blamlibxbox/dead_camera.cpp#L112)

Stays above the body. In multiplayer it looks at the attacker who did the most damage, usually the killer; in the campaign it looks down past the body. For a player who fell out of the world, the camera stops where it is and only turns to follow the fall. When a mission is lost, it slowly pulls back.

### Circling around something

**Understood** · [`c_orbiting_camera::update`](../../tu/blamlibxbox/orbiting_camera.cpp#L83)

Turns around an object at a distance the player can change. A big object, such as a tank, gets a larger smallest and largest distance.

### Flying free

**Understood** · [`c_flying_camera::update`](../../tu/blamlibxbox/flying_camera.cpp#L148)

The free camera for films. It moves in any direction, speeds up while a trigger is held, and can zoom in. When collision is on it slides along walls. If it leaves the map or the allowed area, it is put behind the nearest player.

### A camera that does not move

**Understood** · [`c_static_camera::update`](../../tu/blamlibxbox/static_camera.cpp#L30)

Reports the same position, direction and field of view every time, without any movement of its own. The testing director uses it to stop the view while the player goes on playing.

### Cameras placed for a film

**Understood** · [`c_authored_camera::update`](../../tu/blamlibxbox/authored_camera.cpp#L69)

A film can hold the view of the person who recorded it. While that is on, this camera repeats it: either through the eyes of the player who was being watched, or from the stored position of a free camera.

### When the camera must ignore the player

**Understood** · [`camera_input_inhibited`](../../tu/blamlibxbox/camera.cpp#L25)

If a menu has the player's attention, or the game is about to change state, all cameras ignore the controller. Three screens are allowed to be open at the same time.

### Cameras in cutscenes

**Understood** · [`scripted_camera_set_internal`](../../tu/blamlibxbox/camera_scripting.cpp#L290)

Gives mission scripts control over the view: go to a point, stay with an object, or follow a recorded camera movement. A movement has a speeding-up part, an even part and a slowing-down part. For animated cameras the position is computed from the time in the cutscene and not from the pictures already drawn, so that all machines in co-op agree.
