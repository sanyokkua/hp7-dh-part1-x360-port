# Game notes: Harry Potter and the Deathly Hallows - Part 1 (Xbox 360)

Facts about this game for developers and AI agents. How each was found: [the log](../PORTING-hp7dh1.md).

## The game

| | |
|---|---|
| Developer, publisher | EA Bright Light; Electronic Arts ([source](https://en.wikipedia.org/wiki/Harry_Potter_and_the_Deathly_Hallows_%E2%80%93_Part_1_(video_game))) |
| Year, genre | 2010, action-adventure ([source](https://en.wikipedia.org/wiki/Harry_Potter_and_the_Deathly_Hallows_%E2%80%93_Part_1_(video_game))) |
| Engine | EA Bright Light's own, with Wwise for sound (porting kit: `docs/engines/ea-bright-light-hp7.md`) |
| Original picture and speed | 1152x720 with one sample a pixel (first level), shown as 1280x720 (16:9); 30 frames per second |
| Files on the disc | 242 files, 6.9 GB: `default.xex`; levels `<name>.bin.gz` (one zlib stream) with `_anim.bin`; sound `.pck`; films VP6 in `HD/` and `PAL/` |

## Supported discs

| Version | Works | Program | SHA-256 of the program |
|---|---|---|---|
| USA (English, French, German, Spanish, Italian), title 454108F9 | yes | `default.xex`, 4,923,392 bytes | `6501874dbfafa238048eb1aaebe1c17d9c5a11f6c9e98fff0f714e64b335471e` |

The installer recognises the disc by the SHA-256 of `default.xex` (`games/hp7dh1/game.json`, `installer/probe.py`). It copies
`default.xex`, `HD`, `PAL`, `kinect` and the other files of the disc. Kinect mode is not ported.

## What is special in this game

- **Frame rate.** The game asks Direct3D for a picture every second screen refresh. With **Frame Rate** 60 a hook changes that to
  every refresh. In play the world follows the exact measured time (read in the code, [log 8](../PORTING-hp7dh1.md#8-the-clock-at-60)).
- **Films.** The film player goes on by one picture each time the game draws, so films keep two refreshes a picture.
- **Shaders.** They are compiled programs in the level files: 408 pairs in 45 effects on the whole disc. No file names the states
  they are drawn in (`games/hp7dh1/shaders.cpp`).
- **Scene.** One sample a pixel, 1200 wide in memory.
- **Text.** US English appears only when the console's region is exactly 0xFF.
- **Saves.** One file, `auto.sav`, in the package `Autosave`.
- **Cutscenes.** The game has no skip of its own; the port adds one ([log 9](../PORTING-hp7dh1.md#9-skipping-a-cutscene)).

More facts, read in the code or seen in runs. They help when something in the runtime changes:

- **Program.** Linked as `Game_FINAL.exe`; media 17BE1865, version 4; image 82000000 to 825B0000, entry 82279740, `.text` 820C0000 to 823B4244.
- **Sound files.** Wwise AKPK: `Deathly_Hallows.pck`, `DH1_Streamed.pck`, `DH1_<Language>.pck`.
- **Memory.** The game sizes its heap 0 from `MmQueryStatistics`: memory of the runtime must not count as the game's. Heap manager 82455DB0; out of memory
  820FA1D0; after a fatal error the game loops in 8226F758.
- **Sound contexts.** XAudio programs its XMA contexts itself, through registers: address of the context array 7FEA1800, kick 7FEA1940, lock 7FEA1A40,
  clear 7FEA1A80. It also reads 7FEA1818, the current context. No hardware loop has been seen.
- **Lit passes** read the pixel's position and face (`param_gen`). Without them round lights slide over the walls of the wedding tent.
- **Sky shaders** set their own texture filters: they go before those of the fetch constant.
- **Shadows.** Three parts of the sun's shadow, each 1024x1024, are drawn one after another into one D24S8 surface (one sample, pitch 1040). Between them the
  game clears it with a rectangle at 4 samples and pitch 520 and one at 1 sample, depth only, with the alpha test left on. Such a draw must count as a
  clear, or each part keeps the shadows of the one before and dark shapes slide with the camera.
- **Language.** `ExGetXConfigSetting` 3/0x000A and 3/0x0009. With French the game loads `DH1_French.pck` and `frontend~frontend_fre_fr.bin.gz`. The only
  setting it reads from the player's profile is 0x10040002, Y inversion.
- **Clocks.** Real time 824A9A10, game time 824A9A60. The interval between pictures is set once, when the device is made (82280BD0).
- **Films.** `E3_logo` and the films `01_` to `06_` belong to the logo and the title, all others to the story.
- **Not faults.** "(A) Talk" stands on the right during the whole chase, as on the console. Close to the camera the white robe at the wedding is
  burnt out: the scene's own lighting.

## Traps

| What happens | Why | What to do |
|---|---|---|
| Crash after 3 to 4 minutes | The program's `memset` (82355E40) has conditional returns; a recompiler that takes them for the end cuts it off | Keep the function whole; compare the function list after a change of the tools |
| Lens flares shine through walls | An answer to a visibility test came late: the game reads it two pictures later | Answer tests within two pictures |
| A level or menu waits for ever | A notification listener must be an object that threads can wait for | Covered by the kit's kernel tests |
| Films run twice as fast | The film player shows one film picture for each game picture | Keep two refreshes a picture while a film runs (`games/hp7dh1/hooks.cpp`) |
| Anti-Aliasing changes nothing | The scene has one sample a pixel | `gpu_options.scene_pitch` (`games/hp7dh1/game.cpp`) |
| A picture stands still while shaders compile | A new scene brings a pipeline that `shaders.cpp` does not foresee | Look for "compiled during play" in the log and widen the rule for that technique |

## Addresses and hooks

Valid only for the program above. How we know: read in the code, seen in a run, or concluded.

| What | Address | How we know |
|---|---|---|
| Interval between pictures: device + 13808, used in | 822853B0 | code (`hooks.cpp`), seen in runs |
| Film player, once for each game picture | 8225D190 | code (`hooks.cpp`), seen in runs |
| Clock of the world, update | 821504A8 | read in the code; hooked for tests (`testing.cpp`) |
| Lens flare tests | 820E25B0 | seen in a run |
| Save loader | 8215A1C0 | seen in a run |
| Lists of Direct3D's worker threads | 8229E5F8, 8229E6B0 | read in the code |
| Direct3D's clear shaders | 8202AEB0, 8202AE88 | read in the code |
| Table of the program's own shaders | 823C8950 | read in the code |
| Shadow margin of the game | 82121D90, 820EF210 | read in the code |
| Developer variables (315 names) | registered by 823A89B0 | read in the code, not tried |
| `setjmp`, `longjmp` | 8235B8D0, 8235B5B0 | code (`recomp.toml`) |

## Fixes

| Problem | Cause | Fix | Log |
|---|---|---|---|
| 30 frames per second only | The interval above | `games/hp7dh1/hooks.cpp`; in a run at 60 and 1x the sky chase drew 60, films and menu 30 | [5](../PORTING-hp7dh1.md#5-frame-rate-60-and-the-films) |
| One unknown instruction, `lvehx` | The recompiler lacked it | Added to the kit's recompiler | [2](../PORTING-hp7dh1.md#2-recompile) |
| Five jump tables not found | A `nop` before the jump | Fixed in the kit's analysis | [2](../PORTING-hp7dh1.md#2-recompile) |

Open: striped dark patches on coats and sleeves ([7](../PORTING-hp7dh1.md#7-striped-dark-patches-on-coats-and-sleeves-open)).
