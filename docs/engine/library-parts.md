# Bought-in parts: video, packing and small tools

The game contains pieces that Bungie did not write: a video player, a packer, picture writers and scraps of the console's own libraries. This page explains what they are for and which of them still run on PC. Look up a single file in [the reviews](library-parts-reviews.md). The largest bought-in part, physics, has [its own page](physics.md).

**Packing** means storing data in less space so that the exact data can be restored.

## The short version

1. Only parts of these libraries are in this source: the pieces that could be rebuilt from the console's program.
2. Where a missing piece is needed on PC, the port has its own replacement in `port/sdk`.
3. Of the 34 files, the ones that matter in play are the video player's sound and timing, and the packing of saved game states.

## What each part is for

| Part | Used for | On PC |
| --- | --- | --- |
| Video player (`binkxenon`) | The videos in menus and between missions | Sound, workers and clock from here; reading and decoding from `port/sdk/bink` |
| Packer (`zlibxbox`) | Saved game states and reports about a match | The two front doors and the check number from here; the rest from `port/sdk/runtime/zlib_shim.cpp` |
| Picture writers (`d3dx9`) | Turning a picture into a PNG or JPEG file | Left out; `port/sdk/d3d` writes the files |
| Graphics scraps (`d3d9`, `xgraphics`) | A few direct orders to the hardware | The visibility question and the model size are used |
| Sound scraps (`x3daudio`, `xhv`) | Directions of sounds, packing of speech | No caller was found |
| System scraps (`xapilib`, `LIBCMT`) | Reading data from the game file, safe text copying | Used |

## How a video plays

1. The game hands over its memory and its sound system, and names three sound tracks ([`prepare_bink_movie_for_playback_async`](../../tu/blamlibxbox/bink_playback.cpp#L1013)).
2. Each track is sent to two speakers: front left and right, back left and right, and centre with bass.
3. Two sets of pictures are kept. One is shown while the next is worked out.
4. A helper worker keeps the sound filled up while the picture is being worked out ([`call_callbacks`](../../tu/binkxenon/radcb.cpp#L84)).
5. The clock counts milliseconds since the start. The next picture is due when the clock says so ([`RADTimerRead`](../../tu/binkxenon/wintimer.cpp#L13)).

## How a saved state is packed

1. The game gives the packer a fixed piece of memory to work in, and never lets it take more ([`runtime_data_compress`](../../tu/blamlibxbox/data_compress.cpp#L263)).
2. The size before packing is written first, then the packed data ([`compress3`](../../tu/zlibxbox/compress.cpp#L39)).
3. A machine that joins a co-op game can receive a packed state and unpack it ([`game_state_compressor_game_state_decompress_buffer`](../../tu/blamlibxbox/game_state.cpp#L850)).
4. When unpacking fails, an error is noted ([`uncompress2`](../../tu/zlibxbox/uncompr.cpp#L10)). The state is unpacked straight into the running game, so there is no old state to go back to.

## Where to look

| Question | Start here |
| --- | --- |
| Why is a video silent or out of step? | [`SetOnOff`](../../tu/binkxenon/binkxa.cpp#L91), then `port/sdk/bink/bink_read.cpp` |
| Why does unpacking a state fail? | [`uncompress2`](../../tu/zlibxbox/uncompr.cpp#L10) |
| Where are the numbers for checking files stored? | [`XGetModuleSection`](../../tu/xapilib/loader.cpp#L10) |
| How does the game know that something is hidden? | [`d3d_device_issue_occlusion_query`](../../tu/d3d9/query.cpp#L7) |

## Names that mislead

| Name | What it does |
| --- | --- |
| `endframe` in the video player | Only notes which frames took longest |
| `high1secrate` | Finds the second of a video that needs the most data |
| `popmalloc` | One large piece of memory for several requests |
| `CrossProduct` and its neighbours | Written for sound in space, not for game rules |

## Open questions

- Many pieces here have no caller in this source, because the library code that called them has not been rebuilt. That does not show that the console never used them.
- [`d3d9_set_device_flag`](../../tu/d3d9/initialize.cpp#L9) sets a switch whose meaning could not be told.

## Evidence limits

This page was read from the source. Nothing was run and no video was played. The port's own replacements were read only far enough to say what they take over.
