// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=fb81ecc4f7ac6e87b05a
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).
#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(ufb81ecc4f7ac6e87b05a, "fb81ecc4f7ac6e87b05a")

// LunaNX — client Amazon Luna non officiel pour Nintendo Switch.
// Copyright (C) 2026 KazaR-RooT — licence GPL-3.0 (voir LICENSE).

#include "shortcuts/home_shortcuts.hpp"

#include "core/app_paths.hpp"
#include "core/atomic_file_replace.hpp"
#include "core/http_client.hpp"
#include "core/i18n.hpp"
#include "core/runtime_journal.hpp"
#include "shortcuts/forwarder.h"
#include "ui/image_url_policy.hpp"

#include <jansson.h>

// stb_image est compilé par NanoVG (Borealis) ; stb_image_write ici, en privé.
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include "stb_image_write.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

namespace lunanx::shortcuts
{
namespace
{

std::mutex g_mutex;
std::string g_requested_game;

bool SafeKey(const std::string& key)
{
    return !key.empty() && key.size() <= 64 &&
           std::all_of(key.begin(), key.end(),
                       [](unsigned char c) { return std::isalnum(c) || c == '-' || c == '_'; });
}

std::string SavedGamesPath()
{
    return AppHomePath() + "/shortcuts.json";
}

std::string Field(json_t* object, const char* key)
{
    const char* value = json_string_value(json_object_get(object, key));
    return value ? value : "";
}

std::vector<u8> ReadFile(const char* path)
{
    std::vector<u8> data;
    if (FILE* file = std::fopen(path, "rb"))
    {
        u8 block[16384];
        size_t count = 0;
        while ((count = std::fread(block, 1, sizeof block, file)) > 0 && data.size() < 0x200000)
            data.insert(data.end(), block, block + count);
        std::fclose(file);
    }
    return data;
}

// The icon of the HOME Menu: 256 x 256, a JPEG under 128 KiB. The cover is cut
// to a square, a little above its middle where the artwork usually is.
std::vector<u8> IconFromCover(const std::string& bytes)
{
    int width = 0, height = 0, channels = 0;
    std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(
        stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(bytes.data()), static_cast<int>(bytes.size()), &width,
                              &height, &channels, 3),
        &stbi_image_free);
    if (!pixels || width < 16 || height < 16)
        return {};
    const int side = std::min(width, height);
    const int left = (width - side) / 2;
    const int top = static_cast<int>((height - side) * 0.35f);
    constexpr int kSize = 256;
    std::vector<u8> square(static_cast<size_t>(kSize) * kSize * 3);
    for (int y = 0; y < kSize; ++y)
    {
        const int y0 = top + y * side / kSize, y1 = std::max(y0 + 1, top + (y + 1) * side / kSize);
        for (int x = 0; x < kSize; ++x)
        {
            const int x0 = left + x * side / kSize, x1 = std::max(x0 + 1, left + (x + 1) * side / kSize);
            unsigned sum[3] = {};
            unsigned count = 0;
            for (int yy = y0; yy < y1 && yy < height; ++yy)
                for (int xx = x0; xx < x1 && xx < width; ++xx)
                {
                    const stbi_uc* p = pixels.get() + (static_cast<size_t>(yy) * width + xx) * 3;
                    sum[0] += p[0];
                    sum[1] += p[1];
                    sum[2] += p[2];
                    ++count;
                }
            for (int c = 0; c < 3; ++c)
                square[(static_cast<size_t>(y) * kSize + x) * 3 + c] = static_cast<u8>(count ? sum[c] / count : 0);
        }
    }
    for (int quality : {90, 80, 70, 60})
    {
        std::vector<u8> jpeg;
        stbi_write_jpg_to_func(
            [](void* context, void* data, int size) {
                auto* out = static_cast<std::vector<u8>*>(context);
                out->insert(out->end(), static_cast<u8*>(data), static_cast<u8*>(data) + size);
            },
            &jpeg, kSize, kSize, 3, square.data(), quality);
        if (!jpeg.empty() && jpeg.size() < 0x20000)
            return jpeg;
    }
    return {};
}

// LunaNX's own icon, used when a cover cannot be downloaded.
std::vector<u8> LunaNXIcon()
{
    auto icon = ReadFile("romfs:/icon/icon.jpg");
    return icon.size() >= 4 && icon.size() < 0x20000 ? icon : std::vector<u8> {};
}

std::vector<u8> GameIcon(const luna::Game& game)
{
    const std::string& cover = !game.image_portrait.empty() ? game.image_portrait : game.image_landscape;
    if (!cover.empty())
    {
        try
        {
            const auto response = HttpClient().Get(ResizeAmazonImageUrl(cover, 512), kBrowserUserAgent, {}, 10, 30);
            if (response.status_code == 200)
                if (auto icon = IconFromCover(response.body); !icon.empty())
                    return icon;
        }
        catch (const std::exception&)
        {
        }
    }
    return LunaNXIcon();
}

void SaveGame(const std::string& key, const luna::Game& game)
{
    std::unique_ptr<json_t, decltype(&json_decref)> root(json_load_file(SavedGamesPath().c_str(), 0, nullptr),
                                                         &json_decref);
    if (!json_is_object(root.get()))
        root.reset(json_object());
    json_t* entry = json_object();
    json_object_set_new(entry, "asin", json_string(game.asin.c_str()));
    json_object_set_new(entry, "game_id", json_string(game.game_id.c_str()));
    json_object_set_new(entry, "title", json_string(game.title.c_str()));
    json_object_set_new(entry, "page_uri", json_string(game.page_uri.c_str()));
    json_object_set_new(entry, "image_portrait", json_string(game.image_portrait.c_str()));
    json_object_set_new(entry, "image_landscape", json_string(game.image_landscape.c_str()));
    json_object_set_new(root.get(), key.c_str(), entry);
    if (char* text = json_dumps(root.get(), JSON_INDENT(2)))
    {
        WriteFileAtomically(SavedGamesPath(), text);
        std::free(text);
    }
}

std::string Failure(const char* detail)
{
    std::string message = Tr("Le raccourci n'a pas pu être créé.");
    if (detail && *detail)
        message += "\n\n" + std::string(detail);
    message += "\n\n" + Tr("Les raccourcis demandent un CFW avec les signature patches.");
    return message;
}

} // namespace

std::string GameKey(const luna::Game& game)
{
    if (SafeKey(game.asin))
        return game.asin;
    if (SafeKey(game.game_id))
        return game.game_id;
    return {};
}

void ReadLaunchArguments(int argc, char** argv)
{
    if (argc > 0 && argv && argv[0])
    {
        std::string path = argv[0];
        if (path.rfind("/", 0) == 0)
            path.insert(0, "sdmc:");
        g_forwarderSelfPath = path;
    }
    for (int i = 1; i + 1 < argc; ++i)
        if (argv[i] && argv[i + 1] && std::string(argv[i]) == "-g" && SafeKey(argv[i + 1]))
        {
            std::lock_guard lock(g_mutex);
            g_requested_game = argv[i + 1];
            LogRuntimeEvent("shortcuts", "requested_game", g_requested_game);
        }
}

std::string TakeRequestedGame()
{
    std::lock_guard lock(g_mutex);
    return std::exchange(g_requested_game, {});
}

std::string CreateGameShortcut(const luna::Game& game)
{
    const std::string key = GameKey(game);
    if (key.empty())
        return Tr("Ce jeu ne peut pas avoir de raccourci.");
    const auto icon = GameIcon(game);
    if (icon.empty())
        return Failure("Failed to convert icon.");
    char error[256] = {};
    if (!forwarder_create(key, game.title, "LunaNX", icon, error, sizeof error))
    {
        LogRuntimeEvent("shortcuts", "create_failed", error);
        return Failure(error);
    }
    SaveGame(key, game);
    char id[20] = {};
    std::snprintf(id, sizeof id, "%016llx", static_cast<unsigned long long>(forwarder_title_id(key)));
    LogRuntimeEvent("shortcuts", "created", std::string(id) + " " + key);
    return {};
}

std::string CreateLauncherShortcut()
{
    const auto icon = LunaNXIcon();
    if (icon.empty())
        return Failure("Failed to convert icon.");
    char error[256] = {};
    if (!forwarder_create_launcher(icon, error, sizeof error))
    {
        LogRuntimeEvent("shortcuts", "launcher_failed", error);
        return Failure(error);
    }
    LogRuntimeEvent("shortcuts", "launcher_created", "");
    return {};
}

std::optional<luna::Game> SavedGame(const std::string& key)
{
    std::unique_ptr<json_t, decltype(&json_decref)> root(json_load_file(SavedGamesPath().c_str(), 0, nullptr),
                                                         &json_decref);
    json_t* entry = json_object_get(root.get(), key.c_str());
    if (!json_is_object(entry))
        return std::nullopt;
    luna::Game game;
    game.asin = Field(entry, "asin");
    game.game_id = Field(entry, "game_id");
    game.title = Field(entry, "title");
    game.page_uri = Field(entry, "page_uri");
    game.image_portrait = Field(entry, "image_portrait");
    game.image_landscape = Field(entry, "image_landscape");
    if (game.title.empty())
        return std::nullopt;
    return game;
}

} // namespace lunanx::shortcuts
