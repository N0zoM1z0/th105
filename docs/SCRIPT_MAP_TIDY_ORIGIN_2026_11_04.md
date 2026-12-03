# CScript map cleanup origin

The complete 56-byte native entry `405CD0` is classified as VC8-generated map
cleanup, not authored game code. Its SHA-256 is
`ebd0b50c162abec11a631e2fcfa27ecc2374d18c98d2f274bd4925910cc2d196`.
The already-exact `CScript` destructor at `405660` calls it at `4056A8`.

The genuine, source-pinned `exact-first-script-lifecycle-linked` VC8/LTCG
build emits the `CScript` command-factory tree `_Tidy` as a unique 56-byte
compiler-owned helper. Its real exported destructor calls that exact emitted
helper at the corresponding +0x48. Both the 95-byte destructor and separate
147-byte pending cleanup compare exact. The later `clear_commands` match
below closes the third member in the unit.

After binding the source helper's two actual calls to the native tree erase
entry `405D50` and previously excluded delete alias `6898EA`, all 56 canonical
bytes match, without masking. The full target erase body is separately
hash-pinned and the source call is checked as the real same-specialization tree
`erase`; the erase implementations themselves have different sizes and are not
claimed equivalent or classified by this proof. A search across current
same-sized candidates gives one whole-body hit at `405CD0`. This is source and
call-role evidence for origin, not an authored-function or exact-byte gain.

The focused rule rebuilds the real source closure, checks accepted roots,
owner edges, callee roles, target identity, body, relocation coverage and
inventory uniqueness. Five target-independent contract tests and seven
additional target-backed corruption controls reject altered target/source
bodies, owner, erase, delete ownership, symbol or inventory. The focused proof
is `build/origin-anchors/linked-script-map-tidy/proof.json`. No full origin
census, arbitrary exception execution or runtime gameplay is claimed.

## Factory cleanup and checked iteration

`CScript::clear_commands @ 0x004056C0` now matches 170/170.
`src/library/ScriptCommandTree.cpp` instantiates the genuine VC8 checked
tree increment in a separate `/Ob0` CIL module. This stops it from being
inlined and lets LTCG pass the stack iterator's address in ESI. Using a
const iterator for the read-only traversal puts the initial owner store
before the node store, the only residual with a mutable iterator.

The linked lifecycle unit compares the full clear, destructor (with EH) and
pending-cleanup bodies. A separate check of its actual CIL member verifies
the complete 97-byte increment at `0x004061F0`, including its call and tail
jump to `0x0068A143`. The compiler helper stays excluded. The 15 accepted CSV
unit functions still match, as do its six generated deque witnesses checked
directly against the rebuilt image. The older CSV-origin manifest still
names the pre-design-loader source closure. Evidence is in
`build/script-clear-work/`.

```bash
scripts/repo-python scripts/build.py --unit exact-first-script-lifecycle-linked --compare --json
```

## Out-of-line destructor aliases

The exact `CScript::~CScript` comparison also verifies both unwind actions.
`0x006BE410` reads the receiver and jumps to `0x00405650`; `0x006BE418` reads
its deque at `+0x14` and jumps to `0x00413B00`. Each destination is one
five-byte jump followed by padding: the map alias targets `0x00405CD0` and
the deque alias targets the separately verified `_Tidy` at `0x00413E10`.
The fresh CIL map gives both ordinary STL destructors their own one-jump
bodies, with the same `_Tidy` roles. The aliases belong to compiler-generated
container cleanup, not to the authored destructor's byte count.

```bash
scripts/repo-python scripts/build.py --unit exact-first-script-lifecycle-linked --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-script-lifecycle-linked --address 0x00405660 --json
```
