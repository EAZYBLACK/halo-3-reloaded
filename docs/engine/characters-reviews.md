# Character file reviews

One entry per file for 20 files about actions, movement, death, small creatures and voices. [How characters act, move and die](characters.md) shows how they fit together. Walking and falling are rated in [the gameplay reviews](gameplay-reviews.md).

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## Actions: who may do what, and when

### Every action and how important it is

**Understood** · [`g_action_usage_definitions`](../../tu/objectslibxbox/action_system.cpp#L45)

Everything a character does with its body is an action: reloading, throwing, jumping into a seat, staggering, dying. One table gives each action a number for its importance and a few rules. Death stands at the top with 25, then scripted animations with 20, being infected with 19 and staggering with 18. Moves such as jumping and picking up a weapon have 6, switching weapons 5, grenades and equipment 4, a player's melee and reloading 3, and light flinching 2. [`action_submit`](../../tu/objectslibxbox/action_system.cpp#L181) takes a request, wakes the character and calls the code for that action. In campaign co-op on PC, the host also sends the accepted actions of computer-controlled characters to the other machines.

### May this action interrupt that one?

**Understood** · [`motor_task_allow`](../../tu/objectslibxbox/motor_animation.cpp#L394)

A body has four places for running actions: the whole body, a light layer on top, the first weapon and the second weapon. A new action must be allowed to stop everything that uses the same place. The more important one wins. Between equals, the new one wins only if its rules say so, and not when the old one is protected and has passed its decisive moment. Some actions may be replaced by anything once they pass a marked moment. The file also starts the animations, trying one for the arms first and then one for the whole body. It puts characters into seats and takes them out again ([`motor_animation_exit_seat_immediate_internal`](../../tu/objectslibxbox/motor_animation.cpp#L1683)).

### Melee, boarding, staggering and other actions

**Understood** · [`unit_action_melee_player_update`](../../tu/objectslibxbox/actions.cpp#L1923)

The largest file about actions. For a player's melee there are three forms: a swing, a rush at a target that ends in a lunge, and a lunge without a target. The blow lands at a marked moment of the animation, but never later than five steps after the start. The melee stops a reload, ends zoom and weakens active camouflage. [`unit_action_vehicle_board_submit`](../../tu/objectslibxbox/actions.cpp#L1319) lets a player climb onto a vehicle and throw the driver out at a marked moment of the animation. While someone is on the seat that belongs to yours, you cannot get out ([`unit_action_vehicle_exit_submit`](../../tu/objectslibxbox/actions.cpp#L2863)). [`unit_action_ping_submit`](../../tu/objectslibxbox/actions.cpp#L2699) chooses the stagger by the direction of the hit; if a hard one is not allowed, the body only flinches. The rest are actions of enemies: setting up a turret, kicking things aside, changing form, releasing small creatures, teleporting.

### Carrying out the common actions

**Understood** · [`biped_accelerate`](../../tu/objectslibxbox/motor_tasks_common.cpp#L327)

Getting in and out, staggering, drawing a weapon, throwing, dying and being pushed are carried out here for most characters. A living body takes only half of a push, with some of it turned upwards, and it leaves the ground when the push is stronger than 1.4. [`unit_die_submit`](../../tu/objectslibxbox/motor_tasks_common.cpp#L838) hands a dying character to the code for dead bodies. If it sits in a vehicle, it is taken out of its seat and its actions are stopped first.

### Switching, reloading, dropping and throwing

**Understood** · [`throw_grenade_submit`](../../tu/objectslibxbox/weapon_actions.cpp#L1412)

Switching is two actions: put one weapon away, then take the other out. Reloading combines the weapon's own state with an animation and ends zoom. When one of two equal weapons is dropped, the other takes its ammunition. An ally can refuse to trade weapons. A thrown grenade is created in the hand on the second step and leaves the hand at a marked moment. The count goes down when it is created. If the throw of a computer-controlled character is interrupted, it falls with only part of its speed; a player's grenade keeps its full speed. The grenade also gets the thrower's own speed along the direction of the throw. A machine that only predicts asks the host to release it ([`grenade_throw_release`](../../tu/objectslibxbox/weapon_actions.cpp#L879)).

### Aiming, looking and holding a weapon

**Understood** · [`unit_animation_update_mixing_board`](../../tu/objectslibxbox/unit_animation.cpp#L955)

A character runs, aims, looks around and flinches at the same time. Each step this mixes those layers. The aiming pose is lowered while reloading or striking. The head turns at most 45 degrees further than the weapon can. The second hand is placed on the weapon except in animations where it is busy ([`unit_animation_allows_weapon_ik`](../../tu/objectslibxbox/unit_animation.cpp#L232)). The eyes follow a point or the camera.

## How a body moves

### Pouncing at a point

**Understood** · [`biped_leap_submit`](../../tu/objectslibxbox/biped_leap_motor_program.cpp#L381)

Enemies that leap calculate an arc to a point, which may be on a wall or the ceiling. The body curls up on the way and turns towards the landing surface. If it arrives the right way up it lands: on a steep surface it starts to climb, on a flat one it walks. If it misses it falls like any other body.

### Walking on walls and ceilings

**Understood** · [`biped_climb_move`](../../tu/objectslibxbox/biped_climb_motor_program.cpp#L228)

A climbing body sticks to the surface and turns with it. It goes back to walking when the surface is flat enough, and it falls when it has lost the surface for a quarter of a second. A deadly hit sets the body upright and takes it off the wall.

### Characters that fly

**Understood** · [`biped_flying_update`](../../tu/objectslibxbox/biped_flying_motor_program.cpp#L214)

This turns a flying body towards its aim and picks the animation that fits its direction. For a player, the moving animation is held for a tenth of a second before it changes back to hovering. Landing plays an animation and then hands the body to the code for walking.

### Sitting on ledges and opening cover

**Understood** · [`biped_perch_submit`](../../tu/objectslibxbox/biped_perch_motor_program.cpp#L178)

Flying enemies can sit on a prepared place and take off again. The same file has poses for closed and open cover and for leaning on a wall. It uses the mirrored pose when the target is more than 20 degrees to the other side.

### A fixed pose at a fixed place

**Understood** · [`external_biped_posture_submit`](../../tu/objectslibxbox/biped_posture_motor_program.cpp#L76)

The AI can put a character into a pose at a chosen spot. The character stays until the AI lets go, or until the physics reports a disturbance and the AI agrees to leave.

### A character in a seat

**Understood** · [`biped_vehicle_update`](../../tu/objectslibxbox/biped_vehicle_motor_program.cpp#L159)

In a seat the body does not walk; it plays the pose of the seat. When a boarding attack ends, the attacker moves into the seat of the driver, who is thrown out, or falls off. A thrown-out character can be marked to die.

### Animations started by a script

**Understood** · [`unit_custom_animation_play_animation_submit`](../../tu/objectslibxbox/unit_custom_animation_motor_program.cpp#L76)

Missions and cutscenes can take over a body and play any animation, also in step with another object. During that time the character is always kept active. At the end the body is placed on the floor where the animation left it. It can also end dead and limp. A deadly hit stops the animation.

### Sliding through space

**Understood** · [`unit_phase_update`](../../tu/objectslibxbox/unit_phase_motor_program.cpp#L78)

Some enemies can shift to another place. The physics is switched off, the body slides there in equal steps, and then it returns to normal. Anyone climbing on it is thrown off, and grenades stuck to it are dropped ([`action_phase_submit`](../../tu/objectslibxbox/actions.cpp#L2165)).

## Death and the body afterwards

### What happens to a dead body

**Understood** · [`biped_update_relaxation`](../../tu/objectslibxbox/biped_dead_motor_program.cpp#L993)

A dead body is in one of three states: playing a death animation, limp, or frozen. It freezes once it is at rest and is woken when something disturbs it. A headshot or a melee kill makes it limp straight away. A headshot also adds a random spin around the middle of the body, strongest when the victim was running towards the shot. Only four limp bodies from ordinary deaths may move at the same time; headshot and melee kills may use a fifth place. When the places are full, the body stays in its animation. This is a fixed number in the code ([`game_can_create_additonal_ragdoll`](../../tu/blamlibxbox/game.cpp#L1810)), not a setting. The file also brings bodies back that left the map and lets the Flood or an ally revive them ([`biped_dead_resurrect_submit`](../../tu/objectslibxbox/biped_dead_motor_program.cpp#L1664)).

## Small creatures

### Creatures that hurt by touch

**Understood** · [`creature_try_to_impact`](../../tu/objectslibxbox/creatures.cpp#L305)

Small creatures, such as the infection form of the Flood, have no detailed health and carry no weapon. When one hits an enemy in a jump it does damage, more or less depending on the shield. It may burst on the shield, hold on and hurt every 0.2 seconds, or bounce off. Those run by the AI belong to a swarm or to a flock.

### Crawling, jumping and taking over a body

**Understood** · [`creature_ground_update`](../../tu/objectslibxbox/creature_ground_motor_program.cpp#L453)

A crawling creature walks on any surface and jumps at its target. When it takes over a body it holds on while an animation runs ([`infect_task_submit`](../../tu/objectslibxbox/creature_ground_motor_program.cpp#L75)). If that ends undisturbed, the victim turns into its Flood form, or disappears if it has none. If it is interrupted, the victim staggers and draws its weapon again.

### Creatures that fly

**Understood** · [`creature_flying_update`](../../tu/objectslibxbox/creature_flying_motor_program.cpp#L56)

A flying creature turns towards the direction it was given and moves with it. This code only steers the body and chooses the animation. Where to fly is decided elsewhere.

### Creatures and the physics

**Understood** · [`motor_system_creature_move`](../../tu/objectslibxbox/motor_system_creature.cpp#L146)

This hands a creature to the physics as walking, flying or dead and brings the result back. It is the same bridge that larger characters have, in a smaller form.

## Voices

### What a character may say now

**Understood** · [`unit_test_speech`](../../tu/objectslibxbox/unit_dialogue.cpp#L57)

A character says one line at a time. A more important line cuts off a less important one, and the dead can only say their death line. Cries of pain have their own timers so they do not repeat all the time ([`unit_make_damage_sound`](../../tu/objectslibxbox/unit_dialogue.cpp#L380)). The AI is told when a line starts and ends. What to say is decided [in the AI](ai.md).
