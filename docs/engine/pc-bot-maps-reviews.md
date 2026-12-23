# Reviews of how the bots know and use maps

Bots can only play well if they know where they can walk, jump and drive. These files work that out from the levels themselves and carry it out.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## How bots learn a map

### Working out where a player can walk

**Understood** · [`sv_step`](../../port/sdk/online/mp_bots_survey.inl#L1075), [`k_bot_shipped_maps`](../../port/sdk/online/mp_bots_shipped.inl#L156734)

Multiplayer maps hold no walking map for computer players, because Bungie never needed one there. So the port makes it from the level itself. [`sv_step`](../../port/sdk/online/mp_bots_survey.inl#L1075) looks down on the level on a fine grid and finds every floor with room to stand. Then it tests each move to the next floor: a walk, a small hop, a climb, a drop or a running jump. How high and far a player can jump comes from the game's own numbers.

It starts where players appear and keeps only what can be reached from there. Roofs and scenery outside the map fall away by themselves. The result is a net of up to 4,096 points with links between them.

This takes a little while, so it is spread over many steps of the game. The finished maps of 24 levels come with the game in [`k_bot_shipped_maps`](../../port/sdk/online/mp_bots_shipped.inl#L156734), a file of 156,760 lines that contains only numbers. Changed maps, for example ones made in Forge, are worked out when they are first played and then remembered on the player's PC.

### Remembering the floor itself, not only points on it

**Understood** · [`surf_line`](../../port/sdk/online/mp_bots_surface.inl#L544)

The points in the net are a few metres apart. A bot that walks from point to point in straight lines looks stiff and falls off edges. So the floor is kept as well, as flat rectangles that touch each other.

[`surf_line`](../../port/sdk/online/mp_bots_surface.inl#L544) finds the shortest line across those rectangles, pulled tight around the corners, as a person would cut a corner. As long as the bot stays on that line, there is ground under it.

If something blocks the way for now, such as a parked vehicle, a way through it costs more for a while. It is never closed completely, since it might be the only exit. Another function tells the bot where its way will turn next, so that it looks around the corner before it gets there.

### Joining floor that touches

**Understood** · [`ground_begin`](../../port/sdk/online/mp_bots_ground.inl#L96), [`nav_has_way_round`](../../port/sdk/online/mp_bots_connectivity.inl#L8)

The net of points and the floor did not always agree. Two points on both sides of a bent doorway could be without a link, and a bot then walked around the whole building. Recordings of real matches showed that this happened on about four of every hundred ways that people took.

[`ground_begin`](../../port/sdk/online/mp_bots_ground.inl#L96) looks for such pairs once a map is loaded. If a person can walk between them in both directions, a link is added. It also corrects floor that was counted to a point on the wrong storey.

Links can be closed too, for example after a bot got stuck. Before that, [`nav_has_way_round`](../../port/sdk/online/mp_bots_connectivity.inl#L8) checks whether another way exists. A link that is the only way is not closed.

### Finding good jumps

**Understood** · [`nav_discovery_step`](../../port/sdk/online/mp_bots_discovery.inl#L1655), [`nav_lane_usable`](../../port/sdk/online/mp_bots_traversals.inl#L187), [`nav_lane_probe`](../../port/sdk/online/mp_bots_traversal_runtime.inl#L4), [`nav_lane_read`](../../port/sdk/online/mp_bots_traversal_io.inl#L32)

The first survey finds only some of the jumps. [`nav_discovery_step`](../../port/sdk/online/mp_bots_discovery.inl#L1655) searches along the edges of every floor for more. For each it checks the run-up, the width of the take-off, the whole curve through the air and the space to land. The search is spread over many game steps.

Each jump that passes is kept with its exact start and end. Whether a bot can use it depends on its speed and on gravity in this game type, and [`nav_lane_usable`](../../port/sdk/online/mp_bots_traversals.inl#L187) works that out for each bot. A cautious bot avoids jumps that are only just possible. A jump that failed is avoided for a while.

Shortly before the jump, [`nav_lane_probe`](../../port/sdk/online/mp_bots_traversal_runtime.inl#L4) tests the path once more, because a crate or a vehicle may stand there now. The jumps are saved together with the map.

### Lifts, man cannons and teleporters

**Understood** · [`bot_portals_tick`](../../port/sdk/online/mp_bots_lifts.inl#L740)

Nothing about these is written down for single maps. At the start of a match, [`bot_portals_tick`](../../port/sdk/online/mp_bots_lifts.inl#L740) looks at the objects on the map. Teleporters are found with the game's own rule for which one leads where. A lift or man cannon is recognised by the invisible field that pushes players. The code reads how strong it pushes and in which direction, and works out where a player will land.

Because of this, it also works for lifts and teleporters that somebody placed in Forge.

For a bot such a link counts as a short trip, even if it covers a long distance. If a lift does not carry a bot within about a second, that lift is avoided for 30 seconds. If it fails again, it is avoided for the rest of the match.

### Seeing a map as rooms

**Understood** · [`places_tick`](../../port/sdk/online/mp_bots_places.inl#L444)

A player thinks in rooms, bridges and ramps, not in points. [`places_tick`](../../port/sdk/online/mp_bots_places.inl#L444) groups the points into such places. A place is a set of points close together that can all be seen from its middle. A wall, a corner or another storey ends it.

Then it works out three things: how the places are connected, how far they are apart, and how much of one can be seen from another. With this a bot can hold a room, watch an entrance, or come from a side that the enemy does not see.

This describes only the map. Where people are is kept elsewhere.

### Learning from what players do

**Understood** · [`spatial_observe`](../../port/sdk/online/mp_bots_spatial.inl#L240), [`nav_gap_install`](../../port/sdk/online/mp_bots_gap_routes.inl#L23), [`0x792325e5ce8f6820ULL`](../../port/sdk/online/mp_bots_gap_examples.inl#L2), [`0x5cc4566a10f562a1ULL`](../../port/sdk/online/mp_bots_trained_edges.inl#L2)

The net can miss a way that people use. [`spatial_observe`](../../port/sdk/online/mp_bots_spatial.inl#L240) watches how players move during a match. If somebody walks where no link exists, or rides a lift that was not recognised, a link can be added. A player's path is only a hint. The game still tests that no wall is in the way.

The two lists beside it are not used by the game. One holds three jumps that were seen many times in recordings, the other about 120 links where one of several ways of steering worked best in tests. Only the test tools for the bots read them. Both are tied to the exact version of the map they came from.

### Large vehicles and things in the way

**Understood** · [`nav_objects_tick`](../../port/sdk/online/mp_bots_terrain.inl#L394)

The map of a level leaves out vehicles, because they drive away. The Elephant is different. It is as big as a building, and the flag may be on it. So while a vehicle that large stands still, [`nav_objects_tick`](../../port/sdk/online/mp_bots_terrain.inl#L394) puts it on the map: its decks become floor, and links that it blocks are closed. When it moves, all of that is undone.

The same file decides what stopped a bot. If a wall is in the way, the link was wrong, and the bots remember that for later matches. If it was a crate, a vehicle or a team mate, the link is closed only while the thing is there. None of this is saved with the map.

## How bots get around

### Carrying out a jump or a drop

**Understood** · [`motion_tx_plan_exec`](../../port/sdk/online/mp_bots_crossing.inl#L844), [`s_portal_history`](../../port/sdk/online/mp_bots_portals.inl#L3)

Knowing a jump is not enough. The bot must line up, run, press jump at the right moment, steer in the air and land. [`motion_tx_plan_exec`](../../port/sdk/online/mp_bots_crossing.inl#L844) does this as one action with a clear start and end. Once the bot has left the ground, nothing else may change its plan until it has landed. Before that, it can still turn back.

It works out the time in the air from speed and gravity. For a high ledge it pulls up its legs in time. If a team mate stands on the landing spot, it waits a moment. If the bot arrives somewhere else or takes too long, the attempt counts as failed, and one more try is allowed.

Lifts, man cannons and teleporters use the same steps. Each bot also remembers which crossings went wrong for it, so that it does not run into the same one again and again.

### Walking smoothly and noticing that it is stuck

**Understood** · [`motion_loop`](../../port/sdk/online/mp_bots_motion.inl#L79)

[`motion_loop`](../../port/sdk/online/mp_bots_motion.inl#L79) counts how long a bot has been trying to travel without getting anywhere. It does not matter whether the goal changed in between, so a bot that keeps changing its mind is noticed as well.

A bot in trouble goes back to the last safe spot it stood on, or takes a mapped way out. The way that failed costs more for a few seconds. When it must drop down to get free, it starts with small steps and only later accepts higher ones, never one that would kill it.

Another function slows the bot a little before a sharp bend. At full speed a body slides past the corner, and next to an edge that would be a fall.

### Leaving the starting place

**Understood** · [`spawn_bearing`](../../port/sdk/online/mp_bots_spawn.inl#L184), [`spawn_drive_tick`](../../port/sdk/online/mp_bots_spawn_runtime.inl#L112)

Players sometimes appear in a small room, on a ledge or slightly inside a wall. The net may have no point there. [`spawn_bearing`](../../port/sdk/online/mp_bots_spawn.inl#L184) looks for the first way out: straight, with a step to the side, or with a drop or a jump that is known to be safe.

[`spawn_drive_tick`](../../port/sdk/online/mp_bots_spawn_runtime.inl#L112) then guides the bot along it until it stands on the known map. It counts real movement. A bot that has only been told to go does not count as gone.

The second file also checks every starting place of a map, one small step at a time, and writes to a developer's log which ones have no way out. That check only looks and changes nothing.

### Driving, flying and manning guns

**Understood** · [`bot_vehicle_act`](../../port/sdk/online/mp_bots_vehicles.inl#L1796)

The campaign's enemies can drive, but their code needs data that multiplayer maps do not have. So this file follows the same rules with its own code. Bots prefer a gun if somebody can drive, then the wheel, then a passenger seat.

[`veh_route`](../../port/sdk/online/mp_bots_vehicles.inl#L512) plans the way on the bots' own map. Each link is checked for ground without steps, for a slope that is not too steep and for enough width. A Warthog therefore does not try to fit through a door. While driving, the bot brakes before corners, backs up when the goal is behind it, and does not run over team mates.

[`bot_vehicle_act`](../../port/sdk/online/mp_bots_vehicles.inl#L1796) is the part for someone who sits in a vehicle. It handles all seats, including the Banshee and the Hornet. It also decides when to get out: when the vehicle lies on its roof, burns, has no driver, or when the task needs somebody on foot. A vehicle that got wedged is left alone while it stays there.

## Deciding where to go

### A goal that lasts longer than a moment

**Understood** · [`horizon_strategy`](../../port/sdk/online/mp_bots_horizon.inl#L34)

Bots used to change their mind too often. This file gives each one three levels of intention. The top one is a purpose, such as defending the flag or bringing it home. Below it is a method, such as going around the side. The lowest is what the bot does right now.

[`horizon_strategy`](../../port/sdk/online/mp_bots_horizon.inl#L34) looks at the purpose again when something important happens, such as a score, a new life or little time left. Otherwise a new idea must last for two and a half seconds before it is accepted. Emergencies are accepted at once.

A new life keeps the old purpose but not the old route. The file contains only rules and no game code, so it can be tested alone.

### Choosing a way with the enemy in mind

**Understood** · [`journey_pressure`](../../port/sdk/online/mp_bots_journey.inl#L3), [`sim_journey_goal`](../../port/sdk/online/mp_bots_sim_journey.inl#L98)

The shortest way is not always the best. [`journey_pressure`](../../port/sdk/online/mp_bots_journey.inl#L3) adds a cost to ways where an enemy was seen lately or where the bot was often shot before. The place it must go to never costs extra. Only things the bot could know are used.

The file also has rules for chasing someone who holds the ball. If that player has been in one corner for some time, a bot goes there without stopping for every other enemy. It still stops if it is badly hurt or if an enemy is very close.

The second file is for tests without a player. It gives the bots a list of places to visit and records whether they get there. In a normal game it is never active.
