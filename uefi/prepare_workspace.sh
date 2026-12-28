#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
WORKSPACE="${HAKIOS_UEFI_WORKSPACE:-$ROOT/build/uefi-workspace}"
MU_URL="https://github.com/Project-Silicium/Mu-Silicium.git"
MU_COMMIT="afbb34fc538b63ded6b767e644f800c55313e854"

if ! command -v git >/dev/null 2>&1; then
  echo "git is required." >&2
  exit 1
fi

if [[ ! -d "$WORKSPACE/.git" ]]; then
  mkdir -p "$(dirname "$WORKSPACE")"
  git clone --filter=blob:none --no-checkout "$MU_URL" "$WORKSPACE"
fi

git -C "$WORKSPACE" fetch --depth 1 origin "$MU_COMMIT"
git -C "$WORKSPACE" checkout --detach "$MU_COMMIT"
git -C "$WORKSPACE" submodule sync --recursive
git -C "$WORKSPACE" submodule update --init --recursive --depth 1

mkdir -p "$WORKSPACE/Platforms/Samsung/gta3xlwifiPkg"
cp -a "$ROOT/Platforms/Samsung/gta3xlwifiPkg/." "$WORKSPACE/Platforms/Samsung/gta3xlwifiPkg/"
mkdir -p "$WORKSPACE/Resources/Configs"
cp "$ROOT/uefi/Resources/Configs/gta3xlwifi.toml" "$WORKSPACE/Resources/Configs/gta3xlwifi.toml"

echo
echo "UEFI workspace prepared: $WORKSPACE"
echo "Next, install the upstream Mu-Silicium build dependencies:"
echo "  cd \"$WORKSPACE\""
echo "  ./setup_env.sh -p apt"
echo
echo "Then build the SM-T510 UEFI firmware:"
echo "  python3 build_uefi.py -d gta3xlwifi -c"
echo
echo "Build artifacts are experimental. Do NOT flash them to the tablet."
