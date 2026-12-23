# Reviews of the console kit stand-ins

The engine was written against Microsoft's development kit for the console. That kit cannot be shared, so the port has its own set of header files that describe the same functions and records. This page says what each group of headers stands for. The working code behind them is described on the pages for files, online play, sound, controls and drawing.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## The console kit, written again

### One door to everything the console offered

**Understood** · [`xtl.h`](../../port/sdk/xbox-api/include/xtl.h#L2), [`xdk.h`](../../port/sdk/xbox-api/include/xdk.h#L2), [`windef.h`](../../port/sdk/xbox-api/include/windef.h#L2), [`basetsd.h`](../../port/sdk/xbox-api/include/basetsd.h#L2), [`winbase.h`](../../port/sdk/xbox-api/include/winbase.h#L2), [`winerror.h`](../../port/sdk/xbox-api/include/winerror.h#L2)

Engine files that talk to the console ask for `xtl.h`. That is about one file in six. Most of the others name only the smaller headers they need. It brings in the rest: number types, files, threads, clocks, the online functions and, unless a file says it does not want it, drawing. These headers contain no working code of the system. They only say what each function is called, what it takes and what it gives back, and the port's own files then do the work. They were written from scratch, so the game can be built without Microsoft's kit. Only what the game uses is listed. Something missing stops the build, so it cannot go wrong unnoticed. `xdk.h` holds one line: the number of the kit the game was made with, 6132.

### Layouts that must match to the byte

**Understood** · [`winnt.h`](../../port/sdk/xbox-api/include/winnt.h#L2), [`guiddef.h`](../../port/sdk/xbox-api/include/guiddef.h#L2), [`cguid.h`](../../port/sdk/xbox-api/include/cguid.h#L2), [`xobjbase.h`](../../port/sdk/xbox-api/include/xobjbase.h#L2), [`pshpack1.h`](../../port/sdk/xbox-api/include/pshpack1.h#L2), [`pshpack2.h`](../../port/sdk/xbox-api/include/pshpack2.h#L2), [`pshpack4.h`](../../port/sdk/xbox-api/include/pshpack4.h#L2), [`pshpack8.h`](../../port/sdk/xbox-api/include/pshpack8.h#L2), [`poppack.h`](../../port/sdk/xbox-api/include/poppack.h#L2)

Many records are shared between the engine and the system, such as a 64-bit number split into two halves, or the state of the processor at a crash. Their order in memory has to be the one the engine expects. `winnt.h` therefore keeps the console's order, with the high half first where the console had it so. The small `pshpack` files change how tightly the next records are packed, and `poppack.h` sets it back. The others describe unique identifiers and the few shared interfaces that sound and video use.

### Users, storage, achievements and the Xbox menu

**Understood** · [`xbox.h`](../../port/sdk/xbox-api/include/xbox.h#L2), [`xam.h`](../../port/sdk/xbox-api/include/xam.h#L2), [`xconfig.h`](../../port/sdk/xbox-api/include/xconfig.h#L2), [`xinputdefs.h`](../../port/sdk/xbox-api/include/xinputdefs.h#L2), [`xcompress.h`](../../port/sdk/xbox-api/include/xcompress.h#L2)

Describes what the console did for a game outside the game itself: who is signed in, where saves go, statistics, the Xbox menu, notices that something changed, the language, and the state of a controller. On PC all of it is answered by the port's own files. The engine asks the same questions as on the console and does not know that something else replies.

### Network and Xbox Live

**Understood** · [`winsockx.h`](../../port/sdk/xbox-api/include/winsockx.h#L2), [`xonline.h`](../../port/sdk/xbox-api/include/xonline.h#L2)

Describes sending and receiving over a network, the console's own secure addresses, line quality measurements, friends, invites and sessions. The console's network functions have their own names, such as `XSocketCreate`. The header renames them to the usual short ones. How they really work on PC is in the online part of the port.

## Drawing, sound and voice

### The console's way of drawing

**Understood** · [`d3d9.h`](../../port/sdk/xbox-api/include/d3d9.h#L2), [`d3d9types.h`](../../port/sdk/xbox-api/include/d3d9types.h#L2), [`d3d9gpu.h`](../../port/sdk/xbox-api/include/d3d9gpu.h#L2), [`d3d9caps.h`](../../port/sdk/xbox-api/include/d3d9caps.h#L2), [`d3d9xps.h`](../../port/sdk/xbox-api/include/d3d9xps.h#L2), [`xgraphics.h`](../../port/sdk/xbox-api/include/xgraphics.h#L2), [`pix.h`](../../port/sdk/xbox-api/include/pix.h#L2)

The engine speaks to the console's graphics chip in detail: it fills in the chip's own registers and knows about its 10 MB of fast picture memory. These headers keep those layouts, down to single bits, because the engine writes into them directly. Some settings are written straight into the device's own memory by code in the header, without any call. The port's graphics files later read that memory to find out what was asked. `pix.h` holds markers for a measuring program and does nothing here.

### Picture files, matrices and unused drawing helpers

**Understood** · [`d3dx9.h`](../../port/sdk/xbox-api/include/d3dx9.h#L2), [`d3dx9core.h`](../../port/sdk/xbox-api/include/d3dx9core.h#L2), [`d3dx9math.h`](../../port/sdk/xbox-api/include/d3dx9math.h#L2), [`d3dx9math.inl`](../../port/sdk/xbox-api/include/d3dx9math.inl#L2), [`d3dx9tex.h`](../../port/sdk/xbox-api/include/d3dx9tex.h#L2), [`d3dx9anim.h`](../../port/sdk/xbox-api/include/d3dx9anim.h#L2), [`d3dx9effect.h`](../../port/sdk/xbox-api/include/d3dx9effect.h#L2), [`d3dx9mesh.h`](../../port/sdk/xbox-api/include/d3dx9mesh.h#L2), [`d3dx9shader.h`](../../port/sdk/xbox-api/include/d3dx9shader.h#L2), [`d3dx9shape.h`](../../port/sdk/xbox-api/include/d3dx9shape.h#L2), [`d3dx9xof.h`](../../port/sdk/xbox-api/include/d3dx9xof.h#L2), [`d3d9fftypes.h`](../../port/sdk/xbox-api/include/d3d9fftypes.h#L2), [`dxfile.h`](../../port/sdk/xbox-api/include/dxfile.h#L2)

The helper library beside the drawing functions. The game uses it to load and save picture files and for a little arithmetic with directions and matrices. The headers for animation, effects, meshes, shaders, shapes and model files are nearly empty. They exist because other files name them, and nothing in them is used.

### Sound and voice

**Understood** · [`xaudio.h`](../../port/sdk/xbox-api/include/xaudio.h#L2), [`xauddefs.h`](../../port/sdk/xbox-api/include/xauddefs.h#L2), [`xaudfx.h`](../../port/sdk/xbox-api/include/xaudfx.h#L2), [`x3daudio.h`](../../port/sdk/xbox-api/include/x3daudio.h#L2), [`xhv.h`](../../port/sdk/xbox-api/include/xhv.h#L7)

Describes the console's sound engine, the parts a sound effect is made of, the arithmetic for placing a sound around the listener, and the voice chat engine. For voice chat and sound effects the order of the functions is kept exactly, because they are called by position and not by name. The functions of a playing sound are called by name.

## Arithmetic

### Vector arithmetic with the console's own rounding

**Understood** · [`vectorintrinsics.h`](../../port/sdk/xbox-api/include/vectorintrinsics.h#L2), [`ppcintrinsics.h`](../../port/sdk/xbox-api/include/ppcintrinsics.h#L2), [`xboxmath.h`](../../port/sdk/xbox-api/include/xboxmath.h#L2), [`xmvector.inl`](../../port/sdk/xbox-api/include/xmvector.inl#L2), [`xmmatrix.inl`](../../port/sdk/xbox-api/include/xmmatrix.inl#L2), [`xmconvert.inl`](../../port/sdk/xbox-api/include/xmconvert.inl#L2), [`xmmisc.inl`](../../port/sdk/xbox-api/include/xmmisc.inl#L2), [`intrin.h`](../../port/sdk/xbox-api/include/intrin.h#L2)

The console's processor could work on four numbers at once, with its own instructions. The headers name those instructions and build the vector and matrix functions from them, in the same order of steps as the original. The order matters: every step rounds, and a saved film only plays back correctly if the same sums give the same last digit. `intrin.h` lists small operations the compiler can build in directly. Some are safe for several threads to do on one number. Others swap bytes, turn bits or copy memory. `xmmisc.inl` exists only because it is asked for; the game uses nothing from it.

## The C and C++ library

### Text, numbers, time and memory in C

**Understood** · [`crtdefs.h`](../../port/sdk/xbox-api/include/crtdefs.h#L2), [`vadefs.h`](../../port/sdk/xbox-api/include/vadefs.h#L2), [`stdarg.h`](../../port/sdk/xbox-api/include/stdarg.h#L2), [`stddef.h`](../../port/sdk/xbox-api/include/stddef.h#L2), [`limits.h`](../../port/sdk/xbox-api/include/limits.h#L2), [`float.h`](../../port/sdk/xbox-api/include/float.h#L2), [`math.h`](../../port/sdk/xbox-api/include/math.h#L2), [`ctype.h`](../../port/sdk/xbox-api/include/ctype.h#L2), [`wctype.h`](../../port/sdk/xbox-api/include/wctype.h#L2), [`port_crt_wctype.h`](../../port/sdk/xbox-api/include/port_crt_wctype.h#L2), [`stdio.h`](../../port/sdk/xbox-api/include/stdio.h#L2), [`port_crt_wstdio.h`](../../port/sdk/xbox-api/include/port_crt_wstdio.h#L2), [`swprintf.inl`](../../port/sdk/xbox-api/include/swprintf.inl#L2), [`stdlib.h`](../../port/sdk/xbox-api/include/stdlib.h#L2), [`malloc.h`](../../port/sdk/xbox-api/include/malloc.h#L2), [`string.h`](../../port/sdk/xbox-api/include/string.h#L2), [`port_crt_wstring.h`](../../port/sdk/xbox-api/include/port_crt_wstring.h#L2), [`wchar.h`](../../port/sdk/xbox-api/include/wchar.h#L2), [`port_crt_wtime.h`](../../port/sdk/xbox-api/include/port_crt_wtime.h#L2), [`time.h`](../../port/sdk/xbox-api/include/time.h#L2), [`time.inl`](../../port/sdk/xbox-api/include/time.inl#L2), [`wtime.inl`](../../port/sdk/xbox-api/include/wtime.inl#L2)

The basic toolbox of the C language: text, printing into text, number limits, mathematics, dates and memory. It follows the console's version, with two-byte letters, 64-bit dates and its extra "safe" text functions. The console only had the mathematics functions for large numbers with a fraction. The versions for smaller ones call those and round the result, and the header keeps it that way so that sums come out the same. In 64-bit builds a second header replaces four of them (absolute value, square root, rounding down and rounding up) with direct versions that are written to give the same result. The files that start with `port_crt` are shared pieces, used by several of the others.

### Leaving a function early, and what a finished game leaves out

**Understood** · [`setjmp.h`](../../port/sdk/xbox-api/include/setjmp.h#L2), [`excpt.h`](../../port/sdk/xbox-api/include/excpt.h#L2), [`crtassem.h`](../../port/sdk/xbox-api/include/crtassem.h#L2), [`crtdbg.h`](../../port/sdk/xbox-api/include/crtdbg.h#L2), [`crtwrn.h`](../../port/sdk/xbox-api/include/crtwrn.h#L2), [`sal.h`](../../port/sdk/xbox-api/include/sal.h#L2), [`use_ansi.h`](../../port/sdk/xbox-api/include/use_ansi.h#L2)

`setjmp.h` describes a way to jump out of deep work, which the console's picture library used. Nothing calls it now. Its record keeps the console's size, because one of that library's records contains it. That library is still compiled, but it is left out of the finished game. `crtdbg.h` holds checks for developers, and all of them do nothing in a finished game. The others are nearly empty, or only name a library for the last step of the build.

### Strings, pairs and errors in C++

**Understood** · [`climits`](../../port/sdk/xbox-api/include/climits#L2), [`cstddef`](../../port/sdk/xbox-api/include/cstddef#L2), [`cstdio`](../../port/sdk/xbox-api/include/cstdio#L2), [`cstdlib`](../../port/sdk/xbox-api/include/cstdlib#L2), [`cstring`](../../port/sdk/xbox-api/include/cstring#L2), [`cwchar`](../../port/sdk/xbox-api/include/cwchar#L2), [`exception`](../../port/sdk/xbox-api/include/exception#L12), [`iosfwd`](../../port/sdk/xbox-api/include/iosfwd#L2), [`new`](../../port/sdk/xbox-api/include/new#L9), [`new.h`](../../port/sdk/xbox-api/include/new.h#L2), [`stdexcept`](../../port/sdk/xbox-api/include/stdexcept#L2), [`utility`](../../port/sdk/xbox-api/include/utility#L2), [`xmemory`](../../port/sdk/xbox-api/include/xmemory#L2), [`xstddef`](../../port/sdk/xbox-api/include/xstddef#L2), [`xstring`](../../port/sdk/xbox-api/include/xstring#L2), [`xutility`](../../port/sdk/xbox-api/include/xutility#L41), [`yvals.h`](../../port/sdk/xbox-api/include/yvals.h#L2)

The small part of the C++ library that the game uses, mostly text that can grow, pairs of values, and asking for memory. A short text, up to 15 ordinary letters, is kept inside the record itself. Only a longer one asks for memory. The library is set to work without exceptions: when something is wrong it calls a handler. `new` holds the ways to ask for memory. The files whose names start with `c` only repeat the C headers.

### Finding headers whose names differ only in capital letters

**Understood** · [`ppcintrinsics.h`](../../port/sdk/xdk-compat/include/xbox/PPCIntrinsics.h#L1), [`vectorintrinsics.h`](../../port/sdk/xdk-compat/include/xbox/VectorIntrinsics.h#L1), [`xmadecoder.h`](../../port/sdk/xdk-compat/include/xbox/XMADecoder.h#L1), [`xobjbase.h`](../../port/sdk/xdk-compat/include/xbox/XObjBase.h#L1), [`xrnerrors.h`](../../port/sdk/xdk-compat/include/xbox/XrnErrors.h#L1), [`PORT_XDK_CRT_INTRIN_H`](../../port/sdk/xdk-compat/Source/crt/intrin.h#L7)

Some of the kit's headers name each other with capitals, and on Linux `XObjBase.h` and `xobjbase.h` are two different names. Each of these small files has the spelling with capitals and passes on to the real one. The Windows build does not need them and leaves them out, except the one for processor operations. Two of the real ones, for packed sound and for network errors, are not in the port's own set, and no file asks for them now. The file for processor operations also renames two functions while the real header is read, because the compiler already has functions with those names.
