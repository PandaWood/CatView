#!/usr/bin/env bash
# Rebuild CATVIEW.EXE from ../src + ../lib using the Borland 16-bit toolchain
# (drive_c/BC5) inside DOSBox-X. Output -> ../bin/CATVIEW.EXE
#
# Uses DOSBox-X (sudo apt install dosbox-x).
#
# The DOS compiler has no long-filename support, so sources are copied into the
# scratch build tree (drive_c/SRC) under 8.3 names. drive_c/ is throwaway and
# gitignored; src/ + lib/ are the source of truth.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(dirname "$HERE")"
SRCROOT="$REPO/src"
LIBROOT="$REPO/lib"
BINROOT="$REPO/bin"
DC="$HERE/drive_c"
DEST="$DC/SRC"

command -v dosbox-x >/dev/null 2>&1 || {
  echo "ERROR: DOSBox-X not found. Install it:  sudo apt install dosbox-x" >&2
  exit 1
}

if [ ! -f "$DC/BC5/BIN/BCC.EXE" ]; then
  echo "ERROR: Borland toolchain not found at $DC/BC5/ (it is gitignored / licensed)." >&2
  echo "       Place its BIN, INCLUDE and LIB dirs under drive_c/BC5/ to rebuild." >&2
  exit 1
fi

# 8.3 mapping for the catview.exe target (long source name -> DOS 8.3 name)
declare -A MAP=(
 [catview.c]=CATVIEW.C [catalog.c]=CATALOG.C [features.c]=FEATURES.C
 [linked_list.c]=LINKLIST.C [manipulate_prices.c]=MANPRICE.C [menu.c]=MENU.C
 [messages.c]=MESSAGES.C [printer.c]=PRINTER.C [print_options.c]=PRNTOPT.C
 [results.c]=RESULTS.C [search_catalog.c]=SRCHCAT.C [calendar.c]=CALENDAR.C
 [write_record.c]=WRITEREC.C [config.cpp]=CONFIG.CPP [config_w.cpp]=CONFIG_W.CPP
 [catfire_main.cpp]=CATFMAIN.CPP [fireplace.cpp]=FIRPLACE.CPP [menubox_main.cpp]=MENUBMN.CPP
)
HEADERS="calendar catfire cathead catview colortbl config config_w cpptools menubox tyac"

# --- (re)generate the scratch build tree from src/ + lib/ -------------------
mkdir -p "$DEST"
rm -f "$DEST"/*.C "$DEST"/*.CPP "$DEST"/*.H "$DEST"/*.OBJ "$DEST"/*.LIB "$DEST"/OBJS.RSP "$DEST"/CATVIEW.EXE
for h in $HEADERS; do cp "$SRCROOT/$h.h" "$DEST/$(echo "$h" | tr a-z A-Z).H"; done
for s in "${!MAP[@]}"; do cp "$SRCROOT/$s" "$DEST/${MAP[$s]}"; done
cp "$LIBROOT/tools.lib"    "$DEST/TOOLS.LIB"
cp "$LIBROOT/calendar.lib" "$DEST/CALENDAR.LIB"
cp "$LIBROOT/menubox.lib"  "$DEST/MENUBOX.LIB"

# linker response file (keeps the link under the DOS 127-char command limit)
printf '%s\r\n' \
 'catview.obj catalog.obj features.obj linklist.obj manprice.obj' \
 'menu.obj messages.obj printer.obj prntopt.obj results.obj' \
 'srchcat.obj calendar.obj writerec.obj config.obj config_w.obj' \
 'catfmain.obj firplace.obj menubmn.obj' \
 'tools.lib calendar.lib menubox.lib' > "$DEST/OBJS.RSP"

# DOS batch: compile each unit, then link via the response file
{
  printf '@echo off\r\nset PATH=C:\\BC5\\BIN\r\nC:\r\ncd \\SRC\r\n'
  printf 'echo BUILD START > C:\\BUILD.LOG\r\n'
  for f in CATVIEW.C CATALOG.C FEATURES.C LINKLIST.C MANPRICE.C MENU.C MESSAGES.C \
           PRINTER.C PRNTOPT.C RESULTS.C SRCHCAT.C CALENDAR.C WRITEREC.C \
           CONFIG.CPP CONFIG_W.CPP CATFMAIN.CPP FIRPLACE.CPP MENUBMN.CPP; do
    printf 'echo === %s === >> C:\\BUILD.LOG\r\n' "$f"
    printf 'bcc -ml -c -IC:\\BC5\\INCLUDE %s >> C:\\BUILD.LOG\r\n' "$f"
  done
  printf 'echo === LINK === >> C:\\BUILD.LOG\r\n'
  printf 'bcc -ml -LC:\\BC5\\LIB -ecatview.exe @C:\\SRC\\OBJS.RSP >> C:\\BUILD.LOG\r\n'
  printf 'dir catview.exe >> C:\\BUILD.LOG\r\n'
  printf 'echo done > C:\\DONE.TXT\r\n'
} > "$DC/BUILD.BAT"

# --- run the build headlessly ----------------------------------------------
rm -f "$DC/DONE.TXT" "$DC/BUILD.LOG"
cat > "$HERE/build.conf" <<EOF
[sdl]
output=surface
[cpu]
cycles=max
[autoexec]
mount c $DC
c:
call BUILD.BAT
EOF
dosbox-x -conf "$HERE/build.conf" >/dev/null 2>&1 &
PID=$!
for _ in $(seq 1 180); do [ -f "$DC/DONE.TXT" ] && break; kill -0 $PID 2>/dev/null || break; sleep 1; done
sleep 1; kill $PID 2>/dev/null; wait $PID 2>/dev/null

echo "----- BUILD.LOG (tail) -----"; tail -8 "$DC/BUILD.LOG" 2>/dev/null
if [ -f "$DEST/CATVIEW.EXE" ]; then
  mkdir -p "$BINROOT"
  cp "$DEST/CATVIEW.EXE" "$BINROOT/CATVIEW.EXE"
  echo ">>> SUCCESS: $BINROOT/CATVIEW.EXE ($(stat -c%s "$BINROOT/CATVIEW.EXE") bytes)"
else
  echo ">>> BUILD FAILED (see $DC/BUILD.LOG)"; exit 1
fi
