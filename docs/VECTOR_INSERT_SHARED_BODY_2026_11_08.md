# Shared vector insertion body, 2026-11-08

The real BGM lifetime CIL emits a complete 143-byte `std::vector<unsigned>::insert`
body that matches native `0x40DEE0` after five named call relocations. The existing
exact score routine also calls that native entry through `std::vector<int>::insert`.
This is evidence for a shared 32-bit-element implementation, not a reason to
change either caller's element type.

## Complete scalar growth at `0x0040E060`

Keep `allocator<unsigned>::allocate` inlined in the BGM stream CIL and
resolve `std::_Allocate<unsigned>` from the existing ordinary COFF vector
provider. The allocator now receives the native two stack arguments, and
VC8 accumulates the fallback capacity in EBX. No vector source definition
is changed. The complete **475-byte** `_Insert_n` matches all three exits,
all 12 calls, and the five following alignment bytes. Its 110-byte append,
143-byte insert, scalar fills and
moves, and the 123-byte length failure with its EH and RTTI all compare in
that link. The five BGM functions in the match unit still match.

An unrestricted inline request folds `_Allocate` itself and expands growth
to 573 bytes. The isolated append probe with the same allocator boundary
produces 552 bytes; the real BGM link still matters for the other helper
boundaries. Reproduce with `scripts/repo-python scripts/linked_vector_xlen_origins.py`.
The receipt is `build/origin-anchors/linked-vector-xlen/proof.json`.

## Earlier evidence for the shared caller

The earlier comparison uses the pinned Japanese 1.06a target and unchanged
`exact-first-bgm-stream-lifetime` unit. Its genuine source is
`src/audio/BgmStreamAllocation.cpp`; the emitted symbol has unique ownership in
`ExactFirst_BgmStreamLifetime.ltcg.obj`. The current linked-build provenance check
covers the source closure, compiler, libraries, input digest, image, MAP and
bindings. Four existing BGM roots replay exactly. A fresh ordinary build of
`gpt-web-score-story-progress` also preserves its 95- and 860-byte exact roots.

Both insertion bodies contain 59 instructions. Every byte is reachable; the
complete CFG closes at a return, with no external jump, data reference or PE
base relocation. Four calls resolve to the independently identified invalid-
parameter routine at `0x68A143`; the fifth resolves to `_Insert_n` at `0x40E060`.
All remaining bytes compare directly, and the result is unique across the
4,027-entry candidate inventory. The canonical body SHA-256 is
`87fb25b43616db229aa94c107902eed7799753c7fe7e32d944ec91232c995f8a`.

The target edges independently connect the two source types:

- Previously classified unsigned-vector `push_back` at `0x40DCF0` calls
  `0x40DEE0` at `0x40DD51`.
- Exact score refresh `0x42E3F0` supplies the signed-vector decorated identity
  at `0x42E5C5`, `0x42E61F`, `0x42E6AC` and `0x42E733`.
- The insertion body calls its growth child at `0x40DF36`.

The growth child's identity is supported by the actual VC8 header expansion,
these parent edges, and its complete sequence of twelve calls to independently
classified vector/allocator, fill/move, length-error and CRT helpers. The
original control emitted 473 bytes. Its first instruction-choice difference
was the fallback capacity calculation's EAX/EBX use at +152; that window is
now exact with the separate allocator boundary above.

## Retained work and next use

The preceding fresh BGM build and four-root replay are in
`build/origin-anchors/bgm-fill-linked.json`. These provide a concrete helper
identity for future consumer work without inventing a new matching framework. No
source, origin ledger or exact ledger is changed here; there is no Factory
acceptance receipt for this new local comparison.

## Checked pointer-vector support in the sender link

The real UDP packet acquire calls append `0x00404400` at `0x00417717`.
In `cross-v106a-network-winsock-send-client`, the checked append (100 bytes),
insert `0x00404470` (133), fill `0x00404500` (35), and in-buffer move
`0x004027E0` (40) match **308 callable bytes and 44 alignment bytes**.
The replay checks the eight direct calls and the exact 167-byte token release.
The 35-byte fill had already matched independently; the checked insert and
both move edges now bind pointer growth to its native address `0x00404530`.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit cross-v106a-network-winsock-send-client --json
scripts/repo-python scripts/compare-pointer-vector-entries.py
```

The stock growth emits 504 bytes against 502 and inlines the fill on the grow
path. A genuine out-of-line `_Ufill` recovers both fill calls and the native
ECX/EDX roles in the capacity calculation. It keeps the extra frame word and
the two in-buffer loops' alignment differs; append also grows to 110 bytes.
Keeping append's one-element construction inline restores its 100-byte shape
but reduces `_Ufill` to 18 bytes and changes the private insert call. Keep the
configured sender source until a single context preserves both paths.

The [tracked-key alignment split](INPUT_TRACKED_KEY_2026_11_04.md#recover-the-one-word-growth-frame-without-shrinking-the-register-saves)
also works here: a const checked insertion position and a COFF `_Xlen`,
with the stock outlined `_Ufill`, give all **502 bytes and 10 alignment
bytes** at `0x00404530` in a sender control. Its 133-byte insert, 35-byte
fill and 40-byte move compare exactly, but its append is still 110 bytes.
The private proof is `build/pointer-growth/cont51-stock-fill-growth-proof.json`.
Using the byte-vector countdown and the single-element append instead
restores the exact append, fill and checked insert together. In that case,
forcing the SDK assignments inline leaves a 491-byte growth body: the
in-buffer loops hoist the source reload and lose their native alignment.
See `build/pointer-growth/cont51-inherited-growth-inline.log` and
`cont51-pointer-loop-diff.log` in the same directory.
