#!/usr/bin/env bash

# Source this file to switch the current shell into the GStreamer build env.
# Usage:
#   source ./gst-env.sh [builddir]

if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
  echo "Source this file instead of executing it:"
  echo "  source $0 [builddir]"
  exit 1
fi

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
builddir="${1:-$script_dir/../gstreamer/build}"

if [[ ! -d "$builddir" ]]; then
  echo "Build directory not found: $builddir"
  return 1
fi

builddir="$(cd "$builddir" && pwd)"

if ! command -v meson >/dev/null 2>&1; then
  echo "meson is not installed or not on PATH"
  return 1
fi

# Meson already knows the right runtime variables for the build tree.
eval "$(meson devenv -C "$builddir" --dump)"

export GST_BUILD_DIR="$builddir"
