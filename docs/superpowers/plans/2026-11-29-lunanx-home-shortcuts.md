# LunaNX HOME Shortcuts Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development
> (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use
> checkbox syntax for tracking. Implement one task, run its verification, then commit.

**Goal:** Add a per-game shortcut to the Nintendo Switch HOME menu from inside LunaNX, using
Cemu-nx's proven NCA/NPDM/CNMT installer and its fwd trampoline.

**Architecture:** LunaNX owns shortcut identity, the registry, cover/icon preparation, the UI
and the launch intent. A vendored, adapted Cemu-nx installer writes the title to SD storage; a
vendored fwd trampoline chainloads LunaNX.nro with the game key. The registry keeps one key and
title ID when an ASIN appears or disappears.

**Tech Stack:** C++20, libnx, Borealis, Jansson, stb_image/stb_image_write, devkitPro,
CMake/Ninja. Host tests are plain C++20 binaries; the Switch build runs in
docker.io/devkitpro/devkita64.

**Spec:** docs/superpowers/specs/2026-11-28-lunanx-home-shortcuts-design.md

## Global Constraints

- Branch: feature/home-shortcuts in /var/home/stephane/Dev/LunaNX-Shortcuts. Never commit to main.
- Pinned upstream: Cemu-nx commit 2979481dfd2e1933e453af8a6e8e6f1476538530, local copy at
  /tmp/opencode/Cemu-nx. Cemu-nx is MPL-2.0; fwd is ISC (nx-hbloader). LunaNX is GPL-3.0.
- The launcher key is the fixed string "launcher". Game keys are a-ASIN or
  t-first-16-hex-of-sha256(normalized title).
- Title ID: 0x0500000000000000 | (sha256("lunanx-forwarder:" + key) first 8 bytes read as a
  little-endian uint64 & 0x00FFFFFFFFFFF000).
- Registry: sdmc:/switch/LunaNX/shortcuts.json. Config directory:
  sdmc:/switch/LunaNX/forwarders. Config file name: <16 lowercase hex title id>.cfg.
- Config file contents: exactly two NUL-terminated strings, the application NRO path followed
  by the arguments. fwd requires the final NUL at end of file.
- Icon: 256x256 JPEG, quality 90, strictly less than 128 KiB (131072 bytes).
- Every LunaNX-authored .cpp in app/src starts with the source-origin block. Files under a
  vendor/ directory and files outside app/src do not carry it.
- The vendored installer must contain no SDL2, turbojpeg, Cemu launcher path, or legacy Cemu
  forwarder cleanup.
- Do not commit build/, forwarder/fwd/hbl.elf, or a rewritten provenance/releases/3.1.json.
- Keep the existing French/English comment style. Do not reformat unrelated code.
- If a verification fails, stop and report the exact command and output; do not paper over it.

## Review Focus

These are the inputs and failure modes most likely to bite a user. Each one is pinned by a test
or a build check in the task named below.

1. argv[0] is a relative path, a non-SD path, or missing: the app must fall back to
   sdmc:/switch/LunaNX/LunaNX.nro and must never install a tile that points at a bad path.
   Pinned by Task 1 and Task 9.
2. A game is created without an ASIN and later appears with one (or the reverse): the registry
   must reuse the first key and title ID, so HOME updates one tile instead of adding a second.
   Pinned by Task 3 and Task 9.
3. LunaNX runs in applet mode: a per-game install must not be attempted; the action offers only
   the LunaNX launcher tile. Pinned by Task 9 and the Task 13 checklist.
4. The fwd config format is not a plain argument string: it is NRO path NUL arguments NUL.
   Writing it as text, or without the final NUL, makes the trampoline fall back to hbmenu.
   Pinned by Task 6 and Task 7.
5. The cover is missing, cached, or oversized: conversion must fall back to the bundled cover
   and must reject a JPEG of 128 KiB or more. Pinned by Task 4 and Task 5.

## Non-negotiable values

| Item | Value |
| --- | --- |
| Title-ID prefix | lunanx-forwarder: |
| Title-ID base | 0x0500000000000000 |
| Title-ID mask | 0x00FFFFFFFFFFF000 |
| Launcher key | launcher |
| Registry | sdmc:/switch/LunaNX/shortcuts.json |
| Config directory | sdmc:/switch/LunaNX/forwarders |
| fwd config directory | /switch/LunaNX/forwarders/ |
| App NRO fallback | sdmc:/switch/LunaNX/LunaNX.nro |
| Icon | 256x256 JPEG, quality 90, strictly under 128 KiB |
| Title-ID read | first 8 SHA-256 bytes as a little-endian uint64 |

    uint64_t ShortcutTitleId(const std::string& key)
    {
        uint8_t digest[32];
        const std::string source = "lunanx-forwarder:" + key;
        sha256CalculateHash(digest, source.data(), source.size());
        uint64_t value = 0;
        std::memcpy(&value, digest, sizeof(value)); // Switch is little-endian, like Cemu-nx.
        return 0x0500000000000000ULL | (value & 0x00FFFFFFFFFFF000ULL);
    }

With a test digest whose bytes are 0x00, 0x01, ..., 0x1f:

- ShortcutTitleId("anything") == 0x0506050403020000
- ShortcutKey({"", "goat simulator 3"}) == "t-0001020304050607"
- ShortcutKey({"B0ABC12345", "goat simulator 3"}) == "a-B0ABC12345"

## File map

| Path | Purpose |
| --- | --- |
| app/src/core/launch_intent.hpp/.cpp | Parse --game/-g, normalize argv[0] |
| app/src/forwarder/shortcut_identity.hpp/.cpp | Identities, stable keys, title IDs, arguments |
| app/src/forwarder/shortcut_registry.hpp/.cpp | JSON registry, entry merge, launch lookup |
| app/src/forwarder/icon_converter.hpp/.cpp | Cover to 256x256 JPEG |
| app/src/forwarder/shortcut_service.hpp/.cpp | Registry transaction, installer call, applet check |
| app/src/forwarder/vendor/forwarder.h/.cpp | Adapted Cemu-nx installer (MPL-2.0) |
| app/src/forwarder/vendor/forwarder_structs.h | NCA/NPDM/CNMT layouts (MPL-2.0) |
| forwarder/fwd/* | Adapted nx-hbloader trampoline (ISC) |
| app/src/ui/cover_image_cache.hpp/.cpp | Add EnsureCachedPosterFile |
| app/src/ui/library_view.hpp/.cpp | Menu entry, dialogs, install flow, launch intent |
| app/src/main.cpp | Store the launch intent before the UI starts |
| app/src/core/i18n.cpp | New strings (Appendix A) |
| CMakeLists.txt | Build fwd and package it in romfs |
| tests/launch_intent_test.cpp | Host test |
| tests/shortcut_identity_test.cpp | Host test |
| tests/shortcut_registry_test.cpp | Host test for pure registry logic |
| tests/icon_converter_test.cpp | Host test |
| THIRD_PARTY_NOTICES.md, licenses/ | Attribution |
| docs/HOME-SHORTCUTS.md | User guide and on-device checklist |

Every new LunaNX-authored .cpp starts with the standard origin block. Use these exact unit IDs:

    // app/src/core/launch_intent.cpp
    LUNANX_SOURCE_ORIGIN(ua8f3fc0dbb29f9573b4b, "a8f3fc0dbb29f9573b4b")
    // app/src/forwarder/shortcut_identity.cpp
    LUNANX_SOURCE_ORIGIN(u55753a446a7ca047cf66, "55753a446a7ca047cf66")
    // app/src/forwarder/shortcut_registry.cpp
    LUNANX_SOURCE_ORIGIN(ua134e6e111691419e69a, "a134e6e111691419e69a")
    // app/src/forwarder/icon_converter.cpp
    LUNANX_SOURCE_ORIGIN(u3d23abc285f3196738a6, "3d23abc285f3196738a6")
    // app/src/forwarder/shortcut_service.cpp
    LUNANX_SOURCE_ORIGIN(u76c0f044ba00e1e3852c, "76c0f044ba00e1e3852c")

Each block also includes this line before the macro:

    #include "core/source_origin.hpp"

Do not put an origin macro in app/src/forwarder/vendor/* (provenance skips vendor/) or in
forwarder/fwd/* (outside app/src).

## Delegation protocol

1. Work on feature/home-shortcuts. Read the spec and this plan before the first edit.
2. Implement one task, run its verification, then commit with the message shown.
3. Report: task number, files changed, commands run, test output, commit hash.
4. If a platform build is needed, use the podman command in Task 12.
5. Restore provenance/releases/3.1.json after a local build if the build rewrote it.

---

## Task 0: Record the approved design and this plan

**Files:**
- Modify: docs/superpowers/specs/2026-11-28-lunanx-home-shortcuts-design.md:4
- Create: docs/superpowers/plans/2026-11-29-lunanx-home-shortcuts.md

**Interfaces:**
- Consumes: nothing.
- Produces: an approved spec and this plan for every later task.

- [ ] **Step 1: Update the design status**

Change line 4 from:

    Status: awaiting approval

to:

    Status: approved (2026-11-29)

- [ ] **Step 2: Verify the status and the plan**

Run:

    grep -n '^Status:' docs/superpowers/specs/2026-11-28-lunanx-home-shortcuts-design.md
    test -s docs/superpowers/plans/2026-11-29-lunanx-home-shortcuts.md

Expected: Status: approved (2026-11-29), and the test exits 0.

- [ ] **Step 3: Commit**

    git add docs/superpowers/specs/2026-11-28-lunanx-home-shortcuts-design.md docs/superpowers/plans/2026-11-29-lunanx-home-shortcuts.md
    git commit -m "docs: approve HOME shortcut design and add implementation plan"

---

## Task 1: Launch intent parsing

**Files:**
- Create: app/src/core/launch_intent.hpp
- Create: app/src/core/launch_intent.cpp
- Test: tests/launch_intent_test.cpp

**Interfaces:**
- Consumes: nothing.
- Produces:
  - struct lunanx::LaunchIntent { std::string game_key; std::string app_nro_path; };
  - std::string lunanx::NormalizeAppNroPath(std::string path);
  - lunanx::LaunchIntent lunanx::ParseLaunchIntent(int argc, char* const argv[]);
  - void lunanx::SetLaunchIntent(LaunchIntent intent);
  - const lunanx::LaunchIntent& lunanx::GetLaunchIntent();
  - void lunanx::ClearLaunchIntent();

- [ ] **Step 1: Write the failing test**

Create tests/launch_intent_test.cpp:

    #include "core/launch_intent.hpp"

    #include <cassert>
    #include <string>

    int main()
    {
        using lunanx::LaunchIntent;
        using lunanx::NormalizeAppNroPath;
        using lunanx::ParseLaunchIntent;

        assert(NormalizeAppNroPath("/switch/LunaNX/LunaNX.nro") ==
               "sdmc:/switch/LunaNX/LunaNX.nro");
        assert(NormalizeAppNroPath("sdmc:/switch/LunaNX/LunaNX.NRO") ==
               "sdmc:/switch/LunaNX/LunaNX.NRO");
        assert(NormalizeAppNroPath("relative.nro").empty());
        assert(NormalizeAppNroPath("sdmc:/switch/LunaNX/LunaNX.zip").empty());
        assert(NormalizeAppNroPath("sdmc:/switch/LunaNX/a\"b.nro").empty());
        assert(NormalizeAppNroPath("sdmc:/switch/LunaNX/a\nb.nro").empty());

        {
            char arg0[] = "sdmc:/switch/LunaNX/LunaNX.nro";
            char arg1[] = "--game";
            char arg2[] = "a-B0ABC12345";
            char* argv[] = {arg0, arg1, arg2};
            const LaunchIntent intent = ParseLaunchIntent(3, argv);
            assert(intent.game_key == "a-B0ABC12345");
            assert(intent.app_nro_path == "sdmc:/switch/LunaNX/LunaNX.nro");
        }
        {
            char arg0[] = "/switch/LunaNX/LunaNX.nro";
            char arg1[] = "-g";
            char arg2[] = "t-0123456789abcdef";
            char* argv[] = {arg0, arg1, arg2};
            const LaunchIntent intent = ParseLaunchIntent(3, argv);
            assert(intent.game_key == "t-0123456789abcdef");
            assert(intent.app_nro_path == "sdmc:/switch/LunaNX/LunaNX.nro");
        }
        {
            char arg0[] = "sdmc:/switch/LunaNX/LunaNX.nro";
            char arg1[] = "--game=t-0123456789abcdef";
            char* argv[] = {arg0, arg1};
            const LaunchIntent intent = ParseLaunchIntent(2, argv);
            assert(intent.game_key == "t-0123456789abcdef");
        }
        {
            char arg0[] = "sdmc:/switch/LunaNX/LunaNX.nro";
            char arg1[] = "--game";
            char* argv[] = {arg0, arg1};
            const LaunchIntent intent = ParseLaunchIntent(2, argv);
            assert(intent.game_key.empty());
        }
        {
            char arg0[] = "sdmc:/switch/LunaNX/LunaNX.nro";
            char arg1[] = "--game=";
            char arg2[] = "--game";
            char arg3[] = "a-FIRST";
            char arg4[] = "--game";
            char arg5[] = "a-SECOND";
            char* argv[] = {arg0, arg1, arg2, arg3, arg4, arg5};
            const LaunchIntent intent = ParseLaunchIntent(6, argv);
            assert(intent.game_key == "a-FIRST");
        }
        return 0;
    }

- [ ] **Step 2: Run the test to verify it fails**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/launch_intent_test.cpp app/src/core/launch_intent.cpp \
      -o /tmp/lunanx-launch-test

Expected: FAIL because core/launch_intent.hpp does not exist.

- [ ] **Step 3: Implement the header**

Create app/src/core/launch_intent.hpp:

    #pragma once

    #include <string>

    namespace lunanx
    {

    struct LaunchIntent
    {
        std::string game_key;
        std::string app_nro_path;
    };

    // Normalizes "/switch/..." to "sdmc:/switch/..." and accepts only an absolute SD .nro path
    // without quotes or newlines. Returns an empty string otherwise.
    std::string NormalizeAppNroPath(std::string path);

    // Parses --game <key>, -g <key> and --game=<key>. The first non-empty value wins.
    // app_nro_path is argv[0] when it is a valid .nro on the SD card; on Switch, falls back to
    // sdmc:/switch/LunaNX/LunaNX.nro when that file exists.
    LaunchIntent ParseLaunchIntent(int argc, char* const argv[]);

    void SetLaunchIntent(LaunchIntent intent);
    const LaunchIntent& GetLaunchIntent();
    // Clears the pending game key but keeps app_nro_path for later shortcut installs.
    void ClearLaunchIntent();

    } // namespace lunanx

- [ ] **Step 4: Implement the parser**

Create app/src/core/launch_intent.cpp. Put the origin block first, then include
"launch_intent.hpp" and <sys/stat.h> and <cctype>.

NormalizeAppNroPath:

    std::string NormalizeAppNroPath(std::string path)
    {
        if (path.rfind("/switch/", 0) == 0)
            path.insert(0, "sdmc:");
        if (path.rfind("sdmc:/", 0) != 0 || !HasNroExtension(path))
            return {};
        if (path.find_first_of("\"\r\n") != std::string::npos)
            return {};
        return path;
    }

HasNroExtension lowercases the last four characters with std::tolower and compares to ".nro".

ParseLaunchIntent:

    LaunchIntent ParseLaunchIntent(int argc, char* const argv[])
    {
        LaunchIntent intent;
        if (argc > 0 && argv && argv[0])
            intent.app_nro_path = NormalizeAppNroPath(argv[0]);

    #ifdef __SWITCH__
        if (intent.app_nro_path.empty() || !IsRegularFile(intent.app_nro_path))
        {
            const std::string fallback = "sdmc:/switch/LunaNX/LunaNX.nro";
            intent.app_nro_path = IsRegularFile(fallback) ? fallback : std::string {};
        }
    #endif

        for (int index = 1; index < argc; ++index)
        {
            const std::string argument = argv && argv[index] ? argv[index] : "";
            std::string value;
            if (argument == "--game" || argument == "-g")
            {
                if (index + 1 < argc && argv[index + 1])
                    value = argv[++index];
            }
            else if (argument.rfind("--game=", 0) == 0)
            {
                value = argument.substr(7);
            }
            if (!value.empty() && intent.game_key.empty())
                intent.game_key = value;
        }
        return intent;
    }

IsRegularFile uses stat and S_ISREG and is defined inside #ifdef __SWITCH__, because only
the Switch fallback calls it; this keeps the host test free of an unused-function warning.
SetLaunchIntent and GetLaunchIntent store the intent in a file-local LaunchIntent.
ClearLaunchIntent clears game_key only, so app_nro_path stays available for later shortcut
installs in the same session.

- [ ] **Step 5: Run the test to verify it passes**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/launch_intent_test.cpp app/src/core/launch_intent.cpp \
      -o /tmp/lunanx-launch-test
    /tmp/lunanx-launch-test

Expected: exit 0, no output.

- [ ] **Step 6: Commit**

    git add app/src/core/launch_intent.hpp app/src/core/launch_intent.cpp tests/launch_intent_test.cpp
    git commit -m "feat: parse shortcut launch intents"

---

## Task 2: Stable shortcut identity

**Files:**
- Create: app/src/forwarder/shortcut_identity.hpp
- Create: app/src/forwarder/shortcut_identity.cpp
- Test: tests/shortcut_identity_test.cpp

**Interfaces:**
- Consumes: libnx sha256CalculateHash.
- Produces:
  - struct lunanx::ShortcutIdentity { std::string asin; std::string normalized_title; };
  - std::vector<std::string> lunanx::ShortcutIdentities(const ShortcutIdentity&);
  - std::string lunanx::ShortcutKey(const ShortcutIdentity&);
  - std::string lunanx::ShortcutKeyFromIdentities(const std::vector<std::string>&);
  - uint64_t lunanx::ShortcutTitleId(const std::string& key);
  - bool lunanx::IsSafeShortcutKey(const std::string& key);
  - std::string lunanx::ShortcutGameArguments(const std::string& key);
  - std::string lunanx::ShortcutLauncherKey();

- [ ] **Step 1: Write the failing test**

Create tests/shortcut_identity_test.cpp. The fake hash returns bytes 0x00..0x1f, which makes the
key and title-ID arithmetic deterministic without libnx.

    #include "forwarder/shortcut_identity.hpp"

    #include <cassert>
    #include <cstddef>
    #include <cstring>
    #include <vector>

    namespace
    {
    unsigned char g_digest[32];

    void ResetDigest()
    {
        for (unsigned int i = 0; i < 32; ++i)
            g_digest[i] = static_cast<unsigned char>(i);
    }
    } // namespace

    extern "C" void sha256CalculateHash(void* hash, const void*, std::size_t)
    {
        std::memcpy(hash, g_digest, 32);
    }

    int main()
    {
        using namespace lunanx;
        ResetDigest();

        assert(IsSafeShortcutKey("a-B0ABC12345"));
        assert(IsSafeShortcutKey("t-0123456789abcdef"));
        assert(!IsSafeShortcutKey(""));
        assert(!IsSafeShortcutKey("a bad"));
        assert(!IsSafeShortcutKey("a/b"));
        assert(!IsSafeShortcutKey(std::string(256, 'a')));

        assert(ShortcutIdentities({"B0ABC12345", "goat simulator 3"}) ==
               (std::vector<std::string>{"a:B0ABC12345", "t:goat simulator 3"}));
        assert(ShortcutIdentities({"", "goat simulator 3"}) ==
               (std::vector<std::string>{"t:goat simulator 3"}));
        assert(ShortcutIdentities({"", ""}).empty());

        assert(ShortcutKey({"B0ABC12345", "goat simulator 3"}) == "a-B0ABC12345");
        assert(ShortcutKey({"", "goat simulator 3"}) == "t-0001020304050607");
        assert(ShortcutKey({"bad asin", "goat simulator 3"}) == "t-0001020304050607");
        assert(ShortcutKey({"", ""}).empty());

        assert(ShortcutTitleId("anything") == 0x0506050403020000ULL);
        assert(ShortcutGameArguments("a-B0ABC12345") == "--game \"a-B0ABC12345\"");
        assert(ShortcutLauncherKey() == "launcher");
        return 0;
    }

- [ ] **Step 2: Run the test to verify it fails**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_identity_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-identity-test

Expected: FAIL because forwarder/shortcut_identity.hpp does not exist.

- [ ] **Step 3: Implement the header**

Create app/src/forwarder/shortcut_identity.hpp:

    #pragma once

    #include <cstdint>
    #include <string>
    #include <vector>

    namespace lunanx
    {

    struct ShortcutIdentity
    {
        std::string asin;
        std::string normalized_title;
    };

    // "a:ASIN" when a safe ASIN is present, then "t:normalized-title". Duplicates removed.
    std::vector<std::string> ShortcutIdentities(const ShortcutIdentity& identity);

    // "a-ASIN" when the ASIN is safe, otherwise "t-" + the first 16 hex digits of
    // sha256(normalized title). Empty when there is no usable identity.
    std::string ShortcutKey(const ShortcutIdentity& identity);
    std::string ShortcutKeyFromIdentities(const std::vector<std::string>& identities);

    // 0x0500000000000000 | (little-endian first 8 SHA-256 bytes & 0x00FFFFFFFFFFF000).
    uint64_t ShortcutTitleId(const std::string& key);

    // Non-empty, at most 255 characters, [A-Za-z0-9_-] only.
    bool IsSafeShortcutKey(const std::string& key);

    // --game "<key>" with the quotes the trampoline expects.
    std::string ShortcutGameArguments(const std::string& key);
    std::string ShortcutLauncherKey();

    } // namespace lunanx

- [ ] **Step 4: Implement the identities and hashes**

Create app/src/forwarder/shortcut_identity.cpp. Put the origin block first. On Switch include
<switch.h>; otherwise declare:

    extern "C" void sha256CalculateHash(void* hash, const void* data, std::size_t size);

Include <algorithm>, <cstring>, <iomanip> and <sstream> for std::find, std::memcpy and the
hex formatting.

Use a file-local Sha256(input, digest[32]) wrapper, a Hex(data, size) helper with std::hex,
std::setfill('0') and std::setw(2), and these rules:

    std::vector<std::string> ShortcutIdentities(const ShortcutIdentity& identity)
    {
        std::vector<std::string> identities;
        if (!identity.asin.empty() && IsSafeShortcutKey("a-" + identity.asin))
            identities.push_back("a:" + identity.asin);
        if (!identity.normalized_title.empty())
        {
            const std::string title_identity = "t:" + identity.normalized_title;
            if (std::find(identities.begin(), identities.end(), title_identity) == identities.end())
                identities.push_back(title_identity);
        }
        return identities;
    }

    std::string ShortcutKey(const ShortcutIdentity& identity)
    {
        if (!identity.asin.empty() && IsSafeShortcutKey("a-" + identity.asin))
            return "a-" + identity.asin;
        if (identity.normalized_title.empty())
            return {};
        unsigned char digest[32];
        Sha256(identity.normalized_title, digest);
        return "t-" + Hex(digest, 8);
    }

ShortcutKeyFromIdentities prefers the first a: entry whose key is safe, otherwise the first t:
entry, hashing the substring after "t:". IsSafeShortcutKey accepts non-empty strings of at most
255 characters where every character is alphanumeric or '-' or '_'. ShortcutTitleId uses the
exact body from the Non-negotiable values section.

- [ ] **Step 5: Run the test to verify it passes**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_identity_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-identity-test
    /tmp/lunanx-shortcut-identity-test

Expected: exit 0, no output.

- [ ] **Step 6: Commit**

    git add app/src/forwarder/shortcut_identity.hpp app/src/forwarder/shortcut_identity.cpp tests/shortcut_identity_test.cpp
    git commit -m "feat: derive stable shortcut keys and title IDs"

---

## Task 3: Shortcut registry

**Files:**
- Create: app/src/forwarder/shortcut_registry.hpp
- Create: app/src/forwarder/shortcut_registry.cpp
- Test: tests/shortcut_registry_test.cpp

**Interfaces:**
- Consumes: ShortcutIdentity, ShortcutKey, ShortcutTitleId, ShortcutIdentities, luna::Game,
  luna::NormalizedGameTitle.
- Produces:
  - struct lunanx::ShortcutEntry { std::string key; uint64_t title_id; std::string title;
    std::vector<std::string> identities; };
  - std::size_t lunanx::FindShortcutEntry(const std::vector<ShortcutEntry>&, const
    std::vector<std::string>&);
  - ShortcutEntry lunanx::MakeShortcutEntry(const ShortcutIdentity&, const std::string& title);
  - void lunanx::MergeShortcutEntry(ShortcutEntry&, const ShortcutIdentity&,
    const std::string& title);
  - class lunanx::ShortcutRegistry with Load(), Save(), Entries(), Find(), FindByKey(),
    Ensure().
  - const luna::Game* lunanx::FindGameByShortcutKey(const std::vector<luna::Game>& catalog,
    const std::string& key);

- [ ] **Step 1: Write the failing test**

Create tests/shortcut_registry_test.cpp. It links only shortcut_identity.cpp; the pure registry
functions are inline in the header, so Jansson is not needed.

    #include "forwarder/shortcut_registry.hpp"

    #include <algorithm>
    #include <cassert>
    #include <cstddef>
    #include <cstring>
    #include <vector>

    namespace
    {
    unsigned char g_digest[32];
    }

    extern "C" void sha256CalculateHash(void* hash, const void*, std::size_t)
    {
        std::memcpy(hash, g_digest, 32);
    }

    int main()
    {
        using namespace lunanx;
        for (unsigned int i = 0; i < 32; ++i)
            g_digest[i] = static_cast<unsigned char>(i);

        const ShortcutIdentity with_asin {"B0ABC12345", "goat simulator 3"};
        const ShortcutIdentity without_asin {"", "goat simulator 3"};

        const ShortcutEntry created = MakeShortcutEntry(with_asin, "Goat Simulator 3");
        assert(created.key == "a-B0ABC12345");
        assert(created.title_id == ShortcutTitleId(created.key));
        assert(created.title == "Goat Simulator 3");
        assert(created.identities ==
               (std::vector<std::string>{"a:B0ABC12345", "t:goat simulator 3"}));

        std::vector<ShortcutEntry> entries {created};
        assert(FindShortcutEntry(entries, ShortcutIdentities(with_asin)) == 0);
        assert(FindShortcutEntry(entries, ShortcutIdentities(without_asin)) == 0);
        assert(FindShortcutEntry(entries, {"a:OTHER"}) == entries.size());

        ShortcutEntry merged = created;
        MergeShortcutEntry(merged, without_asin, "Goat Simulator 3 (new)");
        assert(merged.key == "a-B0ABC12345");
        assert(merged.title_id == created.title_id);
        assert(merged.title == "Goat Simulator 3 (new)");
        assert(merged.identities == created.identities);

        const ShortcutEntry title_only = MakeShortcutEntry(without_asin, "Goat Simulator 3");
        assert(title_only.key == "t-0001020304050607");
        assert(title_only.title_id == ShortcutTitleId(title_only.key));

        ShortcutEntry merged_title = title_only;
        MergeShortcutEntry(merged_title, with_asin, "Goat Simulator 3");
        assert(merged_title.key == "t-0001020304050607");
        assert(merged_title.title_id == title_only.title_id);
        assert(std::find(merged_title.identities.begin(), merged_title.identities.end(),
                         "a:B0ABC12345") != merged_title.identities.end());
        return 0;
    }

- [ ] **Step 2: Run the test to verify it fails**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_registry_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-registry-test

Expected: FAIL because forwarder/shortcut_registry.hpp does not exist.

- [ ] **Step 3: Implement the header with inline pure logic**

Create app/src/forwarder/shortcut_registry.hpp. Include "luna/luna_models.hpp",
"shortcut_identity.hpp", <algorithm>, <cstdint>, <optional>, <string>, <vector>.

    namespace lunanx
    {

    struct ShortcutEntry
    {
        std::string key;
        uint64_t title_id = 0;
        std::string title;
        std::vector<std::string> identities;
    };

    inline std::size_t FindShortcutEntry(const std::vector<ShortcutEntry>& entries,
                                         const std::vector<std::string>& identities)
    {
        for (std::size_t index = 0; index < entries.size(); ++index)
            for (const auto& identity : identities)
                if (std::find(entries[index].identities.begin(), entries[index].identities.end(),
                              identity) != entries[index].identities.end())
                    return index;
        return entries.size();
    }

    inline ShortcutEntry MakeShortcutEntry(const ShortcutIdentity& identity,
                                           const std::string& title)
    {
        ShortcutEntry entry;
        entry.identities = ShortcutIdentities(identity);
        entry.key = ShortcutKey(identity);
        entry.title_id = ShortcutTitleId(entry.key);
        entry.title = title;
        return entry;
    }

    inline void MergeShortcutEntry(ShortcutEntry& entry, const ShortcutIdentity& identity,
                                   const std::string& title)
    {
        for (auto& value : ShortcutIdentities(identity))
            if (std::find(entry.identities.begin(), entry.identities.end(), value) ==
                entry.identities.end())
                entry.identities.push_back(std::move(value));
        if (!title.empty())
            entry.title = title;
    }

    class ShortcutRegistry
    {
      public:
        static ShortcutRegistry Load();
        bool Save() const;

        const std::vector<ShortcutEntry>& Entries() const { return entries_; }
        std::optional<ShortcutEntry> Find(const std::vector<std::string>& identities) const;
        std::optional<ShortcutEntry> FindByKey(const std::string& key) const;
        ShortcutEntry Ensure(const ShortcutIdentity& identity, const std::string& title,
                             bool* created = nullptr);

      private:
        std::vector<ShortcutEntry> entries_;
    };

    const luna::Game* FindGameByShortcutKey(const std::vector<luna::Game>& catalog,
                                            const std::string& key);

    } // namespace lunanx

- [ ] **Step 4: Implement the JSON and file layer**

Create app/src/forwarder/shortcut_registry.cpp. Put the origin block first. Include
"shortcut_registry.hpp", "core/app_paths.hpp", "core/atomic_file_replace.hpp",
"core/runtime_journal.hpp", <jansson.h>, <sys/stat.h>, <cstdio>, <cstdlib>, <cstring>,
<optional>, and <switch.h> under __SWITCH__ (for fsdevCommitDevice).

Registry JSON shape:

    {
      "version": 1,
      "shortcuts": [
        {
          "key": "a-B0ABC12345",
          "title_id": "05cd1a1b58981000",
          "title": "Goat Simulator 3",
          "identities": ["a:B0ABC12345", "t:goat simulator 3"]
        }
      ]
    }

The title ID is a 16-digit lowercase hex string, never a JSON number.

Load():
- path = AppHomePath() + "/shortcuts.json". If stat fails, return an empty registry.
- json_load_file(path.c_str(), 0, &error). On failure: remove path + ".bad", rename path to
  path + ".bad", log LogRuntimeEvent("shortcut", "registry_corrupt", error.text), free the
  error, return empty.
- Require a JSON object, integer version == 1, and an array "shortcuts".
- For each item: key must be a safe string; title_id must be a 16-character string parsed with
  std::strtoull(..., 16) that consumes the whole string; title must be a string; identities
  must be a non-empty array of strings. Skip the entry when ShortcutTitleId(key) != title_id.
  Skip duplicate keys and entries with no identities, logging each skip with
  LogRuntimeEvent("shortcut", "registry_entry_skipped", key).
- json_decref the root before returning.

Save():
- PrepareAppStorage().
- Build json_object root with version 1 and a shortcuts array; append one object per entry with
  key, title_id formatted by snprintf("%016llx"), title, and identities.
- json_dumps(root, JSON_INDENT(2) | JSON_PRESERVE_ORDER). If null, decref and return false.
- text = dump; free(dump); text += '\n'; WriteFileAtomically(AppHomePath() + "/shortcuts.json",
  text). On Switch, fsdevCommitDevice("sdmc") after a successful write.
- decref the root and return the write result.

Find(identities) returns entries_[FindShortcutEntry(entries_, identities)] when the index is in
range, otherwise std::nullopt. FindByKey uses std::find_if on entries_. Ensure computes
identities = ShortcutIdentities(identity); if FindShortcutEntry finds an entry, merge into it,
set *created = false, and return it; otherwise push MakeShortcutEntry, set *created = true, and
return the new entry.

FindGameByShortcutKey:
- Return nullptr for an empty key.
- Load the registry. If FindByKey(key) returns an entry, iterate catalog and return the first
  game whose ShortcutIdentities({game.asin, luna::NormalizedGameTitle(game.title)}) shares any
  string with entry.identities.
- Fallback when the registry has no entry: for a key starting with "a-", return the first game
  whose asin equals key.substr(2); for a key starting with "t-", return the first game whose
  ShortcutKey({"", luna::NormalizedGameTitle(game.title)}) equals key. Do not call
  ShortcutKey with the game ASIN in the t- fallback, because that would produce an a- key.
- Return nullptr when nothing matches.

- [ ] **Step 5: Run the test to verify it passes**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_registry_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-registry-test
    /tmp/lunanx-shortcut-registry-test

Expected: exit 0, no output.

- [ ] **Step 6: Commit**

    git add app/src/forwarder/shortcut_registry.hpp app/src/forwarder/shortcut_registry.cpp tests/shortcut_registry_test.cpp
    git commit -m "feat: persist shortcut identities in a registry"

---

## Task 4: Icon converter

**Files:**
- Create: app/src/forwarder/icon_converter.hpp
- Create: app/src/forwarder/icon_converter.cpp
- Test: tests/icon_converter_test.cpp

**Interfaces:**
- Consumes: stb_image, stb_image_write (both already vendored through Borealis).
- Produces:
  - constexpr int lunanx::kShortcutIconSize = 256;
  - constexpr std::size_t lunanx::kShortcutIconMaxBytes = 128 * 1024;
  - bool lunanx::EncodeIconJpeg(const std::uint8_t* rgb, int width, int height,
    std::vector<std::uint8_t>& out, std::string* error = nullptr);
  - bool lunanx::ConvertCoverToJpeg(const std::string& path,
    std::vector<std::uint8_t>& out, std::string* error = nullptr);

- [ ] **Step 1: Write the failing test**

Create tests/icon_converter_test.cpp:

    #define STB_IMAGE_IMPLEMENTATION
    #include <nanovg/stb_image.h>
    #include <stb_image_write.h>

    #include "forwarder/icon_converter.hpp"

    #include <cassert>
    #include <filesystem>
    #include <string>
    #include <vector>

    int main()
    {
        using namespace lunanx;

        std::vector<unsigned char> rgb(320 * 180 * 3);
        for (std::size_t i = 0; i < rgb.size(); i += 3)
        {
            rgb[i + 0] = static_cast<unsigned char>(i % 251);
            rgb[i + 1] = static_cast<unsigned char>((i / 3) % 241);
            rgb[i + 2] = static_cast<unsigned char>((i / 7) % 239);
        }

        std::vector<unsigned char> jpeg;
        assert(EncodeIconJpeg(rgb.data(), 320, 180, jpeg, nullptr));
        assert(jpeg.size() >= 3 && jpeg[0] == 0xff && jpeg[1] == 0xd8 && jpeg[2] == 0xff);
        assert(jpeg.size() < kShortcutIconMaxBytes);

        int width = 0, height = 0, channels = 0;
        unsigned char* decoded = stbi_load_from_memory(jpeg.data(), static_cast<int>(jpeg.size()),
                                                       &width, &height, &channels, 3);
        assert(decoded);
        assert(width == kShortcutIconSize && height == kShortcutIconSize && channels == 3);
        stbi_image_free(decoded);

        assert(!EncodeIconJpeg(nullptr, 10, 10, jpeg, nullptr));
        assert(!EncodeIconJpeg(rgb.data(), 0, 10, jpeg, nullptr));

        const auto path = std::filesystem::temp_directory_path() / "lunanx-icon-test.bmp";
        assert(stbi_write_bmp(path.string().c_str(), 320, 180, 3, rgb.data()));
        std::vector<unsigned char> from_file;
        std::string error;
        assert(ConvertCoverToJpeg(path.string(), from_file, &error));
        assert(from_file.size() >= 3 && from_file.size() < kShortcutIconMaxBytes);
        std::filesystem::remove(path);
        return 0;
    }

- [ ] **Step 2: Run the test to verify it fails**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      -Iextern/borealis/library/include/borealis/extern \
      -Iextern/borealis/library/lib/extern/glfw/deps \
      tests/icon_converter_test.cpp app/src/forwarder/icon_converter.cpp \
      -o /tmp/lunanx-icon-test

Expected: FAIL because forwarder/icon_converter.hpp does not exist.

- [ ] **Step 3: Implement the header**

Create app/src/forwarder/icon_converter.hpp:

    #pragma once

    #include <cstddef>
    #include <cstdint>
    #include <string>
    #include <vector>

    namespace lunanx
    {

    constexpr int kShortcutIconSize = 256;
    constexpr std::size_t kShortcutIconMaxBytes = 128 * 1024;

    // Stretches an RGB buffer to 256x256 and encodes a quality-90 JPEG. Rejects a result of
    // kShortcutIconMaxBytes or more.
    bool EncodeIconJpeg(const std::uint8_t* rgb, int width, int height,
                        std::vector<std::uint8_t>& out, std::string* error = nullptr);

    // Loads any image stb_image understands and calls EncodeIconJpeg.
    bool ConvertCoverToJpeg(const std::string& path, std::vector<std::uint8_t>& out,
                            std::string* error = nullptr);

    } // namespace lunanx

- [ ] **Step 4: Implement the converter**

Create app/src/forwarder/icon_converter.cpp. Put the origin block first. Then define
STB_IMAGE_WRITE_IMPLEMENTATION before including <stb_image_write.h>; include
<nanovg/stb_image.h> for the declarations only (nanovg.c owns the stb_image implementation).
Include <algorithm>, <cmath>, <cstring>.

EncodeIconJpeg:
- Clear out. If rgb is null, width <= 0, or height <= 0, set *error to
  "The cover image is empty." and return false.
- Bilinear-resize the RGB buffer into a 256x256x3 std::vector. For each destination pixel,
  map its center to source coordinates, clamp to the source bounds, and interpolate the four
  neighbours per channel.
- Encode with a callback that appends bytes to out:

    auto append = [](void* context, void* data, int size) {
        auto* bytes = static_cast<std::vector<std::uint8_t>*>(context);
        const auto* begin = static_cast<const std::uint8_t*>(data);
        bytes->insert(bytes->end(), begin, begin + size);
    };

- Call stbi_write_jpg_to_func(append, &out, kShortcutIconSize, kShortcutIconSize, 3,
  resized.data(), 90). If it returns 0, clear out, set *error to
  "The cover could not be encoded as JPEG.", and return false.
- If out.size() >= kShortcutIconMaxBytes, clear out, set *error to
  "The shortcut icon is too large.", and return false.
- Return true.

ConvertCoverToJpeg:
- out.clear(). stbi_load(path.c_str(), &width, &height, &channels, 3). If null, set *error to
  "The cover image could not be read." and return false.
- Call EncodeIconJpeg with the decoded pixels, stbi_image_free the buffer, and return the
  result. Do not leak the buffer on the error path.

- [ ] **Step 5: Run the test to verify it passes**

Run:

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      -Iextern/borealis/library/include/borealis/extern \
      -Iextern/borealis/library/lib/extern/glfw/deps \
      tests/icon_converter_test.cpp app/src/forwarder/icon_converter.cpp \
      -o /tmp/lunanx-icon-test
    /tmp/lunanx-icon-test

Expected: exit 0, no output.

- [ ] **Step 6: Commit**

    git add app/src/forwarder/icon_converter.hpp app/src/forwarder/icon_converter.cpp tests/icon_converter_test.cpp
    git commit -m "feat: convert shortcut covers to 256px JPEG icons"

---

## Task 5: Cached poster file

**Files:**
- Modify: app/src/ui/cover_image_cache.hpp
- Modify: app/src/ui/cover_image_cache.cpp

**Interfaces:**
- Consumes: existing ResizeAmazonImageUrl, CachePathForUrl, ReadCachedImage, Loader(),
  ImageLoader::Load.
- Produces: std::string lunanx::EnsureCachedPosterFile(const std::string& image_url);
  returns the cached 300px poster path, downloading synchronously when needed, or an empty
  string.

- [ ] **Step 1: Expose the synchronous loader**

In app/src/ui/cover_image_cache.cpp, add this public method to ImageLoader, next to the
other public methods and before the private Load:

    ImageData LoadNow(const std::string& key, const std::string& url, int max_width)
    {
        return Load(key, url, max_width);
    }

Load uses only local state plus the static shrink mutex, so calling it from a brls::async
worker is safe.

- [ ] **Step 2: Declare the poster helper**

In app/src/ui/cover_image_cache.hpp, next to SetCachedPosterImage, declare:

    // Returns the cached 300px poster path, downloading it synchronously when needed.
    // Returns an empty string when the cover is unavailable.
    std::string EnsureCachedPosterFile(const std::string& image_url);

- [ ] **Step 3: Implement the helper**

In app/src/ui/cover_image_cache.cpp, in namespace lunanx, add:

    std::string EnsureCachedPosterFile(const std::string& image_url)
    {
        if (image_url.empty())
            return {};
        const std::string url = ResizeAmazonImageUrl(image_url, kPosterWidth);
        const std::string key = url + "#w" + std::to_string(kPosterWidth);
        const std::string path = CachePathForUrl(key);
        std::string bytes;
        if (ReadCachedImage(path, bytes))
            return path;
        const ImageData data = Loader().LoadNow(key, url, kPosterWidth);
        return data && !data->empty() ? path : std::string {};
    }

Do not change the existing async image path, priority queues, or cache eviction.

- [ ] **Step 4: Verify the file compiles**

The Switch build in Task 12 compiles this file. The on-device checklist covers a cached cover,
a downloaded cover, and the missing-cover fallback.

- [ ] **Step 5: Commit**

    git add app/src/ui/cover_image_cache.hpp app/src/ui/cover_image_cache.cpp
    git commit -m "feat: expose cached poster files for shortcuts"

---

## Task 6: Vendor and adapt the Cemu-nx installer

**Files:**
- Create: app/src/forwarder/vendor/forwarder.h
- Create: app/src/forwarder/vendor/forwarder.cpp
- Create: app/src/forwarder/vendor/forwarder_structs.h
- Create: app/src/forwarder/vendor/README.md

**Interfaces:**
- Consumes: libnx spl, ncm, ns; romfs:/fwd/hbl.nso, hbl.npdm, default.nacp.
- Produces:
  - struct ForwarderRequest { std::uint64_t title_id; std::string title; std::string author;
    std::string config_directory; std::string application_nro_path; std::string arguments;
    std::vector<std::uint8_t> icon_jpeg; };
  - enum class ForwarderStage : int { Validation, CryptoService, ContentService,
    ApplicationService, HeaderKey, Configuration, Permissions, Build, Content, Metadata,
    ConfigurationCommit, ApplicationRecord };
  - struct ForwarderResult { bool ok; ForwarderStage stage; std::uint32_t result;
    std::string detail; };
  - ForwarderResult forwarder_create(const ForwarderRequest& request);

- [ ] **Step 1: Copy the pinned upstream files**

From /tmp/opencode/Cemu-nx/switch_launcher/source/ copy forwarder.cpp, forwarder.h and
forwarder_structs.h into app/src/forwarder/vendor/. If the local copy is missing, clone
https://github.com/NaGaa95/Cemu-nx and check out
2979481dfd2e1933e453af8a6e8e6f1476538530.

Add this notice at the top of each copied file:

    // Vendored from Cemu-nx (https://github.com/NaGaa95/Cemu-nx),
    // commit 2979481dfd2e1933e453af8a6e8e6f1476538530.
    // Original: switch_launcher/source/forwarder.cpp (or forwarder.h / forwarder_structs.h).
    // Copyright (c) 2025 naga. Licensed under MPL-2.0; see THIRD_PARTY_NOTICES.md and
    // licenses/Cemu-nx-MPL-2.0.txt.
    // Modified for LunaNX: title ID, config directory, icon bytes and application NRO are
    // supplied by the caller; the Cemu launcher and legacy-forwarder cleanup are removed.

Create vendor/README.md recording the upstream URL, commit, copied files, license, and every
local change listed in this task.

- [ ] **Step 2: Replace the public API**

Replace forwarder.h with:

    #pragma once

    #include <cstddef>
    #include <cstdint>
    #include <string>
    #include <vector>

    struct ForwarderRequest
    {
        std::uint64_t title_id = 0;
        std::string title;
        std::string author;
        std::string config_directory;       // sdmc:/switch/LunaNX/forwarders
        std::string application_nro_path;   // sdmc:/switch/LunaNX/LunaNX.nro
        std::string arguments;              // --game "a-..." or empty for the launcher
        std::vector<std::uint8_t> icon_jpeg;
    };

    enum class ForwarderStage : int
    {
        Validation = 0,
        CryptoService,
        ContentService,
        ApplicationService,
        HeaderKey,
        Configuration,
        Permissions,
        Build,
        Content,
        Metadata,
        ConfigurationCommit,
        ApplicationRecord,
    };

    struct ForwarderResult
    {
        bool ok = false;
        ForwarderStage stage = ForwarderStage::Validation;
        std::uint32_t result = 0;
        std::string detail;
    };

    ForwarderResult forwarder_create(const ForwarderRequest& request);

- [ ] **Step 3: Remove the Cemu-specific code**

In forwarder.cpp remove:
- the SDL2, SDL_image, turbojpeg and dirent includes; keep <unistd.h> for fsync;
- g_forwarderSelfPath, kLauncherNro, makeNacpIcon, resolveLauncherPath,
  forwarder_create_launcher, makeForwarderTitleId, parseForwarderConfigName,
  safeForwarderGameKey, legacyGameConfigMatches, findLegacyForwarders,
  removeLegacyForwarder, LegacyForwarderConfig, readForwarderConfigFile,
  readForwarderConfig, and the legacy cleanup call at the end of install_forwarder.

Keep derive_header_key, ns_app_init, ns_app_exit, ns_push_application_record,
ns_invalidate_control_cache, every NCA/CNMT/PFS0/romfs builder, patch_npdm, patch_nacp,
readFile, queryRegularFile, validateForwarderConfig, ForwarderConfigTransaction,
registerContent, installContentMeta, rollbackContentMeta, removeRegisteredContent,
removeReplacedOrphanContent, snapshotContentMeta, restoreContentMeta, contentIdEqual and
containsContentId.

- [ ] **Step 4: Parameterize the config transaction**

Change ForwarderConfigTransaction::stage to:

    Result stage(const std::string& directory, u64 tid, const std::string& nroPath,
                 const std::string& args)
    {
        struct stat directoryStat {};
        if (mkdir(directory.c_str(), 0777) != 0 &&
            (errno != EEXIST || stat(directory.c_str(), &directoryStat) != 0 ||
             !S_ISDIR(directoryStat.st_mode)))
            return kForwarderIoError;

        char pathBuffer[256];
        const int length = snprintf(pathBuffer, sizeof(pathBuffer), "%s/%016llx.cfg",
                                    directory.c_str(), static_cast<unsigned long long>(tid));
        if (length < 0 || static_cast<size_t>(length) >= sizeof(pathBuffer))
            return kForwarderIoError;
        path = pathBuffer;
        temp = path + ".tmp";
        backup = path + ".old";
        // Keep the existing recovery, validation and fsync code unchanged.
    }

Keep the existing body after these lines. It must write exactly two NUL-terminated strings:

    fwrite(nroPath.c_str(), 1, nroPath.size() + 1, file)
    fwrite(args.c_str(), 1, args.size() + 1, file)

The final NUL of args must be the last byte of the file; validateForwarderConfig enforces it.
Keep fsync, validateForwarderConfig(temp), fsdevCommitDevice("sdmc"), and the commit/rollback
rename logic.

- [ ] **Step 5: Replace install_forwarder and forwarder_create**

Use this internal signature:

    Result install_forwarder(const ForwarderRequest& request, const std::vector<u8>& nsoData,
                             std::vector<u8> npdmData, NacpStruct nacp,
                             ForwarderStage& stage)

Validation stage, before any service work:
- request.title_id != 0;
- (request.title_id & 0xFFFF000000000000ULL) == 0x0500000000000000ULL;
- (request.title_id & 0x0000000000000FFFULL) == 0;
- title, config_directory and application_nro_path are non-empty;
- icon_jpeg.size() >= 3 and < 0x20000 and starts with FF D8 FF;
- application_nro_path.size() < FS_MAX_PATH, starts with "sdmc:/", and contains none of
  quote, CR, LF;
- queryRegularFile(application_nro_path, exists) succeeds and exists is true.

Then:
- Trim trailing '/' from a copy of config_directory while its size is greater than 1.
- Quote application_nro_path only when it contains a space or tab. argv0 is the quoted or
  unquoted path.
- args = request.arguments.empty() ? argv0 : argv0 + " " + request.arguments.
- Reject when application_nro_path.size() + args.size() + 2 > 2046.
- stage = HeaderKey; derive_header_key(headerKey).
- stage = Configuration; config.stage(directory, request.title_id, application_nro_path, args).
- stage = Permissions; patch_npdm(npdmData, request.title_id); on failure rollback config and
  return kForwarderIoError.
- stage = Build; program NCA from exefs "main" (nsoData) and "main.npdm" (npdmData); control
  NCA from patch_nacp(nacp, request.title, request.author, request.title_id) and
  request.icon_jpeg; meta NCA from create_meta_nca.
- stage = Content; registerContent; RegisteredContentGuard.
- stage = Metadata; installContentMeta with the existing metaBackup and safeToRemoveContent
  handling.
- stage = ConfigurationCommit; config.commit(); on failure rollback metadata/content/config.
- stage = ApplicationRecord; nsDeleteApplicationEntity, ns_push_application_record; on failure
  restore exactly as the original does.
- ns_invalidate_control_cache, config.finish(), removeReplacedOrphanContent.
- Return 0.

Replace the NACP string copy with a UTF-8-safe helper and use it for every lang.name and
lang.author. Include <algorithm> for std::min and <cstring> for std::memcpy:

    void copy_nacp_text(char* destination, std::size_t size, const std::string& text)
    {
        std::size_t count = std::min(text.size(), size - 1);
        while (count > 0 && count < text.size() &&
               (static_cast<unsigned char>(text[count]) & 0xC0) == 0x80)
            --count;
        std::memcpy(destination, text.data(), count);
        destination[count] = '\0';
    }

forwarder_create reads the three romfs assets once, copies default.nacp into a NacpStruct,
initializes splCrypto, ncm and ns in that order, calls install_forwarder inside try/catch,
exits the initialized services in reverse order, and fills ForwarderResult:
ok = R_SUCCEEDED(rc); stage; result = rc; leave detail empty on success; on failure set
detail = forwarderStageError(stage) and append " (0x%08X)". Add the Validation case to
forwarderStageError with
"The shortcut request is invalid". Use "Forwarder assets missing." when a romfs asset cannot
be read.

- [ ] **Step 6: Verify no Cemu-specific dependency remains**

Run:

    grep -R --include='*.cpp' --include='*.h' "SDL2\|turbojpeg\|cemu-forwarder\|/switch/cemu" app/src/forwarder/vendor && exit 1 || true
    grep -R --include='*.cpp' --include='*.h' "makeForwarderTitleId\|forwarder_create_launcher\|findLegacyForwarders" app/src/forwarder/vendor && exit 1 || true

Expected: both commands exit 0 with no matches.

- [ ] **Step 7: Commit**

    git add app/src/forwarder/vendor
    git commit -m "feat: vendor and adapt the Cemu-nx forwarder installer"

---

## Task 7: Add the fwd trampoline

**Files:**
- Create: forwarder/fwd/main.c
- Create: forwarder/fwd/trampoline.s
- Create: forwarder/fwd/hbl.json
- Create: forwarder/fwd/Makefile
- Create: forwarder/fwd/LICENSE.md
- Create: forwarder/fwd/README.md
- Create: forwarder/fwd/.gitignore

**Interfaces:**
- Consumes: the config file written by Task 6.
- Produces: hbl.nso, hbl.npdm and default.nacp in the build output directory.

- [ ] **Step 1: Copy the trampoline**

Copy main.c, trampoline.s, hbl.json, Makefile and LICENSE.md from
/tmp/opencode/Cemu-nx/switch_launcher/fwd/ into forwarder/fwd/.

- [ ] **Step 2: Point the trampoline at LunaNX**

In main.c change exactly these values:
- FWD_CFG_DIR becomes "/switch/LunaNX/forwarders/".
- EXIT_DETECTION_STR becomes "__LUNANX_FORWARDER_EXIT__".
- g_noticeText becomes "LunaNX " VERSION.

Keep the rest unchanged, including __nx_applet_type = AppletType_Application, the NRO
chainload, the argv handoff and the exit-detection path.

- [ ] **Step 3: Rebrand the Makefile**

In forwarder/fwd/Makefile:
- Keep DEVKITPRO ?= /opt/devkitpro.
- Leave OUT := ../romfs/fwd and VERSION ?= 1.3.4 as upstream; CMake passes OUT and VERSION
  on the make command line. For a manual build, pass VERSION=3.1.
- Set AUTHOR := LunaNX.
- Change the nacptool line to:
      $(TOOLS)/nacptool --create LunaNX $(AUTHOR) $(VERSION) $@
- Keep the -ffile-prefix-map=$(CURDIR)=. and -fmacro-prefix-map=$(CURDIR)=. flags.
- The nacptool VERSION comes from PROJECT_VERSION_STRING; keep it equal to kAppVersion.

hbl.json and trampoline.s stay byte-identical to upstream.

- [ ] **Step 4: Record the upstream provenance**

forwarder/fwd/README.md records the upstream URL, commit
2979481dfd2e1933e453af8a6e8e6f1476538530, the copied files, the ISC license, and the three
local changes. LICENSE.md keeps the nx-hbloader ISC text. Create forwarder/fwd/.gitignore
containing hbl.elf so the build intermediate is never staged.

- [ ] **Step 5: Build the trampoline**

Run inside the devkitPro container from Task 12, or after it is available:

    make -C forwarder/fwd OUT=/tmp/opencode/lunanx-fwd VERSION=3.1 DEVKITPRO=/opt/devkitpro
    ls -l /tmp/opencode/lunanx-fwd/hbl.nso /tmp/opencode/lunanx-fwd/hbl.npdm /tmp/opencode/lunanx-fwd/default.nacp

Expected: all three files exist and are non-empty.

- [ ] **Step 6: Commit**

    git add forwarder/fwd
    git commit -m "feat: add the LunaNX fwd trampoline"

---

## Task 8: Build and package fwd in CMake

**Files:**
- Modify: CMakeLists.txt

**Interfaces:**
- Consumes: forwarder/fwd/Makefile and the DEVKITPRO toolchain.
- Produces: a LunaNX_fwd target and fwd/hbl.nso, fwd/hbl.npdm, fwd/default.nacp in the NRO
  romfs.

- [ ] **Step 1: Add the fwd target**

After PROJECT_VERSION_STRING is set and before the LunaNX.nro target, add:

    set(FWD_BUILD_DIR "${CMAKE_BINARY_DIR}/fwd")
    find_program(MAKE_EXECUTABLE NAMES make gmake REQUIRED)
    add_custom_target(LunaNX_fwd
        COMMAND ${MAKE_EXECUTABLE} -C "${CMAKE_CURRENT_SOURCE_DIR}/forwarder/fwd"
                OUT="${FWD_BUILD_DIR}" VERSION="${PROJECT_VERSION_STRING}"
                DEVKITPRO="${DEVKITPRO}"
        BYPRODUCTS
            "${FWD_BUILD_DIR}/hbl.nso"
            "${FWD_BUILD_DIR}/hbl.npdm"
            "${FWD_BUILD_DIR}/default.nacp"
        COMMENT "Building the LunaNX forwarder trampoline"
        VERBATIM)

- [ ] **Step 2: Make the NRO depend on fwd**

In add_custom_target(${PROJECT_NAME}.nro ...), change:

    DEPENDS ${PROJECT_NAME}

to:

    DEPENDS ${PROJECT_NAME} LunaNX_fwd

- [ ] **Step 3: Copy the assets into romfs**

After the make_directory ${PROJECT_ROMFS_DIR} line, add:

    COMMAND ${CMAKE_COMMAND} -E make_directory ${PROJECT_ROMFS_DIR}/fwd

Before the elf2nro command, add:

    COMMAND ${CMAKE_COMMAND} -E copy_directory ${FWD_BUILD_DIR} ${PROJECT_ROMFS_DIR}/fwd

- [ ] **Step 4: Verify the target**

In the devkitPro container, run:

    cmake -B build -G Ninja
    cmake --build build --target LunaNX_fwd -j"$(nproc)"
    ls -l build/fwd/hbl.nso build/fwd/hbl.npdm build/fwd/default.nacp

Expected: all three files exist.

- [ ] **Step 5: Commit**

    git add CMakeLists.txt
    git commit -m "build: package fwd assets in the LunaNX romfs"

---

## Task 9: Shortcut service

**Files:**
- Create: app/src/forwarder/shortcut_service.hpp
- Create: app/src/forwarder/shortcut_service.cpp

**Interfaces:**
- Consumes: ShortcutRegistry, ShortcutIdentity, forwarder_create, AppHomePath,
  LogRuntimeEvent, libnx applet.
- Produces:
  - struct lunanx::ShortcutRequest { std::string title; std::vector<std::uint8_t> icon_jpeg;
    std::string app_nro_path; ShortcutIdentity identity; bool launcher = false; };
  - struct lunanx::ShortcutResult { bool ok = false; std::string detail; };
  - ShortcutResult lunanx::CreateOrUpdateShortcut(const ShortcutRequest& request);
  - bool lunanx::IsAppletMode();

- [ ] **Step 1: Write the header**

Create app/src/forwarder/shortcut_service.hpp:

    #pragma once

    #include "shortcut_identity.hpp"

    #include <cstdint>
    #include <string>
    #include <vector>

    namespace lunanx
    {

    struct ShortcutRequest
    {
        std::string title;
        std::vector<std::uint8_t> icon_jpeg;
        std::string app_nro_path;
        ShortcutIdentity identity;   // ignored for the launcher
        bool launcher = false;
    };

    struct ShortcutResult
    {
        bool ok = false;
        std::string detail;          // English stage detail for the dialog/journal
    };

    ShortcutResult CreateOrUpdateShortcut(const ShortcutRequest& request);
    bool IsAppletMode();

    } // namespace lunanx

- [ ] **Step 2: Implement the applet and path checks**

Create app/src/forwarder/shortcut_service.cpp. Put the origin block first. Include
"shortcut_service.hpp", "shortcut_registry.hpp", "vendor/forwarder.h", "core/app_paths.hpp",
"core/runtime_journal.hpp", <sys/stat.h>, <cctype>, <cstdio>, <cstring>. Include <switch.h>
only under __SWITCH__.

    bool IsAppletMode()
    {
    #ifdef __SWITCH__
        const AppletType type = appletGetAppletType();
        return type != AppletType_Application && type != AppletType_SystemApplication;
    #else
        return false;
    #endif
    }

    bool IsValidNroPath(const std::string& path)
    {
        if (path.rfind("sdmc:/", 0) != 0 || path.size() >= FS_MAX_PATH)
            return false;
        if (path.find_first_of("\"\r\n") != std::string::npos)
            return false;
        std::string extension = path.size() >= 4 ? path.substr(path.size() - 4) : "";
        for (char& c : extension)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (extension != ".nro")
            return false;
        struct stat info {};
        return stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode);
    }

- [ ] **Step 3: Implement the installer call**

Add a file-local Install(request, key, title_id, title, arguments) that:
- returns {false, "LunaNX must be launched from its .nro on the SD card."} when the NRO path
  is invalid, and {false, "The shortcut icon is invalid."} when the icon bytes are invalid
  (size < 3, size >= 128 * 1024, or not FF D8 FF);
- fills ForwarderRequest with author "LunaNX", config_directory AppHomePath() +
  "/forwarders", application_nro_path request.app_nro_path, arguments, icon_jpeg and title;
- calls forwarder_create;
- logs

    LogRuntimeEvent("shortcut", installed.ok ? "installed" : "install_failed",
                    key + " stage=" + std::to_string(static_cast<int>(installed.stage)) +
                    " " + installed.detail);

- returns {installed.ok, installed.detail}.

- [ ] **Step 4: Implement CreateOrUpdateShortcut**

    ShortcutResult CreateOrUpdateShortcut(const ShortcutRequest& request)
    {
        if (request.launcher)
            return Install(request, ShortcutLauncherKey(),
                           ShortcutTitleId(ShortcutLauncherKey()), "LunaNX", "");

        if (ShortcutKey(request.identity).empty())
            return {false, "The game has no stable shortcut identity."};

        ShortcutRegistry registry = ShortcutRegistry::Load();
        const ShortcutRegistry previous = registry;
        bool created = false;
        const ShortcutEntry entry = registry.Ensure(request.identity, request.title, &created);
        if (entry.key.empty() || !registry.Save())
        {
            LogRuntimeEvent("shortcut", "registry_failed", request.title);
            return {false, "Could not write the shortcut registry."};
        }

        const ShortcutResult result =
            Install(request, entry.key, entry.title_id, entry.title,
                    ShortcutGameArguments(entry.key));
        if (!result.ok)
        {
            registry = previous;
            if (!registry.Save())
                LogRuntimeEvent("shortcut", "registry_rollback_failed", entry.key);
        }
        return result;
    }

ShortcutRegistry is copy-assignable (it has a single vector member).

- [ ] **Step 5: Verify the service builds**

The Switch build in Task 12 compiles this file. The Task 13 checklist covers install, update,
applet mode, invalid NRO and rollback.

- [ ] **Step 6: Commit**

    git add app/src/forwarder/shortcut_service.hpp app/src/forwarder/shortcut_service.cpp
    git commit -m "feat: install and update LunaNX HOME shortcuts"

---

## Task 10: UI, launch intent and translations

**Files:**
- Modify: app/src/main.cpp
- Modify: app/src/ui/library_view.hpp
- Modify: app/src/ui/library_view.cpp
- Modify: app/src/core/i18n.cpp

**Interfaces:**
- Consumes: LaunchIntent, ShortcutService, ShortcutRegistry, EnsureCachedPosterFile,
  ConvertCoverToJpeg, existing LibraryView state.
- Produces: the main-menu action, install dialogs, and launch-intent consumption.

### 10.1 Store the intent in main.cpp

Add #include "core/launch_intent.hpp". Remove the (void)argc; and (void)argv; lines. Keep
PrepareAppStorage() first so stat("sdmc:/...") works. After InitializeRuntimeJournal, add:

    lunanx::LaunchIntent intent = lunanx::ParseLaunchIntent(argc, argv);
    if (!intent.game_key.empty())
        lunanx::LogRuntimeEvent("app", "launch_intent", intent.game_key);
    lunanx::SetLaunchIntent(std::move(intent));

### 10.2 Add the LibraryView members

Add #include "forwarder/shortcut_service.hpp" to app/src/ui/library_view.hpp and declare:

    void CreateShortcutForSelected();
    void InstallShortcut(const luna::Game& game, bool launcher);
    void ShowShortcutResult(const ShortcutResult& result, const std::string& game_title,
                            bool launcher);
    void TryConsumeLaunchIntent();

    bool shortcut_busy_ = false;
    bool launch_intent_consumed_ = false;

Add these includes to app/src/ui/library_view.cpp:

    #include "core/launch_intent.hpp"
    #include "forwarder/icon_converter.hpp"
    #include "forwarder/shortcut_registry.hpp"

### 10.3 Add the main-menu entry

In ShowMainMenu, inside the existing if (!catalog_.empty() && rendered_layout_ != "List")
block, after the Rechercher entry, add:

    if (!selected_id_.empty() && !shortcut_busy_)
    {
        labels.push_back(Tr("Créer un raccourci"));
        actions.push_back([this] { CreateShortcutForSelected(); });
    }

This hides the entry in the list layout and when no game is selected.

### 10.4 Implement the create flow

    void LibraryView::CreateShortcutForSelected()
    {
        const luna::Game* selected = FindSectionGame(selected_id_);
        if (!selected || shortcut_busy_)
            return;
        const luna::Game game = *selected;
        auto alive = alive_;

        if (IsAppletMode())
        {
            auto* dialog = new brls::Dialog(
                Tr("LunaNX fonctionne en mode applet. Installe d'abord le raccourci LunaNX, puis "
                   "relance LunaNX depuis le menu HOME pour créer le raccourci du jeu."));
            dialog->addButton(Tr("Annuler"), [] {});
            dialog->addButton(Tr("Installer le raccourci LunaNX"), [this, alive, game] {
                brls::sync([this, alive, game] {
                    if (*alive)
                        InstallShortcut(game, true);
                });
            });
            dialog->setCancelable(true);
            dialog->open();
            return;
        }

        auto* dialog = new brls::Dialog(TrFormat(
            "Le raccourci de {} apparaîtra sur le menu HOME. Tu pourras lancer le jeu directement "
            "depuis la console.",
            {game.title}));
        dialog->addButton(Tr("Annuler"), [] {});
        dialog->addButton(Tr("Créer"), [this, alive, game] {
            brls::sync([this, alive, game] {
                if (*alive)
                    InstallShortcut(game, false);
            });
        });
        dialog->setCancelable(true);
        dialog->open();
    }

### 10.5 Implement the install flow

    void LibraryView::InstallShortcut(const luna::Game& game, bool launcher)
    {
        if (shortcut_busy_)
            return;
        shortcut_busy_ = true;
        const std::string nro_path = GetLaunchIntent().app_nro_path;
        const std::string game_title = launcher ? "LunaNX" : game.title;
        auto alive = alive_;
        SetStatus(Tr("Création du raccourci…"));

        brls::async([this, alive, game, launcher, nro_path] {
            std::string path = launcher ? "romfs:/icon/icon.jpg"
                                        : EnsureCachedPosterFile(game.image_portrait);
            if (!launcher && path.empty())
                path = "romfs:/img/lunanx_cover.png";

            std::vector<std::uint8_t> icon;
            std::string error;
            if (!ConvertCoverToJpeg(path, icon, &error))
            {
                brls::sync([this, alive, error] {
                    if (!*alive)
                        return;
                    shortcut_busy_ = false;
                    RestoreStatus();
                    auto* dialog = new brls::Dialog(
                        error.empty() ? "Icon conversion failed." : error);
                    dialog->addButton(Tr("Fermer"), [] {});
                    dialog->open();
                });
                return;
            }

            ShortcutRequest request;
            request.title = launcher ? "LunaNX" : game.title;
            request.icon_jpeg = std::move(icon);
            request.app_nro_path = nro_path;
            request.identity = {game.asin, luna::NormalizedGameTitle(game.title)};
            request.launcher = launcher;

            brls::sync([this, alive, request = std::move(request), game_title, launcher]() mutable {
                if (!*alive)
                    return;
                const ShortcutResult result = CreateOrUpdateShortcut(request);
                shortcut_busy_ = false;
                RestoreStatus();
                ShowShortcutResult(result, game_title, launcher);
            });
        });
    }

### 10.6 Show the result

    void LibraryView::ShowShortcutResult(const ShortcutResult& result,
                                         const std::string& game_title, bool launcher)
    {
        std::string body;
        if (!result.ok)
            body = result.detail.empty() ? "The shortcut could not be installed." : result.detail;
        else if (launcher)
            body = Tr("Raccourci LunaNX créé. Retourne au menu HOME, lance LunaNX depuis le nouveau "
                      "raccourci, puis recrée le raccourci du jeu.");
        else
            body = TrFormat("Le raccourci de {} est prêt. Un redémarrage du menu HOME peut être "
                            "nécessaire pour qu'il apparaisse.",
                            {game_title});

        auto* dialog = new brls::Dialog((result.ok ? Tr("Raccourci créé") : Tr("Échec du raccourci")) +
                                        "\n\n" + body);
        dialog->addButton(Tr("Fermer"), [] {});
        dialog->open();
    }

### 10.7 Consume the launch intent

    void LibraryView::TryConsumeLaunchIntent()
    {
        if (launch_intent_consumed_)
            return;
        const auto& intent = GetLaunchIntent();
        if (intent.game_key.empty())
            return;
        launch_intent_consumed_ = true;

        const luna::Game* game = FindGameByShortcutKey(catalog_, intent.game_key);
        if (!game)
        {
            ClearLaunchIntent();
            auto* dialog = new brls::Dialog(Tr("Jeu introuvable") + "\n\n" +
                                            Tr("Ce raccourci ne correspond à aucun jeu du catalogue Luna."));
            dialog->addButton(Tr("Fermer"), [] {});
            dialog->open();
            return;
        }

        const luna::Game copy = *game;
        ClearLaunchIntent();
        auto alive = alive_;
        brls::sync([this, alive, copy] {
            if (*alive)
                Launch(copy);
        });
    }

Call TryConsumeLaunchIntent() at the end of ShowCatalog for the carousel path and just before
the return in the list-layout path. Do not call it when the catalog is empty; the intent stays
pending for the next successful load, which covers sign-in.

### 10.8 Add the translations

Append the entries from Appendix A to kTranslations in app/src/core/i18n.cpp, before the closing
}; of the table. Keep the existing column order: en, de, es, it, pt, ru, zh, pl, nl, sv.

### 10.9 Verify the UI

The Switch build in Task 12 compiles the UI. On-device, verify:
- the menu entry appears in the carousel and not in the list layout;
- applet mode offers only the launcher shortcut;
- application mode installs the game tile;
- a launched tile opens the game after the catalog loads;
- a missing game shows "Jeu introuvable";
- a failed icon conversion shows the converter error and leaves no tile.

### 10.10 Commit

    git add app/src/main.cpp app/src/ui/library_view.hpp app/src/ui/library_view.cpp app/src/core/i18n.cpp
    git commit -m "feat: add the HOME shortcut action and launch flow"

---

## Task 11: Licensing and notices

**Files:**
- Create: licenses/Cemu-nx-MPL-2.0.txt
- Create: licenses/nx-hbloader-ISC.txt
- Modify: THIRD_PARTY_NOTICES.md
- Keep: forwarder/fwd/LICENSE.md

**Interfaces:**
- Consumes: the upstream license files.
- Produces: complete attribution for the vendored installer and trampoline.

- [ ] **Step 1: Copy the license texts**

    cp /tmp/opencode/Cemu-nx/LICENSE.txt licenses/Cemu-nx-MPL-2.0.txt
    cp /tmp/opencode/Cemu-nx/switch_launcher/fwd/LICENSE.md licenses/nx-hbloader-ISC.txt

The nx-hbloader text must stay identical to forwarder/fwd/LICENSE.md.

- [ ] **Step 2: Add the notice rows**

In THIRD_PARTY_NOTICES.md, add these two rows after the Nunito row:

    | Cemu-nx (naga) | NCA/NPDM/CNMT forwarder installer adapted for LunaNX HOME shortcuts | MPL-2.0 | [Cemu-nx-MPL-2.0.txt](licenses/Cemu-nx-MPL-2.0.txt) |
    | nx-hbloader | fwd trampoline used to chainload LunaNX.nro | ISC | [nx-hbloader-ISC.txt](licenses/nx-hbloader-ISC.txt) |

Add this paragraph below the table, before the GPL paragraph:

    The Cemu-nx-derived installer is in app/src/forwarder/vendor/ and the nx-hbloader-derived
    trampoline is in forwarder/fwd/. Both are pinned to Cemu-nx commit
    2979481dfd2e1933e453af8a6e8e6f1476538530; the local changes are recorded in the README
    files next to each copy.

Do not remove or weaken the existing GPL-3.0 statement.

- [ ] **Step 3: Verify**

    test -s licenses/Cemu-nx-MPL-2.0.txt
    test -s licenses/nx-hbloader-ISC.txt
    grep -n "Cemu-nx\|nx-hbloader" THIRD_PARTY_NOTICES.md

Expected: both tests exit 0 and the grep prints the two rows and the paragraph.

- [ ] **Step 4: Commit**

    git add THIRD_PARTY_NOTICES.md licenses/Cemu-nx-MPL-2.0.txt licenses/nx-hbloader-ISC.txt
    git commit -m "docs: add Cemu-nx and nx-hbloader notices"

---

## Task 12: Build and provenance verification

**Files:** none (verification only; fix and commit only if the build exposes a real defect).

**Interfaces:**
- Consumes: every previous task.
- Produces: host-test evidence, build/LunaNX.nro, and a provenance inspection report.

### 12.1 Run the host tests

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/launch_intent_test.cpp app/src/core/launch_intent.cpp -o /tmp/lunanx-launch-test
    /tmp/lunanx-launch-test

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_identity_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-identity-test
    /tmp/lunanx-shortcut-identity-test

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      tests/shortcut_registry_test.cpp app/src/forwarder/shortcut_identity.cpp \
      -o /tmp/lunanx-shortcut-registry-test
    /tmp/lunanx-shortcut-registry-test

    c++ -std=c++20 -Wall -Wextra -Werror -Iapp/src \
      -Iextern/borealis/library/include/borealis/extern \
      -Iextern/borealis/library/lib/extern/glfw/deps \
      tests/icon_converter_test.cpp app/src/forwarder/icon_converter.cpp \
      -o /tmp/lunanx-icon-test
    /tmp/lunanx-icon-test

    PYTHONDONTWRITEBYTECODE=1 python3 tests/provenance_test.py

Expected: every binary exits 0 and the provenance unit tests pass.

### 12.2 Build in the devkitPro container

Use a persistent container so the devkitPro packages are installed once:

    podman run -d --name lunanx-shortcuts-build \
      -v /var/home/stephane/Dev/LunaNX-Shortcuts:/work:Z \
      -w /work \
      docker.io/devkitpro/devkita64:latest sleep infinity

If the container already exists, reuse it:

    podman start lunanx-shortcuts-build

Install the packages and build:

    podman exec lunanx-shortcuts-build dkp-pacman -S --needed --noconfirm \
      switch-curl switch-jansson switch-mbedtls switch-ffmpeg switch-dav1d \
      switch-libopus switch-glfw switch-libdrm_nouveau switch-zlib switch-freetype \
      switch-libpng switch-libwebp switch-sdl2 ninja cmake
    podman exec lunanx-shortcuts-build bash build.sh

Rootless podman normally maps container root to your host user. If a build file ends up
owned by a subuid, fix it with:

    podman unshare chown -R 0:0 build

If a package name is unavailable, report it and use the closest package from the same
devkitPro repository. Expected result: build/LunaNX.nro.

Check the packaged fwd assets:

    ls -l build/romfs/fwd/hbl.nso build/romfs/fwd/hbl.npdm build/romfs/fwd/default.nacp

Check that the vendored installer and trampoline no longer reference Cemu paths or
SDL/turbojpeg:

    grep -R --include='*.cpp' --include='*.h' --include='*.c' \
      "SDL2\|turbojpeg\|cemu-forwarder\|/switch/cemu" \
      app/src/forwarder/vendor forwarder/fwd && exit 1 || true

Check that fwd is a romfs asset, not a compiled source unit:

    grep -n "forwarder/fwd" CMakeLists.txt
    grep -R --include='*.cpp' --include='*.h' --include='*.hpp' \
      "forwarder/fwd" app/src && exit 1 || true

Expected: CMakeLists.txt has only the custom-target reference, and app/src has no reference.

### 12.3 Generate and verify provenance

    python3 scripts/provenance.py generate \
      --root . \
      --manifest /tmp/opencode/lunanx-manifest.json \
      --header /tmp/opencode/lunanx-provenance.hpp \
      --symbols /tmp/opencode/lunanx-symbols.rsp

    python3 scripts/provenance.py record-release \
      build/LunaNX.nro \
      --root . --manifest /tmp/opencode/lunanx-manifest.json \
      --release /tmp/opencode/lunanx-release.json \
      > /tmp/opencode/lunanx-record.json

    python3 scripts/provenance.py verify \
      build/LunaNX.nro \
      --root . --manifest /tmp/opencode/lunanx-manifest.json \
      --release /tmp/opencode/lunanx-release.json \
      > /tmp/opencode/lunanx-verify.json

    python3 -c "import json; r=json.load(open('/tmp/opencode/lunanx-verify.json')); assert r['provenance_consistent'] and r['verified'], r; print('provenance ok:', r['nacp_author'], r['nacp_version'])"

Expected: "provenance ok: KazaR-RooT 3.1" (or the project's current version). The temporary
release file is under /tmp/opencode; the tracked provenance/releases/3.1.json must not change.

### 12.4 Restore the tracked release reference

If the build rewrote it:

    git checkout -- provenance/releases/3.1.json

### 12.5 Record the result

No source commit is required for a clean build. If a build fix was needed, commit it with a
focused message and rerun the full verification.

---

## Task 13: User documentation and on-device checklist

**Files:**
- Create: docs/HOME-SHORTCUTS.md
- Modify: README.md

**Interfaces:**
- Consumes: the shipped behavior.
- Produces: user instructions and the acceptance checklist.

- [ ] **Step 1: Write docs/HOME-SHORTCUTS.md**

Cover:
- What the feature does and where the files live: shortcuts.json, forwarders/<tid>.cfg,
  fwd assets in the NRO romfs.
- Applet mode: install the LunaNX launcher tile once, return to HOME, launch LunaNX from it,
  then create the game shortcut.
- Application mode: select a game, open the main menu, choose "Créer un raccourci".
- Updating: re-create the shortcut; the registry keeps one tile.
- Removing: System Settings > Data Management > software, or delete the title; LunaNX still
  starts normally.
- Troubleshooting: HOME cache/restart, SD free space, signature patches, runtime journal
  location, shortcuts.json and forwarders/ files.
- The on-device checklist from the design, verbatim:

    1. From hbmenu (applet mode), choose a game and create a shortcut; confirm the LunaNX
       launcher tile is installed with the expected explanation.
    2. Return to HOME, launch LunaNX from the new tile, then create the per-game shortcut.
    3. Confirm the game tile shows the cover and title, and opens LunaNX on that game.
    4. Re-create the shortcut and confirm there is still one tile.
    5. Test a game without a cached cover (bundled fallback).
    6. Test launch while signed out, then sign in; the game should start after sign-in.
    7. Reboot and confirm the tile persists.
    8. Remove the shortcuts through System Settings and confirm LunaNX still starts normally.

- [ ] **Step 2: Link it from README.md**

Add a short "HOME shortcuts" paragraph near the features or usage section, with a link to
docs/HOME-SHORTCUTS.md. Do not rewrite unrelated sections.

- [ ] **Step 3: Verify**

    test -s docs/HOME-SHORTCUTS.md
    grep -n "HOME-SHORTCUTS" README.md

Expected: the file exists and README.md contains the link.

- [ ] **Step 4: Commit**

    git add docs/HOME-SHORTCUTS.md README.md
    git commit -m "docs: document HOME shortcuts and the on-device checklist"

---

## Appendix A: Translations for Task 10.8

Append these entries to kTranslations in app/src/core/i18n.cpp, before the closing }; of the
table. The column order is en, de, es, it, pt, ru, zh, pl, nl, sv.

    {"Créer un raccourci",
     {"Create a shortcut",
      "Verknüpfung erstellen",
      "Crear un acceso directo",
      "Crea una scorciatoia",
      "Criar um atalho",
      "Создать ярлык",
      "创建快捷方式",
      "Utwórz skrót",
      "Snelkoppeling maken",
      "Skapa en genväg"}},
    {"Le raccourci de {} apparaîtra sur le menu HOME. Tu pourras lancer le jeu directement depuis la console.",
     {"The shortcut for {} will appear on the HOME Menu. You can start the game directly from the console.",
      "Die Verknüpfung für {} erscheint im HOME-Menü. Du kannst das Spiel direkt von der Konsole starten.",
      "El acceso directo de {} aparecerá en el menú HOME. Podrás iniciar el juego directamente desde la consola.",
      "La scorciatoia di {} apparirà nel menu HOME. Potrai avviare il gioco direttamente dalla console.",
      "O atalho de {} aparecerá no menu HOME. Podes iniciar o jogo diretamente da consola.",
      "Ярлык {} появится в меню HOME. Игру можно будет запускать прямо с консоли.",
      "{} 的快捷方式将出现在 HOME 菜单中。你可以直接从主机启动游戏。",
      "Skrót do {} pojawi się w menu HOME. Możesz uruchomić grę bezpośrednio z konsoli.",
      "De snelkoppeling van {} verschijnt in het HOME-menu. Je kunt het spel rechtstreeks vanaf de console starten.",
      "Genvägen till {} visas på HOME-menyn. Du kan starta spelet direkt från konsolen."}},
    {"Créer",
     {"Create", "Erstellen", "Crear", "Crea", "Criar", "Создать", "创建", "Utwórz", "Maken", "Skapa"}},
    {"Création du raccourci…",
     {"Creating shortcut…",
      "Verknüpfung wird erstellt…",
      "Creando acceso directo…",
      "Creazione scorciatoia…",
      "A criar atalho…",
      "Создание ярлыка…",
      "正在创建快捷方式…",
      "Tworzenie skrótu…",
      "Snelkoppeling maken…",
      "Skapar genväg…"}},
    {"Raccourci créé",
     {"Shortcut created",
      "Verknüpfung erstellt",
      "Acceso directo creado",
      "Scorciatoia creata",
      "Atalho criado",
      "Ярлык создан",
      "快捷方式已创建",
      "Utworzono skrót",
      "Snelkoppeling gemaakt",
      "Genväg skapad"}},
    {"Le raccourci de {} est prêt. Un redémarrage du menu HOME peut être nécessaire pour qu'il apparaisse.",
     {"The shortcut for {} is ready. A HOME Menu restart may be needed for it to appear.",
      "Die Verknüpfung für {} ist bereit. Möglicherweise muss das HOME-Menü neu gestartet werden, damit sie erscheint.",
      "El acceso directo de {} está listo. Puede que haya que reiniciar el menú HOME para que aparezca.",
      "La scorciatoia di {} è pronta. Potrebbe essere necessario riavviare il menu HOME perché appaia.",
      "O atalho de {} está pronto. Pode ser necessário reiniciar o menu HOME para que apareça.",
      "Ярлык {} готов. Чтобы он появился, может потребоваться перезапуск меню HOME.",
      "{} 的快捷方式已就绪。可能需要重启 HOME 菜单才能显示。",
      "Skrót do {} jest gotowy. Aby był widoczny, może być konieczne ponowne uruchomienie menu HOME.",
      "De snelkoppeling van {} is klaar. Mogelijk moet het HOME-menu opnieuw worden gestart voordat deze verschijnt.",
      "Genvägen till {} är klar. HOME-menyn kan behöva startas om för att den ska visas."}},
    {"Échec du raccourci",
     {"Shortcut failed",
      "Verknüpfung fehlgeschlagen",
      "Error del acceso directo",
      "Scorciatoia non riuscita",
      "Falha no atalho",
      "Не удалось создать ярлык",
      "快捷方式失败",
      "Nie udało się utworzyć skrótu",
      "Snelkoppeling mislukt",
      "Genvägen misslyckades"}},
    {"LunaNX fonctionne en mode applet. Installe d'abord le raccourci LunaNX, puis relance LunaNX depuis le menu HOME pour créer le raccourci du jeu.",
     {"LunaNX is running in applet mode. Install the LunaNX shortcut first, then launch LunaNX from the HOME Menu to create the game shortcut.",
      "LunaNX läuft im Applet-Modus. Installiere zuerst die LunaNX-Verknüpfung und starte LunaNX dann vom HOME-Menü aus, um die Spielverknüpfung zu erstellen.",
      "LunaNX se ejecuta en modo applet. Instala primero el acceso directo de LunaNX y luego inicia LunaNX desde el menú HOME para crear el acceso directo del juego.",
      "LunaNX è in esecuzione in modalità applet. Installa prima la scorciatoia LunaNX, poi avvia LunaNX dal menu HOME per creare la scorciatoia del gioco.",
      "O LunaNX está a ser executado em modo applet. Instala primeiro o atalho do LunaNX e depois inicia o LunaNX a partir do menu HOME para criar o atalho do jogo.",
      "LunaNX работает в режиме апплета. Сначала установи ярлык LunaNX, затем запусти LunaNX из меню HOME, чтобы создать ярлык игры.",
      "LunaNX 正在以小程序模式运行。请先安装 LunaNX 快捷方式，然后从 HOME 菜单启动 LunaNX 来创建游戏快捷方式。",
      "LunaNX działa w trybie apletu. Najpierw zainstaluj skrót LunaNX, a następnie uruchom LunaNX z menu HOME, aby utworzyć skrót gry.",
      "LunaNX draait in appletmodus. Installeer eerst de LunaNX-snelkoppeling en start LunaNX daarna vanuit het HOME-menu om de spelsnelkoppeling te maken.",
      "LunaNX körs i appletläge. Installera LunaNX-genvägen först och starta sedan LunaNX från HOME-menyn för att skapa spelgenvägen."}},
    {"Installer le raccourci LunaNX",
     {"Install LunaNX shortcut",
      "LunaNX-Verknüpfung installieren",
      "Instalar acceso directo de LunaNX",
      "Installa scorciatoia LunaNX",
      "Instalar atalho do LunaNX",
      "Установить ярлык LunaNX",
      "安装 LunaNX 快捷方式",
      "Zainstaluj skrót LunaNX",
      "LunaNX-snelkoppeling installeren",
      "Installera LunaNX-genväg"}},
    {"Raccourci LunaNX créé. Retourne au menu HOME, lance LunaNX depuis le nouveau raccourci, puis recrée le raccourci du jeu.",
     {"LunaNX shortcut created. Return to the HOME Menu, launch LunaNX from the new shortcut, then create the game shortcut again.",
      "LunaNX-Verknüpfung erstellt. Kehre zum HOME-Menü zurück, starte LunaNX über die neue Verknüpfung und erstelle dann die Spielverknüpfung erneut.",
      "Acceso directo de LunaNX creado. Vuelve al menú HOME, inicia LunaNX desde el nuevo acceso directo y vuelve a crear el acceso directo del juego.",
      "Scorciatoia LunaNX creata. Torna al menu HOME, avvia LunaNX dalla nuova scorciatoia, quindi ricrea la scorciatoia del gioco.",
      "Atalho do LunaNX criado. Volta ao menu HOME, inicia o LunaNX a partir do novo atalho e volta a criar o atalho do jogo.",
      "Ярлык LunaNX создан. Вернись в меню HOME, запусти LunaNX с нового ярлыка и снова создай ярлык игры.",
      "LunaNX 快捷方式已创建。返回 HOME 菜单，从新快捷方式启动 LunaNX，然后重新创建游戏快捷方式。",
      "Utworzono skrót LunaNX. Wróć do menu HOME, uruchom LunaNX z nowego skrótu i ponownie utwórz skrót gry.",
      "LunaNX-snelkoppeling gemaakt. Ga terug naar het HOME-menu, start LunaNX via de nieuwe snelkoppeling en maak daarna de spelsnelkoppeling opnieuw.",
      "LunaNX-genvägen har skapats. Gå tillbaka till HOME-menyn, starta LunaNX från den nya genvägen och skapa sedan spelgenvägen igen."}},
    {"Jeu introuvable",
     {"Game not found",
      "Spiel nicht gefunden",
      "Juego no encontrado",
      "Gioco non trovato",
      "Jogo não encontrado",
      "Игра не найдена",
      "找不到游戏",
      "Nie znaleziono gry",
      "Spel niet gevonden",
      "Spelet hittades inte"}},
    {"Ce raccourci ne correspond à aucun jeu du catalogue Luna.",
     {"This shortcut does not match any game in the Luna catalog.",
      "Diese Verknüpfung entspricht keinem Spiel im Luna-Katalog.",
      "Este acceso directo no corresponde a ningún juego del catálogo de Luna.",
      "Questa scorciatoia non corrisponde a nessun gioco del catalogo Luna.",
      "Este atalho não corresponde a nenhum jogo no catálogo Luna.",
      "Этот ярлык не соответствует ни одной игре в каталоге Luna.",
      "此快捷方式与 Luna 目录中的任何游戏都不匹配。",
      "Ten skrót nie odpowiada żadnej grze w katalogu Luna.",
      "Deze snelkoppeling komt niet overeen met een spel in de Luna-catalogus.",
      "Genvägen matchar inget spel i Luna-katalogen."}},

## Final verification checklist

- [ ] git status --short shows only intended files.
- [ ] All four host tests pass with -Wall -Wextra -Werror.
- [ ] PYTHONDONTWRITEBYTECODE=1 python3 tests/provenance_test.py passes.
- [ ] build/LunaNX.nro exists and its romfs contains fwd/hbl.nso, fwd/hbl.npdm and
      fwd/default.nacp.
- [ ] scripts/provenance.py record-release/verify (with a temporary release under
      /tmp/opencode) reports provenance_consistent: true and verified: true, and the tracked
      provenance/releases/3.1.json is unchanged.
- [ ] app/src/forwarder/vendor/ has no SDL2, turbojpeg, cemu-forwarder or /switch/cemu
      references.
- [ ] forwarder/fwd/main.c uses /switch/LunaNX/forwarders/ and the LunaNX notice text.
- [ ] The registry file format uses a 16-hex title ID string, not a JSON number.
- [ ] The launcher and game title IDs use the LunaNX prefix and mask.
- [ ] THIRD_PARTY_NOTICES.md lists Cemu-nx (MPL-2.0) and nx-hbloader (ISC).
- [ ] The on-device checklist is delivered to the user; no on-device result is claimed here.

---
