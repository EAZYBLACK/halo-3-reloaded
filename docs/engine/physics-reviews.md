# Physics reviews: steps, bodies and solving

One entry per file for 81 files about the physics step, bodies, contacts, joints and the solver. [How physics works](physics.md) shows how they fit together.

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## One physics step

### Catching a fast thing in the middle of a step

**Understood** · [`simulate_toi`](../../tu/hkinternal/hkContinuousSimulation.cpp#L1167)

This is the kind of simulation Halo asks for. After everything has moved, pairs that matter enough are checked along their whole path. Loose debris is mostly checked only at the end. A hit partway through goes into a list with its exact time. The earliest one is handled first: the bodies are put where they were at that moment, the bounce is worked out with gravity switched off, and the bodies then move on for the rest of the step. A body that would be pushed too deep into something joins the group being solved. The list holds a fixed number of hits, and a new hit is dropped with a warning when it is full.

### How much work one mid-step hit may cost

**Understood** · [`begin_toi_setup_resources`](../../tu/hkinternal/hkDefaultToiResourceMgr.cpp#L40)

Sets the limits for one mid-step hit: 128 kilobytes of working memory, three rounds of solving, and up to four more for contacts that must hold. If the memory runs out or the contact still cannot be satisfied, it tells the solver to carry on with what it has. It never freezes the bodies, although the solver could do that.

### Moving bodies forward, and noticing that they are still

**Understood** · [`phys_rigid_motion_apply_accums`](../../tu/hkdynamics/hkRigidMotionUtil.cpp#L431)

Slows each body by its own drag, adds gravity if the world has any, and moves it along. It also decides when a body is at rest. Every fourth step its place is compared with a remembered place, and every sixteenth step with a second one that has its own limits. If it has barely moved, a counter goes up. If it has moved, the counter starts again. A body marked never to sleep skips all of this.

### Getting one group of bodies ready to be solved

**Understood** · [`solve_constraints`](../../tu/hkdynamics/hkConstraintSolverSetup.cpp#L480)

Copies the speeds and weights of a group into a compact list, turns every joint and contact into small equations, runs the solver, and then writes the results back. Contacts that matter most are put last, so they have the final say. When the first piece of working memory is too small it asks for a second one and carries on there. The same file prepares the smaller solve used for a mid-step hit.

### Tidying up before each step

**Understood** · [`reset_world_time`](../../tu/hkdynamics/hkDefaultWorldMaintenanceMgr.cpp#L44)

Before a step, groups that may have come apart are checked and split. The physics clock runs from 33 to 63 seconds and is then turned back, because small time differences would become inaccurate if it only grew. Every stored time is moved by the same amount, so nothing in the game notices.

### The settings a physics world starts with

**Understood** · [`setup_solver_info`](../../tu/hkdynamics/hkWorldCinfo.cpp#L19)

The library's own defaults: gravity of 9.8, a world 1,000 units wide, four rounds of solving and a sleep check. Named presets choose how firm the solving is and whether it takes two, four or eight rounds. Halo replaces several of these when it creates its world, including gravity, size and the preset, so the defaults here do not describe the game.

### Changes that have to wait

**Understood** · [`execute_all_pending`](../../tu/hkdynamics/hkWorldOperationQueue.cpp#L438)

While a step is running, nothing may be added, removed or changed. A request made then is written down, and anything it mentions is kept alive. When the world is unlocked the requests are carried out in order. Joining groups comes first, sorted so that the result is the same every time. A request that no longer makes sense is skipped, for example removing something that has already gone. Carrying one out can create new requests, and those are handled straight after.

## Groups of touching bodies, and sleep

### Bodies that touch are solved together

**Understood** · [`is_fully_connected`](../../tu/hkdynamics/hkSimulationIsland.cpp#L164)

A group holds every moving body that is linked by a joint, by a shared action or by being close enough to be tested for contact. They do not have to touch yet. Scenery that never moves does not join groups together, so two crates on the same floor stay separate. This file adds and removes members and checks whether the group is still in one piece. An older way of deciding on sleep is also here, but the world's settings leave it off.

### Joining, splitting and putting groups to sleep

**Understood** · [`split_island`](../../tu/hkdynamics/hkWorldOperationUtil.cpp#L914)

When two moving bodies come close enough to be tested, or get a joint, their groups become one, and the smaller group is moved into the larger. After a contact or joint ends, the group is marked, checked later and split if it has fallen apart. A group goes to sleep only when every body in it has been still long enough, with a last check that none is still moving at speed. Going to sleep sets its speed to zero. Waking puts the whole group back and clears its rest counters. The file also changes a body between moving, scripted and fixed. Only a change to or from fixed takes its joints and contacts off and puts them back.

### Starting and ending the check between two bodies

**Understood** · [`add_pair_agent`](../../tu/hkdynamics/hkWorldAgentUtil.cpp#L40)

When two bodies come near each other this joins their groups, picks the right collision test for the two shapes and creates the object that will look after their contacts. When they move apart it removes all of that and asks for the group to be checked for a split. It also moves stored times when the clock is turned back.

### Adding a joint or contact to the world

**Understood** · [`add_world_constraint`](../../tu/hkdynamics/hkWorldConstraintUtil.cpp#L18)

A new joint is stored with one of its two bodies and listed on the other. Joints on a body are kept in a fixed order: by importance first, then by the bodies' numbers. That order matters, because the solver works through them in turn and a different order would give a slightly different result. Any working memory the joint needs is placed in one block with that of its neighbours, and the others are moved up to make room.

### What every body in the world has in common

**Understood** · [`deactivate`](../../tu/hkdynamics/hkEntity.cpp#L146)

Holds a body's shape, its joints, its listeners and its place in a group. Waking one body wakes its whole group. Putting one to sleep first tries to split the group, so that unrelated bodies are not stopped with it, and then stops the rest without waiting for them to be still.

### The older sleep check, by distance moved

**Understood** · [`should_sleep_low_freq`](../../tu/hkdynamics/hkSpatialRigidBodyDeactivator.cpp#L90)

Remembers where a body was and says whether it has stayed within a small distance and a small turn since then. A fine check runs often and a rough one less often. This belongs to the older sleep method. Halo's world does not use it to put groups to sleep, but a body needs it to be allowed to sleep at all. The game also asks it whether an object on a moving thing has come to rest, and then attaches the object to that thing.

### A body that never sleeps

**Understood** · [`should_sleep_high_freq`](../../tu/hkdynamics/hkFakeRigidBodyDeactivator.cpp#L26)

Always answers no when asked whether the body may rest. Choosing it also switches the newer sleep check off for that body.

## Bodies

### A solid object in the physics world

**Understood** · [`create_dynamic_motion`](../../tu/hkdynamics/hkRigidBody.cpp#L210)

Builds a body from a description: shape, weight, drag, grip, bounce, top speeds and collision quality. If no kind of motion is given, the weight distribution decides it. A body that is nearly as hard to turn in every direction is treated as a ball, which is cheaper, and anything else as a box. Pushes and speed changes wake the body and are done at once. If the world is busy, a change of shape or of the kind of motion is written down and done later.

### What a body is like if nobody says otherwise

**Understood** · [`phys_rigid_body_desc`](../../tu/hkdynamics/hkRigidBodyCinfo.cpp#L10)

The starting values for a new body: weight 1, no straight-line drag, a little turning drag, grip 0.5, bounce 0.4 and a top speed of 200. The game's own object data replaces most of them.

### The speed, weight and place of a body

**Understood** · [`get_motion_snapshot`](../../tu/hkdynamics/hkMotion.cpp#L127)

The shared part of every kind of motion: setting speed, weight and place, and applying a straight push. Weight is stored as one divided by the weight, so that zero means a body that cannot be pushed. It also starts the sleep counters, and gives each body its own starting step so that they are not all checked at once.

### A body that turns equally easily in every direction

**Understood** · [`apply_point_impulse`](../../tu/hkdynamics/hkSphereMotion.cpp#L83)

Uses one number for how hard the body is to turn. When it is given three different ones it keeps the largest, so the body turns a little less easily than it should rather than more. A push away from the centre changes both its speed and its spin.

### A body that turns more easily one way than another

**Understood** · [`set_local_inertia`](../../tu/hkdynamics/hkBoxMotion.cpp#L48)

Keeps three numbers, one for each direction. A push must first be turned into the body's own directions, then scaled, then turned back, which is why this costs more than a ball.

### Long thin bodies

**Understood** · [`phys_thin_box_motion`](../../tu/hkdynamics/hkThinBoxMotion.cpp#L19)

The same as a box, but labelled so that the step treats its spin with more care. A long thin body that tumbles can gain speed if its spin is copied from step to step, so for this kind the turning effort is kept the same instead and the spin is worked out from it again.

### A calmer version of a box

**Understood** · [`phys_stabilized_box_motion`](../../tu/hkdynamics/hkStabilizedBoxMotion.cpp#L17)

The same as a box, but labelled so that the averaged result of the solver becomes its new speed. The ordinary box keeps the final result. The averaged one jitters less.

### A body that is moved by the game, not by pushes

**Understood** · [`phys_keyframed_motion`](../../tu/hkdynamics/hkKeyframedRigidMotion.cpp#L73)

Used for things that follow a set path, such as a lift. Every push or force is ignored, and it counts as having endless weight, so it shoves other things and is never shoved back. It keeps a copy of the motion it had before, so that it can become an ordinary body again.

### A body that never moves

**Understood** · [`phys_fixed_motion`](../../tu/hkdynamics/hkFixedRigidMotion.cpp#L11)

A scripted body with no speed at all. This is what level scenery uses.

## Contacts

### The contacts between two touching bodies

**Understood** · [`add_contact_point_impl`](../../tu/hkdynamics/hkSimpleConstraintContactMgr.cpp#L369)

Owns every contact point between one pair of bodies. The first point adds a contact joint to the world, and removing the last one takes it out again. Grip and bounce for the pair are the two bodies' values multiplied together, with the square root taken. The game is told about each new contact and may refuse it. A pair can hold about 126 points. For a hit in the middle of a step it works out the bounce straight away.

### What happens on the first step of a contact

**Understood** · [`phys_simple_contact_fire_callbacks`](../../tu/hkdynamics/hkSimpleContactConstraintData.cpp#L251)

Stores the contact points and gives each a number that stays the same while the list changes. On a new contact it measures how fast the bodies meet, tells the game, and prepares the bounce. The library has a sharper bounce for hits faster than a set speed. Halo sets that speed as high as it can go, so in Halo this path is never taken and the bounce is always handed to the solver.

### Working out one bounce

**Understood** · [`solve_single_contact`](../../tu/hkdynamics/hkSimpleCollisionResponse.cpp#L157)

Takes one contact, the two bodies' weights and speeds, and works out the push that separates them, including grip. It is used for a hit in the middle of a step. It also works out what the speed would be if each body in turn had not changed, which is how the caller decides which of the two to move.

### Being told about a touch without being stopped by it

**Understood** · [`process_contact_impl`](../../tu/hkdynamics/hkReportContactMgr.cpp#L171)

A second kind of contact owner. It passes every touch on to the game but never creates a contact joint, so the bodies go through each other.

### Storage for contact points

**Understood** · [`expand_one`](../../tu/hkdynamics/hkConstraintAtomUtil.cpp#L54)

Keeps the points of one pair side by side in a single block of memory. The block doubles when it is full, up to 256 points, and is halved when half of it is empty.

### Telling the game what happened in the world

**Understood** · [`notify_island_activated`](../../tu/hkdynamics/hkWorldCallbackUtil.cpp#L237)

Calls everyone who has asked to hear about an event: a body added, a contact made, a group waking or sleeping, a step finished. The most recent listener is called first. A listener may remove itself during the call. Its place is then emptied and tidied up afterwards.

### Telling one body's listeners

**Understood** · [`notify_contact_point_added_impl`](../../tu/hkdynamics/hkEntityCallbackUtil.cpp#L33)

The same idea for listeners attached to a single body. Halo uses these to hear about contacts on its objects.

## Joints and motors

### A joint between two bodies

**Understood** · [`bind_nulls_to_fixed_body`](../../tu/hkdynamics/hkConstraintInstance.cpp#L85)

Ties a kind of joint to two actual bodies and keeps them alive while it exists. If one side is empty, the joint is fastened to the world's own fixed body. If either body is removed, the joint goes too.

### Adding up what a joint is made of

**Understood** · [`gather_constraint_info`](../../tu/hkdynamics/hkConstraintData.cpp#L37)

Every joint is a short list of simple parts, such as a shared point, a locked direction, a limit, some friction or a motor. This walks the list and adds up how much working space the solver will need.

### Extras that can be put on a contact

**Understood** · [`add_all_modifier_info`](../../tu/hkdynamics/hkConstraintAtom.cpp#L126)

Changes to how a contact behaves: making one body act heavier or lighter, making the contact soft, or making the surface act as if it were moving, like a conveyor belt. Each one steps in just before and after a bounce is worked out. A joint that does its own calculation is also attached through this file.

### A joint that keeps two points together

**Understood** · [`phys_ball_socket_data`](../../tu/hkdynamics/hkBallAndSocketConstraintData.cpp#L68)

The simplest joint. A point on one body is held at a point on the other, and both can turn freely.

### A hinge

**Understood** · [`set_in_body_space`](../../tu/hkdynamics/hkHingeConstraintData.cpp#L87)

Holds two points together and also keeps one direction shared, so the bodies can only swing around it, like a door. It has no limits and no motor.

### A hinge with stops, friction and a motor

**Understood** · [`phys_limited_hinge_data`](../../tu/hkdynamics/hkLimitedHingeConstraintData.cpp#L115)

A hinge that can only open so far. It also has either friction or a motor: switching one on switches the other off and clears what they remembered. Halo uses it for joints that are described in a model.

### A slider

**Understood** · [`phys_prismatic_data`](../../tu/hkdynamics/hkPrismaticConstraintData.cpp#L45)

Lets one body slide along a line and nothing else, with optional ends, friction and a motor.

### Holding two points a set distance apart

**Understood** · [`phys_stiff_spring_data`](../../tu/hkdynamics/hkStiffSpringConstraintData.cpp#L56)

Keeps two points at a fixed length from each other, like a rod with a loose joint at each end. It is not valid unless the length is above zero.

### The joint used for limbs

**Understood** · [`phys_ragdoll_data`](../../tu/hkinternal/hkRagdollConstraintData.cpp#L202)

Holds two points together and limits the bend with a cone, with a flatter limit across it and a limit on twist. The library starts at about 30 degrees of twist each way, and the model's own numbers replace that. It has either friction or three motors that pull towards a wanted pose. Switching between them clears what the joint remembered.

### A motor that pulls to a position

**Understood** · [`phys_position_motor`](../../tu/hkdynamics/hkPositionConstraintMotor.cpp#L11)

Holds the numbers for a motor that closes the gap to a wanted angle or place: how firmly, how much it is damped, and how fast it may recover. The pull has a limit.

### A motor that acts like a spring

**Understood** · [`phys_spring_damper_motor`](../../tu/hkdynamics/hkSpringDamperConstraintMotor.cpp#L13)

Pulls like a spring with a stiffness and a damping number, up to a limit. Both start at zero, so it does nothing until it is set up.

### A row of joints solved as one

**Understood** · [`phys_constraint_chain`](../../tu/hkdynamics/hkConstraintChainInstance.cpp#L14)

Joins several bodies in a line under one joint, so that a long limb or chain does not stretch. The library's joint has room for only two bodies, so the whole list is held by a helper action that travels with it. Removing any body in the row removes the whole chain.

### The helper that keeps a chain together

**Understood** · [`on_entity_removed`](../../tu/hkdynamics/hkConstraintChainInstanceAction.cpp#L32)

Does nothing during a step. It exists so that every body in the chain counts as connected, and so that the chain hears about it when one of them is removed.

### A chain with muscles

**Understood** · [`build_jacobian`](../../tu/hkdynamics/hkPoweredChainData.cpp#L178)

A row of joints where each one has three motors pulling to a wanted pose. The whole row is solved together, so a pull at one end is felt at the other straight away. Each motor can be switched off, and the joint can report that its motor was too weak. The game builds these for bodies that keep some control over their limbs.

## Areas that notice things

### An area that keeps a list of what is inside it

**Understood** · [`update_broadphase`](../../tu/hkdynamics/hkPhantom.cpp#L158)

A phantom takes up space but pushes nothing. When it moves, the world works out what has come near and what has left, and the list is updated. If the world is busy, the move is written down for later.

### A box-shaped area for quick searches

**Understood** · [`sweep_cast`](../../tu/hkdynamics/hkAabbPhantom.cpp#L153)

The cheapest kind: an upright box with a list of the bodies near it. Rays and moving shapes can be tested against that list only, which is much quicker than searching the whole world. Vehicles carry one for their own searches, and the game makes a short-lived one when it looks for a free spot near a body.

### An area with a real shape

**Understood** · [`set_transform`](../../tu/hkdynamics/hkShapePhantom.cpp#L36)

Keeps a shape and a place. The box round the shape is made slightly larger than needed, so that something just outside is already on the list.

### Asking what a shape would overlap

**Understood** · [`get_penetrations`](../../tu/hkdynamics/hkSimpleShapePhantom.cpp#L159)

Remembers what is close and works out the exact answer only when asked: what it overlaps, what is nearest, or what it would hit if it moved. The game uses this kind to test whether an object fits somewhere. Vehicles carry one, and so do projectiles that areas of force can push.

### Adding to an area's list

**Understood** · [`add_collision_pair`](../../tu/hkdynamics/hkPhantomBroadPhaseListener.cpp#L13)

When the rough search says that a body has come near an area, it is added to that area's list, and removed when it leaves.

### When two bodies come near each other

**Understood** · [`add_collision_pair`](../../tu/hkdynamics/hkEntityEntityBroadPhaseListener.cpp#L27)

Starts the exact check for a pair, unless their two quality settings say that they never collide. The same setting decides whether the pair is checked along its whole path or only at the end of the step.

### The edge of the physics world

**Understood** · [`on_max_position_exceeded`](../../tu/hkdynamics/hkBroadPhaseBorder.cpp#L116)

Puts six flat areas round the world, so that something leaving it can be noticed. The library can then freeze it, remove it or do nothing. Halo puts its own version in place of this one.

### Noticing something at the edge

**Understood** · [`add_collision_pair`](../../tu/hkdynamics/hkBroadPhaseBorderListener.cpp#L13)

Passes a touch on one of the six edge areas on to it. Two edge areas touching each other is ignored.

## The solver

### Making every joint and contact agree

**Understood** · [`phys_solve_constraints`](../../tu/hkconstraintsolver/hkSolver.cpp#L1429)

Each joint or contact asks for a small push. The solver goes through the whole list, gives each one its push, and the next one sees the changed speeds. After one pass they still disagree a little, so it goes round again: a set number of passes, eight in Halo. Gravity, when the world has any, is added in equal parts before each pass. The speeds of all passes are averaged for moving the bodies, which keeps a stack of crates calm. Contacts can only push, never pull, and grip is limited by how hard the bodies are pressed together.

### Turning a joint into equations

**Understood** · [`phys_solver_build_jacobian_non_contact`](../../tu/hkconstraintsolver/hkBuildJacobianFromAtoms.cpp#L1026)

Walks through the simple parts of a joint and writes one or more small equations for each part that is switched on: a shared point, a locked direction, a limit, friction, a motor or a pulley. A part that only says where the joint sits on each body changes the starting point for the parts after it. The solver sees only the equations and knows nothing of hinges or knees.

### The basic one-direction equation

**Understood** · [`phys_stable_ball_socket_jacobian`](../../tu/hkconstraintsolver/hk1dBilateralConstraintBuildJacobian.cpp#L399)

Nearly every joint is built from this: two bodies, one direction, and how far apart they should be along it. It works out how heavy the two bodies seem at that point, counting how easily they turn, so that the right push can be chosen. A version for shared points softens the pull when a joint has come far apart, so that it closes over a few steps and does not snap back.

### Turning contact points into equations

**Understood** · [`phys_simple_contact_build_jacobian`](../../tu/hkconstraintsolver/hkSimpleContactConstraintInfo.cpp#L194)

Two neighbouring points are solved as a pair, because pushing one changes the other. Grip is not worked out for each point. One pair of sideways equations is placed at the middle of all the points, plus one against spinning when there is more than one. The limit on grip comes from how hard the points pressed in the step before. A small overlap is closed slowly, a few percent at a time, so that bodies do not jump apart.

### How hard a joint motor pulls

**Understood** · [`phys_compute_motor_data`](../../tu/hkconstraintsolver/hkMotorBuildJacobian.cpp#L47)

Four kinds of motor. A position motor aims to close the gap at a limited speed. A speed motor holds a speed. A spring pulls in proportion to the gap, with its strength cut off at what one step can handle, so that it cannot blow up. The last kind asks a function supplied by the game. All of them have a largest force.

### Solving a whole chain at once

**Understood** · [`phys_powered_chain_build_jacobian`](../../tu/hkconstraintsolver/hkPoweredChainSolverUtil.cpp#L62)

Solves a row of joints as one system, by working along the row and back again. If a motor would have to pull harder than it is allowed to, it is switched to its limit and the system is worked out again without it. It is switched back when it could cope. The joint is told which motors gave up.

### The push for one bounce

**Understood** · [`phys_simple_constraint_collide`](../../tu/hkconstraintsolver/hkSimpleConstraintUtil.cpp#L136)

Works out in one go the push that turns the meeting speed into the bounce speed. If that would need more grip than the surfaces have, it first pushes straight out, and then sideways as far as the grip allows. When the two bodies are already moving apart it does nothing.

### Would a mid-step fix push something too deep?

**Understood** · [`phys_solve_toi_violating_vel`](../../tu/hkconstraintsolver/hkSolverGetToiVelocities.cpp#L37)

After a mid-step hit is solved, this asks every contact of a neighbouring body how fast it is now being closed. The caller uses the answer to decide whether that neighbour has to join in.

### Remembering how hard each contact pressed

**Understood** · [`phys_export_impulses_and_rhs`](../../tu/hkconstraintsolver/hkSolverExport.cpp#L535)

Copies the pushes from the solver's working memory back to the joints and contacts. The next step starts from them, and grip is based on them.

### How large each kind of equation is

**Understood** · [`s_schemaSize`](../../tu/hkconstraintsolver/hkJacobianSchema.cpp#L15)

Two tables, one with the size of every kind of equation and one with how many results it gives. They are used to step through the list. A kind that is never found there has a size that marks it as wrong.

### Finding the equations inside a chain record

**Understood** · [`phys_powered_chain_get_lin_jacobians`](../../tu/hkconstraintsolver/hkJacobianChainSchemas.cpp#L20)

Four one-line helpers. A chain is written as one long record, and these say where in it the equations for places and for turning begin. They cover the rod chain, the shared-point chain and the chain with motors.

### The library's licence check

**Understood** · [`process_flying_colors`](../../tu/hkconstraintsolver/hkSolverCheck.cpp#L50)

The maker's own check that the key built into the game is valid for a part of the library. The solver, limb joints, mid-step hits and the searches through meshes each ask it once. If it said no, that part would do nothing.

### The date for the licence check

**Understood** · [`phys_solver_system_clock`](../../tu/hkconstraintsolver/hkSolverTimeDate.cpp#L14)

Reads the computer's date, which is used only when a key has an end date.

## Parts that belong to the many-worker version

### A physics step shared by several workers

**Understood** · [`step_begin_st`](../../tu/hkdynamics/hkMultithreadedSimulation.cpp#L439)

The library can split a step over several processor threads. Halo asks for the plain version, and nothing in this source switches the many-worker one on, so this file and the job files below it are in the game but not used by its world. New and ended pairs between two different groups are collected, sorted by body number and handled by one worker at the end, so that the result does not depend on who finished first.

### Deciding which job comes next

**Understood** · [`finish_dynamics_job`](../../tu/hkdynamics/hkDynamicsJobQueueUtils.cpp#L174)

When a worker finishes, this counts how many jobs of that kind are left for the group, and when the last one ends it creates the next kind: prepare, solve in rounds, move, look for new neighbours, test for contacts.

### Handing out one group at a time

**Understood** · [`pop_job_task`](../../tu/hkdynamics/hkDynamicsJobs.cpp#L25)

Gives a worker the next group in the list and leaves the rest for others.

### The job that starts a group

**Understood** · [`run_integrate_job`](../../tu/hkdynamics/hkCpuIntegrateJob.cpp#L319)

Decides how to handle one group. No joints or contacts: just move it. A few: solve it in one go. Many: cut the work into pieces that several workers can share.

### The job that copies speeds and weights

**Understood** · [`phys_cpu_build_accumulators_job`](../../tu/hkdynamics/hkCpuBuildAccumulatorsJob.cpp#L13)

Prepares some of a group's bodies for the solver.

### The job that writes the equations

**Understood** · [`phys_cpu_build_jacobians_from_task`](../../tu/hkdynamics/hkCpuBuildJacobiansJob.cpp#L43)

Turns some of a group's joints and contacts into the solver's equations. A jump is written at the end of each piece, so that the pieces can be read as one list.

### The job that tells the game first

**Understood** · [`run_jacobian_callback_job`](../../tu/hkdynamics/hkCpuFireJacobianSetupCallbackJob.cpp#L17)

Some contacts must be reported to the game before they are solved. One worker does all of those, in order, before the equations are written.

### The jobs that do the solving

**Understood** · [`phys_cpu_solve_constraints_job`](../../tu/hkdynamics/hkCpuSolveConstraintsJobs.cpp#L85)

One job solves a whole group. The others do one part of it each: gravity, one batch of joints, adding up speeds, and saving the results.

### The job that moves the bodies

**Understood** · [`phys_cpu_integrate_motion_job`](../../tu/hkdynamics/hkCpuIntegrateMotionJob.cpp#L4)

Moves some of a group's bodies after solving and notes how long they have been still.

### The job that splits a group

**Understood** · [`phys_cpu_split_island_job`](../../tu/hkdynamics/hkCpuSplitSimulationIslandJob.cpp#L4)

Checks one group and separates the parts that no longer touch.

### The job that looks for new neighbours

**Understood** · [`run_broadphase_job`](../../tu/hkdynamics/hkCpuBroadPhaseJob.cpp#L52)

Puts the group to sleep if it has been still long enough, moves its boxes in the rough search, and starts the job that tests its pairs.

### The job that tests pairs

**Understood** · [`phys_cpu_agent_sector_job`](../../tu/hkdynamics/hkCpuAgentSectorJob.cpp#L88)

Tests some of a group's pairs for contact. Joints to add or remove are only written down, because another worker may be reading the list.

### The job that puts the results together

**Understood** · [`phys_cpu_post_collide_job`](../../tu/hkdynamics/hkCpuPostCollideJob.cpp#L5)

When all pairs of a large group have been tested, one worker carries out the written-down changes in order.

### Carrying out written-down changes

**Understood** · [`phys_command_machine_process`](../../tu/hkdynamics/hkPhysicsCommandMachine.cpp#L19)

Reads a short list of commands and adds or removes joints. It knows only those two.

## Other world records

### What bodies and areas have in common

**Understood** · [`add_property`](../../tu/hkdynamics/hkWorldObject.cpp#L51)

Holds the shape, the owner and a small list of extra values that can be attached under a number. Adding a number that is already there does nothing. There is also a careful way to change the count of who is using it, which waits if the world is busy.

### A bundle of bodies that belong together

**Understood** · [`clone`](../../tu/hkdynamics/hkPhysicsSystem.cpp#L79)

Keeps bodies, joints, areas and actions in one bundle and can copy the lot, with the copied joints pointing at the copied bodies. Nothing in the game code outside the library mentions this type; there it appears only when loading or listing a world.
