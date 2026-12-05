# TH10.5 reconstruction handoff

Target only the original Japanese TH10.5 v1.06a executable,
`resources/th105.exe`, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Generated progress](PROGRESS.md) comes from the ledgers. `implemented.csv`
records selected source; `matches.csv` records exact authored bodies.

Read [AGENTS.md](../AGENTS.md), the [matching contract](BUILD_MATCHING.md),
and the [local artifact notes](ARTIFACTS.md). Before changing reconstruction
source, check the worktree, target, and current ledger:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Run VC8 builds serially with `nice -n 10`. Compare only affected units and
accepted consumers, including all owned relocations, switch data, and EH.
Use the pinned raw PE when there is no freshly attested analyzer session.
Commit verified checkpoints as `gpt-6.2-sol: <summary>`.

## Largest open function: Scenario interpreter

`CScenarioData::update` (`0x00458440`) is still a diagnostic candidate in
[`ScenarioCommandUpdate.cpp`](../src/battle/ScenarioCommandUpdate.cpp), not a
selected implementation. The current COFF build has the native 6,121-byte
body and 6,216-byte payload, with 1,208 differences, 21 of 23 switch destinations
and eight of nine unwind receivers matching. Cases 4 (288 bytes) and 12
(130 bytes) match, as do both slot-query helpers in their own unit.

```sh
nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/sol-scnext-envelope.py build/match-units/ExactFirst_ScenarioCommandUpdate.obj
```

The callable comparison is expected to fail. The second command checks the
switch data and cleanup receivers as well. `sol370-current-envelope.json`
records the first difference at `0x00458662`, the saved deque head. Start
with the separate four-byte deficit in the second pop: its checked read
matches, but the compiler shares a zero register across the two stores.
Forcing the real pop and SDK `front()` inline did not change that span.
The ordered-marker control gives a 1,094-byte common prefix but moves all
switch destinations. Keep the newly recovered call context: binding the
signed slot byte and leaving the character getter external closes case 12
without changing any other bytes. `sol427-full-proof.json` records the
complete payload and all EH records. See the
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md).

## Closest large closure: bitmap texture loader

`TextureFileLoading::load` (`0x00409080`) has 175 differences in the selected
1,107-byte body versus 1,106 native. The guarded mip load, both format
creation arms and all 112 cleanup bytes match. The private `__stdcall`
parameter order in the retained `s-opwh+mips-do` trial reduces that to 169.
In the selected unit, the 99-byte Title caller and the 696-byte DDS child
still match. The guard at `0x00409425` is the
only remaining instruction-shape difference in that trial. Clearing EDI
first and comparing against it instead of an immediate zero would remove
the one-byte shift. A nested branch gives the index to EBX and merges
the format arms too early. This trial is not selected. Before moving it
into the unit, preserve the exact DDS child comparison at `0x004094E0`.
See the [bitmap note](BITMAP_TEXTURE_LOADING_2026_10_30.md#private-loader-and-mip-loop-trial).

## Other open work

- **Design loader `0x0040B000`:** 1,292 differences in 2,696 bytes. Preserve
  the complete cleanup EH and exact 116-byte sprite prefix. The candidate
  spills a handle address at `0x0040B4CB`; the native code keeps the index
  for a late vector-base reload. Grouping number fields only made the
  signature share another stack slot instead of reaching `ESP+0xAC`.
  [Details](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0`:** 516 differences in 1,744 bytes. A native-size
  frame alone did not restore allocator argument cleanup or the deque homes.
  The linked parser receives the cursor in EDX instead of the font.
  [Frame note](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md).
- **Bitmap upload `0x0041AE60`:** 467 differences in the native 954-byte
  callable / 1,041-byte envelope. Raw 24/32-bit matches all 89 bytes; raw
  16-bit differs only in three row-index operands. The first mismatch at
  `0x0041AE7B` branches to the raw dispatch one byte early. Both selector
  maps and six of eight destinations match.
  [Details](BITMAP_TEXTURE_LOADING_2026_10_30.md#share-the-dword-row-stride-between-the-raw-formats).
- **Application worker `0x004081E0`:** 680 differences in 783 bytes versus
  771 native. The worker record restores the EBP base and catch receiver.
  The frame is still four bytes short at `0x004081F3`; the first two cdecl
  cleanups merge. [Details](APPLICATION_CONTROL_WORKER_2026_10_16.md).
- **CTile render `0x004099F0`:** six x87 stack displacement differences in
  756 bytes. The scalar trial has the native instruction schedule and one
  shared rounding slot, but reserves 8 bytes instead of 12; all 52 changed
  ESP displacements are four bytes lower. Keep the selected body while
  tracing stack packing. [Details](CTILE_REAL_OWNER_2026_11_02.md#scalar-rounding-isolates-the-frame-size).
- **CSV parser `0x0040F200`:** `std::string::clear()` restores the checked
  helper boundary and reduces the selected body to 589 bytes versus 575
  native. The EDI receiver and switch destinations remain open. The row
  provider control recovers the no-pop return and both funclets.
  [Details](CSV_FILE_LOADING_2026_10_29.md#string-clear-restores-the-parsers-frame).

BGM start and update no longer need a separate scratch graph for verification.
`exact-first-bgm-loading-worker` checks start and its Ogg/SFL chain;
`exact-first-bgm-playback-worker` checks update, stop, and volume. See the
[BGM note](BGM_PLAYBACK_WORKER_2026_10_31.md) for why the scoped VC8 settings
are different in the two links.
