#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(u3d23abc285f3196738a6, "3d23abc285f3196738a6")

#define STB_IMAGE_WRITE_IMPLEMENTATION
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#include <stb_image_write.h>
#pragma GCC diagnostic pop
#include <nanovg/stb_image.h>

#include "forwarder/icon_converter.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace lunanx
{
namespace
{

void SetError(std::string* error, const char* message)
{
    if (error)
        *error = message;
}

std::uint8_t SampleChannel(const std::uint8_t* rgb, int width, int height, int x, int y, int channel)
{
    const int cx = std::clamp(x, 0, width - 1);
    const int cy = std::clamp(y, 0, height - 1);
    return rgb[(cy * width + cx) * 3 + channel];
}

} // namespace

bool EncodeIconJpeg(const std::uint8_t* rgb, int width, int height,
                    std::vector<std::uint8_t>& out, std::string* error)
{
    out.clear();
    if (!rgb || width <= 0 || height <= 0)
    {
        SetError(error, "The cover image is empty.");
        return false;
    }

    std::vector<std::uint8_t> resized(static_cast<std::size_t>(kShortcutIconSize) *
                                      static_cast<std::size_t>(kShortcutIconSize) * 3u);
    for (int y = 0; y < kShortcutIconSize; ++y)
    {
        const float src_y = (static_cast<float>(y) + 0.5f) * static_cast<float>(height) /
                                static_cast<float>(kShortcutIconSize) -
                            0.5f;
        const int y0 = static_cast<int>(std::floor(src_y));
        const int y1 = y0 + 1;
        const float fy = src_y - static_cast<float>(y0);
        for (int x = 0; x < kShortcutIconSize; ++x)
        {
            const float src_x = (static_cast<float>(x) + 0.5f) * static_cast<float>(width) /
                                    static_cast<float>(kShortcutIconSize) -
                                0.5f;
            const int x0 = static_cast<int>(std::floor(src_x));
            const int x1 = x0 + 1;
            const float fx = src_x - static_cast<float>(x0);

            for (int channel = 0; channel < 3; ++channel)
            {
                const float c00 = static_cast<float>(SampleChannel(rgb, width, height, x0, y0, channel));
                const float c10 = static_cast<float>(SampleChannel(rgb, width, height, x1, y0, channel));
                const float c01 = static_cast<float>(SampleChannel(rgb, width, height, x0, y1, channel));
                const float c11 = static_cast<float>(SampleChannel(rgb, width, height, x1, y1, channel));
                const float top = c00 + (c10 - c00) * fx;
                const float bottom = c01 + (c11 - c01) * fx;
                const float value = top + (bottom - top) * fy;
                const int rounded = static_cast<int>(std::round(std::clamp(value, 0.0f, 255.0f)));
                resized[(static_cast<std::size_t>(y) * kShortcutIconSize + x) * 3u + channel] =
                    static_cast<std::uint8_t>(rounded);
            }
        }
    }

    auto append = [](void* context, void* data, int size) {
        auto* bytes = static_cast<std::vector<std::uint8_t>*>(context);
        const auto* begin = static_cast<const std::uint8_t*>(data);
        if (size > 0)
            bytes->insert(bytes->end(), begin, begin + size);
    };

    if (stbi_write_jpg_to_func(append, &out, kShortcutIconSize, kShortcutIconSize, 3,
                               resized.data(), 90) == 0)
    {
        out.clear();
        SetError(error, "The cover could not be encoded as JPEG.");
        return false;
    }

    if (out.size() >= kShortcutIconMaxBytes)
    {
        out.clear();
        SetError(error, "The shortcut icon is too large.");
        return false;
    }

    return true;
}

bool ConvertCoverToJpeg(const std::string& path, std::vector<std::uint8_t>& out,
                        std::string* error)
{
    out.clear();
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* decoded = stbi_load(path.c_str(), &width, &height, &channels, 3);
    if (!decoded)
    {
        SetError(error, "The cover image could not be read.");
        return false;
    }

    const bool ok = EncodeIconJpeg(decoded, width, height, out, error);
    stbi_image_free(decoded);
    return ok;
}

} // namespace lunanx
