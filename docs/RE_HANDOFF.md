# TH10.5 reconstruction handoff

Reconstruct only the original Japanese TH10.5 v1.06a executable,
`resources/th105.exe`, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Generated progress](PROGRESS.md) comes from the ledgers: `implemented.csv`
records selected source; `matches.csv` records exact authored bodies. A
locally matching span or a rebased diagnostic is not an exact entry.

Read [AGENTS.md](../AGENTS.md), the [matching contract](BUILD_MATCHING.md),
and [local artifact notes](ARTIFACTS.md). Before changing reconstruction source:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Check `uptime` and `free -m` before native builds. Run VC8 jobs one at a time,
with a timeout and low priority; defer them under memory or swap pressure.
Use pinned raw PE bytes when no analyzer session has passed the target and
mapped-byte checks. Compare the affected units and accepted consumers, including
owned relocations, switch data and EH. Before committing source or ledger
changes, run `python3 scripts/ci.py`. Commit verified checkpoints as
`gpt-6.2-sol: <summary>`.

## Start here: Scenario interpreter `0x00458440`

`CScenarioData::update` is the largest open authored function. It is a
[diagnostic candidate](../src/battle/ScenarioCommandUpdate.cpp), not a selected
implementation. COFF emits the native 6,121-byte callable and 6,216-byte
payload, with 1,200 differences, 21 of 23 switch destinations, and 249 of 250 EH
bytes matching. Cases 4 and 12 and the 102-byte local slot-setup arm match
completely, as do the two slot-query helpers in their own unit. Leave the slot
activity provider outlined and the character lookup external.

```sh
nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/sol-scnext-envelope.py build/match-units/ExactFirst_ScenarioCommandUpdate.obj
```

The first command is expected to report a mismatch; the second diagnoses the
switch and unwind receivers.
`build/scenario-command-work/sol-next-signed-slot-proof.json` records the
complete payload and EH replay. The first difference at `0x00458662`
is the saved deque head. Focus on the separate four-byte deficit in the second
pop: the checked read matches, but VC8 shares a zero register for two native
immediate stores. An unsigned `count >= 1u` control recovers both stores and
44 consecutive mutation bytes one byte late, but its `CMP EAX,1; JB` is not
the native `TEST EAX,EAX; JE`. Keep the SDK pop pending a change that recovers
both the guard and the stores. In a separate suffix-order control, case 2
matches all 132 bytes after rebasing its three calls, and the entire 250-byte
EH region matches. Copying a separately bound `end()` into the iterator
before advancing it removes eight excess bytes per suffix arm. The control
still moves case 2 by 14 bytes and disrupts the switch layout. Its string
homes come from case 1's iterator lifetimes, not extra case-2 copies. The three SDK assignment/append
providers now have complete exact comparisons in
`vc8-scenario-string-operations-origin`.

The current-provider LTCG link now succeeds. It uses the real quantized angle
lookups, the exact reset-slot body, and the current SDK string equality
provider. LTCG outlines both render-list insertions; forcing `push_back`
inline exposes a 6,264-byte payload but leaves the same four-byte deficit in
the second pop and changes the frame's stack homes. Continue with COFF.
[Interpreter notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md#current-provider-link).

## Other open roots and the next useful comparison

- **Design loader `0x0040B000`:** 1,277 differences in the 2,696-byte payload.
  The number argument record restores the coordinate home in all four arms.
  Copying the sprite handle earlier also restores eight texture-loop index
  displacements and keeps cleanup exact, but moves the dispatch and shared tail.
  Preserve the 116-byte sprite prefix; at `0x0040B4CB`, the native code keeps
  the index for a late vector-base reload rather than saving the slot address.
  [Design notes](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0`:** the native-ABI graph now emits 1,735 of
  1,744 bytes with 901 differences. The outlined ruby surface setter is
  45/45, and all 63 parser calls reach their native targets in order.
  The parser now owns the SDK `_Growmap` instantiation and calls the real
  cdecl allocator; growth's three register saves still differ. The frame
  and tokenizer spill layout remain open. **Renderer `0x00412670`
  remains exact (326/326)**. After shared render changes, replay
  `exact-first-text-font-renderer`, `gpt-web-text-font-render`,
  `gpt-web-text-font-color-linked` and `gpt-web-text-texture-runtime`.
  [Parser notes](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#restore-the-ruby-surface-call-in-the-native-parser).
- **Winsock receive loop `0x0041D7C0`:** 1,449 callable bytes versus 1,424 native.
  The forward-port reads now match their native widths; the frame and physical
  switch layout remain open. [Receive notes](NETWORK_WINSOCK_RECEIVE_2026_10_16.md#recover-both-reads-of-the-forward-port).
- **Winsock request `0x00415560`:** both unsigned report tests now match in
  COFF. The body has 889 differences and is 90 bytes short. The redirect arm
  needs two adjacent vector bounds checks before its endpoint copy; the
  original reply storage is still unknown. The 1,024-byte control did not
  restore the frame. [Request notes](NETWORK_UDP_REQUEST_2026_10_16.md).
- **Bitmap upload `0x0041AE60`:** 91 differences in 954 callable / 1,041 payload
  bytes. Both selector maps, all eight destinations and the two direct-color
  raw arms match. The indexed raw height test now matches; the destination
  and source still need EDI and ESI, respectively. Its caller `0x00409080` is
  exact at 1,106 bytes plus 112 cleanup EH bytes. Recheck that caller when
  changing upload source.
  [Bitmap notes](BITMAP_TEXTURE_LOADING_2026_10_30.md).
- **Application worker `0x004081E0`:** the real-provider link emits 771/771
  bytes with 577 differences. The frame, catch, continuation and all EH now
  match at native addresses. The linked prefix ends at the missing cdecl
  cleanup at `0x00408237`; work on the two FP calls and the normal loop.
  Its listener-removal dependency `0x00419400` now has the native 193-byte
  layout with 16 differences, mostly the EBX/EDI roles around SDK erase.
  [Worker notes](APPLICATION_CONTROL_WORKER_2026_10_16.md).
- **Audio initialization `0x00418670`:** the private call, `0x8C` frame and
  first 452 bytes match. The selected body is four bytes long because VC8
  stores the listener query result before branching. The success call is
  `Release`, not `AddRef`. [Bootstrap notes](APPLICATION_BOOTSTRAP_2026_10_16.md#abi-accepted-result-and-remaining-unknowns).
- **CTile render `0x004099F0`:** six x87 stack displacement differences in
  the selected 756-byte COFF body. The scalar trial shares the correct round-trip
  slot but reserves eight rather than twelve bytes. The real strict LTCG context
  emits an aligned EBP frame instead. [Tile notes](CTILE_REAL_OWNER_2026_11_02.md#scalar-rounding-isolates-the-frame-size).
**Completed:** `CsvReader_parse` at `0x0040F200` now matches all 575 callable
bytes, its compact switch data, and cleanup EH. The exact loader still witnesses
its ECX text/EDI owner entry. [CSV notes](CSV_FILE_LOADING_2026_10_29.md#csvreaderparse-exact-at-0x0040f200).

**Completed:** `load_package_archive_impl` at `0x0041BA70` matches all 629
bytes plus 101 cleanup EH bytes in `gpt-web-package-archive-store`. The
nine-byte wrapper and both store lifecycle methods also match.
[Archive notes](PACKAGE_ARCHIVE_LOADER_CONTEXT_2026_10_19.md#match-the-complete-archive-loader).
Registration at `0x0041BCF0` remains nonexact. The speed `/Ob1` control
keeps the inlined first copy, both filename tests, and the exact constructor,
const-key conversion and lookup bodies. The SDK iterator decrement now also
matches 119/119 through the real insertion path. The enclosing `insert` still
elides its hidden result (`RET 8` instead of `RET 12`); the registration
control still uses the wrong frame and cleanup calls and emits four returns.
[Registration notes](PACKAGE_INDEX_UPDATE_2026_10_19.md#compiler-controls-and-exactness-limits).
The package opener now emits 353 of 356 bytes with 59 differences; its map
lookup stays exact. Focus on the output pointer reloaded at the seek.
[Opener notes](PACKAGE_FILE_ENTRY_2026_10_19.md#the-private-map-lookup-matches).

**Completed:** wave dispatch `0x00408ED0` matches all 151 bytes. Its call at
`0x00408F49` now witnesses the native RIFF size output in ECX and three stack
arguments. RIFF `0x00419690` remains nonexact: a separate diagnostic link
recovers the 459-byte extent and complete EH. It still displaces one EBX load
and reschedules the dispatcher. Preserving the public destructor in the
selected link restores the RIFF unwind action without changing its caller.
CV3 `0x00419590` still emits 248 of 247 bytes.
[Wave notes](WAVE_RESOURCE_DISPATCH_2026_10_31.md#verification-and-remaining-reader-work).

Design, bitmap and CSV share `exact-first-csv-file-loading`. Rebuild that
unit once for a change in the aggregate. The linked comparison for upload
now includes both selector maps, both jump tables and all six return paths;
select `--address 0x0041AE60` to inspect the full nonexact result.
