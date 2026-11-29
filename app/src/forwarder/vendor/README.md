# Cemu-nx forwarder vendor

Upstream: https://github.com/NaGaa95/Cemu-nx
Commit: 2979481dfd2e1933e453af8a6e8e6f1476538530
Copied files: switch_launcher/source/forwarder.cpp, forwarder.h, forwarder_structs.h
License: MPL-2.0 (Cemu-nx). See ../../../../THIRD_PARTY_NOTICES.md and ../../../../licenses/Cemu-nx-MPL-2.0.txt.

## Local changes for LunaNX

- Replaced the public API with ForwarderRequest / ForwarderStage / ForwarderResult / forwarder_create(const ForwarderRequest&).
- Removed SDL2, SDL_image, turbojpeg, dirent, Cemu launcher path, legacy forwarder discovery/cleanup, and title-id derivation from game key.
- Parameterized ForwarderConfigTransaction::stage to accept the config directory and write the config under <directory>/<title_id>.cfg.
- Kept the two-NUL config format (NRO path + arguments) and the existing fsync/validate/commit/rollback logic.
- Validated the caller-supplied title ID, SD application NRO path, icon JPEG, and argument length.
- Built the forwarder from caller-supplied icon bytes and arguments; NACP name/author copied with UTF-8-safe truncation.
- Removed legacy launcher creation and legacy cleanup at the end of install; errors report stage + hex Result.
