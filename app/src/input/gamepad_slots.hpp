// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=97c4061f54e8260c703c
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).

#pragma once

#include "luna_input_encoder.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <optional>
#include <span>

namespace lunanx::input
{
// Device IDs come from the platform, rather than a compact list of connected pads.
// A remaining player keeps the same slot when another controller is unplugged.
class ControllerSlots
{
  public:
    void Update(std::span<const int> connected)
    {
        for (auto& device : devices_)
            if (std::find(connected.begin(), connected.end(), device) == connected.end()) device = -1;
        for (int device : connected)
        {
            if (std::find(devices_.begin(), devices_.end(), device) != devices_.end()) continue;
            const auto free = std::find(devices_.begin(), devices_.end(), -1);
            if (free == devices_.end()) break;
            *free = device;
        }
    }
    int operator[](std::size_t slot) const { return devices_[slot]; }

  private:
    std::array<int, kMaxGamepads> devices_ {-1, -1, -1, -1};
};

// Connection events and state keepalives follow each individual player. Input
// packets can be lost, so repeat connection changes and retain the latest state.
class GamepadDelivery
{
  public:
    using Clock = std::chrono::steady_clock;
    template <typename StateSender, typename ConnectionSender>
    bool Update(int device, const GamepadState& state, Clock::time_point now,
                StateSender send_state, ConnectionSender send_connection)
    {
        using namespace std::chrono_literals;
        if (device != device_)
        {
            if (device_ >= 0)
            {
                if (!send_state(GamepadState {}) || !send_connection(false)) return false;
                device_ = -1;
                connection_repeats_ = 2;
                connection_due_ = now + 20ms;
            }
            previous_.reset();
            if (device >= 0)
            {
                if (!send_connection(true)) return false;
                device_ = device;
                connection_repeats_ = 2;
                connection_due_ = now + 20ms;
            }
        }
        if (connection_repeats_ && now >= connection_due_ && send_connection(device_ >= 0))
        {
            --connection_repeats_;
            connection_due_ = now + 40ms;
            previous_.reset();
        }
        if (device_ < 0 || (previous_ == state && now - last_report_ < 100ms)) return false;
        if (!send_state(state)) return false;
        previous_ = state;
        last_report_ = now;
        return true;
    }
    void ForceNext() { previous_.reset(); }

  private:
    int device_ = -1;
    std::optional<GamepadState> previous_;
    unsigned connection_repeats_ = 0;
    Clock::time_point connection_due_ {}, last_report_ {};
};
} // namespace lunanx::input
