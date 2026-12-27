# Troubleshooting

## Installing

| Problem | What to do |
|---|---|
| macOS says the installer cannot be opened | Allow it once: see [macOS blocks the installer](#macos-blocks-the-installer) |
| macOS says the file is damaged | Delete it and download it again from [Releases](https://github.com/sanyokkua/hp7-dh-part1-x360-port/releases/latest) |
| Command Line Tools are missing | Open Terminal, type `xcode-select --install`, wait until it finishes, press **Try again** in the installer |
| The installer refuses your disc image | It must be a supported version: see "Supported discs" in the [game notes](games/hp7dh1.md#supported-discs) |
| Not enough disk space | Free the amount the installer asks for |
| The installation stops with an error | Press **Try again**. If it stops again, press **Copy details** and report it |

### macOS blocks the installer

The installer is not checked by Apple, so macOS blocks it the first time. Do this only with a file from this project's
[Releases](https://github.com/sanyokkua/hp7-dh-part1-x360-port/releases/latest) page. The picture is an example: your installer has another name.

1. Open the installer once and close the message with **Done**.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**. Click **Open Anyway** next to the installer's name.

   <img src="screenshots/macos/1-privacy-and-security.webp" width="480" alt="The Security section of Privacy & Security, with Open Anyway next to the blocked installer">

3. macOS asks once more. Click **Open Anyway**.

   <img src="screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

4. Confirm with Touch ID or your Mac password. The installer opens, and macOS does not ask for this copy again.

   <img src="screenshots/macos/3-touch-id-or-password.webp" width="260" alt="macOS asks for Touch ID or an administrator's password">

You do not need to change **Allow applications from**.

## Playing

| Problem | What to do |
|---|---|
| The game starts with a black picture and a bar, "Preparing the graphics for this Mac" | Wait. It comes once after an update of macOS or another choice of **Anti-Aliasing**: 44 to 83 seconds on an M1 Pro, longer on a busy Mac ([more](player-guide.md#picture-and-speed)) |
| The game runs slowly | Lower **Resolution Scale** or **Anti-Aliasing** in the settings menu, or set **Frame Rate** to 30 |
| The controller does nothing | Check it in the settings menu: **Controls > Test controller and keys** |
| The settings menu does not open with F1 | On a MacBook press **fn+F1**, or use **Cmd+,** |
| A setting made things worse | **Other > All settings > Reset to default** |
| "The game's files are not installed." | Open the installer and choose **Rebuild**, or choose your disc image again |

## Known issues

| What you see | When | What to do |
|---|---|---|
| Fewer than 60 pictures a second | **Frame Rate** 60 with **Resolution Scale** 3x on an M1 Pro (47 to 57) | Choose 2x |
| Fine dark stripes on a coat or a sleeve | Now and then, at 30 and 60; cause unknown | Nothing |
| A picture stops for a moment, once | Graphics that were not prepared before | Nothing |
| Kinect missions do not work | Kinect mode is not part of the port | Nothing |
| Other regions' discs are refused | Only the USA version is supported | Use a USA disc |

**Not tested:**

- the missions as a player plays them, after the first eight minutes. Up to Grimmauld Place a test switch ended them; later chapters were only started and seen for a minute each;
- **Anti-Aliasing** 2x and 4x, and **Resolution Scale** 4x and 5x, in play;
- the keyboard in play, two controllers at once, and unplugging a controller in play;
- saves made by version 0.1.1 later than the first minutes of the game;
- a start after a real update of macOS.

## Logs and reports

1. Write down what you did, what you expected and what happened.
2. Open the logs: settings menu, **Other > Logs**. The game's log is `hp7dh1.log`; earlier runs end in `.1` to `.5`. The installer
   writes a file named `install-` with the date and time.
3. Open an [issue](https://github.com/sanyokkua/hp7-dh-part1-x360-port/issues) with the port's version, your Mac, the macOS version, a screenshot and the log.

Read the log before you attach it: it can contain folder names of your Mac. Never attach game files.
