@echo off
setlocal
cd /d "%~dp0" || exit /b 1
for %%F in (th105-reconstructed.exe th105a.dat th105b.dat) do (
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
start "" /d "%~dp0." "%~dp0th105-reconstructed.exe"
