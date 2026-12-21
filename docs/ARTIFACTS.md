# Local inputs, evidence and build outputs

Keep `resources/th105.exe`, the pinned VC8 compiler/SDK/library inputs,
`.venv`, this game's Wine prefixes, analyzer projects, private worktrees and
uncommitted source. [Shared tools](SHARED_TOOLS.md) explains how runtime
selection stays separate from game state. The primary Ghidra project is
`.analysis/iku-vslot28-20261002/project/`. Do not use `git clean -x` on this
workspace; it would also remove ignored inputs.

## Rebuild generated units as needed

`build/match-units/` and `build/origin-anchors/` contain reproducible
outputs. From a fresh or cleaned workspace, build just the required unit
before comparing or tracing it. `compare-linked-unit.py` reads an existing
DLL and its map; it does not rebuild them. The linker-generated `.exp` and
same-stem export `.lib` beside a configured match DLL are not needed for its
comparison. Keep SDK and third-party import libraries used as link inputs.
The native launcher uses `build/game-link/application/th105-game.exe`
without reading `application/obj/`. The latest scoped relink may
still use objects in that cache and in older `*-native/obj/` directories.
Read its `link.rsp` before deleting any object directory. If those providers
are unavailable, rebuild the application with
`nice -n 12 scripts/repo-python scripts/probe-game-link.py --jobs 1`.
Keep the map and response files with the retained EXE; the current scoped
baseline is listed in [the handoff](RE_HANDOFF.md).
`build/semantic/base.{exe,map}` is the earlier relocatable baseline, not a
current image to refresh for each batch. `build/semantic/tmp/` and
`build/semantic/layout/` are disposable folding-tool scratch. Keep useful
traces and result captures, not duplicate screens of menu navigation.

A Wine stage under `build/semantic/` or `build/game-link/run/` may have logs,
traces and saves but no `th105.exe`. A staged copy is expendable once its
contents are verified identical to a retained image. Before rerunning, copy
`resources/th105.exe` for the original role or a verified native EXE for the
rebuilt role, or use the smoke script's staging step. The trace must use the
map from that same link. Don't interpret a historical trace with a new map
or symlink a writable stage executable to the pinned target.

Keep originals, DATs and saves. The Linux-local DATs under
`build/game-link/local-data/` avoid the WSL archive slowdown described in
[Native runtime](NATIVE_RUNTIME.md). Use separate game-specific Wine prefixes
for the local host, client and, when needed, spectator. Keep initialized
prefixes rather than recreating them for every check.

Build the shared CSV image and its range proof with:

```sh
scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
```

The origin-proof commands regenerate their own `proof.json` files.

Scripts in `build/` are private diagnostics, not prerequisites for configured
builds. Sweeps can overwrite the DLL and map on every trial; the final files
are not necessarily from the best result. Keep the recipe, useful source
changes and comparison results. Discard superseded binaries, orphan maps and
unreferenced, byte-identical copies of sweep sources or outputs. Keep a
separate source tree or image when an open question depends on inputs that
are difficult to recreate. For the remaining opener, the useful contexts are
listed in the [package note](PACKAGE_FILE_ENTRY_2026_10_19.md).

Dated notes from the exact phase may cite scratch images no longer present.
Use `config/match-units.toml` to rebuild the affected comparison or the
specific recipe for a special compiler context. Do not substitute an unrelated
image. For the matched Scenario interpreter, use the configured unit and
checked-in EH audit.

The retained Design controls are in `build/design-current/cont20-trace/` and
`build/design-current/cont20-schedule-dag/`. After rebuilding the CSV unit,
`cont20_trace_design.py selected` and `cont20_io_schedule_dag.py` in
`build/design-current/` regenerate the traces. The DAG recipe uses
`cont20-gauge-old-7095bf6c.cpp` as its earlier source control. The two live
pointer-growth controls are under `build/pointer-growth/cont51-inherited/`:
`stock-fill` matches growth, and `inline-assignment-stock` matches append
but not growth. `cont51_inherited_growth.py` in the parent directory rebuilds
those controls by name.

Preserve unusual provider inputs only when they cannot be recreated
cheaply. Preserve the Reimu closure recipe in
`.analysis/reimu-object-owner-closure-20261022/` and the font stack context
in `.analysis/font-markup-stack-20261021/`.

`config/matches.csv` records accepted exactness and `config/match-units.toml`
records how to rebuild it. Paths in old receipts are local historical
evidence, not portable build inputs. A missing scratch image does not require
a cold replay of other units. An old result does not replace comparison of
the affected function.

## Compiler diagnostics

- `build/tools/canonical_diff.py UNIT ADDRESS --list` counts canonical COFF
  differences, including switch payloads. `build/tools/linked_trial.sh UNIT
  ADDRESS` builds and strictly compares one linked address.
- `build/scenario-next/trace_suffix_sort.py` and `build/tools/opsort.py FUNC
  SOURCE [include dirs]` trace `OptLeftWeightTree` in COFF. The LTCG tracer is
  `build/udp-probe-linked/ltcg_sort_trace.py BASE FUNCTION LOG`. Preserve the
  shared GDB seed `build/scenario-command-work/scenario-suffix-global.gdb`
  and its operand names `build/reimu-tail-work/opnames.json`.
- `build/bgm-frame-work/c2.pdb` is the Microsoft public PDB for the pinned
  `c2.dll`; `c2-symbols.json` is its `[VA, name]` public-symbol list. Recreate
  the list with `llvm-pdbutil-18 dump --publics` using the DLL's base and
  section RVAs. Both support the [C2 notes](VC8_SOURCE_SHAPE_PATTERNS.md).
- `build/tools/stack_colors.py`, `shrinkwrap_gate.py` and
  `shrinkwrap_locations.py` trace allocation and saves. `callers_up.py` and
  `aligned_ancestors.py` find candidate caller paths in the target.
- `build/tools/ltcg_trial.sh STEM SRC VARIANT ADDR SIZE SYMBOL` recompiles one
  LTCG unit's IL object with `VARIANT` in place of `SRC`, relinks it through
  `link_trace.py` (optionally with `PROBE=...`) and diffs `SYMBOL` against the
  target with `linked_sbs.py`. It needs a prior build of the unit and
  temporarily overwrites `SRC` without an interrupt trap. Don't run it against
  another session's source or in parallel; prefer a scratch-source probe when
  one is available.
  `local_alloc_probe.py` also accepts a symbol address in `GFORCE`.
- `build/tools/c2_trace.py SOURCE FUNCTION LOG` compiles one source with the
  pinned `cl` under GDB and logs the `Color` choices for a function. With
  `GDBSCRIPT=build/tools/probes/local_alloc.gdb` (function filter in
  `FNSUB`) it logs every local-temporary pick instead. For an LTCG unit, pass
  `build/tools/local_alloc_probe.py` to `link_trace.py`; its `FORCE` and
  `GFORCE` options are described in the
  [rotation note](VC8_SOURCE_SHAPE_PATTERNS.md).
  With `GDBSCRIPT=build/tools/probes/factoring_sort.gdb` it prints each
  `+`/`-` chain's operands and their `FactCanonSort` keys, the order that
  decides VC8's reassociation (see the
  [accent note](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md)).
  `build/tools/accent/mini_cc.py SOURCE` compiles a standalone COFF test and
  prints its listing in a second; `variant_diff.py SPEC` swaps a source into a
  unit, builds, diffs one address and restores the file.
- `build/tools/link_trace.py STEM OBJDIR PROBE` reads a freshly built
  `build/match-units/STEM.link.json`. Copy the unit's object inputs into
  `OBJDIR` for the trace; the script writes `o.dll` and `o.map` there.
  `cg_edges.probe`, `frame_fix_state.probe` and `shrinkwrap_gate_link.probe`
  under `build/tools/probes/` expose the relevant decisions. See
  [alignment diagnostics](VC8_SOURCE_SHAPE_PATTERNS.md#inherited-stack-alignment).
