<p align="center">
  <img src="resources/img/lunanx_logo.png" width="260" alt="LunaNX 3.1.3 logo">
</p>

<h1 align="center">LunaNX 3.1.3</h1>
<p align="center"><strong>Amazon Luna cloud gaming on Nintendo Switch</strong></p>

<p align="center">
  <a href="https://github.com/kazar-root/LunaNX/releases/tag/v3.1.3"><img src="https://img.shields.io/badge/release-v3.1.3-8955ff" alt="Release v3.1.3"></a>
  <img src="https://img.shields.io/badge/platform-Nintendo%20Switch%20Homebrew-e60012" alt="Nintendo Switch homebrew">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-GPL--3.0-blue" alt="GPL-3.0 license"></a>
</p>

Play your Amazon Luna library directly on a homebrew-enabled Nintendo Switch, with no PC
streaming host required. Browse your games, sign in with an Amazon code and start playing
with Joy-Con, a Pro Controller or the console in handheld mode.

**Created by KazaR-RooT.** This is the official LunaNX repository.

**[Download LunaNX 3.1.3](https://github.com/kazar-root/LunaNX/releases/tag/v3.1.3)** ·
[Installation guide](INSTALLATION.md) · [Release notes](RELEASE_NOTES.md) · [Report an issue](https://github.com/kazar-root/LunaNX/issues)

> LunaNX is an unofficial community project, independent of Amazon and Nintendo. You need
> your own Amazon account with access to Luna. Available games depend on your country and subscription.

![LunaNX 3.0 library and Top 10](docs/screenshots/v3/library.jpg)

**You can even play Warhammer 40,000: Space Marine 2 on the Switch with LunaNX, since December 4, 2026.**

![Warhammer 40,000: Space Marine 2 in the LunaNX library on a Nintendo Switch](docs/screenshots/v3/space-marine-2.jpg)

## What's new in 3.1.3

- **Choose 30 or 60 FPS.** **Settings › Frame rate** now offers 30 FPS, the most stable choice
  when Luna is busy and frames skip. 60 FPS stays the default. See
  [Streaming resolution and FPS settings](#streaming-resolution-and-fps-settings).

## What's new in 3.1.2

- **HOME Menu shortcuts.** Put any Luna game on the Switch HOME Menu as its own icon, made from
  its cover; the icon starts the game straight in LunaNX. To create one:
  1. in the library, select the game;
  2. go up to **Main menu** (top left) and press **A**;
  3. choose **Create a shortcut**, then **Create**.

  **Main menu → Add LunaNX to the HOME Menu** adds an icon for LunaNX itself, which always
  starts it with all of the console's memory. Shortcuts need Atmosphère with signature patches,
  as every homebrew forwarder does, and LunaNX.nro must stay in `sdmc:/switch/LunaNX/`. Thanks
  to @sdiraimondo for the idea.

## What's new in 3.1.1

- **USB keyboard and mouse in game.** Plug them into the console or the dock: they reach the game
  as on Luna's website, alongside the Joy-Con. Keys follow their place on a US QWERTY keyboard,
  as games expect for WASD. The mouse cursor shows while the game leaves the pointer free and
  hides when the game takes over the mouse, as in first-person games.
  **Ctrl + Alt + Shift + Q** leaves the game.
- **The battery reads right in handheld mode.** The performance line (**+** and **−** together)
  said « Charging » on a console with no cable plugged in, and estimated no remaining time.
  LunaNX now asks the Switch for the charger and the battery level directly.

## What's new in 3.1

- **Searching no longer closes LunaNX.** **+** and **−** no longer quit from the library. The
  Switch keyboard confirms with **+**, which could still be held when the results appeared.
  Quit with **Main menu → Quit** or the HOME button.
- **Search finds every game.** It covers the whole catalog instead of only the section on screen,
  and also asks Luna's own search service, so games that were not loaded yet and titles typed
  with a typo are found. Accents, case, punctuation, ™/® symbols and word order are ignored.
- **More complete All games.** Background exploration now loads the rows that Luna sends
  separately, and games found by a search are added to All games.

## What's new in 3.0

- **A redesigned interface and a new logo.** Browse an animated cover carousel over the
  selected game's artwork. Header icons have permanent labels, the active Luna profile has
  its own avatar, and the status bar shows the actual Wi-Fi or Ethernet connection.
- **Optimized streaming and responsiveness.** The 720p/60 H.264 streaming path uses bounded
  decode queues, latest-frame presentation and adaptive image tuning to keep gameplay responsive.
  Artwork loading and catalog exploration also run in the background.
- **Live in-game performance information.** Press **+ and − together** to show battery level,
  estimated remaining battery time, the clock, measured stream bitrate and presented FPS
  in one compact line. Press the shortcut again to hide it.
- **A simpler Amazon sign-in method.** Choose your country, scan the QR code or open the
  displayed official Amazon page, then enter the short code. LunaNX signs in automatically
  after confirmation. Your phone can use another Wi-Fi network or mobile data.
- **A more useful home screen.** Navigation is now **Main menu → Top 10 → Continue playing →
  All games → Search**. LunaNX starts on Top 10, or Continue playing when recent games are
  detected. Luna Premium remains accessible from the main menu.
- **Continue playing that keeps your games available.** Local launches are saved and matched
  to the current catalog; Luna's account history is loaded too, including separate collections.
  The latest console launches appear first, without duplicates.
- **Better touch browsing and cover artwork.** Tap a cover to select it, swipe to browse and
  use PLAY to launch. Portrait artwork is retained when a game also has a landscape banner;
  images fit their cards without stretching or cutting off the cover.
- **A clearer launch screen and settings.** The centered LunaNX logo sits above the game name
  and launch status. Country choices show country names only, the settings scrollbar has its
  own space, and a small white version label appears only on the main library screen.

## Streaming resolution and FPS settings

LunaNX streams in 720p at 60 FPS, and since 3.1.3 you can switch to 30 FPS.

Depending on your Luna subscription and the time of day you play, 60 FPS may work perfectly fine. However, if you want the most stable experience under all conditions and want to avoid frame skipping issues, switch to 30 FPS in **Settings › Frame rate**.

**Recommendation:**
- **30 FPS:** recommended for maximum stability and compatibility.
- **60 FPS:** available for users who want smoother gameplay. Performance may vary depending on your subscription and playing conditions.
- **Resolution:** the Switch decodes the stream in software, so LunaNX stays at 720p. The 2K (1440p) and 4K (2160p) options, anticipating future Amazon Luna support, are in [LunaONE](https://github.com/kazar-root/LunaONE) for computers, phones and TVs.

If you experience frame skipping, switching to 30 FPS is the recommended workaround.

## Screenshots

These are real console captures supplied by the creator. The interface supports multiple
languages; individual captures may show different language settings.

| Continue playing | Search results and corrected covers |
| --- | --- |
| ![Continue playing](docs/screenshots/v3/continue-playing.jpg) | ![Sonic search results](docs/screenshots/v3/search-results.jpg) |
| **Branded game launch screen** | **Live performance overlay** |
| ![Launching a game](docs/screenshots/v3/game-launch.jpg) | ![Battery, bitrate and FPS during gameplay](docs/screenshots/v3/performance-overlay.jpg) |
| **On-screen game search** | **Language selection** |
| ![Search keyboard](docs/screenshots/v3/search-keyboard.jpg) | ![Language settings](docs/screenshots/v3/languages.jpg) |

![STAR WARS: Galactic Racer running through LunaNX](docs/screenshots/v3/galactic-racer.jpg)

## Get started

1. Download **LunaNX.nro** from the [latest release](https://github.com/kazar-root/LunaNX/releases/latest).
2. Copy it to **sdmc:/switch/LunaNX/LunaNX.nro**.
3. Open the Homebrew Menu in **application mode**: hold **R** while launching a game, then select LunaNX.
4. Choose your country and **Simplified sign-in (Amazon code)**. Confirm the code on Amazon;
   the library opens automatically.

See [INSTALLATION.md](INSTALLATION.md) for updating, account management and file locations.

Amazon may display **Audible for iPhone** during sign-in or in its device notifications.
This is the compatibility profile used by the current sign-in implementation. Enter your
password only on the official Amazon page shown by LunaNX.

## Controls

| Action | Control |
| --- | --- |
| Start the selected game | **A** or the **PLAY** button |
| Browse covers | D-pad, left stick, or horizontal touch swipe |
| Select by touch | Tap a cover; it does not launch automatically |
| Previous / next page | **L / R** |
| Previous / next section | **ZL / ZR** |
| Main menu / search / account | Labeled header buttons |
| Add the selected game to the HOME Menu | **Main menu → Create a shortcut** |
| Search | **Search** button: the whole catalog, plus Luna's own search |
| Settings | Header button or **X** |
| Refresh library | **Y** |
| Close the search / return to All games | **B** |
| Leave a running game | **ZL + ZR + −** together, or **Ctrl + Alt + Shift + Q** on a USB keyboard |
| Toggle battery, clock, bitrate and FPS | **+ and −** together during gameplay |
| Technical overlay, if enabled in Settings | **L3 + R3** |
| Quit LunaNX | **Main menu → Quit**, or the HOME button (**+** and **−** never quit) |

## Features and compatibility

- H.264 video at **720p / 60 FPS**, or 30 FPS for maximum stability (see [Streaming resolution and FPS settings](#streaming-resolution-and-fps-settings)), stereo audio and stream bitrate adapted to the connection.
- Automatic server selection using measured latency, with manual region selection available.
- Joy-Con, Pro Controller, handheld controls and rumble. Switch and Xbox button layouts.
- USB keyboard and mouse in game, on the console or the dock.
- Subscription-aware library, Top 10, Continue playing, search and an optional simple list view.
- **11 interface languages:** English, Deutsch, Español, Français, Italiano, Nederlands,
  Polski, Português, Русский, Svenska and 简体中文.
- **14 country configurations:** France, Germany, United Kingdom, Spain, Italy, Poland,
  Netherlands, Sweden, Belgium, Austria, Portugal, Luxembourg, United States and Canada.

A homebrew-enabled Nintendo Switch, application mode, an internet connection and an eligible
Amazon Luna account are required. A stable 5 GHz Wi-Fi connection is recommended.

The current configuration uses software video decoding. Actual FPS, image quality and
latency depend on the game, server and connection. Keyboard/mouse controls and Luna parental
PIN prompts are not supported. The on-screen battery time is an estimate based on observed
discharge; it is not shown as a fixed promised runtime.

## Account data and release integrity

Your session and settings stay on the SD card. Do not share `amazon_device.json`, cookies or
unreviewed logs. Use **Settings → Sign out of Amazon** to remove the saved account.

Download from this repository's [Releases](https://github.com/kazar-root/LunaNX/releases).
Compare the file with the supplied **SHA256SUMS.txt**:

```sh
shasum -a 256 LunaNX.nro
```

The release includes source attribution and a deterministic source manifest. Offline verification
instructions are in [docs/PROVENANCE.md](docs/PROVENANCE.md); Continue playing implementation
notes are in [docs/CONTINUE-PLAYING.md](docs/CONTINUE-PLAYING.md).

## Build from source

Install [devkitPro](https://devkitpro.org/wiki/Getting_Started), CMake, Ninja and the Switch dependencies:

```sh
sudo dkp-pacman -S --needed devkitA64 switch-dev switch-curl switch-jansson switch-mbedtls \
  switch-ffmpeg switch-dav1d switch-libopus switch-glfw switch-libdrm_nouveau switch-zlib \
  switch-freetype switch-libpng switch-libwebp switch-sdl2 ninja
python3 -m pip install --user cmake
bash build.sh
```

The resulting file is **build/LunaNX.nro**. Host test instructions are in [tests/README.md](tests/README.md).

### Switch 2

The Switch 2 version is built with [ounce-devkit](https://github.com/ouncebrew/ounce-devkit)
(libounce and its Vulkan driver, OunceVK) installed in the same devkitPro, plus
`glslangValidator` on the host. It reuses
the Switch portlibs above (curl, Jansson, zlib, bzip2) and fetches SDL3 during configuration:

```sh
bash build.sh --switch2
```

The resulting file is **build/switch2/LunaNX.nro**. It draws the interface and the video with Vulkan
instead of deko3d. HOME Menu shortcuts are not offered on Switch 2. The interface follows the
console's display (1080p in handheld mode), and **Settings → Stream resolution** chooses a 1080p
(default) or 720p stream.

## Credits and license

**LunaNX is created by KazaR-RooT** and released under [GPL-3.0](LICENSE). Preserve the original
notices when sharing the project. Dependencies retain their own authors and licenses; see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and [licenses/](licenses/).

Thanks to devkitPro, libnx, deko3d, Borealis, libpeer, FFmpeg and averne's NVTEGRA branch,
Moonlight-Switch, OpenNOW-Switch, Mbed TLS, libsrtp, usrsctp, curl, Jansson and the other
open-source projects listed in the notices. Game artwork and game screenshots belong to
their respective rights holders.

Development assistance: Claude Code and Codex.
