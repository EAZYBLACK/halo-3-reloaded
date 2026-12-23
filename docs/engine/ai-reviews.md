# AI file reviews

One entry per file for the 66 AI files that no other page rates. [How the AI works](ai.md) shows how they fit together and [What every behavior does](ai-behaviors.md) lists the behaviors. [`actors.cpp`](gameplay-reviews.md), `ai.cpp`, `ai_script.cpp`, `behavior.cpp`, `cl_engine.cpp`, `objectives.cpp` and `squads.cpp` are rated in [the main reviews](gameplay-reviews.md).

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run.

## Senses and memory

### How an actor notices, scores and forgets others

**Understood** · [`actor_perception_update`](../../tu/ailibxbox/actor_perception.cpp#L2398)

Runs once per active actor from [`actor_update`](../../tu/ailibxbox/actors.cpp#L3882). It allows at most one sight check per tick, refreshes the present target every tick and the others in turn, fills the noticing meter, and moves each known object between unnoticed, seen, just lost and remembered. [`calculate_prop_class`](../../tu/ailibxbox/actor_perception.cpp#L1071) rates the threat. [`actor_perception_update_best_target`](../../tu/ailibxbox/actor_perception.cpp#L1650) picks the target with a separate score, mostly from distance and what the enemy is doing. Sight distances and angles come from character data.

### What a group and its members remember

**Understood** · [`prop_perceive`](../../tu/ailibxbox/props.cpp#L1623)

Noises, bumps, damage and tips from others call this to create or refresh a record. Records of ordinary things nearby are made by the group, and sight refreshes them elsewhere. The group's record, the actor's own record and the tracking record have separate lifetimes, and [`prop_track`](../../tu/ailibxbox/props.cpp#L1029) gives an actor about four tracking records. A record can therefore survive for the group after one actor has dropped it.

### How nearby actors become a group

**Understood** · [`clumps_update`](../../tu/ailibxbox/clump.cpp#L1494)

Called from [`ai_update`](../../tu/ailibxbox/ai.cpp#L2404). Membership follows distance to the group's centre, within 5 units (15 for giants) or by a score further out. [`clump_perception_update`](../../tu/ailibxbox/clump.cpp#L1296) keeps 20 objects within 50 units, or further if a member can see further, [`clump_can_berserk`](../../tu/ailibxbox/clump.cpp#L2119) limits who may rage, and [`clump_update_behavior_state`](../../tu/ailibxbox/clump.cpp#L1797) decides when the fight is over.

### Who hears a noise

**Understood** · [`handle_sound`](../../tu/ailibxbox/event_handling.cpp#L264)

Offers a sound to the maker's own group or to every group in range, 30 or 40 units beyond the group's radius. [`calculate_pas`](../../tu/ailibxbox/event_handling.cpp#L202) caches which map clusters can hear the source. [`actor_handle_bump`](../../tu/ailibxbox/event_handling.cpp#L341) treats contact as certain notice. Whether one actor reacts is decided later in [`actor_audibility_at_point`](../../tu/ailibxbox/actor_perception.cpp#L708).

### Short events that trigger special reactions

**Understood** · [`stimulus_register`](../../tu/ailibxbox/actor_stimulus.cpp#L174)

Holds five events per actor, replacing lower priorities when full. Damage, deaths, surprises and incoming danger register here and list entries test them in [`test_child_entry`](../../tu/ailibxbox/behavior.cpp#L7546). [`actor_stimuli_update`](../../tu/ailibxbox/actor_stimulus.cpp#L210) ages them at the end of the actor's tick, so a reaction that was not chosen in time is lost.

### Danger, and where character settings come from

**Understood** · [`actor_update_emotion`](../../tu/ailibxbox/character_definitions.cpp#L402)

Turns the threat score into a danger value that rises quickly and falls slowly. Only scores of 9 or more add danger. The rest of the file finds a character's settings block and falls back to its parent character. The values themselves are in map data.

## Choosing

### Idle activities and patrols

**Understood** · [`actor_activity_set`](../../tu/ailibxbox/activities.cpp#L166)

Stores the activity that a script, a starting place or its small team asks for, rejects unknown ones, and raises the activity event for a fifth of a second. That event opens the activity branch at the top of the root list. The file selects no behavior itself.

### Per-type settings and who leads

**Understood** · [`actor_is_leader`](../../tu/ailibxbox/actor_types.cpp#L33)

Holds the table of actor types and which type leads which. The leader test compares tasks, then checks the task's recorded leader. It reads the leader's squad for both sides, so the comparison of tasks always succeeds.

### Grenade planning, blind panic and kicking obstacles

**Understood** · [`behavior_plan_grenade_throw`](../../tu/ailibxbox/behavior_misc.cpp#L164)

Finds an arc for a requested throw and rejects one that would catch friends. [`behavior_try_to_throw_grenade`](../../tu/ailibxbox/behavior_misc.cpp#L216) finishes the throw later, from [`actor_combat_update`](../../tu/ailibxbox/actor_combat.cpp#L1521). [`behavior_blind_panic_activate`](../../tu/ailibxbox/behavior_misc.cpp#L277) tests eight directions, five units each, and prefers a clear one close to the way it already faces.

### Acts that several actors agree on

**Understood** · [`joint_post_invitation`](../../tu/ailibxbox/joint_behavior.cpp#L325)

An actor posts an invitation, friends accept in [`joint_accept`](../../tu/ailibxbox/joint_behavior.cpp#L397) and leave in [`joint_withdraw`](../../tu/ailibxbox/joint_behavior.cpp#L523). An actor holds four invitations and a group ten, and at most ten join one act. [`joint_state_update`](../../tu/ailibxbox/joint_behavior.cpp#L290), called through [`ai_update`](../../tu/ailibxbox/ai.cpp#L2404), decides about an act for named friends when everyone asked has answered or the deadline has passed: it starts if enough have joined and is dropped if not.

### Which style a task applies

**Understood** · [`actor_get_task_style`](../../tu/ailibxbox/styles.cpp#L21)

Returns the style set by the actor's command script, or else the squad's current style. Combat, perception and speech read it, and [`actor_update_emotion`](../../tu/ailibxbox/character_definitions.cpp#L402) shares its file with the lookups that use it to pick alternative settings. No style means the character's normal settings.

### Storage for trigger activations

**Understood** · [`ai_orders`](../../tu/ailibxbox/ai_orders.cpp#L7)

Contains only per-thread storage for triggers. Orders and tasks themselves are handled in [objectives](objectives.md). Nothing here makes a decision.

## Positions

### Which position an actor walks to

**Understood** · [`actor_select_firing_position_internal`](../../tu/ailibxbox/actor_firing_position.cpp#L2234)

Behaviors request a position for a purpose. Unreachable ones are dropped, evaluators from two tables score the rest, and the best 40 (10 when throttled) get line-of-sight tests. Repeated failure raises `isolation_level`, which starts the unstuck behavior. Scores depend on positions placed in the map.

### Temporary positions around objects

**Understood** · [`actor_dynamic_firing_positions_update`](../../tu/ailibxbox/actor_dynamic_firing_position.cpp#L703)

Called from [`actor_update`](../../tu/ailibxbox/actors.cpp#L3882). It builds sets of positions around cover objects and vehicles. [`firing_set_update`](../../tu/ailibxbox/actor_dynamic_firing_position.cpp#L228) checks that the object has not moved or tilted; if it has, the set is thrown away and a new one is made. They enter the same scoring as placed positions. The object's tag decides which points it offers.

### Preferred fighting distances

**Understood** · [`actor_get_weapon_range`](../../tu/ailibxbox/combat_range.cpp#L74)

Reads the ranges for the held weapon from character data. [`c_combat_range::place_actor`](../../tu/ailibxbox/combat_range.cpp#L228) then sets the distance this actor should keep, using its rank and where its leader stands and is going. [`pre_evaluator_attack`](../../tu/ailibxbox/actor_firing_position.cpp#L2602) scores positions against the result. Nothing is written to the actor.

### Corners worth hiding behind

**Understood** · [`runtime_cornering_get_info`](../../tu/ailibxbox/sector_analysis.cpp#L60)

Works out, from the edge of a walkable sector, where an actor would stand at a corner and which way it faces. Position scoring uses it for corner positions. [`runtime_cornering_get_entry`](../../tu/ailibxbox/sector_analysis.cpp#L288) gives movement and actions the exact approach. It changes no state, and positions away from an edge get nothing from it.

### From a zone reference to an area

**Understood** · [`zone_get_area`](../../tu/ailibxbox/Zone.cpp#L18)

A bounds-checked lookup in the scenario. Squad code uses it when it lists the areas a squad may use. A bad reference returns nothing and the area is skipped.

## Looking and fighting

### Where the head, body and gun point

**Understood** · [`actor_look_update`](../../tu/ailibxbox/actor_looking.cpp#L1047)

Called after movement. A burst in progress wins, then a strong distraction, the behavior's order, the direction of travel and an idle glance. [`actor_update_look_interest`](../../tu/ailibxbox/actor_looking.cpp#L519) scores things worth a glance. Turning limits come from the character and its animation state.

### When an actor shoots and throws

**Understood** · [`actor_combat_update`](../../tu/ailibxbox/actor_combat.cpp#L1521)

Moves through first-burst delay, burst and pause. Holds fire without a valid target, with friends near an explosive hit, or when the seat forbids it. [`actor_aim_projectile`](../../tu/ailibxbox/actor_combat.cpp#L1018), called by the weapon, bends the shot by up to 30 degrees. Burst lengths, error and lead are character data. Difficulty changes the waits before and between bursts, and how fast the actor moves to its second firing pattern.

## Moving on foot

### From a destination to control input

**Understood** · [`actor_move_update`](../../tu/ailibxbox/actor_moving.cpp#L1979)

[`actor_destination_update`](../../tu/ailibxbox/actor_moving.cpp#L1714) follows or rebuilds the path. This function then chooses the movement code for the body or vehicle, counts lack of progress, and declares the actor stuck after two seconds. The unit receives the result in [`actor_unit_control`](../../tu/ailibxbox/actors.cpp#L2412).

### Walking a path

**Understood** · [`actor_move_calculate_ground_movement`](../../tu/ailibxbox/actor_moving_ground.cpp#L400)

Turns the next path point into a throttle. It handles jumps and climbs at the points that need them, and slows for friends in the way and on short paths. [`actor_can_advance`](../../tu/ailibxbox/actor_moving_ground.cpp#L77) tells it when a point has been reached, so that it can go on to the next. Walking or running comes from the behavior.

### Sharing jumps and climbs

**Understood** · [`actor_hint_reserve`](../../tu/ailibxbox/actor_moving_hints.cpp#L57)

[`ai_hint_reserved`](../../tu/ailibxbox/actor_moving_hints.cpp#L21) tells the walking code, just before a climb, whether another member of the same group is using that hint, so two groups can still pick the same one. A failed climb over an object marks that object as failed for at least five seconds. The reserve function always returns false, so its result cannot tell a caller that it worked.

### Climbing and jumping on objects

**Understood** · [`actor_moving_handle_object_hint`](../../tu/ailibxbox/actor_moving_objects.cpp#L89)

Called by [`actor_move_calculate_ground_movement`](../../tu/ailibxbox/actor_moving_ground.cpp#L400) when an object in the way can be vaulted or hoisted onto. It needs a matching marker on the object and an animation on the body, lines the actor up and then requests the action. Without either one it reports nothing handled.

### Physical actions such as jumping, hoisting and berserking

**Understood** · [`c_ai_action::execute`](../../tu/ailibxbox/ai_actions.cpp#L686)

Scripts and dialogue queue gestures, and [`process_pending_ground_actions`](../../tu/ailibxbox/ai_actions.cpp#L836) plays them when the body is free. Jumps, climbs and actions at the end of a path are started directly by the movement code. The file also starts berserking, evading, stowing the weapon and reviving a body. An action can fail if the animation is missing.

### Walking on things that move

**Understood** · [`ai_refresh_reference_frames`](../../tu/ailibxbox/ai_reference_frame.cpp#L75)

Points can be stored relative to one of up to 150 moving objects, and [`ai_reference_frame_transform_point`](../../tu/ailibxbox/ai_reference_frame.cpp#L121) converts them to world positions. The list is rebuilt when a new part of the map loads, not every tick. Objects placed in the map add themselves when they appear and are taken out when deleted. Objects the map does not list are not in it.

## Finding a path

### Searching the walkable map

**Understood** · [`path_state_find`](../../tu/ailibxbox/path.cpp#L88)

Searches outward over sectors and links, lowest cost first, with 2,048 nodes at most. [`path_state_build_path`](../../tu/ailibxbox/path.cpp#L1284) keeps up to 40 raw steps, smooths them, avoids objects and returns four. If the goal was not reached it can still return the closest point found, so a path is no proof that the goal can be reached.

### Cutting corners off a path

**Understood** · [`path_smooth`](../../tu/ailibxbox/path_smoothing.cpp#L364)

Called by [`path_state_build_path`](../../tu/ailibxbox/path.cpp#L1284). It joins steps that a straight walkable line can cover. A step that needs a jump or climb, or a broken sector, ends the straight run and is kept.

### Going around objects

**Understood** · [`obstacles_find_avoidance_path`](../../tu/ailibxbox/path_obstacles.cpp#L554)

Takes the smoothed path, tests it against nearby objects and calls [`path_find`](../../tu/ailibxbox/path_obstacle_avoidance.cpp#L275) for a detour. It can also report one object to push past, kick or shoot. Giants, and actors told to ignore obstacles, skip it.

### The small search around obstacles

**Understood** · [`path_find`](../../tu/ailibxbox/path_obstacle_avoidance.cpp#L275)

Searches between the edges of discs that stand for objects, added in [`path_obstacle_avoidance_add_object_discs`](../../tu/ailibxbox/path_obstacle_avoidance.cpp#L401). It works on the local path only. The wider route is already fixed.

### Paths for flyers

**Understood** · [`path_3d_build_path`](../../tu/ailibxbox/path_flying.cpp#L413)

Called from [`actor_path_refresh`](../../tu/ailibxbox/actor_moving.cpp#L2742). It takes the straight line if that is clear. Otherwise it searches between the flight hints and firing positions of the area it is heading for. A flyer going to a free point, with something in the way and no firing position as its goal, gets no path.

### Which walkable spot belongs to a thing

**Understood** · [`object_get_pathfinding_location`](../../tu/ailibxbox/pathfinding_utilities.cpp#L322)

Finds the sector under an actor or object. A failed lookup means that no path can start or end there. [`actor_find_pathfinding_location`](../../tu/ailibxbox/pathfinding_utilities.cpp#L153) does the same for the actor itself.

### Whether a sector may be used

**Understood** · [`sector_broken`](../../tu/ailibxbox/sector.cpp#L119)

Checks whether the breakable surface under a sector still exists. The path search and smoothing skip a sector whose floor is gone. It reads that state and changes nothing.

### From a point to walkable ground

**Understood** · [`pathfinding_find_ground_sector`](../../tu/ailibxbox/sector_geometry.cpp#L338)

Finds the sector below a point and tests whether a straight walk is possible in [`pathfinding_test_vector`](../../tu/ailibxbox/sector_geometry.cpp#L159). Nearly all position and path code depends on it. It uses walkable data, which may differ from what the eye sees.

### Fast lookup of a sector

**Understood** · [`recursive_traverse_sector_bsp2d_node`](../../tu/ailibxbox/sector_surface_bsp.cpp#L54)

Walks the map's two-dimensional tree down to the sector under a point. Only [`collision_surface_get_sector`](../../tu/ailibxbox/sector_geometry.cpp#L262) and its neighbours call it. It has no side effects.

### Which objects carry walkable ground

**Understood** · [`find_pathfinding_objects`](../../tu/ailibxbox/sector_environment_objects.cpp#L54)

Lists the machines, crates and giants (such as Scarabs) placed in the map, 4,000 at most, and links each to its live object. [`ai_refresh_reference_frames`](../../tu/ailibxbox/ai_reference_frame.cpp#L75) uses the list to find moving ground. Objects that were not placed in the map are left out.

### References to hints and sectors

**Understood** · [`c_hint_ref::valid`](../../tu/ailibxbox/ai_sector_structures.cpp#L49)

Checks that a stored sector or hint still points into a loaded part of the map that has walkable data. Callers test it before they use the reference. It says nothing about whether the move is possible.

### Whether a jump or climb is possible

**Understood** · [`ai_hint_test_jump`](../../tu/ailibxbox/ai_hint_definitions.cpp#L337)

Works out whether a jump of the given strength can reach the far side, and refuses drops beyond the limit for that strength. [`build_path_links_for_sector`](../../tu/ailibxbox/path.cpp#L843) asks before it adds the link. [`ai_hint_find_hoist_marker`](../../tu/ailibxbox/ai_hint_definitions.cpp#L394) and [`ai_hint_find_vault_marker`](../../tu/ailibxbox/ai_hint_definitions.cpp#L646) find the exact place on an object.

### Locating scenario points

**Understood** · [`ai_scenario_find_cluster_index`](../../tu/ailibxbox/ai_scenario_definitions.cpp#L30)

Finds which map cluster a point belongs to by testing just off its surface. Position scoring, fleeing, searching, chasing and a short line-of-sight test use it for quick visibility checks between clusters. It makes no decisions.

## Vehicles

### Choosing, reserving and leaving seats

**Understood** · [`ai_vehicle_find_seat`](../../tu/ailibxbox/ai_vehicles.cpp#L556)

Rates seats within 30 units, holds one for an actor and handles its arrival and exit. [`actor_handle_vehicle_detach`](../../tu/ailibxbox/ai_vehicles.cpp#L344) restores the old squad within 10 units and remembers the seat for 15 seconds. Only an actor that a player ordered out is kept from that seat for 15 seconds. Behaviors decide when to use it. Preferences are fixed numbers for each kind of seat, adjusted for distance, leaders and heavy weapons.

### What friends know about each player

**Understood** · [`ai_player_update`](../../tu/ailibxbox/ai_player.cpp#L465)

Tracks up to four players from [`ai_update`](../../tu/ailibxbox/ai.cpp#L2404): whether an enemy is in view, the vehicle, and waiting for a lift. [`ai_player_update_vehicle_boarding`](../../tu/ailibxbox/ai_player.cpp#L201) tells an actor with a vehicle that a friendly player on foot nearby wants a lift, so that it can wait. Friendly vehicle behaviors read this state.

### Driving wheeled vehicles

**Understood** · [`actor_move_calculate_directional_ground_movement`](../../tu/ailibxbox/actor_moving_vehicle_directional_ground.cpp#L460)

Tests a fan of turns made by [`generate_turns`](../../tu/ailibxbox/actor_moving_vehicle_directional_ground.cpp#L70), scores each with [`test_turn`](../../tu/ailibxbox/actor_moving_vehicle_directional_ground.cpp#L191) and outputs steering and throttle. It may reverse out of a blocked spot. The vehicle's physics decide the result.

### Flying craft that must keep moving

**Understood** · [`actor_move_calculate_directional_flying_movement`](../../tu/ailibxbox/actor_moving_vehicle_directional_flying.cpp#L23)

Used for craft whose definition says they fly and cannot slide sideways. It always asks for forward throttle, turns harder as the target comes nearer or falls behind, and adds the wall avoidance. The last command is blended in, so changes are gradual.

### Hovering craft

**Understood** · [`actor_move_calculate_nondirectional_flying_movement`](../../tu/ailibxbox/actor_moving_vehicle_nondirectional_flying.cpp#L168)

Used for craft whose definition says they fly and can slide. Facing is separate from travel, so the craft can hold a place and shoot at one thing while it drifts toward another. It adds the same wall avoidance.

### Hovering ground vehicles

**Understood** · [`actor_move_calculate_nondirectional_ground_movement`](../../tu/ailibxbox/actor_moving_vehicle_nondirectional_ground.cpp#L73)

Used for ground vehicles that can slide sideways. It looks ahead along the current velocity to decide when a path point is reached, gives no throttle while airborne, and turns on the spot when it has nowhere to go.

### Moving a Scarab

**Understood** · [`actor_move_calculate_giant_scarab_movement`](../../tu/ailibxbox/actor_moving_giant_scarab.cpp#L110)

Steers a giant body along its path. It tests a wide strip ahead and shifts the line away from the side that is blocked. Object avoidance is skipped for giants, so only the walkable data keeps it clear.

### Keeping flyers off the walls

**Understood** · [`actor_moving_flying_vehicle_compute_avoidance`](../../tu/ailibxbox/actor_moving_flying_vehicle_obstacle_avoidance.cpp#L46)

Tests ahead of the craft and returns a push away from what it finds. The flying movement functions add it to their own direction. It only sees what lies within its test distance.

## Scripts

### What each script command does

**Understood** · [`cs_movement_perform`](../../tu/ailibxbox/ai_atoms.cpp#L755)

Defines 29 kinds of command with start and update functions, called from [`cs_command_update`](../../tu/ailibxbox/cl_engine.cpp#L636). Movement commands share this function and report success when the actor arrives. The kinds that start a behavior by number or a formation have no producer among the script commands in this source.

### Script functions that control actors

**Understood** · [`cs_go_to_nearest`](../../tu/ailibxbox/ai_atom_scripting.cpp#L511)

Mission script commands call this file to teleport, aim, animate and play sounds, or to ask what an actor is doing. [`cs_running_atom_internal`](../../tu/ailibxbox/ai_atom_scripting.cpp#L491) answers that question. Most only queue work, so the effect comes in a later actor update.

### Story lines

**Understood** · [`mission_dialogue_play_line`](../../tu/ailibxbox/ai_mission_dialogue.cpp#L63)

Finds a named line, picks the variant for the speaker's voice, plays it on that actor and returns its length. It does not use the chatter queue. A speaker without a matching variant stays silent and the call reports failure.

## Speech

### Picking a line for an event

**Understood** · [`ai_dialogue_event_internal`](../../tu/ailibxbox/ai_dialogue.cpp#L606)

Matches an event to patterns, finds a speaker within 15 units, weighs options by distance to the player and picks at random among those with at least 60% of the best score. Started lines can trigger replies and can tell listeners about an enemy. Patterns are map data.

### One voice at a time

**Understood** · [`ai_dialogue_queue_update`](../../tu/ailibxbox/ai_dialogue_queue.cpp#L338)

Friends of the players share one queue and everyone else shares the other. [`queue_add_record`](../../tu/ailibxbox/ai_dialogue_queue.cpp#L453) pushes overlapping lines back and drops those that would wait too long. [`dialogue_still_desirable`](../../tu/ailibxbox/ai_dialogue_queue.cpp#L261) drops a line whose moment has passed. A PC addition here sends campaign speech to co-op clients.

### Stopping a group from repeating itself

**Understood** · [`clump_dialogue_event_allowed`](../../tu/ailibxbox/prop_dialogue.cpp#L140)

Keeps a group's calls about its enemies in order. Most kinds of call are allowed only from certain earlier states, so a group does not start again from the beginning in the middle of a fight. [`clump_update_behavior_state`](../../tu/ailibxbox/clump.cpp#L1797) and its neighbours ask before raising a line. It only blocks or allows speech.

## Characters with their own rules

### One unused rage trigger

**Understood** · [`charge_when_cornered_impulse`](../../tu/ailibxbox/actor_type_elite.cpp#L7)

The whole file is one entry, slot 92, which makes a cornered actor go berserk. No list contains it, so it never runs. Everything else about Elites comes from shared code and character data.

### A fear scene that never starts

**Understood** · [`behavior_scared_by_leader_get_desire`](../../tu/ailibxbox/actor_type_grunt.cpp#L219)

Contains a full scene in which a Grunt is frightened by an Elite. The test returns 0, so the idle list can never choose it. Grunt panic comes from [the task break](ai.md#why-they-panic-when-the-leader-dies).

### Drones that rush out together

**Understood** · [`behavior_bugger_group_uncover_get_desire`](../../tu/ailibxbox/actor_type_bugger.cpp#L37)

Starts when more than 60% of a group's drones have just lost the target, using a timer shared by the group. No list contains slot 140. Perching and flying about are in `behavior.cpp`.

### Combat forms that burst or rage

**Understood** · [`behavior_flood_eject_parasite_get_desire`](../../tu/ailibxbox/actor_type_flood.cpp#L38)

A form with both attacking limbs gone bursts, and [`actor_type_flood_handle_eject_parasite`](../../tu/ailibxbox/actor_type_flood.cpp#L88) adds the parasite to a swarm within five units or makes a new one. [`combatform_berserk_control_get_impulse`](../../tu/ailibxbox/actor_type_flood.cpp#L157) controls rage and walking.

### Pure forms changing shape

**Understood** · [`actor_morph_impl`](../../tu/ailibxbox/actor_type_pureform.cpp#L137)

Requests the change as an action on the body, using the character that the settings name for that form. [`actor_allowed_to_morph`](../../tu/ailibxbox/actor_type_pureform.cpp#L244) and flags on the task can forbid it. Friends can copy a change, and [`squad_handle_morph_redistribution`](../../tu/ailibxbox/actor_type_pureform.cpp#L451) plans the mix for a squad.

### The stalker form

**Understood** · [`behavior_stealth_stalk_perform`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L641)

Creeps at 3 to 10 units. After three seconds without a way forward it plans to become a tank, or the ranged form if the target is far away, if the style allows. Heavy damage from a player plans a change by distance. The style test uses slot 166, which has no behavior.

### The tank form

**Understood** · [`tank_morph_perform`](../../tu/ailibxbox/actor_type_flood_tank.cpp#L83)

Walks when near and runs when far. A player who keeps hurting it from out of reach makes it change to the ranged form on the spot, in [`pureform_tank_distance_damage_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_tank.cpp#L177). Changes planned elsewhere wait for a suitable place.

### The ranged form

**Understood** · [`ranged_turtle_activate`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L295)

Curls up for 5 to 9 seconds when hurt and makes others of its form within five units do the same. An enemy that comes close makes it change through [`pureform_ranged_proximity_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L148).

### The Guardian's dash

**Understood** · [`behavior_surge_perform`](../../tu/ailibxbox/actor_type_guardian.cpp#L200)

Dashes to a place at least 5 units from itself and 3 from the target. Closeness, isolation or an oncoming vehicle can start it. [`guardian_check_surge_timer`](../../tu/ailibxbox/actor_type_guardian.cpp#L42) limits the first and the last, but not isolation. It replaces the normal dive.

### Which weapon an Enforcer uses

**Understood** · [`sentinel_enforcer_weapon_control_get_impulse`](../../tu/ailibxbox/actor_type_sentinel.cpp#L65)

Chooses by distance, by whether the target is a vehicle and by how many enemies stand together. It only sets the wanted weapon. Two of the three cases read the same weapon slot, which was not checked against the Xbox code.

### The Scarab's own fight

**Understood** · [`behavior_scarab_fight_perform`](../../tu/ailibxbox/actor_type_scarab.cpp#L503)

Keeps 14 to 30 units from the target and fires at the last seen place for up to 7 seconds. It then searches for 40 seconds and pauses for 15 by default. Combat starts only after it has seen an enemy in a vehicle.

## Swarms and scenery

### What a swarm decides

**Understood** · [`infect_get_impulse`](../../tu/ailibxbox/swarm_behavior.cpp#L246)

Chooses between scattering, circling for a bigger ally and attacking, and sends one form to a usable body. Sending stops above 25 active actors or when a script forbids it. The swarm has one decision for all its bodies.

### How each body in a swarm moves

**Understood** · [`swarm_creature_update`](../../tu/ailibxbox/swarms.cpp#L1533)

Runs every creature through milling, attacking, circling, clinging, infecting, scattering or a scripted move. A body stuck for two seconds is destroyed. [`swarm_place`](../../tu/ailibxbox/swarms.cpp#L1031) creates ten by default. Damage to a target comes from the creature's own settings, with a separate value against shields.

### Birds and distant craft

**Understood** · [`flock_update`](../../tu/ailibxbox/ai_flocks.cpp#L830)

Spawns, moves and removes scenery creatures that steer by their neighbours. Each creature is deleted after three seconds of being inactive. The flock itself goes only when it is empty and has stopped spawning. It also runs on co-op clients that predict, so two machines need not show the same birds.
