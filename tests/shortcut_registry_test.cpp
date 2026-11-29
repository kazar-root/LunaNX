#include "forwarder/shortcut_registry.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstring>
#include <vector>

namespace
{
unsigned char g_digest[32];
}

extern "C" void sha256CalculateHash(void* hash, const void*, std::size_t)
{
    std::memcpy(hash, g_digest, 32);
}

int main()
{
    using namespace lunanx;
    for (unsigned int i = 0; i < 32; ++i)
        g_digest[i] = static_cast<unsigned char>(i);

    const ShortcutIdentity with_asin {"B0ABC12345", "goat simulator 3"};
    const ShortcutIdentity without_asin {"", "goat simulator 3"};

    const ShortcutEntry created = MakeShortcutEntry(with_asin, "Goat Simulator 3");
    assert(created.key == "a-B0ABC12345");
    assert(created.title_id == ShortcutTitleId(created.key));
    assert(created.title == "Goat Simulator 3");
    assert(created.identities ==
           (std::vector<std::string>{"a:B0ABC12345", "t:goat simulator 3"}));

    std::vector<ShortcutEntry> entries {created};
    assert(FindShortcutEntry(entries, ShortcutIdentities(with_asin)) == 0);
    assert(FindShortcutEntry(entries, ShortcutIdentities(without_asin)) == 0);
    assert(FindShortcutEntry(entries, {"a:OTHER"}) == entries.size());

    ShortcutEntry merged = created;
    MergeShortcutEntry(merged, without_asin, "Goat Simulator 3 (new)");
    assert(merged.key == "a-B0ABC12345");
    assert(merged.title_id == created.title_id);
    assert(merged.title == "Goat Simulator 3 (new)");
    assert(merged.identities == created.identities);

    const ShortcutEntry title_only = MakeShortcutEntry(without_asin, "Goat Simulator 3");
    assert(title_only.key == "t-0001020304050607");
    assert(title_only.title_id == ShortcutTitleId(title_only.key));

    ShortcutEntry merged_title = title_only;
    MergeShortcutEntry(merged_title, with_asin, "Goat Simulator 3");
    assert(merged_title.key == "t-0001020304050607");
    assert(merged_title.title_id == title_only.title_id);
    assert(std::find(merged_title.identities.begin(), merged_title.identities.end(),
                     "a:B0ABC12345") != merged_title.identities.end());
    return 0;
}
