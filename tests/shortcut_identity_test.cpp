#include "forwarder/shortcut_identity.hpp"

#include <cassert>
#include <cstddef>
#include <cstring>
#include <vector>

namespace
{
unsigned char g_digest[32];

void ResetDigest()
{
    for (unsigned int i = 0; i < 32; ++i)
        g_digest[i] = static_cast<unsigned char>(i);
}
} // namespace

extern "C" void sha256CalculateHash(void* hash, const void*, std::size_t)
{
    std::memcpy(hash, g_digest, 32);
}

int main()
{
    using namespace lunanx;
    ResetDigest();

    assert(IsSafeShortcutKey("a-B0ABC12345"));
    assert(IsSafeShortcutKey("t-0123456789abcdef"));
    assert(!IsSafeShortcutKey(""));
    assert(!IsSafeShortcutKey("a bad"));
    assert(!IsSafeShortcutKey("a/b"));
    assert(!IsSafeShortcutKey(std::string(256, 'a')));

    assert(ShortcutIdentities({"B0ABC12345", "goat simulator 3"}) ==
           (std::vector<std::string>{"a:B0ABC12345", "t:goat simulator 3"}));
    assert(ShortcutIdentities({"", "goat simulator 3"}) ==
           (std::vector<std::string>{"t:goat simulator 3"}));
    assert(ShortcutIdentities({"", ""}).empty());

    assert(ShortcutKey({"B0ABC12345", "goat simulator 3"}) == "a-B0ABC12345");
    assert(ShortcutKey({"", "goat simulator 3"}) == "t-0001020304050607");
    assert(ShortcutKey({"bad asin", "goat simulator 3"}) == "t-0001020304050607");
    assert(ShortcutKey({"", ""}).empty());

    assert(ShortcutKeyFromIdentities({"a:B0ABC12345", "t:goat simulator 3"}) ==
           "a-B0ABC12345");
    assert(ShortcutKeyFromIdentities({"a:bad asin", "t:goat simulator 3"}) ==
           "t-0001020304050607");
    assert(ShortcutKeyFromIdentities({}).empty());
    assert(ShortcutKeyFromIdentities({"t:"}).empty());

    assert(ShortcutTitleId("anything") == 0x0506050403020000ULL);
    assert(ShortcutGameArguments("a-B0ABC12345") == "--game \"a-B0ABC12345\"");
    assert(ShortcutLauncherKey() == "launcher");
    return 0;
}
