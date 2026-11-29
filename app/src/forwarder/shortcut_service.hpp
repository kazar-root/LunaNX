// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=4c8bbe9a37eda03ea53d
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).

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
