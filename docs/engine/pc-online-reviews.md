# Reviews of the online play files

What the player's own PC does for online play: signing in, friends and invites, finding and hosting games, and sending game traffic between PCs. The bots have their own pages.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Signing in and talking to the project's server

### The stand-in for Xbox Live on the player's PC

**Understood** · [`port_live_startup`](../../port/sdk/online/live.c#L3547), [`port_live_title_server`](../../port/sdk/online/live.h#L28)

Xbox Live no longer serves this game, so the port has its own server. This file is the game's side of it. It signs players in, keeps the friends list, tells the server about games being hosted, looks for games to join, and carries scores and achievements.

It is on when a server address is set (`HALO3_LIVE_SERVER`), which it is by default. It stays off when modded maps are allowed, so changed maps never meet other players. Everything travels as short text messages over the web's own protocol, normally encrypted.

The game should not wait for the internet while it runs. [`port_live_post`](../../port/sdk/online/live.c#L1270) puts a request in a line, and one background thread, [`live_worker`](../../port/sdk/online/live.c#L1229), sends them in the order they were made. Order matters: the server must hear that a game was created before it hears that somebody joined it. The first sign-in at the start is an exception: the game waits for it.

If the server cannot be reached, the player can still play the campaign, split screen and System Link. Sign-in keeps trying in the background, first after 2 seconds, then with longer gaps of up to a minute.

### Sending one request and reading the answer

Part of [`live_http_request_raw`](../../port/sdk/online/live.c#L1061).

[`live_http_request_raw`](../../port/sdk/online/live.c#L1061) sends one request and waits for the whole answer. It gives up when nothing arrives for five seconds. Opening an encrypted connection takes several trips back and forth, so finished connections are kept. Up to four wait to be used again within ten seconds.

A kept connection may have been closed by the server in the meantime. Then the request is sent once more on a new connection, but only when that is safe: when it only asks or deletes something, or when it is clear the server never handled it. This prevents one event from being counted twice.

An answer that breaks off counts as no answer. One that is too large is cut and still used, and the connection is then closed. [`http_connect`](../../port/sdk/online/live.c#L1002) opens the connection. It looks up the server's address once and keeps it until the game is closed.

### Taking an answer apart

**Understood** · [`http_response_feed`](../../port/sdk/online/live_wire.h#L412)

What the server sends arrives in pieces of any size. [`http_response_feed`](../../port/sdk/online/live_wire.h#L412) takes each piece, looks at every byte once, and says when the answer is whole, wants more, or makes no sense.

The answer itself is text in the common form called JSON. [`json_find_key`](../../port/sdk/online/live_wire.h#L75) finds one value in it by its name, and small readers beside it turn that value into a number or a text. They read the value where it stands and make no copy of the whole. Whatever the bytes are, a reader stops at the end of the text and never writes past the space it was given. A name that is too long is cut between two letters, not inside one.

The file needs nothing from the game, so it can be tested alone, also with thousands of damaged answers.

### Finding or making the player's account

Part of [`sign_in_account`](../../port/sdk/online/live.c#L1813).

There is no password to type. The first time a player signs in, the server makes an account and returns a secret key, which the game keeps in a small file. There is one file for each profile and server. From then on, [`sign_in_account`](../../port/sdk/online/live.c#L1813) shows that key.

A player who installs the game in a new folder should not lose their account. So when the usual file is missing, the game looks in a shared folder that it has in common with the ODST port. After that, [`find_account_elsewhere`](../../port/sdk/online/live.c#L1645) looks in other copies of the game, next to this copy, and in places such as Downloads and the desktop. Only when nothing is found does it ask for a new account. A key is sent only to the server it came from.

If the wanted name is taken, a new player gets a message, and a player with an account keeps the old name. The game could also accept a variation from a server, but the project's own server never sends one. [`note_signin`](../../port/sdk/online/live.c#L2468) writes the result to a file for the launcher, without the key. Up to four local players can sign in.

### The regular "I am still here" message

Part of [`heartbeat_thread`](../../port/sdk/online/live.c#L2234).

Once someone is signed in, [`heartbeat_thread`](../../port/sdk/online/live.c#L2234) runs in the background. Every 15 seconds it tells the server that each player is still online, with what they are doing and how their character looks. A new activity goes out sooner, but at least three seconds after the last message. If these messages stop, the server can tell that the player has left.

The same thread does other small jobs. It asks for new invites and messages every five seconds. If that fails, it waits longer each time, up to a minute. It keeps the permission for the relay fresh, updates friends while their panel is on screen, and tries failed achievement uploads again. It asks how many people are online only when the lobby wants to show that number.

The server can also send a short notice. [`handle_server_notice`](../../port/sdk/online/live.c#L2011) shows each one once, and again only if the game is restarted while the notice is still active.

### Moving achievements between the PC and the server

Part of [`port_live_achievements_upload`](../../port/sdk/online/live.c#L2748).

Achievements are kept on the PC first, so they can be earned offline. When a player signs in or earns one, [`port_live_achievements_upload`](../../port/sdk/online/live.c#L2748) sends the full list, up to 128 of them. The server adds them to what it has and sends back everything it knows. Achievements missing on this PC are then restored, which helps after a new installation.

If the upload fails for a passing reason, it is tried again after 30 seconds and then after two minutes. After that it waits for the next sign-in or the next achievement. Nothing is lost, because the list on the PC stays as it is.

### Network, secure connection and file helpers for each system

**Understood** · [`live_host_tls`](../../port/sdk/online/live_host.h#L40), [`live_host_tls_connect`](../../port/sdk/online/live_windows.c#L607), [`live_host_tls_connect`](../../port/sdk/online/live_linux.c#L388), [`live_host_tls_connect`](../../port/sdk/online/live_macos.c#L374)

Windows, Linux and macOS open connections, start threads and save files in different ways. These files hide the differences behind one set of functions. They also load the system's network functions by hand, because the game brings its own functions with the same names.

The largest part is the encrypted connection. Windows uses its built-in system, Linux uses the OpenSSL library installed on the PC (version 3, or else 1.1), and macOS uses Apple's own. All three check that the server's certificate is valid and belongs to the right name. If that check fails, there is no connection and the log says why. There is no fallback to an unencrypted one.

Files are first written under a temporary name and then moved into place. A crash or power cut in the middle leaves the old account file whole.

### A second way to make secure connections on Windows

**Understood** · [`openssl_connect`](../../port/sdk/online/live_openssl_windows.inl#L233)

Some Windows PCs have trouble with the encrypted connections built into Windows. For them the setting `https_provider` can be changed to `openssl`, which is marked as experimental. The game then uses the OpenSSL library that comes in its own folder.

[`ossl_load_pair`](../../port/sdk/online/live_openssl_windows.inl#L107) loads the library only from that folder, and only if no other copy is already loaded. Windows still decides whether the server's certificate can be trusted, so both choices follow the same rules. If the library is missing or does not fit, sign-in fails with a message that suggests repairing the installation or switching back. The game does not change the setting by itself.

## Friends, invites, parties and messages

### Friends, their activity and friend requests

Part of [`read_friends`](../../port/sdk/online/live.c#L5613).

The friends list lives on the server. [`read_friends`](../../port/sdk/online/live.c#L5613) fetches up to 128 friends with who is online and which requests are waiting. The game keeps the last list it read, because it asks "is this player a friend?" while it draws menus and cannot wait for an answer.

While a friends panel is on screen, the activity of friends is refreshed every ten seconds. [`port_live_friend_action`](../../port/sdk/online/live.c#L5668) sends, accepts or refuses a request, or removes a friend. If the server refuses, its reason is shown to the player.

A server may be older and lack one of these features. The game remembers that for the session, stops asking, and the Guide says that it is not available.

### Lobby codes and accepting an invite

**Understood** · [`port_invite_accept`](../../port/sdk/online/invite.c#L881), [`port_invite_lobby`](../../port/sdk/online/invite.h#L76)

An invite holds what a PC needs to join a lobby: the lobby's number and key, and the host's address. It can come from the server, or as a lobby code that a friend pastes into a chat. A code starts with `H3-` and uses letters and digits that are hard to mix up. A checksum at the end catches typing mistakes, and [`port_invite_code_message`](../../port/sdk/online/invite.c#L625) tells the player what is wrong with a bad code.

Up to eight invites wait in the inbox. When a ninth arrives, the oldest is dropped and declined, so the server stops sending it. The same invite is not announced twice, because the last 32 are remembered.

[`port_invite_accept`](../../port/sdk/online/invite.c#L881) first checks that joining makes sense: the player is signed in, it is not their own lobby, and System Link or online play is on as needed. Then it raises the same signal the console raised, and the game's original code does the joining.

### Parties, private messages and party voice chat

**Understood** · [`live_social_action`](../../port/sdk/online/live_social.inl#L318), [`live_social_view`](../../port/sdk/online/live_social.h#L14)

A party keeps up to eight friends talking while they play different things. The Guide shows it together with private messages of up to 160 characters. All of this needs an encrypted connection to the server, or a server on the same PC.

News about parties and messages comes along with the regular question for new invites. Voice is different. [`social_voice_thread`](../../port/sdk/online/live_social.inl#L103) sends and fetches short pieces of speech through the server, about every 65 thousandths of a second while party chat is in use. In game chat it only checks every 0.6 seconds. When something fails it waits three quarters of a second and tries again. Each member can be muted, and a player can switch between party chat and game chat.

If the player is removed from the party, or the server no longer accepts them, the microphone is not passed to the match by surprise. The player hears the game chat, but has to choose it before others hear them.

### A welcome message with a picture at the start

**Understood** · [`motd_read`](../../port/sdk/online/live_startup_motd.inl#L76)

The console game showed a message of the day. This file fetches one such message when the player signs in, together with an optional picture. [`motd_read`](../../port/sdk/online/live_startup_motd.inl#L76) checks the sizes: the title can be 63 characters, the text 511, and the picture about 61 kilobytes. A message whose text does not fit is ignored. A picture that does not fit is left out.

It is shown at most once each time the game is started. If the first sign-in fails, the next try may still bring it. If the player has already moved past the start of the menu, it is not shown late. If the message is not meant for every start, the server is told when the player has seen it. A short notice with the same content is then left out.

## Finding, hosting and joining games

### Telling the server about games being hosted

Part of [`port_live_session_create`](../../port/sdk/online/live.c#L4443).

When a player hosts an online lobby, the server needs to know, or nobody can find it. [`port_live_session_create`](../../port/sdk/online/live.c#L4443) sends the lobby's number, key, address and number of places. Later calls report changes: players joining or leaving, the start and end of the match, and the closing of the lobby. The game's own search labels, such as playlist and skill, are sent along with it.

If the host leaves and another PC takes over, [`port_live_session_migrate`](../../port/sdk/online/live.c#L4825) moves the entry to the new host. If the answer gets lost, it first asks the server what it has now, and sends the change again only when the old key is still there. Another PC may have taken over in the meantime.

A join can be refused because the lobby is full. The game then hears "full", just as on the console. When the server cannot be reached, the calls that matter report a failure, and the original game code decides what to do next.

### Searching for a game to join

Part of [`port_live_session_search`](../../port/sdk/online/live.c#L5236).

[`port_live_session_search`](../../port/sdk/online/live.c#L5236) sends what the player is looking for and gets back a list of lobbies with their free places. The server returns only games with the same network version, because different versions cannot play together. If the request fails for a passing reason, it is tried once more after a quarter of a second.

A host that no longer answers would waste everyone's time. So each PC tells the server whether its lobby is ready to answer connection tests ([`qos_listen_report`](../../port/sdk/online/live.c#L4603)), and the server can leave out those that are not.

Some players may use another project's version of the game. [`port_live_players_other_port`](../../port/sdk/online/live.c#L3383) asks the server which version each player has and remembers it for ten minutes. The game uses this to keep its bots out of lobbies where they would cause trouble.

### Match results, ranks and Bungie's own services

Part of [`port_live_read_stats`](../../port/sdk/online/live.c#L5106).

After a match, [`port_live_session_write_stats`](../../port/sdk/online/live.c#L5172) sends the results. [`port_live_read_stats`](../../port/sdk/online/live.c#L5106) reads ranks and totals back, for example for the lobby's player list. If the read fails, the rows stay empty and the game shows no rank for those players.

The console also reached Bungie's own computers through Xbox Live, for playlists and shared files. The project's server lists its replacements, and the game keeps that list for five minutes. The game is given a made-up address for each one. [`port_live_tcp_connect`](../../port/sdk/online/live.c#L4272) swaps it for the real address when the game connects. This way the game's original code for these services runs unchanged.

## The network between players

### Game traffic between PCs on one port

**Understood** · [`port_lan_startup`](../../port/sdk/online/lan.c#L1920), [`port_lan_address`](../../port/sdk/online/lan.h#L59)

On the console, the system itself carried game traffic safely between boxes, on a local network or over Xbox Live. This file does that job. The original game code asks for its many small connections, and all of them share one network port on the PC, normally 3074. If that port is taken, for instance by a second copy of the game, the next three are tried. If none is free, the game behaves like a console with its network cable unplugged.

Every packet gets a short header that says which PC sent it, which of the game's small connections it is for, and which lobby it belongs to. Game packets for a lobby this PC does not know are dropped. [`receive_frame`](../../port/sdk/online/lan.c#L1661) sorts what arrives, and [`lan_thread`](../../port/sdk/online/lan.c#L1860) does the regular work in the background.

The limits are generous for 16 players: 40 connections to other PCs and 10 lobby keys, which is what the game asks for. Each small connection can hold 512 waiting packets or half a megabyte, whichever is reached first. When a queue is full, newly arriving packets are dropped until the game has read some. The network is off when `lan` and online play are both off, or when modded maps are allowed.

### The number that tells one PC from another

Part of [`identity_create`](../../port/sdk/online/lan.c#L614).

Every console has a fixed network number. Halo 3 uses it to tell players' machines apart, and some saved progress depends on it. [`identity_create`](../../port/sdk/online/lan.c#L614) makes such a number once, at random, and keeps it in the file `console.txt` beside the game's data.

A second copy started from the same folder must not use the same number. It gets a temporary one that is gone when it closes. A damaged file is renamed and kept, and a new number is made. If two PCs on one network have the same number, for example after somebody copied the whole folder, [`identity_check_duplicate`](../../port/sdk/online/lan.c#L668) writes a warning to the log, because these PCs cannot play together.

### Finding other PCs and connecting to them

Part of [`peer_map`](../../port/sdk/online/lan.c#L1214).

On a local network, a game announces itself to everybody at once. [`targets_refresh`](../../port/sdk/online/lan.c#L780) works out where such announcements must go, and looks again when it sends an announcement and the last look is at least five seconds old, in case the PC joined another network. Some virtual networks do not pass announcements on, so the setting `lan_peer` can list other PCs by address. A PC with two connections can receive the same announcement twice, and the second one is thrown away.

The game never sees real addresses. [`peer_map`](../../port/sdk/online/lan.c#L1214) gives it a stand-in number for each other PC, as the console did. If the other PC's real address changes during play, the stand-in stays the same.

A connection attempt is repeated every fifth of a second. After about five seconds without an answer, the other PC counts as lost, and the game shows its usual message.

### Getting through home routers, with a relay as the way out

Part of [`frame_send_peer`](../../port/sdk/online/lan.c#L966).

Home routers block packets from strangers, so two players often cannot reach each other at first. When both are signed in, a relay on the server helps in two ways. First it tells both PCs to send to each other at the same moment, which makes many routers let the packets in. This is tried again every two seconds.

Second, it can pass the traffic on. [`frame_send_peer`](../../port/sdk/online/lan.c#L966) first sends directly. If nothing has come back that way after about a third of a second, it switches to the relay. As soon as a direct packet arrives, it switches back. If the direct way then goes quiet for more than two seconds, the relay takes over again. PCs that have reached each other directly on the same local network do not use it.

[`relay_register`](../../port/sdk/online/lan.c#L918) renews the registration with the relay every five seconds. When three renewals in a row stay unanswered, the relay counts as gone, and only direct connections remain. The player may then be unable to join some games.

### Measuring how good a connection is

Part of [`qos_tick`](../../port/sdk/online/lan.c#L1503).

Before the game chooses a host, it asks how fast each candidate answers. [`qos_tick`](../../port/sdk/online/lan.c#L1503) sends small test packets and measures the time until the reply. The reply can also carry a little information about the lobby.

Lost packets are sent again, normally up to three times, 0.4 seconds apart. For PCs on the internet the later tries wait longer, up to several seconds, because the way through the routers may still be opening. A PC that never answers is reported as not reached. The answer always claims a very fast line of 100 megabits, since the port does not measure speed, only delay.

[`port_lan_nat_type`](../../port/sdk/online/lan.c#L2726) gives the open, moderate or strict rating that the game shows. It looks at whether the router forwards the port and whether recent players were reached directly or only through the relay.

### Network, clock and thread helpers for local play

**Understood** · [`lan_host_interface`](../../port/sdk/online/lan_host.h#L24), [`lan_host_open`](../../port/sdk/online/lan_windows.c#L138), [`lan_host_open`](../../port/sdk/online/lan_linux.c#L65), [`lan_host_open`](../../port/sdk/online/lan_macos.c#L89)

The network code above is the same for every system. What differs is here: opening the network port, listing the PC's network connections, finding the home router, and reading an exact clock.

Each system lists its connections and finds the router in its own way. All versions ask for large network buffers, so that a burst of packets in a big match is not lost. On Windows, [`lan_host_open`](../../port/sdk/online/lan_windows.c#L138) also takes the port for this game alone, and stops Windows from reporting an error when another PC has just closed its game.

The Windows file has an extra for testing. With `HALO3_NET_TEST_DELAY_MS` and two similar settings, it holds back or drops outgoing packets. Two copies of the game on one PC then play as if they were far apart. It does nothing unless these are set.

### Asking the home router to open the port

**Understood** · [`portmap_thread`](../../port/sdk/online/portmap.c#L888)

A player whose router lets others in is a better host and needs the relay less. The console asked the router for this by itself, and so does the port, unless the setting `upnp` is off. It only happens when online play is on.

A background thread tries two common methods, UPnP and then NAT-PMP. If one works, the router sends traffic for the port to this PC for one hour, and the thread renews this at half time. Some routers only accept a rule without an end. If the port number is already in use by another device, [`upnp_map`](../../port/sdk/online/portmap.c#L694) tries the next numbers, up to eight in all. The rule is removed when the network is shut down or the setting is turned off. If the game closes before that is done, a one-hour rule runs out by itself.

If no router answers, the log says so and the player can still play. The thread tries again after 30 seconds, and after three failures every five minutes. Behind two routers, or with some internet providers, a rule can be made but does not help. The log mentions that too.

## The console's online functions, answered on the PC

### Answering the game when it asks for Xbox Live

**Understood** · [`XOnlineStartup`](../../port/sdk/online/xlive_offline.cpp#L360)

The game was written against the console's library of online functions. This file provides those functions by the same names, so the original code can call them without knowing that it runs on a PC. Each one answers in one of two ways. Without online play, it answers like a console that is not connected to Xbox Live. With online play, it passes the question on to the project's server.

Many of these calls do not wait for the answer. The game hands over a small form, goes on with its work, and looks at the form later. [`complete_with`](../../port/sdk/online/xlive_offline.cpp#L55) fills it in with the result. The order in which the fields are filled matters, because the game may use the form for something else the moment it sees that the call is done.

Some services do not exist on the PC. The store is always closed, and buying is refused. Names are never checked for bad words: every text is accepted. There is no system music player, so the game always believes that its own music may play. If the game reports an unreadable disc, the port writes a line to the log and closes.

### Where saved games, maps and other content appear

Part of [`XContentCreateEx`](../../port/sdk/online/xlive_offline.cpp#L622).

On the console, saved games, game types and downloaded maps were packages on a hard drive or memory card. The port shows the game one storage device, called "Hard Drive", whose packages are ordinary folders on the PC. Saved games belong to one profile. Downloaded maps are shared by everyone and always count as bought.

Opening a map pack may first have to unpack and check it, which can take seconds. So [`content_open_in_background`](../../port/sdk/online/xlive_offline.cpp#L497) does that on a thread of its own, while the game keeps running. If no thread can be started, the call opens the pack itself, and the game waits.

[`XEnumerate`](../../port/sdk/online/xlive_offline.cpp#L333) gives the game such lists piece by piece. It must report the end of a list in exactly the way the console did. With a different code, an empty list of saved games made the game stop before it had looked for map packs.

### Remembering each profile's settings and achievements

Part of [`XUserWriteProfileSettings`](../../port/sdk/online/xlive_offline.cpp#L1172).

Each profile has a folder with two files: one for the settings the game stores, and one for the achievements earned and when. A changed setting is saved right away, and a call stores either all of its settings or none. There is room for 64 settings and 128 achievements. A guest has no files, so everything is forgotten when they leave.

Both files carry a checksum. If a file is damaged, it is renamed and kept, and the profile starts from its defaults. If a file cannot be read at all, it is left alone, and changes last only until the game closes.

The names and points of achievements come from the player's own copy of the game, or from the larger list of the ODST disc when that is installed. [`XUserWriteAchievements`](../../port/sdk/online/xlive_offline.cpp#L1732) records a new achievement with the time and shows the "Achievement Unlocked" message. [`port_achievements_restore`](../../port/sdk/online/xlive_offline.cpp#L1918) adds those that the server remembers and this PC does not.

### Keeping the console's idea of a game session

Part of [`XSessionCreate`](../../port/sdk/online/xlive_offline.cpp#L2711).

A session is the console's record of one lobby: who hosts it, how many places it has, and who is in it. [`XSessionCreate`](../../port/sdk/online/xlive_offline.cpp#L2711) makes one. The host's PC gives it a random number and key, and a PC that joins uses the same ones. The PC can hold 16 of them with 32 members each.

The local record changes at once. The message to the server goes to the background worker ([`live_call_post`](../../port/sdk/online/xlive_offline.cpp#L2391)), always in the order the calls were made. If the game gave a form to fill in, it is filled in when the server has answered. If it did not, simple changes return at once, while a search has to wait for its result.

When the host changes, [`XSessionMigrateHost`](../../port/sdk/online/xlive_offline.cpp#L2989) gives the session the new host's address and a new key. Online the lobby keeps its number, so friends and the server can still find it. Without online play, the new host makes a new number too, and nothing is sent to the server.

### The console's network functions

**Understood** · [`XNetXnAddrToInAddr`](../../port/sdk/online/xnet.c#L80)

XNet was the part of the console's system that made keys, looked up other consoles and tested connections. This short file provides its functions. While the network is running, nearly every call goes straight to the code that carries the game traffic.

When it is not running, the file answers like a console with no cable. The console has no address, tests of other consoles fail, and the game shows its normal "not connected" screens. A few calls still succeed because the game expects them to. Random numbers always come from the PC's own system, so keys are hard to guess with or without a network. [`XNetQosListen`](../../port/sdk/online/xnet.c#L135) also tells the server when a lobby starts or stops answering connection tests.

### The game's own network connections

**Understood** · [`socket`](../../port/sdk/online/winsock_offline.cpp#L152)

Below its online features, the game sends data through a small set of standard functions, such as `socket`, `sendto` and `select`. The console's versions differ from those of a PC, so this file provides them in the console's form.

There are two kinds of connection. Those for fast game traffic go to the port's network code. Those for longer, reliable conversations exist only with online play, and are used for the services that Bungie's computers once provided. Everything else fails with "network is down", and the game then takes the path it already has for a console without a cable.

[`select`](../../port/sdk/online/winsock_offline.cpp#L357) waits until one of several connections has something to read. It can wait for game traffic without checking again and again. When a reliable connection is among them, it looks every five thousandths of a second.

### Opening the Guide's pages when the game asks

**Understood** · [`XShowMessageBoxUI`](../../port/sdk/online/guide_ui.cpp#L200)

The Guide was the console's own menu, drawn over the game. The game opens its pages by name: sign-in, friends, messages, achievements, player cards and more. This file takes those calls and opens the matching page of the port's Guide.

Only one page or question can be open at a time, and another request is refused until it closes. A player who is not signed in gets only the sign-in page, the menu and questions, and a guest has no achievements or player card. [`XShowMessageBoxUI`](../../port/sdk/online/guide_ui.cpp#L200) asks a question with up to three buttons and passes on the answer. The console's version that asked for a secret code of buttons is not supported.

[`XShowDeviceSelectorUI`](../../port/sdk/online/guide_ui.cpp#L259) let the console's player choose between a hard drive and a memory card. The port has only one device, so it answers at once, unless the game insists on showing the list. It does not check for free space here. If the disk is full, the save itself fails, and the game reports that.

## Typing and the community archive

### Typing a name on screen

**Understood** · [`XShowKeyboardUI`](../../port/sdk/online/keyboard_ui.cpp#L215), [`keyboard_ui_host_request`](../../port/sdk/online/keyboard_ui_host.h#L16), [`keyboard_ui_host_show`](../../port/sdk/online/keyboard_ui_windows.c#L418), [`keyboard_ui_host_show`](../../port/sdk/online/keyboard_ui_linux.c#L989), [`keyboard_ui_host_show`](../../port/sdk/online/keyboard_ui_macos.m#L81)

The console showed an on-screen keyboard when the player had to name something: a map, a game type, a film or a service tag. [`XShowKeyboardUI`](../../port/sdk/online/keyboard_ui.cpp#L215) answers that call. Normally it opens the keyboard page of the port's own Guide, inside the game, which works with a controller and with a real keyboard.

If the Guide is set to appear outside the game (`HALO3_GUIDE_RENDER=window`), a small window of the system is used instead. There is one version for each system. Windows and macOS use their standard text box. Linux has no standard one, so the file draws its own with a line of text, a cursor and a hint about the keys. In each of them, Enter accepts and Escape cancels. The game keeps running behind the window.

A text that is too long is stopped or cut at the game's limit. Emoji and other special characters are never cut in half. If there is no game window at all, as in automatic tests, the suggested text is accepted at once, or the request is cancelled when there is none. This way nothing waits for a window that nobody can see.

### Browsing and downloading from the community file archive

**Understood** · [`blam_fetch`](../../port/sdk/online/blam_files.inl#L137), [`blam_file`](../../port/sdk/online/blam_files.h#L11)

Players once shared maps, game types, films and screenshots through Bungie's website. A community archive has saved many of them, and the Guide can open it. [`blam_fetch`](../../port/sdk/online/blam_files.inl#L137) asks for one page of twelve files, with a search word or one kind of file if the player wants. This uses a separate connection and does not send the player's account key.

[`blam_download`](../../port/sdk/online/blam_files.inl#L226) fetches the chosen file. The limit is 2 megabytes, or 16 for a film. The file is still in the console's form, with numbers stored in the opposite order. [`blam_unpack`](../../port/sdk/online/blam_files.inl#L157) checks that its number, kind and size match the list, checks and unpacks each part, and changes it to the form the PC uses. A file that does not pass is not saved, and the Guide says that the download failed.

### Making old console films playable

**Understood** · [`blam_prepare_film`](../../port/sdk/online/blam_films.inl#L66)

A film is not a video. It is a record of what everyone did, and the game plays the match again from it. A film from the console may also hold a picture of the console's memory, so that playback can start in the middle. That picture means nothing on a PC.

[`blam_prepare_film`](../../port/sdk/online/blam_films.inl#L66) therefore rebuilds the film to start from the beginning of the match. A full film needs only small changes. A clip lacks its beginning, so [`film_parent`](../../port/sdk/online/blam_films.inl#L40) looks in the archive for the full film it was cut from. The rules, the map and the players at the start must be the same. The missing part is then put in front, and Theater moves ahead to where the clip began.

If no matching full film exists, or the result is too large, the film cannot be used on the PC. The original file is then saved in the `blam` folder, and the Guide says so.

## What is sent to help the project

### Sending match reports and bug-hunting data

Part of [`port_live_bot_telemetry_upload`](../../port/sdk/online/live.c#L3073).

To improve the bots and find faults, the game can send data about matches to the project's server. There are three kinds. [`port_live_bot_telemetry_upload`](../../port/sdk/online/live.c#L3073) sends a short summary of a match. [`port_live_bot_recording_upload`](../../port/sdk/online/live.c#L3268) sends a compressed recording of how it was played. [`diagnostic_poll`](../../port/sdk/online/live.c#L3024) sends numbers about speed, faults and connections, at most about once a minute and only over an encrypted connection.

The player decides. The setting `bot_telemetry` can be off, summary or full, and `diagnostics` can be off, local or share. Both start on "auto". In a stable version, auto means a summary and no diagnostics. In a beta version, it means everything. A player with a beta version gets one message about this, with the place to turn it off.

If the player changes the setting, data that is still waiting is thrown away and not sent. A match with too much data is cut down or skipped, and play is never held up for an upload.

### Trying a refused upload again

**Understood** · [`telemetry_defer`](../../port/sdk/online/telemetry_retry.inl#L20)

A busy server can refuse a match report with "not now". This file keeps one summary and one recording in memory and tries them again: after 70 seconds, and once more 140 seconds after a second refusal. Then it gives up.

[`telemetry_defer`](../../port/sdk/online/telemetry_retry.inl#L20) does this only for a clear refusal. If the connection broke instead, the report may already have arrived, and a second copy would be counted as another match. Waiting reports are dropped when the player signs out, changes the setting or closes the game.
