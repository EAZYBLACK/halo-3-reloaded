# Networking file reviews

One entry per file for the 150 networking files that no other page rates. [How online play works](network.md) shows how they fit together. The other 22 are rated in [the gameplay reviews](gameplay-reviews.md), [the unit reviews](unit-reviews.md) and the pages they link to.

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" marks what this port changed; everything else describes the original code as reconstructed here.

## Sending and receiving packets

### Starting the network

**Understood** · [`transport_initialize`](../../tu/networkinglibxbox/transport.cpp#L81)

Start-up turns on the console's network layer, sockets and quality checks, then tells every system that registered through [`transport_register_transition_functions`](../../tu/networkinglibxbox/transport.cpp#L44). Shut-down tells the session layer first, so sessions close before their sockets do. "Network available" means the cable or link is up; it does not mean the internet or the service can be reached.

### Comparing two addresses

**Understood** · [`transport_address_equivalent`](../../tu/networkinglibxbox/transport_address.cpp#L30)

An address is valid only with a known length and a non-empty value. The comparison takes an argument that says whether ports should count, but does not use it: ports are never compared.

### The socket layer

**Understood** · [`transport_endpoint_create`](../../tu/networkinglibxbox/transport_endpoint_winsock.cpp#L50)

Thin wrapper over UDP, voice-and-data and TCP sockets. Sockets never wait. A failed send is reduced to three results: unreachable, try again later, or another error, and the packet layer acts only on "unreachable". A failed read is only "try again later" or "another error".

### Addresses and keys

**Understood** · [`transport_security_initialize`](../../tu/networkinglibxbox/transport_security.cpp#L75)

Holds this machine's secure address, creates the key pair of a hosted session, and turns another machine's secure address into one a socket can use. Two machines count as the same when their machine identifiers match. Only when one has no identifier are the hardware-style address and the network address compared, and a missing network address is not held against them. On PC the platform layer below supplies these services, so console encryption cannot be concluded from this file.

### Measuring a connection before joining

**Understood** · [`transport_qos_get_target_status`](../../tu/networkinglibxbox/transport_qos.cpp#L142)

[`transport_qos_target_new`](../../tu/networkinglibxbox/transport_qos.cpp#L81) probes up to 64 machines at once and keeps up to 32 attempts. Each result gives probes sent and received, lowest and middle ping, both bandwidths, and a small data block the other machine chose to publish. Matchmaking reads that block to learn about a session without joining it.

### Two sockets and what each carries

**Understood** · [`network_link_create_endpoint`](../../tu/networkinglibxbox/network_link.cpp#L383)

The link owns one socket for connection-less messages and one for game connections with voice. [`c_network_link::process_packet_internal`](../../tu/networkinglibxbox/network_link.cpp#L284) finds the connection by the sender's address, gives the game part to it and the voice part to the voice queue. One packet can carry at most 1,264 bytes. Up to 32 connections are serviced each pass, starting from a different one each time so none is always last.

### One connection to one machine

**Understood** · [`c_network_channel::update_packet_delivery`](../../tu/networkinglibxbox/network_channel.cpp#L212)

A connection goes from closed to connecting, established and connected. Each packet is shared by its clients in a fixed order: connection header, reliable messages, then game state. The receiver reads them in the same order. When a packet is acknowledged or given up on, [`c_network_channel::update_packet_delivery`](../../tu/networkinglibxbox/network_channel.cpp#L212) tells the reliable messages, the game state and the observer. Game state is held back until both sides agree the connection carries it.

### Numbering packets and finding losses

**Understood** · [`c_network_connection::get_packet_event`](../../tu/networkinglibxbox/network_connection.cpp#L402)

Every packet has a sequence number and reports which recent packets arrived. A packet counts as lost when it is too old, or when enough later ones were acknowledged. It is not sent again here: each client decides what to do about its own data. Ping is measured only from the packet an acknowledgement names directly. With 127 packets unanswered, no more can be numbered and the connection fails.

### Messages that must arrive

**Understood** · [`c_network_message_queue::handle_fragment`](../../tu/networkinglibxbox/network_message_queue.cpp#L535)

Session messages are split into 32-byte pieces, sent in order and resent until acknowledged, with a checksum over the whole message. A full queue, a bad checksum or a message that cannot be read closes the connection instead of skipping the message. PC additions keep the piece lists safe when memory runs out.

### Messages outside a connection

**Understood** · [`c_network_message_gateway::send_message_directed`](../../tu/networkinglibxbox/network_message_gateway.cpp#L55)

Pings, searches and join requests go to an address without a connection. Several for the same address share a packet. Nothing confirms or resends them, so the systems that use them repeat them on a timer.

### The list of message types

**Understood** · [`c_network_message_type_collection::encode_message`](../../tu/networkinglibxbox/network_message_type_collection.cpp#L14)

Each type has a name, a minimum and maximum size, and functions to write and read it. A message starts with 8 bits of type and 16 bits of size. An unknown type or a size outside its limits is rejected before its reader runs.

### Sending each message to its session

**Understood** · [`c_network_message_handler::handle_election`](../../tu/networkinglibxbox/network_message_handler.cpp#L328)

Messages about a session are matched to it by its identifier. Only the host's word counts for its members and settings, and only members may ask for a change ([`c_network_message_handler::handle_parameters_request`](../../tu/networkinglibxbox/network_message_handler.cpp#L291)). Messages of a running game go to the link they came in on. PC additions keep the bots of a match when its host changes.

### Opening and closing a connection

**Understood** · [`c_network_message_connect_closed::encode`](../../tu/networkinglibxbox/network_messages_connect.cpp#L58)

Request, refuse, establish and closed. Both machines choose a 32-bit identifier, so a late message from an earlier connection cannot close the present one. A closure carries one of 20 reasons.

### Ping and local search messages

**Understood** · [`c_network_message_broadcast_reply::encode`](../../tu/networkinglibxbox/network_messages_out_of_band.cpp#L76)

Ping and pong carry an identifier and a time. A local search carries a protocol number and a random value; the reply repeats that value, so a machine can ignore answers to somebody else's search, and adds the squad status shown in the server list.

### The test message, reused

**Understood** · [`network_message_test_encode`](../../tu/networkinglibxbox/network_messages_test.cpp#L11)

Retail sends only a flag and a number. On PC a longer form carries the campaign's script commands to predicted co-op players, handled in [`simulation_campaign_state_receive`](../../tu/networkinglibxbox/simulation_campaign_state.cpp#L957).

### Deciding when and how much to send

**Understood** · [`c_network_observer::channel_should_send_packet`](../../tu/networkinglibxbox/network_observer.cpp#L1991)

The observer owns every connection. For each one it decides whether a packet is due and how large it may be, using the packet rate and bandwidth allowed for that player. [`c_network_observer::handle_packet_event`](../../tu/networkinglibxbox/network_observer.cpp#L2929) keeps an average ping, its variation and the losses, and sets how long a packet may stay unanswered. [`c_network_observer::stream_update`](../../tu/networkinglibxbox/network_observer.cpp#L408) raises the allowance in trials: it sends more for a while, keeps the gain if ping stays level, and returns to the old value if ping rises. Congestion lowers the allowance of every connection, the affected ones most. It also records whether bad quality was the host's or a client's.

### Remembering how good this connection is

**Understood** · [`network_bandwidth_update`](../../tu/networkinglibxbox/network_bandwidth.cpp#L36)

After hosting an online match, two results are kept: the most data sent without trouble and the level at which trouble began. Up to eight of each, together with service measurements, give the estimate used for the next match, with extreme values trimmed. From the estimate the game works out how many machines this one could host, from 1 to 16. The number is used to compare hosts. No place was found that enforces it as a limit. PC starts from 2 Mbit/s until something has been measured.

### Rates over recent time

**Understood** · [`c_network_time_statistics::initialize`](../../tu/networkinglibxbox/network_statistics.cpp#L24)

One counter covers a period split into 20 parts, so old traffic leaves gradually. Another covers a fixed number of recent events. Several traffic figures come from these two, but the loss and bandwidth figures that decide how much may be sent use their own simple counts.

### The session clock

**Understood** · [`network_session_time_get_time`](../../tu/networkinglibxbox/network_time.cpp#L42)

Session time is this machine's clock plus the offset agreed with the host. It returns 0 when the session or the offset does not exist. The other function here, [`network_time_since`](../../tu/networkinglibxbox/network_time.cpp#L24), despite its name marks when a joining player finished catching up.

### Memory reserved for networking

**Understood** · [`network_memory_initialize`](../../tu/networkinglibxbox/network_memory.cpp#L568)

Everything is reserved once: the link, the observer with its 32 connections, the three sessions, the views of other players and a fixed heap. A full pool therefore makes a join or a message fail instead of taking memory from the game.

## Sessions: who is here and what was agreed

### Messages about who is in the lobby

**Understood** · [`c_network_message_player_add::encode`](../../tu/networkinglibxbox/network_messages_session_membership.cpp#L63)

Adding, removing and refusing players, changing their settings, removing a machine, and handing over leadership. The membership update sends only what changed since a numbered earlier state, with checksums of both; a complete one is sent to a new member.

### Messages about lobby settings

**Understood** · [`c_network_message_parameters_update::encode`](../../tu/networkinglibxbox/network_messages_session_parameters.cpp#L41)

The host sends an update: a mask of settings that were cleared, a mask of settings that follow, then their values. Everyone else sends a request: a mask of the settings it wants changed, then their values. Each of the 47 settings writes itself.

### Joining, leaving and changing host

**Understood** · [`c_network_message_election::encode`](../../tu/networkinglibxbox/network_messages_session_protocol.cpp#L373)

Contains the join request with every machine and player that wants to come, its refusal, and leaving, removal, host hand-over and host election. A join request also carries each player's rank and record, so the host can judge the party before accepting it. Clock agreement uses two stages of timestamps.

### Agreeing to share a game

**Understood** · [`c_network_message_view_establishment::encode`](../../tu/networkinglibxbox/network_messages_simulation.cpp#L8)

Both sides report how far they are, in six steps, with an identifier for the attempt. The acknowledgement message lists which of 16 player slots are valid and which are in the game. A later identifier makes messages from an earlier attempt invalid.

### Messages for lockstep games

**Understood** · [`network_message_synchronous_encode_update`](../../tu/networkinglibxbox/network_messages_simulation_synchronous.cpp#L262)

Campaign co-op and films use these. A player sends button and stick actions with a number; the host sends the combined update of everyone's actions; the player reports the last one received. A joining player gets the whole game state in checked pieces of at most 8 KB. An update is refused while no map is running.

### The list of machines and players

**Understood** · [`c_network_session_membership::get_next_peer`](../../tu/networkinglibxbox/network_session_membership.cpp#L325)

Up to 16 machines with up to 4 players each. Only the host changes the list; [`c_network_session_membership::build_membership_update`](../../tu/networkinglibxbox/network_session_membership.cpp#L1061) sends the differences. A client applies them and compares a checksum of its result. If anything differs it drops the session and starts its own, since the two lists can no longer be trusted. When the leader leaves, [`c_network_session_membership::remove_peer`](../../tu/networkinglibxbox/network_session_membership.cpp#L184) gives leadership to the machine that joined last. A change of members also stops a running countdown.

### Lobby settings, shared by the host

**Understood** · [`c_network_session_parameters::update`](../../tu/networkinglibxbox/network_session_parameters.cpp#L1000)

[`c_network_session_parameters::register_parameters`](../../tu/networkinglibxbox/network_session_parameters.cpp#L840) lists all 47 settings and who may ask to change each: anyone, only the leader, or only the host itself. The host sends every machine the settings it does not have yet, at most 6 KB at a time. Small settings travel whole. The game type, the map variant and film options travel in 128-byte pieces with a checksum and take effect only when complete.

### Who may change a lobby setting

**Understood** · [`c_network_session_parameter_base::change_request_allowed`](../../tu/networkinglibxbox/network_session_parameters_base.cpp#L29)

Three checks shared by all settings: only the host may set a value directly, anyone may read it once it exists, and a request is allowed for everyone, for the leader or for nobody. All need a session that is up.

### How each setting is written

**Understood** · [`network_session_parameter_types_register`](../../tu/networkinglibxbox/network_session_parameter_types.cpp#L146)

A table that gives each of the 47 settings its writer, reader and size. Settings of the same shape share a writer, so its name can describe a different setting. All machines must have the same table, which makes it part of the protocol.

### One piece of a large setting

**Understood** · [`network_session_encode_chunked`](../../tu/networkinglibxbox/network_session_parameters_chunked.cpp#L9)

A piece number of 9 bits and 128 bytes of data. Piece 0 also carries the number of pieces, the total size and the checksum. The reader checks that the numbers are positive; the limits for each setting are applied by its owner.

### Sharing a Forge map

**Understood** · [`c_network_session_parameter_map_variant::encode_update`](../../tu/networkinglibxbox/network_session_parameters_map_variant.cpp#L55)

The host accepts only map variants of version 12 that pass validation. Anything else is replaced by the default layout of the chosen map, or of the default multiplayer map, instead of being refused. Players therefore see a standard map when a file is damaged or too old.

### Sharing which film to watch

**Understood** · [`saved_film_decode`](../../tu/networkinglibxbox/network_session_parameters_film.cpp#L24)

Sends the film's kind, file name, title, campaign, map, difficulty and length. Only the choice of film is shared here; its contents follow by another route. The reader checks that the message is complete, not that the kind is a known one.

### Reading which session is being left

**Understood** · [`ui_game_mode_decode_function`](../../tu/networkinglibxbox/network_session_parameters_ui.cpp#L13)

Despite its name, this reads the 64-bit identifier of the session in the messages for leaving one. The menu mode itself is a small number, read in the general settings file.

### Finding a machine's secure address

**Understood** · [`transport_secure_address_retrieve`](../../tu/networkinglibxbox/network_session_helpers.cpp#L17)

Turns a socket address back into the secure address used by membership. System link addresses on another platform are built from the plain network address; console addresses ask the network layer.

### One session, step by step

**Understood** · [`c_network_session::idle`](../../tu/networkinglibxbox/network_session.cpp#L2537)

The game keeps three sessions: the squad, the matchmaking group and one used while moving to another squad. Each step runs the work of its present state, then removes machines that no longer answer, sends membership and settings, and handles joins. [`c_network_session::can_accept_join_request`](../../tu/networkinglibxbox/network_session.cpp#L1856) decides who may enter: the caller must reach the host, privacy must allow it, there must be room, and every player must be acceptable. A host that wants to leave first tries to hand the session to somebody else. PC additions make room for a person by removing bots, and can limit groups that look like bot servers.

### Losing and choosing a host

**Understood** · [`c_network_session::idle_election`](../../tu/networkinglibxbox/network_session_state.cpp#L625)

When the host disappears, members send each other the list of machines they can still reach. Once all have answered or timed out, the machine reached by most becomes host; a tie goes to the lowest address. A planned change is different: [`c_network_session::idle_host_handoff`](../../tu/networkinglibxbox/network_session_state.cpp#L754) waits for measurements, picks the best candidate, collects confirmations and then hands over. Each step has a time limit, and a candidate that does not answer is dropped from the choice.

### Picking the best host

**Understood** · [`c_network_session::does_peer_have_gamestate`](../../tu/networkinglibxbox/network_session_host.cpp#L39)

[`network_session_host_compute_peer_score`](../../tu/networkinglibxbox/network_session_host.cpp#L78) adds points for being host already, for how many others the machine can reach, for the number of players its bandwidth supports, for lower ping, for holding the running game, and for an open connection type. The weights depend on the situation, such as matchmaking or a game in progress. PC additions never choose a bot, avoid groups of machines behind one address when a healthy other machine exists, and can print every score with `HALO3_NET_LOG`.

### Acting on session messages

**Understood** · [`c_network_session::handle_election`](../../tu/networkinglibxbox/network_session_message.cpp#L459)

The other side of the state file: each function checks the sender, checks that the present state allows the message, and changes state. [`c_network_session::handle_host_reestablish`](../../tu/networkinglibxbox/network_session_message.cpp#L288) accepts a new host only during an election, when that machine was announced, or when the old host stopped answering. [`c_network_session::handle_time_synchronize`](../../tu/networkinglibxbox/network_session_message.cpp#L123) sets the clock offset to the average of the two directions.

### What this machine tells the lobby

**Understood** · [`network_session_interface_update`](../../tu/networkinglibxbox/network_session_interface.cpp#L2615)

The layer between the menus and the sessions. It sends this machine's name, connection quality, map loading progress and content to the host at a limited rate, and turns menu choices into setting requests. [`network_session_update_team_assignments`](../../tu/networkinglibxbox/network_session_interface.cpp#L2153) gives everyone their own team in free-for-all, and otherwise follows each player's choice and fills the smallest team in use. It also starts loading the chosen map while the lobby is still open. One count there reads an entry before the start of its list when a player has no wish; this can miscount the teams in use.

### Keeping the service's copy up to date

**Understood** · [`managed_session_create_host`](../../tu/networkinglibxbox/network_managed_session.cpp#L278)

The online service holds its own record of each hosted session: players, open places and host. This file keeps a wanted and an actual version, and sends one difference at a time, since each is a separate request. Local bots are left out of the player list. A new host needs a new record, so a change of host is prepared here first and then committed or cancelled.

### Joining and the waiting line

**Understood** · [`network_join_queue_update`](../../tu/networkinglibxbox/network_join.cpp#L867)

A join first creates the local side of the new session and waits for the host's answer. Only when it is accepted does the machine leave its old session and swap the two; after a refusal it keeps the old one. The host puts requests in a line with room for 31, tells each it is waiting, and in matchmaking takes the most suitable party first instead of the earliest. The last step maps about 30 refusal reasons onto the messages a player can see. When the line is cleared, [`network_join_flush_join_queue`](../../tu/networkinglibxbox/network_join.cpp#L1035) notifies the first entry once for each party waiting; the others are not told and give up on their own timer.

### Making fair teams

**Understood** · [`c_game_teams::get_maximum_team_imbalance`](../../tu/networkinglibxbox/network_team_picker.cpp#L243)

The largest and most skilled party goes first, then each next party to the smallest and weakest team. If the sizes do not work and the playlist allows it, parties are split: first those spread over several machines, then any. Finally, swaps between teams that reduce the skill difference are kept. The starting team is random.

### The network part of each frame

**Understood** · [`network_update_online_users`](../../tu/networkinglibxbox/network_globals.cpp#L426)

[`network_receive`](../../tu/networkinglibxbox/network_globals.cpp#L251) reads packets before the game advances and [`network_send`](../../tu/networkinglibxbox/network_globals.cpp#L265) runs the sessions, the observer and the connections after it. [`network_update`](../../tu/networkinglibxbox/network_globals.cpp#L523) is the slower part: life cycle, matchmaking, file downloads, bans, statistics, voice and presence. Each pass uses one fixed time, so everything in it agrees on the clock. This is the place to see the order in which network systems run.

## The life cycle: from lobby to match and back

### The states a player moves through

**Understood** · [`c_life_cycle_state_manager::update`](../../tu/networkinglibxbox/life_cycle_manager.cpp#L147)

Everything between the main menu and a match is one of 18 states: none, lobby, starting, in a game, saving results, leaving, joining, and eleven for matchmaking. This manager runs the present state and performs the change to the next one. States act on two shared values, the mode of the squad session and the mode of the group session, so the host changes a mode and every member's machine follows. If a session is lost or a needed setting is missing, the manager passes that to the state, which normally returns to the lobby or to searching. [`c_life_cycle_state_handler::pick_teams_for_group_internal`](../../tu/networkinglibxbox/life_cycle_manager.cpp#L934) builds the matchmaking teams used by several states.

### The three sessions behind the menus

**Understood** · [`network_life_cycle_create_local_squad`](../../tu/networkinglibxbox/network_life_cycle.cpp#L581)

This file owns the state manager and its three sessions, and gives the rest of the game simple questions and commands: which session is active, whether files may download now, how far matchmaking has got, and stopping a search. Stopping is a request from the party leader to the host; other members cannot cancel for everybody.

### Offline or between sessions

**Understood** · [`c_life_cycle_state_handler_none::enter`](../../tu/networkinglibxbox/life_cycle_handler_none.cpp#L11)

The state before a lobby exists. Entering it disconnects any session that was being joined and closes the waiting line for joins.

### The lobby and its countdown

**Understood** · [`c_life_cycle_state_handler_pre_game::host_update_countdown`](../../tu/networkinglibxbox/life_cycle_handler_pre_game.cpp#L286)

The leader takes one second off the countdown at a time by asking the host to change it. At zero the host checks again that the game can start and changes the session mode to setup, or to matchmaking for a playlist. A new start error or a cancelled start stops the countdown. [`c_life_cycle_state_handler_pre_game::update_for_state_transition`](../../tu/networkinglibxbox/life_cycle_handler_pre_game.cpp#L392) then holds each machine in the lobby until its own map is ready, and leaves the session if that map failed to load.

### Fixing the start of a custom game

**Understood** · [`c_life_cycle_state_handler_start_game::check_host`](../../tu/networkinglibxbox/life_cycle_handler_start_game.cpp#L96)

The host records who is playing, may pass hosting once to a better machine, and then chooses the random seed, game number, language and rules version that every machine must share. Only then does it change the mode to in-game. This is where a PC co-op host picks the original or the predicted network mode, after waiting for the other machines to say what they support.

### Running a custom game, campaign or film

**Understood** · [`life_cycle_in_game_initialize_options_from_session`](../../tu/networkinglibxbox/life_cycle_handler_in_game.cpp#L466)

At the start this turns the session settings into the options the simulation is created with, and refuses the game if one is missing. While playing, the host watches for the end of the game, a request to quit, and machines that report they must leave. If the simulation stops, [`life_cycle_handle_simulation_abort`](../../tu/networkinglibxbox/life_cycle_handler_in_game.cpp#L264) shows the reason and allows a short time to recover before the game ends. A change of map within a session restarts this step without leaving the state.

### Saving results after a custom game

**Understood** · [`c_life_cycle_state_handler_end_game_write_stats::update`](../../tu/networkinglibxbox/life_cycle_handler_end_game_write_stats.cpp#L189)

The service is told the game started and ended, statistics are written when the mode asks for them, and the host sends the full results. The squad returns to the lobby when all machines report they are finished. After 30 seconds the host stops waiting, so one stuck machine cannot hold the lobby. That check reads a mark which only matchmade games set. It seems that the host then leaves the session itself instead of removing the slow machine (see [open questions](network.md#open-questions)).

### Leaving and switching squads

**Understood** · [`c_life_cycle_state_handler_leaving::update`](../../tu/networkinglibxbox/life_cycle_handler_leaving.cpp#L46)

Leaving asks the session to close properly and then goes to a new lobby or to no lobby. Joining leaves the old squad and makes the prepared target session the active one; if the join failed, a new local squad is created with the same type of game. A player who joins during the after-match screen returns to that screen. On PC, bots leave with their host first, because they cannot take over the session.

### Running a matchmade game

**Understood** · [`c_life_cycle_state_handler_in_match::update`](../../tu/networkinglibxbox/life_cycle_handler_in_match.cpp#L143)

The same as a custom game with the playlist's rating rules added: ranked or social, team game, and the values used to update skill. Leaving this state while the match is still running stops the simulation on this machine. If the game cannot continue, the machine takes its own group to the results instead of waiting for others.

### Saving results after a matchmade game

**Understood** · [`c_life_cycle_state_handler_end_match_write_stats::update`](../../tu/networkinglibxbox/life_cycle_handler_end_match_write_stats.cpp#L175)

Every machine writes its results, both sessions are marked as ended, and the group host sends the full report. The after-match screen starts when all machines are finished. Results are skipped when the game was not finalised or nobody here is online. The time limit works as it does for custom games: machines that are too slow are removed from the group.

### After the match: party up or search again

**Understood** · [`c_life_cycle_state_handler_post_match::update_group_host`](../../tu/networkinglibxbox/life_cycle_handler_post_match.cpp#L725)

A shared countdown starts once all machines have loaded the screen. Those who want to stay together are grouped, the best host among them is chosen, and at zero the others join that machine's squad; a failed join shows a message and the squad continues alone. Before the next search, the squad waits for new statistics for every player, but only for a limited time. A leader who has been idle too long sends the squad back to the lobby.

## Matchmaking

### Preparing a search

**Understood** · [`c_life_cycle_state_handler_matchmaking_start::determine_matchmaking_find_match_role`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_start.cpp#L194)

The squad checks that everyone may play the playlist, then takes one of two roles: only look for groups, or look and also accept others. Originally this is a random choice weighted by party size, and a machine with a strict connection only looks. On PC the second role is the normal one, unless Bot Backfill refuses bot groups, so small numbers of players find each other sooner. A squad that already has enough players always takes the second role.

### Following the party leader

**Understood** · [`c_life_cycle_state_handler_matchmaking_find_match_client::update_for_state_transition`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_find_match_client.cpp#L23)

Only the squad host searches. The other machines wait here and follow the host's changes of mode. If this machine becomes squad host, it starts the search again.

### Looking for a group

**Understood** · [`c_life_cycle_state_handler_matchmaking_find_match::update_joining`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_find_match.cpp#L263)

A search is meant to run until enough groups have answered or a delay has passed. As written, the delay counts as passed at once, because an elapsed time is used as if it were a clock time. So the best group known so far is asked to accept the whole squad. A refusal marks that group as unsuitable and the next is tried. Once the widest stage of the search has lasted the playlist's maximum time, the squad starts again in the role that also accepts others, with the widest search. A machine with a strict connection stops with a message instead.

### Looking and accepting at once

**Understood** · [`c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update_gathering`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_find_and_assemble_match.cpp#L218)

The squad hosts a group others can join while it continues to search. It will not ask to join another group while a party is waiting in its own line or has already joined. When it does join another group, it closes its own first. Whichever happens first, both sides continue to building the match. PC bots may be added here if nobody is waiting.

### Filling the match

**Understood** · [`c_life_cycle_state_handler_matchmaking_assemble_match::ready_to_lockdown`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_assemble_match.cpp#L223)

The group closes when it is full. With enough players to start, it closes after the playlist's early-start time or its give-up time, whichever ends first. If teams cannot be made at the give-up time, [`c_life_cycle_state_handler_matchmaking_assemble_match::get_peer_mask_to_evict_for_team_balance`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_assemble_match.cpp#L571) removes parties, smallest first and never the host's, until fair teams are possible. Four games are then picked from maps everyone has. On PC, a party without a map in common is asked to leave instead of ending the group, and the Bot Backfill delay can hold places for people.

### Agreeing who is in the match

**Understood** · [`c_life_cycle_state_handler_matchmaking_arbitration::update`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_arbitration.cpp#L651)

Each machine registers with the service, the host last, and the registered list must match the group. The host fixes teams and checks that a machine can host; some playlists need one on two different teams. Each machine then compares recent opponents to limit repeated rewards. After that the host records who is playing, and each machine writes a first result that counts if the player leaves. Any failure or timeout breaks up the group and the search starts again. Bots have no machine to register, so PC checks leave them out.

### Moving to the best host

**Understood** · [`c_life_cycle_state_handler_matchmaking_select_host::update`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_select_host.cpp#L83)

The group host gets one chance to pass the group to a better machine, using the scoring in the session code. The machine that hosts at the end also becomes group leader, and the group continues when all machines have settled.

### Veto, download and loading

**Understood** · [`c_life_cycle_state_handler_matchmaking_prepare_map::request_next_game_and_map`](../../tu/networkinglibxbox/life_cycle_handler_matchmaking_prepare_map.cpp#L232)

The host downloads the rules and map layout of the first picked game, checks them against the expected hash, and shares them. Players vote on a veto once, for the first game that loads. It needs more than half of the players, not counting PC bots, and the game that replaces it is final. A failed download or load also moves to the next game. The second time machines fail to load a map, they are removed. The final countdown starts only when every machine has the map, rules and layout.

### A record of how the search went

**Understood** · [`c_matchmaking_quality::submit_to_webstats`](../../tu/networkinglibxbox/life_cycle_matchmaking_quality.cpp#L24)

The states above fill one record with the time in each step, connection results, vetoes and the reason the search stopped. It is sent to the server when a match ends or a search fails. This is the record to read for real search times.

### Describing a group to other groups

**Understood** · [`network_session_build_matchmaking_composition`](../../tu/networkinglibxbox/logic_matchmaking_composition.cpp#L663)

This summarises a session: number of players and parties, skill, average rating, connection type, good hosts, and the party sizes that could still join and leave fair teams. It fails with a specific reason if statistics are missing, a player is busy, skills are too far apart, or teams cannot be made. The two skill fields have reversed names in the source: the `minimum` holds the highest player and the `maximum` the lowest. On PC the permitted skill distance is widened in quiet playlists, and bots are left out when that distance is judged.

### Which group to join

**Understood** · [`network_matchmaking_compute_session_desirability`](../../tu/networkinglibxbox/logic_matchmaking_desirability.cpp#L391)

First come rules that must hold: size, skill distance, connection types and possible teams, and also latency or language if a player asked for that. The rest is a score. Fuller groups, reaching the minimum number of players, long waits, similar skill and rank, the same language, the same style of play and low latency add to it. The host uses the same score to choose between waiting parties, so both sides agree on a good match. Nearly all weights come from the downloadable network configuration; PC adds a small fixed bonus for closer skill.

### Widening the search

**Understood** · [`c_matchmaking_seeker::update_online_session_search_initiate`](../../tu/networkinglibxbox/logic_matchmaking_seeker.cpp#L690)

A search goes through three stages, each with several steps: close skill, then more flexible, then nearly anything. The first stage widens skill, the second drops filters such as language, and the third widens both skill and latency. The last step repeats. Preferences keep a limit in place: best skill keeps skill, best connection keeps latency, language keeps language. PC starts near the end in playlists with 100 or fewer players, unless best skill was asked for, and measures a group again before rejecting it for latency.

### Measuring the groups that were found

**Understood** · [`c_session_tracker::update_qos_receive`](../../tu/networkinglibxbox/logic_session_tracker.cpp#L455)

Each group found is contacted twice: a short probe to see that it answers and is compatible, then a full measurement of latency and bandwidth. Failures are remembered for the search with a reason, so they are not asked again; if everything has failed, that memory is cleared. Results that get too old are measured again. The list is then sorted by the score above.

### Answering other people's measurements

**Understood** · [`c_session_qos_reply_manager::update`](../../tu/networkinglibxbox/logic_qos_reply_manager.cpp#L191)

A host publishes a small block that other machines receive when they measure it: lobby details for the server list, or the group's description for matchmaking. It is updated when it changes and removed when the machine stops hosting. The bandwidth for replies is limited, with a separate limit during a game. The same file measures this machine's own connection to the service, which gives the starting bandwidth value.

### Player values for service queries

**Understood** · [`managed_user_set_property`](../../tu/networkinglibxbox/logic_managed_user.cpp#L87)

Keeps the values the service needs for each local player, such as skill and playlist, and converts the game's own numbers for them to the service's. The values describe the group this machine offers, so that searches by other machines can find it. A search brings its own values.

### Registering for a match

**Understood** · [`network_arbitration_initiate`](../../tu/networkinglibxbox/network_arbitration.cpp#L32)

Starts the registration call for one session and keeps its status: none, running, done or failed. The arbitration state above reads that status each step.

### The server list

**Understood** · [`network_search_begin`](../../tu/networkinglibxbox/network_search.cpp#L158)

One set of places for a list of games. A local network search fills it, and the menu reads finished entries from here. An online search for open lobbies can also be started, but in this source it never adds an entry. The memory exists only while a list is open.

### Finding games on the local network

**Understood** · [`network_broadcast_search_update`](../../tu/networkinglibxbox/network_broadcast_search.cpp#L46)

Sends one message to the whole local network every two seconds and lists the replies. A game disappears after four seconds without a reply. When the list is full, a higher-priority game can replace another.

### Finding open lobbies online

**Understood** · [`network_recruiting_search_update`](../../tu/networkinglibxbox/network_recruiting_search.cpp#L13)

Runs the online version of the server list, which looks unfinished. It removes entries with no reply for ten seconds, but nothing in this source adds one.

### Searching for open lobbies

**Understood** · [`c_recruiting_seeker::update_online_session_search_initiate`](../../tu/networkinglibxbox/logic_recruiting_seeker.cpp#L244)

A simpler relative of the matchmaking search, using the same tracker and measurements. It performs up to 16 searches, then repeats the last one. It does not compare skill or join anything, and what it finds never reaches the menu's list in this source.

## Keeping every copy of the game the same

### Choosing what goes in the next packet

**Understood** · [`c_replication_scheduler::write_to_packet`](../../tu/networkinglibxbox/replication_scheduler.cpp#L88)

Events, object changes, and player and AI controls compete for each packet. Each lists what it would like to send. Up to 2,000 requests from all three are sorted together by priority, and at most 256 are tried. Each is written if it fits; one that does not fit is passed over, and smaller ones after it can still go. The finished packet holds the events first, then objects, then controls, whatever their priority was. This is why a busy fight delays unimportant objects instead of stopping the connection.

### The list of networked objects

**Understood** · [`c_replication_entity_manager::make_all_local`](../../tu/networkinglibxbox/replication_entity_manager.cpp#L108)

Holds up to 1,024 networked objects, each with a short reuse number so an old message cannot be applied to a new object in the same place. An object leaves the list only after every machine has confirmed its removal. When the host changes, the new host marks every object as its own, gives each a new reuse number and queues it for promotion.

### What one machine knows about each object

**Understood** · [`c_replication_entity_manager_view::notify_packet_retired`](../../tu/networkinglibxbox/replication_entity_manager_view.cpp#L595)

For each machine and object this keeps a state (unknown, waiting to be created, being created, known, being removed) and a list of the parts that changed since that machine was last told. When a packet is lost, a part is marked again only if a later packet did not already carry it. The next packet therefore holds the newest value, never the old one. An update for an object this machine does not know discards the packet; running out of memory ends the connection to that machine.

### Positions on a body

**Understood** · [`simulation_read_quantized_node_space_position`](../../tu/networkinglibxbox/replication_entity.cpp#L21)

A small part of the format: a point given relative to one bone of a body, so it stays on the same limb although the two machines animate slightly differently. The range is 3 units each way in one form and 0.7 in the other.

### One-time events, stored once

**Understood** · [`c_replication_event_manager::send_event`](../../tu/networkinglibxbox/replication_event_manager.cpp#L30)

A shot effect or a kill message is stored once and shared by all machines that need it. The stored copy is released when the last machine has received it or no longer needs it.

### Repeating events until they arrive

**Understood** · [`c_replication_event_manager_view::mark_packet_delivered`](../../tu/networkinglibxbox/replication_event_manager_view.cpp#L340)

An event is sent again after a lost packet until it is delivered or its cancel time passes. An event about an object the other machine does not know yet waits, and is cancelled if it waits longer than the configured limit. Some events also stop their object from being removed until they have been sent. [`c_replication_event_manager_view::build_outgoing_requests`](../../tu/networkinglibxbox/replication_event_manager_view.cpp#L114) applies these rules and asks each event for its priority.

### The exact form of player controls

**Understood** · [`player_motion_encode`](../../tu/networkinglibxbox/replication_encoding.cpp#L180)

Turns buttons, aim, movement, weapon choice, zoom and the aim-assist target into a few bytes: 13 bits for turning, 12 for looking up and down, 5 for each movement direction. A machine that predicts its own player also sends its position, speed and spin, and the host moves its copy toward them when the difference is small enough ([position corrections](position-corrections.md)). Every value is checked when it is read.

### How important an object is to one player

**Understood** · [`simulation_calculate_entity_update_priority`](../../tu/networkinglibxbox/simulation_priority.cpp#L113)

Priority rises with the time since the object was last sent and with how much it matters to the players on that machine. A player's own body matters fully. Other objects matter less the further away they are, in every direction alike, but a character or vehicle in the middle of a zoomed-in view stays high ([`simulation_calculate_entity_relevance`](../../tu/networkinglibxbox/simulation_game_internal.cpp#L182)). A more relevant object is due more often, and one past its maximum delay goes to the top. New objects, and above all the player's own projectiles, have their own range. PC adds priority for campaign vehicles that carry players. The numbers come from the network configuration.

### Finding what changed

**Understood** · [`c_simulation_entity_database::process_pending_updates`](../../tu/networkinglibxbox/simulation_entity_database.cpp#L301)

The game marks an object when something about it may have changed. For each marked object the host copies its networked facts, compares them with the previous copy, and marks the parts that differ for every machine. A receiving machine does not change its game directly: it stores the update as a queued item that is applied at a fixed point. An update for an object it does not know is thrown away. A new object for a place that is already in use replaces the old one if it is as new or newer, and is otherwise ignored.

### The queue between network and game

**Understood** · [`c_simulation_queue::allocate`](../../tu/networkinglibxbox/simulation_queue.cpp#L86)

Network changes wait here until the game step that applies them. The limits are fewer than 4,096 items, under 1,024 bytes for each, 128 KB in memory and 58 KB once packed for sending. A synchronous game and a film store the same queue with each step, so everything that came from outside the simulation is repeated exactly.

### Applying objects at the right moment

**Understood** · [`simulation_queue_entity_creation_apply`](../../tu/networkinglibxbox/simulation_queue_entities.cpp#L157)

Creations, updates, removals and promotions become queue items and are applied at one point of the game step. An update is read over a clean starting state, so parts that were not sent keep safe values and are not used. This is also how a film can show a network game without a network.

### Changes that affect the whole game

**Understood** · [`simulation_queue_game_global_event_apply`](../../tu/networkinglibxbox/simulation_queue_global_events.cpp#L92)

Winning, losing, saving, returning to a checkpoint, a change of host, players joining or leaving, and Forge's edits all go through the same queue. Nothing is added while a film plays, nor by a machine that only follows a synchronous host. Most Forge edits also require the player to have a body. On PC, clients of a predicted co-op campaign take the game's won and lost events from the host.

### Linking network objects to game objects

**Understood** · [`simulation_gamestate_entity_get_object_index`](../../tu/networkinglibxbox/simulation_gamestate_entities.cpp#L146)

A table of 2,048 places connects a network number to the object in this machine's game. Other code keeps the network number, because the object's own number can differ between machines and can change when an object is made again.

### Deciding who hears an event

**Understood** · [`c_simulation_event_handler::send_event`](../../tu/networkinglibxbox/simulation_event_handler.cpp#L172)

Sends one event to chosen machines with at most two objects attached. A machine receives it only when it already knows those objects, or when they are waiting to be removed for it. The event's own rules give its importance and how long it stays useful.

### Where each machine's players are looking

**Understood** · [`c_simulation_view_telemetry_provider::get_telemetry_for_for_view`](../../tu/networkinglibxbox/simulation_view_telemetry.cpp#L40)

Lists the position, aim and zoom of up to four players on one machine; importance is worked out from this. A dead player counts at their body, or at the player they are watching. It also rates the 16 player and 16 AI control channels in the same way.

### The game link to one machine

**Understood** · [`c_simulation_view::handle_remote_establishment`](../../tu/networkinglibxbox/simulation_view.cpp#L441)

The host has one link to each other machine; every other machine has a single link, to the host. Both sides move through the same steps with matching numbers before the game is shared, and the map must be identical. A machine that joins a synchronous game receives the whole compressed game state in pieces of 2,560 bytes with a checksum; in the other mode it receives the objects one by one. Every way a link can end has its own reason in [`c_simulation_view::kill_view`](../../tu/networkinglibxbox/simulation_view.cpp#L762). PC additions reopen links after a co-op reload and log why a campaign link was lost.

### Joining the lobby to the game

**Understood** · [`c_simulation_watcher::maintain_connection`](../../tu/networkinglibxbox/simulation_watcher.cpp#L902)

Watches the session's member list and makes the game match it: the host opens a link to each connected member and the others open one to the host. It takes or gives up authority when the host changes, and turns joins and departures into player updates. A returning player receives their old place, and if all places are used, the player who has been gone longest loses theirs. In a synchronous game it also makes the host wait when one machine falls far behind.

### Using the newest controls for each player

**Understood** · [`c_simulation_player::generate_action`](../../tu/networkinglibxbox/simulation_players.cpp#L52)

Each game step takes the most recent controls received for a player and repeats them if nothing new came, up to a configured time. The host also passes each player's movement to all other machines. Changes to a player's name, look or team are checked before they are applied, and in a free-for-all each player's number is their team.

### One game step, written down

**Understood** · [`simulation_update_encode`](../../tu/networkinglibxbox/simulation_encoding.cpp#L766)

The shared format of a synchronous step and of a film: step number, controls of up to 16 players and 16 AI, machines present, camera, timing, a random-number check and the two queues. Rounding a position could move it outside the level, so the writer tries the 14 neighbouring values and keeps one that stays inside.

## What is sent for each kind of object

### Which objects are networked

**Understood** · [`simulation_entity_type_from_object_creation`](../../tu/networkinglibxbox/simulation_game_entities.cpp#L115)

Chooses the network kind for a new object. Characters, vehicles, equipment, projectiles and devices always have one, and loose crates have one unless they exist only for physics. A weapon is networked unless it was made as a fixed part of another object. Fixed scenery is networked only in Forge or when it can be broken. Only the machine in charge of the game creates or updates these; the others follow.

### Showing damage the host has decided

**Understood** · [`c_simulation_damage_aftermath_event_definition::apply_game_event`](../../tu/networkinglibxbox/simulation_game_damage.cpp#L743)

The host works out the damage and sends its visible result: who caused it, direction, blast distance, body part, body and shield loss, and flags such as shield broken or killed at once. The receiving machine plays the reaction, the shield break and the death from this; it does not calculate the damage again. Separate messages cover a damaged section of a vehicle or structure, and broken glass. Values are rounded, so exact health still comes from the object's own state.

### Doors, lifts and switches

**Understood** · [`c_simulation_device_entity_definition::apply_device_position_update`](../../tu/networkinglibxbox/simulation_game_device_machines.cpp#L338)

Sends its own position and power, and the present position and power of the groups it belongs to, as fractions with 14 bits each. Touching a control is accepted only from a living player within 2 units of it. On PC, machines that turn all the time move a tenth of the way toward the host's position with each update instead of jumping, unless they are more than half a second of movement apart.

### Crates and loose objects

**Understood** · [`c_simulation_generic_entity_definition::apply_object_update`](../../tu/networkinglibxbox/simulation_game_generics.cpp#L378)

Sends the object's state and up to eight moving parts. The receiver changes a part only when it is more than half a unit away or turned clearly differently; otherwise its own physics continues. Small differences in where a crate rests on two machines are therefore normal. A second kind marks the object as rubbish that may be cleared away.

### Equipment

**Understood** · [`c_simulation_item_entity_definition::apply_object_update`](../../tu/networkinglibxbox/simulation_game_items.cpp#L281)

Adds whether the item lies still, has been deployed, is active, and who placed it. The receiver starts the active time at its own present time, so it can end slightly later than on the host. The person who placed it becomes the owner of any damage it does. An item attached to another object waits until that object exists on the same machine.

### Vehicles

**Understood** · [`c_simulation_vehicle_entity_definition::apply_object_update`](../../tu/networkinglibxbox/simulation_game_vehicles.cpp#L268)

Adds automatic turrets (on, firing, aim) and the time left when a power drain has disabled the vehicle. When the disabled time starts, the receiver resets the power of the driver's and gunner's seats to zero, so it has to build up again afterwards.

## What is sent for each game mode

### What every mode shares

**Understood** · [`c_simulation_game_engine_globals_definition::global_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_globals.cpp#L361)

One object per match carries the state of the mode. Six parts are common: team list, shared lives, current phase, game finished, round number and round timer. Messages such as medals and flag taken use a separate event, which is sent to a machine only when it knows every player named in it. A message about that machine's own player has full importance, and any other has none.

### What each player shares

**Understood** · [`c_simulation_game_engine_player_entity_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_player.cpp#L375)

Seventeen parts for each player: respawn time and place of death, the five sets of traits, waypoint, lives, vehicle ban, sitting out, who to respawn with, and the connection figures behind the scoreboard. A request to respawn with a teammate is accepted only while dead and never for yourself. Forge's requests are read here too.

### Slayer

**Understood** · [`c_simulation_slayer_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_slayer.cpp#L84)

Sends only the shared parts. Scores do not come from here; they have their own object.

### Capture the Flag

**Understood** · [`c_simulation_ctf_engine_globals_definition::entity_update_decode`](../../tu/networkinglibxbox/simulation_game_engine_ctf.cpp#L1978)

Adds the defending team, the time until sides change, and for each flag the return time, the reset time and whether it is away from home.

### Assault

**Understood** · [`c_simulation_assault_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_assault.cpp#L102)

Adds the defending team, and for each bomb its arming time, reset time, state (such as taken or armed) and who planted it. Four parts of the format are never used.

### Oddball

**Understood** · [`c_simulation_oddball_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_oddball.cpp#L100)

For up to five balls: time until it appears, reset time, holder, and seconds held. There is also room for where a ball appears, but the test for sending it looks the wrong way round (see [open questions](network.md#open-questions)).

### King of the Hill

**Understood** · [`c_simulation_king_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_king.cpp#L106)

Adds which of the 16 players are in the hill and the time until it moves. The position of the hill is not part of this message.

### Territories

**Understood** · [`c_simulation_territories_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_territories.cpp#L120)

For eight territories: owner, each team's capture time and state; also the defending team, sudden death time and grace period. Everything is sent when a machine joins.

### Juggernaut

**Understood** · [`c_simulation_juggernaut_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_juggernaut.cpp#L101)

Adds who the Juggernaut is, the short time before the next is chosen, and the zone to visit.

### VIP

**Understood** · [`c_simulation_vip_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_vip.cpp#L109)

Adds the VIP of each of eight teams, the destination zones and the defending team. Two of its 29 parts are never used.

### Infection

**Understood** · [`c_simulation_infection_engine_globals_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_infection.cpp#L168)

Adds who is a zombie, who was one at the start, who is in the safe haven, and the time until the haven moves. This file also contains the writer for Forge's shared state, although its reader is with the other Forge code.

### Forge

**Understood** · [`c_simulation_map_variant_group_entity_definition::entity_update_encode`](../../tu/networkinglibxbox/simulation_game_engine_sandbox.cpp#L287)

Sends placed objects in groups of eight, each with its position, its link to a real object, its properties and its budget. The link waits until that object is active on the other machine. Shared state adds each player's role, the object each is holding, and the money already spent.

## Voice

### Voice chat, once per update

**Understood** · [`voice_update`](../../tu/networkinglibxbox/voice_xenon.cpp#L623)

Works out whether the players are in a lobby, a match or after one, and applies the playlist's voice rules for that time. Then it registers up to 4 local and 15 remote speakers, sends microphone sound and updates mutes. The host chooses a **repeater**, a machine that passes voice on for others: one with an open connection to everybody and enough bandwidth, and preferably not the host. On PC the sound engine below is replaced by the port's own.

### Who can hear whom

**Understood** · [`c_voice_observer::update`](../../tu/networkinglibxbox/voice_observer.cpp#L1065)

The rules for match chat. Small groups have an open microphone and larger ones must press a button; the limit comes from the configuration. Teammates are heard in the headset. A living player is also heard by everyone within 9.5 units, from where they stand and quieter with distance. A dead player who has to press a button to talk is silent for 1.25 seconds; one with an open microphone is still heard by teammates. Dying while talking plays a cut-off sound to teammates.

### Who may receive this voice

**Understood** · [`c_voice_availability::update_local_outgoing_player_masks`](../../tu/networkinglibxbox/voice_availability.cpp#L73)

For each local speaker, takes all remote players and removes those who are muted, who muted them, or who may not use voice, then applies the rules above. In matchmaking, players with the alternate voice output setting talk and listen only to their team and their own party.

### Straight to a player or through the repeater

**Understood** · [`c_voice_routing::get_voice_route_by_peer_mask`](../../tu/networkinglibxbox/voice_routing.cpp#L162)

Voice goes directly to as many machines as the connection allows, own party first. The others, and machines that cannot be reached directly, receive it through the repeater. Two routing modes always use the repeater.

### Packing voice into game packets

**Understood** · [`c_voice_queue::encode_peer_voice_stream`](../../tu/networkinglibxbox/voice_queue.cpp#L189)

Sound travels in 10-byte pieces inside normal game packets. Each player has a queue of 16, and a full queue is emptied instead of building up delay. A piece sent to the repeater also says who should receive it. One byte marks team chat.

### Turning on a remote speaker

**Understood** · [`c_xenon_voice_engine::remote_player_start_processing_mode`](../../tu/networkinglibxbox/voice_engine_xenon.cpp#L12)

A single step: it tells the console's voice library to process chat sound for one remote player.

## Online services

### Signed in and online

**Understood** · [`online_local_xuid_is_online_enabled`](../../tu/networkinglibxbox/online_xenon.cpp#L80)

Keeps the sign-in facts of the four controllers. The machine counts as online when the network works, at least one of its players is signed in to the service, and the service says it is connected. It also reports how strict the connection is. On PC the port answers these questions instead of Xbox Live.

### The service's copy of a session

**Understood** · [`c_managed_session_overlapped_task::start`](../../tu/networkinglibxbox/online_session_xenon.cpp#L174)

One task carries out one of eight steps: create, delete, move host, change, add players, remove players, start and end. It also works out how many public and private places to advertise. The game starts a step and continues; the result is read later.

### Registering for a ranked match

**Understood** · [`online_arbitration_registration_get_result`](../../tu/networkinglibxbox/online_arbitration_xenon.cpp#L37)

Each machine registers and receives the list of machines and players the service saw, with a trust figure for each. Matchmaking compares that list with its own.

### Choosing one of Bungie's servers

**Understood** · [`c_online_lsp_manager::acquire_server`](../../tu/networkinglibxbox/online_lsp.cpp#L341)

Five services (title files, users, file share, web, debug) are offered by a list of servers. The manager reuses a connected server or takes the one with the fewest failed connections, and stops choosing one that has failed three times until the list is cleared. The setting for this is called a minimum score, but it is a maximum number of failures. Unused connections close after a minute.

### Finding the servers

**Understood** · [`online_lsp_update`](../../tu/networkinglibxbox/online_lsp_xenon.cpp#L98)

Runs the search for the servers and registers the address of the one in use. The list is dropped after a minute without use or when the connection is lost, and the next request searches again. It also does so when the list is more than five minutes old and no server is in use.

### Where files are kept on the server

**Understood** · [`online_url_set_base_path`](../../tu/networkinglibxbox/online_url.cpp#L78)

Builds the folder used for playlists and other title files. The folder name can be changed, so one server can hold several sets of playlists. The name used for the local copy leaves out the common part.

### One web request

**Understood** · [`c_http_client::do_work`](../../tu/networkinglibxbox/http_client.cpp#L153)

Connects, sends, reads the headers, then reads the body, a little on each call. Only status 200 with a stated length counts as success, and the headers must fit in 4,096 bytes. A reply without a length is refused, which matters when writing a server for the game.

### The data of a request

**Understood** · [`c_http_post_stream::read`](../../tu/networkinglibxbox/http_stream.cpp#L88)

Makes a GET, or a form upload made of headers, an introduction, the contents and an ending, look like one stream. The contents can come from memory or a file and can start part way through, which is how an upload continues.

### Waiting line for web requests

**Understood** · [`c_network_http_request_queue::read_bytes_internal`](../../tu/networkinglibxbox/network_http_request_queue.cpp#L265)

Two lines, one for general requests and one for files. Each holds up to 32 requests, and only the first is active. A 404 or 400 reply is final. Other failures are tried again while attempts remain. New requests can be held back while the menus are busy, but not during matchmaking.

### Remembering what was downloaded

**Understood** · [`network_http_request_cache_add_file_to_cache`](../../tu/networkinglibxbox/network_http_request_cache.cpp#L16)

Records the names and hashes of the last downloads, up to 32. It keeps no contents, and nothing in this file reads the list back.

### Getting one file, from disk or server

**Understood** · [`c_http_buffer_downloader::get_data`](../../tu/networkinglibxbox/network_http_buffer_downloader.cpp#L85)

Asks the server's list for the file's hash, looks for a local copy with that hash, and downloads only when there is none. The download is checked against the hash and kept. After a failure it waits 2 to 4 seconds, then longer each time up to about 5 to 10 minutes. The random part stops many machines from asking at the same moment.

### The server's list of files

**Understood** · [`c_network_storage_manifest::get_entry_state`](../../tu/networkinglibxbox/network_storage_manifest.cpp#L27)

Downloads the list of files and hashes and refreshes it every 15 minutes. This is how a changed playlist reaches players without an update of the game. Files outside the list have their own entries with their own lifetimes.

### Files kept on disk

**Understood** · [`c_network_storage_cache::add_buffer`](../../tu/networkinglibxbox/network_storage_cache.cpp#L205)

Keeps up to 128 downloaded files in 50 MB. Over 50 MB, it removes the one not used for longest; when all 128 places are taken, a new file is not kept. Contents are checked again each time they are read. It also loads map pictures; on PC custom maps may have PNG or JPEG pictures when modded maps are on.

### Older storage items

**Understood** · [`c_network_storage_item_interface::notify_task_completed`](../../tu/networkinglibxbox/network_storage_item.cpp#L66)

An earlier system for a named item that is downloaded or uploaded, tried again, or replaced by built-in default data. It passes its work to the storage queue below.

### Older storage queue

**Understood** · [`network_storage_queue_update`](../../tu/networkinglibxbox/network_storage_queue.cpp#L191)

Still accepts work, but no longer transfers anything: every item that reaches the front is finished with a fixed result, or waits if it is of one special kind. Real downloads use the web requests above.

### Bungie's file container

**Understood** · [`network_blf_find_chunk_in_file`](../../tu/networkinglibxbox/network_blf.cpp#L266)

Playlists, maps, films and game types all use the same container: a start block, named blocks, and an end block with a check. A block is returned only when the end block is correct for the kind of check asked for. If a name appears twice, the last one is used.

### File Share

**Understood** · [`c_online_file_manager::update`](../../tu/networkinglibxbox/online_files.cpp#L713)

Uploads and downloads for the File Share, one at a time, only at the main menu. Each has a small description file on disk, and the name of its data file shows the stage it has reached, so transfers continue after the game is closed. An upload asks the server how much it already has; a download continues from the last full 4,096 bytes. Up to 16 can wait, oldest first, but the player can move one to the front. [`c_online_files_enumerator::process_request_result`](../../tu/networkinglibxbox/online_files.cpp#L2880) reads the server's plain-text list of a player's files. A finished download becomes a new saved file on the player's profile.

### Bans, player files and connection history

**Understood** · [`network_banhammer_update_controllers`](../../tu/networkinglibxbox/network_banhammer.cpp#L785)

Downloads a file for each player (bans, highest skill, access flags, files queued on the website), a list of ban messages, and a file for the machine with bans and past connection quality. After a match it uploads connection quality. One kind of ban forces offline play. Some names here are misleading: `network_banhammer_find_cheaters_in_current_session` returns the starting point of a campaign mission.

### EXP and skill

**Understood** · [`network_leaderboard_write_stats_internal`](../../tu/networkinglibxbox/network_leaderboard.cpp#L1254)

Reads and writes the global, custom game and playlist statistics. Before a matchmade match, every player except guests gets a "did not finish" result with its penalty; those who finish write over it, and it stays for those who leave. Finishing in the top half counts as a win. Skill stays between 1 and 50. Guests and players banned from EXP gain none. Many field names were borrowed from other data: `map` is the penalty and `score` is EXP.

### Asking the service for statistics

**Understood** · [`online_stats_query_get_results`](../../tu/networkinglibxbox/online_statistics_xenon.cpp#L818)

Runs a limited number of reads and writes at once and connects the game's statistics to the service's tables. An answer with more than 4 tables, 16 players or 32 columns is refused.

### Achievements

**Understood** · [`achievements_update`](../../tu/networkinglibxbox/online_achievements.cpp#L325)

Earned achievements are noted at once and written soon after. Writing waits during a cutscene and for two seconds after it, but pausing or opening the guide ends the wait. None are given to guests or during films. There are 79, of which 30 came with the second title update. On PC, achievements that the server gives back are read again so their armour unlocks.

### A misleading name

**Understood** · [`online_service_record_dispose_downloader`](../../tu/networkinglibxbox/online_service_record.cpp#L14)

This file contains one small function, which closes the downloader of the network configuration. The service record is downloaded in the guide file below.

### The guide, gamer cards and keyboard

**Understood** · [`online_guide_update_get_game_details`](../../tu/networkinglibxbox/online_guide_xenon.cpp#L852)

Adds "service record", "file share" and "join" to a player's card and carries them out. Joining looks up the session, asks its host for the published details, and refuses a different version of the game. A service record is kept for ten minutes. Names and text typed on the keyboard are cleaned first; typing `.fortune` returns a joke.

### Friends list

**Understood** · [`c_online_find_friend_task::start`](../../tu/networkinglibxbox/online_friend_xenon.cpp#L24)

Asks the service for up to 100 friends. The guide file above then looks for one player in the list to decide which actions their card can show.

### "Playing Slayer on Guardian"

**Understood** · [`c_online_rich_presence_manager::update`](../../tu/networkinglibxbox/online_rich_presence.cpp#L71)

Works out the status text that friends see from the player's state, mode, map and playlist, and sends it only when it changes, at most about once a second.

### Sending match reports

**Understood** · [`network_webstats_submit_buffer`](../../tu/networkinglibxbox/network_webstats.cpp#L107)

Compresses one report at a time, up to 40,952 bytes, and posts it. The server must answer `DONE`. After three failures the report is dropped.

### Reporting suspected cheating

**Understood** · [`network_web_event_report_remote_cheater`](../../tu/networkinglibxbox/network_web_events.cpp#L63)

Builds one kind of report about this machine and one about another, and sends both the same way as match reports.

### Uploading debug files

**Understood** · [`network_debug_dump_update_upload_queue`](../../tu/networkinglibxbox/network_debug_dump.cpp#L209)

A background task for crash and debug files with up to ten waiting, three attempts each and a limit of 30 minutes.

### Stand-in names and colours

**Understood** · [`network_get_random_player_name`](../../tu/networkinglibxbox/network_utilities.cpp#L64)

Picks one of 83 stock names from the game's data for players without a profile, and gives the colours of teams and players, for armour as well as text.

## Lobby settings

### Size, stage and moving together

**Understood** · [`session_mode_decode_function`](../../tu/networkinglibxbox/network_session_parameters_session.cpp#L221)

The network form of three settings: places in the lobby (up to 16 machines and 16 players), its stage, and an invitation for the whole party to join another session. The stage has a counter and a time. The receiver replaces the time with its own, so two machines' clocks never have to agree.

### Map, countdown and who is playing

**Understood** · [`c_network_session_parameter_countdown_timer::set_internal`](../../tu/networkinglibxbox/network_session_parameters_game.cpp#L137)

The network form of most lobby settings, with their limits. When a player or a change in the party alters a running countdown, the setting also records which, and who the player was, so every machine can show why the start was delayed. The list of players at the start is refused if a player or machine appears twice, or if a player's machine is missing. Several simple settings share one reader, so the label in the code can name another setting.

### Playlist rules and search progress

**Understood** · [`matchmaking_hopper_decode`](../../tu/networkinglibxbox/network_session_parameters_matchmaking.cpp#L234)

How the party leader's machine shares the playlist list, the chosen playlist's rules, the four picked games with a hash for each, search progress and rematch groups. A change request may only fill in the join details of a rematch group that the host has already listed. The playlist's voice rules travel under borrowed names such as `stats_write` and `language_filter`.

### What a player and a lobby look like to others

**Understood** · [`squad_status_decode`](../../tu/networkinglibxbox/network_game_definitions.cpp#L861)

Two important forms. The player's record holds name, look, account number, statistics and wishes such as veto and team; other places, for example other lobbies, receive a shorter version. The lobby's description is what a machine reads before joining: version, privacy, stage, places, map, mode, score and players. [`matchmaking_calculate_best_possible_host`](../../tu/networkinglibxbox/network_game_definitions.cpp#L305) also lives here and rates which member could host.
