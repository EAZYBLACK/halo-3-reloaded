# Reviews of the launchers, installers and small tools

The game cannot start until the player's own disc has been prepared. These files do that, keep the program up to date and bring in saves from elsewhere.

These notes cover files this project added; the original engine is described on [its own pages](README.md). "The console" is the Xbox 360 and "the port" is this PC version. The notes come from reading the source. They were not made by running the game or measuring it.

## From double-click to the game

### The Windows launcher: from double-click to a running game

**Understood** · [`WinMain`](../../port/packaging/launcher_windows.c#L2676)

The game itself cannot run until the player's own disc has been prepared. `Halo3.exe` is therefore a small launcher, and the real game is a second program in the `bin` folder.

After a double-click, [`WinMain`](../../port/packaging/launcher_windows.c#L2676) first asks whether this copy is linked to Halo Reloaded, the separate launcher for Halo 3 and ODST. If it is, it opens that launcher, or starts the game with the player chosen there. Otherwise it finds its folders, reads the choices saved in `launcher.ini`, and shows its window. The window is skipped only when everything is ready and "Skip this screen" is on. Holding Shift opens it anyway. So does a missing program file, a version that does not match, or an update that stopped halfway.

Other programs can start it without a window. `--prepare` does the setup and leaves. `--play` starts the game directly, and stops with exit code 78 if the game is not ready.

Progress and settings live in the player's own data folder, not among the program files. A portable copy, marked by a file called `portable.txt`, keeps everything in a `data` folder beside itself. New installed copies put the unpacked disc beside the program. If a prepared disc already exists elsewhere, that one is used, so there are not two copies of several gigabytes.

### Preparing the game on Windows without leaving a half-finished copy

Part of [`setup_worker_proc`](../../port/packaging/launcher_windows.c#L1539).

Setup reads the disc image or disc folder the player picked and never changes it. [`setup_worker_proc`](../../port/packaging/launcher_windows.c#L1539) runs small helper programs one after another. First come the extra maps from ODST Disc 2, if chosen. Then the disc image is unpacked, the console program is turned into a readable form, and the shaders are translated. Shaders are the small programs that tell the graphics card how to draw each surface.

New files get temporary names, and the unpacked disc goes into its own temporary folder. Only when every step has worked does [`publish_setup`](../../port/packaging/launcher_windows.c#L1426) swap them in together. The old files are kept until the swap is complete and are put back if any part of it fails. Cancel works until that swap begins. The ODST maps are the exception: normally they are copied straight into the folder for extra maps, before the rest.

A lock file lets only one setup work on a data folder at a time. What the helpers say is written to `setup.log`. The main result is a shader pack for Vulkan. Packs for Direct3D 12 or 11 are added only when that renderer is chosen or the game asks for it. If building one of those fails, setup still succeeds and the game uses Vulkan.

### Starting the game on Windows and explaining a crash

Part of [`launch_game`](../../port/packaging/launcher_windows.c#L2363).

[`launch_game`](../../port/packaging/launcher_windows.c#L2363) refuses to start while an update is running or was left halfway. If map packs were added since the last setup, it translates their shaders first. The game still starts if that fails, but those maps may look wrong.

The launcher passes on the folders, the player name, the renderer and the version, then starts the game and waits for it. The game writes its messages to `halo3.log`. If the game finds that the graphics card needs another kind of shader pack, it stops with a special exit code. The launcher then builds that pack once and starts the game again. In the same way, a PC that cannot start Vulkan can move to Direct3D when the renderer is set to Auto.

If the game ends badly, the end of its log is saved and the player sees a message. The message tells apart graphics that did not start, a graphics device that stopped responding, a stop in the first five seconds, and any other unexpected end.

### The Windows launcher window

**Understood** · [`run_setup_gui`](../../port/packaging/launcher_windows_ui.h#L1769)

This file is only the window: what is drawn, and what each button and key does. It does not find or install updates itself. That is the job of a different file, even though both happen to be equally long.

[`ui_layout`](../../port/packaging/launcher_windows_ui.h#L398) decides what is on screen. There are four screens: choose a disc, work in progress, ready to play, and release notes. The ready screen has Play, plus buttons to add downloadable maps, change the disc image, rebuild shaders, import saves, import Xbox 360 content, open the data folder and repair the game. It also has the choice of renderer: Auto, Vulkan, Direct3D 12 or Direct3D 11. Everything also works with the keyboard alone.

The window is designed as 1280 by 720 and is scaled to the display. On a small screen it shrinks, down to half size at most. The launcher draws all of it itself with drawing functions that are part of Windows, and falls back to plainer ones if the better set does not load.

### Choosing a disc, extra maps or saves in the Windows window

Part of [`accept_media`](../../port/packaging/launcher_windows_ui.h#L1110).

A disc image can be picked with a button or dropped on the window. A folder can only be dropped. [`accept_media`](../../port/packaging/launcher_windows_ui.h#L1110) looks at what it is. A normal Halo 3 disc starts setup. ODST Disc 2, which holds 13 extra multiplayer maps, is recognized by the maps on it and is added to the existing game instead.

Choosing a folder called `maps` also works, because the launcher then takes the folder above it. If the choice does not look like a Halo 3 disc, the window says so and nothing changes.

The other buttons only collect a choice and hand it to other parts: [`import_saves`](../../port/packaging/launcher_windows_ui.h#L1058) for saves from another copy, and [`pick_360_content`](../../port/packaging/launcher_windows_ui.h#L1092) for files from a console.

### The version box and update button in the Windows window

Part of [`choose_version`](../../port/packaging/launcher_windows_ui.h#L957).

The top row shows the version and a box with Release and Beta. Choosing the other one in [`choose_version`](../../port/packaging/launcher_windows_ui.h#L957) fetches and installs it straight away.

When the window opens, [`start_update_check`](../../port/packaging/launcher_windows_ui.h#L889) looks for a newer version in the background. A copy that follows releases is offered the update and the player decides. A copy that follows the beta gets newer beta builds without a click. If "Skip this screen" is on, there is no window to ask in, so updates are installed quietly before the game starts.

After an update the new launcher opens again. "What's new" shows the release notes as plain text.

### The Linux start script: update first, then open the launcher

**Understood** · [`check_and_apply_update`](../../port/packaging/AppRun#L137)

On Linux the game comes as an AppImage, one file that holds the whole program. `AppRun` is the script inside it that runs first. On a normal start it looks for a newer version, and then opens the launcher. A copy linked to Halo Reloaded skips the check, and so do `--prepare`, `--play`, `--version` and `--help`.

[`check_and_apply_update`](../../port/packaging/AppRun#L137) downloads a new AppImage next to the old one, compares its checksum with the published one, and makes sure no other update is running. A checksum is a long number worked out from every byte of a file, so a damaged download gives a different one. Then one rename puts the new file in the place of the old one, and it is started. Because that is a single step, there is nothing to undo: if anything fails earlier, the old version is still whole and starts as usual.

The script needs a few common tools and a folder it may write to. The Flatpak version is not updated here. The player installs a newer one from the release page. The launcher window calls the same script for its Release and Beta switch and for its update button.

### The Linux launcher: what happens before the game starts

**Understood** · [`main`](../../port/packaging/launcher_linux.c#L3801), [`HALO3_ICON_48`](../../port/packaging/halo3_icon_48.h#L7)

One program serves both the AppImage and the Flatpak. [`main`](../../port/packaging/launcher_linux.c#L3801) reads the options and the saved choices, then checks the PC. If Vulkan is missing, it shows the install command that fits the player's Linux distribution. It also stops with a clear message if a certain window system was asked for but is not running.

Then it shows its window, unless everything is ready and "Skip launcher" is on. Holding Shift brings the window back, but only when the desktop does not use Wayland. `--setup` always works. Without an X11 display, which most Wayland desktops also offer, there is no window at all. Setup then runs in the terminal and needs the disc on the command line.

Data goes into the usual personal data folder, `~/.local/share/halo3` unless the system says otherwise. The program loads its window, font and file picker libraries only while running, so it still starts on a system where some are missing. The Halo icon in the window and the taskbar is a small picture built into the program.

### Preparing the game on Linux

Part of [`setup_worker_proc`](../../port/packaging/launcher_linux.c#L1135).

The steps in [`setup_worker_proc`](../../port/packaging/launcher_linux.c#L1135) are the same as on Windows: extra maps from ODST Disc 2 if chosen, unpack the disc image, turn the console program into a readable form, translate the shaders. A picked folder is used where it is. A picked disc image is unpacked into a `disc` folder in the data folder. Neither is changed.

[`publish_setup`](../../port/packaging/launcher_linux.c#L1077) makes a second name or a copy of every old file first, then moves the new ones in. If one move fails, it puts everything back. Some disks, such as those formatted as exFAT, cannot give a file a second name, and there it makes a full copy.

Only Vulkan shaders are made, because Direct3D does not exist on Linux. The kind of pack depends on the graphics card. Progress is read from what the helpers print, and the last ordinary line they printed is shown when one of them fails.

### The Linux launcher window, drawn dot by dot

Part of [`run_setup_gui`](../../port/packaging/launcher_linux.c#L2832).

[`run_setup_gui`](../../port/packaging/launcher_linux.c#L2832) opens a fixed window of 660 by 434 dots. It uses no ready-made buttons or text boxes. The launcher colors every dot itself in [`xgui_render`](../../port/packaging/launcher_linux.c#L2457) and hands the finished picture to the system. If the font library or the fonts are missing, it uses a simple built-in set of letters.

The window has Play, choose a disc image or folder, Rebuild Shaders, Data Folder, Add ODST DLC, Import 360 and Repair Files. There is a box for the gamertag, a list of up to seven known players, and the Skip launcher box. AppImage copies with a normal version number also get the Release and Beta switch and an update button. A disc image or folder can be dropped on the window.

Compared with Windows, some things are missing: a renderer choice, importing saves from another copy, release notes, and the repair report. Repair can only fix game data here. If a program file is missing, it asks the player to install the game again.

### Asking the Linux desktop for a file

Part of [`pick_path_native`](../../port/packaging/launcher_linux.c#L2162).

Linux desktops do not share one file picker, so [`pick_path_native`](../../port/packaging/launcher_linux.c#L2162) tries three ways. The first is the desktop portal, a system service that shows the desktop's own picker. It also works for the Flatpak, which otherwise may not look at the player's files. If there is no portal, it tries two small helper programs, `kdialog` and then `zenity`.

If none of these exist, the window tells the player to drop the file on it or to give the path on the command line. While the desktop portal's picker is open, the launcher keeps redrawing its own window so it does not turn blank. With `kdialog` or `zenity` it waits and does not redraw.

### Starting the game on Linux and watching how it ends

Part of [`launch_game_once`](../../port/packaging/launcher_linux.c#L3649).

[`launch_game_once`](../../port/packaging/launcher_linux.c#L3649) passes the folders, version, player name and shader pack to the game. Started from the desktop, the game's messages go to `halo3.log`. Started from a terminal, they stay in the terminal.

The launcher waits for the game to end. If the game says it needs another kind of shader pack, the launcher builds it and starts the game once more. This rebuild uses one processor core, and it never touches the disc or the chosen player. Shaders for newly added map packs are built before the start in the same way. When the game was started from the desktop, a small window names the likely reason after a crash and where the log is, and the end of the log is kept. In a terminal the reason is only printed there.

### The macOS launcher

**Understood** · [`main`](../../port/build/macos/launcher.m#L537)

On a Mac the launcher is much smaller. [`main`](../../port/build/macos/launcher.m#L537) checks for an update, then goes straight to the game when everything is ready. A setup window appears only when something is missing, or when the player holds Option while starting. The whole data folder is `Halo 3 macOS` in the user's Application Support folder.

It accepts a disc image or an unpacked disc folder, and ODST Disc 2 as an extra. A folder is used where it is. [`prepare_assets`](../../port/build/macos/launcher.m#L427) runs the same helper programs as the other systems, but builds a kind of shader pack made for the Mac. Finished folders are swapped into place in one step. If the Mac stops halfway through, the leftover work folder makes setup run again on the next start.

On the first start it writes a settings file with the screen's own resolution and a limit of 30 frames per second. Windows and Linux instead take the frame limit from the screen. Only one game at a time can use the data folder, and a second one is refused with a message.

Then the launcher turns itself into the game rather than waiting for it, so nothing is left to explain a crash. There is no repair button, no import of saves, no Release and Beta switch and no choice of renderer.

### Letting Halo Reloaded choose the player and folders

**Understood** · [`reloaded_default_play`](../../port/packaging/launcher_reloaded.h#L309), [`reloaded_library`](../../port/build/macos/reloaded.h#L5)

Halo Reloaded is a separate launcher that looks after both Halo 3 and ODST. A player may still double-click the old Halo 3 shortcut. These files make that do the right thing.

[`reloaded_default_play`](../../port/packaging/launcher_reloaded.h#L309), used on Windows and Linux, reads Halo Reloaded's list of games. It never writes to the list. If the list's entry for this game is exactly this program file, Windows normally opens Halo Reloaded. On Linux, or when the launcher screen is set to be skipped, the game starts at once with the player and data folder named there. A copy that Halo Reloaded installed itself also takes the disc from the list. If something in the entry is not usable, the player is asked to open Halo Reloaded. If there is no such entry, the copy works on its own as before. A list larger than 256 KB is not read.

On a Mac the list gives only the player's name, and it tells the launcher that Halo Reloaded takes care of updates.

### Which shader pack does this graphics card need

**Understood** · [`launcher_vulkan_probe_abi`](../../port/packaging/launcher_vulkan_probe.h#L31)

Older graphics cards cannot do one thing that the normal shader pack relies on: reading memory straight from an address. For them there is a second kind of pack. This check asks Vulkan which card the game will use and what it can do, before anything is built. It picks type 5 for a card that has the feature and type 7 for one that does not.

It goes through the cards in the same order as the game, so both choose the same one. If Vulkan does not answer, type 5 is used. Should that turn out wrong, the game says so when it starts and the launcher builds the other pack. The check is shared by Windows and Linux.

### Keeping the end of the log after a crash

**Understood** · [`h3_copy_failure_tail`](../../port/packaging/launcher_log_output.h#L7)

The game's log is started again at every launch, so a second try would wipe out the evidence of a crash. After a failed run the launcher copies the end of the log, at most 256 KB, into a separate file. `last-failed-halo3.log` then stays until the next failed run. Windows and Linux share this small function.

## Looking after the player's own copy

### Setting the game up for another launcher, without a window

**Understood** · [`prepare_dlc_selection`](../../port/packaging/launcher_prepare.h#L77)

Halo Reloaded and Recomp Launcher can set the game up themselves. They start this launcher with `--prepare`, which shows no window and reports its progress as text. They must hand over a disc that is already unpacked.

[`prepare_dlc_selection`](../../port/packaging/launcher_prepare.h#L77) deals with the maps of ODST Disc 2. It notes the path, size and date of the chosen file, so the same choice is not unpacked twice, and a different file replaces the earlier maps. When everything is done, a small file called `setup.ready` is written with the number of the setup version. Later runs look at it to see whether the work is finished. If the number is an old one, `--play` stops and asks for the setup to be done again. If no ODST file is chosen, maps that were prepared this way earlier are taken out again.

This is how Windows and Linux do it. On a Mac, `--prepare` needs an empty folder and writes no `setup.ready`.

### Noticing map packs that were added later

**Understood** · [`packages_stamp`](../../port/packaging/launcher_packages.h#L89)

Shaders are translated once, during setup. A map pack added afterwards brings shaders of its own, and without a new translation its walls or the player's display could look wrong.

So the launcher keeps a short stamp of the map packs it last saw. [`packages_scan`](../../port/packaging/launcher_packages.h#L51) looks in the folder for extra maps and in the folder where the game keeps Marketplace content. It counts packages in the console's own format that belong to Halo 3, and maps that were unpacked into a folder of their own. When the new stamp differs from the saved one, the shaders are built again. That is also so when one of several packs was taken away. When no pack is left, nothing is rebuilt. Windows and Linux share this code. The Mac launcher has its own check. It looks only in the folder for extra maps, and any change there makes it prepare the game again, even when the last pack was taken away.

### What "Repair" checks and what it can put back

**Understood** · [`begin_repair`](../../port/packaging/launcher_repair.h#L7)

Repair game files reads the game data from start to end and builds again what is damaged. Windows and Linux share this part. On Windows the program files are repaired first, through the updater.

[`repair_maps`](../../port/packaging/launcher_repair.h#L66) reads all 25 map files of the disc, plus the 13 maps of ODST Disc 2 if they are installed. Each one is compared with the checksum the game itself stores in the map. The console program, the font file and the level information are looked at too. The files made during setup are compared with fingerprints saved at that time. An older setup without fingerprints is rebuilt once.

Things that can be made again are made again. A damaged map cannot be, so the launcher asks for the disc image and unpacks a fresh copy. It works in a new folder and swaps it in at the end, because the unpacker for extra maps skips files that already have the right size. A disc folder that the player picked is never written to. Saves and settings are left alone. Repair also finishes a folder swap that was cut off earlier.

### The repair report on Windows

**Understood** · [`health_report`](../../port/packaging/launcher_health_windows.h#L132)

After a repair the player can open a short report. [`health_report`](../../port/packaging/launcher_health_windows.h#L132) fills in a fixed list: the version, how the game was installed, the free space, whether settings can be saved, the state of the program files and game data, whether updates could be reached, and whether an old update folder was left behind.

It contains only fixed words and results. File paths and names are left out, so it can be shared safely when asking for help. Nothing is sent. The text is copied only if the player says yes. The file also turns the updater's result codes into readable messages. If the update service cannot be reached, the report says so. The check of the game data still continues, as long as the program files are in order. If a damaged program file has to be downloaded and that fails, repair stops there.

## Bringing in progress from somewhere else

### Finding saves and sign-ins from another copy

**Understood** · [`saves_import`](../../port/packaging/launcher_saves_windows.h#L726)

Someone who downloads a second copy of the game expects to find their progress. On Windows each copy therefore notes where its data folder is, in a shared list of at most ten. A copy in which no profile has been named yet fills itself once from another copy on the PC that has more. It only adds files that are missing. This happens at the start, before the window opens.

The Import saves button does it by hand, with [`saves_import`](../../port/packaging/launcher_saves_windows.h#L726). It searches the chosen folder up to three levels deep and through at most 300 folders. It brings profiles, sign-ins for online play, settings and campaign checkpoints. If a file of the same name exists, the old one is moved to a folder named `import-backup` with the date and time. Folder locations in the old settings are left out, because they would point to the wrong place.

The game finds a profile by the exact spelling of its name. The launcher therefore switches to the imported name as it was written in the old copy. The list holds at most 12 profiles that the player made. This part exists only on Windows.

### Copying campaign checkpoints between copies

**Understood** · [`saves_copy_checkpoints`](../../port/packaging/launcher_checkpoint_import.h#L91)

A campaign checkpoint is the full state of the game world, about 8 MB for each number of players from one to four. It comes with a small header file and an entry in a list. If these do not belong together, the game cannot load it.

[`saves_copy_checkpoints`](../../port/packaging/launcher_checkpoint_import.h#L91) takes the whole set for a profile or nothing. It checks the exact sizes, that the header matches the start of the state, and that the list entry names the same player. The set is built in a temporary folder and then moved into place.

It never mixes two sets. If this copy already has a checkpoint for the profile, that one stays, even if the other is newer. A set that is not complete is skipped.

### Bringing in saves from an Xbox 360

**Understood** · [`import_360_queue`](../../port/packaging/launcher_import_360.h#L73)

Players who copied their files off a console can pick that folder here, on Windows and Linux. [`import_360_queue`](../../port/packaging/launcher_import_360.h#L73) looks through it, up to six folders deep, for saved-game packages that belong to Halo 3. Each one is copied into the `import` folder of the game's data.

The launcher only reads the start of each file to recognize it. The real checks are made by the game on its next start, which also decides what the package holds. The originals are not touched. A file with a name that is already waiting is skipped, not replaced. Cancel stops the work, and packages that were already copied stay. The window warns that films and clips may not play.

## Updates

### Finding the right new version on Windows

**Understood** · [`run_updater`](../../port/packaging/launcher_update_windows.h#L1896)

This file finds, checks and installs updates. It draws nothing. The window in the other large Windows file calls [`run_updater`](../../port/packaging/launcher_update_windows.h#L1896) and shows what it answers.

New versions are published on GitHub. The updater first asks GitHub's service for programs. If that does not answer, it reads the ordinary web pages instead. Each page gets three seconds, so that a slow network does not hold up the game.

A copy that follows releases is offered releases only. A copy that follows the beta gets the newest beta, or the release once that is further on. If the list of betas cannot be read, nothing is installed, because the updater cannot know which is newest. A copy that runs a beta but follows releases is moved back to the current release. Test builds, which have no normal version number, do not update themselves.

### Checking a Windows update before using it

Part of [`install_release`](../../port/packaging/launcher_update_windows.h#L1660).

A bad download must never end up as the player's game. [`download_file`](../../port/packaging/launcher_update_windows.h#L518) gives up when nothing arrives for a minute. The file is compared with the published checksum while it arrives. Then it is held open, so that no other program can change it, and compared again from the disk.

A copy made by the installer gets a new installer, and a portable copy gets a zip file. The zip is unpacked by the launcher's own code, which takes only the program files it knows. The unpacked version must be the announced one or a later one. Newer packages also bring a list of all program files with their checksums. [`check_program_files`](../../port/packaging/launcher_update_windows.h#L1365) compares every file with that list. For a zip this happens before the swap and again afterwards, for the installer afterwards.

### Putting a Windows update in place, and undoing it

Part of [`swap_launcher`](../../port/packaging/launcher_update_windows.h#L1651).

Everything is first made ready in a folder beside the game. The player can cancel until files start to be replaced. Then the updater leaves a mark that says "update not finished" and swaps the files. The launcher goes first and the version file last. In an installed copy, the setup program writes the new files after the old ones have been moved aside. Program files that the new version does not mention stay where they are.

Windows does not allow a running program to be overwritten, but it can be renamed. [`swap_launcher`](../../port/packaging/launcher_update_windows.h#L1651) uses this: the old launcher is kept as `Halo3.exe.old` while the new one takes its name.

If any step fails, the old files are moved back. If even that fails, the backups are kept and the player is told to run Repair. After a power cut in the middle, the mark is still there. [`update_unfinished`](../../port/packaging/launcher_update_windows.h#L1575) sees it at the next start and checks the files. If they are not complete, the game does not start until Repair has put things right. Saves and settings are not part of any of this.

### Repairing the program files and moving to Halo Reloaded

Part of [`upgrade_to_reloaded`](../../port/packaging/launcher_update_windows.h#L1530).

Repair uses the same code as an update. Every program file is compared with the list of checksums. If only the version file or one tiny script is damaged, the launcher writes it again by itself and needs no internet. Otherwise it downloads the same version again.

[`upgrade_to_reloaded`](../../port/packaging/launcher_update_windows.h#L1530) is for players who want the separate launcher for both games. It runs only after the player has agreed in a question box. If Halo Reloaded is not installed yet, it downloads the setup program and checks its size and checksum. Then it asks Halo Reloaded to take over this copy. The game data stays where it is.

### Updating the Mac app

**Understood** · [`halo3_check_for_update`](../../port/build/macos/update.m#L273), [`halo3_check_for_update`](../../port/build/macos/update.h#L4)

A Mac app is one folder that looks like a single file, so an update replaces all of it. [`halo3_check_for_update`](../../port/build/macos/update.m#L273) runs before the setup window, at most once every 24 hours. The setup window also has a button that checks at once. It always asks before it installs. A beta build looks at betas and releases. A release build looks at releases only.

The new version must fit the Mac's processor. The download is compared with its published checksum and opened as a read-only disk. [`valid_replacement`](../../port/build/macos/update.m#L164) checks that it is the same app, with the right version and an intact signature. An app signed by a registered developer can only be replaced by one from the same developer.

Then the two apps trade places in one step and the new one is started. If it does not start, they are swapped back. If anything fails before that, the current version carries on.

### A script that does nothing, kept for older launchers

**Understood** · [`exit`](../../port/packaging/update-windows.ps1#L3)

Older Windows launchers updated themselves with this script. Today the launcher does that work itself. Those older versions still refuse a new package if the file is missing, so an empty one is shipped as `bin\update.ps1`. Without it, players on an old version could not move on. Today's launcher never runs it, but still looks whether it is there. A copy without it counts as one that something else keeps up to date, and does not update itself.

## Installing on Windows

### The Windows installer

**Understood** · [`SecMain`](../../port/packaging/halo3-installer.nsi#L69)

This script describes the Windows setup program. It installs for the current user only and does not ask for administrator rights. It copies the launcher, the helper programs and a few information files, makes Start Menu shortcuts and an optional desktop shortcut, and adds an entry to the list of installed apps.

Game files from the disc are not part of it. The player's disc is prepared later by the launcher. The updater runs the same setup program silently when an installed copy moves to a new version.

Uninstalling removes the program files and shortcuts. Saves and settings stay, so a later install finds them again. An unpacked disc that lies beside the program also stays.

### Small missing pieces for building the Windows programs

**Understood** · [`__chkstk`](../../port/packaging/win64_crt_glue.s#L18)

A few small pieces that the tools for building Windows programs expect to find, written in machine-level code. They are needed because the 64-bit launcher and helper programs are put together without Microsoft's own library. The important one, [`__chkstk`](../../port/packaging/win64_crt_glue.s#L18), runs when a function needs a lot of working memory. It touches that memory one page of 4096 bytes at a time, because Windows hands it out page by page.

## Tools that turn the disc into usable files

### Unpacking an Xbox 360 disc image

**Understood** · [`walk_dir_table`](../../port/tools/xiso/xiso.cpp#L133)

`xiso` turns a disc image into a normal folder. An image is one large file that holds everything on the disc. Depending on how it was made, the game part begins at one of four places, and [`find_partition`](../../port/tools/xiso/xiso.cpp#L41) tries all four. It knows the right one by a fixed text that every such disc carries.

The tool then walks through the folders on the disc and writes each file out in pieces of 4 MB. For the launcher it first adds up all sizes, so that it can report real progress. `xiso list` only prints the names and sizes. The image is opened for reading only.

If the image is cut short or the disk is full, the tool stops with a message. Files already written stay behind, which is why the launchers unpack into a temporary folder and throw it away on failure. The tool does not check that the disc is Halo 3. The launcher does.

### Turning the console's program into something the PC can read

**Understood** · [`xex_to_image`](../../port/tools/xex2pe/xex2pe.cpp#L127)

The console's version of the game is one file, `default.xex`, which is encrypted and packed. `xex2pe` turns it into `default.pe`, the same program laid out as it would be in the console's memory. The PC does not run it. The port has its own game code. The file is needed because some shaders are not in the maps but inside the program, and the shader tool reads them from there.

[`xex_to_image`](../../port/tools/xex2pe/xex2pe.cpp#L127) finds the key in the file, unlocks the contents and fills in the empty stretches that were left out to save space. It tries the key for shop consoles first and then the one for developer consoles. The result must begin the way a Windows-style program does.

Only the simple kind of packing that Halo 3's disc uses is supported. For any other kind the tool stops and says so.

### Taking the extra maps from ODST Disc 2

**Understood** · [`extract_one`](../../port/tools/extract-odst-dlc/extract_odst_dlc.c#L404)

The second disc of Halo 3: ODST holds the complete Halo 3 multiplayer, including 13 maps that were sold as downloads. `extract-odst-dlc` takes those maps, their descriptions and their pictures and puts them in the folder where the port looks for extra maps. It reads a disc image or an unpacked folder.

Before a map is copied, [`verify_halo3_map_header`](../../port/tools/extract-odst-dlc/extract_odst_dlc.c#L335) checks that it was made for the retail version of Halo 3. A file that is already there with the right size is skipped, so a second run is quick. The tool also takes the disc's main menu, under another name so that the normal one stays intact. If the disc has no such menu, that is not an error.

Last comes the achievement list. The ODST disc has a larger one, with 79 achievements instead of the original set, and it sits inside the console program. [`extract_spa_from_xex`](../../port/tools/extract-odst-dlc/extract_odst_dlc.c#L620) unlocks only the part that holds it. If any file fails, the tool goes on with the rest but reports failure at the end.
