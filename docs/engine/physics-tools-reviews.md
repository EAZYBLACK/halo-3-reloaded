# Physics reviews: the library's own tools

One entry per file for 48 files with the arithmetic, memory, text and drawing tools that the physics library brings along. [How physics works](physics.md) shows what the library is for.

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## Places, turns and numbers

### Quick arithmetic

**Understood** · [`phys_floor`](../../tu/hkmath/hkMathTypes.cpp#L65)

Rounding down, turning fractions into whole numbers, a quick and slightly rough angle, and random numbers from a fixed start. The random numbers are used only when fitting a box around points, not when moving bodies.

### Taking a placement apart

**Understood** · [`decompose_4x4_col_xform`](../../tu/hkmath/hkMathUtil.cpp#L16)

Splits a full placement into where, which way, how large and how skewed. It gets to the turn step by step, in up to 30 rounds.

### Tables of three by three numbers

**Understood** · [`try_invert`](../../tu/hkmath/hkMatrix3.cpp#L130)

The arithmetic behind turning, weight and joints. Undoing a table fails, and says so, when the table has no opposite.

### Tables of six by six numbers

**Understood** · [`set_inverted`](../../tu/hkmath/hkMatrix6.cpp#L51)

Undoes a table of six by six numbers. It does not reorder the rows, so it relies on well-behaved input.

### A body's place and movement at the start

**Understood** · [`init_motion_state`](../../tu/hkmath/hkMotionState.cpp#L14)

Puts a body at a place with nothing moving. The place is stored both as it is now and as it was at the start of the step.

### Placements with a size

**Understood** · [`fast_renormalize_batch`](../../tu/hkmath/hkQsTransform.cpp#L22)

A placement that also has a size, as used for skeletons. The turns can be tidied up four at a time.

### Turns

**Understood** · [`set_slerp`](../../tu/hkmath/hkQuaternion.cpp#L93)

A turn stored as four numbers. The file blends smoothly between two turns, makes a turn from a table, and splits off the part of a turn around one line.

### Is this still a pure turn

**Understood** · [`is_orthonormal`](../../tu/hkmath/hkRotation.cpp#L45)

Checks that a turn stored as a table has three directions of length one that are square to each other. Rounding slowly spoils that, and the file can also tidy it up.

### A placement with a start and an end

**Understood** · [`init_swept_transform`](../../tu/hkmath/hkSweptTransform.cpp#L16)

Holds where a body is at the start and at the end of a step. Everything that asks for a moment inside the step works from this.

### Where was it in the middle of the step

**Understood** · [`lerp_swept`](../../tu/hkmath/hkSweptTransformUtil.cpp#L32)

Works out the placement at any moment between the start and the end. The file also moves a body back to the moment of a hit, freezes it there, or puts it somewhere at once.

### Placements

**Understood** · [`set_mul_inverse_mul`](../../tu/hkmath/hkTransform.cpp#L79)

A turn and a place together. This works out where one thing is as seen from another, which nearly every test needs.

### Points and directions

**Understood** · [`set_rotated_dir`](../../tu/hkmath/hkVector4.cpp#L44)

Moves and turns points and directions, and checks that no number in them is broken.

### Packing numbers tightly

**Understood** · [`float_to_i16_floor_bias`](../../tu/hkmath/hkVector4Util.cpp#L13)

Turns fractions into short whole numbers, always rounding down. It finds out how this machine rounds by trying it. The file also packs a turn into 32 bits.

## Memory, lists and text

### A list that grows

**Understood** · [`grow_array_storage`](../../tu/hkbase/hkArray.cpp#L23)

Doubles its room when it is full, so that adding many things stays cheap.

### A smaller list that grows

**Understood** · [`grow_array_storage`](../../tu/hkbase/hkSmallArray.cpp#L35)

The same with smaller counters, to save memory where thousands of short lists exist.

### Where the library gets its memory

**Understood** · [`phys_memory`](../../tu/hkbase/hkMemory.cpp#L74)

The library's own plain way to get memory, with counters for how much was used. Halo does not use it. It hands the library its own memory at the start, from [`allocate_chunk_batch`](../../tu/blamlibxbox/havok_memory.cpp#L209), and the function under this one stops the game if it is ever reached.

### Reusing small pieces of memory

**Understood** · [`allocate_chunk`](../../tu/hkbase/hkThreadMemory.cpp#L173)

Can keep small pieces that were given back in lists by size, so that the next request can have one at once. Halo sets the length of these lists to zero, so every request goes straight to its own main memory. While the physics world is being set up, requests go to a separate start-up memory. Memory for short jobs is stacked and given back in the reverse order.

### Which bodies hang together

**Understood** · [`assign_groups`](../../tu/hkbase/hkUnionFind.cpp#L60)

Gets a list of touching pairs and finds the groups that they form. The library uses this to split a large group of bodies, so that one part can go to sleep while another is still moving.

### Finding one thing by another

**Understood** · [`insert`](../../tu/hkbase/hkPointerMapBase.cpp#L112)

A table that finds an entry straight away without searching a list. It doubles when it is half full.

### Is anyone else using this

**Understood** · [`check_access`](../../tu/hkbase/hkMultiThreadLock.cpp#L23)

Marks who is reading or writing. The check itself is empty in this build.

### Working with text

**Understood** · [`replace`](../../tu/hkbase/hkString.cpp#L505)

Copying, comparing, searching, replacing and building text. Two copies of a text share the same memory until one of them changes.

### Writing text somewhere

**Understood** · [`printf`](../../tu/hkbase/hkOstream.cpp#L147)

Writes text to whatever is behind it, such as a file or a growing list in memory.

### Messages with a title

**Understood** · [`printf`](../../tu/hkbase/hkTraceStream.cpp#L24)

Writes a line, sometimes with a running number in front. Each line belongs to a title, which is not written but can be switched off. Nothing in the game was found to use this.

### Reading bytes: the common part

**Understood** · [`skip`](../../tu/hkbase/hkStreamReader.cpp#L16)

The common part of everything that reads. It reads one byte or skips some by reading them and throwing them away.

### Writing bytes: the common part

**Understood** · [`seek_tell_supported`](../../tu/hkbase/hkStreamWriter.cpp#L18)

The common part of everything that writes. It says that jumping to another place is not possible unless a real writer says otherwise.

### Reading in larger pieces

**Understood** · [`refill_buffer`](../../tu/hkbase/hkBufferedStreamReader.cpp#L91)

Reads a large piece at once and hands it out bit by bit. A place can be marked and gone back to, as long as it is still in the piece.

### Writing in larger pieces

**Understood** · [`flush_stream_buffer`](../../tu/hkbase/hkBufferedStreamWriter.cpp#L69)

Collects small writes and passes them on together. Without anything behind it, it simply writes into a given piece of memory.

## Starting, messages and other machines

### Starting and stopping the library

**Understood** · [`init`](../../tu/hkbase/hkBaseSystem.cpp#L266)

Sets up the memory, the messages and the other single parts, and takes them down again in the reverse order. It also holds the plain way to show an error and to open files. Halo provides its own versions of some of these.

### A thing given back too often

**Understood** · [`phys_remove_reference_error`](../../tu/hkbase/hkError.cpp#L31)

Reports that something was let go more often than it was held.

### How did we get here

**Understood** · [`dump_stack_trace`](../../tu/hkbase/hkStackTracer.cpp#L9)

Meant to show which functions led to an error. In this build it only says that this is not available.

### Notes about time

**Understood** · [`set_static_buffer`](../../tu/hkbase/hkMonitorStream.cpp#L27)

Sets up the memory in which the library writes how long each part of its work took. Halo has one empty place that it lends to a worker without its own. Nothing in this source was found to write notes there. They change nothing in the physics.

### A network link: the common part

**Understood** · [`read`](../../tu/hkbase/hkSocket.cpp#L42)

Reads or writes until everything has gone through or the link breaks. It belongs to the maker's viewing program, not to online play.

### A network link: the real one

**Understood** · [`poll_for_new_client`](../../tu/hkbase/hkBsdSocket.cpp#L210)

Looks whether the maker's viewing program wants to connect, and carries on at once if not. No use outside the library was found.

### Handing out work

**Understood** · [`finish_job_get_next`](../../tu/hkbase/hkJobQueue.cpp#L82)

Workers fetch the next piece of work here and report the last one as done. Halo moves its world with one worker, so this is not used for its physics steps.

### Moving the world with several workers

**Understood** · [`worker_thread_main`](../../tu/hkutilities/hkMultithreadingUtil.cpp#L238)

Each worker sets up its memory and then waits. The first one starts the step, all of them share it, and the first one ends it. Nothing outside the library starts these workers.

### Starting a worker

**Understood** · [`worker_start_thread`](../../tu/hkbase/hkWin32Thread.cpp#L35)

Starts a worker and asks Halo how much memory it should have and where it should run.

### Waiting for a signal

**Understood** · [`acquire_semaphore`](../../tu/hkbase/hkWin32Semaphore.cpp#L22)

Lets one worker wait until another says to go on.

## Weight, keyframes and drawing

### Weight and how hard a thing is to turn

**Understood** · [`combine_mass_props`](../../tu/hkutilities/hkInertiaTensorComputer.cpp#L712)

Works out the weight, the middle of the weight and how hard a body is to turn. It knows balls, boxes, capsules, cylinders and solids. The game uses only the part that joins several bodies into one: weights are added, the middle is found, and each part counts for more the farther out it is. The weights of single bodies come from the model.

### Making a body follow an animation

**Understood** · [`apply_hard_keyframe`](../../tu/hkutilities/hkKeyFrameUtility.cpp#L147)

Gives a body exactly the speed and spin that bring it to a given place by the end of the step. It then pushes other things properly on its way, which it would not do if it were simply put there. The game uses this for parts that are moved by an animation. The soft version, which follows with limited force, is not used by the game code outside the library.

### Turning a shape into something to look at

**Understood** · [`build_shape_display`](../../tu/hkutilities/hkShapeDisplayBuilder.cpp#L224)

Goes through a shape and all its parts and makes a drawable version of each. No use outside the library was found.

### Where drawings are sent

**Understood** · [`display_line`](../../tu/hkvisualize/hkDebugDisplay.cpp#L152)

Passes points, lines, arrows and shapes on to everyone who has asked for them. Nobody in the game asks, so nothing is drawn.

### A drawable thing

**Understood** · [`~phys_display_geometry`](../../tu/hkvisualize/hkDisplayGeometry.cpp#L15)

The common part of the drawable shapes. It gives its triangles back at the end.

### A drawable box

**Understood** · [`build_display_geometry`](../../tu/hkvisualize/hkDisplayBox.cpp#L34)

Eight corners and twelve triangles.

### A drawable capsule

**Understood** · [`build_display_geometry`](../../tu/hkvisualize/hkDisplayCapsule.cpp#L33)

Rings of points for the two round ends and the side between them, joined with triangles.

### A drawable cylinder

**Understood** · [`build_display_geometry`](../../tu/hkvisualize/hkDisplayCylinder.cpp#L27)

Two rings of points with a flat end on each side.

### A drawable solid

**Understood** · [`get_wireframe_geometry`](../../tu/hkvisualize/hkDisplayConvex.cpp#L21)

Already has its triangles and only lists their edges as lines.

### A drawable flat surface

**Understood** · [`build_display_geometry`](../../tu/hkvisualize/hkDisplayPlane.cpp#L41)

A square with its middle, made of four triangles.

### A drawable ball

**Understood** · [`build_display_geometry`](../../tu/hkvisualize/hkDisplaySphere.cpp#L63)

Starts with a solid of 20 triangles and splits each twice, pushing the new points out to the right distance.
