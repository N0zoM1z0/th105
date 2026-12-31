# Native TH105 runtime smoke

This records historical Wine coverage for one VC8 SP1 build: offline menus
and battles, a Story run through the ending, and network play and spectating.
The tested EXE had SHA-256
`5813b34987aeac4005952377c36a8ad549b1d94dc65cac12d59556f4882293d8`.
A repeat build at that checkpoint differed only in the PE timestamp. That
observation does not apply to later links. The screenshots and traces from
that run were local artifacts. For the current replay procedure and results,
see the [runtime trace](SEMANTIC_RECONSTRUCTION.md#acceptance) and
[semantic follow-up](SEMANTIC_FOLLOW_UP.md#replay-coverage).

## Build and run

```sh
nice -n 12 scripts/repo-python scripts/probe-game-link.py --jobs 1
scripts/repo-python scripts/run-game.py --data-dir /path/to/local/game-data
```

The default build produces `build/game-link/application/th105-game.exe`,
a WinMain-rooted PE32 i386 image. Run `scripts/audit-native-vtables.py` or
`scripts/audit-link-aliases.py` when changing their respective bindings.
The launcher prints the staged EXE's SHA-256, uses this game's private Wine
prefix, and keeps saves and logs under `build/game-link/run/`.
`--reference` runs the pinned original as a control. A scoped native build
must be staged separately with its own map for tracing.

Stage `th105c.dat` with the base archives; the launcher does so when the data
directory has it. Without it the 1.06a code runs against 1.00 character data.
The base `youmu.pat` lacks action 311, and `Youmu::dispatch_input`
looks it up through `Character::lookup_command_gate_value` (`0x00493D40`), whose
checked `map::find(...)->second` then dereferences `end()`. A native-vs-native
and a native-vs-original network match with base data both crashed on both
sides at the same frame in `_invalid_parameter_noinfo`; a memory scan of the
native host's stack found key `0x137` above the caller. The local
`th105c.dat` (SHA-256 `7755fd9d…f81`) is a translated repack: its text is GBK,
but its `youmu.pat` has action 311 and 254 actions against the base file's
251. With it, 20 rounds of the same inputs ran without a crash. An official
untranslated patch archive was not available to test.

Story mode against Tenshi crashes the same way. When her charged shot
(object 800) has three hits left, the 1.06a code moves it to sequence 5 and
keeps the current frame. The base `tenshi.pat` ends at sequence 4, so the block
wraps to sequence 0, which has one frame, and frames 1 and 2 fail the checked
index in `AttackObject::apply_sequence_frame`. The pinned original fails there
too with base data (return address `0x0064D090`). With the patch data, it and
the rebuild made the same switch at those frames and kept running.

Base data also lacks actions for 13 of the 15 fighters and the common effects
160 to 165, which a card crush emits, so other matches can fail as well.
[extract-patch-data.py](../scripts/extract-patch-data.py) writes a `th105c.dat`
with only the fighter, effect and sound files of a translated one; text and
menus then stay Japanese. It leaves out the patch's cost changes in
`spellcard.cv1`, because those files also hold the translated text.

On WSL, put the DATs on the Linux filesystem. An earlier build was still
servicing 9P calls 28 seconds after stage confirmation with archives on
`/mnt/d` (`build/game-link/run/play-diagnostic-hmv7055r/trace.log`).

For a headless run, start the launcher with `DISPLAY` on an Xvfb server,
`LIBGL_ALWAYS_SOFTWARE=1` and `LP_NUM_THREADS=1`, and send keys to the
focused game window. Wine
shows some Shift-JIS glyphs and digits as boxes with its fallback font; the
original shows the same boxes in the same places.

## Verified behavior

- **Offline modes** (base data): Result menu with paging and detail, Music
  Room, Practice on Youkai Mountain with a weather change, return to character
  select from the pause
  menu and a second match (Suika vs Remilia, Scarlet Devil Mansion), a full
  VS Com match through the win quote, Result and replay prompt back to
  character select, the Replay menu, an Arcade loss, and a Story battle loss
  through the Continue prompt into a continued battle. The session ran about
  25 minutes and exited with status 0. The original matched every screen
  compared. Without `configex.ini` both report a successful replay save but
  write nothing: the default `Replay/replay/<date>_<a>_<b>.rep` needs a `replay`
  subfolder. The installation's `configex.ini` writes files directly under
  `Replay/`.
- **Replays across executables** (`build/game-link/run/rebuilt-install-replays/`):
  stages built from the whole installation (`th105a/b/c.dat`, `configex.ini`,
  `config.dat`, `score.dat` and `Profile/`) with automatic replay saving.
  The rebuild recorded a two-round VS Com match and the original recorded
  another; each replay was then played in both executables while
  `launch_hp.py` logged both fighters' health on every change. For both
  replays every health state the original logged appears in the rebuild's
  log in the same order (146 of 152 and 81 of 82; the extra states are
  denser sampling), and the matches end identically (Marisa 719, Reimu 0;
  Marisa 4658, Youmu 0). Matching those HP samples is not a frame-exact
  comparison of all battle state.
- **Network play** (`build/game-link/run/rebuilt-netplay/`): the native host
  accepted a native client and the original client over UDP 10800 through
  character select, stage select and battle. With patch data, a Youmu mirror
  between the native host and the original client stayed in lockstep for 20
  rounds of scripted inputs including spell cards: HP, spirit orbs, the hand
  and positions agree in simultaneous screenshots. The game's single-instance
  mutex needs a second Wine prefix (`.analysis/game-link-smoke-wine-peer`) and
  a second Xvfb display for the client. A third native instance with a
  separate Wine prefix joined as a spectator and showed the native host's
  match into round two with the same HP, hand, orbs and positions, a fraction
  of a second behind.
- **Story mode to the end** (`build/game-link/run/rebuilt-story/`): Reimu's
  story with patch data, through the battles with Marisa, Alice, Komachi,
  Aya, Iku and Tenshi's multi-phase final, the ending, staff roll, END card,
  story Result and the score save, back to the opening. `launch_story.py`
  kept Reimu at full health and set each opponent to 1 HP through the
  fighter health at `+0x174`; nothing else was changed.
- **Youmu history override** (`build/game-link/run/rebuilt-youmu-spell/`):
  with patch data and the installation's full-unlock `score.dat`, the deck
  editor put four 魂符「幽明の苦輪」 (card 202) into Youmu's deck and saved the
  profile. In Practice she declared spell 602 twice; `youmu-probe.log` shows
  `+0x7EA` set to 240 and counting down while she ran actions 400, 208, 306
  and 301, with the history deque at 60 entries, so the half-phantom read
  `pose_history.at(10)` every frame. The game ran on and exited with status 0.
  The earlier link left the deque empty, and that read would have thrown.
  Spell declaration is B+C, the D key by default; C alone is a strong shot.
- **Menus:** Config, Profile, deck construction with a save, and key config.

The executable, original data, screenshots and traces are local artifacts,
not repository inputs or exact-match receipts.
