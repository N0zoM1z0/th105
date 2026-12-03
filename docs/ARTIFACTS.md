# Local inputs and disposable outputs

Keep the canonical `resources/th105.exe`, installed pinned toolchains, this
game's Wine prefix and analyzer projects. Shared runtimes are selected through
`.tools/shared-runtimes.json`; see [SHARED_TOOLS.md](SHARED_TOOLS.md).
Keep `.venv` for the pinned repository Python environment.

The VC8 profile uses x86 compiler/linker tools, the locked complete header
trees, release CRT libraries and x86 SDK libraries. Debug/CLR CRT libraries
and other target architectures are unnecessary for the configured profiles.
Trimming those components was checked by fully rebuilding and comparing
`Collision.cpp`, `ScoreMusicLookup.cpp`, `TextureSizeQueryUnit.cpp` and
`PackageArchiveStoreLinked.cpp`, covering COFF, STL and import/static CRT links.
Keep resource tools and runtime dependencies. Host architecture alone does not
determine whether a component is needed.

Optional MCP bridges retain their source and lock files; their virtualenv,
`node_modules` and build caches can be regenerated when enabling them. Existing
Ghidra extensions stay installed. Identical authentication dependencies can
use the Factory copies; keep any additional local dependencies.

Current source and exact ledgers live in Git. `config/match-units.toml` and the
repository build/comparison scripts reproduce configured comparisons. Exactness
requires a complete fresh comparison of the affected scope, including owned
extents and relocations. Historical objects or receipts do not replace it.

## Private inputs still in use

- Primary Ghidra project: `.analysis/iku-vslot28-20261002/project/`.
  Preserve other analyzer projects and the pre-analysis project at
  `.analysis/archive-loader-shape-20261019/primary-before/`.
- Detached worktrees under `.analysis/gptweb_*_wt` retain private source state.
  Preserve them until their work is reconciled.
- Reimu's linked owner closure under
  `build/reimu-object-owner-closure-20261022/` and its provider inputs retain a
  qualified 48-object compiler context. Related private recipes remain under
  `.analysis/`.
- Rebuild the selected design-loader graph with
  `exact-first-csv-file-loading`. Current diagnostics are under
  `build/design-load-work/`; see the [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- The current Scenario interpreter graph lives in `build/scenario-command-work/`.
  Keep its command JSON, real provider objects and source/binding inputs,
  `RootCompleteRelocations` outputs, current comparisons and stack listing.
  Its link also needs prebuilt inputs under `build/match-units/`; do not clear
  that directory wholesale before handoff. See the
  [interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md).
- Pinned C2 tracing uses `build/bgm-frame-work/c2.pdb`, its symbol map and
  `c2dis.py`; retain those inputs and the relevant private GDB recipes.
- Keep the best unresolved BGM start graph
  (`build/bgm-loading-work/align-separate-volume-public-handoff*`) and the
  UDP owner cleanup trial (`build/udp-ctor-work/address-deque-tidy-ob0*`).
  Their current questions are in [the handoff](RE_HANDOFF.md). Ordinary
  discarded trial binaries can be regenerated from the retained source
  recipes when needed.
- Font native witnesses and execution inputs remain under
  `build/font-markup-stack-20261021/` and `build/font-blend-20261021/`.
  In particular, `local.bin` in the latter is a harness input.

## Routine cleanup

Generated products belong under `build/`; private analysis belongs under
`.analysis/`. `build/match-units/` and `build/origin-anchors/` contain regenerable
working outputs. Rebuild the affected units when fresh proof is
needed. The original Boost link driver recompiles every `original-*.obj`
from its pinned inputs before linking, so those intermediates can be removed
after the linked image, map and receipt are recorded.
Keep reference SDK/library inputs required by the configured tools. The optional VC8
manual cache can be downloaded again with `scripts/repo-python
scripts/reference-vc8.py --fetch`; its source manifest and page index stay in Git.

Delete obsolete archives, duplicate evidence, superseded trial outputs and
cleanup reports when they no longer serve a concrete open question. Remove
their documentation references too. A citation alone is not a retention reason.
Record useful conclusions and failed approaches briefly in the relevant topic
note. Do not create another archive, per-file inventory or cleanup report to
justify deleting old output. Preserve a special compiler context only when an
unresolved question actually depends on inputs that are difficult to recreate.
