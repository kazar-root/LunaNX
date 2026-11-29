# LunaNX HOME shortcuts - design

Date: 2026-11-28
Status: approved (2026-11-29)
Repository: sdiraimondo/LunaNX (fork of kazar-root/LunaNX)
Worktree: /var/home/stephane/Dev/LunaNX-Shortcuts

## Intent

LunaNX is an unofficial Amazon Luna client for Nintendo Switch. Today a game can only be
started from inside LunaNX. The requested feature is a per-game shortcut on the Switch HOME
menu, like Cemu-nx's per-game forwarders: a real installed title that shows the game's cover
and name, and starts LunaNX directly on that game.

## Goals

- One action in LunaNX creates or updates a HOME shortcut for the selected game.
- The installed tile uses the game's cover, its title, the author "LunaNX", and a stable
  title ID.
- Starting the tile starts LunaNX with a stable game key; LunaNX auto-launches that game
  after the catalog and sign-in state are ready.
- Re-creating a shortcut updates the existing tile instead of adding a duplicate.
- On a first run in applet mode, the action offers a one-time LunaNX launcher shortcut so
  per-game installation runs from the proven application-mode path.
- Cemu-nx and nx-hbloader attribution and licenses are preserved.
- The feature builds with the existing devkitPro/CMake toolchain and does not break the
  provenance/release checks.

## Non-goals

- Bulk creation, custom shortcut names, custom icons, or a shortcut deletion UI.
- A list-layout entry point in the first version; the carousel is the supported surface.
- Automatic installation of the LunaNX launcher shortcut without the user's consent.
- Changes to the streaming stack.
- Non-Switch platforms.

## Anti-goals

- Shipping prebuilt binaries without corresponding source.
- Writing titles to NAND; shortcuts use SD title storage.
- Leaving a half-installed title or a stale config after a failure.
- Installing a shortcut that points at a different game than the tile shows.

## Constraints

- Cemu-nx is MPL-2.0. The fwd trampoline is derived from nx-hbloader and carries its ISC
  notice. LunaNX is GPL-3.0. MPL-2.0 is GPL-compatible; notices and source must be kept.
- devkitPro is not installed on this host. podman 5.8.9 is available, so build verification
  runs in a devkitPro container. No Switch hardware is attached; the on-device checklist is
  delivered to the user.
- Title installation uses the spl, ncm and ns services under Atmosphère, exactly as
  Cemu-nx does. Cemu-nx only runs per-game installation from application mode; applet mode
  installs a launcher shortcut and exits. The design follows that proven split.
- scripts/provenance.py scans app/** and expects an origin symbol for every .cpp file.
  Cemu-nx-derived files live under app/src/forwarder/vendor/, which the script skips, and
  are listed in THIRD_PARTY_NOTICES.md. LunaNX-authored adapter files carry the origin
  macro.

## Approaches considered

A. Port Cemu-nx's forwarder (chosen). Vendor its NCA/NPDM/CNMT installer and the fwd
   trampoline, add a LunaNX adapter and UI, install the title from inside LunaNX. This is
   the only approach that gives one-click creation and the exact Cemu-nx behavior. It is
   the largest change and needs a devkitPro build.
B. Generate an installable NSP on the SD card and let the user install it with DBI.
   Avoids in-app title installation, but still needs the NCA writer and adds a manual step,
   so it does not meet the "like Cemu-nx" requirement.
C. Add only --game argument handling and rely on an external forwarder generator. Tiny,
   but not integrated and not discoverable.

Approach A was approved by the user on 2026-11-28.

## Decisions from the builder review

1. Config ownership. The adapter owns the LunaNX paths. The vendored installer accepts a
   title ID, a config directory, the application NRO path and the argument string; its
   config transaction writes and rolls back only inside that directory. The trampoline and
   the installer therefore share /switch/LunaNX/forwarders/ with no Cemu path left.
2. Title identity. The adapter computes the title ID once and passes it to the vendor. The
   vendor no longer derives a Cemu title ID. The config filename, NCA/NPDM/CNMT data and
   HOME tile all use the supplied ID.
3. Applet mode. Per-game installation is not attempted in applet mode. The action offers a
   one-time LunaNX launcher shortcut, which starts LunaNX as an application; the user then
   reopens the game action from that instance. This mirrors Cemu-nx and avoids an
   unproven permission path.
4. Stable keys. ASIN presence is not guaranteed, and AddToCatalog merges by ASIN or title.
   A small registry at /switch/LunaNX/shortcuts.json maps the observed identities to the
   key and title ID chosen at first creation, so a later catalog without an ASIN updates
   the same tile.
5. List layout. The first version supports the carousel only. The menu entry is hidden in
   the list layout; adding focus tracking there is a follow-up.

## Design

### Components and file layout

1. Vendored installer, adapted from Cemu-nx commit 2979481dfd2e1933e453af8a6e8e6f1476538530:
   - app/src/forwarder/vendor/forwarder.cpp
   - app/src/forwarder/vendor/forwarder.h
   - app/src/forwarder/vendor/forwarder_structs.h
   - Keep the MPL-2.0 notice and add a header pointing to the upstream file and commit.
   - Adapt the public entry point to take the title ID, config directory, icon JPEG bytes,
     application NRO path and arguments. Remove the Cemu launcher shortcut, the legacy
     forwarder cleanup, the SDL2/turbojpeg icon code, and the Cemu title-ID derivation.
   - The code builds the program NCA, control NCA (NACP + icon) and meta NCA/CNMT,
     registers content through ncm, updates the ns application record, and rolls back on
     failure.

2. LunaNX adapter:
   - app/src/forwarder/shortcut_service.hpp
   - app/src/forwarder/shortcut_service.cpp
   - API:
     struct ShortcutRequest { std::string key; std::string title; std::string iconPath;
                              std::string appNroPath; bool launcher = false; };
     struct ShortcutResult { bool ok; std::string message; };
     ShortcutResult CreateOrUpdateShortcut(const ShortcutRequest& request);
     bool IsAppletMode();
   - Reads romfs:/fwd/hbl.nso, romfs:/fwd/hbl.npdm and romfs:/fwd/default.nacp, validates
     them, converts the icon to JPEG, computes the title ID and calls the vendored
     installer. It is the only LunaNX-authored .cpp in this module and carries
     LUNANX_SOURCE_ORIGIN.

3. Shortcut registry:
   - app/src/forwarder/shortcut_registry.hpp
   - app/src/forwarder/shortcut_registry.cpp
   - File: sdmc:/switch/LunaNX/shortcuts.json.
   - Entry: key, title_id, title, identities. Identities are a:ASIN when present and
     t:normalized-title.
   - Create: find an entry with any matching identity and reuse its key/title ID; otherwise
     choose key a-ASIN (ASIN present) or t-first-16-hex-of-sha256(normalized title), derive
     the title ID, and append the entry. Write atomically (tmp, fsync, rename,
     fsdevCommitDevice) before installing the title; roll back the registry entry if the
     title install fails.
   - Launch: find the entry by key and match the game by its identities. If the registry is
     missing, fall back to matching a- keys against ASIN and t- keys against the hash of the
     normalized title. A corrupt registry is renamed to .bad, logged, and recreated.
   - The launcher shortcut does not use the registry.

4. fwd trampoline, adapted from Cemu-nx:
   - forwarder/fwd/main.c
   - forwarder/fwd/trampoline.s
   - forwarder/fwd/hbl.json
   - forwarder/fwd/Makefile
   - forwarder/fwd/LICENSE.md
   - FWD_CFG_DIR becomes "/switch/LunaNX/forwarders/".
   - VERSION is passed from the LunaNX version.
   - The build produces hbl.nso, hbl.npdm and default.nacp. They are copied into the
     LunaNX romfs under fwd/ and are not compiled into the main application.

5. Build integration:
   - CMake adds a custom target that runs make -C forwarder/fwd with DEVKITPRO and the
     version, outputs to a build directory, and copies the three files into the project
     romfs under fwd/.
   - The LunaNX.nro target depends on that target and includes the files in its romfs.
   - No new native dependency is required for icons: stb_image and stb_image_write are
     already vendored through Borealis.

6. Launch intent:
   - app/src/core/launch_intent.hpp and .cpp.
   - main.cpp parses --game <key>, -g <key> and --game=<key>, stores the key, and stores
     argv[0] as the application NRO path (normalized to sdmc:).
   - LibraryView consumes the intent after the catalog is loaded and the user is signed in.
   - If the key is not found, LunaNX stays on the library and shows "Jeu introuvable".

7. UI:
   - The main menu gains "Créer un raccourci" when a game is selected in the carousel.
   - A confirmation dialog names the game and explains that the shortcut appears on the
     HOME menu.
   - In applet mode the dialog instead offers to install the LunaNX launcher shortcut and
     explains the one-time relaunch.
   - While installing, the status line shows "Création du raccourci…".
   - Success and failure are shown in a dialog; details go to the runtime journal.
   - The entry is hidden in the list layout for this version.
   - New strings are added to the kTranslations table in app/src/core/i18n.cpp (French key
     plus the ten language columns).
   - Cover download and icon conversion run in brls::async; the ncm/ns installation runs on
     the UI thread via brls::sync, so libnx services are used from the same thread as the
     rest of the application.

8. Cover handling:
   - cover_image_cache gains EnsureCachedPosterFile(image_url), returning the cached file
     path after a synchronous download when needed.
   - The shortcut service converts that file to a 256x256 JPEG with stb_image and
     stb_image_write, quality 90, and rejects results of 128 KiB or more.
   - If the cover is unavailable, the bundled lunanx_cover.png is used.
   - The launcher shortcut uses romfs:/icon/icon.jpg with the same conversion.

### Shortcut identity and launch data

- Launcher key: the fixed string "launcher". Title ID:
  0x0500000000000000 | (sha256("lunanx-forwarder:launcher")[0..7] &
  0x00FFFFFFFFFFF000).
- Game key: a-ASIN when an ASIN is known, otherwise t-first-16-hex-of-sha256(normalized
  title). The registry preserves the first choice when ASIN presence changes.
- Game title ID: 0x0500000000000000 | (sha256("lunanx-forwarder:" + key)[0..7] &
  0x00FFFFFFFFFFF000).
- Config: sdmc:/switch/LunaNX/forwarders/<title-id>.cfg, containing two NUL-terminated
  strings: the LunaNX NRO path, then the arguments.
  - Game: "<nroPath>" --game "<key>".
  - Launcher: "<nroPath>".
- Application NRO path: argv[0] when it is a valid .nro on the SD card, otherwise
  sdmc:/switch/LunaNX/LunaNX.nro.
- NACP: the game title is copied into every language slot, truncated safely to the NACP
  field size; author is "LunaNX"; version is kAppVersion. The launcher NACP uses "LunaNX".
- Existing shortcut: the Cemu-nx transaction updates the title and config in place; the
  old content is removed only after the new metadata is committed.

### Data flow

Create, application mode:
selected Game -> key, title, portrait URL -> registry lookup -> EnsureCachedPosterFile ->
256x256 JPEG -> CreateOrUpdateShortcut -> forwarder_create -> ncm content/metadata + ns
record + config -> registry commit -> HOME tile.

Create, applet mode:
selected Game -> IsAppletMode() -> dialog -> CreateOrUpdateShortcut(launcher) -> HOME tile
"LunaNX" -> user returns to HOME and launches it -> LunaNX runs as an application -> the
game action now installs the per-game tile.

Launch:
HOME tile -> fwd NSO reads its program ID -> reads /switch/LunaNX/forwarders/<tid>.cfg ->
chainloads LunaNX.nro with argv -> main stores the launch intent -> LibraryView loads the
catalog -> resolves the key through the registry -> finds the game by ASIN or normalized
title -> Launch(game) -> StreamView.

### Failure handling

- Every forwarder stage (crypto, content, application service, header key, configuration,
  permissions, build, content write, metadata, config commit, application record) maps to a
  user-readable message and a runtime-journal entry.
- The config transaction and content/meta rollback from Cemu-nx are kept, so a failed
  create does not leave a broken tile.
- The registry entry is written before installation and rolled back if installation fails.
  If the registry cannot be written, the action aborts before touching the title.
- A failed cover download falls back to the bundled cover; a failed icon conversion aborts
  before any title change.
- If the app NRO cannot be resolved, the action explains that LunaNX must be launched from
  its .nro on the SD card and makes no changes.
- In applet mode, a failed launcher install reports the stage and leaves no tile.

### Edge cases

- Signed out: the launch intent is kept; after sign-in and catalog load, the game is
  launched. If the user cancels sign-in, the library remains.
- Game absent from the catalog: show "Jeu introuvable" and stay on the library.
- Premium-locked game: the shortcut can be created; launching follows the existing lock
  behavior.
- ASIN appears or disappears between catalog loads: the registry keeps the original key and
  title ID, so the same tile is updated.
- Language change changes the title: an ASIN identity keeps the key stable; a title-only
  game may need a new shortcut.
- LunaNX moved or renamed after creation: re-create the shortcut to refresh the NRO path.
- HOME menu cache: ns_invalidate_control_cache is called after installation; the tile may
  require a HOME menu restart or reboot to appear.
- Low SD space or service denial: clean failure, no partial title.

### Licensing and provenance

- Add Cemu-nx (MPL-2.0) and nx-hbloader (ISC) rows to THIRD_PARTY_NOTICES.md and their
  license texts under licenses/.
- Vendored files stay under vendor/ so the LunaNX provenance manifest continues to describe
  LunaNX-authored code; the notices and upstream source links cover the vendored code.
- The adapter, registry and launch-intent .cpp files carry LUNANX_SOURCE_ORIGIN with the
  unit IDs computed from their paths.

## Verification

Build:
- Build fwd with the devkitPro makefile (hbl.nso, hbl.npdm, default.nacp).
- Build LunaNX in a podman devkitpro/devkita64 container with the portlibs listed in
  README.md; confirm build/LunaNX.nro is produced and its romfs contains fwd/.
- Run scripts/provenance.py generate and confirm no missing compiled units.
- Confirm the main NRO does not link SDL2 or turbojpeg and that the fwd binaries are not
  compiled into the main executable.

On-device checklist for the user:
1. From hbmenu (applet mode), choose a game and create a shortcut; confirm the LunaNX
   launcher tile is installed with the expected explanation.
2. Return to HOME, launch LunaNX from the new tile, then create the per-game shortcut.
3. Confirm the game tile shows the cover and title, and opens LunaNX on that game.
4. Re-create the shortcut and confirm there is still one tile.
5. Test a game without a cached cover (bundled fallback).
6. Test launch while signed out, then sign in; the game should start after sign-in.
7. Reboot and confirm the tile persists.
8. Remove the shortcuts through System Settings and confirm LunaNX still starts normally.

## Risks and open points

- The applet-mode split follows Cemu-nx, but the exact error on a denied install can vary by
  firmware; the stage-specific message and runtime journal are the diagnostic.
- libnx ncm/ns APIs can change. The build uses the same devkitPro release as the rest of
  LunaNX and the vendored code is pinned to the Cemu-nx commit recorded in the notices.
- A title ID collision is unlikely because of the LunaNX-specific hash namespace, but the
  install transaction still replaces an existing title with the same ID.
- The registry adds an SD file that must survive updates; a corrupt file is backed up and
  recreated, which can produce a duplicate tile for an old shortcut.
- No hardware is available here, so steps 1-8 are the user's acceptance test.
