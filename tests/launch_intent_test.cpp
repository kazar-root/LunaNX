#include "core/launch_intent.hpp"

#include <cassert>
#include <string>

int main()
{
    using lunanx::ClearLaunchIntent;
    using lunanx::GetLaunchIntent;
    using lunanx::LaunchIntent;
    using lunanx::NormalizeAppNroPath;
    using lunanx::ParseLaunchIntent;
    using lunanx::SetLaunchIntent;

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
    {
        LaunchIntent intent;
        intent.game_key = "a-B0ABC12345";
        intent.app_nro_path = "sdmc:/switch/LunaNX/LunaNX.nro";
        SetLaunchIntent(intent);
        const LaunchIntent& stored = GetLaunchIntent();
        assert(stored.game_key == "a-B0ABC12345");
        assert(stored.app_nro_path == "sdmc:/switch/LunaNX/LunaNX.nro");
        ClearLaunchIntent();
        const LaunchIntent& cleared = GetLaunchIntent();
        assert(cleared.game_key.empty());
        assert(cleared.app_nro_path == "sdmc:/switch/LunaNX/LunaNX.nro");
    }
    return 0;
}
