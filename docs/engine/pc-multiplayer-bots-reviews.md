# Reviews of the multiplayer bots

How the bots in multiplayer get into a match, what they are allowed to know, how they decide, fight and move, and how their play is recorded and tested.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Getting into the match

### What a multiplayer bot is

**Understood** · [`make_virtual_bot_address`](../../port/sdk/online/mp_bots.cpp#L312), [`port_bot_ai_generate_action`](../../port/sdk/online/mp_bots.h#L33)

A multiplayer bot is a player without a person. It takes a seat in the lobby like anybody else. Its network address is invented by [`make_virtual_bot_address`](../../port/sdk/online/mp_bots.cpp#L312), and no PC answers there. The host's PC plays for it.

In every step of the game, the host asks [`port_bot_ai_generate_action`](../../port/sdk/online/mp_bots.cpp#L9159) what the bot's controller would be doing: sticks, buttons, where it looks. Only that goes into the match. The bot's program does not move bodies, change ammunition or decide hits. The original game does all of that, as it does for people. For everyone else, and for a saved film, a bot is an ordinary player, and their PCs need no bot code to play the match.

Usually each bot counts as a party of one. Where parties play against parties, the bots are added as one party of the size that is needed.

### Filling a search or a custom game with bots

Part of [`port_bots_session_idle`](../../port/sdk/online/mp_bots.cpp#L7753).

Bots come in when there are too few people. In matchmaking this is on unless the player changes it: the first bot joins after about eight seconds of searching, or after three once a group is being put together. With "delay" it is 45 seconds, and "off" means people only. The others follow one at a time, somewhat more than half a second apart, except where a whole party of bots is needed.

[`compute_matchmaking_target_players`](../../port/sdk/online/mp_bots.cpp#L800) decides how many are needed. Small playlists are filled to their maximum. Large ones are filled to twelve, or to their minimum if that is higher. Teams are kept even. When a person joins and there is no free place, a bot gives up its seat.

In Custom Games the player picks a number from none to fifteen, and none is the default. Bots are added as far as there is room, and shared out over the teams.

There are no bots in a lobby with somebody who plays another project's version of the game. The server is asked about that, and until it has answered none are added. If the host leaves, the bots are taken out first.

### Keeping the bots when the host changes

Part of [`port_bots_follow_host_change`](../../port/sdk/online/mp_bots.cpp#L7700).

While a matchmaking group forms, the PCs may agree that a different one should be the host. Each PC has to answer before that can happen, and an invented address never answers. The group used to wait for about 25 seconds and then fall apart.

[`port_bots_follow_host_change`](../../port/sdk/online/mp_bots.cpp#L7700) settles this. In that phase the bots count as having answered, they keep their seats, and the new host plays them from then on. It is done only when the other PC runs a version that knows the same rule, which it can tell from the version number the game reports. In any other phase, a group with bots in it keeps the host it has.

### Names, and a record that follows each bot

**Understood** · [`k_bot_personas`](../../port/sdk/online/mp_bots_personas.inl#L14), [`bot_profile_pick_persona`](../../port/sdk/online/mp_bots_profiles.inl#L208)

[`k_bot_personas`](../../port/sdk/online/mp_bots_personas.inl#L14) lists 150 invented players. Each has a name, a service tag, armor, colors, an emblem and one of four levels of natural talent. Most are in the two middle levels.

A name always belongs to the same identity, on every host. So the server keeps experience, rank and games played for it, as it does for people. A new one starts at the bottom, as a new player would.

In a playlist, [`bot_profile_pick_persona`](../../port/sdk/online/mp_bots_profiles.inl#L208) looks at the average rating of the people in the lobby. It takes the 40 bots closest to that and picks one of them at random, leaving out those who were met too often lately. In other games any free name will do.

Nothing in the name says "bot". The sign is the small mark that people have beside their name in the lobby: bots do not have it.

## One turn of a bot

### What all bots share, worked out once per step

Part of [`bots_shared_tick`](../../port/sdk/online/mp_bots.cpp#L8282).

Some things are the same for every bot, so [`bots_shared_tick`](../../port/sdk/online/mp_bots.cpp#L8282) works them out once in each step, before the first bot has its turn. It reads who is alive and where, which vehicles, lifts and thrown grenades exist, and what the score and the objective look like. It updates the map of the level, the record of dangerous places, the jobs of each team and the calls for help.

At the end it stores a copy of the whole situation, because the bots are not allowed to act on it yet. Why is explained in the note about reaction time.

After a round it saves what was learned about the level.

### The order in which a bot thinks

**Understood** · [`s_bot_now`](../../port/sdk/online/mp_bots_now.inl#L18), [`take`](../../port/sdk/online/mp_bots_step_seat.inl#L2), [`begin`](../../port/sdk/online/mp_bots_step_begin.inl#L2), [`look`](../../port/sdk/online/mp_bots_step_look.inl#L2), [`track`](../../port/sdk/online/mp_bots_step_track.inl#L2), [`objective`](../../port/sdk/online/mp_bots_step_objective.inl#L2), [`survive`](../../port/sdk/online/mp_bots_step_survive.inl#L2), [`pickup`](../../port/sdk/online/mp_bots_step_pickup.inl#L2), [`choose`](../../port/sdk/online/mp_bots_step_choose.inl#L2), [`fight_where`](../../port/sdk/online/mp_bots_step_options.inl#L3), [`travel`](../../port/sdk/online/mp_bots_step_travel.inl#L2), [`route`](../../port/sdk/online/mp_bots_step_route.inl#L2), [`aim`](../../port/sdk/online/mp_bots_step_aim.inl#L2), [`turn`](../../port/sdk/online/mp_bots_step_turn.inl#L2), [`steer`](../../port/sdk/online/mp_bots_step_steer.inl#L2), [`unstick`](../../port/sdk/online/mp_bots_step_unstick.inl#L2), [`avoid`](../../port/sdk/online/mp_bots_step_avoid.inl#L2), [`air`](../../port/sdk/online/mp_bots_step_air.inl#L2), [`edge`](../../port/sdk/online/mp_bots_step_edge.inl#L2), [`act`](../../port/sdk/online/mp_bots_step_act.inl#L2), [`report`](../../port/sdk/online/mp_bots_step_report.inl#L2), [`drop_toward`](../../port/sdk/online/mp_bots_footing.inl#L5)

[`bot_play_turn`](../../port/sdk/online/mp_bots.cpp#L9120) is a bot's turn. It runs once per step of the game for each bot and goes through a list of named steps, always in the same order. Each step has a file of its own:

- What happened to me? Which weapon do I hold, was I hit, by whom? ([`begin`](../../port/sdk/online/mp_bots_step_begin.inl#L2))
- Whom can I see, hear or find on the tracker, and who is the one to deal with? ([`look`](../../port/sdk/online/mp_bots_step_look.inl#L2), [`track`](../../port/sdk/online/mp_bots_step_track.inl#L2))
- What does the objective ask of me? In a vehicle the turn ends here. ([`objective`](../../port/sdk/online/mp_bots_step_objective.inl#L2))
- Is there somewhere to fight from, or a weapon worth going over to? ([`survive`](../../port/sdk/online/mp_bots_step_survive.inl#L2), [`pickup`](../../port/sdk/online/mp_bots_step_pickup.inl#L2))
- What do I do now, and where? ([`choose`](../../port/sdk/online/mp_bots_step_choose.inl#L2))
- Which way leads there? ([`travel`](../../port/sdk/online/mp_bots_step_travel.inl#L2), [`route`](../../port/sdk/online/mp_bots_step_route.inl#L2))
- Where do I look, and which way do I push the stick? ([`aim`](../../port/sdk/online/mp_bots_step_aim.inl#L2), [`turn`](../../port/sdk/online/mp_bots_step_turn.inl#L2), [`steer`](../../port/sdk/online/mp_bots_step_steer.inl#L2))
- Do I get anywhere, is something in the way, is there floor ahead? ([`unstick`](../../port/sdk/online/mp_bots_step_unstick.inl#L2), [`avoid`](../../port/sdk/online/mp_bots_step_avoid.inl#L2), [`air`](../../port/sdk/online/mp_bots_step_air.inl#L2), [`edge`](../../port/sdk/online/mp_bots_step_edge.inl#L2))
- Do I shoot, hit, throw, reload, swap weapons or pick something up? ([`act`](../../port/sdk/online/mp_bots_step_act.inl#L2))

The last step, [`report`](../../port/sdk/online/mp_bots_step_report.inl#L2), writes the answers down as one state of the controller. [`s_bot_now`](../../port/sdk/online/mp_bots_now.inl#L18) holds everything a bot knows during its turn. A step reads what the ones before it found out and adds its own part. What must last until the next turn is kept elsewhere. [`drop_toward`](../../port/sdk/online/mp_bots_footing.inl#L5) answers a question that several steps ask: is there floor that way, and how far down? While the main menu shows its background scene, no bot has a turn.

### Reacting as late as a person does

**Understood** · [`moment_enter`](../../port/sdk/online/mp_bots_moment.inl#L92), [`pace_step`](../../port/sdk/online/mp_bots_pace.inl#L29), [`bot_react_ticks`](../../port/sdk/online/mp_bots_reflex.inl#L71), [`sense_face`](../../port/sdk/online/mp_bots_senses.inl#L20), [`sense_see`](../../port/sdk/online/mp_bots_senses_live.inl#L73)

A program would react at once, and nobody could play against that. So the bots live slightly in the past. The game keeps the situations of about the last second, and [`moment_enter`](../../port/sdk/online/mp_bots_moment.inl#L92) gives each bot the one from its own reaction time ago. That time lies between 270 and 500 thousandths of a second. It belongs to the bot and drifts a little around its usual value. The limits come from measurements of real players.

Where a bot stands and what its hands just did, it knows at once. Its own shield and health it learns as late as everything else. Others are moved forward along the way they were going, as a person does by eye. That guess goes wrong when they turn.

[`sense_face`](../../port/sdk/online/mp_bots_senses.inl#L20) decides since when somebody counts as seen. The first shot at somebody new comes half a second to a little over one second after that moment. Signs like "press to pick up", an empty weapon, or a chance to hit someone go through [`bot_react_ticks`](../../port/sdk/online/mp_bots_reflex.inl#L71) and wait as well. There are two exceptions. A bot that drops the flag on purpose may take it again without waiting, and a bot with a sword swings almost at once when the enemy is in reach.

### Reading the motion tracker

Part of [`bot_radar_shows`](../../port/sdk/online/mp_bots.cpp#L5208).

Bots have the same motion tracker as people, with the same rules. [`bot_radar_shows`](../../port/sdk/online/mp_bots.cpp#L5208) shows somebody only within the range the game type sets, usually 25 meters, and normally only if they move fast, shoot, are in the middle of an action or sit in a moving vehicle. In game types with the enhanced tracker, everybody in range is on it. As on a person's screen, a dot does not say on which floor someone is.

Bots do not stare at it either. They glance at it a few times a second when all is quiet, and about once a second in a fight. They remember a dot for three seconds. Where the tracker is jammed by equipment, it tells them nothing.

## Who each bot is

### A character of its own, and a form that changes

**Understood** · [`k_bot_arch`](../../port/sdk/online/mp_bots_character.inl#L51)

Two bots of the same strength should not play alike. [`k_bot_arch`](../../port/sdk/online/mp_bots_character.inl#L51) describes seven kinds of player: the one who rushes in, the one who hunts, the one who holds a spot, the helper, the thinker, the one for long distances and the runner. Each bot is one of them, with its own small differences. They come from its name, so it plays the same way in every match. They say how bold it is, how patient, how close it stays to its team, which distance it likes, how much it cares about the objective, and whether it goes around the side.

On top of that comes how it is going. A kill makes a bot more confident and a death less so, and that fades within a minute or two. Every few lives it looks back. If it gives away more lives than it takes, it tries something else: it holds back more, or leans in more. It becomes careful with an opponent who has beaten it twice in a row.

### How well a bot shoots

**Understood** · [`bot_shot_fired`](../../port/sdk/online/mp_bots_shots.inl#L151)

The game gives every shot a number and reports when it hurts somebody. [`bot_shot_fired`](../../port/sdk/online/mp_bots_shots.inl#L151) and the functions beside it count from that, on the host. A bot's aim always wanders a little around the target. It wanders more when the shot is hard: the target crosses the view, the bot itself is in the air, or it was just hit.

Then [`bot_hand_count`](../../port/sdk/online/mp_bots_shots.inl#L419) compares how often the bot hits with how often a player of its level should. If it hits too much its hand becomes looser, and if too little, steadier. The goal is about 47 to 56 hits in a hundred with rifles, and 53 to 62 with automatic weapons. Those numbers come from measured players. For sniper rifles the goal is 30 to 36, and that is an estimate.

The controller's aim assist, which the original game gives to every player, works for bots too.

The same counts go into the match recordings, for people as well as for bots.

## Knowing what is going on

### Where an enemy might be now

**Understood** · [`picture_note`](../../port/sdk/online/mp_bots_picture.inl#L108), [`pattern_note`](../../port/sdk/online/mp_bots_patterns.inl#L164)

A bot knows of an enemy only through what a player could know too: its own eyes, a call from a team mate, the sound of shots, a dot on the tracker, being hit, or a marker that the game shows on the screen. [`picture_note`](../../port/sdk/online/mp_bots_picture.inl#L108) writes that down with the time. Then the knowledge ages. The enemy may have moved, so the area where they could be grows. After 20 seconds nothing is left of it.

From this, each bot chooses where to be. Bold bots go towards the enemy, and patient ones look for a place with a good view and keep it for a minute or two. A choice is held for eight seconds or more, so that bots do not run back and forth. Places where a fight just took place, or where the bot itself just died, count too, and are forgotten within minutes.

[`pattern_note`](../../port/sdk/online/mp_bots_patterns.inl#L164) remembers habits: which rooms people fight over, which doors they use, and what one opponent does again and again. A habit counts from the second time on and is forgotten after three minutes. A room that a bot has just seen empty is left alone for a few seconds.

### Being shot by someone unseen

**Understood** · [`hurt_locate`](../../port/sdk/online/mp_bots_hurt.inl#L28)

When a person is hit from out of view, the screen shows a red mark on one side. It tells the direction roughly, and not who it was. Bots start from the same rough direction. [`hurt_locate`](../../port/sdk/online/mp_bots_hurt.inl#L28) takes the direction of that mark. If the shooter's own shots were heard, it uses the sound. If not, it supposes that the shot came along the most open line on that side, because a shot needs a free path.

The bot looks there and takes cover from there. The guess can be wrong. It is forgotten after ten seconds.

In one point a bot knows more than a person would. The program knows who fired. A moment later the bot sees that player if nothing stands in between, even if they are not in front of it.

### Which enemy matters most

**Understood** · [`bot_assess_threat`](../../port/sdk/online/mp_bots_threat.inl#L46)

With several enemies in view, the nearest is not always the right one. [`bot_assess_threat`](../../port/sdk/online/mp_bots_threat.inl#L46) gives each of them a value made of three parts. The first is danger: what they can do to the bot with that weapon at that distance, or from that seat in a vehicle. The second is worth: somebody who carries the flag, the ball or the bomb counts for more, and so does the player this bot has been sent to hunt, for example the VIP or the Juggernaut. The third is chance: how likely the bot is to win.

Distance still counts, and the enemy a bot already fights gets a bonus, so that it does not keep changing its mind. The same file remembers where the bot died in the last three minutes. It is more careful within about 27 meters of those places.

### Understanding what wins this game

**Understood** · [`game_sense_tick`](../../port/sdk/online/mp_bots_game.inl#L21)

Killing wins Slayer, but not Capture the Flag. [`game_sense_tick`](../../port/sdk/online/mp_bots_game.inl#L21) reads the rules of the game being played, the score and the time left. From that it works out how much of winning comes from kills. In Slayer and Infection that is everything. In Capture the Flag, Assault and Territories it can be as low as a fifth, but never less, because enemies are still in the way.

Then it weighs, for each bot, whether the enemy in front of it is worth a fight. An enemy near the objective is, and one who runs around far away from it mostly is not. An answer is held for a second and a half before it is asked again, unless something important happens.

### Looking around like a person

**Understood** · [`bot_gaze_compute`](../../port/sdk/online/mp_bots_gaze.inl#L225)

When there is nobody to shoot at, a bot still has to look somewhere. [`bot_gaze_compute`](../../port/sdk/online/mp_bots_gaze.inl#L225) decides where. It looks along the way ahead, and before a corner it already looks at the spot where somebody would appear. Now and then it glances to the side. When it guards a place it watches the open doorways, one after another. It does not stare at a wall. If its chosen direction ends at one close by, it takes a more open one.

The view turns with a person's speed, so somebody can still come up from behind.

## Deciding what to do

### What the objective asks of each bot

**Understood** · [`obj_task`](../../port/sdk/online/mp_bots_task.inl#L30), [`bot_ctf_juggle_tick`](../../port/sdk/online/mp_bots_obj.inl#L274)

Whatever the game type, a bot's job is one of a few: take something, carry it, stand in a place, guard it, go along with someone, hunt someone, or board a vehicle. [`obj_task`](../../port/sdk/online/mp_bots_task.inl#L30) writes it down with a place and an importance.

In Capture the Flag about a third of the team stays home, or two thirds if the team has only a flag to defend and none to take. Some try to win back a stolen flag, others run ahead of the one who carries the enemy's. If the own flag must be home to score, the carrier waits somewhere safe. In King of the Hill one or two stand inside and the rest guard. When the hills come in a fixed order, they set off for the next one a few seconds early. When the order is random, they do not guess.

[`bot_ctf_juggle_tick`](../../port/sdk/online/mp_bots_obj.inl#L274) is a trick that people use. Someone who carries a flag is slow, so a bot throws it ahead with a jump, runs and picks it up again. It does this only when no enemy is near and the floor ahead is free. In Oddball, a bot may drop the ball to defend itself.

### Making a plan when nobody is in sight

**Understood** · [`plan_offers`](../../port/sdk/online/mp_bots_plan.inl#L753)

Without an enemy in view and without an urgent job, a bot needs a reason to go somewhere. [`plan_offers`](../../port/sdk/online/mp_bots_plan.inl#L753) lists the reasons there are, each with its worth. It can hunt an enemy it knew of, help in a fight that is going on, push into a part of the level the other side holds, look into a noise, fetch a power weapon, or get away from a vehicle it cannot hurt. When it helps in a fight, it can come from the side. The plans that team mates already follow are worth less, so that not everybody runs after the same enemy.

A plan is only a suggestion. The next note tells how one is chosen. [`plan_keep`](../../port/sdk/online/mp_bots_plan.inl#L586) then checks in every step whether the chosen plan still makes sense, and ends it when it is done.

### Power weapons, and waiting for the team

**Understood** · [`bot_control_best_pad`](../../port/sdk/online/mp_bots_control.inl#L360)

Rockets, a sniper rifle or an overshield come back some time after they were taken. People learn those times. [`bot_control_best_pad`](../../port/sdk/online/mp_bots_control.inl#L360) lets the bots do so honestly in team games. A team knows a time only if one of its living members was within about 50 meters of the spot and could see it. Bots set out for it at most twelve seconds before the item returns. No more than two go, or three at the start of a match. In a free-for-all nothing is remembered, and the bots treat such items as if they were always there.

The file has two other rules. A bot may wait two or three seconds for a team mate who is just behind, so that they go in together, but not twice in quick succession. And when a team sets out, its members spread over left, middle and right.

### Choosing one thing, and staying with it

**Understood** · [`decide`](../../port/sdk/online/mp_bots_step_decide.inl#L407), [`choice_pick`](../../port/sdk/online/mp_bots_choice.inl#L145), [`bot_intent_decide`](../../port/sdk/online/mp_bots_intent.inl#L262), [`post_return_update`](../../port/sdk/online/mp_bots_post.inl#L9)

[`decide`](../../port/sdk/online/mp_bots_step_decide.inl#L407) is the one place where a bot settles what it does. Staying alive comes before a fight, and a fight before an errand. An errand is anything else: the objective, a call for help, a job from the team, a weapon, a hunt, a place to watch from.

[`choice_pick`](../../port/sdk/online/mp_bots_choice.inl#L145) compares the errands by their worth. The bot's character can tip a close decision. The errand in hand counts for a little extra, and turning right around counts against a new one. Then the bot sees it through. It looks at everything again only for a reason: the errand is done or gets nowhere, a fight is over, something clearly better has turned up that was not there before, or about four seconds have passed.

[`choice_gets_on`](../../port/sdk/online/mp_bots_choice.inl#L112) notices when a bot gets nowhere: three seconds on the spot, ten seconds no nearer, or a second and a half without any way there. It then leaves that errand alone for fifteen seconds, unless there is news of it. What the game itself asks is never dropped. For that, the bot looks for another way.

An enemy on the way does not always stop a bot. [`passes_by`](../../port/sdk/online/mp_bots_step_decide.inl#L259) decides for a second at a time whether it goes on and shoots while it runs.

An older way of choosing, [`bot_intent_decide`](../../port/sdk/online/mp_bots_intent.inl#L262), is still in the code for comparisons in tests.

[`post_return_update`](../../port/sdk/online/mp_bots_post.inl#L9) is a small rule for guards. One who has wandered to the edge of the guarded area goes back well inside before doing anything else.

### Sharing work within a team

**Understood** · [`director_tick`](../../port/sdk/online/mp_bots_director.inl#L338), [`director_responder`](../../port/sdk/online/mp_bots_director_policy.inl#L92), [`director_coach`](../../port/sdk/online/mp_bots_coach.inl#L346)

Without agreement, four bots would all run to the same place. [`director_tick`](../../port/sdk/online/mp_bots_director.inl#L338) looks at each team five times a second and gives advice. When somebody calls for help, one bot is sent and not all. When the team searches, the rooms are shared out. The rules for that are in [`director_responder`](../../port/sdk/online/mp_bots_director_policy.inl#L92) and the functions below it, separate from the game, so they can be tested without it.

It knows only what a team could know: where its own members are, and what they reported and when. A dot on one bot's tracker or a sound it heard is not passed on. Enemies nobody has seen are never used.

[`director_coach`](../../port/sdk/online/mp_bots_coach.inl#L346) then picks the bots that are free for each job and a real spot on the floor where they can go. It is advice and not an order. A bot that has something better to do can refuse, and is then left alone for about three seconds.

### One plan per team in Capture the Flag and Assault

**Understood** · [`team_strategy`](../../port/sdk/online/mp_bots_team.inl#L383), [`team_assign`](../../port/sdk/online/mp_bots_team_policy.inl#L444), [`team_bind`](../../port/sdk/online/mp_bots_team_task.inl#L8)

In these two game types it matters that the right number of players do the right thing. [`team_strategy`](../../port/sdk/online/mp_bots_team.inl#L383) looks at where both flags or the bomb are, the score and the time. [`team_assign`](../../port/sdk/online/mp_bots_team_policy.inl#L444) makes one decision for the whole side and hands out the jobs, such as carrying, going along, bringing back, defending or attacking. Each goes to the player it suits best. How soon they can be there matters, and so do health, character, the chances in the fight and who has the job already.

People count as well. If a person within about 21 meters runs for the flag, no bot is given that job at first. If the flag still lies there after two and a half seconds, a bot can be sent as well. The plan also keeps an eye on two clocks: when a dropped flag goes home by itself, and when a planted bomb goes off.

[`team_bind`](../../port/sdk/online/mp_bots_team_task.inl#L8) then turns the job into a place to go. The other team games have no plan of this kind. There the bots divide the hills or areas among themselves.

### Asking each other for help

**Understood** · [`reason_decide`](../../port/sdk/online/mp_bots_reason.inl#L85), [`reason_tick`](../../port/sdk/online/mp_bots_reason_live.inl#L102)

A bot in trouble can call for help, and another can say yes, no, or name somebody who is better placed. A bot that guards or escorts can leave when another bot is already there doing the same. [`reason_decide`](../../port/sdk/online/mp_bots_reason.inl#L85) weighs one such question for one bot: how far is it, what am I doing, can I be of use? [`reason_tick`](../../port/sdk/online/mp_bots_reason_live.inl#L102) runs the board on which the questions and answers stand.

A call waits for two seconds, and only bots within about 58 meters answer. A person never has to ask. If a person fights more enemies than they have team mates beside them, is hit while alone, or is in trouble while carrying the flag, bomb or ball, the call is made for them.

This is on by default. For comparisons in tests it can be switched off, or left running without any effect.

### Listening to spoken orders

**Understood** · [`bot_orders_hear`](../../port/sdk/online/mp_bots_orders.inl#L613)

With the setting for voice commands on, a player can talk to the bots of their own team. It is off by default. The speech is turned into text on the player's own PC, and [`bot_orders_hear`](../../port/sdk/online/mp_bots_orders.inl#L613) looks for an order in it: follow me, cover me, hold here, get in, get out. "Everyone" or "team" means every bot on the side. Otherwise one bot answers: the one the player looks at, or else the nearest. "There" is where the crosshair points.

The answer appears as a short line on the screen, such as "On you." An order does not last forever. Following ends after three minutes, holding after two, and "as you were" ends it at once. A bot under orders still defends itself and still takes cover, and one that carries the flag, the bomb or the ball keeps to that job.

It works only in team games, and only for the first player on the PC that hosts the match.

## Fighting

### Knowing what each weapon is good for

Part of [`bot_weapon_use`](../../port/sdk/online/mp_bots.cpp#L6496).

There is no list of weapon names. [`bot_weapon_use`](../../port/sdk/online/mp_bots.cpp#L6496) reads the numbers the game itself uses. How far a weapon is good comes from how far the game's aim help reaches, how strong the scope is and how fast the shot flies. How strong it is comes from the damage, the rate of fire and the time it takes to charge. Weapons the bots have never met are judged in the same way.

From this follows how they shoot. Far away they fire in short bursts. They do not shoot at somebody out of reach, unless that enemy is nearly dead. They do not shoot through team mates. They fire no rocket at somebody who stands next to a team mate or in front of their own nose. Some weapons need more: a plasma pistol is charged to take the shield, and then a precise weapon follows. A Spartan Laser must be held on the target while it warms up.

They hit with the weapon in hand from as far as the game lets a person do it. At times they misjudge that distance, as people do.

### Grenades, equipment and fighting up close

**Understood** · [`bot_grenade_info`](../../port/sdk/online/mp_bots_combat.inl#L35)

[`bot_grenade_info`](../../port/sdk/online/mp_bots_combat.inl#L35) tells the kinds of grenade apart by what they do: whether they bounce, stick, burn, and when they go off. So a bouncing one is thrown off a wall around a corner, and a sticky one straight at the enemy. None is thrown if a team mate is within about ten meters of the target.

For each piece of equipment there is a rule. A bubble shield goes down when the bot's shield is almost gone and it is under fire, and earlier for a grenade close by, an enemy with a rocket launcher, or a fight at the objective. A power drain is thrown at a vehicle, at enemies who stand together, or at somebody with more than half a shield while the bot's own is damaged.

With a sword or a hammer in its own hands, a bot moves differently. Against another hammer it steps in and out at the edge of its reach, to draw out a swing that misses. Otherwise it comes closer at a slant, so that it is harder to hit, and goes straight for the last steps with a sword.

### Getting away from a grenade

Part of [`update_hazards`](../../port/sdk/online/mp_bots.cpp#L7187).

[`update_hazards`](../../port/sdk/online/mp_bots.cpp#L7187) lists, in every step, the grenades and other slow explosives that fly, lie or stick somewhere. A rocket in flight is too fast to be on the list. A bot does not get to know the whole list. It must have the grenade in view, or be close enough to hear it, and its reaction time must have passed.

Then it runs straight away from it, or off to one side if a wall or a drop is in the way. When it is still well inside the dangerous area and the way is free, it jumps as well. It would sooner take the blast than run off the edge of the map. It notices one behind it as well, if nothing stands in between. A grenade behind a wall or a corner, more than about seven meters away, goes unnoticed.

### Taking cover, and shooting from behind it

**Understood** · [`bot_find_local_cover`](../../port/sdk/online/mp_bots_cover.inl#L17), [`stand_find`](../../port/sdk/online/mp_bots_stand.inl#L82)

When a bot is losing, [`bot_find_local_cover`](../../port/sdk/online/mp_bots_cover.inl#L17) looks for a spot about four to twelve meters away that the enemy cannot see. If there is none, the bot looks for one up to about 27 meters away. The bot goes before its shield is gone if the enemy is clearly ahead. It stays in the fight if the enemy is nearly dead or stands right in front of it. If the bot itself is at the objective or on its way there, it stays longer and leaves only when it is nearly dead.

[`stand_find`](../../port/sdk/online/mp_bots_stand.inl#L82) is for a fight at a distance. As a fight starts it looks around the bot for two spots a step apart: one to shoot from, one where the enemy cannot see it. The second may be the same spot, crouched behind something low. The bot fights from the first, steps to the second to reload or to break off, and comes back. If there is no such pair nearby, it fights as it would without.

### Dodging while on the way

**Understood** · [`travel_manoeuvre`](../../port/sdk/online/mp_bots_tactical.inl#L221)

A bot on its way to somewhere is an easy target if it runs in a straight line. [`travel_manoeuvre`](../../port/sdk/online/mp_bots_tactical.inl#L221) adds short steps to the side without giving up the direction. It does so when the bot is shot at, when an enemy in view aims at it or runs at it, or when it carries the flag, bomb or ball with an enemy in view. It first checks that there is floor to the side, so that it does not step off an edge.

Two more rules are in the same file. A bot gets out of the way of a vehicle that drives at it. And one who carries the flag may wait about half a second at a corner, so that a team mate goes first.

## Finding the way

### Choosing a way that suits the moment

Part of [`nav_next_step`](../../port/sdk/online/mp_bots.cpp#L4672).

**Understood** · [`leg_observe`](../../port/sdk/online/mp_bots_reliability.inl#L37)

[`nav_next_step`](../../port/sdk/online/mp_bots.cpp#L4672) finds the way over the map of the level that other files prepare. The shortest is not always taken. Places where members of the team died lately cost more, and half of that is forgotten in 40 seconds. Ways that team mates already take cost more as well, so a team spreads out. And in each life a bot fancies some parts of the level a little more than others, so it does not always walk the same path.

[`leg_observe`](../../port/sdk/online/mp_bots_reliability.inl#L37) watches whether a jump or a drop works out. If one fails, the team avoids it for 20 to 40 seconds. If it works again, all is forgiven.

### Remembering a level from match to match

Part of [`bot_map_memory_begin`](../../port/sdk/online/mp_bots.cpp#L3120).

What was found out about a level is kept in the folder `bot_maps`, one file for each layout and game type. If the game comes with a map for exactly this level, [`bot_map_memory_begin`](../../port/sdk/online/mp_bots.cpp#L3120) uses that one. From the PC's own file it then takes only how many matches were played, where bots fell and which ways the player showed. On any other level, for example one changed in Forge, the PC's own file is used. If there is none, the level is explored at the start of the match.

A link on which bots keep failing is closed for eight seconds and then tried again. From a file made by an older version of the explorer, only the same three things are kept.

### Staying inside the level

**Understood** · [`bot_out_of_bounds`](../../port/sdk/online/mp_bots_bounds.inl#L73)

Some levels have areas that kill whoever enters, and invisible walls that push players back. A map made from floors alone does not know about them. [`bot_out_of_bounds`](../../port/sdk/online/mp_bots_bounds.inl#L73) asks the level's own data whether a point lies in such an area. Bots treat it as if there were no floor. Behind such a wall the game still pushes back a vehicle for about nine meters and a person for three, and the bots use the same two distances.

### Making sure a jump is free

**Understood** · [`nav_lane_clearance`](../../port/sdk/online/mp_bots_lane_clearance.inl#L6), [`bot_profile_velocity`](../../port/sdk/online/mp_bots_profile_steer.inl#L38), [`bot_profile_bind`](../../port/sdk/online/mp_bots_profile_lookup.inl#L22)

A jump needs free space all the way. [`nav_lane_clearance`](../../port/sdk/online/mp_bots_lane_clearance.inl#L6) checks the run-up, the edge, the curve through the air and the landing, for the width of a whole body. The same test is used when a level is explored and just before a bot jumps, so both agree.

[`bot_profile_velocity`](../../port/sdk/online/mp_bots_profile_steer.inl#L38) steers in the air. It compares where the bot is with the curve it should follow, and pushes the stick to correct it.

[`bot_profile_bind`](../../port/sdk/online/mp_bots_profile_lookup.inl#L22) was made to look up, for single links, which of several ways of steering had worked best in tests. The game does not use it. Only a test tool does.

## Watching and testing

### Matches in which nobody plays

Part of [`port_bot_sim_director_tick`](../../port/sdk/online/mp_bots.cpp#L7978).

To test a change, many matches are needed. With a special switch at the start, [`port_bot_sim_director_tick`](../../port/sdk/online/mp_bots.cpp#L7978) runs the game by itself. It opens a lobby, picks the levels and game types it was told to, lets bots play every player, starts a match and goes on to the next when it is over.

[`bot_ab_off`](../../port/sdk/online/mp_bots.cpp#L7089) makes fair comparisons possible. It turns one ability off for every second player only. Both halves then play in the same match, and the result shows whether the ability helps. A few abilities that belong to a whole team are switched off for everyone instead. In a normal game none of this is active.

### Recording how a match was played

**Understood** · [`rec_evidence_flush`](../../port/sdk/online/mp_bots_evidence.inl#L81), [`diag_graph_snapshot`](../../port/sdk/online/mp_bots_diagnostic.inl#L67)

Part of [`rec_tick`](../../port/sdk/online/mp_bots.cpp#L8716).

To find out why bots lose, one has to see what people do differently. [`rec_tick`](../../port/sdk/online/mp_bots.cpp#L8716) writes a recording of positions, looks, buttons and shots. The player's own part is kept for every step, that of the others ten times a second. This happens if the setting is on full sharing, or on a PC set up for training bots. In a test version full sharing is on unless the player changes it. In a normal version it is off. It does not run while a film is watched.

[`rec_evidence_flush`](../../port/sdk/online/mp_bots_evidence.inl#L81) adds the details of hits. [`diag_graph_snapshot`](../../port/sdk/online/mp_bots_diagnostic.inl#L67) adds the map the bots were using and what they had decided, at the first moment a bot failed to get where it was going. During the match the recording is written to the PC's disk in parts, at least one a minute. It is sent after the match. A match that was cut short is not sent. If a recording is not to be shared, the files are deleted.

### A frame-by-frame log for one's own tests

**Understood** · [`record_poll`](../../port/sdk/online/mp_bots_recorder.inl#L35)

This is a second recorder, for people who work on the bots. It does nothing unless a file called `bot_logs.on` is in the data folder. Then the game keeps the last three seconds of every bot in memory. When something goes wrong for a bot, or F8 is pressed, those seconds and the next two are written to a file on the PC, up to 64 megabytes. A short sample is also written now and then. [`record_poll`](../../port/sdk/online/mp_bots_recorder.inl#L35) watches for the key.

Beside it runs a plain text log of what the bots do, up to 200 megabytes. Nothing of it is sent anywhere.

### The short report after a match

**Understood** · [`bot_telemetry_flush_and_reset`](../../port/sdk/online/mp_bots_telemetry.inl#L419)

[`bot_telemetry_flush_and_reset`](../../port/sdk/online/mp_bots_telemetry.inl#L419) makes one small report per match, at most 56 kilobytes. It has the level and game type, counts of kills, deaths, shots and grenades, some habits of the player on that PC such as how often they crouch, and the places where bots got stuck or fell. There are no player names in it. Matches that were very short or had only one player are left out.

Whether it is sent depends on the setting for sharing. Left on "auto", that is decided by the kind of version: a test version shares more than a normal one. The setting is read again at the end of the match. If the player has switched sharing off in the meantime, nothing is sent.
