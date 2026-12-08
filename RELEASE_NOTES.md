# LunaNX 4.1.0 — Video optimization and stick sensitivity

LunaNX 4.1.0 brings the video optimization and stick sensitivity of LunaONE V1.5 to Switch
and Switch 2. Created by **KazaR-RooT**.

## Which file?

- **LunaNX.nro**: Nintendo Switch, Switch OLED and Switch Lite.
- **LunaNX-Switch2.nro**: Nintendo Switch 2. Copy it to **sdmc:/switch/LunaNX/LunaNX.nro**.

The two consoles need different files: the Switch 2 version is built with another homebrew
library (libounce) and draws with Vulkan instead of deko3d.

## New

- **Video optimization, on by default.** Two settings, both **activated by default**, can be
  turned off in **Settings** at any time:
  - **Deblocking filter**: the console decodes the stream in software, and until 4.0.0 LunaNX
    skipped part of H.264's deblocking filter to save time. It now applies the whole filter,
    which removes the blocks that compression leaves on the picture. If a game stutters, turn
    it off in **Settings › Deblocking filter**.
  - **Low latency mode**: each picture is decoded as soon as it arrives. Turned off, the
    decoder works on several pictures at once: more throughput, a little more latency.

  Both take effect at the next game.
- **Settings › Stick sensitivity**: from 25 % to 200 % in steps of 25 % (100 % by default).
  Below 100 % the sticks are slower and more precise, above 100 % faster.

The same settings arrive on computers, phones, TVs and Anbernic handhelds in [LunaONE V1.5](https://github.com/kazar-root/LunaONE/releases/tag/V1.5).

## Thanks

Thanks to **Kronos256**, who found the deblocking filter and low latency combination on
Anbernic handhelds and suggested these settings.

## Install or update

1. Download the file for your console (see above) and copy it to
   **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Start LunaNX from the Homebrew Menu in application mode. Your session and settings are kept.
