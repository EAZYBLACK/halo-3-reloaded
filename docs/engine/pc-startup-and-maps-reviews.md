# Reviews of the start-up and map conversion files

How the port starts, what happens when it crashes, what stands in for the C library and the console's processor, and how the console's map files are turned into PC form.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Starting and closing the game

### The first steps when the game starts

**Understood** · [`port_entry`](../../port/sdk/runtime/entry_windows.c#L62), [`port_early_initialize`](../../port/sdk/runtime/entry_linux.c#L47), [`port_game_thread`](../../port/sdk/runtime/entry_macos.c#L64)

A few things must be ready before any of the original code runs. First the crash handler is put in place, so that even a very early crash is reported. Then the settings are read and the diagnostics recorder starts. After that the game's own start-up objects are created, and at last its main function is called. When the game ends normally, the recorder is closed, unsaved achievements are written, and controllers stop vibrating.

Windows needs its own list of start-up steps, because the port does that work itself there. It also asks laptops with two graphics chips to use the stronger one. On macOS the system wants the window to live on the first thread, so the game runs on a second one with a 512 MB stack. On Macs with an Apple chip, the console's address range is reserved right after the crash handler, before the settings are read. If that fails, the game stops at once.

### Finding the settings folder and the screen on each system

**Understood** · [`port_display_mode`](../../port/sdk/runtime/config_host.h#L24), [`port_config_host_config_directory`](../../port/sdk/runtime/config_windows.c#L47), [`port_config_host_config_directory`](../../port/sdk/runtime/config_linux.c#L19), [`port_config_host_config_directory`](../../port/sdk/runtime/config_macos.c#L20)

The settings code is the same everywhere, but it has to ask each system a few questions. Where do a user's settings belong? Does a file exist? Which size and refresh rate does the screen have?

On Windows the folder is `Halo3` in the user's application data. On Linux it is `halo3` in the user's configuration folder, normally `~/.config`. On macOS it is `halo3` in Application Support. Linux and macOS follow the `XDG_CONFIG_HOME` variable when it is set.

For the screen, Windows and macOS report the current size of the main display and the highest refresh rate it offers at that size. The first start uses this to pick fitting defaults. Linux does the same in a file of its own, `display_linux.c`, because it has to ask several display systems.

### Saving what is still in memory before closing

**Understood** · [`port_exit_flush`](../../port/sdk/runtime/exit_flush.c#L20)

Achievements can still be in memory when the player quits. This part makes sure they are written once before the program ends. If two parts of the program try to close it at the same time, the second waits for the first, but never longer than five seconds.

Closing the window during play is only noted at first. The game's main thread picks the request up between two frames and shuts down in a safe order. Before the main loop has started, the request is turned down and the caller has to end the program itself. After a crash this saving step does not run, because the memory can no longer be trusted.

### Shared rules for calls between game code and system code

**Understood** · [`PORT_MS_ABI`](../../port/sdk/runtime/port_abi.h#L7), [`port_poisoned_datum`](../../port/sdk/runtime/port_runtime.h#L32)

The original game is always compiled by Microsoft's rules for how one function calls another. On Linux and macOS, the rest of the port follows that system's own rules. Without a marker, values would arrive in the wrong places. The first file defines that marker, and every function that is called across the border carries it. It also has the small "wait a moment" hint for loops that wait for another thread.

The second file lists the basic services all systems offer: ending the program, writing an error line, protecting memory, and reporting missing pieces.

## When something goes wrong

### Reporting a crash with the place where it happened

**Understood** · [`port_crash_handler`](../../port/sdk/runtime/crash_windows.c#L249), [`port_crash_handler`](../../port/sdk/runtime/crash_linux.c#L115), [`port_crash_handler`](../../port/sdk/runtime/crash_macos.c#L79)

When the game touches bad memory or runs a broken instruction, the system calls this code. It writes the kind of fault, the place in the program, and up to 24 steps of the path that led there. It passes the main numbers to the [`port_diag_fault`](../../port/sdk/runtime/diagnostics.c#L694) recorder and ends the program with code 6. It does not try to carry on.

A crash handler must be careful, because the memory it looks at may be damaged too. It checks that memory can be read before it follows it. Windows and Linux also search the stack for likely callers, which helps when the normal path is broken. macOS prints only the first 16 values.

Developers have two extra tools. Setting `PORT_WATCHDOG` to a number of seconds prints where the main thread is at that time, five times in a row, and then ends the game with code 8. It is used to find out why a game hangs. On macOS the first thread belongs to the window, not to the game, so the samples say less there. On Windows, developer builds can also watch up to four memory addresses and report who changes them.

### Stopping when a missing piece of the game is reached

**Understood** · [`port_stub_called`](../../port/sdk/runtime/stub_report.c#L40)

While the port was being built, not every function and table of the original existed yet. The build tools fill each gap with a small stand-in that calls this code. It prints the name of what is missing and stops with code 3. That is better than going on with a wrong result.

Missing data works in a similar way. Its memory is locked, so the first touch causes a fault, and the crash handler asks here whether it knows the address. With `PORT_STUB_CONTINUE` set, most gaps are reported once and then skipped, so a single run can list many of them. What the game does after a skipped gap means nothing.

### Two errors the original code can only report

**Understood** · [`_purecall`](../../port/sdk/runtime/crt_purecall.c#L19), [`_Throw`](../../port/sdk/runtime/stl_throw.cpp#L13)

The first file handles a call to a function that a class has promised but not filled in. The game can install its own reporter for this, and it is asked first. Then the program ends with code 6.

The second file handles errors from the standard C++ library, such as a text that is too long. The game was built without a way to catch such errors. So the message is printed and the program ends with code 3.

### The recorder behind the diagnostics setting

**Understood** · [`port_diag_event`](../../port/sdk/runtime/diagnostics.c#L302), [`pd_page`](../../port/sdk/runtime/diagnostics.h#L44)

This is a small flight recorder. Many parts of the game report events to it: a slow frame, a lost connection, a map load, a shot. An event is only a time, a code and four numbers. No text is stored. The recorder has a fixed size of about 370 KB. It holds the latest 708 events, roughly 10,600 older ones, and totals for the whole session. Events that repeat quickly are thinned out, but still counted.

A serious event, such as a hang or a graphics error, also saves a clip: 80 events before it and up to 47 after. A more serious event may replace a clip that has not been sent. If neither the game nor the picture moves for 15 seconds, that is noted as a possible hang.

The memory is backed by a file, so the last events survive a crash. The next start finds that file and knows whether the game ended normally.

### When diagnostics are kept, sent or deleted

Part of [`port_diag_boot`](../../port/sdk/runtime/diagnostics.c#L589), [`port_diag_prepare`](../../port/sdk/runtime/diagnostics.c#L721), [`port_diag_revoke`](../../port/sdk/runtime/diagnostics.c#L686).

The setting has three choices. Off records nothing. Local keeps the recording on this computer. Share also sends it to the project's server. If the player has not chosen, beta versions share and stable versions are off.

When sharing, the first report goes out after about 30 seconds and later ones about every five minutes. A serious event is sent sooner. Reports that could not be sent before the game closed wait for the next start, at most four of them. Each start gets a new random number, not one that belongs to the player or the computer.

Changing the setting stops the recording at once and deletes the waiting reports. The new choice takes effect at the next start. Only one running copy of the game can use the recorder.

## Stand-ins for the system's C library

### Basic C functions the game expects, per system

**Understood** · [`port_run_atexit`](../../port/sdk/runtime/crt_windows.c#L20), [`_controlfp`](../../port/sdk/runtime/crt_linux.c#L103), [`_controlfp`](../../port/sdk/runtime/crt_macos.c#L102)

The game was compiled against Microsoft's C library. Some of its functions do not exist elsewhere, or mean something different.

Windows already has most of them. Only a few low-level parts are added, such as the list of jobs to run at exit, storage that each thread has for itself, and the check that a large stack frame fits.

Linux and macOS need more. A wide letter takes 2 bytes in the game but 4 bytes there, so the functions for wide text are written again. Random numbers follow Microsoft's formula and run from 0 to 32,767, because the game counts on that range. Text copies with a size limit, 64-bit time and Microsoft's error functions are here as well. Requests to change how the processor rounds are accepted and ignored.

### Passing C library calls on to Linux and macOS

**Understood** · [`__ms_qsort`](../../port/sdk/runtime/libc_msabi_linux.c#L60), [`__ms_qsort`](../../port/sdk/runtime/libc_msabi_macos.c#L59)

The game's code hands over values by Microsoft's rules, while the C library on Linux and macOS uses other rules. During the build, most C library names used by the game get the prefix `__ms_`. Text formatting, random numbers and time keep their names and are written again in other files. Each of the renamed functions is a short bridge: it takes the values the Microsoft way and calls the real function. This covers memory, text, files and math.

A few do more than pass the call on. Rounding up and down and square roots are done right here, because they are used very often. Sorting uses the port's own method. Whole-number results are cut to 32 bits, since that is how large a "long" is in the game.

### Sorting in the same order as Windows

**Understood** · [`sort_windows`](../../port/sdk/runtime/sort_windows.h#L24)

Enemies, damage and collisions all use sorted lists, and those lists often hold equal entries. Which of two equal entries comes first is not fixed by any rule, and every C library does it differently. That is normally harmless. In lockstep co-op it is not, because every computer works out the whole game by itself and all must agree.

This file copies the steps of the Windows library: the same comparisons and the same swaps, with a different method for lists of 8 or fewer. Linux and macOS use it for all sorting in the game, so players on different systems stay in step.

### Turning numbers into text the Microsoft way

**Understood** · [`port_ms_vformat`](../../port/sdk/runtime/ms_printf_linux.c#L201), [`port_ms_vformat`](../../port/sdk/runtime/ms_printf_macos.c#L201)

Programs build text from patterns, for example "score: %d". Microsoft's pattern language has its own signs for 64-bit numbers and for wide text, and it writes at least three digits after the "e" of very large or small numbers. The Linux and macOS versions would misread some of the game's patterns.

So the port has its own engine for both narrow and wide text. All of the game's formatting functions use it. Only the digits of decimal numbers come from the system's library. When a text does not fit, each function cuts it or empties it as Microsoft's version would. The two files are the same but for a few lines.

### Dividing 64-bit numbers on 32-bit builds

**Understood** · [`port_udivmod`](../../port/sdk/runtime/crt_divide.c#L20)

A 32-bit processor cannot divide 64-bit numbers with one instruction. The compiler then calls helper functions with fixed names, and this file supplies them. They work through the number one bit at a time. A division by zero ends the program with code 4. The normal 64-bit builds divide directly and do not need these helpers.

### Packing and unpacking compressed data

**Understood** · [`z_inflate`](../../port/sdk/runtime/zlib_shim.cpp#L621), [`PORT_ZLIB_HEAP_H`](../../port/sdk/runtime/zlib_heap.h#L1)

The game expects the well-known zlib library for compressed data. The port has its own small version with the same function names. The game's own packed data uses it, and so do PNG pictures, the port's shader pack and files from the community archive.

Unpacking works in small steps, so data may arrive in pieces. The check value at the end is compared, and damaged data gives an error. Packing is kept plain. It works in blocks of 16 KB, uses only the fixed code table, and stores a block unpacked if that is smaller. The result can be read by any zlib, but it is somewhat larger than the original library would make it. The second file supplies the memory functions.

### Linux functions that macOS does not have

**Understood** · [`port_mmap_compat`](../../port/sdk/runtime/macos_compat.h#L40)

Linux and macOS are close relatives, and the port shares much code between them. Some Linux calls do not exist on a Mac, though. This file gives them a Mac version under the same name. Examples are reserving memory at an exact address without replacing something else, memory that is shared but has no file, putting a thread to sleep until a value changes, and random numbers from the system. A few flags with no Mac equivalent become zero, so they do nothing.

## Reaching the graphics driver

### Opening the Vulkan driver

**Understood** · [`port_vk_load_library`](../../port/sdk/runtime/vulkan_host_windows.c#L11), [`port_vk_load_library`](../../port/sdk/runtime/vulkan_host_linux.c#L8), [`port_vk_load_library`](../../port/sdk/runtime/vulkan_host_macos.c#L7)

Vulkan is a common way for programs to talk to the graphics card. The game does not demand it at start-up. It opens the library while running, so a computer without it can still show a message or use another renderer.

Windows opens `vulkan-1.dll` and Linux opens `libvulkan.so.1`. macOS has no Vulkan of its own. There the port uses MoltenVK, which passes the work on to Apple's Metal. It looks inside the app first, then in the usual Homebrew folders, then wherever the system searches.

### Extra threads for the renderer

**Understood** · [`port_gpu_thread_start`](../../port/sdk/runtime/gpu_host_windows.c#L73), [`port_gpu_thread_start`](../../port/sdk/runtime/gpu_host_linux.c#L63), [`port_gpu_thread_start`](../../port/sdk/runtime/gpu_host_macos.c#L68)

The renderer does some work on extra threads: preparing shaders ahead of time, recording drawing commands, and making reflection pictures. These files start and stop such threads on each system, let them wait for each other, and count the processor cores. A thread can also be given low priority, so that it does not take time from the game.

There are small differences. Linux and macOS can measure how much processor time a thread used. Windows measures this too coarsely for a single frame, so it answers "unknown". macOS has an extra wait with a time limit, so campaign network work can go on while the renderer is busy.

## Header files that sit in front of the console's

### Faster small math, memory and text calls

**Understood** · [`port_math_floorf`](../../port/sdk/include/math.h#L47), [`port_crt_memcpy`](../../port/sdk/include/string.h#L19), [`offsetof`](../../port/sdk/include/stddef.h#L6)

The game calls tiny functions such as "round down" or "copy 16 bytes" a huge number of times. In 64-bit builds these files let the compiler put the few instructions needed right in place, instead of making a call. On Linux and macOS a call costs even more, because it crosses between two sets of calling rules.

Each file has the same name as one in the console's kit and is found first. It loads the original and then adds its own versions. The results are meant to be the same. The third file is a fix: the kit's way of asking where a field sits inside a structure gives a wrong answer for some classes with today's compiler, so the compiler's own answer is used.

### The console processor's special instructions in place

**Understood** · [`port_ppc_emit`](../../port/sdk/include/ppcintrinsics.h#L16), [`port_vmx_load16`](../../port/sdk/include/vectorintrinsics.h#L20)

The original code uses instructions that only the console's processor has. The vector ones work on four numbers at once and are used for movement, physics and drawing. In 64-bit builds these files turn them into matching PC instructions without a function call. Macs with an Apple chip get their own versions.

Three things differ from the console. Loading four numbers from an uneven address works here, while the console rounded the address down. Quick estimates of "one divided by x" are worked out more exactly than on the console. And instructions that keep memory in order between processor cores are replaced by lighter ones that suit PC processors. On Apple chips one of them, `__lwsync`, only holds back the compiler and not the processor.

### Two fixes added to every game file

**Understood** · [`PORT_GAME_COMPAT_H`](../../port/sdk/include/port_game_compat.h#L3), [`PORT_SEH_H`](../../port/sdk/include/port_seh.h#L4)

The compiler reads these small files before each file of the original game.

The first one turns off a promise in the old code. In some places the original says "this can never happen", and a modern compiler removes the check. In rare moments it does happen, for example in a character's movement during a Scarab fight. The game would then jump to a random place. With the promise gone, it carries on normally.

The second is for Linux and macOS only. The original wraps a few risky steps in Windows-style error catching, which does not exist there. The steps still run, but the code that would catch an error never does.

### Console addresses on Macs with an Apple chip

**Understood** · [`port_xbox_pointer`](../../port/sdk/include/port_xbox_address.h#L20)

The game's data holds 32-bit addresses, because the console had little memory. A Mac with an Apple chip does not let a program use the low addresses they point to. So the port reserves a large area elsewhere and treats a console address as a position inside it.

This file turns one into the other. Empty addresses and other small values are left as they are. Code for tags, pointers and graphics data uses it. On other systems the low addresses can be used directly, so nothing has to be changed.

## Header files for menus and settings

### Placing the menus on wide and split screens

**Understood** · [`port_cui_canvas`](../../port/sdk/include/port_cui_canvas.h#L11)

The console drew its menus for a fixed screen shape. A PC window can have any shape. This file works out how large the menu area should be and where it sits in the window, so that text and pictures keep their proportions and stay centered.

When the window is wider than the menu area, empty strips remain on the left and right. Panels that wait outside the picture before they slide in would be visible there. So drawing is cut off at the edge of the menu area. Backgrounds that are meant to fill the whole window are left out of this. The game's code for menu pictures and for menu text both use this file, so they are cut at the same place.

### What the menus may ask the settings

**Understood** · [`port_settings_row`](../../port/sdk/include/port_start_menu_settings.h#L39), [`port_context_setting`](../../port/sdk/include/port_context_settings.h#L5), [`PORT_DISPLAY_CATEGORY`](../../port/sdk/include/port_display_settings.h#L5), [`port_binding_edit`](../../port/sdk/include/port_binding_edit.h#L5), [`e_port_hd_font_family`](../../port/sdk/include/port_hd_font_family.h#L4)

The original menus and the port's settings are separate worlds. These short files are the agreement between them. A menu can ask for the rows of a category, with a name, a hint and up to 12 values for each, and can change one. Another file offers a few settings that belong on other pages, such as aiming and vibration. Brightness and subtitles look like port settings, but they are kept in the game's own preferences file.

Changing a key happens in two steps. The first shows what would change, for instance that another action would lose its key. The second carries it out, and refuses if something has changed in between. The last file names the two sharper fonts. The work itself is done in [`port_settings_plan_binding`](../../port/sdk/runtime/start_menu_settings.c#L806).

### Start Menu pages for the community file archive

**Understood** · [`c_blam_menu`](../../port/sdk/include/port_blam_menu.inl#L111), [`port_blam_is_pane`](../../port/sdk/include/port_blam_menu.h#L5)

These pages let a player browse files that others have shared on the Blam Network, a community archive. There are six entries: all files, maps, game types, films and clips, screenshots, and search. They are built from page layouts that the original game already has, so they look at home.

Results appear in a grid of up to 12 files per page. X and Y or the page tiles move to other pages. Screenshots show small pictures. Choosing a file opens a page with its details and two actions: download and install it, or open it on the website. If a page cannot be loaded, the grid offers to try again. These files only draw the pages and react to buttons. The downloading is done by the online code.

### A font library from outside the project

**Understood** · [`stbtt_InitFont`](../../port/sdk/runtime/stb_truetype.h#L4952)

This is stb_truetype, a public domain library that reads font files and turns letters into pictures. It was not written for this project. Only [`port_hd_font_render`](../../port/sdk/runtime/hd_font.c#L154) and the code around it use it, to draw the sharper fonts that come with the port.

## The console processor's math

### Vector instructions as ordinary functions

**Understood** · [`__vperm`](../../port/sdk/vmx/vmx128.cpp#L886), [`port_vmx_reg_bank`](../../port/sdk/vmx/ppc_intrinsics.c#L123)

The first file holds the console's vector instructions as normal functions: adding, comparing, rounding, and mixing the bytes of two values. It also packs and unpacks colors, directions and half-size numbers in the formats of the console's graphics chip. In 64-bit builds most of these pass the work to the in-place versions in [`port_vmx_load16`](../../port/sdk/include/vectorintrinsics.h#L20).

The 32-bit versions copy two habits of the console: tiny numbers become zero, and "multiply, then add" rounds only once. The 64-bit versions do neither, so the last digit of a result can differ between the two builds.

The second file covers the other special instructions. Hints about the console's memory cache do nothing here. The physics code uses 128 vector registers by number, so each thread gets a bank of that size in memory. An instruction it does not know ends the program with code 5.

### Sine and cosine that give the console kit's answers

**Understood** · [`XMVectorSinCos`](../../port/sdk/vmx/xboxmath.cpp#L32)

The game works out four sines and cosines at a time to build rotations. This function does it with the same steps and the same constants as the console's development kit. First the angle is brought into one full turn, then twelve terms are added up for each result. In the 64-bit builds the last digit can still differ from the console, but every copy of this sum in the port gives the same answer.

The PC has its own sine function, but its last digits can differ. A saved film does not store every movement. It plays the match again from the recorded input. A tiny difference would grow until the film shows something else, so the original method has to stay.

## Turning the console's map files into PC form

### Changing the number order of a map when it loads

**Understood** · [`port_cache_swap_tags`](../../port/data/cache_swap.cpp#L1351), [`s_port_cache_swap_stats`](../../port/data/cache_swap.h#L20), [`e_tag_swap_op_kind`](../../port/data/cache_swap_internal.h#L18), [`k_tag_swap_ops`](../../port/data/cache_swap_tables.inc#L2)

The console stores the large part of a number first, a PC stores the small part first. A map file read as it is would give nonsense. The game's description of every weapon, creature and level is held in thousands of small structures called tags. After a map is read, this part walks through all of them and turns each number around.

It cannot just reverse everything. Text and plain bytes must stay as they are, and a 2-byte number is turned differently from a 4-byte one. A large generated table says, for each kind of structure, what every field is. Starting from the list of tags, the code follows each link to further data, up to 64 levels deep. A map of bits remembers what is already done, because turning a number twice would undo the work.

If the main lists of the map are damaged, or memory runs out, the map does not load. A single link that points outside the map is skipped. Programs for the console's graphics chip are left in the console's order, because the code that translates them expects that.

### Map data that two kinds of structures share

Part of [`privatize_shared_block`](../../port/data/cache_swap.cpp#L639).

The tool that built the console's maps saved space. When two lists held exactly the same bytes, it stored them once, even if the two had nothing to do with each other. On the console that was fine. On a PC the same bytes may have to be turned in two different ways.

The first use is turned in place. When another use needs a different way, it gets its own copy, made from an untouched picture of the original data, and its link is changed to that copy. In 64-bit builds these copies are kept in blocks of 1 MB near the map's own memory. They are freed together with the map. If no memory is left for a copy, the map does not load.

### Reading the front page of a map file

Part of [`port_cache_swap_header`](../../port/data/cache_swap.cpp#L1292).

Every map file starts with a header of 0x3000 bytes, which is 12 KB. It says how large the parts are, where they start and what the map is called. The game reads it before anything else, for example to list the maps. This function turns the numbers in it, the short checksums included, and leaves names, the long digests and the signature alone. Calling it twice gives the original back. The game calls it through a small header, `cache_file_byte_swap.h`. [`port_map_swap_after_read`](../../port/sdk/kernel/map_swap.c#L64) can do the same for plain file reads, but it is switched off by default and only meant for tests.

### Converting models, animations and other large data as it streams in

**Understood** · [`port_resource_swap_page`](../../port/data/resource_swap.cpp#L903), [`s_port_resource_zone_view`](../../port/data/resource_swap.h#L51)

A map is too big to keep in memory at once. Models, animations, collision shapes and pictures are stored in pages and read when they are needed. When a map loads, this part makes a list of what each page holds. When a page arrives and has been unpacked and checked, its contents are converted once, just before the game uses them. Picture data and sound are left alone here.

Animations are packed tightly, so they are checked fully before anything is changed. If one is damaged, the page is refused. For other kinds of data a bad part is skipped and the rest of the page is still used.

### Pages that stay in memory from one map to the next

Part of [`port_resource_begin_map`](../../port/data/resource_swap.cpp#L1005), [`page_content_hash`](../../port/data/resource_swap.cpp#L952).

The game keeps some pages when it changes map, to avoid reading them again. Those pages are already converted, and converting them again would break them. So the port keeps a record of each converted page: a check number of its contents and one of its layout.

If the new map uses the page in the same way, nothing needs to be done. If it would read the same bytes as a different kind of data, the page is thrown away and read again. Only the current map and the one before it are remembered. Setting `HALO3_TRACE_PAGES` to 1 prints what happens to each page.

### Converting the points of 3D models

**Understood** · [`port_geometry_swap_vertices`](../../port/data/geometry_swap.cpp#L174), [`PORT_GEOMETRY_VERTEX_BUFFER_DECLARATION_COUNT`](../../port/data/geometry_swap.h#L45)

A model is a long list of points. Each has a position, a direction and other values, packed in one of 23 layouts (the list has 30 numbers, 7 of them unused). On the console the graphics chip turned the numbers around while reading. A PC graphics card does not, so it is done beforehand.

For each layout a table lists the parts of a point and whether they are turned 2 or 4 bytes at a time. Before starting, the code checks that the layout is known and that the sizes fit. If not, it changes nothing and says so. The lists that say which points form a triangle are converted here too. The renderer also uses this code for points that the game makes while running.

### Turning console textures into PC textures

**Understood** · [`xenos_texture_convert`](../../port/data/texture_convert.cpp#L959), [`s_xenos_texture_desc`](../../port/data/texture_convert.h#L146)

The console's graphics chip kept pictures in a special order. Small squares of 32 by 32 blocks are mixed in memory, so that neighbors lie close together. A PC graphics card cannot read that. When a texture is first used, this code puts the blocks back in normal order and turns the bytes around. It handles flat pictures, cube maps, stacks of pictures and 3D textures, with up to 16 sizes of each picture. The smallest sizes share one block of memory, and the code knows where each one sits.

Most compressed pictures stay compressed, because PC cards know the same formats. Two kinds exist only on the console and are unpacked to plain pixels. The console also had its own brightness curve. For plain pixels it can be followed exactly. For compressed pictures the closest PC curve is used, which is slightly different. With the newer kind of shader pack, the values are left as they are and the shader applies the curve.

The caller says how large the source is, and the code does not read beyond that. If the data is too short or the format is unknown, the conversion fails and the renderer uses a placeholder. If the sharpest size is not loaded yet, the next smaller one is used.

### Two textures packed into one piece of memory

Part of [`xenos_texture_pair_placement`](../../port/data/texture_convert.cpp#L1331).

The console's order leaves gaps in some textures. The tool that built the maps used this to let two textures share one piece of memory, one in the gaps of the other. This part works out from the two sizes and formats where each of them starts. The renderer then converts each one in the normal way. If two pictures cannot share memory, they are placed one after the other instead. (`halo3_bitmap_interleaved_sources` does the same from a whole piece of map data and checks that a start lies inside it, but nothing in the game calls it.)

### The few C functions the map converters use

**Understood** · [`PORT_DATA_HAVE_LIBC_HEADERS`](../../port/data/data_crt.h#L13)

The Windows version of the port is built without the usual C library headers. This small file writes out the functions that the converters need, such as copying memory, asking for memory and reading a file. On Linux and macOS the normal headers are used.
