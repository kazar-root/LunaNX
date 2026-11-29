# LunaNX forwarder trampoline

This directory contains the forwarder trampoline used by LunaNX HOME Menu shortcuts.

## Upstream provenance

- Upstream project: https://github.com/NaGaa95/Cemu-nx
- Upstream path: `switch_launcher/fwd/`
- Upstream commit: `2979481dfd2e1933e453af8a6e8e6f1476538530`
- Copied files: `main.c`, `trampoline.s`, `hbl.json`, `Makefile`, `LICENSE.md`
- License: ISC, see `LICENSE.md` (nx-hbloader authors)

## Local changes

- `FWD_CFG_DIR` changed to `/switch/LunaNX/forwarders/`.
- `EXIT_DETECTION_STR` changed to `__LUNANX_FORWARDER_EXIT__`.
- Notice text and NACP branding changed from Cemu to LunaNX; Makefile author set to LunaNX.

`hbl.json` and `trampoline.s` are kept identical to upstream.
