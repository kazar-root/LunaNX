// SPDX-License-Identifier: MPL-2.0
// HOME Menu shortcuts: install a forwarder that starts LunaNX, optionally on a
// game. Adapted from Cemu-nx's switch_launcher/source/forwarder.h
// (https://github.com/NaGaa95/Cemu-nx), under the Mozilla Public License 2.0.
#pragma once

#include <switch.h>

#include <cstddef>
#include <string>
#include <vector>

// The NRO LunaNX runs from (argv[0]), which the shortcuts start.
extern std::string g_forwarderSelfPath;

// A shortcut that starts LunaNX on the game `gameKey` (letters, digits, - and _).
// `iconJpeg` is the HOME Menu icon: a 256 x 256 JPEG under 128 KiB.
bool forwarder_create(const std::string &gameKey, const std::string &name, const std::string &author,
                      const std::vector<u8> &iconJpeg, char *err, std::size_t errSize);
// A shortcut that starts LunaNX itself, as an application.
bool forwarder_create_launcher(const std::vector<u8> &iconJpeg, char *err, std::size_t errSize);
// The application ID a game's shortcut gets (the launcher's for an empty key).
u64 forwarder_title_id(const std::string &gameKey);
