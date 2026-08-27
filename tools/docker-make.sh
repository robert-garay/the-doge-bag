#!/usr/bin/env bash
# Build the-doge-bag.gba with the official devkitARM image.
# Use this when /opt/devkitpro is not installed locally.
set -euo pipefail
cd "$(dirname "$0")/.."
docker run --rm -v "$PWD:/work" -w /work devkitpro/devkitarm \
  bash -lc 'export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM
            export PATH="$DEVKITARM/bin:$DEVKITPRO/tools/bin:$PATH"
            make -j"$(nproc)" '"$*"
