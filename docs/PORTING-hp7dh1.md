# Harry Potter and the Deathly Hallows - Part 1 port log

What was difficult in this game: the cause, the fix and how it was checked. Facts about the game: [game notes](games/hp7dh1.md). How the
port works: [Architecture](architecture.md). Proof for each setting: [settings audit](settings-audit-hp7dh1.md).

Checked with the USA disc, title 454108F9 (its SHA-256 is in the [game notes](games/hp7dh1.md#supported-discs)), on a Mac with an M1 Pro.

## 1. The disc

All 36 level files and front ends hold 408 pairs of shaders (117 vertex, 268 pixel) and 24 vertex shaders that draw depth alone, in 45
effects. `games/hp7dh1/levels.cpp` reads them; its test covers made-up and damaged files and two real ones.

## 2. Recompile

- One instruction was unknown to the recompiler: `lvehx`, at four places. It is in the kit's recompiler.
- Five jump tables have a `nop` between reading the entry and the jump. The analyser took it for a write of register 0, whose code it is, and
  missed the tables. Fixed in the kit: 62 tables.
- 13,178 functions. 140 jumps through a register have no table: each takes a stored function pointer or an argument.
- `setjmp` has no caller that we could find, `longjmp` has three, in the code for fonts.

## 3. Kernel

The program asks the kernel for 164 functions. `KeInitializeDpc` and `KeInsertQueueDpc` (Direct3D's worker threads) and `MmMapIoSpace` (sound
contexts) are written with tests, but no run has been seen to call them.

## 4. What the levels are drawn with (the prepared pipelines)

The scene is drawn on targets with 8 bits a channel and one sample a pixel; only Direct3D's clears use four samples.

The level files name no states: the record of a pass holds its shaders' sizes and names, the rest is room for the running game. So
`games/hp7dh1/shaders.cpp` says for each technique, and each group of the program's own shaders, what it draws with. That gives 1,888
pipelines for the whole disc. The list holds one sample a pixel and the samples of the **Anti-Aliasing** row alone (`only_chosen_samples`);
another choice prepares again at the next start.

What was easy to miss, each found as "compiled during play" in the log of a run:

- a blended effect with the alpha test, and one that keeps alpha (MainBlend, 07000706);
- the shape of a light, drawn alone, and light added over the picture (82005A60, 01010101);
- the film-like pass with the alpha test (820E5DF0);
- 82007B08 drawn without alpha (Forest of Dean);
- the single point with which a flare asks whether its light can be seen (820083C0). Its vertex shader does not write the coordinates that the
  flare's pixel shader wants, so the pair cannot be built. Each of the program's vertex shaders is prepared for points alone, without a pixel shader.

Checked: a run from the sky chase to Grimmauld Place drew 383 prepared pipelines, a minute in `fd_forestofdean2` 160. None was compiled during play.

The installer prepares the list as its last large step. The game does it itself, with a bar on a black screen before the first logo, when
macOS, the program or the **Anti-Aliasing** choice is another since. Three runs of `--prepare` with nothing
in macOS's shader caches took 83, 46 and 44 seconds, of it up to 24 for reading the level files. In the installer it took 18 to 36 seconds, with
caches that were partly filled. A start with the list in place opens it in 0.15 seconds.

## 5. Frame Rate 60 and the films

The film player goes on by one picture each time the game draws. With **Frame Rate** 60 the hook leaves two refreshes a picture while a film
runs, and the window keeps the same pace. Counted for every ten seconds of a run: logo films, title, menu and the Malfoy Manor film 30
pictures a second, the sky chase 60. Not checked: a jump of the first picture after a film.

## 6. Saves and settings of version 0.1

`engine/x360/host/import_old.cpp` copies them at the first start and leaves the old files as they are. **Master Volume** of 0.1 went by its square, so 85 becomes 70
and sounds the same.

Checked with an installation made by the installer of 0.1.1 (built from the tag `v0.1.1`): settings changed in its menu and a save written there. After the
new installer went over it, Continue Game goes on in the sky chase, 60 pictures and the volume are taken over, and the old files are
unchanged, also after Rebuild and Remove. Not checked: a save of 0.1.1 from later than the first minutes.

## 7. Striped dark patches on coats and sleeves (open)

Now and then whole triangles of Hagrid's coat or Harry's sleeve show fine dark stripes, at 30 and at 60, at 1x and at 2x. It looks like the
shadow of a surface on itself. The cause is not known: the game's own, or ours. Known from the code:

- The shadow map holds back faces only, in three parts of 1024x1024, fixed point with 24 bits. No polygon offset is set.
- The pixel shader (6cf8d1f1e667b611) compares four neighbouring texels with the pixel's depth.
- The game has a margin: 82121D90 gives ShadowBias (0.00005 at the start) and ShadowScale (1) to 820EF210, which adds the margin, times a
  factor for each part, to the projection that the map is drawn with.

Two captured frames of the sky chase drawn again at 2x and 3x show none, so the place that shows them is not caught yet. Next: a captured
frame with stripes, drawn again with the map moved by half a texel and with other margins.

## 8. The clock at 60

Part 2's clock rounds each picture's time down to whole milliseconds and sets itself back to that, so it would run slower at 60 than at 30.
Part 1's does not, read from its code: in play 821504A8 takes the exact time, and only state 17 (82268C50), where the clock follows the sound of a
film, uses the function that writes it back (82150588). Only the step in whole milliseconds (+64) is rounded; one function reads it (822087C8).
So there is no hook. `HP7DH1_TEST_CLOCK=1` logs the clock against the real time: at 60 the total stays within 0.03 %, at 2x and at 3x.

## 9. Skipping a cutscene

The game cannot skip its films, but its function that stops a film with its sound is there (8225CEC8; the developers' ForceMissionComplete uses
it). `hooks.cpp` calls it from 8226BBB0, the state that plays the story's films, when Start or Back is let go. Not in a film's first 30 pictures, and
not when both were down, which opens the settings menu. The logo and the title's films run in other states, so they are not touched.

Checked from New Game: Start at 0.3 s does nothing; at 8 s the film ends in the same picture and the second film begins 0.15 s later. There
Back and Start together, A, B, X and Y do nothing; Back ends the film, and the sky chase starts with its hints. A line near the bottom tells of
the skip for the first five seconds. Not tried: the keyboard, which reaches the game as the same pad, the other films, and the sound at the cut by ear.

## 10. The picture's shape

Three functions: 82116F20 gives a camera of the world its projection (f1 the angle from side to side, f2 the shape) and keeps both, also for
what lies in view; 820EE290, called from 8221B040, does it for the status display and menus; 82121D08 says what the shadow maps must cover, with
the renderer's own shape. Each gets the numbers for the shape wanted, and the window stretches the finished picture. Films and the main
menu, which stands in front of one, keep 16:9 until a camera of the world runs. Seen at 21:9 and 16:10.

## 11. Graphics memory

Two options of the runtime, checked with two captured frames drawn at 3x:

- `large_copies_unread`: the program never reads its full-size pictures back, so they stay in graphics memory. The picture is the same, bit for bit.
- `shadow_pitch` 1040: the shadow maps grow to 2x at most. PSNR against 3x: 70.0 and 59.1 dB, no difference to see.

## 12. The settings menu pauses the game

While the settings menu is open the game gets the console's own message that a system menu is up (`kernel_notify(9)`), and pauses. Checked in the
sky chase: for more than 30 seconds the game's clock did not move, two pictures 12 seconds apart are the same in every pixel, and after
closing the chase went on from the same place.

## 13. Speed and sound

Full screen in front, **Frame Rate** 60, 3x (3456x2160), no anti-aliasing, 4x anisotropic filtering, nothing else running, standing still:

| Place | Pictures a second |
|---|---|
| Wedding tent | 46.9 to 47.7 |
| Cafe, two Death Eaters attacking | 47.7 to 48.0 |
| Lifts of the Ministry | 52 |
| Grimmauld Place, a room with the door open | 56.7 to 57.1 |

At 2x the wedding tent and the cafe hold 60.0. At 3x the graphics chip is the limit: 21.6 ms a picture at the wedding, of it 13.7 for the scene, 3.0 for 20
copies of colour, 2.6 for full-screen passes, 1.7 for shadow maps. Sound: one gap in each run of two minutes; a busy Mac gives more.

## 14. Later chapters

The autosave (`Autosave/auto.sav`) names where Continue starts: the mission at 0x18, the level file at 0x118, the mission again at 0x218, 256 bytes each,
without a checksum. The program's tables have the missions at 823E1190 and the levels at 823E1408. A copy of a save with other names starts any chapter.
A mission must be given the level whose file holds its script names; with another level the player stands on an empty plain or in a bare garden:

| Missions | Level |
|---|---|
| mim1; mim2, mim6; mim3; mim4, mim5 | `mm~whitehall`; `mm~atriumlevel`; `mm~umbridgefloor`; `mm~courtroomlevel` |
| gh1, gh2, gh3; gh4 | `gh_godricshollow`; `bb_bathildabagshots` |
| sd1a, sd3c; sd3b; sd1c, sd2, sd3a | `fd_forestofdean1`; `fd_forestofdean1_b`; `fd_forestofdean2` |
| tgr3; sc1; ma1 | `mf_mixedforest1`; `mf_mixedforest4_snatcher`; `ma_malfoymanor_end` |

Seventeen chapters were started this way at 2x and 60 and seen for a minute each. All load and look right. Up to Grimmauld Place the chapters were
run through with `HP7DH1_TEST_FINISH`, which ends missions by time as the developers' ForceMissionComplete does, and `HP7DH1_TEST_GOD`, which
keeps the player alive. The missions were not played as a player would, after the first eight minutes.

## 15. Lamp glows through people and pillars

With **Frame Rate** 60 and **Resolution Scale** 2x, glows of lamps showed on Harry's back, on a pillar and at a gate (the lifts of `mm~umbridgefloor`, the
cellar of `ma_malfoymanor_end`). Each lamp draws one point and asks how many samples passed (a bracket of two ZPD events, addresses from
0B6B3180 on). The game reads the count once, two pictures later. A count that is not there yet reads as "visible" in Direct3D, and the
graphics chip was more than two pictures behind.

`gpu_options.last_counts_first` answers at once with the last count of the same address, and the real count replaces it when the chip is done. Checked at
both places: the same picture as at 1x and 30, no glow on people, pillars or gates, also in 28 pictures taken 0.15 s apart while the camera turns
quickly. Lamps in the open still glow, as they should: the hanging lamp of `mm~courtroomlevel` and the flare at the left edge in `gh_godricshollow`.
It costs no speed (52 pictures a second at the lifts at 3x, 50 without).

## 16. The installer

Checked from the mounted DMG, each case in a home folder of its own:

- the disc of Part 2 is refused, and no app is made;
- a new installation (218 s) starts, and a new game reaches the first film; Rebuild and Remove keep the save and the settings;
- an installation over version 0.1.1: see [section 6](#6-saves-and-settings-of-version-01). **Remove** then leaves the `game/` folder of 0.1.1
  (6.8 GB): the installer deletes only what it made. After a new installation 1 MB is left;
- **Exit Game** ends the game cleanly each time, without a crash report, and no pipeline was compiled during play.
