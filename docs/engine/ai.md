# How the AI works

This page follows one enemy from what it senses to what it does, across the 73 files in `tu/ailibxbox/`. Look up a single behavior in [What every behavior does](ai-behaviors.md). Four areas have their own detailed pages: [how one behavior wins](behaviors.md), [spawning and activation](encounters.md), [mission tasks](objectives.md) and [co-op control slots](actor-controls.md).

An **actor** is the brain. It drives a body, or a whole swarm of them. A **prop** is anything an actor can know about: a player, another actor, a body. Distances are world units.

## The short version

1. Nearby actors on one side form a **clump** and share what they know.
2. Each actor scores every enemy it knows twice. A threat score from 0 to 13 sets how alarmed it is, its **combat level** from 0 to 9. A separate score picks who it attacks.
3. It walks a fixed list from top to bottom: scripts, then panic and retreat, then vehicles, then fighting, then the aftermath, then idling. The first entry that applies usually wins.
4. The winner picks a firing position or a point. Separate code finds the path, turns the head, aims and pulls the trigger.
5. Mission tasks and styles limit all of this. They can forbid fighting, searching or whole families of behavior.

## One tick

[`ai_update`](../../tu/ailibxbox/ai.cpp#L2411) runs players, global upkeep, squads, tasks, clumps, shared acts, swarm spawners, actors, speech and flocks, in that order. For each active actor [`actor_update`](../../tu/ailibxbox/actors.cpp#L3887) then runs:

| Step | Main function |
| --- | --- |
| Take a share of the slow work | [`actor_get_timeslices`](../../tu/ailibxbox/actors.cpp#L909) |
| Sense, remember, pick a target | [`actor_perception_update`](../../tu/ailibxbox/actor_perception.cpp#L2400), [`actor_situation_update`](../../tu/ailibxbox/actor_perception.cpp#L1652) |
| Update danger | [`actor_emotion_update`](../../tu/ailibxbox/character_definitions.cpp#L402) |
| Run the script, check invitations | [`cs_actor_update`](../../tu/ailibxbox/cl_engine.cpp#L759), [`actor_invitations_update`](../../tu/ailibxbox/joint_behavior.cpp#L72) |
| Choose a behavior | [`action_selection`](../../tu/ailibxbox/behavior.cpp#L10703) |
| Move | [`actor_destination_update`](../../tu/ailibxbox/actor_moving.cpp#L1716), [`actor_move_update`](../../tu/ailibxbox/actor_moving.cpp#L1981) |
| Look, then shoot | [`actor_look_update`](../../tu/ailibxbox/actor_looking.cpp#L1059), [`actor_combat_update`](../../tu/ailibxbox/actor_combat.cpp#L1539) |
| Clear this tick's events | [`actor_stimuli_update`](../../tu/ailibxbox/actor_stimulus.cpp#L215) |

Slow work is rationed. Ten actors per tick get a full sight check, or five when a script throttles the AI, and each checks one prop. One actor per tick may search for a new path and one may check the enemies it is tracking, and each actor waits at least half a second between turns. With many enemies awake, each one notices and moves later.

## What an actor knows

Knowledge sits in three layers. The group's record says where something was last known to be. The actor's own record says whether it can see or hear it. A tracking record, held for about four enemies per actor, says how long it has been lost.

- **Group.** [`clumps_update`](../../tu/ailibxbox/clump.cpp#L1498) joins actors within about 5 units (15 for giants). [`clump_perception_update`](../../tu/ailibxbox/clump.cpp#L1300) keeps the best 20 things within 50 units, or further if a member can see further. When one member notices an enemy, the others can start from the shared record.
- **Sight.** [`prop_status_refresh`](../../tu/ailibxbox/actor_perception.cpp#L1873) tests distance, angle, camouflage and cover. A partial view fills a meter in [`get_awareness_delta`](../../tu/ailibxbox/actor_perception.cpp#L1188), and the actor reacts when it is full. The meter is why an enemy can look straight at a player for a moment before reacting.
- **Sound.** [`handle_sound`](../../tu/ailibxbox/event_handling.cpp#L267) offers a noise to groups within 30 units, or 40 for the louder kinds. It follows the map's connected spaces through [`calculate_pas`](../../tu/ailibxbox/event_handling.cpp#L205). Being bumped goes through [`actor_handle_bump`](../../tu/ailibxbox/event_handling.cpp#L344).
- **Memory.** A lost enemy counts as "just lost" for a third of a second and is then remembered for about 30 seconds.
- **Attention.** [`calculate_awareness`](../../tu/ailibxbox/actor_perception.cpp#L1274) measures how closely an enemy is watching this actor. It rises at once and fades slowly. Surprise attacks and flanking need it low. Taking cover from something frightening needs it high.
- **Events.** [`stimulus_register`](../../tu/ailibxbox/actor_stimulus.cpp#L179) holds up to five short events, such as "leader killed" or "shield gone". Several behaviors exist only to answer one of them.

## The threat ladder

[`calculate_prop_class`](../../tu/ailibxbox/actor_perception.cpp#L1073) gives every known enemy one number.

| Score | Meaning | Combat level |
| ---: | --- | ---: |
| 0 | Nothing, or not noticed | 1 |
| 1 | Known but inactive | 1 |
| 2 | Busy with someone else, and this actor is off guard | 1 |
| 3 | Lost, given up | 2 |
| 4–5 | Lost | 3–4 |
| 6 | Lost less than a second ago | 6 |
| 7 | Seen, beyond 12 | 7 |
| 8 | Seen, within 12 | 8 |
| 9 | Aiming roughly this way | 8 |
| 10–11 | Shooting, and aiming roughly or directly at it | 9 |
| 12 | Within 2 | 9 |
| 13 | Has just hurt it | 9 |

[`actor_combat_status_update`](../../tu/ailibxbox/actor_perception.cpp#L1723) sets the combat level to the highest of three things: its highest threat score, the state of its group and any danger zone it stands in. The level rises at once. After a fight it waits at 2 for 15 seconds before it returns to 1, unless the task or style keeps it higher. The level is the main gate on behaviors: a search needs 2 or more, the normal gunfight 3 or more, and a surprise attack 7 or more.

Danger is separate. Only scores of 9 and above create it, by amounts set in the game's shared AI data. [`actor_emotion_update`](../../tu/ailibxbox/character_definitions.cpp#L402) closes half the gap every quarter of a second when it rises and every second when it falls. Cover, crouching and retreat compare it with limits in the character's data.

## Who it attacks

The target is not simply the biggest threat. [`actor_compute_prop_salience`](../../tu/ailibxbox/actor_perception.cpp#L404) adds up points for each enemy it may attack, and [`actor_situation_update`](../../tu/ailibxbox/actor_perception.cpp#L1652) takes the highest.

| Points up to | For |
| ---: | --- |
| 8 | Being close |
| 8 | Being marked as preferred by a script. In a vehicle, being where a crew mate is facing |
| 7 | What the enemy is doing: full points if it has just hurt or bumped this actor, less for shooting, less again for being in view, least for being lost |
| 4 | Being in reach, for an actor with no gun |
| 2 | Being the current target already |
| 2 | Being scarier than this actor |

So a shot can turn an enemy around, but a closer player can still win. A small bonus for the current target stops it from switching back and forth.

## How it chooses

The root list in [`behavior_root_children`](../../tu/ailibxbox/behavior.cpp#L16227) runs in this order for most characters:

1. Activities and scripts.
2. Stunned, camouflage, riding with a friendly player.
3. Going berserk: shield gone, last one left, abandoned by followers, stuck with a grenade.
4. Panic when stuck, diving from danger, and getting unstuck.
5. Broken, because its leader died.
6. Retreat, for seven different reasons.
7. Getting out of, into or under control of a vehicle.
8. **Combat.** Inside it: equipment, boarding, anti-vehicle grenades, cover, and only then fighting.
9. Stepping aside, the aftermath, standing alert, idling.

Inside the fighting list, flanking, grenades, surprise and melee all come before the normal gunfight. The order never changes with the difficulty. What changes is a few numbers: how often and how soon grenades are thrown, how soon one melee follows another, how readily a vehicle rams, how long bursts and charges are. Other chances come from the character's data and are the same on every difficulty.

A running choice is interrupted only by an entry above it. That is why an enemy commits to what it is doing, and why a dive can break into a retreat, a vehicle action or a fight, but not into a script or going berserk.

Three filters can remove entries before they are tested: conditions in the entry itself (on foot, berserk, combat level), the style from the character, squad or script, and flags on the mission task. [`style_flags_inhibit_behaviors`](../../tu/ailibxbox/squads.cpp#L204) lets a task switch off cover, retreat, vehicles, grenades, berserking or equipment as whole families.

## Where it stands

Designers place firing positions in the map. [`actor_dynamic_firing_positions_update`](../../tu/ailibxbox/actor_dynamic_firing_position.cpp#L705) adds temporary ones around objects used as cover. [`actor_select_firing_position_internal`](../../tu/ailibxbox/actor_firing_position.cpp#L2316) then:

1. Drops positions it cannot walk to within the search distance.
2. Scores the rest with small functions chosen by purpose: attack, hide, guard, search, panic and others. [`pre_evaluator_attack`](../../tu/ailibxbox/actor_firing_position.cpp#L2684) scores distance to the enemy and weapon range, for example.
3. Sorts them and runs the costly line-of-sight tests on the best 40, or 10 when throttled.

A character that finds nothing reachable, several searches in a row, counts as isolated. "Cure isolation" then tries to walk, jump or finally move it back.

## How it gets there

[`path_state_build_path`](../../tu/ailibxbox/path.cpp#L1285) searches the walkable map (at most 2,048 steps), straightens the result with [`path_smooth`](../../tu/ailibxbox/path_smoothing.cpp#L370), bends it around objects with [`path_avoid_obstacles`](../../tu/ailibxbox/path_obstacles.cpp#L555) and keeps the next four points. Flyers use [`path_3d_build_path`](../../tu/ailibxbox/path_flying.cpp#L414), which flies straight if it can and otherwise hops between points placed in the map. Jumps, hoists and vaults come from hints in the map that [`ai_hint_test_jump`](../../tu/ailibxbox/ai_hint_definitions.cpp#L339) and its neighbours check.

[`actor_move_calculate_ground_movement`](../../tu/ailibxbox/actor_moving_ground.cpp#L403) turns the path into stick input for actors on foot. Vehicles use one of four others, by how the vehicle steers. An actor that makes no progress for two seconds counts as stuck.

## Looking and shooting

[`actor_look_update`](../../tu/ailibxbox/actor_looking.cpp#L1059) takes the first that applies: aim while firing, a strong distraction, the order from the behavior, the direction of travel, an idle glance.

[`actor_combat_update`](../../tu/ailibxbox/actor_combat.cpp#L1539) is a small cycle: wait before the first burst, fire a burst, pause, repeat. The burst length, pause, error and lead come from the character's data for that weapon. [`actor_aim_projectile`](../../tu/ailibxbox/actor_combat.cpp#L1023) corrects the shot as it leaves the gun, by at most 30 degrees. With an explosive weapon, [`actor_combat_check_collateral_damage`](../../tu/ailibxbox/actor_combat.cpp#L385) holds fire if a friend is near the target.

A grenade starts as a request from a behavior. [`behavior_plan_grenade_throw`](../../tu/ailibxbox/behavior_misc.cpp#L153) finds an arc and [`actor_aim_grenade`](../../tu/ailibxbox/actor_combat.cpp#L1136) aims the release. The two can be a moment apart, so a throw can be cancelled.

## Groups

| Group | Made by | What it decides |
| --- | --- | --- |
| Clump | Distance, changes as actors move | Shared knowledge, who may go berserk, whether the fight is over |
| Squad | The map | Style, task, spawning |
| Task | The mission | Where to be, whether fighting or searching is allowed, when it is finished |
| Shared act | An invitation from one actor | Surprise, huddle, search together, leave cover together, flip a vehicle |

A shared act is an open invitation. [`joint_post_invitation`](../../tu/ailibxbox/joint_behavior.cpp#L325) posts it, friends accept with [`joint_accept`](../../tu/ailibxbox/joint_behavior.cpp#L397), and up to ten can take part.

## Why they panic when the leader dies

A behavior called "leader dead retreat" (88) exists, but nothing reaches it. The panic comes from the mission task.

1. An actor dies and its task checks whether a leader is left, in [`objective_update_leadership`](../../tu/ailibxbox/objectives.cpp#L1400).
2. If not, and the one who died was the leader, [`objective_task_break`](../../tu/ailibxbox/objectives.cpp#L1542) marks **every actor on that task** as broken.
3. [`objective_task_break_nearby`](../../tu/ailibxbox/objectives.cpp#L1567) does the same to friendly tasks within 10 units that have no leader of their own and lower ranks.
4. A broken actor stows its weapon and picks one of: huddle, run at the enemy with lit grenades, go berserk, flee, scatter.
5. [`actor_broken_update`](../../tu/ailibxbox/actors.cpp#L1582) ends it once the task has recovered and no enemy is aiming at the actor. Running out of time while fleeing also ends it.

So the panic depends on how the mission groups squads into tasks. Squads near a dead leader that belong to a task with its own leader stay calm. The reverse case also exists: a leader whose last follower dies may charge.

## Vehicles

An actor decides to want a vehicle first and walks there later. [`ai_unit_get_seat_score`](../../tu/ailibxbox/ai_vehicles.cpp#L1168) rates seats within 30 units, [`ai_vehicle_reserve_seat`](../../tu/ailibxbox/ai_vehicles.cpp#L605) holds one, and behavior 102 gets in. Leaving a vehicle puts the actor back in its old squad if that is within 10 units. Only an actor that a player ordered out is kept from the same seat for 15 seconds.

## Players and friends

[`ai_player_state_update`](../../tu/ailibxbox/ai_player.cpp#L467) keeps the AI's view of each player: whether an enemy is in view, which vehicle it uses, whether it wants a lift. Friends notice when they stand in a player's line of fire, for a second and a half, through [`actor_player_update_combat_movement`](../../tu/ailibxbox/actor_moving.cpp#L1892). Enemies never get this.

## Scripted scenes

A mission attaches a **command script** with [`cs_attach_command_script`](../../tu/ailibxbox/cl_engine.cpp#L526). The script issues commands such as "go to", "shoot at" or "say this line", and [`cs_actor_execute_command_script`](../../tu/ailibxbox/cl_engine.cpp#L840) runs up to three at once, or one for a swarm. There are 29 kinds, defined in [`g_atom_behavior`](../../tu/ailibxbox/ai_atoms.cpp#L1375) and its neighbours. Scripts sit second in the root list, above every survival behavior. A script can also ask to be stopped when the actor is hurt or alarmed.

[`cs_cast`](../../tu/ailibxbox/cl_engine.cpp#L1179) picks actors for the roles of a scene. The mission's spoken lines go through [`mission_dialogue_play_line`](../../tu/ailibxbox/ai_mission_dialogue.cpp#L55).

Two of the 29 kinds start a behavior by number and start a formation. None of the script commands in this source creates either one.

## Speech

[`ai_dialogue_event_internal`](../../tu/ailibxbox/ai_dialogue.cpp#L611) receives an event such as "saw an enemy", finds the matching patterns, and picks at random among the best options. [`dialogue_find_speaker`](../../tu/ailibxbox/ai_dialogue.cpp#L749) looks for a speaker within 15 units. The players' side has one queue and everyone else has another. [`queue_add_record`](../../tu/ailibxbox/ai_dialogue_queue.cpp#L429) spaces lines out in time and drops one that would wait too long, which is why enemies rarely talk over each other. Speech can change behavior: [`ai_dialogue_notify`](../../tu/ailibxbox/ai_dialogue.cpp#L2566) can tell listeners about an enemy.

## Swarms and flocks

A swarm of infection forms has one brain. [`infect_get_impulse`](../../tu/ailibxbox/swarm_behavior.cpp#L247) sends a single form to raise a body. [`swarm_creature_update`](../../tu/ailibxbox/swarms.cpp#L1536) moves each body and [`swarm_movement_update`](../../tu/ailibxbox/swarms.cpp#L1353) destroys one that stays stuck for two seconds.

Flocks, the birds and distant craft, are scenery with no brain. [`flock_update`](../../tu/ailibxbox/ai_flocks.cpp#L831) also runs on a co-op client that predicts, where the main AI does not.

## What differs by enemy

Everyone shares the lists above. These files add the exceptions:

| Enemy | What is special | Where |
| --- | --- | --- |
| Grunt | Fear of the leader is written but switched off. Deploys turrets | [`behavior_scared_by_leader_get_desire`](../../tu/ailibxbox/actor_type_grunt.cpp#L221) |
| Jackal | Marches in formation | [`behavior_formation_get_desire`](../../tu/ailibxbox/behavior.cpp#L1037) |
| Drone | Perches and flies about | [`behavior_perch_get_desire`](../../tu/ailibxbox/behavior.cpp#L5937) |
| Combat form | Never guards after losing sight, bursts when both arms are gone | [`behavior_flood_eject_parasite_get_desire`](../../tu/ailibxbox/actor_type_flood.cpp#L35) |
| Pure forms | Plan a change of form, then carry it out | [`actor_morph_impl`](../../tu/ailibxbox/actor_type_pureform.cpp#L139) |
| Sentinel | Grapples vehicles, swaps between three weapons | [`sentinel_enforcer_weapon_control_get_impulse`](../../tu/ailibxbox/actor_type_sentinel.cpp#L73) |
| Guardian | Dashes away when an enemy is close, when cut off or when a vehicle comes at it | [`behavior_surge_perform`](../../tu/ailibxbox/actor_type_guardian.cpp#L199) |
| Scarab | Its own lists, keeps 14–30 away | [`behavior_scarab_fight_perform`](../../tu/ailibxbox/actor_type_scarab.cpp#L488) |

Elites, Brutes, Hunters and Marines have almost no code of their own. They differ through data: chances, limits, weapons and styles.

## Where to look

| Question | Start at |
| --- | --- |
| Why did it not notice the player? | [`actor_visibility_at_point`](../../tu/ailibxbox/actor_perception.cpp#L224), [`get_awareness_delta`](../../tu/ailibxbox/actor_perception.cpp#L1188) |
| Why did it pick that target? | [`actor_compute_prop_salience`](../../tu/ailibxbox/actor_perception.cpp#L404) |
| Why is it doing that? | The slot number in [the catalogue](ai-behaviors.md), then its trigger |
| Why will it not fight, search or retreat? | [`generate_style_vector`](../../tu/ailibxbox/behavior.cpp#L7756), [`squad_update_style`](../../tu/ailibxbox/squads.cpp#L1075), the task flags |
| Why did it stand there? | [`firing_position_pre_evaluate`](../../tu/ailibxbox/actor_firing_position.cpp#L1062) |
| Why is it stuck? | [`actor_path_refresh`](../../tu/ailibxbox/actor_moving.cpp#L2744), `isolation_count`, [`path_state_find`](../../tu/ailibxbox/path.cpp#L88) |
| Why does it not shoot? | [`actor_start_burst`](../../tu/ailibxbox/actor_combat.cpp#L879), [`actor_combat_check_collateral_damage`](../../tu/ailibxbox/actor_combat.cpp#L385) |
| Why did it stay silent? | [`dialogue_unit_can_vocalize`](../../tu/ailibxbox/ai_dialogue.cpp#L1950), [`dialogue_still_desirable`](../../tu/ailibxbox/ai_dialogue_queue.cpp#L236) |

## Oddities of the original game

These look like mistakes, but the console game does exactly the same, so they belong to Halo 3 and not to this port. They were compared by reading the code, not in play.

- Nine behaviors have [no route to them](ai-behaviors.md#present-but-unreachable). The lists of the console game leave them out too. Slot 193 is in the lists but its test always returns 0.
- [`actor_is_leader`](../../tu/ailibxbox/actor_types.cpp#L57) reads the leader's squad twice, where one read of each actor's squad would be expected.
- [`actor_hint_reserve`](../../tu/ailibxbox/actor_moving_hints.cpp#L57) always returns false.
- [`sentinel_enforcer_weapon_control_get_impulse`](../../tu/ailibxbox/actor_type_sentinel.cpp#L73) reads weapon slot 1 for both its second and third weapon.
- Stimulus 9 starts behavior 3, but nothing produces it. Both are empty placeholders.

## Evidence limits

All of this comes from reading the source at this revision. Numbers marked as defaults or chances live in map data that was not opened. The lists use the PC branch. No live match was run for this page, and only the parts named in the [review ratings](gameplay-reviews.md) have a repeatable check.
