# Battle information-record update source

The target `0x0046FF30` is a 2,005-byte game-owned gauge and effect update,
called by independently exact normal and story InfoManager updates. Its full
body and those two edges are pinned in `BATTLE_INFO_RUNTIME_ORIGIN_2026_11_03.md`.

The complete source hypothesis covers gauge interpolation, visibility groups,
sequence indicators, and owned effect release/creation. Unlike earlier private
controls, it uses the real checked `std::deque<FighterSequenceSlot>` begin/dereference
operation rather than handwritten iterator checks. Its pointer-only field view
represents the `+0x534` dword as a signed count, which the native update adds to
the signed state byte and compares as an integer. Compile-time checks pin that
offset and the genuine deque's 20-byte physical size. The virtual effect call
uses a typed interface, not a manual vtable.

Fresh ordinary VC8 emits a 1,990-byte body and outlines the standard checked
iterator dereference, whereas the native body contains its checked logic. That local helper
has no independently established target call binding, so strict comparison is
**blocked**, not an ordinary byte mismatch. No guessed helper, source-byte
percentage or exact credit is added. Source semantics and actual runtime effect
and deque behavior remain hypotheses pending further review. The body size is
not a canonical comparison. Receipts are under
`build/frontier-info-runtime-natural-20261104/`.
The two exact callers and their two same-unit peers replayed exact. The focused
origin rule and all 1,030 target-independent CI tests passed. These checks do
not resolve the new candidate's outlined deque helper or prove gameplay.

## Real-source CIL diagnostic

A separate genuine `/GL` + `/LTCG` build uses the current source and the
actual static CRT, without fake helper providers. Its exported root is only a
diagnostic retention mechanism. It inlines the checked iterator and links a
complete body of 1,987 bytes against the 2,005-byte native body, with the first
canonical mismatch at +32. This is a whole linked-body mismatch, not an
exact result or a full game link. The regular COFF path remains blocked. No
new authored or library bytes are credited. Reproduce with
reports its own result rather than treating a mismatch as success.

The earlier 1,919-byte `front()` control and the separate 1,990-byte
`*begin()` COFF candidate are retained in
`build/frontier-info-runtime-natural-20261104/`. Neither establishes general
STL equivalence or original translation-unit ownership.
All four accepted InfoManager core roots and 1,030 target-independent CI tests
passed after this source change.

## Complete linked comparison and 16-bit spawn IDs, 2026-12-02

The current `exact-first-battle-info-record-update` unit now performs the
complete strict LTCG comparison: **2,005 bytes, 566 instructions, two byte
differences**, with the first at +1241 (`0x00470409`). The target loads the
deque head at +0x568 and adds the count at +0x56C; the source loads the count
and adds the head. Only the two displacement bytes at +1241 and +1247 differ.
The function remains nonexact and receives no additional credit.

Target observations from the hash-attested PE explain the retained source:

- The three validation calls at 0x4703E3, 0x470400 and 0x470417 correspond to
  iterator construction, offset validation and dereference. `*begin()` omits
  the middle check. An indexed iterator access, `(begin() + 0)->field_02`,
  exposes the three real standard-library operations to LTCG without binding
  an artificial outlined helper. The saved integer `visible_count` also
  reproduces the target's single word read and signed comparison.
- A byte-valued `condition ? 1 : -1` reproduces SETE/LEA and the one-byte
  direction home; narrow multiply/subtract emitted ADD AL/SUB AL instead.
- The lower gauge's explicit value-selection expression reproduces the
  target's division registers, clamp and final store. A mutable scalar result
  changes allocation; assigning the decrement before the clamp retains an
  extra store. `std::max` takes references and introduces stack homes here.
- InfoEffectObject's vtable 0x006C37EC has `+8 = 0x00435200`, the independently
  exact `AnimationObject::set_action(short)`. That body reads only the low
  argument word and stores +0x13C. Spawn 0x0046F460 merely forwards the ID
  to this slot. The shared spawn/setter source now uses `short` IDs, and the
  HUD calls the actual `InfoEffectManager`, replacing its duplicate emitter
  interface. This removes the HUD's redundant MOVZX before the virtual call.
  The original nominal parameter spelling remains an inference; the observed
  contract consumes 16 bits and keeps the same stack argument extent.

All four complete 115-byte spawn providers remain exact with these narrower
source declarations. The affected-consumer replay passed all **44 units / 108 accepted functions**
that include either changed header, including the complete Tenshi action root.
Results are retained in `build/info-update-work/affected-results.json`.

Reproduce the root with:

```bash
scripts/repo-python scripts/build.py --unit exact-first-battle-info-record-update --compare --json
```

The expected result is a two-byte mismatch, not a pass.
`build/info-update-work/formal.json` contains the full comparison and all three
resolved invalid-parameter calls; `residual.json` enumerates both bytes and
checks its reconstructed canonical hash against that public report. Mutable
and const iterators, a named iterator with `+= 0`, and local quotient captures
did not fix the remaining addition order. A short lower-bound local adds an
extension instruction. Those controls were restored. The remaining question
is the compiler's commutative-expression representative in this source context.
