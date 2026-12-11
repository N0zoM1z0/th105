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
before comparing or tracing it. Do not pass `--reuse` when that output is
missing. The origin-proof commands regenerate their own `proof.json` files.

Scripts in `build/` are private diagnostics, not prerequisites for configured
builds. Trial objects, DLLs, maps and import libraries may have been removed;
rerun the corresponding build recipe before running a replay-only script.
Keep the source, recipe and a small result for an open question, not every
compiled variant. For the current Design work, keep the `cont20-trace` and
`cont20-schedule-dag` logs in `build/design-current/`. After rebuilding the
CSV link, `cont20_trace_design.py selected` and `cont20_io_schedule_dag.py`
there regenerate the read-only traces and disposable link outputs. The DAG
recipe uses `cont20-gauge-old-7095bf6c.cpp` as its older source control.
For the matched Scenario interpreter, use its configured unit and checked-in
EH audit instead of replaying old trial objects.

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
- `build/tools/link_trace.py STEM OBJDIR PROBE` reads a freshly built
  `build/match-units/STEM.link.json`. Copy the unit's object inputs into
  `OBJDIR` for the trace; the script writes `o.dll` and `o.map` there.
  `cg_edges.probe`, `frame_fix_state.probe` and `shrinkwrap_gate_link.probe`
  under `build/tools/probes/` expose the relevant decisions. See
  [alignment diagnostics](VC8_SOURCE_SHAPE_PATTERNS.md#inherited-stack-alignment).
