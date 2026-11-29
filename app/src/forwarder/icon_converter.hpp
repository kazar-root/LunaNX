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
