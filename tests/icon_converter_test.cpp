#define STB_IMAGE_IMPLEMENTATION
#include <nanovg/stb_image.h>
#include <stb_image_write.h>

#include "forwarder/icon_converter.hpp"

#include <cassert>
#include <filesystem>
#include <string>
#include <vector>

int main()
{
    using namespace lunanx;

    std::vector<unsigned char> rgb(320 * 180 * 3);
    for (std::size_t i = 0; i < rgb.size(); i += 3)
    {
        rgb[i + 0] = static_cast<unsigned char>(i % 251);
        rgb[i + 1] = static_cast<unsigned char>((i / 3) % 241);
        rgb[i + 2] = static_cast<unsigned char>((i / 7) % 239);
    }

    std::vector<unsigned char> jpeg;
    assert(EncodeIconJpeg(rgb.data(), 320, 180, jpeg, nullptr));
    assert(jpeg.size() >= 3 && jpeg[0] == 0xff && jpeg[1] == 0xd8 && jpeg[2] == 0xff);
    assert(jpeg.size() < kShortcutIconMaxBytes);

    int width = 0, height = 0, channels = 0;
    unsigned char* decoded = stbi_load_from_memory(jpeg.data(), static_cast<int>(jpeg.size()),
                                                   &width, &height, &channels, 3);
    assert(decoded);
    assert(width == kShortcutIconSize && height == kShortcutIconSize && channels == 3);
    stbi_image_free(decoded);

    assert(!EncodeIconJpeg(nullptr, 10, 10, jpeg, nullptr));
    assert(!EncodeIconJpeg(rgb.data(), 0, 10, jpeg, nullptr));

    const auto path = std::filesystem::temp_directory_path() / "lunanx-icon-test.bmp";
    assert(stbi_write_bmp(path.string().c_str(), 320, 180, 3, rgb.data()));
    std::vector<unsigned char> from_file;
    std::string error;
    assert(ConvertCoverToJpeg(path.string(), from_file, &error));
    assert(from_file.size() >= 3 && from_file.size() < kShortcutIconMaxBytes);
    std::filesystem::remove(path);
    return 0;
}
