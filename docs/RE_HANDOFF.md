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

`TextureFileLoading::load` (`0x00409080`) has 89 differences at the native
1,106-byte extent. Pair the output cell and level index, in that order, to
keep the native guard and cleanup address. The candidate scales the level
inside the loop; the target advances ESI from `format_04`. The private
`__stdcall` trial removes six parameter-spill differences and first diverges
at `0x0040942D`. The destructor argument still uses ECX instead of EAX.
All 112 EH bytes, the 99-byte Title caller and the 696-byte DDS child match.
See the [bitmap note](BITMAP_TEXTURE_LOADING_2026_10_30.md#restore-the-loaders-native-extent).

## Other open work

- **Design loader `0x0040B000`:** 1,292 differences in 2,696 bytes. Preserve
  the complete cleanup EH and exact 116-byte sprite prefix. The candidate
  spills a handle address at `0x0040B4CB`; the native code keeps the index
  for a late vector-base reload. Grouping number fields only made the
  signature share another stack slot instead of reaching `ESP+0xAC`.
  [Details](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0`:** 516 differences in the 1,744-byte COFF body.
  LTCG restores the four early deque stores and separate `new[]` cleanup,
  but keeps the buffer in EBX and passes the cursor in EDX instead of the
  font. An explicit private `__fastcall` does not change that allocation.
  [Frame note](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md).
- **Bitmap upload `0x0041AE60`:** 98 differences in the native 954-byte
  callable / 1,041-byte envelope. The index-first row and pixel updates
  restore the indexed RLE extent and the last displaced switch entry. Both
  selector maps, all eight destinations and both direct-color raw arms
  match. The remaining differences are in register allocation and stack
  homes across the RLE and indexed raw arms.
  [Details](BITMAP_TEXTURE_LOADING_2026_10_30.md#restore-the-indexed-rle-extent-and-switch-destinations).
- **Application worker `0x004081E0`:** the COFF body remains at 680
  differences. The real-provider link emits 767 of 771 bytes and recovers
  the complete catch and continuation four bytes early. The frame, merged
  FP cleanups and loop-entry code remain open.
  [Details](APPLICATION_CONTROL_WORKER_2026_10_16.md).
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
