#!/usr/bin/env bash
# make-release.sh — package a run-only release (no source, no toolchain) as a zip
# for attaching to a GitHub Release. Output: build/release/catview-<ver>.zip
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(dirname "$HERE")"
NAME="catview"           # single, unversioned release (it's an archive)
OUT="$HERE/release"
STAGE="$OUT/$NAME"

[ -f "$REPO/bin/CATVIEW.EXE" ] || { echo "bin/CATVIEW.EXE missing — run ./build/build.sh first." >&2; exit 1; }

rm -rf "$OUT"; mkdir -p "$STAGE"
# the program + its working files, all in one self-contained folder
cp "$REPO/bin/CATVIEW.EXE" "$STAGE/"
cp -r "$REPO/config/." "$STAGE/"          # CATVIEW.CFG, CATVIEW.FRD, CATALOGS/

# --- run script: Linux & macOS ------------------------------------------------
cat > "$STAGE/run-catview.sh" <<'SH'
#!/usr/bin/env bash
# Run CatView. Needs DOSBox-X: https://dosbox-x.com
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
command -v dosbox-x >/dev/null 2>&1 || {
  echo "DOSBox-X not found. Install it: https://dosbox-x.com" >&2; exit 1
}
cat > "$HERE/catview.conf" <<EOF
[sdl]
output=opengl
maximize=true
[render]
aspect=true
[dosbox]
title=CatView
[autoexec]
mount c "$HERE"
c:
catview.exe
exit
EOF
exec dosbox-x -conf "$HERE/catview.conf"
SH
chmod +x "$STAGE/run-catview.sh"

# --- run script: Windows ------------------------------------------------------
cat > "$STAGE/run-catview.bat" <<'BAT'
@echo off
REM Run CatView. Needs DOSBox-X (https://dosbox-x.com).
setlocal
set "HERE=%~dp0"
if "%HERE:~-1%"=="\" set "HERE=%HERE:~0,-1%"
set "DBX="
for %%G in (dosbox-x.exe) do if not "%%~$PATH:G"=="" set "DBX=%%~$PATH:G"
if not defined DBX if exist "%ProgramFiles%\DOSBox-X\dosbox-x.exe" set "DBX=%ProgramFiles%\DOSBox-X\dosbox-x.exe"
if not defined DBX if exist "%ProgramFiles(x86)%\DOSBox-X\dosbox-x.exe" set "DBX=%ProgramFiles(x86)%\DOSBox-X\dosbox-x.exe"
if not defined DBX ( echo Install DOSBox-X from https://dosbox-x.com & pause & exit /b 1 )
> "%HERE%\catview.conf" echo [sdl]
>>"%HERE%\catview.conf" echo output=opengl
>>"%HERE%\catview.conf" echo maximize=true
>>"%HERE%\catview.conf" echo [render]
>>"%HERE%\catview.conf" echo aspect=true
>>"%HERE%\catview.conf" echo [dosbox]
>>"%HERE%\catview.conf" echo title=CatView
>>"%HERE%\catview.conf" echo [autoexec]
>>"%HERE%\catview.conf" echo c:
>>"%HERE%\catview.conf" echo catview.exe
>>"%HERE%\catview.conf" echo exit
"%DBX%" -conf "%HERE%\catview.conf"
endlocal
BAT

# --- readme -------------------------------------------------------------------
cat > "$STAGE/README.txt" <<'TXT'
CatView 3.2 — sheet-music catalogue viewer (16-bit MS-DOS)
by Peter van der Woude, 1996-1999

RUN IT
  1. Install DOSBox-X:  https://dosbox-x.com
       Linux:  sudo apt install dosbox-x
       macOS:  brew install dosbox-x
       Windows: run the installer from the site
  2. Start CatView:
       Windows      - double-click run-catview.bat
       macOS/Linux  - ./run-catview.sh
  Press ESC to quit.

YOUR OWN CATALOGUES
  Edit catview.cfg and set CATALOG_DIR to your catalogue folder. Catalogues are
  tab-delimited .txt files (see CATALOGS/ACATALOG.TXT for the format).
TXT

# --- zip ----------------------------------------------------------------------
( cd "$OUT" && zip -rq "$NAME.zip" "$NAME" )
echo "Release package: build/release/$NAME.zip"
unzip -l "$OUT/$NAME.zip" | awk 'NR>3{print $4}' | sed '/^$/d'
