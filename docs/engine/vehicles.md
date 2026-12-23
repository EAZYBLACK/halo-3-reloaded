# How vehicles and the Scarab work

This page explains how each type of vehicle is driven, how turrets aim by themselves and how the Scarab walks. Look up a single file in [the vehicle reviews](vehicle-reviews.md), which also contain the measured details of gears, brakes and grip.

A **step** is one round of the game. **Settings** are the values of one vehicle in the map file; they were not examined.

## The short version

1. There are ten sets of driving code. The settings of a vehicle fill in one, and that decides how it drives.
2. The driving code mostly works out pushes and turns, and the physics does the rest.
3. Several vehicles share one set. The Ghost, the Prowler and the Wraith differ only in their settings.
4. The Scarab is not a vehicle. It is a giant: a walking animation whose feet look for the ground.

## The ten sets

| Name in the code | Known vehicles | How it is driven |
| --- | --- | --- |
| Human tank | Scorpion | Two tracks at different speeds |
| Human jeep | Warthog, Mongoose | Engine, gears and four wheels |
| Human plane | Not identified | Separate speeds; up and down by jump and crouch |
| Alien scout | Ghost, Prowler, Wraith | Hovers; its own limit for each direction |
| Alien fighter | Banshee | Flies forwards by itself; loops and rolls |
| Turret | Fixed guns | Only aims |
| Mantis | Not identified | Two groups of legs |
| VTOL | Hornet | Two tilting engines; height by looking up and down |
| Chopper | Brute Chopper | Engine and gears; the front wheel steers and grips |
| Guardian | Not identified | Floats and faces where it looks |

The choice is made in [`vehicle_get_type`](../../tu/objectslibxbox/vehicles.cpp#L147). Which vehicle uses which set was taken from the code this port added for its bots, not from the map files.

## One step for a vehicle

1. The input of the driver becomes throttle and steering.
2. The set for this type works out the wanted speed and compares it with the real one.
3. The difference becomes a push and a turn, limited by the settings.
4. Hover points and wheels add their support, and the physics moves the vehicle.
5. Afterwards the suspension, the sway and the dust follow what happened.

When a vehicle is destroyed the driving code stops, except for tanks, cars and choppers ([`vehicle_physics_disabled`](../../tu/objectslibxbox/vehicles.cpp#L169)).

## Things worth knowing about each

- **Banshee:** diving is faster than climbing. When it gets slow it starts to sink. A trick needs a clear push of the stick and some time after the last one ([`compute_new_trick_type`](../../tu/objectslibxbox/vehicle_type_alien_fighter.cpp#L165)).
- **Hornet:** the height is held by the code. It calculates how far it needs to stop ([`update_physics`](../../tu/objectslibxbox/vehicle_type_vtol.cpp#L454)).
- **Ghost, Prowler, Wraith:** braking in a sharp turn weakens their hold, so they slide on. In the air they bring themselves level again ([`update_physics`](../../tu/objectslibxbox/vehicle_type_alien_scout.cpp#L339)).
- **Chopper:** boost adds speed forwards directly and does not go through the engine ([`update_boost`](../../tu/objectslibxbox/vehicle_type_chopper.cpp#L161)).

## How the Scarab walks

1. Its animation walks, and the body follows ([`giant_update_animation_desires`](../../tu/objectslibxbox/giant_scarab_motor_program.cpp#L505)).
2. For each foot the code looks ahead to where it will land and finds the ground there ([`giant_find_ground_point`](../../tu/objectslibxbox/giants.cpp#L446)).
3. The body rises and sinks with its feet, and each leg is bent to reach ([`giant_ik_foot_chain`](../../tu/objectslibxbox/giants.cpp#L794)).
4. When damage tells it to, it goes down. The ground below is measured, many tilts are tried, and the best one is used ([`giant_setup_buckling_parameters`](../../tu/objectslibxbox/giants.cpp#L981)).
5. It gets up after a time that depends on the difficulty, unless it was ordered to stay down. In its last form it never gets up.

## Automatic turrets

Such a turret looks for the best target at every update, except in the first second after it changed target. It aims ahead of a moving one and fires within five degrees ([`track_auto_target`](../../tu/objectslibxbox/vehicle_type_turret.cpp#L118)). When nobody is left to aim at, it keeps the old target for two more seconds. If it was given an area and the player has left it, it gives up at once.

## Where to look

| Question | Start at |
| --- | --- |
| Which driving code does this vehicle use? | [`vehicle_get_type`](../../tu/objectslibxbox/vehicles.cpp#L147) |
| Why did the trick not happen? | [`compute_new_trick_type`](../../tu/objectslibxbox/vehicle_type_alien_fighter.cpp#L165) |
| Why does the Hornet not climb? | [`compute_throttle`](../../tu/objectslibxbox/vehicle_type_vtol.cpp#L78) |
| Why does the turret shoot at this player? | [`update_auto_target`](../../tu/objectslibxbox/vehicle_type_turret.cpp#L37) |
| Why does the wreck still move? | [`vehicle_physics_disabled`](../../tu/objectslibxbox/vehicles.cpp#L169) |
| Why is there no checkpoint near this vehicle? | [`vehicle_moving_near_any_player`](../../tu/objectslibxbox/vehicles.cpp#L609) |
| Why is the leg of the Scarab in the ground? | [`giant_update_foot_tracking`](../../tu/objectslibxbox/giants.cpp#L416) |
| Why does the Scarab not get up? | [`giant_update_buckling_state`](../../tu/objectslibxbox/giant_scarab_motor_program.cpp#L344) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `human_boat` | In one list the human plane. No boat code was found |
| `alien_scout` | The Ghost, and also the Prowler and the Wraith |
| `buckling` | The Scarab going down on its knees |
| `trick` | A loop, a roll or a hop |

## Left in the source

The code for a walking vehicle (mantis) and a guardian is complete, but no vehicle that uses it was identified here.

## Open questions

These look odd but were not tested. None is a confirmed bug.

- With a given area, a turret that aims by itself prefers the player who is furthest away. Without one it prefers the nearest.
- The same turret does not check teams in the code that was read.

## Evidence limits

This comes from reading the source at this revision. Nothing was run or measured for this page, and no map was opened. Speeds, limits and seats are settings of each vehicle. The library that moves the bodies is only covered where [other pages](motor-tables.md) say so.
