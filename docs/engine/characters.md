# How characters act, move and die

This page explains how the game decides what a body does: which action may interrupt which, what a melee and a grenade throw consist of, how enemies climb and leap, and what happens to a dead body. Look up a single file in [the character file reviews](characters-reviews.md). What an enemy wants to do is decided [in the AI](ai.md); this page starts where the body gets the order.

An **action** is one thing a body does, such as reloading. A **marked moment** is a point in an animation where something happens, for example the grenade leaving the hand. A **step** is one round of the game; normally there are 30 or 60 per second.

## The short version

1. Players and enemies use the same bodies and the same actions. Only the order comes from somewhere else.
2. Every action has a number for its importance. The higher one interrupts the lower one.
3. Most effects happen at a marked moment of an animation. Changing an animation can therefore change the game.
4. A body moves with one program at a time: walking, falling, climbing, flying, sitting, dead.
5. At most five limp bodies can move at the same time.

## Which action wins

| Importance | Actions |
| --- | --- |
| 25 | Dying |
| 20 | Animations from a script |
| 19 | Being infected, being revived |
| 18 | Staggering |
| 15 to 17 | Changing form, infecting |
| 12 | Fixed poses |
| 8 to 10 | Boarding, being thrown out, getting out, getting in |
| 6 | Jumping, leaping, climbing, picking up, an enemy's melee |
| 5 | Switching weapons |
| 4 | Grenades and equipment |
| 3 | A player's melee, reloading |
| 2 | Flinching, recoil, overheating |

The table is [`g_action_usage_definitions`](../../tu/objectslibxbox/action_system.cpp#L45) and the decision is [`motor_task_allow`](../../tu/objectslibxbox/motor_animation.cpp#L397). Some results:

- A grenade can cut off a melee or a reload. A melee cannot cut off a grenade throw until the throw passes a marked moment.
- A melee can cut off a reload. Both have the same importance, and both may replace an equal.
- A hard stagger stops whatever your hands are doing. A light flinch has the lowest importance and gives way.

Actions only compete when they need the same part of the body: the whole body, a light layer on top, the first weapon or the second.

## A player's melee

1. Not possible while the weapon forbids it, is overcharged, or while the last melee is not over yet ([`unit_action_melee_player_submit`](../../tu/objectslibxbox/actions.cpp#L1885)).
2. With a target further away it is a rush that ends in a lunge. Otherwise it is a swing, which can still pull you to a target. If two players rush at each other, both use the shorter time.
3. The reload stops, zoom ends and camouflage weakens.
4. The blow lands at the marked moment, but never later than five steps after the start ([`unit_action_melee_player_update`](../../tu/objectslibxbox/actions.cpp#L1921)).
5. Who is hit and how hard is [on another page](impact-reviews.md).

## A grenade throw

1. Not while equipment is being used, or while the weapon is busy in certain ways ([`throw_grenade_submit`](../../tu/objectslibxbox/weapon_actions.cpp#L1409)).
2. On the second step the grenade appears in the hand and the count goes down ([`grenade_throw_move_to_hand`](../../tu/objectslibxbox/weapon_actions.cpp#L826)).
3. At the marked moment it leaves the hand. A player's grenade starts at a fixed place near the view, not in the hand ([`grenade_throw_release`](../../tu/objectslibxbox/weapon_actions.cpp#L876)).
4. Only the part of your speed that points along the throw is added ([`unit_get_inherited_velocity`](../../tu/objectslibxbox/weapon_actions.cpp#L777)). Running sideways does not carry it sideways.
5. If the thrower is interrupted, the grenade leaves the hand at once. For a computer-controlled character the throw is weaker the earlier that happens; a player's throw keeps its speed.

## Boarding a vehicle

The attacker sits in a special seat that usually belongs to another seat, often the driver's. At the marked moment of the animation whoever sits there is thrown out. The attacker then moves over if the seat allows it, and otherwise falls off ([`unit_action_vehicle_board_update`](../../tu/objectslibxbox/actions.cpp#L1414), [`biped_vehicle_board_end`](../../tu/objectslibxbox/biped_vehicle_motor_program.cpp#L126)). While someone sits there, the driver cannot get out ([`unit_action_vehicle_exit_submit`](../../tu/objectslibxbox/actions.cpp#L2861)). The attack ends when a friend takes the driver's seat.

## Ways of moving

| Program | What it does | Start at |
| --- | --- | --- |
| Walking and falling | [See its own page](biped-motion.md) | |
| Leaping | An arc to a point, also on a wall | [`biped_leap_submit`](../../tu/objectslibxbox/biped_leap_motor_program.cpp#L381) |
| Climbing | Walks on walls and ceilings | [`biped_climb_move`](../../tu/objectslibxbox/biped_climb_motor_program.cpp#L228) |
| Flying | Turns and moves in the air | [`biped_flying_update`](../../tu/objectslibxbox/biped_flying_motor_program.cpp#L214) |
| Sitting | Plays the pose of the seat | [`biped_vehicle_update`](../../tu/objectslibxbox/biped_vehicle_motor_program.cpp#L159) |
| Scripted | Any animation, also in cutscenes | [`unit_custom_animation_play_animation_submit`](../../tu/objectslibxbox/unit_custom_animation_motor_program.cpp#L76) |
| Shifting | Slides to a point with physics off | [`unit_phase_update`](../../tu/objectslibxbox/unit_phase_motor_program.cpp#L78) |
| Dead | See below | [`biped_dead_update`](../../tu/objectslibxbox/biped_dead_motor_program.cpp#L1517) |

Small creatures have their own two, for crawling and flying.

## Death

| Kind of death | What the body does |
| --- | --- |
| Ordinary | Plays an animation up to a marked moment, then goes limp |
| Headshot | Goes limp at once, with a random spin |
| Melee, or hit by something heavy | Goes limp at once and takes the speed of the blow |

A limp body freezes when it is at rest and wakes when something disturbs it. Only four bodies from ordinary deaths may be limp and moving at the same time, and a fifth place is open to headshots, melee kills and bodies hit by something heavy, such as a vehicle ([`game_can_create_additonal_ragdoll`](../../tu/blamlibxbox/game.cpp#L1823)). With all places taken, a body stays in its animation. That is why bodies in a large fight sometimes look stiff. The limit is written into the code.

An explosion throws a body like any other push ([`biped_accelerate`](../../tu/objectslibxbox/motor_tasks_common.cpp#L326)). A living body only takes half of it.

## Where to look

| Question | Start at |
| --- | --- |
| Why did my button press do nothing? | [`motor_task_allow`](../../tu/objectslibxbox/motor_animation.cpp#L397) |
| Why did the melee not come out? | [`unit_action_melee_player_submit`](../../tu/objectslibxbox/actions.cpp#L1885) |
| Why did I lose the grenade when I was hit? | [`throw_grenade_interrupt`](../../tu/objectslibxbox/weapon_actions.cpp#L1016) |
| Why can I not get out of the vehicle? | [`unit_action_vehicle_exit_submit`](../../tu/objectslibxbox/actions.cpp#L2861) |
| Why did the reload start again? | [`unit_action_weapon_reload_submit`](../../tu/objectslibxbox/weapon_actions.cpp#L441) |
| Why did the enemy stagger, or not? | [`unit_action_ping_submit`](../../tu/objectslibxbox/actions.cpp#L2697) |
| Why is this body stiff? | [`biped_update_relaxation`](../../tu/objectslibxbox/biped_dead_motor_program.cpp#L983) |
| Why does the hand not hold the weapon? | [`unit_animation_allows_weapon_ik`](../../tu/objectslibxbox/unit_animation.cpp#L232) |
| Why did the character say nothing? | [`unit_test_speech`](../../tu/objectslibxbox/unit_dialogue.cpp#L57) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `ping` | Staggering or flinching from a hit. Nothing to do with the network |
| `relaxation` | A limp body, also called a ragdoll |
| `motor program` | The way a body moves at the moment |
| `phase` | Shifting through space |
| `kamikaze` | An enemy's run with a grenade in its hand |
| `smash` | Kicking something out of the way |
| `_action_grenade` | Also used to plant a grenade while boarding |

## Left in the source

[`unit_test_speech`](../../tu/objectslibxbox/unit_dialogue.cpp#L57) contains long sums whose result is only used if one number has two different values at the same time. That can never happen, so they do nothing.

## Oddities of the original game

These look like mistakes, but the console game does exactly the same, so they belong to Halo 3 and not to this port. They were compared by reading the code, not in play.

- The limit of five steps for a melee is not adjusted to the step rate. This changes nothing in normal play: the game takes 30 steps per second on PC as on the console ([`game_options_new`](../../tu/blamlibxbox/game.cpp#L988)), and extra frames are blended between steps. It would matter only if that rate were ever changed.
- The grenade appears after two steps, also without such an adjustment.
- For one kind of death, a machine that only predicts picks a different cry from the host.

## Evidence limits

This comes from reading the source at this revision. Nothing was run or measured for it. When a marked moment comes, how strong a stagger is and which character has which action are set in the map files and were not examined.
