#include "core/source_origin.hpp"
LUNANX_SOURCE_ORIGIN(u55753a446a7ca047cf66, "55753a446a7ca047cf66")

#include "shortcut_identity.hpp"

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <sstream>

#ifdef __SWITCH__
#include <switch.h>
#else
extern "C" void sha256CalculateHash(void* hash, const void* data, std::size_t size);
#endif

namespace lunanx
{
namespace
{
// Hash arbitraire : libnx sur la console, sha256CalculateHash fourni par le test hote.
void Sha256(const std::string& input, unsigned char digest[32])
{
    sha256CalculateHash(digest, input.data(), input.size());
}

std::string Hex(const unsigned char* data, std::size_t size)
{
    std::ostringstream stream;
    stream << std::hex << std::setfill('0');
    for (std::size_t index = 0; index < size; ++index)
        stream << std::setw(2) << static_cast<unsigned int>(data[index]);
    return stream.str();
}
} // namespace

std::vector<std::string> ShortcutIdentities(const ShortcutIdentity& identity)
{
    std::vector<std::string> identities;
    if (!identity.asin.empty() && IsSafeShortcutKey("a-" + identity.asin))
        identities.push_back("a:" + identity.asin);
    if (!identity.normalized_title.empty())
    {
        const std::string title_identity = "t:" + identity.normalized_title;
        if (std::find(identities.begin(), identities.end(), title_identity) == identities.end())
            identities.push_back(title_identity);
    }
    return identities;
}

std::string ShortcutKey(const ShortcutIdentity& identity)
{
    if (!identity.asin.empty() && IsSafeShortcutKey("a-" + identity.asin))
        return "a-" + identity.asin;
    if (identity.normalized_title.empty())
        return {};
    unsigned char digest[32];
    Sha256(identity.normalized_title, digest);
    return "t-" + Hex(digest, 8);
}

std::string ShortcutKeyFromIdentities(const std::vector<std::string>& identities)
{
    for (const std::string& identity : identities)
    {
        if (identity.rfind("a:", 0) != 0)
            continue;
        const std::string key = "a-" + identity.substr(2);
        if (IsSafeShortcutKey(key))
            return key;
    }
    for (const std::string& identity : identities)
    {
        if (identity.rfind("t:", 0) != 0)
            continue;
        const std::string title = identity.substr(2);
        if (title.empty())
            continue;
        unsigned char digest[32];
        Sha256(title, digest);
        return "t-" + Hex(digest, 8);
    }
    return {};
}

uint64_t ShortcutTitleId(const std::string& key)
{
    unsigned char digest[32];
    Sha256("lunanx-forwarder:" + key, digest);
    uint64_t hash = 0;
    for (int index = 7; index >= 0; --index)
        hash = (hash << 8) | digest[index];
    return 0x0500000000000000ULL | (hash & 0x00FFFFFFFFFFF000ULL);
}

bool IsSafeShortcutKey(const std::string& key)
{
    if (key.empty() || key.size() > 255)
        return false;
    for (char character : key)
    {
        const bool allowed = (character >= 'A' && character <= 'Z') ||
                             (character >= 'a' && character <= 'z') ||
                             (character >= '0' && character <= '9') ||
                             character == '-' || character == '_';
        if (!allowed)
            return false;
    }
    return true;
}

std::string ShortcutGameArguments(const std::string& key)
{
    return "--game \"" + key + "\"";
}

std::string ShortcutLauncherKey()
{
    return "launcher";
}

} // namespace lunanx
