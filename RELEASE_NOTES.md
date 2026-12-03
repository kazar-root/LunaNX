# LunaNX 3.1.3 — Choose 30 or 60 FPS

LunaNX 3.1.3 lets you choose the frame rate of the stream. Created by **KazaR-RooT**.

## New

- **Settings › Frame rate**: **60 FPS** (default) or **30 FPS (most stable)**.

## Streaming resolution and FPS settings

LunaNX streams in 720p at 60 FPS, and since 3.1.3 you can switch to 30 FPS.

Depending on your Luna subscription and the time of day you play, 60 FPS may work perfectly fine. However, if you want the most stable experience under all conditions and want to avoid frame skipping issues, switch to 30 FPS in **Settings › Frame rate**.

**Recommendation:**
- **30 FPS:** recommended for maximum stability and compatibility.
- **60 FPS:** available for users who want smoother gameplay. Performance may vary depending on your subscription and playing conditions.
- **Resolution:** the Switch decodes the stream in software, so LunaNX stays at 720p. The 2K (1440p) and 4K (2160p) options, anticipating future Amazon Luna support, are in [LunaONE](https://github.com/kazar-root/LunaONE) for computers, phones and TVs.

If you experience frame skipping, switching to 30 FPS is the recommended workaround.

## Also in LunaNX since 3.1.2: HOME Menu shortcuts

Put any Luna game on the Switch HOME Menu: in the library, select the game, go up to **Main menu**
(top left), press **A**, choose **Create a shortcut**, then **Create**. The game's icon then starts
it straight in LunaNX. Shortcuts need Atmosphère with signature patches.

## Install or update

1. Download **LunaNX.nro** and copy it to **sdmc:/switch/LunaNX/LunaNX.nro**, replacing your current version.
2. Launch through the Homebrew Menu in **application mode**: hold **R** while opening a game, or
   use the LunaNX icon once you have added it to the HOME Menu.

Saved sessions and settings are kept when replacing the NRO. Keep LunaNX.nro at
**sdmc:/switch/LunaNX/LunaNX.nro**: the shortcuts start it from there. To leave a game, press
**ZL + ZR + −** together, or **Ctrl + Alt + Shift + Q** on a keyboard.

## Validation and integrity

The source/NRO integrity check passes (`scripts/provenance.py verify`).

SHA-256 of **LunaNX.nro**:

```text
075392f1dc8c0f80bade0f3392b3bdf77029f84dffb529d804b0e53629a1dd52
```

**Downloads:** LunaNX.nro.
The exact corresponding source is available from this **v3.1.3** tag and GitHub's source archives.
Changes since 3.1 are listed in [CHANGELOG.md](https://github.com/kazar-root/LunaNX/blob/v3.1.3/CHANGELOG.md).

**Creator:** KazaR-RooT · **License:** GPL-3.0 ·
[Third-party credits](https://github.com/kazar-root/LunaNX/blob/v3.1.3/THIRD_PARTY_NOTICES.md)
