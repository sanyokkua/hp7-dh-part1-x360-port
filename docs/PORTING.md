# DH1 port log

Harry Potter and the Deathly Hallows – Part 1 (Xbox 360, USA) on the SpeedBreaker runtime, step by step.

## 0. Import

Forked 2026-11-27 from `hp6-hbp-x360-port` (Harry Potter and the Half-Blood Prince, Xbox 360) at commit `5264234`, by
`git archive` into a new folder: fresh history, no `.git`. The Half-Blood Prince log (that repository's
`docs/PORTING.md`) explains the runtime pieces this port reuses.

The identity changed:

- `SB_GAME` `hp6` -> `hp7` (`SB_GAME_HP7`, `SB_VERSION_HP7`); title 454107FA -> 454108F9; `default.xex` SHA-256
  `6501874d…b335471e` (media ID 17BE1865, linked exe `Game_FINAL.exe`).
- Program and `OUTPUT_NAME` `hphbp` -> `hpdh1`; bundle `io.github.sanyokkua.hp7dh1` (installer `….hp7dh1.installer`);
  Windows exe `HP7-DH1`; `SB_FILE_PREFIX` `hp7-dh1` (also the Linux folder and the bug-report zip names).
- The player folder `~/Library/Application Support/Harry Potter and the Deathly Hallows - Part 1` (ASCII hyphen in
  paths); display title with an en dash; `kPickedSubfolder` "Deathly Hallows Part 1 Game"; DMG
  `Harry-Potter-Deathly-Hallows-Part-1-<version>.dmg`.
- GitHub repository `sanyokkua/hp7-dh-part1-x360-port`; `SB_HAS_RELEASES 0` (Check for Updates is off until the first
  release).
- Paths: `game-hp7/`, `ppc-hp7/`, `config/hp7/hp7.toml` (the folder is made when the disc is surveyed),
  `manifest_hp7.inc`, `import_stubs_hp7.cpp`, `scripts/recomp_hp7.sh`, `build/hp7`. Installer variables `HP7_*`; the
  runtime's `NFSMW_*` variables keep their names.
- Theme: silver `#C4C9CE` strokes, antique gold `#B8862E` fills.
- `runtime/install/manifest_hp7.inc` and `runtime/kernel/import_stubs_hp7.cpp` were deleted with the HBP ones: they are
  regenerated from this disc (`scripts/gen_install_manifest.py`, `scripts/gen_import_stubs.py`). The runtime does not
  build until the manifest exists.
- `survey/games.py` still has only the `hp6` entry; an `hp7` one is needed before `SB_GAME=hp7` survey scripts work.
- The CHANGELOG heading is `## v0.1.0 (unreleased)`: the build and `tests/game_identity_test.cpp` read the
  entry as `## v<VERSION>`.

The Half-Blood Prince hooks were removed. DH1 is EA Bright Light's engine, not EA UK's, so the HBP addresses
(`GetExitCodeThread`, the present interval and scheduler, `EndTiling`) mean nothing here. What each did, and where it
lives in the HBP repository, is in `runtime/game/hp7/README.md`. Every `runtime/game/*.h` interface answers "off" from
`runtime/game/hp7/game_stubs.cpp`. Settings > Display > Gameplay Frame Rate is hidden (and forced to its default) until
a DH1 frame-time hook exists.

## 1. Disc / survey

## 2. Recompile

## 3. Boot / hooks

## 4. Fixes

## 5. Verified

## 6. Open
