# How the world and the camera work

This page explains what a map is made of, how the game finds out what is where, how the player's input becomes movement, and what decides the picture. Look up a single file in [the world, player and camera file reviews](world-reviews.md). The movement of characters and vehicles has pages of its own: [bipeds](biped-motion.md), [vehicles](vehicle-reviews.md) and [contacts](havok-contacts.md).

A **piece** is a part of a map that can be loaded separately; the line test goes through up to 16. A **room** is a part of a piece (the source says cluster); an open field is cut into rooms as well. An **opening** joins two rooms (the source says portal). A **step** is one update of the game. Its default is half of the screen's refresh rate, so 30 a second at 60 Hz ([`game_options_initialize_default`](../../tu/blamlibxbox/game.cpp#L985)).

## The short version

1. The controller is turned into one small record per player. That record is the main thing the game gets from a player, and also what goes over the network and into films.
2. A map is cut into rooms joined by openings. Sight, sound, activity and loading all use the same rooms.
3. Everything that asks "what is there?" uses the same few questions: a line, a point, or everything near a point.
4. Physics is a bought-in library. A layer of files translates between it and the game.
5. A camera only says where it wants to be. One other part moves the real camera there smoothly.

## One step of the game

[`game_tick`](../../tu/blamlibxbox/game.cpp#L2230) does everything in a fixed order. It explains many "one step late" effects:

| Order | What | Start at |
| --- | --- | --- |
| 1 | Input of all players, and what came over the network. The film records it here | [`saved_film_update_recording`](../../tu/blamlibxbox/saved_film.cpp#L2290) |
| 2 | Players act on it | [`players_update_before_game`](../../tu/blamlibxbox/players.cpp#L4979) |
| 3 | [Enemies and allies](ai.md) decide | [`ai_update`](../../tu/ailibxbox/ai.cpp#L2404) |
| 4 | Recorded movements, then [match rules](game-rules.md) | [`recorded_animations_update`](../../tu/blamlibxbox/recorded_animations.cpp#L211) |
| 5 | [Mission scripts](campaign.md) | [`hs_runtime_update`](../../tu/blamlibxbox/hs_runtime.cpp#L790) |
| 6 | Which rooms are active | [`game_pvs_update`](../../tu/blamlibxbox/game.cpp#L1664) |
| 7 | Objects update, then physics moves everything, then objects take their new places | [`objects_update`](../../tu/objectslibxbox/objects.cpp#L6443), [`havok_update`](../../tu/blamlibxbox/havok.cpp#L2103) |
| 8 | Broken glass, effects, lights | [`effects_update`](../../tu/blamlibxbox/effects.cpp#L4822) |
| 9 | Campaign scoring, checkpoint, cutscene | [`game_save_update`](../../tu/blamlibxbox/game_save.cpp#L197) |

So an enemy reacts to where you were at the end of the last step, and a script that moves something does it before physics of the same step.

## What a map is made of

| Part | What it is | Start at |
| --- | --- | --- |
| Walls | A tree of planes. Each side is open or solid | [`collision_bsp_test_vector_recursive`](../../tu/blamlibxbox/collision_bsp.cpp#L299) |
| Building parts | Pillars, rocks and so on. Stored once, placed many times | [`c_instanced_geometry_ray_hit_collector::add_ray_hit`](../../tu/blamlibxbox/collision_instanced_geometry.cpp#L22) |
| Objects | Everything that can move or be used | [`cluster_partition_reconnect`](../../tu/blamlibxbox/cluster_partitions.cpp#L125) puts them in the lists of rooms |
| Ready-made lists | What can be seen and heard from each room | [`scenario_zone_set_pvs_get_row`](../../tu/blamlibxbox/scenario_pvs.cpp#L19), [`structure_audibility_lookup`](../../tu/blamlibxbox/structure_audibility.cpp#L34) |
| Limits nobody sees | Soft walls that push back, and boxes that kill | [`scenario_soft_ceilings_push_point_out`](../../tu/blamlibxbox/scenario_soft_ceilings.cpp#L453), [`scenario_kill_trigger_volumes_test_object`](../../tu/blamlibxbox/scenario_kill_trigger_volumes.cpp#L22) |

In a mission only some pieces are loaded. When two loaded pieces touch, their seam is joined, and sight, collision and sound go across. When one is taken away the seam is solid.

## "What is there?"

- **A line** ([`collision_test_vector`](../../tu/blamlibxbox/collisions.cpp#L1936)): bullets, cameras, and whether somebody can see you. It goes through the walls of each piece, nearest first, then the building parts and objects of the rooms it passed. The nearest hit counts.
- **Near a point**: keeping a camera out of walls, or checking that a teleporter's exit is free. Edges and corners nearby are rounded ([`collision_features_from_line`](../../tu/blamlibxbox/collision_features.cpp#L159)), so the camera slides along them as a single point. Walking uses the touching points of the physics world instead.
- **A shape in the physics world** ([`havok_ray_cast_in_world`](../../tu/blamlibxbox/havok_utilities.cpp#L335)): "does this fit here?" and closest points.

These do not use the same data. A line test uses exact walls and the collision shape of an object. Physics uses simpler shapes such as pills and boxes. That a bullet passes where a body would get stuck is therefore possible without a fault.

## Between the game and physics

- A table of 32 kinds of body decides who can touch whom ([`havok_initialize_collision_filter`](../../tu/blamlibxbox/havok_collision_filter.cpp#L532)).
- Physics has a fixed amount of memory. From 78 percent on, the game removes objects from large heaps, those marked for clean-up first and vehicles or characters without a player last, until there is room again ([`havok_memory_garbage_collect`](../../tu/blamlibxbox/havok_memory.cpp#L271)).
- 16 units can have an invisible double that touches certain specially marked objects. Players keep theirs first ([`havok_proxies_update`](../../tu/blamlibxbox/havok_proxies.cpp#L463)).
- One kind of walking vehicle moves its legs with motors in the joints and not with an animation ([`c_walker_physics::keyframe_leg`](../../tu/blamlibxbox/walker_physics.cpp#L155)). The Scarab is not that kind: [its animation moves it](vehicle-reviews.md).
- Characters have a way of moving for each situation: on the ground, in the air, flying, dead, moved by an animation, or during a melee lunge.

## What gets drawn

1. Start in the camera's room with the whole screen ([`build_working_portal_stack_traverse_portals`](../../tu/blamlibxbox/visibility_portal_traversal.cpp#L767)).
2. At each opening, cut the visible area down to the shape of that opening. If nothing is left, skip everything behind it.
3. In each room that is left, test every object and part of the level ([`c_visibility_collection::object_try_and_add_to_collection`](../../tu/blamlibxbox/visibility_collection_objects.cpp#L160)). An object outside the picture stays if its shadow falls into it.
4. Choose how detailed each object is, by distance and zoom ([`visibility_render_objects_compute_lod`](../../tu/blamlibxbox/visibility_render_objects.cpp#L277)).

Closed doors close their opening. How much is drawn therefore depends on where the openings are, and not only on the size of the map.

## From the controller to an action

1. [`input_xinput_update_gamepad`](../../tu/blamlibxbox/input_xinput.cpp#L59) cleans the raw values: dead zones and how long each button is down.
2. [`input_abstraction_update`](../../tu/blamlibxbox/input_abstraction.cpp#L377) gives buttons a meaning. Keyboard and mouse join here.
3. [`player_control_update_player`](../../tu/blamlibxbox/player_control.cpp#L2058) makes the record: move, look, fire, grenade, weapon, zoom.
4. [`aim_assist_compute`](../../tu/blamlibxbox/aim_assist.cpp#L291) looks for a target. It slows the view near one (magnetism), and when a shot is fired it bends its direction (autoaim).

| Aim help | What the code does |
| --- | --- |
| Targets looked at | Up to 64 near the line of aim |
| Full strength | Up to half of the weapon's help angle, then falling to zero at its edge. With distance, from a point set for each weapon to zero at its range |
| Never a target | Dead, more than 90 percent invisible, or behind a wall |

Bending a shot is part of the game and must be the same on every machine. Slowing the view happens before the record is made.

## Cameras

The **director** chooses the kind of camera, the **camera** says where it wants to be, and the **observer** moves the real one ([`observer_update`](../../tu/blamlibxbox/observer.cpp#L1743)). Everything that draws or plays sound uses only the last.

| Situation | Camera |
| --- | --- |
| On foot | [`c_first_person_camera::update`](../../tu/blamlibxbox/first_person_camera.cpp#L214) |
| Most vehicles, and weapons that ask for it | [`c_following_camera::update`](../../tu/blamlibxbox/following_camera.cpp#L352) |
| Just died | [`c_dead_camera::update`](../../tu/blamlibxbox/dead_camera.cpp#L112), then [`c_orbiting_camera::update`](../../tu/blamlibxbox/orbiting_camera.cpp#L83) |
| No body left | The next living teammate |
| Film | Attached, orbiting or flying ([`c_observer_director::update`](../../tu/blamlibxbox/observer_director.cpp#L601)) |
| Cutscene | [`scripted_camera_set_internal`](../../tu/blamlibxbox/camera_scripting.cpp#L289) |

When the camera jumps, look first for a change of kind without blend time, or a wall that pulled it in ([`observer_update_collision`](../../tu/blamlibxbox/observer.cpp#L1692)).

## Where to look

| Question | Start at |
| --- | --- |
| Why did this shot go through, or stop? | [`collision_test_vector`](../../tu/blamlibxbox/collisions.cpp#L1936) |
| Why does a player get stuck or slide here? | [`c_character_physics_mode_ground_datum::build_composite_ground_plane`](../../tu/blamlibxbox/character_physics_mode_ground.cpp#L499) |
| Why did I die at this place? | [`scenario_kill_trigger_volumes_test_object`](../../tu/blamlibxbox/scenario_kill_trigger_volumes.cpp#L22) |
| Why do two things not touch each other? | [`havok_initialize_collision_filter`](../../tu/blamlibxbox/havok_collision_filter.cpp#L532) |
| Why does something vanish at the edge of the screen? | [`c_visibility_collection::object_try_and_add_to_collection`](../../tu/blamlibxbox/visibility_collection_objects.cpp#L160) |
| Why is a room missing behind a door? | [`portal_activation_door_portal_search_for_doors`](../../tu/blamlibxbox/visibility_portal_activation.cpp#L153) |
| Why did the aim stick, or not? | [`aim_assist_compute`](../../tu/blamlibxbox/aim_assist.cpp#L291) |
| Why did a tap on a button get lost? | [`player_control_latch_taps`](../../tu/blamlibxbox/player_control.cpp#L1994) |
| Why is the view shaking or tinted? | [`player_effect_start_response`](../../tu/blamlibxbox/player_effects.cpp#L294) |
| Why does the controller not vibrate? | [`rumble_calculate`](../../tu/blamlibxbox/player_rumble.cpp#L165) |
| Why does this hint show, or not? | [`player_training_update_player`](../../tu/blamlibxbox/player_training.cpp#L1217) |
| Is this object from the map or from Forge? | [`map_variant_can_create_scenario_object`](../../tu/blamlibxbox/scenario_map_variant.cpp#L454) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `havok_ray_cast` | Finds a free place for a body, in three steps |
| `physics_reconnect_time` | The time an object has been in or out of water |
| `unit.last_active_time` | About the time of death |
| `c_character_physics_mode_sentinel` | Any character moved by its animation |
| `c_editor_director` | Left over from an editor. Forge uses the ordinary camera |
| `cluster`, `portal`, `structure_bsp` | Room, opening, piece of the map |

## Left in the source

The directors for an editor and for testing are complete, but the release does not start them. The camera that stands still belongs to the testing one.

## Evidence limits

This comes from reading the source at this revision. Nothing was run or measured for it, and no map was opened. What a certain map contains, and the values of a certain weapon or vehicle, are data and not described. How the physics library works inside is only covered where its files are part of this source.
