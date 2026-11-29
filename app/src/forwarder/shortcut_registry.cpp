#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(ua134e6e111691419e69a, "a134e6e111691419e69a")

#include "shortcut_registry.hpp"

#include "core/app_paths.hpp"
#include "core/atomic_file_replace.hpp"
#include "core/runtime_journal.hpp"

#include <jansson.h>
#include <sys/stat.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>

#ifdef __SWITCH__
#include <switch.h>
#endif

namespace lunanx
{
namespace
{

constexpr const char* kRegistryFileName = "/shortcuts.json";

std::string RegistryPath()
{
    return AppHomePath() + kRegistryFileName;
}

std::string HexTitleId(uint64_t title_id)
{
    char buffer[17] = {};
    std::snprintf(buffer, sizeof(buffer), "%016llx",
                  static_cast<unsigned long long>(title_id));
    return buffer;
}

bool ParseTitleId(const char* value, uint64_t& title_id)
{
    if (!value || std::strlen(value) != 16)
        return false;
    char* end = nullptr;
    title_id = static_cast<uint64_t>(std::strtoull(value, &end, 16));
    return end && *end == '\0';
}

bool HasIdentity(const ShortcutEntry& entry, const std::string& identity)
{
    return std::find(entry.identities.begin(), entry.identities.end(), identity) !=
           entry.identities.end();
}

} // namespace

ShortcutRegistry ShortcutRegistry::Load()
{
    ShortcutRegistry registry;
    const std::string path = RegistryPath();

    struct stat info {};
    if (stat(path.c_str(), &info) != 0)
        return registry;

    json_error_t error {};
    json_t* root = json_load_file(path.c_str(), 0, &error);
    if (!root)
    {
        const std::string bad_path = path + ".bad";
        std::remove(bad_path.c_str());
        std::rename(path.c_str(), bad_path.c_str());
        LogRuntimeEvent("shortcut", "registry_corrupt", error.text ? error.text : "invalid json");
        return registry;
    }

    json_t* version = json_is_object(root) ? json_object_get(root, "version") : nullptr;
    json_t* shortcuts = json_is_object(root) ? json_object_get(root, "shortcuts") : nullptr;
    const bool valid_shape = json_is_object(root) && json_is_integer(version) &&
                             json_integer_value(version) == 1 && json_is_array(shortcuts);
    if (!valid_shape)
    {
        const std::string bad_path = path + ".bad";
        std::remove(bad_path.c_str());
        std::rename(path.c_str(), bad_path.c_str());
        LogRuntimeEvent("shortcut", "registry_invalid", "unexpected registry format");
        json_decref(root);
        return registry;
    }

    const size_t count = json_array_size(shortcuts);
    for (size_t index = 0; index < count; ++index)
    {
        json_t* item = json_array_get(shortcuts, index);
        if (!json_is_object(item))
            continue;

        json_t* key_value = json_object_get(item, "key");
        json_t* title_id_value = json_object_get(item, "title_id");
        json_t* title_value = json_object_get(item, "title");
        json_t* identities_value = json_object_get(item, "identities");
        if (!json_is_string(key_value) || !json_is_string(title_id_value) ||
            !json_is_string(title_value) || !json_is_array(identities_value))
            continue;

        const char* key = json_string_value(key_value);
        if (!key || !IsSafeShortcutKey(key))
            continue;

        uint64_t title_id = 0;
        if (!ParseTitleId(json_string_value(title_id_value), title_id))
            continue;
        if (ShortcutTitleId(key) != title_id)
        {
            LogRuntimeEvent("shortcut", "registry_entry_skipped", key);
            continue;
        }

        ShortcutEntry entry;
        entry.key = key;
        entry.title_id = title_id;
        entry.title = json_string_value(title_value);

        const size_t identity_count = json_array_size(identities_value);
        for (size_t identity_index = 0; identity_index < identity_count; ++identity_index)
        {
            json_t* identity_value = json_array_get(identities_value, identity_index);
            if (!json_is_string(identity_value))
                continue;
            const char* identity = json_string_value(identity_value);
            if (identity && *identity)
                entry.identities.emplace_back(identity);
        }

        if (entry.identities.empty())
        {
            LogRuntimeEvent("shortcut", "registry_entry_skipped", key);
            continue;
        }

        bool duplicate_key = false;
        for (const auto& existing : registry.entries_)
        {
            if (existing.key == entry.key)
            {
                duplicate_key = true;
                break;
            }
        }
        if (duplicate_key)
        {
            LogRuntimeEvent("shortcut", "registry_entry_skipped", key);
            continue;
        }

        registry.entries_.push_back(std::move(entry));
    }

    json_decref(root);
    return registry;
}

bool ShortcutRegistry::Save() const
{
    PrepareAppStorage();

    json_t* root = json_object();
    json_t* shortcuts = json_array();
    if (!root || !shortcuts)
    {
        if (shortcuts) json_decref(shortcuts);
        if (root) json_decref(root);
        return false;
    }

    json_object_set_new(root, "version", json_integer(1));
    json_object_set_new(root, "shortcuts", shortcuts);

    for (const auto& entry : entries_)
    {
        json_t* item = json_object();
        json_t* identities = json_array();
        if (!item || !identities)
        {
            if (identities) json_decref(identities);
            if (item) json_decref(item);
            json_decref(root);
            return false;
        }

        json_object_set_new(item, "key", json_string(entry.key.c_str()));
        json_object_set_new(item, "title_id", json_string(HexTitleId(entry.title_id).c_str()));
        json_object_set_new(item, "title", json_string(entry.title.c_str()));
        for (const auto& identity : entry.identities)
            json_array_append_new(identities, json_string(identity.c_str()));
        json_object_set_new(item, "identities", identities);
        json_array_append_new(shortcuts, item);
    }

    char* dump = json_dumps(root, JSON_INDENT(2) | JSON_PRESERVE_ORDER);
    json_decref(root);
    if (!dump)
        return false;

    std::string text = dump;
    free(dump);
    text += '\n';

    const bool ok = WriteFileAtomically(RegistryPath(), text);
#ifdef __SWITCH__
    if (ok)
        fsdevCommitDevice("sdmc");
#endif
    return ok;
}

std::optional<ShortcutEntry> ShortcutRegistry::Find(
    const std::vector<std::string>& identities) const
{
    const std::size_t index = FindShortcutEntry(entries_, identities);
    if (index >= entries_.size())
        return std::nullopt;
    return entries_[index];
}

std::optional<ShortcutEntry> ShortcutRegistry::FindByKey(const std::string& key) const
{
    const auto it = std::find_if(entries_.begin(), entries_.end(),
                                 [&key](const ShortcutEntry& entry) { return entry.key == key; });
    if (it == entries_.end())
        return std::nullopt;
    return *it;
}

ShortcutEntry ShortcutRegistry::Ensure(const ShortcutIdentity& identity,
                                       const std::string& title,
                                       bool* created)
{
    const std::vector<std::string> identities = ShortcutIdentities(identity);
    const std::size_t index = FindShortcutEntry(entries_, identities);
    if (index < entries_.size())
    {
        MergeShortcutEntry(entries_[index], identity, title);
        if (created)
            *created = false;
        return entries_[index];
    }

    ShortcutEntry entry = MakeShortcutEntry(identity, title);
    entries_.push_back(entry);
    if (created)
        *created = true;
    return entry;
}

const luna::Game* FindGameByShortcutKey(const std::vector<luna::Game>& catalog,
                                        const std::string& key)
{
    if (key.empty())
        return nullptr;

    const ShortcutRegistry registry = ShortcutRegistry::Load();
    const std::optional<ShortcutEntry> entry = registry.FindByKey(key);
    if (entry)
    {
        for (const auto& game : catalog)
        {
            const std::vector<std::string> identities =
                ShortcutIdentities({game.asin, luna::NormalizedGameTitle(game.title)});
            for (const auto& identity : identities)
            {
                if (HasIdentity(*entry, identity))
                    return &game;
            }
        }
        return nullptr;
    }

    if (key.rfind("a-", 0) == 0)
    {
        const std::string asin = key.substr(2);
        for (const auto& game : catalog)
            if (game.asin == asin)
                return &game;
        return nullptr;
    }

    if (key.rfind("t-", 0) == 0)
    {
        for (const auto& game : catalog)
        {
            const std::string title = luna::NormalizedGameTitle(game.title);
            if (ShortcutKey({"", title}) == key)
                return &game;
        }
    }

    return nullptr;
}

} // namespace lunanx
