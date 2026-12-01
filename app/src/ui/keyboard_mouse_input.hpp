// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=d638aa9dc4c21306e9df
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).

#pragma once

#include "input/luna_input_encoder.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace lunanx
{
class LunaStreamSession;

// A USB keyboard and mouse plugged into the console or its dock, sent to the game
// as Luna's web client sends them. Keys follow their position on a US QWERTY
// keyboard, as games expect for WASD; the Switch gives no layout to the game.
class KeyboardMouseInput
{
  public:
    // Reads every sample since the last frame and sends the changes. Returns
    // true when Ctrl + Alt + Shift + Q asks to leave the game.
    bool Poll(LunaStreamSession& session);
    // Lets go of every key and button still held, when the game ends.
    void ReleaseAll(LunaStreamSession& session);

  private:
    struct SentKey
    {
        std::string key;
        input::KeyLocation location = input::KeyLocation::Standard;
    };

    bool started_ = false;
    std::uint64_t keyboard_sample_ = 0, mouse_sample_ = 0;
    std::array<std::uint64_t, 4> keys_ {};
    std::uint32_t buttons_ = 0;
    // The key each held usage was sent as: its release names the same key,
    // even if Shift changed in between.
    std::array<SentKey, 256> sent_ {};
};

// The browser's KeyboardEvent.key for a HID usage on a US QWERTY keyboard, and
// its location. False for keys that do not go to the game (the Windows/Home key).
bool HidKeyName(int usage, bool shift, bool caps_lock, std::string& key, input::KeyLocation& location);
} // namespace lunanx
