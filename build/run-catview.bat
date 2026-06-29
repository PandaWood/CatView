@echo off
REM Run CatView in DOSBox-X (Windows). Requires DOSBox-X installed.
setlocal
set "HERE=%~dp0"
set "REPO=%HERE%.."
set "RUN=%HERE%run"

REM --- stage a throwaway working dir: exe (bin\) + config (cfg, frd, catalogues) ---
if exist "%RUN%" rmdir /s /q "%RUN%"
mkdir "%RUN%"
copy /y "%REPO%\bin\CATVIEW.EXE" "%RUN%\" >nul
xcopy /e /i /q /y "%REPO%\config" "%RUN%" >nul

REM --- locate dosbox-x.exe (PATH, then the default install folders) ---
set "DBX="
for %%G in (dosbox-x.exe) do if not defined DBX if not "%%~$PATH:G"=="" set "DBX=%%~$PATH:G"
if not defined DBX if exist "%ProgramFiles%\DOSBox-X\dosbox-x.exe" set "DBX=%ProgramFiles%\DOSBox-X\dosbox-x.exe"
if not defined DBX if exist "%ProgramFiles(x86)%\DOSBox-X\dosbox-x.exe" set "DBX=%ProgramFiles(x86)%\DOSBox-X\dosbox-x.exe"
if not defined DBX (
  echo DOSBox-X was not found. Install it from https://dosbox-x.com and run this again.
  pause
  exit /b 1
)

REM --- write the DOSBox-X config and launch ---
> "%RUN%\dosbox.conf" echo [sdl]
>>"%RUN%\dosbox.conf" echo output=opengl
>>"%RUN%\dosbox.conf" echo maximize=true
>>"%RUN%\dosbox.conf" echo [render]
>>"%RUN%\dosbox.conf" echo aspect=true
>>"%RUN%\dosbox.conf" echo [dosbox]
>>"%RUN%\dosbox.conf" echo title=CatView
>>"%RUN%\dosbox.conf" echo [autoexec]
>>"%RUN%\dosbox.conf" echo mount c "%RUN%"
>>"%RUN%\dosbox.conf" echo c:
>>"%RUN%\dosbox.conf" echo catview.exe
>>"%RUN%\dosbox.conf" echo exit
"%DBX%" -conf "%RUN%\dosbox.conf"
endlocal
