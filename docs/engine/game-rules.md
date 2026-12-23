# How a multiplayer match works

This page follows a match from its rules to its result: rounds, modes, spawning, medals, Forge, checkpoints and films. Look up a single file in [the match file reviews](game-rules-reviews.md). Slayer scoring has [its own page](slayer-reviews.md), and so do [kill credit](death-credit.md) and [mission scripts](campaign.md).

A **game type** is the complete set of rules of a match. A **mode** is one of the ten kinds of game, such as Oddball. The **host** is the machine that decides.

## The short version

1. A game type is one block of numbers. It is checked every time it comes in from outside, and impossible values go back to a default.
2. A round has three states: playing, over, and changing to the next. Only the host moves from one to the other.
3. A mode only fills in what is special about it. Spawning, respawn timers, lives, rounds and the clock are shared by all.
4. Modes report events. The words, sounds and medals for an event are data, chosen for each player.
5. A checkpoint is a plain copy of the game's memory. A film is the start of the game plus every input since.

## One step of the rules

[`game_engine_update`](../../tu/blamlibxbox/game_engine.cpp#L3839) runs once per game step, in this order:

| Order | Step | Start at |
| --- | --- | --- |
| 1 | The round clock and its announcements | [`game_engine_update_after_game_update_state`](../../tu/blamlibxbox/game_engine.cpp#L2630) |
| 2 | The announcer's queue | [`game_engine_update_multiplayer_sound`](../../tu/blamlibxbox/game_engine_multiplayer_sounds.cpp#L184) |
| 3 | Clean up dropped weapons, and bring back weapons and vehicles | [`c_candy_spawner::update`](../../tu/blamlibxbox/game_engine_candy_monitor.cpp#L256) |
| 4 | Teleporters | [`teleporter_update_players_in_area`](../../tu/blamlibxbox/game_engine_teleporters.cpp#L397) |
| 5 | Each player: the traits that apply now, time alive, and leaving a vehicle they may not use | [`game_engine_update_player`](../../tu/blamlibxbox/game_engine.cpp#L2558) |
| 6 | The mode's own rules | The `update` of the mode's file |
| 7 | Is there a winner? | [`game_engine_check_for_round_winner`](../../tu/blamlibxbox/game_engine.cpp#L2362) |
| 8 | Turn events into words, sounds and medals | [`game_engine_events_update`](../../tu/blamlibxbox/game_engine_simulation.cpp#L351) |

## A round

| State | Lasts | What happens |
| --- | --- | --- |
| Playing | Until there is a winner | The map is set back, lives are handed out and the clock starts |
| Over | 5 seconds | Statistics stop. The mode is told to finish |
| Changing | 1 second | The round number goes up, then a new round starts |

A round ends for one of four reasons, tested in this order: time ran out, fewer than two sides have anyone alive or still able to come back, the mode itself says so, or somebody has the points. A machine that only [predicts](network.md#two-ways-to-share-a-game) never decides this. The clock itself asks the mode how much time is left, which is how "one more flag carry" can hold back the end.

The match ends when the set number of rounds is played, when a side has won enough of them, when only one side is left because the others have gone, or after 32 rounds. All of that is in [`game_engine_end_round_with_winner`](../../tu/blamlibxbox/game_engine.cpp#L1082).

Time calls come at 30, 15, 5 and 1 minutes and at 30 and 10 seconds.

## What each mode adds

| Mode | How points are made | Values when nothing else is set |
| --- | --- | --- |
| Capture the Flag | Standing on foot in your own goal with an enemy flag | Dropped flag returns after 30 s, or 5 s with a defender next to it |
| King of the Hill | Each full second in the hill | 100 points, hill moves every 30 s in a fixed order |
| Oddball | Each full second with the ball | 200 points, ball returns after 30 s |
| Assault | The bomb goes off. The one who planted it gets the point | 3 points; arming, disarming and fuse 5 s each |
| Territories | One point per territory held | 30 s to capture, then locked |
| VIP | Only what the game type says | 15 points, every team has a VIP |
| Juggernaut | Killing the Juggernaut, or killing as one | 15 points, no teams |
| Infection | A survivor kills a zombie. Infecting somebody gives nothing unless the game type says so | Two zombies at first |
| Forge | None | One round without a clock, everybody may edit |
| Slayer | [Its own page](slayer-reviews.md) | |

Details that explain what players see:

- Scoring per second starts from the moment you enter or pick up. Passing the ball around quickly earns nothing.
- Counts such as arming, disarming and returning a flag run backwards when you leave. They do not start again from zero.
- In Territories, two players capture a third faster and three half as fast again. A fourth adds nothing.
- The hill moves in a fixed order unless the game type says random, and never to the same place twice in a row.

## Coming back to life

[`game_engine_find_best_player_respawn_object_index`](../../tu/blamlibxbox/game_engine_spawning.cpp#L165) does this for one player:

1. Collect up to 256 points that the player's team may use. At the start of a round these are the starting points plus the normal ones.
2. If there are none, take any point.
3. Give each a score. Teammates, enemies, places where teammates just died, and objectives near it make it better or worse ([the influences](vitality-reviews.md)).
4. Go through them from best to worst, and take the first with free room for a body. A single point is used without that test.

If somebody appears at an odd place, the question is therefore either "which points were allowed" or "what was near the better ones".

## From an event to a medal

A mode only says "flag taken by this player". [`game_engine_events_update`](../../tu/blamlibxbox/game_engine_simulation.cpp#L351) waits 0.15 seconds, or two seconds for two kinds of event, so that several can be put in order. Then it looks up a response for each player: the one who did it, the one it happened to, their teams, or anyone. The response holds the text, the announcer line, the sound and the medal. Announcer lines wait in a queue of five, and a line that is five seconds late is dropped.

## Weapons and vehicles that return

Every place that makes an object has a timer. Whether it starts when the object has been moved or only when it is destroyed is set in the map. A dropped weapon disappears only when nobody is within 3 units, nobody within 8 units looks at it and its time is over. A vehicle must also be empty and stand still.

## Forge

A Forge map is a list with room for 640 objects: those of the original map, changed or not, and the added ones. At the start of a match the removed ones are not created, the others get their place from the list, and new ones are added ([a Forge map](world-reviews.md#a-forge-map)). While editing, only the machine of the player who holds an object moves it. Every other change is a request to the host.

## Checkpoints and films

| | Checkpoint | Film |
| --- | --- | --- |
| Holds | A copy of the game's memory, just under 8 MB | The state at the start, then every input |
| Going back | Copy it back | Load the nearest copy before that moment and run forward from there |
| Can fail when | The checksum is wrong | The version of the game computes something else |
| Start at | [`game_state_save`](../../tu/blamlibxbox/game_state.cpp#L457) | [`saved_film_update_recording`](../../tu/blamlibxbox/saved_film.cpp#L2290) |

Two checkpoints are kept. After five deaths within eight seconds of one, the older is used. Because a film is played by running the game again, a film is also a test: if a change to the rules makes an old film end differently, the change was not harmless.

## Where to look

| Question | Start at |
| --- | --- |
| Why did the round end? | [`game_engine_should_end_round`](../../tu/blamlibxbox/game_engine.cpp#L754) |
| Why does the clock stand still? | [`c_ctf_engine::get_time_left_in_ticks`](../../tu/blamlibxbox/game_engine_ctf.cpp#L1711) and the same function in the other modes |
| Why was this rule not accepted? | [`c_game_variant::copy_from_and_validate`](../../tu/blamlibxbox/game_options.cpp#L9862), then [`c_game_engine_base_variant::validate`](../../tu/blamlibxbox/game_engine_traits.cpp#L399) |
| Why did I spawn here? | [`game_engine_find_best_player_respawn_object_index`](../../tu/blamlibxbox/game_engine_spawning.cpp#L165) |
| Why did this weapon not come back? | [`c_candy_spawner::update`](../../tu/blamlibxbox/game_engine_candy_monitor.cpp#L256) |
| Why was there no medal or announcer? | [`find_event_response`](../../tu/blamlibxbox/game_engine_simulation.cpp#L444), then [`game_engine_update_multiplayer_sound`](../../tu/blamlibxbox/game_engine_multiplayer_sounds.cpp#L184) |
| Why was there no achievement? | [`game_conditions_allow_achievement`](../../tu/blamlibxbox/game_achievements.cpp#L53) |
| Why can this player not be thrown out? | [`game_grief_can_boot_betrayer`](../../tu/blamlibxbox/game_grief.cpp#L81) |
| Why this map in this playlist? | [`multiplayer_game_hopper_pick_random_game_entry`](../../tu/blamlibxbox/multiplayer_game_hopper.cpp#L324) |
| Why will this film not play? | [`saved_film_determinism_version_compatible`](../../tu/blamlibxbox/saved_film.cpp#L1536) |

## Names that mislead

| Name | What it really means |
| --- | --- |
| `game_engine_get_team_rounds_won`, `game_engine_get_player_kills` | The score, for the round or for the whole match once it is finished |
| `game_engine_get_winning_status` | The number of rounds won |
| `game_engine_update_after_game_update_state` | Updates the clock during a round |
| `game_engine_handle_time_messages` | Awards a medal |
| `teleporter_update`, `teleporter_update_players` | Move a player in and out of editing in Forge |
| `campaign_metagame_get_player_count_scale` | The score factor for the difficulty |
| The built-in list `king` | Assault. `vip` is Infection and `infection` is VIP |
| `game_engine_ctf_traits.cpp` | Also holds the network packing of Oddball |
| `game_engine_oddball_traits.cpp` | Also reads the built-in rules of Slayer and packs the options that all modes share |
| `game_engine_assault_traits.cpp` | Also reads those of Juggernaut |
| `game_engine_juggernaut_traits.cpp` | Also checks and reads those of VIP |

| `event->multikill` in campaign scoring | The victim was stunned by an EMP |

## Open questions

These look odd in the source. None was compared with the Xbox code or seen in play, so none is a confirmed bug.

- In King of the Hill, a kill from inside the hill adds one to the same statistic twice ([`c_king_engine::player_killed_player`](../../tu/blamlibxbox/game_engine_king.cpp#L726)).
- [`c_ctf_engine::validate_team_designator_for_new_map`](../../tu/blamlibxbox/game_engine_ctf.cpp#L1081) fills in goals and flag stands with the two kinds the other way round from [`c_ctf_engine::initialize_for_new_round`](../../tu/blamlibxbox/game_engine_ctf.cpp#L326).
- [`game_engine_player_is_nearby`](../../tu/blamlibxbox/game_engine_candy_monitor.cpp#L931) takes a distance but always uses 3 units. Its only caller also asks for 3.
- [`game_grief_can_boot_betrayer`](../../tu/blamlibxbox/game_grief.cpp#L81) is told which player it is about but does not use it.

## Evidence limits

This comes from reading the source at this revision. No match was played for it. Points, times and medals that belong to a game type or to the map's data are only named here when the code itself holds a value. The scoring steps of Juggernaut and Infection were not followed as far as those of the other modes.
