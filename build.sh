#!/usr/bin/env bash
# Compile LunaNX et produit build/LunaNX.nro.
set -euo pipefail

export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
export DEVKITA64="${DEVKITA64:-$DEVKITPRO/devkitA64}"
export PATH="$DEVKITPRO/tools/bin:$DEVKITA64/bin:$DEVKITPRO/portlibs/switch/bin:$(python3 -m site --user-base)/bin:$PATH"

cd "$(dirname "$0")"
jobs="${LUNANX_BUILD_JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || printf '4')}"

# --switch2 : version Switch 2 (libounce et OunceVK, $DEVKITPRO/libounce), dans build/switch2.
build_dir=build
platform=()
for arg in "$@"; do
    case "$arg" in
        --switch2) build_dir=build/switch2; platform=(-DPLATFORM_SWITCH2=ON) ;;
        *) printf 'Option inconnue : %s (usage : build.sh [--switch2])\n' "$arg" >&2; exit 2 ;;
    esac
done

cmake -B "$build_dir" -G Ninja ${platform[@]+"${platform[@]}"}
# Les dépendances WebRTC (projets externes) doivent exister avant l'édition de liens.
cmake --build "$build_dir" --target cjson mbedtls srtp2 usrsctp -j"$jobs"
cmake --build "$build_dir" --target LunaNX.nro -j"$jobs"

printf '\nCompilé : %s\n' "$(pwd)/$build_dir/LunaNX.nro"
