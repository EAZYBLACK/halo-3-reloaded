# Reviews of the other bought-in parts

One entry per file for 34 files from libraries that Bungie did not write. [Bought-in parts](library-parts.md) shows what they are for. The physics library has [its own page](physics.md).

**Understood** means the callers, inputs, effects and limits of the described behaviour were traced in the source. It does not mean every function in the file was followed, and nothing here was run. "On PC" and "the port" mark what this port changed; everything else describes the original code as reconstructed here. Values that come from a map file were not examined.

## Playing videos

### The video player: sound choices, volume and pausing

**Understood** · [`BinkPause`](../../tu/binkxenon/binkread.cpp#L240)

The part of the player that the game talks to. It chooses which of the sound tracks to use and to which speakers they go, takes the pictures' memory from the game, and can pause. A pause moves the start time forward, so the video goes on where it stopped and does not jump. No call to the pause was found in the game's own code. The file also reports which frames took longest and decides which video needs new data most: one whose store is less than half full comes first.

### Reading a video from disc

**Understood** · [`BinkFileSetInfo`](../../tu/binkxenon/binkfile.cpp#L33)

Cuts the given memory into blocks of 128 KB for reading ahead, closes the file and switches reading ahead on or off. One function slows reading down on purpose, to imitate a slow disc. On PC the port reads the video itself and never opens this reader.

### Sound of a video

**Understood** · [`SetOnOff`](../../tu/binkxenon/binkxa.cpp#L91)

Puts a video's sound into a ring of memory that the sound system plays round and round. Volume, balance and speakers are set here. Turning the sound off waits until it has really stopped and then fills the ring with silence.

### The video player's helper workers

**Understood** · [`call_callbacks`](../../tu/binkxenon/radcb.cpp#L84)

A worker wakes up at regular times and asks each registered job how urgent it is. The jobs are put in order, and one that is free and near the top is done. Everything else in the file starts, stops and waits for these workers in a safe order.

### Turning numbers back into picture blocks

**Understood** · [`FastIDCT8x8`](../../tu/binkxenon/dct.cpp#L170)

Holds 16 tables that say how coarsely a picture block was stored, and hands a block with one of them to the function that turns it back into 8 by 8 dots, or 16 by 16 when doubled. No caller was found in this source. On PC the port's own decoder does this work.

### Turning numbers back into sound

**Understood** · [`rdft`](../../tu/binkxenon/fft.cpp#L111)

A well-known way to change between a sound wave and the tones it is made of. It breaks a long piece into quarters until the pieces are small. No caller was found in this source. On PC the port's own decoder has its own version.

### Joining two sorted lists

**Understood** · [`simpmergesort`](../../tu/binkxenon/expand.cpp#L5)

Joins two short lists into one. One bit for each step says which list the next value comes from. The video format uses this to store its code tables in little space.

### Memory for the video player

**Understood** · [`radmalloc`](../../tu/binkxenon/radmem.cpp#L32)

Asks the game for memory, or the system if the game has nothing. It keeps the start of every piece at a round address and remembers how to give it back.

### One piece of memory for many things

**Understood** · [`popmalloc`](../../tu/binkxenon/popmal.cpp#L16)

Several requests are written down first, and then one large piece is taken and shared out. Giving back that one piece gives back everything.

### The video player's clock

**Understood** · [`RADTimerRead`](../../tu/binkxenon/wintimer.cpp#L13)

Counts milliseconds from the first time it is asked. It never goes backward.

### Filling memory with one value

**Understood** · [`radmemset16`](../../tu/binkxenon/binkxenon.cpp#L5)

Fills memory with a repeated two-byte value, two at a time.

## Packing and unpacking data

### Packing data

**Understood** · [`compress3`](../../tu/zlibxbox/compress.cpp#L39)

Packs a piece of memory in one go. The game changed the original so that its own memory is used. It packs saved game states and the reports about a match that are sent to the online service.

### Unpacking data

**Understood** · [`uncompress2`](../../tu/zlibxbox/uncompr.cpp#L10)

Unpacks a piece of memory in one go. It reports an error when the packed data is damaged or ends early. The game uses it for a saved game state, whether it comes from disc or from another machine during a join, and for a picture downloaded from the online service.

### Short codes for common values

**Understood** · [`build_tree`](../../tu/zlibxbox/trees.cpp#L229)

The packing idea itself: values that appear often get short codes, rare ones get long codes. This builds the codes, limits their length, and writes them in front of the data so that the reader can build the same ones.

### Reading those codes

**Understood** · [`huft_build`](../../tu/zlibxbox/inftrees.cpp#L29)

Builds the tables that turn codes back into values. Codes that contradict each other are refused.

### Starting to unpack a new piece

**Understood** · [`inflate_blocks_reset`](../../tu/zlibxbox/infblock.cpp#L10)

Gives back what the last piece used and starts again from the beginning.

### Handing over unpacked data

**Understood** · [`inflate_flush`](../../tu/zlibxbox/infutil.cpp#L10)

Copies finished data from the working ring to the caller. If the data goes past the end of the ring, it is copied in two parts.

### A check number for packed data

**Understood** · [`z_adler32`](../../tu/zlibxbox/adler32.cpp#L69)

Adds up all bytes in a way that also depends on their order. A changed byte changes the number, so damage is noticed. It is not a protection against someone who changes data on purpose. The port's own unpacker on PC uses this function.

### The packer's own memory

**Understood** · [`zcalloc`](../../tu/zlibxbox/zutil.cpp#L35)

Takes and returns memory from the system when the caller has brought none. The game always brings its own.

## Saving a picture as a file

### Packing a picture

**Understood** · [`deflate`](../../tu/d3dx9/deflate.cpp#L65)

The picture tools have their own copy of the packer. Ten levels go from quick to thorough. On PC the four files in this section are left out of the finished game, because the port saves pictures with its own code.

### Writing a PNG picture

**Understood** · [`png_write_IHDR`](../../tu/d3dx9/pngwutil.cpp#L569)

Writes the parts of a PNG file: the opening mark, the size and kind of picture, the colours, the packed rows and the end. A kind of colour that is not allowed stops the writing.

### Writing the markers of a JPEG picture

**Understood** · [`write_frame_header`](../../tu/d3dx9/jcmarker.cpp#L331)

A JPEG file is a row of marked parts. This writes the marks for the start, the tables, the size, each pass and the end.

### Choosing how to pack a JPEG

**Understood** · [`jinit_compress_master`](../../tu/d3dx9/jcinit.cpp#L51)

Sets up each stage once before a picture is packed: colour change, shrinking, splitting into tones, and coding. One kind of coding that this version does not know is refused.

## Small pieces of the console's own libraries

### Asking whether something can be seen

**Understood** · [`d3d_device_issue_occlusion_query`](../../tu/d3d9/query.cpp#L7)

Writes the question "can anything of the next shape be seen" straight into the graphics hardware's list. Up to 64 numbered questions can be open, and one that was not waiting before is marked as waiting. On the console, the game uses it so that the hardware can skip something by itself when its test shape was hidden. On PC that skipping does nothing, so the thing is always drawn.

### Telling the hardware the size of a model

**Understood** · [`d3d9_set_vertex_shader_bounds`](../../tu/d3d9/state.cpp#L11)

Models are stored in small numbers that fill a box from end to end. This passes on the size and place of that box so that the points can be stretched back. The one use found is drawing small decorations such as grass.

### One switch at the start of graphics

**Understood** · [`d3d9_set_device_flag`](../../tu/d3d9/initialize.cpp#L9)

Sets a single switch on the graphics device. What it stands for could not be told from the source, and no caller was found.

### Copying part of a packed picture

**Understood** · [`blt_copy_dxt_blocks`](../../tu/xgraphics/cblt.cpp#L22)

Copies packed picture blocks of 4 by 4 dots as they are, without unpacking. It works only if both areas begin and end on whole blocks. No caller was found in this source.

### Which of four points is nearest

**Understood** · [`xenoncompress_find_closest_point`](../../tu/xgraphics/xenoncompress.cpp#L12)

Picks the nearest of four points on a flat surface, as needed when a picture is packed with four choices for each dot. No caller was found in this source.

### Directions for sound in space

**Understood** · [`CrossProduct`](../../tu/x3daudio/vectorthrowaway.cpp#L25)

Four short functions that subtract, measure and combine directions. The console's library uses them to work out where a sound comes from. No caller was found in this source.

### A step in packing speech

**Understood** · [`FindBand4VoicLD`](../../tu/xhv/voicld.cpp#L5)

Works out from the pitch of a voice how many bands of the sound to treat as voice, up to a limit. No caller was found in this source, and on PC the port has its own voice code.

### Notes for the maker's measuring tool

**Understood** · [`pix_set_marker`](../../tu/xapilib/pix.cpp#L18)

Sends a short text of up to 31 letters to a tool that measures speed on a developer's console. Without the tool nothing happens. No caller was found in this source.

### Reading data stored inside the game file

**Understood** · [`XGetModuleSection`](../../tu/xapilib/loader.cpp#L10)

Finds a named piece of data inside the running game. The game reads its secret numbers for checking files this way, and the settings of a sound effect.

### Copying text safely

**Understood** · [`strncpy_s`](../../tu/LIBCMT/strncpy_s.cpp#L24)

Copies text and never writes past the end. If the text does not fit, the result is empty and an error is reported. It is only cut off when the caller asked for that. The use found is building web addresses.

### Writing a text with values safely

**Understood** · [`sprintf_s`](../../tu/LIBCMT/sprintf.cpp#L10)

Fills values into a text and passes on the size of the space, so that it cannot be overrun.
