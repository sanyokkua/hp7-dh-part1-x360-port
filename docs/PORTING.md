# DH1 port log

Harry Potter and the Deathly Hallows – Part 1 (Xbox 360, USA) on the SpeedBreaker runtime, step by step.

## 0. Import

Forked 2026-11-27 from `hp6-hbp-x360-port` (Harry Potter and the Half-Blood Prince, Xbox 360) at commit `5264234`, by
`git archive` into a new folder, with fresh history (first commit `2efdd7f`). The Half-Blood Prince log (that repository's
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
- The CHANGELOG heading is `## v0.1.0 (unreleased)`: the build and `tests/game_identity_test.cpp` read the
  entry as `## v<VERSION>`.

The Half-Blood Prince hooks were removed. DH1 is EA Bright Light's engine, not EA UK's, so the HBP addresses
(`GetExitCodeThread`, the present interval and scheduler, `EndTiling`) mean nothing here. What each did, and where it
lives in the HBP repository, is in `runtime/game/hp7/README.md`. Every `runtime/game/*.h` interface answers "off" from
`runtime/game/hp7/game_stubs.cpp`. Settings > Display > Gameplay Frame Rate is hidden (and forced to its default) until
a DH1 frame-time hook exists.

## 1. Disc / survey

The DH1 disc is a different engine from OotP/HBP: EA Bright Light's own (`Game_FINAL.exe`,
`z:\DH\dev\code\libs\{Npc,Entity,Gfx,…}`). It has no `eauk_`, RenderWare, Havok or BIGF `.big` files.

- ISO (USA, En/Fr/De/Es/It): 242 files, 6,856,739,857 bytes, XGD2 (game partition at 0xFD90000). Extract it with
  `tools/extract-xiso/build/extract-xiso -x <iso> -d game-hp7` (the options come before the image name), then rename
  the folder to `files`.
- Contents:
  - Levels: `<prefix>_<level>.bin.gz`, which are raw zlib (`78 DA`), not gzip, each with an `_anim.bin`.
  - Front end: `frontend~frontend*_<lang>.bin.gz`.
  - Audio: Wwise `.pck` (AKPK): `Deathly_Hallows.pck`, `DH1_Streamed.pck`, `DH1_<Language>.pck`.
  - Movies: VP6 (`MVhd`) in `HD/` and `PAL/`.
  - Kinect: `kinect.xex` and `kinect/`.
  - PIRS packages: `AvatarAssetPack`, `database.xmplr`, `nuiidentity.bin.be`, `nxeart`.
  - No `saves/` on the disc.
- `default.xex`: 4,923,392 bytes, SHA-256 `6501874d…b335471e`, title 454108F9, media 17BE1865, version 4,
  encrypted, **basic** compression. XDK 2.0.11775 (HBP 7776), VS2010 (C/C++ 16.0.10224).
- Image 0x82000000–0x825B0000, entry 0x82279740. `.rdata` 0x82000400–0x820A38AC, `.pdata` 0x820A3A00–0x820B5008,
  `.text` 0x820C0000–0x823B4244, `.data` 0x823C0000–0x82500138, `.XBMOVIE` (12 bytes), `.reloc` up to 0x825612D8.
- 174 imports (43 XAM), none new against the earlier ports. 9 are not implemented by the runtime and are stubbed in
  `import_stubs_hp7.cpp`: `KeInitializeDpc`, `KeInsertQueueDpc`, `MmMapIoSpace`, `NtReadFileScatter`,
  `ObCreateSymbolicLink`, `ObDeleteSymbolicLink`, `RtlFreeAnsiString`, `RtlUnicodeStringToAnsiString`,
  `XexGetProcedureAddress`. Implement each one when the game is seen calling it.
- The install manifest (`manifest_hp7.inc`) has 240 files and 6,845,974,125 bytes (`$SystemUpdate` is left out).
  `kinect.xex` and `kinect/` stay in it, so the disc check covers the whole disc; Kinect mode is not ported.
- CRT helpers (xexsurvey byte patterns): savegprlr 0x82355860, restgprlr 0x823558B0, savefpr 0x82355EE0,
  restfpr 0x82355F2C, savevmx 0x8235AD40 / 0x8235ADD4, restvmx 0x8235AFD8 / 0x8235B06C.
- `tools/xexsurvey` is built by hand. Its compile line is in §2.

## 2. Recompile

`tools/xexsurvey`:

```
X=tools/XenonRecomp; clang++ -std=c++20 -O2 -include cstdlib -I$X/XenonUtils -I$X/thirdparty/fmt/include -I$X/thirdparty \
  survey/xexsurvey.cpp $X/build/XenonUtils/libXenonUtils.a $(find $X/build -name '*.a' ! -name libXenonUtils.a) -o tools/xexsurvey
```

- **XenonAnalyse found 0 jump tables** at first. VS2010 builds the address as `lis` / `slwi` / `addi` / `lwzx`, with
  the index shift between the two halves, and puts `nop`s inside the byte and halfword sequences. There are 202
  `bctr`s: 56 absolute tables, 3 halfword-offset, 2 byte-computed, and the rest are pointer calls.
  - XenonRecomp patch **0016** fixes this: the match skips `nop`s, there are two shift-first patterns, and
    `ReadTable` finds each `lis`/`addi` pair by instruction. Now 60 tables are found;
    `find_missing_tables.py` adds the last one (its bounds check is too far back).
  - OotP's and HBP's `switch_tables.raw.toml` are byte-identical with the patch.
- First recompile: 966 FATALs for 18 instructions VS2010 uses and the NFS/HP games didn't:
  - `bdzf`; `addc`, `addme`, `subfze(.)`
  - update loads `lfsu`/`lfsux`/`lfdu`/`lhzu`/`lhzux`/`lhau`/`lbzux`/`lwzux`
  - update stores `sthu`/`sthux`/`stfsux`/`stfdu`
  - `lvehx`

  XenonRecomp patch **0017** adds them.
- `leaf_switch_bounds.py` found 11 leaf functions with jump tables. It cleared the 195 "switch case outside its
  function" and 48 "branch to a non-function start" FATALs.

## 3. Boot / hooks

## 4. Fixes

## 5. Verified

## 6. Open
