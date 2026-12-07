# TH10.5 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Generated progress](PROGRESS.md) covers confirmed authored code; unresolved
origins and boundaries are tracked separately. `implemented.csv` records
source selection, and `matches.csv` records accepted exact bodies. A probe
that still differs does not add exact credit.

## Resume

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
For reconstruction, start from the worktree and current ledgers:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Run VC8 jobs serially with `timeout` and `nice -n 19`. Replay only the edited
unit and affected accepted consumers, including relocations, owned dispatch
and EH. Run `python3 scripts/ci.py` before committing source or ledger changes;
use `gpt-6.2-sol: <summary>`. Use pinned raw PE bytes unless the analyzer
session has passed the mapped-byte checks. [Local artifact notes](ARTIFACTS.md)
explain what can be rebuilt if an old trial object is missing.

## Start with `CScenarioData::update` at `0x00458440`

[`src/battle/ScenarioCommandUpdate.cpp`](../src/battle/ScenarioCommandUpdate.cpp)
contains the largest nonexact authored function. The selected COFF probe
emits 6,121 callable / 6,216 payload bytes: **9 differences**, all 23 switch
destinations and all 250 EH bytes match. Keep the checked upper-address sum
for the retreating suffix endpoint, the SDK `end()` for the unchanged bound,
and the `@` test before the `\` test.
The slot activity query and character lookup remain outlined.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

A mismatch is expected. This workspace also has the local envelope and
ordered-call checks:

```sh
scripts/repo-python build/scenario-command-work/sol-scnext-envelope.py build/match-units/ExactFirst_ScenarioCommandUpdate.obj
scripts/repo-python build/scenario-command-work/sol-scenario-coverage.py
```

- At `0x00458A57`, put the zero-count branch before the capacity load
  without losing the native EDX/ECX assignment or `ADD EAX,-1`. The
  two-field deque snapshot and staged queued word recover those operations
  and the exit scan together.
- The remaining four bytes are in the continuation suffix's two upper-bound
  sums. Keeping the post-pop count separate restores the wait suffix without
  changing the result-pop instructions. A shared raw-pointer helper fixes
  the continuation's second sum but loses the two wait operands.

See the [Scenario notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md) and
`build/scenario-next/result-remaining-coverage.json` for the complete replay.

## Other high-priority functions

| Root | Current evidence and useful next step |
| --- | --- |
| [`CDesignBase::load` `0x0040B000`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#let-ltcg-see-the-rectangle-fill-without-changing-its-abi) | Selected: 88 differences in 2,696 bytes. All seven switch words and 120 EH bytes match. The three paths and signature occupy their native homes. Keep the public cdecl fill visible to LTCG. The number arm needs different stack groups before sorting: native shares converted spacing with the other arms' list entry, and columns with the number list receiver. Then track the three sort ties: tag/ID/list entry, map arguments plus seed, and map return buffers. The caller already materializes the gauge's slot address before C2 register allocation. Splitting the check from the indexed fetch recovers the fetch but moves case 6. Keep the 39-byte gauge call setup as the baseline. |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#capture-the-ruby-byte-count-before-choosing-its-storage) | The COFF parser in `exact-first-text-font-renderer` emits 1,744 bytes with 208 differences. Keep the two-field surface row and the renderer's lead-byte split in the Ruby scan. Keep the parser-local destructor declaration. Same-input CIL adds four bytes in `MdmFixFrameAlignment` for scalar Ruby locals, restoring the shared `ESP+0x18` slot, `0x31C` frame and early `new[]` cleanup. Calling through a typed fastcall pointer restores the exact renderer and native argument registers, but loses inherited alignment and makes the parser realign ESP. Keep the COFF provider until the CIL form preserves both. The related [accent rasterizer `0x00411DF0`](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md#recover-the-gdi-prefix-and-pixel-stores) is down to 68 differences in 417 bytes, with both clipping checks exact. |
| [Winsock receive chain](NETWORK_WINSOCK_RECEIVE_2026_10_16.md#exact-receive-loop-pass-the-endpoint-list-view-by-value) | Receive loop `0x0041D7C0` is exact: 1,424 callable bytes, 14 switch destinations and 158 EH bytes. The separate endpoint-list body `0x00415C10` is 443 linked bytes vs. 315 native; its caller ABI is now fixed. The [request `0x00415560`](NETWORK_UDP_REQUEST_2026_10_16.md#initialize-the-redirect-offset-before-binding-the-write-cursor) emits all 1,355 COFF bytes with 68 differences; the redirect preheader now matches. The typed fastcall handler in case 5 preserves the exact caller while capturing the acceptance send size early. All 38 call sites are in place. Recover the `0x468` frame, stack homes and callback schedule. The [connection worker `0x00415D60`](NETWORK_UDP_CONNECTION_2026_10_16.md#give-each-handshake-packet-its-own-aligned-storage) emits 1,009 bytes with 75 differences. Separate aligned packet owners restore the native payload homes and keep the scalar homes. Keep the worker's separate COFF TU so the request probe retains its codegen. Recover the last four frame bytes, the copy-path WORD reload and the initial vector check's schedule. Its [start helper `0x00415340`](NETWORK_UDP_CONNECTION_2026_10_16.md#align-the-connection-handoff-on-the-stack) now matches its 79 EH bytes and emits all 542 body bytes with 272 differences. |
| [Bitmap uploader `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md#read-the-indexed-run-length-as-a-byte-field) | 65 differences in 954 callable / 1,041 payload bytes. The typed byte loads recover the indexed RLE registers, leaving four instruction-order bytes in that arm. Both switch tables and the direct-color raw arms match. A typed WORD row plus a DWORD pixel offset recovers the DWORD instruction order but moves both row counters into the incoming bits slot. Reproduce the native stack groups before selecting either loop. The indexed-raw cursor split changes registers, not stack packing. The exact loader at `0x00409080` proves the private ABI. |

Design, bitmap, the package opener, and accepted CSV peers share
`exact-first-csv-file-loading`. Build it once, then compare the address of
interest:

```sh
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

Replay accepted peers before selecting a shared source change. The CSV deque
origin checker now validates the current linked graph: the six typed helpers
and both accepted roots replay exact. The [range-insert parent `0x00410600`](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#complete-range-insert-parent-2026-12-02)
is compiler-generated, not another authored root. For shared font changes,
check the renderer, glyph/markup, color and text-texture units in the font notes.

Other useful leads: [application worker FP cleanup](APPLICATION_CONTROL_WORKER_2026_10_16.md#the-two-startup-cleanups-merge-in-late-stack-optimization),
[scene commit ESI saves](APPLICATION_SCENE_LIFECYCLE_2026_10_16.md#keep-the-native-outlined-list-insertion),
[shared bootstrap owner and its private helpers](APPLICATION_BOOTSTRAP_2026_10_16.md),
[system-effect pool slot versus object lifetime](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md),
and [archive registration](PACKAGE_INDEX_UPDATE_2026_10_19.md).

The [Fighter and two shared Animation renderers](ANIMATION_RENDER_EDI_X87_SCHEDULING_2026_10_02.md)
are exact. Keep the const float references to the signed frame pivots; plain
float locals move the EDI save across the first `FILD`.

[CTile::render](CTILE_REAL_OWNER_2026_11_02.md#exact-renderer-with-native-caller-and-angle-lookups)
`0x004099F0` is already exact in `gpt-web-design-number-render`. Keep the integer
caller and quantized angle lookups in COFF when touching this link. The former
standalone tile unit and earlier frame diagnostics are not the accepted build.
