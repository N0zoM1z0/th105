# TH105 reconstruction handoff

Work only on the original Japanese TH10.5 v1.06a at `resources/th105.exe`
(SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
Follow [AGENTS.md](../AGENTS.md) and use commit subjects `gpt-6.2-sol: xxx`.
The [progress page](PROGRESS.md) counts exact authored functions, not whole-PE
placement or global-data layout.

## Resume here

Only [`open_package_file_entry` (`0x0041BFA0`)](PACKAGE_FILE_ENTRY_2026_10_19.md)
remains. Its complete 356-byte linked body differs at `0x0041C04C` and
`0x0041C04E`: the retry filename is loaded and pushed in EAX, not ECX.
The source is `src/assets/PackageFileEntry.cpp`; the configured root is
`src/battle/ScriptFileLoading.cpp` in `exact-first-csv-file-loading`.
The other three functions in the recent batch are already exact:

- [Accent draw `0x00411DF0`](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md#exact-read-the-measurement-dc-before-copying-y): 417 bytes.
- [Rectangle `0x004012A0`](RECTANGLE_PRIMITIVE_2026_10_26.md#exact-pass-the-borrowed-vertex-stream-by-value): 395 bytes.
- [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md#exact-reload-the-rle-8-base-before-advancing-bits): 954 callable bytes, 1,041 with owned dispatch data.

The two closest independent controls are in the [opener note](PACKAGE_FILE_ENTRY_2026_10_19.md):

- A globally colored retry filename takes ECX if the old comparison or
  successor still occupies EAX, but an extra check survives. One
  late-merge variant removes the check, yet keeps the filename in EDI
  across `_stricmp`. The relevant question is whether a real cursor or
  argument lifetime can give the same late merge without keeping the name
  across the call.
- A saved-owner check preserves the native tail with only `0x0041C00F`
  and `0x0041C013` different. It needs the checked `_Ptr` in ECX **without**
  spending a local rotation pick. Debugger controls reach 356/356; none is
  stock source acceptance.

Do not repeat the same naming, wrapper, CRT alias or ABI sweeps. The note
summarizes the attempts and links the relevant local traces. The ordinary
COFF control that gets EAX/ECX for the two filenames changes the lookup ABI
and checked prefix, so use it only as an allocation comparison.

## Verify only the affected work

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size

# Rebuild if inputs changed or the configured image is missing.
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading \
  --address 0x0041BFA0 --address 0x0040CF40 --address 0x0041C450 \
  --address 0x0041BCF0 --address 0x0041AE60 --json
```

Keep VC8 jobs serial with `timeout`, `nice -n 19`, and a small CPU affinity
where available. Recheck other accepted consumers only when shared inputs
change. Before recording a match, verify the complete body, relocations
and any owned extents. Update the ledgers and regenerate progress with
`scripts/repo-python scripts/progress.py`; run `python3 scripts/ci.py`
before committing. No full cold replay is needed for the current scope.

Local scratch recipes and selected evidence are under
`build/gpt-6.2-sol-package-opener/`. Start with `probe.py`, the configured
replay, and the relevant report named in the opener note. `build/tools/`
has the C2 tracers. Scratch binaries and duplicate outputs may have been
removed; rebuild a named context from its recipe rather than using a
neighboring image. See [local artifacts](ARTIFACTS.md) and
[build matching](BUILD_MATCHING.md).
