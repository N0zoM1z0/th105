# TH10.5 reconstruction handoff

Reconstruct only the original Japanese TH10.5 v1.06a executable
(`resources/th105.exe`, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
[Generated progress](PROGRESS.md) is the current count. The origin ledger
separates authored code from compiler output; `implemented.csv` records
selected source and `matches.csv` records exact authored bodies.

## Resume with the Scenario interpreter

`CScenarioData::update` at `0x00458440` is the largest known unmatched authored
function. Its [source](../src/battle/ScenarioCommandUpdate.cpp) is a diagnostic
candidate, not a selected implementation. It has the native 6,121-byte body
and 6,216-byte payload, with 1,230 differences. Twenty-one of 23 switch
destinations and eight of nine cleanup receiver encodings agree.

Start at `0x00458662`, the first different saved deque-head displacement.
The prefix control moves both SDK offset spills from the `@` search result's
home to the Stand width's home without changing the deque source. Both
locked operations already use the SDK's checked iterator and
`pop_front()`. The second pop matches the cursor checks but its mutation is
four bytes short. In the compiler trace, its outer empty test and both zero
stores share one split live range. The first pop separates its final store
before `Spill` substitutes immediate zero. Use that difference to guide
control-flow trials instead of trying more deque receiver aliases. Cases 1
and 2 are displaced; preserve the 77-byte append/search span and the matched
font and packed-color commands. See the
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) and
`build/scenario-command-work/sol322-context-envelope.json` for the current
comparison. The probe exposes the actual slot-query bodies without inlining
them. Both 11-byte providers and the complete 288-byte case 4 now match.

```sh
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

A mismatch is expected. The command compares the callable body; the local
`build/scenario-command-work/sol-scnext-envelope.py` also reports the switch
destinations and cleanup receivers from the generated COFF object. The roster,
character-wave, slot activation and stage/music edges use their actual
providers. The reset and system-command virtual slots are attested across all
15 Fighter vtables; the shared command handler matches its full 791-byte
switch envelope. The outlined peek and pop now use the exact SDK deque
provider. Neither change altered the interpreter payload. Use the COFF build
for lifetime trials; the optional paired link uses
`build/scenario-command-work/sol-link-trial.py` and the preserved
[local inputs](ARTIFACTS.md).

## Other large open functions

- **Design loader `0x0040B000`:** 1,292 differences in a 2,696-byte payload.
  The first is the saved receiver at `0x0040B04A`. Checking the handle slot
  before the pivots recovers all 116 bytes at `0x0040B437`. The remaining
  handle-address spill starts at `0x0040B4CB`; pre-dispatch differs at two
  kind-byte displacements. Keep the shared list tail, back-edge and both
  cleanup homes. The handle-vector insert `0x0040C8F0` matches; the map's inner
  `_Insert` `0x0040C3D0` has exact EH but different rotation inlining. See the
  [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0`:** 516 differences in 1,744 bytes. The standalone
  COFF candidate has the target argument roles but a frame four bytes short.
  The linked parser passes the cursor in EDX instead of the font. Its six
  checked-character calls reach the exact SDK `at` body at
  `0x00412920`; its original ownership is still in review. The exact
  `std::string` C-string equality overload `0x00412A20` is compiler-owned;
  both profile-menu callers now use it directly. Renderer `0x00412670`
  retains native extent with 80 differences. See the
  [frame note](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md),
  [SDK provider note](TEXT_FONT_MARKUP_CHECKED_2026_10_21.md), and
  [renderer note](TEXT_FONT_PACKED_INPUT_2026_10_22.md).
- **Bitmap texture load `0x00409080`:** 185 differences at 1,107 bytes versus
  native 1,106. Both format arms now match through the creation and lock
  calls (`0x004093A4..0x00409423`). The 89-byte upload loop matches one byte
  late after rebasing its upload call. Next isolate the DDS spills at
  `0x004090CD`, the mip cursor LEA around the load guard, and the upload-index
  clear that the target emits before comparing the level count. All 112 EH
  bytes still match. Upload `0x0041AE60` has 600
  differences in the native 1,041-byte envelope. The indexed row guard now
  puts the destination load after the height branch; both selector maps
  still match. The next mismatch to isolate is the entry allocation of the
  destination to EDI instead of ESI. See the
  [bitmap note](BITMAP_TEXTURE_LOADING_2026_10_30.md).
- **Application control worker `0x004081E0`:** 761 bytes versus native 771.
  Two pacing calls now match the native count. The biased EBP frame, merged
  cdecl cleanup and GS handler still differ. See the
  [worker note](APPLICATION_CONTROL_WORKER_2026_10_16.md).
- **CTile renderer `0x004099F0`:** six differences in 756 bytes, all in the
  scratch displacements for top, right and top V. Reusing the corner samples
  gives the native frame and matches the complete suffix from `0x00409AC6`.
  Keep the live left sample through the top calculation. See the
  [renderer note](CTILE_REAL_OWNER_2026_11_02.md).

[BGM stream update `0x00402C10`](BGM_PLAYBACK_WORKER_2026_10_31.md#updates-aligned-frame)
matches all 943 bytes through the playback worker's private EDI call.
[Stream start `0x00402A00`](BGM_PLAYBACK_WORKER_2026_10_31.md#start-in-the-loading-worker-link)
matches all 358 bytes in the loading-worker link. Local optimization of
service `play` makes `start` align its own stack; the real calls from
`start` through Ogg open and SFL loading still match, including SFL's cleanup EH.

[Audio scheduler lifecycle](AUDIO_SCHEDULER_INITIALIZATION_2026_11_09.md)
now matches the global constructor (`0x00418F00`, 249 bytes plus 98 EH),
destructor (`0x00419000`, 241 bytes), and thread (`0x00419100`, 591 bytes)
in one image. Separate real SDK list teardown and thread-wait definitions
keep the destructor's native call edges.

[GameConfig save `0x00427390`](GAME_CONFIG_SAVE_SOURCE_2026_11_01.md) now
matches its 877-byte body and 79-byte EH envelope. Sharing the serialized
length between both loops restores the last checked-deque operand order.
[Score load `0x0042F6F0`](SCORE_LOAD_2026_10_26.md) also matches: direct count
reads and map `value_type` construction restore the SDK vector-clear ordering.
[BG02 `0x00467F90`](VC8_SOURCE_SHAPE_PATTERNS.md)
now matches all 924 body bytes and 120 EH bytes. Copy the handle object after
both checked vector lookups, then pass its `.value` to the sprite setter.
[CMenuBattle `0x00440B50`](BATTLE_MENU_CONSTRUCTOR_2026_10_29.md) matches
800 body bytes and 117 EH bytes when VC8 sees the real object binder. The same
context choice matches the entire [combo design loader `0x0046A8C0`](INFO_COMBO_LOAD_2026_10_28.md)
without changing its four adapter bindings. [CGage render `0x0041B3F0`](GAGE_RENDER_CONTEXT_2026_10_21.md)
matches all 1,010 bytes: reusing the mode 0 edge coordinate changes VC8's
operand ranking for the last mode 1 multiply.

To rank the remaining authored functions by size, run
`scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size`.
For a completed large root, see [Reimu `0x00496540`](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md#complete-match-801-and-811-share-a-retire-tail)
and the [giant-root playbook](GIANT_ACTION_ROOT_PLAYBOOK.md): the comparison
includes all 22 jump tables and the owned remote code.

## Before editing source

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
Check the worktree and current target with:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

Keep VC8 trials serial and use `nice -n 10`. Replay only the affected units and
accepted consumers; compare complete owned code, relocations, switch data and
applicable EH before giving exact credit. Preserve both Wine prefixes, analyzer
projects and detached worktrees. Commit verified checkpoints as
`gpt-6.2-sol: <summary>`.
