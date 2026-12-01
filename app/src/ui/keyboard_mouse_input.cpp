// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=9e67109403c1b39a6a86
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).
#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(u9e67109403c1b39a6a86, "9e67109403c1b39a6a86")

#include "keyboard_mouse_input.hpp"

#include "webrtc/luna_stream_session.hpp"

#include <algorithm>
#include <cstdlib>

#include <switch.h>

namespace lunanx
{
namespace
{
using input::KeyLocation;
using input::LunaInputEncoder;

// Screen coordinates of the Switch mouse.
constexpr float kScreenWidth = 1280.0f, kScreenHeight = 720.0f;
constexpr int kQUsage = 20;

struct Button
{
    std::uint32_t bit;
    int luna;
};
constexpr Button kButtons[] = {
    {HidMouseButton_Left, input::kMouseLeft},   {HidMouseButton_Middle, input::kMouseMiddle},
    {HidMouseButton_Right, input::kMouseRight}, {HidMouseButton_Back, input::kMouseBack},
    {HidMouseButton_Forward, input::kMouseForward},
};

bool Pressed(const std::array<std::uint64_t, 4>& keys, int usage)
{
    return (keys[usage / 64] >> (usage % 64)) & 1;
}
} // namespace

bool HidKeyName(int usage, bool shift, bool caps_lock, std::string& key, KeyLocation& location)
{
    location = KeyLocation::Standard;
    if (usage >= 4 && usage <= 29)
    {
        const char letter = static_cast<char>('a' + usage - 4);
        key = std::string(1, shift != caps_lock ? static_cast<char>(letter - 'a' + 'A') : letter);
        return true;
    }
    if (usage >= 30 && usage <= 39)
    {
        static constexpr char digits[] = "1234567890", shifted[] = "!@#$%^&*()";
        key = std::string(1, (shift ? shifted : digits)[usage - 30]);
        return true;
    }
    struct Printed { int usage; char plain, shifted; };
    static constexpr Printed printed[] = {
        {45, '-', '_'}, {46, '=', '+'}, {47, '[', '{'}, {48, ']', '}'}, {49, '\\', '|'}, {50, '#', '~'},
        {51, ';', ':'}, {52, '\'', '"'}, {53, '`', '~'}, {54, ',', '<'}, {55, '.', '>'}, {56, '/', '?'},
        {100, '\\', '|'},
    };
    for (const auto& entry : printed)
        if (entry.usage == usage)
        {
            key = std::string(1, shift ? entry.shifted : entry.plain);
            return true;
        }
    struct Named { int usage; const char* key; KeyLocation location; };
    static constexpr Named named[] = {
        {40, "Enter", KeyLocation::Standard}, {41, "Escape", KeyLocation::Standard},
        {42, "Backspace", KeyLocation::Standard}, {43, "Tab", KeyLocation::Standard}, {44, " ", KeyLocation::Standard},
        {57, "CapsLock", KeyLocation::Standard}, {70, "PrintScreen", KeyLocation::Standard},
        {71, "ScrollLock", KeyLocation::Standard}, {72, "Pause", KeyLocation::Standard},
        {73, "Insert", KeyLocation::Standard}, {74, "Home", KeyLocation::Standard}, {75, "PageUp", KeyLocation::Standard},
        {76, "Delete", KeyLocation::Standard}, {77, "End", KeyLocation::Standard}, {78, "PageDown", KeyLocation::Standard},
        {79, "ArrowRight", KeyLocation::Standard}, {80, "ArrowLeft", KeyLocation::Standard},
        {81, "ArrowDown", KeyLocation::Standard}, {82, "ArrowUp", KeyLocation::Standard},
        {83, "NumLock", KeyLocation::Standard}, {84, "/", KeyLocation::Numpad}, {85, "*", KeyLocation::Numpad},
        {86, "-", KeyLocation::Numpad}, {87, "+", KeyLocation::Numpad}, {88, "Enter", KeyLocation::Numpad},
        {98, "0", KeyLocation::Numpad}, {99, ".", KeyLocation::Numpad}, {101, "ContextMenu", KeyLocation::Standard},
        {224, "Control", KeyLocation::Left}, {225, "Shift", KeyLocation::Left}, {226, "Alt", KeyLocation::Left},
        {228, "Control", KeyLocation::Right}, {229, "Shift", KeyLocation::Right}, {230, "Alt", KeyLocation::Right},
    };
    for (const auto& entry : named)
        if (entry.usage == usage)
        {
            key = entry.key;
            location = entry.location;
            return true;
        }
    if (usage >= 89 && usage <= 97)
    {
        key = std::string(1, static_cast<char>('1' + usage - 89));
        location = KeyLocation::Numpad;
        return true;
    }
    if (usage >= 58 && usage <= 69)
    {
        key = "F" + std::to_string(usage - 58 + 1);
        return true;
    }
    if (usage >= 104 && usage <= 115)
    {
        key = "F" + std::to_string(usage - 104 + 13);
        return true;
    }
    return false;
}

bool KeyboardMouseInput::Poll(LunaStreamSession& session)
{
    HidKeyboardState keyboards[17];
    const std::size_t keyboard_count = hidGetKeyboardStates(keyboards, 17);
    HidMouseState mice[17];
    const std::size_t mouse_count = hidGetMouseStates(mice, 17);
    // The first frame only notes where the samples stand: keys pressed in the
    // library must not reach the game.
    if (!started_)
    {
        started_ = true;
        if (keyboard_count)
        {
            keyboard_sample_ = keyboards[0].sampling_number;
            std::copy(std::begin(keyboards[0].keys), std::end(keyboards[0].keys), keys_.begin());
        }
        if (mouse_count)
        {
            mouse_sample_ = mice[0].sampling_number;
            buttons_ = mice[0].buttons;
        }
        return false;
    }

    // Samples arrive newest first: replay the new ones in order, so a key
    // tapped between two frames still reaches the game.
    for (std::size_t i = keyboard_count; i-- > 0;)
    {
        const auto& state = keyboards[i];
        if (state.sampling_number <= keyboard_sample_)
            continue;
        keyboard_sample_ = state.sampling_number;
        std::array<std::uint64_t, 4> keys {};
        std::copy(std::begin(state.keys), std::end(state.keys), keys.begin());
        const bool shift = state.modifiers & HidKeyboardModifier_Shift;
        const bool caps = state.modifiers & HidKeyboardModifier_CapsLock;
        const bool control = state.modifiers & HidKeyboardModifier_Control;
        const bool alt = state.modifiers & (HidKeyboardModifier_LeftAlt | HidKeyboardModifier_RightAlt);
        for (int usage = 1; usage < 256; ++usage)
        {
            const bool down = Pressed(keys, usage);
            if (down == Pressed(keys_, usage))
                continue;
            if (down && usage == kQUsage && shift && control && alt)
            {
                keys_ = keys;
                return true;
            }
            auto& sent = sent_[usage];
            if (down)
            {
                if (!HidKeyName(usage, shift, caps, sent.key, sent.location))
                    continue;
                session.send_input_message(LunaInputEncoder::EncodeKey(sent.key, sent.location, true));
            }
            else if (!sent.key.empty())
            {
                // The input channel does not retransmit: a lost release would leave the key held.
                const auto release = LunaInputEncoder::EncodeKey(sent.key, sent.location, false);
                session.send_input_message(release);
                session.send_input_message(release);
                sent.key.clear();
            }
        }
        keys_ = keys;
    }

    int dx = 0, dy = 0, wheel_x = 0, wheel_y = 0, x = 0, y = 0;
    bool moved = false;
    for (std::size_t i = mouse_count; i-- > 0;)
    {
        const auto& state = mice[i];
        if (state.sampling_number <= mouse_sample_)
            continue;
        mouse_sample_ = state.sampling_number;
        if (!(state.attributes & HidMouseAttribute_IsConnected))
            continue;
        dx += state.delta_x;
        dy += state.delta_y;
        // The Switch reports the vertical wheel in wheel_delta_x and the
        // horizontal one in wheel_delta_y, as borealis reads them too.
        wheel_y += state.wheel_delta_x;
        wheel_x += state.wheel_delta_y;
        moved = moved || state.delta_x || state.delta_y;
        x = state.x;
        y = state.y;
        for (const auto& button : kButtons)
        {
            const bool down = state.buttons & button.bit;
            if (down == static_cast<bool>(buttons_ & button.bit))
                continue;
            // Movements so far go first, so a click lands where the cursor was.
            if (moved)
            {
                session.send_input_message(LunaInputEncoder::EncodeMouseMotion(
                    dx, dy, x / kScreenWidth * 100.0, y / kScreenHeight * 100.0));
                dx = dy = 0;
                moved = false;
            }
            const auto message = LunaInputEncoder::EncodeMouseButton(button.luna, down);
            session.send_input_message(message);
            if (!down)
                session.send_input_message(message);
        }
        buttons_ = state.buttons;
    }
    if (moved)
        session.send_input_message(LunaInputEncoder::EncodeMouseMotion(
            dx, dy, x / kScreenWidth * 100.0, y / kScreenHeight * 100.0));
    // Luna counts 120 per notch, positive down or right; the Switch counts
    // up as positive.
    const auto notches = [](int value) {
        return std::abs(value) >= input::kWheelNotch ? value : value * input::kWheelNotch;
    };
    if (wheel_y)
        session.send_input_message(LunaInputEncoder::EncodeMouseWheel(1, -notches(wheel_y)));
    if (wheel_x)
        session.send_input_message(LunaInputEncoder::EncodeMouseWheel(0, notches(wheel_x)));
    return false;
}

void KeyboardMouseInput::ReleaseAll(LunaStreamSession& session)
{
    for (auto& sent : sent_)
        if (!sent.key.empty())
        {
            session.send_input_message(LunaInputEncoder::EncodeKey(sent.key, sent.location, false));
            sent.key.clear();
        }
    keys_ = {};
    for (const auto& button : kButtons)
        if (buttons_ & button.bit)
            session.send_input_message(LunaInputEncoder::EncodeMouseButton(button.luna, false));
    buttons_ = 0;
}
} // namespace lunanx
