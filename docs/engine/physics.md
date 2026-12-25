# How physics works

Halo 3 uses a bought-in physics library called Havok. This page explains how it moves crates, vehicles, bodies and grenades, how Halo set it up, and which parts of it the game never uses. Look up a single file in the reviews of [steps, bodies and solving](physics-reviews.md), [shapes and tests](physics-shapes-reviews.md) or [the library's own tools](physics-tools-reviews.md).

A **body** is a thing that physics can move. A **contact** is a spot where two bodies touch. A **solid** is a shape without dents. A **mesh** is a surface made of triangles, such as the level. A **step** is one round of physics, and the game does one per game tick.

## The short version

1. Physics runs once per game tick, on one worker, always in the same order.
2. Bodies that touch, or are about to, are put in one group and solved together. A group that has been still long enough goes to sleep and costs almost nothing.
3. Finding contacts happens in two rounds: a rough one with boxes, then an exact one for the few pairs that are left.
4. Every joint and contact asks for a small push. The list is gone through eight times until they roughly agree.
5. Most things are checked along their whole path, so that they do not pass through a wall between two steps. Small debris is checked only at the end of each step.
6. Gravity belongs to the game and not to the physics world, which is why it can differ from object to object.

## One step, in order

| Step | What happens | Where |
| --- | --- | --- |
| 1 | The game adds gravity and limits the speed of each body | [`c_havok_component::pre_simulation_update`](../../tu/blamlibxbox/havok_component.cpp#L3532) |
| 2 | Groups that have fallen apart are split | [`split_islands`](../../tu/hkdynamics/hkWorldOperationUtil.cpp#L936) |
| 3 | Joints and contacts of each group are solved, and the bodies move | [`solve_constraints`](../../tu/hkdynamics/hkConstraintSolverSetup.cpp#L480) |
| 4 | Boxes around the bodies are compared to find new neighbours | [`update_aabbs`](../../tu/hkinternal/hk3AxisSweep.cpp#L937) |
| 5 | Each pair of neighbours is tested exactly | [`simulate_toi`](../../tu/hkinternal/hkContinuousSimulation.cpp#L1167) |
| 6 | Hits that happened partway through the step are handled, earliest first | [`begin_toi_setup_resources`](../../tu/hkinternal/hkDefaultToiResourceMgr.cpp#L40) |
| 7 | Changes that were asked for during the step are carried out | [`execute_all_pending`](../../tu/hkdynamics/hkWorldOperationQueue.cpp#L438) |

## How Halo set it up

| Setting | Value | Why it matters |
| --- | --- | --- |
| Gravity of the world | None | The game adds it to each body itself, so vehicles, thrown items and game modes can change it |
| Size of the world | 2,000 units each way from the middle, plus 64 | A body that leaves it is reported to the game |
| Rounds of solving | 8, soft | Stacks stay calm, but a joint under great load can stretch a little |
| Kind of step | Checked along the whole path, except debris | Fast bodies do not pass through walls. Small debris can |
| Highest speed of a body | 100 units a second | Anything faster is slowed to this |
| Highest spin | 50 radians a second, about 8 turns | The same |

These are set in [`havok_initialize_havok_world`](../../tu/blamlibxbox/havok.cpp#L2165) and [`c_havok_component::pre_simulation_update`](../../tu/blamlibxbox/havok_component.cpp#L3532).

## From "near" to "touching"

1. **Boxes.** Each body has an upright box around it. The boxes are kept sorted along three directions ([`update_aabbs`](../../tu/hkinternal/hk3AxisSweep.cpp#L937)).
2. **May they touch?** A table of 32 layers says who can touch whom. Two parts of one ragdoll can ignore each other ([`allows_collision`](../../tu/hkcollide/hkGroupFilter.cpp#L26)).
3. **Which test?** The two kinds of shape decide which exact test is used. A ball against a box is quick. Two free solids need a search ([`get_closest_feature`](../../tu/hkinternal/hkGsk.cpp#L1080)).
4. **Which triangles?** A mesh carries a search tree, so only triangles near the body are tested ([`query_aabb_on_tree`](../../tu/hkinternal/hkMoppObbVirtualMachine.cpp#L87)).
5. **Contacts.** Up to four contacts are kept for each pair of solids, gathered over several steps ([`phys_simplex_manifold_add_point`](../../tu/hkinternal/hkGskManifoldUtil.cpp#L649)).
6. **Smoothing.** On a mesh, contacts that come only from the edge between two flat triangles are turned or dropped ([`phys_batch_agent_weld`](../../tu/hkinternal/hkAgent1nMachine.cpp#L504)).

A pair that is far apart remembers the gap. It is not tested again until the two could have closed it.

## Going to sleep

- Every fourth step a body's place is compared with an earlier one, and every sixteenth step with an older one.
- After more than five quiet checks in a row, a body counts as still.
- A group sleeps only when all of its bodies are still. One rolling grenade keeps a whole pile awake.
- Waking one body wakes its group.

The check is in [`phys_rigid_motion_apply_accums`](../../tu/hkdynamics/hkRigidMotionUtil.cpp#L431), and the whole group is handled in [`split_island`](../../tu/hkdynamics/hkWorldOperationUtil.cpp#L914).

## Limits

| What | Limit | What happens above it |
| --- | --- | --- |
| Contacts between two solids | 4 | The one that helps least is replaced |
| Layers of bodies | 32 | There are no more |
| Hits partway through one step | 250 | New ones are dropped, with a warning |
| Work for one such hit | 128 KB, 3 rounds and up to 4 more | It carries on with what it has |
| Memory for all physics | A fixed amount | Objects are removed from large groups, see [the world page](world.md) |

## Where to look

| Question | Start here |
| --- | --- |
| Why does something fall through the floor? | [`phys_4d_simplex_collide_toi`](../../tu/hkinternal/hkContinuousGsk.cpp#L828), then [which pairs are checked along their path](collision-quality.md) |
| Why does something trip on a flat floor? | [`phys_batch_agent_weld`](../../tu/hkinternal/hkAgent1nMachine.cpp#L504) |
| Why does a pile never settle? | [`phys_rigid_motion_apply_accums`](../../tu/hkdynamics/hkRigidMotionUtil.cpp#L431) |
| Why does a joint stretch? | [`phys_solve_constraints`](../../tu/hkconstraintsolver/hkSolver.cpp#L1429) |
| Why do two things not touch? | [`allows_collision`](../../tu/hkcollide/hkGroupFilter.cpp#L26), then [which test is used](collision-dispatch.md) |
| How is a ragdoll's limb held? | [`phys_ragdoll_data`](../../tu/hkinternal/hkRagdollConstraintData.cpp#L202) |
| How does an animated door push things? | [`apply_hard_keyframe`](../../tu/hkutilities/hkKeyFrameUtility.cpp#L147) |
| How heavy is a body made of several parts? | [`combine_mass_props`](../../tu/hkutilities/hkInertiaTensorComputer.cpp#L712) |
| What can a character stand on? | [Contacts and support](havok-contacts.md) |

## Parts the game does not use

The library was made for many games. No use in Halo's own code was found for these:

- Moving the world with several workers. The jobs, their queue and the threads are all there, but Halo asks for the kind of step with one worker.
- Cylinders, bundles of rays, height fields, and meshes with the tree built in.
- The drawing of shapes, and the network link to the maker's viewing program.
- The library's own plain memory. Halo gives it its own.
- The library's gravity.

## Names that mislead

| Name | What it does |
| --- | --- |
| `phantom`, `volume` | An area that notices bodies. It has nothing to do with the Covenant ship |
| `island` | A group of bodies that touch or are about to |
| `agent` | The tester for one pair of bodies. It has nothing to do with AI |
| `mopp`, `bvh` | The search tree of a mesh |
| `gsk`, `simplex` | The search for the nearest points of two solids |
| `jacobian` | A small equation for one joint or contact |
| `psi`, `toi` | The end of a full step, and the moment of a hit inside a step |
| `process_flying_colors` | The library's licence check |

## Oddities of the original game

These look like mistakes, but the console game does exactly the same, so they belong to Halo 3 and not to this port. They were compared by reading the code, not in play.

- In [`phys_simple_constraint_collide`](../../tu/hkconstraintsolver/hkSimpleConstraintUtil.cpp#L136), the second sideways push uses only the speed in the second direction, twice. The first push uses both speeds, so one of the two was probably meant to be the first.
- In [`phys_rigid_motion_apply_accums`](../../tu/hkdynamics/hkRigidMotionUtil.cpp#L431), the calmer kind of box stores its new spin as seen from the body. The ordinary box turns it to world directions first. Whether any model asks for the calmer kind depends on the map data.
- In [`phys_4d_simplex_collide_toi`](../../tu/hkinternal/hkContinuousGsk.cpp#L828), a new speed at the contact is worked out and then replaced at once by an older value. This happens only when the direction was turned to fit a surface.
- In [`random_vec`](../../tu/hkinternal/hkConvexPenetrationUtil.cpp#L113), all three directions get the same number, so the tiny shift after a failed try always goes along one slanted line and never backwards.

## Evidence limits

This page was read from the source. Nothing was run, and no body was watched in the game. Which kind of body, which weight and which joint an object gets comes from its model in the map, and those values were not examined. The names of the library's parts are the ones used in this reconstruction and can differ from the maker's.
