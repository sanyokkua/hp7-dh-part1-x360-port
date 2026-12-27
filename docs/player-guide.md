# Player guide

How to use the port after it is installed. Installing: [README](../README.md#install). Something does not work:
[Troubleshooting](troubleshooting.md).

## Controls

A controller works as on the Xbox 360. Connect it before or while you play.

| Controller (Xbox / PlayStation) | In the game |
|---|---|
| Left stick | move |
| Right stick | look |
| Right trigger (R2) | cast |
| Left trigger (L2) | lock on |
| **A** (Cross) | talk, accept |
| **B** (Circle) | back |
| **X** (Square) | as on the Xbox 360 |
| **Y** (Triangle) | as on the Xbox 360 |
| **LB** (L1) | Patronus |
| **RB** (R1) | as on the Xbox 360 |
| **Start** (Options) | pause; skip a cutscene |
| **Back** (Share) | as on the Xbox 360; skip a cutscene |
| D-pad, stick clicks | as on the Xbox 360 |

The keyboard and a controller work at the same time. You can change this under **Controls** in the settings menu.

| Key | In the game |
|---|---|
| W, A, S, D | move (left stick) |
| I, J, K, L | look (right stick) |
| Space | cast (right trigger) |
| Left Shift | lock on (left trigger) |
| F | talk, accept (**A**) |
| Backspace | back (**B**) |
| R | **X** |
| Q | **Y** |
| Tab | Patronus (**LB**) |
| E | **RB** |
| Return | pause (**Start**) |
| Escape | **Back** |
| Arrow keys | D-pad |
| Z, C | left and right stick click |

To change a key, open the settings menu, choose **Controls**, pick the control, then press the new key.

## Settings menu

| | Controller | Keyboard and mouse |
|---|---|---|
| Open and close | **Back + Start** (Share + Options) | **F1** (**fn+F1** on a MacBook) or **Cmd+,** |
| Choose a section | up / down, then **A** | arrows, then Return, or the mouse |
| Choose a setting | up / down | arrows, or the mouse |
| Change it | left / right | arrows, or click the arrows |
| Go back | **B** | Esc |
| Jump to the sections | **LB** (L1) | Q |
| Jump to **Exit Game** and **Close Menu** | **RB** (R1) | E |

The game gets no input while the menu is open. The game pauses while it is open.

The choices rise from left to right; **Off** or the original stands first. Defaults are in **bold**.

| Section | Setting | Choices | What it does |
|---|---|---|---|
| Graphics | Display mode | Window, **Full Screen** | window or whole screen; Cmd+F switches too |
| Graphics | VSync | Off, **On** | shows a picture only when the screen is ready |
| Graphics | Aspect Ratio | **16:9 (Original)**, Screen, 16:10, 21:9, 32:9 | shows more of the world; films and the main menu keep 16:9 |
| Graphics | Resolution Scale | 1x, **2x**, 3x, 4x, 5x | draws the game with more detail; needs a restart |
| Graphics | Anti-Aliasing | **Original**, 2x, 4x | smoother edges; needs a restart, which [prepares the graphics](#picture-and-speed) again |
| Graphics | Anisotropic Filtering | Original, 2x, **4x**, 8x, 16x | sharper surfaces seen at a slant |
| Graphics | Sharpening | Off (Original), **25%**, 50%, 75%, 100% | crisper outlines and small text |
| Graphics | Picture Look | **Original**, Warm, Cool, Classic, Vivid, Black and White | ready-made colors |
| Graphics | Brightness | -50 to +50, **+0** | lighter or darker |
| Graphics | Contrast | 50% to 150%, **100%** | difference between light and dark |
| Graphics | Gamma | 50% to 200%, **100%** | brightness of the middle tones |
| Graphics | Saturation | 0% to 200%, **100%** | how strong the colors are |
| Graphics | Warmth | -100 to +100, **+0** | towards blue or orange |
| Graphics | Frame Rate | **30 (Original)**, 60 | pictures a second in play; movies stay at 30 |
| Graphics | Show FPS | **Off**, On | pictures a second, and the slowest one in milliseconds |
| Graphics | FPS Corner | **Top left**, Top right, Bottom left, Bottom right | where these numbers stand |
| Graphics | FPS Size | Small, **Medium**, Large | how big these numbers are |
| Sound | Master Volume | 0% to **100%** | volume of the whole game |
| Sound | Mute | **Off**, On | no sound; the volume you chose stays |
| Sound | Mute in Background | **Off**, On | silence while another app is in front |
| Controls | Vibration | Off, **On** | rumble of the controller |
| Controls | Stick Dead Zone | **Original**, 5% to 25% | ignores small stick movements |
| Controls | Trigger Dead Zone | **Original**, 5% to 25% | ignores the first bit of both triggers |
| Controls | Keyboard as Controller | Off, Without a controller, **With the first controller**, As one more controller | when the keyboard plays, and as which player |
| Controls | Test controller and keys | Start test | shows what the game receives; hold **B** or press Esc to end it |
| Controls | Keyboard keys | Reset to default | puts every key back to its default |
| Other | Game files, Saves, Logs | Open | opens the folder in Finder, behind the game |
| Other | About | - | the port's version, license and credits |
| Other | All settings | Reset to default | puts every setting and key back to its default |

## Picture and speed

**Resolution Scale** draws the game with more detail than the original. Above the best step for your display you gain little,
and a slower Mac can lose speed.

| Scale | Picture size |
|---|---|
| 1x (original) | 1280×720 |
| 2x | 2560×1440 |
| 3x | 3840×2160 |
| 4x | 5120×2880 |
| 5x | 6400×3600 |

At **Aspect Ratio** 16:9 the game draws its 3D scene 1152 wide at 1x and stretches it, as on the Xbox 360.

Speed on a Mac with an M1 Pro, full screen, Frame Rate 60, Resolution Scale 3x: 47 pictures a second at the wedding, 48 in the cafe, 57 in Grimmauld Place. 2x holds 60 at the wedding and in the cafe.

**First start:** the installer prepares the game's graphics (shaders), so the first start is as quick as the later ones. The game prepares them
again by itself, once, at the next start after an update of macOS or another choice of **Anti-Aliasing**. The window then shows a bar and
"Preparing the graphics for this Mac", and the menu comes when it is done. This took 44 to 83 seconds on an M1 Pro; a busy Mac takes longer.

## Saving and quitting

The game saves by itself into the folder `saves/`. To quit, choose **Exit Game** in the settings menu, press **Cmd+Q** or close
the window. Progress after the last save is lost.

## Files and folders

The installer accepts a disc image (`.iso`, `.xiso`) or a folder with the disc's files. Before installing you can change where the
app, the game files, the saves and the logs go. **Stop…** during the installation removes what was written.

Everything is in `~/Library/Application Support/Harry Potter and the Deathly Hallows - Part 1/`, unless you chose other places in the
installer. In Finder: **Go > Go to Folder**. The settings menu opens the game files, saves and logs too (**Other**).

| Folder | What is inside |
|---|---|
| `saves/` | your saves. Copy this folder to back them up |
| `player/` | `settings.ini`, the choices of the settings menu |
| `game/` | the files from your disc |
| `logs/` | logs of the game and the installer |
| `cache/` | prepared graphics (shaders); made again at the next start when missing |
| `install.json`, `paths.ini` | where everything was installed. **Rebuild** and **Remove** need them: do not delete them |

## Update and remove

**Update:** download the new installer, open it and choose **Rebuild**. It does not ask for the disc again. Saves and settings
stay. An installer of the same version shows **Reinstall** instead.

**From version 0.1:** run the new installer with your disc image instead. At its first start the game copies your old
saves and settings. The old files stay where they are.

**Remove:** open the installer and choose **Remove**. Your saves and settings stay unless you tick
**Also delete my saves and settings**. If you had version 0.1, **Remove** leaves its `game/` folder (about 6.8 GB), because this installer
did not make it. Delete that folder by hand then, not before: the installed game uses it.

After installing you can delete the `.dmg` file and the installer. Keep your disc image: a new installation needs it. Download the installer again to update or
remove the game.
