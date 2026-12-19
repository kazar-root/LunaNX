// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=33ba4b203e4a2e6316a6
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).
#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(u33ba4b203e4a2e6316a6, "33ba4b203e4a2e6316a6")

#include "switch_rumble.hpp"

#ifdef __SWITCH__
#include <switch.h>
#endif

#include <mutex>

namespace lunanx::input
{

#ifdef __SWITCH__
namespace
{

struct VibrationTarget
{
    HidNpadIdType id;
    u32 style = 0;
    HidVibrationDeviceHandle handles[2] {};
};

std::mutex g_mutex;
VibrationTarget g_targets[] = {{HidNpadIdType_Handheld}, {HidNpadIdType_No1}, {HidNpadIdType_No2},
    {HidNpadIdType_No3}, {HidNpadIdType_No4}, {HidNpadIdType_No5}, {HidNpadIdType_No6},
    {HidNpadIdType_No7}, {HidNpadIdType_No8}};

u32 VibrationStyle(u32 styles)
{
    for (u32 style : {static_cast<u32>(HidNpadStyleTag_NpadHandheld), static_cast<u32>(HidNpadStyleTag_NpadFullKey),
                      static_cast<u32>(HidNpadStyleTag_NpadJoyDual), static_cast<u32>(HidNpadStyleTag_NpadJoyLeft),
                      static_cast<u32>(HidNpadStyleTag_NpadJoyRight)})
        if (styles & style)
            return style;
    return 0;
}

void SendToDevice(int id, std::uint8_t heavy, std::uint8_t light, float scale)
{
    HidVibrationValue value {};
    value.amp_low = heavy / 255.0f * scale;
    value.freq_low = 160.0f;
    value.amp_high = light / 255.0f * scale;
    value.freq_high = 320.0f;
    const HidVibrationValue values[2] = {value, value};
    for (auto& target : g_targets)
    {
        if (static_cast<int>(target.id) != id) continue;
        const u32 style = VibrationStyle(hidGetNpadStyleSet(target.id));
        if (!style) { target.style = 0; return; }
        const s32 count = style == HidNpadStyleTag_NpadJoyLeft || style == HidNpadStyleTag_NpadJoyRight ? 1 : 2;
        if (style != target.style)
        {
            if (R_FAILED(hidInitializeVibrationDevices(target.handles, count, target.id,
                                                       static_cast<HidNpadStyleTag>(style)))) return;
            target.style = style;
        }
        hidSendVibrationValues(target.handles, values, count);
        return;
    }
}
} // namespace

void SwitchRumble::SetDevice(std::size_t slot, int id)
{
    if (slot >= devices_.size()) return;
    std::lock_guard lock(g_mutex);
    if (devices_[slot] == id) return;
    SendToDevice(devices_[slot], 0, 0, scale_);
    devices_[slot] = id;
}

void SwitchRumble::Send(std::size_t slot, std::uint8_t heavy, std::uint8_t light)
{
    if (slot >= devices_.size()) return;
    std::lock_guard lock(g_mutex);
    SendToDevice(devices_[slot], heavy, light, scale_);
}

void SwitchRumble::Stop()
{
    std::lock_guard lock(g_mutex);
    for (auto& id : devices_)
    {
        SendToDevice(id, 0, 0, scale_);
        id = -1;
    }
}
#else
void SwitchRumble::SetDevice(std::size_t, int) {}
void SwitchRumble::Send(std::size_t, std::uint8_t, std::uint8_t) {}
void SwitchRumble::Stop() {}
#endif

} // namespace lunanx::input
