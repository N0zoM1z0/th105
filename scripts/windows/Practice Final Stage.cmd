@echo off
setlocal
cd /d "%~dp0" || exit /b 1
for %%F in (th105-reconstructed.exe th105-practice.exe th105a.dat th105b.dat) do (
    if not exist "%%F" (
        echo Missing %%F. See README.txt for setup instructions. 1>&2
        pause
        exit /b 1
    )
)
rem The game does not create these folders. Without configex.ini it saves
rem replays under Replay\replay and reports success even if that is missing.
if not exist "profile\" mkdir "profile" || exit /b 1
if not exist "Replay\replay\" mkdir "Replay\replay" || exit /b 1
set "__COMPAT_LAYER=DISABLEDXMAXIMIZEDWINDOWEDMODE"
"%~dp0th105-practice.exe" --final-stage
if errorlevel 1 pause
