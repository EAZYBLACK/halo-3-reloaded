# Reviews of the campaign bots and bot records

Halo 3's campaign had no computer-controlled team mates apart from the marines. These files add them, together with a few tools that all of the project's bots share.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Bots who join you in the campaign

### What a campaign bot is, and when one joins

**Understood** · [`port_campaign_bots_tick`](../../port/sdk/online/campaign_bots.cpp#L280), [`port_campaign_bot_view_count`](../../port/sdk/online/campaign_bots.h#L22), [`campaign_bot_count`](../../port/sdk/online/campaign_bot_count.h#L6)

A campaign bot is an extra player on the host's own PC, like a guest on a split screen, but without a view on the screen. Its program does one thing: it presses the buttons. The other PCs in the game receive those buttons as they do any player's, so they need no bot code.

The setting `campaign_bots` says how many to add, from none to three. The default is none. Only the PC that leads the campaign lobby adds them. [`port_campaign_bots_tick`](../../port/sdk/online/campaign_bots.cpp#L280) looks at the lobby every fifteenth picture and changes the number by one at a time, so that each bot has time to join. Offline there is room for four players in all. On System Link and online the limit is three, so that one place stays free for a person.

When a person needs the place, a bot steps out. A match that has started keeps the bots it has. Back at the main menu, all of them leave. Their names come from a list of sixteen invented ones. The bots read the game's state but never write to it, and they use their own random numbers, so the game stays the same on every PC.

### How a bot thinks, thirty times a second

Part of [`bot_think`](../../port/sdk/online/campaign_bots.cpp#L1182).

In every step of the game, [`bot_think`](../../port/sdk/online/campaign_bots.cpp#L1182) goes through the same questions in the same order. Was I hit? Who can I see or hear? Is something about to explode? Should I fight, hide, look for supplies or follow? Where do I stand, and how do I get there? Then come aiming, grenades, shooting, reloading and changing weapons. The answers become stick movements and buttons.

A bot has five states. In "hold" it stays near its leader. In "fight" it shoots from a chosen spot. In "recover" it gets out of sight until its shield is back. In "supply" it fetches ammunition, a better weapon, grenades or equipment within about 27 meters of the leader, or further if it has no ammunition left. In "hunt" there is nobody left to follow, and it walks to the nearest enemy. Here the program does tell it where that enemy is, even unseen.

Otherwise it does not see everything. An enemy must be within about 55 degrees to either side and 180 meters, with nothing in between, or be heard close by, or show on the motion tracker. After noticing something, the bot waits for a person's reaction time, about a quarter to half a second. An enemy that its shots do not hurt is left alone for a while.

### Giving each bot a skill and a character

**Understood** · [`k_bot_skill`](../../port/sdk/online/campaign_bot_skill.h#L17), [`bot_aim_at`](../../port/sdk/online/campaign_bots_aim.inl#L46)

How well a campaign bot aims depends on the mission's difficulty, not on a setting of its own. There are four levels, from Easy to Legendary. [`k_bot_skill`](../../port/sdk/online/campaign_bot_skill.h#L17) says how fast a bot can turn, and a second table says how unsteady its hand is.

[`bot_aim_at`](../../port/sdk/online/campaign_bots_aim.inl#L46) never looks exactly at the enemy. It aims at where the enemy was a moment ago, moved forward by its speed and by the time the shot needs to arrive. A slow wander is added on top. The wander grows when the enemy crosses the view and just after the bot was hit. With nobody to shoot at, the bot looks towards whoever hit it, a dot on the tracker, or the way it is going, and turns more slowly.

Each bot also has a character worked out from its name: bolder or more patient, and fond of closer or longer fights. The same name plays the same way every time.

### Rules for keeping the group together

**Understood** · [`campaign_leash`](../../port/sdk/online/campaign_bot_tactics.h#L71), [`bot_squad_update`](../../port/sdk/online/campaign_bots_squad.inl#L39)

[`bot_squad_update`](../../port/sdk/online/campaign_bots_squad.inl#L39) watches the people six times a second. It works out who the bots should stay with, whether that person is walking or in a fight, and where the marines are. A person counts as fighting when they fire at an enemy in front of them, or are hit by one. With several people, the bots go to the one who needs help. Whoever a person or a marine shoots at becomes known to all bots.

[`campaign_leash`](../../port/sdk/online/campaign_bot_tactics.h#L71) then says how far a bot may stray. In calm moments that is about 24 meters, or about 16 when the leader is moving, and then it comes back to within about eight to twelve. In a fight it is more, up to about 60 meters if the bot has somebody to shoot at from where it is.

The same file has the rules for sharing out enemies. A bot prefers a near one, one that attacks it and one that is almost beaten. It avoids one that several others already shoot at. Two bots who fight the same enemy can take turns: one fires while the other moves. The rules are plain sums without any game code, so they can be tested on their own.

### Knowing the level: places to stand, dangers and supplies

**Understood** · [`bot_world_update`](../../port/sdk/online/campaign_bots_world.inl#L336)

Campaign levels were built for the Covenant, and the bots make use of that. The level's designers marked the spots where enemies stand and take cover. [`bot_world_update`](../../port/sdk/online/campaign_bots_world.inl#L336) collects up to 4,096 of those from the parts of the level that are loaded, and the bots use them too. No spots had to be made by hand for the bots.

It also keeps three short lists that all bots share. The first is dangers: grenades about to go off and enemy vehicles driving at someone. The second is things to pick up: weapons and grenades on the ground. The third is where each enemy was last seen or heard. An enemy that has not been noticed for 15 seconds is forgotten.

A bot only runs from a danger it could fairly know about. It must have seen it in front of it, or heard it close by. A grenade behind a wall does not count, unless it is closer than about seven meters.

### Choosing where to stand

**Understood** · [`bot_post_choose`](../../port/sdk/online/campaign_bots_posts.inl#L135)

[`bot_post_choose`](../../port/sdk/online/campaign_bots_posts.inl#L135) compares the marked spots much as the Covenant do. First comes a cheap comparison by distance: near the group but not on top of anyone, at the right range for the weapon, and a short walk away. The best fourteen stay in the list.

Up to eight of those are then tested for cover. The test uses the same check of sight that the Covenant use, once standing and once crouched. A spot where the bot is hidden when it crouches but can shoot when it stands is best for a fight. One that is hidden either way is best for recovering. A spot is left out when somebody stands there or is on the way to it, when a grenade is near, or when the bot recently failed to reach it.

The spot it already has gets a bonus, so the bot does not run back and forth between two that are equally good.

### Finding the way and getting unstuck

**Understood** · [`bot_route_plan`](../../port/sdk/online/campaign_bots_route.inl#L437)

The bots walk over the same hidden map that guides the Covenant. [`bot_route_plan`](../../port/sdk/online/campaign_bots_route.inl#L437) uses the game's own search on it, with its smoothing of corners and its way around crates, vehicles and people.

That map leaves gaps for a player. The Covenant climb with an animation, while a player must jump. So the file works out where to stand for each climb and when to press jump. It also remembers the path the leader really walked. Where the map has no way, the bot follows that trail. It never walks blindly in a straight line. A shortcut must be short, clear and have ground under it.

A bot that hardly moves for two thirds of a second counts as held up. It hops over something low or steps to a free side, and plans a new way around the place. After four such tries, or eight seconds without getting nearer, it gives up that goal and picks another.

### Weapons, grenades and aim assist

**Understood** · [`bot_grenade_arc`](../../port/sdk/online/campaign_bots_combat.inl#L87)

Nothing here is a table of weapon names. The code reads each weapon's range, magazine and blast from the game's own data, so it also works for weapons on other maps. From this a bot decides which of its two weapons to use and whether one on the ground is better.

It throws a grenade at two or more enemies close together, at a big enemy, at one who just hid, or when its gun is empty. [`bot_grenade_arc`](../../port/sdk/online/campaign_bots_combat.inl#L87) uses the game's own sums to find a throw that lands there. The grenade must be in hand and the arm turned before it is thrown.

[`bot_aim_assist`](../../port/sdk/online/campaign_bots_combat.inl#L235) gives the bot's shots the same help that a player's shots get. The pull that moves a controller player's view towards the enemy is not used, because the bot turns by its own rules. Before shooting or throwing, the bot checks that no player is in the way or near the blast. This check looks at people and other bots, not at marines.

### Vehicles, mission markers and equipment

**Understood** · [`campaign_ride`](../../port/sdk/online/campaign_bots_orders.inl#L242)

A bot gets into the leader's vehicle when a seat is free, and prefers the gun. [`campaign_seek_seat`](../../port/sdk/online/campaign_bots_orders.inl#L138) also makes sure that two bots do not run to the same seat. If the bot has not reached the seat after six seconds, it leaves that vehicle alone for ten.

[`campaign_ride`](../../port/sdk/online/campaign_bots_orders.inl#L242) handles driving, flying and the guns. A bot follows the leader's vehicle. With a person on board, it only drives towards a marker that the mission shows on the screen at that moment. It never looks up later goals. The way ahead is checked with a few straight lines, not planned, so narrow or winding roads are hard for it. A mounted gun fires only when the barrel itself points at the enemy, since it turns more slowly than the eye.

The file also lets a bot press a switch next to the shown marker. It uses equipment at a sensible time, for example a bubble shield when its own shield is low.

## Tools shared by all bots

### Working out what a piece of equipment does

**Understood** · [`bot_classify_equipment`](../../port/sdk/online/bot_equipment.inl#L28)

Halo 3 has many kinds of equipment, such as the bubble shield, the power drain and the trip mine. [`bot_classify_equipment`](../../port/sdk/online/bot_equipment.inl#L28) looks at an item's own data and works out which kind it is. It does not go by the name. It also notes how far its effect reaches, how far it can be thrown and how useful it is to have.

Both the multiplayer bots and the campaign bots use this. They decide with it whether to fetch an item and when to use it. Because the answer comes from the item's data, it also works for items on downloaded maps.

### Understanding short spoken orders

**Understood** · [`port_bot_command_parse`](../../port/sdk/online/bot_commands.c#L163), [`port_bot_command_grammar`](../../port/sdk/online/bot_commands.h#L7)

A player can tell a bot what to do, for example "follow me", "get in" or "take the gun". [`port_bot_command_parse`](../../port/sdk/online/bot_commands.c#L163) turns the recognized words into one order. It works with a fixed list of words. There are orders to cancel, get out or in, hand over the wheel, take the gun, wheel or passenger seat, cover, follow, hold and go. "Everyone" or "team" addresses all bots on the team.

Much of what people say in a match is not meant for a bot. So a sentence with more than fourteen words, or more than three unknown ones, is ignored. "I'll follow you" is ignored too, because it says what the speaker will do.

[`port_bot_command_grammar`](../../port/sdk/online/bot_commands.c#L256) gives the speech recognizer in `port/sdk/xhv/bot_voice.c` a list of the usual phrases for these orders, so that it listens for those only. A few more words are understood if they arrive as text. The multiplayer bots then carry out the order.

## What is remembered about bots

### Bots with their own rank and record

**Understood** · [`port_bot_profiles_request`](../../port/sdk/online/bot_profiles.c#L190), [`port_custom_bot_target`](../../port/sdk/online/bot_profiles.h#L21)

Each of this project's multiplayer bots has a fixed player number of its own. The server keeps EXP, skill and wins under that number, as it does for people. So a bot met today has the rank it earned yesterday.

[`port_bot_profiles_request`](../../port/sdk/online/bot_profiles.c#L190) fetches these records in the background, so the game does not wait. It asks for up to sixteen bots at once and asks again after three minutes. It remembers 256 bots and then replaces the oldest. If the server does not answer, the game keeps what it had. Without a sign-in it asks for nothing.

[`port_custom_bot_target`](../../port/sdk/online/bot_profiles.h#L21) is a small rule in the same file. It says how many bots a custom game gets: never more than there are free places among sixteen, and none when no person is there.

### Recognizing bots that others run

**Understood** · [`port_bot_is_known`](../../port/sdk/online/bot_registry.c#L191)

Other projects also play Halo 3 on the internet, and some have bots of their own. Such a bot looks like a person. [`port_bot_is_known`](../../port/sdk/online/bot_registry.c#L191) keeps a list of their names in the file `known_bots.txt`. It starts with 13 names and holds up to 512. A name that begins with "[BOT] " always counts as a bot, and [`port_bot_learn`](../../port/sdk/online/bot_registry.c#L208) adds new ones by itself when several players with almost the same address are in one lobby, as a computer full of bots looks.

The game uses the list for three things. It does not choose such a bot as host when a person could do it. If the host's search is set to people only, such bots are put out of the group. With "delay", a group that has them in it waits up to 45 seconds for more people. When places are filled, they still count as people. This project's own bots are recognized by their player number and are not in the file.

### Counting how bots use a map

**Understood** · [`s_bot_research`](../../port/sdk/online/bot_research.h#L5)

This is a small set of counters for one match: how often bots started a jump, a drop, a climb or a lift, and how many arrived. It also counts how often a bot got held up on its way, and whether it was moving again within five seconds. The multiplayer bots fill it, and the totals go into the match summary when the player shares those. It holds sums only, never a position or a path. It shows whether the bots get around a map at all.
