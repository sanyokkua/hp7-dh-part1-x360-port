# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/hp7dh1.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/<id>/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game hp7dh1 <disc image> game/hp7dh1
tools/build.sh hp7dh1                                        # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh hp7dh1                                         # play this build, with a player folder of its own
```

`GAME_DIR`, `BUILD_DIR` and `DEPS_DIR` move the disc's files, the build and the libraries. The disc's files are only read.

## Tests

```sh
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game
games/hp7dh1/tests/levels_test.sh build/levels-test          # the reader of the level files
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
```

`tests/cpu_test.sh`, `gpu_test.sh`, `shader_test.sh`, `kernel_test.sh`, `audio_test.sh` and `recompiler_test.sh` test one part each.

## Diagnostics

| Variable | What it does |
|---|---|
| `X360_LOG_STDERR=1` | the log goes to the terminal |
| `X360_NO_DIALOG=1` | no dialog boxes |
| `X360_NO_PREPARE=1` | compile graphics when they come up |
| `X360_PICTURE_LOG=1` | pictures on the screen |
| `X360_MOTION_LOG=1` | world steps in each picture; read with `tools/motion_report.py <log>` |
| `X360_PAD="<seconds>:<control>,..."`, `X360_PAD_FILE` | a pad played by a script |
| `HP7DH1_TEST_CLOCK=1` | logs the game's clock against the real time |
| `HP7DH1_TEST_FINISH="<seconds>,..."` | ends the running mission at these seconds of play |
| `HP7DH1_TEST_GOD=1` | the player cannot die |
| `HP7DH1_<setting key>`, for example `HP7DH1_SCALE=2` | sets a settings row at the start |
| `HP7DH1_PLAYER_DIR` | another player folder |
| `HP7DH1_OVERLAY_SCRIPT="<seconds>:<action>,..."`, `HP7DH1_OVERLAY_PAD` | drive the settings menu |
| `HP7DH1_OVERLAY_SHOT=<prefix>` | save pictures of it |
| `HP7DH1_NO_UI=1` | the installer without a window |
| `HP7DH1_IMPORT_ISO`, `HP7DH1_INSTALL_DIR`, `HP7DH1_DATA_DIR` | its disc image, app folder, data folder |
| `HP7DH1_ACTION` | `install`, `rebuild` or `remove` |
| `HP7DH1_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `HP7DH1_STOP_AFTER=<step>` | stop after an install step |

With a throwaway `HOME` the installer refuses `/Applications`: set `HP7DH1_INSTALL_DIR` too.

## Make the installer

```sh
tools/make_dmg.sh <disc image> build/release/hp7dh1   # into build/dmg/; checks that no game code is inside
```

It needs a clean checkout and a build made by `tools/build.sh`.

`installer/installer.json` must name the same version as `VERSION`; `make_dmg.sh` stops while they differ.

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`.
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `HP7DH1_INSTALL_DIR`, play.
5. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
