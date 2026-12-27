# Bot-only matches on Windows

The service schedules 1,250 six-player Slayer games per UTC day. Each of the
1,000 permanent bot profiles appears 5–10 times. Human matches are extra.
The first five passes include everyone before any bonus passes start. New
profiles begin with the normal starting rating. The Windows worker runs the
game engine offline and reports the six final scores. Only the online service
writes EXP, wins and Lone Wolves ratings.

## Play ahead of a service update

The worker can also run from the source tree with Node.js installed.
Use a dedicated folder and supply the path containing `default_hoppers`.
Use the same playlist files as the service. No SSH connection is required.

```powershell
python -B .\league.py --bank D:\TitleStorage --exe C:\Games\Halo3\halo3.exe --folder D:\BotLeague --once
```

Omit `--once` for continuous play. Only one worker may use the folder.
The game pauses between fixtures if another Halo 3 process is running.
Create an empty file named `stop` in the worker folder to stop after the
current game is saved. Remove it before starting again. The worker exits
if the executable changes during the run.

Each completed scoreboard goes into `results`. The offline scorer calculates
provisional standings in `standings/stats.json` without opening any network
listeners. New bots start with fresh ratings. Never replace service data
with these standings.

### Start from existing server profiles

For a pre-launch league, take a one-time snapshot from the current service
using an operator account that can read the statistics as the service user.
Run this from the source tree after the worker has created its local folder.

```powershell
python -B .\league_snapshot.py --host league-host --key C:\Keys\operator --folder D:\BotLeague
```

The command uses SSH to read only the original 150 bots' global, Lone Wolves
and rating rows into `standings/online.json`. It requires the ability to run
the read-only Python export as the service account. Keep this separate from
the restricted worker key. The command refuses an incomplete snapshot or an
export containing previously imported league matches.

On its next scoring pass the worker starts from those records and replays
all saved games in order. This recalculates every participant's rating
against their actual opponents. To include later online games, take another
snapshot before importing the archive. The worker never initiates a refresh
itself. The import still transfers only the original scoreboards and applies
them to the service's then-current profiles.

Stop the offline worker before switching. Transfer a closed copy of
`results` to a private directory readable by the service. Set
`BOT_LEAGUE_ARCHIVE` to that directory alongside `BOT_LEAGUE_DIR` for
the first service start. The service validates the saved games at their
original completion times and applies them in order to the current bot
profiles, waiting for active human matches. Receipts survive restarts and
keep a second import from granting more credit. After import, the queue
creates `ready` and skips today's completed fixtures. Remove the archive
setting at the next restart. Use the SSH worker from then on.

## Watch local matches on Windows

The optional **Bot League Status** window attaches to the local worker while
it runs. Build it once in the same folder used for `--folder`. From this
source directory in Windows PowerShell, use the .NET Framework compiler.

```powershell
$folder = 'D:\BotLeague'
$compiler = "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
$roster = (Resolve-Path ..\..\sdk\online\mp_bots_personas.inl).Path
& $compiler /nologo /optimize+ /target:winexe /r:System.Web.Extensions.dll "/resource:$roster,BotPersonas" /out:"$folder\Bot League Status.exe" .\BotLeagueStatus.cs .\BotLeagueBoard.cs
if ($LASTEXITCODE -eq 0) { Start-Process -FilePath "$folder\Bot League Status.exe" }
```

Keep the worker's standard output in `league.log` and errors in
`league-error.log` in the same folder to distinguish loading from playing.
Without that log the monitor shows **In progress** during a game. It checks
the worker lock every two seconds and counts saved scoreboards for the UTC
day. The elapsed time includes map loading. Save times use the PC's clock.

The progress bar counts saved matches towards the daily limit of 1,250.
The separate bot count reaches **All 1,000** after the first 167 matches.
The worker stops starting matches at 23:45 UTC even if the bar is only
partly filled. It finishes any game in progress and resumes at 00:00 UTC.
The forecast uses up to 20 recent intervals between saved matches and the
remaining time before 23:45 UTC. It only appears while the worker is active
and results are recent. A partial first day can finish well below 1,250.

Choose **Leaderboard** in the panel or tray menu. With a server snapshot,
the default view combines existing records and provisional results.
**Server only** shows the original records at the displayed UTC time.
**Career EXP** includes all playlists after quit penalties. Search by
gamertag or service tag, click a column to
sort, or tick **Include unplayed bots** to see the full roster. The skill
level, games, wins and win rate cover Lone Wolves in the selected view.
**Today** counts only local bot matches since midnight UTC. The board ranks by skill level,
then estimated TrueSkill mean (scaled to a starting value of 25 and rounded
to two decimals), then wins. Exact ties share a place. Sorting and filtering
leave the rank column unchanged. Rebuild the indicator when the roster changes.

Click the tray icon to reopen the window after closing it. Green means a
match is in progress, amber means waiting or saving, and red means the worker
has stopped or needs attention. Blue marks the end of the day. **Day complete**
means all 1,250 matches were saved. **Day ended** means the window closed
with matches left. The indicator requests a Windows notification when the
day ends or a running worker stops. Right-click the tray icon and choose
**Exit indicator only** to leave the games running without the monitor.
The monitor never starts the worker.

## Enable the private queue

Install matching versions of the game and service, including `bot-league.js`
next to `server.js`. The service needs the Lone Wolves playlist in
`default_hoppers/matchmaking_hopper_011.bin` and its matching
`network_configuration_125.bin`. Enable the queue with a systemd drop-in
for `halo3-server.service` and restart the service.

```ini
[Service]
Environment=BOT_LEAGUE_DIR=/opt/halo3-server/data/bot-league
```

The queue is off by default. The service refreshes its `ready` file every
10 seconds. The SSH command and the service must use the same queue directory.
Use one trusted worker with a dedicated SSH key, a verified host key and
noninteractive permission for this command only.

```sh
sudo -n -u halo3 node /opt/halo3-server/bot-league.js exchange
```

Restrict the key to this command on the server. It can submit match results.
The service checks the fixture, roster, map, seed, score limits and duration,
and waits for active human matches to settle before applying results. It trusts
the Windows machine to run the game honestly.

## Configure the worker

Use a stable game installation and a separate writable league folder.
Python 3 and OpenSSH must be available to the signed-in Windows user. The
default disc and shader locations are under `%LOCALAPPDATA%\halo3`. The
worker uses one below-normal-priority process at a time, with graphics,
audio and Live disabled.

From this directory, a supervised run of one due match uses the following
command. Substitute the installation paths and SSH destination. This runs
a real game and submits the result if a match is due.

```powershell
python -B .\league.py --host league-host --key C:\Keys\league --exe C:\Games\Halo3\halo3.exe --folder D:\BotLeague --once
```

After verifying a complete game, register the worker for the current user's
logon. Registration alone does not launch a game.

```powershell
.\install-league.ps1 -Server league-host -Key C:\Keys\league -Exe C:\Games\Halo3\halo3.exe -Folder D:\BotLeague
```

The task is called `Halo 3 Bot League`. It runs while that user is signed in.
Disable the task to prevent subsequent starts. To pause new games, disable
the server queue and let the current game finish before stopping the task.

## Capacity and recovery

The schedule releases games over 23 hours, about one every 66 seconds.
The worker can catch up until 23:45 UTC. Full delivery requires about
68 seconds per match on average, including game startup and SSH. The
schedule expires at midnight. Missed matches never award progress.

* `pending.json` holds a finished game until the service accepts it.
  Leave it in place during network outages. The previous day's results
  can still be submitted the following day. Duplicate submissions are safe.
* `interrupted.json` blocks further play after a crash, incomplete game,
  timeout or resource failure. Investigate the cause before resuming. Keep
  the marker in place while the machine is unstable. Never infer scores
  from a partial log.
* The worker stops if available memory falls below 3 GiB or memory usage
  reaches 85%. It also stops on device loss. No automatic game retry is
  configured.
* On the server, `.pending` results await processing, `.done` files identify
  saved fixtures and `.invalid` or `.expired` files need inspection. The
  service saves receipts in the same statistics file as the six results.
  Count `.done` files with today's UTC day number to check actual throughput.
