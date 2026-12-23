# Checking multiplayer shots

The PC multiplayer projectile query checks for a player moving onto the tip of a live BR, carbine, sniper or beam rifle round between updates. It requires the tip to be inside a current player collision node and an entry surface on that same node within the last 0.25 world units. The check skips the first sweep, previous impacts, detached player records, newly spawned players, passengers, dead bipeds and teleporter arrivals. Normal forward collision still runs when this check finds nothing.

The distributed host also charges firing error once for a locally queued BR or carbine round. A remote firing event still gets its usual increment. Weapon tags, normal sniper spread, damage and hit volumes are unchanged.

## Community recordings

Full Recording adds an optional BREC chunk for human BR, carbine, sniper and beam rifle fire.
A separate bot navigation and decision chunk may follow. Shot state bit 128 means observation closed
before the outcome window elapsed. Keep those shots separate from misses. See [Telemetry](TELEMETRY.md)
for the event limits, recording link and recovery rules.

In Game Diagnostics, `near_aim_without_credit` requires an identifiable human shot, a linked outcome
with no player damage credit, a visible target and less than one degree of measured error to the
target's chest. The stored value is truncated to tenths, so only 0 through 9 qualify. Missing firing
samples and incomplete observations cannot qualify. Use this screen to select incidents. It does
not establish a hitbox intersection, an unobstructed projectile or a registration fault.
Local trainer recordings can also include it. The summary setting sends no projectile trace. Hosts observe
human shooters and clients observe their own local slot. The setting on the recording machine controls upload.
The existing match metadata identifies the build. No extra identity fields or network messages are required.

Run `python -B port/tools/hit_evidence.py match.rec.gz` for counts or add `--details` for the decoded events.
The same command accepts the last local .rec chunk. Use the other chunks for the original tick input and world samples.
Header byte 43 indicates writer support. An absent tail can mean an old build, no relevant events, size limits
or a storage failure. Never interpret that as zero misses. The 384 KiB buffer keeps earlier events on overflow.
The footer counts rejected writes and displaced tracking slots. A displaced slot can lose several subsequent events.
The uploader retries compression without the extra chunk if necessary. The original file and upload limits apply.

- Group by recording, player slot, firing tick, signed 16-bit shot number and salted projectile handle.
  A queue event has no assigned shot number. Correlate by weapon, barrel, slot and time only as supporting evidence.
  Queue acceptance describes the barrel decision after inventory validation. Earlier rejections are outside this hook.
- Compare pre-cone aim, targeting, firing error, cone, spread and placed ray with actual sweep endpoints.
  Current motion is the recorder's display setting. A host cannot infer what a guest saw from that value.
  Context is the existing once-per-tick chest estimate. It can arrive after launch or be absent.
- Candidate events describe biped model tests after the broad phase, including misses, recovered entries and
  contacts losing to an earlier fraction. A candidate can still lose to later cover. The final step records the
  selected contact. An absent candidate does not establish a broad-phase fault.
- Compare shield and body changes with credited hits from the game's separate shot tracker. The resolution tick
  is the firing tick. Flags use the type 5 shot bits. Removal, vehicles, penetration, end-of-round closure and
  predictions can produce disagreements. The reader reports these for review, never as proof of lost damage.
- The upload is a simulation trace. It does not capture rendered frames, packets or a client's physical input device.
  For paired host and client evidence keep the two timebases separate. A recording does not guarantee its peer uploaded.

Run `python -B port/tools/tests/hit_evidence.py` for the CPU-only writer, gzip fallback and decoder checks.

## Capturing a short playtest

1. Set the process environment variable `HALO3_HITREG_TRACE=1` before starting the updated game. Capture its standard error. Tracing is off by default and writes a line for each step of each supported projectile, including bot fire.
2. Host a match with a stationary and a moving opponent. Try individual BR bursts, then scoped and unscoped sniper shots. Include a target behind solid cover. Keep one clip of a suspicious shot with its approximate time.
3. Above 30 FPS, compare **Settings → Display → Multiplayer Motion → Smooth** and **Current Tick**. Current Tick displays the latest published poses in live multiplayer and can make movement look less smooth. It leaves the simulation, camera input, campaign and film viewing unchanged.
4. Run the reader from the source root. Omit `--user 0` to include every shooter. Disable the trace for regular play.

```text
python -B port/tools/hitreg.py match.log --user 0 --details
```

## Following remote weapon fire

**Question** ? When the shooter saw a round leave the gun, how far did it get on the host?

Capture one short distributed multiplayer session from the remote shooter and the host.
Use builds with the [delivery trace](../../include/items/shot_delivery_trace.h) on both PCs.
Set the same trace mode on both PCs before launch and save standard error separately.
The default is off. Use `HALO3_HITREG_TRACE=1` for BR, Carbine, Sniper and Beam Rifle.
Use `HALO3_HITREG_TRACE=all` for a short test of other weapons. This includes automatic
fire, bots and mounted guns and can generate a lot of output.
Keep one connection per pair of logs. Avoid reconnects, restarts and concatenated sessions.
Turn tracing off afterwards. This opt-in log adds no packet fields or recording data.
Earlier paired BR logs remain readable. Single-PC traces from before paired delivery and
community recordings lack the identifiers.

Run the [paired reader](shot_delivery.py) from the repository root. Pass the shooter first.

```text
python -B port/tools/shot_delivery.py shooter.log host.log
```

In the [offline example](tests/test_shot_delivery.py), one round took two sends.

```text
BR 1 / attempt 1 | sent after 7 ms | no matching host event
BR 1 / attempt 2 | sent after 60 ms | host queue 15 ms | damage observed
Shooter IDs 1 | Packed attempts 2 | Matched host events 1
```

Both send times start at the same firing request. The synthetic host saw only the retry.
A missing match alone cannot prove a lost packet. The host's shield change came from
a controlled log sample. These numbers describe the test and do not measure game latency.

| Last evidence | What we know |
| --- | --- |
| Shooter request | The client reached the weapon fire reporting call. A request can stop before packing. |
| Packed attempt | The event fit in a packet. A rolled-back write uses no event slot. A positive local send size still needs host confirmation. |
| Matching host event | The host started processing that decoded fire event. An absent queue entry leaves its fate open. |
| Host decision | The handler accepted or refused the request. A separate record can explain a refusal or a barrel that did not fire. |
| Linked launch | The host created a projectile or reported allocation failure. Inspect the host log for contact and damage to individual targets. |

Use `--details` to inspect a suspicious attempt. The shooter ID groups retries.
The reader pairs the oriented channel IDs, full local sequence numbers, event position
among all committed event types, and transmitted entity bits. It never falls back to
the low sequence byte or nearby timestamps. The host ID follows the queued event to its
application. The host tick, shot, projectile and weapon identify the [projectile history](hitreg.py).
A decrease in shield or body values on a completed authoritative trace counts as observed
damage. It cannot identify the intended target or establish kill credit.

- `eligible_ms`, `packed_ms` and `send_ms` are cumulative from the shooter request to first
  eligibility, this committed write and its local send report. `rollbacks` covers the whole request.
- `decode_ms` runs from host channel processing to the incoming event callback.
  `queue_ms` runs from enqueue to application. The clocks are independent and coarse.
  Never add these to estimate one-way travel time. Tracing can affect timing.
- The local event and queue lookups each retain up to 256 entries per thread.
  Eviction, a thread change, differing sequence reconstruction, incomplete logs or ambiguous
  records can leave a round unresolved.

### Why the host did not launch a round

The [host handler](../../tu/networkinglibxbox/simulation_game_weapons.cpp) reports the
check it actually failed. The paired reader only attributes a reason to the matching
host event. A failed request with no reason stays unresolved.

| Host record | What to investigate |
| --- | --- |
| Firing object unavailable or unsupported | The referenced object no longer resolved or was the wrong type. |
| Invalid, inactive or empty slot | Compare the selected weapons and inventory when the host applied the event. |
| Unit damage flag | The unit failed its damage-state check. This alone cannot establish when the player died. |
| Weapon type mismatch or invalid barrel | Compare the weapon definition and barrel against the request. |
| Timing | Recovery, firing interval or both prevented firing. The detail fields are the engine's tick counters and durations. They are not a wait-time estimate. |
| Accepted, barrel did not fire | A magazine-backed barrel failed the firing checks. The loaded count is the value before the attempt. Other checks can also block the shot. |
| Accepted, no launch linked | A missing launch record alone cannot identify the cause. |

In the [offline BR reload check](tests/mp_network_shots.cpp), the host received the
request with an empty magazine during a reload. At the tested interruption boundary,
it loaded 36 rounds and fired one. With one extra tick left it accepted the event but
kept the magazine empty and fired nothing. During recovery it refused the event earlier.
Both 30 and 60 Hz fixtures produced these outcomes. This controlled example does not
establish a live defect or its frequency.

Run `python -B port/tools/tests/shot_events.py` for the nine refusal branches and
`python -B port/tools/tests/mp_network.py --only shots` for the joined timing, weapon
switch and reload cases. These tests run extracted engine decisions with stand-in
objects. The paired reader test separately checks the log format and association.

### What can be matched

The barrel's prediction type determines what can be linked. One weapon can use different
paths for different barrels, such as the Plasma Pistol's tap and charged shots.

| Path in the installed multiplayer maps | Projectile modes | What the report shows |
| --- | ---: | --- |
| Request only on the shooter, such as a rocket | 12 | Follow the request to the host launch even when the shooter has no local projectile. |
| Shooter launch and request, such as the Magnum or Shotgun | 13 | Match the request to the host. Multiple distinct launches can belong to one request. |
| Independent launches, such as the Assault Rifle or SMG | 21 | Separate totals per log, across all shooters including bots. There is no per-bullet event to match. |

These are 46 projectile-bearing barrel profiles across 40 distinct weapon tag paths in 11
multiplayer disc scenarios, including vehicle weapons and potentially unused content. They
exclude non-projectile barrels, grenades thrown by hand, melee, campaign and add-on maps.
They measure the routes found in the data. They cannot establish how often a player fires
a weapon or what percentage of shots register.

Names describe barrel reporting categories. A category can be shared or unclassified.
The projectile can have a different reporting type, so the reader checks the firing barrel
and launch, then follows the projectile handle. The Shotgun can reuse a single handle
for multiple pellet sweeps. A launch count is not a pellet count. A blast request shows
that the engine called area damage. It does not establish who lost health. A direct
damage observation covers only the logged biped impact path. Do not infer zero damage
from missing records, especially for delayed effects, attachments or explosions.

Run `python -B port/tools/tests/test_shot_delivery.py` for a CPU-only check. Add
`--maps <disc-maps-folder>` to exercise the reporting categories and routes above
with synthetic logs. The existing [weapon replay](tests/weapon_replay.py) separately
checks extracted firing code with local map inputs. The
[fixture](tests/shot_delivery.cpp) uses the real event writer, queue insertion, enqueue and
application functions. It supplies the clocks, packet space, transport handoff, queue
storage, codec, weapon callback and projectile observations. A paired live capture is still
needed to verify the complete path across two running games.

## Explosions

A blast has its own rules, so "it went off right next to him" needs its own answer. For each player
the engine asks, in this order:

1. **How far is the nearest part of the body?** Damage is full out to one radius and falls in a straight
   line to a second. Past that there is no damage at all, only screen shake.
2. **Is there cover?** The engine tries four points around the blast, then looks from each to the middle
   of the body. One clear line lets all the damage through. With none, there is no damage, even if the
   head or feet are in plain view. Cover never lets through a share.
3. **How much is left after shields?** Whatever the shield does not take comes off health.

Against a standing player with full shields a rocket kills within about 3.0 m, breaks the shield within
4.8 m, hurts out to 6.1 m and shakes the screen out to 30 m. These are the disc's own numbers.

### See it in a match you host

1. Set `HALO3_HITREG_TRACE=all` before starting the game and capture its standard error.
2. Host a multiplayer match. The log is off by default, stays on your PC and changes nothing in the game.
3. Run `python -B port/tools/explosions.py game.log`. `--player 3` keeps one player's explosions.

```
0:00.2  Rocket launcher, player 7
    player 2   2.3 m away  KILLED  shield 100% to 0%, health 100% to 0%
    player 5   3.6 m away  HURT  shield 100% to 0%, health 100% to 35%
    player 8   4.4 m away  SAVED BY COVER  something solid was between the blast and the middle of the body
    player 11  8.6 m away  TOO FAR  this blast hurts out to 6.1 m
```

It covers every explosion the host works out, including grenades and vehicles. Players inside vehicles are
not listed. A joined player's own game cannot write this log, because only the host decides the damage.

### Replay explosions from recordings

`python -B port/tools/tests/blast_replay.py` flies rounds through the engine's flight, cover and area damage
functions in a made-up room and checks the rules above. It needs no game files. With recordings from a hosting
PC and local maps it replays the recording player's rockets and Brute Shot rounds, then compares the damage:

```
python -B port/tools/tests/blast_replay.py --maps <disc-maps-folder> --maps <add-on-maps-folder> <recordings>
```

Over 2,671 rounds from community recordings, the typical recorded damage was within 4 points of the replay, out
of 115, in every distance band. Of those with a recorded time, 84% went off within two ticks of the replayed
one. The rest are left out. The map mesh has no vehicles, crates or placed Forge pieces. Other limits:

- Other players move between samples taken ten times a second. The body is a capsule, not the animated model.
- Only the host sees where everyone really was, so recordings from joined players are left out.
- Autoaim is not replayed. The recorded aim is used as it is.
- A rocket keeps the forward speed of the player who fired it. Standing starts give slower rockets.

## Reading the evidence

- Match a launch to its step and damage records by projectile and shot. A hosted request can precede creation. The reader pairs a nearby request by weapon, owner and barrel when available.
- `aim` is the direction before the barrel's random cone. `ray` is the final placement direction. `velocity` and the step endpoints show the travel path. Step end is the requested destination. The fraction places the contact between start and end.
- `continuing=1` means the round was eligible for the added check. A fraction of zero alone does not identify which collision test won.
- The reader groups results per launched projectile. A penetrating round can touch several objects. Inspect the individual damage lines for each target. A missing damage event, target removal, unchanged raw vitality or an incomplete recording each needs separate review. Prediction alone cannot confirm host damage.
- Compare a suspicious case against the host log and the firing frame. An aim sample from a later tick can have a different direction. A centre-screen reticle cannot establish the final projectile ray.

The offline checks in `port/tools/tests/hit_registration.cpp` use translated test shapes. The shot observer fixture feeds the production firing, early damage, delayed damage and closure routines with controlled player and visibility inputs. The trace reader and display setting have independent fixtures. The Windows commands are in `.github/workflows/beta-regression.yml`.
