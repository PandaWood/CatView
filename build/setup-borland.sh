#!/usr/bin/env bash
# setup-borland.sh — install the Borland C++ 5.0x 16-bit toolchain into
# build/drive_c/BC5/ (gitignored), ready for build.sh.
#
# Borland C++ 5.0x is required and is NOT included here (it's a commercial
# product). Point this script at your copy — a CD image (.iso), a .zip, or an
# already-extracted folder:
#
#     ./build/setup-borland.sh  /path/to/bc5.iso
#
# It locates the 16-bit compiler (BCC.EXE) inside, and copies that tree's
# BIN, INCLUDE and LIB directories into build/drive_c/BC5/.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
DEST="$HERE/drive_c/BC5"
SRC="${1:-}"

if [ -z "$SRC" ] || [ ! -e "$SRC" ]; then
  echo "Usage: $0 <bc5.iso | bc5.zip | extracted-folder>" >&2
  exit 1
fi

work=""
trap '[ -n "$work" ] && rm -rf "$work"' EXIT

case "$SRC" in
  *.iso|*.ISO|*.zip|*.ZIP|*.7z)
    command -v 7z >/dev/null 2>&1 || { echo "Need 7z to read $SRC  (sudo apt install p7zip-full)" >&2; exit 1; }
    work="$(mktemp -d)"
    echo "Extracting $(basename "$SRC") ..."
    7z x -y -o"$work" "$SRC" >/dev/null
    root="$work" ;;
  *)
    root="$SRC" ;;
esac

# Find the 16-bit compiler; its grandparent is the Borland install root.
bcc="$(find "$root" -iname 'BCC.EXE' -type f 2>/dev/null | head -1 || true)"
[ -z "$bcc" ] && { echo "BCC.EXE not found in $SRC — is this Borland C++ 5.0x?" >&2; exit 1; }
bc5root="$(dirname "$(dirname "$bcc")")"
echo "Found Borland C++ at: $bc5root"

rm -rf "$DEST"; mkdir -p "$DEST"
for d in BIN INCLUDE LIB; do
  s="$(find "$bc5root" -maxdepth 1 -iname "$d" -type d | head -1 || true)"
  [ -z "$s" ] && { echo "Missing $d directory under $bc5root" >&2; exit 1; }
  echo "Copying $d ..."
  cp -r "$s" "$DEST/$d"
done

# sanity-check the pieces build.sh needs
ok=1
for f in BIN/BCC.EXE BIN/TLINK.EXE BIN/DPMI16BI.OVL BIN/RTM.EXE INCLUDE/CONIO.H LIB/CL.LIB; do
  if [ ! -e "$DEST/$f" ] && [ -z "$(find "$DEST" -ipath "*/$f" 2>/dev/null | head -1)" ]; then
    echo "  WARNING: expected $f not found" >&2; ok=0
  fi
done
[ "$ok" = 1 ] && echo "Toolchain installed at build/drive_c/BC5/ — now run ./build/build.sh"
