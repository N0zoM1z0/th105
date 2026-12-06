# TH10.5 reconstruction handoff

The target is the original Japanese TH10.5 v1.06a `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Use [generated progress](PROGRESS.md) for totals: `implemented.csv` records
selected source, and `matches.csv` records accepted exact bodies. Local spans,
rebased diagnostics and compiler-owned helpers do not add authored credit.

## Resume from the ledgers

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
From the repository root, before starting reconstruction:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Check `uptime` and `free -m` before native builds. Run VC8 jobs serially with a
bounded timeout and `nice -n 19`. Use hash-verified raw PE bytes if no analyzer
session has passed the mapped-byte checks. Compare the complete affected scope
and accepted consumers, including owned relocations, dispatch data and EH.
Run `python3 scripts/ci.py` for source or ledger checkpoints; commit as
`gpt-6.2-sol: <summary>`. See [local artifact notes](ARTIFACTS.md) for private
inputs and regenerable outputs. Files under `build/` are not shipped by Git.

## Start here: Scenario interpreter `0x00458440`

[`CScenarioData::update`](../src/battle/ScenarioCommandUpdate.cpp) is the
largest nonexact authored root. Its source is selected after review of all 23
commands and the pre-dispatch paths. The ordinary COFF diagnostic emits 6,121
callable / 6,216 payload bytes with 1,200 differences, 21 of 23 switch
destinations matching, and 249 of 250 EH bytes matching. The first difference
is the saved deque-head slot at `0x00458662`. Cases 4 and 12 and the 102-byte
slot setup match locally.
Keep the activity provider outlined and character lookup external.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

A mismatch is expected. In this workspace, the optional
`build/scenario-command-work/sol-scnext-envelope.py` takes
`build/match-units/ExactFirst_ScenarioCommandUpdate.obj` and reports the
23 destinations and unwind receivers. `sol-scenario-source-coverage.json` in
the same directory records the full payload and EH replay, plus the ordered
call comparison by command region.

- **Second deque pop:** the selected SDK pop is four bytes short. Testing
  `count >= 1u` instead recovers both immediate clears but changes the entry
  test to `CMP EAX,1; JB`. Testing the old count at the exit retains the
  native entry test and both clears, but takes 103 bytes: it compares the old
  count rather than reusing the decrement flags. Leave the pop selected;
  the next distinct lead is the checked suffix iterator in case 1.
- **Case 1 → case 2:** ordered suffix scans recover case 2's string and cleanup
  homes without adding case-2 copies. Copying a separately bound `end()` before
  advancing removes eight bytes per arm. The remaining four-byte bounds-check
  difference and three-byte iterator materialization difference per arm still
  move case 2 by 14 bytes. Case 2 matches 132 bytes only after rebasing three
  calls; all 250 EH bytes match in that control. Do not select it as-is.

The real-provider LTCG link still changes the stack homes and does not close
the second pop. Stay on COFF. The three SDK assign/append providers are already
verified in `vc8-scenario-string-operations-origin`. See the
[interpreter notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md#current-provider-link).

## Other difficult roots

- **Design loader `0x0040B000`:** 1,277 differences in the 2,696-byte payload.
  Grouping the number arguments restores their coordinate home in all four
  arms. Early sprite-handle copying fixes eight texture-loop displacements but
  shifts dispatch and the list tail. A direct `kind - 2` gauge argument
  recovers the bounds-check setup to two rebased stack displacements in 151
  bytes, but shifts the number arm. Use that control for the gauge argument
  schedule after `0x0040B704`; preserve the 116-byte sprite prefix and EH in
  the selected loader. [Design notes](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#the-gauges-late-handle-load-and-the-shared-list-tail).
- **Font markup `0x00411FA0`:** the native-ABI COFF parser inside
  `exact-first-text-font-renderer` emits the full 1,744 bytes with 529
  differences. Keep the named allocation endpoint in the native parser: it
  aligns the first tokenizer call and its loop. Preserve the six checked
  character calls, their 33-byte callee, the 326-byte renderer and the 45-byte
  Ruby setter. Work on early `new[]` argument cleanup and the
  `0x318` versus `0x31C` frame. The isolated parser's SDK `_Growmap`
  differs by 35 bytes; the same target now matches 341/341 in
  `exact-first-csv-file-loading`, with the allocator in COFF and the growth
  routine in CIL. Keep the native parser boundary. For shared changes, replay
  the renderer unit, `gpt-web-text-font-render`,
  `gpt-web-text-font-color-linked` and `gpt-web-text-texture-runtime`.
  [Parser notes](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#restore-the-native-checked-character-entry).
- **Winsock receive loop `0x0041D7C0`:** the `exact-first-network-rejection`
  link emits 1,449 callable / 1,508 payload bytes versus 1,424 / 1,480 native.
  The 1,284 differences come from a bounded replay; the formal root comparison
  rejects the guard order. Keep the exact accept/reject helpers and 14-byte
  thread entry. [Receive notes](NETWORK_WINSOCK_RECEIVE_2026_10_16.md#recover-both-reads-of-the-forward-port).
  The [request](NETWORK_UDP_REQUEST_2026_10_16.md) `0x00415560` still needs the
  adjacent redirect vector checks; the [connection worker](NETWORK_UDP_CONNECTION_2026_10_16.md)
  `0x00415D60` still needs the native buffer and count homes. Both have COFF
  probes in `cross-v106a-network-winsock-receive-thread`.
- **Bitmap upload `0x0041AE60`:** the exact bitmap loader now witnesses the
  private uploader at `0x0040946D`. The 954 callable / 1,041 payload bytes
  still have 91 differences. Both selector maps, all eight destinations and
  both direct-color raw arms match. Indexed raw still needs the native
  ESI-to-EDI destination handoff; investigate RLE stack homes separately.
  [Bitmap notes](BITMAP_TEXTURE_LOADING_2026_10_30.md#recover-the-uploader-as-a-private-call).
- **[Application worker](APPLICATION_CONTROL_WORKER_2026_10_16.md) `0x004081E0`:**
  now uses the real application and thread owners. The linked 771-byte body
  still has 577 differences; catch, continuation and EH match. First difference
  at `0x00408237`: VC8 merges the FP call cleanups. Listener removal `0x00419400` now matches all 193 bytes with
  the stack-passed erase receiver. The separate 96-byte erase provider at
  `0x00414DE0` is still open.
- **[Fighter render transform](FIGHTER_RENDER_2026_10_29.md) `0x0045E6E0`:**
  calls the real history owner now; the 570-byte comparison still differs
  only in the first `FILD` / `PUSH EDI` order. The two Animation render roots
  have the same ordering difference.
- **[Audio bootstrap](APPLICATION_BOOTSTRAP_2026_10_16.md#abi-accepted-result-and-remaining-unknowns)
  `0x00418670`:** 587/583, first difference after 452 bytes. The extra
  result store is a consequence of grouping a value with the escaped caps
  buffer; putting the DirectSound receiver there moves the store instead of
  removing it. Keep the `0x8C` frame, `dwSize=96` and listener `Release`.
- **[Archive registration](PACKAGE_INDEX_UPDATE_2026_10_19.md#compiler-controls-and-exactness-limits)
  `0x0041BCF0`:** the SDK decrement is exact, but the enclosing insert elides
  its hidden result (`RET 8` vs. `RET 12`). The speed control still has the
  wrong frame, cleanup and returns. The [opener](PACKAGE_FILE_ENTRY_2026_10_19.md#the-private-map-lookup-matches)
  `0x0041BFA0` is 353/356 with 59 differences; focus on the output-address
  reload before the seek. Keep the exact archive loader in
  `gpt-web-package-archive-store`.
- **[Wave readers](WAVE_RESOURCE_DISPATCH_2026_10_31.md#verification-and-remaining-reader-work):**
  RIFF `0x00419690` is 460/459; its selected unwind action is exact. The
  459-byte control recovers all EH but displaces the EBX load and regresses the
  151-byte dispatcher. CV3 `0x00419590` is 248/247 and still lacks the native
  reader-owner reuse of the incoming output slot.
- **[CTile render](CTILE_REAL_OWNER_2026_11_02.md#private-ltcg-separates-the-frame-from-the-receiver-register)
  `0x004099F0`:** six stack displacements differ in the selected 756-byte COFF
  body. Private strict LTCG with scalar rounding leaves only EAX instead of ECX
  at entry, but changes the integer caller. The exact `CFileList::render_item`
  caller preserves ECX. Putting either quantized angle lookup in COFF removes
  the aligned EBP frame; with both in COFF the tile returns to the same six
  differences as standalone. Keep the standalone unit.

Design, bitmap, the package opener and exact CSV loader/parser share
`exact-first-csv-file-loading`. Rebuild that link once, then use
`scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json`
(or the relevant address) to isolate a diagnostic. Replay the accepted peers
before selecting a shared source change.
