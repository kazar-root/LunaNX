#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace lunanx
{

struct ShortcutIdentity
{
    std::string asin;
    std::string normalized_title;
};

// "a:ASIN" when a safe ASIN is present, then "t:normalized-title". Duplicates removed.
std::vector<std::string> ShortcutIdentities(const ShortcutIdentity& identity);

// "a-ASIN" when the ASIN is safe, otherwise "t-" + the first 16 hex digits of
// sha256(normalized title). Empty when there is no usable identity.
std::string ShortcutKey(const ShortcutIdentity& identity);
std::string ShortcutKeyFromIdentities(const std::vector<std::string>& identities);

// 0x0500000000000000 | (little-endian first 8 SHA-256 bytes & 0x00FFFFFFFFFFF000).
uint64_t ShortcutTitleId(const std::string& key);

// Non-empty, at most 255 characters, [A-Za-z0-9_-] only.
bool IsSafeShortcutKey(const std::string& key);

// --game "<key>" with the quotes the trampoline expects.
std::string ShortcutGameArguments(const std::string& key);
std::string ShortcutLauncherKey();

} // namespace lunanx
