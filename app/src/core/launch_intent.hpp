#pragma once

#include <string>

namespace lunanx
{

struct LaunchIntent
{
    std::string game_key;
    std::string app_nro_path;
};

// Normalizes "/switch/..." to "sdmc:/switch/..." and accepts only an absolute SD .nro path
// without quotes or newlines. Returns an empty string otherwise.
std::string NormalizeAppNroPath(std::string path);

// Parses --game <key>, -g <key> and --game=<key>. The first non-empty value wins.
// app_nro_path is argv[0] when it is a valid .nro on the SD card; on Switch, falls back to
// sdmc:/switch/LunaNX/LunaNX.nro when that file exists.
LaunchIntent ParseLaunchIntent(int argc, char* const argv[]);

void SetLaunchIntent(LaunchIntent intent);
const LaunchIntent& GetLaunchIntent();
// Clears the pending game key but keeps app_nro_path for later shortcut installs.
void ClearLaunchIntent();

} // namespace lunanx
