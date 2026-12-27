# Bot reasoning

The new on-foot policy (2) is on by default. To compare, set HALO3_BOT_BRAIN in the game process environment before launch; it is read once. 0 keeps the earlier policy. 1 keeps it too and evaluates shadow bids. Anything else is 2. Scripted journey tests and vehicle control retain their existing decisions.

## Where it is in the code

A bot's turn is one page: `bot_play_turn` in `mp_bots.cpp`. It takes the steps below in order, 30 times a second. Each step has a file of its own, `mp_bots_step_<name>.inl`. What the steps find out and hand on is in `s_bot_now` (`mp_bots_now.inl`), with a line on every value. What a bot remembers from one tick to the next is in `s_bot_brain`.

| Step | What it settles |
| --- | --- |
| begin | Is it alive, what is in its hands, how hurt is it |
| look, track | Who is in view, what the motion tracker showed, and who the target is |
| objective | What the game, the team or a teammate asks of it, and whether that or the fight comes first |
| survive | Where to fight from, and breaking off a losing fight |
| pickup | A weapon or equipment worth going over to |
| choose | What it does now, and where. Ends with one destination ("How it decides", below) |
| travel, route | What happens on the way, and the way itself |
| aim, turn | Where to look, and turning there as a hand on a stick does |
| steer, unstick, avoid, air, edge | Which way to push the stick, and everything that can change that |
| act | Trigger, melee, grenades, equipment, reloading, changing weapon |
| report | The logs and the finished set of inputs |

To move code about without changing how bots play, use `repeat.py` (LAB.md, "The same match again"): the old and the new build must play the same match tick for tick.

## How it decides

One thing at a time (`mp_bots_choice.inl` is the rule, `mp_bots_step_decide.inl` what there is to choose from). Staying alive comes before a fight, and a fight before an errand. An errand is the objective, a teammate's call, a job from the team, a weapon, a hunt, a place to watch from, or walking its own ground. It is chosen once, by what each is worth, and then seen through. A bot looks at everything again only when:

* it has nothing in hand, it is done, or it gets nowhere (three seconds on the spot, ten seconds no nearer, a second and a half with no way there);
* a fight or a dash to cover is over;
* something clearly better has turned up that was not there the last time it looked;
* four seconds have gone by, a little more for a patient bot.

What it is doing counts for a little extra each time. An errand that led nowhere is left alone for a while, unless there is news of it. What the game asks is never given up as hopeless: the bot takes another way round instead. A task from the team is kept for four seconds or so when the next one is no more urgent and nothing has happened to the flag, hill or zone it is about, because there is always somebody a step nearer.

In the logs, `errand` is what it took up and why (`e_look`), and `mind` is a change of mind: it dropped something that could still be done. `bot_choice.cpp` tests the rule. The earlier way, in which every option was weighed again each tick (`mp_bots_step_choose.inl`, `mp_bots_intent.inl`), is still there to compare with: `HALO3_BOT_SIM_AB=134217728` gives it to half the players of a simulated match, and `HALO3_BOT_SIM_AB_SWAP=1` to the other half. The two sides of a map are not equal, so play a match both ways round before judging.

## When it gets nowhere

Every 26 ticks `unstick` asks whether a bot that walked all that time is still where it was. If so it is stuck: it steps out sideways, plans its way again and trusts the way it was on a little less. Three things looked like that, or caused it, and were not the map's fault:

* A bot that turned round, because its errand changed, is back where it was after a second as well. It has walked, so it is given another second first (event `turned`).
* The ledge check (`edge`) runs after `unstick`. It may end a way out the bot is already walking, not one picked that same tick: that held a bot at a ledge for good.
* A shield door is a crate to the engine. Steering clear of crates (`avoid`) must leave out what is walked through, or it puts the bot against the door's frame.

The steps run in order and each can overrule the one before. When a bot stands still, look first for a later step undoing an earlier one. `HALO3_BOT_SIM_AB=268435456` gives half the players the earlier way.

## What changes

In active mode the goal, tactical method and current movement intent have separate lifetimes. A player keeps their strategy across a change of unit on the same side. Their tactical target and movement commitments must be revalidated. Round, team and player identity changes clear the strategic context. Role and threat changes, a new score, carrying an objective or entering the final 15 seconds can prompt a review. A routine strategy change normally takes 20 to 40 seconds, depending on patience.

The method now follows from the errand in hand (`manner`) and leans the route. With the earlier way it is chosen on its own: it uses the current task or existing between-fights plan. Progress, a different target, team availability and route failures can trigger earlier review than the normal 8 to 16 seconds. A short fight pauses the method's review clock for up to eight seconds. An objective change can still supersede a paused method. The method influences route weights and candidate scores. The immediate layer continues to generate ordinary inputs.

The local recorder stores goal, method, review reason and pause status in bits 16–28 of the existing state word. Older frames leave these bits clear. The incident viewer shows these fields alongside movement and weapon inputs. The horizon event in brain_trace.py gives a change history between incidents. A resume means the movement interruption ended. Compare the method and actual intent before and after to determine whether the same plan continued.

* The shared tick snapshots the previous bot messages. Only living bot teammates with matching unit and side can exchange requests. The snapshot expires after three ticks. A human teammate is never assumed to have accepted an invitation.
* A person cannot write on the board, so a call is made for him from what his teammates can see: he is shooting at someone, or being hit, and the enemies called out round him outnumber the teammates beside him. The nearest free bot answers it like any other request. Nobody asks him for anything. The `person` event gives the state of his call and who it is to. `HALO3_BOT_SIM_PERSON=<slot>` has the other bots treat one of theirs that way in a simulation.
* Each bot compares an objective suggestion against its own task using travel distance, urgency of the role, personality and claims. A declined assignment is temporarily penalised at the next team allocation. An offer changing does not itself clear a bot's route in active mode.
* A pressured player can request one helper. The recipient checks combat, ammunition, safety, route and duty, then offers movement to the caller as an intent. A higher priority can veto it. The caller only gets an incoming-support adjustment when the helper has closed distance and is nearby. Approach expires after 120 ticks or 45 ticks without progress. Arrival means proximity, not proof of a clear shot.
* Bots approaching the same objective can prefer less crowded routes. The secondary player yields the direct lane by increasing a soft route cost. This does not guarantee a second path.
* A vulnerable armed bot weighs estimated travel to cover against a short exposure window. A weak opponent, favourable odds or approaching support can make a trade more attractive. The numbers are tuning heuristics, not calibrated survival probabilities.
* One errand at a time selects movement ("How it decides"). Aim, weapon inputs and other physical actions remain under the existing controllers. No simulation state is written.

## Reading results

The advice event uses a bit mask. 1 adopts the proposed task. 2 keeps the bot’s task and prefers a wider route. 4 favours convergence. 8 adds 0.55 to the objective bid for a nearby urgent suggestion. Zero means no part was retained. These are preferences, not proof that a different route existed or that an objective won. A partial response leaves the suggested job available to others.

After a refusal, a caller avoids that particular unit for 150 ticks and can approach someone else after three ticks. A referral suggests an available teammate. The caller checks the candidate again before asking. Twelve ticks of lost contact are tolerated during a request. The handoff event reports an overlapping guard or escort already executing the same duty nearby. It ends if coverage disappears. It does not summon a replacement from elsewhere.

Use the existing bot play log or simulator output. Run `python -B port/tools/botsim/brain_trace.py path/to/play.log --bots 2 5` to read the selected speakers in tick order. Omit the filter for the full team. Slots can be reused across lives. Read death and spawn events in the source log when checking a particular exchange.

Shadow compares adjusted cover, combat and support bids on the current observations. It does not run another game, reassign tasks, reroute players or predict future motion. A shadow top bid is before the final stride lock. Only an active run can establish the resulting movement. Compare against legacy using the same map, mode, teams and difficulty.

## Checks before promotion

1. CTF with both flags out. Check that the last escort can refuse help, somebody still hunts and relief releases a defender.
2. Assault with a live bomb. Check that urgent disarms survive requests and compare actual disarm attempts and time on site.
3. Hill and Oddball. Check approach diversity, scoring time and delayed or abandoned pushes.
4. Team Slayer and free-for-all. Verify request lifetimes and zero cross-side assistance, including deaths and respawns.
5. Compare deaths during cover runs, successful escapes, fight outcomes, stalling and objective progress. Inspect actual input and movement frames before drawing conclusions from a priority change.

There is no speech synthesis, free-form dialogue or general multi-step negotiation in this pass. Messages are fixed-size local records. The illustrative HTML scenarios are not engine traces.
