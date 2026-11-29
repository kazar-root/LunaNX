#pragma once

#include "luna/luna_models.hpp"
#include "shortcut_identity.hpp"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace lunanx
{

struct ShortcutEntry
{
    std::string key;
    uint64_t title_id = 0;
    std::string title;
    std::vector<std::string> identities;
};

inline std::size_t FindShortcutEntry(const std::vector<ShortcutEntry>& entries,
                                     const std::vector<std::string>& identities)
{
    for (std::size_t index = 0; index < entries.size(); ++index)
        for (const auto& identity : identities)
            if (std::find(entries[index].identities.begin(), entries[index].identities.end(),
                          identity) != entries[index].identities.end())
                return index;
    return entries.size();
}

inline ShortcutEntry MakeShortcutEntry(const ShortcutIdentity& identity,
                                       const std::string& title)
{
    ShortcutEntry entry;
    entry.identities = ShortcutIdentities(identity);
    entry.key = ShortcutKey(identity);
    entry.title_id = ShortcutTitleId(entry.key);
    entry.title = title;
    return entry;
}

inline void MergeShortcutEntry(ShortcutEntry& entry, const ShortcutIdentity& identity,
                               const std::string& title)
{
    for (auto& value : ShortcutIdentities(identity))
        if (std::find(entry.identities.begin(), entry.identities.end(), value) ==
            entry.identities.end())
            entry.identities.push_back(std::move(value));
    if (!title.empty())
        entry.title = title;
}

class ShortcutRegistry
{
  public:
    static ShortcutRegistry Load();
    bool Save() const;

    const std::vector<ShortcutEntry>& Entries() const { return entries_; }
    std::optional<ShortcutEntry> Find(const std::vector<std::string>& identities) const;
    std::optional<ShortcutEntry> FindByKey(const std::string& key) const;
    ShortcutEntry Ensure(const ShortcutIdentity& identity, const std::string& title,
                         bool* created = nullptr);

  private:
    std::vector<ShortcutEntry> entries_;
};

const luna::Game* FindGameByShortcutKey(const std::vector<luna::Game>& catalog,
                                        const std::string& key);

} // namespace lunanx
