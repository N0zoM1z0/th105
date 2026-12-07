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
- Reimu's qualified 48-object closure in
  `build/reimu-object-owner-closure-20261022/` and its recipes under `.analysis/`
  preserve a compiler context worth retaining.
- Scenario's COFF envelope script and target EH action packet are in
  `build/scenario-command-work/`. That directory also holds the historical
  `RootCompleteRelocations` link and its provider inputs for investigating
  why the linked graph differs. The [handoff](RE_HANDOFF.md) points to the
  current COFF baseline; the historical DLL is not that baseline.
- Design's C2 stack/list-growth traces and the shared C2 symbols and trace
  helpers in `build/bgm-frame-work/` and `build/reimu-tail-work/opnames.json`
  are diagnostic inputs. Keep the Score address-formation trace inputs
  (`sol69-*` and `sol98-*` in `build/score-load-work/`) and the UDP owner-cleanup
  trial (`address-deque-tidy-ob0*` in `build/udp-ctor-work/`).
- Font native witnesses are in `build/font-markup-stack-20261021/` and
  `build/font-blend-20261021/`. The latter's `local.bin` is an execution input,
  not a disposable compiler product.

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
