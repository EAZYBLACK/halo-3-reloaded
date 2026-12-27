# Reviews of the sound, video and voice files

The original game leaves the actual sound output, movie playback and voice chat to the console's own libraries. This page describes what stands in for them on PC, file by file.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## Sound

### Getting finished sound from the mixer to the speakers

**Understood** · [`drain_main`](../../port/sdk/audio/audio_output.c#L323), [`PORT_AUDIO_RING_FRAMES`](../../port/sdk/audio/port_audio.h#L27), [`port_audio_sink`](../../port/sdk/audio/audio_host.h#L8)

The mixer puts finished sound into a waiting line that holds 4096 frames, about 85 thousandths of a second. A second thread, [`drain_main`](../../port/sdk/audio/audio_output.c#L323), takes it out in pieces of 256 frames and hands them to the sound device. The device takes a piece only when it has room, and that sets the pace for the whole mixer.

The mixer always makes six channels. Unless the Speakers setting is 5.1 (or `HALO3_AUDIO_CHANNELS=6` is set) and the device accepts it, [`ring_read`](../../port/sdk/audio/audio_output.c#L110) folds them down to stereo and leaves out the bass channel. A limiter then keeps the loudest peaks just below full volume. If the mixer is late, the sound fades to silence over 32 frames and fades back in later, so there is no click.

If the device stops working during play, the game keeps running on a silent stand-in that takes sound at normal speed. The port tries to reopen a device up to 40 times, over roughly nine seconds or more, and then stays silent. On macOS this switch does not happen, and the sound keeps waiting for the system. If no device opens at the start, it does not try again. For tests, the sound can also go nowhere or into a WAV file (`HALO3_AUDIO_BACKEND`).

### Opening the sound device on Windows, Linux and macOS

**Understood** · [`open_wasapi`](../../port/sdk/audio/audio_windows.c#L817), [`open_pulse`](../../port/sdk/audio/audio_linux.c#L208), [`open_coreaudio`](../../port/sdk/audio/audio_macos.c#L239)

Each system has its own way to play sound, so each has its own file behind the same small set of functions. All three load or open the default output device and accept sound at 48,000 frames per second.

Windows tries the modern sound system (WASAPI) first and the old one (waveOut) second. WASAPI can also convert to the device's own format when needed. Both can play 5.1 if the device accepts it. If it refuses, [`open_winmm`](../../port/sdk/audio/audio_windows.c#L998) and its newer counterpart use stereo. Linux tries PulseAudio, which PipeWire also answers to, then ALSA, and last a helper program that plays what it is fed ([`open_pipe`](../../port/sdk/audio/audio_linux.c#L367)). macOS has one way, CoreAudio, where the system asks for sound when it needs it, so that file keeps a small extra waiting line.

Each file also holds the system's thread, clock and file functions for the sound code. On Windows, a device that makes no progress for half a second counts as failed.

### Memory the mixer keeps to itself

**Understood** · [`port_audio_private_alloc`](../../port/sdk/audio/audio_buffers.c#L7)

Two tiny functions that get and return cleared memory for the mixer. The sound decoders and the buffers used to change playback speed live there. This memory is separate from the memory the game itself manages, and the game never gets a pointer to it.

### The mixer that replaces the console's sound system

**Understood** · [`process_frame`](../../port/sdk/audio/xaudio_engine.cpp#L1242)

The game was written for XAudio, the console's sound library. This file provides the same functions, so the game's own sound code runs on top of it. The mixer starts by itself on the first call that needs it and runs on its own thread, [`engine_thread`](../../port/sdk/audio/xaudio_engine.cpp#L1285).

It works in steps of 256 frames, a little over five thousandths of a second. In each step it first tells the game that a step begins. Then it plays every sound that is on, runs its effects, and adds it to the group it belongs to. Groups are handled next, in the order of their stage number, then the final mix. The result goes to the output line. One lock protects all of this, so a call from the game waits while a step is being made.

[`XAudioGetSpeakerConfig`](../../port/sdk/audio/xaudio_engine.cpp#L1553) tells the game which speakers there are. It reports surround sound only when six channels were really opened, and stereo otherwise.

### How one sound is read, sped up and faded

Part of [`render_source`](../../port/sdk/audio/xaudio_engine.cpp#L1130).

A playing sound is a "voice" with a queue of up to 64 pieces of data. [`pull`](../../port/sdk/audio/xaudio_engine.cpp#L1088) reads these in order, repeats the parts marked as loops, and tells the game each time a piece is finished. The data is plain sound or XMA, the console's compressed format.

[`render_source`](../../port/sdk/audio/xaudio_engine.cpp#L1130) then changes the sound to 48,000 frames per second. Pitch works by reading faster or slower, with a smooth curve drawn through four neighboring samples. A volume change is spread over one step, so it does not click. A normal stop fades out over one step, while an immediate stop cuts off at once.

Sounds that must begin together wait for one shared start signal. After it, they hold for up to two steps so that their volumes can be set first. A voice that runs out of data stays on and is silent until more arrives, unless the game marked its queue as finished.

### Sound effects and the built-in echo of rooms

Part of [`c_port_reverb`](../../port/sdk/audio/xaudio_engine.cpp#L379).

A voice, a group or the final mix can have a chain of up to eight effects. The game registers its own effects, and [`create_effects`](../../port/sdk/audio/xaudio_engine.cpp#L597) builds the chain. An effect that nobody registered keeps its place in the chain but does nothing.

The console's library came with a ready-made echo effect, so the port needs one too. [`c_port_reverb`](../../port/sdk/audio/xaudio_engine.cpp#L379) takes the same settings, such as how long the echo lasts and how soon the first reflections come. It makes four early reflections, then a dense tail from eight looping delays and four smoothing filters. It is the port's own design, so it comes close to the console's echo but is not a copy of it. It is silent until the game sets its values.

### Placing a sound around the player

Part of [`X3DAudioCalculate`](../../port/sdk/audio/xaudio_engine.cpp#L2266).

The game tells this part where the listener is, which way they face, and where a sound comes from. [`X3DAudioCalculate`](../../port/sdk/audio/xaudio_engine.cpp#L2266) answers with the volume for each speaker, how muffled the sound should be, how much echo it gets, and the pitch change of things that move toward or away from the player.

Loudness over distance follows curves the game supplies, or a standard falloff when there is none. [`pan`](../../port/sdk/audio/xaudio_engine.cpp#L2227) splits a sound between the two speakers on either side of its direction. A sound within its inner radius plays equally from the front and back speakers on both sides, so it seems to surround the player. The center and bass speakers get nothing. The delay between speakers is always reported as zero.

### A log of every sound that starts and stops

Part of [`trace_start`](../../port/sdk/audio/xaudio_engine.cpp#L740).

With `HALO3_AUDIO_TRACE=1` the mixer writes a line when a sound starts and another when it ends ([`trace_end`](../../port/sdk/audio/xaudio_engine.cpp#L761)), including how it ended. It also writes regular lines about the groups and lines about echo settings. This helps to find out why a sound is missing, too loud or in the wrong place. It is off unless asked for, and players never see it.

### Sound calls that have nothing to do on a PC

**Understood** · [`XMPGetStatus`](../../port/sdk/audio/xaudio_null.c#L16)

Three console functions with nothing to do on a PC. Two set the amount of debug output from the console's sound library and do nothing here. The third would say whether the console's own music player is playing. Nothing calls it now.

### Unpacking the console's compressed sound

**Understood** · [`xma_decoder_decode_frame`](../../port/sdk/audio/xma_decoder.c#L1151), [`xma_cursor`](../../port/sdk/audio/xma_decoder.h#L52), [`critical_freq`](../../port/sdk/audio/wmapro_tables.h#L35)

XMA is the compressed sound format of the console, which had a chip to unpack it. A PC has no such chip, so this code does the work. It is adapted from the decoder in the open source FFmpeg project, and its large number tables, such as [`critical_freq`](../../port/sdk/audio/wmapro_tables.h#L35), come from there as well.

The data comes in packets of 2048 bytes, and one frame of sound can begin in one packet and end in the next. The `xma_cursor` functions find where each frame starts, also when several sounds share the same packets, and stop at damaged or cut-off data. [`xma_decoder_decode_frame`](../../port/sdk/audio/xma_decoder.c#L1151) turns one frame into 512 samples for one or two channels. A damaged frame becomes silence and the decoder starts fresh. Each frame overlaps with the next, so [`xma_decoder_flush`](../../port/sdk/audio/xma_decoder.c#L1171) is needed to get the last half at the end.

### Stand-ins for the licensed filter and limiter plug-ins

**Understood** · [`port_waves_load_library`](../../port/sdk/audio/waves_bypass.c#L522)

The game loads four add-on modules, made by another company, for its console processor. They cannot run on a PC. When the game asks for one by file name, [`port_waves_load_library`](../../port/sdk/audio/waves_bypass.c#L522) hands back a built-in replacement that offers the functions the game looks for. Twelve of the nineteen functions are not used by the game and do nothing.

Two real jobs are done. [`waves_run_eq`](../../port/sdk/audio/waves_bypass.c#L312) is a filter that removes or boosts parts of a sound, for example to muffle it. [`waves_run_limiter`](../../port/sdk/audio/waves_bypass.c#L339) holds down the loudest peaks of up to six channels together, looking 1.5 thousandths of a second ahead. Both take their settings from the game's own preset texts. If a preset cannot be read or uses something this code does not support, the sound passes through unchanged and a line goes to the log. There is room for 64 filters in one run of the game, and a place is not given back.

## Movies

### Opening and playing a movie

**Understood** · [`BinkOpen`](../../port/sdk/bink/bink_read.cpp#L501)

The game's movies are Bink files. This file provides the player functions the game calls. [`BinkOpen`](../../port/sdk/bink/bink_read.cpp#L501) opens a movie from a file or from memory and sets up most of what it needs in one block of memory. `BinkDoFrame` unpacks the next picture, and `BinkNextFrame` moves on, starting over after the last frame.

[`BinkWait`](../../port/sdk/bink/bink_read.cpp#L115) keeps picture and sound together. The clock starts when the sound really begins to play. If no sound has started within one second, the movie runs without waiting for it. After that, each picture is due at a fixed time after the start.

Sound is unpacked ahead of the picture and kept ready. A background service, [`bink_service_sound`](../../port/sdk/bink/bink_read.cpp#L366), tops up the sound buffers and adds silence once the movie's sound has ended. Up to eight sound tracks can play at once. A frame that cannot be read leaves the last picture on the screen. `HALO3_BINK_TRACE=1` logs the timing.

### Unpacking Bink pictures

**Understood** · [`bink_video_decode`](../../port/sdk/bink/bink_codec.c#L1176), [`bink_codec_header`](../../port/sdk/bink/bink_codec.h#L38), [`bink_scan`](../../port/sdk/bink/bink_tables.h#L20)

This is the part that understands the Bink format. It handles the first generation of Bink in revisions f, g, h, i and k, but not Bink 2. [`bink_codec_parse_header`](../../port/sdk/bink/bink_codec.c#L39) reads the start of the file and refuses sizes or counts beyond its limits.

[`bink_video_decode`](../../port/sdk/bink/bink_codec.c#L1176) rebuilds each picture from blocks of 8 by 8 dots. A block can be copied from the last picture, moved a little, filled with one color, drawn from a pattern, or stored as waves of brightness. Some blocks are stretched to 16 by 16. Brightness and color are stored apart, and some movies also carry transparency. If the data turns out to be damaged, unpacking stops and the picture keeps what was finished. The decoding steps follow FFmpeg, and `bink_tables.h` holds the fixed number tables they need.

### Unpacking Bink movie sound

Part of [`bink_audio_next_block`](../../port/sdk/bink/bink_codec.c#L1578).

Movie sound is stored as blocks of tones, not as plain samples. There are two variants, which differ in the math that turns tones back into sound. [`bink_audio_next_block`](../../port/sdk/bink/bink_codec.c#L1578) supports both and gives back one block at a time. The block size depends on the sound's sample rate.

The first sixteenth of each block is blended with the end of the one before it, so the joins cannot be heard. [`bink_audio_reset`](../../port/sdk/bink/bink_codec.c#L1389) forgets the previous block. That is needed when the movie jumps to another place.

### Feeding movie sound to the mixer

**Understood** · [`start_streaming`](../../port/sdk/bink/bink_xaudio.cpp#L67), [`bink_xaudio_voice_create`](../../port/sdk/bink/bink_xaudio_voice.cpp#L15), [`bink_xaudio_voice_submit_ring`](../../port/sdk/bink/bink_xaudio_voice.h#L13)

Each movie sound track plays from a loop of memory that holds 600 thousandths of a second. The mixer reads around the loop while the movie player writes ahead of it. [`Ready`](../../port/sdk/bink/bink_xaudio.cpp#L69) works out how much room there is. If the writer was so late that the loop ran dry, it writes a short silence first, so old sound is not repeated.

[`start_streaming`](../../port/sdk/bink/bink_xaudio.cpp#L67) starts the voice and waits until it is really moving. In the port it gives up after one second, so a sound device that does not respond cannot freeze the game. Volume, pitch and the choice of speakers are set here too. The second file makes the actual calls to the mixer. It is separate because the two sets of declarations cannot be used in the same file.

### Background timer threads for movies

**Understood** · [`RADCB_allocate_handler`](../../port/sdk/bink/bink_radcb.cpp#L30), [`checksound`](../../port/sdk/bink/bink_checksound.cpp#L8)

Movie sound has to be topped up even while the game is busy with something else. The movie library does this from a background thread that wakes up at a fixed rate, about 13 times a second for sound. [`RADCB_allocate_handler`](../../port/sdk/bink/bink_radcb.cpp#L30) creates such a thread, at most eight at a time, and `RADCB_release_handler_resources` cleans up after it. The thread's own loop is original game code.

[`checksound`](../../port/sdk/bink/bink_checksound.cpp#L8) is a single line that passes the call on to the sound service of the open movie. It has its own file because the game's header declares it in a different way.

### Reading ahead in movie files, not used here

**Understood** · [`BinkFileIdle`](../../port/sdk/bink/bink_file.c#L7)

The original movie library could read a file ahead in quiet moments. The port reads movie frames itself, so this function only has to exist. It always answers that nothing was read.

### Pausing the player's own music for a movie

**Understood** · [`XMPOverrideBackgroundMusic`](../../port/sdk/bink/bink_xmp.c#L6)

On the console, players could play their own music over a game, and the game paused it during movies. The port has no such music player. Both functions, for pausing and for resuming, report success and do nothing.

### Movie math that completes the original library

**Understood** · [`idct_8x8`](../../port/sdk/bink/bink_idct.cpp#L46), [`cftfsub`](../../port/sdk/bink/bink_fft.cpp#L283)

The game's own code includes parts of the original movie library, and those parts call a few math helpers. These two files supply the missing ones. The first turns the stored waves of a block into 8 by 8 dots, or into 16 by 16 with every dot doubled. The second does the related job for sound: it converts between tones and samples, with [`makewt`](../../port/sdk/bink/bink_fft.cpp#L204) preparing the tables.

The port's movie player does not go through them. It has its own versions of this math in [`bink_video_decode`](../../port/sdk/bink/bink_codec.c#L1176) and the sound decoder next to it. These files are here so that the original code is complete.

## Voice chat

### The voice chat system the game talks to

**Understood** · [`c_xhv_engine`](../../port/sdk/xhv/xhv_engine.cpp#L50)

The console had a voice chat library that the game uses to register players, send speech and play what others say. [`XHVCreateEngine`](../../port/sdk/xhv/xhv_engine.cpp#L626) creates the port's version of it. It has room for four local players and up to 30 remote ones.

Each remote player gets a voice in the mixer, filled with speech 20 thousandths of a second at a time by [`talker_process`](../../port/sdk/xhv/xhv_engine.cpp#L493). The effects the game attaches to that voice still run. The console sent chat to each player's headset. The port plays it from the front left and right speakers, at the Voice Chat volume.

A local player counts as having a headset only while a microphone is running. For such a player this file plays the chat. For a player without one, the game itself plays the voices through the speakers, and the Voice Chat volume does not change them. A player whose priority is set to "never" is not heard. A microphone or volume change made in Settings is picked up during play.

### From the microphone to speech that can be sent

**Understood** · [`local_process`](../../port/sdk/xhv/xhv_voice.c#L330), [`XHV_VOICE_PACKET_BYTES`](../../port/sdk/xhv/xhv_voice.h#L29)

A thread of its own reads the microphone, which always belongs to player one. The microphone setting is off by default. It also stays closed when the game's sound is switched off or goes to a file.

[`local_process`](../../port/sdk/xhv/xhv_voice.c#L330) looks at pieces of 20 thousandths of a second and keeps track of the background noise. Two clearly louder pieces in a row count as speech. The 60 thousandths of a second before the second loud piece are sent too, so that the first syllable is not cut off. Sending goes on for about 300 thousandths of a second after the voice drops. Longer silence is not sent.

The sound is packed and put in a queue the game empties. If the game collects speech late, it gets only the newest 160 thousandths of a second. If it does not collect any for about 640 thousandths, new speech is dropped until it does. If the microphone fails, capture stops until the setting is applied again. For tests, `HALO3_VOICE_TEST_TONE=1` replaces the microphone with a made-up voice from [`tone_frame`](../../port/sdk/xhv/xhv_voice.c#L174).

### Playing other players' speech smoothly

Part of [`xhv_voice_remote_render`](../../port/sdk/xhv/xhv_voice.c#L845).

Speech arrives over the network in uneven bursts. [`remote_assemble`](../../port/sdk/xhv/xhv_voice.c#L776) joins the packets into frames, two packets each, and puts frames that overtook each other back in order. [`xhv_voice_remote_render`](../../port/sdk/xhv/xhv_voice.c#L845) then plays one frame every 20 thousandths of a second.

It normally waits until 60 thousandths of a second of speech are ready, or until that much time has passed, before it starts. After a stretch of speech that ran short, it waits longer next time, up to 120. After four good stretches in a row, it waits less again. A missing frame is covered by stretching the last sound, which fades out over 100 thousandths of a second. A frame that comes too late is dropped. If too much speech has piled up, some is skipped to bring the delay back down.

### Private party chat beside game chat

Part of [`xhv_party_mix`](../../port/sdk/xhv/xhv_voice.c#L1000).

The port adds a private party chat, which has its own queue and its own eight places for speakers. [`xhv_party_channel`](../../port/sdk/xhv/xhv_voice.c#L226) switches between game chat, party chat, party chat with the microphone muted, and a mode that only listens to game chat.

The rule is that private speech must not end up in the game. At every switch, the sound just before it is thrown away, and private packets made before the switch are not sent. While party chat is on, other players in the game are not heard. [`xhv_party_mix`](../../port/sdk/xhv/xhv_voice.c#L1000) adds the party's voices to the finished sound, after all of the game's own effects and at the Voice Chat volume.

### Packing speech into very little data

**Understood** · [`xhv_encoder_encode`](../../port/sdk/xhv/xhv_codec.c#L740), [`XHV_CODEC_PACKET_BYTES`](../../port/sdk/xhv/xhv_codec.h#L26)

Speech is packed into two packets of 10 bytes for every 20 thousandths of a second, about 1,000 bytes a second. To reach that, the sound is first reduced to telephone quality. [`xhv_encoder_encode`](../../port/sdk/xhv/xhv_codec.c#L740) then describes the voice instead of storing it: the shape of the mouth and throat, the pitch, four short pulses for each quarter of the frame, and how loud they are. It tries many combinations and keeps the one that comes closest to the real voice.

[`xhv_decoder_decode`](../../port/sdk/xhv/xhv_codec.c#L1060) rebuilds the voice from these numbers and cleans it up a little. When a frame is missing, [`xhv_decoder_conceal`](../../port/sdk/xhv/xhv_codec.c#L1116) carries on with the last known voice and fades it out. Both packets of a frame are needed. A small counter in each packet shows which ones belong together, and a mark shows where a new stretch of speech starts. This is the port's own format.

### Reading the microphone on Windows, Linux and macOS

**Understood** · [`resolve_winmm_device_id`](../../port/sdk/xhv/xhv_capture_windows.c#L294), [`enum_pulse`](../../port/sdk/xhv/xhv_capture_linux.c#L294), [`mic_permitted`](../../port/sdk/xhv/xhv_capture_macos.m#L102), [`xhv_capture_device`](../../port/sdk/xhv/xhv_host.h#L36)

These files list the microphones for the Settings menu, up to 16, and record from the chosen one at 16,000 samples a second in one channel. If the chosen microphone cannot be opened, they fall back to the default one and write a line to the log. A read waits only about 100 thousandths of a second for sound, so voice chat can always be stopped.

Windows uses its older recording functions (waveIn), which cut device names to 31 characters. Two microphones with the same short name therefore get a number. Linux uses PulseAudio first, then ALSA, and leaves out PulseAudio entries that only record what the PC is playing. macOS asks the player for permission the first time and waits up to a minute for the answer. Without permission there is no microphone.

The files also provide the voice code with its threads, its clock and a way to load an optional library.

### Giving orders to bots by voice

**Understood** · [`worker_main`](../../port/sdk/xhv/bot_voice.c#L374), [`bot_voice_state`](../../port/sdk/xhv/bot_voice.h#L17)

With this option on, a player can speak orders to the bots on their team. The recognizing is done on the PC by Vosk, a separate speech library that needs its library file and a speech model on the PC. If either is missing, the log says so once and spoken orders do nothing.

[`bot_voice_capture_frame`](../../port/sdk/xhv/bot_voice.c#L102) gets the same microphone sound as voice chat, but passes it on only while the game keeps asking. Each request lasts two seconds. One spoken order can be up to six seconds long, and the 200 thousandths of a second before it are included.

A separate thread listens for a fixed list of commands only. [`take_result`](../../port/sdk/xhv/bot_voice.c#L261) drops a result the library is not sure enough about, and anything that is not a valid command. The rest waits in a short list until the game picks it up.
