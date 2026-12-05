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
immediate stores. Inlining the real pop and SDK `front()` did not change it.
Case 2's outgoing string homes also affect its size and one unwind receiver;
explicit copies did not move them. Preserve the later dispatch destinations.

The current-provider LTCG link now succeeds. It uses the real quantized angle
lookups, the exact reset-slot body, and the current SDK string equality
provider. LTCG outlines both render-list insertions; forcing `push_back`
inline exposes a 6,264-byte payload but leaves the same four-byte deficit in
the second pop and changes the frame's stack homes. Continue with COFF.
[Interpreter notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md#current-provider-link).

## Other open roots and the next useful comparison

- **Design loader `0x0040B000`:** 1,283 differences in the 2,696-byte payload.
  Preserve the complete cleanup EH and exact 116-byte sprite prefix. The
  candidate reloads a saved handle address near `0x0040B4CB`; the native code
  keeps the index for a late vector-base reload. The signature home and reuse of the
  number rectangle seed as the map result are separate questions.
  [Design notes](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **Font markup `0x00411FA0`:** both real links emit 1,730 of 1,744 bytes,
  with the native two direct string compares and five SDK equality calls.
  Their FuncInfo and unwind maps match; placement cleanup and entry allocation
  do not. The renderer passes the cursor in EDX, where the target passes the
  font. Standalone COFF remains at 516 differences. Replay the standalone
  `gpt-web-text-font-render` and both linked consumers
  (`gpt-web-text-font-color-linked` and `gpt-web-text-texture-runtime`) after
  changing shared source. [Font notes](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md).
- **Bitmap loader `0x00409080`:** 11 differences in 1,106 bytes. Three are
  in the 16-bit square-sizing arm at `0x004093AE`; the other eight exchange
  the upload level and texture cell between EDI and EBX. All 112 loader EH
  bytes, the 99-byte Title caller and the 696-byte DDS child match.
  [Loader notes](BITMAP_TEXTURE_LOADING_2026_10_30.md#recover-the-advancing-mip-cursor).
- **Bitmap upload `0x0041AE60`:** 98 differences in 954 callable / 1,041 payload
  bytes. Both selector maps, all eight destinations and the two direct-color
  raw arms match. Work on register ownership and stack homes in the RLE and
  indexed raw arms. [Upload notes](BITMAP_TEXTURE_LOADING_2026_10_30.md#restore-the-indexed-rle-extent-and-switch-destinations).
- **Application worker `0x004081E0`:** 680 differences in COFF; the real-provider
  link emits 767 of 771 bytes. It matches the catch and continuation only after
  rebasing them four bytes. The frame, merged FP stack cleanups and loop entry
  still differ. [Worker notes](APPLICATION_CONTROL_WORKER_2026_10_16.md).
- **CTile render `0x004099F0`:** six x87 stack displacement differences in
  the selected 756-byte COFF body. The scalar trial shares the correct round-trip
  slot but reserves eight rather than twelve bytes. The real strict LTCG context
  emits an aligned EBP frame instead. [Tile notes](CTILE_REAL_OWNER_2026_11_02.md#scalar-rounding-isolates-the-frame-size).
- **CSV parser `0x0040F200`:** selecting `std::string::clear()` restores the
  checked-helper boundary. Its callable is 589 bytes versus 575 native. The EDI
  receiver and switch destinations remain open; the outlined row-provider trial
  recovers the no-pop return and both funclets.
  [CSV notes](CSV_FILE_LOADING_2026_10_29.md#string-clear-restores-the-parsers-frame).

Design, bitmap and CSV share `exact-first-csv-file-loading`. Rebuild this unit
once for a change in that aggregate. The unit checks accepted peers; use the
scoped recipes in the topic notes for the nonexact roots, including upload's
complete switch graph. The ordinary linked callable comparison alone does not
close that upload boundary.
