# LunaNX 5.0.1

This update fixes two crashes reported by a LunaNX 5.0.0 user on Nintendo Switch.

- **Search:** the reported build ID and stack trace match deko3d running out of command-buffer backing memory while drawing NanoVG strokes. The renderer now adds and reuses command-memory slices as needed, including when the virtual search keyboard is open over the library.
- **Library:** empty sections (such as Continue playing without recent games) and disabled pagination buttons no longer receive invalid focus routes.
- **Local multiplayer:** up to four paired controllers are sent to Luna independently in supported local co-op games. Buttons, sticks, triggers, and supported vibration feedback are per player, and player slots stay stable when another controller disconnects. Supported on Switch and Switch 2.
- **Cancel a game launch:** press the Back button during loading and select **Yes, leave**. The confirmation remains available if the game starts while it is open. LunaNX cancels a pending reservation or terminates the allocated remote session, showing a closing message until cleanup finishes.

## Downloads

- `LunaNX.nro` — Nintendo Switch.
- `LunaNX-Switch2.nro` — Nintendo Switch 2.

Use the matching NRO on your console, as described in [INSTALLATION.md](https://github.com/kazar-root/LunaNX/blob/main/INSTALLATION.md). Both files include the version and project provenance. `SHA256SUMS.txt` contains their checksums.

The desktop, Android, Google TV, iPhone, iPad and KNULLI versions are available from the [LunaONE repository](https://github.com/kazar-root/LunaONE).
