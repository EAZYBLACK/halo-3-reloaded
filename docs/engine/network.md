# How online play works

This page follows a player from the lobby to a shared match and back, across the 172 files in `tu/networkinglibxbox/`. Look up a single file in [the networking file reviews](network-reviews.md). Four areas have detailed pages of their own: [shots and damage](shot-registration.md), [packet timing of a burst](br-delivery.md), [position corrections](position-corrections.md) and [ammo and scores](multiplayer-network.md).

A **machine** is one copy of the game and can have up to four players. The **host** is the machine that decides what really happened. The **leader** is the player who controls the lobby; it is often the host's player, but it does not have to be.

## The short version

1. Machines join a **session**: a numbered list of members and 47 shared settings. Only the host may change either. Everyone else asks.
2. The host moves the session through stages: lobby, starting, in game, results. Every machine follows the stage, not a direct order.
3. In a match, each machine sends its players' controls to the host. The host runs the real game and sends back what changed.
4. A packet has room for only part of what changed. Objects close to a player go first, and so do characters and vehicles in the middle of a zoomed-in view.
5. A lost packet is never sent again as it was. One-time events are repeated. Objects are sent with their newest state.
6. Everything that arrives waits in a queue and is applied at one fixed point of the game step. That is also what a film records.

## One frame

[`network_receive`](../../tu/networkinglibxbox/network_globals.cpp#L251) reads all packets. The game then takes a step. [`network_send`](../../tu/networkinglibxbox/network_globals.cpp#L265) updates the sessions and sends new packets. [`network_update`](../../tu/networkinglibxbox/network_globals.cpp#L523) does the slower work: life cycle, matchmaking, downloads, bans, statistics and voice. Other machines apply what they received at the start of their next step, so even a perfect connection adds some delay.

## What is in a packet

A connection between two machines is one channel. When a packet arrives or is lost, [`c_network_channel::update_packet_delivery`](../../tu/networkinglibxbox/network_channel.cpp#L212) tells every part that had data in it. Voice travels in the same packet but outside the game's part. One packet can carry at most 1,264 bytes, and its parts are always written in this order:

| Part | What it carries | If the packet is lost |
| --- | --- | --- |
| Header | Packet number and which packets arrived | The next packet reports again |
| Messages | Joining, settings, stages, synchronous steps | Sent again, in order, until confirmed: [`c_network_message_queue::handle_fragment`](../../tu/networkinglibxbox/network_message_queue.cpp#L535) |
| Events | Shots, damage effects, medals | Sent again until delivered or too old: [`c_replication_event_manager_view::mark_packet_delivered`](../../tu/networkinglibxbox/replication_event_manager_view.cpp#L340) |
| Objects | Position, health, weapon, score | The newest value is sent, not the old one: [`c_replication_entity_manager_view::notify_packet_retired`](../../tu/networkinglibxbox/replication_entity_manager_view.cpp#L595) |
| Controls | Aim, movement, buttons | Replaced by newer controls |

[`c_network_connection::get_packet_event`](../../tu/networkinglibxbox/network_connection.cpp#L402) decides that a packet is lost: when it is too old, or when enough later ones were confirmed.

Messages come first, so a burst of them leaves less room for shots and positions.

## How much and how often

[`c_network_observer::channel_should_send_packet`](../../tu/networkinglibxbox/network_observer.cpp#L1991) decides when each machine gets its next packet and how large it may be. It starts from what [`network_bandwidth_update`](../../tu/networkinglibxbox/network_bandwidth.cpp#L36) learned in earlier matches and tests upwards: send more for a while, and keep the increase only if the ping stays level. When the line is congested, every machine gets less, and the affected ones lose most.

Inside that size, [`c_replication_scheduler::write_to_packet`](../../tu/networkinglibxbox/replication_scheduler.cpp#L88) fills the packet. It sorts everything the events, objects and controls would like to send into one list and tries the 256 most important. [`simulation_calculate_entity_update_priority`](../../tu/networkinglibxbox/simulation_priority.cpp#L113) rates an object by two things:

- **Relevance.** Full for the player's own body. For other objects it falls with distance, the same in every direction. A character or vehicle in the middle of a zoomed-in view stays high, however far away it is. Some short events, such as the mark of a shot, follow another rule: full near the player or at the point of aim, and nothing behind the player unless it is close.
- **Waiting time.** An object that has waited longer than its limit goes to the top, so nothing is forgotten.

This is why a distant fight looks rougher than a close one on the same connection, and why zooming in on a player makes them smoother.

## Two ways to share a game

| | Synchronous | Distributed |
| --- | --- | --- |
| Used for | Original campaign co-op, films | Multiplayer, and predicted co-op on PC |
| What is sent | Everyone's controls for each step | What changed in the world |
| Who calculates the game | Every machine, exactly the same | The host. Others predict their own player |
| Delay | Your own controls wait for the host | Your own movement is immediate |
| One slow machine | Everybody waits | Only that machine suffers |
| If two machines disagree | The game is reported as out of sync and stops | The host's version replaces the other |
| Joining a running game | The whole game state is copied | Objects are created one by one |

[`c_simulation_watcher::setup_view`](../../tu/networkinglibxbox/simulation_watcher.cpp#L731) opens the link of the right kind for each machine, and [`c_simulation_view::handle_remote_establishment`](../../tu/networkinglibxbox/simulation_view.cpp#L441) takes it through its steps. The map must be identical in both.

The synchronous kind compares a random number after each step. That finds a disagreement but does not say what caused it.

## How an object reaches another machine

1. The host creates an object. [`simulation_entity_type_from_object_creation`](../../tu/networkinglibxbox/simulation_game_entities.cpp#L115) decides whether it is networked and as which kind.
2. Each step, [`c_simulation_entity_database::process_pending_updates`](../../tu/networkinglibxbox/simulation_entity_database.cpp#L301) compares it with the last copy and marks the parts that differ.
3. For each machine, the parts wait until they are important enough for a packet.
4. The other machine puts the update in a queue with [`c_simulation_queue::allocate`](../../tu/networkinglibxbox/simulation_queue.cpp#L86). [`simulation_queue_entity_update_apply`](../../tu/networkinglibxbox/simulation_world.cpp#L2381) applies it at the fixed point of the step.
5. The object's own rules decide how it is applied. A crate moves only when it is more than half a unit away or clearly turned another way. A player's own body follows the [correction rules](position-corrections.md).
6. When the host removes the object, it stays in the list until every machine has confirmed.

[`simulation_gamestate_entity_get_object_index`](../../tu/networkinglibxbox/simulation_gamestate_entities.cpp#L146) connects the network's number to the local object. The two numbers are different things, and mixing them up gives effects on the wrong object.

## One shot, from both sides

1. The shooter's machine fires at once and shows the shot. It sends an event that says where the shot went.
2. The host receives the event, checks that the weapon could fire, and launches the shot itself. Only this shot can do damage.
3. If it hits, the host changes health and shields and sends the [visible result of the damage](network-reviews.md#showing-damage-the-host-has-decided) as another event.
4. The new health follows separately, as an object update. The kill message and the score are separate again.

So a hit marker, a shield break, a death and a point on the scoreboard come in four different pieces and can arrive at different moments. [Shots](shot-registration.md) and [scores](slayer-reviews.md) have the details.

## Sessions

The game keeps three sessions: the **squad** (the lobby), the **group** (everyone in a matchmade game) and one used while moving to another squad.

- **Members.** Up to 16 machines and 16 players. [`c_network_session_membership::build_membership_update`](../../tu/networkinglibxbox/network_session_membership.cpp#L1061) sends only changes, with a checksum. A machine whose list does not match leaves and starts its own session.
- **Settings.** [`c_network_session_parameters::register_parameters`](../../tu/networkinglibxbox/network_session_parameters.cpp#L840) lists all 47, and who may ask to change each: anyone, only the leader, or only the host. Large ones, such as the game type and the Forge map, travel in pieces of 128 bytes and count only when complete.
- **Joining.** [`c_network_session::can_accept_join_request`](../../tu/networkinglibxbox/network_session.cpp#L1856) checks that this machine is the host, then privacy, each player and room. [`network_join_queue_update`](../../tu/networkinglibxbox/network_join.cpp#L867) looks after the line: up to 31 requests wait, and one more makes the least suitable leave.

### When the host leaves

If the host leaves in the normal way, [`c_network_session::idle_host_handoff`](../../tu/networkinglibxbox/network_session_state.cpp#L754) chooses the best machine with [`network_session_host_compute_peer_score`](../../tu/networkinglibxbox/network_session_host.cpp#L78) and hands over first. If it disappears, [`c_network_session::idle_election`](../../tu/networkinglibxbox/network_session_state.cpp#L625) asks everyone whom they can still reach, and the machine reached by most wins.

The new host then has to take over the running game. [`c_replication_entity_manager::make_all_local`](../../tu/networkinglibxbox/replication_entity_manager.cpp#L108) marks every object as its own with a new reuse number, and the objects are promoted at the next step. Its version of the match becomes the true one, so anything the old host had not sent yet is lost.

## From lobby to match

Every machine is in one of 18 states, run by [`c_life_cycle_state_manager::update`](../../tu/networkinglibxbox/life_cycle_manager.cpp#L147). A custom game uses five of them:

| State | What happens |
| --- | --- |
| Lobby | The leader's machine counts down ([`c_life_cycle_state_handler_pre_game::leader_update_countdown`](../../tu/networkinglibxbox/life_cycle_handler_pre_game.cpp#L259)). The host stops the count or starts the game at zero ([`c_life_cycle_state_handler_pre_game::host_update_countdown`](../../tu/networkinglibxbox/life_cycle_handler_pre_game.cpp#L286)). Maps already load in the background |
| Starting | [`c_life_cycle_state_handler_start_game::update`](../../tu/networkinglibxbox/life_cycle_handler_start_game.cpp#L195) fixes the player list, then the host, then the random seed and rules version |
| In game | [`life_cycle_in_game_initialize_options_from_session`](../../tu/networkinglibxbox/life_cycle_handler_in_game.cpp#L466) turns the settings into the game's options |
| Results | [`c_life_cycle_state_handler_end_game_write_stats::update`](../../tu/networkinglibxbox/life_cycle_handler_end_game_write_stats.cpp#L189) writes and sends the results. The host waits at most 30 seconds |
| Leaving | [`c_life_cycle_state_handler_leaving::update`](../../tu/networkinglibxbox/life_cycle_handler_leaving.cpp#L46) closes the session or changes squad |

Matchmaking has eleven states:

1. **Prepare.** Check the squad, and choose to search only, or to search and accept others as well.
2. **Search.** [`c_matchmaking_seeker::update_online_session_search_initiate`](../../tu/networkinglibxbox/logic_matchmaking_seeker.cpp#L690) widens skill and latency limits step by step. [`c_session_tracker::update_qos_receive`](../../tu/networkinglibxbox/logic_session_tracker.cpp#L455) measures the groups it finds. [`network_matchmaking_compute_session_desirability`](../../tu/networkinglibxbox/logic_matchmaking_desirability.cpp#L391) scores them.
3. **Fill.** [`c_life_cycle_state_handler_matchmaking_assemble_match::ready_to_lockdown`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_assemble_match.cpp#L223) decides when the group is complete. The team picker, limited by [`c_game_teams::get_maximum_team_imbalance`](../../tu/networkinglibxbox/network_team_picker.cpp#L243), only tests here that fair teams are possible; the teams are made in the next step.
4. **Register.** Each machine registers with the service and writes a "did not finish" result, which stays only for those who leave.
5. **Best host, map and veto.** One chance to change host, then loading, then one vote. When the vote goes against the game, the next one is loaded without another vote.
6. **Play, save results, and stay together or search again.**

The weights and limits come from the downloaded network configuration and the playlist, not from the code. A change on the server can alter matchmaking without a new version of the game.

## Voice

Voice shares the game's packets. [`c_voice_observer::update`](../../tu/networkinglibxbox/voice_observer.cpp#L1065) decides who may hear whom: teammates in the headset, and anyone within 9.5 units from where the speaker stands. [`c_voice_routing::get_voice_route_by_peer_mask`](../../tu/networkinglibxbox/voice_routing.cpp#L162) sends to as many machines as the connection allows and passes the rest through one chosen machine, the repeater.

## Online services

| Need | How it works | Start at |
| --- | --- | --- |
| Playlists, settings, messages | The server's list gives each file's hash. A file is downloaded only when no copy with that hash is on disk | [`c_http_buffer_downloader::get_data`](../../tu/networkinglibxbox/network_http_buffer_downloader.cpp#L85) |
| Bans, highest skill, access | One file per player and one per machine | [`network_banhammer_update_controllers`](../../tu/networkinglibxbox/network_banhammer.cpp#L785) |
| EXP and skill | Read before a match, written after it | [`network_leaderboard_write_stats_internal`](../../tu/networkinglibxbox/network_leaderboard.cpp#L1254) |
| Match reports | One upload at a time. The server must answer `DONE` | [`network_webstats_submit_buffer`](../../tu/networkinglibxbox/network_webstats.cpp#L107) |
| File Share | One transfer at a time at the main menu. Continues after a restart | [`c_online_file_manager::update`](../../tu/networkinglibxbox/online_files.cpp#L713) |
| Which server to use | The one with the fewest failures | [`c_online_lsp_manager::get_best_server_index`](../../tu/networkinglibxbox/online_lsp.cpp#L169) |

A server for this game has to send a `Content-Length` with every reply, because [`c_http_client::do_work`](../../tu/networkinglibxbox/http_client.cpp#L153) treats a reply without one as a failure.

On PC, the port supplies the layer below these files: `port/sdk/online`, `port/sdk/xam`, `port/sdk/xhv` and `port/sdk/kernel`. The files here ask for "Xbox Live" and the port answers.

## Where to look

| Question | Start at |
| --- | --- |
| Why can this player not join? | [`c_network_session::can_accept_join_request`](../../tu/networkinglibxbox/network_session.cpp#L1856), then the reason in [`network_join_queue_update`](../../tu/networkinglibxbox/network_join.cpp#L867) |
| Why was a connection closed? | The reason in [`c_network_message_connect_closed::encode`](../../tu/networkinglibxbox/network_messages_connect.cpp#L58) |
| Why was a player dropped from the game but not the lobby? | [`c_simulation_view::kill_view`](../../tu/networkinglibxbox/simulation_view.cpp#L762) |
| Why did this machine become host? | [`network_session_host_compute_peer_score`](../../tu/networkinglibxbox/network_session_host.cpp#L78) |
| Why is that player jumping about? | [Position corrections](position-corrections.md), then [`simulation_calculate_entity_update_priority`](../../tu/networkinglibxbox/simulation_priority.cpp#L113) |
| Why did a hit not count? | [Shots and the host](shot-registration.md) |
| Why is an object missing on one machine? | [`simulation_entity_type_from_object_creation`](../../tu/networkinglibxbox/simulation_game_entities.cpp#L115), then its state in [`c_replication_entity_manager_view::build_outgoing_requests`](../../tu/networkinglibxbox/replication_entity_manager_view.cpp#L701) |
| Why is a mode's timer or flag state wrong? | [What is sent for each game mode](network-reviews.md#what-is-sent-for-each-game-mode) |
| Why does the search take so long? | [`c_matchmaking_quality::submit_to_webstats`](../../tu/networkinglibxbox/life_cycle_matchmaking_quality.cpp#L24) records the time in each step |
| Why did a co-op game stop with "out of sync"? | [`simulation_update_encode`](../../tu/networkinglibxbox/simulation_encoding.cpp#L766) holds the compared number |
| Why does a playlist change not arrive? | [`c_network_storage_manifest::get_entry_state`](../../tu/networkinglibxbox/network_storage_manifest.cpp#L27), refreshed every 15 minutes |
| Why can I not hear somebody? | [`c_voice_availability::update_local_outgoing_player_masks`](../../tu/networkinglibxbox/voice_availability.cpp#L73) |

## Names that mislead

Several names in this source were recovered or shared between functions with the same machine code. Read the body before trusting them.

| Name | What it really means |
| --- | --- |
| `game_is_cooperative` | A film is playing |
| `simulation_starting_up` | A game is running with a map |
| `minimum_score` for servers | The number of failed connections after which a server is no longer chosen |
| `maximum_voice_repeater_players` | The largest team with an open microphone |
| `stats_write`, `language_filter`, `country_code_filter`, `gamerzone_filter` in a playlist | Voice rules before, during and after the match, and forced push-to-talk |
| `map`, `score`, `kills` in the leaderboard code | Penalty, EXP, unranked games played |
| `minimum` and `maximum` skill of a group | The other way round |
| `network_time_since` in `network_time.cpp` | Marks when a joining player has caught up |

## Open questions

These look odd in the source. None was compared with the Xbox code or seen in play, so none is a confirmed bug.

- [`network_session_update_team_assignments`](../../tu/networkinglibxbox/network_session_interface.cpp#L2153) reads the entry before its list when a player has no team wish.
- [`network_join_flush_join_queue`](../../tu/networkinglibxbox/network_join.cpp#L1035) tells only the first party in the line that it was cleared, once for each party.
- [`c_network_session_membership::remove_peer`](../../tu/networkinglibxbox/network_session_membership.cpp#L184) gives leadership to the machine that joined last, where the one waiting longest might be expected.
- [`voice_xenon_remote_stop`](../../tu/networkinglibxbox/voice_xenon.cpp#L936) calls the function that starts a remote speaker.
- [`network_storage_queue_update`](../../tu/networkinglibxbox/network_storage_queue.cpp#L191) no longer transfers anything, although the older storage items still hand it work.
- Forge's shared state is written in the Infection file and read in the Forge file.
- [`c_simulation_oddball_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_oddball.cpp#L100) sends the place where a ball appears only if that place is the exact middle of the map. The reader takes "not sent" to mean the middle, so the test seems to be the wrong way round.
- [`c_life_cycle_state_handler_matchmaking_find_match::update_joining`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_find_match.cpp#L263) measures the wait for answers from a value that is already an elapsed time, so the wait counts as over at once.
- [`c_life_cycle_state_handler_end_game_write_stats::update`](../../tu/networkinglibxbox/life_cycle_handler_end_game_write_stats.cpp#L189) ends its 30-second wait after a custom game by reading a mark that only matchmade games set. By that check the host itself has not finished, so it would leave its own session instead of removing the slow machine.

## Evidence limits

All of this comes from reading the source at this revision, on the PC branch. No match, server or packet was examined for this page. Limits, times and weights that come from the downloaded configuration are described, not measured. The port's own layer under `port/` is outside `tu/` and is not covered by these ratings.
