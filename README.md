<p align="center"><img src="docs/screenshots/hp7dh1/logo.webp" alt="Harry Potter and the Deathly Hallows Part 1 title screen" width="640"></p>

# Harry Potter and the Deathly Hallows - Part 1 for Mac

*Harry Potter and the Deathly Hallows - Part 1* (Xbox 360, 2010) as a native app for Apple Silicon Macs.

**[Download](https://github.com/sanyokkua/hp7-dh-part1-x360-port/releases/latest)** · [Install](#install) · [Controls and settings](#controls-and-settings) · [Player guide](docs/player-guide.md) · [Problems?](docs/troubleshooting.md)

More games ported to the Mac are on this site: **[Mac Game Ports](https://sanyokkua.github.io/porting-kit/)**

> [!IMPORTANT]
> This is an unofficial fan project, made in free time. No game files are included: you need your own copy of the game.

| | |
|---|---|
| Game | Harry Potter and the Deathly Hallows - Part 1 |
| Developer, publisher | EA Bright Light; Electronic Arts |
| Year, genre | 2010, action-adventure |
| Ported from | Xbox 360, USA disc |
| Runs on | Macs with Apple Silicon (M1 or newer), macOS 15 or newer |
| Status | **Partly tested**, version 0.2.0: the first eight minutes of the story; later chapters were started and seen for a minute each |

## About

This is the game of the first part of the seventh story. You play as Harry, cast spells and fight
Death Eaters.

This port turns the original Xbox 360 program into a Mac program. It is not an emulator. An installer on your Mac builds the game
from your own disc image.

What is added:

- 60 pictures a second in play, or 30 as on the Xbox 360; movies stay at 30;
- up to 5 times the original resolution;
- wider or taller pictures (16:10, 21:9), smoother edges;
- picture settings: colors, brightness, contrast, gamma, sharpening;
- a settings menu over the game;
- any controller that macOS supports, or the keyboard.

The project is worked on when there is free time, so answers and fixes can take a while.

## Screenshots

| | |
|---|---|
| ![The main menu with Continue Game chosen](docs/screenshots/hp7dh1/06-menu-main.webp) | ![Harry in the sidecar, racing through a road tunnel](docs/screenshots/hp7dh1/01-gameplay-tunnel-chase.webp) |
| Main menu | The chase through the tunnel |
| ![The Burrow at night with the lit wedding tent](docs/screenshots/hp7dh1/02-gameplay-the-burrow.webp) | ![A fight in the cafe in London](docs/screenshots/hp7dh1/03-gameplay-cafe-fight.webp) |
| The Burrow | Fight in the cafe |
| ![A dark hall in Grimmauld Place](docs/screenshots/hp7dh1/04-gameplay-grimmauld-place.webp) | ![A street in the snow with lit lamps](docs/screenshots/hp7dh1/05-gameplay-godrics-hollow.webp) |
| Grimmauld Place | Godric's Hollow |
| ![The settings menu open over the game, on the Graphics section](docs/screenshots/hp7dh1/07-settings-graphics.webp) | |
| Settings menu | |

**The macOS security warning.** It comes once, when you open the installer ([what to do](docs/troubleshooting.md#macos-blocks-the-installer)). The picture is an example: your installer has another name.

<img src="docs/screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

**Resolution Scale**, a part of the same moment:

| 1x (original) | 2x | 4x |
|---|---|---|
| ![Harry's glasses at 1x](docs/screenshots/hp7dh1/compare-scale-1x.webp) | ![The same moment at 2x](docs/screenshots/hp7dh1/compare-scale-2x.webp) | ![The same moment at 4x](docs/screenshots/hp7dh1/compare-scale-4x.webp) |

**Aspect Ratio**, the same place. Nothing is stretched; you see more.

| 16:9 (original) | 16:10 | 21:9 |
|---|---|---|
| ![The wedding tent at 16:9](docs/screenshots/hp7dh1/compare-picture-16x9.webp) | ![The wedding tent at 16:10](docs/screenshots/hp7dh1/compare-picture-16x10.webp) | ![The wedding tent at 21:9](docs/screenshots/hp7dh1/compare-picture-21x9.webp) |

## Install

**You need:**

- a Mac with Apple Silicon and macOS 15 or newer;
- your own disc image (ISO) of the **USA** Xbox 360 version. Other versions do not work;
- 7.2 GB of free disk space;
- Apple's free Command Line Tools. The installer tells you if they are missing and how to get them.

**Steps:**

1. Download [`Harry-Potter-and-the-Deathly-Hallows-Part-1.dmg`](https://github.com/sanyokkua/hp7-dh-part1-x360-port/releases/latest/download/Harry-Potter-and-the-Deathly-Hallows-Part-1.dmg), always the newest version, and open it.
   What is new and the checksum: [Releases](https://github.com/sanyokkua/hp7-dh-part1-x360-port/releases/latest).
2. Open the installer in the window that appears. macOS blocks it the first time, because the app is not checked by Apple. Close the message, open **System Settings > Privacy & Security**, scroll down and click **Open Anyway** ([steps with pictures](docs/troubleshooting.md#macos-blocks-the-installer)).
3. Drop your disc image on the window. The installer shows which game it found. Click **Continue**.
4. Check the folders, click **Install** and wait. It takes about 4 minutes on an M1 Pro, longer on a busy Mac.
5. Play. **Harry Potter and the Deathly Hallows - Part 1** is in your Applications folder.

**First start:** the installer has already prepared the graphics (shaders), so the game opens at once. After a macOS update it prepares them again first: 44 to 83 seconds on an M1 Pro, longer on a busy Mac.

To update, download the new installer, open it and choose **Rebuild**. From version 0.1, run the new installer with your disc image instead. To remove the game, open the installer and choose **Remove**. Your saves are kept unless you choose to delete them. More: [Player guide](docs/player-guide.md#update-and-remove).

## Controls and settings

| Action | Controller (Xbox / PlayStation) | Keyboard |
|---|---|---|
| Move | Left stick | W, A, S, D |
| Look | Right stick | I, J, K, L |
| Cast | Right trigger (R2) | Space |
| Lock on | Left trigger (L2) | Left Shift |
| Talk, accept | **A** (Cross) | F |
| Back | **B** (Circle) | Backspace |
| Patronus | **LB** (L1) | Tab |
| Pause | **Start** (Options) | Return |
| **Open the settings menu** | **Back + Start** (Share + Options) | **F1** or **Cmd+,** |

On a MacBook, press **fn+F1**.

The settings menu opens over the game, and most changes work at once. Each setting has a short explanation.

| Section | What you can change |
|---|---|
| Graphics | full screen, picture shape, resolution, anti-aliasing, sharpening, colors, frame rate, FPS numbers |
| Sound | volume, mute, silence while another app is in front |
| Controls | vibration, dead zones, keyboard, your own keys, a controller test |
| Other | open the folders with game files, saves and logs; reset all settings |

All settings, saves and folders are described in the [Player guide](docs/player-guide.md).

## Known issues

- Dark stripes can show on coats and sleeves now and then. The cause is not known.
- With **Frame Rate** 60, **Resolution Scale** 3x stays below 60 on an M1 Pro (47 to 57 pictures a second). Choose 2x.
- After a macOS update or a new **Anti-Aliasing** choice, one start takes longer: it prepares the graphics.
- Only the first eight minutes of the story have been played; later chapters were just started.

Full list and solutions: [Troubleshooting](docs/troubleshooting.md).

## Build the installer yourself

You need the items from [Install](#install), plus [Homebrew](https://brew.sh).

```sh
git clone https://github.com/sanyokkua/hp7-dh-part1-x360-port.git
cd hp7-dh-part1-x360-port
brew install cmake ninja
/usr/bin/python3 -IB mac/copy_disc.py --game hp7dh1 <your disc image> game/hp7dh1
tools/build.sh hp7dh1
tools/make_dmg.sh <your disc image> build/release/hp7dh1
```

The last command writes the installer (`.dmg`) into `build/dmg/`. More: [Development](docs/development.md).

## What is in this repository

| Folder | What is inside |
|---|---|
| `games/hp7dh1/` | code and settings made for this game |
| `engine/` | the replacement for the Xbox 360: system, graphics, sound, controllers |
| `overlay/` | the settings menu |
| `installer/`, `mac/` | the installer and the steps it runs on your Mac |
| `tools/`, `tests/` | build tools and checks |
| `third_party/` | the sound decoder |
| `docs/` | documentation |

| Document | For |
|---|---|
| [Player guide](docs/player-guide.md) | all controls and settings, saves, folders, update, remove |
| [Troubleshooting](docs/troubleshooting.md) | known issues, solutions, how to report a problem |
| [Architecture](docs/architecture.md) | how the port works |
| [Development](docs/development.md) | build, run, test, release |
| [Game notes](docs/games/hp7dh1.md) | supported disc and checksums, facts about the game, fixes |
| [All documents](docs/README.md) | the full list, with the notes about each game |
| [Changelog](CHANGELOG.md) | what changed in each version |

This port is made with the [porting kit](https://github.com/sanyokkua/porting-kit), shared by all ports in this series.

## Credits

| Project | Author | Used for | License |
|---|---|---|---|
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | hedge-dev and contributors | translating the Xbox 360 program | MIT (its disassembler GPL-2.0-or-later) |
| [Xenia](https://github.com/xenia-canary/xenia-canary) | Ben Vanik and contributors | reading the Xbox 360 program | BSD-3-Clause |
| [simde](https://github.com/simd-everywhere/simde) | simde contributors | vector instructions of the translated program | MIT |
| [FFmpeg](https://ffmpeg.org) | FFmpeg team | decoding the game's sound | LGPL-2.1-or-later |
| [SDL3](https://github.com/libsdl-org/SDL) | SDL team | window, sound, controllers | Zlib |
| [Dear ImGui](https://github.com/ocornut/imgui) | Omar Cornut | drawing the settings menu | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | Google | font of the settings menu | Apache-2.0 |

Full list with license texts: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The project is under the [MIT license](LICENSE). The translator, a build tool of its own, holds one GPL part and one LGPL part. Details: [NOTICE](NOTICE). The license covers this project's code only, not the game.

## Legal notice

This project is not affiliated with or endorsed by Warner Bros., Electronic Arts or Microsoft. Harry Potter characters, names and related indicia are trademarks of Warner Bros. Entertainment Inc. Electronic Arts is a trademark of Electronic Arts Inc. Xbox 360 is a trademark of Microsoft. All other trademarks belong to their owners.

This repository and its downloads contain no game code and no game files. You need your own legally obtained copy of the game. Please do not ask for game files.
