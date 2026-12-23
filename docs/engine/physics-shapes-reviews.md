# Physics reviews: shapes and tests

One entry per file for 101 files about shapes and about finding out what touches what. [How physics works](physics.md) shows how they fit together.

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## Finding out who might touch

### Boxes in three sorted lists

**Understood** · [`update_aabbs`](../../tu/hkinternal/hk3AxisSweep.cpp#L937)

Every body and area gets a box around it. The start and end of each box are kept in order along three directions. When a box moves, its ends move up or down the lists, and passing another box's end means that two boxes begin or stop overlapping, if they also overlap in the other two directions. Bodies that move little cost next to nothing. A line through the world walks the same lists. Places are stored as whole numbers, so the boxes are a little coarser than the shapes in them.

### The common part of the rough search

**Understood** · [`enable_multithreading`](../../tu/hkinternal/hkBroadPhase.cpp#L39)

Holds the lock used when several workers share the search. Without that version there is no lock. The searching itself is in the sorted lists.

### Passing a new pair to the right place

**Understood** · [`add_handle_pairs`](../../tu/hkcollide/hkTypedBroadPhaseDispatcher.cpp#L43)

Asks the filter whether the two may touch at all, and then hands the pair on by kind: two bodies, or a body and an area. It can also sort the lists of new and ended pairs and cancel a pair that is in both, so that nothing is made and thrown away in one step.

### Nobody is interested

**Understood** · [`add_collision_pair`](../../tu/hkcollide/hkNullBroadPhaseListener.cpp#L9)

Does nothing. It fills the places in the table for kinds of pairs that nobody handles.

### Who may touch whom

**Understood** · [`allows_collision`](../../tu/hkcollide/hkGroupFilter.cpp#L26)

Everything belongs to one of 32 layers, and a table says which layers touch. Bodies of one group, such as the parts of one ragdoll, are looked up differently: each part can name one other part that it ignores, so that a forearm does not fight with its upper arm. A part made of pieces can carry this for every piece. Halo builds its own filter on top of this one and falls back to it.

### A filter that lets everything touch

**Understood** · [`get_null_collision_filter_vtable`](../../tu/hkcollide/hkNullCollisionFilter.cpp#L26)

Only what is needed to load such a filter from a file. The game code outside the library does not mention it.

### How to treat a solid made of solids

**Understood** · [`get_convex_list_mode`](../../tu/hkcollide/hkDefaultConvexListFilter.cpp#L38)

A solid built from several solids can be tested as one or piece by piece. Against a mesh it is tested piece by piece. Otherwise it is first tried as one, and piece by piece if that does not work. The game code outside the library does not make such a solid.

## Shapes

### What every shape must be able to do

**Understood** · [`get_max_projection`](../../tu/hkcollide/hkShape.cpp#L16)

How far a shape reaches in a direction. The common answer uses the box around the shape. Nearly every shape has a better one of its own.

### The family tree of shapes

**Understood** · [`phys_register_alt_shape_types`](../../tu/hkcollide/hkShapeType.cpp#L16)

Says that balls, boxes, capsules and triangles are all solids, that lists are collections, and that a search tree is a container. A test written for the general kind then works for all of them unless a special one is registered. The second function gives each kind a name for messages.

### What solids have in common

**Understood** · [`get_max_projection`](../../tu/hkcollide/hkConvexShape.cpp#L17)

A solid has corners and a rounding: it is treated as if it were a little thicker than its corners say. Most tests work on the corners and add the rounding at the end, which avoids the slower test for solids that are truly inside each other.

### A ball

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkSphereShape.cpp#L104)

One point with a rounding. The simplest and cheapest shape.

### A capsule

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkCapsuleShape.cpp#L249)

A line with a rounding. Halo uses it for limbs and for the bodies of characters. A line is tested against the long side first and then against the ball at the nearer end. A line that begins inside does not hit.

### A box

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkBoxShape.cpp#L203)

Half its width in three directions. A line is cut by the six sides one after the other, and what is left is inside. A line that begins inside does not hit.

### A cylinder

**Understood** · [`get_support_vertex_impl`](../../tu/hkcollide/hkCylinderShape.cpp#L220)

Behaves like a solid whose round side is made of a fixed number of flat pieces. The library has special handling for it, but nothing in the game code outside the library mentions this shape.

### One triangle of a mesh

**Understood** · [`weld_contact_point_impl`](../../tu/hkcollide/hkTriangleShape.cpp#L321)

The piece that level meshes are made of. It counts for lines from both sides. A contact near one of its edges can be turned to the direction of the surface around it, because otherwise a sliding body would trip over the joint between two flat triangles.

### A solid with any corners

**Understood** · [`get_support_vertex_impl`](../../tu/hkcollide/hkConvexVerticesShape.cpp#L165)

Used for things that are neither a ball, a box nor a capsule. Corners are stored in fours, so that four can be compared at once. For lines it uses a list of its flat sides. That list comes with it, and is not worked out here.

### A solid moved to another place

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkConvexTranslateShape.cpp#L142)

Wraps another solid and shifts it. A line is shifted back before the inner shape is asked. Corners and boxes that come out of it are shifted forward.

### A solid moved and turned

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkConvexTransformShape.cpp#L171)

The same with turning as well.

### Any shape moved and turned

**Understood** · [`set_transform`](../../tu/hkcollide/hkTransformShape.cpp#L46)

For shapes that are not a single solid, such as a list.

### Up to eight balls

**Understood** · [`trace_ray_internal`](../../tu/hkcollide/hkMultiSphereShape.cpp#L49)

A fixed group of balls that is one shape. The physics models of vehicles use it for their points of contact with the ground.

### A list of shapes

**Understood** · [`set_child_shapes`](../../tu/hkcollide/hkListShape.cpp#L165)

Several shapes as one. Each has its own entry for the filter. The box around all of them is worked out when the list is made.

### What all collections have in common

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkShapeCollection.cpp#L75)

Goes through the pieces one by one and keeps the nearest hit. The filter can leave out pieces. It has no way to skip pieces that are far away, which is why large meshes sit inside a search tree.

### Counting the pieces

**Understood** · [`get_child_shape_count`](../../tu/hkcollide/hkShapeContainer.cpp#L39)

Counts by walking from piece to piece. It also holds the small wrapper for a container with exactly one piece.

### A simple shape around a complicated one

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkBvShape.cpp#L46)

The outer shape is a quick check and the inner one is the real thing. In Halo the outer one belongs to areas in models, whose inner one is the area itself. For lines only the inner one counts.

### A shape that only gives notice

**Understood** · [`trace_ray_impl`](../../tu/hkcollide/hkPhantomCallbackShape.cpp#L32)

It has no size and cannot be hit by lines. It is the inner part of an area in a model and calls the game when something comes in or goes out.

### A mesh with a search tree

**Understood** · [`query_aabb`](../../tu/hkcollide/hkMoppBvTreeShape.cpp#L109)

Joins a mesh with the small program that finds its triangles. Each question, for a box, a ball or a line, is passed to its own reader of that program. Halo makes its own versions for the level and for objects that can have another size.

### A mesh stored inside its own search tree

**Understood** · [`get_first_key`](../../tu/hkcollide/hkMoppEmbeddedShape.cpp#L113)

Keeps tree and triangles together in blocks of 512 bytes, meant for reading from a disc in small pieces. It cannot be searched with a ball or a turned box. Nothing in the game code outside the library mentions it.

## Testing two simple shapes

### A tester for one pair

**Understood** · [`invalidate_sweep_info`](../../tu/hkcollide/hkCollisionAgent.cpp#L12)

When two things come near each other, a small record is made that knows how to test this pair and remembers the last answer. The five functions here do nothing. A tester that has something to remember has its own.

### A tester that finds nothing

**Understood** · [`get_null_agent`](../../tu/hkcollide/hkNullAgent.cpp#L48)

One shared record for pairs that should never touch, such as pieces ruled out by the filter.

### Letting the older testers work in the newer lists

**Understood** · [`create`](../../tu/hkcollide/hkAgent3Bridge.cpp#L92)

There are two styles of tester. The newer ones keep their memory directly in the pair's entry. This one stands in such an entry and calls an older tester, so that both can live in one list.

### Ball against ball

**Understood** · [`process_collision`](../../tu/hkcollide/hkSphereSphereAgent.cpp#L111)

Compares the distance of the centres with the two sizes. At most one contact. If both centres are at the same place it picks a fixed direction.

### Ball against box

**Understood** · [`get_closest_point`](../../tu/hkcollide/hkSphereBoxAgent.cpp#L92)

Finds the nearest point of the box to the centre of the ball. If the centre is inside the box it goes out through the nearest side.

### Ball against capsule

**Understood** · [`get_closest_point_inl`](../../tu/hkcollide/hkSphereCapsuleAgent.cpp#L323)

Finds the nearest point on the capsule's line and then works like two balls.

### Capsule against capsule

**Understood** · [`process_collision`](../../tu/hkcollide/hkCapsuleCapsuleAgent.cpp#L378)

Finds the nearest contact and, when the two lie nearly side by side, up to two more near their ends. This lets one capsule lie calmly on another.

### Capsule against triangle

**Understood** · [`process_collision`](../../tu/hkcollide/hkCapsuleTriangleAgent.cpp#L290)

Up to three contacts: the two ends and the nearest edge. A note about the triangle's shape is kept for the next step.

### Box against box

**Understood** · [`create_box_box_agent`](../../tu/hkcollide/hkBoxBoxAgent.cpp#L57)

Two boxes get their own test when the pair is checked only at the end of a step and neither is very thin. In all other cases the general test for solids is used.

### The memory of two boxes

**Understood** · [`add_manifold_point`](../../tu/hkcollide/hkBoxBoxManifold.cpp#L15)

Up to eight contacts, each with the corners or edges that it came from. A point from the same corners is not added twice.

### A group of balls against anything

**Understood** · [`process_collision`](../../tu/hkcollide/hkMultiSphereAgent.cpp#L58)

Moves one ball at a time to its place and tests it as a ball of its own.

### A group of balls against a triangle

**Understood** · [`process_collision`](../../tu/hkcollide/hkMultiSphereTriangleAgent.cpp#L246)

A quicker version for a mesh: each ball looks for the nearest point of the triangle and has one contact of its own.

### A bundle of lines against a solid

**Understood** · [`process_collision`](../../tu/hkcollide/hkMultiRayConvexAgent.cpp#L274)

Each line that hits gives a contact where it meets the solid. The part of the line beyond that says how deep it is. The game code outside the library does not mention this shape.

### A height map against balls

**Understood** · [`process_collision`](../../tu/hkcollide/hkHeightFieldAgent.cpp#L279)

For ground stored as a grid of heights. The other shape is taken as a set of balls and the ground is asked how deep each one is. The game code outside the library does not mention such ground.

### Something is inside an area

**Understood** · [`create_volume_agent`](../../tu/hkcollide/hkPhantomAgent.cpp#L83)

Finds no contacts. Making this tester tells the area that something has come in, and removing it tells it that it has gone.

### A shape that sits elsewhere in its body

**Understood** · [`process_collision`](../../tu/hkcollide/hkTransformAgent.cpp#L176)

Works out where the inner shape really is, at the start and the end of the step, and passes the test on.

### Checking the outer shape first

**Understood** · [`process_collision`](../../tu/hkcollide/hkBvAgent.cpp#L373)

Tests the simple outer shape. Only while that touches does a tester for the inner shape exist. For an area in a model this makes the outer shape its real edge.

### The common part of testing two solids

**Understood** · [`compute_separating_normal`](../../tu/hkcollide/hkGskBaseAgent.cpp#L42)

Holds what the general test remembers: the nearest corners last time, the direction between the two and when it was right. It also answers one-off questions for the nearest point or for an overlap.

### Two solids, without looking ahead

**Understood** · [`process_collision`](../../tu/hkcollide/hkGskfAgent.cpp#L146)

If the last known gap is still larger than the two can have moved, nothing is tested. Otherwise it finds the nearest points and brings the contacts up to date.

### Two solids, with looking ahead

**Understood** · [`process_collision`](../../tu/hkcollide/hkPredGskfAgent.cpp#L85)

Works like the one above, but also asks whether the two would pass through each other during the step. If so it finds the moment of the hit, so that the step can be stopped there. How deep something may go before this happens depends on the quality of the pair and the size of the shapes.

## Testing shapes made of many pieces

### A body against a mesh, older style

**Understood** · [`prepare_collision_partners`](../../tu/hkcollide/hkBvTreeAgent.cpp#L471)

Asks the search tree for the pieces near the body and keeps a tester for each. Pieces that left are removed and new ones added by comparing two sorted lists. With looking ahead the box covers the whole path of the step. The library can also make the box up to 40 percent larger in the direction of travel, so that the tree need not be asked every step. Halo switches that off.

### A body against a mesh, newer style

**Understood** · [`process_collision`](../../tu/hkcollide/hkBvTreeStreamAgent.cpp#L444)

Does the same, with all testers packed one after the other in memory. If the body stays in the box that was asked last time the tree is not asked again. If more testers are needed than there is memory for, it reports that and stops.

### Choosing who searches whom

**Understood** · [`create_bvh_bvh_agent`](../../tu/hkcollide/hkMoppAgent.cpp#L96)

When both sides are meshes, the one with the larger tree is searched first, with a box around the whole of the other. Each piece found is then tested against the smaller mesh.

### Which tester is used for a mesh

**Understood** · [`register_agent`](../../tu/hkcollide/hkMoppBvTreeStreamAgent.cpp#L64)

Registers the packed style for a solid against a mesh and the older style for two meshes.

### A list against anything

**Understood** · [`process_collision`](../../tu/hkcollide/hkListAgent.cpp#L222)

Tests all pieces of a list each time. Fine for the few pieces of a vehicle.

### A collection against anything

**Understood** · [`phys_compound_shape_agent`](../../tu/hkcollide/hkShapeCollectionAgent.cpp#L213)

Makes one tester for each piece when the pair is made. The filter can leave pieces out.

### A solid made of solids

**Understood** · [`process_collision`](../../tu/hkcollide/hkConvexListAgent.cpp#L253)

First tries to test it as one solid. If a contact cannot be given to a single piece, or lies too deep at the start, it tests each piece instead. Every 25 steps or so it looks whether the two have come apart, and only then goes back to the quick way. The game code outside the library does not make such a shape.

### Turning an answer round

**Understood** · [`add_hit`](../../tu/hkcollide/hkSymmetricAgentLinearCast.cpp#L16)

Many tests exist for one order only. For the other order they are run the other way round and each answer is turned.

## Asking the world a question

### What does a line go through?

**Understood** · [`add_broadphase_handle`](../../tu/hkcollide/hkWorldRayCaster.cpp#L265)

The sorted lists give every box the line passes, near ones first. If the filter allows it, the line is moved into that body's own space and asked of its shape. Each hit goes to a collector, which decides whether to go on. Many lines near each other can share the first part of the work.

### What does a line hit first?

**Understood** · [`trace_ray`](../../tu/hkcollide/hkSimpleWorldRayCaster.cpp#L280)

The same for the common case where only the nearest hit counts. Each hit shortens the line, so that everything behind it is skipped.

### What would this shape hit on its way?

**Understood** · [`sweep_cast`](../../tu/hkcollide/hkWorldLinearCaster.cpp#L218)

Pushes the box around a shape through the lists and asks for each neighbour when the shape would touch it. The body itself is left out.

### When do two solids touch on the way?

**Understood** · [`static_sweep_cast`](../../tu/hkcollide/hkIterativeLinearCastAgent.cpp#L150)

Finds the nearest points, moves the shape forward by what is surely free, and looks again. It stops when the gap is small enough or after 20 rounds. If the shape is moving away, or would only graze by less than is allowed, there is no hit.

### Keep every hit

**Understood** · [`add_hit`](../../tu/hkcollide/hkAllCdPointCollector.cpp#L11)

Writes down all hits and can sort them by distance.

### Keep the nearest hit

**Understood** · [`add_hit`](../../tu/hkcollide/hkClosestCdPointCollector.cpp#L12)

Keeps one, with the bodies and pieces, and tells the search how near anything else would have to be.

### Keep the nearest point only

**Understood** · [`add_hit`](../../tu/hkcollide/hkSimpleClosestContactCollector.cpp#L11)

The same without remembering whose it was.

### Is anything touching?

**Understood** · [`add_proxy_pair`](../../tu/hkcollide/hkFlagCdBodyPairCollector.cpp#L7)

Only a yes or no. It stops the search at the first find.

### The box around a set of points

**Understood** · [`compute_bounds`](../../tu/hkcollide/hkAabbUtil.cpp#L7)

Goes through all points and keeps the smallest and largest values.

## Sliding over a mesh without tripping

### Which contact directions are believable

**Understood** · [`init_edge_weld_table`](../../tu/hkcollide/hkWeldingUtility.cpp#L17)

For each of 32 angles between two neighbouring triangles, this stores how far a contact may lean before it is turned to the surface. The world asks for about 30 degrees at outer edges and about 40 at inner ones.

### Measuring the angles of a mesh

**Understood** · [`compute_triangle_weld_info`](../../tu/hkcollide/hkMeshWeldingUtility.cpp#L77)

For each edge of a triangle it finds the neighbour through the search tree and stores the angle between them in five bits. This is a preparing step. Nothing in the source outside the library calls it while playing.

### Is this really a triangle?

**Understood** · [`is_degenerate`](../../tu/hkcollide/hkTriangleUtil.cpp#L45)

Finds triangles without an area, which would give nonsense directions. It also has a test for a line through a triangle.

## Nearest points and overlap of two solids

### Nearest points of any two solids

**Understood** · [`get_closest_feature`](../../tu/hkinternal/hkGsk.cpp#L1080)

The heart of the tests between solids. It never looks at all corners. It asks each solid only for its farthest corner in a direction, keeps up to three corners from each, works out the nearest spot between those, and asks again in that direction. When no better corner comes back, the answer is found. If the two are already inside each other, the work goes on in [`compute_penetration_depth`](../../tu/hkinternal/hkConvexPenetrationUtil.cpp#L579). Another function slides one solid along a line to find where it first touches.

### A good first guess

**Understood** · [`init`](../../tu/hkinternal/hkGskCache.cpp#L14)

Picks the corners to start from, once for two solids and once for a solid and a triangle. After that the pair remembers its last corners, so the next step usually needs only a round or two.

### From nearest points to a contact

**Understood** · [`phys_simplex_util_process_no_sweep`](../../tu/hkinternal/hkGskAgentUtil.cpp#L47)

Finds the nearest points, turns or drops the direction if it belongs to an inner edge of a mesh, and then updates or adds a contact. A contact is made only when the two are close enough to matter.

### Collecting up to four contacts

**Understood** · [`phys_simplex_manifold_add_point`](../../tu/hkinternal/hkGskManifoldUtil.cpp#L649)

A solid at rest needs several contacts, but one test finds only one. The contacts are therefore gathered over the steps. Each is stored as the corners it came from, so that its place can be worked out again when the bodies move, and it is dropped when that no longer fits. Four is the limit. When a fifth one comes, the one that helps least is dropped, which can be the new one.

### When during the step do they touch

**Understood** · [`phys_4d_simplex_collide_toi`](../../tu/hkinternal/hkContinuousGsk.cpp#L828)

Used for fast things. It works out how far the two can move before they could possibly touch, jumps ahead by that much, and repeats. Close to the touch it narrows the moment down with up to ten guesses in between. One value for the speed at the new contact is worked out and then overwritten at once, which looks unintended. It was not tested.

### How deep are they inside each other

**Understood** · [`compute_penetration_depth`](../../tu/hkinternal/hkConvexPenetrationUtil.cpp#L579)

Starts with a small solid of four points around the middle and grows it outward, one point at a time, until the nearest side cannot move further. That side gives the depth and the way out. If the growing goes wrong because of rounding, it tries again with a tiny shift, up to 20 times. The shifts are the same every time. After that it falls back on trying directions.

### The last resort: trying directions

**Understood** · [`phys_convex_dist_by_sampling`](../../tu/hkinternal/hkCvxCvxDistByHeuristicSampling.cpp#L49)

Tries the six main directions, keeps the best, and then turns it by smaller and smaller amounts. The answer is near enough but not exact. It is used only when the exact way fails.

### The growing solid's sides

**Understood** · [`find_visible_triangles`](../../tu/hkinternal/hkWingedEdge.cpp#L121)

Stores the sides and edges of the solid used for the depth, in storage of a fixed size. When a new point is added, the sides that can be seen from it are removed and the hole is closed with new sides that end at the point.

### The maths for capsules

**Understood** · [`phys_capsule_util_caps_vs_tri`](../../tu/hkinternal/hkCollideCapsuleUtil.cpp#L432)

A capsule is a line with a thickness, so the tests work on the line. Against a triangle it checks both ends and the nearest edge, and it handles a line that goes right through. Two capsules that lie nearly side by side can get up to three contacts, so that they rest steadily.

### The maths for triangles

**Understood** · [`closest_point_on_triangle`](../../tu/hkinternal/hkCollideTriangleUtil.cpp#L290)

Finds the point of a triangle that is nearest to a given point: on its face, on an edge or at a corner. Numbers that depend only on the triangle are worked out once and kept.

### The maths for two boxes

**Understood** · [`compute_box_manifold`](../../tu/hkinternal/hkBoxBoxCollisionDetection.cpp#L1107)

Two boxes can be kept apart along one of 15 directions: three sides of each, and nine made from their edges. It picks the one with the smallest overlap and makes contacts from the sides and edges that face each other. When the old contacts are still complete and still fit, it does none of this again.

## Pair tests of the newer kind

### Two boxes, newer version

**Understood** · [`process`](../../tu/hkinternal/hkBoxBoxAgent3.cpp#L101)

Calls the box maths and keeps the contacts in the memory that belongs to the pair. The number three in the name stands for this newer kind, which is stored in packed lists rather than as separate objects.

### Capsule against triangle, newer version

**Understood** · [`process`](../../tu/hkinternal/hkCapsuleTriangleAgent3.cpp#L134)

The same test as the older one, for the triangles of a mesh. It keeps a few lengths of its triangle, so that they need not be worked out again.

### A list of shapes, newer version

**Understood** · [`process`](../../tu/hkinternal/hkListAgent3.cpp#L97)

Goes through the parts of a list and runs a tester for each one that the filter allows. The testers of the parts are kept in one packed list.

### Cylinders

**Understood** · [`process`](../../tu/hkinternal/hkPredGskCylinderAgent3.cpp#L190)

A cylinder that lies on its side is treated like a capsule, and one that stands on its end like a solid with corners. There is a small gap between the two rules, so that it does not flip back and forth. The game code outside the library does not make cylinders.

### A mesh with its tree inside

**Understood** · [`process`](../../tu/hkinternal/hkMoppEmbeddedShapeStreamAgent3.cpp#L176)

A tester for a kind of mesh that holds its own search tree. The game code outside the library does not make that kind.

### One body against many pieces

**Understood** · [`phys_batch_agent_process`](../../tu/hkinternal/hkAgent1nMachineProcess.cpp#L86)

A body on a mesh touches several triangles, and each needs a tester. The list of testers and the list of nearby triangles are both in order, so they are walked side by side. A triangle that is new gets a tester, one that is gone loses it, and one that is still there keeps its memory. Testers whose gap cannot have been used up yet are skipped.

### Cleaning up between neighbouring triangles

**Understood** · [`phys_batch_agent_weld`](../../tu/hkinternal/hkAgent1nMachine.cpp#L504)

After all triangles have been tested, their new contacts are compared with each other. A contact that is only there because of an edge between two flat triangles is dropped, so that a body slides over a floor without tripping. The file also makes, finds and removes the testers in the packed list.

### Counting the testers

**Understood** · [`gather_batch_agent_stats`](../../tu/hkinternal/hkAgentMachineUtil.cpp#L16)

Adds up how many testers there are and how much memory they use. It changes nothing.

## Searching a mesh with its tree

### Which pieces are inside this box

**Understood** · [`query_aabb_on_tree`](../../tu/hkinternal/hkMoppObbVirtualMachine.cpp#L87)

A mesh carries a search tree stored as a small program of bytes. Each instruction splits the space in two, skips ahead, zooms in for finer detail, or names a piece. The search follows only the branches that the box reaches and writes down the pieces that it finds. A turned box is first replaced by an upright box around it. This is the normal search for a body near a mesh.

### Which pieces are near this ball

**Understood** · [`shape_query_sphere`](../../tu/hkinternal/hkMoppSphereVirtualMachine.cpp#L435)

The same search for a ball. The game uses it directly for breakable glass, for the invisible borders of a level and for water.

### Which pieces are on this line

**Understood** · [`query_ray`](../../tu/hkinternal/hkMoppRayVirtualMachine.cpp#L398)

The same search for a line, writing down every piece near it. The game uses it for water.

### What does this line hit first

**Understood** · [`query_long_ray`](../../tu/hkinternal/hkMoppLongRayVirtualMachine.cpp#L597)

The search for lines through a mesh. Each piece that it reaches is tested at once. After a hit the line is cut short there, so that everything behind it is left out.

### What does this moving box hit

**Understood** · [`trace_aabb_cast`](../../tu/hkinternal/hkMoppAabbCastVirtualMachine.cpp#L587)

The same search for a box that moves along a line. It is used when a whole solid is slid through a mesh.

### Is anything in this box at all

**Understood** · [`query_obb`](../../tu/hkinternal/hkMoppEarlyExitObbVirtualMachine.cpp#L506)

Stops at the first piece and answers only yes or no. No use outside the library was found.

### Every piece in the tree

**Understood** · [`query_on_tree`](../../tu/hkinternal/hkMoppFindAllVirtualMachine.cpp#L32)

Walks the whole tree and writes down all pieces. No use outside the library was found.

### Drawing the tree

**Understood** · [`query_bvh`](../../tu/hkinternal/hkMoppKDopGeometriesVirtualMachine.cpp#L455)

Works out the solid that each branch covers, so that a person can look at the tree. No use outside the library was found.

### Taking pieces out of a tree

**Understood** · [`query_aabb`](../../tu/hkinternal/hkMoppModifyVirtualMachine.cpp#L399)

Visits the pieces inside a box and lets the caller switch them off. No use outside the library was found.

### The front doors to these searches

**Understood** · [`query_bvh_tree`](../../tu/hkinternal/hkMoppMachine.cpp#L103)

Short functions that start each search, and one more search that uses exact boxes and flat borders. The game uses that one to ask which parts of a level are in view. [`phys_bvh_float_aabb_vm_query_planes_opt`](../../tu/blamlibxbox/visibility_collection_structure.cpp#L418) is where it is called.

## Building solids from points

### Wrapping a cloud of points

**Understood** · [`generate_convex_hull`](../../tu/hkinternal/hkGeomConvexHullBuilder.cpp#L994)

Finds the smallest solid without dents around a set of points. The points are put in order from left to right, near doubles are joined, each half is wrapped, and the halves are stitched together. The result is checked. If it fails, it is tried again with other limits, up to three more times.

### Is the wrapped solid right

**Understood** · [`is_valid_hull`](../../tu/hkinternal/hkGeomConvexHullTester.cpp#L154)

Checks that every starting point is inside, that every edge has its partner, that no two sides are the same, and that the numbers of corners, edges and sides fit together.

### Edges and their neighbours

**Understood** · [`is_valid_topology`](../../tu/hkinternal/hkGeomHull.cpp#L39)

Stores a solid as edges that each know their partner on the other side and the next one around the corner. It can check that this forms a closed solid.

### Corners from flat sides

**Understood** · [`hull_verts_from_planes`](../../tu/hkinternal/hkPlaneEquationUtil.cpp#L295)

Turns a list of flat sides into the corners where they meet, by walking along the edges between them.

### A well-fitting box around points

**Understood** · [`compute_obb`](../../tu/hkinternal/hkGeometryUtility.cpp#L880)

Finds a turned box that fits a set of points closely, from two different starts, and can improve it in up to 20 more rounds. The file also finds a small ball around points and builds solids from points or sides.
