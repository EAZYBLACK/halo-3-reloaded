# Reviews of the server files

The console game relied on Xbox Live and on Bungie's own computers. These files are the project's replacement for both, with the small tools for running it.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## The server as a whole

### One program that stands in for Xbox Live and Bungie's computers

**Understood** · [`handleApi`](../../server/server.js#L3747)

The console game depended on two sets of computers that no longer serve it: Xbox Live and Bungie's own. This single program does the work of both. It needs only Node.js, a common program for running server software, and no extra packages. The player's end of the conversation is in `port/sdk/online/live.c`.

It listens in three places. The first takes short text requests for accounts, friends, lobbies and results ([`handleApi`](../../server/server.js#L3747)). By default it can only be reached from the same machine, because another program in front of it provides the encrypted connection. The second is the [`relay`](../../server/server.js#L4005), which helps players reach each other. The third, [`storage`](../../server/server.js#L5189), speaks the old, unencrypted language of the game's own code. It hands out playlists and announcements, and takes match results and shared files. The usual port numbers are 8080, 3075 and 8000, and each can be changed with a setting.

Halo 3: ODST uses the same server. Accounts, friends and the relay are shared, but each game sees only its own lobbies and game invites. EXP, skill and File Share are for Halo 3 only.

A normal request may be up to 64 KB, and a larger one is cut off. An error in one request is written to the log and answered with "server error", and the server keeps running. If one of the three ports cannot be opened, the program stops.

### What is kept on disk, and what a restart forgets

Part of [`writeAccountsFile`](../../server/server.js#L227).

There is no database. Everything that must last is in plain files in one data folder: accounts, friends, EXP and skill, careers, achievements, saves, shared files and announcements. Most of it is read into memory at the start. Saves and shared files stay on the disk, and only a list of them is kept in memory. Most changes are written 0.2 to 1 second later, so that many changes share one write. Announcements and linked machines are written at once. The new file is first written under a temporary name and then moved into place, so a crash leaves the old one whole.

On a normal stop, nearly all waiting changes are written first, and matches that wait for their skill rating are rated at once. A crash can lose about the last second. Linked machines and saves are an exception: they are safely on the disk before the player gets an answer.

These things are only in memory and are gone after any restart: who is online, open lobbies, game invites, parties, private messages, link codes and the sign-ins of announcement managers. Players' games report themselves again within about 15 seconds. The record of matches being played is kept for six hours after its last change, so a result still counts when the server restarts in the middle of a match.

If one of the main files is damaged, the server refuses to start instead of beginning with empty accounts. A damaged announcement file is ignored. Accounts have no end date, and the server never deletes one by itself.

## Accounts, saves and who is online

### Accounts that need no password

Part of [`routeAccounts`](../../server/server.js#L753).

A new player sends only a name. [`routeAccounts`](../../server/server.js#L753) makes an account with a random player number and answers with a long random key. The player's PC keeps the key. The server keeps only a fingerprint of it, from which the key cannot be worked out. Whoever shows the key later is that player.

A name has 1 to 15 letters, digits or spaces and must be free. A list of offensive words is refused, also when digits stand in for letters, and older names of that kind are hidden from the website. One internet address can make ten accounts an hour.

A player who signs in with a different name is renamed if the name is free. If it is taken, the old name stays and is sent back. A name given by the server's operator is locked and cannot be changed from the game. The name is also locked once a machine has been linked or removed, so an old profile on one machine cannot change it back.

### Linking a second machine to the same account

Part of [`routeLinkJoin`](../../server/server.js#L849).

A player may have a desktop and a laptop, for example. The first machine asks for a code of six letters and digits, and the second machine sends that code. Both then show the same six-digit number, and the player approves it on the first machine. After that each machine has its own key for the one account.

A code works once and lasts five minutes. An internet address may try ten wrong codes an hour. An account can have ten machines and twenty approvals an hour. A machine can remove those that were linked after it, but not the older ones.

Only one machine can play online at a time. Starting the game on another one takes the account over, unless the first is in a lobby or a match. The refused game is told that the account is online elsewhere. Results of a finished match are accepted from either machine.

### Carrying settings and checkpoints between machines

Part of [`receiveSave`](../../server/server.js#L986).

The launcher can store two things for each account: settings, up to 64 KB, and campaign checkpoints, up to just under 5 MB. The server never looks inside. It keeps only the newest version of each, with no end date.

Every upload names the version it started from. If the server has a newer one by then, [`receiveSave`](../../server/server.js#L986) refuses the upload, so two machines cannot overwrite each other without noticing. A half-finished upload is thrown away. An empty upload means that the player deleted the save.

All players together may use 1.5 GB by default. When that is full, a checkpoint file is accepted only if it is no larger than the one it replaces. When the disk has less than 1 GB free, no checkpoints are accepted. Settings still go through. An account can run two transfers at once and download about 30 MB of checkpoints a day. A transfer that stands still for a minute is closed.

### Knowing who is online and what they are doing

Part of [`routePlayers`](../../server/server.js#L1499).

Each game reports about every 15 seconds. [`routePlayers`](../../server/server.js#L1499) notes the time, the PC, the game being played and a short text such as the game type and map, which friends can see. A guest on a split screen counts only while the main player on the same PC is online.

A player who has been silent for 60 seconds is offline. The server looks every ten seconds and removes the lobbies whose host has gone. So after a crash or a lost connection, a lobby may stay in the list for about a minute.

The answer to this report can carry news: a notice from the server's operator, or a message to show at the start of the game. When a game starts anew, lobbies left behind by its last run are removed. [`onlinePlayers`](../../server/server.js#L1488) counts the players shown in the game and on the website. Bots are not counted.

## Playing together

### Keeping the list of lobbies and searching it

Part of [`routeSearch`](../../server/server.js#L2405).

A host sends the lobby's number, key, address, free places and labels such as the playlist. The server only keeps this card. The match itself runs on the players' PCs. If the host leaves, another PC can take the card over.

[`routeSearch`](../../server/server.js#L2405) answers a player who looks for a match. It returns up to 50 lobbies with the same playlist, enough free places, and a host that is online and ready to answer connection tests. Matches that do not allow joining in the middle are left out. So are games with a different network version, and lobbies with bots when the player uses another project's version of the game.

The best come first: lobbies in the wanted skill range, then those with roughly the closest skill, in steps of ten levels, then the fuller ones. The exact skill decides only between lobbies that are still equal. Lobbies outside the range are still listed at the end, because with few players online a poor match is better than none. A lobby can have up to 32 open and 32 private places. A join that does not fit is refused as "full".

### Friends, game invites, messages and parties

Part of [`routeFriendAction`](../../server/server.js#L2573).

A friendship always goes both ways and starts with a request. A player can have 100 friends, 20 requests waiting for an answer, and can send 20 requests an hour. Friends and requests are kept on disk with no end date.

Game invites go to friends only. Each waits ten minutes, and the newest eight are kept. A new invite from the same friend replaces the old one.

[`routeSocial`](../../server/server.js#L2718) handles private messages and parties. A message has up to 160 plain characters. The newest 32 wait for up to seven days, also while the receiver is offline. They are held in memory only, so a restart deletes them. A party has up to eight members. When the leader leaves, the member who has been in it longest takes over.

Party voice passes through the server in short pieces and is never stored. A piece older than 0.45 seconds is thrown away, since late speech is worse than a small gap. A member who has not been heard from for 30 seconds is removed.

### Helping two PCs behind home routers reach each other

Part of [`checkTicket`](../../server/server.js#L1581).

Home routers often block a stranger's traffic. The [`relay`](../../server/server.js#L4005) solves this in three steps. A PC first registers with a ticket that proves who it is ([`checkTicket`](../../server/server.js#L1581)). It learns the address that the outside world sees. A registration lasts 20 seconds, so the game repeats it every five. A ticket lasts one hour.

Next, the relay can introduce two PCs: it tells each the other's address at the same moment, so that both can open the way from their side. If that fails, it passes the game's packets on without changing or storing them.

Passing on traffic costs data, which some hosting services limit. The setting `MONTHLY_MB` sets a limit for the calendar month, and by default there is none. When it is used up, the relay stops passing on game packets, and downloads from File Share wait. Registering, introductions and everything else still work, so this affects only players who cannot connect directly and players who want to download from File Share. The count is saved every 30 seconds.

## Results, ranks and careers

### Counting EXP, wins and quits exactly once

Part of [`writeStats`](../../server/server.js#L1755).

The game reports a matchmaking match twice. At the start it counts a game played and already takes the penalty for quitting. At the end, those who stayed get the penalty back and the winners get EXP. A player who leaves therefore keeps the penalty.

Every PC in the match sends the numbers of every player. [`writeStats`](../../server/server.js#L1755) remembers what each player had before the match and always starts from there, so sixteen copies of a result count once. One match can add at most 10 EXP. Only players who were in that lobby are counted. That takes two reports: one from the player's own game, and one from somebody who was there before them. Bots have records of their own, taken only from a PC that hosted the match.

A player who did nothing at all, with no kill, assist, score or medal, gets no EXP, win or skill from the match ([`noteIdlePlayers`](../../server/server.js#L1855)). The game still counts as played. This is known only when the full match report arrives, which must be within ten minutes after the player's final numbers.

EXP and skill have no end date.

### Working out each player's skill level

Part of [`rateMatch`](../../server/server.js#L2092).

Xbox Live used to work out the skill behind the 1 to 50 level. The game itself can only reach level 5 from wins, so this server now does that part. It uses TrueSkill, the published method that Live used. A player's skill is two numbers: an estimate, and how unsure that estimate is. A new player starts at 3 with an uncertainty of 1. Each playlist has its own pair, and the game turns it into a level.

[`rateSides`](../../server/server.js#L2028) compares the teams, or the single players, in the order they finished. Beating a stronger side moves the numbers more. A player who quits is rated as if their team came last, even if the team wins. A match in which nobody stayed, or with only one side, is not rated.

The rating is done as soon as everybody has a final result, or else ten seconds after the last one. If a game asks sooner, it is done at once. If more results come later, [`rateMatch`](../../server/server.js#L2092) works it out again from the ratings before the match, so nothing counts twice.

### Building careers from the full match report

Part of [`routeGameResult`](../../server/server.js#L4277).

After a match, the host sends the whole report to the place where Bungie's computers once received it. [`parseGameResult`](../../server/server.js#L4139) unpacks it and reads each player's kills, deaths, medals and weapons. They are added to the player's career on the website, with the last ten games.

A report is accepted once. It must come from the internet address of a player in the match, and the server must have seen those players in a lobby together. Otherwise the log says why it was not kept. The game always gets the answer "done", because it would only send the same report again.

Some counters in the report stop at 1,023, and sometimes the list of weapons is incomplete. [`careerPlayer`](../../server/server.js#L4228) compares the two and puts unexplained kills under "other". Reports of matchmaking games are also stored whole for checking, for seven days and at most 1,500 of them.

ODST sends a report for each Firefight game and finished mission. [`routeOdstResult`](../../server/server.js#L4421) credits it to the one ODST player who is online from that address and PC. If it cannot tell who that is, nothing is counted.

### Backing up achievements and feeding the website

Part of [`routeAchievements`](../../server/server.js#L3341).

The game sends its full list of achievements when a player signs in or earns one. [`routeAchievements`](../../server/server.js#L3341) accepts the 79 achievements of Halo 3, keeps the earliest date of each, and sends back everything it has. A new PC gets its achievements back this way. A date before 2007, or more than a day in the future, is replaced by today's. Achievements are never removed.

[`routeWeb`](../../server/server.js#L3690) gives the website what it needs. Anyone can read it, and nothing can be changed there. It finds names, showing up to eight, returns one player's service record, and lists up to 2,000 players for the leaderboard. Only names and game numbers are given out, never player numbers, keys or internet addresses. Browsers may reuse an answer for 30 seconds.

## Playlists, shared files and news

### Handing out playlists and keeping the weekend ones going

Part of [`patchHopperFile`](../../server/server.js#L4557).

Bungie's playlists, game types and maps are files that the game downloads. [`storageFile`](../../server/server.js#L4796) serves them from a folder and keeps each one in memory, so a changed file is only seen after a restart. Games with Title Update 2 can get a folder of their own.

The playlist file is adjusted as it goes out. The weekend playlists with double EXP have fixed dates, all in the past, and the game hides a playlist outside its dates. When every date has passed, [`patchHopperFile`](../../server/server.js#L4557) moves the whole series forward by full turns, so the same order repeats for ever. The game itself then awards the extra EXP. The second change lets ranked players of very different skill meet. Bungie allowed a smaller gap, but few people play today. The setting `RANKED_SKILL_MATCH_DELTA` is 50 by default, which allows any gap, and 0 leaves the file as it is. If any part of the file is not as expected, it is sent unchanged.

[`liveHopperStatistics`](../../server/server.js#L4755) makes a new file for each request with the number of people in every playlist. Bots and ODST players are not counted.

### Sharing maps, game types and screenshots in the game

Part of [`routeGameApi`](../../server/server.js#L5081).

On the console, File Share belonged to Bungie's website. Here each player has six places and 25 MB, as in the free version of that time. Others can look through them in the game and download. Films and clips are not accepted, because they would use too much data.

An upload has two steps. The game first reserves a place and gives the size, then sends the file. A place whose file never came is free again after three days. The game itself checks little when it downloads, so [`checkShareFile`](../../server/server.js#L4992) checks each upload first: the parts must follow in the right order, the kind and size must match, and packed content must unpack to exactly the promised size. A file that fails is refused and its place is freed.

Accepted files stay until the owner deletes them. The player must be online from the same internet address as the request, and only the owner can change a share. ODST players cannot use it.

### Publishing the message of the day and short notices

Part of [`routeMotd`](../../server/server.js#L1426).

The project's community managers write announcements on a web page. Each has an email address and a password, and there is no public sign-up. A sign-in lasts seven days at most and ends when the server restarts. The accounts are made on the server's command line ([`manageMotdAccounts`](../../server/server.js#L145)).

There can be one live announcement and one waiting for its start time. It appears in the game's Service Record for every language, with an optional wide picture. It can also open as a full page when the game starts: every time, once per player, or at most once a day. [`makeMotd`](../../server/server.js#L1384) checks that title and text fit in 511 bytes together and that a picture has the exact size and is at most 60 KB. If two managers edit at once, the second is asked to look again.

A short notice can go along with it and reaches players within about 15 seconds. A maintenance notice from the operator always comes first. When an announcement ends, the text from the playlist folder returns. The list of who has seen it is then deleted.

### Taking in match reports without filling the disk

Part of [`reserveTelemetry`](../../server/server.js#L3056).

Players' games can send match summaries, match recordings and numbers about speed and faults. The server checks the form of each one and puts it in a waiting folder. A separate program on the developers' side collects them and deletes them there. The server itself never deletes an accepted report to make room.

[`reserveTelemetry`](../../server/server.js#L3056) protects the rest of the server. By default the folder may hold 2 GB or 65,536 files, and at least 1 GB of the disk must stay free. Fault reports may use only half, so recordings always have room. At a limit, or when too many uploads arrive at once, the server answers "try again later". Each account can send one report of each kind a minute. A recording can be 1.5 MB, or 8 MB unpacked.

Summaries and recordings carry a code in place of the player's name, together with their skill and match numbers. Fault reports are stored without a name or code. Uploads are handled one at a time, so they do not hold up the relay.

## Tools for the person who runs the server

### Installing the server on a new machine

**Understood** · [`halo3-server.service`](../../server/deploy/setup.sh#L28)

This script turns an empty Ubuntu machine into a working server. It needs the server program and the playlist folder beside it, and stops if either is missing. It finds the machine's public address, installs Node.js and Caddy, and opens the network ports. Caddy is the program that provides the encrypted connection and renews its certificate by itself.

The server runs under its own account with few rights and can only write to its data folder. If it crashes, the system starts it again after two seconds. Without a domain name, the script uses a free name that points at the machine.

The script can be run again. It then replaces the program, the playlist folder and the settings, but leaves the data folder alone. A monthly data limit must be given again each time, or there is none.

### Fixing an account by hand

**Understood** · [`serverRunning`](../../server/deploy/account-machines.js#L32), [`target`](../../server/deploy/rename-account.js#L23)

Two small tools change the account file for cases that players cannot solve themselves. The first lists the machines linked to an account, removes any of them, or deletes the account's saves. It never removes the only machine, because then nobody could sign in again. If the oldest machine is removed, the next one takes its place. The machines keep their own copies of deleted saves.

The second gives an account a new name and locks it. The player keeps everything else, but the game cannot change the name back.

Both must be used while the server is stopped, because the server writes the same file. Only the first checks this ([`serverRunning`](../../server/deploy/account-machines.js#L32)). Removing a machine and renaming both make a copy of the account file first. Deleting saves does not make a copy.

### Announcing a restart to everyone who is playing

**Understood** · [`notice`](../../server/deploy/notice.js#L105)

The operator uses this to put a short message on every player's screen, for example that the server restarts in five minutes. It writes a small file, and the server notices the change without a restart. Players see the message within about 15 seconds. It is not repeated unless they restart the game.

The text can have 127 characters, with a title and a hint line of up to 63 each. A notice ends by itself after 15 minutes. The operator can choose up to 24 hours, or no end at all. The tool can also show or clear the present notice. A maintenance notice takes the place of a short community notice until it ends. The announcement in the Service Record and the welcome message stay.

### Checking that the player count is right

**Understood** · [`checkPopulation`](../../server/deploy/check-population.js#L30)

The game shows how many people are online from a small file in the playlist folder. An old sample of that file always said 32. This tool only reads. It asks the server for its own count, fetches the file as a game would, and compares the two. If they differ, it asks once more, since somebody may have joined in between.

It fails with a message when the numbers still differ, when the file has the wrong form, or when it is the old sample. Each request may take eight seconds. It normally checks the machine it runs on, but another server can be named.

### Repairing kill and death totals in careers

**Understood** · [`correction`](../../server/deploy/repair-careers.js#L25)

Some match reports counted wrongly, so a few careers had totals that did not match their list of weapons. The server now corrects this for new matches. This tool looks through the careers saved earlier.

Kills or deaths without a weapon are put under "other", so nothing is lost. The totals themselves are changed only when one is too high and the other too low, and only with proof. For that, [`correction`](../../server/deploy/repair-careers.js#L25) needs two older copies of the file, from before and after the bad match, that point to exactly one match.

It normally only reports what it would do. With `--apply` it makes a copy and then writes the result, and the server should be stopped first. If even one career is unclear, it changes nothing at all.

### Access codes for the early, invite-only test versions

**Understood** · [`invite`](../../server/deploy/beta.js#L187)

Today anyone can choose test versions in the launcher, and this server is not involved. At first they were for invited players only, and that system still works for launchers from that time.

This tool makes a code of ten characters for one person. A code opens one or more lines of test versions. It can be switched off, given more lines, or freed for another player. A line can be closed, or its players moved to a new one. The server reads the changes without a restart.

On the server, [`betaAccess`](../../server/server.js#L3496) ties each code to the first account that uses it. After ten wrong tries in an hour, an address or account has to wait. The server then asks GitHub for the newest version and passes on a download link, so the large file never goes through the server. If GitHub does not answer, the last known list is used for up to an hour.

## The help bot in the chat community

### Answering players' problems in the community chat

**Understood** · [`discordMode`](../../server/issuebot/bot.js#L512)

A player with a problem can tag this bot in the project's Discord. The bot is a separate program and does not touch the game server's data. [`discordMode`](../../server/issuebot/bot.js#L512) collects the question, the message it was written under, up to 12 recent messages from the last two hours, and attached pictures and logs. It reads at most three pictures and three text files. Of a long log it keeps the start and the end, where the errors usually are.

This goes to an outside language model service, together with a handwritten text of facts about the game. That text can be changed at any time without a restart. The model may look things up before it answers ([`converse`](../../server/issuebot/bot.js#L401)): in the project's public code, in the release notes, and in players' public service records. The copy of the code is renewed every three hours. After ten rounds of looking things up, it must answer.

The bot can only read and reply. It cannot change an account, so it tells the player that a developer will take a look. It does not send the case to anyone. A picture that the service does not accept is left out, and the question is tried again without pictures. Every answer is saved in a file with the question and its cost. Nothing removes old entries from that file.

### Keeping the bot's costs and answers within limits

Part of [`rollLimits`](../../server/issuebot/bot.js#L450).

Each answer costs a little money. So the bot answers at most 100 questions a day and stops for the month when it has spent 5 dollars. One person gets three answers an hour and eight a day, with a minute between them. New chat accounts, less than seven days old, are ignored. These are defaults and can be changed. Moderators skip the limits for one person, but not the shared ones.

A player who reaches the daily or monthly limit is told why once a day. The hourly limit is explained each time it is reached. Further questions get only an hourglass, and so do questions that come too quickly. A question sent while the bot is still answering the same player is ignored. The bot answers in one support channel by default. It writes at most three answers at once. The counters are saved, so a restart does not reset them.

If signing in to the chat service fails, [`waitThenExit`](../../server/issuebot/bot.js#L657) waits before it stops, usually five minutes. The service allows only a limited number of sign-ins a day, and a bot that restarts too fast would lock itself out.

### Installing the bot beside the game server

**Understood** · [`halo3-issuebot.service`](../../server/issuebot/setup.sh#L35)

This script installs or updates the bot on the same machine as the game server. The bot gets its own account and may write only to its own folder. The two secret keys it needs are in a file that only the system's administrator can read. If they are not filled in yet, the script says so and does not start the bot.

The game server comes first on this small machine. The bot may use at most 200 MB of memory and runs with a lower priority. If it stops, it is started again after a minute.
