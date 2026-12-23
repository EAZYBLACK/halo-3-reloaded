# Engine source map

Start with the question you need to answer. The initial source survey used `eac8057f`. Source links and scope examples were rechecked at `19b614b9`. Individual studies retain their original baselines. The tools read the checkout you run them in. All findings here are static unless a test is explicitly identified.

| Question | Route |
| --- | --- |
| Where does a retail address or an original Havok name lead? | [Source and metadata index](source-index.md) |
| Which functions can we locate and which did the offline cases enter? | [Function inventory, parser limits and measured execution](function-map.md) |
| How much do we know about each file? | [Gameplay checks and source traces](gameplay-reviews.md), [AI file reviews](ai-reviews.md), [networking file reviews](network-reviews.md), [menu and HUD file reviews](interface-reviews.md), [match file reviews](game-rules-reviews.md), [world, player and camera file reviews](world-reviews.md), [animation, effect and sound file reviews](animation-effects-sound-reviews.md), [loading, memory and system file reviews](loading-and-system-reviews.md), [object, door and equipment file reviews](objects-reviews.md), [character file reviews](characters-reviews.md), [vehicle reviews](vehicle-reviews.md), [graphics file reviews](graphics-reviews.md), [physics file reviews](physics-reviews.md) with [shapes](physics-shapes-reviews.md) and [tools](physics-tools-reviews.md), [reviews of the other bought-in parts](library-parts-reviews.md), [one example per tagged file](source-scopes.tsv) and the combined report from `python -B port/tools/engine_map.py --reviews` |
| What about the 21 files without named address tags? | [Disc and TU2 matches, behaviour checks and confidence ratings](unit-reviews.md) |
| How does reverse input become braking, and how does a tank turn? | [Gear changes, wheel requests, grip and damping](vehicle-reviews.md) |
| Does a collision record mean a player took damage? | [Contact forces, boost, damage credit, prediction and melee](impact-reviews.md) |
| Can two landed shots and the same kill yield different assists? | [Follow a shield break from the trigger to the Slayer scoreboard](trigger-to-score.md) |
| Can a well-spaced burst arrive too late to deal damage? | [From packet timing to a crossing target and shield loss](br-delivery.md) |
| Which weapon modes were tested with installed settings? | [Weapon matrix](weapon-matrix.md), [BR and damage results](weapon-validation.md) and [multiplayer delivery](multiplayer-network.md) |
| How far can we follow one shot from input to points? | [Trigger-to-score guide with evidence and gaps at each step](combat-guide.md) |
| What happens between pulling the trigger and creating a projectile? | [Eligibility, burst timing, ammo, reload, charge and multiplayer dispatch](weapon-firing.md) |
| Which target gets hit, and can cover stop a blast? | [Projectile travel, first contact, penetration and damage replay](projectile-flight.md) |
| Why did a rocket beside a player do nothing? | [Blast reach, cover, screen shake and delay](explosions.md) |
| Does seeing a hit mean the host counted it or dealt damage? | [Fire events, authority, impact effects and shot statistics](shot-registration.md) |
| Why can a landed shot leave health unchanged, or a death go uncredited? | [Team rules, shields, headshots, death requests and recovery](vitality-reviews.md) |
| Who gets the kill when a wounded player dies, and who gets an assist? | [Killer selection, suicides, betrayals, driver assists and death messages](death-credit.md) |
| How do kills and assists turn into Slayer points, team totals and tied places? | [Scoring, partial updates and scoreboard rows](slayer-reviews.md) |
| Which combat functions and conditions did the offline tests actually reach? | [Measured calls, missing outcomes and reproduction commands](fixture-coverage.md) |
| What if a function has no current source tag? | [Candidate search and manual review](source-candidates.md) |
| Which system owns a callback, and when is it called? | [Lifecycle, zone transitions and shutdown](lifecycle.md) |
| When can a mission script run, and which machine acts? | [Campaign script scheduling and dispatch](campaign.md) |
| Which command does an opcode run, and why are some names duplicated? | [Script names, opcodes and evaluator bodies](script-names.md) |
| Where is a global stored and can a co-op host relay a write? | [Script globals, aliases and AI throttling](script-globals.md) |
| How does a script convert a number, enum, AI selection or object? | [Value types, conversions and object lists](script-types.md) |
| Why did a player move with no volume event? | [Trigger tests, player placement and Havok](placement.md) |
| How does a biped go from unsupported to airborne? | [Fall timer, vertical velocity and landing](biped-motion.md) |
| How does body type or tick length affect contact thresholds? | [Havok quality matrix and dispatcher cache](collision-quality.md) |
| Which shape pair handler runs and which collider goes first? | [Agent registration and lookup](collision-dispatch.md) |
| Which contacts can become support? | [World step and contact lifetime](havok-contacts.md) |
| When can object and rigid-body velocities disagree? | [Motor dispatch and component activation](motor-tables.md) |
| Which velocity does a peer see and how are corrections selected? | [Network position corrections](position-corrections.md) |
| Why do spawn requests, living counts and activation events disagree? | [Encounter placement and activation](encounters.md) |
| Did a squad receive the order and when will it decide? | [Objectives, task assignment and HS status](objectives.md) |
| How does an enemy notice, decide, move, fight and talk? | [How the AI works](ai.md) and [reviews of its files](ai-reviews.md) |
| How do machines join, share a match, choose a host and lose packets? | [How online play works](network.md) and [reviews of its files](network-reviews.md) |
| Why did a screen open, what does a menu option do, and what does the HUD show? | [How the menus and the in-game display work](interface.md) and [reviews of its files](interface-reviews.md) |
| Why did the round end, why did I spawn here, and what is in a checkpoint or film? | [How a multiplayer match works](game-rules.md) and [reviews of its files](game-rules-reviews.md) |
| What is a map made of, what does a line hit, what gets drawn, and what moves the camera? | [How the world and the camera work](world.md) and [reviews of its files](world-reviews.md) |
| What makes a body move, what can an explosion do, and why did I not hear that? | [How animation, effects and sound work](animation-effects-sound.md) and [reviews of its files](animation-effects-sound-reviews.md) |
| How does a map load, where does memory go, and what happens in a crash? | [How maps, memory and the system work](loading-and-system.md) and [reviews of its files](loading-and-system-reviews.md) |
| Why did my weapon vanish, how does a switch open a door, and what does equipment do? | [How objects, doors and equipment work](objects.md) and [reviews of its files](objects-reviews.md) |
| Which action interrupts which, when does a melee land, and why is this body stiff? | [How characters act, move and die](characters.md) and [reviews of its files](characters-reviews.md) |
| How is each vehicle driven, how does a turret aim itself, and how does the Scarab walk? | [How vehicles and the Scarab work](vehicles.md) and [reviews of its files](vehicle-reviews.md) |
| In which order is a picture drawn, where do light and shadow come from, and what limits are there? | [How the picture is drawn](graphics.md) and [reviews of its files](graphics-reviews.md) |
| How do bodies touch, stack, sleep and swing, and how is a fast one stopped at a wall? | [How physics works](physics.md) and the reviews of [steps and bodies](physics-reviews.md), [shapes](physics-shapes-reviews.md) and [tools](physics-tools-reviews.md) |
| How does a video play, how is a saved state packed, and what else was bought in? | [Bought-in parts](library-parts.md) and [reviews of their files](library-parts-reviews.md) |
| How does the PC version work as a whole, and what looks wrong in it? | [How the PC version works](pc-version.md) |
| What did the PC version change inside the original engine, and what plays differently? | [Every changed file, one line each](pc-changes.md) and [the changed headers](pc-header-changes.md) |
| What did this project add, and what does each added file do? | [Sound, video and voice](pc-sound-and-video-reviews.md), [controls and window](pc-controls-and-window-reviews.md), [console kit stand-ins](pc-console-kit-reviews.md), [files, saves and system](pc-files-and-saves-reviews.md), [start-up and map conversion](pc-startup-and-maps-reviews.md), [menus, settings and the Guide](pc-menus-and-guide-reviews.md), [shaders, textures and picture effects](pc-shaders-and-picture-reviews.md), [online play on the player's PC](pc-online-reviews.md), [the graphics device and Direct3D](pc-direct3d-reviews.md), [the project's own server](pc-server-reviews.md), [campaign bots and bot records](pc-campaign-bots-reviews.md), [the shared renderer and Vulkan](pc-renderer-reviews.md), [how multiplayer bots know and use maps](pc-bot-maps-reviews.md), [the launchers, installers and small tools](pc-launcher-reviews.md), [how multiplayer bots think and play](pc-multiplayer-bots-reviews.md), [shared headers](pc-shared-headers-reviews.md) and the list from `python -B port/tools/engine_map.py --port` |
| What does this behavior number do and what starts it? | [Every behavior, its trigger and who can use it](ai-behaviors.md) |
| What can this actor choose, and which child wins? | [Behavior registry and actor-specific selection](behaviors.md) |
| Where does co-op AI control go when the slots fill up? | [Actor slots, motion channels and pose fallback](actor-controls.md) |
| What existing evidence can I reproduce? | [Offline checks](../../port/tools/tests/) and [diagnostics](../../port/tools/TELEMETRY.md) |

## Reproduce the map

Run from the repository root with Python 3.9+ and Git. The index commands read source and print results. Redirect a table to a local TSV for filtering. The motion, AI, combat and script conversion fixtures also need Clang++ and compile small CPU executables one at a time.

```sh
python -B port/tools/engine_map.py
python -B port/tools/engine_map.py --systems
python -B port/tools/engine_map.py --units
python -B port/tools/engine_map.py --reviews
python -B port/tools/engine_map.py --changes
python -B port/tools/engine_map.py --port
python -B port/tools/record_index.py
python -B port/tools/tests/record_checks.py
python -B port/tools/tests/trigger_score.py
python -B port/tools/source_index.py
python -B port/tools/source_index.py --havok
python -B port/tools/tests/test_source_index.py
python -B port/tools/hs_index.py
python -B port/tools/hs_index.py --find 42
python -B port/tools/hs_index.py --find teleport
python -B port/tools/hs_index.py --tsv
python -B port/tools/tests/test_hs_index.py
python -B port/tools/hs_globals.py
python -B port/tools/tests/test_hs_globals.py
python -B port/tools/hs_types.py
python -B port/tools/tests/test_hs_types.py
python -B port/tools/tests/hs_cast.py
python -B port/tools/motor_index.py
python -B port/tools/tests/test_motor_index.py
python -B port/tools/tests/biped_motion.py
python -B port/tools/tests/collision_quality.py
python -B port/tools/tests/collision_dispatch.py
python -B port/tools/tests/ai_decisions.py
python -B port/tools/behavior_index.py
python -B port/tools/tests/test_behavior_index.py
python -B port/tools/tests/behavior_decisions.py
python -B port/tools/tests/actor_controls.py
```

**Inventory** counts registrations. A name, an address, a matching evaluator body and a trace of its effects answer different questions. There are 1,099 tracked C++ files under `tu/` at this revision. The unit list reports which have direct references here. A single reference does not establish how much of a file is understood. The port's own files, the headers it adds and the original files it changes are counted too, with `--port` and `--changes`. The original headers that it leaves alone, the build scripts, the tests and the analysis tools are not.

**Source traces** identify decisions, inputs, writes and exits. Link a symbol to its precise source line with the symbol as the label. The checker catches moved labels in linked source files. It cannot verify control flow, conditional compilation or Xbox equivalence. Recheck changes to the body even if the label stayed put.

When lines move, run `python -B port/tools/refresh_engine_links.py <base>` with a commit where the current notes still matched the source. Inspect the proposed counts, then add `--write` to update unchanged lines. The helper refuses to rewrite a page that changed since the base. A nonzero exit can leave safe moves applied and lists rewritten targets for manual review. Inspect the diff and rerun `python -B port/tools/engine_map.py` and `python -B port/tools/tests/test_unit_evidence.py` afterwards.

**Runtime evidence** should include build, map, simulation mode, observed state and a control. Distinguish a callback registration from a call observed in play. Where a recording omits an event, check the producer and its filters first.

## Next questions

1. Trace the path from a failed or interrupted zone resource commit through retry, rollback and script wake-up. The [lifecycle trace](lifecycle.md) identifies where teardown has already happened.
2. Follow packet acknowledgement and predictive entity remapping between [the prediction producers and correction consumer](position-corrections.md).
3. Check whether compilation rewrites [`cond` (slot 3)](script-names.md) before dispatch and which `cs_abort_on_*` opcodes it selects.
4. Compare the [AI oddities](ai.md#open-questions) with the Xbox code, starting with the nine behaviors that nothing reaches and the callbacks that look swapped.
5. Check [actor slot](actor-controls.md) reuse when a delayed controller update arrives after a checkpoint or a different unit has taken the slot.
