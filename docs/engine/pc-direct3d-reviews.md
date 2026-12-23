# Reviews of the graphics device and Direct3D files

These files stand between the original engine and the PC's graphics card: the stand-in for the console's graphics device, the list of jobs that every graphics system must do, and the Direct3D 12 and Direct3D 11 versions of that list.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Between the game and the graphics card

### The stand-in for the console's graphics device

**Understood** · [`Direct3D_CreateDevice`](../../port/sdk/d3d/null_device.cpp#L2728)

The original engine talks to the console's graphics chip through one device: set this color, use that texture, draw these triangles. This file is that device on PC. It keeps the same internal layout as the console's, because parts of the engine write straight into it.

It draws nothing itself. It remembers what the engine has set, and passes the result on to the shared renderer at each draw. The name comes from the first version, which had no picture at all. That still works: without a renderer the game runs with every draw call ignored, which is how tests run the game without a window.

As on the console there are two devices. One really draws. The other only records, so the engine can prepare lists of drawing steps in advance.

A few unusual requests are not supported, for example drawing water from inside a recorded list. The engine does not make them. If one did come, it would be skipped and one line written to the log.

### Recording drawing steps and playing them back

Part of [`run_command_buffer`](../../port/sdk/d3d/null_device.cpp#L1825).

The console lets a game record a list of drawing steps once and run it many times. The engine does this for objects whose parts are drawn the same way over and over. On PC such a list is a row of numbers: what to do, and with what values.

[`run_command_buffer`](../../port/sdk/d3d/null_device.cpp#L1825) plays a list back as if the engine had made each call again. A setting that the engine changed but never marked as changed is left out, because the console leaves it out too, and the engine relies on that.

A list grows when it needs more space. If memory runs out, the list is cut short and the log says so.

### Drawing a screen in strips, as the console does

Part of [`D3DDevice_BeginTiling`](../../port/sdk/d3d/null_device.cpp#L4223).

The console's chip has a very small, fast memory for the picture being drawn. A screen with smooth edges does not fit in it. So the engine draws such a screen in strips: the menus, for example, use four strips of 1152 by 160 dots.

The port follows the same steps. [`D3DDevice_BeginTiling`](../../port/sdk/d3d/null_device.cpp#L4223) starts recording, and at the end everything recorded is played once per strip, each time looking at a different part of the screen. At most 16 strips are possible.

There are two shortcuts. If the engine asks for only one strip, the steps are drawn at once with no recording. For the menus, the renderer can sometimes draw the whole screen in one go. It first checks that the recorded steps are exactly the ones it knows. If anything differs, it falls back to the strips.

### The screen's heartbeat and the pace of the game

Part of [`vblank_thread`](../../port/sdk/d3d/null_device.cpp#L2606).

A television refreshes 60 times per second, and the engine uses that beat to time itself. A PC has no such signal that works everywhere, so [`vblank_thread`](../../port/sdk/d3d/null_device.cpp#L2606) makes one with a precise clock.

With the frame rate set to 30, the beat is 60 per second and each picture lasts two beats, as on the console. With a higher limit, the beat runs at that limit and each picture lasts one beat. With no limit the beat no longer sets the pace.

[`D3DDevice_SynchronizeToPresentationInterval`](../../port/sdk/d3d/null_device.cpp#L3564) makes the game wait for its beat, but never longer than a tenth of a second. So the game cannot hang if the beat stops. Above 30 pictures per second the game's main loop usually keeps the pace itself. Then this wait is skipped, so that the game does not wait twice. With the setting for variable refresh screens on, the wait stays.

### Brightness curve of a television

Part of [`display_gamma_table`](../../port/sdk/d3d/null_device.cpp#L3761).

The engine sends the console a curve that says how bright each level should look. The console then adjusts that curve for the kind of screen that is connected. The port does the same calculation, and assumes a high-definition television by default. Without this step, dark areas would not match the console's picture.

Another type of screen can be chosen with a start-up variable meant for testing. There is no menu setting for it.

### Memory for textures, points and surfaces

Part of [`D3DResource_Release`](../../port/sdk/d3d/null_device.cpp#L2870).

Textures and lists of points are ordinary PC memory, described by a small console-style label. The engine can therefore read and write them as before. A drawing surface of its own is only the label. Its picture exists on the graphics card, and the engine cannot read it directly.

When the engine wants to change one, it "locks" it first. The port uses that moment to note that the graphics card's copy is out of date. A lock for reading only does not count as a change. If the card itself has written to that memory, the result is fetched back first.

Textures and surfaces that the engine made and no longer needs are given back, unless they are still in use for drawing.

### The engine's few direct questions to the renderer

**Understood** · [`port_renderer_frame_rate`](../../port/sdk/d3d/gpu_engine.cpp#L6)

A handful of small functions that the engine calls directly: how many pictures per second are wanted, how much larger than normal the picture is drawn, whether settings changed, please smooth the edges now, this memory was just filled from the disc, and please shut down.

They only pass the question on. Their purpose is to keep the engine unaware of the renderer's inner workings.

## One renderer, three graphics systems

### The list of jobs every graphics system must do

**Understood** · [`s_gpu_backend_ops`](../../port/sdk/d3d/gpu_backend.h#L634), [`gpu_backend_candidates`](../../port/sdk/d3d/gpu_backend.cpp#L149), [`snprintf`](../../port/sdk/d3d/gpu_crt.h#L26)

PC graphics cards can be reached through different systems. This port supports three: Vulkan, Direct3D 12 and Direct3D 11. All that is special about the console's chip lives in one shared renderer. Below it is a list of about a hundred simple jobs, such as "make a texture", "draw" and "show the picture". Each graphics system does those jobs in its own way, and says what it cannot do.

[`gpu_backend_candidates`](../../port/sdk/d3d/gpu_backend.cpp#L149) decides which one to try. The "auto" setting, which is the default, tries Vulkan first, then Direct3D 12, then Direct3D 11. Asking for one of the Direct3D systems tries that one and then Vulkan. Direct3D exists only on Windows. Direct3D 12 is not tried on Windows versions that do not have it.

This choice is made once, at the start. The log says what failed and what is tried next. A system also needs its own shader file. If that file is missing, or was made for another system, that system counts as failed.

### A faster road for Vulkan

**Understood** · [`gpu_fp_from_device`](../../port/sdk/d3d/gpu_fastpath.h#L3)

The general list of jobs costs a little time at every call. A busy scene has thousands of draws, so that adds up. This file describes a second, more direct set of calls for the busiest work.

Only Vulkan offers it. With Direct3D the renderer gets the answer "not available" and uses the general list. Older Vulkan cards that need shader version 7 use the general list too. A few extras depend on this road, such as smoothing edges. That is why they work with Vulkan only.

### Helper threads for building graphics programs

**Understood** · [`port_gpu_thread_start`](../../port/sdk/d3d/gpu_host.h#L26)

The renderer prepares the card's programs in the background, so that the game does not stop when something new appears. This file describes the small set of tools it needs for that: start a helper thread, wait for it, give it a lower priority than the game, and ask how many processor cores there are.

These threads never run game code. The versions for Windows and for Linux and macOS are described with the other system files.

## Direct3D 12

### Drawing with Direct3D 12

**Understood** · [`d3d12_gpu_backend_create`](../../port/sdk/d3d/d3d12_backend.cpp#L5891), [`D3D12_MINI_STDCALL`](../../port/sdk/d3d/d3d12_mini.h#L34)

This is the second choice on Windows, for computers where Vulkan does not start. It does every job on the shared list, but has no road of its own for busy scenes.

When it starts, it asks Windows for the graphics cards, fastest first where Windows can sort them, and takes the first real one that works. A version drawn by the processor is refused unless a tester asks for it. The card and its driver must be able to do three things: use 192 texture-reading settings at once, run the newer kind of shader, and accept the newer way of describing a shader's inputs. If one is missing, the log says which, and the next system is tried.

Finished graphics programs are stored in a file, pipeline_cache_d3d12.bin, so later starts are smoother. After a driver update, or with another card, Windows refuses that file and a new one is started.

[`D3D12_MINI_STDCALL`](../../port/sdk/d3d/d3d12_mini.h#L34) is in a short list of just the parts of Direct3D 12 that are used here. Because of it, the port can be built without Microsoft's own files, and the game still starts on a Windows version without Direct3D 12.

### Handing work to the card and waiting for it

Part of [`frame_begin`](../../port/sdk/d3d/d3d12_backend.cpp#L2538).

Direct3D 12 leaves nearly everything to the program. The program writes a list of work, sends it, and must not touch anything the card is still using.

So the file keeps a few sets of everything, one for each picture that is being prepared or drawn. [`frame_begin`](../../port/sdk/d3d/d3d12_backend.cpp#L2538) takes the next set and waits until the card is done with it. Only then does it throw away what was marked for removal in that set. Small pieces of memory are kept for a while and used again.

The program must also say each time what a texture is used for next: being drawn into, being read, or being copied. The file tracks this for every texture and announces the changes in groups, just before they are needed.

### Work that Direct3D 12 cannot do directly

Part of [`depth_copy_rects`](../../port/sdk/d3d/d3d12_backend.cpp#L3537).

The engine often copies part of the depth picture, which holds how far away each dot is. Direct3D 12 can only copy a depth picture as a whole. [`depth_copy_rects`](../../port/sdk/d3d/d3d12_backend.cpp#L3537) therefore draws the part instead. The small extra mark that is stored with each dot has to be redrawn one bit at a time, in eight passes.

Something similar happens to compressed textures of an odd size on cards that refuse them. They are unpacked first and then take more memory.

Of the extra picture effects, soft shadows, shading in corners and sharpening work here. Smoothing edges and traced reflections do not.

### Showing the picture with Direct3D 12

Part of [`swapchain_create`](../../port/sdk/d3d/d3d12_backend.cpp#L3947).

The finished picture is copied to the window. If the window has another shape than the picture, black bars are added so that nothing is stretched. The console's own picture size, 1152 by 640, is shown as 16 to 9, as on a television. When the window changes size, the screen buffers are made again.

With vertical sync on, the picture waits for the screen. With it off, the picture may be shown at once, if Windows allows that.

If the graphics card stops working, for example during a driver crash, the reason goes into the log. [`swapchain_present`](../../port/sdk/d3d/d3d12_backend.cpp#L4124) reports the loss, and every later picture fails. The message that closes the game after such a loss exists only for Vulkan.

## Direct3D 11

### Drawing with Direct3D 11

**Understood** · [`d3d11_gpu_backend_create`](../../port/sdk/d3d/d3d11_backend.cpp#L5271), [`D3D11_MINI_STDCALL`](../../port/sdk/d3d/d3d11_mini.h#L20)

This is the last choice, for older computers whose graphics card has no good driver for the newer systems. It needs a card from about 2010 or later. Of several cards, it takes the one with the most memory of its own.

Direct3D 11 is simpler to use, because Windows does much of the bookkeeping. But it allows less. A shader may use at most 32 textures and 16 texture-reading settings at once, and the order of a texture's colors cannot be changed when it is read. So the shaders are made in a special version for it. [`bind_textures`](../../port/sdk/d3d/d3d11_backend.cpp#L2233) looks up which textures each shader really needs, and tells the shader in which order to read the colors.

Soft shadows, shading in corners, sharpening, smoothed edges and traced reflections do nothing here. The port also keeps no file with finished graphics programs here. It relies on the driver's own store and on its saved list of what was needed before.

### Memory and copies with Direct3D 11

Part of [`upload_blocks`](../../port/sdk/d3d/d3d11_backend.cpp#L2186).

The shared renderer expects to write into memory that the card can read directly. Direct3D 11 does not offer that. So each such piece exists twice: a copy in normal memory that the renderer writes, and a copy on the card. Just before a draw, the parts it needs are sent over.

[`upload_blocks`](../../port/sdk/d3d/d3d11_backend.cpp#L2186) skips values that are the same as the ones already on the card. That matters, because most draws repeat a large part of what the draw before them used.

Results that the card has written are fetched back only when someone asks for them. Copies that change the size or the kind of picture are drawn, as with Direct3D 12.

### Showing the picture with Direct3D 11

Part of [`swapchain_create`](../../port/sdk/d3d/d3d11_backend.cpp#L3715).

This works as with Direct3D 12, with the same black bars. On older versions of Windows the modern way of showing pictures does not exist. The file then tries an older way, and after that the oldest one, in which Windows copies each picture to the desktop. The log says which one is used.

To keep the delay between a button press and the picture short, it can wait until the card has finished the last picture before it starts the next one. It does this only with vertical sync on, and only if the renderer asks for it.
