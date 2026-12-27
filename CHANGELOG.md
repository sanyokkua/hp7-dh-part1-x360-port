# Changelog

## 0.2.0 (2026-12-27)

The port has a new base and draws with Metal. The picture can fill wider screens, and the graphics are prepared before you play. **HDR Output** and **Upscaling** are gone.

### Graphics

- Changed: the game draws with Metal. Vulkan and MoltenVK are removed.
- New: **Aspect Ratio**, with 16:10, 21:9, 32:9 or the shape of your screen. You see more of the world, nothing is stretched. Films and the main menu stay in 16:9.
- Improved: the graphics are prepared before you play, so the picture no longer stops while they are made.
- Improved: **Resolution Scale** goes up to 5x. A saved 1.5x becomes 2x.
- Improved: **Anti-Aliasing** now draws the scene itself with more detail at the edges (2x or 4x). It is off until you choose it.

### Settings

- New: **Picture Look**, **Contrast**, **Gamma**, **Saturation** and **Warmth**.
- Improved: the game pauses while the settings menu is open.
- New: **FPS Corner** and **FPS Size** place the FPS numbers.
- Changed: **Show FPS** shows the pictures a second and the slowest of them in milliseconds. The CPU and GPU times are gone.
- Changed: some settings have new names. **Internal Resolution** is now **Resolution Scale**, **Gameplay Frame Rate** is **Frame Rate**, **Performance Overlay** is **Show FPS**.
- Removed: **HDR Output**, **Upscaling**, **Mipmaps**, **Xbox 360 Display Gamma**, the 1.5x step, **Check for Updates** and **Save Bug Report**. Mipmaps and the console's gamma are now always on.

### Saves

- New: your saves and settings of version 0.1 are copied at the first start.

### Installer

- Changed: a new installer. It also updates (**Rebuild**) and removes (**Remove**) the game.

### Technical

- Changed: the port has a new base, the porting kit's own Xbox 360 code.
- Changed: the project is now under the MIT license. Version 0.1 stays under GPL-3.0-or-later.

### Before you update

- These settings are gone: **HDR Output**, **Upscaling** and the 1.5x step. If you need them, keep version 0.1.
- **Anti-Aliasing** starts at **Original**, whatever you chose before.

### How to update

- Open the new installer and choose your disc image again. It takes the place of version 0.1.
- At its first start the game copies your saves and settings of version 0.1. The old files stay where they are.

### Good to know

- Your old **Brightness** is now in **Gamma**, and **Master Volume** can show a lower number than before. Picture and sound stay about the same.
- If you had version 0.1, **Remove** leaves the folder `game/`, about 6.8 GB. The new version uses this folder too: delete it by hand only after **Remove**.

## 0.1.1 (2026-11-28)

- The help under Settings > Display > Gameplay Frame Rate no longer mentions a Frame Rate setting that the menu
  doesn't have.
- Updated the port's runtime to the latest version (from the Deathly Hallows – Part 2 port) for better stability.

## 0.1.0 (2026-11-28)

First release: *Harry Potter and the Deathly Hallows – Part 1* (USA Xbox 360 disc), built on your Mac from your own disc
image by the installer.

- Plays from a new game through the sky chase, the Burrow and the wedding, London and Grimmauld Place to the Forest of Dean, with saving and Continue.
- The game's own 30 fps, or 60 fps (Settings > Display > Gameplay Frame Rate).
- Up to 3x the console's resolution, anti-aliasing, HDR, brightness.
- Start or Back skips a cutscene.
- A settings menu over the game: Back + Start, F1 or Cmd+,.
- Controllers (Xbox, PlayStation, MFi) and the keyboard.
- Lens flares and night shadows are right (no flares through walls, no sliding shadows); less pop-in at the Burrow.
- Loading and saving work; US English text; music and sound effects play.
- Known limits: heavy scenes run below 60 fps at 2x on an M1 Pro (1x holds 60); Kinect mode isn't ported; the chapters after the Forest of Dean's substation aren't tested.
