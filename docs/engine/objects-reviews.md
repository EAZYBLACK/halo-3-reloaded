# Object, door and equipment file reviews

One entry per file for 27 files. [How objects, doors and equipment work](objects.md) shows how they fit together. Weapons, projectiles and damage are rated in [the gameplay reviews](gameplay-reviews.md) and [the vitality reviews](vitality-reviews.md).

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## What an object is and where it comes from

### The kinds of object and their limits

**Understood** · [`object_type_preprocess_node_orientations`](../../tu/objectslibxbox/object_types.cpp#L699)

Every object in the game is built from shared parts. A biped is an object that moves by itself, is a unit and is a biped; a weapon is an object, an item and a weapon. This file lists the fourteen kinds, the parts each is made of, its size in memory and how many a map may list: for example 256 bipeds, 256 vehicles, 128 weapons and 1,536 crates. All kinds together share 2,048 places while the game runs. When a game function runs on an object, it is called for each part in turn. The function named above blends an old pose into a new one, which hides jumps between animations.

### Creating the objects a map asks for

**Understood** · [`object_placement_create_active_zone_set_objects`](../../tu/objectslibxbox/object_placement.cpp#L1114)

When a part of the map becomes active, this goes through the objects the map lists for it and creates those that do not exist yet. Filters decide which ones appear: the game mode, symmetric or asymmetric games, and whether grenades are allowed on the map. A custom map from Forge may replace or refuse them, and the game settings may exchange weapons and vehicles. When another part becomes active, [`object_placement_prepare_for_new_zone_set`](../../tu/objectslibxbox/object_placement.cpp#L616) decides what happens to the objects that no longer fit. Most are set aside and return later. Anything that carries a player stays.

### Multiplayer settings on one object

**Understood** · [`initialize_from_object_definition_and_scenario_placement`](../../tu/objectslibxbox/multiplayer_game_objects.cpp#L84)

Flags, hills, spawn points and other multiplayer objects have extra settings: which team they belong to, which game types use them, how often they come back and how large their area is. The object's own type supplies the standard values and the placement in the map replaces them where it says something else. Values outside the allowed range are set back. The area can be a ball, a cylinder or a box, and [`point_in_multiplayer_object_boundary`](../../tu/objectslibxbox/multiplayer_game_objects.cpp#L258) tests whether a point is in it.

### Standing on something that moves

**Understood** · [`object_move_in_early_mover_local_space`](../../tu/objectslibxbox/object_early_movers.cpp#L808)

Lifts, large vehicles and other things people stand on must move first. Otherwise everything on them would lag one step behind. This finds the objects within the box of such a mover, moves the mover, and then takes them along. Something that has rested on it for five steps is attached to it. The list has room for 1,024 objects.

### Finding objects near a line quickly

**Understood** · [`object_broadphase_ray_cast`](../../tu/objectslibxbox/object_broadphase.cpp#L398)

A shot could hit any of hundreds of objects. This keeps a box around each object in one search structure, so only the few whose box the line crosses are looked at closely. The structure is rebuilt when other parts of the map become active, and it covers the active part plus 64 units on every side.

### Cleaning up bodies and dropped weapons

**Understood** · [`objects_recycling_update`](../../tu/objectslibxbox/object_recycling.cpp#L858)

Bodies, dropped weapons and debris stay until the game needs the room. The cleaning starts when fewer than 102 object places are free, when more than 120 pieces of garbage lie around, or when object memory runs low. It goes on until the limit that was passed has some room again: 204 free places, or at most 115 pieces. It groups garbage by place and takes the worst first. At first only things no player can see and whose time is up may go. If that is not enough, stricter rounds ignore those limits. A mission can also set an area in which only a fixed number of objects may lie ([`object_recycling_system_add_volume`](../../tu/objectslibxbox/object_recycling.cpp#L275)).

### How missions control an object

**Understood** · [`object_at_marker`](../../tu/objectslibxbox/object_scripting.cpp#L241)

Mission scripts can change an object's size, push it, set its named values and switch its shield effect. A named value is a number the artists connected to something visible, such as a glow. Up to 32 such changes can run at once; when the list is full the oldest is replaced. Times for the size and the named values are counted in thirtieths of a second, the time for the shield effect in seconds. Both are converted to the step rate of the game.

### Small lists of references

**Understood** · [`reference_list_new`](../../tu/objectslibxbox/reference_lists.cpp#L24)

Several systems need to remember "these objects belong to that thing". This keeps such lists in one shared table, each entry pointing to the next. It only adds, removes and walks through entries.

### One leftover check

**Understood** · [`valid`](../../tu/objectslibxbox/objects_profile.cpp#L7)

The name suggests that this once measured how much work objects cause. In this source only one small function is left: it checks whether animation data has any frames and a size. No measuring code was found here.

## Things you can pick up or push

### Dropped weapons and other items

**Understood** · [`item_update`](../../tu/objectslibxbox/items.cpp#L469)

This handles what weapons and equipment share: being held, being dropped and lying around. A dropped item may be cleaned up after 30 seconds, some loaded weapons in campaign only after longer. Weapons that a multiplayer map placed itself do not get such a time here. On flat ground it is slowed down so it stops rolling. When it is released, the game tries several turns and directions to find a place where it does not stick in a wall. An item with a countdown explodes when that ends ([`item_detonate`](../../tu/objectslibxbox/items.cpp#L421)).

### What a piece of equipment does

**Understood** · [`equipment_activate`](../../tu/objectslibxbox/equipment.cpp#L241)

Equipment has several slots for what it does, and a slot that is filled in is switched on. The code covers these effects: a stronger shield, creating an object, a mine that reacts to movement, jamming the motion sensor, being hard to see, being much harder to hurt, and restarting the shields of those nearby. The names here follow from what the code does. The mine and the shield restart are decided by the host only. The camera of the story terminals also sits in this file ([`terminal_activate_camera`](../../tu/objectslibxbox/equipment.cpp#L716)), although it belongs to [the terminals](#story-terminals).

### Asking which effects a piece of equipment has

**Understood** · [`equipment_definition_get_type`](../../tu/objectslibxbox/equipment_definitions.cpp#L9)

A piece of equipment can have more than one effect. This returns the filled-in slot asked for, so the rest of the game can go through them one by one.

### Crates, barriers and other loose things

**Understood** · [`crate_new`](../../tu/objectslibxbox/crates.cpp#L32)

A crate is anything loose without a job of its own, from a box to a fusion coil. It must have a shape for the physics. A type can say that it never moves or that it disappears after a time. How characters should walk around it is set where it is placed in the map. A crate can also serve as the camera whose picture is shown on a screen in the map.

### Scenery that plays an animation

**Understood** · [`scenery_animation_start_private`](../../tu/objectslibxbox/scenery.cpp#L275)

Scenery has no job of its own. It can start an idle animation when it is made, and a script or a cutscene can make it play another one, also in relation to another object. The file also says how characters should walk around it.

## Extras attached to an object

### One list for all extras

**Understood** · [`widget_type_new_on_object`](../../tu/objectslibxbox/widgets.cpp#L94)

Antennas, cloth, falling leaves and the small model pieces called muffins are extras that hang on an object. An object keeps a list of them, and each kind supplies its own functions for creating, updating and drawing. See-through extras are put in the queue for sorted drawing. Extras that belong to the map itself go away when their part of the map is no longer loaded.

### Antennas that swing

**Understood** · [`antenna_update`](../../tu/objectslibxbox/antenna.cpp#L382)

An antenna is a base and a tip joined by springs. It is moved in fixed steps of 0.0333 seconds and nothing else in the game reacts to it.

### Flags and other cloth

**Understood** · [`cloth_update`](../../tu/objectslibxbox/cloth.cpp#L807)

Cloth is a net of points that keep fixed distances. Each step moves the points with the wind and gravity, corrects the distances in up to fifteen passes and keeps the points out of a few balls that stand for the body it hangs on. Cloth further away is updated less often: beyond 10 units every second step, beyond 15 every fourth, beyond 20 every eighth. If the net is torn too far apart it starts again. It is only for looks.

### Falling leaves

**Understood** · [`leaf_system_update`](../../tu/objectslibxbox/leaf_system.cpp#L385)

A place in the map can let leaves fall, up to 64 at a time per place. A leaf starts at a random moment close to the place. In calm air it swings, in wind it tumbles, and it goes after a set time. The wind is the same as for cloth but never lifts a leaf. Leaves far away are not drawn, and those that belong to the map itself are hidden during cutscenes. They are only for looks.

### Soft lumps on a surface

**Understood** · [`muffin_create`](../../tu/objectslibxbox/muffins.cpp#L427)

A muffin is a small soft lump that sits on a marked point of a model. Chance decides for each point whether one appears, which one and how large. It appears after a random delay, hangs on a spring so that it sways with the body, and goes again after a while unless it is marked to stay. When a body turns into another one, its muffins move over; those without a matching point burst.

### Player emblems

**Understood** · [`emblem_draw_screen_quad`](../../tu/objectslibxbox/emblems.cpp#L74)

A player's emblem is a front picture, a back picture and three colours. This hands the colours to the drawing code for emblems in the menus and on the HUD. The armour in a match takes its emblem straight from the player's settings. The function named above draws two pictures on the loading screen.

### Armour the player chose

**Understood** · [`get_multiplayer_customized_model_character`](../../tu/objectslibxbox/model_customization.cpp#L18)

The chosen helmet, shoulders and chest are parts of one model that can be exchanged. When a player's body is created, this translates the choices into parts, separately for Spartans and Elites. A choice that does not exist is ignored and the standard part stays.

## Light on and from objects

### How light an object in the room is

**Understood** · [`lights_distant_lighting_at_point_new`](../../tu/objectslibxbox/object_lights.cpp#L24)

Walls have their light stored in the map, but an object moves. This looks down from the object until it finds a surface and uses the light stored there, so a body on a dark floor is dark. Only objects marked for it are checked in nine directions.

### Moving lights

**Understood** · [`light_update_state`](../../tu/objectslibxbox/lights.cpp#L931)

Muzzle flashes, flashlights, glowing machines and similar lights come from the map, from an effect or from an object. Each step sets their colour and strength from time or from a value of the object. A light is off when the object it hangs on is hidden, and it is skipped when it is weaker than 0.08. Lights are connected to rooms, so only those that can reach what you see are used. A light can be marked to stay off in split screen. Cutscenes have their own lights, up to sixteen.

## Doors, switches and terminals

### One idea behind doors, lifts and switches

**Understood** · [`device_group_set_desired_value`](../../tu/objectslibxbox/devices.cpp#L1032)

Doors, lifts, switches and terminals are all devices. Each has two numbers between 0 and 1, one for its position and one for its power. These numbers can be shared: a switch and a door that use the same number are connected without knowing each other. A map can have up to 1,024 of them, and one can be set to change only once. A door that opens by itself looks for bodies nearby every fourth step, and only the host decides ([`device_update`](../../tu/objectslibxbox/devices.cpp#L1087)). Doors also open and close the view between rooms, which hides what is behind them and muffles sound ([`device_update_portals`](../../tu/objectslibxbox/devices.cpp#L964)). A device can be used only from the right side, with full power and when it is not locked ([`device_allow_interaction`](../../tu/objectslibxbox/devices.cpp#L904)).

### Doors and lifts that move

**Understood** · [`machine_update`](../../tu/objectslibxbox/device_machines.cpp#L127)

A machine moves smoothly to the position its number asks for, slower with less power, and starts the sounds and effects for opening and closing. A door can be set to open from one side only, or not to open for players. A vehicle opens it only if its own type allows that, and the dead never do ([`machine_door_test_object`](../../tu/objectslibxbox/device_machines.cpp#L391)).

### Switches

**Understood** · [`control_toggle`](../../tu/objectslibxbox/device_controls.cpp#L29)

A switch can change back and forth, only switch on, only switch off, or set a fixed value as a call button does. It can be limited to a single use. If it cannot be used it plays the effect for a refusal.

### Story terminals

**Understood** · [`terminal_update`](../../tu/objectslibxbox/device_terminals.cpp#L603)

A terminal can only be used from the front, and in co-op everyone must be near. The text depends on the difficulty. Reading one is remembered for each player, separately for Legendary, and reading all seven gives the achievement ([`terminal_mark_completed`](../../tu/objectslibxbox/device_terminals.cpp#L271)). A terminal that has not been read shows a longer opening. The camera that moves to the screen is in [`terminal_activate_camera`](../../tu/objectslibxbox/equipment.cpp#L716).
