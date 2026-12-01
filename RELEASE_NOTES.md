# LunaNX 3.1.1 — Keyboard and mouse, battery fix

LunaNX 3.1.1 adds **USB keyboard and mouse in game** and fixes the battery shown in handheld
mode. Created by **KazaR-RooT**.

## New

- **Keyboard and mouse in game.** Plug a USB keyboard and mouse into the console or the dock:
  they reach the game as on Luna's website, alongside the Joy-Con.
  - Keys follow their place on a US QWERTY keyboard, as games expect for WASD.
  - The mouse cursor shows while the game leaves the pointer free, and hides when the game takes
    over the mouse, as in first-person games.
  - **Ctrl + Alt + Shift + Q** leaves the game.

## Fix

- **The battery reads right.** Open the performance line with **+** and **−** together during a
  game: in handheld mode it now shows the battery level and the estimated time left, and
  « Charging » only when the console is plugged in or docked. Recent Switch firmwares changed
  the layout of the battery details LunaNX read; it now asks the Switch for the charger and the
  battery level directly, as the battery icon of the header already did.

Everything else is unchanged from 3.1, including the search fixes.

## Install or update

1. Download **LunaNX.nro** and copy it to **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Launch through the Homebrew Menu in **application mode**: hold **R** while opening a game.

Saved sessions and settings are kept when replacing the NRO. Keep one copy of LunaNX.nro on
the SD card. To leave a game, press **ZL + ZR + −** together, or **Ctrl + Alt + Shift + Q** on
a keyboard. During gameplay, **+ and −** together still toggle the performance line.

## Validation and integrity

The Switch build has no compiler warnings in LunaNX sources, the keyboard and mouse messages
are checked against the layout of Luna's web client, and the source/NRO integrity check passes.

SHA-256 of **LunaNX.nro**:

```text
f0b7aa7bc0ab2d0ffb4a954ca3c3658f3a3235d277e8a9bc66dcbf573cf624fb
```

**Downloads:** LunaNX.nro.
The exact corresponding source is available from this **v3.1.1** tag and GitHub's source archives.
Changes since 3.1 are listed in [CHANGELOG.md](https://github.com/kazar-root/LunaNX/blob/v3.1.1/CHANGELOG.md).

**Creator:** KazaR-RooT · **License:** GPL-3.0 ·
[Third-party credits](https://github.com/kazar-root/LunaNX/blob/v3.1.1/THIRD_PARTY_NOTICES.md)
