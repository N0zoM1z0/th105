# TH10.5 architecture baseline

This file records only the corrected 1.06a baseline and the repository shape
chosen for reconstruction. It does not carry forward addresses or exact-match
claims from the former 1.06 target.

## Verified executable facts

| Property | 1.06a value |
| --- | --- |
| Format | PE32 x86 Windows GUI, relocations stripped |
| File size | `3,129,344` bytes |
| Image base / image size | `0x00400000` / `0x00306000` |
| Entry point | `0x0068B9D2` |
| `.text` virtual range | `0x00401000..0x006BF33A` |
| `.text` raw size | `2,879,488` bytes |
| Linker | Microsoft 8.0 |
| Rich compiler build | `50727` |
| C++ / C / LTCG C++ records | `279` / `179` / `42` |
| PDB record | `c:\Nonotaro\works\東方緋想天\th105.pdb`, age 2 |
| Initial IDA candidate inventory | 4,001 functions (historical first pass) |

The section layout, hashes, timestamp, CodeView GUID, and complete provenance
are machine-readable in `config/target.toml`.

IDA candidates are not compiler-object boundaries. Tail chunks, EH funclets,
thunks, compiler helpers, statically linked libraries, and LTCG transformations
must be classified before authored progress has a meaningful denominator.

## Why TH08 cannot be copied mechanically

TH08 provides a mature workflow, not a compatible program architecture.

| Concern | TH08 | TH105 |
| --- | --- | --- |
| Product shape | scrolling shooter | networked fighting game |
| Dominant code organization | manager/global-heavy game loop | extensive polymorphic C++ scenes, fighters, objects, UI and networking |
| Toolchain family | VC7-era | VC8 build 50727 |
| Link optimization | no TH105-style evidence assumed | 42 C++ LTCG Rich records |
| Safe reusable material | ledgers, status separation, exact acceptance, handoff discipline | target-specific ABI, ownership, types, boundaries and source shape must be recovered anew |

Accordingly, this repository adopts TH08's control plane while retaining a
TH105-specific candidate/origin layer and multi-function VC8 match-unit format.

## Reconstruction modules

`config/modules.toml` is a proposed source taxonomy, not recovered original TU
ownership. The broad areas are platform/engine, input, rendering/assets/audio,
UI/script/network, battle, character families, and third-party/runtime code.
Move or split source only after 1.06a xrefs, RTTI/vtables, static initialization,
and comparison evidence establish ownership.

The `src/` tree began as a retained hypothesis corpus from the old 1.06
target. Every confirmed authored 1.06a function now has source in
`config/implemented.csv`, all but one compare exact (`config/matches.csv`),
and the same sources link a playable native game. Use the status report and
ledgers for counts, not this baseline document. The sources are grouped by
subsystem; the original's ~42 LTCG translation units are not recovered yet
(see the [semantic index](SEMANTIC_INDEX.md#open-structure)).

## Current gates

1. Keep every accepted unit reproducible and exact, comparing only the
   changed bodies, owned extents and affected consumers.
2. Replace the remaining `*View` overlays and link bindings with the real
   owners and names ([semantic reconstruction](SEMANTIC_RECONSTRUCTION.md)),
   with the game's code identical to the previous build after each batch.
3. Then merge the sources towards class-sized translation units.
4. Derive authored and excluded totals from the tracking ledgers. Authored
   function coverage does not include final PE placement or global data.
5. Treat standalone-object failure under LTCG as a classification result, not
   permission to weaken exact acceptance.
