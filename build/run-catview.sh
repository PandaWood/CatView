#!/usr/bin/env bash
# Run CatView in DOSBox-X (Linux & macOS).  sudo apt install dosbox-x
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(dirname "$HERE")"

command -v dosbox-x >/dev/null 2>&1 || {
  echo "DOSBox-X not found. Install it:  sudo apt install dosbox-x  (macOS: brew install dosbox-x)" >&2
  exit 1
}

# Stage a throwaway working directory: the exe (bin/) plus its config and sample
# catalogues (config/). CatView reads catview.cfg / catview.frd from the CWD.
RUN="$HERE/run"
rm -rf "$RUN"; mkdir -p "$RUN"
cp "$REPO/bin/CATVIEW.EXE" "$RUN/"
cp -r "$REPO/config/." "$RUN/"
cat > "$RUN/dosbox.conf" <<EOF
[sdl]
output=opengl
maximize=true
[render]
aspect=true
[dosbox]
title=CatView
[autoexec]
mount c "$RUN"
c:
catview.exe
exit
EOF
exec dosbox-x -conf "$RUN/dosbox.conf"
