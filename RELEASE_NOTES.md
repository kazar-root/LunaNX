# LunaNX 3.1.2 — HOME Menu shortcuts

LunaNX 3.1.2 puts your Luna games in the **HOME Menu**: each one gets its own icon, made from
its cover, and starts straight in LunaNX. Created by **KazaR-RooT**; thanks to **@sdiraimondo**
for the idea.

## New: put a game on the Switch HOME Menu

You can now add any Luna game to the **HOME Menu** of your Switch, as its own icon made from
its cover. Selecting that icon starts LunaNX straight on the game: no library to browse.

**How to create a game shortcut**
1. Open LunaNX and, in the library, move to the game you want so that it is selected.
2. Go up to the **Main menu** button (top left) and press **A**.
3. Choose **Create a shortcut**, then **Create**.
4. Wait a few seconds for **Shortcut created**, then press **HOME**: the game's icon is in the
   HOME Menu.

From then on, select that icon in the HOME Menu: LunaNX opens, signs you in and starts the game.

**A shortcut for LunaNX itself:** in step 3, choose **Add LunaNX to the HOME Menu** instead.
That icon always starts LunaNX as an application, with all of the console's memory, without
holding **R** on a game.

**Good to know**
- Shortcuts are small homebrew forwarders installed on the SD card. Like every forwarder, they
  need **Atmosphère with signature patches**.
- Keep **LunaNX.nro** at **sdmc:/switch/LunaNX/LunaNX.nro**: the shortcuts start it from there.
- To remove a shortcut, delete it like any software: **System Settings → Data Management →
  Manage Software**.

Thanks to **@sdiraimondo** for the idea. Everything else is unchanged from 3.1.1.

## Install or update

1. Download **LunaNX.nro** and copy it to **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Launch through the Homebrew Menu in **application mode**: hold **R** while opening a game, or
   use the LunaNX icon once you have added it to the HOME Menu.

Saved sessions and settings are kept when replacing the NRO. Keep LunaNX.nro at
**sdmc:/switch/LunaNX/LunaNX.nro**: the shortcuts start it from there. To leave a game, press
**ZL + ZR + −** together, or **Ctrl + Alt + Shift + Q** on a keyboard.

## Validation and integrity

Tested on a Switch: game shortcuts are created in the HOME Menu and start their game in LunaNX.
The source/NRO integrity check passes (`scripts/provenance.py verify`).

SHA-256 of **LunaNX.nro**:

```text
7d134cbd967498acd7305ed59d7cd14f3b3c22d170e7ceca6cf5bd50e8f2584b
```

**Downloads:** LunaNX.nro.
The exact corresponding source is available from this **v3.1.2** tag and GitHub's source archives.
Changes since 3.1 are listed in [CHANGELOG.md](https://github.com/kazar-root/LunaNX/blob/v3.1.2/CHANGELOG.md).

**Creator:** KazaR-RooT · **License:** GPL-3.0 ·
[Third-party credits](https://github.com/kazar-root/LunaNX/blob/v3.1.2/THIRD_PARTY_NOTICES.md)
