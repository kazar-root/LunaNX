# LunaNX 4.0.0 — Nintendo Switch 2 and an on-screen keyboard for games

A new version: LunaNX 4.0.0 runs on Nintendo Switch 2 as well as Switch, and its on-screen
keyboard works in games. Created by **KazaR-RooT**.

## Which file?

- **LunaNX.nro**: Nintendo Switch, Switch OLED and Switch Lite.
- **LunaNX-Switch2.nro**: Nintendo Switch 2. Copy it to **sdmc:/switch/LunaNX/LunaNX.nro**.

The two consoles need different files: the Switch 2 version is built with another homebrew
library (libounce) and draws with Vulkan instead of deko3d.

## New

- **Nintendo Switch 2 version.** 1080p stream by default, 720p in **Settings › Stream
  resolution**. HOME Menu shortcuts are not available on Switch 2.
- **30 FPS by default** on both consoles, the most stable choice. 4.0.0 switches every console
  to 30 FPS once; **60 FPS** is in **Settings › Frame rate**, and is kept once chosen.
- **An on-screen keyboard that works in games**, the same as LunaONE's. Games such as
  Fallout 4 ask you to type a name or other details during play. Press **L + ZL + R + ZR**
  together: a keyboard in your language appears over the game, and each key reaches the game
  as soon as it is typed. **A** types, **B** deletes, **X** is a space, **Y** is Shift, **+** sends Enter and
  closes it. On the console's screen, tap the keys. **Settings › Virtual keyboard** turns it off
  for games that use that combination.
- **Previous and next pages beside PLAY**: **‹ 10 previous** and **10 next ›** turn the
  library's pages, as in LunaONE.
- **Settings › Rumble strength**: High or Low.

<p align="center">
  <img src="https://raw.githubusercontent.com/kazar-root/LunaNX/main/docs/screenshots/v3/fallout4-keyboard.jpg" width="80%" alt="The on-screen keyboard over Fallout 4 GOTY on a Nintendo Switch">
</p>
<p align="center"><sub>The on-screen keyboard in Fallout 4 GOTY on a Nintendo Switch.</sub></p>

## Fixed

- **The D-pad no longer acts as a stick.** Until 3.1.3 it also pushed the left stick, which
  some games read as stick movement (reported on a Switch Lite). It now sends only its arrows.
  **Settings › D-pad as left stick** (off by default) makes it push the left stick for games
  that ignore the D-pad.
- Controllers no longer rumble faintly at startup.

## Thanks

Thanks to Zak Thompson, who gave me the idea and the Switch 2 port (pull request #7).

## Install or update

1. Download the file for your console (see above) and copy it to
   **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Start LunaNX from the Homebrew Menu in application mode. Your session and settings are kept.
