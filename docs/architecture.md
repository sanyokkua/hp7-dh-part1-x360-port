# Architecture

How the port works. Building it: [Development](development.md). Facts about the game: [game notes](games/hp7dh1.md).

## In short

The game's program was written for the Xbox 360. The installer translates it once into C++ and compiles it for the Mac. A runtime
answers what the program asks of the console: memory, files, threads, graphics, sound and controllers. It draws with Metal. A few
hand-written hooks change what a Mac needs. There is no virtual console.

## From your disc to the app

Once, when the player installs:

```mermaid
flowchart LR
    ISO["disc image<br/>(Xbox 360)"] -->|"check, copy"| GAME["the disc's files"]
    GAME -->|"default.xex"| RC["XenonRecomp<br/>(built on your Mac)"]
    RC --> SRC["the program as C++"]
    SRC --> CLANG["clang<br/>(Command Line Tools)"]
    KIT["from the installer: runtime,<br/>settings menu, libraries"] --> CLANG
    CLANG --> APP["the app"]
    GAME -->|"title picture"| APP
    GAME -->|"shaders in the level files"| PIPE["prepared Metal pipelines"]
    APP --> PIPE
```

## While you play

```mermaid
flowchart TB
    INPUT["controller, keyboard"] --> MENU["settings menu"]
    INPUT --> CODE["the game's program<br/>and hooks (its own threads)"]
    CODE --> SYS["kernel: memory, files, threads, time"]
    CODE -->|"command list"| GFX["graphics thread<br/>Xenos on Metal"]
    CODE --> SND["sound mixing, XMA decoder"]
    GFX --> PIC["picture thread"]
    MENU --> PIC
    PIC --> SCREEN["screen"]
```

The program's threads run as Mac threads. One thread reads the graphics command list. The picture has its own thread, and the menu
is drawn over it.

## Parts

| Part | Where | What it does |
|---|---|---|
| Translator | `tools/recomp/` | XenonRecomp with changes, and the analysis that finds the functions |
| Processor | `engine/x360/cpu/` | what the translated code needs |
| Kernel | `engine/x360/kernel/` | memory, files, saves, threads, time, system calls |
| Graphics | `engine/x360/gpu/` | the console's graphics chip on Metal |
| Sound | `engine/x360/audio/`, `third_party/ffmpeg/` | output and the XMA decoder |
| Host | `engine/x360/host/` | window, controllers, settings rows, player folder |
| Game | `games/hp7dh1/` | settings table, hooks, recompiler settings, level file reader, draw states |
| Settings menu | `overlay/` | the menu over the game |
| Installer | `installer/`, `mac/` | the installer app and what it runs on your Mac |

A kernel function that the runtime lacks answers 0 and logs its name once.

The level files hold the shaders but not the states they are drawn in. `games/hp7dh1/shaders.cpp` says what each technique draws
with, so the pipelines can be built from the player's disc.

The installer prepares these pipelines. The game does it itself, before the first logo, when macOS, the program or the **Anti-Aliasing**
choice is another since.

The files listed in `kit.lock` are the porting kit's and are the same in every port. Where the runtime comes from:
[PROVENANCE.md](../engine/x360/PROVENANCE.md).

## Different from the console

- **Frame Rate** 60 shows twice as many pictures in play. Movies keep 30.
- Kinect mode is not ported.
- The game pauses while the settings menu is open.
