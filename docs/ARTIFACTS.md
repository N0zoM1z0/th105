# Local inputs and disposable outputs

Keep `resources/th105.exe`, the pinned VC8 compiler/SDK/library inputs and
`.venv`. Preserve this game's Wine prefixes, analyzer projects, private
worktrees and uncommitted source. The shared runtime selection in
`.tools/shared-runtimes.json` is described in [SHARED_TOOLS.md](SHARED_TOOLS.md).
Do not trim an installed toolchain or prefix as part of build cleanup.

## What to preserve in this workspace

- The primary Ghidra project is `.analysis/iku-vslot28-20261002/project/`.
  Keep the pre-analysis archive-loader project and detached worktrees under
  `.analysis/`; they are not generated build outputs.
- Compiler tracers for the operand-order work in the
  [handoff](RE_HANDOFF.md#operand-order-diagnostics-2026-12-08):
  `build/scenario-next/trace_suffix_sort.py` (COFF) and
  `build/udp-probe-linked/ltcg_sort_trace.py` (LTCG link). Both read the seed
  GDB script `build/scenario-command-work/scenario-suffix-global.gdb`; the
  LTCG tracer also reads `build/bgm-frame-work/c2-symbols.json`.
- `build/bgm-frame-work/c2.pdb` is the Microsoft public PDB for the pinned
  `c2.dll` (see [the C2 notes](VC8_SOURCE_SHAPE_PATTERNS.md#pinned-c2-x87-liveness-investigation-2026-11-26)).
  `c2-symbols.json` is its public-symbol list as `[VA, name]` pairs; rebuild it
  from `llvm-pdbutil-18 dump --publics` using the DLL's image base and section
  RVAs if it goes missing.
- The seed GDB script `build/scenario-command-work/scenario-suffix-global.gdb`
  reads `build/reimu-tail-work/opnames.json` (C2 operand names) at start; keep
  both. Every gdb tool below builds on that seed.
- `build/tools/canonical_diff.py`: counts and lists the canonical byte
  differences of one function in a COFF match unit, switch tables included.
- `build/tools/opsort.py FUNC SOURCE [include dirs]`: compiles one source
  with the pinned VC8 under gdb and prints every `OptLeftWeightTree` sort in
  the function whose decorated name contains FUNC (leaves, weights, symbol
  numbers). About three seconds even for Scenario; reuses the seed script
  under `build/scenario-command-work/`.
- `build/tools/shrinkwrap_gate.py FUNC SOURCE [cl flags]`: logs the
  `MdmCanShrinkWrap` inputs and result for one function while compiling.
- `build/tools/shrinkwrap_locations.py FUNC SOURCE [flags]`: prints the
  per-register save/restore blocks `MscSWSaveRestoreLoc` chooses.
- `build/tools/stack_colors.py FUNC SOURCE [GS]`: prints each stack colour
  `ColorStackElements` assigns in one function (index, frame offset, size,
  member bit set). Reuses the same seed script.
- LTCG link tools (for the handoff's inherited-alignment section):
  - `build/tools/link_trace.py STEM OBJDIR PROBE`: reruns a built linked
    unit's link (`build/match-units/STEM.link.json`) under gdb. Copy
    `build/match-units/STEM.*.obj` into OBJDIR first; it writes `o.dll` and
    `o.map` there. `EXTRA_OBJS` adds objects or `/EXPORT:` options, `DROP`
    removes link arguments containing a substring.
  - `build/tools/link_any_trace.py OUTDIR PROBE OBJ...`: the same for a
    scratch link of arbitrary `/GL` objects (`EXPORTS` lists exports);
    `build/tools/ltcg_scratch_link.sh OUT.dll SRC[:flags]...` compiles and
    links such objects.
  - Probes in `build/tools/probes/`: `cg_edges.probe` prints call-graph
    alignment flags, weights and callee edges after `CgNewDoubleAlignDecision`
    for nodes whose names contain a word from `NAMES`; `force_cg_flags.probe`
    ORs flags into nodes (`SETFL='prefix=0x200000,...'`);
    `frame_fix_state.probe` prints the frame-fix flag for function `FN`;
    `shrinkwrap_gate_link.probe` logs the shrink-wrap gate inputs at link time.
  - `build/tools/linked_body_diff.py DLL VA TARGET SIZE [N]`: instruction
    diff of a linked body against the target. It skips call targets and is no
    exactness check.
  - `build/tools/linked_trial.sh UNIT ADDRESS`: builds a linked unit and prints
    the strict comparison result and first mismatch for one function.
  - `build/tools/callers_up.py ADDR DEPTH` and
    `build/tools/aligned_ancestors.py`: walk the target's direct callers (and,
    for the second, taken addresses) to own-aligned functions.
- Scenario's retained results under `build/scenario-command-work/` and
  `build/scenario-next/`. The EH and ordered-call coverage witness lost its
  helper (`sol427-verify-checkpoint.py`) in the 2026-12-09 cleanup and was
  removed.
- Recipes for compiler contexts that were rebuilt more than once:
  `.analysis/reimu-object-owner-closure-20261022/` (Reimu's 48-object
  closure, `link.py`) and `.analysis/font-markup-stack-20261021/`.

The receipts cited by `config/matches.csv`, `config/functions.csv` and
`config/function-byte-ownership.toml` are kept as files under `build/`.

On 2026-12-09 every uncited trial output outside `build/match-units/` and
`build/origin-anchors/` was deleted (about 790 MB). That also removed some
contexts this page used to list: the built Reimu closure objects, the Score
`sol69-*`/`sol98-*` traces, the UDP owner-cleanup `address-deque-tidy-ob0*`
trial, the font-blend `local.bin` witness, Design's C2 stack traces and the
historical Scenario `RootCompleteRelocations` link. Reimu, Score and font
blend are exact. To revisit Design or the UDP owner destructor `0x00412CC0`,
rerun the trace from the current unit instead of looking for the old output.

A second cleanup on the same day removed `build/origin-anchors/` (outputs of
the origin proof scripts, which regenerate them), every built unit under
`build/match-units/` (rebuild a unit before comparing or tracing it), two
uncited stale receipts and the session scratch tools, after moving the
useful tracers into `build/tools/`. Notes that cite `build/origin-anchors/*/proof.json`
refer to those regenerated outputs: rerun the origin script the note names,
or `scripts/function-origins.py --check`, to recreate them.

These paths are local, not distributed with the repository. The configured
builds use the tracked source and `config/match-units.toml`; the private paths
above are for specific investigations, not general build prerequisites.

## What can be rebuilt

`build/match-units/` and `build/origin-anchors/` contain working outputs;
rebuild only the affected unit when you need fresh proof. In the scratch
work directories, keep the source and recipe, the diagnostics that explain
an open question, and any provider input the recipe cannot recreate. Old
trial objects, linked images, maps and import-library sidecars are
convenience outputs. If a replay-only diagnostic needs a missing image or
object, rebuild its specific trial from the retained inputs first. Do not
use `--reuse` when regenerating a removed output.

The Design loader, bitmap upload and CSV parser rebuild together through
`exact-first-csv-file-loading`. The completed BGM call chains use
`exact-first-bgm-loading-worker` and `exact-first-bgm-playback-worker`. The
original Boost link driver recompiles its `original-*.obj` from pinned inputs.
An old result never replaces complete comparison of an affected body, its
owned extents and relocations.

Remove obsolete archives and duplicate output together with references that
no longer help reproduce a result. Do not use `git clean -x` across the
workspace; it would include ignored inputs such as the target and tooling.
