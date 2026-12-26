# What every behavior does

Look up a slot number from a log or a debugger here. [How the AI works](ai.md) explains the levels and terms. [Actor behavior selection](behaviors.md) explains how one entry wins.

"Hands over to" marks an impulse. It only nominates another slot, and the nominee must pass its own checks. **Level** is the actor's combat level from 0 to 9. Distances are world units. "By chance" uses the character's own numbers, so the source alone cannot say how often. On Tough Luck the chances for 19, 27, 36, 42, 70 and 80 become certain, and 27 and 28 skip their waiting time. On Catch the grenade throws 31, 50 and 83 become certain, and 30 becomes one in two per tick.

Descriptions come from the source at this revision. The "Who can" column is decoded from the header bits of each slot.

## Top of the tree

The root is checked from top to bottom every tick. A running branch can only be replaced by an entry above it.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 188 | activity | Has an activity (stimulus 12). [`behavior_activity_get_desire`](../../tu/ailibxbox/behavior.cpp#L7152) | Opens the activity branch | Any |
| 4 | obey | A command script or activity script is attached. [`behavior_obey_get_desire`](../../tu/ailibxbox/behavior.cpp#L1087) | Runs the script through [`behavior_obey_decide`](../../tu/ailibxbox/behavior.cpp#L996); see [scripts](ai.md#scripted-scenes) | Any |
| 194 | stunned | Hit hard enough to be stunned. [`behavior_stunned_get_desire`](../../tu/ailibxbox/behavior.cpp#L1321) | Staggers until the timer ends | On foot |
| 35 | stalker camo control | Always checked. [`stalker_camo_control_get_impulse`](../../tu/ailibxbox/behavior.cpp#L8753) | Switches camouflage on in combat while the shield holds, off otherwise | Any |
| 103 | vehicle enter friendly | A friendly player sits in a vehicle within 10 (20 for its own squad's vehicle). [`vehicle_enter_friendly_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12221) | Decides to ride along. Side effect only | Level 1–9; on foot; not while berserk |
| 18 | kamikaze | Handed over by 19. [`kamikaze_behavior`](../../tu/ailibxbox/behavior.cpp#L16650) | Lights its grenades, runs at the enemy and detonates within 1.5 | On foot |
| 42 | shield depleted berserk | Shield just broke, threat 7 or more, chance grows as the enemy gets nearer, and the group allows it. [`shield_depleted_berserk_get_impulse`](../../tu/ailibxbox/behavior.cpp#L11982) | Goes berserk | On foot |
| 43 | last man berserk | A friend of its type died and none is left in the group. [`last_man_berserk_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12197) | Goes berserk | On foot |
| 36 | leader abandoned berserk | A leader whose last follower was just killed, by chance. [`leader_abandoned_charge_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2232) | Hands over to 27 | On foot |
| 44 | stuck with grenade berserk | Stuck with a grenade. [`stuck_with_grenade_berserk_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12016) | Goes berserk | On foot |
| 12 | blind panic | Stuck with a grenade (stimulus 7), or carrying enough needles to explode (stimulus 8). [`behavior_blind_panic_get_desire`](../../tu/ailibxbox/behavior_misc.cpp#L72) | Runs in the clearest of 8 directions | Any |
| 71 | dive | A grenade, vehicle, suicide runner or lock-on is about to hit. [`dive_get_impulse`](../../tu/ailibxbox/behavior.cpp#L10517) | Dives away, may then retreat (82) | Level 1–9; on foot; not while berserk |
| 195 | cure isolation | Cut off from its positions for more than 5 tests. [`behavior_cure_isolation_get_desire`](../../tu/ailibxbox/behavior.cpp#L6978) | Tries, in order: go to a visible enemy, use its vehicle, wander, jump, then be moved by the game | Level 1–9; on foot or driving |
| 8 | smash obstacle | The path is blocked by an object marked for kicking, and the actor is walking straight at it. [`smash_obstacle_get_impulse`](../../tu/ailibxbox/behavior_misc.cpp#L334) | Plays a kick to the left, right or ahead and ignores the object | Level 3–9; on foot |
| 3 | null discrete | Stimulus 9, or as a filler. [`behavior_null_get_desire`](../../tu/ailibxbox/behavior.cpp#L16213) | Does nothing for one selection | Any |
| 15 | broken | The task was "broken" (see [leaders](ai.md#why-they-panic-when-the-leader-dies)). [`behavior_broken_get_desire`](../../tu/ailibxbox/behavior.cpp#L16248) | Stows the weapon, opens the panic branch | On foot; only while panicking |
| 82 | retreat | Never by itself; handed over by 71 and 86–94. [`behavior_retreat_get_desire`](../../tu/ailibxbox/behavior.cpp#L16347) | Opens the retreat branch | Level 2–9 |
| 93 | surprise retreat | Surprised by an enemy. [`surprise_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4480) | Hands over to 82 | On foot |
| 89 | peer dead retreat | A friend of its type died within 8, by chance, more likely if another died in the last 2 s. [`peer_dead_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4495) | Hands over to 82 | On foot |
| 94 | overheated weapon retreat | The weapon overheated. [`overheated_weapon_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1341) | Hands over to 82 | Level 7–9; on foot |
| 86 | low shield retreat | Shield at or below the retreat limit. [`impulse_low_shield_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1330) | Hands over to 82 | Level 4–9; on foot or driving |
| 87 | scary target retreat | A much scarier enemy is watching it. [`impulse_scary_target_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7839) | Hands over to 82 | Level 4–9; on foot or driving |
| 90 | danger retreat | Danger above the retreat limit. [`impulse_danger_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1350) | Hands over to 82 | Level 4–9; on foot or driving |
| 91 | proximity retreat | An enemy in sight is inside the retreat distance. [`impulse_proximity_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1366) | Hands over to 82 | Level 4–9; on foot or driving |
| 119 | danger vehicle exit | A grenade is on the vehicle, or a driverless wreck is about to explode. [`danger_vehicle_exit_get_impulse`](../../tu/ailibxbox/behavior.cpp#L8561) | Jumps out | Level 1–9; driving or riding |
| 118 | vehicle exit | Its seat is no longer wanted, its turret cannot face the enemy, or a player needs a driver. [`vehicle_exit_get_impulse`](../../tu/ailibxbox/behavior.cpp#L8403) | Gets out | Level 1–9; driving or riding |
| 102 | enter vehicle | Committed to a seat. [`behavior_enter_vehicle_get_desire`](../../tu/ailibxbox/behavior.cpp#L1098) | Walks to the seat and gets in | Level 1–9 |
| 121 | vehicle flip | Invited, or handed over by 120. [`behavior_vehicle_flip_get_desire`](../../tu/ailibxbox/behavior.cpp#L5810) | Friends flip the vehicle together | On foot; not while berserk |
| 122 | vehicle turtle | Vehicle hit hard. [`vehicle_turtle_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5458) | Crouches the vehicle for a set time | Level 1–9; driving |
| 104 | vehicle enter | A vehicle for its squad, or a flipped one, within 15. [`vehicle_enter_get_impulse`](../../tu/ailibxbox/behavior.cpp#L9294) | Decides to take it. Side effect only | Level 1–9; on foot; not while berserk |
| 116 | vehicle pickup | Driving, and a friend wants a lift. [`behavior_vehicle_pickup_get_desire`](../../tu/ailibxbox/behavior.cpp#L5597) | Drives over, calls out, waits | Driving |
| 13 | combat | Any living enemy target. [`behavior_combat_get_desire`](../../tu/ailibxbox/behavior.cpp#L16535) | Opens the combat branch | Level 2–9 |
| 69 | avoid | Something dangerous is about to pass through the actor or its route. [`behavior_avoid_get_desire`](../../tu/ailibxbox/behavior.cpp#L11684) | Steps out of the way | Level 1–9; on foot; not while berserk |
| 115 | vehicle avoid | As 69, with a margin of 0.5. [`behavior_vehicle_avoid_get_desire`](../../tu/ailibxbox/behavior.cpp#L2154) | Steers out of the way | Level 1–9; driving; not while berserk |
| 120 | vehicle flip | Its vehicle is upside down and enough friends reserved it. [`vehicle_flip_get_impulse`](../../tu/ailibxbox/behavior.cpp#L8373) | Hands over to 121 | On foot; not while berserk |
| 126 | postcombat | The group's fight is over. [`behavior_postcombat_get_desire`](../../tu/ailibxbox/behavior.cpp#L4229) | Opens the aftermath branch. After 8 s someone comments on the result | Level 0–3 |
| 132 | alert | Always (score 1). [`behavior_alert_get_desire`](../../tu/ailibxbox/behavior.cpp#L16430) | Opens the alert branch | Level 2–9 |
| 134 | idle | Always (score 1), last in the list. [`behavior_idle_get_desire`](../../tu/ailibxbox/behavior.cpp#L16442) | Opens the idle branch | Level 0–1 |

## Combat

Entries of 13, above the actual fighting. 69 and 115 are listed here too.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 24 | equipment | The character's equipment condition matches the point in the list: berserk (5), any (0), target in a vehicle or with a heavy weapon (7), shield at half (2), health at half (3), searching (4, 6), taking cover (1). [`equipment_get_impulse`](../../tu/ailibxbox/behavior.cpp#L15883) | Uses the item as a side effect. It never becomes the running behaviour | On foot; not while holding fire or panicking |
| 106 | vehicle board | The target drives slowly enough and a boarding seat is free. [`behavior_board_get_desire`](../../tu/ailibxbox/behavior.cpp#L9162) | Climbs on and attacks the driver | Level 4–9 |
| 31 | anti vehicle grenade | Target in a vehicle or with a heavy weapon, by chance scaled by difficulty. [`impulse_anti_vehicle_grenade_get_impulse`](../../tu/ailibxbox/behavior.cpp#L3079) | Throws ahead of it (1.5 s of its movement) | Level 4–9; on foot |
| 37 | unassailable enemy grenade | The squad's leader, with a target in sight that cannot be hit. [`unassailable_enemy_grenade_get_impulse`](../../tu/ailibxbox/behavior.cpp#L8729) | Throws a grenade | Level 6–9; on foot |
| 66 | self preservation | Never by itself; handed over by 22 and 72–80, 112–114. [`behavior_self_preservation_get_desire`](../../tu/ailibxbox/behavior.cpp#L16318) | Opens the cover branch and remembers the reason | Level 2–9 |
| 70 | evasion | Enemy of the players, target in sight and near or danger high, by chance after a cooldown. [`impulse_evasion_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12156) | Sidesteps or rolls. Never while charging | Level 7–9; on foot; not while berserk |
| 80 | shield depleted cover | Shield just broke, threat 7 or more, by chance. [`shield_depleted_cover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5148) | Hands over to 66 | On foot; not while holding fire or berserk or in cover |
| 72 | danger cover | Danger, health and shield are all past the character's limits, chance grows with danger. [`danger_cover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5026) | Hands over to 66 | Level 5–9; on foot; not while berserk or in cover |
| 112 | damage vehicle cover | Vehicle damaged past the limit and no friendly player aboard. [`damage_vehicle_cover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5122) | Hands over to 66 | Level 5–9; driving; not while in cover |
| 113 | exposed rear cover | Enemy within 20 is firing and is behind it. [`exposed_rear_cover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7819) | Hands over to 66 | Level 5–9; driving |
| 114 | player endangered cover | A friendly player aboard is below a quarter shield. [`player_endangered_cover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5163) | Hands over to 66 | Driving |
| 78 | scary target self preservation | A much scarier enemy is watching it (attention 0.8 or more), within 10 if in a vehicle. [`scary_target_self_preservation_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5073) | Hands over to 66 | On foot; not while berserk or in cover |
| 77 | unassailable enemy self preservation | The enemy can hit it but not the reverse. [`unassailable_enemy_self_preservation_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1231) | Hands over to 66 | On foot; not while berserk or in cover |
| 75 | proximity self preserve | An enemy in sight is inside the cover distance. [`proximity_self_preserve_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5105) | Hands over to 66 | On foot; not while holding fire or berserk or in cover |
| 7 | ready | Has just gone from calm to combat (stimulus 1), if the character has a ready time. [`behavior_ready_get_desire`](../../tu/ailibxbox/behavior.cpp#L16237) | Pauses for the "ready" time, halved at threat 11 or more, skipped at 13 | Level 2–9; on foot or riding |
| 25 | engage | Any living enemy target. [`behavior_engage_get_desire`](../../tu/ailibxbox/behavior.cpp#L1456) | Opens the fighting branch. Also kneels when a fighting friend within 3 is in front | Level 2–9 |

## Fighting

Entries of 25, after 196 for Grunts and Marines. 106, 31, 115, 120, 24 and 128 repeat.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 33 | flank | Threat 6 or more, shield up, has not just flanked. [`behavior_flank_get_desire`](../../tu/ailibxbox/behavior.cpp#L6960) | Circles for up to 3 s, stops when the target looks away | Level 3–9; on foot |
| 32 | stalk | Active camouflage is on. [`behavior_stalk_get_desire`](../../tu/ailibxbox/behavior.cpp#L6865) | Creeps closer without shooting | Level 7–9; on foot; only while holding fire |
| 54 | engage sync | Fighting is not allowed by the task yet. [`behavior_engage_sync_get_desire`](../../tu/ailibxbox/behavior.cpp#L3130) | Waits for the leader | Only while holding fire |
| 30 | grenade | Target in sight and on foot, by chance scaled by difficulty. [`impulse_grenade_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1269) | Throws a grenade | Level 1–9; on foot |
| 29 | surprise | The target is 1.6–15 away, slow and has barely been watching (attention below 0.31). [`behavior_surprise_get_desire`](../../tu/ailibxbox/joint_behavior.cpp#L151) | Several friends attack at once | Level 7–9; on foot |
| 38 | perimeter | The target cannot be reached, or is beyond 4 with no position near it (three times that while berserk). [`behavior_perimeter_get_desire`](../../tu/ailibxbox/behavior.cpp#L11530) | Waits just outside. Shot at for 2 s: goes berserk if near, takes cover if far | On foot |
| 105 | vehicle entry engage | Fighting; a squad vehicle or turret within 15 by weighted distance and nearer than the enemy. [`vehicle_entry_engage_get_impulse`](../../tu/ailibxbox/behavior.cpp#L11070) | Decides to take it. Side effect only | Level 1–9; on foot; not while berserk |
| 28 | melee leaping charge | Inside leap range, by chance; certain if the enemy flies and the actor has no gun, or cannot be reached. [`behavior_melee_leaping_charge_get_desire`](../../tu/ailibxbox/behavior.cpp#L2337) | Leaps at the enemy | Level 6–9; on foot; only while berserk |
| 27 | melee charge | Berserk; or no gun; or an enemy close behind; or by chance inside melee range after the delay for this difficulty. Never if the enemy cannot be reached. [`behavior_melee_charge_get_desire`](../../tu/ailibxbox/behavior.cpp#L9410) | Runs in and strikes, choosing a front, back, side, sprint or lunge attack | Level 4–9; on foot |
| 73 | danger crouch | Danger above the crouch limit; stands again below the lower limit. [`danger_crouch_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1182) | Crouches. Side effect only | Level 1–9; on foot |
| 26 | fight | Has a gun (or followers), the target is in sight and can be hit. [`behavior_fight_get_desire`](../../tu/ailibxbox/behavior.cpp#L3185) | **The normal gunfight.** Picks attack positions, moves on after a timer or long firing, faces the target | Level 3–9; on foot or riding |
| 109 | vehicle charge | Inside charge range and angle, after a delay. [`behavior_vehicle_charge_get_desire`](../../tu/ailibxbox/behavior.cpp#L10808) | Drives straight at the target, then 110 or 111 | Level 6–9; driving |
| 107 | vehicle fight | Has noticed the target and can hit it. [`behavior_vehicle_fight_get_desire`](../../tu/ailibxbox/behavior.cpp#L5661) | Drives and shoots, using vehicle attack positions | Level 7–9; driving |
| 46 | presearch | The target was lost less than a second ago, or a friend invited it. [`behavior_presearch_get_desire`](../../tu/ailibxbox/behavior.cpp#L1396) | Opens the "just lost sight" branch for a limited time | Level 2–9 |
| 56 | search | The target is lost and not yet given up. [`behavior_search_get_desire`](../../tu/ailibxbox/behavior.cpp#L6658) | Opens the search branch | Level 2–9; on foot or driving |
| 34 | berserk wander | Berserk with positions to roam. [`berserk_wander_get_impulse`](../../tu/ailibxbox/behavior.cpp#L1173) | Hands over to 135 | Any |
| 123 | vehicle engage patrol | A vehicle that must keep moving, with a patrol. [`vehicle_engage_patrol_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7375) | Hands over to 137 | Driving |
| 124 | vehicle engage wander | A vehicle that must keep moving. [`vehicle_engage_wander_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7387) | Hands over to 135 | Driving |
| 5 | guard | Always (score 1). [`behavior_guard_get_desire`](../../tu/ailibxbox/behavior.cpp#L16231) | Stands at a firing position chosen for guarding, picks another if it is lost. The task may ask for a guarded direction | Any |

## Just lost sight of the enemy

Entries of 46. 5 closes the list, except for Flood combat forms.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 51 | leap on cover | The hiding object is within 4 and can be jumped on. [`behavior_leap_on_cover_get_desire`](../../tu/ailibxbox/behavior.cpp#L12957) | Jumps on top of the cover | Level 3–9 |
| 50 | grenade uncover | Same block, by chance, every second. [`impulse_grenade_uncover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4302) | Throws a grenade behind the cover and asks the task for more | Level 4–9; on foot |
| 48 | destroy cover | The object hiding the target is breakable. [`behavior_destroy_cover_get_desire`](../../tu/ailibxbox/behavior.cpp#L6027) | Shoots the cover | Level 3–9 |
| 47 | presearch uncover | Lost target still has a record. [`presearch_uncover_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4287) | Hands over to 57 | Level 2–9; on foot |
| 49 | suppress | Last seen spot blocked from view and the enemy is still within 3 of it (6 on a mounted gun). [`behavior_suppress_get_desire`](../../tu/ailibxbox/behavior.cpp#L5250) | Fires at the last seen spot | Level 3–9 |

## Searching

Entries of 56.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 53 | search sync | Searching is not allowed by the task yet. [`behavior_search_sync_get_desire`](../../tu/ailibxbox/behavior.cpp#L4687) | Asks for permission and waits | Any |
| 62 | sense target | No target; an enemy within 10. [`sense_target_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4635) | Notices it anyway, by "sense" | On foot |
| 57 | uncover | Lost target with a last seen spot. [`behavior_uncover_get_desire`](../../tu/ailibxbox/behavior.cpp#L5381) | Moves to a position that sees the spot | Level 2–9; on foot or driving |
| 11 | coverfriend | A friend asked for cover and the last seen spot is blocked from view. [`behavior_coverfriend_get_desire`](../../tu/ailibxbox/behavior.cpp#L6259) | Keeps firing there while the friend moves | Level 1–9; on foot or driving |
| 64 | coverme investigate | About to investigate, with a friend within 4. [`coverme_investigate_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4576) | Asks that friend to do 11 | On foot |
| 58 | investigate | Lost target. [`behavior_investigate_get_desire`](../../tu/ailibxbox/behavior.cpp#L3840) | Walks to the spot and looks, then reports what it found | Level 2–9; on foot or driving |
| 59 | pursuit sync | Always, once per search step. [`behavior_pursuit_sync_get_desire`](../../tu/ailibxbox/behavior.cpp#L16307) | Waits up to 10 s for the other searchers, then shares what they found | Level 2–9; on foot |
| 60 | find pursuit | Any lost target. [`behavior_pursuit_get_desire`](../../tu/ailibxbox/behavior.cpp#L16155) | Picks the next place to look | Level 2–9; on foot or driving |
| 63 | postsearch | A search ended without a find, through [`behavior_search_next`](../../tu/ailibxbox/props.cpp#L424). [`postsearch_behavior`](../../tu/ailibxbox/behavior.cpp#L16850) | Moves to a position meant for the end of a search | Level 0–6; on foot |

## Taking cover

Entries of 66, after 69, 115 and 24.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 74 | proximity melee | A noticed enemy on foot is inside melee distance. [`proximity_melee_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7869) | Hands over to 27 | Level 7–9; on foot |
| 111 | vehicle cover | Any target. [`behavior_vehicle_cover_get_desire`](../../tu/ailibxbox/behavior.cpp#L16165) | Drives to cover | Level 2–9; driving |
| 67 | cover | Any target. [`behavior_cover_get_desire`](../../tu/ailibxbox/behavior.cpp#L2856) | Goes to a hiding position, leaves when the timer has run out and the shield is back | Level 2–9; on foot or driving |
| 68 | cover peek | Follows 67 when the position allows it. [`cover_peek_behavior`](../../tu/ailibxbox/behavior.cpp#L16877) | Peeks out, then hides again | Level 2–9; on foot or driving |
| 79 | group emerge | Follows 66 when cover failed. [`behavior_emerge_get_desire`](../../tu/ailibxbox/behavior.cpp#L16335) | Friends leave cover together | Level 3–9; on foot |

## Retreating

Entries of 82 and, once cornered, 85 and 96.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 83 | retreat grenade | Start of a retreat, by chance. [`retreat_grenade_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4734) | Throws a grenade in the way | Any |
| 84 | flee | The enemy it runs from is still about. [`behavior_flee_get_desire`](../../tu/ailibxbox/behavior.cpp#L3255) | Runs to a position away from that enemy, screaming every 0.5–1.5 s | On foot or driving |
| 100 | nowhere to run ambush | Still chased but fleeing just failed. [`impulse_nowhere_to_run_ambush_get_impulse`](../../tu/ailibxbox/behavior.cpp#L4514) | Hands over to 96 | Level 4–9; on foot or driving |
| 85 | cower | Nowhere left to run. [`behavior_cower_get_desire`](../../tu/ailibxbox/behavior.cpp#L16358) | Cowers and watches where the enemy will come from | Level 2–9 |
| 99 | vulnerable enemy ambush | Cowering, the enemy pays little attention. [`impulse_vulnerable_enemy_ambush_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2944) | Hands over to 96 | Level 4–9; on foot or driving |
| 98 | proximity ambush | Cowering, a noticed enemy comes inside the ambush distance. [`impulse_proximity_ambush_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2925) | Hands over to 96 | Level 4–9; on foot or driving |
| 97 | coordinated ambush | Cowering for 2 s with a friend. [`behavior_coordinated_ambush_get_desire`](../../tu/ailibxbox/behavior.cpp#L16386) | Agrees on a moment, then 96 | On foot or driving |
| 96 | ambush | Never by itself; handed over by 97–100. [`ambush_behavior`](../../tu/ailibxbox/behavior.cpp#L16995) | Turns and fights (falls through to 25) | Level 2–9 |

## Panicking

Entries of 15.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 16 | huddle | A friend of the same type invited it to huddle. [`huddle_impulse_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2496) | Hands over to 17 | On foot |
| 17 | huddle | Chosen at the moment of breaking, in a group. [`behavior_huddle_get_desire`](../../tu/ailibxbox/behavior.cpp#L2516) | Meets at a shared position, gives up if fewer than two come | On foot |
| 19 | broken kamikaze | At the moment of breaking, by chance, enemy 3–15 away and the group allows it. [`broken_kamikaze_impulse_get_impulse`](../../tu/ailibxbox/behavior.cpp#L7989) | Hands over to 18 | On foot |
| 20 | broken berserk | Broken, and the group allows it. [`broken_berserk_impulse_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12068) | Goes berserk | On foot |
| 21 | broken flee | Broken with a target. [`broken_flee_impulse_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2469) | Hands over to 84 | On foot |
| 22 | broken scatter | Broken with a target. [`broken_scatter_get_impulse`](../../tu/ailibxbox/behavior.cpp#L2485) | Hands over to 66 | On foot |

## Vehicle follow-ups

Reached from 109.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 110 | vehicle ram | Follows 109; same size or smaller vehicle, or on foot by a chance that grows with difficulty. [`behavior_vehicle_ram_get_desire`](../../tu/ailibxbox/behavior.cpp#L2588) | Rams | Level 1–9; driving |

## After the fight

Entries of 126 and 127.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 129 | shoot corpse | The target is dead, nobody has claimed the body and the weapon range is below 0.6. [`behavior_shoot_corpse_get_desire`](../../tu/ailibxbox/behavior.cpp#L4060) | Goes over and shoots the body | On foot |
| 186 | go to | Always, inside 129. [`behavior_go_to_get_desire`](../../tu/ailibxbox/behavior.cpp#L16476) | Walks to the body | Any |
| 127 | postpostcombat | Follows 126 once its time is up. [`postpostcombat_behavior`](../../tu/ailibxbox/behavior.cpp#L17132) | Opens the later aftermath branch | Level 0–3 |
| 128 | check friend | A fallen friend within 3.5 that nobody has checked. [`behavior_check_friend_get_desire`](../../tu/ailibxbox/behavior.cpp#L4111) | Walks over and looks | Level 1–9; on foot |

## Calm

Entries of 132, 134, 137 and 188.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 137 | patrol | The activity is "patrol". [`behavior_patrol_get_desire`](../../tu/ailibxbox/behavior.cpp#L4007) | Follows the patrol script | On foot or driving |
| 135 | wander | There are areas to roam. [`behavior_wander_get_desire`](../../tu/ailibxbox/behavior.cpp#L5710) | Walks from position to position | On foot or driving |
| 2 | null | Nothing else fits. [`behavior_null_get_desire`](../../tu/ailibxbox/behavior.cpp#L16213) | Does nothing | Any |
| 138 | fall sleep | The activity is "asleep". [`behavior_sleep_get_desire`](../../tu/ailibxbox/behavior.cpp#L7065) | Sleeps | On foot |
| 189 | posture | The activity is a pose. [`behavior_posture_get_desire`](../../tu/ailibxbox/behavior.cpp#L7038) | Holds the pose | Any |
| 190 | activity default | Any other activity. [`behavior_activity_default_get_desire`](../../tu/ailibxbox/behavior.cpp#L7085) | Plays it | Any |

## Only for some characters

The actor type decides which of these enter the lists.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 192 | formation | Invited into a formation. [`behavior_formation_get_desire`](../../tu/ailibxbox/behavior.cpp#L1311) | Marches in formation | On foot |
| 193 | scared by leader | Never: its test returns 0. [`behavior_scared_by_leader_get_desire`](../../tu/ailibxbox/actor_type_grunt.cpp#L221) | A Grunt frightened by an Elite. Listed, but the scan can never choose it | Level 1; on foot |
| 196 | deploy turret | Carries a turret and has a target. [`behavior_deploy_turret_get_desire`](../../tu/ailibxbox/behavior.cpp#L1380) | Goes to a suitable place and sets it up | Any |
| 10 | perch | Drones: an enemy in sight is within twice the cover distance. [`behavior_perch_get_desire`](../../tu/ailibxbox/behavior.cpp#L6206) | Clings to a perch for 3–5 s, leaves early when shot at | On foot |
| 136 | flight wander | Always for drones. [`behavior_flight_wander_get_desire`](../../tu/ailibxbox/behavior.cpp#L17187) | Flies about | Any |
| 149 | flood eject parasite | Both body parts it attacks with are gone. [`behavior_flood_eject_parasite_get_desire`](../../tu/ailibxbox/actor_type_flood.cpp#L39) | Bursts into parasites 2–4 s later | Any |
| 148 | combatform berserk control | Close to the enemy, or by chance if the group allows it. [`combatform_berserk_control_get_impulse`](../../tu/ailibxbox/actor_type_flood.cpp#L158) | Goes berserk. Otherwise walks unless the task is aggressive | On foot; not while berserk |
| 151 | sentinel enforcer weapon control | Any target. [`sentinel_enforcer_weapon_control_get_impulse`](../../tu/ailibxbox/actor_type_sentinel.cpp#L72) | Picks one of three weapons by distance, vehicle and crowd. Side effect only | On foot |
| 152 | grapple | Target is a vehicle or rides one, in range, by chance. [`behavior_grapple_get_desire`](../../tu/ailibxbox/behavior.cpp#L6549) | Grabs it with the beam from above | Any |
| 155 | guardian proximity surge | Enemy within 2 by default and noticed, after a delay. [`guardian_proximity_surge_get_impulse`](../../tu/ailibxbox/actor_type_guardian.cpp#L85) | Hands over to 154 | Any |
| 156 | guardian danger surge | Something dangerous is about to hit, after a delay. [`guardian_danger_surge_get_impulse`](../../tu/ailibxbox/actor_type_guardian.cpp#L109) | Hands over to 154 | Any |
| 157 | guardian isolation surge | Cut off from its positions. [`guardian_isolation_surge_get_impulse`](../../tu/ailibxbox/actor_type_guardian.cpp#L100) | Hands over to 154 | Any |
| 154 | surge | Never by itself; handed over by 155–157. [`behavior_surge_get_desire`](../../tu/ailibxbox/actor_type_guardian.cpp#L250) | Dashes to a new position at least 5 away | Any |

## Flood pure forms

Eight checks follow 194 and four follow 8 in their root. The rest replace or join the fighting list.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 160 | arrival morph | Reached the place where a planned change is due. [`pureform_arrival_morph_get_impulse`](../../tu/ailibxbox/actor_type_pureform.cpp#L342) | Changes form. Side effect only | Any |
| 163 | stealth active camo control | Always checked. [`pureform_stealth_active_camo_control_get_impulse`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L300) | Keeps camouflage up to date | Any |
| 164 | stealth damage morph | Hurt past the limit by a player. [`pureform_stealth_damage_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L306) | Plans tank form if near, ranged form if far | Any |
| 170 | tank distance damage morph | A player keeps hurting it from out of reach. [`pureform_tank_distance_damage_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_tank.cpp#L179) | Becomes ranged form | Level 6–9; on foot |
| 169 | ranged proximity morph | Target within 2 by default. [`pureform_ranged_proximity_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L149) | Becomes a tank, or a stalker first | Level 6–9; on foot |
| 159 | group morph | A friend nearby is changing form. [`group_morph_get_impulse`](../../tu/ailibxbox/actor_type_pureform.cpp#L309) | Copies it. Side effect only | Level 6–9; on foot |
| 171 | tank throttle control | Always checked. [`pureform_tank_throttle_control_get_impulse`](../../tu/ailibxbox/actor_type_flood_tank.cpp#L117) | Walks near, runs far, holds its pace for 3 s when hurt | Any |
| 161 | default form | Calm (threat 3 or less). [`pureform_default_form_get_impulse`](../../tu/ailibxbox/actor_type_pureform.cpp#L198) | Plans a return to its original form | Level 1–3; on foot |
| 172 | stealth morph | A change to another form is planned. [`stealth_morph_get_desire`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L166) | Finds a spot and changes | Any |
| 173 | tank morph | A change to another form is planned. [`tank_morph_get_desire`](../../tu/ailibxbox/actor_type_flood_tank.cpp#L47) | Finds a spot and changes | Any |
| 174 | ranged morph | A change to another form is planned. [`ranged_morph_get_desire`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L255) | Finds a spot and changes | Any |
| 175 | ranged turtle | Hurt by more than 0.2, or told to, with no enemy right beside it. [`ranged_turtle_get_desire`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L180) | Curls up; friends of its form within 5 do too | Any |
| 167 | stealth stalk group | Has noticed its target. [`behavior_stealth_stalk_group_get_desire`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L510) | Opens the stalking branch | Level 4–9; on foot |
| 165 | stealth stalk | In the stalking group. [`behavior_stealth_stalk_get_desire`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L392) | Creeps at 3–10, becomes a tank if blocked for 3 s and the style allows it | Level 4–9; on foot |
| 168 | stealth charge recover | Target within 3 after a charge. [`behavior_charge_recover_get_desire`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L483) | Backs off | Level 4–9; on foot |
| 162 | search morph | Searching. [`pureform_search_morph_get_impulse`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L352) | Changes to stalker form to search | Any |
| 176 | ranged uncover | Lost target. [`pureform_ranged_uncover_get_desire`](../../tu/ailibxbox/actor_type_flood_ranged.cpp#L241) | Changes to stalker form to look for it | Level 2–9; on foot |

## Swarms and Scarabs

Both have their own roots.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 142 | swarm root | Root of every swarm. [`behavior_swarm_root_get_desire`](../../tu/ailibxbox/swarm_behavior.cpp#L308) | Same rule as the main root | Any |
| 145 | infect | A usable body is near, at most 25 active actors, scripts allow it. [`infect_get_impulse`](../../tu/ailibxbox/swarm_behavior.cpp#L247) | Sends one parasite to raise the body. Side effect only | Level 3–9; on foot |
| 146 | swarm scatter | Too many died, or it was told to disperse. [`behavior_swarm_scatter_get_desire`](../../tu/ailibxbox/swarm_behavior.cpp#L70) | Scatters | Level 3–9; on foot |
| 144 | support attack | A bigger ally fights within 4. [`behavior_support_attack_get_desire`](../../tu/ailibxbox/swarm_behavior.cpp#L195) | Circles instead of attacking | Level 3–9; on foot |
| 143 | swarm attack | Any target. [`behavior_swarm_attack_get_desire`](../../tu/ailibxbox/swarm_behavior.cpp#L149) | Attacks | Level 3–9; on foot |
| 178 | scarab root | Always for a Scarab. [`behavior_scarab_root_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L635) | Replaces the normal root | Any |
| 179 | scarab cure isolation | Off its walkable area. [`behavior_scarab_cure_isolation_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L108) | Walks back | Any |
| 180 | scarab combat | Has a target and has just seen an enemy in a vehicle (stimulus 18). [`behavior_scarab_combat_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L210) | Opens Scarab combat | Any |
| 182 | scarab target lock | Threat 9 or more from a player. [`scarab_target_lock_get_impulse`](../../tu/ailibxbox/actor_type_scarab.cpp#L298) | Holds on to that target | On foot |
| 181 | scarab fight | Has noticed its target. [`behavior_scarab_fight_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L169) | Keeps 14–30 away and keeps firing at the last seen spot for up to 7 s | Level 4–9; on foot |
| 183 | scarab search | Lost target. [`behavior_scarab_search_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L244) | Opens Scarab search, 40 s by default | Level 0–6; on foot |
| 184 | scarab search pause | Always, last in the search. [`behavior_scarab_search_pause_get_desire`](../../tu/ailibxbox/actor_type_scarab.cpp#L653) | Waits 15 s by default | Level 0–6; on foot |

## Present but unreachable

No list, impulse or continuation leads to these, in this source or in the console game. A map can switch entries off with a style, but styles cannot add one to a list. The command script atom that starts a behavior by number is never created by the script commands in this source. Followers get their positions from the evaluators instead of 6, and the [task break](ai.md#why-they-panic-when-the-leader-dies) does the job of 88.

| Slot | Name | Starts when | What it does | Who can |
| ---: | --- | --- | --- | --- |
| 6 | follow | The task has a follow mode, the followed object is too far and a position nearer to it exists. [`behavior_follow_get_desire`](../../tu/ailibxbox/behavior.cpp#L3476) | Follows it | On foot or driving |
| 9 | destroy obstacle | The path is blocked by a breakable object. [`behavior_destroy_obstacle_get_desire`](../../tu/ailibxbox/behavior.cpp#L5946) | Shoots it | Level 1–9; on foot |
| 61 | refresh target | Has a target, when its turn to track comes. [`refresh_target_get_impulse`](../../tu/ailibxbox/behavior.cpp#L11751) | Tells itself where the target is | On foot |
| 76 | unreachable enemy self preservation | The enemy cannot be reached and danger is high. [`unreachable_enemy_self_preservation_get_impulse`](../../tu/ailibxbox/behavior.cpp#L5092) | Hands over to 66 | Not while berserk or in cover |
| 88 | leader dead retreat | Its leader is dead, by chance. [`leader_dead_retreat_get_impulse`](../../tu/ailibxbox/behavior.cpp#L6624) | Hands over to 82 | On foot |
| 92 | charge when cornered | Cornered. [`berserk_get_impulse`](../../tu/ailibxbox/behavior.cpp#L12024) | Goes berserk | Level 5–9; on foot |
| 117 | vehicle pickup player | A friendly player has been waiting for 2 s. [`behavior_pickup_player_get_desire`](../../tu/ailibxbox/behavior.cpp#L5567) | Drives over | Driving |
| 130 | postcombat approach | In a group after a fight. [`behavior_postombat_approach_get_desire`](../../tu/ailibxbox/behavior.cpp#L4166) | Walks to a friend | On foot |
| 140 | bugger group uncover | More than 60% of the group's drones just lost the target. [`behavior_bugger_group_uncover_get_desire`](../../tu/ailibxbox/actor_type_bugger.cpp#L37) | They rush out together | On foot |

## Evidence limits

This page describes what the code asks for. It does not show how often a behavior is chosen in play, which depends on the character, the style and the task in the map. The per-type additions come from the PC branch and were not compared with the Xbox build. Slot 1 is the root itself. The other 28 slots are empty, although style bit 166 is still read as a switch by the stalker form in [`behavior_stealth_stalk_perform`](../../tu/ailibxbox/actor_type_flood_stalker.cpp#L642).
