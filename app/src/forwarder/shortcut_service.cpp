#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(u76c0f044ba00e1e3852c, "76c0f044ba00e1e3852c")
// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=4c8bbe9a37eda03ea53d
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).

#include "shortcut_service.hpp"

#include "core/app_paths.hpp"
#include "core/runtime_journal.hpp"
#include "shortcut_registry.hpp"
#include "vendor/forwarder.h"

#include <sys/stat.h>

#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#ifdef __SWITCH__
#include <switch.h>
#endif

namespace lunanx
{
namespace
{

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

ShortcutResult Install(const ShortcutRequest& request, const std::string& key, uint64_t title_id,
                       const std::string& title, const std::string& arguments)
{
    if (!IsValidNroPath(request.app_nro_path))
        return {false, "LunaNX must be launched from its .nro on the SD card."};
    if (request.icon_jpeg.size() < 3 || request.icon_jpeg.size() >= 128 * 1024 ||
        request.icon_jpeg[0] != 0xFF || request.icon_jpeg[1] != 0xD8 ||
        request.icon_jpeg[2] != 0xFF)
        return {false, "The shortcut icon is invalid."};

    ForwarderRequest fwd {};
    fwd.title_id = title_id;
    fwd.title = title;
    fwd.author = "LunaNX";
    fwd.config_directory = AppHomePath() + "/forwarders";
    fwd.application_nro_path = request.app_nro_path;
    fwd.arguments = arguments;
    fwd.icon_jpeg = request.icon_jpeg;

    const ForwarderResult installed = forwarder_create(fwd);
    LogRuntimeEvent("shortcut", installed.ok ? "installed" : "install_failed",
                    key + " stage=" + std::to_string(static_cast<int>(installed.stage)) +
                        " " + installed.detail);
    return {installed.ok, installed.detail};
}

} // namespace

bool IsAppletMode()
{
#ifdef __SWITCH__
    const AppletType type = appletGetAppletType();
    return type != AppletType_Application && type != AppletType_SystemApplication;
#else
    return false;
#endif
}

ShortcutResult CreateOrUpdateShortcut(const ShortcutRequest& request)
{
    if (request.launcher)
        return Install(request, ShortcutLauncherKey(), ShortcutTitleId(ShortcutLauncherKey()),
                       "LunaNX", "");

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
        Install(request, entry.key, entry.title_id, entry.title, ShortcutGameArguments(entry.key));
    if (!result.ok)
    {
        registry = previous;
        if (!registry.Save())
            LogRuntimeEvent("shortcut", "registry_rollback_failed", entry.key);
    }
    return result;
}

} // namespace lunanx
