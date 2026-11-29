#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(ua8f3fc0dbb29f9573b4b, "a8f3fc0dbb29f9573b4b")

#include "launch_intent.hpp"

#include <cctype>
#include <sys/stat.h>

namespace lunanx
{
namespace
{
LaunchIntent g_launch_intent;

bool HasNroExtension(std::string path)
{
    if (path.size() < 4)
        return false;
    for (size_t index = path.size() - 4; index < path.size(); ++index)
        path[index] = static_cast<char>(std::tolower(static_cast<unsigned char>(path[index])));
    return path.compare(path.size() - 4, 4, ".nro") == 0;
}

#ifdef __SWITCH__
bool IsRegularFile(const std::string& path)
{
    struct stat file_stat {};
    return stat(path.c_str(), &file_stat) == 0 && S_ISREG(file_stat.st_mode);
}
#endif
} // namespace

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

void SetLaunchIntent(LaunchIntent intent)
{
    g_launch_intent = std::move(intent);
}

const LaunchIntent& GetLaunchIntent()
{
    return g_launch_intent;
}

void ClearLaunchIntent()
{
    g_launch_intent.game_key.clear();
}

} // namespace lunanx
