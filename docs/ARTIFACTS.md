# Local inputs, evidence and build outputs

Keep `resources/th105.exe`, the pinned VC8 compiler/SDK/library inputs,
`.venv`, this game's Wine prefixes, analyzer projects, private worktrees and
uncommitted source. [Shared tools](SHARED_TOOLS.md) explains how runtime
selection stays separate from game state. The primary Ghidra project is
`.analysis/iku-vslot28-20261002/project/`. Do not use `git clean -x` on this
workspace; it would also remove ignored inputs.

## Keep under `build/`

| Path | Why |
| --- | --- |
| `game-link/local-data/` | Linux-local copies of the DATs, including patch data; `/mnt/d` is very slow ([native runtime](NATIVE_RUNTIME.md)) |
| `game-link/smoke-fixture/` | configuration, profiles and the five replays for `scripts/semantic/replay_smoke.py`; not reproducible |
| `game-link/application/th105-game.exe` and `.map` | current linked pair; the runtime and native audits use the image and map |
| `game-link/run/` | unique saves, replays and useful launcher or playtest evidence |
| `game-link/smoke-run/` and `semantic-follow-up/` | keep current frame and story traces; discard copied images and superseded diagnostic runs |
| `release/` | the published preview's ZIP, checksum, notes and practice launcher build |
| `gpt-6.2-sol-package-opener/` | GDB probes for the one function that is not exact ([note](PACKAGE_FILE_ENTRY_2026_10_19.md)) |
| `tools/` and the files below | compiler diagnostics |

## Disposable

Unit objects and reports in `match-units/`, generated origin proofs,
superseded native variants, and staged copies of replay inputs can be removed
when no active comparison uses them. Keep any private probe source or special
compiler context still needed to reproduce an open result. Dated notes may
refer to local files that have since been removed. Use `config/match-units.toml`
to rebuild a missing comparison; `compare-linked-unit.py` only reads the
linked DLL and map.

`game-link/application/obj/` is a reproducible native compile cache. The native
audits do not read those object files. If the cache is removed, run the default
`probe-game-link.py` build before using `--variant` or reusing `link.rsp`.

`scripts/semantic/check_same_code.sh` needs a base image at
`build/semantic/base.{exe,map}`. Create the directory and copy a relocatable
relink there before a change that must leave the game's code identical.

Keep the EXE and map from the same link. Once field values have been captured,
comparing the text traces no longer needs the staging copies. Do not symlink a
writable stage executable to the pinned target. Keep the repository's separate
Wine prefixes for local host (`.analysis/game-link-smoke-wine`) and client
(`-peer`) tests.

The CSV image and its range proof are rebuilt with:

```sh
scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
```

The origin-proof commands regenerate their own `proof.json` files.

`config/matches.csv` records accepted exactness and `config/match-units.toml`
records how to rebuild it. Paths in old receipts are local historical evidence,
not portable build inputs. A missing scratch image does not require a cold
replay of other units, and an old result does not replace comparison of the
affected function.

## Where the space goes

The largest retained paths are the local DATs and the pinned compiler and game
Wine prefixes. The replay smoke check needs the DATs, and using Linux-local
copies avoids WSL archive loading delays. Private `.analysis` worktrees can
hold uncommitted files; do not treat them as build caches.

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
