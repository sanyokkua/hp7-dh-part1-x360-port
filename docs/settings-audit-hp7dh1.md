# Settings audit

Status: 2026-12-26, version 0.2.0. A new player starts with Resolution Scale 2x, Anisotropic Filtering 4x, Sharpening 25% and the keyboard beside a controller.

One row per row of the settings menu (`engine/x360/host/rows.cpp`, `games/hp7dh1/game.cpp`, the menu's own rows in
`overlay/core/overlay_core.cpp`). A row is `proven` when its effect was seen in this game: a picture, a log line, a measurement.
`partial`: say what is missing. `not tried`: no proof yet.

| Page | Row | What it does in this game | How proven | Status |
|---|---|---|---|---|
| Graphics | Display mode | window or full screen | 2026-12-26: full screen in the timed runs, window in the others. Missing: changing it in play | partial |
| Graphics | VSync | shows a picture only when the screen is ready | The row changes in the game's menu. Missing: its effect | partial |
| Graphics | Aspect Ratio | shows more at the sides or above and below; films and the main menu keep 16:9 | 2026-12-25: the same room in Grimmauld Place at 21:9 and 16:10, the door has the same shape in both. 2026-12-26: the wedding tent at 16:9, 16:10 and 21:9 (README). Screen and 16:10 chosen in the game. Missing: 32:9 | partial |
| Graphics | Resolution Scale | draws the game at 1x to 5x | 2026-12-25: a captured frame drawn again at 3x (see below); runs at 2x through the lessons and the first fight. 3x timed in play (below). Missing: 4x and 5x in play | partial |
| Graphics | Anti-Aliasing | more samples for each pixel of the scene; the first level has one on the console | 2026-12-25: one captured frame of the sky chase drawn with 1 and 4 samples differs (PSNR 40.9 dB). Missing: the row used in the game, 2x, an enlarged A/B by eye | partial |
| Graphics | Anisotropic Filtering | sharper surfaces at a slant | 2026-12-26: changed from 4x to 16x in the game, played on with 16x. Missing: an A/B picture | partial |
| Graphics | Sharpening | crisper edges in the finished picture | Measured in the window test only: steeper edges, no rims. 2026-12-26: 25% to 100% in the game, played on with 100%. Missing: an A/B picture | partial |
| Graphics | Picture Look | ready-made colors | 2026-12-26, in the menu over the paused sky chase: Cool made the whole picture colder; Original gave the first values back | proven |
| Graphics | Brightness | lighter or darker | 2026-12-26, in the menu over the paused sky chase: +10 made the picture lighter by about 22 of 255; +0 gave the first values back | proven |
| Graphics | Contrast | light against dark | 2026-12-26, in the menu over the paused sky chase: 110% made the dark picture darker; 100% gave the first values back | proven |
| Graphics | Gamma | middle tones | 2026-12-26, in the menu over the paused sky chase: 110% made the middle tones lighter; 100% gave the first values back | proven |
| Graphics | Saturation | strength of colors | 2026-12-26, in the menu over the paused sky chase: 120% moved the colors apart; 100% gave the first values back | proven |
| Graphics | Warmth | orange or blue | 2026-12-26, in the menu over the paused sky chase: +20 gave more red and less blue; +0 gave the first values back | proven |
| Graphics | Frame Rate | 60 lets play draw 60 pictures a second instead of 30; films stay at 30 | 2026-12-25, runs at 60 and 1x: pictures counted every ten seconds, films and menu 30, sky chase 60. Frame times and other levels: [log](PORTING-hp7dh1.md), sections 5, 8 and 13. Missing: the game's speed compared at 30 and 60 | partial |
| Graphics | Show FPS | two numbers in a corner | 2026-12-26: switched on in the game. Missing: the numbers compared with the log | partial |
| Graphics | FPS Corner | their corner | 2026-12-26: all four corners chosen in the game. Missing: a picture of each | partial |
| Graphics | FPS Size | their size | 2026-12-26: Small chosen in the game. Missing: a picture of each size | partial |
| Sound | Master Volume | volume of the game | not tried | not tried |
| Sound | Mute | no sound | not tried | not tried |
| Sound | Mute in Background | silence while another app is in front | not tried | not tried |
| Controls | Vibration | rumble | 2026-12-26: On, felt in play with a PS4 controller over Bluetooth. Missing: Off | partial |
| Controls | Stick Dead Zone | ignores small stick movements | not tried | not tried |
| Controls | Trigger Dead Zone | ignores the start of the triggers | not tried | not tried |
| Controls | Keyboard as Controller | when the keyboard plays | not tried | not tried |
| Controls | Test controller and keys | shows the input | not tried | not tried |
| Controls | Keyboard keys | default keys | not tried | not tried |
| Other | Game files, Saves, Logs | open the folder in Finder | not tried | not tried |
| Other | About | version and credits | not tried | not tried |
| Other | All settings | reset to default | not tried | not tried |

## Resolution Scale

Base render size at 1x: 1152×720, shown as 16:9, measured on 2026-12-25 from a captured frame of the sky chase. The menu names
the steps by the shown size (1280×720 at 1x).

| Scale | Size drawn | Proven | Frame time |
|---|---|---|---|
| 1x | 1152×720 | captured frame, 2026-12-25 | not measured |
| 2x | 2304×1440 | in the game, wedding and cafe at 60, 2026-12-26 | under 16.7 ms |
| 3x | 3456×2160 | in the game, three places, 2026-12-26 ([log 13](PORTING-hp7dh1.md#13-speed-and-sound)) | 17.5 to 21.3 ms |

Resolution Scale and Anti-Aliasing are read at the start; the other rows apply at once. Rows that this port does not offer
because the game has no hook for them: Bloom, Motion Blur, Detail Distance, Ambient Occlusion.
