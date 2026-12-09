# LunaNX 4.2.0 — A keyboard you can resize, move and see through

LunaNX 4.2.0 brings the on-screen keyboard of LunaONE V1.6 to Switch and Switch 2. Created by
**KazaR-RooT**.

## Which file?

- **LunaNX.nro**: Nintendo Switch, Switch OLED and Switch Lite.
- **LunaNX-Switch2.nro**: Nintendo Switch 2. Copy it to **sdmc:/switch/LunaNX/LunaNX.nro**.

The two consoles need different files: the Switch 2 version is built with another homebrew
library (libounce) and draws with Vulkan instead of deko3d.

## New

- **Size and opacity of the on-screen keyboard.** In game, with the keyboard open
  (**L + ZL + R + ZR**), **ZL** / **ZR** make it smaller or larger (40 % to 100 %) and
  **L** / **R** less or more opaque (20 % to 100 %): the game shows through it, and the
  letters of the keys stay readable. On the console's screen, the **−** and **+** beside the
  line of text do the same.
- **Move it with a finger.** Hold the line of text or the edge of the keyboard for 3 seconds:
  a purple bar fills, then the keyboard follows your finger. It stays where you leave it.
- **Symbols and accented letters.** **L3** or the **@#&** key shows two pages of symbols;
  **ABC** brings the letters back. **−** now closes the keyboard, and **+** still sends Enter
  and closes it.
- **Settings › On-screen keyboard size**, **On-screen keyboard opacity** and **On-screen
  keyboard position** keep what you chose in game; **Default** puts the keyboard back at the
  bottom.

The same keyboard, and a new editor for the virtual gamepad, arrive on computers, phones, TVs
and Anbernic handhelds in [LunaONE V1.6](https://github.com/kazar-root/LunaONE/releases/tag/V1.6).

## Install or update

1. Download the file for your console (see above) and copy it to
   **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Start LunaNX from the Homebrew Menu in application mode. Your session and settings are kept.
