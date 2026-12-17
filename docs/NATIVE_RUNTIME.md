# Native TH105 runtime smoke

The VC8 SP1 rebuild runs in Wine from the opening and title through character
and stage selection into interactive VS Com. The smoke used Japanese v1.06a
base DATs, without `th105c.dat`. It does not cover online play or every match
mode.

## Build and run

```sh
scripts/repo-python scripts/probe-game-link.py
file build/game-link/application/th105-game.exe
sha256sum build/game-link/application/th105-game.exe
scripts/repo-python scripts/run-game.py --data-dir /path/to/local/game-data
```

The build produces a WinMain-rooted PE32 i386 Windows GUI image. The launcher
prints the staged EXE's SHA-256, uses this game's private Wine prefix, and
keeps saves and logs under `build/game-link/run/`. It does not fall back to
an installed executable. Use `--reference` only for the original control.

On WSL, put `th105a.dat` and `th105b.dat` on the Linux filesystem for this
smoke. In the earlier build, the loading thread was still servicing 9P calls
28 seconds after stage confirmation with archives on `/mnt/d`
(`build/game-link/run/play-diagnostic-hmv7055r/trace.log`). With the same EXE
and byte-identical Linux-local copies, the match started within seven seconds.
No game or loader patch was needed.

For a headless run, start the launcher under `xvfb-run` with
`LIBGL_ALWAYS_SOFTWARE=1` and send input to the focused game window on that
display. Press Z to skip the opening, Down twice and Z for VS Com, confirm the
fighters with Z, and choose a stage with Down/Z. Hold a direction or press X
in battle, then verify that the fighters and HUD keep advancing after release.

## Verified checkpoint

- The final native build and LTCG link both exited zero. `scripts/run-game.py`
  staged SHA-256 `68fd117959a591c835c325d23930771807c42c95214d7899021dfedd4c466302`
  to `build/game-link/run/rebuilt-tea0gyy7/`. The screenshots show the title,
  character and Hakurei Shrine stage selections, then movement, an attack,
  the Escape pause menu and resumed combat. Alt+F4 closed the game with exit
  status 0. `input.log` records the key sequence and capture order;
  `build/game-link/network-owners/final-launch.log` records the staged hash.
  The duplicate staged EXE was removed; the verified binary remains at the
  application path above.
- An earlier native build was also traced against its own link map in
  `build/game-link/run/play-diagnostic-gv_hz0pi/`. The first fighter entered
  action 400 while X was held. The battle counter advanced from 67 to 1,495,
  and that fighter's health fell from 10,000 to 6,902 during the match.
- `build/game-link/network-owners/local-data.log` records the DAT hashes and
  byte checks against the local installation. Source comparisons and the
  complete network-base constructor EH replay are in the same evidence directory.

The executable, original data, screenshots and traces are local artifacts,
not repository inputs or exact-match receipts.
