# How objects, doors and equipment work

This page explains what the game treats as an object, how objects appear and go away, and how doors, switches, equipment and lights work. Look up a single file in [the object file reviews](objects-reviews.md). Characters have [their own page](characters.md), and so do [vehicles](vehicles.md).

An **object** is anything in the world that can move, be used or be destroyed: a player, a gun, a crate, a door. A **step** is one round of the game; normally there are 30 or 60 per second. The **host** is the machine whose result counts.

## The short version

1. Everything is built from the same parts. A door and a player are both objects, so both can be placed, attached, hit and drawn by the same code.
2. There is room for 2,048 objects at once. Most limits a player notices, such as weapons that vanish, come from keeping free places.
3. The map lists what should exist. Which of it is created depends on the mode, the part of the map and the Forge changes.
4. A door does not know its switch. Both use the same number.
5. Cloth, leaves, antennas and muffins are only for looks. They never change the game.

## The kinds of object

| Kind | Built from | Most a map may list |
| --- | --- | --- |
| Biped, vehicle | Object, mover, unit | 256 each |
| Weapon, equipment | Object, item | 128 and 256 |
| Machine, control, terminal | Object, device | 400, 100 and 20 |
| Crate | Object | 1,536 |
| Scenery | Object | 2,000 |
| Creature | Object, mover | 128 |
| Giant (the Scarab) | Object, mover, unit | 32 |
| Projectile | Object | Never listed |
| Sound and effect scenery | Object | 256 and 512 |

The table is [`object_type_definitions`](../../tu/objectslibxbox/object_types.cpp#L494).

## The life of an object

1. **Placed.** [`object_placement_create_active_zone_set_objects`](../../tu/objectslibxbox/object_placement.cpp#L1114) creates what the map lists. In multiplayer the [settings of the object](objects-reviews.md#multiplayer-settings-on-one-object) decide whether it belongs to this game type.
2. **Moved.** Each step the game asks every object that is awake what it wants, runs the physics, moves the objects and then fires the weapons ([`objects_update`](../../tu/objectslibxbox/objects.cpp#L6443), [`objects_move`](../../tu/objectslibxbox/objects.cpp#L6414)). A shot therefore leaves from where the weapon is after the movement.
3. **Carried along.** Things that others stand on go first ([`object_move_in_early_mover_local_space`](../../tu/objectslibxbox/object_early_movers.cpp#L808)).
4. **Set aside.** When another part of the map becomes active, objects that no longer fit are put away and come back later ([`object_placement_prepare_for_new_zone_set`](../../tu/objectslibxbox/object_placement.cpp#L616)).
5. **Cleaned up.** Bodies, dropped weapons and debris go when the game needs room.

| Cleaning | Starts when | Stops when |
| --- | --- | --- |
| Free places | Fewer than 102 | 204 |
| Garbage | More than 120 pieces | 115 |
| Memory for objects | Below a limit | Above a higher one |

First only things go that no player sees and whose time is up. If that is not enough, those limits no longer count ([`objects_recycling_update`](../../tu/objectslibxbox/object_recycling.cpp#L858)). A dropped weapon can therefore stay long in a quiet place and go early in a crowded one. Weapons that a multiplayer map placed also follow [the rules of the match](game-rules.md#weapons-and-vehicles-that-return).

## Doors, switches and lifts

1. A switch writes a number between 0 and 1 ([`control_toggle`](../../tu/objectslibxbox/device_controls.cpp#L29)).
2. The door that uses the same number starts to move there ([`machine_update`](../../tu/objectslibxbox/device_machines.cpp#L127)). A second number is its power.
3. While it is closed, it also closes the view to the room behind ([`device_update_portals`](../../tu/objectslibxbox/devices.cpp#L964)).

A door that opens by itself looks for bodies every fourth step. Only the host does this; the other machines are told the result.

## Equipment

One piece can have several of these effects. The names follow from what the code does.

| Effect | What happens |
| --- | --- |
| Stronger shield | The shield is set to a given value, which can be above the normal limit |
| Create an object | Something is thrown or placed |
| Mine | Waits, then explodes when something faster than a set speed stays near for a set time |
| Disturb the sensor | The area is reported to the display each step |
| Hard to see | Active camouflage for a set time |
| Much harder to hurt | For a set time the body counts as another material, which decides what can hurt it. The shield fills up |
| Restart shields | The waiting time before shields recharge is removed for every body near, friend or enemy |

Start at [`equipment_activate`](../../tu/objectslibxbox/equipment.cpp#L241).

## Lights and looks

- An object that moves takes its brightness from the surface under it. Most scenery and doors have their own light stored in the map ([`lights_distant_lighting_at_point_new`](../../tu/objectslibxbox/object_lights.cpp#L24)).
- Lights that move are updated each step and ignored when they are too weak ([`light_update_state`](../../tu/objectslibxbox/lights.cpp#L931)).
- Cloth far away moves in fewer steps ([`cloth_update`](../../tu/objectslibxbox/cloth.cpp#L807)).

## Where to look

| Question | Start at |
| --- | --- |
| Why did this object not appear? | [`object_placement_create_active_zone_set_objects`](../../tu/objectslibxbox/object_placement.cpp#L1114) |
| Why did my dropped weapon vanish? | [`objects_recycling_update`](../../tu/objectslibxbox/object_recycling.cpp#L858) |
| Why does something slide on a lift? | [`object_move_in_early_mover_local_space`](../../tu/objectslibxbox/object_early_movers.cpp#L808) |
| Why does this door not open? | [`machine_door_test_object`](../../tu/objectslibxbox/device_machines.cpp#L391) |
| Why can I not use this switch? | [`device_allow_interaction`](../../tu/objectslibxbox/devices.cpp#L904) |
| Why did the mine not go off? | [`equipment_update`](../../tu/objectslibxbox/equipment.cpp#L364) |
| Why is this object too dark? | [`lights_distant_lighting_at_point_new`](../../tu/objectslibxbox/object_lights.cpp#L24) |
| Why does the terminal not react? | [`terminal_can_activate`](../../tu/objectslibxbox/device_terminals.cpp#L390) |
| Why does the armour look wrong? | [`get_multiplayer_customized_model_character`](../../tu/objectslibxbox/model_customization.cpp#L18) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `device group` | One number that several devices share |
| `machine` | A door, a lift or another moving part of the level |
| `control` | A switch |
| `garbage` | Anything that may be cleaned up, also a loaded weapon |
| `muffin` | A small model piece that wobbles on an object |
| `equipment orbit` | The effect that disturbs the motion sensor |
| `terminal_activate_camera` | Belongs to terminals but sits in the equipment file |

## Open questions

These look odd but were not tested. None is a confirmed bug.

- Something has to rest on a mover for five steps before it is attached, whatever the step rate is. The game takes 30 steps per second on PC as on the console, so this changes nothing in normal play.
- Antennas move in fixed steps of 0.0333 seconds, whatever the step rate is.

## Evidence limits

This comes from reading the source at this revision. Nothing was run or measured for it, and no map was opened. Which objects a map contains and what values they have is data and not described.
